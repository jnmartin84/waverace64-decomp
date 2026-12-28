#ifndef ASSETGFX_H
#define ASSETGFX_H

/* The static display list macros whose commands this game's microcode reads in its own way. Vertex indices are
   multiplied by 5, the vertex command holds the count in bits 9 to 15, and a quadrangle is one command.
   Every vertex, triangle and quadrangle command of the assets has this form. */

#undef gsSPVertex
#define gsSPVertex(v, n, v0) gsDma1p(G_VTX, v, ((n) << 9) | (sizeof(Vtx) * (n) - 1), (v0) * 5)

#undef gsSP1Triangle
#define gsSP1Triangle(v0, v1, v2, flag)                                                                \
    {{                                                                                                 \
        _SHIFTL(G_TRI1, 24, 8),                                                                        \
        _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) | _SHIFTL((v2) * 5, 0, 8)                   \
    }}

#undef gsSP1Quadrangle
#define gsSP1Quadrangle(v0, v1, v2, v3, flag)                                                          \
    {{                                                                                                 \
        _SHIFTL(G_LINE3D, 24, 8),                                                                      \
        _SHIFTL((v3) * 5, 24, 8) | _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) |                \
            _SHIFTL((v2) * 5, 0, 8)                                                                    \
    }}

/* the second and third command are G_RDPHALF_2 and the one after it, not G_RDPHALF_1 and G_RDPHALF_2 */
#undef gsSPTextureRectangle
#define gsSPTextureRectangle(xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                                   \
    {{ _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12),                           \
       _SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12) }},                             \
    {{ 0xB3000000, _SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16) }},                                          \
    {{ 0xB2000000, _SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16) }}

#undef gsSPTextureRectangleFlip
#define gsSPTextureRectangleFlip(xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                               \
    {{ _SHIFTL(G_TEXRECTFLIP, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12),                       \
       _SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12) }},                             \
    {{ 0xB3000000, _SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16) }},                                          \
    {{ 0xB2000000, _SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16) }}

#endif
