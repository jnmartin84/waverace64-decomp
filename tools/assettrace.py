#!/usr/bin/env python3
"""Trace the display lists of the asset files and report what they explain.

An asset file is one MIO0 block or one raw range of the ROM. Its display lists are found from their end command
backwards, checked command by command, and then run: vertex loads, texture loads, palettes, lights, matrices and calls
give the type and the size of the data they point to. Nothing here is guessed from the look of the data.

  assettrace.py                 one line for each file: size, bytes explained, address it was built for
  assettrace.py ROMOFFSET       the pieces of one file and the ranges nothing explains
"""
import re
import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FMT = ['RGBA', 'YUV', 'CI', 'IA', 'I']
SIZ = [4, 8, 16, 32]


def unpack_mio0(b):
    """Return the unpacked data and the length of the block."""
    n, c, u = struct.unpack('>3I', b[4:16])
    out = bytearray()
    word = count = 0
    layout = 16
    while len(out) < n:
        if not count:
            word = struct.unpack('>I', b[layout:layout + 4])[0]
            layout += 4
            count = 32
        if word >> 31:
            out.append(b[u])
            u += 1
        else:
            x = b[c] << 8 | b[c + 1]
            c += 2
            for _ in range((x >> 12) + 3):
                out.append(out[-(x & 0xFFF) - 1])
        word = word << 1 & 0xFFFFFFFF
        count -= 1
    return bytes(out), max(u, c)


def valid(w0, w1):
    """Is this a command of the Fast3D microcode with operands its macros can make?"""
    op = w0 >> 24
    if op == 0x04:
        n = w0 >> 9 & 0x7F
        return n and (w0 & 0x1FF) == n * 16 - 1 & 0x1FF and (w0 >> 16 & 255) % 5 == 0 and (1 <= w1 >> 24 <= 15 or w1 >> 24 == 0x80) and not w1 & 7
    if op in (0xBF, 0xB5):
        v = [w1 >> s & 255 for s in ((24, 16, 8, 0) if op == 0xB5 else (16, 8, 0))]
        return w0 & 0xFFFFFF == 0 and (op == 0xB5 or w1 >> 24 == 0) and all(x % 5 == 0 and x < 160 for x in v)
    if op == 0xBE:
        return w0 % 40 == 0xBE000000 % 40 and w1 % 40 == 0 and w1 <= 0x280
    if op == 0x06:
        return w0 & 0xFEFFFF == 0 and (1 <= w1 >> 24 <= 15 or w1 >> 24 == 0x80) and not w1 & 7
    if op == 0x01:
        return w0 & 0xFFFF == 0x40 and w0 >> 16 & 255 < 8 and not w1 & 7
    if op == 0x03:
        return w0 & 0xFFFF in (8, 16) and w0 >> 16 & 255 in range(0x80, 0xA0, 2) and not w1 & 7
    if op == 0xB8:
        return w0 == 0xB8000000 and w1 == 0
    if op in (0xB6, 0xB7):
        return w0 & 0xFFFFFF == 0
    if op in (0xB9, 0xBA):
        return w0 & 0xFF0000 == 0 and (w0 >> 8 & 255) + (w0 & 255) <= 32
    if op == 0xBB:
        return w0 & 0xFFC0FE == 0
    if op == 0xBC:
        return w0 & 1 == 0
    if op == 0xBD:
        return w0 == 0xBD000000 and w1 == 0
    if op == 0xE6 or op == 0xE7 or op == 0xE8 or op == 0xE9:
        return w0 & 0xFFFFFF == 0 and w1 == 0
    if op in (0xFD, 0xFF):
        return w0 & 0x07F000 == 0 and w0 >> 21 & 7 < 5 and (op == 0xFF and w1 >> 24 == 0 or 1 <= w1 >> 24 <= 15 or w1 >> 24 == 0x80)
    if op == 0xF5:
        return w0 >> 21 & 7 < 5 and w0 & 0x040000 == 0 and w1 >> 27 == 0
    if op == 0xF3:
        return w1 >> 27 == 0
    if op == 0xF0:
        return w0 == 0xF0000000 and w1 >> 27 == 0 and w1 & 0xFFF == 0
    if op in (0xF2, 0xF4):
        return w1 >> 27 == 0
    if op == 0xC0:
        return w0 == 0xC0000000 and w1 == 0
    if op in (0xF7, 0xF8, 0xF9, 0xFB, 0xFE, 0xEE, 0xB3, 0xB2, 0xB4):
        return w0 & 0xFFFFFF == 0
    if op == 0xED:
        return w1 >> 26 == 0
    if op == 0xF6:
        return w0 & 0x003003 == 0 and w1 & 0xFF003003 == 0
    if op in (0xE4, 0xE5):
        return w1 >> 27 == 0
    if op == 0xFA:
        return w0 & 0xFF0000 == 0
    return op == 0xFC


