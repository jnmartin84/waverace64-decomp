#include "common.h"

/* This ROM's microcode takes the texture coordinates of a rectangle in commands 0xB3 and 0xB2. */
#define gSPTextureRectangleW(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); gImmp1(pkt, 0xB3, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, 0xB2, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }
extern Gfx segment1_dl_144F8[];
void Gfx_ClearScreen(Gfx **gfxPtr);
void Gfx_FillGradient(Gfx **gfxPtr, s32 topR, s32 topG, s32 topB, s32 bottomR, s32 bottomG, s32 bottomB);
void Gfx_NumberToText(s8 *text, s32 number);
void Gfx_NumberToPaddedText(s8 *text, s32 number, s32 width);
void Gfx_DrawSmallText(Gfx **gfxPtr, s32 x, s32 y, s8 *text);
void Gfx_DrawSmallNumber(Gfx **gfxPtr, s32 x, s32 y, s32 number);
void Gfx_DrawSmallPaddedNumber(Gfx **gfxPtr, s32 x, s32 y, s32 number, s32 width);

/* fill the picture with black; no code calls it */
void Gfx_ClearScreen(Gfx **gfxPtr) {
    Gfx *gfx = *gfxPtr;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetFillColor(gfx++, GPACK_RGBA5551(0, 0, 0, 1) << 16 | GPACK_RGBA5551(0, 0, 0, 1));
    gDPPipeSync(gfx++);
    gDPFillRectangle(gfx++, 0, 0, 319, 239);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    *gfxPtr = gfx;
}

/* fill the picture with a colour that changes from top to bottom, 0 to 255; no code calls it */
void Gfx_FillGradient(Gfx **gfxPtr, s32 topR, s32 topG, s32 topB, s32 bottomR, s32 bottomG, s32 bottomB) {
    Gfx *gfx = *gfxPtr;
    s32 i;
    s32 r;
    s32 g;
    s32 b;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    for (i = 0; i < 240; i++) {
        r = topR * (239 - i) / 239 + bottomR * i / 239;
        g = topG * (239 - i) / 239 + bottomG * i / 239;
        b = topB * (239 - i) / 239 + bottomB * i / 239;
        gDPPipeSync(gfx++);
        gDPSetFillColor(gfx++, GPACK_RGBA5551(r, g, b, 1) << 16 | GPACK_RGBA5551(r, g, b, 1));
        gDPFillRectangle(gfx++, 0, i, 319, i);
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    *gfxPtr = gfx;
}

/* write a number as decimal text */
void Gfx_NumberToText(s8 *text, s32 number) {
    s32 negative;
    s16 length;
    s16 i;
    s8 buf[16];

    length = 0;
    negative = 0;
    if (number < 0) {
        number = -number;
        negative = 1;
    }
    do {
        buf[length++] = number % 10 + '0';
        number /= 10;
    } while (number > 0);
    if (negative) {
        buf[length++] = '-';
    }
    for (i = 0; i < length; i++) {
        text[i] = buf[length - i - 1];
    }
    text[i] = 0;
}

/* the same, with spaces in front up to a width */
void Gfx_NumberToPaddedText(s8 *text, s32 number, s32 width) {
    s32 negative;
    s16 length;
    s16 i;
    s16 padding;
    s8 buf[12];

    length = 0;
    negative = 0;
    if (number < 0) {
        number = -number;
        negative = 1;
    }
    do {
        buf[length++] = number % 10 + '0';
        number /= 10;
    } while (number > 0);
    if (negative) {
        buf[length++] = '-';
    }
    if (length < width) {
        padding = width - length;
        for (i = 0; i < padding; i++) {
            buf[length++] = ' ';
        }
    }
    for (i = 0; i < length; i++) {
        text[i] = buf[length - i - 1];
    }
    text[i] = 0;
}

/* draw a text in small letters of 5 by 7 pixels: digits, capital letters and : - ( ) */
void Gfx_DrawSmallText(Gfx **gfxPtr, s32 x, s32 y, s8 *text) {
    Gfx *gfx = *gfxPtr;
    s32 i = 0;
    s32 v;
    s32 u;
    s8 letter;
    s32 index;
    s32 skip;
    s32 right;

    gSPDisplayList(gfx++, segment1_dl_144F8);
    while ((letter = text[i++]) != 0) {
        skip = 0;
        if ((letter >= '0') && (letter <= '9')) {
            u = (letter - '0') * 6;
            v = 0;
        } else if ((letter >= 'A') && (letter <= 'Z')) {
            index = letter - 'A';
            u = index % 10 * 6;
            v = index / 10 * 8 + 8;
        } else {
            switch (letter) {
            case ':':
                u = 0x24;
                v = 0x18;
                break;
            case '-':
                u = 0x2A;
                v = 0x18;
                break;
            case '(':
                u = 0x30;
                v = 0x18;
                break;
            case ')':
                u = 0x36;
                v = 0x18;
                break;
            default:
                skip = 1;
                break;
            }
        }
        if (skip == 0) {
            right = x + i * 6;
            gSPTextureRectangleW(gfx++, (right - 6) << 2, y << 2, (right - 1) << 2, (y + 7) << 2, G_TX_RENDERTILE, u << 5, v << 5, 1 << 10, 1 << 10);
        }
    }
    *gfxPtr = gfx;
}

/* draw a number in small letters; no code calls it */
void Gfx_DrawSmallNumber(Gfx **gfxPtr, s32 x, s32 y, s32 number) {
    s8 buf[64];

    Gfx_NumberToText(buf, number);
    Gfx_DrawSmallText(gfxPtr, x, y, buf);
}

/* draw a number in small letters with spaces in front up to a width; no code calls it */
void Gfx_DrawSmallPaddedNumber(Gfx **gfxPtr, s32 x, s32 y, s32 number, s32 width) {
    s8 buf[64];

    Gfx_NumberToPaddedText(buf, number, width);
    Gfx_DrawSmallText(gfxPtr, x, y, buf);
}
