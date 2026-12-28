#include "common.h"
#include "font.h"

/*
 * Text on the screen from fonts of single characters. The fonts, with the size of a character:
 *   0: 24 by 20, digits, capitals and signs        3: 12 by 16, coloured, digits and the signs of a time
 *   1: 8 by 8, the same                            4: 12 by 16, coloured, digits (the pictures of font 3)
 *   2: 16 by 12, the same and more signs           5: 16 by 20, coloured, digits and a slash
 * Font 6 has only widths here. Font_SetStyle chooses the colouring (include/font.h), then Font_DrawString,
 * Font_DrawTime and Font_DrawNumberRight draw. The menu texts that are whole pictures are drawn by
 * Menu_DrawTextImage (ovl_A95D0/B2510) and take their style from here too.
 */

/* The changing colour: four phases of period frames each, timer counts the frames of a phase. It
 * starts to count when a style that uses it is set for the first time (active), until Font_ResetPulse. */
struct FontPulse {
    /* 0x000 */ s16 active;
    /* 0x002 */ s16 phase;
    /* 0x004 */ s32 timer;
    /* 0x008 */ s32 period;
    /* 0x00C */ s16 r;
    /* 0x00E */ s16 g;
    /* 0x010 */ s16 b;
    /* 0x012 */ char pad12[2];
};                                                  /* size = 0x14 */
void Font_PulseRedWhite(void);
void Font_PulseBlackYellow(void);
void Font_PulseGreenWhite(void);
void Font_PulseBlackGreenYellow(void);
void Font_PulsePinkRed(void);
Gfx *Font_DrawTime(Gfx *gfx, u32 font, s32 milliseconds, s32 left, s32 y);
Gfx *Font_SetStyle(Gfx *gfx, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3);
Gfx *Font_DrawString(Gfx *gfx, s32 font, s8 *text, s32 left, s32 y);
struct FontCommand {
    /* 0x0 */ u32 w0;
    /* 0x4 */ u32 w1;
}; /* size = 0x8 */
struct FontVertex {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ u16 flag;
    /* 0x8 */ s16 s;
    /* 0xA */ s16 t;
    /* 0xC */ u8 r;
    /* 0xD */ u8 g;
    /* 0xE */ u8 b;
    /* 0xF */ u8 a;
}; /* size = 0x10 */
struct FontVertexView {
    /* 0x00 */ char pad0[0x40];
    /* 0x40 */ struct FontVertex vertices[1];
};
/* one display list command; the two stores have to be on one source line */
#define gB66E0(pkt, a, b) { struct FontCommand *_g = (pkt); _g->w0 = (a); _g->w1 = (u32) (b); }
extern struct FontVertexView *gMenuPool;
extern u8 gMenuPoolSeg[];

/* gSPScisTextureRectangle as libultra 2.0D has it: no s16 casts, one MIN for the clipped start */
#define gB66E0ScisTexRect(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) \
{ \
    Gfx *_g = (Gfx *)(pkt); \
    _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((xh), 0), 12, 12) | _SHIFTL(MAX((yh), 0), 0, 12)); \
    _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((xl), 0), 12, 12) | _SHIFTL(MAX((yl), 0), 0, 12)); \
    gImmp1(pkt, 0xB3, (_SHIFTL(((s) - MIN((((xl) * (dsdx)) >> 7), 0)), 16, 16) | _SHIFTL(((t) - MIN((((yl) * (dtdy)) >> 7), 0)), 0, 16))); \
    gImmp1(pkt, 0xB2, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); \
}
extern u8 font_0_0[][480];
extern u8 font_1_0[][64];
extern u8 font_2_0[][192];
extern u32 font_3_0[];
extern u32 font_5_0[];
Gfx *Font_DrawGlyph(Gfx *gfx, u32 font, u32 glyph, s32 x, s32 y, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3, f32 scale);
#define DIGIT(n) Font_DrawGlyph(gfx, font, n, x, y, gFontStyle, gFontCornerRed[0], gFontCornerGreen[0], gFontCornerBlue[0], gFontCornerRed[1], gFontCornerGreen[1], gFontCornerBlue[1], gFontCornerRed[2], gFontCornerGreen[2], gFontCornerBlue[2], gFontCornerRed[3], gFontCornerGreen[3], gFontCornerBlue[3], 1.0f)
extern Gfx segment1_dl_6F030[];
extern Gfx segment1_dl_6F0A8[];
extern u8 gIdentityMtxSeg[];
s32 Font_GetGlyph(s32 font, s8 c);

