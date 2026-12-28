#include "common.h"
#include "course.h"

struct ScreenPoint {
    f32 x;
    f32 y;
    f32 depth;
    f32 offsetX;
    f32 offsetY;
    f32 facing;
};
struct GfxPool {
    char unk0[0xE008];
    Mtx projectionMtx[2];
    Mtx viewMtx[2];
    char padE108[0x5C60];
    Vtx waterVtx0[0x337];
    Vtx waterVtx1[0x1F1];
};
struct S_80192420 {
    s32 unk0;
    char unk4[0x10];
    f32 unk14;
    f32 unk18;
};
/* The state of one rider (0x1718 bytes). */
struct Craft {
    char pad0[0x44];
    f32 posX;
    f32 posY;
    f32 posZ;
    char pad50[0x16C8];
};
struct Buoy {
    f32 posX;
    f32 posY;
    f32 posZ;
    char padC[0x8C];
    s32 type;
    char pad9C[0x68];
};
struct RaceRider {
    char pad0[0x310];
    s32 nearestBuoy;
    char pad314[0x64];
};
struct EnvFrame {
    Vtx floorVtx[14];
    Vtx skyRing[6];
    Vtx skyTop;
    Vtx skyRing2[6];
    Vtx skyTop2;
    char cloudVtx[0x150]; /* and from 0x2A0 seven vertices that this file does not use */
    Vtx sunVtx[4];
    Vtx flareVtx[10][4];
    char matrices[0x3000];
    Lights1 lights[2];
    Lights1 lights2[2];
};
/* The settings of one course (0x110 bytes). */
struct Environment {
    s32 lightR;
    s32 lightG;
    s32 lightB;
    s32 ambientR;
    s32 ambientG;
    s32 ambientB;
    s32 lightFromR;
    s32 lightFromG;
    s32 lightFromB;
    s32 ambientFromR;
    s32 ambientFromG;
    s32 ambientFromB;
    s32 lightToR;
    s32 lightToG;
    s32 lightToB;
    s32 ambientToR;
    s32 ambientToG;
    s32 ambientToB;
    s32 fogR;
    s32 fogG;
    s32 fogB;
    s32 fogA;
    s32 fogFromR;
    s32 fogFromG;
    s32 fogFromB;
    s32 fogFromA;
    s32 fogToR;
    s32 fogToG;
    s32 fogToB;
    s32 fogToA;
    s32 fogNear;
    s32 fogFar;
    s32 unk80[2];
    s32 waterFogR;
    s32 waterFogG;
    s32 waterFogB;
    s32 waterFogA;
    s32 waterFogNear;
    s32 waterFogFar;
    s32 fadeNear;
    s32 fadeFar;
    s32 lightAngle;
    f32 lightX;
    f32 lightY;
    f32 lightZ;
    s32 cloudR;
    s32 cloudG;
    s32 cloudB;
    s32 floorTiles[2];
    s32 light2R;
    s32 light2G;
    s32 light2B;
    s32 ambient2R;
    s32 ambient2G;
    s32 ambient2B;
    s32 light2Base[6];
    f32 light2X;
    f32 light2Y;
    f32 light2Z;
    f32 blend;
    s32 light2Angle;
};
extern f32 gEnvBlend;
/* The state of one computer-driven player (0xE8 bytes). */
struct AiRider {
    char pad0[0x78];
    s32 nearLitBuoy;
    char unk7C[0x6C];
};
extern struct S_80192420 gWaterGrids[2];
extern s32 gWaterLevel;
extern s32 gWaterMeshCorners[];
extern struct Craft gCrafts[4];
extern struct Buoy gBuoys[];
extern struct RaceRider gRaceRiders[4];
extern struct Craft *gAiCraft;
extern struct Buoy *gAiRoute;
extern s16 gReverseCourses;
extern struct AiRider *gAiRider;
extern struct AiRider gAiRiders[4];
/* .bss, 0x801C4160-0x801CB27F */
s32 gLightDirX;
s32 gLightDirY;
s32 gLightDirZ;
struct ScreenPoint gSunPoint;
struct ScreenPoint gMoonPoint;
struct ScreenPoint gFlareOffsets[9];
struct ScreenPoint gStarPoints[16];
struct EnvFrame gEnvFrames[2];                    /* one for each frame */
struct Environment gEnvs[1];                    /* the settings of the course; the second is the next variable */
struct Environment gEnvSecondView;
extern struct GfxPool *gGfxPool;
extern s32 gWaveGridRadius;
extern s32 gScreen;
extern s32 gCameraIndexP1;
extern s32 gCourseID;
extern s32 gViewIndex;
extern s32 gFrameIndex;
extern u8 ceremony_face_0_shut[];
extern u8 ceremony_face_0_open[];
extern u8 ceremony_face_1_shut[];
extern u8 ceremony_face_1_open[];
extern u8 ceremony_face_2_shut[];
extern u8 ceremony_face_2_open[];
extern u8 ceremony_face_3_shut[];
extern u8 ceremony_face_3_open[];
/* The colour of one star (0x10 bytes). */
struct StarColor {
    s32 r;
    s32 g;
    s32 b;
    s32 a;
};
extern u16 environment_10102B0[];
extern u16 loaded_splash[];
extern u16 splash_1_1[];
extern u16 loaded_waves[];
extern Gfx segment1_dl_8290[];
extern Gfx segment1_dl_82F0[];
extern Gfx segment1_dl_B590[];
extern Gfx segment1_dl_D258[];
extern Gfx segment1_dl_E680[];
extern s32 gPlayers;
extern s32 gSceneKind;
typedef struct Vec3f { /* 0x0 */ f32 x, y, z; } Vec3f;
/* The camera of one frame (0x10C bytes). */
struct Camera {
    char pad0[0x4C];
    Vec3f eye;
    char pad58[0xC];
    Vec3f forward;
    Vec3f up;
    Vec3f at;
    char pad88[0x5C];
    u16 perspNorm;
    char unkE6[0xA];
    f32 levelForwardX;
    f32 levelForwardZ;
    char padF8[0x14];
};
extern f32 gSinTable[];
extern struct Camera gCameras[];
extern Mtx gIdentityMtxSeg;
extern Vtx gEnvFrameSegSunVtx[];
extern s32 gCameraIndexP2;
extern s32 gScreenCloudMode;
extern s16 gScreenCloudRed;
extern s16 gScreenCloudGreen;
extern s16 gScreenCloudBlue;
extern s16 gScreenCloudAlpha;
extern s16 gGameSettingsPlayers;
extern u8 environment_100FAB0[];
extern Vtx gEnvFrameSegFlareVtx[10][4];
extern struct GfxPool gGfxPoolSeg;
extern Gfx segment1_dl_102D0[];
extern Gfx segment1_dl_10330[];
extern Gfx segment1_dl_103B8[];
extern Gfx segment1_dl_103F0[];
extern Gfx segment1_dl_10430[];
extern Gfx segment1_dl_10470[];
extern Vtx gEnvFrameSegSkyRing[];
extern Vtx gEnvFrameSegSkyRing2[];
extern u8 loaded_sky_colors[];
extern u8 loaded_sky_colors_2[];
extern u8 loaded_floor[];
extern u8 loaded_clouds[];
extern s32 gLakeFogLifting;
struct BuoyLight {
    s32 r;
    s32 g;
    s32 b;
    s32 ambientR;
    s32 ambientG;
    s32 ambientB;
};

