/* The menu after a race (game states 80 and 81): RETRY, WATERCRAFT SELECT, COURSE SELECT, QUIT GAME; after
 * a lost championship RESTART CIRCUIT and QUIT GAME. */
#include "common.h"
#include "menu.h"

struct RetryMenuItem { /* 0x0 */ s16 x; /* 0x4 */ s32 text; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

struct GameSettings { /* 0x00 */ s32 mode; /* 0x04 */ s16 players; /* 0x06 */ s16 riders; /* 0x08 */ s32 waveLevel; /* 0x0C */ s32 missesAllowed; /* 0x10 */ s32 laps; /* 0x14 */ s32 handicap; };

extern Gfx segment1_dl_6F628[];
Gfx *RetryMenu_DrawItems(Gfx *gfx);
extern s32 gViewIndex;
extern s32 gCourseID;
extern s16 gFadeTransitionDone;
extern s32 gTimeRecordRank;
extern s32 gIsNewLapRecord;
extern s16 gReverseCourses;
extern s32 gStuntRecordRank;
extern s32 gChampionshipStarted;
extern s32 gRound;
extern s32 gDifficulty;
void RetryMenu_Init(void);
extern s32 gGameState;
extern s32 gStateChanged;
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateStep;
extern s32 gStateTimer;
void RetryMenu_Update(void);
void RetryMenu_Leave(s32 nextState);
extern struct GameSettings gGameSettings;
extern struct InputRecord gInput[];

s32 gRetryMenuCursor = 0;
struct RetryMenuItem gRetryMenuItems[4] = { { 8, 0x2C }, { -0x27, 0x2D }, { -0x16, 0x2E }, { -3,
    0x2F } };
struct RetryMenuItem gRetryMenuCircuitItems[2] = { { -0x19, 0x64 }, { -3, 0x2F } };
s32 gRetryMenuNextStates[4] = { 0x28, 0xA, 0x14, 2 };
s32 gRetryMenuCircuitNextStates[2] = { 0x1E, 2 };
s32 gRetryMenuMusicStarted = 0;
s32 gRetryMenuSlidIn;
s32 gRetryMenuOddRowX;
s32 gRetryMenuEvenRowX;
s32 gRetryMenuNumItems;

/* Starts the screen. */
void RetryMenu_Update(void) {
    if ((gStateChanged != 0) && (gGameState == 0x50)) {
        RetryMenu_Init();
    }
}

/* Sets the number of items. They slide in after a table of records or game over, else they stand at once. */
void RetryMenu_Init(void) {
    s32 noSlide;

    gRetryMenuNumItems = 4;
    noSlide = 0;
    if (gGameSettings.mode == 4) {
        if (gPreviousGameState == 0x43) {
            goto block_6;
        }
    } else if ((gPreviousGameState != 0x64) && (gPreviousGameState != 0x32) && (gPreviousGameState != 0x39)) {
block_6:
        noSlide = 1;
    }
    if (gGameSettings.mode == 4) {
        gRetryMenuNumItems = 2;
    }
    if (noSlide != 0) {
        gRetryMenuSlidIn = 1;
        gRetryMenuOddRowX = gRetryMenuEvenRowX = 0x4C;
        return;
    }
    gRetryMenuSlidIn = 0;
    gRetryMenuOddRowX = 0x140;
    gRetryMenuEvenRowX = -0xA9;
    Audio_PlayEvent(0x31, 0);
}

/* Draws the menu over the course and handles its input. After the fade-out saves new records and starts the
 * chosen screen. */
Gfx *RetryMenu_Draw(Gfx *gfx) {
    s32 clearScreen;

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if ((gGameState == 0x50)) {
            switch (gPreviousGameState) {
            case 0x32:
            case 0x39:
            case 0x64:
                break;
            default:
            clearScreen = 0;
            if (gGameSettings.mode == 4) {
                if (gPreviousGameState == 0x43) {
                    clearScreen = 1;
                }
            } else {
                clearScreen = 1;
            }
            if (clearScreen != 0) {
                osViBlack(0);
                gfx = Gfx_ClearFrameBuffers(gfx);
                return gfx;
            }
                break;
            }
        }
    }
    gViewIndex = 0;
    gfx = Env_DrawBackground(gfx);
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = RetryMenu_DrawItems(gfx);
    if (gGameState == 0x50) {
        RetryMenu_HandleInput();
    } else if (gFadeTransitionDone == 1) {
        if (gGameSettings.mode == 0) {
            if ((gTimeRecordRank != 0) || (gIsNewLapRecord != 0)) {
                if (gReverseCourses != 0) {
                    Save_WriteReverseRecord(gCourseID);
                } else {
                    Save_WriteTimeRecords(gCourseID);
                }
            }
        } else if ((gGameSettings.mode == 0xB) && (gStuntRecordRank != 0)) {
            Save_WriteStuntRecords(gCourseID);
        }
        switch (gNextGameState) {
        case 30:
            gChampionshipStarted = 1;
            gRound = 0;
            if (gDifficulty == 0) {
                gRound = 1;
            }
            Mode_StartCourseIntro();
            break;
        case 40:
            Game_StartRace();
            break;
        case 10:
            Mode_StartRiderSelect();
            break;
        case 20:
            Mode_StartCourseSelect();
            break;
        case 2:
            Mode_StartTitle();
            break;
        }
    }
    return gfx;
}