/* .data, 0x80226D70-0x80226E4F. First the widths of the characters of the seven alphabets; the first six
 * lengths are the limits Font_DrawGlyph tests. */
u8 gFontWidths0[40] = {
    14, 10, 13, 11, 15, 12, 12, 11, 13, 12,
    18, 13, 13, 16, 11, 12, 15, 16, 8, 10,
    15, 12, 24, 16, 17, 13, 17, 15, 12, 16,
    16, 17, 23, 16, 17, 15, 12, 9, 10, 6,
};
u8 gFontWidths1[42] = {
    6, 5, 6, 6, 6, 6, 6, 6, 6, 6, 8, 6, 6, 7,
    6, 6, 7, 7, 3, 5, 7, 5, 8, 7, 8, 6, 8, 7,
    5, 7, 7, 8, 8, 7, 8, 7, 6, 5, 5, 7, 7, 3,
};
u8 gFontWidths2[46] = {
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 12, 9, 9, 11, 7, 8,
    10, 11, 6, 7, 8, 8, 15, 11, 12, 9, 13, 10, 8, 10, 10, 12,
    15, 11, 11, 10, 10, 10, 5, 6, 10, 5, 1, 8, 8, 10,
};
u8 gFontWidths3[12] = { 12, 10, 12, 11, 12, 11, 11, 11, 12, 11, 5, 7 };
u8 gFontWidths4[10] = { 12, 10, 12, 11, 12, 11, 11, 10, 12, 11 };
u8 gFontWidths5[11] = { 16, 13, 16, 14, 16, 15, 15, 14, 15, 15, 13 };
u8 gFontWidths6[10] = { 1, 18, 30, 27, 30, 40, 40, 36, 29, 28 };
f32 gFontScale = 1.0f;                              /* scale of the text */
s16 gFontIsScaled = 0;                                 /* 1 if the text is scaled */
s32 gFontLastDrawn = 100;                               /* alphabet of the last character drawn */
struct FontPulse gFontPulseDefaults = { 0, 0, 0, 2, 0, 0, 0 }; /* first value of gFontPulse */
s8 gFontDigitShift[10] = { 0, 1, 1, 0, 0, 1, 1, 1, 0, 0 }; /* shift by digit, read by B1880 and overlay 1C2250 */

/* .bss, 0x80228A40-0x80228A8F */
s32 gFontNextVertex;                                     /* next free vertex of the text; main/4C750 clears it */
s32 gFontStyle;                                     /* style of Font_SetStyle: how the text is drawn */
s32 gFontCornerRed[4];                                  /* red of the four corners of a character */
s32 gFontCornerGreen[4];                                  /* green */
s32 gFontCornerBlue[4];                                  /* blue */
struct FontPulse gFontPulse;                     /* the changing colour of the text */

/* Draws one character, if any of it is on the screen. Only the style with a colour per corner draws it as
 * two triangles, which can be scaled; all others draw a plain rectangle. */
