#include "common.h"
#include "fade.h"
#include "font.h"

/*
 * The screen after a race of two players: races won by each, and what to do next (once more, another
 * watercraft, another course, or the title). Game state 0x36, and 0x37 while it is left. Entered through
 * Mode_StartAfterVsMenu.
 */

struct VsResultsItem { /* 0x0 */ s16 shiftX; /* 0x4 */ s32 text; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

extern Gfx segment1_dl_6F628[];
extern s32 gVersusWins[];
Gfx *VsResults_Draw(Gfx *gfx);
void VsResults_UpdateInput(void);
extern s32 gCourseID;
extern s32 gGameState;
extern s32 gViewIndex;
extern s32 gStateChanged;
extern s16 gFadeTransitionDone;
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateStep;
extern s32 gStateTimer;
Gfx *VsResults_Run(Gfx *gfx);
void VsResults_Leave(s32 nextState);
void VsResults_GoToNextScreen(void);
extern struct InputRecord gMergedInput;

struct VsResultsItem gVsResultsItems[4] = { { 0, 0x2C }, { -0x30, 0x2D }, { -0x1E, 0x2E }, { -0xD,
    0x2F } };
/* the game state each line leads to */
s32 gVsResultsNextStates[4] = { 0x28, 0xA, 0x14, 2 };
s32 gVsResultsCursor;

/* One frame of the screen: the sky, the course and the water, the panels, then the buttons or the way out. */
Gfx *VsResults_Run(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x36) {
            gVsResultsCursor = 0;
            osViBlack(0);
            return Gfx_ClearFrameBuffers(gfx);
        }
    }
    gViewIndex = 0;
    gfx = VsResults_Draw(Env_DrawWater(Gfx_FillCourseBackground(Env_DrawBackground(gfx), gCourseID)));
    if (gGameState == 0x36) {
        if (gFadeTransitionDone == 1) {
            Audio_PlayRetireJingle();
        }
        VsResults_UpdateInput();
    } else {
        VsResults_GoToNextScreen();
    }
    return gfx;
}

/* Draws the title, the races won and the four lines, the marked one last. */
Gfx *VsResults_Draw(Gfx *gfx) {
    s32 i;
    struct VsResultsItem *item;
    char buf[0x20];

    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x35, 0x26, 0xD6, 0x1A);
    gfx = Gfx_DrawPanel(gfx, 0, 0x49, 0x49, 0xAE, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, 0x49, 0x5A, 0xAE, 0x19);
    for (i = 0; i < 4; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x49, i * 0x12 + 0x8C, 0xAE, 0x10);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, 0x12, 0x46, 0x2A, 0);
    gfx = Font_DrawString(gfx, 2, "1P", 0x63, 0x4B);
    gfx = Font_DrawString(gfx, 2, "2P", 0xCA, 0x4B);
    gfx = Font_DrawString(gfx, 2, "-", 0x99, 0x5F);
    gfx = Menu_DrawTextImage(gfx, 0, 0x15, 0x90, 0x4D, 0);
    gfx = Font_DrawNumberRight(gfx, 0, gVersusWins[0], 0x63, 0x5C);
    sprintf(buf, "%d", gVersusWins[1]);
    gfx = Font_DrawString(gfx, 0, buf, 0xC1, 0x5C);
    for (i = 0, item = gVsResultsItems; i < 4; i++) {
        if (i != gVsResultsCursor) {
            gfx = Menu_DrawTextImage(gfx, 1, item->text, item->shiftX + 0x8A, i * 0x12 + 0x8F, 0);
        }
        item++;
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    item = &gVsResultsItems[gVsResultsCursor];
    gfx = Menu_DrawTextImage(gfx, 1, item->text, item->shiftX + 0x8A, gVsResultsCursor * 0x12 + 0x8F, 0);
    return gfx;
}


/* Begins to leave the screen for a game state: starts the wipe and fades the music. */
void VsResults_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x37;
    gScreen = 0x12;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(FADE_WIPE_OVER, 1, 0);
    if (gNextGameState == 2) {
        Audio_FadeOutScene(0);
        return;
    }
    if (gNextGameState == 0xA) {
        Audio_FadeOutScene(1);
        return;
    }
    if (gNextGameState == 0x14) {
        Audio_FadeOutScene(0xA);
        return;
    }
    if (gNextGameState == 0x28) {
        Audio_FadeOutScene(7);
    }
}

/* Moves the mark up and down and takes the choice, for both players. */
void VsResults_UpdateInput(void) {

    if (gMergedInput.pressed & 0xB000) {
        VsResults_Leave(gVsResultsNextStates[gVsResultsCursor]);
        Audio_PlayEvent(0x11, 0);
        return;
    }
    if (gMergedInput.pressed & 0x800) {
        gVsResultsCursor -= 1;
        if (gVsResultsCursor < 0) {
            gVsResultsCursor = 3;
        }
        Audio_PlayEvent(0x10, 0);
        return;
    }
    if (gMergedInput.pressed & 0x400) {
        gVsResultsCursor += 1;
        if (gVsResultsCursor == 4) {
            gVsResultsCursor = 0;
        }
        Audio_PlayEvent(0x10, 0);
    }
}


/* Enters the chosen screen when the wipe is over. */
void VsResults_GoToNextScreen(void) {
    if (gFadeTransitionDone == 1) {
        switch (gNextGameState) {                       /* irregular */
        case 2:
            Mode_StartTitle();
            return;
        case 40:
            Game_StartRace();
            return;
        case 10:
            Mode_StartRiderSelect();
            return;
        case 20:
            Mode_StartCourseSelect();
            break;
        }
    }
}
