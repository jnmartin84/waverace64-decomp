#include "common.h"
#include "course.h"
#include "courseobj.h"

/* what one frame hands to the graphics processor */
typedef struct Frame_80198368 {
    /* 0x0000 */ Gfx unk0[0x820];
    /* 0x4100 */ Mtx unk4100;
    /* 0x4140 */ Mtx unk4140[0x40];
    /* 0x5140 */ Vtx unk5140[2][4];
    /* 0x51C0 */ u8 pad51C0[0x95C0 - 0x51C0];
    /* 0x95C0 */ Mtx unk95C0[2][12];
    /* 0x9BC0 */ Mtx unk9BC0[2][12];
    /* 0xA1C0 */ Mtx unkA1C0[2][32];
    /* 0xB1C0 */ u8 padB1C0[0xB2C0 - 0xB1C0];
    /* 0xB2C0 */ LookAt unkB2C0;
    /* 0xB2E0 */ Hilite unkB2E0;
} Frame_80198368;                                   /* size = 0xB2F0 */

typedef struct Camera {
    /* 0x00 */ u8 pad0[0x4C];
    /* 0x4C */ f32 eyeX;
    /* 0x50 */ f32 eyeY;
    /* 0x54 */ f32 eyeZ;
    /* 0x58 */ u8 pad58[0x64 - 0x58];
    /* 0x64 */ f32 forwardX;
    /* 0x68 */ f32 forwardY;
    /* 0x6C */ f32 forwardZ;
    /* 0x70 */ f32 upX;
    /* 0x74 */ f32 upY;
    /* 0x78 */ f32 upZ;
    /* 0x7C */ f32 atX;
    /* 0x80 */ f32 atY;
    /* 0x84 */ f32 atZ;
    /* 0x88 */ u8 pad88[0xF0 - 0x88];
    /* 0xF0 */ f32 levelForwardX;
    /* 0xF4 */ f32 levelForwardZ;
    /* 0xF8 */ u8 padF8[0x10C - 0xF8];
} Camera;                                    /* size = 0x10C */

/* A buoy, a gate or an unmarked place of the course; include/courseobj.h has the kinds. */
typedef struct Buoy {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 leftX;
    /* 0x10 */ f32 leftY;
    /* 0x14 */ f32 leftZ;
    /* 0x18 */ f32 rightX;
    /* 0x1C */ f32 rightY;
    /* 0x20 */ f32 rightZ;
    /* 0x24 */ f32 homeX;
    /* 0x28 */ f32 homeZ;
    /* 0x2C */ u8 pad2C[0x60 - 0x2C];
    /* 0x60 */ f32 coneX;
    /* 0x64 */ f32 coneY;
    /* 0x68 */ f32 coneZ;
    /* 0x6C */ u8 pad6C[4];
    /* 0x70 */ f32 dirX;
    /* 0x74 */ f32 dirZ;
    /* 0x78 */ f32 sideX;
    /* 0x7C */ f32 sideZ;
    /* 0x80 */ u8 pad80[0x98 - 0x80];
    /* 0x98 */ s32 type;
    /* 0x9C */ s32 isGate;
    /* 0xA0 */ s32 next;
    /* 0xA4 */ u8 padA4[4];
    /* 0xA8 */ s32 prev;
    /* 0xAC */ u8 padAC[0xC0 - 0xAC];
    /* 0xC0 */ s32 use;
    /* 0xC4 */ u8 padC4[4];
    /* 0xC8 */ s32 isActive;
    /* 0xCC */ u8 padCC[0x104 - 0xCC];
} Buoy;                                    /* size = 0x104 */

struct S_B66E0_0;

typedef struct CollisionBox {
    /* 0x00 */ f32 cornerX;
    /* 0x04 */ f32 cornerY;
    /* 0x08 */ f32 cornerZ;
    /* 0x0C */ u8 padC[0x34];
} CollisionBox;                                   /* size = 0x40 */

typedef struct CourseObj {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ u8 pad18[0x30 - 0x18];
    /* 0x30 */ f32 dirX;
    /* 0x34 */ f32 dirZ;
    /* 0x38 */ f32 sideX;
    /* 0x3C */ f32 sideZ;
    /* 0x40 */ u8 pad40[0x4C - 0x40];
    /* 0x4C */ s32 type;
    /* 0x50 */ s32 variant;
    /* 0x54 */ s32 drawKind;
    /* 0x58 */ s32 motion;
    /* 0x5C */ s32 contact;
    /* 0x60 */ CollisionBox *boxModel;
    /* 0x64 */ s32 firstBox;
    /* 0x68 */ s32 boxCount;
    /* 0x6C */ s32 hitFrames;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ f32 mtx[4][4];
    /* 0xB4 */ Gfx *solidList;
    /* 0xB8 */ Gfx *cutoutList;
    /* 0xBC */ s32 isHit;
    /* 0xC0 */ s32 ringNumber;
} CourseObj;                                  /* size = 0xC4 */

typedef struct CoursePoint {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s32 type;
    /* 0x14 */ s32 unk14;
} CoursePoint;                                   /* size = 0x18 */

typedef struct WaveLine {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 stepX;
    /* 0x0C */ f32 stepZ;
    /* 0x10 */ f32 height;
    /* 0x14 */ s32 period;
    /* 0x18 */ s32 moves;
    /* 0x1C */ s32 pointCount;
    /* 0x20 */ s32 unk20;
} WaveLine;                                   /* size = 0x24 */

typedef struct WaveTrain {
    /* 0x00 */ u8 pad0[0x40];
} WaveTrain;                                    /* size = 0x40 */

typedef struct Craft {
    /* 0x0000 */ u8 pad0[0x44];
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ u8 pad50[0x6C - 0x50];
    /* 0x006C */ f32 forwardX;
    /* 0x0070 */ u8 pad70[4];
    /* 0x0074 */ f32 forwardZ;
    /* 0x0078 */ u8 pad78[0x1718 - 0x78];
} Craft;                                  /* size = 0x1718 */

typedef struct RaceRider {
    /* 0x000 */ s32 lapCount;
    /* 0x004 */ s32 racePosition;
    /* 0x008 */ u8 pad8[4];
    /* 0x00C */ s32 nextBuoy;
    /* 0x010 */ u8 pad10[0x20 - 0x10];
    /* 0x020 */ s32 passArmed;
    /* 0x024 */ u8 pad24[0x2EC - 0x24];
    /* 0x2EC */ s32 retired;
    /* 0x2F0 */ s32 missedGate;
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ u8 pad2F8[0x320 - 0x2F8];
    /* 0x320 */ s32 progressLap;
    /* 0x324 */ u8 pad324[0x338 - 0x324];
    /* 0x338 */ s32 championshipRank;
    /* 0x33C */ u8 pad33C[0x378 - 0x33C];
} RaceRider;                                   /* size = 0x378 */

/* what the course sets for the display: distance fog and its colour */
typedef struct Environment {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ s32 fogR;
    /* 0x4C */ s32 fogG;
    /* 0x50 */ s32 fogB;
    /* 0x54 */ s32 fogA;
    /* 0x58 */ u8 pad58[0x78 - 0x58];
    /* 0x78 */ s32 fogNear;
    /* 0x7C */ s32 fogFar;
    /* 0x80 */ u8 pad80[0xA0 - 0x80];
    /* 0xA0 */ s32 fadeNear;
    /* 0xA4 */ s32 fadeFar;
    /* 0xA8 */ u8 padA8[4];
    /* 0xAC */ f32 lightX;
    /* 0xB0 */ f32 lightY;
    /* 0xB4 */ f32 lightZ;
    /* 0xB8 */ u8 padB8[0x110 - 0xB8];
} Environment;                                   /* size = 0x110 */

/* the start of segment 6 */
typedef struct Segment_6000000 {
    /* 0x0000 */ u8 pad0[0x35D0];
    /* 0x35D0 */ Lights1 unk35D0[1];
} Segment_6000000;

/* a patch of mist on Drake Lake */
typedef struct MistPatch {
    /* 0x0 */ f32 posX;
    /* 0x4 */ f32 posY;
    /* 0x8 */ f32 posZ;
    /* 0xC */ s32 isActive;
} MistPatch;                                   /* size = 0x10 */

/* a rectangle of the course, seen from above */
typedef struct Area {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 maxX;
    /* 0x8 */ f32 minZ;
    /* 0xC */ f32 maxZ;
} Area;                                    /* size = 0x10 */

