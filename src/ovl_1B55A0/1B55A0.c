/* The race itself and what follows it on the same screen (game states 7 and 8: demo, 40 to 45: race): the
 * tips of the warm-up, the end of the race, retiring, leaving from the pause menu, and the results over the
 * water after a championship was won. */
#include "common.h"
#include "menu.h"

struct Craft { /* 0x0000 */ char pad0[0xB68]; /* 0x0B68 */ s32 riderId; /* 0x0B6C */ s32 handling; /* 0x0B70 */ s32 engine; /* 0x0B74 */ s32 grip; /* 0x0B78 */ char padB78[0xB50]; /* 0x16C8 */ s32 resultAnim; /* 0x16CC */ char pad16CC[0x4C]; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

struct RaceInfo { /* 0x00 */ s16 startCountdown; /* 0x02 */ s16 unk2; /* 0x04 */ s32 lastInitials; /* 0x08 */ s32 placeNeeded; /* 0x0C */ s32 placesNeeded[4]; };
struct RaceRider { /* 0x000 */ s32 lapCount; /* 0x004 */ s32 racePosition; /* 0x008 */ char pad8[0x194]; /* 0x19C */ s32 raceTime; /* 0x1A0 */ char pad1A0[0x14C]; /* 0x2EC */ s32 retired; /* 0x2F0 */ s32 missedGate; /* 0x2F4 */ s32 finished; /* 0x2F8 */ char pad2F8[0x40]; /* 0x338 */ s32 championshipRank; /* 0x33C */ char pad33C[0x3C]; };

struct S_80226890 { /* 0x0 */ s32 unk0; /* 0x4 */ s32 unk4; };

struct GameSettings { /* 0x00 */ s32 mode; /* 0x04 */ s16 players; /* 0x06 */ s16 riders; /* 0x08 */ s32 waveLevel; /* 0x0C */ s32 missesAllowed; /* 0x10 */ s32 laps; /* 0x14 */ s32 handicap; };

struct TipTicker { /* 0x00 */ s32 active; /* 0x04 */ s32 count; /* 0x08 */ s32 width; /* 0x0C */ s32 x[3]; /* 0x18 */ s32 text[3]; };

struct TimeRecord { /* 0x00 */ s32 time; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s32 difficulty; /* 0x10 */ s8 initials[4]; };
struct StuntRecord { /* 0x00 */ s32 score; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s8 initials[4]; };
struct RiderProfile { /* 0x0 */ s8 name[0xB]; /* 0xB */ s8 settings[3]; };
struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[4]; };
extern struct S_801CE5F8 *gMenuPool;
extern f32 gSinTable[];
extern s16 gPlacePoints[];
extern s16 gPointsToAdvance[][8];
extern s32 gTotalPoints[4];
extern s32 gRoundTimes[];
extern s32 gVersusWins[];
extern s32 gPlayer2Craft;
extern u16 gBuoyMissesOn;
extern s32 gVsResult;
extern s32 gRiderControl;
extern struct TimeRecord gTimeRecords[][3];
extern struct TimeRecord gLapRecords[];
extern struct TimeRecord gReverseRecords[];
extern struct StuntRecord gStuntRecords[][3];
extern struct RiderProfile gRiderProfiles[];
extern s32 gStuntRecordRank;
extern s32 gDolphinConditionMet;
extern s16 gDolphinUnlocked;
extern s8 gSaveFlags;
extern s32 gRacerRiders[];
extern s32 gRaceClockStopped;
Gfx *RaceScreen_RunVersusRetire(Gfx *gfx);
void RaceScreen_CheckRaceOver(void);
void RaceScreen_RunFinished(void);
extern Gfx segment1_dl_6F1B8[];
extern s16 gPauseResult;
extern s32 gChampionshipStarted;
void RaceScreen_Init(void);
void RaceScreen_UpdateTips(void);
extern s32 gCourseID;
extern s32 gGameState;
extern s16 gRideDolphin;
extern struct GameSettings gGameSettings;
extern s32 gStateChanged;
extern s16 gFadeTransitionDone;
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s16 gPauseAllowed;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateStep;
extern s32 gStateTimer;
extern s32 gHudSlideOut;
void RaceScreen_Update(void);
void RaceScreen_RunTie(void);
void RaceScreen_EnterTie(void);
void RaceScreen_LeaveFromPause(s32 nextState);
void RaceScreen_EnterFinalResults(s32 nextState);
void RaceScreen_LeaveDemo(s32 nextState);
void RaceScreen_StartTip(s32 tip);
extern s32 gDifficulty;
extern struct S_80226890 gTextImagesTips[];
Gfx *RaceScreen_DrawFinalBoard(Gfx *gfx);
void RaceScreen_RunFinalResults(void);
extern s32 gFrameBuffers[];
extern s32 gDrawBufferIndex;
extern s32 gPlayers;
extern Gfx segment1_dl_6F168[];
extern s32 gTimeRecordRank;
extern s32 gIsNewLapRecord;
extern s16 gReverseCourses;
extern s32 gRoundCourse;
extern s32 gRoundPoints[][4];
extern s32 gRound;
extern Gfx segment1_dl_6F628[];
extern s16 gCurrentPauseMenuOption;
extern struct RaceInfo gRaceInfo;
extern struct RaceRider gRaceRiders[];
extern s16 gRiderAdvances[];
extern s32 gPlayer1Craft;
extern struct S_79B70_0 gPlayerSound;
extern s8 gRivalSound;
extern s32 gGameMode;
extern s32 gStartPhase;
extern s32 gViewIndex;
extern struct InputRecord gInput[];
extern struct Craft gCrafts[];
extern s16 gRaceLoser;

