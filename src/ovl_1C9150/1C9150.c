#include "common.h"
#include "fade.h"
#include "font.h"

/*
 * CHANGE CONDITIONS: the waves, the number of misses allowed and the number of laps, for each of the three
 * circuits (gConditions). Game state 0x44, and 0x45 while it is left. Entered from the options through
 * Mode_StartChangeConditions. The items are NORMAL, HARD, EXPERT in the first row and DEFAULTS, END in the second. A circuit
 * is open if its bit in gSaveFlags is set. gStateStep is 0 while an item is chosen, 1 to 3 while one of the
 * three settings is changed.
 */

struct ConditionsItem { /* 0x0 */ s16 shiftX; /* 0x4 */ s32 text; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F550[];
extern Gfx segment1_dl_6F628[];
extern s32 gDifficulty;
extern struct InputRecord gInput[];
extern s32 gConditions[][3];
extern s32 gDefaultConditions[][3];
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void Conditions_Leave(s32 nextState);
Gfx *Conditions_Draw(Gfx *gfx);
void Conditions_UpdateInput(void);
extern s32 gViewIndex;
extern s16 gFadeTransitionDone;
extern s8 gSaveFlags;

struct ConditionsItem gConditionsItems[5] = { { 0, 0x16 }, { 0, 0x17 }, { -0x10, 0x18 }, { 0, 0x5C },
    { 0, 0x3F } };
s32 gConditionsSettingTexts[3] = { 0x21, 0x29, 0x2A };
s32 gConditionsWaveTexts[4] = { 0x22, 0x23, 0x24, 0x25 };
/* OFF and ON, for a fourth setting that there is no more */
s32 gConditionsSwitchTexts[5] = { 0x38, 0x37, -1, -1, -1 };
/* the least and the greatest value of each setting */
s32 gConditionsLimits[3][2] = { { 0, 3 }, { 1, 5 }, { 3, 9 } };
s32 gConditionsSavedColumn = -1; /* the column to return to in the first row */
s32 gConditionsOpenCount = -1;   /* number of open circuits */
s32 gConditionsColumn;
s32 gConditionsRow;
s32 gConditionsSetting; /* 0 waves, 1 misses, 2 laps */
s32 gConditionsItemOpen[6];

/* Finds out which circuits are open and marks the first item that is. */
void Conditions_Init(void) {
    s32 i;

    if ((gStateChanged != 0) && (gGameState == 0x44)) {
        for (i = 0; i < 6; i++) {
            gConditionsItemOpen[i] = 0;
        }
        gConditionsItemOpen[3] = gConditionsItemOpen[4] = 1;
        if (gSaveFlags & 1) {
            gConditionsItemOpen[0] = 1;
        }
        if (gSaveFlags & 2) {
            gConditionsItemOpen[1] = 1;
        }
        if (gSaveFlags & 4) {
            gConditionsItemOpen[2] = 1;
        }
        for (i = 0; i < 5; i++) {
            if (gConditionsItemOpen[i] != 0) {
                break;
            }
        }
        if (i == 3) {
            gConditionsColumn = 1;
            gConditionsRow = 1;
        } else {
            gConditionsColumn = i % 3;
            gConditionsRow = i / 3;
        }
        gConditionsOpenCount = 0;
        for (i = 0; i < 3; i++) {
            if (gConditionsItemOpen[i] != 0) {
                gConditionsOpenCount += 1;
            }
        }
        if (gConditionsOpenCount == 0) {
            gConditionsItemOpen[3] = 0;
        }
    }
}

/* One frame of the screen: draws it and reads the buttons, or saves and goes back to the options when the
 * fade is over. */
Gfx *Conditions_Run(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x44) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = Conditions_Draw(gfx);
    if (gGameState == 0x44) {
        Conditions_UpdateInput();
    } else if (gFadeTransitionDone == 1) {
        Save_WriteRaceOptions();
        Mode_StartOptions();
    }
    return gfx;
}

/* The buttons: the directions move between the open items; A, Z or Start enters a circuit and goes from
 * one setting to the next, B goes back; left and right change a setting. */
