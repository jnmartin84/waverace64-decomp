#include "common.h"

/*
 * The menu that opens over a race when a player presses Start. While it is open the race stands still, because
 * gRiderControl is 0. gCurrentPauseMenuOption is the marked line, -1 when the menu is closed; gPauseMenuLineCount the number of lines;
 * gPauseResult what was chosen; gPauseAllowed allows the menu; gPausePlayer is the player who opened it, 1 or 2.
 */

/* PauseItem.action */
enum PauseAction {
    /* 0 */ PAUSE_CONTINUE,
    /* 1 */ PAUSE_QUIT_GAME,
    /* 2 */ PAUSE_RETIRE,
    /* 3 */ PAUSE_RESTART,
    /* 4 */ PAUSE_WATERCRAFT_SELECT,
    /* 5 */ PAUSE_COURSE_SELECT,
    /* 6 */ PAUSE_START_RACE,
    /* 7 */ PAUSE_RESTART_CIRCUIT
};

struct PauseItem {
    /* 0x0 */ u16 action;
    /* 0x2 */ s16 shiftX;
    /* 0x4 */ s32 text;
}; /* size = 0x8 */

struct InputRecord {
    /* 0x00 */ u16 held;
    /* 0x02 */ u16 pressed;
    /* 0x04 */ char pad4[0x18];
}; /* size = 0x1C */

extern s32 gCourseID;
extern s32 gRaceClockStopped;
extern s32 gPlayers;
extern s32 gGameSettings;
extern s16 gCurrentPauseMenuOption;
extern s16 gPauseMenuLineCount;
extern s16 gPauseResult;
extern s16 gPauseAllowed;
extern s16 gPausePlayer;
extern s32 gRiderControl;
extern struct InputRecord gInput[];
void func_802C744C(s32);
void PauseMenu_Open(void);
void PauseMenu_Close(void);

/* .data, 0x80226BA0-0x80226C0F: the entries of the pause menu, one list for each kind of race.
 * shiftX moves the text to the right, text is its number in kind 1 of Menu_DrawTextImage. */
/* two players, and every other kind of race */
struct PauseItem gPauseItemsVs[2] = {
    { PAUSE_CONTINUE, 0, 0x30 },
    { PAUSE_RETIRE, 7, 0x31 },
};
/* a race of the championship */
struct PauseItem gPauseItemsChampionship[4] = {
    { PAUSE_CONTINUE, 0, 0x30 },
    { PAUSE_RETIRE, 7, 0x31 },
    { PAUSE_RESTART_CIRCUIT, -25, 0x64 },
    { PAUSE_QUIT_GAME, -3, 0x2F },
};
/* the warm-up at Dolphin Park before the championship */
struct PauseItem gPauseItemsWarmUp[3] = {
    { PAUSE_CONTINUE, 0, 0x30 },
    { PAUSE_START_RACE, -24, 0x45 },
    { PAUSE_QUIT_GAME, -3, 0x2F },
};
/* time trials and the stunt game */
struct PauseItem gPauseItemsTimeTrials[5] = {
    { PAUSE_CONTINUE, 0, 0x30 },
    { PAUSE_RESTART, 2, 0x32 },
    { PAUSE_WATERCRAFT_SELECT, -39, 0x2D },
    { PAUSE_COURSE_SELECT, -22, 0x2E },
    { PAUSE_QUIT_GAME, -3, 0x2F },
};

s32 gPauseSavedRunState; /* .bss: gRiderControl as it was before the menu opened */

/* Runs the menu for one frame and draws it: opens it on Start, moves the mark up and down, and carries out
 * the chosen line. command is 1 for choose, 2 for up, 3 for down. With two players only the one who opened
 * the menu can use it. */
