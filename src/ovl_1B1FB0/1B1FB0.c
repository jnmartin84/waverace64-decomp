/* The Controller Pak menu that is shown at start-up (game states 5 and 6): a list of the 16 notes of the
 * pak, the number of free pages, and the buttons ERASE and END. It is drawn in high resolution, 640 by 480. */
#include "common.h"

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

struct S_801CB418_rec { /* 0x00 */ u32 unk0; /* 0x04 */ s32 unk4; /* 0x08 */ u16 unk8; /* 0x0A */ s8 unkA; /* 0x0B */ s8 unkB[3]; /* 0x0E */ s8 unkE[0x12]; };

#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2

#define gTexRectWord_(pkt, xl, yl, xh, yh, tile) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); }
extern u8 pak_glyph_0[];
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void PakMenu_Leave(void);
Gfx *PakMenu_ClearScreens(Gfx *gfx);
Gfx *PakMenu_DrawFileList(Gfx *gfx);
Gfx *PakMenu_DrawMessage(Gfx *gfx);
Gfx *PakMenu_DrawFreePages(Gfx *gfx);
Gfx *PakMenu_DrawButtonFrame(Gfx *gfx, s32 x, s32 y);
Gfx *PakMenu_DrawFade(Gfx *gfx, s32 left, s32 top, s32 right, s32 bottom, s32 alpha);
void PakMenu_HandleInput(void);
extern s32 gViewIndex;
extern u8 pak_manager_dl_66180[];
extern u8 pak_manager_dl_661F8[];
extern u8 pak_manager_dl_66A80[];
extern u8 pak_manager_dl_671B8[];
extern s32 gHighResFrameBuffers[];
extern u8 pak_row_background[];
extern u8 pak_button_frame[];
extern u8 pak_row_frame[];
extern s32 gPakFreePages;
Gfx *PakMenu_DrawListRow(Gfx *gfx, s32 x, s32 y);
Gfx *PakMenu_DrawRowFrame(Gfx *gfx);
Gfx *PakMenu_DrawChar(Gfx *gfx, u8 code, s32 x, s32 y);
Gfx *PakMenu_DrawString(Gfx *gfx, s8 *string, s32 length, s32 startX, s32 y);
extern u8 pak_manager_dl_675E8[];
extern s32 gPakFileErrors[];
extern struct S_801CB418_rec gPakFileStates[];
extern u8 pak_manager_dl_675B8[];
extern s32 gPak;
extern struct InputRecord gInput[];

s32 gPakMenuMessage = 0;
u8 *gPakMenuMessageImages[6] = { (u8 *) 0x0800E0E8, (u8 *) 0x08013AF0, (u8 *) 0x080194F8, (u8 *) 0x0801EF00,
    (u8 *) 0x08024908, (u8 *) 0x0802A310 };
s32 gPakMenuDigitImages[10] = { 0x80338C0, 0x80339E8, 0x8033B10, 0x8033C38, 0x8033D60, 0x8033E88,
    0x8033FB0, 0x80340D8, 0x8034200, 0x8034328 };
s32 gPakMenuStep = 0;                               /* 0 buttons, 1 list, 2 confirm, 3 error, 4 erasing */
s32 gPakMenuButton = 0;                             /* 0 ERASE, 1 END */
s32 gPakMenuConfirm = 1;                            /* 0 yes, 1 no */
s32 gPakMenuRow = 0;
s32 gPakMenuButtonX[2] = { 0x7C, 0x142 };
s32 gPakMenuBlinkDirection = 0;
s32 gPakMenuBlinkTimer = 0;
s32 gPakMenuListFiles[2] = { 0, 0 };                /* the list goes on in gPakMenuListFilesRest */
s32 gPakMenuListFilesRest[7] = { 1, 2, 3, 4, 5, 6, 0 };
s32 gPakMenuScroll = 0;                             /* 1 up, 2 down */
s32 gPakMenuListY = 0xD2;
u32 gPakMenuFadeAlpha = 0;
s32 gPakMenuFadeTimer = 0;
u32 gPakMenuBlinkColor;
s32 D_802C7714_ovl_1B1FB0;
s32 gPakMenuNameLength;
s32 gPakMenuPakError;
s32 gPakMenuFileIndex;
s32 gPakMenuEraseStarted;

/* Blinks the frame of the chosen button and scrolls the list by one line. The list has nine lines, the
 * first and last are only seen while it scrolls. */
