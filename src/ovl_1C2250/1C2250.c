/* The time records of a course after time trials (game states 50 and 51): the three best times, the present
 * time if it is not among them, and the best lap. In reverse mode there is one best time and no best lap. */
#include "common.h"
#include "menu.h"

struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[4]; };
struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern struct InputRecord gMergedInput;
Gfx *TimeRecords_DrawTable(Gfx *gfx);
void TimeRecords_Run(void);
extern s32 gStateChanged;
extern s32 gGameState;
extern s32 gPreviousGameState;
extern s32 gViewIndex;
extern s32 gCourseID;
extern struct S_801CE5F8 *gMenuPool;
extern s32 gTimeRecordRank;

Vp gTimeRecordsViewport = {{{ 640, 480, 511, 0 }, { 640, 480, 511, 0 }}};
s32 gTimeRecordsLevelTexts[3] = { 3, 0x11, 0x12 };
s32 gTimeRecordsCourseNameShift[9] = { 0, 0, 0xC, -8, 0xC, 0x14, 0, 4, -8 };
s32 gTimeRecordsStep;                               /* 0 start, 1 slide in, 2 wait, 3 slide out, 4 leave */
s32 gTimeRecordsEvenRowX;
s32 gTimeRecordsOddRowX;
s32 gTimeRecordsLeaveTimer;
u16 gTimeRecordsPerspNorm;
struct TimeRecord { /* 0x00 */ s32 time; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s32 difficulty; /* 0x10 */ s8 initials[4]; };
struct RaceRider { /* 0x000 */ char pad0[0x19C]; /* 0x19C */ s32 raceTime; /* 0x1A0 */ char pad1A0[0x1D8]; };
struct S_1C2250_3 { /* 0x0000 */ char pad0[0xC80]; /* 0x0C80 */ Mtx unkC80[8][3]; };
extern Gfx segment1_dl_6F488[];
extern Gfx segment1_dl_6F628[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80[];
extern Vp gMenuPoolSeg_1280[];
extern s32 gPlayer1Craft;
extern s32 gRacerRiders[];
extern s32 gCourseNameLargeTexts[];
extern s16 gReverseCourses;
extern struct TimeRecord gTimeRecords[][3];
extern struct TimeRecord gLapRecords[];
extern struct TimeRecord gReverseRecords[];
extern s32 gIsNewLapRecord;
extern struct RaceRider gRaceRiders[];
extern s32 gUseCustomWatercraft;
extern s32 gDifficulty;
extern s8 gFontDigitShift[];

/* Starts the screen (the rows slide in only after initials were entered), and places the rider picture of
 * each row. */
void TimeRecords_Update(void) {
    s32 i;
    s32 x;
    f32 scale[4][4];
    f32 view[4][4];
    f32 model[4][4];
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    if ((gStateChanged != 0) && (gGameState == 0x32)) {
        if (gPreviousGameState == 0x64) {
            gTimeRecordsStep = 0;
            gTimeRecordsEvenRowX = 0x140;
            gTimeRecordsOddRowX = -0x108;
        } else {
            gTimeRecordsStep = 2;
            gTimeRecordsEvenRowX = 0x14;
            gTimeRecordsOddRowX = 0x14;
        }
    }
    Mtx_Perspective(&gMenuPool->unkA40, &gTimeRecordsPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.025f);
    Mtx_LookAt(viewFixed, view, 500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    Mtx_ToFloat(scaleFixed, scale);
    Mtx_Multiply(view, scale, model);
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            x = gTimeRecordsOddRowX;
        } else {
            x = gTimeRecordsEvenRowX;
        }
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        gMenuPool->unk1280[i] = gTimeRecordsViewport;
        gMenuPool->unk1280[i].vp.vtrans[0] = (x + 0x38) << 2;
        gMenuPool->unk1280[i].vp.vtrans[1] = (i * 0x12 + 0x66) << 2;
    }
    if (gTimeRecordRank == 0) {
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        gMenuPool->unk1280[i] = gTimeRecordsViewport;
        gMenuPool->unk1280[i].vp.vtrans[0] = (gTimeRecordsOddRowX + 0x38) << 2;
        gMenuPool->unk1280[i].vp.vtrans[1] = 0xAA << 2;
        i++;
    }
    if (gTimeRecordRank == 0) {
        x = gTimeRecordsEvenRowX;
    } else {
        x = gTimeRecordsOddRowX;
    }
    Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
    gMenuPool->unk1280[i] = gTimeRecordsViewport;
    gMenuPool->unk1280[i].vp.vtrans[0] = (x + 0x38) << 2;
    gMenuPool->unk1280[i].vp.vtrans[1] = 0xCE << 2;
}

/* Draws the screen over the course and runs its steps. */
Gfx *TimeRecords_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if ((gGameState == 0x32) && (gPreviousGameState != 0x64)) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = Env_DrawBackground(gfx);
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = TimeRecords_DrawTable(gfx);
    if (gGameState == 0x32) {
        TimeRecords_Run();
    }
    return gfx;
}

