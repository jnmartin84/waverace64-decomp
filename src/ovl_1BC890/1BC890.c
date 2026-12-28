/* What is shown before each round of a championship (game states 30 and 31): first, before round 1, the
 * name of the circuit (CHAMPIONSHIP, NORMAL 6 ROUNDS), then the round with its course, records, points and
 * the place needed to advance. */
#include "common.h"
#include "menu.h"

struct CircuitText { /* 0x0 */ s16 x; /* 0x4 */ s32 text; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

struct RaceRider { /* 0x000 */ s32 lapCount; /* 0x004 */ s32 racePosition; /* 0x008 */ char pad8[0x2E4]; /* 0x2EC */ s32 retired; /* 0x2F0 */ char pad2F0[0x48]; /* 0x338 */ s32 championshipRank; /* 0x33C */ char pad33C[0x3C]; };
extern Gfx segment1_dl_6F628[];
extern s32 gRound;
extern s32 gDifficulty;
extern s32 gRoundPoints[][4];
extern s32 gRoundTimes[];
extern s32 gTotalPoints[];
extern struct RaceRider gRaceRiders[];
extern s32 gPlacesNeeded[];
extern s32 gPlaceNeeded;
extern s32 gPlayer1Craft;
extern s16 gPointsToAdvance[][8];
extern s16 gPlacePoints[];
/* the turning model of a course and three factors for it; main/23F40 describes the fields */
struct CourseModelView { /* 0x00 */ f32 scale; /* 0x04 */ f32 fov; /* 0x08 */ f32 at[3]; /* 0x14 */ f32 distance; /* 0x18 */ f32 yaw; /* 0x1C */ f32 yawSpeed; /* 0x20 */ f32 elevation; /* 0x24 */ f32 unk24; /* 0x28 */ Lights1 lights; };
struct CourseModelFactors { /* 0x0 */ f32 scale; /* 0x4 */ f32 distance; /* 0x8 */ f32 yawSpeed; };
extern struct CourseModelView gCourseModelView;
extern struct CourseModelFactors gCourseModelFactors;
extern struct CourseModelView *gCourseModelViews[9];
extern struct CourseModelFactors gModelFactorsRoundIntro;
extern s16 gReverseCourses;
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void func_802C5AE8_ovl_1BC890(void);
void RoundIntro_Leave(void);
Gfx *RoundIntro_DrawCircuitTitle(Gfx *gfx);
Gfx *RoundIntro_DrawRound(Gfx *gfx);
extern s32 gViewIndex;
extern s32 D_80223938;
extern Gfx segment1_dl_6F168[];
extern struct InputRecord gMergedInput;
extern s16 gFadeTransitionDone;
extern s32 gCourseID;
extern s32 gRoundCourse;
extern s32 gMenuPool;

Gfx *gRoundIntroPlaceImages[5] = { (Gfx *) 0x08047C58, (Gfx *) 0x080481E0, (Gfx *) 0x08048768, (Gfx *)
    0x08048CF0, (Gfx *) 0x08049278 };
s32 gRoundIntroFadeStep = 0;
s32 gRoundIntroFadeTimer = 0;
s32 gRoundIntroTextAlpha = 0;
s32 gRoundIntroPanelAlpha = 0;
s32 gRoundIntroFadeTimer2 = 0;
s32 gRoundIntroTextAlpha2 = 0;
s32 gRoundIntroPanelAlpha2 = 0;
s32 gRoundIntroShown = 0;
s32 gRoundIntroInputReady = 0;
s32 gRoundIntroRestart = 0;                         /* nothing sets it */
s32 gRoundIntroCourseVariant = 0;                   /* 0 normal, 2 reverse */
s32 gRoundIntroRoundTexts[9] = { 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x57 };
struct CircuitText gRoundIntroCircuitTexts[4] = { { 0, 0x1E }, { 0x10, 0x1F }, { 5, 0x20 }, { -5, 0x21 }
    };
s32 gRoundIntroLastRound[3] = { 6, 6, 7 };
s32 gRoundIntroConfirmed = 0;
s32 gRoundIntroFirstRound[3] = { 1, 0, 0 };
s32 gRoundIntroPointsNeeded;
u16 gRoundIntroPerspNorm;
s32 gRoundIntroPage;                                /* 0 name of the circuit, 1 round */
s32 gRoundIntroAutoStartFrames;
#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2
struct TimeRecord { /* 0x00 */ s32 time; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s32 difficulty; /* 0x10 */ s8 initials[4]; };
extern struct TimeRecord gTimeRecords[][3];
extern struct TimeRecord gLapRecords[];
extern struct TimeRecord gReverseRecords[];
extern s32 gCourseNameLargeTexts[];
extern Gfx round_intro_dl_74E0[];
extern Gfx round_intro_dl_7418[];
extern Gfx segment1_dl_6F748[];
extern Vp segment1_viewport_menu_0;
extern Mtx gMenuPoolSeg_A40;
extern s32 gFrameBuffers[];
extern s32 gDrawBufferIndex;
extern u32 gCourseModelLand[][2];
extern u32 gCourseModelRoute[][2];
extern u32 gCourseModelRouteOther[][2];
extern u32 gCourseModelRouteHard[][2];
extern u32 gCourseModelRouteReverse[][2];

/* On the first frame of a circuit clears its points and times. Works out the place each rider needs to
 * advance, and prepares the model of the course. */
void RoundIntro_Update(void) {
    s32 i;
    s32 j;

    if ((gStateChanged != 0) && (gGameState == 0x1E)) {
        if (gRound == gRoundIntroFirstRound[gDifficulty]) {
            for (i = 0; i < 8; i++) {
                for (j = 0; j < 4; j++) { gRoundPoints[i][j] = 0; } gRoundTimes[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                gTotalPoints[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                gRaceRiders[i].championshipRank = 0;
            }
        }
        gRoundIntroPage = 1;
        gRoundIntroInputReady = 0;
        if (gDifficulty == 0) {
            if (gRound == 1) {
                gRoundIntroPage = 0;
                gRoundIntroAutoStartFrames = 0xF0;
            } else {
                gRoundIntroAutoStartFrames = 0xB4;
            }
        } else if (gRound == 0) {
            gRoundIntroPage = 0;
            gRoundIntroAutoStartFrames = 0xF0;
        } else {
            gRoundIntroAutoStartFrames = 0xB4;
        }
        if (gRoundCourse == 0) {
            gRoundIntroPointsNeeded = 0;
            for (i = 0; i < 4; i++) {
                gPlacesNeeded[i] = 4;
            }
            gPlaceNeeded = gPlacesNeeded[gPlayer1Craft];
        } else {
            for (i = 0; i < 4; i++) {
                gRoundIntroPointsNeeded = gPointsToAdvance[gDifficulty][gRound] - gTotalPoints[i];
                for (j = 1; j < 5; j++) {
                    if (gPlacePoints[j] < gRoundIntroPointsNeeded) {
                        break;
                    }
                }
                gPlacesNeeded[i] = j - 1;
            }
            gPlaceNeeded = gPlacesNeeded[gPlayer1Craft];
        }
        Gfx_CopyCourseModelView(&gCourseModelView, gCourseModelViews[gCourseID]);
        Gfx_CopyCourseModelFactors(&gCourseModelFactors, &gModelFactorsRoundIntro);
        if (gReverseCourses != 0) {
            gRoundIntroCourseVariant = 2;
        } else {
            gRoundIntroCourseVariant = 0;
        }
    }
    switch (gRoundIntroPage) {
        case 0:
            func_802C5AE8_ovl_1BC890();
            break;
        case 1:
            RoundIntro_UpdateCourseModel();
            break;
    }
}

/* The update of page 0; does nothing. */
void func_802C5AE8_ovl_1BC890(void) {
}

/* Turns the model of the course. */
void RoundIntro_UpdateCourseModel(void) {
    Gfx_SetupCourseModelView(gMenuPool + 0xA80, gMenuPool + 0x1780, gMenuPool + 0xA40, &gRoundIntroPerspNorm, &gCourseModelView, &gCourseModelFactors);
}

/* Draws the present page and handles the input. Goes on by itself after gRoundIntroAutoStartFrames. */
Gfx *RoundIntro_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x1E) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = Game_DrawScene(gfx);
    if (D_80223938 != 0) {
        switch (gRoundIntroPage) {            /* irregular */
        case 0:
            gfx = RoundIntro_DrawCircuitTitle(gfx);
            break;
        case 1:
            gfx = RoundIntro_DrawRound(gfx);
            break;
        }
    }
    gSPDisplayList(gfx++, segment1_dl_6F168);
    if (gGameState == 0x1E) {
        if (gRoundIntroRestart != 0) {
            gRoundIntroRestart = 0;
            Mode_StartCourseIntro();
        } else {
            if (gMergedInput.pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
                if (gRoundIntroInputReady != 0) {
                    RoundIntro_Leave();
                }
            } else if ((D_80223938 != 0) && (gStateTimer >= gRoundIntroAutoStartFrames)) {
                RoundIntro_Leave();
            }
            Math_Rand();
        }
    } else {
        if (gStateTimer >= 0) {
            gStateTimer -= 1;
        }
        if (gStateTimer == 0) {
            Audio_FadeOutScene(7);
        }
        if (gFadeTransitionDone == 1) {
            gCourseID = gRoundCourse;
            Game_StartRace();
        }
    }
    if (gScreen != 8) {
        Animal_StopSounds();
    }
    if (gGameState == 0x1E) {
        gStateTimer += 1;
    }
    return gfx;
}

/* Page 0: fades the two lines with the name of the circuit in and out. */
Gfx *RoundIntro_DrawCircuitTitle(Gfx *gfx) {
    struct CircuitText *circuit;

    switch (gRoundIntroFadeStep) {
    case 0:
        gRoundIntroFadeTimer += 1;
        if (gRoundIntroFadeTimer >= 5) {
            gRoundIntroFadeStep = 1;
            gRoundIntroFadeTimer = gRoundIntroFadeTimer2 = 0;
        }
        gRoundIntroTextAlpha = gRoundIntroTextAlpha2 = 0;
        gRoundIntroPanelAlpha = gRoundIntroPanelAlpha2 = 0;
        break;
    case 1:
        gRoundIntroFadeTimer += 1;
        if (gRoundIntroFadeTimer >= 0x14) {
            gRoundIntroFadeTimer2 += 1;
        }
        if (gRoundIntroFadeTimer >= 0xA) {
            gRoundIntroTextAlpha = 0xFF;
            gRoundIntroPanelAlpha = 0xAA;
        } else {
            gRoundIntroTextAlpha = (gRoundIntroFadeTimer * 0xFF) / 10;
            gRoundIntroPanelAlpha = (gRoundIntroFadeTimer * 0xAA) / 10;
        }
        if (gRoundIntroFadeTimer2 >= 0xA) {
            gRoundIntroTextAlpha2 = 0xFF;
            gRoundIntroPanelAlpha2 = 0xAA;
        } else {
            gRoundIntroTextAlpha2 = (gRoundIntroFadeTimer2 * 0xFF) / 10;
            gRoundIntroPanelAlpha2 = (gRoundIntroFadeTimer2 * 0xAA) / 10;
        }
        if ((gRoundIntroFadeTimer >= 0xA) && (gRoundIntroFadeTimer2 >= 0xA)) {
            gRoundIntroFadeStep = 2;
            gRoundIntroTextAlpha = gRoundIntroTextAlpha2 = 0xFF;
            gRoundIntroPanelAlpha = gRoundIntroPanelAlpha2 = 0xAA;
            gRoundIntroFadeTimer = gRoundIntroFadeTimer2 = 0;
        }
        break;
    case 2:
        gRoundIntroFadeTimer += 1;
        if (gRoundIntroFadeTimer >= 0x19) {
            gRoundIntroFadeStep = 3;
            gRoundIntroFadeTimer = gRoundIntroFadeTimer2 = 0;
        }
        gRoundIntroTextAlpha = gRoundIntroTextAlpha2 = 0xFF;
        gRoundIntroPanelAlpha = gRoundIntroPanelAlpha2 = 0xAA;
        break;
    case 3:
        gRoundIntroFadeTimer += 1;
        if (gRoundIntroFadeTimer >= 0xA) {
            gRoundIntroFadeStep = 0;
            gRoundIntroFadeTimer = 0;
            gRoundIntroTextAlpha = 0;
            gRoundIntroPanelAlpha = 0;
            gRoundIntroPage = 1;
        } else {
            gRoundIntroTextAlpha = ((10 - gRoundIntroFadeTimer) * 0xFF) / 10;
            gRoundIntroPanelAlpha = ((10 - gRoundIntroFadeTimer) * 0xAA) / 10;
        }
        gRoundIntroTextAlpha2 = gRoundIntroTextAlpha;
        gRoundIntroPanelAlpha2 = gRoundIntroPanelAlpha;
        break;
    }
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, gRoundIntroPanelAlpha);
    gfx = Gfx_DrawPanel(gfx, 2, 0x20, 0x4B, 0x100, 0x20);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, gRoundIntroPanelAlpha2);
    gfx = Gfx_DrawPanel(gfx, 0, 0x20, 0x85, 0x100, 0x20);
    gfx = Font_SetStyle(gfx, 0xA, gRoundIntroTextAlpha, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_CHAMPIONSHIP, 0x48, 0x51, 0);
    gfx = Font_SetStyle(gfx, 0xA, gRoundIntroTextAlpha2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (gReverseCourses != 0) {
        circuit = &gRoundIntroCircuitTexts[3];
    } else {
        circuit = &gRoundIntroCircuitTexts[gDifficulty];
    }
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, circuit->text, circuit->x + 0x32, 0x8B, 0);
    return gfx;
}

