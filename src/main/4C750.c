#include "common.h"
#include "assets.h"
#include "course.h"
#include "gamestate.h"

extern s32 gNextFrameRetraces;
extern s32 gHudSlideOut;

/* This ROM's microcode numbers vertices in units of 5 and puts the vertex count at bit 9. */
#define gSPVertexW(pkt, v, n, v0) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = _SHIFTL(G_VTX, 24, 8) | _SHIFTL((v0) * 5, 16, 8) | _SHIFTL(((n) << 9) | (sizeof(Vtx) * (n) - 1), 0, 16); _g->words.w1 = (u32) (v); }
#define gSP1TriangleW(pkt, v0, v1, v2) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = _SHIFTL(G_TRI1, 24, 8); _g->words.w1 = _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) | _SHIFTL((v2) * 5, 0, 8); }
extern u16 *gFrameBuffers[3];
extern s32 gDrawBufferIndex;
extern Gfx segment1_dl_6F8A0[];
extern Gfx segment1_dl_6F8E8[];
struct BackgroundColor {
    u16 r;
    u16 g;
    u16 b;
};

struct AssetRequest {
    s16 pending;
    s32 pieces;
};
extern s32 gCourseModels[9];
extern s32 gCourseModels2P[9];
extern s32 gCourseData[9];
extern s32 gCourseData2P[9];
extern s16 gGameSettingsPlayers;
struct PadState {
    u16 held;
    u16 pressed;
    u16 released;
    u16 lastButtons;
    s8 stickX;
    s8 stickY;
};
struct InputRecord {
    struct PadState now;
    struct PadState last;
    s32 xRepeat;
    s32 yRepeat;
};
extern struct PadState gPads[4];
extern s32 gPadPorts[4];
extern u8 gPadBits;
extern s32 gPadCount;
extern OSContStatus gControllerStatus[4];
extern OSMesgQueue gControllerQueue;

struct MenuPool {
    Mtx orthoMtx;
    char unk40[0x1758];
};
extern s32 gSegment1Phys;
extern s32 gFrameBuffersPhys;
extern s32 gSegment13Addr;
extern s32 gSegment14Addr;
extern s32 gSegment8Addr;
extern char segment1_dl_0000[];
extern char segment1_rest[];
extern s32 gSegment8Bases[5];
struct AudioSettings {
    s32 output;
    s32 musicOn;
    s32 song;
};
extern s32 gFrameIndex;
extern s32 gTitleMenuCursor;

void func_802C7608(void);
void func_802C7090(void);
extern s32 gScreenCloudMode;
extern s32 gCourseID;
extern s32 gSwellHeight;
extern s16 gFadeDrawPass;
extern s32 gFontNextVertex;
extern s32 gScratchPool;

Gfx *func_802C5800();
Gfx *func_802C583C(Gfx *);
Gfx *func_802C5924(Gfx *);
Gfx *func_802C5968(Gfx *);
Gfx *func_802C5A7C(Gfx *);
Gfx *func_802C5AE4(Gfx *);
Gfx *func_802C5B40(Gfx *);
Gfx *func_802C5B4C(Gfx *);
Gfx *func_802C5B74(Gfx *);
Gfx *func_802C5B78(Gfx *);
Gfx *func_802C5BA4(Gfx *);
Gfx *func_802C5C1C(Gfx *);
Gfx *func_802C5D24(Gfx *);
Gfx *func_802C5D3C(Gfx *);
Gfx *func_802C5F50(Gfx *);
Gfx *func_802C5F6C(Gfx *);
Gfx *func_802C6944(Gfx *);
Gfx *func_802C7484(Gfx *);
Gfx *func_802C7D00(Gfx *);
Gfx *func_802C913C(Gfx *);


/* The scissored rectangle macro as this ROM's code expands it: no s16 casts, and the start coordinate is not put in parentheses. */
#define gSPScisTextureRectangleW(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX(xh, 0), 12, 12) | _SHIFTL(MAX(yh, 0), 0, 12)); _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX(xl, 0), 12, 12) | _SHIFTL(MAX(yl, 0), 0, 12)); gImmp1(pkt, G_RDPHALF_2, (_SHIFTL(((s) - MIN((xl * dsdx) >> 7, 0)), 16, 16) | _SHIFTL(((t) - MIN((yl * dtdy) >> 7, 0)), 0, 16))); gImmp1(pkt, G_RDPHALF_CONT, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); }
extern u16 panel_0[];
extern u16 panel_1[];
extern u16 panel_2[];

/* The scissored rectangle macro as this ROM's code expands it: no s16 casts, and the start coordinate is not put in parentheses. */
extern u16 panel_0[];
extern u16 panel_1[];
extern u16 panel_2[];

struct RaceRider {
    s32 lapCount;
    s32 racePosition;
    char pad8[0x2E4];
    s32 retired;
    char pad2F0[0x48];
    s32 championshipRank;
    char pad33C[0x3C];
};
extern struct RaceRider gRaceRiders[4];
extern s16 gGameSettingsRiders;

struct GameSettings {
    s32 mode;
    s16 players;
    s16 riders;
    s32 waveLevel;
    s32 missesAllowed;
    s32 laps;
    s32 handicap;
};
struct Craft {
    char pad0[0xB68];
    s32 riderId;
    s32 handling;
    s32 engine;
    s32 grip;
    char padB78[0xBA0];
};
extern struct Craft gCrafts[4];
struct RiderProfile {
    s8 name[11];
    s8 handling;
    s8 engine;
    s8 grip;
};
struct WatercraftSettings {
    s32 handling;
    s32 engine;
    s32 grip;
};
extern struct WatercraftSettings gDefaultCraftSettings[][4];
struct AnimalPair {
    s16 first;
    s16 second;
};
extern struct AnimalPair gCourseAnimals[];
extern s32 gRiders;
extern s32 gMaxMisses;
extern s32 gNoLapLimit;
extern s16 gHandicap;

/* .bss, 0x801CB280-0x801CE72F: the state shared by the whole game. A variable marked "not here" has no
   reference in this file. gGameSettingsPlayers and gGameSettingsRiders are gGameSettings.players and riders (undefined_syms.txt). */
