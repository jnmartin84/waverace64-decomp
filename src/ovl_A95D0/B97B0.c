#include "common.h"
#include "course.h"

/* One function for each screen of the game, which sets the state and the mode and loads what the screen needs;
   then the maths library: angles, random numbers, vectors and matrices. */

/* a float matrix by its elements; the row vector stands on the left, so m30 to m32 are the translation */
struct S_B66E0_0 {
    /* 0x000 */ f32 m00;
    /* 0x004 */ f32 m01;
    /* 0x008 */ f32 m02;
    /* 0x00C */ f32 m03;
    /* 0x010 */ f32 m10;
    /* 0x014 */ f32 m11;
    /* 0x018 */ f32 m12;
    /* 0x01C */ f32 m13;
    /* 0x020 */ f32 m20;
    /* 0x024 */ f32 m21;
    /* 0x028 */ f32 m22;
    /* 0x02C */ f32 m23;
    /* 0x030 */ f32 m30;
    /* 0x034 */ f32 m31;
    /* 0x038 */ f32 m32;
    /* 0x03C */ f32 m33;
    /* 0x040 */ char pad40[0x7C0];
};
extern s32 gNextFrameRetraces;
extern s32 gCourseID;
extern s16 gResetMenuCursors;
extern s32 gCourseCursor;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gPlayers;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
extern s32 gRiderControl;
extern s32 gSceneKind;
extern s32 gStartPhase;
extern s32 gCameras;
extern s8 gTitleCutsceneToggle;
void Mode_StartCourseSelect(void);
void Mode_StartOptions(void);
void Mode_StartViewRecords(void);
void Mode_StartChangeConditions(void);
void Mode_StartAudioOptions(void);
void Mode_StartEraseRecords(void);
void Mode_StartSaveAndLoad(void);
void Mode_StartGameOver(void);
void Mode_StartPakManager(void);
void Mode_StartStuntResult(void);
void Mode_StartStuntRecords(void);
void Math_SeedRandomFromTime(void);
void Vec_Cross(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 *outX, f32 *outY, f32 *outZ);
void Vec_Normalize(f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);
void Math_MtxFMulPoint(struct S_B66E0_0 *mf, f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);
void Math_MtxFMulDirection(struct S_B66E0_0 *mf, f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);
void Math_MtxFScale(struct S_B66E0_0 *mf, f32 scaleX, f32 scaleY, f32 scaleZ);
struct Craft {
    /* 0x0000 */ char pad0[0x44];
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ char pad50[0xB08];
    /* 0x0B58 */ u16 padPressed;
    /* 0x0B5A */ char padB5A[0xE];
    /* 0x0B68 */ s32 riderId;
    /* 0x0B6C */ s32 handling;
    /* 0x0B70 */ s32 engine;
    /* 0x0B74 */ s32 grip;
    /* 0x0B78 */ char padB78[0x20];
    /* 0x0B98 */ f32 thrust;
    /* 0x0B9C */ char padB9C[0x20];
    /* 0x0BBC */ f32 maxThrust;
    /* 0x0BC0 */ f32 standstillThrust;
    /* 0x0BC4 */ char padBC4[0x90];
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ char padC58[0xA78];
    /* 0x16D0 */ s32 agroundFrames;
    /* 0x16D4 */ char pad16D4[0x44];
}; /* size = 0x1718 */
struct RiderProfile {
    /* 0x00 */ char pad0[0xB];
    /* 0x0B */ s8 handling;
    /* 0x0C */ s8 engine;
    /* 0x0D */ s8 grip;
};
struct S_D_800D96A4 {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
};
extern struct Craft gCrafts[];
extern struct RiderProfile gDefaultRiderProfiles[];
extern struct S_D_800D96A4 gDefaultCraftSettings[][4];
extern s16 gAlternateSuit[];
extern s32 gRiders;
extern s32 gPlayer1Craft;
extern s32 gRacerRiders[];
struct GameSettings {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s16 players;
    /* 0x06 */ s16 riders;
    /* 0x08 */ s32 waveLevel;
    /* 0x0C */ s32 missesAllowed;
    /* 0x10 */ s32 laps;
    /* 0x14 */ s32 handicap;
}; /* size = 0x18 */
extern struct GameSettings gGameSettings;
extern s32 gGameMode;
extern s32 gLapCount;
extern s32 gSwellHeight;
extern s32 gMaxMisses;
extern s32 gNoLapLimit;
extern s32 D_801C2C70[][222];
struct S_B66E0_Mtx {
    /* 0x00 */ s16 i[4][4];
    /* 0x20 */ s16 f[4][4];
}; /* size = 0x40 */
extern f32 gSinTable[];
void Math_MtxFToMtx(f32 (*mf)[4], struct S_B66E0_Mtx *mtx);
void Math_MtxFTranslate(f32 (*mf)[4], f32 x, f32 y, f32 z);
void Math_MtxFRotateAxis(f32 (*mf)[4], f32 degrees, f32 axisX, f32 axisY, f32 axisZ);
void Math_MtxFRotateAxisTranslate(f32 (*mf)[4], f32 degrees, f32 axisX, f32 axisY, f32 axisZ, f32 x, f32 y, f32 z);
void Math_MtxFRotateXYZTranslate(f32 (*mf)[4], f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z);
void Math_MtxFRotateZXYTranslate(f32 (*mf)[4], f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z);
extern s16 gGameSettingsPlayers;
extern s32 gWatercraftCursors[];
extern s32 gWatercraftSetupChoice[];
extern s32 gPlayer2Craft;
extern s16 gRideDolphin;
extern s16 gRaceLoser;
extern s32 gRecordsDisabled;
extern s32 gChampionshipStarted;
extern s32 gRaceInfo[];
extern s32 gRoundCourse;
extern s32 gRound;
extern s32 gDifficulty;
extern s8 gSaveFlags;
extern struct RiderProfile gRiderProfiles[];
extern s32 gSkipCourseLists;
extern s16 gReverseCourses;
extern s16 gSkipTitle;
extern s16 gDolphinUnlocked;
extern s32 gCeremonyShown;
extern s16 gWarmUpCount;
extern s32 gDemoNumber;
extern s32 gDemoRiderSet;
extern s16 gDemoRiders[][4];
extern s16 gChampionshipCourses[][8];
extern s16 gDefaultWaveLevels1P[];
extern s16 gCourseAnimals[][2];
extern s16 gRoundIntroAnimals[][2];
extern s16 gHandicap;
extern s32 D_801C3A10[48];

