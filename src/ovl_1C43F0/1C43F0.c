#include "common.h"
#include "fade.h"
#include "font.h"

/*
 * The OPTIONS menu: change names, view records, change conditions, audio, erase course records, save and
 * load, end. Game state 0x3C, and 0x3D while it is left. Entered through Mode_StartOptions. gCurrentOptionsMenuItem is the
 * marked line and stays as it is while one of the other screens is open.
 */

struct OptionsMenuItem { /* 0x0 */ s16 shiftX; /* 0x4 */ s32 text; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F550[];
extern Gfx segment1_dl_6F628[];
Gfx *OptionsMenu_Draw(Gfx *gfx);
extern s32 gCurrentOptionsMenuItem;
extern s32 gViewIndex;
extern struct InputRecord gInput[];
extern s16 gFadeTransitionDone;
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void OptionsMenu_Leave(s32 nextState);

/* the game state each line leads to */
s32 gOptionsMenuNextStates[7] = { 0x3E, 0x42, 0x44, 0x48, 0x46, 0x40, 2 };
struct OptionsMenuItem gOptionsMenuItems[7] = { { 0, 0x19 }, { 2, 0x1A }, { -0x14, 0x1B }, { 0x1D, 0x1C
    }, { -0x21, 0x1D }, { -2, 0x1E }, { 0x23, 0x3F } };
s32 D_802C5DB0_ovl_1C43F0[4]; /* not used */

/* One frame of the menu: draws it, moves the mark, and enters the chosen screen when the fade is over. */
Gfx *OptionsMenu_Run(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x3C) {
            if (gPreviousGameState == 4) {
                gCurrentOptionsMenuItem = 0;
            }
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = OptionsMenu_Draw(gfx);
    if (gGameState == 0x3C) {
        if (gInput->pressed & 0xB000) {
            OptionsMenu_Leave(gOptionsMenuNextStates[gCurrentOptionsMenuItem]);
            Audio_PlayEvent(0x11, 0);
        } else if (gInput->pressed & 0x4000) {
            OptionsMenu_Leave(2);
            Audio_PlayEvent(0x16, 0);
        } else if (gInput->pressed & 0x800) {
            gCurrentOptionsMenuItem -= 1;
            if (gCurrentOptionsMenuItem < 0) {
                gCurrentOptionsMenuItem = 6;
            }
            Audio_PlayEvent(0x10, 0);
        } else if (gInput->pressed & 0x400) {
            gCurrentOptionsMenuItem += 1;
            if (gCurrentOptionsMenuItem == 7) {
                gCurrentOptionsMenuItem = 0;
            }
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gFadeTransitionDone == 1) {
        switch (gNextGameState) {
        case 0x3E:
            Mode_StartChangeNames();
            break;
        case 0x42:
            Mode_StartViewRecords();
            break;
        case 0x44:
            Mode_StartChangeConditions();
            break;
        case 0x46:
            Mode_StartEraseRecords();
            break;
        case 0x40:
            Mode_StartSaveAndLoad();
            break;
        case 0x48:
            Mode_StartAudioOptions();
            break;
        default:
            Mode_StartTitle();
            break;
        }
    }
    return gfx;
}

/* Draws the title and the seven lines, the marked one last. */
Gfx *OptionsMenu_Draw(Gfx *gfx) {
    s32 i;
    s32 y;
    struct OptionsMenuItem *item;

    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < 7; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x3A, i * 0x13 + 0x49, 0xCC, 0x10);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, 5, 0x6B, 0x22, 0);
    for (i = 0, item = gOptionsMenuItems; i < 7; i++) {
        if (i != gCurrentOptionsMenuItem) {
            y = i * 0x13 + 0x4C;
            if (1) {}
            gfx = Menu_DrawTextImage(gfx, 1, item->text, item->shiftX + 0x6D, y, 0);
        }
        item++;
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    item = &gOptionsMenuItems[gCurrentOptionsMenuItem];
    gfx = Menu_DrawTextImage(gfx, 1, item->text, item->shiftX + 0x6D, gCurrentOptionsMenuItem * 0x13 + 0x4C, 0);
    return gfx;
}


/* Begins to leave the menu for a game state: starts the fade. */
void OptionsMenu_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x3D;
    gScreen = 7;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(FADE_OUT_TO_BLACK, 4, 0);
}