s8 gSaveFlags;                                      /* UNLOCK_ and OPTION_ bits */
s32 gFurthestRound[4];                              /* rounds reached at each difficulty; [3] is reverse */
struct RiderProfile gRiderProfiles[8];              /* names and settings the players chose; four for each */
s32 gConditions[3][3];                              /* for each difficulty: waves, misses allowed, laps */
s32 gUseCustomWatercraft;                           /* the player chose their own settings */
s32 gRoundCourse;                                   /* not here */
s32 gRound;                                         /* round of the championship, from 0 */
s32 gDifficulty;                                    /* enum Difficulty */
s32 gTotalPoints[4];
s32 gRoundPoints[8][4];                             /* [round][rider] */
s32 gRoundTimes[8];                                 /* not here */
s32 gVersusWins[2];                                 /* not here */
s16 gRiderAdvances[4];                              /* has the points for the next round */
/* how far the stick must move to count as a direction button */
s8 gStickThresholdX;
s8 gStickThresholdY;
/* the Controller Pak, for the pak manager */
s32 gPakChannel;
s32 gPakFilesUsed;
s32 gPakMaxFiles;
s32 gPakFreePages;
OSPfsState gPakFileStates[16];
s32 gPakFileErrors[16];
OSPfs gPak;
s32 gPakBits;
struct MenuPool gMenuPools[2];                      /* one for each frame */
struct MenuPool *gMenuPool;
s32 D_801CE5FC;                                     /* counts frames up to 30000; nothing reads it */
s32 gRecordsDisabled;                               /* the waves are not the default, so no record counts */
struct GameSettings gGameSettings;                  /* what the menus chose */
s32 gGameMode;                                      /* enum GameMode, of the race that runs */
s16 gCurrentPauseMenuOption;                        /* -1 when the menu is closed */
s16 gPauseMenuLineCount;                            /* not here */
s16 gPauseResult;                                   /* enum PauseResult */
s16 gPauseAllowed;
s16 gPausePlayer;
s16 gReturnToTitle;
s32 gNextGameState;
s32 gPreviousGameState;
s32 gScreen;                                        /* enum Screen */
s32 gStateChanged;                                  /* the state is new in this frame */
s32 gStateStep;                                     /* step inside the state */
s32 gStateTimer;                                    /* frames in the state or the step */
s32 gRiderControl;                                  /* enum RiderControl */
s32 gSceneKind;                                     /* enum SceneKind */
s32 gStartPhase;                                    /* enum StartPhase */
struct InputRecord gInput[3];                       /* player 1, player 2, both together */
u32 gSegments[16];                                  /* the segments' physical addresses */
s16 gRaceLoser;
s16 gAlternateSuit[2];
s32 gChampionshipStarted;
s16 gRaceInfo;                                      /* the stunt race on Dolphin Park, which has a countdown */
s8 gLastInitials[4];                                /* not here */
s32 gPlaceNeeded;                                   /* not here */
s32 gPlacesNeeded[4];                               /* not here */
s32 gRoundRanking[4];                               /* the riders in the order of this round */
s32 gLapCount;
s16 gWaveCondition;                                 /* enum WaveCondition */
u16 gBuoyMissesOn;                                  /* always 1: buoys can be missed */
extern s32 gSkipCourseLists;
extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
struct Camera {
    s32 mode;
    char pad4[0x108];
};
extern struct Camera gCameras[2];
/* the turning model of a course in the menus; the records are in main/23F40, which describes the fields */
struct CourseModelView {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 fov;
    /* 0x08 */ f32 at[3];
    /* 0x14 */ f32 distance;
    /* 0x18 */ f32 yaw;
    /* 0x1C */ f32 yawSpeed;
    /* 0x20 */ f32 elevation;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ Lights1 lights;
};                                                  /* size = 0x40 */
extern struct CourseModelView gModelViewDolphinPark;
extern struct CourseModelView gModelViewSunnyBeach;
extern struct CourseModelView gModelViewSunsetBay;
extern struct CourseModelView gModelViewMarineFortress;
extern struct CourseModelView gModelViewDrakeLake;
extern struct CourseModelView gModelViewPortBlue;
extern struct CourseModelView gModelViewTwilightCity;
extern struct CourseModelView gModelViewSouthernIsland;
extern struct CourseModelView gModelViewGlacierCoast;
void Game_Init(void);
void Game_Update(void);
void Game_InitState(void);
void Input_Update(void);
Gfx *Game_Draw(Gfx *gfx);
s32 Game_CheckPakManager(void);
Gfx *Game_DrawScene(Gfx *gfx);
Gfx *Game_DrawView(Gfx *gfx);
void Game_StartRace(void);
Gfx *Gfx_ClearDepthBuffer(Gfx *gfx);
Gfx *Gfx_ClearFrameBuffers(Gfx *gfx);
Gfx *Gfx_FillFrameBuffers(Gfx *gfx, u8 r, u8 g, u8 b);
Gfx *Gfx_ClearDrawBuffer(Gfx *gfx);
u32 Segment_ToPointer(u32 segmented);
void Asset_RequestCourse(s32 course, s32 players);
s32 Game_StringLength(s8 *text);
Gfx *Gfx_DrawFiveDigits(Gfx *gfx, s32 font, s32 number, s32 x, s32 y);
Gfx *Gfx_DrawPanel(Gfx *gfx, s32 kind, s32 x, s32 y, s32 panelWidth, s32 panelHeight);
s32 Game_GetWaveLevel(s32 difficulty, s32 course);
Gfx *Gfx_FillCourseBackground(Gfx *gfx, s32 course);
Gfx *Gfx_DrawCourseBackground(Gfx *gfx, s32 course);
void Game_SkipTitle(void);
void Game_ScoreRound(void);
void Game_EnterBoot(void);

/* read-only tables, in ROM order */
const s16 gPlacePoints[6] = { 7, 4, 2, 1, 0, 0 };
/* total needed after each round, for each difficulty */
const s16 gPointsToAdvance[3][8] = {
    { 0, 1, 2, 4, 8, 12, 16, 0 },
    { 2, 4, 6, 10, 14, 21, 28, 0 },
    { 2, 4, 8, 12, 16, 23, 30, 37 },
};
/* height of the waves on each course, for one and for two players */
const s16 gDefaultWaveLevels1P[10] = { 20, 20, 20, 40, 10, 30, 20, 25, 25, 0 };
const s16 gDefaultWaveLevels2P[10] = { 15, 15, 15, 35, 5, 20, 15, 20, 20, 0 };
/* the courses of each round, for each difficulty */
const s16 gChampionshipCourses[3][8] = {
    { DOLPHIN_PARK, SUNNY_BEACH, SUNSET_BAY, DRAKE_LAKE, MARINE_FORTRESS, PORT_BLUE, SOUTHERN_ISLAND, -1 },
    { SUNNY_BEACH, SUNSET_BAY, DRAKE_LAKE, MARINE_FORTRESS, PORT_BLUE, TWILIGHT_CITY, SOUTHERN_ISLAND, -1 },
    { SUNNY_BEACH, SUNSET_BAY, DRAKE_LAKE, MARINE_FORTRESS, PORT_BLUE, TWILIGHT_CITY, GLACIER_COAST, SOUTHERN_ISLAND },
};
/* the riders of the four demo races */
const s16 gDemoRiders[4][4] = {
    { 0, 2, 1, 3 },
    { 2, 3, 0, 1 },
    { 1, 2, 3, 0 },
    { 3, 0, 2, 1 },
};