s32 gRaceEndTimer = 0;
s32 gTipTexts[11][3] = { { 0x21, -1, -1 }, { 0x22, 0x23, -1 }, { 0x24, 0x25, -1 }, { 0x26, 0x27,
    -1 }, { 0x28, 0x29, -1 }, { 0x2A, 0x2B, -1 }, { 0x2A, 0x2C, -1 }, { 0x2D, 0x2E, -1 }, { 0x2F, 0x30, 0x31
    }, { 0x32, 0x33, 0x34 }, { 0x35, 0x36, -1 } };
struct TipTicker gEmptyTipTicker = { 0, 0, 0, { 0, 0, 0 }, { 0, 0, 0 } };
s32 gTipStep = 0;                                   /* 0 pause, 1 next tip, 2 tip runs */
s32 gTipTimer = 0;
s32 gTipNumber = 0;
s32 D_802C94F8_ovl_1B55A0[2] = { 0, 0 };
s32 gRaceEndLeaving = 0;
s32 gRaceEndInputDelay = 0;
s32 gRaceEndTimeout = 0;
s32 gCircuitWonDelay = 0;
s32 gCircuitWon = 0;
s32 gFinalResultsLastRound[3] = { 6, 6, 7 };
u32 gFinalResultsStep = 0;
s32 gFinalResultsX = 0x140;
s32 gFinalResultsTextAlpha = 0;
s32 gFinalResultsPanelAlpha = 0;
s32 gFinalResultsRowsWaiting = 3;
s32 gFinalResultsRowX[4] = { 0x140, 0x140, 0x140, 0x140 };
s32 gFinalResultsPlaceTexts[5] = { 0x50, 0x51, 0x52, 0x53, 0x54 };
s32 gFinalResultsPointsHighlighted = 0;             /* 1 while leaving */
Vp gFinalResultsViewport = {{{ 640, 480, 511, 0 }, { 640, 480, 511, 0 }}};
s32 gDemoTimer = 0;
s32 gVersusRetireStep;                              /* 1 fade out, 2 fading */
s32 gVersusRetireTimer;
struct TipTicker gTipTicker;
s32 gFinalResultsIsLastRound;
s32 gFinalResultsTimer;
s32 gFinalResultsOddRowX;
s32 gFinalResultsPerspNorm[2];
struct S_1B55A0_1 { /* 0x0000 */ char pad0[0xC80]; /* 0x0C80 */ Mtx unkC80[4][3]; };
extern Gfx segment1_dl_6F488[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80[];
extern Vp gMenuPoolSeg_1280[];
extern s32 gCircuitRanking[];
extern s32 gRoundRanking[];
extern u8 gFontWidths0[];

/* Runs each frame of a race; in the warm-up of a championship it also runs the tips. */
void RaceScreen_Update(void) {
    if ((gStateChanged != 0) && (gGameState == 0x28)) {
        RaceScreen_Init();
    }
    if ((gCourseID == 0) && (gGameSettings.mode == 4) && (gRideDolphin == 0)) {
        RaceScreen_UpdateTips();
    }
}

/* Clears the variables of a new race. */
void RaceScreen_Init(void) {
    gRaceEndTimer = 0;
    if (gGameSettings.mode == 4) {
        if (gCourseID == 0) {
            gTipTicker = gEmptyTipTicker;
        }
        gFinalResultsIsLastRound = gFinalResultsLastRound[gDifficulty];
    }
}

/* Shows the eleven tips of the warm-up one after the other, with a pause between them. */
void RaceScreen_UpdateTips(void) {
    switch (gTipStep) {
    case 0:
        gTipTimer -= 1;
        if (gTipTimer <= 0) {
            gTipStep = 1;
            gTipTimer = 0;
        }
        break;
    case 1:
        gTipStep = 2;
        RaceScreen_StartTip(gTipNumber);
        gTipNumber += 1;
        if (gTipNumber >= 0xB) {
            gTipNumber = 0;
        }
        break;
    case 2:
        if (gTipTicker.active == 0) {
            gTipStep = 0;
            if (gTipNumber != 1) {
                gTipTimer = 0x64;
            } else {
                gTipTimer = 0;
            }
        }
        break;
    }
}

/* Puts the up to three parts of a tip in line to the right of the screen and starts the sound that goes
 * with it. */
void RaceScreen_StartTip(s32 tip) {
    s32 i;
    s32 x;
    s32 text;
    s32 width;
    struct TipTicker *ticker;

    gTipTicker = gEmptyTipTicker;
    ticker = &gTipTicker;
    ticker->active = 1;
    x = 0x122;
    for (i = 0; i < 3; i++) {
        text = gTipTexts[tip][i];
        ticker->x[i] = x;
        ticker->text[i] = text;
        if (text != -1) {
            ticker->count += 1;
            width = gTextImagesTips[text].unk4 + 1;
            ticker->width += width;
            x += width;
        }
    }
    Audio_PlayGuideVoice(tip);
}

/* Draws what lies over the race and runs the step that fits the game state. When leaving from the pause
 * menu it starts the chosen screen after the fade-out. */
Gfx *RaceScreen_Draw(Gfx *gfx) {
    s32 i;

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x28) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gfx = Game_DrawScene(gfx);
    if (gCurrentPauseMenuOption == -1) {
        gfx = Menu_DrawBanners(gfx);
    }
    if (gPlayers == 2) {
        gfx = RaceScreen_RunVersusRetire(gfx);
    }
    if ((gCourseID == 0) && (gGameSettings.mode == 4) && (gRideDolphin == 0)) {
        gfx = RaceScreen_DrawTip(gfx);
    }
    if (gPlayers == 1) {
        gSPDisplayList(gfx++, segment1_dl_6F168);
    } else {
        gSPDisplayList(gfx++, segment1_dl_6F1B8);
    }
    if (gGameState == 0x28) {
        Camera_UpdateViewInput();
        RaceScreen_CheckRaceOver();
    } else if (gGameState == 0x29) {
        RaceScreen_RunRetired();
    } else if (gGameState == 0x2A) {
        RaceScreen_RunFinished();
    } else if (gGameState == 0x2C) {
        RaceScreen_RunTie();
    } else if ((gGameState == 0x2B) && (gFadeTransitionDone == 1)) {
        gCurrentPauseMenuOption = -1;
        gPauseResult = 0;
        switch (gNextGameState) {
        case 2:
            Mode_StartTitle();
            Animal_StopSounds();
            break;
        case 40:
            Game_StartRace();
            Animal_StopSounds();
            break;
        case 10:
            Mode_StartRiderSelect();
            Animal_StopSounds();
            break;
        case 20:
            Mode_StartCourseSelect();
            Animal_StopSounds();
            break;
        case 30:
            if (gRoundCourse == 0) {
                gGameSettings.riders = 4;
                for (i = 0; i < gGameSettings.riders; i++) {
                    gRoundPoints[gRound][i] = 0;
                }
                gRound += 1;
            } else {
                gChampionshipStarted = 1;
                gRound = 0;
                if (gDifficulty == 0) {
                    gRound = 1;
                }
            }
            Mode_StartCourseIntro();
            Animal_StopSounds();
            break;
        }
    }
    return gfx;
}

