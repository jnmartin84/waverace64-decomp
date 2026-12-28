#include "common.h"
#include "fade.h"
#include "font.h"

/*
 * CHANGE NAMES: gives the four riders other names, up to 10 characters. Game state 0x3E, and 0x3F while it is
 * left. Entered from the options through Mode_StartChangeNames. First the player chooses one of four slots, in which
 * the watercraft of the riders turn (gStateStep is 0), then writes with a field of 7 by 6 keys (gStateStep is 1).
 */

/* NameKey.flags */
#define NAME_KEY_OPEN 1       /* the mark can stand on it */
#define NAME_KEY_VISIBLE 2
#define NAME_KEY_IMAGE 4      /* drawn as the text picture `image`, not as the letters in `label` */
#define NAME_KEY_PLACED 8     /* x and y are places on the screen, not shifts within the field of keys */

/* NameKey.action. No key has 1, 4 or 5. */
enum NameKeyAction {
    /* 0 */ NAME_KEY_LETTER,
    /* 1 */ NAME_KEY_CLEAR,
    /* 2 */ NAME_KEY_BACKSPACE,
    /* 3 */ NAME_KEY_SPACE,
    /* 4 */ NAME_KEY_LEFT,
    /* 5 */ NAME_KEY_RIGHT,
    /* 6 */ NAME_KEY_DEFAULT,
    /* 7 */ NAME_KEY_END
};

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
struct NameKey { /* 0x00 */ u8 flags; /* 0x01 */ u8 action; /* 0x02 */ u16 font; /* 0x04 */ s16 x; /* 0x06 */ s16 y; /* 0x08 */ s16 unk8; /* 0x0A */ s16 unkA; /* 0x0C */ s8 label[0xC]; /* 0x18 */ s32 image; };

struct Craft { /* 0x0000 */ char pad0[0xB68]; /* 0x0B68 */ s32 riderId; /* 0x0B6C */ s32 handling; /* 0x0B70 */ s32 engine; /* 0x0B74 */ s32 grip; /* 0x0B78 */ char padB78[0xB50]; /* 0x16C8 */ s32 resultAnim; /* 0x16CC */ char pad16CC[0x4C]; };
struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vtx unk1280[4]; };