void Conditions_UpdateInput(void) {
    s32 i;
    s32 j;
    s32 playSound;
    s32 item;
    s32 *limits;
    s32 *value;

    playSound = 0;
    if (gInput[2].pressed & 0xB000) {
        switch (gStateStep) {
        case 0:
            playSound = 1;
            item = gConditionsRow * 3 + gConditionsColumn;
            if (item == 4) {
                Conditions_Leave(0x3C);
            } else if (item == 3) {
                for (i = 0; i < 3; i++) {
                    for (j = 0; j < 3; j++) {
                        gConditions[i][j] = gDefaultConditions[i][j];
                    }
                }
            } else {
                gStateStep = 1;
                gConditionsSetting = 0;
            }
            break;
        case 1:
            playSound = 1;
            gStateStep = 2;
            gConditionsSetting = 1;
            break;
        case 2:
            playSound = 1;
            gStateStep = 3;
            gConditionsSetting = 2;
            break;
        case 3:
            playSound = 1;
            gStateStep = 0;
            break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x11, 0);
        }
    } else if (gInput[2].pressed & 0x4000) {
        switch (gStateStep) {
        case 0:
            playSound = 1;
            Conditions_Leave(0x3C);
            break;
        case 1:
            playSound = 1;
            gStateStep = 0;
            gConditionsSetting = 0;
            break;
        case 2:
            playSound = 1;
            gStateStep = 1;
            gConditionsSetting = 0;
            break;
        case 3:
            playSound = 1;
            gStateStep = 2;
            gConditionsSetting = 1;
            break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x16, 0);
        }
    } else if (gInput->pressed & 0x800) {
        if (gStateStep == 0) {
            playSound = 1;
            if ((gConditionsRow == 1) && (gConditionsSavedColumn != -1)) {
                gConditionsColumn = gConditionsSavedColumn;
            }
            if ((gConditionsOpenCount == 1) && (gConditionsRow == 1)) {
                gConditionsColumn = 0;
            } else if ((gConditionsOpenCount == 3) && (gConditionsRow == 0) && (gConditionsColumn == 2)) {
                gConditionsColumn = 1;
            }
            gConditionsRow -= 1;
            if (gConditionsRow < 0) {
                gConditionsRow = 1;
            }
            while (1) {
                item = gConditionsRow * 3 + gConditionsColumn;
                if (gConditionsItemOpen[item] != 0) {
                    break;
                }
                gConditionsRow -= 1;
                if (gConditionsRow < 0) {
                    gConditionsRow = 1;
                }
            }
            if (gConditionsRow == 1) {
                if (gConditionsOpenCount == 3) {
                    gConditionsSavedColumn = gConditionsColumn;
                }
                if ((gConditionsOpenCount == 3) && (gConditionsColumn == 2)) {
                    gConditionsColumn = 1;
                }
            }
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & 0x400) {
        if (gStateStep == 0) {
            playSound = 1;
            if ((gConditionsRow == 1) && (gConditionsSavedColumn != -1)) {
                gConditionsColumn = gConditionsSavedColumn;
                gConditionsSavedColumn = -1;
            }
            if ((gConditionsOpenCount == 1) && (gConditionsRow == 1)) {
                gConditionsColumn = 0;
            } else if ((gConditionsOpenCount == 3) && (gConditionsRow == 0) && (gConditionsColumn == 2)) {
                gConditionsColumn = 1;
            }
            gConditionsRow += 1;
            if (gConditionsRow >= 2) {
                gConditionsRow = 0;
            }
            while (1) {
                item = gConditionsRow * 3 + gConditionsColumn;
                if (gConditionsItemOpen[item] != 0) {
                    break;
                }
                gConditionsRow += 1;
                if (gConditionsRow >= 2) {
                    gConditionsRow = 0;
                }
            }
            if (gConditionsRow == 1) {
                if (gConditionsOpenCount == 3) {
                    gConditionsSavedColumn = gConditionsColumn;
                }
                if ((gConditionsOpenCount == 3) && (gConditionsColumn == 2)) {
                    gConditionsColumn = 1;
                }
            }
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & 0x200) {
        switch (gStateStep) {
        case 0:
            playSound = 1;
            gConditionsColumn -= 1;
            if (gConditionsColumn < 0) {
                if (gConditionsRow == 0) {
                    gConditionsColumn = 2;
                } else {
                    gConditionsColumn = 1;
                }
            }
            while (1) {
                item = gConditionsRow * 3 + gConditionsColumn;
                if (gConditionsItemOpen[item] != 0) {
                    gConditionsSavedColumn = -1;
                    break;
                }
                gConditionsColumn -= 1;
                if (gConditionsColumn < 0) {
                    if (gConditionsRow == 0) {
                        gConditionsColumn = 2;
                    } else {
                        gConditionsColumn = 1;
                    }
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            item = gConditionsRow * 3 + gConditionsColumn;
            limits = gConditionsLimits[gConditionsSetting];
            value = &gConditions[item][gConditionsSetting];
            playSound = 1;
            *value -= 1;
            if (*value < limits[0]) {
                *value = limits[1];
            }
            break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & 0x100) {
        switch (gStateStep) {
        case 0:
            playSound = 1;
            gConditionsColumn += 1;
            if (gConditionsRow == 0) {
                if (gConditionsColumn >= 3) {
                    gConditionsColumn = 0;
                }
            } else {
                if (gConditionsColumn >= 2) {
                    gConditionsColumn = 0;
                }
            }
            while (1) {
                item = gConditionsRow * 3 + gConditionsColumn;
                if (gConditionsItemOpen[item] != 0) {
                    gConditionsSavedColumn = -1;
                    break;
                }
                gConditionsColumn += 1;
                if (gConditionsRow == 0) {
                    if (gConditionsColumn >= 3) {
                        gConditionsColumn = 0;
                    }
                } else {
                    if (gConditionsColumn >= 2) {
                        gConditionsColumn = 0;
                    }
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            item = gConditionsRow * 3 + gConditionsColumn;
            limits = gConditionsLimits[gConditionsSetting];
            value = &gConditions[item][gConditionsSetting];
            playSound = 1;
            *value += 1;
            if (*value > limits[1]) {
                *value = limits[0];
            }
            break;
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    }
}

/* Draws the items and the three settings of the marked circuit. A setting that is not the default pulses
 * in another colour, and other waves than the default bring the warning that records will not be saved. */
Gfx *Conditions_Draw(Gfx *gfx) {
    s32 i;
    s32 style;
    s32 changed;
    s32 *value;
    struct ConditionsItem *item;
    s32 id;
    s32 isNumber;
    s32 marked;
    s32 shown;
    s8 buf[0x18];

    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < 3; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, i * 0x59 + 0x1C, 0x45, 0x56, 0x10);
    }
    gfx = Gfx_DrawPanel(gfx, 0, 0xA4, 0x5A, 0x56, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, 0x46, 0x5A, 0x56, 0x10);
    for (i = 0; i < 3; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x1C, i * 0x14 + 0x7D, 0x9C, 0x10);
        gfx = Gfx_DrawPanel(gfx, 0, 0xBB, i * 0x14 + 0x7C, 0x69, 0x10);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, 0x10, 0x26, 0x27, 0);
    marked = gConditionsRow * 3 + gConditionsColumn;
    for (i = 0; i < 5; i++) {
        item = &gConditionsItems[i];
        if (i == marked) {
            style = 6;
        } else if (gConditionsItemOpen[i] == 0) {
            style = 7;
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (i == 4) {
            gfx = Menu_DrawTextImage(gfx, 1, item->text, 0xC1, 0x5D, 0);
        } else if (i == 3) {
            gfx = Menu_DrawTextImage(gfx, 1, item->text, 0x50, 0x5D, 0);
        } else {
            gfx = Menu_DrawTextImage(gfx, 1, item->text, i * 0x61 + item->shiftX + 0x2C, 0x48, 0);
        }
    }
    if ((marked != 4) && (marked != 3)) {
        value = gConditions[marked];
        for (i = 0; i < 3; i++, value++) {
            if (gStateStep != 0) {
                if (i == gConditionsSetting) {
                    style = 6;
                } else if (*value == -1) {
                    style = 7;
                } else {
                    style = 0;
                }
            } else {
                if (*value == -1) {
                    style = 7;
                } else {
                    style = 0;
                }
            }
            gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, 1, gConditionsSettingTexts[i], 0x29, i * 0x14 + 0x80, 0);
            gfx = Font_DrawString(gfx, 2, ">", 0xA7, i * 0x14 + 0x7F);
            if (gStateStep != 0) {
                if (i == gConditionsSetting) {
                    if (*value == gDefaultConditions[marked][i]) {
                        style = 6;
                    } else {
                        style = 4;
                    }
                } else if (*value == -1) {
                    style = 7;
                } else {
                    style = 0;
                }
            } else {
                if (*value == -1) {
                    style = 7;
                } else {
                    style = 0;
                }
            }
            if (i == 0) {
                isNumber = 0;
                if (*value == -1) {
                    shown = 0;
                } else {
                    shown = *value;
                }
                id = gConditionsWaveTexts[shown];
            } else if (i == 1) {
                isNumber = 1;
                if (*value == -1) {
                    shown = 1;
                } else {
                    shown = *value;
                }
                sprintf(buf, "%d", shown);
            } else if (i == 2) {
                isNumber = 1;
                if (*value == -1) {
                    shown = 1;
                } else {
                    shown = *value;
                }
                sprintf(buf, "%d", shown);
            } else {
                isNumber = 0;
                if (*value == -1) {
                    shown = 0;
                } else {
                    shown = *value;
                }
                id = gConditionsSwitchTexts[shown];
            }
            gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            if (isNumber == 0) {
                gfx = Menu_DrawTextImage(gfx, 1, id, 0xC6, i * 0x14 + 0x7F, 0);
            } else {
                gfx = Font_DrawString(gfx, 2, buf, 0xC6, i * 0x14 + 0x7F);
            }
        }
        changed = 0;
        if ((&gDifficulty != gConditions[marked]) && (gConditions[marked][0] != gDefaultConditions[marked][0])) {
            changed = 1;
        }
        if (changed != 0) {
            gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, 1, 0x41, 0x1C, 0xCA, 0);
            gfx = Menu_DrawTextImage(gfx, 1, 0x44, 0x62, 0xCA, 0);
        }
    }
    return gfx;
}


/* Begins to leave the screen for a game state: starts the fade. */
void Conditions_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x45;
    gScreen = 0xE;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(FADE_OUT_TO_BLACK, 4, 0);
    Menu_AddBanner(0, 0);
}
