/* The ending of a won championship (game states 102 and 103): one row for each round with its place and
 * time rolls up the screen, then the TOTAL POINT RANKING comes up and stays. Behind it runs the scene of
 * Env_SwapAwardImages. */
#include "common.h"
#include "menu.h"

struct RaceRider { /* 0x000 */ char pad0[0x338]; /* 0x338 */ s32 championshipRank; /* 0x33C */ char pad33C[0x3C]; };

struct EndingRow { /* 0x0 */ s32 state; /* 0x4 */ s32 kind; /* 0x8 */ s32 x; /* 0xC */ s32 y; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[0x10]; /* 0x1380 */ Mtx unk1380[8]; };
extern s32 gRound;
extern s16 gChampionshipCourses[][8];
extern s32 gTimeRecordRanks[];
extern s32 gNewLapRecords[];
extern struct S_801CE5F8 *gMenuPool;
extern f32 gSinTable[];
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void Ending_Leave(s32 nextState);
Gfx *Ending_DrawRows(Gfx *gfx);
void Ending_HandleInput(void);
extern s32 gViewIndex;
extern s16 gFadeTransitionDone;
extern struct InputRecord gInput[];
extern s32 gDifficulty;
extern struct RaceRider gRaceRiders[];
extern s32 gPlayer1Craft;
extern s16 gPlacePoints[];
extern s32 gRoundPoints[][4];
extern s32 gCeremonyShown;