/* Page 1: fades in the round, the model of its course, the course record, the points needed, the player's
 * points and the place needed. */
Gfx *RoundIntro_DrawRound(Gfx *gfx) {
    s32 round;
    s32 hasLevelModel;
    s32 pad[3];
    s32 lastRound;
    s32 pad2;
    s32 nameShift;
    u32 *courseLists;
    u32 *levelLists;

    lastRound = gRoundIntroLastRound[gDifficulty];
    switch (gRoundIntroFadeStep) {
    case 0:
        gRoundIntroFadeTimer += 1;
        if (gRoundIntroFadeTimer >= 0x14) {
            gRoundIntroFadeStep = 1;
            gRoundIntroFadeTimer = 0;
        }
        gRoundIntroTextAlpha = 0;
        gRoundIntroPanelAlpha = 0;
        break;
    case 1:
        gRoundIntroFadeTimer += 1;
        if (gRoundIntroFadeTimer >= 0x14) {
            gRoundIntroFadeStep = 2;
            gRoundIntroFadeTimer = 0;
            gRoundIntroTextAlpha = 0xFF;
            gRoundIntroPanelAlpha = 0xAA;
            gRoundIntroShown = 1;
            gRoundIntroInputReady = 1;
        } else {
            gRoundIntroTextAlpha = (gRoundIntroFadeTimer * 0xFF) / 20;
            gRoundIntroPanelAlpha = (gRoundIntroFadeTimer * 0xAA) / 20;
        }
        break;
    }
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, gRoundIntroPanelAlpha);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x1E, 0x108, 0x18);
    gfx = Gfx_DrawPanel(gfx, 0, 0xBB, 0x3C, 0x69, 0xC);
    gfx = Gfx_DrawPanel(gfx, 0, 0xBB, 0x56, 0x69, 0xC);
    gfx = Gfx_DrawPanel(gfx, 0, 0xBB, 0x63, 0x69, 0x16);
    gfx = Gfx_DrawPanel(gfx, 0, 0xBB, 0x86, 0x69, 0xC);
    gfx = Gfx_DrawPanel(gfx, 0, 0xBB, 0x93, 0x69, 0x16);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0xB0, 0xBF, 0x22);
    gfx = Gfx_DrawPanel(gfx, 0, 0xDE, 0xB0, 0x46, 0x22);
    gSPDisplayList(gfx++, round_intro_dl_74E0);
    gfx = Rect_DrawBlended(gfx, 0x1F, 0x3F, 0xB4, 0xA7, 0, 0, 0, gRoundIntroPanelAlpha);
    gfx = Font_SetStyle(gfx, 0xA, gRoundIntroTextAlpha, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    round = gRound;
    if (gDifficulty == 0) {
        round -= 1;
    }
    if (gRoundCourse == 0) {
        nameShift = -0x21;
    } else if (round >= 0) {
        if (lastRound == gRound) {
            round = 8;
            nameShift = 0x16;
        } else {
            nameShift = 0;
        }
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gRoundIntroRoundTexts[round], 0x25, 0x25, 1);
    }
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, gCourseNameLargeTexts[gRoundCourse], nameShift + 0x67, 0x21, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_COURSE_RECORD, 0xC3, 0x3E, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_BEST_TIME, 0xD4, 0x58, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_BEST_LAP, 0xD4, 0x88, 0);
    if (1) {}
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS_NEEDED, 0x22, 0xB5, 0);
    if (1) {}
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_YOUR_POINTS, 0x22, 0xC2, 0);
    if (gRoundCourse == 0) {
        gfx = Font_DrawString(gfx, 2, "-'--@---", 0xCB, 0x69);
        gfx = Font_DrawString(gfx, 2, "-'--@---", 0xCB, 0x99);
    } else if (gReverseCourses != 0) {
        gfx = Font_DrawTime(gfx, 2, gReverseRecords[gRoundCourse].time, 0xCB, 0x69);
        gfx = Font_DrawString(gfx, 2, "-'--@---", 0xCB, 0x99);
    } else {
        gfx = Font_DrawTime(gfx, 2, gTimeRecords[gRoundCourse][0].time, 0xCB, 0x69);
        gfx = Font_DrawTime(gfx, 2, gLapRecords[gRoundCourse].time, 0xCB, 0x99);
    }
    gfx = Font_DrawNumberRight(gfx, 2, gTotalPoints[gPlayer1Craft], 0xCA, 0xC2);
    if (gRoundIntroConfirmed != 0) {
        gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    } else {
        gfx = Font_SetStyle(gfx, 0xA, gRoundIntroTextAlpha, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    gfx = Font_DrawNumberRight(gfx, 2, gPointsToAdvance[gDifficulty][gRound], 0xCA, 0xB5);
    if (1) {}
    gDPLoadTextureBlock(gfx++, gRoundIntroPlaceImages[gPlaceNeeded], G_IM_FMT_IA, G_IM_SIZ_8b, 64, 22, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gTexRect_(gfx++, 225 << 2, 182 << 2, 289 << 2, 204 << 2, 0, 0, 0, 0x400, 0x400);
    courseLists = gCourseModelLand[gCourseID];
    hasLevelModel = 1;
    if (gRoundIntroCourseVariant == 0) {
        levelLists = gCourseModelRoute[gCourseID];
        if (gCourseID == 0) {
            hasLevelModel = 0;
        } else if (gCourseID == 5) {
            if (gDifficulty == 2) {
                levelLists = gCourseModelRouteOther[gCourseID];
            } else if (gDifficulty == 1) {
                levelLists = gCourseModelRouteHard[gCourseID];
            }
        } else if (gCourseID == 3) {
            if ((gDifficulty == 1) || (gDifficulty == 2)) {
                levelLists = gCourseModelRouteOther[gCourseID];
            }
        }
    } else if (gRoundIntroCourseVariant == 2) {
        levelLists = gCourseModelRouteReverse[gCourseID];
        if (gCourseID == 0) {
            hasLevelModel = 0;
        }
    }
    gSPDisplayList(gfx++, round_intro_dl_7418);
    gDPPipeSync(gfx++);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, gFrameBuffers[gDrawBufferIndex] + 0x80000000);
    gImmp1(gfx++, 0xB4, gRoundIntroPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gMenuPool + 0xA80, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPViewport(gfx++, &segment1_viewport_menu_0);
    gSPDisplayList(gfx++, segment1_dl_6F748);
    gDPSetEnvColor(gfx++, 255, 255, 255, gRoundIntroTextAlpha);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 31, 63, 180, 167);
    if (gRoundIntroShown == 0) {
        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    }
    if (hasLevelModel != 0) {
        gSPClearGeometryMode(gfx++, 0x20000);
        gSPDisplayList(gfx++, levelLists[0] + 0x50000);
    }
    gSPSetGeometryMode(gfx++, 0x20000);
    gSPDisplayList(gfx++, courseLists[0] + 0x50000);
    if (gRoundIntroShown != 0) {
        gDPPipeSync(gfx++);
        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    }
    if (hasLevelModel != 0) {
        gSPClearGeometryMode(gfx++, 0x20000);
        gSPDisplayList(gfx++, levelLists[1] + 0x50000);
    }
    gSPSetGeometryMode(gfx++, 0x20000);
    gSPDisplayList(gfx++, courseLists[1] + 0x50000);
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    return gfx;
}

/* Does nothing; no C code calls it. */
void func_802C6E94_ovl_1BC890(void) {
}


/* Fades out; the race follows. */
void RoundIntro_Leave(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x1F;
    gScreen = 8;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0x14;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gRoundIntroConfirmed = 1;
    FadeTransition_Set(5, 0, 0x14);
    Menu_AddBanner(BANNER_NONE, 0);
    Audio_PlayEvent(0x3A, 0);
}