void PakMenu_Update(void) {
    s32 i;

    if (gPakMenuBlinkDirection == 0) {
        gPakMenuBlinkColor = (f32) (0xC - gPakMenuBlinkTimer) * 127.0f / 12.0f + 128.0f;
    } else {
        gPakMenuBlinkColor = (f32) gPakMenuBlinkTimer * 127.0 / 12.0 + 128.0;
    }
    gPakMenuBlinkTimer += 1;
    if (gPakMenuBlinkTimer >= 0xC) {
        gPakMenuBlinkTimer = 0;
        gPakMenuBlinkDirection ^= 1;
    }
    if (gPakMenuScroll == 1) {
        gPakMenuListY -= 4;
        if (gPakMenuListY < 0xBF) {
            gPakMenuListY = 0xD2;
            gPakMenuScroll = 0;
            for (i = 0; i < 8; i++) {
                if (i < 7) {
                    gPakMenuListFiles[i] = gPakMenuListFiles[i + 1];
                } else if ((gPakMenuListFiles[i - 1] == 0x10) || (gPakMenuListFiles[i - 1] == 0)) {
                    gPakMenuListFiles[i] = 0;
                } else {
                    gPakMenuListFiles[i] = gPakMenuListFiles[i - 1] + 1;
                }
            }
            gPakMenuListFiles[0] = gPakMenuListFiles[8] = 0;
        }
    } else if (gPakMenuScroll == 2) {
        gPakMenuListY += 4;
        if (gPakMenuListY >= 0xE6) {
            gPakMenuListY = 0xD2;
            gPakMenuScroll = 0;
            for (i = 8; i > 0; i--) {
                if (i >= 2) {
                    gPakMenuListFiles[i] = gPakMenuListFiles[i - 1];
                } else if ((gPakMenuListFiles[i + 1] == 1) || (gPakMenuListFiles[i + 1] == 0)) {
                    gPakMenuListFiles[i] = 0;
                } else {
                    gPakMenuListFiles[i] = gPakMenuListFiles[i + 1] - 1;
                }
            }
            gPakMenuListFiles[0] = gPakMenuListFiles[8] = 0;
        }
    }
}

/* Draws the menu and handles its input. When leaving, fades to black and starts the title screen. */
Gfx *PakMenu_Draw(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 5) {
            gfx = PakMenu_ClearScreens(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gSPDisplayList(gfx++, pak_manager_dl_66180);
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 639, 479);
    gSPDisplayList(gfx++, pak_manager_dl_661F8);
    gfx = PakMenu_DrawFileList(gfx);
    gSPDisplayList(gfx++, pak_manager_dl_66A80);
    gSPDisplayList(gfx++, pak_manager_dl_671B8);
    gfx = PakMenu_DrawMessage(gfx);
    gfx = PakMenu_DrawFreePages(gfx);
    gfx->words.w0 = 0xFA000000; gfx->words.w1 = ((gPakMenuBlinkColor & 0xFF) << 0x10) | 0xFF000000 | 0xFF; gfx++;
    gfx = PakMenu_DrawButtonFrame(gfx, gPakMenuButtonX[gPakMenuButton], 0x86);
    if (gPakMenuStep == 2) {
        gfx = PakMenu_DrawButtonFrame(gfx, gPakMenuButtonX[gPakMenuConfirm], 0x18A);
    }
    if (gGameState == 6) {
        gfx = PakMenu_DrawFade(gfx, 0x40, 0x32, 0x240, 0x1B0, gPakMenuFadeAlpha);
    }
    if (gGameState == 5) {
        PakMenu_HandleInput();
    } else {
        gPakMenuFadeAlpha = (gPakMenuFadeTimer * 0xFF) / 10;
        if (gPakMenuFadeAlpha >= 0x100) {
            gPakMenuFadeAlpha = 0xFF;
        }
        gPakMenuFadeTimer += 1;
        if (gPakMenuFadeAlpha == 0xFF) {
            osViBlack(TRUE);
        }
        if (gPakMenuFadeTimer >= 0xE) {
            Mode_StartTitle();
        }
    }
    return gfx;
}