/* Finds out whether the race is over: who has finished or is out of the race, who won between two players,
 * and whether the last round of a championship brought enough points. */
void RaceScreen_CheckRaceOver(void) {
    s32 startNow;
    s32 points;
    s32 pointsNeeded;

    if ((gFadeTransitionDone == 1) && (gGameState == 0x28)) {
        if ((gRideDolphin != 0) && (gGameMode == 4) && (gCourseID == 0)) {
            Sfx_StartEngine1FreePractice(&gPlayerSound);
        } else {
            Sfx_StartEngine1(&gPlayerSound);
        }
        Sfx_StartEngine2(&gRivalSound);
    }
    if (gCourseID == 0) {
        if (gRaceInfo.startCountdown != 0) {
            if (gRaceEndTimer == 0) {
                gStartPhase = 1;
                gRaceEndTimer = -1;
            }
            if ((gStartPhase == 2) && (gCurrentPauseMenuOption == -1)) {
                gRiderControl = 3;
            }
        }
    } else {
        startNow = 0;
        if (gRaceEndTimer >= 0) {
            gRaceEndTimer += 1;
            if (gPlayers == 1) {
                if ((gGameMode == 0xB) || (gGameMode == 0)) {
                    if (gRaceEndTimer >= 0xA) {
                        startNow = 1;
                    }
                } else {
                    if (gRaceEndTimer >= 0x32) {
                        startNow = 1;
                    }
                }
            } else {
                if (gRaceEndTimer >= 0x2E) {
                    startNow = 1;
                }
            }
            if (startNow != 0) {
                gStartPhase = 1;
                gRaceEndTimer = -1;
            }
        }
        if ((gStartPhase == 2) && (gCurrentPauseMenuOption == -1)) {
            gRiderControl = 3;
        }
    }
    if (gPlayers == 1) {
        if (gRaceRiders[gPlayer1Craft].finished != 0) {
            if (gGameSettings.mode == 4) {
                gRoundTimes[gRound] = gRaceRiders[gPlayer1Craft].raceTime;
                if (gFinalResultsIsLastRound == gRound) {
                    points = gTotalPoints[0] + gPlacePoints[gRaceRiders[gPlayer1Craft].racePosition];
                    pointsNeeded = gPointsToAdvance[gDifficulty][gRound];
                    if (points >= pointsNeeded) {
                        gCircuitWon = 1;
                    }
                }
            }
            RaceScreen_EnterFinished();
        } else if ((gBuoyMissesOn != 0) && (gRaceRiders[gPlayer1Craft].retired != 0)) {
            if (gGameSettings.mode == 4) {
                gRoundTimes[gRound] = gRaceRiders[gPlayer1Craft].raceTime;
                if (gFinalResultsIsLastRound == gRound) {
                    points = gTotalPoints[0];
                    pointsNeeded = gPointsToAdvance[gDifficulty][gRound];
                    if (points >= pointsNeeded) {
                        gCircuitWon = 1;
                    }
                }
            }
            gRaceLoser = 1;
            RaceScreen_EnterRetired();
        }
    } else {
        if ((gRaceRiders[gPlayer1Craft].finished != 0) && (gRaceRiders[gPlayer2Craft].finished != 0)) {
            if (gRaceRiders[gPlayer1Craft].raceTime == gRaceRiders[gPlayer2Craft].raceTime) {
                gRaceLoser = 3;
                RaceScreen_EnterTie();
                gVsResult = 3;
            } else if (gRaceRiders[gPlayer1Craft].raceTime < gRaceRiders[gPlayer2Craft].raceTime) {
                gRaceLoser = 2;
                if (gVersusWins[0] < 0x63) {
                    gVersusWins[0] += 1;
                }
                RaceScreen_EnterFinished();
                gVsResult = 1;
            } else {
                gRaceLoser = 1;
                if (gVersusWins[1] < 0x63) {
                    gVersusWins[1] += 1;
                }
                RaceScreen_EnterFinished();
                gVsResult = 2;
            }
        } else if (gRaceRiders[gPlayer1Craft].finished != 0) {
            gRaceLoser = 2;
            if (gVersusWins[0] < 0x63) {
                gVersusWins[0] += 1;
            }
            RaceScreen_EnterFinished();
            gVsResult = 1;
        } else if (gRaceRiders[gPlayer2Craft].finished != 0) {
            gRaceLoser = 1;
            if (gVersusWins[1] < 0x63) {
                gVersusWins[1] += 1;
            }
            RaceScreen_EnterFinished();
            gVsResult = 2;
        } else if (gBuoyMissesOn != 0) {
            if ((gRaceRiders[gPlayer1Craft].retired != 0) && (gRaceRiders[gPlayer2Craft].retired != 0)) {
                gRaceLoser = 3;
                RaceScreen_EnterTie();
                gVsResult = 3;
            } else if (gRaceRiders[gPlayer1Craft].retired != 0) {
                gRaceLoser = 1;
                if (gVersusWins[1] < 0x63) {
                    gVersusWins[1] += 1;
                }
                gVsResult = 2;
            } else if (gRaceRiders[gPlayer2Craft].retired != 0) {
                gRaceLoser = 2;
                if (gVersusWins[0] < 0x63) {
                    gVersusWins[0] += 1;
                }
                gVsResult = 1;
            }
            if ((gRaceLoser == 1) || (gRaceLoser == 2)) {
                RaceScreen_EnterRetired();
            }
        }
    }
}