extern Gfx segment1_dl_145F0[];
extern u8 segment1_tex_14A18[];
extern u8 segment1_tex_15220[];
extern u8 segment1_tex_15A28[];
extern u8 segment1_tex_16230[];
extern u8 segment1_tex_1ED68[];
extern u8 segment1_tex_1F170[];
extern u8 stunt_802E1F0[];
extern u8 stunt_802E9F8[];
extern Segment_6000000 gEnvFrameSeg;
extern Gfx segment1_dl_149A0[];
extern u8 buoy_palette[];
extern u8 marker_place_0[][0xC0];
extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
extern s32 gRingPoints;
extern s32 gRingStreakPoints;
extern Craft gCrafts[];
extern s32 gRingsPassed;
extern RaceRider gRaceRiders[];
extern Gfx segment1_dl_2BF48[];
extern Gfx segment1_dl_2BFD8[];
extern Gfx segment1_dl_2C798[];
extern Gfx segment1_dl_2C828[];
extern Gfx segment1_dl_2CE78[];
extern Frame_80198368 gScratchPoolSeg;
extern s32 gUnpausedFrames;
extern s32 gCourseID;
extern s32 gPlayers;
extern s32 gViewIndex;
extern f32 gSinTable[];
extern s32 gWaterLevel;
extern s32 gRiders;
extern Frame_80198368 gScratchPools[2];
extern Frame_80198368 *gScratchPool;
extern s32 gScratchMtxCount;
extern s32 gGateOpenSide;
extern s32 gFortressGateRising;
extern s32 gLakeFogLifting;
extern s32 gRiderPositions[];
extern s32 gGameMode;
extern s16 gCurrentPauseMenuOption;
extern s32 gScreen;
extern s32 gLapCount;
extern s32 gCameraIndexP1;
extern s32 gCameraIndexP2;
extern Camera gCameras[];
extern s32 gHudRedR;
extern s32 gHudRedG;
extern s32 gHudRedB;
extern u8 drake_lake_scroll[];
extern Gfx segment1_dl_14438[];
extern u8 segment1_tex_16A38_0[];
extern u8 segment1_tex_16A38_1[];
extern Gfx segment1_dl_18AA8[];
extern Gfx segment1_dl_18D58[];
extern u8 buoy_picture_0[][0x1000];
extern Gfx segment1_dl_29BE0[];
extern Gfx segment1_dl_29C88[];
extern Gfx segment1_dl_2AD90[];
extern Gfx segment1_dl_2AE38[];
extern Gfx segment1_dl_2CB78[];
extern Gfx segment1_dl_2CC58[];
extern Gfx segment1_dl_2CC70[];
extern Gfx segment1_dl_2CCE8[];
extern Gfx segment1_dl_2CD00[];
extern Gfx segment1_dl_2CD78[];
extern Gfx segment1_dl_2CD90[];
extern Gfx segment1_dl_2CE08[];
extern Gfx segment1_dl_2CE20[];
extern Gfx segment1_dl_2CF10[];
extern Gfx segment1_dl_2CF28[];
extern Mtx gIdentityMtxSeg;
extern s32 gAllFrames;
extern Mtx gObjectMatrices[];
extern Gfx *gLitList;
extern Gfx *gLitCutoutList;
extern Gfx *gUnlitList;
extern Gfx *gUnlitCutoutList;
extern Gfx *gNoFogList;
extern Gfx *gNoFogTranslucentList;
extern Environment gEnvs[];
extern s32 gDifficulty;
extern Gfx kind9_0_dl_5870[];
extern Gfx kind9_1_dl_58D0[];
extern Gfx kind9_2_dl_5A50[];
extern Gfx kind9_0_dl_5AD8[];
extern Gfx kind9_1_dl_5BC8[];
extern Gfx kind9_2_dl_5D58[];
extern Gfx course_dolphin_park_dl_2B640[];
extern u8 twilight_city_scroll_0[];
extern Gfx course_shared_port_blue_dl_10DF0[];
extern Gfx course_shared_port_blue_dl_10ED0[];
extern u8 twilight_city_scroll_1[];
extern u8 twilight_city_frame_0[];

/* the file's uninitialised data, 0x801AEE20 to 0x801C0CCF: laid out in the order of definition.
   Course_Load (main/2C670) fills most of the course's lists. */
Buoy gBuoys[64];
Buoy gAltBuoys[64];
Buoy gAltBuoys2[64];
s32 gBuoyCount;
s32 gAltBuoyCount;
s32 gAltBuoyCount2;
s32 gFinishBuoy;                                    /* index of the BUOY_FINISH */
s32 D_801BB130;                                     /* index of the BUOY_FINISH_5, 0 if there is none */
s32 gRingCount;
CoursePoint gCoursePoints[256];
s32 gCoursePointCount;
CourseObj gCourseObjects[64];
s32 gCourseObjectCount;
WaveLine gWaveLines[8];
s32 gWaveLineCount;
WaveTrain gWaveTrains[8];
s32 gWaveTrainCount;
CollisionBox gCollisionBoxes[32];
s32 gCollisionBoxCount;
MistPatch gMistPatches[4];
s16 gBuoyPassHaze[64];                              /* the haze values of what one pass draws */
s16 gPointPassHaze[256];
s16 gBuoyHaze[64];                                  /* -1 out of sight, else 0 to 255 with the distance */
s16 gPointHaze[256];
s16 gObjectHaze[64];
u8 gBuoyMatrixSlots[64];
u8 gPointMatrixSlots[256];
Environment *gCourseDrawScene;
f32 gMistLastX;
f32 gMistLastZ;
f32 gMistSpacing;
s32 gRankTagFrames[2][4];
s32 gNextRing;                                      /* the ring that would go on with the chain */
s32 gRingChain;                                     /* rings taken in order */
s32 D_801C0CB8;                                     /* only set to 0 */
s32 gCityTextureScroll;
s32 gCityTextureFrame;
s32 gCityTextureTimer;

void Buoy_BuildPalettes(void);
void Course_CheckRings(void);
void Buoy_DrawNextArrows(Gfx **gfxPtr);
void Course_DrawRankTags(Gfx **gfxPtr);
void Course_DrawMist(Gfx **gfxPtr);