/* .data, 0x800DA920-0x800DAB8F */
s32 gKeyFrameOffsets[4] = { 0, 0x1F850, 0x345AC, 0x45DB8 }; /* the key frames of four long animations, from cartridge address 0x165C00 on */
s32 gKeyFrameCounts[4] = { 576, 406, 341, 54 };     /* number of frames of each */
s32 gDefaultFurthestRound[4] = { 1, 0, 0, 0 };      /* first values of gFurthestRound */
struct RiderProfile gDefaultRiderProfiles[4] = {    /* first values of gRiderProfiles */
    { { 'R', '.', 'H', 'A', 'Y', 'A', 'M', 'I', 0, 0, 0 }, 5, 5, 5 },
    { { 'D', '.', 'M', 'A', 'R', 'I', 'N', 'E', 'R', 0, 0 }, 5, 5, 5 },
    { { 'A', '.', 'S', 'T', 'E', 'W', 'A', 'R', 'T', 0, 0 }, 5, 5, 5 },
    { { 'M', '.', 'J', 'E', 'T', 'E', 'R', 0, 0, 0, 0 }, 5, 5, 5 },
};
s32 gDefaultConditions[3][3] = { { 0, 5, 3 }, { 0, 5, 3 }, { 0, 5, 3 } }; /* first values of gConditions */
s16 gResetMenuCursors = 1;
s32 gRacerRiders[4] = { 0, 1, 2, 3 };               /* rider of each player */
s32 gWatercraftCursors[2] = { 0, 3 };
s32 gWatercraftSetupChoice[2] = { 0, 0 };           /* 0 normal, 1 custom */
s32 gCourseCursor = 0;
s32 gCurrentOptionsMenuItem = 0;
s32 gModeMenuCursor = 0;
s32 gCircuitRanking[4] = { 3, 2, 1, 0 };
struct AudioSettings gAudioSettings = { 0, 1, 0 };  /* overlay 1CA480 steps through it as an array of three */
s32 gDemoNumber = 2;
s32 gDemoRiderSet = 3;                              /* row of gDemoRiders */
s16 gWarmUpCount = 0;                               /* rides on Dolphin Park before a championship */
s32 gHandicapCursor = 1;                            /* line of the handicap question: 0 yes, 1 no */
s32 gCeremonyShown = 0;                             /* the records come after it, and then the title */
s32 D_800DAA0C = 0;                                 /* no code reads it */
/* the names of the nine courses: number of the small and of the large text */
s32 gCourseNameSmallTexts[9] = { 8, 9, 10, 11, 12, 13, 14, 15, 16 };
s32 gCourseNameLargeTexts[9] = { 8, 9, 10, 11, 12, 13, 14, 15, 22 };
struct BackgroundColor gCourseBackgroundColors[9] = {
    { 0, 242, 228 },
    { 0, 242, 228 },
    { 227, 112, 129 },
    { 43, 135, 146 },
    { 137, 180, 189 },
    { 80, 117, 85 },
    { 12, 58, 117 },
    { 28, 90, 221 },
    { 137, 180, 189 },
};
/* four corners of the background of each course, segment addresses */
Vtx *gCourseBackgroundVertices[9] = {
    (Vtx *) 0x0106F930, (Vtx *) 0x0106F930, (Vtx *) 0x0106F970, (Vtx *) 0x0106F9B0, (Vtx *) 0x0106F9F0,
    (Vtx *) 0x0106FA30, (Vtx *) 0x0106FA70, (Vtx *) 0x0106FAB0, (Vtx *) 0x0106F9F0,
};
/* a record of 0x40 bytes for each course, read by overlays 1BC890 and 1BE0B0 */
struct CourseModelView *gCourseModelViews[9] = {
    &gModelViewDolphinPark, &gModelViewSunnyBeach, &gModelViewSunsetBay, &gModelViewMarineFortress, &gModelViewDrakeLake, &gModelViewPortBlue, &gModelViewTwilightCity, &gModelViewSouthernIsland, &gModelViewGlacierCoast,
};
/* the courses in menu order */
s32 gMenuCourseOrder[9] = { DOLPHIN_PARK, SUNNY_BEACH, SUNSET_BAY, DRAKE_LAKE, MARINE_FORTRESS,
                            PORT_BLUE, TWILIGHT_CITY, GLACIER_COAST, SOUTHERN_ISLAND };
char *D_800DAAFC[4] = { "R.H", "D.M", "A.S", "M.J" }; /* no code reads it */
s16 gSkipTitle = 0;                                 /* go straight to the mode menu */
struct PadState gEmptyPad = { 0, 0, 0, 0, 0, 0 };
s32 gFrameBufferMode = FRAMEBUFFER_NORMAL;                           /* enum FrameBufferMode */
s32 D_800DAB20 = 4;                                 /* no code reads it */
s32 gGameState = STATE_PAK_MANAGER;                 /* enum GameState; Game_Init sets another before it is used */
s32 gPlayers = 1;
s32 gViewIndex = 0;                                 /* the player whose view is drawn */
s32 D_800DAB30 = 1;                                 /* no code reads it */
s32 D_800DAB34 = 6;                                 /* no code reads it */
/* lists of pieces that Asset_RunRequests loads */
struct AssetRequest gAssetRequests[5] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
s16 gDolphinUnlocked = 0;                           /* all rings and stunts of Dolphin Park were done */
s16 gRideDolphin = 0;                               /* ride the dolphin in place of the watercraft */
s16 gReverseCourses = 0;
s16 gInitialsEmpty = 1;
s32 D_800DAB70 = 9;                                 /* no code reads it */
s16 gForcePauseRequest = 0;                         /* 1 pause, 2 go on; the pause menu stays away */
s16 gForcedPause = 0;
s32 D_800DAB7C[5] = { 0, 0, 0, 0, 0 };              /* no code reads it */

/* set everything that lasts from power on: segment addresses, first records and settings, sound output from the saved
   flags, empty pads; then enter the boot state */
void Game_Init(void) {
    s32 i;
    s32 j;
    s8 output;

    gSegments[0] = 0;
    gSegments[1] = gSegment1Phys;
    gSegments[2] = 0;
    gSegments[3] = 0;
    gSegments[4] = gFrameBuffersPhys;
    gSegments[5] = 0;
    gSegments[6] = 0;
    gSegments[7] = 0;
    gSegments[8] = osVirtualToPhysical((void *) gSegment8Addr);
    gSegments[9] = 0;
    gSegments[13] = osVirtualToPhysical((void *) gSegment13Addr);
    gSegments[14] = osVirtualToPhysical((void *) gSegment14Addr);
    gSegment8Bases[3] = (s32) osPhysicalToVirtual(gSegment1Phys) + ((segment1_rest - segment1_dl_0000 + 0xF) & ~0xF);
    gMenuPool = &gMenuPools[gFrameIndex];
    D_801CE5FC = 0;
    gCurrentPauseMenuOption = -1;
    gPauseResult = PAUSE_NONE;
    gPausePlayer = 0;
    gTitleMenuCursor = 0;
    gBuoyMissesOn = 1;
    gSaveFlags = 0;
    for (i = 0; i < 4; i++) {
        gFurthestRound[i] = gDefaultFurthestRound[i];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            gConditions[i][j] = gDefaultConditions[i][j];
        }
    }
    guOrtho(&gMenuPools[0].orthoMtx, 0.0f, 319.0f, 239.0f, 0.0f, 100.0f, -100.0f, 1.0f);
    guOrtho(&gMenuPools[1].orthoMtx, 0.0f, 319.0f, 239.0f, 0.0f, 100.0f, -100.0f, 1.0f);
    DotGrid_Init();
    func_80051530();
    func_80088EA0();
    Camera_InitAll();
    Game_EnterBoot();
    Save_EepromProbe();
    Save_LoadAll();
    output = gSaveFlags & (OPTION_MONO | OPTION_HEADPHONE);
    if (output & OPTION_MONO) {
        gAudioSettings.output = AUDIO_MONO;
        Audio_SetSoundMode(3);
    } else if (output & OPTION_HEADPHONE) {
        gAudioSettings.output = AUDIO_HEADPHONE;
        Audio_SetSoundMode(1);
    } else {
        gAudioSettings.output = AUDIO_STEREO;
        Audio_SetSoundMode(0);
    }
    if (gSaveFlags & OPTION_MUSIC_OFF) {
        gAudioSettings.musicOn = 0;
        Audio_DisableMusic();
    } else {
        gAudioSettings.musicOn = 1;
        Audio_EnableMusic();
    }
    for (i = 0; i < 3; i++) {
        gInput[i].now = gEmptyPad;
        gInput[i].yRepeat = 0;
        gInput[i].xRepeat = 0;
    }
}