/* .data, 0x80226EF0-0x8022770F */
s32 gRiderByMenuPosition[4] = { 0, 2, 3, 1 };                 /* the rider at each position of the menu */
u16 gRandomState = 0;                                 /* state of the random numbers */
f32 D_80226F04 = 0.017453292f;                      /* pi / 180; no code reads it */
/* arc cosine in degrees of i / 511 */
f32 gArcCosineTable[512] = {
    90.0f, 89.88788f, 89.77576f, 89.66363f, 89.5515f, 89.43937f, 89.32723f, 89.2151f,
    89.10297f, 88.99083f, 88.878685f, 88.76653f, 88.65438f, 88.54222f, 88.43005f, 88.317894f,
    88.20571f, 88.09353f, 87.98134f, 87.86914f, 87.756935f, 87.64472f, 87.53249f, 87.42026f,
    87.308014f, 87.19576f, 87.083496f, 86.97122f, 86.85893f, 86.746635f, 86.63432f, 86.521996f,
    86.40966f, 86.29731f, 86.18494f, 86.07256f, 85.96017f, 85.847755f, 85.73532f, 85.62288f,
    85.510414f, 85.397934f, 85.285446f, 85.17293f, 85.060394f, 84.94784f, 84.835266f, 84.72268f,
    84.61007f, 84.49743f, 84.38477f, 84.2721f, 84.15941f, 84.04668f, 83.93394f, 83.82117f,
    83.708374f, 83.59556f, 83.48272f, 83.36985f, 83.25696f, 83.14404f, 83.03109f, 82.91812f,
    82.80512f, 82.69209f, 82.57903f, 82.46595f, 82.35284f, 82.239685f, 82.12651f, 82.0133f,
    81.90006f, 81.78679f, 81.67349f, 81.56015f, 81.446785f, 81.33338f, 81.21995f, 81.106476f,
    80.992966f, 80.879425f, 80.76585f, 80.65223f, 80.53858f, 80.42488f, 80.31116f, 80.19739f,
    80.08359f, 79.96974f, 79.85585f, 79.74193f, 79.62797f, 79.513954f, 79.3999f, 79.28581f,
    79.17168f, 79.0575f, 78.943275f, 78.829f, 78.71469f, 78.600334f, 78.48593f, 78.371475f,
    78.25698f, 78.14243f, 78.02784f, 77.9132f, 77.79851f, 77.68376f, 77.56898f, 77.45413f,
    77.33924f, 77.2243f, 77.1093f, 76.99425f, 76.87915f, 76.763985f, 76.64877f, 76.53351f,
    76.41818f, 76.3028f, 76.18737f, 76.071884f, 75.95633f, 75.84072f, 75.72505f, 75.60933f,
    75.49354f, 75.37769f, 75.26178f, 75.14581f, 75.02978f, 74.91369f, 74.79752f, 74.681305f,
    74.56501f, 74.44866f, 74.33224f, 74.21576f, 74.099205f, 73.98259f, 73.8659f, 73.749146f,
    73.63232f, 73.51542f, 73.39845f, 73.28141f, 73.16431f, 73.04713f, 72.92986f, 72.81254f,
    72.69514f, 72.57766f, 72.460106f, 72.342476f, 72.22477f, 72.10699f, 71.98911f, 71.87118f,
    71.75316f, 71.63505f, 71.51687f, 71.398605f, 71.280266f, 71.16183f, 71.04332f, 70.92473f,
    70.806046f, 70.68727f, 70.56842f, 70.44948f, 70.33045f, 70.211334f, 70.092125f, 69.97283f,
    69.85345f, 69.73396f, 69.614395f, 69.49473f, 69.37498f, 69.25513f, 69.13518f, 69.015144f,
    68.895f, 68.774765f, 68.654434f, 68.534f, 68.41347f, 68.29283f, 68.1721f, 68.05126f,
    67.93033f, 67.80929f, 67.68814f, 67.56688f, 67.445526f, 67.324066f, 67.20249f, 67.08081f,
    66.95902f, 66.83712f, 66.71511f, 66.59299f, 66.47075f, 66.348404f, 66.22594f, 66.103355f,
    65.98066f, 65.85784f, 65.73492f, 65.61186f, 65.4887f, 65.3654f, 65.242f, 65.118454f,
    64.9948f, 64.87101f, 64.74711f, 64.62307f, 64.4989f, 64.37462f, 64.2502f, 64.12564f,
    64.00095f, 63.87614f, 63.751198f, 63.626106f, 63.50089f, 63.375534f, 63.25004f, 63.12441f,
    62.99864f, 62.872726f, 62.746666f, 62.620472f, 62.494125f, 62.367645f, 62.24101f, 62.11423f,
    61.9873f, 61.860218f, 61.732986f, 61.60561f, 61.47807f, 61.350384f, 61.222538f, 61.094532f,
    60.966377f, 60.83805f, 60.709576f, 60.58093f, 60.452126f, 60.32315f, 60.19402f, 60.064716f,
    59.935246f, 59.805607f, 59.675793f, 59.545815f, 59.415653f, 59.285316f, 59.154808f, 59.024124f,
    58.893265f, 58.762215f, 58.630985f, 58.499573f, 58.367977f, 58.236195f, 58.10422f, 57.972065f,
    57.839714f, 57.707176f, 57.574432f, 57.4415f, 57.30837f, 57.175034f, 57.041504f, 56.907776f,
    56.77384f, 56.639698f, 56.505352f, 56.370796f, 56.236027f, 56.101048f, 55.96585f, 55.830444f,
    55.694817f, 55.558968f, 55.4229f, 55.286613f, 55.150093f, 55.01335f, 54.87638f, 54.739178f,
    54.601746f, 54.464073f, 54.32617f, 54.188026f, 54.049637f, 53.911003f, 53.772137f, 53.633015f,
    53.493645f, 53.354027f, 53.21415f, 53.074024f, 52.933628f, 52.79298f, 52.652065f, 52.510895f,
    52.36945f, 52.227737f, 52.08575f, 51.943497f, 51.800953f, 51.65814f, 51.515038f, 51.371655f,
    51.22798f, 51.084026f, 50.93977f, 50.795223f, 50.65037f, 50.505226f, 50.359776f, 50.214012f,
    50.06795f, 49.921574f, 49.774876f, 49.62786f, 49.480526f, 49.332867f, 49.18488f, 49.03656f,
    48.88791f, 48.738922f, 48.589592f, 48.43992f, 48.28989f, 48.139523f, 47.988792f, 47.837708f,
    47.686264f, 47.53445f, 47.38227f, 47.229717f, 47.076782f, 46.923473f, 46.76978f, 46.615692f,
    46.461216f, 46.306347f, 46.151073f, 45.99539f, 45.8393f, 45.682796f, 45.525875f, 45.368526f,
    45.21076f, 45.05255f, 44.89391f, 44.734825f, 44.57529f, 44.415306f, 44.254868f, 44.093964f,
    43.932594f, 43.770752f, 43.60843f, 43.44562f, 43.28232f, 43.118523f, 42.95423f, 42.789433f,
    42.624115f, 42.45828f, 42.29192f, 42.125023f, 41.95759f, 41.789608f, 41.621075f, 41.45198f,
    41.282322f, 41.11209f, 40.941277f, 40.76987f, 40.597866f, 40.425262f, 40.252045f, 40.078205f,
    39.90374f, 39.728634f, 39.552883f, 39.376476f, 39.1994f, 39.021656f, 38.84323f, 38.66411f,
    38.484283f, 38.303753f, 38.122494f, 37.940502f, 37.757755f, 37.574265f, 37.390007f, 37.204967f,
    37.019142f, 36.832508f, 36.64506f, 36.456787f, 36.267662f, 36.077694f, 35.88686f, 35.695133f,
    35.502518f, 35.308983f, 35.11453f, 34.91913f, 34.722763f, 34.525425f, 34.327095f, 34.127758f,
    33.927387f, 33.72597f, 33.52349f, 33.319923f, 33.115242f, 32.90944f, 32.70249f, 32.49437f,
    32.285053f, 32.074524f, 31.862751f, 31.649714f, 31.435371f, 31.219719f, 31.002716f, 30.784342f,
    30.56456f, 30.343338f, 30.12065f, 29.896458f, 29.670725f, 29.443422f, 29.21452f, 28.983963f,
    28.751719f, 28.51775f, 28.282005f, 28.044447f, 27.805017f, 27.56368f, 27.320383f, 27.075066f,
    26.82768f, 26.578161f, 26.326452f, 26.072489f, 25.816195f, 25.557518f, 25.296371f, 25.032688f,
    24.766375f, 24.497355f, 24.225534f, 23.950813f, 23.673088f, 23.392263f, 23.108223f, 22.820843f,
    22.529997f, 22.235548f, 21.937347f, 21.635244f, 21.329058f, 21.018635f, 20.703772f, 20.384262f,
    20.059885f, 19.730398f, 19.39554f, 19.055029f, 18.708544f, 18.355772f, 17.996326f, 17.6298f,
    17.255745f, 16.873655f, 16.482975f, 16.083075f, 15.673241f, 15.252692f, 14.820506f, 14.37563f,
    13.916852f, 13.442742f, 12.95162f, 12.441469f, 11.909826f, 11.35371f, 10.769309f, 10.151737f,
    9.494527f, 8.788787f, 8.021719f, 7.173675f, 6.211545f, 5.070877f, 3.585066f, 0.0f,
};