/* .data, 0x800D4B10-0x800D546F */
s32 D_800D4B10 = 0;                                 /* nothing reads this word or the next */
s32 D_800D4B14 = 0;
u16 gBuoyPalettes[4][0x100] = { 0 };                   /* four palettes, made by Buoy_BuildPalettes */
u8 gBuoyPaletteColors[7][3] = {                             /* a colour for each palette; nothing reads the last three */
    { 0xFF, 0xE6, 0x00 },
    { 0x00, 0xDC, 0x00 },
    { 0x93, 0x41, 0xDB },
    { 0xE3, 0x1A, 0x8A },
    { 0xD2, 0xC1, 0xA7 },
    { 0x96, 0x00, 0xF0 },
    { 0x78, 0xA0, 0xFF },
};
Area gNoMistAreas[12] = {                    /* the record whose first two members are equal ends it */
    { -3900.0f, 3850.0f, -3000.0f, 4000.0f },
    { -7000.0f, 6000.0f, -8000.0f, -4200.0f },
    { 4900.0f, 7900.0f, -8000.0f, 7000.0f },
    { -7300.0f, -4500.0f, -4400.0f, 4000.0f },
    { -3650.0f, -2300.0f, -3500.0f, -3000.0f },
    { 2300.0f, 3800.0f, -3500.0f, -3000.0f },
    { 2400.0f, 6000.0f, 3200.0f, 5800.0f },
    { -2600.0f, -400.0f, 3400.0f, 4400.0f },
    { -7000.0f, -3400.0f, 2650.0f, 6000.0f },
    { -5000.0f, -4100.0f, -4400.0f, -3600.0f },
    { -7000.0f, 6000.0f, 5500.0f, 9500.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
u32 D_800D53F0[6] = { 0x0E0098E8, 0x0E0099B0, 0x0E009A68, 0x0E009B40, 0x0E009BF8, 0 }; /* nothing reads it */
f32 gAwardPlaces[4][3] = {                          /* at the award ceremony: rank 1 to 3, the rest */
    { 2755.0f, 60.0f, 1000.0f },
    { 2755.0f, 50.0f, 1030.0f },
    { 2755.0f, 50.0f, 970.0f },
    { 3497.0f, -127.0f, 17.0f },
};
s32 gStartRotation = 0;                             /* nothing sets it: moves each rider on by so many of the places BUOY_START_1 to 4 */
s32 gBuoyPalettesNeeded = 1;
s32 gDrawCourseModel = 1;
s32 gDrawPathBuoys = 0;                             /* nothing sets it: show the places computer riders steer for */
s32 gDrawHiddenBuoys = 0;                           /* nothing sets it: show the buoys that are not drawn */
s32 D_800D544C = 0;                                 /* nothing reads it */
s32 D_800D5450 = 0;
s32 gRingShine = 0;                                 /* see Course_DrawRings */
s32 D_800D5458 = -1;                                /* nothing reads this word or the five after it */
s32 D_800D545C = 0;
s32 D_800D5460 = 1;
s32 D_800D5464 = 1;
s32 D_800D5468 = 1;
s32 D_800D546C = 3;

/* Four copies of the red buoy's palette in the colours of gBuoyPaletteColors: yellow for the other buoys,
   green for the ones only gDrawHiddenBuoys shows, purple and pink for the course points. */
void Buoy_BuildPalettes(void) {
    s32 i;
    s32 j;
    u16 *palette;
    s32 red;
    s32 green;
    s32 blue;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s32 newR;
    s32 newG;
    s32 newB;

    palette = Segment_ToPointer(buoy_palette);
    for (i = 0; i < 4; i++) {
        red = gBuoyPaletteColors[i][0];
        green = gBuoyPaletteColors[i][1];
        blue = gBuoyPaletteColors[i][2];
        for (j = 0; j < 0x100; j++) {
            r = palette[j] >> 11;
            g = (palette[j] >> 6) & 0x1F;
            b = (palette[j] >> 1) & 0x1F;
            a = palette[j] & 1;
            newR = r * red / 255 + g * (255 - red) / 255;
            newG = r * green / 255 + g * (255 - green) / 255;
            newB = r * blue / 255 + b * (255 - blue) / 255;
            gBuoyPalettes[i][j] = (newR << 11) + (newG << 6) + (newB << 1) + a;
        }
    }
}

/* Stunt mode: has the rider gone through a ring? The rider has to be within 32 units of its plane and 112
   of its centre. Rings taken in the order of their numbers make a chain, which raises the points and the
   sound. A ring that was taken counts the frames since. */
void Course_CheckRings(void) {
    Craft *player;
    RaceRider *progress;
    s32 i;
    s32 *expected;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    player = &gCrafts[gPlayer1Craft];
    progress = &gRaceRiders[gPlayer1Craft];
    if (progress->finished != 0 || progress->retired != 0) {
        return;
    }
    x = player->posX;
    y = player->posY + 8.0f;
    z = player->posZ;
    for (i = 0; i < gCourseObjectCount; i++) {
        if (gCourseObjects[i].type != OBJ_RING) {
            continue;
        }
        if (gCourseObjects[i].isHit != 0) {
            if (gCourseObjects[i].hitFrames < 0xFF) {
                gCourseObjects[i].hitFrames++;
            }
        } else {
            dx = x - gCourseObjects[i].posX;
            dy = y - gCourseObjects[i].posY;
            dz = z - gCourseObjects[i].posZ;
            dist = dz * gCourseObjects[i].dirZ + gCourseObjects[i].dirX * dx;
            if (!(dist >= 0.0f)) {
                dist = -dist;
            }
            if (dist > 32.0f) {
                continue;
            }
            dist = dz * gCourseObjects[i].sideZ + gCourseObjects[i].sideX * dx;
            if (sqrtf(dist * dist + dy * dy) < 112.0f) {
                expected = &gNextRing;
                gCourseObjects[i].isHit = 1;
                if (gNextRing == gCourseObjects[i].ringNumber) {
                    gNextRing++;
                    gRingChain++;
                } else {
                    *expected = gCourseObjects[i].ringNumber + 1;
                    gRingChain = 1;
                }
                gRingsPassed++;
                Popup_AddScore(3, (gRingChain - 1) * gRingStreakPoints + gRingPoints, 0);
                Audio_PlayRing(gRingChain);
            }
        }
    }
}

/* no patches of mist; the first one comes once the camera has moved 700 units */
void Course_InitMist(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gMistPatches[i].isActive = 0;
    }
    gMistLastX = gCameras[gCameraIndexP1].eyeX;
    gMistLastZ = gCameras[gCameraIndexP1].eyeZ;
    gMistSpacing = 700.0f;
}

/* Set up the course for a race: lists, objects, mist, rings and the scrolling textures. The loop over the two
   frames prepares the colours of two rectangles whose use is not known. */
void Course_Init(s32 unused) {
    s32 frame;
    s32 n;
    s32 k;
    s32 corner;
    Vtx *vtx;

    if (gBuoyPalettesNeeded != 0) {
        gBuoyPalettesNeeded = 0;
        Buoy_BuildPalettes();
    }
    Course_Setup();
    for (frame = 0; frame < 2; frame++) {
        for (n = 0; n < 2; n++) {
            vtx = gScratchPools[frame].unk5140[n];
            for (k = 0; k < 4; k++) {
                vtx->v.flag = 0;
                corner = k % 4;
                if (corner == 0 || corner == 3) {
                    vtx->v.cn[0] = 0xC0;
                    vtx->v.cn[1] = 0xC0;
                    vtx->v.cn[2] = 0x20;
                } else {
                    vtx->v.cn[0] = 0x20;
                    vtx->v.cn[1] = 0xC0;
                    vtx->v.cn[2] = 0x20;
                }
                vtx->v.cn[3] = 0xFF;
                vtx++;
            }
        }
    }
    Course_InitMist();
    Ice_Init();
    gNextRing = gRingChain = 0;
    for (k = 0; k < 2; k++) {
        for (n = 0; n < gRiders; n++) {
            gRankTagFrames[k][n] = 0xFF;
        }
    }
    D_801C0CB8 = gCityTextureScroll = gCityTextureFrame = gCityTextureTimer = 0;
    if (gCourseID == SUNSET_BAY) {
        gRingShine = 0;
    } else if (gCourseID == DRAKE_LAKE) {
        gRingShine = 2;
    } else {
        gRingShine = 1;
    }
}

/* Where a rider starts, and which way it looks. Before a race (gScreen is 8) these are the buoys of the
   types BUOY_START_1 to 4, or a grid in front of the line in Sunny Beach; at the award ceremony
   (gScreen is 21) the places of gAwardPlaces by final rank; in a race a grid 512 units before the finish
   line, 1024 in Dolphin Park, in rows 80 units apart. toSide is to the left of the line's middle and along is
   in the direction of the race. */
void Course_GetStartMatrix(s32 rider, Mtx *out) {
    Buoy *buoy;
    s32 i;
    s32 rank;
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 dirX;
    f32 dirZ;
    f32 toSide;
    f32 along;
    f32 mtx[4][4];
    Buoy *list;

    if (gScreen == 8) {
        if (gCourseID == SUNNY_BEACH) {
            rank = gRiders - rider - 1;
            toSide = 64.0f - (rank & 1) * 128.0f + 52.0f;
            if (rank >= 2) {
                toSide -= 32.0f;
            }
            along = -512.0f + (gRiders - rank - 1) * 80.0f;
            x = gBuoys[gFinishBuoy].posX + toSide * gBuoys[gFinishBuoy].sideX + along * gBuoys[gFinishBuoy].dirX;
            z = gBuoys[gFinishBuoy].posZ + toSide * gBuoys[gFinishBuoy].sideZ + along * gBuoys[gFinishBuoy].dirZ;
            Mtx_FromVectors(out, mtx, gBuoys[gFinishBuoy].dirX, 0.0f, gBuoys[gFinishBuoy].dirZ, 0.0f, 1.0f, 0.0f, x, 0.0f, z);
        } else {
            type = -1;
            rank = rider + gStartRotation;
            rank &= 3;
            if (rank == 0) {
                type = BUOY_START_1;
            } else if (rank == 1) {
                type = BUOY_START_2;
            } else if (rank == 2) {
                type = BUOY_START_3;
            } else if (rank == 3) {
                type = BUOY_START_4;
            }
            for (i = 0; i < gBuoyCount; i++) {
                if (gBuoys[i].type == type) {
                    break;
                }
            }
            if (i >= gBuoyCount) {
                i = rank;
            }
            Mtx_FromVectors(out, mtx, gBuoys[i].dirX, 0.0f, gBuoys[i].dirZ, 0.0f, 1.0f, 0.0f, gBuoys[i].posX, 0.0f, gBuoys[i].posZ);
        }
    } else if (gScreen == 21) {
        rank = gRaceRiders[rider].championshipRank;
        if (rank < 3) {
            dirX = 1.0f;
            dirZ = 0.0f;
            i = 0;
        } else {
            dirX = 1;
            dirZ = -1.0f;
            i = 3;
        }
        x = gAwardPlaces[i][0] - 8.0f;
        y = gAwardPlaces[i][1];
        z = gAwardPlaces[i][2];
        Mtx_FromVectors(out, mtx, dirX, 0.0f, dirZ, 0.0f, 1.0f, 0.0f, x, y, z);
    } else {
        if (gRiders == 1) {
            along = -512.0f;
            toSide = 0.0f;
            if (gGameMode != 11 && gCourseID == DOLPHIN_PARK) {
                along -= 512.0f;
            }
        } else if (gRiders == 2) {
            if (rider == gPlayer1Craft) {
                toSide = 48.0f;
                along = -512.0f;
            } else {
                toSide = -48.0f;
                along = -512.0f;
            }
            toSide += 52.0f;
            if (gCourseID == DOLPHIN_PARK) {
                along -= 512.0f + rider * 96.0f;
            }
        } else if (gScreen == 0) {
            toSide = 64.0f - (rider & 1) * 128.0f + 52.0f;
            along = -512.0f + (gRiders - rider) * 80.0f;
        } else if (gGameMode == 4) {
            rank = gRiderPositions[rider];
            if (gGateOpenSide == 0) {
                toSide = 64.0f - (rank & 1) * 128.0f + 52.0f;
                if (rank >= 2) {
                    toSide -= 32.0f;
                }
            } else {
                toSide = -64.0f + (rank & 1) * 128.0f - 52.0f;
                if (rank >= 2) {
                    toSide += 32.0f;
                }
            }
            along = -512.0f + (gRiders - rank - 1) * 80.0f;
        } else {
            toSide = 64.0f - (rider & 1) * 128.0f + 52.0f;
            along = -512.0f + rider * 80.0f;
        }
        if (gCourseID == COURSE_RIDER_SELECT && rider == gPlayer2Craft) {
            list = gAltBuoys;
        } else {
            list = gBuoys;
        }
        x = list[gFinishBuoy].posX + toSide * list[gFinishBuoy].sideX + along * list[gFinishBuoy].dirX;
        z = list[gFinishBuoy].posZ + toSide * list[gFinishBuoy].sideZ + along * list[gFinishBuoy].dirZ;
        Mtx_FromVectors(out, mtx, list[gFinishBuoy].dirX, 0.0f, list[gFinishBuoy].dirZ, 0.0f, 1.0f, 0.0f, x, 0.0f, z);
    }
}

/* The arrows above the next two buoys the rider has to pass: red for a red buoy, yellow for a yellow one. The
   nearer arrow blinks and keeps its size on the screen beyond 3000 units; there is none past the finish line
   of the last lap. */
void Buoy_DrawNextArrows(Gfx **gfxPtr) {
    s32 current;
    s32 count;
    s32 pad3;
    s32 pad1;
    s32 lastNext;
    s32 last;
    s32 next;
    u8 *image;
    u8 *image2;
    f32 dist;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 upX;
    f32 upY;
    f32 upZ;
    Camera *view;
    RaceRider *progress;
    s32 pad2;
    Gfx *gfx;
    f32 mtx[4][4];

    gfx = *gfxPtr;
    if (gViewIndex == 0) {
        view = &gCameras[gCameraIndexP1];
        progress = &gRaceRiders[gPlayer1Craft];
    } else {
        view = &gCameras[gCameraIndexP2];
        progress = &gRaceRiders[gPlayer2Craft];
    }
    if (progress->finished != 0) {
        return;
    }
    if (progress->progressLap != progress->lapCount) {
        return;
    }
    if (gFinishBuoy == progress->nextBuoy && progress->passArmed == 0) {
        return;
    }
    lastNext = 0;
    last = 0;
    current = progress->nextBuoy;
    if (progress->lapCount >= gLapCount && current == gFinishBuoy) {
        last = 1;
    }
    count = gBuoyCount;
    while ((gBuoys[current].isGate != 0 || gBuoys[current].isActive == 0) && --count > 0) {
        if (progress->lapCount >= gLapCount && current == gFinishBuoy) {
            lastNext = 1;
            last = 1;
        }
        current = gBuoys[current].next;
    }
    next = gBuoys[current].next;
    if (progress->lapCount >= gLapCount && next == gFinishBuoy) {
        lastNext = 1;
    }
    count = gBuoyCount;
    while ((gBuoys[next].isGate != 0 || gBuoys[next].isActive == 0) && --count > 0) {
        if (progress->lapCount >= gLapCount && next == gFinishBuoy) {
            lastNext = 1;
        }
        next = gBuoys[next].next;
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetCombineLERP(gfx++, TEXEL1, TEXEL0, PRIMITIVE, TEXEL0, TEXEL1, TEXEL0, PRIMITIVE, TEXEL0, ENVIRONMENT, COMBINED, ENV_ALPHA, COMBINED, 0, 0, 0, COMBINED);
    gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2);
    if (gScreen == 1 && gBuoys[current].isGate == 0 && gBuoys[current].isActive != 0 && last == 0) {
        switch (gBuoys[current].type) {
        case BUOY_RED:
            image = segment1_tex_15A28;
            image2 = segment1_tex_16230;
            break;
        case BUOY_YELLOW:
            image = segment1_tex_14A18;
            image2 = segment1_tex_15220;
            break;
        default:
            image = segment1_tex_15A28;
            image2 = segment1_tex_16230;
            break;
        }
        x = gBuoys[current].posX;
        y = gBuoys[current].posY + 128.0f;
        z = gBuoys[current].posZ;
        dx = view->eyeX - x;
        dy = view->eyeY - y;
        dz = view->eyeZ - z;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist > 3000.0f) {
            scale = dist / 3000.0f;
        } else {
            scale = 1.0f;
        }
        if (dx != 0.0f || dz != 0.0f) {
            upY = 1.0f;
            upZ = 0.0f;
        } else {
            upY = 0.0f;
            upZ = 1.0f;
        }
        Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, dx, dy, dz, 0.0f, upY, upZ, x, y, z);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gScratchMtxCount++;
        Math_MtxScale(&gScratchPool->unk4140[gScratchMtxCount], scale, scale, scale);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        gScratchMtxCount++;
        gDPPipeSync(gfx++);
        gDPLoadTextureBlock(gfx++, image, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPLoadMultiBlock(gfx++, image2, 0x100, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        count = gUnpausedFrames & 3;
        if (count == 3) {
            count = 1;
        }
        count *= 127;
        gDPSetPrimColor(gfx++, 0, 0, count, count, count, count);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, 0);
        gSPDisplayList(gfx++, segment1_dl_2CE78);
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gfx++, ENVIRONMENT, TEXEL0, ENV_ALPHA, TEXEL0, 0, 0, 0, TEXEL0, ENVIRONMENT, TEXEL0, ENV_ALPHA, TEXEL0, 0, 0, 0, TEXEL0);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
    if (gScreen == 1 && gBuoys[next].isGate == 0 && (count = gBuoyHaze[next]) >= 0 && lastNext == 0) {
        switch (gBuoys[next].type) {
        default:
            image = segment1_tex_15A28;
            break;
        case BUOY_RED:
            image = segment1_tex_15A28;
            break;
        case BUOY_YELLOW:
            image = segment1_tex_14A18;
            break;
        }
        x = gBuoys[next].posX;
        y = gBuoys[next].posY + 128.0f;
        z = gBuoys[next].posZ;
        dx = view->eyeX - x;
        dy = view->eyeY - y;
        dz = view->eyeZ - z;
        if (dx != 0.0f || dz != 0.0f) {
            upY = 1.0f;
            upZ = 0.0f;
        } else {
            upZ = 1.0f;
            upY = 0.0f;
        }
        Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, dx, dy, dz, 0.0f, upY, upZ, x, y, z);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gScratchMtxCount++;
        gDPPipeSync(gfx++);
        gDPLoadTextureBlock(gfx++, image, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, 0);
        gSPDisplayList(gfx++, segment1_dl_2CE78);
    }
    *gfxPtr = gfx;
}