/* One step of the game: read the pads, prepare a new state, and call the functions that move what the state shows
   (water, riders, animals, camera) and the update function of its overlay. */
void Game_Update(void) {
    Input_Read();
    Race_BeginFrame();
    gMenuPool = &gMenuPools[gFrameIndex];
    if (gStateChanged != 0) {
        gScreenCloudMode = 0;
        gStickThresholdX = 0x23;
        gStickThresholdY = 0x23;
        if (gGameState == STATE_INITIALS) {
            gStickThresholdX = 0x32;
        } else if (gGameState == STATE_WATERCRAFT_SELECT) {
            gStickThresholdX = 0x3C;
        }
        Game_InitState();
    }
    Input_Update();
    switch (gGameState) {
    case STATE_TITLE:
    case STATE_MODE_MENU:
    case STATE_TITLE_EXIT:
    case STATE_DEMO:
    case STATE_DEMO_EXIT:
    case STATE_ROUND_INTRO:
    case STATE_ROUND_INTRO_EXIT:
    case STATE_RACE:
    case STATE_RACE_LOST:
    case STATE_RACE_FINISHED:
    case STATE_RACE_QUIT:
    case STATE_RACE_DRAW:
    case STATE_CLASS_COMPLETED:
    case STATE_CEREMONY:
    case STATE_CEREMONY_EXIT:
        Ai_UpdateAllNextBuoys();
        Craft_UpdateAll();
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        if (gScreen != SCREEN_CEREMONY) {
            Course_Update();
        }
        Wake_Update();
        Animal_Update();
        if (gScreen == SCREEN_RACE) {
            if (gGameState == STATE_CLASS_COMPLETED) {
                func_802C7608();
            } else {
                func_802C5800();
            }
        } else if (gScreen == SCREEN_ROUND_INTRO) {
            func_802C5800();
        } else if (gScreen == SCREEN_CEREMONY) {
            func_802C5800();
        }
        break;
    case STATE_TIME_RECORDS:
    case STATE_TIME_RECORDS_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        func_802C5800();
        break;
    case STATE_RETRY_MENU:
    case STATE_RETRY_MENU_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        func_802C5800();
        break;
    case STATE_WATERCRAFT_SELECT:
    case STATE_WATERCRAFT_SELECT_EXIT:
        Ai_UpdateAllNextBuoys();
        Craft_UpdateAll();
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        Course_Update();
        Wake_Update();
        func_802C5800();
        break;
    case STATE_COURSE_SELECT:
    case STATE_COURSE_SELECT_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        func_802C5800();
        break;
    case STATE_ROUND_RESULTS:
    case STATE_ROUND_RESULTS_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        func_802C5800();
        break;
    case STATE_CHANGE_NAMES:
    case STATE_CHANGE_NAMES_EXIT:
        Ai_UpdateAllNextBuoys();
        Craft_UpdateAll();
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        Course_Update();
        Wake_Update();
        func_802C5800();
        break;
    case STATE_VIEW_RECORDS:
    case STATE_VIEW_RECORDS_EXIT:
        func_802C5800();
        break;
    case STATE_CHANGE_CONDITIONS:
    case STATE_CHANGE_CONDITIONS_EXIT:
        func_802C5800();
        break;
    case STATE_SAVE_LOAD:
    case STATE_SAVE_LOAD_EXIT:
        func_802C5800();
        break;
    case STATE_NOT_ADVANCED:
    case STATE_NOT_ADVANCED_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        func_802C7090();
        break;
    case STATE_INITIALS:
    case STATE_INITIALS_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        Menu_UpdateNameEntry();
        break;
    case STATE_PAK_MANAGER:
    case STATE_PAK_MANAGER_EXIT:
        func_802C5800();
        break;
    case STATE_VERSUS_RESULTS:
    case STATE_VERSUS_RESULTS_EXIT:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        break;
    case STATE_STUNT_RESULTS:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        func_802C5800();
        break;
    case STATE_STUNT_RECORDS:
        Camera_UpdateAll();
        Water_Update();
        Env_Update();
        Menu_UpdateStuntRecords();
        break;
    }
    Menu_UpdateBanners();
    Font_StepPulse();
    FadeTransition_Update();
}

/* prepare the water, the riders and the camera for a new state; states that keep the picture of the last one are left alone */
void Game_InitState(void) {
    s32 newScene;

    switch (gGameState) {
    case STATE_TITLE:
    case STATE_DEMO:
    case STATE_WATERCRAFT_SELECT:
    case STATE_ROUND_INTRO:
    case STATE_RACE:
    case STATE_CHANGE_NAMES:
    case STATE_CEREMONY:
        Course_Init(gCourseID);
        Craft_InitAll();
        if (gGameState == STATE_CEREMONY) {
            Water_Init(-0x96, gSwellHeight);
        } else {
            Water_Init(0, gSwellHeight);
        }
        Env_LoadCourse();
        Camera_StartAll();
        Animal_InitCourse();
        Wake_Init();
        Env_InitRace();
        Cutscene_Init();
        if (gPlayers == 1) {
            Gfx_InitFloatingPatches();
        }
        if (gGameState == STATE_RACE) {
            gChampionshipStarted = 0;
        }
        break;
    case STATE_COURSE_SELECT:
    case STATE_ROUND_RESULTS:
    case STATE_VERSUS_RESULTS:
    case STATE_STUNT_RESULTS:
        Water_Init(0, gSwellHeight);
        Env_LoadCourse();
        Camera_StartAll();
        break;
    case STATE_TIME_RECORDS:
        if (gPreviousGameState != STATE_INITIALS) {
            Water_Init(0, gSwellHeight);
            Env_LoadCourse();
            Camera_StartAll();
        }
        break;
    case STATE_INITIALS:
        if (gPreviousGameState == STATE_CEREMONY_EXIT) {
            Water_Init(0, gSwellHeight);
            Env_LoadCourse();
            Camera_StartAll();
        } else if (gGameSettings.mode == MODE_TIME_TRIALS) {
            Water_Init(0, gSwellHeight);
            Env_LoadCourse();
            Camera_StartAll();
        }
        break;
    case STATE_RETRY_MENU:
        newScene = 1;
        if (gGameSettings.mode == MODE_CHAMPIONSHIP) {
            if (gPreviousGameState != STATE_VIEW_RECORDS_EXIT) {
                newScene = 0;
            }
        } else if ((gPreviousGameState == STATE_INITIALS) || (gPreviousGameState == STATE_TIME_RECORDS) || (gPreviousGameState == STATE_STUNT_RECORDS)) {
            newScene = 0;
        }
        if (newScene != 0) {
            Water_Init(0, gSwellHeight);
            Env_LoadCourse();
            Camera_StartAll();
        }
        break;
    }
}