/* State 2, mode 0: the title screen, on Dolphin Park with two craft. The next set of riders and the next kind of
   demo race are chosen here. */
void Mode_StartTitle(void) {
    s32 i;
    s32 course;
    s32 player;
    s32 rival;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 2;
    gScreen = 0;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gGameMode = 0;
    gPlayers = 1;
    gRiders = 2;
    gSwellHeight = 0x14;
    gMaxMisses = 5;
    gLapCount = 3;
    gNoLapLimit = 1;
    gRecordsDisabled = 0;
    gChampionshipStarted = 0;
    gRound = 0;
    if (gSkipCourseLists == 0) {
        gCourseID = DOLPHIN_PARK;
    }
    gRaceLoser = 0;
    gReverseCourses = 0;
    gSkipTitle = 0;
    if (gSaveFlags & 0x10) {
        gDolphinUnlocked = 1;
    } else {
        gDolphinUnlocked = 0;
    }
    gRideDolphin = 0;
    gCeremonyShown = 0;
    gDemoNumber++;
    if (gDemoNumber >= 3) {
        gDemoNumber = 0;
    }
    gDemoRiderSet++;
    if (gDemoRiderSet >= 4) {
        gDemoRiderSet = 0;
    }
    player = gDemoRiders[gDemoRiderSet][0];
    rival = gDemoRiders[gDemoRiderSet][1];
    for (i = 0; i < gRiders; i++) {
        gCrafts[i].riderId = rival;
        gCrafts[i].handling = gDefaultCraftSettings[gCourseID][rival].unk0;
        gCrafts[i].engine = gDefaultCraftSettings[gCourseID][rival].unk4;
        gCrafts[i].grip = gDefaultCraftSettings[gCourseID][rival].unk8;
    }
    gCrafts[gPlayer1Craft].riderId = player;
    gCrafts[gPlayer1Craft].handling = gDefaultCraftSettings[gCourseID][player].unk0;
    gCrafts[gPlayer1Craft].engine = gDefaultCraftSettings[gCourseID][player].unk4;
    gCrafts[gPlayer1Craft].grip = gDefaultCraftSettings[gCourseID][player].unk8;
    gAlternateSuit[0] = gAlternateSuit[1] = 0;
    gRiderControl = 1;
    gSceneKind = 0;
    gStartPhase = 3;
    Asset_ChooseRiders(1, player, rival, 0, 0);
    course = gCourseID;
    if (course < 0) {
        course = 0;
    }
    if (course >= 9) {
        course = 8;
    }
    Asset_ChooseAnimals(0x08060000, gCourseAnimals[course][0], gCourseAnimals[course][1]);
    Input_Clear();
    FadeTransition_Set(0, 0, 0);
    Menu_AddBanner(0, 0);
    gCameras = 5;
    gResetMenuCursors = 1;
    Audio_SetScene(0, 0);
}

/* State 7, mode 1: the race the game plays by itself after the title: in turn a championship race on Sunset Bay,
   a stunt round and a two-player race on Sunny Beach. */
void Mode_StartDemo(void) {
    s32 i;
    s32 course;
    s32 riders[4];

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 7;
    gScreen = 1;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gDifficulty = 2;
    switch (gDemoNumber) {
    case 0:
        gGameMode = 4;
        gPlayers = 1;
        gRiders = 4;
        gCourseID = gRoundCourse = SUNSET_BAY;
        riders[0] = gDemoRiders[gDemoRiderSet][0];
        riders[1] = gDemoRiders[gDemoRiderSet][1];
        riders[2] = gDemoRiders[gDemoRiderSet][2];
        riders[3] = gDemoRiders[gDemoRiderSet][3];
        Asset_ChooseRiders(0, riders[0], riders[1], riders[2], riders[3]);
        gLapCount = 3;
        gChampionshipStarted = 1;
        gRaceInfo[2] = 4;
        Audio_SetDemoScene(0, gCourseID);
        break;
    case 1:
        gGameMode = 0xB;
        gPlayers = 1;
        gRiders = 1;
        gCourseID = gRoundCourse = SUNNY_BEACH;
        riders[0] = gDemoRiders[gDemoRiderSet][0];
        riders[2] = riders[1] = riders[3] = 0;
        Asset_ChooseRiders(0, riders[0], riders[1], riders[2], riders[3]);
        gLapCount = 1;
        gChampionshipStarted = 0;
        Audio_SetDemoScene(3, gCourseID);
        break;
    default:
        gGameMode = 1;
        gPlayers = 2;
        gRiders = 2;
        gCourseID = gRoundCourse = SUNNY_BEACH;
        riders[0] = gDemoRiders[gDemoRiderSet][0];
        riders[1] = gDemoRiders[gDemoRiderSet][1];
        riders[2] = 0;
        riders[3] = 0;
        Asset_ChooseRiders(4, riders[0], riders[1], riders[0], riders[1]);
        gLapCount = 3;
        gHandicap = 0;
        gChampionshipStarted = 0;
        Audio_SetDemoScene(1, gCourseID);
        break;
    }
    gSwellHeight = 0x14;
    gMaxMisses = 5;
    gGameSettings.mode = gGameMode;
    gGameSettings.players = gPlayers;
    gGameSettings.riders = gRiders;
    gGameSettings.waveLevel = gSwellHeight;
    gGameSettings.missesAllowed = gMaxMisses;
    gGameSettings.laps = gLapCount;
    gGameSettings.handicap = 0;
    gNoLapLimit = 0;
    gRecordsDisabled = 1;
    gRound = 0;
    gRaceLoser = 0;
    gReverseCourses = 0;
    for (i = 0; i < gRiders; i++) {
        gCrafts[i].riderId = riders[i];
        gCrafts[i].handling = gDefaultCraftSettings[gCourseID][riders[i]].unk0;
        gCrafts[i].engine = gDefaultCraftSettings[gCourseID][riders[i]].unk4;
        gCrafts[i].grip = gDefaultCraftSettings[gCourseID][riders[i]].unk8;
    }
    gAlternateSuit[0] = gAlternateSuit[1] = 0;
    gRiderControl = 2;
    gSceneKind = 0;
    gStartPhase = 0;
    course = gCourseID;
    if (course < 0) {
        course = 0;
    }
    if (course >= 9) {
        course = 8;
    }
    Asset_ChooseAnimals(0x08060000, gCourseAnimals[course][0], gCourseAnimals[course][1]);
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
    gCameras = 3;
    if (gPlayers == 2) {
        (&gCameras)[67] = gCameras;
    }
}

