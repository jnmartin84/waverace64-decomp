/* The RACE RESULTS and the CIRCUIT RANKING after a race of a championship (game states 52 and 53). Decides
 * whether the next round, the ending or game over follows. Even rows slide in from the right, odd rows from
 * the left. */
#include "common.h"
#include "menu.h"

struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[4]; };

struct RaceRider { /* 0x000 */ char pad0[0x338]; /* 0x338 */ s32 championshipRank; /* 0x33C */ char pad33C[0x3C]; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern s32 gStateStep;
extern struct InputRecord gInput[];
void RaceResults_UpdateRiders(void);
void RaceResults_Init(void);
extern s32 gGameState;
extern s32 gStateChanged;
void RaceResults_Update(void);
extern s32 gPreviousGameState;
extern s32 gNextGameState;
extern s32 gScreen;
extern s32 gStateTimer;
extern s32 gFrameBufferMode;
extern s32 gNextFrameRetraces;
Gfx *RaceResults_DrawBoard(Gfx *gfx);
void RaceResults_Run(void);
extern s32 gViewIndex;
extern s32 gCourseID;
extern s16 gFadeTransitionDone;
extern s32 gRound;
extern s16 gReverseCourses;
extern s32 gFurthestRound[];
extern s32 gDifficulty;
extern s16 gPointsToAdvance[][8];
extern s32 gTotalPoints[];
extern s32 gPlayer1Craft;
extern s8 gSaveFlags;
extern struct RaceRider gRaceRiders[];
extern struct S_801CE5F8 *gMenuPool;
extern f32 gSinTable[];

s16 gRaceResultsEvenRowX = 0x140;
s32 D_802C7A04_ovl_1BFF50 = 0;
Vp gRaceResultsViewport = {{{ 640, 480, 511, 0 }, { 640, 480, 511, 0 }}};
s32 gRaceResultsPlaceTexts[5] = { 0x50, 0x51, 0x52, 0x53, 0x54 };
s32 gRaceResultsLastRound[5] = { 6, 6, 7, 0, 0 };
s32 gRaceResultsOutcome;                            /* 0 out, 1 next round, 2 circuit won */
s16 gRaceResultsOddRowX;
u16 gRaceResultsPerspNorm;
s32 gRaceResultsNextState;
s32 gRaceResultsTimer;
struct S_1BFF50_1 { /* 0x000 */ char pad0[0x19C]; /* 0x19C */ s32 raceTime; /* 0x1A0 */ char pad1A0[0x14C]; /* 0x2EC */ s32 retired; /* 0x2F0 */ char pad2F0[0x88]; };
struct S_1BFF50_2 { /* 0x0000 */ char pad0[0xC80]; /* 0x0C80 */ Mtx unkC80[4][3]; };
struct RaceInfoRest { /* 0x00 */ s32 lastInitials; /* 0x04 */ s32 placeNeeded; };
extern Gfx segment1_dl_6F488[];
extern Gfx segment1_dl_6F628[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80[];
extern Vp gMenuPoolSeg_1280[];
extern s32 gRacerRiders[];
extern s32 gCircuitRanking[];
extern s32 gTimeRecordRank;
extern s8 gRiderProfiles[][14];
extern s32 gRoundPoints[][4];
extern struct RaceInfoRest gLastInitials;
extern s32 gRoundRanking[];
extern u8 gFontWidths0[];

/* Starts the screen and places the rider pictures. */
void RaceResults_Update(void) {
    if ((gStateChanged != 0) && (gGameState == 0x34)) {
        Game_ScoreRound();
        RaceResults_Init();
    }
    RaceResults_UpdateRiders();
}

/* Places the rider picture of each row. */
void RaceResults_UpdateRiders(void) {
    s32 i;
    f32 eyeX;
    f32 eyeZ;
    f32 scale[4][4];
    f32 view[4][4];
    f32 model[4][4];
    s32 pad3;
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    gRaceResultsOddRowX = 0x28 - gRaceResultsEvenRowX;
    Mtx_Perspective(&gMenuPool->unkA40, &gRaceResultsPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.04f);
    eyeX = gSinTable[0x400] * 500.0f;
    eyeZ = gSinTable[0] * 500.0f;
    Mtx_LookAt(viewFixed, view, eyeX, 0, eyeZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    Mtx_ToFloat(scaleFixed, scale);
    Mtx_Multiply(view, scale, model);
    for (i = 0; i < 4; i++) {
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        gMenuPool->unk1280[i] = gRaceResultsViewport;
        if (i & 1) {
            gMenuPool->unk1280[i].vp.vtrans[0] = (gRaceResultsOddRowX + 0x42) << 2;
        } else {
            gMenuPool->unk1280[i].vp.vtrans[0] = (gRaceResultsEvenRowX + 0x42) << 2;
        }
        gMenuPool->unk1280[i].vp.vtrans[1] = (i * 0x20 + 0x58) << 2;
    }
}

/* Compares the points with those needed. The outcome is 0 out, 1 on to the next round, 2 circuit won; a win
 * is marked in the settings, and first place at expert opens the REVERSE circuit. */
void RaceResults_Init(void) {
    s32 lastRound;
    s32 pointsNeeded;

    lastRound = gRaceResultsLastRound[gDifficulty];
    pointsNeeded = gPointsToAdvance[gDifficulty][gRound];
    if (gTotalPoints[gPlayer1Craft] >= pointsNeeded) {
        if (gRound >= lastRound) {
            if (gDifficulty == 0) {
                gSaveFlags |= 1;
            } else if (gDifficulty == 1) {
                gSaveFlags |= 2;
            } else if (gDifficulty == 2) {
                gSaveFlags |= 4;
                if (gRaceRiders[gPlayer1Craft].championshipRank == 0) {
                    gSaveFlags |= 8;
                }
            }
            gRaceResultsNextState = 0x66;
            gRaceResultsOutcome = 2;
        } else {
            gRaceResultsNextState = 0x1E;
            gRaceResultsOutcome = 1;
        }
    } else {
        gRaceResultsNextState = 0x5A;
        gRaceResultsOutcome = 0;
    }
    Audio_SetScene(3, (gRaceResultsOutcome != 0) ? 0 : 1);
}

/* Draws the screen over the course and runs its steps. After the fade-out starts the next screen; the
 * furthest round reached is kept for the course select screen. */
Gfx *RaceResults_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x34) {
            osViBlack(NULL);
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gfx = Gfx_ClearDrawBuffer(gfx);
    gViewIndex = 0;
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawBackground(gfx);
    gfx = Env_DrawWater(gfx);
    gfx = RaceResults_DrawBoard(gfx);
    if (gGameState == 0x34) {
        RaceResults_Run();
    } else if (gFadeTransitionDone == 1) {
        if (gNextGameState == 0x66) {
            Mode_StartCeremony();
        } else if (gNextGameState == 0x1E) {
            gRound += 1;
            if (gReverseCourses != 0) {
                if (gFurthestRound[3] < gRound) {
                    gFurthestRound[3] = gRound;
                }
            } else {
                if (gFurthestRound[gDifficulty] < gRound) {
                    gFurthestRound[gDifficulty] = gRound;
                }
            }
            Mode_StartCourseIntro();
        } else {
            Mode_StartTitle();
        }
    }
    if (gScreen != 9) {
        Save_WriteProgress();
    }
    return gfx;
}

/* Draws the RACE RESULTS (rank, rider, time, points of this round) or, from step 4, the CIRCUIT RANKING
 * (rank, rider, sum of points, and the points of each round). */
Gfx *RaceResults_DrawBoard(Gfx *gfx) {
    s32 i;
    s32 titleX;
    s32 showRanking;
    s32 titleWidth;
    s32 mode;
    s32 timeStyle;
    s32 place;
    s32 last;
    s32 rank;
    s32 pointsStyle;
    s32 round;
    s32 score;
    s32 firstRound;
    s32 rankShift;
    s32 x;
    s32 pointsX;
    s32 rider;
    s32 panel;
    s32 pad;
    s8 *name;
    s8 rankText[0xC];
    s8 pointsText[0xC];

    switch (gStateStep) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        showRanking = 1;
        titleX = 0xD;
        titleWidth = 0xF4;
        break;
    default:
        showRanking = 0;
        titleX = 0x24;
        titleWidth = 0xBF;
        break;
    }
    if (showRanking == 0) {
        panel = 0;
    } else {
        panel = 2;
    }
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, panel, gRaceResultsEvenRowX + titleX + 8, 0x19, titleWidth, 0x18);
    gfx = Gfx_DrawPanel(gfx, panel, gRaceResultsOddRowX + 8, 0x34, 0x109, 0x10);
    gfx = Gfx_DrawPanel(gfx, panel, gRaceResultsEvenRowX + 8, 0xC7, 0x109, 0x10);
    for (i = 0; i < 4; i++) {
        if (i & 1) {
            x = gRaceResultsOddRowX;
        } else {
            x = gRaceResultsEvenRowX;
        }
        gfx = Gfx_DrawPanel(gfx, panel, x + 8, i * 0x20 + 0x47, 0x109, 0x1C);
    }
    rankShift = 0;
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (showRanking == 0) {
        gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_RACE_RESULTS, gRaceResultsEvenRowX + 0x35, 0x1C, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_TO_ADVANCE, gRaceResultsEvenRowX + 0x18, 0xCA, 0);
    } else {
        gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_CIRCUIT_RANKING, gRaceResultsEvenRowX + 0x29, 0x1C, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS_NEEDED, gRaceResultsEvenRowX + 0x18, 0xCA, 0);
    }
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RANK, gRaceResultsOddRowX + 0xD, 0x37, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RIDER, gRaceResultsOddRowX + 0x6D, 0x37, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS, gRaceResultsOddRowX + 0xD7, 0x37, 0);
    gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
    for (i = 0; i < 4; i++) {
        if (i & 1) {
            x = gRaceResultsOddRowX;
        } else {
            x = gRaceResultsEvenRowX;
        }
        gfx = Rect_Fill(gfx, x + 0x2A, i * 0x20 + 0x4A, x + 0x56, i * 0x20 + 0x5F);
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 310, 218);
    rank = place = last = 1;
    for (i = 0; i < 4; i++) {
        if (i & 1) {
            x = gRaceResultsOddRowX;
        } else {
            x = gRaceResultsEvenRowX;
        }
        if (showRanking == 0) {
            if (i != 0) {
                place++;
                if (gRoundPoints[gRound][gRoundRanking[i]] != gRoundPoints[gRound][gRoundRanking[i - 1]]) {
                    last = place;
                    rank = place;
                } else {
                    rank = last;
                }
            }
            if (((struct S_1BFF50_1 *) gRaceRiders)[gRoundRanking[i]].retired != 0) {
                rankShift = 6;
                sprintf(rankText, "%s", "R");
            } else {
                sprintf(rankText, "%d", place);
            }
            name = gRiderProfiles[gRacerRiders[gRoundRanking[i]]];
            score = gRoundPoints[gRound][gRoundRanking[i]];
            if (gPlayer1Craft != gRoundRanking[i]) {
                mode = 0;
                timeStyle = 0;
                pointsStyle = 0;
            } else {
                mode = 6;
                pointsStyle = 6;
                if (gTimeRecordRank != 1) {
                    timeStyle = 6;
                } else {
                    timeStyle = 4;
                }
            }
        } else {
            if (i != 0) {
                place++;
                if (gTotalPoints[gCircuitRanking[i]] != gTotalPoints[gCircuitRanking[i - 1]]) {
                    last = place;
                    rank = place;
                } else {
                    rank = last;
                }
            }
            sprintf(rankText, "%d", rank);
            name = gRiderProfiles[gRacerRiders[gCircuitRanking[i]]];
            score = gTotalPoints[gCircuitRanking[i]];
            if (gPlayer1Craft != gCircuitRanking[i]) {
                mode = 0;
                timeStyle = 0;
            } else {
                mode = 6;
                if (gTimeRecordRank != 1) {
                    timeStyle = 6;
                } else {
                    timeStyle = 7;
                }
            }
            if (gStateStep < 6) {
                pointsStyle = 0;
            } else if (gPlayer1Craft != gCircuitRanking[i]) {
                pointsStyle = 0;
            } else if (gRaceResultsOutcome != 0) {
                pointsStyle = 6;
            } else {
                pointsStyle = 4;
            }
        }
        sprintf(pointsText, "%d", score);
        if (score / 10 % 10 != 0) {
            pointsX = 0xE4 - gFontWidths0[score / 10 % 10];
        } else {
            pointsX = 0xE4;
        }
        gfx = Font_DrawStringStyled(gfx, 0, rankText, x + rankShift + 0xD, i * 0x20 + 0x4B, mode, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_DrawStringStyled(gfx, 2, name, x + 0x5C, i * 0x20 + 0x4B, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_DrawStringStyled(gfx, 0, pointsText, x + pointsX + 8, i * 0x20 + 0x4B, pointsStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (showRanking == 0) {
            if (((struct S_1BFF50_1 *) gRaceRiders)[gRoundRanking[i]].retired != 0) {
                gfx = Font_SetStyle(gfx, mode, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_RETIRE, x + 0x5C, i * 0x20 + 0x58, 0);
            } else {
                gfx = Font_DrawTimeStyled(gfx, 1, ((struct S_1BFF50_1 *) gRaceRiders)[gRoundRanking[i]].raceTime, x + 0x5C, i * 0x20 + 0x58, timeStyle, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            }
            continue;
        } else {
            gfx = Font_SetStyle(gfx, pointsStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_POINTS, x + 0x5C, i * 0x20 + 0x58, 0);
            if (gDifficulty == 0) {
                firstRound = 1;
            } else {
                firstRound = 0;
            }
            for (round = firstRound; round <= gRound; round++) {
                score = gRoundPoints[round][gCircuitRanking[i]];
                if (round != gRound) {
                    sprintf(pointsText, "%d-", score);
                } else {
                    sprintf(pointsText, "%d", score);
                }
                gfx = Font_DrawStringStyled(gfx, 1, pointsText, x + 0x84 + (round - firstRound) * 0xC, i * 0x20 + 0x58, pointsStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            }
        }
    }
    if (showRanking == 0) {
        if (gRaceResultsOutcome != 0) {
            mode = 0;
        } else {
            mode = 4;
        }
        gfx = Font_SetStyle(gfx, mode, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gRaceResultsPlaceTexts[gLastInitials.placeNeeded], gRaceResultsEvenRowX + 0xA0, 0xCA, 0);
    } else {
        if (gStateStep < 6) {
            mode = 0;
        } else if (gRaceResultsOutcome != 0) {
            mode = 6;
        } else {
            mode = 4;
        }
        gfx = Font_SetStyle(gfx, mode, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_DrawNumberRight(gfx, 2, gPointsToAdvance[gDifficulty][gRound], gRaceResultsEvenRowX + 0xF2, 0xC9);
    }
    gImmp1(gfx++, G_RDPHALF_1, gRaceResultsPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    for (i = 0; i < 4; i++) {
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (showRanking == 1) {
            rider = gRacerRiders[gCircuitRanking[i]];
        } else {
            rider = gRacerRiders[gRoundRanking[i]];
        }
        gfx = Model_DrawWatercraft(gfx, rider, 0, 0, ((struct S_1BFF50_2 *) gMenuPool)->unkC80[i]);
    }
    return gfx;
}

/* Runs the steps: 0 waits for the fade-in, 1 the results slide in, 2 waits for a button, 3 they slide out,
 * 4 the ranking slides in, 5 waits for a button, 6 waits, 7 it slides out and game over follows. */
void RaceResults_Run(void) {
    s32 playSlideSound;

    playSlideSound = 0;
    switch (gStateStep) {
    case 0:
        if (gFadeTransitionDone == 1) {
            gStateStep = 1;
            playSlideSound = 1;
        }
        break;
    case 1:
        gRaceResultsEvenRowX -= 0x14;
        if (gRaceResultsEvenRowX < 0x14) {
            gStateStep = 2;
            gRaceResultsEvenRowX = 0x14;
            gStateTimer = 0;
        }
        break;
    case 2:
        if (gStateTimer < 0x3C) {
            gStateTimer += 1;
        }
        if ((gStateTimer >= 0x1F) && (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON))) {
            gStateStep = 3;
            playSlideSound = 1;
        }
        break;
    case 3:
        gRaceResultsEvenRowX -= 0x14;
        if (gRaceResultsEvenRowX < -0x109) {
            gStateStep = 4;
            gRaceResultsEvenRowX = -0x109;
            playSlideSound = 1;
        }
        break;
    case 4:
        gRaceResultsEvenRowX += 0x14;
        if (gRaceResultsEvenRowX >= 0x15) {
            gStateStep = 5;
            gRaceResultsEvenRowX = 0x14;
            gRaceResultsTimer = 0;
        }
        break;
    case 5:
        if (gRaceResultsTimer < 0x10) {
            gRaceResultsTimer += 1;
        }
        if ((gRaceResultsTimer == 6) && (gRaceResultsOutcome == 1)) {
            Audio_PlayResultLeaveVoice();
        }
        if ((gRaceResultsTimer >= 6) && (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON))) {
            gStateStep = 6;
            gStateTimer = 0;
            Audio_PlayEvent(0x11, 0);
        }
        break;
    case 6:
        gStateTimer += 1;
        if (gStateTimer >= 0x1E) {
            if (gRaceResultsNextState != 0x5A) {
                RaceResults_Leave(gRaceResultsNextState);
            } else {
                gStateStep = 7;
                playSlideSound = 1;
                Audio_FadeOutScene(5);
            }
        }
        break;
    case 7:
        gRaceResultsEvenRowX += 0x14;
        if (gRaceResultsEvenRowX >= 0x141) {
            gRaceResultsEvenRowX = 0x140;
            Mode_StartGameOver();
        }
        break;
    }
    if (playSlideSound != 0) {
        Audio_PlayEvent(0x31, 0);
    }
}

/* Fades out; nextState is the game state that follows. */
void RaceResults_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x35;
    gScreen = 9;
    gStateChanged = 1;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    if (gNextGameState == 0x66) {
        FadeTransition_Set(1, 4, 0);
    } else if (gNextGameState == 0x1E) {
        FadeTransition_Set(5, 2, 0);
    } else {
        FadeTransition_Set(5, 1, 0);
    }
    if (gNextGameState == 0x66) {
        Audio_FadeOutScene(0xB);
        return;
    }
    if (gNextGameState == 0x1E) {
        Audio_FadeOutScene(2);
    }
}