/* The rank ("1st" to "4th") above the opponents that are ahead of the viewer. It shows for the first 30 frames
   after an opponent came into sight within 4096 units, and not nearer than 1024. */
void Course_DrawRankTags(Gfx **gfxPtr) {
    Gfx *gfx;
    Camera *view;
    s32 viewer;
    s32 visible[4];
    s32 i;
    f32 dist;
    f32 pad1;
    f32 pad2;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 lookX;
    f32 lookY;
    f32 lookZ;
    f32 upX;
    f32 upY;
    f32 upZ;
    f32 toX;
    f32 toY;
    f32 toZ;
    f32 mtx[4][4];

    gfx = *gfxPtr;
    if (gViewIndex == 0) {
        view = &gCameras[gCameraIndexP1];
        viewer = gPlayer1Craft;
    } else {
        view = &gCameras[gCameraIndexP2];
        viewer = gPlayer2Craft;
    }
    lookX = -view->forwardX;
    lookY = -view->forwardY;
    lookZ = -view->forwardZ;
    if (lookX != 0.0f || lookZ != 0.0f) {
        upY = 1.0f;
        upZ = 0.0f;
    } else {
        upY = 0.0f;
        upZ = 1.0f;
    }
    for (i = 0; i < gRiders; i++) {
        visible[i] = 0;
        if (gViewIndex == 0 && i == gPlayer1Craft) {
            continue;
        }
        x = gCrafts[i].posX - view->eyeX;
        z = gCrafts[i].posZ - view->eyeZ;
        dist = sqrtf(x * x + z * z);
        if (dist > 0.0f) {
            x /= dist;
            z /= dist;
        }
        if (dist < 4096.0f && view->levelForwardX * x + z * view->levelForwardZ > 0.7f) {
            visible[i] = 1;
        }
        if (visible[i] != 0) {
            if (gRankTagFrames[gViewIndex][i] < 255 && gCurrentPauseMenuOption == -1) {
                gRankTagFrames[gViewIndex][i]++;
            }
        } else {
            gRankTagFrames[gViewIndex][i] = 0;
        }
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gfx++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    for (i = 0; i < gRiders; i++) {
        if (i == viewer) {
            continue;
        }
        if (gRankTagFrames[gViewIndex][i] >= 30) {
            continue;
        }
        if (visible[i] == 0) {
            continue;
        }
        if (gRaceRiders[viewer].racePosition < gRaceRiders[i].racePosition) {
            continue;
        }
        if (gRaceRiders[i].finished != 0) {
            continue;
        }
        x = gCrafts[i].posX;
        y = gCrafts[i].posY;
        z = gCrafts[i].posZ;
        toX = view->eyeX - x;
        toY = view->eyeY - y;
        toZ = view->eyeZ - z;
        dist = sqrtf(toX * toX + toY * toY + toZ * toZ);
        if (dist < 1024.0f) {
            gRankTagFrames[gViewIndex][i] = 255;
            continue;
        }
        Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, lookX, lookY, lookZ, 0.0f, upY, upZ, x, y + 56.0f + dist * 0.03125f, z);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gScratchMtxCount++;
        scale = dist * 0.0078125f;
        Math_MtxScale(&gScratchPool->unk4140[gScratchMtxCount], scale, scale, scale);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        gScratchMtxCount++;
        gDPLoadTextureBlock(gfx++, marker_place_0[gRaceRiders[i].racePosition], G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetEnvColor(gfx++, gHudRedR, gHudRedG, gHudRedB, 255);
        gSPDisplayList(gfx++, segment1_dl_149A0);
    }
    *gfxPtr = gfx;
}

/* Drake Lake: up to four patches of mist on the water. A new one appears 2024 units ahead each time the
   camera has moved 500 to 1000 units, unless that place is in gNoMistAreas; it goes once it is behind the
   camera. None are added after gLakeFogLifting is set. */
void Course_DrawMist(Gfx **gfxPtr) {
    Gfx *gfx;
    Camera *view;
    s32 i;
    s32 j;
    s32 blocked;
    f32 dist;
    f32 lookX;
    f32 lookZ;
    f32 pad1;
    f32 lookY;
    f32 pad2;
    f32 upX;
    f32 upY;
    f32 upZ;
    f32 sideX;
    f32 pad3;
    f32 pad4;
    f32 sideZ;
    f32 dx;
    f32 dz;
    f32 offset;
    f32 mtx[4][4];

    gfx = *gfxPtr;
    view = &gCameras[gCameraIndexP1];
    lookX = view->forwardX;
    lookZ = view->forwardZ;
    dist = sqrtf(lookX * lookX + lookZ * lookZ);
    if (dist > 0.0f) {
        lookX /= dist;
        lookZ /= dist;
    }
    sideX = lookZ;
    sideZ = -lookX;
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gfx++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    gDPLoadTextureBlock(gfx++, &drake_lake_scroll[(gUnpausedFrames & 0x1F) * 32], G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    lookY = 0.0f;
    if (lookX != 0.0f || lookZ != 0.0f) {
        upY = 1.0f;
        upZ = 0.0f;
    } else {
        upY = 0.0f;
        upZ = 1.0f;
        lookY = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        if (gMistPatches[i].isActive == 0) {
            if (gLakeFogLifting != 0) {
                continue;
            }
            dx = gMistLastX - view->eyeX;
            dz = gMistLastZ - view->eyeZ;
            dist = sqrtf(dx * dx + dz * dz);
            if (!(gMistSpacing < dist)) {
                continue;
            }
            gMistLastX = view->eyeX;
            gMistLastZ = view->eyeZ;
            gMistSpacing = Math_RandomF32(500.0f) + 500.0f;
            gMistPatches[i].isActive = 1;
            offset = Math_RandomF32(1024.0f) - 512.0f;
            gMistPatches[i].posX = view->eyeX + lookX * 2024.0f + offset * sideX;
            gMistPatches[i].posY = -64.0f;
            gMistPatches[i].posZ = view->eyeZ + lookZ * 2024.0f + offset * sideZ;
            blocked = 0;
            for (j = 0; gNoMistAreas[j].minX != gNoMistAreas[j].maxX; j++) {
                pad1 = gNoMistAreas[j].minX;
                if (gNoMistAreas[j].minX <= gMistPatches[i].posX && gMistPatches[i].posX <= gNoMistAreas[j].maxX && gNoMistAreas[j].minZ <= gMistPatches[i].posZ && gMistPatches[i].posZ <= gNoMistAreas[j].maxZ) {
                    blocked = 1;
                    break;
                }
            }
            if (blocked != 0) {
                gMistPatches[i].isActive = 0;
                continue;
            }
        } else {
            dx = gMistPatches[i].posX - view->eyeX;
            dz = gMistPatches[i].posZ - view->eyeZ;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist > 0.0f) {
                dx /= dist;
                dz /= dist;
            }
            if (dx * lookX + dz * lookZ < -0.3f) {
                gMistPatches[i].isActive = 0;
                continue;
            }
        }
        Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, lookX, lookY, lookZ, 0.0f, upY, upZ, gMistPatches[i].posX, gMistPatches[i].posY, gMistPatches[i].posZ);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gScratchMtxCount++;
        gSPDisplayList(gfx++, segment1_dl_145F0);
    }
    *gfxPtr = gfx;
}