Gfx *Font_DrawGlyph(Gfx *gfx, u32 font, u32 glyph, s32 x, s32 y, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3, f32 scale) {
    u8 *tex;
    s32 visible;
    u32 w;
    s32 asRectangle;
    u32 h;
    s32 isColored;

    asRectangle = 1;
    if (style == FONT_STYLE_CORNERS) {
        asRectangle = 0;
    }
    switch (font) {
    case 0:
        if (glyph >= 0x28) {
            glyph = 0;
        }
        w = 24;
        h = 20;
        tex = font_0_0[glyph];
        isColored = 0;
        break;
    case 1:
        if (glyph >= 0x2A) {
            glyph = 0;
        }
        w = 8;
        h = 8;
        tex = font_1_0[glyph];
        isColored = 0;
        break;
    case 2:
        if (glyph >= 0x2E) {
            glyph = 0;
        }
        w = 16;
        h = 12;
        tex = font_2_0[glyph];
        isColored = 0;
        break;
    case 3:
        if (glyph >= 0xC) {
            glyph = 0;
        }
        w = 12;
        h = 16;
        tex = (u8 *) &font_3_0[glyph * 192];
        isColored = 1;
        break;
    case 4:
        if (glyph >= 0xA) {
            glyph = 0;
        }
        w = 12;
        h = 16;
        tex = (u8 *) &font_3_0[glyph * 192];
        isColored = 1;
        break;
    case 5:
        if (glyph >= 0xB) {
            glyph = 0;
        }
        w = 16;
        h = 20;
        tex = (u8 *) &font_5_0[glyph * 320];
        isColored = 1;
        break;
    }
    visible = 1;
    if (x >= 320) {
        visible = 0;
    } else if ((s32) (w * scale) + x < 0) {
        visible = 0;
    } else if (y >= 240) {
        visible = 0;
    } else if ((s32) (h * scale) + y < 0) {
        visible = 0;
    }
    if (visible == 0) {
        return gfx;
    }
    if (font != gFontLastDrawn) {
        gFontLastDrawn = font;
    }
    if (isColored == 0) {
        gDPLoadTextureBlock(gfx++, tex, G_IM_FMT_IA, G_IM_SIZ_8b, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    } else if (isColored == 1) {
        gDPLoadTextureBlock(gfx++, tex, G_IM_FMT_RGBA, G_IM_SIZ_32b, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    }
    if (asRectangle == 1) {
        gB66E0ScisTexRect(gfx++, x << 2, y << 2, ((s32) w + x) << 2, ((s32) h + y) << 2, 0, 0, 0, 1 << 10, 1 << 10);
    } else {
        gfx = (Gfx *) Font_DrawGlyphQuad((struct FontCommand *) gfx, w, h, x, y, r0, g0, b0, r1, g1, b1, r2, g2, b2, r3, g3, b3, scale);
    }
    return gfx;
}

/* Draws one character as two triangles with a colour in each corner: upper left, upper right, lower left,
 * lower right. There is room for 30 characters in a frame; later ones overwrite the last. */
struct FontCommand *Font_DrawGlyphQuad(struct FontCommand *gfx, u32 width, u32 height, s32 left, s32 top, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3, f32 scale) {
    s32 i;
    struct FontVertex *vtx;

    for (i = 0; i < 4; i++) {
        vtx = &gMenuPool->vertices[gFontNextVertex + i];
        if (i == 1 || i == 3) {
            vtx->x = (s32) (width * scale) + left - 1;
            vtx->s = (width * 2 + 1) << 5;
        } else {
            vtx->x = left;
            vtx->s = -0x20;
        }
        if (i == 2 || i == 3) {
            vtx->y = (s32) (height * scale) + top - 1;
            vtx->t = (height * 2) << 5;
        } else {
            vtx->y = top;
            vtx->t = -0x20;
        }
        vtx->z = 0;
        vtx->flag = 0;
        if (i == 0) {
            vtx->r = r0;
            vtx->g = g0;
            vtx->b = b0;
        } else if (i == 1) {
            vtx->r = r1;
            vtx->g = g1;
            vtx->b = b1;
        } else if (i == 2) {
            vtx->r = r2;
            vtx->g = g2;
            vtx->b = b2;
        } else {
            vtx->r = r3;
            vtx->g = g3;
            vtx->b = b3;
        }
        vtx->a = 0xFF;
    }
    gB66E0(gfx++, 0x0400083F, gFontNextVertex * 0x10 + 0x40 + gMenuPoolSeg);
    gB66E0(gfx++, 0xBF000000, 0xF05);
    gB66E0(gfx++, 0xBF000000, 0xA0F);
    gFontNextVertex += 4;
    if (gFontNextVertex >= 0x78) {
        gFontNextVertex = 0x74;
    }
    return gfx;
}

/* Sets the style and draws a time. */
Gfx *Font_DrawTimeStyled(Gfx *gfx, s32 font, s32 milliseconds, s32 x, s32 y, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3) {
    return Font_DrawTime(Font_SetStyle(gfx, style, r0, g0, b0, r1, g1, b1, r2, g2, b2, r3, g3, b3), font, milliseconds, x, y);
}

/* Draws a time given in milliseconds as one digit of minutes, two of seconds and three of thousandths,
 * with the signs for minutes and seconds between them. */
Gfx *Font_DrawTime(Gfx *gfx, u32 font, s32 milliseconds, s32 left, s32 y) {
    s32 x;
    s32 digitWidth;
    s32 minuteSign;
    s32 secondSign;
    s32 minuteSignWidth;
    s32 secondSignWidth;
    s32 min;
    s32 sec10;
    s32 sec1;
    s32 ms100;
    s32 ms10;
    s32 ms1;

    switch (font) {
    case 0:
        digitWidth = 0x18;
        minuteSign = 0x25;
        secondSign = 0x26;
        minuteSignWidth = gFontWidths0[0x25];
        secondSignWidth = gFontWidths0[0x26];
        break;
    case 1:
        digitWidth = 8;
        minuteSign = 0x25;
        secondSign = 0x26;
        minuteSignWidth = gFontWidths1[0x25];
        secondSignWidth = gFontWidths1[0x26];
        break;
    case 2:
        digitWidth = 10;
        minuteSign = 0x26;
        secondSign = 0x27;
        minuteSignWidth = gFontWidths2[0x26];
        secondSignWidth = gFontWidths2[0x27];
        break;
    case 3:
        digitWidth = 12;
        minuteSign = 10;
        secondSign = 11;
        minuteSignWidth = gFontWidths3[10];
        secondSignWidth = gFontWidths3[11];
        break;
    case 4:
        digitWidth = 12;
        minuteSign = 0;
        secondSign = 0;
        minuteSignWidth = gFontWidths4[0];
        secondSignWidth = gFontWidths4[0];
        break;
    case 5:
        digitWidth = 16;
        minuteSign = 0;
        secondSign = 0;
        minuteSignWidth = gFontWidths5[0];
        secondSignWidth = gFontWidths5[0];
        break;
    }
    x = left;
    min = milliseconds / 1000 / 60 % 10;
    gfx = DIGIT(min);
    x += digitWidth;
    gfx = DIGIT(minuteSign);
    x += minuteSignWidth;
    sec10 = milliseconds / 1000 % 60 / 10 % 10;
    gfx = DIGIT(sec10);
    x += digitWidth;
    sec1 = milliseconds / 1000 % 60 % 10;
    gfx = DIGIT(sec1);
    x += digitWidth;
    gfx = DIGIT(secondSign);
    x += secondSignWidth;
    ms100 = milliseconds % 1000 / 100 % 10;
    gfx = DIGIT(ms100);
    x += digitWidth;
    ms10 = milliseconds % 1000 / 10 % 10;
    gfx = DIGIT(ms10);
    x += digitWidth;
    ms1 = milliseconds % 1000 % 10;
    gfx = DIGIT(ms1);
    return gfx;
}

/* Sets the style and draws a text. */
Gfx *Font_DrawStringStyled(Gfx *gfx, s32 font, s8 *text, s32 x, s32 y, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3) {
    gFontScale = 1.0f;
    gfx = Font_SetStyle(gfx, style, r0, g0, b0, r1, g1, b1, r2, g2, b2, r3, g3, b3);
    gFontIsScaled = 0;
    return Font_DrawString(gfx, font, text, x, y);
}

/* Sets the style and draws a text in another size. Only FONT_STYLE_CORNERS changes the size of the
 * characters; the other styles change only the distance between them. */
Gfx *Font_DrawStringScaled(Gfx *gfx, s32 font, s8 *text, s32 x, s32 y, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3, f32 scale) {
    gFontScale = scale;
    gfx = Font_SetStyle(gfx, style, r0, g0, b0, r1, g1, b1, r2, g2, b2, r3, g3, b3);
    gFontIsScaled = 1;
    return Font_DrawString(gfx, font, text, x, y);
}

/* Sets the style (FontStyle) and the colours of the four corners for all text that follows, and the
 * drawing mode that goes with them. */
Gfx *Font_SetStyle(Gfx *gfx, s32 style, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, u8 r3, u8 g3, u8 b3) {
    gFontLastDrawn = 100;
    gFontStyle = style;
    gFontIsScaled = 0;
    gFontCornerRed[0] = r0; gFontCornerGreen[0] = g0; gFontCornerBlue[0] = b0; gFontCornerRed[1] = r1; gFontCornerGreen[1] = g1; gFontCornerBlue[1] = b1;
    gFontCornerRed[2] = r2; gFontCornerGreen[2] = g2; gFontCornerBlue[2] = b2;
    gFontCornerRed[3] = r3; gFontCornerGreen[3] = g3; gFontCornerBlue[3] = b3;
    switch (style) {
    case FONT_STYLE_FLAT:
        gSPDisplayList(gfx++, segment1_dl_6F030);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFDF2F9);
        gDPSetPrimColor(gfx++, 0, 0, r0, g0, b0, 255);
        break;
    case FONT_STYLE_CORNERS:
        gSPDisplayList(gfx++, segment1_dl_6F0A8);
        gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        break;
    case FONT_STYLE_PULSE_RED:
    case FONT_STYLE_PULSE_ORANGE:
    case FONT_STYLE_PULSE_LIME:
    case FONT_STYLE_PULSE_GREEN:
    case FONT_STYLE_PULSE_PINK:
    case FONT_STYLE_PULSE_PALE:
        gSPDisplayList(gfx++, segment1_dl_6F030);
        gDPSetCombine(gfx++, 0x119623, 0xFF2FFFFF);
        gFontPulse.active = 1;
        switch (style) {
        case FONT_STYLE_PULSE_RED:
            Font_PulseRedWhite();
            break;
        case FONT_STYLE_PULSE_ORANGE:
            Font_PulseBlackYellow();
            break;
        case FONT_STYLE_PULSE_LIME:
            Font_PulseGreenWhite();
            break;
        case FONT_STYLE_PULSE_GREEN:
            Font_PulseBlackGreenYellow();
            break;
        case FONT_STYLE_PULSE_PINK:
            Font_PulsePinkRed();
            break;
        case FONT_STYLE_PULSE_PALE:
            Font_PulsePaleGreen();
            break;
        }
        gDPSetPrimColor(gfx++, 0, 0, gFontPulse.r, gFontPulse.g, gFontPulse.b, 255);
        break;
    case FONT_STYLE_TINT:
        gSPDisplayList(gfx++, segment1_dl_6F030);
        gDPSetCombine(gfx++, 0x119623, 0xFF2FFFFF);
        gDPSetPrimColor(gfx++, 0, 0, r0, g0, b0, 255);
        break;
    case FONT_STYLE_ALPHA:
        gSPDisplayList(gfx++, segment1_dl_6F030);
        gDPSetCombine(gfx++, 0x119623, 0xFF2FFFFF);
        gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, r0);
        break;
    default:
        gSPDisplayList(gfx++, segment1_dl_6F030);
        break;
    }
    return gfx;
}