#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2
extern Gfx change_names_dl_1E50[];
extern Gfx change_names_dl_1EC0[];
extern Gfx change_names_dl_1F70[];
extern Gfx change_names_dl_1F80[];
extern Gfx change_names_dl_1F90[];
extern Gfx change_names_dl_1FA0[];
extern Gfx change_names_dl_1FB0[];
extern Gfx segment1_dl_6F628[];
extern Gfx segment1_dl_6F488[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80;
extern Mtx gMenuPoolSeg_AC0;
extern Mtx gMenuPoolSeg_B00;
extern Mtx gMenuPoolSeg_B40;
extern struct NameKey gChangeNamesKeys[];
extern s8 gChangeNamesTextCopy[];
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void ChangeNames_Leave(void);
void ChangeNames_CopyText(s8 *src, s8 *dst, s32 count);
struct RiderProfile { /* 0x0 */ s8 name[0xB]; /* 0xB */ s8 settings[3]; };
extern struct RiderProfile gRiderProfiles[][4];
Gfx *ChangeNames_Draw(Gfx *gfx);
void ChangeNames_UpdateInput(void);
extern s32 gViewIndex;
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F550[];
extern u8 change_names_dl_2290[];
extern s16 gFadeTransitionDone;
extern u8 gFontWidths2[];
extern struct Craft gCrafts[];
extern s32 gPlayer1Craft;
extern struct RiderProfile gDefaultRiderProfiles[];
extern struct S_801CE5F8 *gMenuPool;
extern f32 gSinTable[];
void ChangeNames_PressKey(void);
extern struct InputRecord gInput[];

s32 gChangeNamesSlot = 0;
s32 gChangeNamesBlinkDown = 0; /* 1 while the frame around the slot gets darker */
s32 gChangeNamesBlinkTimer = 0;
s32 gChangeNamesSavedColumn = -1; /* the column to return to from the rows of wide keys */
s32 gChangeNamesSpinAngle = 0; /* of the chosen watercraft, 4096 to the circle */
struct NameKey gChangeNamesKeys[42] = {
    { 3, 0, 2, 1, 1, 0, 0, { 0x41 }, 0 },
    { 3, 0, 2, 3, 1, 0, 0, { 0x42 }, 0 },
    { 3, 0, 2, 3, 1, 0, 0, { 0x43 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x44 }, 0 },
    { 3, 0, 2, 3, 1, 0, 0, { 0x45 }, 0 },
    { 3, 0, 2, 3, 1, 0, 0, { 0x46 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x47 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x48 }, 0 },
    { 3, 0, 2, 4, 1, 0, 0, { 0x49 }, 0 },
    { 3, 0, 2, 4, 1, 0, 0, { 0x4A }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x4B }, 0 },
    { 3, 0, 2, 4, 1, 0, 0, { 0x4C }, 0 },
    { 3, 0, 2, 0, 1, 0, 0, { 0x4D }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x4E }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x4F }, 0 },
    { 3, 0, 2, 4, 1, 0, 0, { 0x50 }, 0 },
    { 3, 0, 2, 1, 1, 0, 0, { 0x51 }, 0 },
    { 3, 0, 2, 3, 1, 0, 0, { 0x52 }, 0 },
    { 3, 0, 2, 4, 1, 0, 0, { 0x53 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x54 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x55 }, 0 },
    { 3, 0, 2, 1, 1, 0, 0, { 0x56 }, 0 },
    { 3, 0, 2, 0, 1, 0, 0, { 0x57 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x58 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x59 }, 0 },
    { 3, 0, 2, 2, 1, 0, 0, { 0x5A }, 0 },
    { 3, 0, 2, 3, 2, 0, 0, { 0x2D }, 0 },
    { 3, 0, 2, 5, 1, 0, 0, { 0x2E }, 0 },
    { 0xF, 2, 1, 0x29, 0xB3, 0x4B, 0xB5, { 0 }, 0x23 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0xF, 3, 1, 0x6C, 0xB3, 0x5C, 0xB5, { 0 }, 0x22 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0xF, 6, 1, 0x2A, 0xC4, 0, 0, { 0 }, 0x21 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
    { 0xF, 7, 1, 0x7C, 0xC4, 0, 0, { 0 }, 0x1F },
    { 0, 0, 1, 0, 0, 0, 0, { 0 }, 0 },
};
s32 D_802C74EC_ovl_1C49A0 = 0;
/* left edge of the four slots */
s16 gChangeNamesFrameX[4] = { 0x13, 0x56, 0x99, 0xDC };
/* the rider in each slot: 0, 2, 3, 1. The code reads all four through the first name. */
s32 gChangeNamesSlotRiders[2] = { 0, 2 };
const s32 gChangeNamesSlotRiders2[2] = { 3, 1 };
u16 gChangeNamesPerspNorm;
u32 gChangeNamesBlinkColor;
s32 gChangeNamesColumn;
s32 gChangeNamesRow;
s32 gChangeNamesPrevRow;
s32 D_802C7544_ovl_1C49A0;
s8 gChangeNamesText[28]; /* the name being written, 11 characters; gChangeNamesTextCopy is its byte 16 */
s32 gChangeNamesCaret; /* the character the caret stands before */
s32 gChangeNamesCaretX;
s32 gChangeNamesFinished;

/* The work before drawing: takes the name and the watercraft of the chosen slot, changes the colour of the
 * frame, finds where the caret is, and builds the matrices of the four watercraft. */