/* State 0x1E, mode 8: the flight over the course before a round of the championship. It also sets the course
   and the wave height of the round. */
void Mode_StartCourseIntro(void) {
    s32 rival;
    s32 player;
    s32 course;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x1E;
    gScreen = 8;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gPlayers = 1;
    if (gSkipCourseLists != 0) {
        gRoundCourse = D_801C3A10[0];
    }
    gCourseID = gRoundCourse = gChampionshipCourses[gDifficulty][gRound];
    if ((gCourseID == DOLPHIN_PARK) && (gWarmUpCount < 9999)) {
        gWarmUpCount++;
    }
    gGameMode = 0xA;
    gSwellHeight = gDefaultWaveLevels1P[gRoundCourse];
    gMaxMisses = 5;
    if (gCourseID == SUNNY_BEACH) {
        gRiders = 4;
    } else if (gCourseID == SUNSET_BAY) {
        gRiders = 2;
    } else {
        gRiders = 1;
    }
    gCameras = 5;
    if ((gCourseID == SUNNY_BEACH) || (gCourseID == DRAKE_LAKE)) {
        gRiderControl = 1;
    } else {
        gRiderControl = 2;
    }
    gSceneKind = 0;
    gStartPhase = 3;
    gNoLapLimit = 1;
    FadeTransition_Set(4, 0, 0);
    Menu_AddBanner(0, 0);
    gCeremonyShown = 0;
    player = gRacerRiders[gPlayer1Craft];
    rival = Math_Rand() & 3;
    if (player == rival) {
        rival = (rival + 1) % 4;
    }
    if (gAlternateSuit[0] != 0) {
        player += 4;
    }
    if (gCourseID == SUNNY_BEACH) {
        Asset_ChooseRiders(0, player, gRacerRiders[1], gRacerRiders[2], gRacerRiders[3]);
    } else {
        Asset_ChooseRiders(1, player, rival, 0, 0);
    }
    gCrafts[gPlayer1Craft].riderId = gRacerRiders[gPlayer1Craft];
    gCrafts[gPlayer1Craft].handling = gRiderProfiles[gCrafts[gPlayer1Craft].riderId].handling;
    gCrafts[gPlayer1Craft].engine = gRiderProfiles[gCrafts[gPlayer1Craft].riderId].engine;
    gCrafts[gPlayer1Craft].grip = gRiderProfiles[gCrafts[gPlayer1Craft].riderId].grip;
    if (gCourseID == SUNSET_BAY) {
        gCrafts[gPlayer2Craft].riderId = gRacerRiders[gPlayer1Craft];
    } else {
        gCrafts[gPlayer2Craft].riderId = gRacerRiders[gPlayer2Craft];
    }
    gCrafts[gPlayer2Craft].handling = gRiderProfiles[gCrafts[gPlayer2Craft].riderId].handling;
    gCrafts[gPlayer2Craft].engine = gRiderProfiles[gCrafts[gPlayer2Craft].riderId].engine;
    gCrafts[gPlayer2Craft].grip = gRiderProfiles[gCrafts[gPlayer2Craft].riderId].grip;
    gCrafts[2].riderId = gRacerRiders[2];
    gCrafts[2].handling = gRiderProfiles[gCrafts[2].riderId].handling;
    gCrafts[2].engine = gRiderProfiles[gCrafts[2].riderId].engine;
    gCrafts[2].grip = gRiderProfiles[gCrafts[2].riderId].grip;
    gCrafts[3].riderId = gRacerRiders[3];
    gCrafts[3].handling = gRiderProfiles[gCrafts[3].riderId].handling;
    gCrafts[3].engine = gRiderProfiles[gCrafts[3].riderId].engine;
    gCrafts[3].grip = gRiderProfiles[gCrafts[3].riderId].grip;
    course = gCourseID;
    if (course < 0) {
        course = 0;
    }
    if (course >= 9) {
        course = 8;
    }
    Asset_ChooseAnimals(0x08060000, gRoundIntroAnimals[course][0], gRoundIntroAnimals[course][1]);
    Audio_SetScene(2, gCourseID);
}

/* state 0xA, mode 4: the choice of the rider, for one or two players */
void Mode_StartRiderSelect(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0xA;
    gScreen = 4;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gGameMode = 0;
    if (gGameSettingsPlayers == 1) {
        gPlayers = 1;
        gRiders = 1;
    } else {
        gPlayers = 2;
        gRiders = 2;
    }
    gSwellHeight = 0xA;
    gMaxMisses = 5;
    gLapCount = 3;
    gCourseID = COURSE_RIDER_SELECT;
    if (gResetMenuCursors != 0) {
        gWatercraftCursors[0] = 0;
        gWatercraftCursors[1] = 3;
        gWatercraftSetupChoice[0] = gWatercraftSetupChoice[1] = 0;
    }
    gCrafts[gPlayer1Craft].riderId = gRiderByMenuPosition[gWatercraftCursors[0]];
    gCrafts[gPlayer1Craft].handling = gDefaultRiderProfiles[gRiderByMenuPosition[gWatercraftCursors[0]]].handling;
    gCrafts[gPlayer1Craft].engine = gDefaultRiderProfiles[gRiderByMenuPosition[gWatercraftCursors[0]]].engine;
    gCrafts[gPlayer1Craft].grip = gDefaultRiderProfiles[gRiderByMenuPosition[gWatercraftCursors[0]]].grip;
    if (gPlayers == 2) {
        gCrafts[gPlayer2Craft].riderId = gRiderByMenuPosition[gWatercraftCursors[1]];
        gCrafts[gPlayer2Craft].handling = gDefaultRiderProfiles[gRiderByMenuPosition[gWatercraftCursors[1]]].handling;
        gCrafts[gPlayer2Craft].engine = gDefaultRiderProfiles[gRiderByMenuPosition[gWatercraftCursors[1]]].engine;
        gCrafts[gPlayer2Craft].grip = gDefaultRiderProfiles[gRiderByMenuPosition[gWatercraftCursors[1]]].grip;
    }
    gRiderControl = 2;
    gSceneKind = 2;
    gStartPhase = 3;
    gRideDolphin = 0;
    Asset_ChooseRiders(3, 0, 1, 2, 3);
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
    gCameras = 2;
    (&gCameras)[67] = 2;
    switch (gGameSettings.mode) {
    case 4:
        Audio_SetScene(1, 0);
        break;
    case 0:
        Audio_SetScene(1, 2);
        break;
    case 11:
        Audio_SetScene(1, 3);
        break;
    case 1:
        Audio_SetScene(1, 1);
        break;
    }
}