/* Draws a text in the style that is set. Each character takes the width its font gives it. */
Gfx *Font_DrawString(Gfx *gfx, s32 font, s8 *text, s32 left, s32 y) {
    s8 *c;
    s32 x;
    s32 pad;
    s32 glyph;
    s32 space;
    s32 width;

    c = text;
    x = left;
    while (1) {
        if (*c == 0) {
            break;
        }
        glyph = Font_GetGlyph(font, *c);
        switch (font) {
        case 0:
            width = gFontWidths0[glyph];
            space = 0x18;
            break;
        case 1:
            width = gFontWidths1[glyph];
            space = 8;
            break;
        case 2:
            width = gFontWidths2[glyph];
            space = 12;
            break;
        case 3:
            width = gFontWidths3[glyph];
            space = 12;
            break;
        case 4:
            width = gFontWidths4[glyph];
            space = 12;
            break;
        case 5:
            width = gFontWidths5[glyph];
            space = 16;
            break;
        case 6:
            width = gFontWidths6[glyph];
            space = 0x28;
            break;
        }
        if (glyph == FONT_GLYPH_SPACE) {
            if (gFontIsScaled != 0) {
                x = x + space * gFontScale;
            } else {
                x += space;
            }
        } else {
            gfx = Font_DrawGlyph(gfx, font, glyph, x, y, gFontStyle, gFontCornerRed[0], gFontCornerGreen[0], gFontCornerBlue[0], gFontCornerRed[1], gFontCornerGreen[1], gFontCornerBlue[1], gFontCornerRed[2], gFontCornerGreen[2], gFontCornerBlue[2], gFontCornerRed[3], gFontCornerGreen[3], gFontCornerBlue[3], (gFontIsScaled != 0) ? gFontScale : 1.0f);
            if (gFontIsScaled != 0) {
                x += (s32) (width * gFontScale);
            } else {
                x += width;
            }
        }
        c++;
    }
    return gfx;
}