class File:
    def __init__(self, start, end, data, packed):
        self.start, self.end, self.data, self.packed = start, end, data, packed
        self.lists = []
        self.base = None
        self.items = {}      # offset -> (type, bytes, details)
        self.outside = Counter()
        self.clash = []

    def words(self, off):
        return struct.unpack_from('>2I', self.data, off)

    def find_lists(self):
        d = self.data
        end = 0
        pos = d.find(b'\xB8\0\0\0\0\0\0\0')
        while pos >= 0:
            if pos % 8 == 0:
                a = pos
                while a - 8 >= end and valid(*self.words(a - 8)) and self.words(a - 8)[0] != 0xB8000000:
                    a -= 8
                self.lists.append((a, pos + 8))
                end = pos + 8
                pos = d.find(b'\xB8\0\0\0\0\0\0\0', end)
            else:
                pos = d.find(b'\xB8\0\0\0\0\0\0\0', pos + 1)

    def refs(self):
        for a, b in self.lists:
            for o in range(a, b, 8):
                w0, w1 = self.words(o)
                if w0 >> 24 in (4, 6, 1, 3, 0xFD):
                    yield o, w0, w1

    def put(self, addr, kind, size, details=()):
        off = addr - self.base
        if not 0 <= off < len(self.data):
            self.outside[(kind, addr, size) + tuple(details)] += 1
            return
        if off + size > len(self.data):
            self.clash.append(f'{kind} at {off:#x} runs over the end')
            return
        old = self.items.get(off)
        if old and old[0] != kind:
            self.clash.append(f'{off:#x}: {old[0]} {old[1]:#x} and {kind} {size:#x}')
        if old is None or size > old[1] or size == old[1] and kind == 'tex' and old[2] and not old[2][2]:
            self.items[off] = (kind, size, tuple(details))

    def shown(self, load, tiles):
        """The tile in force when something is drawn, set before or after the load, gives format and width."""
        for t in tiles.values() if load else ():
            if t[3] == load[2] and t[2]:
                width = t[2] * 64 // SIZ[t[1]] if t[1] < 3 else t[2] * 4
                if load[1] * 8 % (SIZ[t[1]] * width) == 0:
                    self.put(load[0], 'tex', load[1], (FMT[t[0]], SIZ[t[1]], width))
                return

    def run(self):
        for a, b in self.lists:
            self.put(self.base + a, 'gfx', b - a)
            img = None
            tiles = {}
            load = None
            for o in range(a, b, 8):
                w0, w1 = self.words(o)
                op = w0 >> 24
                if op in (0xBF, 0xB5, 0xE4, 0xE5, 0xB8) and load:
                    self.shown(load, tiles)
                    load = None
                if op == 4:
                    self.put(w1, 'vtx', (w0 >> 9 & 0x7F) * 16)
                elif op == 1:
                    self.put(w1, 'mtx', 64)
                elif op == 3:
                    self.put(w1, 'light' if w0 >> 16 & 255 >= 0x86 else 'viewport', w0 & 0xFFFF)
                elif op == 0xFD:
                    img = (w1, w0 >> 21 & 7, w0 >> 19 & 3, (w0 & 0xFFF) + 1)
                elif op == 0xF5:
                    tiles[w1 >> 24 & 7] = (w0 >> 21 & 7, w0 >> 19 & 3, w0 >> 9 & 0x1FF, w0 & 0x1FF)
                elif op == 0xF3 and img:
                    self.shown(load, tiles)
                    size = ((w1 >> 12 & 0xFFF) + 1) * SIZ[img[2]] // 8
                    load = (img[0], size, tiles.get(w1 >> 24 & 7, (0, 0, 0, 0))[3])
                    self.put(img[0], 'tex', size, (FMT[img[1]], SIZ[img[2]], 0))
                    img = None
                elif op == 0xF4 and img:
                    rows = (w1 >> 2 & 0x3FF) + 1
                    self.put(img[0], 'tex', img[3] * SIZ[img[2]] // 8 * rows, (FMT[img[1]], SIZ[img[2]], img[3]))
                    img = None
                elif op == 0xF0 and img:
                    self.put(img[0], 'tlut', ((w1 >> 14 & 0x3FF) + 1) * 2)
                    img = None

    def find_base(self):
        """The base that puts most vertex loads on data that is no display list, with the vertices' zero flag word."""
        refs = [(w0, w1) for _, w0, w1 in self.refs() if w0 >> 24 == 4]
        votes = Counter(w1 >> 24 for w0, w1 in refs)
        self.votes = votes
        return votes

    def trim(self):
        """The last bytes of a vertex can look like a command. A list starts where the vertices a load names end."""
        ends = [(off, off + size) for off, (kind, size, _) in self.items.items() if kind == 'vtx']
        lists = []
        for a, b in self.lists:
            for start, end in ends:
                if start < a < end < b:
                    a = end
            lists.append((a, b))
        if lists != self.lists:
            self.lists, self.items, self.clash = lists, {}, []
            self.outside.clear()
            self.run()

    def explained(self):
        done = bytearray(len(self.data))
        for off, (_, size, _) in self.items.items():
            done[off:off + size] = b'\1' * size
        return done

    def gaps(self):
        done = self.explained()
        out = []
        i = 0
        while i < len(done):
            j = done.find(b'\1', i)
            if j < 0:
                j = len(done)
            if j > i:
                out.append((i, j))
            i = j
            while i < len(done) and done[i]:
                i += 1
        return out


def pieces():
    """Every record of the lists in main/4F850: ROM start -> (kind, offset in its segment)."""
    t = (ROOT / 'src/main/4F850.c').read_text()
    out = {}
    for m in re.finditer(r'\{ 0x([0-9A-F]+), 0x([0-9A-F]+), (ASSET_\w+), (\w+) \}', t):
        out.setdefault(int(m[1], 16), []).append((int(m[2], 16), m[3], int(m[4], 0)))
    return out


def files(rom):
    lists = pieces()
    out = []
    pos = 0
    while (pos := rom.find(b'MIO0', pos)) >= 0:
        data, length = unpack_mio0(rom[pos:pos + 0x40000])
        f = File(pos, (pos + length + 15) & ~15, data, True)
        f.uses = lists.get(pos, [])
        out.append(f)
        pos = f.end
    raw = [(0xF6090, 0x165C00, 'segment 1'), (0x165C00, 0x1AE660, 'key frames')]
    raw += [(s, u[0][0], 'course data') for s, u in lists.items() if u[0][1] == 'ASSET_COURSE_DATA']
    for s, e, what in raw:
        f = File(s, e, rom[s:e], False)
        f.uses = lists.get(s, [(e, what, 0)])
        out.append(f)
    return sorted(out, key=lambda f: f.start)


def base_of(f):
    kind, offset = f.uses[0][1:] if f.uses else ('none', 0)
    if kind == 'segment 1':
        return 0x01000000
    if kind == 'ASSET_COURSE_MODEL':
        return 0x0D000000
    if kind == 'ASSET_COURSE_MODEL_2':
        return 0x0E000000
    if kind == 'ASSET_9':
        return 0x8029A200
    if kind in ('ASSET_RIDER', 'ASSET_ANIMAL', 'ASSET_MENU_MODEL'):
        return 0x08000000
    return 0x08000000 + offset


def companions(all_files):
    """The second model file of each course model: the two stand in one array of main/4F850."""
    t = (ROOT / 'src/main/4F850.c').read_text()
    by_start = {f.start: f for f in all_files}
    out = {}
    for m in re.finditer(r'\{ 0x([0-9A-F]+), 0x[0-9A-F]+, ASSET_COURSE_MODEL, 0 \},\s*\{ 0x([0-9A-F]+), 0x[0-9A-F]+, ASSET_COURSE_MODEL_2', t):
        out[int(m[1], 16)] = by_start[int(m[2], 16)]
    return out


def load():
    rom = (ROOT / 'waverace.rev1.z64').read_bytes()
    out = files(rom)
    for f in out:
        f.find_lists()
        f.base = base_of(f)
        f.run()
        f.trim()
    second = companions(out)
    segment1 = next(f for f in out if f.start == 0xF6090)
    for f in out:
        for key in list(f.outside):
            kind, addr, size, *details = key
            other = {0x0E: second.get(f.start), 0x01: segment1}.get(addr >> 24)
            if other and other is not f and addr - other.base < len(other.data):
                other.put(addr, kind, size, details)
                del f.outside[key]
    return out


def main():
    all_files = load()
    if len(sys.argv) > 1:
        f = next(f for f in all_files if f.start == int(sys.argv[1], 16))
        for off in sorted(f.items):
            kind, size, details = f.items[off]
            print(f'{off:#08x} {size:#7x} {kind}', *details)
        print('not explained:')
        for a, b in f.gaps():
            print(f'  {a:#08x}-{b:#08x} {b - a:#x}  {f.data[a:a + 16].hex()}')
        print('outside:', len(f.outside))
        for k, n in sorted(f.outside.items(), key=lambda x: x[0][1])[:60]:
            print('  ', k[0], f'{k[1]:08X}', f'{k[2]:#x}', *k[3:], f'x{n}')
        print('\n'.join(f.clash[:40]))
        return
    total = known = 0
    for f in all_files:
        done = sum(f.explained())
        total += len(f.data)
        known += done
        kinds = Counter(k for k, _, _ in f.items.values())
        uses = ' '.join(sorted({f'{k[6:] if k.startswith("ASSET") else k}+{o:X}' for _, k, o in f.uses}))
        print(f'{f.start:06X} {len(f.data):7} {100 * done // len(f.data):3}% base {f.base:08X} {uses:24} '
              + ' '.join(f'{k} {n}' for k, n in kinds.items()) + f' | outside {len(f.outside)} clash {len(f.clash)}')
    print(f'{known} of {total} bytes explained, {100 * known / total:.1f}%')


if __name__ == '__main__':
    main()