/* Fill the three input records from the pads: player 1, player 2, and both together. A stick pushed past its
   threshold counts as a direction button; xRepeat and yRepeat count the frames it stays there. */
void Input_Update(void) {
    s32 i;
    struct InputRecord *input;

    for (i = 0, input = gInput; i < 3; i++, input++) {
        input->last = input->now;
        switch (i) {
        case 0:
            if (gPadCount <= 0) {
                input->now = gEmptyPad;
            } else {
                input->now = gPads[gPadPorts[0]];
            }
            break;
        case 1:
            if (gPadCount == 0) {
                input->now = gEmptyPad;
            } else if (gPadCount == 1) {
                input->now = gPads[gPadPorts[0]];
            } else {
                input->now = gPads[gPadPorts[1]];
            }
            break;
        case 2:
            if (gPadCount <= 0) {
                input->now = gEmptyPad;
            } else {
                input->now = gPads[gPadPorts[0]];
            }
            if (gPadCount >= 2) {
                input->now.held |= gInput[1].now.held;
                input->now.pressed |= gInput[1].now.pressed;
            }
            break;
        }
        if (input->now.stickX >= gStickThresholdX) {
            if (input->last.stickX < gStickThresholdX) {
                input->now.pressed |= R_JPAD;
                input->xRepeat = 0;
            } else {
                input->now.held |= R_JPAD;
                input->xRepeat++;
            }
        } else if (input->now.stickX <= -gStickThresholdX) {
            if (input->last.stickX > -gStickThresholdX) {
                input->now.pressed |= L_JPAD;
                input->xRepeat = 0;
            } else {
                input->now.held |= L_JPAD;
                input->xRepeat++;
            }
        }
        if (input->now.stickY >= gStickThresholdY) {
            if (input->last.stickY < gStickThresholdY) {
                input->now.pressed |= U_JPAD;
                input->yRepeat = 0;
            } else {
                input->now.held |= U_JPAD;
                input->yRepeat++;
            }
        } else if (input->now.stickY <= -gStickThresholdY) {
            if (input->last.stickY > -gStickThresholdY) {
                input->now.pressed |= D_JPAD;
                input->yRepeat = 0;
            } else {
                input->now.held |= D_JPAD;
                input->yRepeat++;
            }
        }
    }
}

/* call the draw function of the state, then the pause menu and what lies over every picture */
Gfx *Game_Draw(Gfx *gfx) {
    s32 zero = 0;

    gReturnToTitle = 0;
    gPauseAllowed = 1;
    gFadeDrawPass = 0;
    gFontNextVertex = 0;
    if (gGameState == STATE_1) {
    }
    gSPSegment(gfx++, 5, osVirtualToPhysical((void *) gScratchPool));
    switch (gGameState) {
    case STATE_BOOT:
        gPauseAllowed = 0;
        gfx = Gfx_ClearDrawBuffer(gfx);
        if (Game_CheckPakManager() != 0) {
            Mode_StartPakManager();
        } else {
            Mode_StartTitle();
        }
        break;
    case STATE_PAK_MANAGER:
    case STATE_PAK_MANAGER_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5BA4(gfx);
        break;
    case STATE_TITLE:
        gPauseAllowed = 0;
        gfx = func_802C5800(gfx);
        break;
    case STATE_MODE_MENU:
        gPauseAllowed = 0;
        gfx = func_802C5A7C(gfx);
        break;
    case STATE_DEMO:
    case STATE_DEMO_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C913C(gfx);
        break;
    case STATE_TITLE_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C6944(gfx);
        break;
    case STATE_RACE:
        if (((gGameSettings.mode == MODE_CHAMPIONSHIP) || (gGameSettings.mode == MODE_VERSUS)) && (gStartPhase != START_DONE)) {
            gPauseAllowed = 0;
        }
        gfx = func_802C5AE4(gfx);
        break;
    case STATE_RACE_LOST:
    case STATE_RACE_FINISHED:
    case STATE_RACE_QUIT:
    case STATE_RACE_DRAW:
        gPauseAllowed = 0;
        gfx = func_802C5AE4(gfx);
        break;
    case STATE_CLASS_COMPLETED:
        gPauseAllowed = 0;
        gfx = func_802C7D00(gfx);
        break;
    case STATE_VERSUS_RESULTS:
    case STATE_VERSUS_RESULTS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5800(gfx);
        break;
    case STATE_TIME_RECORDS:
    case STATE_TIME_RECORDS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5B74(gfx);
        break;
    case STATE_RETRY_MENU:
    case STATE_RETRY_MENU_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5924(gfx);
        break;
    case STATE_WATERCRAFT_SELECT:
    case STATE_WATERCRAFT_SELECT_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5B4C(gfx);
        break;
    case STATE_COURSE_SELECT:
    case STATE_COURSE_SELECT_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5B78(gfx);
        break;
    case STATE_ROUND_INTRO:
    case STATE_ROUND_INTRO_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5B40(gfx);
        break;
    case STATE_ROUND_RESULTS:
    case STATE_ROUND_RESULTS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5C1C(gfx);
        break;
    case STATE_OPTIONS:
    case STATE_OPTIONS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5800(gfx);
        break;
    case STATE_CHANGE_NAMES:
    case STATE_CHANGE_NAMES_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5D3C(gfx);
        break;
    case STATE_VIEW_RECORDS:
    case STATE_VIEW_RECORDS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5D24(gfx);
        break;
    case STATE_CHANGE_CONDITIONS:
    case STATE_CHANGE_CONDITIONS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5968(gfx);
        break;
    case STATE_AUDIO:
    case STATE_AUDIO_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5800(gfx);
        break;
    case STATE_ERASE_RECORDS:
    case STATE_ERASE_RECORDS_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5800(gfx);
        break;
    case STATE_SAVE_LOAD:
    case STATE_SAVE_LOAD_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5F6C(gfx);
        break;
    case STATE_NOT_ADVANCED:
    case STATE_NOT_ADVANCED_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C7484(gfx);
        break;
    case STATE_INITIALS:
    case STATE_INITIALS_EXIT:
        gPauseAllowed = 0;
        gfx = Menu_DrawNameEntry(gfx);
        break;
    case STATE_CEREMONY:
    case STATE_CEREMONY_EXIT:
        gPauseAllowed = 0;
        gfx = func_802C5F50(gfx);
        break;
    case STATE_STUNT_RESULTS:
        gPauseAllowed = 0;
        gfx = func_802C583C(gfx);
        break;
    case STATE_STUNT_RECORDS:
        gPauseAllowed = 0;
        gfx = Menu_DrawStuntRecords(gfx);
        break;
    }
    if ((((gInput[2].now.held & (A_BUTTON | B_BUTTON | Z_TRIG | START_BUTTON)) != (A_BUTTON | B_BUTTON | Z_TRIG | START_BUTTON)) || (gCurrentPauseMenuOption != -1)) && (gForcedPause == 0)) {
        gfx = PauseMenu_Update(gfx);
    }
    switch (gForcePauseRequest) {
    case 1:
        gForcePauseRequest = 0;
        gForcedPause = 1;
        PauseMenu_Open();
        break;
    case 2:
        gForcePauseRequest = 0;
        gForcedPause = zero;
        PauseMenu_Close();
        break;
    }
    gFadeDrawPass = 1;
    gfx = FadeTransition_Draw(gfx);
    if (gReturnToTitle != 0) {
        gReturnToTitle = 0;
        Mode_StartTitle();
    }
    if (++D_801CE5FC >= 30000) {
        D_801CE5FC = 0;
    }
    return gfx;
}