s32 D_802C6D50_ovl_1CFB60 = 0;
s32 gEndingLastRounds[3] = { 6, 6, 7 };
s8 D_802C6D60_ovl_1CFB60[8] = { 0x46, 0x65, 0x65, 0x6C, 0x20, 0x4D, 0x69, 0x65 };  /* the text "Feel Mie"; nothing refers to it */
s32 gEndingNextRow = 0;                             /* round, 10 ranking, -1 none */
s32 gEndingRowDelay = 0;
s32 gEndingFirstDelays[7] = { 0x2A8, 0x2A8, 0x29E, 0x3E8, 0x35C, 0x320, 0x21C };
struct EndingRow gEndingEmptyRow = { 0, 0, 0, 0 };
s32 gEndingRoundTexts[9] = { 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x57 };
s32 gEndingPlaceTexts[4] = { 0x5D, 0x5E, 0x5F, 0x60 };
s32 gEndingRetireText = 0x31;                       /* fifth entry of gEndingPlaceTexts */
s32 gEndingTextAlpha = 0;
s32 gEndingPanelAlpha = 0;
s32 gEndingFadeTimer = 0;
Vp gEndingViewport = {{{ 640, 480, 511, 0 }, { 640, 480, 511, 0 }}};
s32 gEndingFadeDelay = 0;
s32 gEndingInputReady = 0;
s32 gEndingTimeout = 0;
s32 gEndingCourseNameShift[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
s32 D_802C6E70_ovl_1CFB60;
s32 gEndingNewTimeRecord;
s32 gEndingNewLapRecord;
s32 gEndingLastRound;
struct EndingRow gEndingRows[10];
s32 gEndingRoundPlaces[8];
u16 gEndingPerspNorm;
s32 gEndingKind;
struct S_1CFB60_1 { /* 0x0000 */ char pad0[0xC80]; /* 0x0C80 */ Mtx unkC80[4][3]; };
extern Gfx segment1_dl_6F488[];
extern Gfx segment1_dl_6F628[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80[];
extern Vp gMenuPoolSeg_1280[];
extern s32 gRacerRiders[];
extern s32 gCircuitRanking[];
extern s32 gCourseNameSmallTexts[];
extern s16 gReverseCourses;
extern s32 gDrawBufferIndex;
extern s32 gFrameBuffers[];
extern s8 gRiderProfiles[][14];
extern s32 gTotalPoints[];
extern u8 gFontWidths0[];

/* Adds the rows one after the other and moves them up. When the ranking stands, CHALLENGE THE NEXT CLASS!
 * fades in and buttons count. */
void Ending_Update(void) {
    s32 i;
    s32 j;
    s32 placeRiders;
    struct EndingRow *row;
    s32 course;
    f32 eyeX;
    f32 eyeZ;
    f32 scale[4][4];
    f32 view[4][4];
    f32 modelMatrix[4][4];
    f32 (*model)[4];
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    if ((gStateChanged != 0) && (gGameState == 0x66)) {
        Ending_Init();
        gEndingNewTimeRecord = gEndingNewLapRecord = 0;
        for (i = 0; i < gRound + 1; i++) {
            course = gChampionshipCourses[gDifficulty][i];
            if (gTimeRecordRanks[course] != 0) {
                gEndingNewTimeRecord = 1;
            }
            if (gNewLapRecords[course] != 0) {
                gEndingNewLapRecord = 1;
            }
        }
    }
    gEndingRowDelay -= 1;
    if ((gEndingRowDelay < 0) && (gEndingNextRow != -1)) {
        Ending_AddRow(gEndingNextRow);
        gEndingRowDelay = 0x28;
        if (gEndingNextRow == gEndingLastRound) {
            gEndingNextRow = 0xA;
            gEndingRowDelay = 0x6E;
        } else if (gEndingNextRow == 0xA) {
            gEndingNextRow = -1;
        } else {
            gEndingNextRow += 1;
        }
    }
    Mtx_Perspective(&gMenuPool->unkA40, &gEndingPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.04f);
    eyeX = gSinTable[0x400] * 500.0f;
    eyeZ = gSinTable[0] * 500.0f;
    Mtx_LookAt(viewFixed, view, eyeX, 0, eyeZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    Mtx_ToFloat(scaleFixed, scale);
    model = modelMatrix;
    Mtx_Multiply(view, scale, model);
    for (i = 0, row = gEndingRows; i < 10; i++, row++) {
        if (row->state != 0) {
            placeRiders = 0;
            switch (row->state) {
                case 1:
                    row->y -= 2;
                    if (row->kind == 0xA) {
                        if (row->y < 0x1A) {
                            row->state = 2;
                            row->y = 0x19;
                        }
                    } else if (row->y < -0xC) {
                        row->state = 0;
                    }
                    if (row->kind == 0xA) {
                        placeRiders = 1;
                    }
                    break;
                case 2:
                    placeRiders = 1;
                    if (gEndingFadeDelay < 0x14) {
                        gEndingFadeDelay += 1;
                    }
                    if (gEndingFadeDelay >= 0xB) {
                        gEndingFadeTimer += 1;
                        if (gEndingFadeTimer == 0x14) {
                            row->state = 3;
                            gEndingTextAlpha = 0xFF;
                            gEndingPanelAlpha = 0xAA;
                            gEndingInputReady = 1;
                            Audio_PlayEndingVoice();
                        } else {
                            gEndingPanelAlpha = (gEndingFadeTimer * 0xAA) / 20;
                            gEndingTextAlpha = (gEndingFadeTimer * 0xFF) / 20;
                        }
                    }
                    break;
                case 3:
                    placeRiders = 1;
                    if (1) {}
                    break;
            }
            if (placeRiders != 0) {
                for (j = 0; j < 4; j++) {
                    Mtx_ToFixed(model,&gMenuPool->unkA80[j]);
                    gMenuPool->unk1280[j] = gEndingViewport;
                    gMenuPool->unk1280[j].vp.vtrans[0] = (row->x + 0x3A) << 2;
                    gMenuPool->unk1280[j].vp.vtrans[1] = (row->y + j * 0x20 + 0x41) << 2;
                }
            }
        }
    }
}

/* Clears the rows. gEndingKind is 0 to 2 for place 1 to 3 at normal and hard, 3 to 5 at expert, 6 for place
 * 4; it sets when the first row comes. Works out the place of each round from its points. */
void Ending_Init(void) {
    s32 i;
    s32 place;

    for (i = 0; i < 10; i++) {
        gEndingRows[i] = gEndingEmptyRow;
    }
    gEndingLastRound = gEndingLastRounds[gDifficulty];
    if (gRaceRiders[gPlayer1Craft].championshipRank == 3) {
        gEndingKind = 6;
    } else if (gDifficulty == 2) {
        if (gRaceRiders[gPlayer1Craft].championshipRank == 0) {
            gEndingKind = 3;
        } else if (gRaceRiders[gPlayer1Craft].championshipRank == 1) {
            gEndingKind = 4;
        } else {
            gEndingKind = 5;
        }
    } else {
        if (gRaceRiders[gPlayer1Craft].championshipRank == 0) {
            gEndingKind = 0;
        } else if (gRaceRiders[gPlayer1Craft].championshipRank == 1) {
            gEndingKind = 1;
        } else {
            gEndingKind = 2;
        }
    }
    gEndingRowDelay = gEndingFirstDelays[gEndingKind];
    if (gDifficulty == 0) {
        gEndingNextRow = 1;
    } else {
        gEndingNextRow = 0;
    }
    for (i = 0; i < gEndingLastRound + 1; i++) {
        for (place = 0; place < 4; place++) {
            if (gPlacePoints[place] == gRoundPoints[i][0]) {
                break;
            }
        }
        gEndingRoundPlaces[i] = place;
    }
    gCeremonyShown = 1;
}

/* Adds a row at the bottom: kind is the round, 10 the ranking. */
void Ending_AddRow(s32 kind) {
    s32 i;
    struct EndingRow *row;

    for (i = 0, row = gEndingRows; i != 0xA; i++, row++) {
        if (row->state == 0) {
            break;
        }
    }
    if (i != 0xA) {
        gEndingRows[i].state = 1;
        gEndingRows[i].kind = kind;
        gEndingRows[i].y = 0xEB;
        if (kind != 0xA) {
            gEndingRows[i].x = 0x20;
        } else {
            gEndingRows[i].x = 0x1C;
        }
    }
}

/* Draws the scene and the rows and handles the input. After the fade-out the title or the entry of initials
 * follows. */
Gfx *Ending_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x66) {
            gfx = Gfx_FillFrameBuffers(gfx, 0xFF, 0xFF, 0xFF);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = Env_SwapAwardImages(gfx);
    gfx = Game_DrawScene(gfx);
    gfx = Ending_DrawRows(gfx);
    if (gGameState == 0x66) {
        Ending_HandleInput();
    } else if (gFadeTransitionDone == 1) {
        if (gNextGameState == 2) {
            Mode_StartTitle();
        } else {
            Mode_StartRecordNameEntry();
        }
    }
    return gfx;
}

/* Draws a round (round, place, course, time, NEW for a new best time) or the ranking with the four riders. */
Gfx *Ending_DrawRows(Gfx *gfx) {
    s32 i;
    struct EndingRow *row;
    s32 rankStyle;
    s32 pointsStyle;
    s32 rank;
    s32 place;
    s32 roundText;
    s32 lastRank;
    s32 course;
    s32 showChallenge;
    s32 score;
    s32 x;
    s8 *name;
    s32 *placeText;
    s32 placeIndex;
    s32 pad[2];
    s8 rankText[0xC];
    s8 pointsText[0xC];
    s32 pad2;

    for (i = 0, row = gEndingRows; i < 10; i++, row++) {
        if (row->state != 0) {
            switch (row->kind) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                gSPDisplayList(gfx++, segment1_dl_6F628);
                gfx = Gfx_DrawPanel(gfx, 0, row->x, row->y, 0x100, 0x20);
                gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                roundText = row->kind;
                if (gDifficulty == 0) {
                    roundText--;
                }
                if (row->kind == gEndingLastRound) {
                    roundText = 8;
                }
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gEndingRoundTexts[roundText], row->x + 0x18, row->y + 4, 1);
                placeIndex = gEndingRoundPlaces[row->kind];
                placeText = &gEndingPlaceTexts[placeIndex];
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, *placeText, row->x + 0x27, row->y + 0x10, 0);
                if (placeText != &gEndingRetireText) {
                    gfx = Font_DrawTime(gfx, 2, gRoundPoints[8][row->kind], row->x + 0x93, row->y + 0x10);
                } else {
                    gfx = Font_DrawString(gfx, 2, "-'--@---", row->x + 0x93, row->y + 0x10);
                }
                course = gChampionshipCourses[gDifficulty][row->kind];
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gCourseNameSmallTexts[course], gEndingCourseNameShift[course] + row->x + 0x89, row->y + 4, 0);
                if (gTimeRecordRanks[course] == 1) {
                    gfx = Font_SetStyle(gfx, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_NEW, row->x + 0x6D, row->y + 0x10, 2);
                }
                break;
            case 10:
                gSPDisplayList(gfx++, segment1_dl_6F628);
                gfx = Gfx_DrawPanel(gfx, 0, row->x, row->y, 0x109, 0x17);
                gfx = Gfx_DrawPanel(gfx, 0, row->x, row->y + 0x1B, 0x109, 0x10);
                lastRank = 1;
                rank = 1;
                place = 1;
                for (i = 0; i < 4; i++) {
                    gfx = Gfx_DrawPanel(gfx, 0, row->x, row->y + i * 0x20 + 0x2E, 0x109, 0x1C);
                }
                if (gReverseCourses == 0) {
                    if (gDifficulty == 2) {
                        if (gRaceRiders[gPlayer1Craft].championshipRank == 0) {
                            showChallenge = 1;
                        } else {
                            showChallenge = 0;
                        }
                    } else {
                        showChallenge = 1;
                    }
                    if (showChallenge) {
                        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, gEndingPanelAlpha);
                        gfx = Gfx_DrawPanel(gfx, 0, row->x + 0x1E, row->y + 0xAE, 0xCC, 0x10);
                    }
                }
                gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_TOTAL_POINT_RANKING, row->x + 0xC, row->y + 3, 0);
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RANK, row->x + 5, row->y + 0x1E, 0);
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RIDER, row->x + 0x65, row->y + 0x1E, 0);
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS, row->x + 0xCF, row->y + 0x1E, 0);
                if (gReverseCourses == 0) {
                    if (gDifficulty == 2) {
                        if (gRaceRiders[gPlayer1Craft].championshipRank == 0) {
                            showChallenge = 1;
                        } else {
                            showChallenge = 0;
                        }
                    } else {
                        showChallenge = 1;
                    }
                    if (showChallenge) {
                        gfx = Font_SetStyle(gfx, 0xA, gEndingTextAlpha, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_CHALLENGE_NEXT_CLASS, row->x + 0x24, row->y + 0xB1, 0);
                    }
                }
                gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
                for (i = 0; i < 4; i++) {
                    gfx = Rect_Fill(gfx, row->x + 0x22, row->y + i * 0x20 + 0x31, row->x + 0x4E, row->y + i * 0x20 + 0x46);
                }
                gDPPipeSync(gfx++);
                gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
                for (i = 0; i < 4; i++) {
                    if (i != 0) {
                        place++;
                        if (gTotalPoints[gCircuitRanking[i]] != gTotalPoints[gCircuitRanking[i - 1]]) {
                            lastRank = place;
                            rank = place;
                        } else {
                            rank = lastRank;
                        }
                    }
                    sprintf(rankText, "%d", rank);
                    name = gRiderProfiles[gRacerRiders[gCircuitRanking[i]]];
                    score = gTotalPoints[gCircuitRanking[i]];
                    if (gPlayer1Craft != gCircuitRanking[i]) {
                        rankStyle = 0;
                    } else {
                        rankStyle = 6;
                    }
                    if (gPlayer1Craft != gCircuitRanking[i]) {
                        pointsStyle = 0;
                    } else {
                        pointsStyle = 6;
                    }
                    sprintf(pointsText, "%d", score);
                    if (score / 10 % 10 != 0) {
                        score = 0xE4 - gFontWidths0[score / 10 % 10];
                    } else {
                        score = 0xE4;
                    }
                    gfx = Font_DrawStringStyled(gfx, 0, rankText, row->x + 5, row->y + i * 0x20 + 0x32, rankStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                    gfx = Font_DrawStringStyled(gfx, 2, name, row->x + 0x54, row->y + i * 0x20 + 0x36, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                    gfx = Font_DrawStringStyled(gfx, 0, pointsText, row->x + score, row->y + i * 0x20 + 0x32, pointsStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                }
                gfx = Gfx_ClearDepthBuffer(gfx);
                gDPPipeSync(gfx++);
                gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, gFrameBuffers[gDrawBufferIndex] + 0x80000000);
                gImmp1(gfx++, G_RDPHALF_1, gEndingPerspNorm);
                gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(gfx++, segment1_dl_6F488);
                gDPPipeSync(gfx++);
                gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
                for (i = 0; i < 4; i++) {
                    gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
                    gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gfx = Model_DrawWatercraft(gfx, gCircuitRanking[i], 0, 0, ((struct S_1CFB60_1 *) gMenuPool)->unkC80[i]);
                }
                break;
            }
        }
    }
    return gfx;
}

/* Leaves after a button or about 600 frames; the initials are entered if a record was set. */
void Ending_HandleInput(void) {
    if (gEndingInputReady != 0) {
        gEndingTimeout += 1;
        if ((gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) || (gEndingTimeout >= 0x259)) {
            if ((gEndingNewTimeRecord != 0) || (gEndingNewLapRecord != 0)) {
                Ending_Leave(0x64);
            } else {
                Ending_Leave(2);
            }
        }
    }
}


/* Fades to white; nextState is the game state that follows. */
void Ending_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x67;
    gScreen = 0x15;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    FadeTransition_Set(3, 0x14, 0);
    if (gNextGameState == 2) {
        Audio_FadeOutScene(0);
    }
}
