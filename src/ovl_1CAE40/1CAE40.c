/* The ERASE COURSE RECORDS screen of the options (game states 70 and 71): TIME or SCORE, then a course,
 * then EXECUTE or CANCEL. gStateStep is the step: 0 kind of record, 1 course, 2 confirm. */
#include "common.h"
#include "menu.h"

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void EraseRecords_Leave(s32 nextState);
Gfx *EraseRecords_DrawScreen(Gfx *gfx);
void EraseRecords_HandleInput(void);
extern s32 gViewIndex;
extern s16 gFadeTransitionDone;
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F550[];
extern Gfx segment1_dl_6F628[];
extern s32 gCourseNameSmallTexts[];
extern s32 gMenuCourseOrder[];
extern struct InputRecord gInput[];

s32 gEraseRecordsCategory = 0;                      /* 0 TIME, 1 SCORE, 2 END */
s32 gEraseRecordsCourseCursor = 0;
s32 gEraseRecordsConfirm = 1;                       /* 0 EXECUTE, 1 CANCEL */
s32 gEraseRecordsCategoryTexts[3] = { 3, 0x3E, 0x3F };
s32 gEraseRecordsConfirmTexts[2] = { 4, 5 };
s32 gEraseRecordsCategoryShift[3] = { 0, -6, 2 };
s32 gEraseRecordsCourseShift[9] = { 0, 1, 5, -0xA, 5, 9, 1, -0xA, -4 };
s32 D_802C64B0_ovl_1CAE40[4];

/* Draws the screen and handles its input. After the fade-out returns to the options. */
Gfx *EraseRecords_Draw(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x46) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = EraseRecords_DrawScreen(gfx);
    if (gGameState == 0x46) {
        EraseRecords_HandleInput();
    } else if (gFadeTransitionDone == 1) {
        Mode_StartOptions();
    }
    return gfx;
}

/* Draws the three rows of choices. What cannot be chosen is grey; Dolphin Park has no times. */
Gfx *EraseRecords_DrawScreen(Gfx *gfx) {
    s32 i;
    s32 style;

    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < 3; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, i * 0x59 + 0x1C, 0x3A, 0x56, 0x10);
    }
    for (i = 0; i < 9; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, (i / 5) * 0x85 + 0x1C, (i % 5) * 0x12 + 0x55, 0x83, 0x10);
    }
    gfx = Gfx_DrawPanel(gfx, 0, 0x42, 0xB5, 0x5A, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, 0xA4, 0xB5, 0x5A, 0x10);
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_ERASE_COURSE_RECORDS, 0x20, 0x1D, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_ENTER, 0x57, 0xCE, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_GO_BACK, 0xA9, 0xCE, 0);
    for (i = 0; i < 3; i++) {
        if (i == gEraseRecordsCategory) {
            style = 6;
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gEraseRecordsCategoryTexts[i], gEraseRecordsCategoryShift[i] + i * 0x59 + 0x34, 0x3D, 0);
    }
    for (i = 0; i < 9; i++) {
        if (gStateStep == 0) {
            if (gEraseRecordsCategory == 0) {
                if (i == 0) {
                    style = 7;
                } else {
                    style = 0;
                }
            } else {
                style = 0;
            }
        } else if (gEraseRecordsCategory == 0) {
            if (i == 0) {
                style = 7;
            } else if (i == gEraseRecordsCourseCursor) {
                style = 6;
            } else {
                style = 0;
            }
        } else if (i == gEraseRecordsCourseCursor) {
            style = 6;
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gCourseNameSmallTexts[gMenuCourseOrder[i]], gEraseRecordsCourseShift[gMenuCourseOrder[i]] + (i / 5) * 0x85 + 0x37, (i % 5) * 0x12 + 0x58, 0);
    }
    for (i = 0; i < 2; i++) {
        if (gStateStep == 2) {
            if (i == gEraseRecordsConfirm) {
                style = 6;
            } else {
                style = 0;
            }
        } else {
            style = 7;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gEraseRecordsConfirmTexts[i], i * 0x61 + 0x52, 0xB8, 0);
    }
    return gfx;
}


/* Fades out; nextState is the game state that follows. */
void EraseRecords_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x47;
    gScreen = 0x10;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(1, 4, 0);
}

/* Handles the buttons for the present step. The courses stand in two columns of five and four, so left and
 * right move by five. */