/* This file's initialised variables, in address order from 0x800D9880. */
s32 D_800D9880[2] = { 0, 0 };
s8 gEnvBlendOn = 0;
s8 gLightMode = 2;
s16 gWaterAlpha = 176;
s32 gDrawWaterMesh = 1;
struct BuoyLight gLeftBuoyLight = { 255, 255, 0, 50, 50, 0 };
struct BuoyLight gRightBuoyLight = { 255, 0, 0, 50, 0, 0 };
s32 gTwilightRouteMode = 2;
s32 gAwardSunX = 2386;
s32 gAwardSunY = 688;
s32 gAwardSunZ = 897;
/* No code refers to these fifteen words; the types are not known. */
s32 D_800D98D8[15] = { 2, 255, 360, -255, -360, 1000, 8000, 0xFF0000, 0x437F0000, 0x2000000, 0x4000000, 0, 0, 0, 4 };
s32 gFrameOfFour = 0;
s8 gSunColors[4][3] = { { -1, -1, -1 }, { 0, 0, 0 }, { -16, -45, 28 }, { 0, 0, 0 } };
s32 gSunOffsets[8] = { 120, 0, 15, 0, 0, 0, 0, 1000 };
s32 gSunSizes[8] = { 12, 0, 24, 0, 0, 0, 0, 12 };
struct Environment gCourseEnvs[12] = {
    {
        255, 255, 255, 120, 120, 120, 255, 255,
        255, 128, 128, 128, 255, 255, 160, 64,
        64, 64, 175, 235, 255, 255, 175, 235,
        255, 255, 175, 235, 255, 255, 996, 1000,
        { 996, 1000 }, 255, 255, 255, 255, 990, 1000,
        400, 5000, 135, -80.0f, 80.0f, 0.0f, 255, 255,
        255, { 42, 6 }, 255, 255, 255, 111, 122,
        163, { 255, 255, 255, 111, 122, 163 }, -80.0f,
        80.0f, 0.0f, 0.0f, 135,
    },
    {
        255, 255, 255, 140, 140, 140, 255, 255,
        255, 128, 128, 128, 255, 255, 160, 64,
        64, 64, 175, 235, 255, 255, 175, 235,
        255, 255, 175, 235, 255, 255, 996, 1000,
        { 996, 1000 }, 255, 255, 255, 255, 990, 1000,
        400, 5000, 135, -80.0f, 80.0f, 0.0f, 255, 255,
        255, { 42, 6 }, 255, 255, 255, 111, 122,
        163, { 255, 255, 255, 111, 122, 163 }, -80.0f,
        80.0f, 0.0f, 0.0f, 135,
    },
    {
        255, 255, 255, 85, 21, 10, 255, 255,
        255, 85, 21, 10, 255, 255, 255, 128,
        128, 128, 0, 0, 0, 255, 0, 0,
        0, 255, 0, 0, 0, 255, 995, 1000,
        { 995, 1000 }, 0, 0, 0, 255, 990, 1000,
        400, 6000, 135, 0.0f, 85.0f, 85.0f, 255, 163,
        96, { 35, 5 }, 255, 255, 255, 85, 21,
        10, { 255, 255, 255, 85, 21, 10 }, 0.0f,
        85.0f, 85.0f, 0.0f, 135,
    },
    {
        175, 175, 175, 80, 90, 90, 200, 200,
        200, 128, 128, 128, 255, 255, 255, 128,
        128, 128, 190, 197, 211, 255, 190, 197,
        211, 255, 150, 180, 255, 255, 990, 1000,
        { 990, 1000 }, 255, 255, 255, 255, 990, 1000,
        400, 6000, 225, 0.0f, 85.0f, 85.0f, 140, 150,
        160, { 35, 5 }, 175, 175, 175, 80, 90,
        90, { 175, 175, 175, 80, 90, 90 }, 0.0f,
        85.0f, 85.0f, 0.0f, 225,
    },
    {
        180, 180, 180, 100, 100, 80, 255, 255,
        255, 128, 128, 128, 255, 255, 255, 128,
        128, 128, 240, 240, 255, 255, 255, 255,
        255, 255, 140, 200, 255, 255, 980, 1000,
        { 980, 1000 }, 255, 255, 255, 255, 940, 980,
        100, 2500, 135, 0.0f, 85.0f, 85.0f, 240, 240,
        240, { 35, 5 }, 180, 180, 180, 100, 100,
        80, { 180, 180, 180, 100, 100, 80 }, 0.0f,
        85.0f, 85.0f, 0.0f, 135,
    },
    {
        255, 255, 255, 111, 122, 163, 200, 200,
        200, 64, 64, 64, 255, 255, 255, 128,
        128, 128, 0, 0, 0, 255, 0, 0,
        0, 255, 0, 0, 0, 255, 996, 1000,
        { 996, 1000 }, 180, 180, 180, 255, 990, 1000,
        400, 6000, 225, 0.0f, 85.0f, 85.0f, 250, 250,
        250, { 35, 5 }, 255, 255, 255, 111, 122,
        163, { 255, 255, 255, 111, 122, 163 }, 0.0f,
        85.0f, 85.0f, 0.0f, 225,
    },
    {
        220, 220, 220, 120, 130, 150, 100, 100,
        100, 100, 100, 130, 100, 100, 100, 100,
        100, 130, 40, 50, 95, 255, 20, 30,
        60, 255, 20, 30, 60, 255, 994, 1000,
        { 992, 1000 }, 150, 180, 255, 255, 990, 1000,
        400, 6000, 0, 0.0f, 85.0f, 85.0f, 53, 69,
        97, { 35, 5 }, 50, 50, 50, 100, 100,
        100, { 50, 50, 50, 50, 50, 80 }, 0.0f,
        85.0f, 85.0f, 0.0f, 0,
    },
    {
        255, 255, 255, 140, 140, 140, 255, 255,
        255, 128, 128, 128, 255, 255, 160, 64,
        64, 64, 150, 180, 255, 255, 150, 180,
        255, 255, 32, 32, 32, 255, 995, 1000,
        { 995, 1000 }, 150, 180, 255, 255, 990, 1000,
        400, 6000, 135, 0.0f, 85.0f, 85.0f, 255, 255,
        255, { 35, 5 }, 255, 255, 255, 111, 122,
        163, { 255, 255, 255, 111, 122, 163 }, 0.0f,
        85.0f, 85.0f, 0.0f, 135,
    },
    {
        255, 255, 255, 205, 205, 205, 255, 255,
        255, 128, 128, 128, 255, 255, 160, 64,
        64, 64, 140, 200, 255, 255, 150, 180,
        255, 255, 32, 32, 32, 255, 995, 1000,
        { 980, 1000 }, 255, 255, 255, 255, 990, 1000,
        1500, 6000, 0, 0.0f, 85.0f, 85.0f, 255, 255,
        255, { 35, 5 }, 255, 255, 255, 128, 128,
        140, { 255, 255, 255, 100, 150, 170 }, -80.0f,
        80.0f, 0.0f, 0.0f, 225,
    },
    {
        255, 255, 255, 128, 128, 128, 255, 255,
        255, 128, 128, 128, 255, 255, 255, 128,
        128, 128, 150, 180, 255, 255, 150, 180,
        255, 255, 255, 255, 255, 255, 980, 1000,
        { 980, 1000 }, 255, 255, 255, 255, 990, 1000,
        400, 3072, 135, 0.0f, 85.0f, 85.0f, 255, 255,
        255, { 35, 5 }, 255, 255, 255, 111, 122,
        163, { 255, 255, 255, 111, 122, 163 }, -80.0f,
        80.0f, 0.0f, 0.0f, 135,
    },
    {
        255, 255, 255, 64, 64, 64, 255, 255,
        255, 64, 64, 128, 255, 255, 160, 64,
        64, 64, 150, 180, 255, 255, 150, 180,
        255, 255, 32, 32, 32, 255, 980, 1000,
        { 980, 1000 }, 255, 255, 255, 255, 990, 1000,
        400, 3072, 135, 0.0f, 85.0f, 85.0f, 255, 255,
        255, { 35, 5 }, 255, 255, 255, 100, 100,
        100, { 255, 255, 255, 100, 100, 100 }, -80.0f,
        80.0f, 0.0f, 0.0f, 135,
    },
    {
        255, 255, 255, 128, 128, 128, 255, 255,
        255, 128, 128, 128, 255, 255, 255, 128,
        128, 128, 150, 180, 255, 255, 150, 180,
        255, 255, 255, 255, 255, 255, 980, 1000,
        { 980, 1000 }, 255, 255, 255, 255, 990, 1000,
        400, 3072, 45, 0.0f, 85.0f, 85.0f, 255, 255,
        255, { 35, 5 }, 255, 255, 255, 111, 122,
        163, { 255, 255, 255, 111, 122, 163 }, -80.0f,
        80.0f, 0.0f, 0.0f, 0,
    },
};
#define SQ(x) ((x) * (x))
#define SIN(angle) (gSinTable[(angle) & 0xFFF])
#define COS(angle) (gSinTable[((angle) + 0x400) & 0xFFF])
/* The game's own command 0xB4000000; the macro in gbi.h gives 0xBC00000E instead. */
#define gSPPerspNormalizeW(pkt, s) gImmp1(pkt, G_RDPHALF_1, s)
#define gSPVertexW(pkt, v, n, v0) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = _SHIFTL(G_VTX, 24, 8) | _SHIFTL((v0) * 5, 16, 8) | _SHIFTL(((n) << 9) | (sizeof(Vtx) * (n) - 1), 0, 16); _g->words.w1 = (u32) (v); }
#define gSP1TriangleW(pkt, v0, v1, v2) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = _SHIFTL(G_TRI1, 24, 8); _g->words.w1 = _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) | _SHIFTL((v2) * 5, 0, 8); }
/* The scissored rectangle macro as this ROM's code expands it: no s16 casts, and the start coordinate and the steps are not put in parentheses. */
#define gSPScisTextureRectangleW(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX(xh, 0), 12, 12) | _SHIFTL(MAX(yh, 0), 0, 12)); _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX(xl, 0), 12, 12) | _SHIFTL(MAX(yl, 0), 0, 12)); gImmp1(pkt, G_RDPHALF_2, (_SHIFTL(((s) - MIN((xl * dsdx) >> 7, 0)), 16, 16) | _SHIFTL(((t) - MIN((yl * dtdy) >> 7, 0)), 0, 16))); gImmp1(pkt, G_RDPHALF_CONT,(_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); }
void Env_ProjectSkyPoint(f32 distance, f32 degrees, f32 height, struct ScreenPoint *out);
void Env_LimitForwardDistance(f64 *posX, f64 *posZ, f32 dirX, f32 dirZ);
void Env_ProjectStars(void);
void Env_ProjectMoon(void);
void Env_ProjectSun(void);
void Env_UpdateFlareOffsets(void);
Gfx *Env_SetMainLight(Gfx *gfx);
Gfx *Env_SwapAwardImages(Gfx *gfx);

/* shorten the part of (x, z) along the direction (dirX, dirZ) to 1000, and leave the part across it */
void Env_LimitForwardDistance(f64 *posX, f64 *posZ, f32 dirX, f32 dirZ) {
    f64 dx;
    f64 dy;
    f64 forward;
    f64 acrossX;
    f64 acrossZ;

    forward = *posX * dirX + *posZ * dirZ;
    if (forward >= 1000.0) {
        acrossX = *posX - dirX * forward;
        acrossZ = *posZ - dirZ * forward;
        *posX = dirX * 1000.0 + acrossX;
        *posZ = dirZ * 1000.0 + acrossZ;
    }
}

/* Where on the screen is something in the sky? It lies at `distance` from the camera in the direction `degrees`,
   and `height` pixels above the horizon along the upward direction of the picture. `facing` becomes the cosine
   of the angle to the middle of the view, or -1 if there is nothing to draw. */
void Env_ProjectSkyPoint(f32 distance, f32 degrees, f32 height, struct ScreenPoint *out) {
    f32 projection[4][4];
    f32 viewing[4][4];
    struct Camera *view;
    f64 x;
    f64 y;
    f64 z;
    f64 viewX;
    f64 viewY;
    f64 viewZ;
    f64 w;
    f32 forwardX;
    f32 forwardZ;
    s32 angle;

    view = &gCameras[gCameraIndexP1];
    forwardX = view->levelForwardX;
    forwardZ = view->levelForwardZ;
    angle = degrees / 360.0f * 4096.0f;
    out->facing = forwardX * gSinTable[(angle + 0x400) & 0xFFF] + forwardZ * gSinTable[angle & 0xFFF];
    if (out->facing < 0.5f) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->depth = 0.0f;
        out->offsetX = 0.0f;
        out->offsetY = 0.0f;
        out->facing = -1.0f;
        return;
    }
    Mtx_ToFloat(&gGfxPool->projectionMtx[gCameraIndexP1], projection);
    Mtx_ToFloat(&gGfxPool->viewMtx[gCameraIndexP1], viewing);
    x = (f64) gSinTable[(angle + 0x400) & 0xFFF] * distance;
    y = 0.0;
    z = (f64) gSinTable[angle & 0xFFF] * distance;
    if (gCourseID != DOLPHIN_PARK) {
        Env_LimitForwardDistance(&x, &z, forwardX, forwardZ);
    }
    x += view->eye.x;
    z += view->eye.z;
    viewX = viewing[0][0] * x + viewing[1][0] * y + viewing[2][0] * z + viewing[3][0];
    viewY = viewing[0][1] * x + viewing[1][1] * y + viewing[2][1] * z + viewing[3][1];
    viewZ = viewing[0][2] * x + viewing[1][2] * y + viewing[2][2] * z + viewing[3][2];
    x = projection[0][0] * viewX + projection[1][0] * viewY + projection[2][0] * viewZ + projection[3][0];
    y = projection[0][1] * viewX + projection[1][1] * viewY + projection[2][1] * viewZ + projection[3][1];
    z = projection[0][2] * viewX + projection[1][2] * viewY + projection[2][2] * viewZ + projection[3][2];
    w = projection[0][3] * viewX + projection[1][3] * viewY + projection[2][3] * viewZ + projection[3][3];
    if ((w < 0.01) && (w > -0.01)) {
        if (w >= 0) {
            w = 0.01;
        }
        if (w < 0) {
            w = -0.01;
        }
    }
    if ((x > 1000000000.0) || (x < -1000000000.0)) {
        x = 511.0;
    }
    if ((y > 1000000000.0) || (y < -1000000000.0)) {
        y = 511.0;
    }
    if ((z > 1000000000.0) || (z < -1000000000.0)) {
        z = 511.0;
    }
    out->offsetX = viewing[1][0] * height;
    out->offsetY = viewing[1][1] * height;
    out->x = x * 320.0 * 0.5 / w + 160.0;
    out->y = 239.0 - (y * 240.0 * 0.5 / w + 120.0);
    out->depth = z / w;
    if ((w < 1e-8) && (w > -1e-8)) {
        out->x = 100000000.0f;
        out->y = 100000000.0f;
        out->depth = 100000000.0f;
    }
    if ((out->offsetX + out->x < -511.0f) || (out->offsetX + out->x > 511.0f) || (out->offsetY + out->y < -511.0f) || (out->offsetY + out->y > 511.0f)) {
        out->x = -64.0f;
        out->y = -64.0f;
        out->offsetX = 0.0f;
        out->offsetY = 0.0f;
        out->facing = -1.0f;
    }
}