/* The number of a character's picture in a font. The quotation mark ' stands for the sign of minutes, @
 * for that of seconds, | for the caret, < and > for arrows. A character the font does not have gives 0. */
s32 Font_GetGlyph(s32 font, s8 c) {
    s32 glyph;

    glyph = 0;
    if ((c >= '0') && (c <= '9')) {
        glyph = c - '0';
    } else if ((c >= 'A') && (c <= 'Z')) {
        if ((font == 0) || (font == 1) || (font == 2)) {
            glyph = c - 0x37;
        }
    } else if (c == '/') {
        switch (font) {
        case 5:
            glyph = 0xA;
            break;
        case 2:
            glyph = 0x28;
            break;
        }
    } else if (c == '-') {
        switch (font) {
        case 0:
        case 1:
            glyph = 0x24;
            break;
        case 2:
            glyph = 0x25;
            break;
        }
    } else if (c == '\'') {
        switch (font) {
        case 0:
        case 1:
            glyph = 0x25;
            break;
        case 2:
            glyph = 0x26;
            break;
        case 3:
            glyph = 0xA;
            break;
        }
    } else if (c == '@') {
        switch (font) {
        case 0:
        case 1:
            glyph = 0x26;
            break;
        case 2:
            glyph = 0x27;
            break;
        case 3:
            glyph = 0xB;
            break;
        }
    } else if (c == '&') {
        if (font == 2) {
            glyph = 0x24;
        }
    } else if (c == '.') {
        switch (font) {
        case 0:
            glyph = 0x27;
            break;
        case 2:
            glyph = 0x29;
            break;
        case 1:
            glyph = 0x29;
            break;
        }
    } else if (c == '|') {
        if (font == 2) {
            glyph = 0x2A;
        }
    } else if (c == '<') {
        if (font == 2) {
            glyph = 0x2B;
        }
    } else if (c == '>') {
        if (font == 2) {
            glyph = 0x2C;
        }
    } else if (c == '\n') {
        if (font == 1) {
            glyph = 0x28;
        }
    } else if (c == '+') {
        if (font == 2) {
            glyph = 0x2D;
        }
    } else if (c == ' ') {
        glyph = FONT_GLYPH_SPACE;
    }
    return glyph;
}

