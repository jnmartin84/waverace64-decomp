/* The game over screen of a championship (game states 90 and 91), in the same overlay as the race results:
 * the letters GAME OVER come out of the water, below them the points needed and the points reached. */
#include "common.h"
#include "menu.h"

struct LetterAnimation { /* 0x00 */ s16 numFrames; /* 0x04 */ void *poses; /* 0x08 */ void *tracks[8]; };
struct LetterPose { /* 0x0 */ s16 posX; /* 0x2 */ s16 posY; /* 0x4 */ s16 posZ; /* 0x6 */ s8 forwardX; /* 0x7 */ s8 forwardY; /* 0x8 */ s8 forwardZ; /* 0x9 */ s8 upX; /* 0xA */ s8 upY; /* 0xB */ s8 upZ; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[0x10]; /* 0x1380 */ Mtx unk1380[8]; };
extern s32 gTotalPoints[];
extern s32 gPlayer1Craft;
extern s16 gPointsToAdvance[][8];
extern s32 gDifficulty;
extern s32 gRound;
extern u8 records_anim_0[];
extern u8 records_anim_1[];
extern s16 gChampionshipCourses[][8];
extern s32 gTimeRecordRanks[];
extern s32 gNewLapRecords[];
extern struct S_801CE5F8 *gMenuPool;
extern struct InputRecord gInput[];
void func_802C79F4_ovl_1BFF50(void);
extern Gfx segment1_dl_6F628[];
Gfx *GameOver_DrawLetters(Gfx *gfx);
void GameOver_Run(void);
extern s32 gStateChanged;
extern s32 gViewIndex;
extern s32 gCourseID;
extern Mtx gIdentityMtx;
extern s32 gGameState;
extern s16 gFadeTransitionDone;
extern Gfx segment1_dl_6F6C0[];
extern Mtx gMenuPoolSeg_1380[];

s32 gGameOverFrame = 0;
s32 D_802C7AA4_ovl_1BFF50 = 0;
Gfx *gGameOverLetterModels[2][4] = { { (Gfx *) 0x0808EB68, (Gfx *) 0x08091C40, (Gfx *) 0x080924E0, (Gfx *)
    0x0808F878 }, { (Gfx *) 0x08092D80, (Gfx *) 0x080940A0, (Gfx *) 0x0808FE58, (Gfx *) 0x08091C40 } };
s32 gGameOverStep = 0;                              /* see GameOver_Run */
s32 gGameOverNeededX = 0x140;
s32 gGameOverPointsX = -0xD0;
f32 gGameOverLetterSurfaced[8];
s32 gGameOverPoints;
s32 gGameOverPointsNeeded;
struct LetterAnimation *gGameOverAnimations[2];
s16 *gGameOverTracks[2][8];
struct LetterPose *gGameOverPoses[2];
s32 gGameOverEndTimer;
s32 gGameOverNewTimeRecord;
s32 gGameOverNewLapRecord;

/* Loads the two animations of the letters, and builds the matrix of each letter for the present frame. A
 * letter makes a wave when it comes out of the water. */
void GameOver_Update(void) {
    s32 i;
    s32 j;
    s32 course;
    s32 pose;
    s32 animation;
    struct LetterPose *poses;
    s16 *track;
    f32 x;
    f32 y;
    f32 z;

    if ((gStateChanged != 0) && (gGameState == 0x5A)) {
        gGameOverPoints = gTotalPoints[gPlayer1Craft];
        gGameOverPointsNeeded = gPointsToAdvance[gDifficulty][gRound];
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                gGameOverAnimations[i] = Segment_ToPointer(records_anim_0);
            } else {
                gGameOverAnimations[i] = Segment_ToPointer(records_anim_1);
            }
            for (j = 0; j < 8; j++) {
                gGameOverTracks[i][j] = Segment_ToPointer(gGameOverAnimations[i]->tracks[j]);
            }
            gGameOverPoses[i] = Segment_ToPointer(gGameOverAnimations[i]->poses);
        }
        gGameOverNewTimeRecord = gGameOverNewLapRecord = 0;
        for (j = 0; j < gRound + 1; j++) {
            course = gChampionshipCourses[gDifficulty][j];
            if (gTimeRecordRanks[course] != 0) {
                gGameOverNewTimeRecord = 1;
            }
            if (gNewLapRecords[course] != 0) {
                gGameOverNewLapRecord = 1;
            }
        }
        for (j = 0; j < 8; j++) { gGameOverLetterSurfaced[j] = 0.0f; }
    }
    if ((gGameOverStep != 2) && (gGameOverStep != 3)) {
        animation = 1;
    } else {
        animation = 0;
    }
    for (j = 0; j < 8; j++) {
        track = gGameOverTracks[animation][j];
        track += gGameOverFrame;
        pose = *track;
        poses = gGameOverPoses[animation];
        poses += pose;
        x = poses->posX / 10.0f;
        y = poses->posY / 10.0f;
        z = poses->posZ / 10.0f;
        if ((y >= 0.0f) && (gGameOverLetterSurfaced[j] == 0) && (gGameOverFrame > 0)) {
            gGameOverLetterSurfaced[j] = 1.0f;
            Wave_SetHeight(x, z, 0x32);
        }
        Model_MakePoseMatrix(&gMenuPool->unk1380[j], poses->forwardX, poses->forwardY, poses->forwardZ, poses->upX, poses->upY, poses->upZ, x, y, z, 0.05f);
    }
}