/* the sixteen stars of Twilight City, all around the horizon */
void Env_ProjectStars(void) {
    Env_ProjectSkyPoint(2000.0f, 0.0f, 80.0f, &gStarPoints[0]);
    Env_ProjectSkyPoint(2000.0f, 22.5f, 40.0f, &gStarPoints[1]);
    Env_ProjectSkyPoint(2000.0f, 45.0f, 50.0f, &gStarPoints[2]);
    Env_ProjectSkyPoint(2000.0f, 67.5f, 30.0f, &gStarPoints[3]);
    Env_ProjectSkyPoint(2000.0f, 90.0f, 80.0f, &gStarPoints[4]);
    Env_ProjectSkyPoint(2000.0f, 112.5f, 20.0f, &gStarPoints[5]);
    Env_ProjectSkyPoint(2000.0f, 135.0f, 80.0f, &gStarPoints[6]);
    Env_ProjectSkyPoint(2000.0f, 157.5f, 70.0f, &gStarPoints[7]);
    Env_ProjectSkyPoint(2000.0f, 180.0f, 80.0f, &gStarPoints[8]);
    Env_ProjectSkyPoint(2000.0f, 202.5f, 60.0f, &gStarPoints[9]);
    Env_ProjectSkyPoint(2000.0f, 225.0f, 30.0f, &gStarPoints[10]);
    Env_ProjectSkyPoint(2000.0f, 257.5f, 50.0f, &gStarPoints[11]);
    Env_ProjectSkyPoint(2000.0f, 270.0f, 80.0f, &gStarPoints[12]);
    Env_ProjectSkyPoint(2000.0f, 292.5f, 90.0f, &gStarPoints[13]);
    Env_ProjectSkyPoint(2000.0f, 315.0f, 20.0f, &gStarPoints[14]);
    Env_ProjectSkyPoint(2000.0f, 337.5f, 30.0f, &gStarPoints[15]);
}

/* the moon of Twilight City */
void Env_ProjectMoon(void) {
    Env_ProjectSkyPoint(2000.0f, 315.0f, 90.0f, &gMoonPoint);
}

/* the sun of Dolphin Park, Sunset Bay and Southern Island */
void Env_ProjectSun(void) {
    switch (gCourseID) {
    case DOLPHIN_PARK:
        Env_ProjectSkyPoint(2000.0f, 5.0f, gSunOffsets[gCourseID], &gSunPoint);
        break;
    case SUNSET_BAY:
        Env_ProjectSkyPoint(2000.0f, 315.0f, gSunOffsets[gCourseID], &gSunPoint);
        break;
    case SOUTHERN_ISLAND:
        Env_ProjectSkyPoint(2000.0f, 196.0f, gSunOffsets[gCourseID], &gSunPoint);
        break;
    }
}

/* how far each spot of the lens flare lies from the horizon */
void Env_UpdateFlareOffsets(void) {
    f32 projection[4][4];
    f32 viewing[4][4];
    s32 pad[8];

    Mtx_ToFloat(&gGfxPool->projectionMtx[gCameraIndexP1], projection);
    Mtx_ToFloat(&gGfxPool->viewMtx[gCameraIndexP1], viewing);
    gFlareOffsets[0].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] + 60);
    gFlareOffsets[0].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] + 60);
    gFlareOffsets[1].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] + 30);
    gFlareOffsets[1].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] + 30);
    gFlareOffsets[2].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 10);
    gFlareOffsets[2].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 10);
    gFlareOffsets[3].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 20);
    gFlareOffsets[3].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 20);
    gFlareOffsets[4].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 40);
    gFlareOffsets[4].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 40);
    gFlareOffsets[5].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 50);
    gFlareOffsets[5].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 50);
    gFlareOffsets[6].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 60);
    gFlareOffsets[6].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 60);
    gFlareOffsets[7].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 15);
    gFlareOffsets[7].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 15);
    gFlareOffsets[8].offsetX = viewing[1][0] * (gSunOffsets[gCourseID] - 30);
    gFlareOffsets[8].offsetY = viewing[1][1] * (gSunOffsets[gCourseID] - 30);
}

/* Lens flare in the award scene. The sun has a place in the world there (gAwardSunX), so the ten spots are squares
   in front of and behind it, on a line that turns with the camera. Looking at the sun also makes the
   whole picture white (gScreenCloudMode is 2, gScreenCloudAlpha is how much). */
