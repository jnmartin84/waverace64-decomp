/* The table of the three best scores of a course after a ride in stunt mode (game state 57). The rows slide
 * in from both sides: even rows from the right, odd rows from the left. */
#include "common.h"
#include "menu.h"

struct S_B1880_0 {
    /* 0x0000 */ char pad0[0xA40];
    /* 0x0A40 */ Mtx unkA40;
    /* 0x0A80 */ Mtx unkA80[8];
    /* 0x0C80 */ Mtx unkC80[8][3];
    /* 0x1280 */ Vp unk1280[16];
};

struct StuntRecord {
    /* 0x0 */ s32 score;
    /* 0x4 */ s32 rider;
    /* 0x8 */ s32 customMachine;
    /* 0xC */ s8 initials[4];
}; /* size = 0x10 */

extern Gfx segment1_dl_6F488[];
extern Gfx segment1_dl_6F628[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80[];
extern Vp gMenuPoolSeg_1280[];
extern s32 gPlayer1Craft;
extern s32 gCourseID;
extern s32 gRacerRiders[];
extern s32 gCourseNameLargeTexts[];
extern s32 gStuntScore;
extern struct StuntRecord gStuntRecords[][3];
extern s32 gUseCustomWatercraft;
extern s8 gFontDigitShift[];
extern s32 gViewIndex;
extern s32 gStuntRecordRank;
extern struct S_B1880_0 *gMenuPool;
extern s32 gStateChanged;
extern u16 gInput[2];

void Menu_UpdateStuntRecords(void);
Gfx *Menu_DrawStuntRecords(Gfx *gfx);
void Menu_RunStuntRecords(void);
Gfx *Menu_DrawStuntRecordsTable(Gfx *gfx);

/* .data, 0x80226340-0x8022637F */
Vp gStuntRecordsViewport = { { { 640, 480, G_MAXZ / 2, 0 }, { 640, 480, G_MAXZ / 2, 0 } } };
s32 gStuntRecordsCourseNameShift[9] = { 0, 0, 12, -8, 12, 20, 0, 4, -8 }; /* shift of the course name, by course */

/* .bss, 0x802288F0-0x8022890F */
s32 gStuntRecordsStep;                              /* 0 start, 1 slide in, 2 wait, 3 slide out, 4 leave */
s32 gStuntRecordsLeaveTimer;
s32 gStuntRecordsEvenRowX;
s32 gStuntRecordsOddRowX;
u16 gStuntRecordsPerspNorm;

/* Starts the screen, and places the rider picture of each row. A fourth row shows the present score if it
 * is not among the best three. */
void Menu_UpdateStuntRecords(void) {
    s32 i;
    s32 x;
    f32 scale[4][4];
    f32 view[4][4];
    f32 model[4][4];
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    if (gStateChanged != 0) {
        gStuntRecordsLeaveTimer = 0;
        gStuntRecordsStep = 0;
        gStuntRecordsEvenRowX = 0x140;
        gStuntRecordsOddRowX = -0x108;
    }
    Mtx_Perspective(&gMenuPool->unkA40, &gStuntRecordsPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.025f);
    Mtx_LookAt(viewFixed, view, 500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    Mtx_ToFloat(scaleFixed, scale);
    Mtx_Multiply(view, scale, model);
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            x = gStuntRecordsOddRowX;
        } else {
            x = gStuntRecordsEvenRowX;
        }
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        gMenuPool->unk1280[i] = gStuntRecordsViewport;
        gMenuPool->unk1280[i].vp.vtrans[0] = (x + 0x38) << 2;
        gMenuPool->unk1280[i].vp.vtrans[1] = (i * 18 + 0x7A) << 2;
    }
    if (gStuntRecordRank == 0) {
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        gMenuPool->unk1280[i] = gStuntRecordsViewport;
        gMenuPool->unk1280[i].vp.vtrans[0] = (gStuntRecordsOddRowX + 0x38) << 2;
        gMenuPool->unk1280[i].vp.vtrans[1] = 0xCE << 2;
    }
}

/* Draws the screen over the course and runs its steps. */
Gfx *Menu_DrawStuntRecords(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
    }
    gViewIndex = 0;
    gfx = Env_DrawBackground(gfx);
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = Menu_DrawStuntRecordsTable(gfx);
    Menu_RunStuntRecords();
    return gfx;
}

/* Slides the rows in, waits for A, Z or START, slides them out and starts the retry menu. */
void Menu_RunStuntRecords(void) {
    s32 playSlideSound = 0;

    switch (gStuntRecordsStep) {
    case 0:
        playSlideSound = 1;
        gStuntRecordsStep = 1;
        break;
    case 1:
        gStuntRecordsEvenRowX -= 0x14;
        if (gStuntRecordsEvenRowX < 0x14) {
            gStuntRecordsStep = 2;
            gStuntRecordsEvenRowX = 0x14;
        }
        break;
    case 2:
        if (gInput[1] & (A_BUTTON | Z_TRIG | START_BUTTON)) {
            gStuntRecordsStep = 3;
            playSlideSound = 1;
        }
        break;
    case 3:
        gStuntRecordsEvenRowX -= 0x14;
        if (gStuntRecordsEvenRowX < -0x108) {
            gStuntRecordsEvenRowX = -0x108;
            gStuntRecordsStep = 4;
            gStuntRecordsLeaveTimer = 0;
        }
        break;
    case 4:
        gStuntRecordsLeaveTimer++;
        if (gStuntRecordsLeaveTimer > 2) {
            Mode_StartAfterRaceMenu();
        }
        break;
    }
    if (playSlideSound != 0) {
        Audio_PlayEvent(0x31, 0);
    }
    gStuntRecordsOddRowX = 0x28 - gStuntRecordsEvenRowX;
}