/* State 41: after RETIRE or TIME UP, goes on to the results, the retry menu or the next round. */
void RaceScreen_RunRetired(void) {
    s32 i;

    if (gPlayers == 1) {
        if (gCircuitWon != 0) {
            if (gCircuitWonDelay > 0) {
                gCircuitWonDelay -= 1;
            }
            if (gCircuitWonDelay == 0) {
                RaceScreen_EnterFinalResults(0x66);
            }
        }
    } else if (gVersusRetireStep == 1) {
        gVersusRetireStep = 2;
        FadeTransition_Set(1, 4, 0);
    }
    if (gFadeTransitionDone == 1) {
        if (gPlayers == 1) {
            switch (gGameSettings.mode) {              /* irregular */
            case 4:
                if (gRoundCourse == 0) {
                    gGameSettings.riders = 4;
                    for (i = 0; i < gGameSettings.riders; i++) {
                        gRoundPoints[gRound][i] = 0;
                    }
                    gRound += 1;
                    Mode_StartCourseIntro();
                } else {
                    Race_SettleResults();
                    Mode_StartStandings();
                }
                break;
            case 0:
            case 11:
                Mode_StartAfterRaceMenu();
                break;
            default:
                Mode_StartTitle();
                break;
            }
        } else {
            Mode_StartAfterVsMenu();
        }
        Animal_StopSounds();
    }
}

/* State 42: waits for a button after FINISH!, writes the rider's name into new records, saves them and
 * starts the screen that follows. */
void RaceScreen_RunFinished(void) {
    s32 i;

    if (((gGameSettings.mode == 0) || (gGameSettings.mode == 4)) && (gRaceEndLeaving == 0)) {
        gRaceEndInputDelay -= 1;
        if (gRaceEndInputDelay < 0) {
            gRaceEndInputDelay = 0;
        }
        if (gRaceEndInputDelay == 0) {
            if (gCircuitWon != 0) {
                RaceScreen_EnterFinalResults(0x66);
            } else {
                if (gRaceEndTimeout < 0x4B0) {
                    gRaceEndTimeout += 1;
                }
                if ((gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) || (gRaceEndTimeout == 0x4B0)) {
                    gRaceEndLeaving = 1;
                    FadeTransition_Set(1, 4, 0);
                }
            }
        }
    }
    if (gFadeTransitionDone == 1) {
        Animal_StopSounds();
        switch (gGameSettings.mode) {
        case 4:
            if (gRoundCourse == 0) {
                gGameSettings.riders = 4;
                Mode_StartCourseIntro();
                break;
            }
            if (gTimeRecordRank != 0) {
                if (gReverseCourses != 0) {
                    for (i = 0; i < 3; i++) {
                        gReverseRecords[gCourseID].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                    }
                    gReverseRecords[gCourseID].initials[i] = 0;
                } else {
                    for (i = 0; i < 3; i++) {
                        gTimeRecords[gCourseID][gTimeRecordRank - 1].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                    }
                    gTimeRecords[gCourseID][gTimeRecordRank - 1].initials[i] = 0;
                }
            }
            if (gIsNewLapRecord != 0) {
                for (i = 0; i < 3; i++) {
                    gLapRecords[gCourseID].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                }
                gLapRecords[gCourseID].initials[i] = 0;
            }
            Race_SettleResults();
            if ((gTimeRecordRank != 0) || (gIsNewLapRecord != 0)) {
                if (gReverseCourses != 0) {
                    Save_WriteReverseRecord(gCourseID);
                } else {
                    Save_WriteTimeRecords(gCourseID);
                }
            }
            Mode_StartStandings();
            break;
        case 0:
            if (gTimeRecordRank != 0) {
                if (gReverseCourses != 0) {
                    for (i = 0; i < 3; i++) {
                        gReverseRecords[gCourseID].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                    }
                    gReverseRecords[gCourseID].initials[i] = 0;
                } else {
                    for (i = 0; i < 3; i++) {
                        gTimeRecords[gCourseID][gTimeRecordRank - 1].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                    }
                    gTimeRecords[gCourseID][gTimeRecordRank - 1].initials[i] = 0;
                }
            }
            if (gIsNewLapRecord != 0) {
                for (i = 0; i < 3; i++) {
                    gLapRecords[gCourseID].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                }
                gLapRecords[gCourseID].initials[i] = 0;
            }
            if ((gTimeRecordRank != 0) || (gIsNewLapRecord != 0)) {
                if (gReverseCourses != 0) {
                    Save_WriteReverseRecord(gCourseID);
                } else {
                    Save_WriteTimeRecords(gCourseID);
                }
                Mode_StartRecordNameEntry();
            } else {
                Mode_StartCourseRecords();
            }
            break;
        case 11:
            if (gStuntRecordRank != 0) {
                for (i = 0; i < 3; i++) {
                    gStuntRecords[gCourseID][gStuntRecordRank - 1].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                }
                gStuntRecords[gCourseID][gStuntRecordRank - 1].initials[i] = 0;
                Save_WriteStuntRecords(gCourseID);
            }
            if ((gDolphinConditionMet != 0) && (gDolphinUnlocked == 0)) {
                gSaveFlags |= 0x10;
                gDolphinUnlocked = 1;
                Save_WriteProgress();
            }
            Mode_StartStuntResult();
            break;
        default:
            Mode_StartAfterVsMenu();
            break;
        }
    }
}