/* state 0x14, mode 5: the choice of the course */
void Mode_StartCourseSelect(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x14;
    gScreen = 5;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gCourseID = SUNNY_BEACH;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
    gCameras = 1;
    if (gResetMenuCursors != 0) {
        gCourseCursor = 0;
    }
    Audio_SetScene(0xA, 0);
    osViBlack(1);
}

/* state 0x34, mode 9: the points after a round of the championship */
void Mode_StartStandings(void) {
    s32 i;
    s32 riders[4];

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x34;
    gScreen = 9;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    for (i = 0; i < 4; i++) {
        riders[i] = i;
    }
    if (gAlternateSuit[0] != 0) {
        riders[gRacerRiders[gPlayer1Craft]] += 4;
    }
    Asset_ChooseRiders(2, riders[0], riders[1], riders[2], riders[3]);
    FadeTransition_Set(4, 1, 0);
    Menu_AddBanner(0, 0);
    gCameras = 1;
    osViBlack(1);
}

/* state 0x32, mode 3: the records of the course after a time attack */
void Mode_StartCourseRecords(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x32;
    gScreen = 3;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    if (gPreviousGameState != 0x64) {
        Asset_ChooseRiders(2, 0, 1, 2, 3);
        FadeTransition_Set(4, 1, 0);
        Menu_AddBanner(0, 0);
    }
    gCameras = 1;
    Audio_SetScene(3, 0);
}

/* state 0x3C, mode 7: the options menu; the next title screen shows its title sequence again */
void Mode_StartOptions(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x3C;
    gScreen = 7;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
    gTitleCutsceneToggle = 0;
    Audio_SetScene(9, 0);
}

/* state 0x3E, mode 0xA: CHANGE NAMES in the options menu */
void Mode_StartChangeNames(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x3E;
    gScreen = 0xA;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gPlayers = 1;
    gRiders = 1;
    gCourseID = COURSE_RIDER_SELECT;
    gRiderControl = 2;
    gSceneKind = 2;
    gStartPhase = 3;
    gCrafts[gPlayer1Craft].riderId = 0;
    gCrafts[gPlayer1Craft].handling = gDefaultRiderProfiles[0].handling;
    gCrafts[gPlayer1Craft].engine = gDefaultRiderProfiles[0].engine;
    gCrafts[gPlayer1Craft].grip = gDefaultRiderProfiles[0].grip;
    gAlternateSuit[0] = gAlternateSuit[1] = 0;
    Asset_ChooseRiders(2, 0, 1, 2, 3);
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
    gCameras = 2;
}

/* state 0x42, mode 0xC: VIEW RECORDS */
void Mode_StartViewRecords(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x42;
    gScreen = 0xC;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    Asset_ChooseRiders(2, 0, 1, 2, 3);
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
}

/* state 0x44, mode 0xE: CHANGE CONDITIONS */
void Mode_StartChangeConditions(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x44;
    gScreen = 0xE;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
}

/* state 0x48, mode 0x14: AUDIO */
void Mode_StartAudioOptions(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x48;
    gScreen = 0x14;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
}

/* state 0x46, mode 0x10: ERASE COURSE RECORDS */
void Mode_StartEraseRecords(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x46;
    gScreen = 0x10;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
}

/* state 0x40, mode 0xB: SAVE AND LOAD */
void Mode_StartSaveAndLoad(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x40;
    gScreen = 0xB;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    Asset_ChooseRiders(2, 0, 1, 2, 3);
    FadeTransition_Set(2, 4, 0);
    Menu_AddBanner(0, 0);
}

/* State 0x50, mode 0xD: the menu after a race of one player: again, another rider, another course or the title.
   Its data are loaded only if the screen before it had others. */
void Mode_StartAfterRaceMenu(void) {
    s32 load;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x50;
    gScreen = 0xD;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    load = 0;
    if (gGameSettings.mode == 4) {
        if (gPreviousGameState == 0x43) {
            load = 1;
        }
    } else if ((gPreviousGameState != 0x32) && (gPreviousGameState != 0x39)) {
        load = 1;
    }
    if (load != 0) {
        FadeTransition_Set(4, 1, 0);
        osViBlack(1);
    }
    Menu_AddBanner(0, 0);
    gCameras = 1;
}

/* state 0x5A, mode 0xF: game over */
void Mode_StartGameOver(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x5A;
    gScreen = 0xF;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    Audio_SetScene(5, 0);
}

/* state 0x64, mode 6: the name for a new record */
void Mode_StartRecordNameEntry(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x64;
    gScreen = 6;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    if ((gGameSettings.mode == 0) || (gGameSettings.mode == 0xB)) {
        Asset_ChooseRiders(2, 0, 1, 2, 3);
    }
    if (gPreviousGameState == 0x67) {
        FadeTransition_Set(7, 0x14, 0);
    } else if (gPreviousGameState == 0x2A) {
        FadeTransition_Set(4, 1, 0);
    }
    Menu_AddBanner(0, 0);
    gCameras = 1;
    Audio_SetScene(0xC, 0);
}

/* state 5, mode 0x13: the Controller Pak manager */
void Mode_StartPakManager(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 5;
    gScreen = 0x13;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 3;
    gNextFrameRetraces = 2;
    FadeTransition_Set(0, 0, 0);
    Menu_AddBanner(0, 0);
    Audio_SetScene(8, 0);
}

/* state 0x66, mode 0x15: the award ceremony after the championship, on Southern Island */
void Mode_StartCeremony(void) {
    s32 i;
    s32 player;

    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x66;
    gScreen = 0x15;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gGameMode = 0;
    gPlayers = 1;
    gRiders = 4;
    gSwellHeight = 0xA;
    gMaxMisses = 5;
    gLapCount = 3;
    gCourseID = SOUTHERN_ISLAND;
    gNoLapLimit = 1;
    gRiderControl = 2;
    gSceneKind = 0;
    gStartPhase = 3;
    for (i = 0; i < 4; i++) {
        gCrafts[i].riderId = gRacerRiders[i];
        gCrafts[i].handling = gDefaultCraftSettings[gCourseID][gRacerRiders[i]].unk0;
        gCrafts[i].engine = gDefaultCraftSettings[gCourseID][gRacerRiders[i]].unk4;
        gCrafts[i].grip = gDefaultCraftSettings[gCourseID][gRacerRiders[i]].unk8;
    }
    player = gRacerRiders[gPlayer1Craft];
    if (gAlternateSuit[0] != 0) {
        player += 4;
    }
    Asset_ChooseRiders(2, player, gRacerRiders[1], gRacerRiders[2], gRacerRiders[3]);
    Asset_ChooseAnimals(0x8060000, 3, -1);
    FadeTransition_Set(7, 0xA, 0);
    Menu_AddBanner(0, 0);
    gCameras = 8;
    Audio_SetScene(0xB, D_801C2C70[gPlayer1Craft][0] + 1);
}