/* Runs the erasing of a note, then handles the buttons for the present step. */
void PakMenu_HandleInput(void) {
    s32 pad;
    struct S_801CB418_rec *note;

    if (gPakMenuStep == 4) {
        if (gPakMenuEraseStarted == 0) {
            gPakMenuEraseStarted = 1;
        } else {
            gPakMenuPakError = 0;
            note = &gPakFileStates[gPakMenuFileIndex];
            gPakMenuPakError = osPfsDeleteFile(&gPak, note->unk8, note->unk4, note->unkE, &note->unkA);
            switch (gPakMenuPakError) {
            default:
                gPakMenuStep = 3;
                gPakMenuMessage = 2;
                break;
            case 0:
                gPakFileErrors[gPakMenuFileIndex] = -1;
                gPakFreePages += ((u32) (note->unk0 + 0xFF) >> 8) & 0xFF;
                gPakMenuStep = 0;
                gPakMenuMessage = 0;
                break;
            case 1:
                gPakMenuStep = 3;
                gPakMenuMessage = 3;
                break;
            case 2:
                gPakMenuStep = 3;
                gPakMenuMessage = 4;
                break;
            }
        }
    }
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        switch (gPakMenuStep) {
        case 0:
            if (gPakMenuButton == 0) {
                gPakMenuStep = 1;
                gPakMenuRow = 0;
            } else {
                PakMenu_Leave();
            }
            break;
        case 1:
            gPakMenuFileIndex = gPakMenuListFilesRest[gPakMenuRow] - 1;
            if (gPakFileErrors[gPakMenuFileIndex] == 0) {
                gPakMenuStep = 2;
                gPakMenuConfirm = 1;
                gPakMenuMessage = 1;
            }
            break;
        case 2:
            gPakMenuStep = 1;
            gPakMenuMessage = 0;
            if (gPakMenuConfirm == 0) {
                gPakMenuStep = 4;
                gPakMenuMessage = 5;
                gPakMenuEraseStarted = 0;
            }
            break;
        case 3:
            gPakMenuStep = 0;
            gPakMenuMessage = 0;
            break;
        }
        Audio_PlayEvent(0x11, 0);
        return;
    }
    if (gInput->pressed & B_BUTTON) {
        switch (gPakMenuStep) {
        case 1:
            if (gPakMenuScroll == 0) {
                gPakMenuStep = 0;
                gPakMenuMessage = 0;
            }
            break;
        case 2:
            gPakMenuStep = 1;
            gPakMenuMessage = 0;
            break;
        }
        Audio_PlayEvent(0x16, 0);
        return;
    }
    if (gInput->pressed & L_JPAD) {
        switch (gPakMenuStep) {
        case 0:
            gPakMenuButton += 1;
            if (gPakMenuButton == 2) {
                gPakMenuButton = 0;
            }
            Audio_PlayEvent(0x10, 0);
            return;
        case 2:
            gPakMenuConfirm ^= 1;
            Audio_PlayEvent(0x10, 0);
            return;
        }
    } else if (gInput->pressed & R_JPAD) {
        switch (gPakMenuStep) {
        case 0:
            gPakMenuButton -= 1;
            if (gPakMenuButton < 0) {
                gPakMenuButton = 1;
            }
            Audio_PlayEvent(0x10, 0);
            return;
        case 2:
            gPakMenuConfirm ^= 1;
            Audio_PlayEvent(0x10, 0);
            return;
        }
    } else if (gInput->pressed & U_JPAD) {
        if ((gPakMenuStep == 1) && (gPakMenuScroll == 0)) {
            gPakMenuRow -= 1;
            Audio_PlayEvent(0x10, 0);
            if (gPakMenuRow < 0) {
                gPakMenuRow = 0;
                if (gPakMenuListFilesRest[gPakMenuRow] != 1) {
                    gPakMenuScroll = 2;
                    Audio_PlayEvent(0x1D, 0);
                }
            }
        }
    } else if ((gInput->pressed & D_JPAD) && (gPakMenuStep == 1) && (gPakMenuScroll == 0)) {
        gPakMenuRow += 1;
        Audio_PlayEvent(0x10, 0);
        if (gPakMenuRow >= 5) {
            gPakMenuRow = 4;
            if (gPakMenuListFilesRest[gPakMenuRow] != 0x10) {
                gPakMenuScroll = 1;
                Audio_PlayEvent(0x1D, 0);
            }
        }
    }
}