/* The colour of FONT_STYLE_PULSE_RED at this moment: red, yellow, white, yellow. */
void Font_PulseRedWhite(void) {
    switch (gFontPulse.phase) {                      /* irregular */
    case 0:
        gFontPulse.r = 0xFF;
        gFontPulse.g = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0;
        return;
    case 1:
        gFontPulse.r = 0xFF;
        gFontPulse.g = 0xFF;
        gFontPulse.b = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        return;
    case 2:
        gFontPulse.r = 0xFF;
        gFontPulse.g = 0xFF;
        gFontPulse.b = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        return;
    case 3:
        gFontPulse.r = 0xFF;
        gFontPulse.g = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0;
        return;
    }
}

/* The colour of FONT_STYLE_PULSE_ORANGE at this moment: black, red, yellow, red. */
void Font_PulseBlackYellow(void) {
    switch (gFontPulse.phase) {                      /* irregular */
    case 0:
        gFontPulse.r = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.g = 0;
        gFontPulse.b = 0;
        return;
    case 1:
        gFontPulse.r = 0xFF;
        gFontPulse.g = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0;
        return;
    case 2:
        gFontPulse.r = 0xFF;
        gFontPulse.g = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0;
        return;
    case 3:
        gFontPulse.r = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.g = 0;
        gFontPulse.b = 0;
        return;
    }
}

/* The colour of FONT_STYLE_PULSE_LIME at this moment: green, yellow, white, yellow. */
void Font_PulseGreenWhite(void) {
    switch (gFontPulse.phase) {                      /* irregular */
    case 0:
        gFontPulse.r = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.g = 0xFF;
        gFontPulse.b = 0;
        return;
    case 1:
        gFontPulse.r = 0xFF;
        gFontPulse.g = 0xFF;
        gFontPulse.b = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        return;
    case 2:
        gFontPulse.r = 0xFF;
        gFontPulse.g = 0xFF;
        gFontPulse.b = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        return;
    case 3:
        gFontPulse.r = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.g = 0xFF;
        gFontPulse.b = 0;
        return;
    }
}