/* State 44: neither player won; starts the 2P VS. results after the fade-out. */
void RaceScreen_RunTie(void) {
    if (gFadeTransitionDone == 1) {
        Animal_StopSounds();
        Mode_StartAfterVsMenu();
    }
}

/* Between two players, times how long the race goes on after one is out of it. */
Gfx *RaceScreen_RunVersusRetire(Gfx *gfx) {
    s32 unused;

    if (gGameState == 0x2A) {
        if (gRaceLoser == 1) {
            unused = 0;
        }
    } else if (gGameState == 0x29) {
        if (gVersusRetireTimer < 0x1E) { gRaceClockStopped = 1; if (gRaceLoser == 1) { unused = 0; } } else { unused = 0; }
        gVersusRetireTimer += 1;
        if ((gVersusRetireTimer >= 0x3D) && (gVersusRetireStep == 0)) {
            gVersusRetireStep = 1;
        }
    }
    return gfx;
}

/* Moves the present tip to the left and draws it. */
Gfx *RaceScreen_DrawTip(Gfx *gfx) {
    s32 i;
    struct TipTicker *ticker;

    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x16, 0xC5, 0x114, 0x14);
    if (gTipTicker.active != 0) {
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gDPPipeSync(gfx++);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 30, 20, 290, 218);
        ticker = &gTipTicker;
        for (i = 0; i < ticker->count; i++) {
            if (gTipTicker.text[i] != -1) {
                if (gCurrentPauseMenuOption == -1) {
                    gTipTicker.x[i] -= 2;
                }
                gfx = Menu_DrawTextImage(gfx, TEXT_TIP, gTipTicker.text[i], gTipTicker.x[i], 0xC8, 0);
            }
        }
        if (ticker->x[0] < -ticker->width) {
            ticker->active = 0;
        }
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    return gfx;
}

/* Starts state 41: notes which riders reached the place they need, and shows RETIRE or TIME UP. */
void RaceScreen_EnterRetired(void) {
    s32 i;
    u16 timeUp;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x29;
    gScreen = 1;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gVersusRetireTimer = 0;
    gVersusRetireStep = 0;
    if (gGameSettings.mode == 4) {
        for (i = 0; i < 4; i++) {
            if (gRaceInfo.placesNeeded[i] >= gRaceRiders[i].racePosition) {
                gRiderAdvances[i] = 1;
            } else {
                gRiderAdvances[i] = 0;
            }
        }
    }
    if (gPlayers == 1) {
        if (gCircuitWon != 0) {
            gCircuitWonDelay = 0x78;
        } else {
            FadeTransition_Set(1, 4, 0x78);
        }
    }
    Menu_AddBanner(BANNER_NONE, 0);
    if (gPlayers == 1) {
        timeUp = 0;
        if ((gRaceRiders[gPlayer1Craft].retired != 1) && (gRaceRiders[gPlayer1Craft].retired == 2)) {
            timeUp = 1;
        }
        Menu_AddBanner(BANNER_RETIRE, timeUp);
    }
    gPauseAllowed = 0;
    Sfx_StopEngine1();
    Sfx_StopEngine2();
    Audio_FadeOutScene(4);
    Audio_SetScene(4, 0);
}

/* Starts state 42: notes which riders reached the place they need, sets how long buttons are ignored (this
 * depends on unk16C8 of the craft), shows FINISH! and starts the music that fits the result. */
void RaceScreen_EnterFinished(void) {
    s32 i;
    s32 x;
    s32 winner;
    s32 noBestTime;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x2A;
    gScreen = 1;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gRaceEndLeaving = 0;
    if (gGameSettings.mode == 4) {
        for (i = 0; i < 4; i++) {
            if (gRaceInfo.placesNeeded[i] >= gRaceRiders[i].racePosition) {
                gRiderAdvances[i] = 1;
            } else {
                gRiderAdvances[i] = 0;
            }
        }
    }
    if (gPlayers == 1) {
        x = gCrafts[gPlayer1Craft].resultAnim;
        if (x == 1) {
            gRaceEndInputDelay = 0x82;
        } else if (x == 2) {
            gRaceEndInputDelay = 0x8C;
        } else if (x == 3) {
            gRaceEndInputDelay = 0x64;
        } else if (x == 4) {
            gRaceEndInputDelay = 0x78;
        } else if (x == 5) {
            gRaceEndInputDelay = 0x6E;
        } else {
            gRaceEndInputDelay = 0x64;
        }
        if (gGameMode == 0xB) {
            FadeTransition_Set(1, 4, gRaceEndInputDelay);
        }
        gRaceEndTimeout = 0;
    } else {
        FadeTransition_Set(1, 4, 0x64);
    }
    Menu_AddBanner(BANNER_NONE, 0);
    if (gPlayers == 1) {
        Menu_AddBanner(BANNER_FINISH, 1);
    }
    gPauseAllowed = 0;
    switch (gGameSettings.mode) {
    case 11:
        break;
    case 0:
        if (gTimeRecordRank == 1) {
            noBestTime = 0;
        } else {
            noBestTime = 1;
        }
        Audio_FadeOutScene(6);
        Audio_SetScene(6, noBestTime);
        break;
    default:
        Audio_FadeOutScene(6);
        if (gRaceInfo.placeNeeded >= gRaceRiders[gPlayer1Craft].racePosition) {
            Audio_SetScene(6, (gRaceRiders[gPlayer1Craft].racePosition) + 1);
        } else {
            Audio_SetScene(6, 5);
        }
        break;
    case 1:
        Audio_FadeOutScene(6);
        if (gRaceLoser == 3) {
            winner = 0;
        } else {
            if (gRaceLoser == 1) {
                winner = 2;
            } else {
                winner = 1;
            }
        }
        Audio_SetScene(6, winner);
        break;
    }
    Sfx_StopEngine1();
    Sfx_StopEngine2();
}