/* Draws the lines of the list: number, name with its extension, and number of pages of each note. */
Gfx *PakMenu_DrawFileList(Gfx *gfx) {
    s32 i;
    s32 numPages;
    s32 digits;
    struct S_801CB418_rec *note;

    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 639, 389);
    for (i = 0; i < 9; i++) {
        if ((gPakMenuScroll != 0) || ((i != 0) && (i != 8))) {
            gfx = PakMenu_DrawListRow(gfx, 0x40, i * 0x14 + gPakMenuListY);
        }
    }
    gSPDisplayList(gfx++, pak_manager_dl_675E8);
    gDPSetPrimColor(gfx++, 0, 0, 255, gPakMenuBlinkColor, 0, 255);
    if (gPakMenuStep != 0) {
        gfx = PakMenu_DrawRowFrame(gfx);
    }
    gDPPipeSync(gfx++);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 50, 255);
    for (i = 0; i < 9; i++) {
        if (gPakMenuListFiles[i] != 0) {
            if (gPakMenuListFiles[i] < 10) {
                gfx = PakMenu_DrawChar(gfx, (u8)gPakMenuListFiles[i] + 0x10, 0x65, i * 0x14 + gPakMenuListY + 2);
            } else {
                digits = gPakMenuListFiles[i] % 10;
                gfx = PakMenu_DrawChar(gfx, (u8)digits + 0x10, 0x6A, i * 0x14 + gPakMenuListY + 2);
                gfx = PakMenu_DrawChar(gfx, 0x11, 0x60, i * 0x14 + gPakMenuListY + 2);
            }
            if (gPakFileErrors[gPakMenuListFiles[i] - 1] == 0) {
                note = &gPakFileStates[gPakMenuListFiles[i] - 1];
                gfx = PakMenu_DrawString(gfx, note->unkE, 0x10, 0x9F, i * 0x14 + gPakMenuListY + 2);
                if (note->unkA != 0) {
                    gfx = PakMenu_DrawChar(gfx, 0x3C, gPakMenuNameLength * 0x10 + 0x9F, i * 0x14 + gPakMenuListY + 2);
                    gfx = PakMenu_DrawChar(gfx, note->unkA, gPakMenuNameLength * 0x10 + 0xAF, i * 0x14 + gPakMenuListY + 2);
                }
                numPages = (note->unk0 + 0xFF) >> 8;
                gfx = PakMenu_DrawChar(gfx, (u8)(numPages % 10) + 0x10, 0x21A, i * 0x14 + gPakMenuListY + 2);
                if (numPages >= 10) {
                    digits = numPages / 10;
                    gfx = PakMenu_DrawChar(gfx, (u8)(digits % 10) + 0x10, 0x20A, i * 0x14 + gPakMenuListY + 2);
                }
                if (numPages >= 100) {
                    digits = digits / 10;
                    gfx = PakMenu_DrawChar(gfx, (u8)(digits % 10) + 0x10, 0x1FA, i * 0x14 + gPakMenuListY + 2);
                }
            }
        }
    }
    gSPDisplayList(gfx++, pak_manager_dl_675B8);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 639, 479);
    return gfx;
}

/* Draws the background of one line of the list. */
Gfx *PakMenu_DrawListRow(Gfx *gfx, s32 x, s32 y) {
    s32 i;

    for (i = 0; i < 5; i++) {
        gDPLoadTextureBlock(gfx++, &pak_row_background[i * 0x1000], G_IM_FMT_RGBA, G_IM_SIZ_16b, 512, 4, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, x << 2, (y + i * 4) << 2, (x + 0x1FF) << 2, (y + i * 4 + 0x3) << 2, 0, 0, 0, 0x1000, 0x400);
    }
    return gfx;
}

/* Draws the present message, a picture of 360 by 64 pixels. */
Gfx *PakMenu_DrawMessage(Gfx *gfx) {
    s32 i;
    u8 *tex;

    for (i = 0, tex = gPakMenuMessageImages[gPakMenuMessage]; i < 8; i++) {
        gDPLoadTextureTile(gfx++, tex, G_IM_FMT_IA, G_IM_SIZ_8b, 360, 8, 0, 0, 359, 7, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, 140 << 2, (0x3B + i * 8) << 2, 500 << 2, (0x43 + i * 8) << 2, 0, 0, 0, 0x400, 0x400);
        tex += 0xB40;
    }
    return gfx;
}