/* Twilight City: the lamp under each buoy, at the place it is moored */
void Buoy_DrawLamps(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 i;

    gfx = *gfxPtr;
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoyHaze[i] < 0) {
            continue;
        }
        if (gBuoys[i].isGate != 0 || gBuoys[i].isActive == 0) {
            continue;
        }
        Math_MtxTranslate(&gScratchPool->unk4140[gScratchMtxCount], gBuoys[i].homeX, 0.0f, gBuoys[i].homeZ);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gScratchMtxCount++;
        if (gBuoys[i].type == BUOY_RED) {
            gSPDisplayList(gfx++, segment1_dl_2C828);
        } else {
            gSPDisplayList(gfx++, segment1_dl_2BFD8);
        }
    }
    *gfxPtr = gfx;
}

/* Twilight City: the light that shines up from the lamps */
void Buoy_DrawLampBeams(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 i;

    gfx = *gfxPtr;
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGBDECALA, G_CC_MODULATERGBDECALA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoyHaze[i] < 0) {
            continue;
        }
        if (gBuoys[i].isGate != 0 || gBuoys[i].isActive == 0) {
            continue;
        }
        Math_MtxTranslate(&gScratchPool->unk4140[gScratchMtxCount], gBuoys[i].homeX, 0.0f, gBuoys[i].homeZ);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gScratchMtxCount++;
        if (gBuoys[i].type == BUOY_RED) {
            gSPDisplayList(gfx++, segment1_dl_2C798);
        } else {
            gSPDisplayList(gfx++, segment1_dl_2BF48);
        }
    }
    *gfxPtr = gfx;
}

/* the objects that are a picture turned to the camera: reeds and spectators */
void Course_DrawBillboards(Gfx **gfxPtr) {
    Gfx *gfx;
    Camera *view;
    s32 i;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 upX;
    f32 upY;
    f32 mtx[4][4];
    f32 upZ;

    gfx = *gfxPtr;
    if (gViewIndex == 0) {
        view = &gCameras[gCameraIndexP1];
    } else {
        view = &gCameras[gCameraIndexP2];
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG);
    gSPFogPosition(gfx++, gCourseDrawScene->fogNear, gCourseDrawScene->fogFar);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetFogColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gCourseDrawScene->fogA);
    for (i = 0; i < gCourseObjectCount; i++) {
        if (gObjectHaze[i] < 0) {
            continue;
        }
        if (gCourseObjects[i].drawKind == OBJ_DRAW_BILLBOARD) {
            dx = view->eyeX - gCourseObjects[i].posX;
            dy = view->eyeY - gCourseObjects[i].posY;
            dz = view->eyeZ - gCourseObjects[i].posZ;
            if (dx != 0.0f || dz != 0.0f) {
                upY = 1.0f;
                upZ = 0.0f;
            } else {
                upY = 0.0f;
                upZ = 1.0f;
            }
            Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, dx, dy, dz, 0.0f, upY, upZ, gCourseObjects[i].posX, gCourseObjects[i].posY, gCourseObjects[i].posZ);
            gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gScratchMtxCount++;
            gSPSetGeometryMode(gfx++, G_CULL_BACK);
            if (gCourseObjects[i].solidList != 0) {
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
                gSPDisplayList(gfx++, gCourseObjects[i].solidList);
            }
            gSPClearGeometryMode(gfx++, G_CULL_BACK);
            if (gCourseObjects[i].cutoutList != 0) {
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                gSPDisplayList(gfx++, gCourseObjects[i].cutoutList);
            }
        }
    }
    *gfxPtr = gfx;
}

/* The rings of the stunt mode, with a shine that depends on the direction to the camera. gRingShine selects
   it: 0 a highlight of the light, 1 and 2 a mirrored picture. A ring that was taken shrinks away in the
   frames 8 to 16. */
void Course_DrawRings(Gfx **gfxPtr) {
    Gfx *gfx;
    Camera *view;
    CourseObj *object;
    s32 i;
    f32 scale;

    gfx = *gfxPtr;
    view = &gCameras[gCameraIndexP1];
    if (gRingShine == 0) {
        guLookAtHilite(&gScratchPool->unk4100, &gScratchPool->unkB2C0, &gScratchPool->unkB2E0, view->eyeX, view->eyeY, view->eyeZ, view->atX, view->atY, view->atZ, view->upX, view->upY, view->upZ, gCourseDrawScene->lightX, gCourseDrawScene->lightY, gCourseDrawScene->lightZ, 1.0f, 0.0f, 0.0f, 32, 32);
    } else {
        guLookAtReflect(&gScratchPool->unk4100, &gScratchPool->unkB2C0, view->eyeX, view->eyeY, view->eyeZ, view->atX, view->atY, view->atZ, view->upX, view->upY, view->upZ);
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN);
    gSPSetLights1(gfx++, gEnvFrameSeg.unk35D0[gViewIndex]);
    gSPLookAt(gfx++, &gScratchPoolSeg.unkB2C0);
    gSPTexture(gfx++, 0x7C0, 0x7C0, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    if (gRingShine == 0) {
        gSPTexture(gfx++, 0x7C0, 0x7C0, 0, G_TX_RENDERTILE, G_ON);
        gDPSetEnvColor(gfx++, 255, 255, 200, 255);
        gDPLoadMultiBlock(gfx++, segment1_tex_1ED68, 0, 1, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetHilite1Tile(gfx++, 1, &gScratchPool->unkB2E0, 32, 32);
        gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, SHADE, ENVIRONMENT, COMBINED, TEXEL0_ALPHA, COMBINED, 0, 0, 0, SHADE);
    } else if (gRingShine == 1) {
        gSPTexture(gfx++, 0xF80, 0xF80, 0, G_TX_RENDERTILE, G_ON);
        gDPSetEnvColor(gfx++, 255, 255, 255, 96);
        gDPLoadMultiBlock(gfx++, stunt_802E1F0, 0, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, COMBINED, ENV_ALPHA, COMBINED, 0, 0, 0, SHADE);
    } else {
        gSPTexture(gfx++, 0xF80, 0xF80, 0, G_TX_RENDERTILE, G_ON);
        gDPSetEnvColor(gfx++, 255, 255, 255, 96);
        gDPLoadMultiBlock(gfx++, stunt_802E9F8, 0, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, COMBINED, ENV_ALPHA, COMBINED, 0, 0, 0, SHADE);
    }
    gSPFogPosition(gfx++, gCourseDrawScene->fogNear, gCourseDrawScene->fogFar);
    gDPSetFogColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gCourseDrawScene->fogA);
    for (i = 0; i < gCourseObjectCount; i++) {
        if (gObjectHaze[i] < 0) {
            continue;
        }
        object = &gCourseObjects[i];
        if (object->drawKind == OBJ_DRAW_RING) {
            if (object->hitFrames >= 16) {
                continue;
            }
            Math_MtxFToMtx(object->mtx, &gScratchPool->unk4140[gScratchMtxCount]);
            gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gScratchMtxCount++;
            if (object->isHit != 0) {
                if (object->hitFrames >= 8) {
                    scale = 1.0f - (object->hitFrames - 8) * 0.125f;
                } else {
                    scale = 1.0f;
                }
                Math_MtxScale(&gScratchPool->unk4140[gScratchMtxCount], scale, scale, scale);
                gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
                gScratchMtxCount++;
            }
            gSPSetGeometryMode(gfx++, G_CULL_BACK);
            if (object->solidList != 0) {
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
                gSPDisplayList(gfx++, object->solidList);
            }
        }
    }
    *gfxPtr = gfx;
}