/* Whether the Controller Pak manager shall start: Start is held on the first pad, and its pak can be read. Also reads the
   list of files. */
s32 Game_CheckPakManager(void) {
    s32 i;

    if (gPadBits == 0) {
        return 0;
    }
    gPakChannel = gPadPorts[0];
    if (!(gControllerStatus[gPakChannel].status & CONT_CARD_ON)) {
        return 0;
    }
    if (!(gPads[gPakChannel].held & START_BUTTON)) {
        return 0;
    }
    if (osPfsIsPlug(&gControllerQueue, &gPakBits) != 0) {
        return 0;
    }
    if (osPfsInit(&gControllerQueue, &gPak, gPakChannel) != 0) {
        return 0;
    }
    if (osPfsNumFiles(&gPak, &gPakMaxFiles, &gPakFilesUsed) != 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        gPakFileErrors[i] = osPfsFileState(&gPak, i, gPakFileStates + i);
    }
    if (osPfsFreeBlocks(&gPak, &gPakFreePages) != 0) {
        return 0;
    }
    gPakFreePages >>= 8;
    return 1;
}

/* draw the world: once for one player, once for each half of the picture for two */
Gfx *Game_DrawScene(Gfx *gfx) {
    if (gPlayers == 1) {
        gViewIndex = 0;
        gfx = Env_DrawBackground(gfx);
        Course_Draw(&gfx);
        gfx = Craft_DrawAll(gfx);
        gfx = Gfx_DrawFloatingPatches(gfx);
        if ((gScreen != SCREEN_WATERCRAFT_SELECT) && (gScreen != SCREEN_CHANGE_NAMES)) {
            gfx = Animal_Draw(gfx);
        }
        gfx = Env_DrawWater(gfx);
        gfx = Craft_DrawShadows(gfx);
        gfx = Rider_DrawPonytails(gfx);
        Course_DrawMarkers(&gfx);
        Wake_Draw(&gfx);
        gfx = Env_DrawFlare(gfx);
    } else {
        gViewIndex = 0;
        gfx = Game_DrawView(gfx);
        gViewIndex = 1;
        gfx = Game_DrawView(gfx);
        gViewIndex = 0;
    }
    gfx = Gfx_DrawScreenClouds(gfx);
    if ((gGameState != STATE_CLASS_COMPLETED) || (gHudSlideOut != 2)) {
        Hud_Draw(&gfx);
    }
    return gfx;
}

/* draw the world for the player gViewIndex when two play */
Gfx *Game_DrawView(Gfx *gfx) {
    gfx = Env_DrawBackground(gfx);
    Course_Draw(&gfx);
    gfx = Craft_DrawAll(gfx);
    if ((gScreen != SCREEN_WATERCRAFT_SELECT) && (gScreen != SCREEN_CHANGE_NAMES)) {
        gfx = Animal_Draw(gfx);
    }
    gfx = Env_DrawWater(gfx);
    gfx = Craft_DrawShadows(gfx);
    gfx = Rider_DrawPonytails(gfx);
    Course_DrawMarkers(&gfx);
    Wake_Draw(&gfx);
    return gfx;
}

/* Enter the race state with the settings of the menus: waves, misses and laps of the difficulty, watercraft settings of the
   riders, and the models to load. */