/* Draws the rows: rank, rider, N or C for normal or custom watercraft settings, level, initials and time.
 * New records blink. */
Gfx *TimeRecords_DrawTable(Gfx *gfx) {
    s32 i;
    s32 x;
    s32 lapRowX;
    s32 style;
    struct TimeRecord *record;
    s8 buf[4];

    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, gTimeRecordsEvenRowX + 8, 0x1E, 0x108, 0x18);
    gfx = Gfx_DrawPanel(gfx, 0, gTimeRecordsOddRowX + 8, 0x44, 0x108, 0x10);
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            x = gTimeRecordsOddRowX;
        } else {
            x = gTimeRecordsEvenRowX;
        }
        gfx = Gfx_DrawPanel(gfx, 0, x + 8, i * 0x12 + 0x5A, 0x108, 0x10);
    }
    if (gTimeRecordRank == 0) {
        gfx = Gfx_DrawPanel(gfx, 0, gTimeRecordsOddRowX + 8, 0x93, 0x108, 0xA);
        gfx = Gfx_DrawPanel(gfx, 0, gTimeRecordsOddRowX + 8, 0x9E, 0x108, 0x10);
    }
    if (gTimeRecordRank == 0) {
        lapRowX = gTimeRecordsEvenRowX;
    } else {
        lapRowX = gTimeRecordsOddRowX;
    }
    gfx = Gfx_DrawPanel(gfx, 0, lapRowX + 8, 0xB7, 0x108, 0xA);
    gfx = Gfx_DrawPanel(gfx, 0, lapRowX + 8, 0xC2, 0x108, 0x10);
    gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            x = gTimeRecordsOddRowX;
        } else {
            x = gTimeRecordsEvenRowX;
        }
        gfx = Rect_Fill(gfx, x + 0x28, i * 0x12 + 0x5C, x + 0x42, i * 0x12 + 0x68);
    }
    if (gTimeRecordRank == 0) {
        gfx = Rect_Fill(gfx, gTimeRecordsOddRowX + 0x28, 0xA0, gTimeRecordsOddRowX + 0x42, 0xAC);
    }
    gfx = Rect_Fill(gfx, lapRowX + 0x28, 0xC4, lapRowX + 0x42, 0xD0);
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 310, 218);
    gImmp1(gfx++, G_RDPHALF_1, gTimeRecordsPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    for (i = 0; i < 3; i++) {
        if (gReverseCourses != 0) {
            record = &gReverseRecords[gCourseID];
        } else {
            record = &gTimeRecords[gCourseID][i];
        }
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (gReverseCourses != 0) {
            if (i == 0) {
                gfx = Model_DrawWatercraft(gfx, record->rider, 0, 0, ((struct S_1C2250_3 *) gMenuPool)->unkC80[i]);
            }
        } else {
            gfx = Model_DrawWatercraft(gfx, record->rider, 0, 0, ((struct S_1C2250_3 *) gMenuPool)->unkC80[i]);
        }
    }
    if (gTimeRecordRank == 0) {
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, gRacerRiders[gPlayer1Craft], 0, 0, ((struct S_1C2250_3 *) gMenuPool)->unkC80[i]);
        i++;
    }
    if (gReverseCourses == 0) {
        record = &gLapRecords[gCourseID];
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, record->rider, 0, 0, ((struct S_1C2250_3 *) gMenuPool)->unkC80[i]);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, gCourseNameLargeTexts[gCourseID], gTimeRecordsCourseNameShift[gCourseID] + gTimeRecordsEvenRowX + 0x38, 0x21, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RANK, gTimeRecordsOddRowX + 0x17, 0x47, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_LEVEL, gTimeRecordsOddRowX + 0x4B, 0x47, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RIDER, gTimeRecordsOddRowX + 0x87, 0x47, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_TIME, gTimeRecordsOddRowX + 0xDA, 0x47, 0);
    if (gTimeRecordRank == 0) {
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_CURRENT_TIME, gTimeRecordsOddRowX + 0x12, 0x94, 0);
    }
    gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_BEST_LAP, lapRowX + 0x12, 0xB8, 0);
    for (i = 0; i < 3; i++) {
        if (gReverseCourses != 0) {
            if (i == 0) {
                if (gTimeRecordRank != 0) {
                    style = 4;
                } else {
                    style = 0;
                }
            } else {
                style = 7;
            }
        } else if (gTimeRecordRank != 0) {
            if (gTimeRecordRank == 1) {
                if (i == gTimeRecordRank - 1) {
                    style = 4;
                } else {
                    style = 0;
                }
            } else {
                if (i == gTimeRecordRank - 1) {
                    style = 6;
                } else {
                    style = 0;
                }
            }
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (gReverseCourses != 0) {
            record = &gReverseRecords[gCourseID];
        } else {
            record = &gTimeRecords[gCourseID][i];
        }
        if (i & 1) {
            x = gTimeRecordsOddRowX;
        } else {
            x = gTimeRecordsEvenRowX;
        }
        sprintf(buf, "%1d", i + 1);
        gfx = Font_DrawString(gfx, 2, buf, gFontDigitShift[i + 1] + x + 0x11, i * 0x12 + 0x5C);
        if (gReverseCourses != 0) {
            if (i == 0) {
                if (record->customMachine == 0) {
                    sprintf(buf, "%s", "N");
                } else {
                    sprintf(buf, "%s", "C");
                }
                gfx = Font_DrawString(gfx, 1, buf, x + 0x3B, i * 0x12 + 0x5C);
                gfx = Font_DrawString(gfx, 2, record->initials, x + 0x87, i * 0x12 + 0x5C);
                gfx = Font_DrawTime(gfx, 2, record->time, x + 0xC6, i * 0x12 + 0x5C);
            } else {
                gfx = Font_DrawString(gfx, 2, "---", x + 0x87, i * 0x12 + 0x5C);
                gfx = Font_DrawString(gfx, 2, "-'--@---", x + 0xC6, i * 0x12 + 0x5C);
            }
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_REVERSE, x + 0x4B, i * 0x12 + 0x5D, 0);
        } else {
            if (record->customMachine == 0) {
                sprintf(buf, "%s", "N");
            } else {
                sprintf(buf, "%s", "C");
            }
            gfx = Font_DrawString(gfx, 1, buf, x + 0x3B, i * 0x12 + 0x5C);
            gfx = Font_DrawString(gfx, 2, record->initials, x + 0x87, i * 0x12 + 0x5C);
            gfx = Font_DrawTime(gfx, 2, record->time, x + 0xC6, i * 0x12 + 0x5C);
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, gTimeRecordsLevelTexts[record->difficulty], x + 0x4B, i * 0x12 + 0x5D, 0);
        }
    }
    if (gTimeRecordRank == 0) {
        gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (gUseCustomWatercraft == 0) {
            sprintf(buf, "%s", "N");
        } else {
            sprintf(buf, "%s", "C");
        }
        gfx = Font_DrawString(gfx, 1, buf, gTimeRecordsOddRowX + 0x3B, 0xA0);
        gfx = Font_DrawTime(gfx, 2, gRaceRiders[gPlayer1Craft].raceTime, gTimeRecordsOddRowX + 0xC6, 0xA0);
        if (gReverseCourses != 0) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_REVERSE, gTimeRecordsOddRowX + 0x4B, 0xA0, 0);
        } else {
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, gTimeRecordsLevelTexts[gDifficulty], gTimeRecordsOddRowX + 0x4B, 0xA1, 0);
        }
    }
    if (gReverseCourses != 0) {
        gfx = Font_SetStyle(gfx, 7, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_DrawString(gfx, 2, "---", lapRowX + 0x87, 0xC4);
        gfx = Font_DrawString(gfx, 2, "-'--@---", lapRowX + 0xC6, 0xC4);
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_REVERSE, lapRowX + 0x4B, 0xC5, 0);
    } else {
        if (gIsNewLapRecord != 0) {
            gfx = Font_SetStyle(gfx, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        record = &gLapRecords[gCourseID];
        if (record->customMachine == 0) {
            sprintf(buf, "%s", "N");
        } else {
            sprintf(buf, "%s", "C");
        }
        gfx = Font_DrawString(gfx, 1, buf, lapRowX + 0x3B, 0xC4);
        gfx = Font_DrawString(gfx, 2, record->initials, lapRowX + 0x87, 0xC4);
        gfx = Font_DrawTime(gfx, 2, record->time, lapRowX + 0xC6, 0xC4);
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, gTimeRecordsLevelTexts[record->difficulty], lapRowX + 0x4B, 0xC5, 0);
    }
    return gfx;
}