/* state 0x36, mode 0x12: the menu after a two-player race */
void Mode_StartAfterVsMenu(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x36;
    gScreen = 0x12;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    FadeTransition_Set(4, 1, 0);
    Menu_AddBanner(0, 0);
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    gCameras = 1;
    osViBlack(1);
}

/* state 0x38, mode 0x16: the points of a stunt round */
void Mode_StartStuntResult(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x38;
    gScreen = 0x16;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    Asset_ChooseRiders(2, 0, 1, 2, 3);
    FadeTransition_Set(4, 1, 0);
    Menu_AddBanner(0, 0);
    gCameras = 1;
    Audio_SetScene(3, 0);
    osViBlack(1);
}

/* state 0x39, mode 0x17: the best stunt results of the course */
void Mode_StartStuntRecords(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x39;
    gScreen = 0x17;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    gPlayers = 1;
    gRiderControl = 1;
    gSceneKind = 1;
    gStartPhase = 0;
    gCameras = 1;
}

/* arc cosine in degrees, 0 to 180; 0 for a value outside -1 to 1 */
f32 Math_Acos(f32 cosine) {
    if ((cosine < -1.0f) || (cosine > 1.0f)) {
        return 0.0f;
    }
    if (cosine >= 0.0f) {
        return gArcCosineTable[(s32) (cosine * 511.0f)];
    }
    return 180.0f - gArcCosineTable[(s32) (-cosine * 511.0f)];
}

/* the angle of (x, y) in degrees, 0 to 360 */
f32 Math_Atan2(f32 y, f32 x) {
    s32 xNegative;
    s32 yNegative;
    f32 angle;
    f32 length;

    xNegative = 0;
    yNegative = 0;
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    if (x < 0.0f) {
        x = -x;
        xNegative = 1;
    }
    if (y < 0.0f) {
        y = -y;
        yNegative = 1;
    }
    length = sqrtf(x * x + y * y);
    if (x <= y) {
        angle = gArcCosineTable[(s32) (x / length * 511.0f)];
    } else {
        angle = 90.0f - gArcCosineTable[(s32) (y / length * 511.0f)];
    }
    if (xNegative && !yNegative) {
        angle = 180.0 - angle;
    } else if (xNegative && yNegative) {
        angle = angle + 180.0;
    } else if (!xNegative && yNegative) {
        angle = 360.0 - angle;
    }
    return angle;
}

void Math_SeedRandomFromTime(void) {
    gRandomState = (s16) (u32) osGetTime();
}

/* a random integer from 0 to limit - 1 */
s32 Math_RandomS32(s32 limit) {
    gRandomState = (gRandomState << 2) + gRandomState + 1;
    return (s32) ((gRandomState * limit) >> 16);
}

/* a random number from 0 up to the limit */
f32 Math_RandomF32(f32 limit) {
    gRandomState = (gRandomState << 2) + gRandomState + 1;
    return (u32) gRandomState * limit / 65536.0f;
}

/* Whole degrees. The angle between two directions, 0 to 180. */
s32 Math_AngleDistanceS32(s32 a, s32 b) {
    s32 result;

    a %= 360;
    result = (a >= 0) ? a : a + 360;
    a = result;
    b %= 360;
    result = (b >= 0) ? b : b + 360;
    a = a - result;
    if (a < 0) {
        a = -a;
    }
    result = (a <= 180) ? a : 360 - a;
    return result;
}

/* a - b, brought to 0 to 359 */
s32 Math_AngleDifferenceS32(s32 a, s32 b) {
    s32 result;

    a %= 360;
    result = (a >= 0) ? a : a + 360;
    a = result;
    b %= 360;
    result = (b >= 0) ? b : b + 360;
    a = a - result;
    result = (a >= 0) ? a : a + 360;
    return result;
}

/* the shorter way round to a direction: 1 up, -1 down, 0 already there */
s32 Math_AngleDirectionS32(s32 to, s32 from) {
    s32 result;

    to %= 360;
    result = (to >= 0) ? to : to + 360;
    to = result;
    from %= 360;
    result = (from >= 0) ? from : from + 360;
    if (to == result) {
        return 0;
    }
    to = to - result;
    if (to < 0) {
        to += 360;
    }
    result = (to < 180) ? 1 : -1;
    return result;
}

/* the height angle of a direction, -90 to 90: 120 degrees is as high as 60 */
s32 Math_FoldPitchS32(s32 angle) {
    s32 result;

    angle %= 360;
    result = (angle >= 0) ? angle : angle + 360;
    angle = result;
    if (angle > 270) {
        angle -= 360;
    } else if (angle > 90) {
        angle = 180 - angle;
    }
    return angle;
}

s32 Math_PitchDistanceS32(s32 a, s32 b) {
    a = Math_FoldPitchS32(a);
    a -= Math_FoldPitchS32(b);
    return (a >= 0) ? a : -a;
}

s32 Math_PitchDirectionS32(s32 to, s32 from) {
    to = Math_FoldPitchS32(to);
    to -= Math_FoldPitchS32(from);
    return (to == 0) ? 0 : (to > 0) ? 1 : -1;
}

/* bring an angle to 0 to 360 degrees */
f32 Math_WrapAngleF32(f32 angle) {
    angle -= (s32) (angle / 360.0f) * 360;
    return (angle >= 0.0f) ? angle : angle + 360.0f;
}

/* the same six for angles with a fraction */
f32 Math_AngleDistanceF32(f32 a, f32 b) {
    a = Math_WrapAngleF32(a);
    a -= Math_WrapAngleF32(b);
    if (!(a >= 0.0f)) {
        a = -a;
    }
    return (a <= 180.0f) ? a : 360.0f - a;
}

f32 Math_AngleDifferenceF32(f32 a, f32 b) {
    a = Math_WrapAngleF32(a);
    a -= Math_WrapAngleF32(b);
    return (a >= 0.0f) ? a : a + 360.0f;
}

s32 Math_AngleDirectionF32(f32 to, f32 from) {
    to = Math_WrapAngleF32(to);
    from = Math_WrapAngleF32(from);
    if (to == from) {
        return 0;
    }
    to -= from;
    if (!(to >= 0.0f)) {
        to += 360.0f;
    }
    return (to < 180.0f) ? 1 : -1;
}

f32 Math_FoldPitchF32(f32 angle) {
    angle = Math_WrapAngleF32(angle);
    if (angle > 270.0f) {
        angle -= 360.0f;
    } else if (angle > 90.0f) {
        angle = 180.0f - angle;
    }
    return angle;
}

f32 Math_PitchDistanceF32(f32 a, f32 b) {
    a = Math_FoldPitchF32(a);
    a -= Math_FoldPitchF32(b);
    return (a >= 0.0f) ? a : -a;
}

s32 Math_PitchDirectionF32(f32 to, f32 from) {
    to = Math_FoldPitchF32(to);
    to -= Math_FoldPitchF32(from);
    return (to == 0.0f) ? 0 : (to > 0.0f) ? 1 : -1;
}