/* Draws the items; the chosen one blinks. */
Gfx *RetryMenu_DrawItems(Gfx *gfx) {
    s32 i;
    s32 x;
    s32 y;
    struct RetryMenuItem *item;

    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < gRetryMenuNumItems; i++) {
        if (i & 1) {
            x = gRetryMenuOddRowX;
        } else {
            x = gRetryMenuEvenRowX;
        }
        gfx = Gfx_DrawPanel(gfx, 0, x + 8, i * 0x12 + 0x61, 0xA9, 0x10);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (gGameSettings.mode == 4) {
        item = gRetryMenuCircuitItems;
    } else {
        item = gRetryMenuItems;
    }
    for (i = 0; i < gRetryMenuNumItems; i++, item++) {
        if (i != gRetryMenuCursor) {
            if (i & 1) {
                x = gRetryMenuOddRowX;
            } else {
                x = gRetryMenuEvenRowX;
            }
            y = i * 0x12 + 0x64;
            if (1) {}
            gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, item->text, x + 0x3C + item->x, y, 0);
        }
    }
    i = gRetryMenuCursor;
    if (i & 1) {
        x = gRetryMenuOddRowX;
    } else {
        x = gRetryMenuEvenRowX;
    }
    if (gGameSettings.mode == 4) {
        item = &gRetryMenuCircuitItems[i];
    } else {
        item = &gRetryMenuItems[i];
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, item->text, x + 0x3C + item->x, i * 0x12 + 0x64, 0);
    return gfx;
}


/* Fades out; nextState is the game state that follows. */
void RetryMenu_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x51;
    gScreen = 0xD;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(5, 1, 0);
    Menu_AddBanner(BANNER_NONE, 0);
    if (gNextGameState == 2) {
        Audio_FadeOutScene(0);
        return;
    }
    if (gNextGameState == 0x14) {
        Audio_FadeOutScene(0xA);
        return;
    }
    if (gNextGameState == 0xA) {
        Audio_FadeOutScene(1);
        return;
    }
    if (gNextGameState == 0x28) {
        Audio_FadeOutScene(7);
    }
}

/* Slides the items in, then handles the buttons. */
void RetryMenu_HandleInput(void) {
    if (gRetryMenuSlidIn == 0) {
        gRetryMenuOddRowX -= 0x14;
        if (gRetryMenuOddRowX < 0x4C) {
            gRetryMenuSlidIn = 1;
            gRetryMenuOddRowX = 0x4C;
        }
        gRetryMenuEvenRowX = 0x98 - gRetryMenuOddRowX;
        return;
    }
    if (gRetryMenuMusicStarted == 0) {
        gRetryMenuMusicStarted = 1;
        Audio_PlayRetireJingle();
    }
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        if (gGameSettings.mode == 4) {
            RetryMenu_Leave(gRetryMenuCircuitNextStates[gRetryMenuCursor]);
        } else {
            RetryMenu_Leave(gRetryMenuNextStates[gRetryMenuCursor]);
        }
        Audio_PlayEvent(0x11, 0);
    } else if (gInput->pressed & U_JPAD) {
        gRetryMenuCursor -= 1;
        if (gRetryMenuCursor < 0) {
            gRetryMenuCursor = gRetryMenuNumItems - 1;
        }
        Audio_PlayEvent(0x10, 0);
    } else if (gInput->pressed & D_JPAD) {
        gRetryMenuCursor += 1;
        if (gRetryMenuCursor >= gRetryMenuNumItems) {
            gRetryMenuCursor = 0;
        }
        Audio_PlayEvent(0x10, 0);
    }
}
