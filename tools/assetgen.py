#!/usr/bin/env python3
"""Write the assets as C from the ROM and the lists in assetdefs/, and build them back.

  assetgen.py c                    assets/c/NAME.c for every list, and assets/c/symbols.ld
  assetgen.py names                the names of all lists, for the Makefile
  assetgen.py pack REGION OUT      join the built files of one region (F6090 or 1D11D0) into one binary
  assetgen.py check                compare every built file with the ROM and name the first item that differs

A list (assetdefs/NAME.txt) has the lines `rom START END mio0|raw|bin` (bin: not written as C), `base ADDRESS` and then one line for each piece of
data: `OFFSET TYPE [FORMAT WIDTH HEIGHT] NAME`. A piece runs to the next one. Types: gfx, vtx, tex, tlut, light, ambient,
lights1, viewport, mtx, u8, s8, u16, s16, u32, s32, f32 and ptr, and the records of include/assetdata.h (RECORDS below).
"""
import re
import struct
import subprocess
import sys
from bisect import bisect_right
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from assettrace import unpack_mio0  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
DEFS = ROOT / 'assetdefs'
OUT = ROOT / 'assets/c'
BUILD = ROOT / 'build/assets/c'
REGIONS = {'F6090': (0xF6090, 0x1B1FB0), '1D11D0': (0x1D11D0, 0x800000)}
FMT = ['G_IM_FMT_RGBA', 'G_IM_FMT_YUV', 'G_IM_FMT_CI', 'G_IM_FMT_IA', 'G_IM_FMT_I']
SIZ = ['G_IM_SIZ_4b', 'G_IM_SIZ_8b', 'G_IM_SIZ_16b', 'G_IM_SIZ_32b']
CTYPE = {'gfx': 'Gfx', 'vtx': 'Vtx', 'tlut': 'u16', 'light': 'Light', 'ambient': 'Ambient', 'lights1': 'Lights1', 'viewport': 'Vp', 'mtx': 'Mtx', 'ptr': 'u32'}
# type: C type, format for struct, and how many values each brace of the initializer takes (0: no inner brace)
RECORDS = {'pose': ('AssetPose', '>3h3b3b', (3, 3, 3)), 'place': ('AssetPlace', '>2h', (0,)), 'buoy': ('AssetBuoy', '>4h', (0,)),
           'ramp': ('AssetRamp', '>5h', (0,)), 'object': ('AssetObject', '>5h', (0,)), 'ring': ('AssetRing', '>6h', (0,)),
           'point': ('AssetPoint', '>3h', (0,)), 'hidden': ('AssetHiddenPoint', '>3h', (0,)), 'wall': ('AssetWall', '>7fi', (0,)),
           'wall_grid': ('AssetWallGrid', '>14ifi', (0,)), 'triangle': ('AssetTriangle', '>16f', (3, 3, 3, 3, 3, 1)),
           'triangle_grid': ('AssetTriangleGrid', '>14ih2x', (0,))}