/* the cosine of the angle between two vectors; 0 if one has no length */
f32 Vec_CosAngle(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    f32 length0;
    f32 length1;

    length0 = sqrtf(x0 * x0 + y0 * y0 + z0 * z0);
    length1 = sqrtf(x1 * x1 + y1 * y1 + z1 * z1);
    if (length0 > 0.0f && length1 > 0.0f) {
        return (x0 * x1 + y0 * y1 + z0 * z1) / length0 / length1;
    }
    return 0.0f;
}

void Vec_Cross(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 *outX, f32 *outY, f32 *outZ) {
    *outX = (y0 * z1) - (z0 * y1);
    *outY = (z0 * x1) - (x0 * z1);
    *outZ = (x0 * y1) - (y0 * x1);
}

void Vec_CrossNormalized(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 *outX, f32 *outY, f32 *outZ) {
    f32 length;

    *outX = (y0 * z1) - (z0 * y1);
    *outY = (z0 * x1) - (x0 * z1);
    *outZ = (x0 * y1) - (y0 * x1);
    length = sqrtf(*outX * *outX + *outY * *outY + *outZ * *outZ);
    if (length > 0.0f) {
        *outX /= length;
        *outY /= length;
        *outZ /= length;
    }
}

/* a vector of length 1; nothing is written for a vector without length */
void Vec_Normalize(f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ) {
    f32 length;

    length = sqrtf((x * x) + (y * y) + (z * z));
    if (length > 0.0f) {
        *outX = x / length;
        *outY = y / length;
        *outZ = z / length;
    }
}

/* a point through a matrix */
void Math_MtxFMulPoint(struct S_B66E0_0 *mf, f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ) {
    *outX = mf->m30 + ((mf->m00 * x) + (mf->m10 * y) + (mf->m20 * z));
    *outY = mf->m31 + ((mf->m01 * x) + (mf->m11 * y) + (mf->m21 * z));
    *outZ = mf->m32 + ((mf->m02 * x) + (mf->m12 * y) + (mf->m22 * z));
}

/* a direction: the translation is left out */
void Math_MtxFMulDirection(struct S_B66E0_0 *mf, f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ) {
    *outX = (mf->m20 * z) + ((mf->m00 * x) + (mf->m10 * y));
    *outY = (mf->m21 * z) + ((mf->m01 * x) + (mf->m11 * y));
    *outZ = (mf->m22 * z) + ((mf->m02 * x) + (mf->m12 * y));
}

/* a float matrix to the fixed-point matrix of the display processor */
void Math_MtxFToMtx(f32 (*mf)[4], struct S_B66E0_Mtx *mtx) {
    s32 fixed;

    fixed = mf[3][3] * 65536.0f;
    mtx->i[3][3] = (u32) fixed >> 16;
    mtx->f[3][3] = fixed & 0xFFFF;
    fixed = mf[3][2] * 65536.0f;
    mtx->i[3][2] = (u32) fixed >> 16;
    mtx->f[3][2] = fixed & 0xFFFF;
    fixed = mf[3][1] * 65536.0f;
    mtx->i[3][1] = (u32) fixed >> 16;
    mtx->f[3][1] = fixed & 0xFFFF;
    fixed = mf[3][0] * 65536.0f;
    mtx->i[3][0] = (u32) fixed >> 16;
    mtx->f[3][0] = fixed & 0xFFFF;
    fixed = mf[2][3] * 65536.0f;
    mtx->i[2][3] = (u32) fixed >> 16;
    mtx->f[2][3] = fixed & 0xFFFF;
    fixed = mf[2][2] * 65536.0f;
    mtx->i[2][2] = (u32) fixed >> 16;
    mtx->f[2][2] = fixed & 0xFFFF;
    fixed = mf[2][1] * 65536.0f;
    mtx->i[2][1] = (u32) fixed >> 16;
    mtx->f[2][1] = fixed & 0xFFFF;
    fixed = mf[2][0] * 65536.0f;
    mtx->i[2][0] = (u32) fixed >> 16;
    mtx->f[2][0] = fixed & 0xFFFF;
    fixed = mf[1][3] * 65536.0f;
    mtx->i[1][3] = (u32) fixed >> 16;
    mtx->f[1][3] = fixed & 0xFFFF;
    fixed = mf[1][2] * 65536.0f;
    mtx->i[1][2] = (u32) fixed >> 16;
    mtx->f[1][2] = fixed & 0xFFFF;
    fixed = mf[1][1] * 65536.0f;
    mtx->i[1][1] = (u32) fixed >> 16;
    mtx->f[1][1] = fixed & 0xFFFF;
    fixed = mf[1][0] * 65536.0f;
    mtx->i[1][0] = (u32) fixed >> 16;
    mtx->f[1][0] = fixed & 0xFFFF;
    fixed = mf[0][3] * 65536.0f;
    mtx->i[0][3] = (u32) fixed >> 16;
    mtx->f[0][3] = fixed & 0xFFFF;
    fixed = mf[0][2] * 65536.0f;
    mtx->i[0][2] = (u32) fixed >> 16;
    mtx->f[0][2] = fixed & 0xFFFF;
    fixed = mf[0][1] * 65536.0f;
    mtx->i[0][1] = (u32) fixed >> 16;
    mtx->f[0][1] = fixed & 0xFFFF;
    fixed = mf[0][0] * 65536.0f;
    mtx->i[0][0] = (u32) fixed >> 16;
    mtx->f[0][0] = fixed & 0xFFFF;
}

/* The matrices come in pairs, float and fixed point. Angles are in degrees. */
void Math_MtxFTranslate(f32 (*mf)[4], f32 x, f32 y, f32 z) {
    mf[0][0] = mf[1][1] = mf[2][2] = mf[3][3] = 1.0f;
    mf[1][0] = mf[2][0] = mf[0][1] = mf[2][1] = mf[0][2] = mf[1][2] = mf[0][3] = mf[1][3] = mf[2][3] = 0.0f;
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
}

void Math_MtxTranslate(struct S_B66E0_Mtx *mtx, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    Math_MtxFTranslate(mf, x, y, z);
    Math_MtxFToMtx(mf, mtx);
}