void Game_StartRace(void) {
    s32 i;
    s32 rider1;
    s32 rider2;
    s32 course;
    struct RiderProfile *profile;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = STATE_RACE;
    gScreen = SCREEN_RACE;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = FRAMEBUFFER_NORMAL;
    gNextFrameRetraces = 3;
    gRecordsDisabled = 0;
    if (gDifficulty == DIFFICULTY_NORMAL) {
        gGameSettings.waveLevel = Game_GetWaveLevel(DIFFICULTY_NORMAL, gCourseID);
        gGameSettings.missesAllowed = gConditions[DIFFICULTY_NORMAL][1];
        gGameSettings.laps = gConditions[DIFFICULTY_NORMAL][2];
        gWaveCondition = gConditions[DIFFICULTY_NORMAL][0];
    } else if (gDifficulty == DIFFICULTY_HARD) {
        gGameSettings.waveLevel = Game_GetWaveLevel(DIFFICULTY_HARD, gCourseID);
        gGameSettings.missesAllowed = gConditions[DIFFICULTY_HARD][1];
        gGameSettings.laps = gConditions[DIFFICULTY_HARD][2];
        gWaveCondition = gConditions[DIFFICULTY_HARD][0];
    } else if (gReverseCourses != 0) {
        gGameSettings.waveLevel = gDefaultWaveLevels1P[gCourseID];
        gGameSettings.missesAllowed = 5;
        gGameSettings.laps = 3;
        gWaveCondition = WAVES_DEFAULT;
    } else {
        gGameSettings.waveLevel = Game_GetWaveLevel(DIFFICULTY_EXPERT, gCourseID);
        gGameSettings.missesAllowed = gConditions[DIFFICULTY_EXPERT][1];
        gGameSettings.laps = gConditions[DIFFICULTY_EXPERT][2];
        gWaveCondition = gConditions[DIFFICULTY_EXPERT][0];
    }
    gGameMode = gGameSettings.mode;
    gPlayers = gGameSettings.players;
    gRiders = gGameSettings.riders;
    gMaxMisses = gGameSettings.missesAllowed;
    gHandicap = gGameSettings.handicap;
    gSwellHeight = gGameSettings.waveLevel;
    if (gGameSettings.mode == MODE_CHAMPIONSHIP) {
        if (gChampionshipStarted != 0) {
            gLapCount = gGameSettings.laps;
        }
    } else if (gGameSettings.mode == MODE_STUNT) {
        gRecordsDisabled = 0;
        gGameSettings.waveLevel = gSwellHeight = gDefaultWaveLevels1P[gCourseID];
        gGameSettings.laps = gLapCount = 1;
        gWaveCondition = WAVES_DEFAULT;
    } else {
        gLapCount = gGameSettings.laps;
    }
    gNoLapLimit = 0;
    gSceneKind = SCENE_COURSE;
    gRaceInfo = 0;
    if ((gCourseID == DOLPHIN_PARK) && (gGameMode == MODE_STUNT)) {
        gRaceInfo = 1;
    }
    if ((gCourseID == DOLPHIN_PARK) && (gRaceInfo == 0)) {
        gStartPhase = START_DONE;
        gRiderControl = CONTROL_RACE;
    } else {
        gStartPhase = START_PENDING;
        gRiderControl = CONTROL_WAIT;
    }
    gRaceLoser = 0;
    switch (gGameSettings.mode) {
    case MODE_CHAMPIONSHIP:
        if (gReverseCourses != 0) {
            gDifficulty = DIFFICULTY_EXPERT;
        }
        gSkipCourseLists = 0;
        for (i = 0; i < 4; i++) {
            gRiderAdvances[i] = 0;
            gCrafts[i].riderId = gRacerRiders[i];
            if (i == gPlayer1Craft) {
                if (gUseCustomWatercraft == 0) {
                    profile = &gDefaultRiderProfiles[gCrafts[i].riderId];
                } else {
                    profile = &gRiderProfiles[gCrafts[i].riderId];
                }
                gCrafts[i].handling = profile->handling;
                gCrafts[i].engine = profile->engine;
                gCrafts[i].grip = profile->grip;
            } else {
                gCrafts[i].handling = gDefaultCraftSettings[gCourseID][gCrafts[i].riderId].handling;
                gCrafts[i].engine = gDefaultCraftSettings[gCourseID][gCrafts[i].riderId].engine;
                gCrafts[i].grip = gDefaultCraftSettings[gCourseID][gCrafts[i].riderId].grip;
            }
        }
        rider1 = gRacerRiders[gPlayer1Craft];
        if (gAlternateSuit[0] != 0) {
            rider1 += 4;
        }
        Asset_ChooseRiders(RIDERS_ONE_PLAYER, rider1, gRacerRiders[1], gRacerRiders[2], gRacerRiders[3]);
        break;
    case MODE_TIME_TRIALS:
        if (gReverseCourses != 0) {
            gDifficulty = DIFFICULTY_EXPERT;
        }
        rider1 = gRacerRiders[gPlayer1Craft];
        if (gAlternateSuit[0] != 0) {
            rider1 += 4;
        }
        Asset_ChooseRiders(RIDERS_ONE_PLAYER, rider1, gRacerRiders[1], gRacerRiders[2], gRacerRiders[3]);
        break;
    case MODE_STUNT:
        if (gCourseID == PORT_BLUE) {
            gDifficulty = DIFFICULTY_NORMAL;
        } else {
            gDifficulty = DIFFICULTY_EXPERT;
        }
        rider1 = gRacerRiders[gPlayer1Craft];
        if (gAlternateSuit[0] != 0) {
            rider1 += 4;
        }
        Asset_ChooseRiders(RIDERS_ONE_PLAYER, rider1, gRacerRiders[1], gRacerRiders[2], gRacerRiders[3]);
        break;
    case MODE_VERSUS:
        rider1 = gRacerRiders[gPlayer1Craft];
        if (gAlternateSuit[0] != 0) {
            rider1 += 4;
        }
        rider2 = gRacerRiders[gPlayer2Craft];
        if (gAlternateSuit[1] != 0) {
            rider2 += 4;
        }
        Asset_ChooseRiders(RIDERS_TWO_PLAYERS, rider1, rider2, rider1, rider2);
        break;
    default:
        Asset_ChooseRiders(RIDERS_ONE_PLAYER, 0, 1, 1, 1);
        break;
    }
    course = gCourseID;
    if (course < 0) {
        course = 0;
    }
    if (course >= 9) {
        course = 8;
    }
    Asset_ChooseAnimals(0x8060000, gCourseAnimals[course].first, gCourseAnimals[course].second);
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
    gCameras[0].mode = 3;
    if (gPlayers == 2) {
        gCameras[1].mode = gCameras[0].mode;
    }
    gResetMenuCursors = 0;
    Audio_SetScene(7, gCourseID);
}

/* fill the depth buffer with the greatest depth */
Gfx *Gfx_ClearDepthBuffer(Gfx *gfx) {
    gSPClearGeometryMode(gfx++, -1);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE);
    gSPTexture(gfx++, 0, 0, 0, 0, G_OFF);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetDepthImage(gfx++, osVirtualToPhysical((void *) 0x802A0000));
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, osVirtualToPhysical((void *) 0x802A0000));
    gDPSetFillColor(gfx++, GPACK_ZDZ(G_MAXFBZ, 0) << 16 | GPACK_ZDZ(G_MAXFBZ, 0));
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    gDPFillRectangle(gfx++, 0, 0, 319, 239);
    return gfx;
}

/* fill all three frame buffers with black */
Gfx *Gfx_ClearFrameBuffers(Gfx *gfx) {
    s32 i;

    gSPClearGeometryMode(gfx++, -1);
    gSPSetGeometryMode(gfx++, G_SHADE);
    gSPTexture(gfx++, 0, 0, 0, 0, G_OFF);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    for (i = 0; i < 3; i++) {
        gDPPipeSync(gfx++);
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, (u32) gFrameBuffers[i] + 0x80000000);
        gDPSetFillColor(gfx++, GPACK_RGBA5551(0, 0, 0, 1) << 16 | GPACK_RGBA5551(0, 0, 0, 1));
        gDPFillRectangle(gfx++, 0, 0, 319, 239);
    }
    return gfx;
}

/* fill the visible part of all three frame buffers with a colour, 0 to 255 */
Gfx *Gfx_FillFrameBuffers(Gfx *gfx, u8 r, u8 g, u8 b) {
    s32 i;

    gSPClearGeometryMode(gfx++, -1);
    gSPTexture(gfx++, 0, 0, 0, 0, G_OFF);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 310, 218);
    for (i = 0; i < 3; i++) {
        gDPPipeSync(gfx++);
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, (u32) gFrameBuffers[i] + 0x80000000);
        gDPSetFillColor(gfx++, GPACK_RGBA5551(r, g, b, 1) << 16 | GPACK_RGBA5551(r, g, b, 1));
        gDPFillRectangle(gfx++, 8, 20, 310, 219);
    }
    return gfx;
}

/* fill the frame buffer of this frame with black */
Gfx *Gfx_ClearDrawBuffer(Gfx *gfx) {
    gSPClearGeometryMode(gfx++, -1);
    gSPTexture(gfx++, 0, 0, 0, 0, G_OFF);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, (u32) gFrameBuffers[gDrawBufferIndex] + 0x80000000);
    gDPSetFillColor(gfx++, GPACK_RGBA5551(0, 0, 0, 1) << 16 | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(gfx++, 0, 0, 319, 239);
    return gfx;
}

/* the address in memory of a segment address */
u32 Segment_ToPointer(u32 segmented) {
    s32 segment = segmented >> 24;
    u32 physical;

    if (segment >= 0x10) {
        segment = 0;
    }
    physical = gSegments[segment] + (segmented & 0xFFFFFF);
    return physical + 0x80000000;
}