SIZE = {'gfx': 8, 'vtx': 16, 'tlut': 2, 'light': 16, 'ambient': 8, 'lights1': 24, 'viewport': 16, 'mtx': 64, 'ptr': 4,
        'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'f32': 4}
for _kind, (_type, _format, _) in RECORDS.items():
    CTYPE[_kind], SIZE[_kind] = _type, struct.calcsize(_format)


class Item:
    def __init__(self, off, kind, name, fmt=None, width=0, height=0):
        self.off, self.kind, self.name, self.fmt, self.width, self.height = off, kind, name, fmt, width, height
        if kind == 'tex':
            bits = int(re.sub(r'\D', '', fmt))
            self.ctype = {4: 'u8', 8: 'u8', 16: 'u16', 32: 'u32'}[bits]
            self.unit = max(bits // 8, 1)
        else:
            self.ctype = CTYPE.get(kind, kind)
            self.unit = SIZE[kind]


class Asset:
    def __init__(self, path):
        self.name = path.stem
        self.items = []
        self.uses = []
        self.notes = []
        for line in path.read_text().splitlines():
            w = line.split('#')[0].split()
            if not w:
                if line.startswith('# '):
                    self.notes.append(line[2:])
            elif w[0] == 'rom':
                self.start, self.end, self.packed = int(w[1], 16), int(w[2], 16), w[3] == 'mio0'
                self.binary = w[3] == 'bin'
            elif w[0] == 'base':
                self.base = int(w[1], 16)
            elif w[0] == 'uses':
                self.uses = w[1:]
            elif w[1] == 'tex':
                self.items.append(Item(int(w[0], 16), 'tex', w[5], w[2], int(w[3]), int(w[4])))
            else:
                self.items.append(Item(int(w[0], 16), w[1], w[2]))
        self.offsets = [i.off for i in self.items]

    def load(self, rom):
        block = rom[self.start:self.end]
        self.data = unpack_mio0(block)[0] if self.packed else block
        ends = self.offsets[1:] + [len(self.data)]
        for item, end in zip(self.items, ends):
            item.size = end - item.off
            rest = item.size % item.unit
            if item.size <= 0 or rest and (rest > 3 or any(self.data[end - rest:end]) or end % 4):
                raise SystemExit(f'{self.name}: {item.name} has {item.size:#x} bytes')
        if self.offsets[0] != 0:
            raise SystemExit(f'{self.name}: the first piece is not at 0')

    def find(self, addr):
        off = addr - self.base
        if 0 <= off < len(self.data):
            return self.items[bisect_right(self.offsets, off) - 1], off
        return None


def flags(value, table):
    out = [n for n, v in table if v and value & v == v]
    left = value
    for n, v in table:
        if n in out:
            left &= ~v
    if left:
        out.append(f'{left:#x}')
    return ' | '.join(out) if out else '0'


GEOMETRY = [('G_ZBUFFER', 1), ('G_TEXTURE_ENABLE', 2), ('G_SHADE', 4), ('G_SHADING_SMOOTH', 0x200), ('G_CULL_BOTH', 0x3000),
            ('G_CULL_FRONT', 0x1000), ('G_CULL_BACK', 0x2000), ('G_FOG', 0x10000), ('G_LIGHTING', 0x20000),
            ('G_TEXTURE_GEN', 0x40000), ('G_TEXTURE_GEN_LINEAR', 0x80000), ('G_LOD', 0x100000)]
# (shift, length): macro and names, high half and low half of the other modes
OTHER_H = {(20, 2): ('gsDPSetCycleType', ['G_CYC_1CYCLE', 'G_CYC_2CYCLE', 'G_CYC_COPY', 'G_CYC_FILL']),
           (19, 1): ('gsDPSetTexturePersp', ['G_TP_NONE', 'G_TP_PERSP']),
           (17, 2): ('gsDPSetTextureDetail', ['G_TD_CLAMP', 'G_TD_SHARPEN', 'G_TD_DETAIL']),
           (16, 1): ('gsDPSetTextureLOD', ['G_TL_TILE', 'G_TL_LOD']),
           (14, 2): ('gsDPSetTextureLUT', ['G_TT_NONE', None, 'G_TT_RGBA16', 'G_TT_IA16']),
           (12, 2): ('gsDPSetTextureFilter', ['G_TF_POINT', None, 'G_TF_BILERP', 'G_TF_AVERAGE']),
           (9, 3): ('gsDPSetTextureConvert', ['G_TC_CONV', None, None, None, None, 'G_TC_FILTCONV', 'G_TC_FILT']),
           (8, 1): ('gsDPSetCombineKey', ['G_CK_NONE', 'G_CK_KEY']),
           (23, 1): ('gsDPPipelineMode', ['G_PM_NPRIMITIVE', 'G_PM_1PRIMITIVE'])}
OTHER_L = {(0, 2): ('gsDPSetAlphaCompare', ['G_AC_NONE', 'G_AC_THRESHOLD', None, 'G_AC_DITHER']),
           (2, 1): ('gsDPSetDepthSource', ['G_ZS_PIXEL', 'G_ZS_PRIM'])}


def mode_names():
    """Words of every G_CC_ and G_RM_ pair of gbi.h, from the header itself."""
    work = ROOT / 'build/assets'
    work.mkdir(parents=True, exist_ok=True)
    inc = ROOT / 'tools/ultralib/include'
    cc = ['cc', '-w', '-D_LANGUAGE_C', '-D_FINALROM', '-nostdinc', f'-I{inc}', f'-I{inc}/PR']
    header = subprocess.run(cc + ['-E', '-dM', '-include', 'ultra64.h', '-x', 'c', '/dev/null'], check=True, capture_output=True, text=True).stdout
    modes = dict(re.findall(r'#\s*define\s+(G_CC_\w+)[ \t]+([^\n]+)', header))

    def complete(n):
        text = re.sub(r'/\*.*?\*/', '', modes[n]).strip()
        return complete(text) if text in modes else text.count(',') == 7

    combine = [n for n in sorted(modes) if complete(n)]
    render = sorted(dict.fromkeys(re.findall(r'#\s*define\s+(G_RM_\w+)\s', header)))
    first = [n for n in render if not n.endswith('2')]
    second = [n for n in render if n.endswith('2')] + [n for n in render if n in ('G_RM_NOOP',)]
    src = ['int printf(const char *, ...);', '#include <ultra64.h>', 'int main(void) {', 'static Gfx c[] = {']
    names = [(a, b) for a in combine for b in [a] + [x for x in combine if x != a]]
    src += [f'gsDPSetCombineMode({a}, {b}),' for a, b in names]
    src.append('};')
    src += ['int i;', f'for (i = 0; i < {len(names)}; i++) printf("%08x %08x\\n", (unsigned) c[i].words.w0, (unsigned) c[i].words.w1);']
    src += [f'printf("{n} %08x\\n", (unsigned) ({n}));' for n in first + second]
    src += ['return 0;', '}']
    (work / 'modes.c').write_text('\n'.join(src))
    subprocess.run(cc + ['-o', str(work / 'modes'), str(work / 'modes.c')], check=True)
    lines = subprocess.run([str(work / 'modes')], check=True, capture_output=True, text=True).stdout.splitlines()
    combined = {}
    for pair, line in zip(names, lines):
        combined.setdefault(tuple(int(x, 16) for x in line.split()), pair)
    value = {n: int(v, 16) for n, v in (line.split() for line in lines[len(names):])}
    rm = {}
    for a in first:
        for b in second:
            rm.setdefault(value[a] | value[b], (a, b))
    return combined, rm


class Writer:
    def __init__(self, assets):
        self.assets = assets
        self.by_name = {a.name: a for a in assets}
        self.cc, self.rm = mode_names()

    def pointer(self, asset, addr):
        """An address as an expression, and remember the symbol for the declarations."""
        for other in [asset] + [self.by_name[n] for n in asset.uses]:
            hit = other.find(addr)
            if hit:
                item, off = hit
                self.used[item.name] = item.ctype
                delta = off - item.off
                if delta == 0:
                    return item.name
                if delta % item.unit == 0:
                    return f'&{item.name}[{delta // item.unit}]'
                return f'(u8 *) {item.name} + {delta:#x}'
        return f'(void *) 0x{addr:08X}'

    def tile_flags(self, v):
        return ('G_TX_MIRROR' if v & 1 else 'G_TX_NOMIRROR') + (' | G_TX_CLAMP' if v & 2 else ' | G_TX_WRAP')

    def command(self, asset, words, i):
        """One macro: its text and the number of commands it stands for."""
        w0, w1 = words[i]
        op = w0 >> 24
        ptr = lambda: self.pointer(asset, w1)  # noqa: E731
        simple = {0xE6: 'gsDPLoadSync()', 0xE7: 'gsDPPipeSync()', 0xE8: 'gsDPTileSync()', 0xE9: 'gsDPFullSync()',
                  0xB8: 'gsSPEndDisplayList()', 0x00: 'gsSPNoOp()', 0xC0: 'gsDPNoOp()'}
        if op in simple and not w0 & 0xFFFFFF and not w1:
            return simple[op], 1
        if op == 0x04:
            return f'gsSPVertex({ptr()}, {w0 >> 9 & 0x7F}, {(w0 >> 16 & 255) // 5})', 1
        if op == 0xBF:
            return f'gsSP1Triangle({(w1 >> 16 & 255) // 5}, {(w1 >> 8 & 255) // 5}, {(w1 & 255) // 5}, 0)', 1
        if op == 0xB5:
            return f'gsSP1Quadrangle({(w1 >> 16 & 255) // 5}, {(w1 >> 8 & 255) // 5}, {(w1 & 255) // 5}, {(w1 >> 24) // 5}, 0)', 1
        if op == 0x06:
            return ('gsSPBranchList' if w0 >> 16 & 1 else 'gsSPDisplayList') + f'({ptr()})', 1
        if op == 0x01:
            p = w0 >> 16 & 255
            f = ('G_MTX_PROJECTION' if p & 1 else 'G_MTX_MODELVIEW') + (' | G_MTX_LOAD' if p & 2 else ' | G_MTX_MUL') \
                + (' | G_MTX_PUSH' if p & 4 else ' | G_MTX_NOPUSH')
            return f'gsSPMatrix({ptr()}, {f})', 1
        if op == 0x03:
            index = w0 >> 16 & 255
            if index == 0x80 and w0 & 0xFFFF == 16:
                return f'gsSPViewport({ptr()})', 1
            if w0 & 0xFFFF == 16 and index >= 0x86:
                return f'gsSPLight({ptr()}, {(index - 0x86) // 2 + 1})', 1
        if op == 0xBD and w1 == 0 and w0 == 0xBD000000:
            return 'gsSPPopMatrix(G_MTX_MODELVIEW)', 1
        if op == 0xBE and w0 & 0xFFFFFF == 0:
            return f'gsSPCullDisplayList(0, {w1 // 40 - 1})', 1
        if op in (0xB6, 0xB7) and w0 & 0xFFFFFF == 0:
            return ('gsSPClearGeometryMode' if op == 0xB6 else 'gsSPSetGeometryMode') + f'({flags(w1, GEOMETRY)})', 1
        if op == 0xBB and w0 & 0xFFC000 == 0:
            tile = w0 >> 8 & 7
            return (f'gsSPTexture({w1 >> 16:#06x}, {w1 & 0xFFFF:#06x}, {w0 >> 11 & 7}, '
                    f'{"G_TX_RENDERTILE" if tile == 0 else tile}, {"G_ON" if w0 & 255 == 1 else "G_OFF" if w0 & 255 == 0 else w0 & 255})'), 1
        if op in (0xB9, 0xBA):
            shift, length = w0 >> 8 & 255, w0 & 255
            table = OTHER_L if op == 0xB9 else OTHER_H
            if (shift, length) in table:
                macro, names = table[shift, length]
                v = w1 >> shift
                if w1 == v << shift and v < len(names) and names[v]:
                    return f'{macro}({names[v]})', 1
            if op == 0xB9 and (shift, length) == (3, 29) and w1 in self.rm:
                return 'gsDPSetRenderMode({}, {})'.format(*self.rm[w1]), 1
            return f'gsSPSetOtherMode({"G_SETOTHERMODE_L" if op == 0xB9 else "G_SETOTHERMODE_H"}, {shift}, {length}, {w1:#010x})', 1
        if op == 0xBC:
            index, offset = w0 & 255, w0 >> 8 & 0xFFFF
            if index == 2 and offset == 0 and w1 >> 16 == 0x8000 and w1 & 0x1F == 0:
                return f'gsSPNumLights(NUMLIGHTS_{(w1 & 0xFFFF) // 32 - 1})', 1
            if index == 6:
                return f'gsSPSegment({offset // 4}, {w1:#x})', 1
            if index == 8 and offset == 0:
                fm, fo = w1 >> 16, w1 & 0xFFFF
                return f'gsMoveWd(G_MW_FOG, G_MWO_FOG, ({fm:#06x} << 16) | {fo:#06x})', 1
            return f'gsMoveWd({index:#x}, {offset:#x}, {w1:#x})', 1
        if op == 0xFC and (w0, w1) in self.cc:
            return 'gsDPSetCombineMode({}, {})'.format(*self.cc[w0, w1]), 1
        if op == 0xFD:
            got = self.block(asset, words, i)
            if got:
                return got
            return f'gsDPSetTextureImage({FMT[w0 >> 21 & 7]}, {SIZ[w0 >> 19 & 3]}, {(w0 & 0xFFF) + 1}, {ptr()})', 1
        if op == 0xF5 and w0 >> 21 & 7 < 5:
            tile = w1 >> 24 & 7
            name = {0: 'G_TX_RENDERTILE', 7: 'G_TX_LOADTILE'}.get(tile, tile)
            return (f'gsDPSetTile({FMT[w0 >> 21 & 7]}, {SIZ[w0 >> 19 & 3]}, {w0 >> 9 & 0x1FF}, {w0 & 0x1FF:#x}, {name}, {w1 >> 20 & 15}, '
                    f'{self.tile_flags(w1 >> 18 & 3)}, {w1 >> 14 & 15}, {w1 >> 10 & 15}, {self.tile_flags(w1 >> 8 & 3)}, {w1 >> 4 & 15}, {w1 & 15})'), 1
        if op in (0xF2, 0xF4):
            tile = w1 >> 24 & 7
            name = {0: 'G_TX_RENDERTILE', 7: 'G_TX_LOADTILE'}.get(tile, tile)
            args = ', '.join(self.quarter(v) for v in (w0 >> 12 & 0xFFF, w0 & 0xFFF, w1 >> 12 & 0xFFF, w1 & 0xFFF))
            return f'{"gsDPSetTileSize" if op == 0xF2 else "gsDPLoadTile"}({name}, {args})', 1
        if op == 0xF3:
            return (f'gsDPLoadBlock({"G_TX_LOADTILE" if w1 >> 24 & 7 == 7 else w1 >> 24 & 7}, {w0 >> 12 & 0xFFF}, {w0 & 0xFFF}, '
                    f'{w1 >> 12 & 0xFFF}, {w1 & 0xFFF:#x})'), 1
        if op == 0xF0 and w0 & 0xFFFFFF == 0:
            return f'gsDPLoadTLUTCmd({"G_TX_LOADTILE" if w1 >> 24 & 7 == 7 else w1 >> 24 & 7}, {w1 >> 14 & 0x3FF})', 1
        colour = f'{w1 >> 24}, {w1 >> 16 & 255}, {w1 >> 8 & 255}, {w1 & 255}'
        if op == 0xFA:
            return f'gsDPSetPrimColor({w0 >> 8 & 255}, {w0 & 255}, {colour})', 1
        if op in (0xFB, 0xF8, 0xF9) and w0 & 0xFFFFFF == 0:
            return {0xFB: 'gsDPSetEnvColor', 0xF8: 'gsDPSetFogColor', 0xF9: 'gsDPSetBlendColor'}[op] + f'({colour})', 1
        if op == 0xF7 and w0 & 0xFFFFFF == 0:
            return f'gsDPSetFillColor({w1:#010x})', 1
        if op == 0xF6:
            v = (w1 >> 14 & 0x3FF, w1 >> 2 & 0x3FF, w0 >> 14 & 0x3FF, w0 >> 2 & 0x3FF)
            return 'gsDPFillRectangle({}, {}, {}, {})'.format(*v), 1
        if op == 0xFE and w0 & 0xFFFFFF == 0:
            return f'gsDPSetDepthImage({ptr()})', 1
        if op == 0xFF:
            return f'gsDPSetColorImage({FMT[w0 >> 21 & 7]}, {SIZ[w0 >> 19 & 3]}, {(w0 & 0xFFF) + 1}, {ptr()})', 1
        if op == 0xEE and w0 & 0xFFFFFF == 0:
            return f'gsDPSetPrimDepth({w1 >> 16}, {w1 & 0xFFFF})', 1
        if op == 0xED and not w0 & 0x003003 and not w1 & 0x003003:
            return (f'gsDPSetScissor({["G_SC_NON_INTERLACE", "?", "G_SC_EVEN_INTERLACE", "G_SC_ODD_INTERLACE"][w1 >> 24 & 3]}, '
                    f'{w0 >> 14 & 0x3FF}, {w0 >> 2 & 0x3FF}, {w1 >> 14 & 0x3FF}, {w1 >> 2 & 0x3FF})'), 1
        if op in (0xE4, 0xE5) and i + 2 < len(words) and words[i + 1][0] == 0xB3000000 and words[i + 2][0] == 0xB2000000:
            s, d = words[i + 1][1], words[i + 2][1]
            tile = w1 >> 24 & 7
            args = ', '.join(self.quarter(v) for v in (w1 >> 12 & 0xFFF, w1 & 0xFFF, w0 >> 12 & 0xFFF, w0 & 0xFFF))
            return (f'gsSPTextureRectangle{"Flip" if op == 0xE5 else ""}({args}, {"G_TX_RENDERTILE" if tile == 0 else tile}, '
                    f'{s >> 16:#x}, {s & 0xFFFF:#x}, {d >> 16:#x}, {d & 0xFFFF:#x})'), 3
        return f'{{ {{ 0x{w0:08X}, 0x{w1:08X} }} }}', 1

    @staticmethod
    def quarter(v):
        return f'{v >> 2} << 2' if v and v % 4 == 0 else str(v)

    def block(self, asset, words, i):
        """gsDPLoadTLUT_pal16, _pal256 and gsDPLoadTextureBlock, where the commands are just what they make."""
        w = words[i:i + 7]
        if len(w) < 6:
            return None
        addr = w[0][1]
        if w[0][0] == 0xFD100000 and w[1] == (0xE8000000, 0) and w[3] == (0xE6000000, 0) and w[5] == (0xE7000000, 0) \
                and w[2][1] == 0x07000000 and w[2][0] >> 9 == 0xF5000000 >> 9:
            tmem = w[2][0] & 0x1FF
            if w[4] == (0xF0000000, 0x0703C000) and tmem >= 256 and tmem % 16 == 0:
                return f'gsDPLoadTLUT_pal16({(tmem - 256) // 16}, {self.pointer(asset, addr)})', 6
            if w[4] == (0xF0000000, 0x073FC000) and tmem == 256:
                return f'gsDPLoadTLUT_pal256({self.pointer(asset, addr)})', 6
        if len(w) < 7 or [x[0] >> 24 for x in w] != [0xFD, 0xF5, 0xE6, 0xF3, 0xE7, 0xF5, 0xF2]:
            return None
        fmt, siz = w[5][0] >> 21 & 7, w[5][0] >> 19 & 3
        t = w[5][1]
        if fmt > 4 or w[6][0] != 0xF2000000 or t >> 24 or w[6][1] >> 24 or w[6][1] & 0x003003:
            return None
        width, height = (w[6][1] >> 14 & 0x3FF) + 1, (w[6][1] >> 2 & 0x3FF) + 1
        load = 2 if siz < 3 else 3
        line = [((width >> 1) + 7) >> 3, (width + 7) >> 3, (width * 2 + 7) >> 3, (width * 2 + 7) >> 3][siz]
        texels = [(width * height + 3) >> 2, (width * height + 1) >> 1, width * height, width * height][siz] - 1
        row = [width // 16, width // 8, width * 2 // 8, width * 4 // 8][siz] or 1
        dxt = (2048 + row - 1) // row
        want = [(0xFD000000 | fmt << 21 | load << 19, addr), (0xF5000000 | fmt << 21 | load << 19, 0x07000000 | t & 0x0FFFFF),
                (0xE6000000, 0), (0xF3000000, 0x07000000 | min(texels, 2047) << 12 | dxt), (0xE7000000, 0),
                (0xF5000000 | fmt << 21 | siz << 19 | line << 9, t), w[6]]
        if w != want:
            return None
        cm = (f'{t >> 20 & 15}, {self.tile_flags(t >> 8 & 3)}, {self.tile_flags(t >> 18 & 3)}, '
              f'{t >> 4 & 15}, {t >> 14 & 15}, {t & 15}, {t >> 10 & 15}')
        if siz == 0:
            return f'gsDPLoadTextureBlock_4b({self.pointer(asset, addr)}, {FMT[fmt]}, {width}, {height}, {cm})', 7
        return f'gsDPLoadTextureBlock({self.pointer(asset, addr)}, {FMT[fmt]}, {SIZ[siz]}, {width}, {height}, {cm})', 7

    def body(self, asset, item):
        d = asset.data[item.off:item.off + item.size // item.unit * item.unit]    # less than 4 bytes more: alignment
        kind = item.kind
        if kind == 'gfx':
            words = list(zip(*[iter(struct.unpack(f'>{len(d) // 4}I', d))] * 2))
            i = 0
            while i < len(words):
                text, n = self.command(asset, words, i)
                yield text + ','
                i += n
        elif kind == 'vtx':
            for x, y, z, f, s, t, r, g, b, a in struct.iter_unpack('>6h4B', d):
                yield f'{{ {{ {{ {x}, {y}, {z} }}, {f}, {{ {s}, {t} }}, {{ {r}, {g}, {b}, {a} }} }} }},'
        elif kind == 'light':
            for v in struct.iter_unpack('>8B3b5B', d):
                yield '{{ {{ {{ {}, {}, {} }}, {}, {{ {}, {}, {} }}, {}, {{ {}, {}, {} }}, {} }} }},'.format(*v[:12])
        elif kind == 'ambient':
            for v in struct.iter_unpack('>8B', d):
                yield '{{ {{ {{ {}, {}, {} }}, {}, {{ {}, {}, {} }}, {} }} }},'.format(*v)
        elif kind == 'lights1':
            for v in struct.iter_unpack('>16B3b5B', d):
                yield ('{{ {{ {{ {{ {}, {}, {} }}, {}, {{ {}, {}, {} }}, {} }} }}, '
                       '{{ {{ {{ {{ {}, {}, {} }}, {}, {{ {}, {}, {} }}, {}, {{ {}, {}, {} }}, {} }} }} }} }},').format(*v[:20])
        elif kind == 'viewport':
            for v in struct.iter_unpack('>8h', d):
                yield '{{ {{ {{ {}, {}, {}, {} }}, {{ {}, {}, {}, {} }} }} }},'.format(*v)
        elif kind == 'mtx':
            for v in struct.iter_unpack('>16I', d):
                yield '{ {'
                for r in range(0, 16, 4):
                    yield '    { ' + ', '.join(f'0x{x:08X}' for x in v[r:r + 4]) + ' },'
                yield '} },'
        elif kind in RECORDS:
            for v in struct.iter_unpack(RECORDS[kind][1], d):
                text = [repr32(x) if isinstance(x, float) else str(x) for x in v]
                parts = []
                for n in RECORDS[kind][2]:
                    parts.append(', '.join(text[:n or None]) if n < 2 else '{ ' + ', '.join(text[:n]) + ' }')
                    text = text[n:] if n else []
                yield '{ ' + ', '.join(parts) + ' },'
        elif kind == 'ptr':
            for v, in struct.iter_unpack('>I', d):
                text = self.pointer(asset, v)
                yield (f'0x{v:08X},' if text.startswith('(void') else f'(u32) {text},')
        elif kind == 'f32':
            v = [x for x, in struct.iter_unpack('>f', d)]
            for r in range(0, len(v), 8):
                yield ', '.join(repr32(x) for x in v[r:r + 8]) + ','
        else:
            code = {'u8': 'B', 's8': 'b', 'u16': 'H', 's16': 'h', 'u32': 'I', 's32': 'i'}[item.ctype]
            v = [x for x, in struct.iter_unpack('>' + code, d)]
            per = {1: 16, 2: 16, 4: 8}[item.unit]
            if kind == 'tex' and item.width:
                row = item.width * int(re.sub(r'\D', '', item.fmt)) // 8 // item.unit
                per = row if 0 < row <= 32 else next((row // k for k in range(2, 33) if row % k == 0 and row // k <= 32), per)
            style = '0x{:0%dX}' % (item.unit * 2) if code in 'BHI' else '{}'
            for r in range(0, len(v), per):
                yield ', '.join(style.format(x) for x in v[r:r + per]) + ','

    def write(self, asset):
        self.used = {}
        parts = []
        for item in asset.items:
            count = item.size // item.unit
            lines = '\n'.join('    ' + line for line in self.body(asset, item))
            note = ''
            if item.kind == 'tex':
                note = f'/* {item.fmt}, {item.width} by {item.height} */\n' if item.width else f'/* {item.fmt} */\n'
            parts.append(f'{note}{item.ctype} {item.name}[{count}] = {{ /* 0x{asset.base + item.off:08X} */\n{lines}\n}};\n')
        head = [f'/* Written by tools/assetgen.py from the ROM and assetdefs/{asset.name}.txt. Do not edit. */']
        head += [f'/* {n} */' for n in asset.notes]
        head += ['#include <ultra64.h>', '#include "assetgfx.h"', '#include "assetdata.h"', '']
        head += [f'extern {t} {n}[];' for n, t in self.used.items()]
        text = '\n'.join(head) + '\n\n' + '\n'.join(parts)
        (OUT / (asset.name + '.c')).write_text(text)
        (OUT / (asset.name + '.base')).write_text(f'0x{asset.base:08X}')
        (OUT / (asset.name + '.size')).write_text(str(len(asset.data)))


def repr32(x):
    for digits in range(1, 10):
        text = f'{x:.{digits}g}'
        if struct.pack('>f', float(text)) == struct.pack('>f', x):
            return text + ('' if '.' in text or 'e' in text else '.0')
    return repr(x)


def assets():
    out = [Asset(p) for p in sorted(DEFS.glob('*.txt'))]
    return sorted(out, key=lambda a: a.start)


def main():
    todo = assets()
    action = sys.argv[1]
    if action == 'names':
        print(' '.join(a.name for a in todo if not a.binary))
        return
    rom = (ROOT / 'waverace.rev1.z64').read_bytes()
    if action == 'c':
        OUT.mkdir(parents=True, exist_ok=True)
        for a in todo:
            a.load(rom)
        source = [a for a in todo if not a.binary]
        writer = Writer(source)
        for a in source:
            writer.write(a)
        names = {}
        for a in todo:
            for item in a.items:
                if item.name in names:
                    raise SystemExit(f'{item.name} is in {names[item.name]} and {a.name}')
                names[item.name] = a.name
        (OUT / 'symbols.ld').write_text(''.join(
            f'PROVIDE({i.name} = 0x{a.base + i.off:08X});\n' for a in source for i in a.items) + ''.join(
            f'PROVIDE({a.name}_ROM_START = 0x{a.start:X});\nPROVIDE({a.name}_ROM_END = 0x{a.end:X});\n' for a in todo) + ''.join(
            f'PROVIDE({a.name}_END = 0x{a.base + len(a.data):08X});\n' for a in source))
        for old in OUT.glob('*.*'):
            if old.stem not in {a.name for a in source} | {'symbols'}:
                old.unlink()
    elif action == 'pack':
        start, end = REGIONS[sys.argv[2]]
        out = bytearray()
        for a in todo:
            if start <= a.start < end:
                if a.start != start + len(out):
                    raise SystemExit(f'{a.name} starts at {a.start:#x}, the file before it ends at {start + len(out):#x}')
                out += rom[a.start:a.end] if a.binary else (BUILD / (a.name + ('.mio0' if a.packed else '.bin'))).read_bytes()
                out += bytes(-len(out) % 16)
        if len(out) > end - start:
            raise SystemExit('the region is too long')
        out += bytes([0xFF]) * (end - start - len(out))
        Path(sys.argv[3]).write_bytes(out)
    elif action == 'check':
        bad = 0
        todo = [a for a in todo if not a.binary]
        for a in todo:
            a.load(rom)
            built = (BUILD / (a.name + '.bin')).read_bytes()
            if built != a.data:
                bad += 1
                at = next((i for i, (x, y) in enumerate(zip(built, a.data)) if x != y), min(len(built), len(a.data)))
                item, off = a.find(a.base + at)
                print(f'{a.name}: {len(built):#x} bytes for {len(a.data):#x}, first difference at {at:#x}, {item.kind} {item.name}+{off - item.off:#x}: '
                      f'{built[at & ~7:(at & ~7) + 8].hex()} for {a.data[at & ~7:(at & ~7) + 8].hex()}')
        print(f'{len(todo) - bad} of {len(todo)} asset files equal the ROM')
        sys.exit(bad != 0)


if __name__ == '__main__':
    main()
