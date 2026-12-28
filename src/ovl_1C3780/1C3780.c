#include "common.h"
#include "font.h"

/*
 * The screen after a course of the stunt game: the name of the course, the points for time, stunts and rings,
 * and the total. Game state 0x38, entered through Mode_StartStuntResult. It leads to the entry of a new record
 * (Mode_StartRecordNameEntry, if gStuntRecordRank is not 0) or to Mode_StartStuntRecords.
 */

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern struct InputRecord gInput[];
extern s32 gStuntRecordRank;
extern s32 gStateChanged;
void StuntTotal_Init(void);
Gfx *StuntTotal_Draw(Gfx *gfx);
void StuntTotal_Update(void);
extern s32 gGameState;
extern s32 gViewIndex;
extern s32 gCourseID;
extern Gfx segment1_dl_6F628[];
extern s32 gCourseNameLargeTexts[];
extern s32 gStuntTimePoints;
extern s32 gStuntTrickPoints;
extern s32 gStuntRingPoints;
extern s32 gStuntScore;

s32 gStuntTotalCourseNameShift[12] = { 0, 0, 0xC, -8, 0xC, 0x14, 0, 4, -8, 0, 0, 0 };
s32 gStuntTotalPhase; /* 1 slides in (not used), 2 waits for a button, 3 slides out, 7 leaves */
s32 gStuntTotalTimer;
s32 gStuntTotalSlideX; /* 20 at rest; the course name and the total */
s32 gStuntTotalSlideBackX; /* moves the other way; the three kinds of points */

/* Puts the screen in its waiting phase when it is entered. */
void StuntTotal_Init(void) {
    if (gStateChanged != 0) {
        gStuntTotalTimer = 0;
        gStuntTotalPhase = 2;
        gStuntTotalSlideX = 0x14;
        gStuntTotalSlideBackX = 0x14;
    }
}

/* One frame of the screen: the sky, the course and the water, the panels over them, then the buttons. */
Gfx *StuntTotal_Run(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x38) {
            osViBlack(NULL);
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = Env_DrawBackground(gfx);
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = StuntTotal_Draw(gfx);
    if (gGameState == 0x38) {
        StuntTotal_Update();
    }
    return gfx;
}

/* Draws the five panels with their texts and numbers. */
Gfx *StuntTotal_Draw(Gfx *gfx) {
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, gStuntTotalSlideX + 8, 0x1E, 0x108, 0x18);
    gfx = Gfx_DrawPanel(gfx, 0, gStuntTotalSlideBackX + 8, 0x50, 0x108, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, gStuntTotalSlideBackX + 8, 0x62, 0x108, 0x18);
    gfx = Gfx_DrawPanel(gfx, 2, gStuntTotalSlideX + 8, 0x8C, 0x108, 0x18);
    gfx = Gfx_DrawPanel(gfx, 2, gStuntTotalSlideX + 8, 0xA5, 0x108, 0x18);
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, gCourseNameLargeTexts[gCourseID], gStuntTotalCourseNameShift[gCourseID] + gStuntTotalSlideX + 0x38, 0x21, 0);
    gfx = Menu_DrawTextImage(gfx, 2, 0x1C, gStuntTotalSlideX + 0x64, 0x90, 0);
    gfx = Menu_DrawTextImage(gfx, 1, 3, gStuntTotalSlideBackX + 0x1C, 0x53, 0);
    gfx = Menu_DrawTextImage(gfx, 1, 0x3D, gStuntTotalSlideBackX + 0x71, 0x53, 0);
    gfx = Menu_DrawTextImage(gfx, 1, 0x3C, gStuntTotalSlideBackX + 0xD9, 0x53, 0);
    gfx = Gfx_DrawFiveDigits(gfx, 2, gStuntTimePoints, gStuntTotalSlideBackX + 0x10, 0x69);
    gfx = Gfx_DrawFiveDigits(gfx, 2, gStuntTrickPoints, gStuntTotalSlideBackX + 0x71, 0x69);
    gfx = Gfx_DrawFiveDigits(gfx, 2, gStuntRingPoints, gStuntTotalSlideBackX + 0xCD, 0x69);
    gfx = Gfx_DrawFiveDigits(gfx, 0, gStuntScore, gStuntTotalSlideX + 0x5C, 0xA7);
    return gfx;
}

/* Waits for A, Z or Start, then slides the panels out to both sides by 20 pixels per frame and goes on. */
void StuntTotal_Update(void) {
    s32 playSound;

    playSound = 0;
    switch (gStuntTotalPhase) {
    case 0:
        gStuntTotalPhase = 1;
        break;
    case 1:
        gStuntTotalSlideX += 0x14;
        if (gStuntTotalSlideX >= 0x14) {
            gStuntTotalPhase = 2;
            gStuntTotalSlideX = 0x14;
        }
        break;
    case 2:
        if (gInput->pressed & 0xB000) {
            gStuntTotalPhase = 3;
            playSound = 1;
        }
        break;
    case 3:
        gStuntTotalSlideX += 0x14;
        if (gStuntTotalSlideX >= 0x140) {
            gStuntTotalPhase = 7;
            gStuntTotalSlideX = 0x140;
            gStuntTotalTimer = 0;
        }
        break;
    case 7:
        gStuntTotalTimer += 1;
        if (gStuntTotalTimer >= 3) {
            if (gStuntRecordRank != 0) {
                Mode_StartRecordNameEntry();
            } else {
                Mode_StartStuntRecords();
            }
        }
        break;
    }
    if (playSound != 0) {
        Audio_PlayEvent(0x31, 0);
    }
    gStuntTotalSlideBackX = 0x28 - gStuntTotalSlideX;
}