/* Slides the rows in, waits for A, Z or START, slides them out and starts the retry menu. */
void TimeRecords_Run(void) {
    s32 playSlideSound;

    playSlideSound = 0;
    switch (gTimeRecordsStep) {
    case 0:
        gTimeRecordsStep = 1;
        break;
    case 1:
        gTimeRecordsEvenRowX -= 0x14;
        if (gTimeRecordsEvenRowX < 0x14) {
            gTimeRecordsStep = 2;
            gTimeRecordsEvenRowX = 0x14;
        }
        gTimeRecordsOddRowX = 0x28 - gTimeRecordsEvenRowX;
        break;
    case 2:
        if (gMergedInput.pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
            playSlideSound = 1;
            gTimeRecordsStep = 3;
        }
        break;
    case 3:
        gTimeRecordsEvenRowX -= 0x14;
        if (gTimeRecordsEvenRowX < -0x108) {
            gTimeRecordsStep = 4;
            gTimeRecordsEvenRowX = -0x108;
            gTimeRecordsLeaveTimer = 0;
        }
        gTimeRecordsOddRowX = 0x28 - gTimeRecordsEvenRowX;
        break;
    case 4:
        gTimeRecordsLeaveTimer += 1;
        if (gTimeRecordsLeaveTimer >= 3) {
            Mode_StartAfterRaceMenu();
        }
        break;
    }
    if (playSlideSound != 0) {
        Audio_PlayEvent(0x31, 0);
    }
}