/* Starts state 44. */
void RaceScreen_EnterTie(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x2C;
    gScreen = 1;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    FadeTransition_Set(1, 4, 0x64);
    Menu_AddBanner(BANNER_NONE, 0);
    gPauseAllowed = 0;
    Audio_FadeOutScene(4);
    Audio_SetScene(4, 0);
    Sfx_StopEngine1();
    Sfx_StopEngine2();
}


/* Starts state 43 from the pause menu; nextState is the game state that follows. */
void RaceScreen_LeaveFromPause(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x2B;
    gScreen = 1;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    FadeTransition_Set(1, 4, 0);
    gPauseAllowed = 0;
    Sfx_StopEngine1();
    Sfx_StopEngine2();
    if (gNextGameState == 2) {
        Audio_FadeOutScene(0);
        return;
    }
    if (gNextGameState == 0x1E) {
        Audio_FadeOutScene(2);
        return;
    }
    if (gNextGameState == 0x28) {
        Audio_FadeOutScene(7);
        return;
    }
    if (gNextGameState == 0xA) {
        Audio_FadeOutScene(1);
        return;
    }
    if (gNextGameState == 0x14) {
        Audio_FadeOutScene(0xA);
    }
}


/* Starts state 45, the results after a championship was won; nextState is the ending. */
void RaceScreen_EnterFinalResults(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x2D;
    gScreen = 1;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    Menu_AddBanner(BANNER_NONE, 0);
    gHudSlideOut = 1;
    Audio_SetScene(3, 0);
}

/* State 45: on the first frame stores names in new records, adds up the circuit and marks it as won. Then
 * moves the rows and places the rider pictures. */
void RaceScreen_UpdateFinalResults(void) {
    s32 i;
    s32 showRanking;
    s32 x;
    f32 eyeX;
    f32 eyeZ;
    f32 scale[4][4];
    f32 view[4][4];
    f32 model[4][4];
    s32 pad;
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    if (gStateChanged != 0) {
        if (gTimeRecordRank != 0) {
            if (gReverseCourses != 0) {
                for (i = 0; i < 3; i++) {
                    gReverseRecords[gCourseID].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                }
                gReverseRecords[gCourseID].initials[i] = 0;
            } else {
                for (i = 0; i < 3; i++) {
                    gTimeRecords[gCourseID][gTimeRecordRank - 1].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
                }
                gTimeRecords[gCourseID][gTimeRecordRank - 1].initials[i] = 0;
            }
        }
        if (gIsNewLapRecord != 0) {
            for (i = 0; i < 3; i++) {
                gLapRecords[gCourseID].initials[i] = gRiderProfiles[gRacerRiders[0]].name[i];
            }
            gLapRecords[gCourseID].initials[i] = 0;
        }
        Race_SettleResults();
        Game_ScoreRound();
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
    }
    switch (gFinalResultsStep) {
    case 0:
        showRanking = 0;
        break;
    case 1:
        showRanking = 0;
        gFinalResultsX -= 0x28;
        if (gFinalResultsX < 0x14) {
            gFinalResultsX = 0x14;
        }
        break;
    case 2:
        showRanking = 0;
        break;
    case 3:
        showRanking = 0;
        gFinalResultsX -= 0x28;
        if (gFinalResultsX < -0x109) {
            gFinalResultsX = -0x109;
        }
        break;
    case 4:
        showRanking = 1;
        gFinalResultsTimer += 1;
        if (gFinalResultsTimer > 10) {
            gFinalResultsTimer = 10;
        }
        gFinalResultsPanelAlpha = gFinalResultsTimer * 170 / 10;
        gFinalResultsTextAlpha = gFinalResultsTimer * 255 / 10;
        break;
    case 5:
        showRanking = 1;
        gFinalResultsTimer += 1;
        if (gFinalResultsTimer >= 0x10) {
            gFinalResultsTimer = 0;
            if (gFinalResultsRowsWaiting > 0) {
                gFinalResultsRowsWaiting -= 1;
                Audio_PlayEvent(0x31, 0);
            }
        }
        for (i = 0; i < 4; i++) {
            if (gFinalResultsRowsWaiting + -i <= 0) {
                gFinalResultsRowX[i] -= 0x3C;
                if (gFinalResultsRowX[i] < 0x14) {
                    gFinalResultsRowX[i] = 0x14;
                }
            }
        }
        break;
    case 6:
    case 7:
        showRanking = 1;
        break;
    }
    gFinalResultsOddRowX = 0x28 - gFinalResultsX;
    Mtx_Perspective(&gMenuPool->unkA40, (u16 *) gFinalResultsPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.04f);
    eyeX = gSinTable[0x400] * 500.0f;
    eyeZ = gSinTable[0] * 500.0f;
    Mtx_LookAt(viewFixed, view, eyeX, 0, eyeZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    Mtx_ToFloat(scaleFixed, scale);
    Mtx_Multiply(view, scale, model);
    for (i = 0; i < 4; i++) {
        if (showRanking == 0) {
            if (i & 1) {
                x = gFinalResultsOddRowX;
            } else {
                x = gFinalResultsX;
            }
        } else {
            x = gFinalResultsRowX[i];
        }
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        gMenuPool->unk1280[i] = gFinalResultsViewport;
        if (i & 1) {
            gMenuPool->unk1280[i].vp.vtrans[0] = (x + 0x42) << 2;
        } else {
            gMenuPool->unk1280[i].vp.vtrans[0] = (x + 0x42) << 2;
        }
        gMenuPool->unk1280[i].vp.vtrans[1] = (i * 0x20 + 0x58) << 2;
    }
}

/* Draws state 45 over the running game. After the fade-out saves the settings and records, and starts the
 * ending. */
Gfx *RaceScreen_DrawFinalResults(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
    }
    gfx = Game_DrawScene(gfx);
    gfx = Gfx_ClearDepthBuffer(gfx);
    gDPPipeSync(gfx++);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, (gFrameBuffers[gDrawBufferIndex] + 0x80000000));
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    gfx = RaceScreen_DrawFinalBoard(gfx);
    if (gPlayers == 1) {
        gSPDisplayList(gfx++, segment1_dl_6F168);
    }
    RaceScreen_RunFinalResults();
    if (gFadeTransitionDone == 1) {
        Save_WriteProgress();
        if ((gTimeRecordRank != 0) || (gIsNewLapRecord != 0)) {
            if (gReverseCourses != 0) {
                Save_WriteReverseRecord(gCourseID);
            } else {
                Save_WriteTimeRecords(gCourseID);
            }
        }
        Mode_StartCeremony();
    }
    return gfx;
}