Gfx *PauseMenu_Update(Gfx *gfx) {
    s32 i;
    s32 start;
    s32 command;
    s32 playSound;
    s32 y[3];
    struct PauseItem *item;

    playSound = 0;
    if (gCurrentPauseMenuOption == -1) {
        if (gPauseResult != 0) {
            gPauseResult = 0;
        }
        if (gPauseAllowed != 0) {
            start = 0;
            if (gPlayers == 1) {
                if (gInput[0].pressed & 0x1000) {
                    start = 1;
                    gPausePlayer = 1;
                    Menu_AddBanner(3, 2);
                    Menu_AddBanner(3, 3);
                }
            } else if (gInput[0].pressed & 0x1000) {
                start = 1;
                gPausePlayer = 1;
                Menu_AddBanner(3, 4);
                Menu_AddBanner(3, 5);
            } else if (gInput[1].pressed & 0x1000) {
                start = 1;
                gPausePlayer = 2;
                Menu_AddBanner(3, 6);
                Menu_AddBanner(3, 7);
            }
            if (start != 0) {
                gCurrentPauseMenuOption = 0;
                if (gGameSettings == 4 && gCourseID == 0) { gCurrentPauseMenuOption = 1; }
                gPauseSavedRunState = gRiderControl;
                gRiderControl = 0;
                if (gGameSettings == 0 || gGameSettings == 0xB) {
                    gPauseMenuLineCount = 5;
                } else if (gGameSettings == 4) {
                    if (gCourseID == 0) {
                        gPauseMenuLineCount = 3;
                    } else {
                        gPauseMenuLineCount = 4;
                    }
                } else {
                    gPauseMenuLineCount = 2;
                }
                Audio_Pause();
                Audio_PlayEvent(0x20, 0);
            }
        }
    } else {
        command = 0;
        if (gPauseResult == 0) {
            if (gPlayers == 1) {
                if (gInput[0].pressed & 0xB000) {
                    command = 1;
                } else if (gInput[0].pressed & 0x800) {
                    command = 2;
                } else if (gInput[0].pressed & 0x400) {
                    command = 3;
                }
            } else if (gPausePlayer == 1) {
                if (gInput[0].pressed & 0xB000) {
                    command = 1;
                } else if (gInput[0].pressed & 0x800) {
                    command = 2;
                } else if (gInput[0].pressed & 0x400) {
                    command = 3;
                }
            } else {
                if (gInput[1].pressed & 0xB000) {
                    command = 1;
                } else if (gInput[1].pressed & 0x800) {
                    command = 2;
                } else if (gInput[1].pressed & 0x400) {
                    command = 3;
                }
            }
        }
        switch (command) {
        case 1:
            if (gGameSettings == 0 || gGameSettings == 0xB) {
                item = &gPauseItemsTimeTrials[gCurrentPauseMenuOption];
            } else if (gGameSettings == 4) {
                if (gCourseID == 0) {
                    item = &gPauseItemsWarmUp[gCurrentPauseMenuOption];
                } else {
                    item = &gPauseItemsChampionship[gCurrentPauseMenuOption];
                }
            } else {
                item = &gPauseItemsVs[gCurrentPauseMenuOption];
            }
            switch (item->action) {
            case PAUSE_CONTINUE:
                gCurrentPauseMenuOption = -1;
                gRiderControl = gPauseSavedRunState;
                gPauseResult = 0;
                break;
            case PAUSE_QUIT_GAME:
                gPauseResult = 4;
                playSound = 1;
                gRaceClockStopped = 1;
                func_802C744C(2);
                break;
            case PAUSE_RETIRE:
                gCurrentPauseMenuOption = -1;
                gRiderControl = gPauseSavedRunState;
                if (gPausePlayer == 1) {
                    gPauseResult = 1;
                } else {
                    gPauseResult = 2;
                }
                break;
            case PAUSE_RESTART:
                gPauseResult = 3;
                gRaceClockStopped = 1;
                func_802C744C(0x28);
                break;
            case PAUSE_WATERCRAFT_SELECT:
                gPauseResult = 5;
                gRaceClockStopped = 1;
                func_802C744C(0xA);
                break;
            case PAUSE_COURSE_SELECT:
                gPauseResult = 6;
                gRaceClockStopped = 1;
                func_802C744C(0x14);
                break;
            case PAUSE_START_RACE:
                gPauseResult = 7;
                gRaceClockStopped = 1;
                func_802C744C(0x1E);
                break;
            case PAUSE_RESTART_CIRCUIT:
                gPauseResult = 8;
                gRaceClockStopped = 1;
                func_802C744C(0x1E);
                break;
            }
            Audio_Resume();
            if (playSound != 0) {
                Audio_PlayEvent(0x11, 0);
            }
            break;
        case 2:
            gCurrentPauseMenuOption--;
            if (gCurrentPauseMenuOption < 0) {
                gCurrentPauseMenuOption = gPauseMenuLineCount - 1;
            }
            Audio_PlayEvent(0x10, 0);
            break;
        case 3:
            gCurrentPauseMenuOption++;
            if (gCurrentPauseMenuOption == gPauseMenuLineCount) {
                gCurrentPauseMenuOption = 0;
            }
            Audio_PlayEvent(0x10, 0);
            break;
        }
    }
    if (gPlayers == 1) {
        y[0] = 0x41;
    } else if (gPausePlayer == 1) {
        y[0] = 0x28;
    } else {
        y[0] = 0x96;
    }
    if (gCurrentPauseMenuOption != -1) {
        if (gPlayers == 1) {
            gfx = Rect_DrawBlended(gfx, 8, 0x14, 0x137, 0xDB, 0, 0, 0, 0xA0);
        } else {
            gfx = Rect_DrawBlended(gfx, 8, 0xC, 0x137, 0xE5, 0, 0, 0, 0xA0);
        }
        for (i = 0; i < gPauseMenuLineCount; i++) {
            if (gGameSettings == 0 || gGameSettings == 0xB) {
                item = &gPauseItemsTimeTrials[i];
            } else if (gGameSettings == 4) {
                if (gCourseID == 0) {
                    item = &gPauseItemsWarmUp[i];
                } else {
                    item = &gPauseItemsChampionship[i];
                }
            } else {
                item = &gPauseItemsVs[i];
            }
            gfx = Font_SetStyle(gfx, i == gCurrentPauseMenuOption ? 6 : 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, 1, item->text, item->shiftX + 0x80, y[0] + i * 0xF + 0x1E, 0);
        }
        gfx = Menu_DrawBanners(gfx);
    }
    return gfx;
}


/* Opens the menu for player 1 without a button. */
void PauseMenu_Open(void) {
    gPausePlayer = 1;
    gCurrentPauseMenuOption = 0;
    gPauseSavedRunState = gRiderControl;
    gRiderControl = 0;
}


/* Closes the menu and lets the race go on. */
void PauseMenu_Close(void) {
    gCurrentPauseMenuOption = -1;
    gRiderControl = gPauseSavedRunState;
    gPauseResult = 0;
}