/* load the data and then the model of a course at once; no code calls it */
void Asset_RequestCourse(s32 course, s32 players) {
    s32 i;
    s32 unused;

    for (i = 0; i < 5; i++) {
        if (gAssetRequests[i].pending == 0) {
            break;
        }
    }
    if (i == 5) {
        return;
    }
    gAssetRequests[i].pending = 1;
    if (players == 1) {
        gAssetRequests[i].pieces = gCourseData[course];
    } else {
        gAssetRequests[i].pieces = gCourseData2P[course];
    }
    Asset_RunRequests();
    for (i = 0; i < 5; i++) {
        if (gAssetRequests[i].pending == 0) {
            break;
        }
    }
    if (i == 5) {
        return;
    }
    gAssetRequests[i].pending = 1;
    if (players == 1) {
        gAssetRequests[i].pieces = gCourseModels[course];
    } else {
        gAssetRequests[i].pieces = gCourseModels2P[course];
    }
    Asset_RunRequests();
}

/* the number of letters of a text */
s32 Game_StringLength(s8 *text) {
    s32 length;

    for (length = 0; *text++; length++) {
    }
    return length;
}

/* draw a number with five digits, with zeros in front; the digits of font 0 are wider */
Gfx *Gfx_DrawFiveDigits(Gfx *gfx, s32 font, s32 number, s32 x, s32 y) {
    s32 step;
    s32 rest;
    s32 i;
    char digit[2];

    step = 0xC;
    if (font == 0) {
        step = 0x12;
    }
    rest = number;
    for (i = 0; i != 5; i++) {
        sprintf(digit, "%d", rest % 10);
        gfx = Font_DrawString(gfx, font, digit, x + (4 - i) * step, y);
        rest /= 10;
    }
    return gfx;
}

/* draw one of three background pictures for menus, stretched to a rectangle; it is made of one or four textures */
Gfx *Gfx_DrawPanel(Gfx *gfx, s32 kind, s32 x, s32 y, s32 panelWidth, s32 panelHeight) {
    s32 i;
    s32 count;
    s32 visible;
    s32 width;
    s32 height;
    s32 dsdx;
    s32 dtdy;
    f32 top;
    f32 bottom;
    u16 *texture;

    switch (kind) {
    case 0:
        count = 4;
        texture = panel_0;
        width = 256;
        height = 8;
        dsdx = (256 << 10) / panelWidth;
        dtdy = (32 << 10) / panelHeight;
        break;
    case 2:
        count = 4;
        texture = panel_2;
        width = 256;
        height = 8;
        dsdx = (256 << 10) / panelWidth;
        dtdy = (32 << 10) / panelHeight;
        break;
    case 1:
        count = 1;
        texture = panel_1;
        width = 64;
        height = 32;
        dsdx = (64 << 10) / panelWidth;
        dtdy = (32 << 10) / panelHeight;
        break;
    }
    visible = 1;
    if (x >= 320) {
        visible = 0;
    } else if (x + panelWidth < 0) {
        visible = 0;
    } else if (y >= 240) {
        visible = 0;
    } else if (y + panelHeight < 0) {
        visible = 0;
    }
    if (visible == 0) {
        return gfx;
    }
    for (i = 0; i < count; i++) {
        top = y + ((f32) panelHeight / (f32) count) * i;
        bottom = y + ((f32) panelHeight / (f32) count) * i + (f32) panelHeight / (f32) count;
        gDPLoadTextureBlock(gfx++, texture + width * height * i, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
        gSPScisTextureRectangleW(gfx++, x << 2, (s32) (top * 4.0f), (x + panelWidth) << 2, (s32) (bottom * 4.0f), G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
    }
    return gfx;
}

/* The height of the waves on a course, from the conditions of a difficulty. Records count only with the default waves. */
s32 Game_GetWaveLevel(s32 difficulty, s32 course) {
    s32 level;

    switch (gConditions[difficulty][0]) {
    case WAVES_DEFAULT:
        gRecordsDisabled = 0;
        if (gGameSettingsPlayers == 1) {
            level = gDefaultWaveLevels1P[course];
        } else {
            level = gDefaultWaveLevels2P[course];
        }
        break;
    case WAVES_CALM:
        gRecordsDisabled = 1;
        level = 10;
        break;
    case WAVES_WILD:
        gRecordsDisabled = 1;
        level = 40;
        break;
    case WAVES_RANDOM:
        gRecordsDisabled = 1;
        level = Math_Rand() % 31 + 10;
        break;
    }
    return level;
}

/* fill the visible picture with the background colour of a course */
Gfx *Gfx_FillCourseBackground(Gfx *gfx, s32 course) {
    struct BackgroundColor *color = &gCourseBackgroundColors[course];

    gSPDisplayList(gfx++, segment1_dl_6F8A0);
    gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, 255);
    gDPFillRectangle(gfx++, 8, 20, 311, 219);
    return gfx;
}

/* draw the background of a course as a rectangle with a colour at each corner */
Gfx *Gfx_DrawCourseBackground(Gfx *gfx, s32 course) {
    if ((course < 0) || (course >= 9)) {
        course = 0;
    }
    gSPDisplayList(gfx++, segment1_dl_6F8E8);
    gSPVertexW(gfx++, gCourseBackgroundVertices[course], 4, 0);
    gSP1TriangleW(gfx++, 0, 3, 1);
    gSP1TriangleW(gfx++, 0, 2, 3);
    return gfx;
}


/* ask the title to go straight to the mode menu */
void Game_SkipTitle(void) {
    gSkipTitle = 1;
}

/* After a championship race: give the points for the places (none for a rider who retired), order the riders by the points of
   this round and by all points, and store each rider's rank. Equal totals go by the place in this race. */
void Game_ScoreRound(void) {
    s32 i;
    s32 j;
    s32 swap;
    s32 temp;
    s32 first;
    s32 second;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < gGameSettingsRiders; j++) {
            if (gRaceRiders[j].racePosition == i) {
                if (gRaceRiders[j].retired != 0) {
                    gRoundPoints[gRound][j] = 0;
                } else {
                    gRoundPoints[gRound][j] = gPlacePoints[i];
                }
                gTotalPoints[j] += gRoundPoints[gRound][j];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        gRoundRanking[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            swap = 0;
            first = gRoundRanking[i];
            second = gRoundRanking[j];
            if (gRoundPoints[gRound][first] < gRoundPoints[gRound][second]) {
                swap = 1;
            }
            if (swap) {
                temp = gRoundRanking[i];
                gRoundRanking[i] = gRoundRanking[j];
                gRoundRanking[j] = temp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        gCircuitRanking[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            swap = 0;
            first = gCircuitRanking[i];
            second = gCircuitRanking[j];
            if (gTotalPoints[first] == gTotalPoints[second]) {
                if (gRaceRiders[second].racePosition < gRaceRiders[first].racePosition) {
                    swap = 1;
                }
            } else if (gTotalPoints[first] < gTotalPoints[second]) {
                swap = 1;
            }
            if (swap) {
                temp = gCircuitRanking[i];
                gCircuitRanking[i] = gCircuitRanking[j];
                gCircuitRanking[j] = temp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (gCircuitRanking[j] == i) {
                break;
            }
        }
        gRaceRiders[i].championshipRank = j;
    }
}


/* enter the state after power on */
void Game_EnterBoot(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = STATE_BOOT;
    gScreen = SCREEN_BOOT;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = FRAMEBUFFER_NORMAL;
    gNextFrameRetraces = 1;
}