/* Draws first the RACE RESULTS (rank, rider, time, points of this round), then the CIRCUIT RANKING (rank,
 * rider, sum of points, and the points of each round). */
Gfx *RaceScreen_DrawFinalBoard(Gfx *gfx) {
    s32 i;
    s32 x;
    s32 showRanking;
    s32 mode;
    s32 titleX;
    s32 titleWidth;
    s32 pad2;
    s32 timeStyle;
    s32 score;
    s32 pointsStyle;
    s32 round;
    s32 firstRound;
    s32 rankShift;
    s32 rank;
    s32 last;
    s32 place;
    s32 pointsX;
    s32 headingX;
    s32 rider;
    s32 pad;
    s8 *name;
    s8 rankText[0xC];
    s8 pointsText[0xC];

    switch (gFinalResultsStep) {
    case 0:
    case 1:
    case 2:
    case 3:
        showRanking = 0;
        titleX = 0x24;
        titleWidth = 0xBF;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        showRanking = 1;
        titleX = 0xD;
        titleWidth = 0xF4;
        break;
    }
    if (showRanking == 0) {
        mode = 0;
    } else {
        mode = 2;
    }
    gSPDisplayList(gfx++, segment1_dl_6F628);
    if (showRanking == 0) {
        gfx = Gfx_DrawPanel(gfx, mode, gFinalResultsX + titleX + 8, 0x19, titleWidth, 0x18);
        gfx = Gfx_DrawPanel(gfx, mode, gFinalResultsOddRowX + 8, 0x34, 0x109, 0x10);
        gfx = Gfx_DrawPanel(gfx, mode, gFinalResultsX + 8, 0xC7, 0x109, 0x10);
        for (i = 0; i < 4; i++) {
            if (i & 1) {
                x = gFinalResultsOddRowX;
            } else {
                x = gFinalResultsX;
            }
            gfx = Gfx_DrawPanel(gfx, mode, x + 8, i * 0x20 + 0x47, 0x109, 0x1C);
        }
    } else {
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, gFinalResultsPanelAlpha);
        gfx = Gfx_DrawPanel(gfx, mode, titleX + 0x1C, 0x19, titleWidth, 0x18);
        gfx = Gfx_DrawPanel(gfx, mode, 0x1C, 0x34, 0x109, 0x10);
        gfx = Gfx_DrawPanel(gfx, mode, 0x1C, 0xC7, 0x109, 0x10);
        for (i = 0; i < 4; i++) {
            gfx = Gfx_DrawPanel(gfx, mode, gFinalResultsRowX[i] + 8, i * 0x20 + 0x47, 0x109, 0x1C);
        }
    }
    rankShift = 0;
    if (showRanking == 0) {
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_RACE_RESULTS, gFinalResultsX + 0x35, 0x1C, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_TO_ADVANCE, gFinalResultsX + 0x18, 0xCA, 0);
    } else {
        gfx = Font_SetStyle(gfx, 0xA, gFinalResultsTextAlpha, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_CIRCUIT_RANKING, 0x3D, 0x1C, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS_NEEDED, 0x2C, 0xCA, 0);
    }
    if (showRanking == 0) {
        headingX = gFinalResultsOddRowX;
    } else {
        headingX = 0x14;
    }
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RANK, headingX + 0xD, 0x37, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_RIDER, headingX + 0x6D, 0x37, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_POINTS, headingX + 0xD7, 0x37, 0);
    gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
    for (i = 0; i < 4; i++) {
        if (showRanking == 0) {
            if (i & 1) {
                x = gFinalResultsOddRowX;
            } else {
                x = gFinalResultsX;
            }
        } else {
            x = gFinalResultsRowX[i];
        }
        gfx = Rect_Fill(gfx, x + 0x2A, i * 0x20 + 0x4A, x + 0x56, i * 0x20 + 0x5F);
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    rank = place = last = 1;
    for (i = 0; i < 4; i++) {
        if (showRanking == 0) {
            if (i & 1) {
                x = gFinalResultsOddRowX;
            } else {
                x = gFinalResultsX;
            }
        } else {
            x = gFinalResultsRowX[i];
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
            if (gRaceRiders[gRoundRanking[i]].retired != 0) {
                rankShift = 6;
                sprintf(rankText, "%s", "R");
            } else {
                sprintf(rankText, "%d", place);
            }
            name = gRiderProfiles[gRacerRiders[gRoundRanking[i]]].name;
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
            name = gRiderProfiles[gRacerRiders[gCircuitRanking[i]]].name;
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
            if (gPlayer1Craft != gCircuitRanking[i]) {
                pointsStyle = 0;
            } else {
                pointsStyle = 6;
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
            if (gRaceRiders[gRoundRanking[i]].retired != 0) {
                gfx = Font_SetStyle(gfx, mode, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_RETIRE, x + 0x5C, i * 0x20 + 0x58, 0);
            } else {
                gfx = Font_DrawTimeStyled(gfx, 1, gRaceRiders[gRoundRanking[i]].raceTime, x + 0x5C, i * 0x20 + 0x58, timeStyle, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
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
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gFinalResultsPlaceTexts[gRaceInfo.placeNeeded], gFinalResultsX + 0xA0, 0xCA, 0);
    } else {
        if (gFinalResultsPointsHighlighted == 0) {
            mode = 0xA;
        } else {
            mode = 6;
        }
        gfx = Font_SetStyle(gfx, mode, gFinalResultsTextAlpha, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_DrawNumberRight(gfx, 2, gPointsToAdvance[gDifficulty][gRound], 0x106, 0xC9);
    }
    gImmp1(gfx++, G_RDPHALF_1, *(u16 *) gFinalResultsPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    for (i = 0; i < 4; i++) {
        gSPViewport(gfx++, &gMenuPoolSeg_1280[i]);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (showRanking == 1) {
            rider = gCircuitRanking[i];
        } else {
            rider = gRoundRanking[i];
        }
        if (rider == 2) {
            rider = 3;
        } else if (rider == 3) {
            rider = 5;
        }
        gfx = Model_DrawWatercraft(gfx, rider, 0, 0, ((struct S_1B55A0_1 *) gMenuPool)->unkC80[i]);
    }
    return gfx;
}

/* Runs the steps of state 45: 0 waits, 1 the results slide in, 2 waits for a button, 3 they slide out, 4
 * the ranking fades in, 5 its rows come in, 6 waits for a button, 7 fades out. */
void RaceScreen_RunFinalResults(void) {
    s32 i;
    s32 count;
    s32 playSlideSound;

    playSlideSound = 0;
    switch (gFinalResultsStep) {
    case 0:
        gFinalResultsTimer += 1;
        if (gFinalResultsTimer >= 0x3C) {
            gFinalResultsStep = 1;
            gFinalResultsTimer = 0;
            playSlideSound = 1;
        }
        break;
    case 1:
        if (gFinalResultsX == 0x14) {
            gFinalResultsStep = 2;
            gFinalResultsTimer = 0;
        }
        break;
    case 2:
        if (gFinalResultsTimer < 0x258) {
            gFinalResultsTimer += 1;
        }
        if (gFinalResultsTimer >= 0x15) {
            if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
                gFinalResultsStep = 3;
                gFinalResultsTimer = 0;
                Audio_PlayEvent(0x11, 0);
            } else if (gFinalResultsTimer >= 0x258) {
                gFinalResultsStep = 3;
                gFinalResultsTimer = 0;
            }
        }
        break;
    case 3:
        if (gFinalResultsX == -0x109) {
            gFinalResultsStep = 4;
            gFinalResultsPanelAlpha = 0;
            gFinalResultsTimer = 0;
        }
        break;
    case 4:
        if (gFinalResultsTimer == 0xA) {
            gFinalResultsStep = 5;
            gFinalResultsTimer = 0;
            gFinalResultsPanelAlpha = 0xAA;
            gFinalResultsTextAlpha = 0xFF;
            gFinalResultsRowsWaiting = 3;
            Audio_PlayEvent(0x31, 0);
        }
        break;
    case 5:
        count = 0;
        for (i = 0; i < 4; i++) {
            if (gFinalResultsRowX[i] == 0x14) {
                count += 1;
            }
        }
        if (i == count) {
            gFinalResultsStep = 6;
            gFinalResultsTimer = 0;
        }
        break;
    case 6:
        count = 0;
        gFinalResultsTimer += 1;
        if (gFinalResultsTimer >= 0x190) {
            count = 1;
        }
        if ((gFinalResultsTimer >= 0x28) && (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON))) {
            count = 1;
            Audio_PlayEvent(0x11, 0);
        }
        if (count != 0) {
            gFinalResultsStep = 7;
            gFinalResultsTimer = 0;
            gFinalResultsPointsHighlighted = 1;
            FadeTransition_Set(3, 0x14, 0x14);
            Audio_FadeOutScene(0xB);
        }
        break;
    case 7:
        break;
    }
    if (playSlideSound != 0) {
        Audio_PlayEvent(0x31, 0);
    }
}

/* States 7 and 8: draws the demo and ends it after a button or when its time is over (600 frames in stunt
 * mode, else 800). */
Gfx *RaceScreen_DrawDemo(Gfx *gfx) {
    s32 startNow;
    s32 limit;

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 7) {
            gRaceEndTimer = 0;
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    if ((gFadeTransitionDone == 1) && (gGameState == 7)) {
        Sfx_StartEngine1(&gPlayerSound);
        Sfx_StartEngine2(&gRivalSound);
    }
    if (gRaceEndTimer >= 0) {
        gRaceEndTimer += 1;
        startNow = 0;
        if (gPlayers == 1) {
            if ((gGameMode == 0xB) || (gGameMode == 0)) {
                if (gRaceEndTimer >= 0xA) {
                    startNow = 1;
                }
            } else {
                if (gRaceEndTimer >= 0x32) {
                    startNow = 1;
                }
            }
        } else {
            if (gRaceEndTimer >= 0x2E) {
                startNow = 1;
            }
        }
        if (startNow != 0) {
            gStartPhase = 1;
            gRaceEndTimer = -1;
        }
    }
    gViewIndex = 0;
    gfx = Game_DrawScene(gfx);
    gDPPipeSync(gfx++);
    if (gPlayers == 1) {
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    } else {
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 12, 311, 229);
    }
    if (gGameState == 7) {
        gDemoTimer += 1;
        if (gGameMode == 0xB) {
            limit = 0x258;
        } else {
            limit = 0x320;
        }
        if ((gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) || (limit < gDemoTimer)) {
            RaceScreen_LeaveDemo(2);
        }
    } else if (gFadeTransitionDone == 1) {
        Mode_StartTitle();
    }
    return gfx;
}


/* Fades the demo out; nextState is the game state that follows. */
void RaceScreen_LeaveDemo(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 8;
    gScreen = 0;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    FadeTransition_Set(1, 4, 0);
    Menu_AddBanner(BANNER_NONE, 0);
    Sfx_StopEngine1();
    Sfx_StopEngine2();
    if (gNextGameState == 2) {
        Audio_FadeOutScene(0);
    }
}