/* Draws the rows: rank, rider, N or C for normal or custom watercraft settings, initials and score. A new
 * best score blinks in another style than a new second or third. */
Gfx *Menu_DrawStuntRecordsTable(Gfx *gfx) {
    s32 i;
    s32 x;
    struct StuntRecord *record;
    s32 style;
    s8 buf[4];

    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, gStuntRecordsEvenRowX + 8, 0x1E, 0x108, 0x18);
    gfx = Gfx_DrawPanel(gfx, 0, gStuntRecordsOddRowX + 8, 0x58, 0x108, 0x10);
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            x = gStuntRecordsOddRowX;
        } else {
            x = gStuntRecordsEvenRowX;
        }
        gfx = Gfx_DrawPanel(gfx, 0, x + 8, i * 0x12 + 0x6E, 0x108, 0x10);
    }
    if (gStuntRecordRank == 0) {
        gfx = Gfx_DrawPanel(gfx, 0, gStuntRecordsOddRowX + 8, 0xB7, 0x108, 0xA);
        gfx = Gfx_DrawPanel(gfx, 0, gStuntRecordsOddRowX + 8, 0xC2, 0x108, 0x10);
    }
    gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
    for (i = 0; i < 3; i++) {
        if (i & 1) {
            x = gStuntRecordsOddRowX;
        } else {
            x = gStuntRecordsEvenRowX;
        }
        gfx = Rect_Fill(gfx, x + 0x28, i * 0x12 + 0x70, x + 0x42, i * 0x12 + 0x7C);
    }
    if (gStuntRecordRank == 0) {
        gfx = Rect_Fill(gfx, gStuntRecordsOddRowX + 0x28, 0xC4, gStuntRecordsOddRowX + 0x42, 0xD0);
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 310, 218);
    gImmp1(gfx++, G_RDPHALF_1, gStuntRecordsPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    for (i = 0; i < 3; i++) {
        record = &gStuntRecords[gCourseID][i];
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, record->rider, 0, 0, gMenuPool->unkC80[i]);
    }
    if (gStuntRecordRank == 0) {
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, gRacerRiders[gPlayer1Craft], 0, 0, gMenuPool->unkC80[i]);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, gCourseNameLargeTexts[gCourseID], gStuntRecordsCourseNameShift[gCourseID] + gStuntRecordsEvenRowX + 0x38, 0x21, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RANK, gStuntRecordsOddRowX + 0x17, 0x5B, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RIDER, gStuntRecordsOddRowX + 0x77, 0x5B, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_SCORE, gStuntRecordsOddRowX + 0xDA, 0x5B, 0);
    if (gStuntRecordRank == 0) {
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_CURRENT_SCORE, gStuntRecordsOddRowX + 0x12, 0xB8, 0);
    }
    for (i = 0; i < 3; i++) {
        if (gStuntRecordRank != 0) {
            if (gStuntRecordRank == 1) {
                if (i + 1 == gStuntRecordRank) {
                    style = 4;
                } else {
                    style = 0;
                }
            } else {
                if (i + 1 == gStuntRecordRank) {
                    style = 6;
                } else {
                    style = 0;
                }
            }
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        record = &gStuntRecords[gCourseID][i];
        if (i & 1) {
            x = gStuntRecordsOddRowX;
        } else {
            x = gStuntRecordsEvenRowX;
        }
        sprintf(buf, "%1d", i + 1);
        gfx = Font_DrawString(gfx, 2, buf, gFontDigitShift[i + 1] + x + 0x11, i * 0x12 + 0x70);
        if (record->customMachine == 0) {
            sprintf(buf, "%s", "N");
        } else {
            sprintf(buf, "%s", "C");
        }
        gfx = Font_DrawString(gfx, 1, buf, x + 0x3B, i * 0x12 + 0x70);
        gfx = Font_DrawString(gfx, 2, record->initials, x + 0x77, i * 0x12 + 0x70);
        gfx = Gfx_DrawFiveDigits(gfx, 2, record->score, x + 0xD0, i * 0x12 + 0x70);
    }
    if (gStuntRecordRank == 0) {
        gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (gUseCustomWatercraft == 0) {
            sprintf(buf, "%s", "N");
        } else {
            sprintf(buf, "%s", "C");
        }
        gfx = Font_DrawString(gfx, 1, buf, gStuntRecordsOddRowX + 0x3B, 0xC4);
        gfx = Gfx_DrawFiveDigits(gfx, 2, gStuntScore, gStuntRecordsOddRowX + 0xD0, 0xC4);
    }
    return gfx;
}