/* set up a mirrored picture on whatever is drawn next; ovl_A95D0/AF8C0 uses it on its turning models */
void Course_SetupReflection(Gfx **gfxPtr) {
    Gfx *gfx;
    Camera *view;

    gfx = *gfxPtr;
    view = &gCameras[gCameraIndexP1];
    guLookAtReflect(&gScratchPool->unk4100, &gScratchPool->unkB2C0, view->eyeX, view->eyeY, view->eyeZ, view->atX, view->atY, view->atZ, -1.0f, 0.0f, 0.0f);
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, 0x60205);
    gDPPipeSync(gfx++);
    gSPLookAt(gfx++, &gScratchPoolSeg.unkB2C0);
    gSPTexture(gfx++, 0x0F80, 0x26C0, 0, G_TX_RENDERTILE, G_ON);
    gDPLoadTextureBlock(gfx++, segment1_tex_1F170, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    *gfxPtr = gfx;
}

/* does nothing; Course_Draw calls it only if D_800D5450 is set, which nothing does */
void func_8006E01C(s32 arg0) {
}

/* what is drawn on top of the course: mist, ranks and arrows */
void Course_DrawMarkers(Gfx **gfxPtr) {
    s32 pad1[15];
    Gfx *gfx;
    s32 pad2[2];

    gfx = *gfxPtr;
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    if (gPlayers == 1 && gCourseID == DRAKE_LAKE) {
        Course_DrawMist(&gfx);
    }
    if (gScreen == 1 && (gGameMode == 4 || gGameMode == 1)) {
        Course_DrawRankTags(&gfx);
    }
    Buoy_DrawNextArrows(&gfx);
    *gfxPtr = gfx;
}

/* Move the objects that rise, float or spin, and carry their collision boxes along: only the corners, as no
   object with boxes turns. */
void Course_UpdateObjects(void) {
    CourseObj *object;
    CollisionBox *from;
    CollisionBox *to;
    s32 i;
    s32 j;

    for (i = 0; i < gCourseObjectCount; i++) {
        object = &gCourseObjects[i];
        if (object->type == OBJ_ICE && object->isHit != 0) {
            object->drawKind = OBJ_DRAW_NONE;
            if (object->hitFrames < 0xFF) {
                object->hitFrames++;
            }
        }
        if (object->motion == OBJ_STILL) {
            continue;
        }
        if (object->type == OBJ_RAMP) {
        } else if (object->type == OBJ_FORTRESS_GATE) {
            if (gFortressGateRising != 0 && object->posY < 128.0f) {
                object->posY += 6.0f;
            }
        } else if (object->type == OBJ_RING) {
            if (object->ringNumber & 1) {
                object->rotZ += 4.0f;
                if (object->rotZ >= 360.0f) {
                    object->rotZ -= 360.0f;
                }
            } else {
                object->rotZ -= 4.0f;
                if (object->rotZ < 0.0f) {
                    object->rotZ += 360.0f;
                }
            }
        }
        Math_MtxFRotateZXYTranslate((struct S_B66E0_0 *)object->mtx, object->rotX, object->rotY, object->rotZ, object->posX, object->posY, object->posZ);
        if (object->boxCount > 0) {
            to = &gCollisionBoxes[object->firstBox];
            from = object->boxModel;
            for (j = 0; j < object->boxCount; j++, to++, from++) {
                Math_MtxFMulPoint((struct S_B66E0_0 *)object->mtx, from->cornerX, from->cornerY, from->cornerZ, &to->cornerX, &to->cornerY, &to->cornerZ);
            }
        }
    }
}

/* one frame of the course: rings, floating buoys and objects, waves, and the scrolling signs of Twilight City */
void Course_Update(void) {
    s32 i;
    f32 height;
    WaveLine *line;

    Race_Update();
    if (gCurrentPauseMenuOption != -1) {
        return;
    }
    if (gGameMode == 11) {
        Course_CheckRings();
    }
    Race_MoveFloats();
    if (gCourseID == SOUTHERN_ISLAND) {
        for (i = 0; i < gCoursePointCount; i++) {
            if (gCoursePoints[i].type != POINT_HIDDEN_FIXED) {
                gCoursePoints[i].posY = gWaterLevel;
            }
        }
    }
    Course_UpdateObjects();
    Ice_Update();
    for (i = 0; i < gWaveLineCount; i++) {
        line = &gWaveLines[i];
        if (line->moves != 0) {
            height = (f32) (gUnpausedFrames % line->period) / (f32) line->period * 360.0f;
            height = gSinTable[(s32) (height / 360.0f * 4096.0f) & 0xFFF];
        } else {
            height = 1.0f;
        }
        Wave_SetHeightLine(line->height * height, line->x, line->z, line->stepX, line->stepZ, line->pointCount);
    }
    for (i = 0; i < gWaveTrainCount; i++) {
        Wave_RunTrain(&gWaveTrains[i]);
    }
    if (gCourseID == TWILIGHT_CITY) {
        gCityTextureScroll += 4;
        if (gCityTextureScroll >= 0x40) {
            gCityTextureScroll = 0;
        }
        gCityTextureTimer++;
        if (gCityTextureTimer >= 19) {
            gCityTextureTimer = 0;
        }
        if (gCityTextureTimer < 10) {
            gCityTextureFrame = 0;
        } else if (gCityTextureTimer < 12) {
            gCityTextureFrame = 1;
        } else if (gCityTextureTimer < 18) {
            gCityTextureFrame = 2;
        } else {
            gCityTextureFrame = 1;
        }
    }
}

/* Draw the course. First every buoy, course point and object gets a haze value: -1 if it is not in sight, else
   0 to 255 with the distance. The balls are pictures turned to the camera, one of 18 by the angle between
   the camera and the light, in two halves and in the colours of gBuoyPalettes; at most 32 points and 12 buoys get a
   matrix. Then come the gates, the cones that point away from the side to pass, the models of the objects and
   the display lists of the course. */