void ChangeNames_Update(void) {
    s32 i;
    s32 glyph;
    s32 width;
    f32 eyeX;
    f32 eyeZ;
    f32 scaled[4][4];
    f32 view[4][4];
    f32 product[4][4];
    s32 pad;
    f32 model[4][4];
    f32 viewFixed[4][4];

    if ((gStateChanged != 0) && (gGameState == 0x3E)) {
        gStateStep = 0;
    }
    if (gStateStep == 0) {
        ChangeNames_CopyText(gRiderProfiles[0][gChangeNamesSlotRiders[gChangeNamesSlot]].name, gChangeNamesText, 0xB);
        gCrafts[gPlayer1Craft].riderId = gChangeNamesSlotRiders[gChangeNamesSlot];
        gCrafts[gPlayer1Craft].handling = gDefaultRiderProfiles[gChangeNamesSlotRiders[gChangeNamesSlot]].settings[0];
        gCrafts[gPlayer1Craft].engine = gDefaultRiderProfiles[gChangeNamesSlotRiders[gChangeNamesSlot]].settings[1];
        gCrafts[gPlayer1Craft].grip = gDefaultRiderProfiles[gChangeNamesSlotRiders[gChangeNamesSlot]].settings[2];
    }
    if (gChangeNamesBlinkDown == 0) {
        gChangeNamesBlinkColor = (f32) gChangeNamesBlinkTimer * 255.0f / 4;
    } else {
        gChangeNamesBlinkColor = (4 - (f32) gChangeNamesBlinkTimer) * 255.0f / 4;
    }
    gChangeNamesBlinkTimer += 1;
    if (gChangeNamesBlinkTimer >= 4) {
        gChangeNamesBlinkTimer = 0;
        gChangeNamesBlinkDown ^= 1;
    }
    gChangeNamesCaretX = 0;
    for (i = 0; i < gChangeNamesCaret; i++) {
        glyph = Font_GetGlyph(2, gChangeNamesText[i]);
        if (glyph == 0xFF) {
            width = 0xC;
        } else {
            width = gFontWidths2[glyph];
        }
        gChangeNamesCaretX += width;
    }
    Mtx_Perspective(&gMenuPool->unkA40, &gChangeNamesPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(model, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.07f);
    for (i = 0; i < 4; i++) {
        if (i == gChangeNamesSlot) {
            eyeX = gSinTable[(gChangeNamesSpinAngle % 4096 + 0x400) & 0xFFF] * 500.0f;
            eyeZ = gSinTable[(gChangeNamesSpinAngle % 4096) & 0xFFF] * 500.0f;
        } else {
            eyeX = gSinTable[0x600] * 500.0f;
            eyeZ = gSinTable[0x200] * 500.0f;
        }
        Mtx_LookAt(viewFixed, view, eyeX, 500.0f, eyeZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        Mtx_ToFloat(model, scaled);
        Mtx_Multiply(view, scaled, product);
        Mtx_ToFixed(product, &gMenuPool->unkA80[i]);
    }
    gChangeNamesSpinAngle += 0x30;
    if (gChangeNamesSpinAngle >= 0x1000) {
        gChangeNamesSpinAngle -= 0x1000;
    }
}

/* One frame of the screen: draws it, then reads the buttons, or goes back to the options when the fade is
 * over. */
Gfx *ChangeNames_Run(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x3E) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    gfx = Game_DrawScene(gfx);
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    gfx = ChangeNames_Draw(gfx);
    gSPDisplayList(gfx++, change_names_dl_2290);
    if (gGameState == 0x3E) {
        ChangeNames_UpdateInput();
    } else if (gFadeTransitionDone == 1) {
        Save_WriteRiders();
        Mode_StartOptions();
    }
    return gfx;
}

/* The buttons. While a slot is chosen: left and right change it, A, Z or Start opens the keys, B leaves.
 * While writing: the directions move over the keys, A or Z presses one, Start ends, B takes a character
 * back. */
void ChangeNames_UpdateInput(void) {
    s32 key;
    s32 pad;
    s32 playSound;

    playSound = 0;
    if (gInput->pressed & 0xB000) {
        switch (gStateStep) {
            case 0:
                gStateStep = 1;
                gChangeNamesColumn = gChangeNamesRow = 0;
                playSound = 1;
                ChangeNames_ClearName();
                break;
            case 1:
                playSound = 1;
                gChangeNamesFinished = 0;
                if (gInput->pressed & 0xA000) {
                    ChangeNames_PressKey();
                } else if (gInput->pressed & 0x1000) {
                    ChangeNames_StoreName();
                }
                if (gChangeNamesFinished != 0) {
                    ChangeNames_Leave();
                }
                break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x11, 0);
        }
    } else if (gInput->pressed & 0x4000) {
        switch (gStateStep) {
            case 0:
                playSound = 1;
                ChangeNames_Leave();
                break;
            case 1:
                playSound = 1;
                ChangeNames_Backspace();
                break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x16, 0);
        }
    } else if (gInput->pressed & 0x800) {
        switch (gStateStep) {
            case 1:
                playSound = 1;
                gChangeNamesPrevRow = gChangeNamesRow;
                gChangeNamesRow -= 1;
                if (gChangeNamesRow < 0) {
                    gChangeNamesRow = 5;
                }
                while (1) {
                    key = gChangeNamesRow * 7 + gChangeNamesColumn;
                    if (gChangeNamesKeys[key].flags & NAME_KEY_OPEN) {
                        break;
                    }
                    gChangeNamesColumn -= 1;
                }
                if ((gChangeNamesPrevRow == 4) && (gChangeNamesRow == 3) && (gChangeNamesSavedColumn != -1)) {
                    gChangeNamesColumn = gChangeNamesSavedColumn;
                    gChangeNamesSavedColumn = -1;
                }
                break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & 0x400) {
        switch (gStateStep) {
            case 1:
                playSound = 1;
                gChangeNamesPrevRow = gChangeNamesRow;
                gChangeNamesRow += 1;
                if (gChangeNamesRow >= 6) {
                    gChangeNamesRow = 0;
                }
                if ((gChangeNamesPrevRow == 3) && (gChangeNamesRow == 4)) {
                    gChangeNamesSavedColumn = gChangeNamesColumn;
                }
                while (1) {
                    key = gChangeNamesRow * 7 + gChangeNamesColumn;
                    if (gChangeNamesKeys[key].flags & NAME_KEY_OPEN) {
                        break;
                    }
                    if (gChangeNamesRow == 5) {
                        gChangeNamesColumn += 1;
                    } else {
                        gChangeNamesColumn -= 1;
                    }
                }
                break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & 0x200) {
        switch (gStateStep) {
            case 0:
                playSound = 1;
                gChangeNamesSlot -= 1;
                if (gChangeNamesSlot < 0) {
                    gChangeNamesSlot = 3;
                }
                gChangeNamesSpinAngle = 0x200;
                break;
            case 1:
                gChangeNamesSavedColumn = -1;
                playSound = 1;
                do {
                    gChangeNamesColumn -= 1;
                    if (gChangeNamesColumn < 0) {
                        gChangeNamesColumn = 6;
                    }
                    key = gChangeNamesRow * 7 + gChangeNamesColumn;
                } while (!(gChangeNamesKeys[key].flags & NAME_KEY_OPEN));
                break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & 0x100) {
        switch (gStateStep) {
            case 0:
                playSound = 1;
                gChangeNamesSlot += 1;
                if (gChangeNamesSlot >= 4) {
                    gChangeNamesSlot = 0;
                }
                gChangeNamesSpinAngle = 0x200;
                break;
            case 1:
                gChangeNamesSavedColumn = -1;
                playSound = 1;
                do {
                    gChangeNamesColumn += 1;
                    if (gChangeNamesColumn >= 7) {
                        gChangeNamesColumn = 0;
                    }
                    key = gChangeNamesRow * 7 + gChangeNamesColumn;
                } while (!(gChangeNamesKeys[key].flags & NAME_KEY_OPEN));
                break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    }
}

/* Draws the four watercraft, the frame around the chosen one, the name with its caret, and the keys, the
 * marked one last. */
Gfx *ChangeNames_Draw(Gfx *gfx) {
    struct NameKey *key;
    s32 i;
    s32 index;
    s32 x;
    s32 y;

    gSPDisplayList(gfx++, change_names_dl_1E50);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1B, 0x16, 0x109, 0x17);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1B, 0x60, 0x82, 0x10);
    gfx = Gfx_DrawPanel(gfx, 1, 0x21, 0xB0, 0x43, 0xE);
    gfx = Gfx_DrawPanel(gfx, 0, 0x65, 0xB0, 0x32, 0xE);
    gfx = Gfx_DrawPanel(gfx, 1, 0x21, 0xC0, 0x43, 0xE);
    gfx = Gfx_DrawPanel(gfx, 1, 0x76, 0xC0, 0x21, 0xE);
    gSPDisplayList(gfx++, change_names_dl_1FB0);
    gImmp1(gfx++, 0xB4, gChangeNamesPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    gSPDisplayList(gfx++, change_names_dl_1F70);
    gSPMatrix(gfx++, &gMenuPoolSeg_A80, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 0, 0, 0, &gMenuPool->unkA80[8]);
    gSPDisplayList(gfx++, change_names_dl_1F80);
    gSPMatrix(gfx++, &gMenuPoolSeg_AC0, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 2, 0, 0, &gMenuPool->unkA80[11]);
    gSPDisplayList(gfx++, change_names_dl_1F90);
    gSPMatrix(gfx++, &gMenuPoolSeg_B00, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 3, 0, 0, &gMenuPool->unkA80[14]);
    gSPDisplayList(gfx++, change_names_dl_1FA0);
    gSPMatrix(gfx++, &gMenuPoolSeg_B40, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 1, 0, 0, &gMenuPool->unkA80[17]);
    gSPDisplayList(gfx++, change_names_dl_1EC0);
    gDPSetPrimColor(gfx++, 0, 0, gChangeNamesBlinkColor, 255, gChangeNamesBlinkColor, 255);
    gTexRect_(gfx++, (gChangeNamesFrameX[gChangeNamesSlot] + 8) << 2, 48 << 2, (gChangeNamesFrameX[gChangeNamesSlot] + 0x47) << 2, 88 << 2, 0, 0, 0, 0x400, 0x400);
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, 6, 0x43, 0x18, 0);
    gfx = Font_DrawString(gfx, 1, gRiderProfiles[0][gChangeNamesSlotRiders[gChangeNamesSlot]].name, 0xB4, 0xCB);
    gfx = Font_DrawString(gfx, 2, gChangeNamesText, 0x1F, 0x62);
    key = gChangeNamesKeys;
    for (i = 0; i < 42; i++, key++) {
        if (key->flags & NAME_KEY_VISIBLE) {
            if (gStateStep == 1) {
                index = gChangeNamesRow * 7 + gChangeNamesColumn;
                if (i == index) {
                    continue;
                }
            }
            if (key->flags & NAME_KEY_PLACED) {
                x = key->x;
                y = key->y;
            } else {
                x = key->x + (i % 7) * 0x11 + 0x21;
                y = key->y + (i / 7) * 0xF + 0x74;
            }
            if (key->flags & NAME_KEY_IMAGE) {
                gfx = Menu_DrawTextImage(gfx, 0, key->image, x, y, 0);
            } else {
                gfx = Font_DrawString(gfx, key->font, key->label, x, y);
            }
        }
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (gStateStep == 1) {
        index = gChangeNamesRow * 7 + gChangeNamesColumn;
        if (gChangeNamesKeys[index].flags & NAME_KEY_PLACED) {
            x = gChangeNamesKeys[index].x;
            y = gChangeNamesKeys[index].y;
        } else {
            x = gChangeNamesKeys[index].x + (index % 7) * 0x11 + 0x21;
            y = gChangeNamesKeys[index].y + (index / 7) * 0xF + 0x74;
        }
        if (gChangeNamesKeys[index].flags & NAME_KEY_IMAGE) {
            gfx = Menu_DrawTextImage(gfx, 0, gChangeNamesKeys[index].image, x, y, 0);
        } else {
            gfx = Font_DrawString(gfx, gChangeNamesKeys[index].font, gChangeNamesKeys[index].label, x, y);
        }
    }
    if (gStateStep == 1) {
        gfx = Font_DrawString(gfx, 2, "|", gChangeNamesCaretX + 0x1F, 0x62);
    }
    return gfx;
}

/* Carries out the marked key. A letter is put in at the caret, if the name then has at most 10 characters
 * and is less than 124 pixels wide. */
void ChangeNames_PressKey(void) {
    s32 i;
    s32 hasRoom;
    s32 index;
    s8 *c;
    s32 pad2;
    struct NameKey *key;

    index = gChangeNamesRow * 7 + gChangeNamesColumn;
    key = &gChangeNamesKeys[index];
    switch (key->action) {
        case NAME_KEY_LETTER:
        case NAME_KEY_SPACE:
            hasRoom = 1;
            if (Game_StringLength(gChangeNamesText) >= 0xA) {
                hasRoom = 0;
            } else if (ChangeNames_GetTextWidth(gChangeNamesText, 2) >= 0x77) {
                hasRoom = 0;
            }
            if (hasRoom != 0) {
                ChangeNames_CopyText(gChangeNamesText, gChangeNamesTextCopy, 0xB);
                for (i = gChangeNamesCaret + 1; i < 0xB; i++) {
                    gChangeNamesText[i] = gChangeNamesTextCopy[i - 1];
                }
                c = &gChangeNamesText[gChangeNamesCaret];
                if (key->action == NAME_KEY_SPACE) {
                    *c = 0x20;
                } else {
                    *c = key->label[0];
                }
                if (ChangeNames_GetTextWidth(gChangeNamesText, 2) >= 0x7C) {
                    ChangeNames_CopyText(gChangeNamesTextCopy, gChangeNamesText, 0xB);
                } else if (gChangeNamesTextCopy[gChangeNamesCaret] == 0) {
                    gChangeNamesCaret += 1;
                }
            }
            break;
        case NAME_KEY_CLEAR:
            ChangeNames_ClearName();
            break;
        case NAME_KEY_BACKSPACE:
            ChangeNames_Backspace();
            break;
        case NAME_KEY_RIGHT:
            if ((gChangeNamesText[gChangeNamesCaret] != 0) && (gChangeNamesCaret < 0xA)) {
                gChangeNamesCaret += 1;
            }
            break;
        case NAME_KEY_LEFT:
            if (gChangeNamesCaret > 0) {
                gChangeNamesCaret -= 1;
            }
            break;
        case NAME_KEY_DEFAULT:
            ChangeNames_LoadDefaultName(&gDefaultRiderProfiles[gChangeNamesSlotRiders[gChangeNamesSlot]]);
            break;
        case NAME_KEY_END:
            ChangeNames_StoreName();
            break;
    }
}

/* Empties the name being written. */
void ChangeNames_ClearName(void) {
    s32 i;
    s8 *c;

    gChangeNamesCaret = 0;
    for (i = 0, c = gChangeNamesText; i < 0xB; i++, c++) { *c = 0; }
}

/* Takes out the character before the caret. */
void ChangeNames_Backspace(void) {
    s8 *src;
    s8 *dst;

    if (gChangeNamesCaret > 0) {
        src = &gChangeNamesText[gChangeNamesCaret];
        gChangeNamesCaret -= 1;
        dst = &gChangeNamesText[gChangeNamesCaret];
        while (*src != 0) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}

/* Gives the rider the new name, if it is not empty. The caller then leaves the screen. */
void ChangeNames_StoreName(void) {
    if (*gChangeNamesText != 0) {
        ChangeNames_CopyText(gChangeNamesText, gRiderProfiles[0][gChangeNamesSlotRiders[gChangeNamesSlot]].name, 0xB);
    }
    gChangeNamesFinished = 1;
}

/* Puts the rider's original name in, with the caret behind it. */
void ChangeNames_LoadDefaultName(s8 *name) {

    ChangeNames_CopyText(name, gChangeNamesText, 0xB);
    gChangeNamesCaret = Game_StringLength(gChangeNamesText);
    if (gChangeNamesCaret >= 9) {
        gChangeNamesCaret = 9;
    }
}

/* The width of a text in pixels. The widths are always those of font 2. */
s32 ChangeNames_GetTextWidth(s8 *text, s32 font) {
    s32 width;
    s32 i;
    s32 glyph;

    width = 0;
    i = 0;
    while (text[i] != 0) {
        glyph = Font_GetGlyph(font, text[i]);
        width += (glyph == 0xFF) ? 0xC : gFontWidths2[glyph];
        i++;
    }
    return width;
}


/* Begins to leave the screen: starts the fade. */
void ChangeNames_Leave(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x3F;
    gScreen = 0xA;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    FadeTransition_Set(FADE_OUT_TO_BLACK, 4, 0);
}

/* Copies count characters. */
void ChangeNames_CopyText(s8 *src, s8 *dst, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
}