Gfx *Env_DrawAwardFlare(Gfx *gfx) {
    struct EnvFrame *frame;
    Vtx *vtx;
    struct Camera *view;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 crossX;
    f32 crossY;
    f32 crossZ;
    f32 dot;
    f32 alpha;
    f32 angle;
    f32 mtx[4][4];
    f32 rot[4][4];

    gSPMatrix(gfx++, &gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    frame = &gEnvFrames[gFrameIndex];
    view = &gCameras[gCameraIndexP1];
    dx = gAwardSunX - view->eye.x;
    dy = gAwardSunY - view->eye.y;
    dz = gAwardSunZ - view->eye.z;
    dist = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
    dx *= dist;
    dy *= dist;
    dz *= dist;
    dot = view->forward.x * dx + dy * view->forward.y + dz * view->forward.z;
    angle = SQ(SQ(SQ(SQ(dot))));
    if (dot > 0.8f) {
        gScreenCloudMode = 2;
        gScreenCloudAlpha = 200.0f * angle;
        gScreenCloudRed = 245;
        gScreenCloudGreen = 255;
        gScreenCloudBlue = 215;
    } else {
        gScreenCloudMode = 0;
    }
    angle = view->forward.y * 2 * 3.141592653589793;
    alpha = 160.0f * dot * dot * dot * dot * dot * dot * dot * dot * dot * dot * dot * dot;
    if (alpha < 15.0f) {
        alpha = 0.0f;
    }
    crossX = view->forward.y * view->up.z - view->forward.z * view->up.y;
    crossY = view->forward.z * view->up.x - view->forward.x * view->up.z;
    crossZ = view->forward.x * view->up.y - view->forward.y * view->up.x;
    Mtx_RotateAxis(mtx, rot, view->forward.x, view->forward.y, view->forward.z, angle);
    axisX = rot[0][0] * crossX + rot[1][0] * crossY + rot[2][0] * crossZ;
    axisY = rot[0][1] * crossX + rot[1][1] * crossY + rot[2][1] * crossZ;
    axisZ = rot[0][2] * crossX + rot[1][2] * crossY + rot[2][2] * crossZ;
    crossX = view->forward.y * axisZ - view->forward.z * axisY;
    crossY = view->forward.z * axisX - view->forward.x * axisZ;
    vtx = frame->flareVtx[0];
    crossZ = view->forward.x * axisY - view->forward.y * axisX;

    vtx[0].v.ob[0] = (s16) (32.0f * axisX) + gAwardSunX + (s16) (8.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (32.0f * axisY) + gAwardSunY + (s16) (8.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (32.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[1] = 0;
    vtx[0].v.tc[0] = 0;
    vtx[1].v.ob[0] = (s16) (32.0f * axisX) + gAwardSunX + (s16) (8.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (32.0f * axisY) + gAwardSunY + (s16) (8.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (32.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) (32.0f * axisX) + gAwardSunX + (s16) (8.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (32.0f * axisY) + gAwardSunY + (s16) (8.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (32.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[1] = 0x800;
    vtx[2].v.tc[0] = 0;
    vtx[3].v.ob[0] = (s16) (32.0f * axisX) + gAwardSunX + (s16) (8.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (32.0f * axisY) + gAwardSunY + (s16) (8.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (32.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (axisZ + crossZ));
    vtx[3].v.tc[1] = 0x800;
    vtx[3].v.tc[0] = 0x800;

    vtx = frame->flareVtx[1];
    vtx[0].v.ob[0] = (s16) (48.0f * axisX) + gAwardSunX + (s16) (16.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (48.0f * axisY) + gAwardSunY + (s16) (16.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (48.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[1] = 0;
    vtx[0].v.tc[0] = 0;
    vtx[1].v.ob[0] = (s16) (48.0f * axisX) + gAwardSunX + (s16) (16.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (48.0f * axisY) + gAwardSunY + (s16) (16.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (48.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (axisZ - crossZ));
    vtx[1].v.tc[1] = 0;
    vtx[1].v.tc[0] = 0x800;
    vtx[2].v.ob[0] = (s16) (48.0f * axisX) + gAwardSunX + (s16) (16.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (48.0f * axisY) + gAwardSunY + (s16) (16.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (48.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[1] = 0x800;
    vtx[2].v.tc[0] = 0;
    vtx[3].v.ob[0] = (s16) (48.0f * axisX) + gAwardSunX + (s16) (16.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (48.0f * axisY) + gAwardSunY + (s16) (16.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (48.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (axisZ + crossZ));
    vtx[3].v.tc[1] = 0x800;
    vtx[3].v.tc[0] = 0x800;

    vtx = frame->flareVtx[2];
    vtx[0].v.ob[0] = (s16) (64.0f * axisX) + gAwardSunX + (s16) (32.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (64.0f * axisY) + gAwardSunY + (s16) (32.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (64.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = (s16) (64.0f * axisX) + gAwardSunX + (s16) (32.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (64.0f * axisY) + gAwardSunY + (s16) (32.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (64.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) (64.0f * axisX) + gAwardSunX + (s16) (32.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (64.0f * axisY) + gAwardSunY + (s16) (32.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (64.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = (s16) (64.0f * axisX) + gAwardSunX + (s16) (32.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (64.0f * axisY) + gAwardSunY + (s16) (32.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (64.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[3];
    vtx[0].v.ob[0] = (s16) (96.0f * axisX) + gAwardSunX + (s16) (16.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (96.0f * axisY) + gAwardSunY + (s16) (16.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (96.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = (s16) (96.0f * axisX) + gAwardSunX + (s16) (16.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (96.0f * axisY) + gAwardSunY + (s16) (16.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (96.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) (96.0f * axisX) + gAwardSunX + (s16) (16.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (96.0f * axisY) + gAwardSunY + (s16) (16.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (96.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = (s16) (96.0f * axisX) + gAwardSunX + (s16) (16.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (96.0f * axisY) + gAwardSunY + (s16) (16.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (96.0f * axisZ) + gAwardSunZ + (s16) (16.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[4];
    vtx[0].v.ob[0] = (s16) (128.0f * axisX) + gAwardSunX + (s16) (32.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (128.0f * axisY) + gAwardSunY + (s16) (32.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (128.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = (s16) (128.0f * axisX) + gAwardSunX + (s16) (32.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (128.0f * axisY) + gAwardSunY + (s16) (32.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (128.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) (128.0f * axisX) + gAwardSunX + (s16) (32.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (128.0f * axisY) + gAwardSunY + (s16) (32.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (128.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = (s16) (128.0f * axisX) + gAwardSunX + (s16) (32.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (128.0f * axisY) + gAwardSunY + (s16) (32.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (128.0f * axisZ) + gAwardSunZ + (s16) (32.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[5];
    vtx[0].v.ob[0] = (s16) (160.0f * axisX) + gAwardSunX + (s16) (8.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (160.0f * axisY) + gAwardSunY + (s16) (8.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (160.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = (s16) (160.0f * axisX) + gAwardSunX + (s16) (8.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (160.0f * axisY) + gAwardSunY + (s16) (8.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (160.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) (160.0f * axisX) + gAwardSunX + (s16) (8.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (160.0f * axisY) + gAwardSunY + (s16) (8.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (160.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = (s16) (160.0f * axisX) + gAwardSunX + (s16) (8.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (160.0f * axisY) + gAwardSunY + (s16) (8.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (160.0f * axisZ) + gAwardSunZ + (s16) (8.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[6];
    vtx[0].v.ob[0] = (s16) (232.0f * axisX) + gAwardSunX + (s16) (64.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = (s16) (232.0f * axisY) + gAwardSunY + (s16) (64.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = (s16) (232.0f * axisZ) + gAwardSunZ + (s16) (64.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = (s16) (232.0f * axisX) + gAwardSunX + (s16) (64.0f * (axisX - crossX));
    vtx[1].v.ob[1] = (s16) (232.0f * axisY) + gAwardSunY + (s16) (64.0f * (axisY - crossY));
    vtx[1].v.ob[2] = (s16) (232.0f * axisZ) + gAwardSunZ + (s16) (64.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) (232.0f * axisX) + gAwardSunX + (s16) (64.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = (s16) (232.0f * axisY) + gAwardSunY + (s16) (64.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = (s16) (232.0f * axisZ) + gAwardSunZ + (s16) (64.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = (s16) (232.0f * axisX) + gAwardSunX + (s16) (64.0f * (axisX + crossX));
    vtx[3].v.ob[1] = (s16) (232.0f * axisY) + gAwardSunY + (s16) (64.0f * (axisY + crossY));
    vtx[3].v.ob[2] = (s16) (232.0f * axisZ) + gAwardSunZ + (s16) (64.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[7];
    vtx[0].v.ob[0] = gAwardSunX - (s16) (72.0f * axisX) - (s16) (8.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = gAwardSunY - (s16) (72.0f * axisY) - (s16) (8.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = gAwardSunZ - (s16) (72.0f * axisZ) - (s16) (8.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = gAwardSunX - (s16) (72.0f * axisX) - (s16) (8.0f * (axisX - crossX));
    vtx[1].v.ob[1] = gAwardSunY - (s16) (72.0f * axisY) - (s16) (8.0f * (axisY - crossY));
    vtx[1].v.ob[2] = gAwardSunZ - (s16) (72.0f * axisZ) - (s16) (8.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = gAwardSunX - (s16) (72.0f * axisX) - (s16) (8.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = gAwardSunY - (s16) (72.0f * axisY) - (s16) (8.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = gAwardSunZ - (s16) (72.0f * axisZ) - (s16) (8.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = gAwardSunX - (s16) (72.0f * axisX) - (s16) (8.0f * (axisX + crossX));
    vtx[3].v.ob[1] = gAwardSunY - (s16) (72.0f * axisY) - (s16) (8.0f * (axisY + crossY));
    vtx[3].v.ob[2] = gAwardSunZ - (s16) (72.0f * axisZ) - (s16) (8.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[8];
    vtx[0].v.ob[0] = gAwardSunX - (s16) (128.0f * axisX) - (s16) (48.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = gAwardSunY - (s16) (128.0f * axisY) - (s16) (48.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = gAwardSunZ - (s16) (128.0f * axisZ) - (s16) (48.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = gAwardSunX - (s16) (128.0f * axisX) - (s16) (48.0f * (axisX - crossX));
    vtx[1].v.ob[1] = gAwardSunY - (s16) (128.0f * axisY) - (s16) (48.0f * (axisY - crossY));
    vtx[1].v.ob[2] = gAwardSunZ - (s16) (128.0f * axisZ) - (s16) (48.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = gAwardSunX - (s16) (128.0f * axisX) - (s16) (48.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = gAwardSunY - (s16) (128.0f * axisY) - (s16) (48.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = gAwardSunZ - (s16) (128.0f * axisZ) - (s16) (48.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = gAwardSunX - (s16) (128.0f * axisX) - (s16) (48.0f * (axisX + crossX));
    vtx[3].v.ob[1] = gAwardSunY - (s16) (128.0f * axisY) - (s16) (48.0f * (axisY + crossY));
    vtx[3].v.ob[2] = gAwardSunZ - (s16) (128.0f * axisZ) - (s16) (48.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    vtx = frame->flareVtx[9];
    vtx[0].v.ob[0] = gAwardSunX - (s16) (232.0f * axisX) - (s16) (64.0f * (-1.0f * axisX - crossX));
    vtx[0].v.ob[1] = gAwardSunY - (s16) (232.0f * axisY) - (s16) (64.0f * (-1.0f * axisY - crossY));
    vtx[0].v.ob[2] = gAwardSunZ - (s16) (232.0f * axisZ) - (s16) (64.0f * (-1.0f * axisZ - crossZ));
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = gAwardSunX - (s16) (232.0f * axisX) - (s16) (64.0f * (axisX - crossX));
    vtx[1].v.ob[1] = gAwardSunY - (s16) (232.0f * axisY) - (s16) (64.0f * (axisY - crossY));
    vtx[1].v.ob[2] = gAwardSunZ - (s16) (232.0f * axisZ) - (s16) (64.0f * (axisZ - crossZ));
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = gAwardSunX - (s16) (232.0f * axisX) - (s16) (64.0f * (-1.0f * axisX + crossX));
    vtx[2].v.ob[1] = gAwardSunY - (s16) (232.0f * axisY) - (s16) (64.0f * (-1.0f * axisY + crossY));
    vtx[2].v.ob[2] = gAwardSunZ - (s16) (232.0f * axisZ) - (s16) (64.0f * (-1.0f * axisZ + crossZ));
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = gAwardSunX - (s16) (232.0f * axisX) - (s16) (64.0f * (axisX + crossX));
    vtx[3].v.ob[1] = gAwardSunY - (s16) (232.0f * axisY) - (s16) (64.0f * (axisY + crossY));
    vtx[3].v.ob[2] = gAwardSunZ - (s16) (232.0f * axisZ) - (s16) (64.0f * (axisZ + crossZ));
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;

    gDPLoadTextureBlock(gfx++, environment_100FAB0, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[0], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 200, 127, 255, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[1], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[2], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 59, 212, 107, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[3], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 255, 128, 235, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[4], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 92, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[5], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[6], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[7], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 59, 212, 107, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[8], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
    gSPVertexW(gfx++, gEnvFrameSegFlareVtx[9], 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    return gfx;
}

/* Lens flare: nine spots on Dolphin Park, seven on Sunset Bay, between the sun and the same place on the other
   side of the picture. On Dolphin Park it fades as the point the camera looks at comes down from 120 to 20.
   Looking at the sun makes the whole picture white. The award scene has its own flare. */
Gfx *Env_DrawFlare(Gfx *gfx) {
    s32 x;
    s32 y;
    s32 mirrorX;
    s32 alpha;
    f32 scale;
    u8 maxWhite[3] = { 0x96, 0, 0x80 };
    s32 mirrorY;

    switch (gCourseID) {
    case DOLPHIN_PARK:
        scale = (gCameras[gCameraIndexP1].at.y - 20.0f) / 100.0f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        if (scale < 0.0f) {
            scale = 0;
        }
        break;
    case SUNSET_BAY:
        scale = 1.0f;
        break;
    case SOUTHERN_ISLAND:
        if (gScreen == 0x15) {
            return Env_DrawAwardFlare(gfx);
        }
        break;
    }
    if ((gCourseID != DOLPHIN_PARK) && (gCourseID != SUNSET_BAY)) {
        return gfx;
    }
    {
        gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
        gSPSetGeometryMode(gfx++, G_SHADE);
        gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        alpha = 160.0f * gSunPoint.facing * gSunPoint.facing * scale;
        if (gSunPoint.facing > 0.7) {
            gScreenCloudMode = 2;
            gScreenCloudAlpha = maxWhite[gCourseID] * gSunPoint.facing * gSunPoint.facing * gSunPoint.facing * gSunPoint.facing * scale;
            gScreenCloudRed = 245;
            gScreenCloudGreen = 255;
            gScreenCloudBlue = 215;
        } else {
            gScreenCloudMode = 0;
        }
        if (gSunPoint.facing >= 0) {
            gDPLoadTextureBlock(gfx++, environment_100FAB0, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
            mirrorY = gSunPoint.y + gSunPoint.offsetY;
            mirrorX = gSunPoint.x + gSunPoint.offsetX;
            mirrorX = 319 - mirrorX;
            x = gSunPoint.x - (gSunPoint.x - mirrorX) / 6;
            y = gSunPoint.y - gFlareOffsets[2].offsetY;
            if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 92, alpha);
                gSPScisTextureRectangleW(gfx++, (x - 4) << 2, (y - 4) << 2, (x + 4) << 2, (y + 4) << 2, G_TX_RENDERTILE, 0, 0, 4 << 10, 4 << 10);
            }
            x = gSunPoint.x - (gSunPoint.x - mirrorX) / 3;
            y = gSunPoint.y - gFlareOffsets[3].offsetY;
            if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
                gSPScisTextureRectangleW(gfx++, (x - 20) << 2, (y - 20) << 2, (x + 20) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 3 << 8, 3 << 8);
            }
            x = gSunPoint.x - (gSunPoint.x - mirrorX) * 2 / 3;
            y = gSunPoint.y - gFlareOffsets[4].offsetY;
            if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 128, 235, alpha);
                gSPScisTextureRectangleW(gfx++, (x - 16) << 2, (y - 16) << 2, (x + 16) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
            x = gSunPoint.x - (gSunPoint.x - mirrorX) * 5 / 6;
            y = gSunPoint.y - gFlareOffsets[5].offsetY;
            if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 92, alpha);
                gSPScisTextureRectangleW(gfx++, (x - 4) << 2, (y - 4) << 2, (x + 4) << 2, (y + 4) << 2, G_TX_RENDERTILE, 0, 0, 4 << 10, 4 << 10);
            }
            mirrorX = gSunPoint.x + gSunPoint.offsetX;
            mirrorX = 319 - mirrorX;
            y = gSunPoint.y - gFlareOffsets[6].offsetY;
            if ((mirrorX >= -64) && (mirrorX < 320) && (mirrorX >= -32) && (mirrorX < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
                gSPScisTextureRectangleW(gfx++, (mirrorX - 32) << 2, (y - 32) << 2, (mirrorX + 32) << 2, (y + 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 9, 1 << 9);
            }
            mirrorX = 2.0f * gSunPoint.x - mirrorX;
            y = gSunPoint.y - gFlareOffsets[0].offsetY;
            if ((mirrorX >= -32) && (mirrorX < 320) && (mirrorX >= -32) && (mirrorX < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 92, alpha);
                gSPScisTextureRectangleW(gfx++, (mirrorX - 8) << 2, (y - 8) << 2, (mirrorX + 8) << 2, (y + 8) << 2,G_TX_RENDERTILE, 0, 0, 2 << 10, 2 << 10);
            }
            x = (mirrorX - gSunPoint.x) / 2 + gSunPoint.x;
            y = gSunPoint.y - gFlareOffsets[1].offsetY;
            if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
                gSPScisTextureRectangleW(gfx++, (x - 4) << 2, (y - 4) << 2, (x + 4) << 2, (y + 4) << 2, G_TX_RENDERTILE, 0, 0, 4 << 10, 4 << 10);
            }
            if (gCourseID == DOLPHIN_PARK) {
                mirrorX = gSunPoint.x + gSunPoint.offsetX;
                mirrorX = 319 - mirrorX;
                x = gSunPoint.x - (gSunPoint.x - mirrorX) / 4;
                y = gSunPoint.y - gFlareOffsets[7].offsetY;
                if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                    gDPSetPrimColor(gfx++, 0, 0, 200, 127, 255, alpha);
                    gSPScisTextureRectangleW(gfx++, (x - 8) << 2, (y - 8) << 2, (x + 8) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 2 << 10, 2 << 10);
                }
                x = gSunPoint.x - (gSunPoint.x - mirrorX) / 2;
                y = gSunPoint.y - gFlareOffsets[8].offsetY;
                if ((gSunPoint.x >= -32.0f) && (gSunPoint.x < 320.0f) && (x >= -32) && (x < 320) && (y >= 0) && (y < 240)) {
                    gDPSetPrimColor(gfx++, 0, 0, 59, 212, 107, alpha);
                    gSPScisTextureRectangleW(gfx++, (x - 8) << 2, (y - 8) << 2, (x + 8) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 2 << 10, 2 << 10);
                }
            }
        }
    }
    return gfx;
}

/* Which stars are drawn large, and the colour of each star. Only the first sixteen entries are used. */
s32 gStarIsLarge[32] = { 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1 };
struct StarColor gStarColors[32] = {
    { 255, 255, 255, 255 },
    { 226, 220, 93, 222 },
    { 245, 203, 214, 255 },
    { 182, 200, 227, 240 },
    { 226, 220, 93, 255 },
    { 245, 203, 214, 128 },
    { 226, 220, 93, 222 },
    { 255, 255, 255, 255 },
    { 182, 200, 227, 240 },
    { 255, 255, 255, 255 },
    { 245, 203, 214, 255 },
    { 226, 220, 93, 222 },
    { 245, 203, 214, 128 },
    { 245, 203, 214, 255 },
    { 255, 255, 255, 255 },
    { 182, 200, 227, 255 },
};

/* the stars of Twilight City, 2 or 4 pixels wide */
Gfx *Env_DrawStars(Gfx *gfx) {
    s32 i;
    s32 x;
    s32 y;

    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 240, 211, 248, 255);
    gDPLoadTextureBlock(gfx++, environment_10102B0, G_IM_FMT_IA, G_IM_SIZ_16b, 4, 4, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, 2, 2, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < 16; i++) {
        if (gStarPoints[i].facing >= 0.0f) {
            x = gStarPoints[i].x + gStarPoints[i].offsetX;
            y = gStarPoints[i].y - gStarPoints[i].offsetY;
            if ((x >= -2) && (x < 320) && (y >= 0) && (y < 240)) {
                gDPSetPrimColor(gfx++, 0, 0, gStarColors[i].r, gStarColors[i].g, gStarColors[i].b, gStarColors[i].a);
                if (gStarIsLarge[i] != 0) {
                    gSPScisTextureRectangleW(gfx++, (x - 2) << 2, (y - 2) << 2, (x + 2) << 2, (y + 2) << 2, 0, 0, 0, 1 << 10, 1 << 10);
                } else {
                    gSPScisTextureRectangleW(gfx++, (x - 1) << 2, (y - 1) << 2, (x + 1) << 2, (y + 1) << 2, 0, 0, 0, 2 << 10, 2 << 10);
                }
            }
        }
    }
    return gfx;
}

/* the moon of Twilight City: a yellow glow, then the white disc */
Gfx *Env_DrawMoon(Gfx *gfx) {
    s32 x0;
    s32 y;
    s32 x;
    s32 left;

    x0 = gMoonPoint.x + gMoonPoint.offsetX;
    y = gMoonPoint.y - gMoonPoint.offsetY;
    x = x0;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    if (gMoonPoint.facing >= 0.0f) {
        gDPLoadTextureBlock(gfx++, loaded_splash, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetPrimColor(gfx++, 0, 0, 240, 240, 28, 110);
        if ((x >= -12) && (x < 320) && (y >= 0) && (y < 240)) {
            left = x;
            left -= 12;
            gSPScisTextureRectangleW(gfx++, left << 2, (y - 12) << 2, (x + 12) << 2, (y + 12) << 2, 0, 0, 0, 3 << 9, 3 << 9);
        }
    }
    if (gMoonPoint.facing >= 0.0f) {
        gDPLoadTextureBlock(gfx++, loaded_splash, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 255);
        if ((x >= -12) && (x < 320) && (y >= 0) && (y < 240)) {
            left = x;
            left -= 12;
            gSPScisTextureRectangleW(gfx++, left << 2, (y - 12) << 2, (x + 12) << 2, (y + 12) << 2, 0, 0, 0, 3 << 9, 3 << 9);
        }
    }
    return gfx;
}

/* the sun: on Sunset Bay a coloured ring first, then the white disc */
Gfx *Env_DrawSun(Gfx *gfx) {
    s32 x0;
    s32 y;
    s32 x;
    s32 pad;
    s32 skipped;
    s32 texStep;

    x0 = gSunPoint.x + gSunPoint.offsetX;
    y = gSunPoint.y - gSunPoint.offsetY;
    x = x0;
    skipped = 0;
    switch (gCourseID) {
        case DOLPHIN_PARK:
            texStep = 0x555;
            break;
        case SUNSET_BAY:
            texStep = 0x29B;
            break;
        case SOUTHERN_ISLAND:
            texStep = 0x555;
            break;
    }
    if (x0 - gSunSizes[gCourseID] < 0) {
        x = gSunSizes[gCourseID];
        skipped = gSunSizes[gCourseID] - x0;
    }
    if (y - gSunSizes[gCourseID] < 0) {
        skipped = gSunSizes[gCourseID] - x0;
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    if ((gCourseID == SUNSET_BAY) && (gSunPoint.facing >= 0.0f)) {
        gDPLoadTextureBlock(gfx++, splash_1_1, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetPrimColor(gfx++, 0, 0, gSunColors[gCourseID][0], gSunColors[gCourseID][1], gSunColors[gCourseID][2], 0);
        if ((x >= -24) && (x < 320) && (y >= 0) && (y < 240)) {
            gSPScisTextureRectangleW(gfx++, (x - gSunSizes[gCourseID]) << 2, (y - gSunSizes[gCourseID]) << 2, (gSunSizes[gCourseID] + x) << 2, (gSunSizes[gCourseID] + y) << 2, 0, skipped << 5, 0, texStep, texStep);
        }
    }
    if ((gSunPoint.facing >= 0.0f) && (x >= -24) && (x < 320) && (y >= 0) && (y < 240)) {
        gDPLoadTextureBlock(gfx++, loaded_splash, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 0);
        gSPScisTextureRectangleW(gfx++, (x - gSunSizes[gCourseID]) << 2, (y - gSunSizes[gCourseID]) << 2, (gSunSizes[gCourseID] + x) << 2, (gSunSizes[gCourseID] + y) << 2, 0, skipped << 5, 0, texStep, texStep);
    }
    return gfx;
}

/* the sun of the award scene, a square that faces the camera */
Gfx *Env_DrawAwardSun(Gfx *gfx) {
    struct Camera *view;
    struct EnvFrame *frame;
    Vtx *vtx;
    f32 rightX;
    f32 rightY;
    f32 rightZ;

    gSPMatrix(gfx++, &gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    frame = &gEnvFrames[gFrameIndex];
    view = &gCameras[gCameraIndexP1];
    vtx = frame->sunVtx;
    rightX = view->forward.y * view->up.z - view->forward.z * view->up.y;
    rightY = view->forward.z * view->up.x - view->forward.x * view->up.z;
    rightZ = view->forward.x * view->up.y - view->forward.y * view->up.x;
    vtx[0].v.ob[0] = (s16) ((view->up.x * -1.0f - rightX) * 48.0f) + gAwardSunX;
    vtx[0].v.ob[1] = (s16) ((view->up.y * -1.0f - rightY) * 48.0f) + gAwardSunY;
    vtx[0].v.ob[2] = (s16) ((view->up.z * -1.0f - rightZ) * 48.0f) + gAwardSunZ;
    vtx[0].v.tc[0] = 0;
    vtx[0].v.tc[1] = 0;
    vtx[1].v.ob[0] = (s16) ((view->up.x - rightX) * 48.0f) + gAwardSunX;
    vtx[1].v.ob[1] = (s16) ((view->up.y - rightY) * 48.0f) + gAwardSunY;
    vtx[1].v.ob[2] = (s16) ((view->up.z - rightZ) * 48.0f) + gAwardSunZ;
    vtx[1].v.tc[0] = 0x800;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.ob[0] = (s16) ((view->up.x * -1.0f + rightX) * 48.0f) + gAwardSunX;
    vtx[2].v.ob[1] = (s16) ((view->up.y * -1.0f + rightY) * 48.0f) + gAwardSunY;
    vtx[2].v.ob[2] = (s16) ((view->up.z * -1.0f + rightZ) * 48.0f) + gAwardSunZ;
    vtx[2].v.tc[0] = 0;
    vtx[2].v.tc[1] = 0x800;
    vtx[3].v.ob[0] = (s16) ((view->up.x + rightX) * 48.0f) + gAwardSunX;
    vtx[3].v.ob[1] = (s16) ((view->up.y + rightY) * 48.0f) + gAwardSunY;
    vtx[3].v.ob[2] = (s16) ((view->up.z + rightZ) * 48.0f) + gAwardSunZ;
    vtx[3].v.tc[0] = 0x800;
    vtx[3].v.tc[1] = 0x800;
    gDPLoadTextureBlock(gfx++, loaded_splash, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 0);
    gSPVertexW(gfx++, gEnvFrameSegSunVtx, 4, 0);
    gSP1TriangleW(gfx++, 0, 1, 2);
    gSP1TriangleW(gfx++, 1, 2, 3);
    return gfx;
}

/* Copy the settings of the course, for each of the two views, and set up the sky: a pyramid with six sides, its
   ring on the water and its top above the camera. The picture on it runs from the horizon (t = 0) to
   the top. The award scene has settings of its own. */
void Env_LoadCourse(void) {
    s32 i;
    s32 j;
    struct EnvFrame *frame;

    gEnvs[0] = gCourseEnvs[gCourseID];
    gEnvSecondView = gCourseEnvs[gCourseID];
    if (gScreen == 0x15) {
        gEnvs[0] = gCourseEnvs[10];
    }
    gLightDirX = gEnvs[0].lightX;
    gLightDirY = gEnvs[0].lightY;
    gLightDirZ = gEnvs[0].lightZ;
    for (i = 0; i < 2; i++) {
        frame = &gEnvFrames[i];
        frame->skyTop.v.ob[1] = gWaveGridRadius * 3;
        frame->skyTop.v.tc[0] = 0x80;
        frame->skyTop.v.tc[1] = 0x4FC0;
        frame->skyTop.v.flag = 0;
        frame->skyTop.v.cn[0] = 0;
        frame->skyTop.v.cn[1] = 0;
        frame->skyTop.v.cn[2] = 0;
        frame->skyTop.v.cn[3] = 0xFF;
        for (j = 0; j < 6; j++) {
            frame->skyRing[j].v.ob[1] = 0;
            frame->skyRing[j].v.tc[0] = 0x80;
            frame->skyRing[j].v.tc[1] = 0;
            frame->skyRing[j].v.flag = 0;
            frame->skyRing[j].v.cn[0] = 0;
            frame->skyRing[j].v.cn[1] = 0;
            frame->skyRing[j].v.cn[2] = 0;
            frame->skyRing[j].v.cn[3] = 0xFF;
        }
        frame->skyTop2.v.ob[1] = gWaveGridRadius * 3;
        frame->skyTop2.v.tc[0] = 0x80;
        frame->skyTop2.v.tc[1] = 0x4FC0;
        frame->skyTop2.v.flag = 0;
        frame->skyTop2.v.cn[0] = 0;
        frame->skyTop2.v.cn[1] = 0;
        frame->skyTop2.v.cn[2] = 0;
        frame->skyTop2.v.cn[3] = 0xFF;
        for (j = 0; j < 6; j++) {
            frame->skyRing2[j].v.ob[1] = 0;
            frame->skyRing2[j].v.tc[0] = 0x80;
            frame->skyRing2[j].v.tc[1] = 0;
            frame->skyRing2[j].v.flag = 0;
            frame->skyRing2[j].v.cn[0] = 0;
            frame->skyRing2[j].v.cn[1] = 0;
            frame->skyRing2[j].v.cn[2] = 0;
            frame->skyRing2[j].v.cn[3] = 0xFF;
        }
    }
}

/* No code refers to these two words. */
s32 D_800DA8A8[2] = { 0, 0 };

/* Once a frame: move the sky with the water, find the sun, the moon and the stars on the screen, and turn the
   lights. gLightMode 2 is the normal case: the light keeps an angle to the camera, not to the course.
     - Sunset Bay and Glacier Coast (first light): a fixed direction
     - Twilight City: the light comes from the camera; near a buoy of type 0 or 1 the second light shines from the
       buoy in its colour, full under 500 units and gone at 1500
   gLightMode 1 (never set) turns the light by 5 degrees a frame.
   The second view takes the x of its first ring point from snapZ; that is a mistake of the original. */
void Env_Update(void) {
    struct EnvFrame *frame;
    Vtx *vtx;
    Vtx *grid;
    struct Camera *view;
    struct Environment *env;
    s32 i;
    s32 angle;
    f32 dist;
    s32 unused[3]; /* sets the stack slots of dx and dz */
    f32 *dir2X;
    f32 *dir2Z;
    f32 *dirX;
    f32 *dirZ;
    f32 dx;
    f32 dz;
    static f32 sSpin = 0.0f; /* D_800DA8B0 */

    gFrameOfFour = (gFrameOfFour + 1) & 3;
    frame = &gEnvFrames[gFrameIndex];
    view = &gCameras[gCameraIndexP1];
    vtx = frame->skyRing;
    dx = view->forward.x;
    dz = view->forward.z;
    grid = gGfxPool->waterVtx0;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist != 0.0f) {
        dist = 4000.0f / dist;
        dx *= dist;
        dz *= dist;
    }
    vtx[0].v.ob[0] = grid[gWaterMeshCorners[1]].v.ob[0] - gWaterGrids[0].unk14;
    vtx[0].v.ob[1] = gWaterLevel;
    vtx[0].v.ob[2] = grid[gWaterMeshCorners[1]].v.ob[2] - gWaterGrids[0].unk18;
    vtx[1].v.ob[0] = grid[gWaterMeshCorners[2]].v.ob[0] - gWaterGrids[0].unk14;
    vtx[1].v.ob[1] = gWaterLevel;
    vtx[1].v.ob[2] = grid[gWaterMeshCorners[2]].v.ob[2] - gWaterGrids[0].unk18;
    vtx[2].v.ob[0] = grid[gWaterMeshCorners[3]].v.ob[0] - gWaterGrids[0].unk14;
    vtx[2].v.ob[1] = gWaterLevel;
    vtx[2].v.ob[2] = grid[gWaterMeshCorners[3]].v.ob[2] - gWaterGrids[0].unk18;
    vtx[3].v.ob[0] = grid[gWaterMeshCorners[4]].v.ob[0] - gWaterGrids[0].unk14;
    vtx[3].v.ob[1] = gWaterLevel;
    vtx[3].v.ob[2] = grid[gWaterMeshCorners[4]].v.ob[2] - gWaterGrids[0].unk18;
    vtx[4].v.ob[0] = grid[gWaterMeshCorners[5]].v.ob[0] - gWaterGrids[0].unk14;
    vtx[4].v.ob[1] = gWaterLevel;
    vtx[4].v.ob[2] = grid[gWaterMeshCorners[5]].v.ob[2] - gWaterGrids[0].unk18;
    vtx[5].v.ob[0] = grid[gWaterMeshCorners[6]].v.ob[0] - gWaterGrids[0].unk14;
    vtx[5].v.ob[1] = gWaterLevel;
    vtx[5].v.ob[2] = grid[gWaterMeshCorners[6]].v.ob[2] - gWaterGrids[0].unk18;
    vtx[6].v.ob[0] = grid[gWaterMeshCorners[0]].v.ob[0] - dx - gWaterGrids[0].unk14;
    vtx[6].v.ob[1] = gWaveGridRadius * 3 + gWaterLevel;
    vtx[6].v.ob[2] = grid[gWaterMeshCorners[0]].v.ob[2] - dz - gWaterGrids[0].unk18;
    if (gPlayers == 2) {
        view = &gCameras[gCameraIndexP2];
        vtx = frame->skyRing2;
        dx = view->forward.x;
        dz = view->forward.z;
        grid = gGfxPool->waterVtx1;
        dist = 4000.0f / sqrtf(dx * dx + dz * dz);
        dx *= dist;
        dz *= dist;
        vtx[0].v.ob[0] = grid[gWaterMeshCorners[1]].v.ob[0] - gWaterGrids[1].unk18;
        vtx[0].v.ob[1] = gWaterLevel;
        vtx[0].v.ob[2] = grid[gWaterMeshCorners[1]].v.ob[2] - gWaterGrids[1].unk18;
        vtx[1].v.ob[0] = grid[gWaterMeshCorners[2]].v.ob[0] - gWaterGrids[1].unk14;
        vtx[1].v.ob[1] = gWaterLevel;
        vtx[1].v.ob[2] = grid[gWaterMeshCorners[2]].v.ob[2] - gWaterGrids[1].unk18;
        vtx[2].v.ob[0] = grid[gWaterMeshCorners[3]].v.ob[0] - gWaterGrids[1].unk14;
        vtx[2].v.ob[1] = gWaterLevel;
        vtx[2].v.ob[2] = grid[gWaterMeshCorners[3]].v.ob[2] - gWaterGrids[1].unk18;
        vtx[3].v.ob[0] = grid[gWaterMeshCorners[4]].v.ob[0] - gWaterGrids[1].unk14;
        vtx[3].v.ob[1] = gWaterLevel;
        vtx[3].v.ob[2] = grid[gWaterMeshCorners[4]].v.ob[2] - gWaterGrids[1].unk18;
        vtx[4].v.ob[0] = grid[gWaterMeshCorners[5]].v.ob[0] - gWaterGrids[1].unk14;
        vtx[4].v.ob[1] = gWaterLevel;
        vtx[4].v.ob[2] = grid[gWaterMeshCorners[5]].v.ob[2] - gWaterGrids[1].unk18;
        vtx[5].v.ob[0] = grid[gWaterMeshCorners[6]].v.ob[0] - gWaterGrids[1].unk14;
        vtx[5].v.ob[1] = gWaterLevel;
        vtx[5].v.ob[2] = grid[gWaterMeshCorners[6]].v.ob[2] - gWaterGrids[1].unk18;
        vtx[6].v.ob[0] = grid[gWaterMeshCorners[0]].v.ob[0] - dx - gWaterGrids[1].unk14;
        vtx[6].v.ob[1] = gWaveGridRadius * 3 + gWaterLevel;
        vtx[6].v.ob[2] = grid[gWaterMeshCorners[0]].v.ob[2] - dz - gWaterGrids[1].unk18;
    }
    if (gPlayers == 1) {
        switch (gCourseID) {
        case DOLPHIN_PARK:
        case SUNSET_BAY:
        case SOUTHERN_ISLAND:
            Env_ProjectSun();
            Env_UpdateFlareOffsets();
            break;
        case TWILIGHT_CITY:
            Env_ProjectStars();
            Env_ProjectMoon();
            break;
        }
    }
    if (gLightMode == 1) {
        sSpin += 5.0f;
        for (i = 0; i < gPlayers; i++) {
            env = &gEnvs[i];
            if (i == 0) {
                view = &gCameras[gCameraIndexP1];
            } else {
                view = &gCameras[gCameraIndexP2];
            }
            env->lightX = 0.0f;
            angle = sSpin / 360.0f * 4096.0f;
            env->lightY = SIN(angle) * 64.0f;
            env->lightZ = COS(angle) * 64.0f;
            gLightDirX = env->lightX;
            gLightDirY = env->lightY;
            gLightDirZ = env->lightZ;
            dist = sqrtf(gLightDirX * gLightDirX + gLightDirY * gLightDirY + gLightDirZ * gLightDirZ);
            if (dist == 0.0f) {
                gLightDirZ = 120;
            }
            env->lightX = gLightDirX / dist * 120.0f;
            env->lightY = gLightDirY / dist * 120.0f;
            env->lightZ = gLightDirZ / dist * 120.0f;
        }
    } else if (gLightMode == 2) {
        for (i = 0; i < gPlayers; i++) {
            env = &gEnvs[i];
            if (i == 0) {
                view = &gCameras[gCameraIndexP1];
            } else {
                view = &gCameras[gCameraIndexP2];
            }
            switch (gCourseID) {
            case SUNSET_BAY:
                env->lightX = gSinTable[0x200] * 64.0f;
                env->lightZ = gSinTable[0xE00] * 64.0f;
                env->light2X = gSinTable[0x200] * 64.0f;
                env->light2Z = gSinTable[0xE00] * 64.0f;
                env->light2R = env->light2Base[0];
                env->light2G = env->light2Base[1];
                env->light2B = env->light2Base[2];
                env->ambient2R = env->light2Base[3];
                env->ambient2G = env->light2Base[4];
                env->ambient2B = env->light2Base[5];
                break;
            case TWILIGHT_CITY:
                env->lightX = view->forward.x * -1.0f;
                env->lightZ = view->forward.z * -1.0f;
                gAiCraft = &gCrafts[i];
                gAiRider = &gAiRiders[i];
                gAiRoute = &gBuoys[gRaceRiders[i].nearestBuoy];
                dist = sqrtf(SQ(gAiRoute->posX - gAiCraft->posX) + SQ(gAiRoute->posZ - gAiCraft->posZ));
                if ((dist < 1500.0f) && ((gAiRoute->type == 1) || (gAiRoute->type == 0))) {
                    gAiRider->nearLitBuoy = 1;
                    if (dist != 0.0f) {
                        if (dist < 500.0f) {
                            dist = 1.0f;
                        } else {
                            dist = sqrtf(100.0f / ((dist - 475.0f) * 4.0f));
                        }
                        env->light2X = gAiRoute->posX - gAiCraft->posX;
                        env->light2Z = gAiRoute->posZ - gAiCraft->posZ;
                        switch (gAiRoute->type) {
                        case 1:
                            env->light2R = gLeftBuoyLight.r * dist;
                            env->light2G = gLeftBuoyLight.g * dist;
                            env->light2B = gLeftBuoyLight.b * dist;
                            env->ambient2R = env->light2Base[3] + (s32) ((gLeftBuoyLight.ambientR - env->light2Base[3]) * dist);
                            env->ambient2G = env->light2Base[4] + (s32) ((gLeftBuoyLight.ambientG - env->light2Base[4]) * dist);
                            env->ambient2B = env->light2Base[5] + (s32) ((gLeftBuoyLight.ambientB - env->light2Base[5]) * dist);
                            break;
                        case 0:
                            env->light2R = gRightBuoyLight.r * dist;
                            env->light2G = gRightBuoyLight.g * dist;
                            env->light2B = gRightBuoyLight.b * dist;
                            env->ambient2R = env->light2Base[3] + (s32) ((gRightBuoyLight.ambientR - env->light2Base[3]) * dist);
                            env->ambient2G = env->light2Base[4] + (s32) ((gRightBuoyLight.ambientG - env->light2Base[4]) * dist);
                            env->ambient2B = env->light2Base[5] + (s32) ((gRightBuoyLight.ambientB - env->light2Base[5]) * dist);
                            break;
                        }
                    }
                } else {
                    gAiRider->nearLitBuoy = 0;
                    env->light2X = view->forward.x * -1.0f;
                    env->light2Z = view->forward.z * -1.0f;
                    env->light2R = env->light2Base[0];
                    env->light2G = env->light2Base[1];
                    env->light2B = env->light2Base[2];
                    env->ambient2R = env->light2Base[3];
                    env->ambient2G = env->light2Base[4];
                    env->ambient2B = env->light2Base[5];
                }
                break;
            case GLACIER_COAST:
                env->lightX = -64.0f;
                env->lightZ = 0.0f;
                angle = (env->light2Angle << 12) / 360;
                env->light2X = COS(angle) * view->forward.x - SIN(angle) * view->forward.z;
                env->light2Z = SIN(angle) * view->forward.x + COS(angle) * view->forward.z;
                env->light2R = env->light2Base[0];
                env->light2G = env->light2Base[1];
                env->light2B = env->light2Base[2];
                env->ambient2R = env->light2Base[3];
                env->ambient2G = env->light2Base[4];
                env->ambient2B = env->light2Base[5];
                break;
            default:
                if (gReverseCourses != 0) {
                    angle = ((360 - env->lightAngle) << 12) / 360;
                    dx = COS(angle);
                    dz = SIN(angle);
                    env->lightX = view->forward.x * dx - dz * view->forward.z;
                    env->lightZ = view->forward.x * dz + dx * view->forward.z;
                    env->light2X = view->forward.x * dx - dz * view->forward.z;
                    env->light2Z = view->forward.x * dz + dx * view->forward.z;
                } else {
                    angle = (env->lightAngle << 12) / 360;
                    dx = COS(angle);
                    dz = SIN(angle);
                    env->lightX = view->forward.x * dx - dz * view->forward.z;
                    env->lightZ = view->forward.x * dz + dx * view->forward.z;
                    env->light2X = view->forward.x * dx - dz * view->forward.z;
                    env->light2Z = view->forward.x * dz + dx * view->forward.z;
                }
                env->light2R = env->light2Base[0];
                env->light2G = env->light2Base[1];
                env->light2B = env->light2Base[2];
                env->ambient2R = env->light2Base[3];
                env->ambient2G = env->light2Base[4];
                env->ambient2B = env->light2Base[5];
                break;
            }
            dir2X = &gEnvs[i].light2X;
            dir2Z = &gEnvs[i].light2Z;
            dirX = &gEnvs[i].lightX;
            dirZ = &gEnvs[i].lightZ;
            Math_NormalizeXZ(dirX, dirZ);
            env->lightX *= 64;
            env->lightY = 64;
            env->lightZ *= 64;
            Math_NormalizeXZ(dir2X, dir2Z);
            env->light2X *= 64;
            env->light2Y = 64;
            env->light2Z *= 64;
            gLightDirX = env->lightX;
            gLightDirY = env->lightY;
            gLightDirZ = env->lightZ;
        }
    }
}

/* First thing drawn in a view: window and camera, then the coloured floor of the water, the sky, the sun or the
   moon and the stars, and the clouds. On Drake Lake the fog lifts once gLakeFogLifting is set, 50 seconds into the race: the
   blend goes from 0 to 255 by 1.5 a frame and mixes the two sky pictures, the light and the fog. */
Gfx *Env_DrawBackground(Gfx *gfx) {
    struct Environment *env;
    s32 unused[3] = { 1, 19, 35 };
    s32 alpha;
    struct EnvFrame *frame;
    static Vp fullView = { { { 640, 480, 511, 0 }, { 640, 480, 511, 0 } } };          /* D_800DA8C0 */
    static Vp upperView = { { { 640, 480, 511, 0 }, { 640, 264, 511, 0 } } };         /* D_800DA8D0 */
    static Vp lowerView = { { { 640, 480, 511, 0 }, { 640, 704, 511, 0 } } };         /* D_800DA8E0 */
    static Vp rightWindow = { { { 640, 480, 511, 0 }, { 904, 624, 511, 0 } } };       /* D_800DA8F0 */
    static Vp leftWindow = { { { 640, 480, 511, 0 }, { 368, 624, 511, 0 } } };        /* D_800DA900 */

    frame = &gEnvFrames[gFrameIndex];
    Water_BuildFloorVertices(0, frame->floorVtx);
    Sky_BuildCloudVertices(0, frame->cloudVtx);
    if ((gPlayers == 2) && (gCourseID == COURSE_RIDER_SELECT)) {
        Water_BuildFloorVertices(1, &frame->floorVtx[7]);
    }
    gSPSegment(gfx++, 6, &gEnvFrames[gFrameIndex]);
    if ((gScreen == 4) || (gScreen == 10)) {
        if (gGameSettingsPlayers == 1) {
            gSPPerspNormalizeW(gfx++, gCameras[gCameraIndexP1].perspNorm);
            gSPViewport(gfx++, &rightWindow);
            gDPPipeSync(gfx++);
            gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 161, 96, 290, 215);
        } else {
            switch (gViewIndex) {
            case 0:
                gSPPerspNormalizeW(gfx++, gCameras[gCameraIndexP1].perspNorm);
                gSPViewport(gfx++, &leftWindow);
                gDPPipeSync(gfx++);
                gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 27, 96, 156, 215);
                break;
            case 1:
                gSPPerspNormalizeW(gfx++, gCameras[gCameraIndexP2].perspNorm);
                gSPViewport(gfx++, &rightWindow);
                gDPPipeSync(gfx++);
                gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 161, 96, 290, 215);
                break;
            }
        }
    } else if (gPlayers == 1) {
        gSPPerspNormalizeW(gfx++, gCameras[gCameraIndexP1].perspNorm);
        gSPViewport(gfx++, &fullView);
        gDPPipeSync(gfx++);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    } else if (gViewIndex == 0) {
        gSPPerspNormalizeW(gfx++, gCameras[gCameraIndexP1].perspNorm);
        gSPViewport(gfx++, &upperView);
        gDPPipeSync(gfx++);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 12, 311, 120);
    } else {
        gSPPerspNormalizeW(gfx++, gCameras[gCameraIndexP2].perspNorm);
        gSPViewport(gfx++, &lowerView);
        gDPPipeSync(gfx++);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 122, 311, 229);
    }
    switch (gViewIndex) {
    case 0:
        gSPMatrix(gfx++, &gGfxPoolSeg.projectionMtx[gCameraIndexP1], G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(gfx++, &gGfxPoolSeg.viewMtx[gCameraIndexP1], G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
        break;
    case 1:
        gSPMatrix(gfx++, &gGfxPoolSeg.projectionMtx[gCameraIndexP2], G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(gfx++, &gGfxPoolSeg.viewMtx[gCameraIndexP2], G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
        break;
    }
    if ((gCourseID == DRAKE_LAKE) && (gPlayers == 1)) {
        gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
        gSPSetGeometryMode(gfx++, G_FOG | G_SHADING_SMOOTH | G_SHADE);
    } else {
        gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
        gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH | G_SHADE);
    }
    gSPDisplayList(gfx++, segment1_dl_102D0);
    if (gCourseID == DRAKE_LAKE) {
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPSetRenderMode(gfx++, 0xCB024000, 0);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF238);
        gDPSetFogColor(gfx++, gEnvs[gViewIndex].waterFogR, gEnvs[gViewIndex].waterFogG, gEnvs[gViewIndex].waterFogB, gEnvs[gViewIndex].waterFogA);
        gSPFogPosition(gfx++, gEnvs[gViewIndex].waterFogNear, gEnvs[gViewIndex].waterFogFar);
    } else {
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    }
    if (((gPlayers == 1) && (gSceneKind != 1)) || (gCourseID == COURSE_RIDER_SELECT)) {
        gDPPipeSync(gfx++);
        gDPLoadTextureTile(gfx++, loaded_floor, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 128, 0, 0, 15, 127, 0, G_TX_MIRROR, G_TX_WRAP, 4, 7, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_103F0);
        if (gCourseID == COURSE_RIDER_SELECT) {
            gSPDisplayList(gfx++, segment1_dl_10430);
        }
    }
    env = &gEnvs[gViewIndex];
    gSPDisplayList(gfx++, segment1_dl_10330);
    gDPPipeSync(gfx++);
    gDPLoadTextureBlock(gfx++, loaded_sky_colors, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 64, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    if (gPlayers == 1) {
        gDPLoadMultiBlock(gfx++, loaded_sky_colors_2, 256, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 64, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetEnvColor(gfx++, (s32) env->blend, (s32) env->blend, (s32) env->blend, 255);
        if (gEnvBlendOn != 0) {
            if (gLakeFogLifting != 0) {
                if (env->blend < 255.0f) {
                    if (env->blend + 1.5f > 255.0f) {
                        env->blend = 255.0f;
                    } else {
                        env->blend += 1.5f;
                    }
                }
            }
            alpha = env->blend;
            env->lightR = (env->lightToR - env->lightFromR) * alpha / 255 + env->lightFromR;
            env->lightG = (env->lightToG - env->lightFromG) * alpha / 255 + env->lightFromG;
            env->lightB = (env->lightToB - env->lightFromB) * alpha / 255 + env->lightFromB;
            env->ambientR = (env->ambientToR - env->ambientFromR) * alpha / 255 + env->ambientFromR;
            env->ambientG = (env->ambientToG - env->ambientFromG) * alpha / 255 + env->ambientFromG;
            env->ambientB = (env->ambientToB - env->ambientFromB) * alpha / 255 + env->ambientFromB;
            env->fogR = (env->fogToR - env->fogFromR) * alpha / 255 + env->fogFromR;
            env->fogG = (env->fogToG - env->fogFromG) * alpha / 255 + env->fogFromG;
            env->fogB = (env->fogToB - env->fogFromB) * alpha / 255 + env->fogFromB;
            env->fogNear = alpha * 16 / 255 + 980;
            env->waterFogNear = alpha * 36 / 255 + 940;
            env->waterFogFar = alpha * 20 / 255 + 980;
            env->fadeNear = alpha * 2200 / 255 + 100;
        }
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPSetCombine(gfx++, 0x22FFFF, 0x1FFCFA38);
    } else {
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    }
    if (gViewIndex == 0) {
        gSPVertexW(gfx++, gEnvFrameSegSkyRing, 7, 0);
    } else {
        gSPVertexW(gfx++, gEnvFrameSegSkyRing2, 7, 0);
    }
    gSPDisplayList(gfx++, segment1_dl_103B8);
    if (gPlayers == 1) {
        switch (gCourseID) {
        case DOLPHIN_PARK:
        case SUNSET_BAY:
            gfx = Env_DrawSun(gfx);
            break;
        case TWILIGHT_CITY:
            gfx = Env_DrawStars(gfx);
            gfx = Env_DrawMoon(gfx);
            break;
        case SOUTHERN_ISLAND:
            if (gScreen == 21) {
                gfx = Env_DrawAwardSun(gfx);
            }
            break;
        }
    }
    if ((gPlayers == 1) && (gSceneKind != 1) && (gSceneKind != 2)) {
        gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
        gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH | G_SHADE);
        gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPPipeSync(gfx++);
        gDPSetTexturePersp(gfx++, G_TP_PERSP);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetCombine(gfx++, 0x11C223, 0xFF87FFFF);
        gDPSetPrimColor(gfx++, 0, 0, gEnvs[0].cloudR, gEnvs[0].cloudG, gEnvs[0].cloudB, 0);
        gDPSetRenderMode(gfx++, 0x504240, 0);
        gDPLoadTextureBlock(gfx++, loaded_clouds, G_IM_FMT_IA, G_IM_SIZ_16b, 64, 32, 0, G_TX_WRAP, G_TX_WRAP, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_10470);
    }
    return gfx;
}

/* draw the wave mesh with the picture it reflects; the mesh depends on the players and on gSceneKind */
Gfx *Env_DrawWater(Gfx *gfx) {
    s32 pad;

    if ((gCourseID == DRAKE_LAKE) && (gPlayers == 1)) {
        gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG);
    } else {
        gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE);
    }
    gSPDisplayList(gfx++, segment1_dl_8290);
    if ((gPlayers == 1) || (gCourseID == COURSE_RIDER_SELECT)) {
        gDPPipeSync(gfx++);
        gDPLoadTextureBlock(gfx++, loaded_waves, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        if (gSceneKind == 1) {
            gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
            gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE);
            gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
            gDPPipeSync(gfx++);
            gDPSetCycleType(gfx++, G_CYC_1CYCLE);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
            gDPSetEnvColor(gfx++, (s32) gEnvBlend, (s32) gEnvBlend, (s32) gEnvBlend, gWaterAlpha);
        } else {
            gDPPipeSync(gfx++);
            gDPSetEnvColor(gfx++, (s32) gEnvBlend, (s32) gEnvBlend, (s32) gEnvBlend, gWaterAlpha);
            if (gCourseID == DRAKE_LAKE) {
                gDPPipeSync(gfx++);
                gDPSetCycleType(gfx++, G_CYC_2CYCLE);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2);
                gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_PASS2);
                gDPSetFogColor(gfx++, gEnvs[gViewIndex].waterFogR, gEnvs[gViewIndex].waterFogG, gEnvs[gViewIndex].waterFogB, gEnvs[gViewIndex].waterFogA);
                gSPFogPosition(gfx++, gEnvs[gViewIndex].waterFogNear, gEnvs[gViewIndex].waterFogFar);
            } else {
                gDPPipeSync(gfx++);
                gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
                gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
            }
        }
    } else {
        gDPPipeSync(gfx++);
        gDPLoadTextureBlock(gfx++, loaded_waves, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    }
    if (gDrawWaterMesh != 0) {
        switch (gSceneKind) {
            case 1:
                gSPDisplayList(gfx++, segment1_dl_82F0);
                break;
            case 2:
                switch (gViewIndex) {
                    case 0:
                        gSPDisplayList(gfx++, segment1_dl_D258);
                        break;
                    case 1:
                        gSPDisplayList(gfx++, segment1_dl_E680);
                        break;
                }
                break;
            case 0:
                if (gPlayers == 1) {
                    gSPDisplayList(gfx++, segment1_dl_B590);
                } else if (gViewIndex == 0) {
                    gSPDisplayList(gfx++, segment1_dl_D258);
                } else {
                    gSPDisplayList(gfx++, segment1_dl_E680);
                }
                break;
        }
    }
    return gfx;
}

/* Set the lights and the fog for the riders. Normally only the second light is used. On Twilight City it is the
   first, and near a lit buoy both; the ambient light is always the one of the second. */
Gfx *Env_SetLightsAndFog(Gfx *gfx) {
    Gfx_SetLights((struct Lights_80047F90 *) &gEnvFrames[gFrameIndex].lights[gViewIndex],gEnvs[gViewIndex].ambientR, gEnvs[gViewIndex].ambientG, gEnvs[gViewIndex].ambientB,
                  gEnvs[gViewIndex].lightR, gEnvs[gViewIndex].lightG, gEnvs[gViewIndex].lightB,
                  gEnvs[gViewIndex].lightX, gEnvs[gViewIndex].lightY, gEnvs[gViewIndex].lightZ);
    Gfx_SetLights((struct Lights_80047F90 *) &gEnvFrames[gFrameIndex].lights2[gViewIndex],gEnvs[gViewIndex].ambient2R, gEnvs[gViewIndex].ambient2G, gEnvs[gViewIndex].ambient2B,
                  gEnvs[gViewIndex].light2R, gEnvs[gViewIndex].light2G, gEnvs[gViewIndex].light2B,
                  gEnvs[gViewIndex].light2X, gEnvs[gViewIndex].light2Y, gEnvs[gViewIndex].light2Z);
    if (gCourseID == TWILIGHT_CITY) {
        gAiRider = &gAiRiders[gViewIndex];
        if (gAiRider->nearLitBuoy != 0) {
            gSPNumLights(gfx++, NUMLIGHTS_2);
            gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights[gViewIndex].l[0], 1);
            gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights2[gViewIndex].l[0], 2);
            gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights2[gViewIndex].a, 3);
        } else {
            gSPNumLights(gfx++, NUMLIGHTS_1);
            gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights[gViewIndex].l[0], 1);
            gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights2[gViewIndex].a, 2);
        }
    } else {
        gSPNumLights(gfx++, NUMLIGHTS_1);
        gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights2[gViewIndex].l[0], 1);
        gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights2[gViewIndex].a, 2);
    }
    gDPPipeSync(gfx++);
    gDPSetFogColor(gfx++, gEnvs[gViewIndex].fogR, gEnvs[gViewIndex].fogG, gEnvs[gViewIndex].fogB, gEnvs[gViewIndex].fogA);
    gSPFogPosition(gfx++, gEnvs[gViewIndex].fogNear, gEnvs[gViewIndex].fogFar);
    return gfx;
}

/* set the first light alone, with its own ambient light */
Gfx *Env_SetMainLight(Gfx *gfx) {
    gSPNumLights(gfx++, NUMLIGHTS_1);
    gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights[gViewIndex].l[0], 1);
    gSPLight(gfx++, &gEnvFrames[gFrameIndex].lights[gViewIndex].a, 2);
    return gfx;
}

/* Nothing in the assembly or the C refers to this byte. */
u8 D_800DA910 = 0x1E;

/* Only the award scene calls this. Segments 9 to 12 each have two images; the second one shows for 2 single
   frames in 32. */
Gfx *Env_SwapAwardImages(Gfx *gfx) {
    static s32 sFrame = 0;

    sFrame = sFrame % 32 + 1;
    if ((sFrame == 28) || (sFrame == 31)) {
        gSPSegment(gfx++, 9, ceremony_face_0_shut);
    } else {
        gSPSegment(gfx++, 9, ceremony_face_0_open);
    }
    if ((sFrame == 5) || (sFrame == 9)) {
        gSPSegment(gfx++, 11, ceremony_face_1_shut);
    } else {
        gSPSegment(gfx++, 11, ceremony_face_1_open);
    }
    if ((sFrame == 11) || (sFrame == 14)) {
        gSPSegment(gfx++, 12, ceremony_face_2_shut);
    } else {
        gSPSegment(gfx++, 12, ceremony_face_2_open);
    }

    if ((sFrame == 25) || (sFrame == 28)) {
        gSPSegment(gfx++, 10, ceremony_face_3_shut);
    } else {
        gSPSegment(gfx++, 10, ceremony_face_3_open);
    }
    return gfx;
}