/* turn about any axis; the axis need not have the length 1 */
void Math_MtxFRotateAxis(f32 (*mf)[4], f32 degrees, f32 axisX, f32 axisY, f32 axisZ) {
    f32 sine;
    f32 cosine;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 temp;
    f32 xs;
    f32 ys;
    f32 zs;
    f32 length;

    length = sqrtf(axisX * axisX + axisY * axisY + axisZ * axisZ);
    if (length > 0.0f) {
        axisX /= length;
        axisY /= length;
        axisZ /= length;
    }
    sine = gSinTable[(s32) (degrees / 360.0f * 4096.0f) & 0xFFF];
    cosine = gSinTable[((s32) (degrees / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    temp = 1 - cosine;
    xy = axisX * axisY * temp;
    yz = axisY * axisZ * temp;
    zx = axisZ * axisX * temp;
    mf[3][0] = 0;
    mf[3][1] = 0;
    mf[3][2] = 0;
    mf[0][3] = mf[1][3] = mf[2][3] = 0;
    mf[3][3] = 1;
    temp = axisX * axisX;
    mf[0][0] = temp + cosine * (1 - temp);
    mf[2][1] = yz - axisX * sine;
    mf[1][2] = yz + axisX * sine;
    temp = axisY * axisY;
    mf[1][1] = temp + cosine * (1 - temp);
    mf[2][0] = zx + axisY * sine;
    mf[0][2] = zx - axisY * sine;
    temp = axisZ * axisZ;
    mf[2][2] = temp + cosine * (1 - temp);
    mf[1][0] = xy - axisZ * sine;
    mf[0][1] = xy + axisZ * sine;
}

void Math_MtxRotateAxis(struct S_B66E0_Mtx *mtx, f32 degrees, f32 axisX, f32 axisY, f32 axisZ) {
    f32 mf[4][4];

    Math_MtxFRotateAxis(mf, degrees, axisX, axisY, axisZ);
    Math_MtxFToMtx(mf, mtx);
}

void Math_MtxFRotateAxisTranslate(f32 (*mf)[4], f32 degrees, f32 axisX, f32 axisY, f32 axisZ, f32 x, f32 y, f32 z) {
    f32 sine;
    f32 cosine;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 temp;
    f32 length;

    length = sqrtf(axisX * axisX + axisY * axisY + axisZ * axisZ);
    if (length > 0.0f) {
        axisX /= length;
        axisY /= length;
        axisZ /= length;
    }
    sine = gSinTable[(s32) (degrees / 360.0f * 4096.0f) & 0xFFF];
    cosine = gSinTable[((s32) (degrees / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    temp = 1 - cosine;
    xy = axisX * axisY * temp;
    yz = axisY * axisZ * temp;
    zx = axisZ * axisX * temp;
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
    mf[0][3] = mf[1][3] = mf[2][3] = 0;
    mf[3][3] = 1;
    temp = axisX * axisX;
    mf[0][0] = temp + cosine * (1 - temp);
    mf[2][1] = yz - axisX * sine;
    mf[1][2] = yz + axisX * sine;
    temp = axisY * axisY;
    mf[1][1] = temp + cosine * (1 - temp);
    mf[2][0] = zx + axisY * sine;
    mf[0][2] = zx - axisY * sine;
    temp = axisZ * axisZ;
    mf[2][2] = temp + cosine * (1 - temp);
    mf[1][0] = xy - axisZ * sine;
    mf[0][1] = xy + axisZ * sine;
}

void Math_MtxRotateAxisTranslate(struct S_B66E0_Mtx *mtx, f32 degrees, f32 axisX, f32 axisY, f32 axisZ, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    Math_MtxFRotateAxisTranslate(mf, degrees, axisX, axisY, axisZ, x, y, z);
    Math_MtxFToMtx(mf, mtx);
}

/* turn about x, then y, then z, and move */
void Math_MtxFRotateXYZTranslate(f32 (*mf)[4], f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z) {
    s32 unused;
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 sinZ;
    f32 cosZ;

    sinX = gSinTable[(s32) (angleX / 360.0f * 4096.0f) & 0xFFF];
    sinY = gSinTable[(s32) (angleY / 360.0f * 4096.0f) & 0xFFF];
    sinZ = gSinTable[(s32) (angleZ / 360.0f * 4096.0f) & 0xFFF];
    cosX = gSinTable[((s32) (angleX / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    cosY = gSinTable[((s32) (angleY / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    cosZ = gSinTable[((s32) (angleZ / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    mf[0][0] = cosY * cosZ;
    mf[1][0] = -cosX * sinZ + sinX * sinY * cosZ;
    mf[2][0] = sinX * sinZ + cosX * sinY * cosZ;
    mf[3][0] = x;
    mf[0][1] = cosY * sinZ;
    mf[1][1] = cosX * cosZ + sinX * sinY * sinZ;
    mf[2][1] = -sinX * cosZ + cosX * sinY * sinZ;
    mf[3][1] = y;
    mf[0][2] = -sinY;
    mf[1][2] = sinX * cosY;
    mf[2][2] = cosX * cosY;
    mf[3][2] = z;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
}

void Math_MtxRotateXYZTranslate(struct S_B66E0_Mtx *mtx, f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    Math_MtxFRotateXYZTranslate(mf, angleX, angleY, angleZ, x, y, z);
    Math_MtxFToMtx(mf, mtx);
}

/* turn about z, then x, then y, and move */
void Math_MtxFRotateZXYTranslate(f32 (*mf)[4], f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z) {
    s32 unused;
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 sinZ;
    f32 cosZ;

    sinX = gSinTable[(s32) (angleX / 360.0f * 4096.0f) & 0xFFF];
    sinY = gSinTable[(s32) (angleY / 360.0f * 4096.0f) & 0xFFF];
    sinZ = gSinTable[(s32) (angleZ / 360.0f * 4096.0f) & 0xFFF];
    cosX = gSinTable[((s32) (angleX / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    cosY = gSinTable[((s32) (angleY / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    cosZ = gSinTable[((s32) (angleZ / 360.0f * 4096.0f) + 0x400) & 0xFFF];
    mf[0][0] = sinX * sinY * sinZ + cosY * cosZ;
    mf[1][0] = sinX * sinY * cosZ - cosY * sinZ;
    mf[2][0] = cosX * sinY;
    mf[3][0] = x;
    mf[0][1] = cosX * sinZ;
    mf[1][1] = cosX * cosZ;
    mf[2][1] = -sinX;
    mf[3][1] = y;
    mf[0][2] = sinX * cosY * sinZ - sinY * cosZ;
    mf[1][2] = sinX * cosY * cosZ + sinY * sinZ;
    mf[2][2] = cosX * cosY;
    mf[3][2] = z;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
}

void Math_MtxRotateZXYTranslate(struct S_B66E0_Mtx *mtx, f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    Math_MtxFRotateZXYTranslate(mf, angleX, angleY, angleZ, x, y, z);
    Math_MtxFToMtx(mf, mtx);
}

void Math_MtxFScale(struct S_B66E0_0 *mf, f32 scaleX, f32 scaleY, f32 scaleZ) {
    mf->m00 = scaleX;
    mf->m11 = scaleY;
    mf->m22 = scaleZ;
    mf->m10 = 0.0f;
    mf->m20 = 0.0f;
    mf->m01 = 0.0f;
    mf->m21 = 0.0f;
    mf->m02 = 0.0f;
    mf->m12 = 0.0f;
    mf->m03 = 0.0f;
    mf->m13 = 0.0f;
    mf->m23 = 0.0f;
    mf->m30 = 0.0f;
    mf->m31 = 0.0f;
    mf->m32 = 0.0f;
    mf->m33 = 1.0f;
}

void Math_MtxScale(struct S_B66E0_Mtx *mtx, f32 scaleX, f32 scaleY, f32 scaleZ) {
    f32 mf[4][4];

    Math_MtxFScale((struct S_B66E0_0 *) mf, scaleX, scaleY, scaleZ);
    Math_MtxFToMtx(mf, mtx);
}