/* Draws the number of free pages, aligned to the right. */
Gfx *PakMenu_DrawFreePages(Gfx *gfx) {
    s32 value;
    s32 count;
    s32 digit;
    s32 i;
    s32 x;

    value = gPakFreePages;
    if (value < 10) {
        count = 1;
    } else if (value < 100) {
        count = 2;
    } else {
        count = 3;
    }
    for (i = 0; i < count; i++) {
        digit = value % 10;
        value /= 10;
        gDPLoadTextureBlock(gfx++, gPakMenuDigitImages[digit], G_IM_FMT_IA, G_IM_SIZ_8b, 16, 18, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        x = 0x230 - i * 0x12;
        gTexRect_(gfx++, (x - 0x10) << 2, 368 << 2, x << 2, 386 << 2, 0, 0, 0, 0x400, 0x400);
    }
    return gfx;
}

/* Draws the frame around the chosen button. */
Gfx *PakMenu_DrawButtonFrame(Gfx *gfx, s32 x, s32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gDPLoadTextureTile(gfx++, &pak_button_frame[i * 0x840], G_IM_FMT_IA, G_IM_SIZ_8b, 192, 11, 0, 0, 191, 10, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, x << 2, (y + i * 11) << 2, (x + 0xC0) << 2, (y + i * 11 + 0xB) << 2, 0, 0, 0, 0x400, 0x400);
    }
    return gfx;
}

/* Draws the frame around the chosen line. */
Gfx *PakMenu_DrawRowFrame(Gfx *gfx) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gDPLoadTextureTile(gfx++, &pak_row_frame[i * 0x9B0], G_IM_FMT_IA, G_IM_SIZ_8b, 496, 5, 0, 0, 495, 4, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, 72 << 2, (gPakMenuRow * 0x14 + i * 5 + 0xF8) << 2, 568 << 2, (gPakMenuRow * 0x14 + i * 5 + 0xFD) << 2, 0, 0, 0, 0x400, 0x400);
    }
    return gfx;
}

/* Draws one character given in the code of the Controller Pak: 0x10 is 0, 0x1A is A. Codes below 0x10 draw
 * nothing, codes from 0x42 a dash. */
Gfx *PakMenu_DrawChar(Gfx *gfx, u8 code, s32 x, s32 y) {
    if (code < 0x10) {
        return gfx;
    }
    if (code >= 0x42) {
        code = 0x3B;
    }
    code -= 0x10;
    /* the block, and the two half words of the rectangle outside it, match; one flat list does not */
    if (1) {
        gDPLoadTextureBlock(gfx++, &pak_glyph_0[code << 8], G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRectWord_(gfx++, x << 2, y << 2, (x + 0x10) << 2, (y + 0x10) << 2, 0);
    }
    gImmp1(gfx++, G_RDPHALF1_, 0);
    gImmp1(gfx++, G_RDPHALF2_, (0x400 << 16) | 0x400);
    return gfx;
}

/* Draws a name of length characters and counts the characters that are not empty in gPakMenuNameLength. */
Gfx *PakMenu_DrawString(Gfx *gfx, s8 *string, s32 length, s32 startX, s32 y) {
    s32 x;

    x = startX;
    gPakMenuNameLength = 0;
    for (; length != 0; length--) {
        if (*string != 0) {
            gPakMenuNameLength += 1;
        }
        gfx = PakMenu_DrawChar(gfx, *string++, x, y);
        x += 0x10;
    }
    return gfx;
}

/* Fills both frame buffers with black. */
Gfx *PakMenu_ClearScreens(Gfx *gfx) {
    s32 i;

    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPTexture(gfx++, 0x0, 0x0, 0, 0, 0);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 639, 479);
    for (i = 0; i < 2; i++) {
        gDPPipeSync(gfx++);
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 640, gHighResFrameBuffers[i] + 0x80000000);
        gDPSetFillColor(gfx++, 0x00010001);
        gDPFillRectangle(gfx++, 0, 0, 639, 479);
    }
    return gfx;
}


/* Starts the fade that leads to the title screen. */
void PakMenu_Leave(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 6;
    gScreen = 0x13;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 3;
    gNextFrameRetraces = 2;
}

/* Draws a black rectangle with the given alpha. */
Gfx *PakMenu_DrawFade(Gfx *gfx, s32 left, s32 top, s32 right, s32 bottom, s32 alpha) {
    gSPTexture(gfx++, 0x0, 0x0, 0, 0, 0);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, alpha);
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPFillRectangle(gfx++, left, top, right, bottom);
    return gfx;
}