/* Draws the course, the letters and the points, and runs the steps. */
Gfx *GameOver_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
    }
    gfx = Gfx_ClearDrawBuffer(gfx);
    gViewIndex = 0;
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawBackground(gfx);
    if ((gGameOverStep == 2) || (gGameOverStep == 3) || (gGameOverStep == 4)) {
        gfx = GameOver_DrawLetters(gfx);
    }
    gSPMatrix(gfx++, &gIdentityMtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Gfx_DrawCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = GameOver_DrawPoints(gfx);
    if (gGameState == 0x5A) {
        GameOver_Run();
    } else if (gFadeTransitionDone == 1) {
        Mode_StartTitle();
    }
    return gfx;
}

/* Draws the eight letters. */
Gfx *GameOver_DrawLetters(Gfx *gfx) {
    s32 i;

    gSPDisplayList(gfx++, segment1_dl_6F6C0);
    for (i = 0; i < 8; i++) {
        gSPMatrix(gfx++, &gMenuPoolSeg_1380[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gGameOverLetterModels[0][i]);
    }
    return gfx;
}

/* Draws POINTS NEEDED TO ADVANCE and YOUR POINTS. */
Gfx *GameOver_DrawPoints(Gfx *gfx) {
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, gGameOverNeededX, 0x91, 0xD0, 0xF);
    gfx = Gfx_DrawPanel(gfx, 0, gGameOverPointsX, 0xA6, 0xD0, 0xF);
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS_NEEDED, gGameOverNeededX + 0xA, 0x93, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_YOUR_POINTS, gGameOverPointsX + 0xA, 0xA8, 0);
    gfx = Font_DrawNumberRight(gfx, 2, gGameOverPointsNeeded, gGameOverNeededX + 0xBA, 0x93);
    gfx = Font_DrawNumberRight(gfx, 2, gGameOverPoints, gGameOverPointsX + 0xBA, 0xA8);
    return gfx;
}

/* Runs the steps: 0 the points slide in, 1 and 2 the letters come up, 3 waits for a button, 4 letters and
 * points leave. Then the initials are entered if there was a new record, else the retry menu follows. */
void GameOver_Run(void) {
    s32 numDone;

    switch (gGameOverStep) {
    case 0:
        gGameOverNeededX -= 0x1E;
        if (gGameOverNeededX < 0x38) {
            gGameOverStep = 1;
            gGameOverNeededX = 0x38;
        }
        break;
    case 1:
        gGameOverStep = 2;
        break;
    case 2:
        gGameOverFrame += 1;
        if (gGameOverFrame == gGameOverAnimations[0]->numFrames) {
            gGameOverFrame = gGameOverFrame - 1;
            gGameOverStep = 3;
        }
        break;
    case 3:
        if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
            gGameOverStep = 4;
            gGameOverFrame = 0;
            gGameOverEndTimer = 0;
        }
        break;
    case 4:
        numDone = 0;
        gGameOverNeededX -= 0x1E;
        if (gGameOverNeededX < -0xD0) {
            numDone = 1;
            gGameOverNeededX = -0xD0;
        }
        gGameOverFrame += 1;
        if (gGameOverFrame == gGameOverAnimations[1]->numFrames) {
            numDone += 1;
            gGameOverFrame = gGameOverFrame - 1;
        }
        if (numDone == 2) {
            gGameOverEndTimer += 1;
        }
        if (gGameOverEndTimer >= 4) {
            if ((gGameOverNewTimeRecord != 0) || (gGameOverNewLapRecord != 0)) {
                Mode_StartRecordNameEntry();
            } else {
                Mode_StartAfterRaceMenu();
            }
        }
        break;
    }
    gGameOverPointsX = 0x70 - gGameOverNeededX;
}

/* Does nothing; no C code calls it. */
void func_802C79F4_ovl_1BFF50(void) {

}