void Course_Draw(Gfx **gfxPtr) {
    s32 i;
    s32 index;
    s32 count;
    s32 next;
    s32 prev;
    s32 fogNear;
    s32 fogFar;
    s32 pictureNum;
    Camera *view;
    Craft *craft;
    f32 dist;
    f32 maxDist;
    f32 lightAngle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 upX;
    f32 upY;
    f32 upZ;
    Mtx *mtxs;
    s32 haze;
    u8 *image;
    f32 pad1[9];
    f32 moveX;
    f32 moveZ;
    f32 lookX;
    f32 lookZ;
    s32 pad2[4];
    Gfx *gfx;
    Gfx *buoyTopList;
    Gfx *buoyBottomList;
    Gfx *pointTopList;
    Gfx *pointBottomList;
    s32 pad3[2];
    f32 mtx[4][4];
    Buoy *buoy;
    s32 pad4[5];

    gfx = *gfxPtr;
    if (gViewIndex == 0) {
        view = &gCameras[gCameraIndexP1];
        craft = &gCrafts[gPlayer1Craft];
        index = gRaceRiders[gPlayer1Craft].nextBuoy;
    } else {
        view = &gCameras[gCameraIndexP2];
        craft = &gCrafts[gPlayer2Craft];
        index = gRaceRiders[gPlayer2Craft].nextBuoy;
    }
    gCourseDrawScene = &gEnvs[gViewIndex];
    moveX = craft->forwardX;
    moveZ = craft->forwardZ;
    dist = sqrtf(moveX * moveX + moveZ * moveZ);
    if (dist > 0.0f) {
        moveX /= dist;
        moveZ /= dist;
    }
    lookX = view->forwardX;
    lookZ = view->forwardZ;
    dist = sqrtf(lookX * lookX + lookZ * lookZ);
    if (dist > 0.0f) {
        lookX /= dist;
        lookZ /= dist;
    }
    count = gBuoyCount;
    while ((gBuoys[index].isGate != 0 || gBuoys[index].isActive == 0) && --count > 0) {
        index = gBuoys[index].next;
    }
    next = gBuoys[index].next;
    count = gBuoyCount;
    while ((gBuoys[next].isGate != 0 || gBuoys[next].isActive == 0) && --count > 0) {
        next = gBuoys[next].next;
    }
    prev = gBuoys[index].prev;
    count = gBuoyCount;
    while ((gBuoys[prev].isGate != 0 || gBuoys[prev].isActive == 0) && --count > 0) {
        prev = gBuoys[prev].prev;
    }
    fogNear = gCourseDrawScene->fadeNear;
    fogFar = gCourseDrawScene->fadeFar;
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoys[i].use >= BUOY_USE_STEER) {
            if ((gAllFrames & 1) || gDrawPathBuoys == 0) {
                gBuoyHaze[i] = -1;
                continue;
            }
        } else if (gBuoys[i].isActive == 0 && gDrawHiddenBuoys == 0) {
            gBuoyHaze[i] = -1;
            continue;
        }
        dx = gBuoys[i].posX - view->eyeX;
        dz = gBuoys[i].posZ - view->eyeZ;
        dist = sqrtf(dx * dx + dz * dz);
        if (gBuoys[i].isGate == 1) {
            maxDist = fogFar * 2.0f;
        } else {
            maxDist = fogFar;
        }
        if (dist < maxDist) {
            if (dist > 0.0f) {
                dx /= dist;
                dz /= dist;
            }
            if (dx * lookX + dz * lookZ > 0.5f || gBuoys[i].isGate == 1 || gBuoys[i].type == BUOY_ZONE_8 || gBuoys[i].type == BUOY_ZONE_9) {
                if (dist <= fogNear) {
                    gBuoyHaze[i] = 0;
                } else {
                    gBuoyHaze[i] = (dist - fogNear) * 255.0f / (fogFar - fogNear);
                }
                if (gBuoyHaze[i] >= 256) {
                    gBuoyHaze[i] = 255;
                }
            } else {
                gBuoyHaze[i] = -1;
            }
        } else {
            gBuoyHaze[i] = -1;
        }
    }
    count = 0;
    for (i = 0; i < gCoursePointCount; i++, count++) {
        dx = gCoursePoints[i].posX - view->eyeX;
        dz = gCoursePoints[i].posZ - view->eyeZ;
        if (gCoursePoints[i].type == POINT_HIDDEN || gCoursePoints[i].type == POINT_HIDDEN_FIXED) {
            gPointHaze[i] = -1;
        } else {
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < fogFar) {
                if (dist > 0.0f) {
                    dx /= dist;
                    dz /= dist;
                }
                if (dx * lookX + dz * lookZ > 0.5f) {
                    if (dist <= fogNear) {
                        gPointHaze[i] = 0;
                    } else {
                        gPointHaze[i] = (dist - fogNear) * 255.0f / (fogFar - fogNear);
                    }
                } else {
                    gPointHaze[i] = -1;
                }
            } else {
                gPointHaze[i] = -1;
            }
        }
    }
    count = 0;
    for (i = 0; i < gCourseObjectCount; i++, count++) {
        dx = gCourseObjects[i].posX - view->eyeX;
        dz = gCourseObjects[i].posZ - view->eyeZ;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist < fogFar) {
            if (dist > 0.0f) {
                dx /= dist;
                dz /= dist;
            }
            if (dx * lookX + dz * lookZ > 0.0f || gCourseObjects[i].type == OBJ_RAMP || gCourseObjects[i].type == OBJ_FORTRESS_GATE) {
                if (dist <= fogNear) {
                    gObjectHaze[i] = 0;
                } else {
                    gObjectHaze[i] = (dist - fogNear) * 255.0f / (fogFar - fogNear);
                }
            } else {
                gObjectHaze[i] = -1;
            }
        } else {
            gObjectHaze[i] = -1;
        }
    }
    gSPDisplayList(gfx++, segment1_dl_14438);
    gSPDisplayList(gfx++, segment1_dl_2CB78);
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    count = 0;
    for (i = 0; i < gCoursePointCount; i++) {
        if (gPointHaze[i] < 0) {
            continue;
        }
        dx = view->eyeX - gCoursePoints[i].posX;
        dy = view->eyeY - gCoursePoints[i].posY;
        dz = view->eyeZ - gCoursePoints[i].posZ;
        if (dx != 0.0f || dz != 0.0f) {
            upY = 1.0f;
            upZ = 0.0f;
        } else {
            upY = 0.0f;
            upZ = 1.0f;
        }
        Mtx_FromVectors(&gScratchPool->unkA1C0[gViewIndex][count], mtx, dx, dy, dz, 0.0f, upY, upZ, gCoursePoints[i].posX, gCoursePoints[i].posY, gCoursePoints[i].posZ);
        gPointMatrixSlots[i] = count;
        count++;
        if (count >= 32) {
            break;
        }
    }
    count = 0;
    dx = -gCourseDrawScene->lightX;
    dz = -gCourseDrawScene->lightZ;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 0.0f) {
        dx /= dist;
        dz /= dist;
    }
    lightAngle = Math_Acos(lookX * dx + lookZ * dz);
    if (lookX * dz + -(lookZ * dx) > 0.0f) {
        lightAngle = 360.0f - lightAngle;
    }
    pictureNum = lightAngle / 360.0f * 18.0f;
    if (pictureNum < 0) {
        pictureNum = 0;
    }
    if (pictureNum >= 18) {
        pictureNum = 17;
    }
    if (pictureNum < 10) {
        buoyTopList = segment1_dl_2CC58;
        buoyBottomList = segment1_dl_2CC70;
        pointTopList = segment1_dl_2CD78;
        pointBottomList = segment1_dl_2CD90;
    } else {
        pictureNum = 18 - pictureNum;
        buoyTopList = segment1_dl_2CCE8;
        buoyBottomList = segment1_dl_2CD00;
        pointTopList = segment1_dl_2CE08;
        pointBottomList = segment1_dl_2CE20;
    }
    image = buoy_picture_0[pictureNum];
    mtxs = gScratchPoolSeg.unkA1C0[gViewIndex];
    gDPLoadTLUT_pal256(gfx++, OS_K0_TO_PHYSICAL(gBuoyPalettes[2]));
    gDPLoadTextureBlock(gfx++, image, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gCoursePointCount; i++) {
        gPointPassHaze[i] = -1;
        if (gCoursePoints[i].type != POINT_PURPLE) {
            continue;
        }
        haze = gPointHaze[i];
        if (haze < 0) {
            continue;
        }
        gPointPassHaze[i] = haze;
        gSPMatrix(gfx++, &mtxs[gPointMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, haze);
        gSPDisplayList(gfx++, pointTopList);
    }
    gDPLoadTextureBlock(gfx++, image + 0x800, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gCoursePointCount; i++) {
        if (gPointPassHaze[i] < 0) {
            continue;
        }
        gSPMatrix(gfx++, &mtxs[gPointMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gPointPassHaze[i]);
        gSPDisplayList(gfx++, pointBottomList);
    }
    gDPLoadTLUT_pal256(gfx++, OS_K0_TO_PHYSICAL(gBuoyPalettes[3]));
    gDPLoadTextureBlock(gfx++, image, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gCoursePointCount; i++) {
        gPointPassHaze[i] = -1;
        if (gCoursePoints[i].type != POINT_PINK) {
            continue;
        }
        haze = gPointHaze[i];
        if (haze < 0) {
            continue;
        }
        gPointPassHaze[i] = haze;
        gSPMatrix(gfx++, &mtxs[gPointMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, haze);
        gSPDisplayList(gfx++, pointTopList);
    }
    gDPLoadTextureBlock(gfx++, image + 0x800, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gCoursePointCount; i++) {
        if (gPointPassHaze[i] < 0) {
            continue;
        }
        gSPMatrix(gfx++, &mtxs[gPointMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gPointPassHaze[i]);
        gSPDisplayList(gfx++, pointBottomList);
    }
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPLoadTextureBlock(gfx++, segment1_tex_16A38_0, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gCoursePointCount; i++) {
        gPointPassHaze[i] = -1;
        if (gCoursePoints[i].type != POINT_MINE && gCoursePoints[i].type != POINT_MINE_EXPERT) {
            continue;
        }
        haze = gPointHaze[i];
        if (haze < 0) {
            continue;
        }
        gPointPassHaze[i] = haze;
        gSPMatrix(gfx++, &mtxs[gPointMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, haze);
        gSPDisplayList(gfx++, segment1_dl_2CF10);
    }
    gDPLoadTextureBlock(gfx++, segment1_tex_16A38_1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gCoursePointCount; i++) {
        if (gPointPassHaze[i] < 0) {
            continue;
        }
        gSPMatrix(gfx++, &mtxs[gPointMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gPointPassHaze[i]);
        gSPDisplayList(gfx++, segment1_dl_2CF28);
    }
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    buoy = gBuoys;
    for (i = 0; i < gBuoyCount; i++, buoy++) {
        if (gBuoyHaze[i] < 0) {
            continue;
        }
        if (gBuoys[i].isGate == 0) {
            dx = view->eyeX - buoy->posX;
            dy = view->eyeY - buoy->posY;
            dz = view->eyeZ - buoy->posZ;
            if (dx != 0.0f || dz != 0.0f) {
                upY = 1.0f;
                upZ = 0.0f;
            } else {
                upY = 0.0f;
                upZ = 1.0f;
            }
            Mtx_FromVectors(&gScratchPool->unk95C0[gViewIndex][count], mtx, dx, dy, dz, 0.0f, upY, upZ, buoy->posX, buoy->posY, buoy->posZ);
            dx = buoy->coneX - buoy->posX;
            dy = buoy->coneY + gWaterLevel - buoy->posY;
            dz = buoy->coneZ - buoy->posZ;
            if (dx != 0.0f || dz != 0.0f) {
                upY = 1.0f;
                upZ = 0.0f;
            } else {
                upY = 0.0f;
                upZ = 1.0f;
            }
            Mtx_FromVectors(&gScratchPool->unk9BC0[gViewIndex][count], mtx, dx, dy, dz, 0.0f, upY, upZ, buoy->posX, buoy->posY, buoy->posZ);
        } else {
            buoy->posX = (buoy->leftX + buoy->rightX) * 0.5f;
            if (gCourseID != SOUTHERN_ISLAND) {
                buoy->posY = (buoy->leftY + buoy->rightY) * 0.5f;
            } else {
                buoy->posY = 0.0f;
            }
            buoy->posZ = (buoy->leftZ + buoy->rightZ) * 0.5f;
            Mtx_FromVectors(&gScratchPool->unk95C0[gViewIndex][count], mtx, -buoy->dirX, 0.0f, -buoy->dirZ, 0.0f, 1.0f, 0.0f, buoy->posX, buoy->posY, buoy->posZ);
        }
        gBuoyMatrixSlots[i] = count;
        count++;
        if (count >= 12) {
            break;
        }
    }
    mtxs = gScratchPoolSeg.unk95C0[gViewIndex];
    gDPLoadTLUT_pal256(gfx++, buoy_palette);
    gDPLoadTextureBlock(gfx++, image, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gBuoyCount; i++) {
        gBuoyPassHaze[i] = -1;
        haze = gBuoyHaze[i];
        if (haze < 0) {
            continue;
        }
        if (gBuoys[i].type != BUOY_RED) {
            continue;
        }
        if (gBuoys[i].isActive == 0 && gDrawHiddenBuoys == 0) {
            continue;
        }
        gBuoyPassHaze[i] = haze;
        gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, haze);
        gSPDisplayList(gfx++, buoyTopList);
    }
    gDPLoadTextureBlock(gfx++, image + 0x800, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoyPassHaze[i] < 0) {
            continue;
        }
        gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gBuoyPassHaze[i]);
        gSPDisplayList(gfx++, buoyBottomList);
    }
    gDPLoadTLUT_pal256(gfx++, OS_K0_TO_PHYSICAL(gBuoyPalettes[0]));
    gDPLoadTextureBlock(gfx++, image, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gBuoyCount; i++) {
        gBuoyPassHaze[i] = -1;
        haze = gBuoyHaze[i];
        if (haze < 0) {
            continue;
        }
        if (gBuoys[i].type != BUOY_YELLOW) {
            continue;
        }
        if (gBuoys[i].isActive == 0 && gDrawHiddenBuoys == 0) {
            continue;
        }
        gBuoyPassHaze[i] = haze;
        gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, haze);
        gSPDisplayList(gfx++, buoyTopList);
    }
    gDPLoadTextureBlock(gfx++, image + 0x800, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoyPassHaze[i] < 0) {
            continue;
        }
        gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(gfx++);
        gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gBuoyPassHaze[i]);
        gSPDisplayList(gfx++, buoyBottomList);
    }
    if (gDrawHiddenBuoys != 0) {
        gDPLoadTLUT_pal256(gfx++, OS_K0_TO_PHYSICAL(gBuoyPalettes[1]));
        gDPLoadTextureBlock(gfx++, image, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (i = 0; i < gBuoyCount; i++) {
            gBuoyPassHaze[i] = -1;
            haze = gBuoyHaze[i];
            if (haze < 0) {
                continue;
            }
            if (gBuoys[i].type != BUOY_WAYPOINT && gBuoys[i].type != BUOY_WAYPOINT_6 && gBuoys[i].type != BUOY_WAYPOINT_10) {
                continue;
            }
            gBuoyPassHaze[i] = haze;
            gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPPipeSync(gfx++);
            gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, haze);
            gSPDisplayList(gfx++, buoyTopList);
        }
        gDPLoadTextureBlock(gfx++, image + 0x800, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (i = 0; i < gBuoyCount; i++) {
            if (gBuoyPassHaze[i] < 0) {
                continue;
            }
            gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPPipeSync(gfx++);
            gDPSetEnvColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gBuoyPassHaze[i]);
            gSPDisplayList(gfx++, buoyBottomList);
        }
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG | G_LIGHTING);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPSetLights1(gfx++, gEnvFrameSeg.unk35D0[gViewIndex]);
    gSPFogPosition(gfx++, gCourseDrawScene->fogNear, gCourseDrawScene->fogFar);
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGBDECALA, G_CC_PASS2);
    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
    gDPSetFogColor(gfx++, gCourseDrawScene->fogR, gCourseDrawScene->fogG, gCourseDrawScene->fogB, gCourseDrawScene->fogA);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    if (gCourseID != COURSE_RIDER_SELECT) {
        mtxs = gScratchPoolSeg.unk95C0[gViewIndex];
        for (i = 0; i < gBuoyCount; i++) {
            haze = gBuoyHaze[i];
            if (haze < 0) {
                continue;
            }
            if (gBuoys[i].isGate != 1) {
                continue;
            }
            gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
            if (gBuoys[i].type == BUOY_FINISH || gBuoys[i].type == BUOY_FINISH_5) {
                if (gCourseID == DOLPHIN_PARK && gGameMode != 11) {
                    gSPDisplayList(gfx++, course_dolphin_park_dl_2B640);
                } else if (gCourseID == SUNSET_BAY) {
                    gSPDisplayList(gfx++, kind9_1_dl_5BC8);
                    gDPPipeSync(gfx++);
                    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                    gSPDisplayList(gfx++, kind9_1_dl_58D0);
                } else if (gCourseID == SOUTHERN_ISLAND) {
                    gSPDisplayList(gfx++, kind9_2_dl_5D58);
                    gDPPipeSync(gfx++);
                    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                    gSPDisplayList(gfx++, kind9_2_dl_5A50);
                } else {
                    gSPDisplayList(gfx++, kind9_0_dl_5AD8);
                    gDPPipeSync(gfx++);
                    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                    gSPDisplayList(gfx++, kind9_0_dl_5870);
                }
            } else {
                gSPDisplayList(gfx++, segment1_dl_18D58);
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                gSPDisplayList(gfx++, segment1_dl_18AA8);
            }
        }
    }
    if (gPlayers == 1) {
        mtxs = gScratchPoolSeg.unk9BC0[gViewIndex];
        gSPSetGeometryMode(gfx++, G_CULL_BACK);
        gDPPipeSync(gfx++);
        gDPSetCombineMode(gfx++, G_CC_MODULATERGBDECALA, G_CC_PASS2);
        for (i = 0; i < gBuoyCount; i++) {
            if (gBuoyHaze[i] < 0) {
                continue;
            }
            if (gBuoys[i].isGate != 0) {
                continue;
            }
            if (gBuoys[i].isActive == 0) {
                continue;
            }
            gDPPipeSync(gfx++);
            gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
            gSPMatrix(gfx++, &mtxs[gBuoyMatrixSlots[i]], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            if (gBuoys[i].type == BUOY_RED) {
                gSPDisplayList(gfx++, segment1_dl_2AE38);
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                gSPDisplayList(gfx++, segment1_dl_2AD90);
            } else {
                gSPDisplayList(gfx++, segment1_dl_29C88);
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                gSPDisplayList(gfx++, segment1_dl_29BE0);
            }
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGBDECALA, G_CC_PASS2);
    for (i = 0; i < gCourseObjectCount; i++) {
        if (gObjectHaze[i] < 0) {
            continue;
        }
        if (gCourseObjects[i].drawKind == OBJ_DRAW_MODEL) {
            if (gCourseObjects[i].motion != OBJ_STILL) {
                Math_MtxFToMtx(gCourseObjects[i].mtx, &gScratchPool->unk4140[gScratchMtxCount]);
                gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gScratchMtxCount++;
            } else {
                gSPMatrix(gfx++, &gObjectMatrices[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            }
            gSPSetGeometryMode(gfx++, G_CULL_BACK);
            if (gCourseObjects[i].solidList != 0) {
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
                gSPDisplayList(gfx++, gCourseObjects[i].solidList);
            }
            gSPClearGeometryMode(gfx++, G_CULL_BACK);
            if (gCourseObjects[i].cutoutList != 0) {
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                gSPDisplayList(gfx++, gCourseObjects[i].cutoutList);
            }
        }
    }
    if (gCourseID == TWILIGHT_CITY) {
        image = (u8 *) Segment_ToPointer(twilight_city_scroll_0) + gCityTextureScroll * 64;
        gSPSegment(gfx++, 9, image);
        image = (u8 *) Segment_ToPointer(twilight_city_scroll_1) + gCityTextureScroll * 64;
        gSPSegment(gfx++, 10, image);
        image = (u8 *) Segment_ToPointer(twilight_city_frame_0) + gCityTextureFrame * 0x1000;
        gSPSegment(gfx++, 11, image);
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_LIGHTING);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGBDECALA, G_CC_PASS2);
    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
    gSPMatrix(gfx++, &gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (gDrawCourseModel != 0) {
        if (gScreen == 21) {
            gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_OPA_SURF2);
            gSPDisplayList(gfx++, gLitList);
            gSPClearGeometryMode(gfx++, G_CULL_BACK);
            gDPPipeSync(gfx++);
            gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2);
            gSPDisplayList(gfx++, gLitCutoutList);
        } else {
            if (gLitList != 0) {
                gSPDisplayList(gfx++, gLitList);
            }
            if (gCourseID == PORT_BLUE) {
                if (gGameMode == 11 || gDifficulty == 0) {
                    gSPDisplayList(gfx++, course_shared_port_blue_dl_10ED0);
                } else if (gDifficulty == 2) {
                    gSPDisplayList(gfx++, course_shared_port_blue_dl_10DF0);
                }
            }
            if (gLitCutoutList != 0) {
                gSPClearGeometryMode(gfx++, G_CULL_BACK);
                gDPPipeSync(gfx++);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
                gSPDisplayList(gfx++, gLitCutoutList);
            }
        }
        if (gCourseID != PORT_BLUE) {
            gSPSetGeometryMode(gfx++, G_CULL_BACK);
        }
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        if (gUnlitList != 0) {
            gDPPipeSync(gfx++);
            gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
            gSPDisplayList(gfx++, gUnlitList);
        }
        if (gUnlitCutoutList != 0) {
            gSPClearGeometryMode(gfx++, G_CULL_BACK);
            gDPPipeSync(gfx++);
            gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
            gSPDisplayList(gfx++, gUnlitCutoutList);
        }
        gSPSetGeometryMode(gfx++, G_CULL_BACK);
        gSPClearGeometryMode(gfx++, G_FOG);
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        if (gNoFogList != 0) {
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            gSPDisplayList(gfx++, gNoFogList);
        }
        if (gNoFogTranslucentList != 0) {
            gSPClearGeometryMode(gfx++, G_CULL_BACK);
            gDPPipeSync(gfx++);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
            gSPDisplayList(gfx++, gNoFogTranslucentList);
        }
    }
    if (gPlayers == 1 && gCourseID == TWILIGHT_CITY) {
        Buoy_DrawLamps(&gfx);
        Buoy_DrawLampBeams(&gfx);
    }
    Course_DrawBillboards(&gfx);
    Ice_Draw(&gfx);
    if (gGameMode == 11) {
        Course_DrawRings(&gfx);
    }
    if (D_800D5450 != 0) {
        func_8006E01C((s32) &gfx);
    }
    *gfxPtr = gfx;
}