/* The colour of FONT_STYLE_PULSE_GREEN at this moment: black, green, yellow, green. */
void Font_PulseBlackGreenYellow(void) {
    switch (gFontPulse.phase) {                      /* irregular */
    case 0:
        gFontPulse.r = 0;
        gFontPulse.g = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0;
        return;
    case 1:
        gFontPulse.r = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.g = 0xFF;
        gFontPulse.b = 0;
        return;
    case 2:
        gFontPulse.r = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.g = 0xFF;
        gFontPulse.b = 0;
        return;
    case 3:
        gFontPulse.r = 0;
        gFontPulse.g = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0;
        return;
    }
}

/* The colour of FONT_STYLE_PULSE_PINK at this moment: pink, magenta, red, magenta. */
void Font_PulsePinkRed(void) {
    switch (gFontPulse.phase) {                      /* irregular */
    case 0:
        gFontPulse.r = 0xFF;
        gFontPulse.g = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 128.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0xFF;
        return;
    case 1:
        gFontPulse.r = 0xFF;
        gFontPulse.g = 0;
        gFontPulse.b = (s16) (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 255.0f) / (f32) gFontPulse.period);
        return;
    case 2:
        gFontPulse.r = 0xFF;
        gFontPulse.g = 0;
        gFontPulse.b = (s16) (u32) (((f32) gFontPulse.timer * 255.0f) / (f32) gFontPulse.period);
        return;
    case 3:
        gFontPulse.r = 0xFF;
        gFontPulse.g = (s16) (u32) (((f32) gFontPulse.timer * 128.0f) / (f32) gFontPulse.period);
        gFontPulse.b = 0xFF;
        return;
    }
}

/* The colour of FONT_STYLE_PULSE_PALE at this moment: pale green, white and back, twice in the four
 * phases. */
void Font_PulsePaleGreen(void) {
    switch (gFontPulse.phase) {
    case 0:
    case 2:
        gFontPulse.r = (u32) (((f32) gFontPulse.timer * 127.0f) / (f32) gFontPulse.period) + 0x80;
        gFontPulse.g = 0xFF;
        gFontPulse.b = (u32) (((f32) gFontPulse.timer * 127.0f) / (f32) gFontPulse.period) + 0x80;
        break;
    case 1:
    case 3:
        gFontPulse.r = (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 127.0f) / (f32) gFontPulse.period) + 0x80;
        gFontPulse.g = 0xFF;
        gFontPulse.b = (u32) (((f32) (gFontPulse.period - gFontPulse.timer) * 127.0f) / (f32) gFontPulse.period) + 0x80;
        break;
    }
}

/* Sets the changing colour back to its start. */
void Font_ResetPulse(void) {
    gFontPulse = gFontPulseDefaults;
}

/* Moves the changing colour on by one frame, once a style has used it. */
void Font_StepPulse(void) {
    if (gFontPulse.active != 0) {
        gFontPulse.timer++;
        if (gFontPulse.timer >= gFontPulse.period) {
            gFontPulse.timer = 0;
            gFontPulse.phase++;
            if (gFontPulse.phase == 4) {
                gFontPulse.phase = 0;
            }
        }
    }
}

/* Draws a number of up to three digits so that its last digit stands at x. */
Gfx *Font_DrawNumberRight(Gfx *gfx, s32 font, s32 number, s32 x, s32 y) {
    s32 i;
    s32 j;
    s32 digits[3];
    s32 hasMore;
    s32 shift;
    s32 rest;
    u8 *widths;
    char buf[12];

    if (font == 0) {
        widths = gFontWidths0;
    } else if (font == 2) {
        widths = gFontWidths2;
    } else {
        widths = gFontWidths1;
    }
    sprintf(buf, "%d", number);
    rest = number;
    for (i = 0; i < 3; i++) {
        digits[i] = rest % 10;
        rest /= 10;
    }
    shift = 0;
    for (i = 1; i < 3; i++) {
        if (digits[i] != 0) {
            shift -= widths[digits[i]];
        } else {
            hasMore = 0;
            for (j = i + 1; j < 3; j++) {
                if (digits[j] != 0) {
                    hasMore = 1;
                    break;
                }
            }
            if (hasMore == 0) {
                break;
            }
            if (i) {}
            shift -= widths[digits[i]];
        }
    }
    return Font_DrawString(gfx, font, (s8 *) buf, x + shift, y);
}