void EraseRecords_HandleInput(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        switch (gStateStep) {
            case 0:
                sound = 1;
                if (gEraseRecordsCategory == 2) {
                    EraseRecords_Leave(0x3C);
                } else if (gEraseRecordsCategory == 0) {
                    gEraseRecordsCourseCursor = 1;
                    gStateStep = 1;
                } else {
                    gEraseRecordsCourseCursor = 0;
                    gStateStep = 1;
                }
                break;
            case 1:
                gStateStep = 2;
                gEraseRecordsConfirm = 1;
                Audio_PlaySaveMenuVoice(3);
                break;
            case 2:
                sound = 1;
                gStateStep = 1;
                if (gEraseRecordsConfirm == 0) {
                    sound = 2;
                    if (gEraseRecordsCategory == 0) {
                        Save_ResetTimeRecords(gMenuCourseOrder[gEraseRecordsCourseCursor]);
                    } else {
                        Save_ResetStuntRecords(gMenuCourseOrder[gEraseRecordsCourseCursor]);
                    }
                }
                break;
        }
        if (sound == 1) {
            Audio_PlayEvent(0x11, 0);
        } else if (sound == 2) {
            Audio_PlayEvent(0x37, 0);
        }
    } else if (gInput->pressed & B_BUTTON) {
        switch (gStateStep) {
            case 0:
                sound = 1;
                EraseRecords_Leave(0x3C);
                break;
            case 1:
                sound = 1;
                gStateStep = 0;
                break;
            case 2:
                sound = 1;
                gStateStep = 1;
                break;
        }
        if (sound != 0) {
            Audio_PlayEvent(0x16, 0);
        }
    } else if (gInput->pressed & U_JPAD) {
        switch (gStateStep) {
            case 1:
                sound = 1;
                gEraseRecordsCourseCursor -= 1;
                if (gEraseRecordsCategory == 0) {
                    if (gEraseRecordsCourseCursor <= 0) {
                        gEraseRecordsCourseCursor = 8;
                    }
                } else if (gEraseRecordsCourseCursor < 0) {
                    gEraseRecordsCourseCursor = 8;
                }
                break;
        }
        if (sound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & D_JPAD) {
        switch (gStateStep) {
            case 1:
                sound = 1;
                gEraseRecordsCourseCursor += 1;
                if (gEraseRecordsCategory == 0) {
                    if (gEraseRecordsCourseCursor >= 9) {
                        gEraseRecordsCourseCursor = 1;
                    }
                } else if (gEraseRecordsCourseCursor >= 9) {
                    gEraseRecordsCourseCursor = 0;
                }
                break;
        }
        if (sound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & L_JPAD) {
        switch (gStateStep) {
            case 0:
                sound = 1;
                gEraseRecordsCategory -= 1;
                if (gEraseRecordsCategory < 0) {
                    gEraseRecordsCategory = 2;
                }
                break;
            case 1:
                sound = 1;
                if (((gEraseRecordsCategory != 0) || (gEraseRecordsCourseCursor != 5)) && (gEraseRecordsCourseCursor != 4)) {
                    gEraseRecordsCourseCursor -= 5;
                    if (gEraseRecordsCourseCursor < 0) {
                        gEraseRecordsCourseCursor += 0xA;
                    }
                }
                break;
            case 2:
                sound = 1;
                gEraseRecordsConfirm -= 1;
                if (gEraseRecordsConfirm < 0) {
                    gEraseRecordsConfirm = 1;
                }
                break;
        }
        if (sound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput->pressed & R_JPAD) {
        switch (gStateStep) {
            case 0:
                sound = 1;
                gEraseRecordsCategory += 1;
                if (gEraseRecordsCategory == 3) {
                    gEraseRecordsCategory = 0;
                }
                break;
            case 1:
                sound = 1;
                if (((gEraseRecordsCategory != 0) || (gEraseRecordsCourseCursor != 5)) && (gEraseRecordsCourseCursor != 4)) {
                    gEraseRecordsCourseCursor += 5;
                    if (gEraseRecordsCourseCursor >= 9) {
                        gEraseRecordsCourseCursor -= 0xA;
                    }
                }
                break;
            case 2:
                sound = 1;
                gEraseRecordsConfirm += 1;
                if (gEraseRecordsConfirm >= 2) {
                    gEraseRecordsConfirm = 0;
                }
                break;
        }
        if (sound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    }
}
