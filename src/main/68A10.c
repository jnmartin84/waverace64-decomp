#include "common.h"
#include "animal.h"
#include "course.h"

/* This game's microcode takes vertex indices times 5, and its vertex command holds the count in
   bits 9 to 15 (read off Wake_Draw). */
#define gSPVertex5(pkt, v, n, v0) \
    gDma1p(pkt, G_VTX, v, ((n) << 9) + (sizeof(Vtx) * (n)) - 1, (v0) * 5)
#define gSPTriangle5(pkt, v0, v1, v2)                                                                  \
    {                                                                                                  \
        Gfx *_g = (Gfx *) (pkt);                                                                       \
        _g->words.w0 = _SHIFTL(G_TRI1, 24, 8);                                                         \
        _g->words.w1 = _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) | _SHIFTL((v2) * 5, 0, 8);   \
    }
#define gSPQuad5(pkt, v0, v1, v2, v3)                                                                  \
    {                                                                                                  \
        Gfx *_g = (Gfx *) (pkt);                                                                       \
        _g->words.w0 = _SHIFTL(G_LINE3D, 24, 8);                                                       \
        _g->words.w1 = _SHIFTL((v3) * 5, 24, 8) | _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) | \
                       _SHIFTL((v2) * 5, 0, 8);                                                        \
    }

struct Animal {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 pad4[0x20];
    /* 0x24 */ f32 moveX;
    /* 0x28 */ f32 moveY;
    /* 0x2C */ f32 moveZ;
    /* 0x30 */ f32 forwardX;
    /* 0x34 */ f32 forwardY;
    /* 0x38 */ f32 forwardZ;
    /* 0x3C */ u8 pad3C[0x28];
    /* 0x64 */ f32 bodyX;
    /* 0x68 */ f32 bodyY;
    /* 0x6C */ f32 bodyZ;
    /* 0x70 */ u8 pad70[0x4C];
}; /* size 0xBC */

/* a triangle of water that rises beside the craft and moves along with it; seen for 11 frames at most */
struct WakeParticle {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 velX;
    /* 0x10 */ f32 velY;
    /* 0x14 */ f32 velZ;
    /* 0x18 */ f32 sideOffset;                      /* place relative to the craft: to the right */
    /* 0x1C */ f32 unk1C;                           /* not used */
    /* 0x20 */ f32 forwardOffset;                   /* and ahead */
    /* 0x24 */ f32 sideSpeed;
    /* 0x28 */ f32 unk28;                           /* not used */
    /* 0x2C */ f32 forwardSpeed;
    /* 0x30 */ f32 size;
    /* 0x34 */ f32 growth;                          /* added to the size in each frame */
    /* 0x38 */ s32 isActive;
    /* 0x3C */ s32 age;
}; /* size 0x40 */

/* a drop of spray, or a splash behind the craft */
struct SprayParticle {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 velX;
    /* 0x10 */ f32 velY;
    /* 0x14 */ f32 velZ;
    /* 0x18 */ f32 size;
    /* 0x1C */ f32 strength;                        /* 0 to 1, splashes only */
    /* 0x20 */ s32 isActive;
    /* 0x24 */ s32 age;
}; /* size 0x28 */

/* the two ends of one line across the trail behind the craft */
struct WakeEdge {
    /* 0x00 */ f32 leftX;
    /* 0x04 */ f32 leftY;
    /* 0x08 */ f32 leftZ;
    /* 0x0C */ f32 rightX;
    /* 0x10 */ f32 rightY;
    /* 0x14 */ f32 rightZ;
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ f32 velZ;
    /* 0x24 */ s32 unk24;                           /* only set to 1 */
    /* 0x28 */ s32 age;
    /* 0x2C */ s32 unk2C;
}; /* size 0x30 */

/* the wake of one craft */
struct WakeState {
    /* 0x0000 */ struct WakeParticle wake[64];
    /* 0x1000 */ struct SprayParticle spray[64];
    /* 0x1A00 */ struct SprayParticle splash[4];
    /* 0x1AA0 */ struct WakeEdge edges[8];
    /* 0x1C20 */ s32 wakeCount;                     /* triangles written by Wake_BuildVertices */
    /* 0x1C24 */ s32 sprayCount;                    /* the same for the spray */
    /* 0x1C28 */ s32 unk1C28;                       /* not used */
    /* 0x1C2C */ s32 inWater;
    /* 0x1C30 */ s32 wasInWater;
    /* 0x1C34 */ s32 justLanded;                    /* in the water now, but not in the frame before */
    /* 0x1C38 */ s32 edgeHead;                      /* index of the oldest edge */
    /* 0x1C3C */ s32 airTime;                       /* frames out of the water */
    /* 0x1C40 */ s32 dampFrames;                    /* frames with half the power left */
    /* 0x1C44 */ s32 splashesLeft;                  /* splashes still to make, one a frame */
    /* 0x1C48 */ s32 nextSplash;
    /* 0x1C4C */ s32 isVisible;                     /* near the camera and in front of it */
    /* 0x1C50 */ s32 sprayRest;                     /* 0 to 24: rises while no spray is made */
    /* 0x1C54 */ s32 onLand;                        /* on the ground, above the water */
    /* 0x1C58 */ s32 useSandColor;                  /* from the ground until the craft is back in the water */
    /* 0x1C5C */ s32 volumeLeft;                    /* 0 to 127, players' craft only */
    /* 0x1C60 */ s32 volumeRight;
    /* 0x1C64 */ f32 power;
    /* 0x1C68 */ f32 lastSpeed;
    /* 0x1C6C */ f32 trailWidth;                    /* 0 to 32 */
    /* 0x1C70 */ f32 lastMoveY;                     /* vertical movement in the frame before */
}; /* size 0x1C74 */

struct Craft {
    /* 0x0000 */ u8 pad0[0x44];
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ f32 moveX;
    /* 0x0054 */ f32 moveY;
    /* 0x0058 */ f32 moveZ;
    /* 0x005C */ u8 pad5C[0x10];
    /* 0x006C */ f32 forwardX;
    /* 0x0070 */ f32 forwardY;
    /* 0x0074 */ f32 forwardZ;
    /* 0x0078 */ u8 pad78[0xC];
    /* 0x0084 */ f32 sideX;
    /* 0x0088 */ f32 sideY;
    /* 0x008C */ f32 sideZ;
    /* 0x0090 */ u8 pad90[0xAE8];
    /* 0x0B78 */ f32 velX;
    /* 0x0B7C */ f32 velY;
    /* 0x0B80 */ f32 velZ;
    /* 0x0B84 */ u8 padB84[0x6C];
    /* 0x0BF0 */ f32 shiftX;
    /* 0x0BF4 */ f32 shiftZ;
    /* 0x0BF8 */ u8 padBF8[0x54];
    /* 0x0C4C */ f32 groundHit;
    /* 0x0C50 */ u8 padC50[0x16];
    /* 0x0C66 */ u16 throttle;
    /* 0x0C68 */ u8 padC68[0x9B0];
    /* 0x1618 */ f32 frontBallVelX;
    /* 0x161C */ f32 frontBallVelY;
    /* 0x1620 */ f32 frontBallVelZ;
    /* 0x1624 */ u8 pad1624[0xA8];
    /* 0x16CC */ u16 ridesDolphin;
    /* 0x16CE */ u8 pad16CE[0x12];
    /* 0x16E0 */ u16 fallTimer;
    /* 0x16E2 */ u8 pad16E2[0x36];
}; /* size 0x1718 */

struct Camera {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ f32 eyeX;
    /* 0x050 */ f32 eyeY;
    /* 0x054 */ f32 eyeZ;
    /* 0x058 */ u8 pad58[0xC];
    /* 0x064 */ f32 forwardX;
    /* 0x068 */ f32 forwardY;
    /* 0x06C */ f32 forwardZ;
    /* 0x070 */ u8 pad70[0x9C];
}; /* size 0x10C */

struct RaceRider {
    /* 0x000 */ u8 pad0[0x2F4];
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ u8 pad2F8[0x80];
}; /* size 0x378 */

/* a place that makes a splash in each of the next frames */
struct SplashSource {
    /* 0x0 */ s32 framesLeft;
    /* 0x4 */ f32 posX;
    /* 0x8 */ f32 posY;
    /* 0xC */ f32 posZ;
}; /* size 0x10 */

/* a splash that belongs to no craft */
struct Splash {
    /* 0x00 */ s32 isActive;
    /* 0x04 */ s32 age;
    /* 0x08 */ f32 posX;
    /* 0x0C */ f32 posY;
    /* 0x10 */ f32 posZ;
    /* 0x14 */ f32 size;
}; /* size 0x18 */

struct UnkStruct_801AE948 {
    /* 0x0000 */ Gfx unk0[0x828];
    /* 0x4140 */ Mtx unk4140[66];
    /* 0x51C0 */ Vtx unk51C0[4][192];
    /* 0x81C0 */ Vtx unk81C0[192];
    /* 0x8DC0 */ Vtx unk8DC0[4][16];
    /* 0x91C0 */ Vtx unk91C0[4][16];
    /* 0x95C0 */ u8 pad95C0[0x1D30];
}; /* size 0xB2F0 */

extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
extern s32 gUnpausedFrames;
extern s32 gCourseID;
extern s32 gPlayers;
extern s32 gViewIndex;
extern f32 gSinTable[];
extern struct Craft gCrafts[];
extern s32 gRiders;
extern struct UnkStruct_801AE948 gScratchPools[2];
extern struct UnkStruct_801AE948 *gScratchPool;
extern Gfx *gScratchGfx;
extern s32 gScratchMtxCount;
extern struct RaceRider gRaceRiders[];
extern s16 gCurrentPauseMenuOption;
extern s32 gScreen;
extern struct Animal gAnimals[];
extern s32 gCameraIndexP1;
extern s32 gCameraIndexP2;
extern struct Camera gCameras[];
extern Gfx segment1_dl_514D0[];
extern Gfx segment1_dl_51580[];
extern u8 segment1_tex_47458[];
extern u8 spray_0[];
extern u8 spray_1[];
extern u8 spray_2[];
extern u8 spray_3[];
extern u8 spray_4[];
extern u8 spray_5[];
extern u8 spray_6[];
extern u8 spray_7[];
extern u8 spray_8[];
extern u8 spray_9[];
extern u8 spray_10[];
extern u8 wake_0[];
extern u8 wake_1[];
extern u8 wake_2[];
extern u8 wake_3[];
extern Mtx gIdentityMtxSeg;
extern struct UnkStruct_801AE948 gScratchPoolSeg;

/* .bss, 0x801D0790 to 0x801D7B70 */
s32 gWakeCount;                                     /* the craft, and on Dolphin Park the first dolphin */
struct WakeState gWakes[4];
struct Camera *gWakeCamera;                         /* camera of the wake at hand, then those of the two views */
struct Camera *gWakeCamera1;
struct Camera *gWakeCamera2;
f32 gWakeView1ForwardX;                             /* directions of the first view */
f32 gWakeView1ForwardY;
f32 gWakeView1ForwardZ;
f32 gWakeView1RightX;
f32 gWakeView1RightY;
f32 gWakeView1RightZ;
f32 gWakeView1UpX;
f32 gWakeView1UpY;
f32 gWakeView1UpZ;
f32 gWakeView2ForwardX;                             /* directions of the second view */
f32 gWakeView2ForwardY;
f32 gWakeView2ForwardZ;
f32 gWakeView2RightX;
f32 gWakeView2RightY;
f32 gWakeView2RightZ;
f32 gWakeView2UpX;
f32 gWakeView2UpY;
f32 gWakeView2UpZ;
f32 gWakePosX;                                      /* the craft at hand, from Wake_ReadCraft */
f32 gWakePosY;
f32 gWakePosZ;
f32 gWakeMoveX;                                     /* movement in one frame */
f32 gWakeMoveY;
f32 gWakeMoveZ;
f32 gWakeSpeed;                                     /* length of the movement */
f32 gWakeSideSpeed;                                 /* level speed to the side, never negative */
f32 gWakeTurnSpeed;                                 /* how much more a point 27 units ahead of the middle moves than the middle */
f32 gWakeForwardX;
f32 gWakeForwardY;
f32 gWakeForwardZ;
f32 gWakeRightX;
f32 gWakeRightY;
f32 gWakeRightZ;
f32 gWakeShiftX;                                    /* how far the craft was put elsewhere in this frame; its particles move along */
f32 gWakeShiftZ;
f32 gWakeWaterHeight;                               /* height of the water at the craft; on land a little above it */
s32 gWakeDolphinIndex;                              /* index in gAnimals */
s32 gWakeHasDolphin;
s32 D_801D7A0C;                                     /* copy of the craft's unk16E0; nothing reads it */
s32 gWakeOnDolphin;                                 /* the player rides a dolphin in place of a craft */
s32 gWakeCourseHasLand;                             /* a craft can be on the ground of this course */
struct Splash gSplashes[8];
s32 gSplashNext;
s32 gSplashFramesLeft;                              /* of Wake_StartSplash */
f32 gSplashPosX;
f32 gSplashPosY;
f32 gSplashPosZ;
struct SplashSource gBigSplashes[2];
s32 gBigSplashNext;
u64 gWakeUpdateTime;                                /* processor time of Wake_Update and Wake_Draw; nothing shows it */
u64 gWakeUpdateTimeMax;
u64 gWakeUpdateTimeTotal;
u64 gWakeUpdateTimeCount;
u64 gWakeDrawTime;
u64 gWakeDrawTimeMax;
u64 gWakeDrawTimeTotal;
u64 gWakeDrawTimeCount;
u64 gWakeTimeMax;
s32 gWakeParticlesMax;                              /* most wake triangles of the first player */
s32 gWakeGfxCount;                                  /* commands in the frame's display list, and the most there were */
s32 gWakeGfxCountMax;

void Wake_BuildVertices(s32 index);
void Wake_UpdateCraft(s32 index);

void Wake_ReadCraft(s32 index);
void Wake_StartSplash(f32 x, f32 y, f32 z);
void Wake_StartBigSplash(f32 x, f32 y, f32 z);
void Wake_AddSplash(f32 x, f32 y, f32 z, f32 size);
void Wake_UpdateSplashes(void);
void Wake_DrawSplashes(Gfx **gfxPtr);
void Wake_Update(void);
void Wake_DrawSplashPicture(Gfx **gfxPtr, f32 x0, f32 y0, f32 z0, f32 size, s32 picture);

struct WakeState *gWake = NULL;                     /* the wake at hand and its lists; the singular names walk through them */
struct WakeParticle *gWakeParticle = NULL;
struct WakeParticle *gWakeParticles = NULL;
struct SprayParticle *gSprayParticle = NULL;
struct SprayParticle *gSprayParticles = NULL;
struct SprayParticle *gCraftSplash = NULL;
struct SprayParticle *gCraftSplashes = NULL;
struct WakeEdge *gWakeEdge = NULL;
struct WakeEdge *gWakeEdges = NULL;
s32 gWakeRed = 255;                                 /* colour of the water on this course */
s32 gWakeGreen = 255;
s32 gWakeBlue = 255;
/* the colour for each course */
u8 gWakeColors[12][3] = {
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 227, 190 }, { 235, 235, 255 }, { 230, 255, 255 }, { 250, 250, 237 },
    { 168, 196, 204 }, { 255, 255, 255 }, { 230, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 },
};
s32 gWakeFirstInit = 1;
/* no code refers to these three */
s32 D_800E6DB8 = 0;
s32 D_800E6DBC = 4;
s32 D_800E6DC0 = 255;

/* copy the position, movement and direction of one craft into the globals that the rest of the file works
   with. Entry gRiders (the number of craft) is the first dolphin of Dolphin Park; its wake starts 96
   units ahead of the middle of its body. */
void Wake_ReadCraft(s32 index) {
    struct Craft *craft;
    struct Animal *dolphin;
    f32 x;
    f32 y;
    f32 z;
    f32 length;
    f32 rightX;
    f32 rightZ;
    s32 pad;

    if (gWakeHasDolphin != 0 && index == gRiders) {
        dolphin = &gAnimals[gWakeDolphinIndex];
        gWakeMoveX = dolphin->moveX;
        gWakeMoveY = dolphin->moveY;
        gWakeMoveZ = dolphin->moveZ;
        gWakeForwardX = dolphin->forwardX;
        gWakeForwardY = dolphin->forwardY;
        gWakeForwardZ = dolphin->forwardZ;
        gWakeRightX = -dolphin->forwardZ;
        gWakeRightY = dolphin->forwardY;
        gWakeRightZ = dolphin->forwardX;
        gWakePosX = dolphin->bodyX + (96.0f * gWakeForwardX);
        gWakePosY = dolphin->bodyY - 5.0f;
        gWakePosZ = dolphin->bodyZ + (96.0f * gWakeForwardZ);
        gWakeTurnSpeed = 0.0f;
        D_801D7A0C = 0;
        gWakeShiftX = gWakeShiftZ = 0.0f;
        gWakes[index].onLand = 0;
        gWakeOnDolphin = 0;
    } else {
        craft = &gCrafts[index];
        gWakePosX = craft->posX;
        gWakePosY = craft->posY - 8.0f;
        gWakePosZ = craft->posZ;
        gWakeMoveX = craft->velX;
        gWakeMoveY = craft->velY;
        gWakeMoveZ = craft->velZ;
        gWakeForwardX = craft->forwardX;
        gWakeForwardY = craft->forwardY;
        gWakeForwardZ = craft->forwardZ;
        gWakeRightX = -craft->sideX;
        gWakeRightY = -craft->sideY;
        gWakeRightZ = -craft->sideZ;
        x = craft->frontBallVelX - craft->moveX;
        y = craft->frontBallVelY - craft->moveY;
        z = craft->frontBallVelZ - craft->moveZ;
        gWakeTurnSpeed = sqrtf((x * x) + (y * y) + (z * z));
        D_801D7A0C = craft->fallTimer;
        gWakeShiftX = craft->shiftX;
        gWakeShiftZ = craft->shiftZ;
        if (gWakeCourseHasLand != 0 && craft->groundHit > 0.0f &&
            Wave_GetHeight(gWakePosX, gWakePosZ) + 4.0f < gWakePosY) {
            gWakes[index].onLand = 1;
        } else {
            gWakes[index].onLand = 0;
        }
        gWakeOnDolphin = craft->ridesDolphin;
        if (gWakeOnDolphin != 0) {
            gWakePosY += 2.0f;
        }
    }
    gWakeSpeed = sqrtf((gWakeMoveX * gWakeMoveX) + (gWakeMoveY * gWakeMoveY) + (gWakeMoveZ * gWakeMoveZ));
    if (gWakes[index].onLand == 0) {
        gWakeWaterHeight = Wave_GetHeight(gWakePosX, gWakePosZ);
        if (gWakePosY <= gWakeWaterHeight) {
            gWakes[index].useSandColor = 0;
        }
    } else {
        gWakePosY -= 2.0f;
        gWakeWaterHeight = gWakePosY + 12.0f;
        gWakes[index].useSandColor = 1;
    }
    length = sqrtf((gWakeRightX * gWakeRightX) + (gWakeRightZ * gWakeRightZ));
    if (length > 0.0f) {
        rightX = gWakeRightX / length;
        rightZ = gWakeRightZ / length;
        gWakeSideSpeed = (gWakeMoveX * rightX) + (gWakeMoveZ * rightZ);
        gWakeSideSpeed = gWakeSideSpeed >= 0.0f ? gWakeSideSpeed : -gWakeSideSpeed;
    } else {
        gWakeSideSpeed = sqrtf((gWakeMoveX * gWakeMoveX) + (gWakeMoveZ * gWakeMoveZ));
    }
}

/* clear every wake at the start of a race, pick the colour of the course and write the parts of the
   vertices that never change */
void Wake_Init(void) {
    s32 k;
    s32 i;
    s32 j;
    Vtx *vtx;
    s32 phase;

    if (gWakeFirstInit != 0) {
        gWakeFirstInit = 0;
    }
    gWakeCount = gRiders;
    Math_SeedRandomFromTime();
    gWakeUpdateTimeMax = gWakeUpdateTimeCount = gWakeUpdateTimeTotal = 0;
    gWakeDrawTimeMax = gWakeDrawTimeCount = gWakeDrawTimeTotal = 0;
    gWakeTimeMax = 0;
    gWakeParticlesMax = 0;
    gWakeGfxCountMax = 0;
    gWakeHasDolphin = gWakeDolphinIndex = 0;
    if (gCourseID == DOLPHIN_PARK) {
        gWakeHasDolphin = 1;
        for (k = 0; k < ANIMAL_MAX; k++) {
            if (gAnimals[k].type == ANIMAL_DOLPHIN) {
                gWakeDolphinIndex = k;
                break;
            }
        }
        if (gWakeCount < 4) {
            gWakeCount++;
        }
    }
    gWakeRed = gWakeColors[gCourseID][0];
    gWakeGreen = gWakeColors[gCourseID][1];
    gWakeBlue = gWakeColors[gCourseID][2];
    switch (gCourseID) {
        case DOLPHIN_PARK:
        case SUNNY_BEACH:
        case SUNSET_BAY:
        case TWILIGHT_CITY:
        case SOUTHERN_ISLAND:
            gWakeCourseHasLand = 1;
            break;
        case MARINE_FORTRESS:
        case DRAKE_LAKE:
        case PORT_BLUE:
        default:
            gWakeCourseHasLand = 0;
            break;
    }
    for (i = 0; i < gWakeCount; i++) {
        gWake = &gWakes[i];
        for (k = 63; k >= 0; k--) {
            gWake->wake[k].isActive = 0;
        }
        for (k = 63; k >= 0; k--) {
            gWake->spray[k].isActive = 0;
        }
        for (k = 3; k >= 0; k--) {
            gWake->splash[k].isActive = 0;
        }
    }
    for (i = 0; i < gWakeCount; i++) {
        Wake_ReadCraft(i);
        gWake = &gWakes[i];
        gWake->lastSpeed = 0.0f;
        gWake->trailWidth = 0.0f;
        gWake->airTime = 0;
        gWake->inWater = gWake->wasInWater = gWakePosY <= gWakeWaterHeight;
        gWake->dampFrames = gWake->splashesLeft = gWake->nextSplash = 0;
        gWake->edgeHead = 0;
        gWake->sprayRest = 0;
        gWake->onLand = gWake->useSandColor = 0;
        gWake->volumeLeft = gWake->volumeRight = 0;
        gWakeEdge = gWake->edges;
        for (k = 0; k < 8; k++) {
            gWakeEdge->unk24 = 1;
            gWakeEdge->age = 0;
            gWakeEdge->leftX = gWakeEdge->rightX = gWakePosX;
            gWakeEdge->leftY = gWakeEdge->rightY = gWakePosY;
            gWakeEdge->leftZ = gWakeEdge->rightZ = gWakePosZ;
            gWakeEdge->velX = gWakeEdge->velY = gWakeEdge->velZ = 0;
            gWakeEdge++;
        }
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            vtx = gScratchPools[j].unk51C0[i];
            for (k = 0; k < 192; k++) {
                phase = k % 3;
                if (phase == 0) {
                    vtx->v.tc[0] = 0x3C0;
                    vtx->v.tc[1] = 0x954;
                } else if (phase == 1) {
                    vtx->v.tc[0] = -0x13C;
                    vtx->v.tc[1] = 0;
                } else {
                    vtx->v.tc[0] = 0x8BC;
                    vtx->v.tc[1] = 0;
                }
                vtx->v.flag = 0;
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 255;
                vtx->v.cn[2] = 255;
                vtx++;
            }
            if (i == 0) {
                vtx = gScratchPools[j].unk81C0;
                for (k = 0; k < 192; k++) {
                    phase = k % 3;
                    if (phase == 0) {
                        vtx->v.tc[0] = 0;
                        vtx->v.tc[1] = 0x7C0;
                    } else if (phase == 1) {
                        vtx->v.tc[0] = 0xFC0;
                        vtx->v.tc[1] = 0x7C0;
                    } else {
                        vtx->v.tc[0] = 0;
                        vtx->v.tc[1] = -0x800;
                    }
                    vtx->v.flag = 0;
                    vtx->v.cn[0] = 255;
                    vtx->v.cn[1] = 255;
                    vtx->v.cn[2] = 255;
                    vtx++;
                }
            }
            vtx = gScratchPools[j].unk8DC0[i];
            for (k = 0; k < 16; k++) {
                phase = k % 4;
                if (phase == 0) {
                    vtx->v.tc[0] = 0;
                    vtx->v.tc[1] = 0x7C0;
                } else if (phase == 1) {
                    vtx->v.tc[0] = 0x7C0;
                    vtx->v.tc[1] = 0x7C0;
                } else if (phase == 2) {
                    vtx->v.tc[0] = 0x7C0;
                    vtx->v.tc[1] = 0;
                } else {
                    vtx->v.tc[0] = 0;
                    vtx->v.tc[1] = 0;
                }
                vtx->v.flag = 0;
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 255;
                vtx->v.cn[2] = 255;
                vtx->v.cn[3] = 255;
                vtx++;
            }
            vtx = gScratchPools[j].unk91C0[i];
            for (k = 0; k < 16; k++) {
                if (k & 1) {
                    vtx->v.tc[0] = 0;
                } else {
                    vtx->v.tc[0] = 0x7C0;
                }
                vtx->v.tc[1] = (((k / 2) * 63) / 7) << 6;
                vtx->v.flag = 0;
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 255;
                vtx->v.cn[2] = 255;
                vtx->v.cn[3] = 255;
                vtx++;
            }
        }
    }
    for (k = 0; k < 8; k++) {
        gSplashes[k].isActive = 0;
    }
    gSplashNext = gSplashFramesLeft = 0;
    gSplashPosX = gSplashPosY = gSplashPosZ = 0.0f;
    for (k = 0; k < 2; k++) {
        gBigSplashes[k].framesLeft = 0;
        gBigSplashes[k].posX = gBigSplashes[k].posY = gBigSplashes[k].posZ = 0.0f;
    }
    gBigSplashNext = 0;
}

/* start splashes at a place, one in each of the next four frames */
void Wake_StartSplash(f32 x, f32 y, f32 z) {
    gSplashFramesLeft = 4;
    gSplashPosX = x;
    gSplashPosY = y;
    gSplashPosZ = z;
}

/* the same with pictures up to twice as large; two such places can run at once */
void Wake_StartBigSplash(f32 x, f32 y, f32 z) {
    struct SplashSource *source = &gBigSplashes[gBigSplashNext];

    source->framesLeft = 4;
    source->posX = x;
    source->posY = y;
    source->posZ = z;
    gBigSplashNext++;
    gBigSplashNext %= 2;
}

/* add one splash picture that lasts eight frames */
void Wake_AddSplash(f32 x, f32 y, f32 z, f32 size) {
    struct Splash *splash = &gSplashes[gSplashNext];

    splash->isActive = 1;
    splash->age = 0;
    splash->posX = x;
    splash->posY = y;
    splash->posZ = z;
    splash->size = size;
    gSplashNext++;
    gSplashNext %= 8;
}

/* let the running places make new splashes, and age all of them */
void Wake_UpdateSplashes(void) {
    struct Splash *splash;
    s32 i;

    if (gSplashFramesLeft > 0) {
        gSplashFramesLeft--;
        Wake_AddSplash(Math_RandomF32(32.0f) + (gSplashPosX - 16.0f), Math_RandomF32(4.0f) + (gSplashPosY - 2.0f),
                      Math_RandomF32(32.0f) + (gSplashPosZ - 16.0f), ((f32) gSplashFramesLeft * 0.2f) + 1.2f);
    }
    for (i = 0; i < 2; i++) {
        if (gBigSplashes[i].framesLeft > 0) {
            gBigSplashes[i].framesLeft--;
            Wake_AddSplash((gBigSplashes[i].posX - 16.0f) + Math_RandomF32(32.0f),
                          (gBigSplashes[i].posY - 2.0f) + Math_RandomF32(4.0f),
                          (gBigSplashes[i].posZ - 16.0f) + Math_RandomF32(32.0f), Math_RandomF32(2.0f) + 2);
        }
    }
    for (i = 0; i < 8; i++) {
        splash = &gSplashes[i];
        if (splash->isActive != 0) {
            splash->age++;
            if (splash->age >= 8) {
                splash->isActive = 0;
            }
        }
    }
}

/* draw the splashes, each turned towards the camera; the picture follows from the age */
void Wake_DrawSplashes(Gfx **gfxPtr) {
    struct Camera *camera;
    f32 x;
    f32 y;
    f32 z;
    f32 upX;
    f32 upZ;
    u8 *image;
    Gfx *gfx;
    s32 i;
    struct Splash *splash;
    f32 mtx[4][4];
    s32 pad[2];

    gfx = *gfxPtr;
    gSPDisplayList(gfx++, segment1_dl_514D0);
    gDPSetCombineLERP(gfx++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0,
                      TEXEL0, 0, SHADE, 0);
    gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    gDPSetEnvColor(gfx++, gWakeRed, gWakeGreen, gWakeBlue, 255);
    if (gViewIndex == 0) {
        camera = &gCameras[gCameraIndexP1];
    } else {
        camera = &gCameras[gCameraIndexP2];
    }
    for (i = 0; i < 8; i++) {
        splash = &gSplashes[i];
        if (splash->isActive == 0) {
            continue;
        }
        x = camera->eyeX - splash->posX;
        y = camera->eyeY - splash->posY;
        z = camera->eyeZ - splash->posZ;
        if (x != 0.0f || z != 0.0f) {
            upX = 1.0f;
            upZ = 0.0f;
        } else {
            upX = 0.0f;
            upZ = 1.0f;
        }
        Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, x, y, z, 0.0f, upX, upZ, splash->posX,
                      splash->posY, splash->posZ);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount++], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        Math_MtxScale(&gScratchPool->unk4140[gScratchMtxCount], splash->size, splash->size,
                      splash->size);
        gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount++], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        switch (splash->age) {
            default:
            case 1:
                image = spray_4;
                break;
            case 2:
                image = spray_5;
                break;
            case 3:
                image = spray_6;
                break;
            case 4:
                image = spray_7;
                break;
            case 5:
                image = spray_8;
                break;
            case 6:
                image = spray_9;
                break;
            case 7:
                image = spray_10;
                break;
        }
        gDPLoadTextureBlock(gfx++, image, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_NOMIRROR,
                            G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_51580);
    }
    *gfxPtr = gfx;
}

/* write the vertices of one craft's wake for this frame: a triangle per wake particle, a triangle per spray
   drop (first player only), a square per splash and the strip of the trail. With two players the wake and
   the splashes are built once for each camera. */
void Wake_BuildVertices(s32 index) {
    s32 i;
    s32 alpha;
    Vtx *vtx;
    f32 size;
    f32 x;
    f32 y;
    f32 z;
    f32 length;
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 half;
    s32 edgeIndex;
    s32 pad[2];
    f32 crossX;
    f32 crossY;
    f32 crossZ;
    s32 pad2;

    gWake->wakeCount = 0;
    vtx = gScratchPool->unk51C0[index];
    gWakeParticle = &gWakeParticles[63];
    for (i = 63; i >= 0; i--) {
        if (gWakeParticle->isActive != 0) {
            alpha = 255 - (gWakeParticle->age * 24);
            if (alpha < 0) {
                alpha = 0;
            }
            size = gWakeParticle->size;
            if (gWakeHasDolphin != 0 && index == gRiders) {
                size *= 2.0f;
            }
            x = gWakeParticle->velX;
            y = gWakeParticle->velY;
            z = gWakeParticle->velZ;
            length = sqrtf((x * x) + (y * y) + (z * z));
            if (length > 0.0f) {
                x /= length;
                y /= length;
                z /= length;
            }
            half = size * 1.2f;
            vtx->v.ob[0] = gWakeParticle->posX + (half * x);
            vtx->v.ob[1] = gWakeParticle->posY + (half * y);
            vtx->v.ob[2] = gWakeParticle->posZ + (half * z);
            vtx->v.cn[3] = alpha;
            vtx++;
            Vec_CrossNormalized(gWakeParticle->posX - gWakeCamera1->eyeX, gWakeParticle->posY - gWakeCamera1->eyeY,
                          gWakeParticle->posZ - gWakeCamera1->eyeZ, x, y, z, &crossX, &crossY, &crossZ);
            half = size * 0.5f;
            vtx->v.ob[0] = (posX = half * crossX) + gWakeParticle->posX;
            vtx->v.ob[1] = (posY = half * crossY) + gWakeParticle->posY;
            vtx->v.ob[2] = (posZ = half * crossZ) + gWakeParticle->posZ;
            vtx->v.cn[3] = alpha;
            vtx++;
            vtx->v.ob[0] = gWakeParticle->posX - posX;
            vtx->v.ob[1] = gWakeParticle->posY - posY;
            vtx->v.ob[2] = gWakeParticle->posZ - posZ;
            vtx->v.cn[3] = alpha;
            vtx++;
            gWake->wakeCount++;
        }
        gWakeParticle--;
    }
    if (gPlayers == 2) {
        vtx = gScratchPool->unk51C0[index + 2];
        gWakeParticle = &gWakeParticles[63];
        for (i = 63; i >= 0; i--) {
            if (gWakeParticle->isActive != 0) {
                alpha = 255 - (gWakeParticle->age * 24);
                if (alpha < 0) {
                    alpha = 0;
                }
                size = gWakeParticle->size;
                vtx->v.cn[3] = alpha;
                x = gWakeParticle->velX;
                y = gWakeParticle->velY;
                z = gWakeParticle->velZ;
                length = sqrtf((x * x) + (y * y) + (z * z));
                if (length > 0.0f) {
                    x /= length;
                    y /= length;
                    z /= length;
                }
                half = size * 1.2f;
                vtx->v.ob[0] = gWakeParticle->posX + (half * x);
                vtx->v.ob[1] = gWakeParticle->posY + (half * y);
                vtx->v.ob[2] = gWakeParticle->posZ + (half * z);
                vtx->v.cn[3] = alpha;
                vtx++;
                Vec_CrossNormalized(gWakeParticle->posX - gWakeCamera2->eyeX, gWakeParticle->posY - gWakeCamera2->eyeY,
                              gWakeParticle->posZ - gWakeCamera2->eyeZ, x, y, z, &crossX, &crossY, &crossZ);
                half = size * 0.5f;
                vtx->v.ob[0] = gWakeParticle->posX + (half * crossX);
                vtx->v.ob[1] = gWakeParticle->posY + (half * crossY);
                vtx->v.ob[2] = gWakeParticle->posZ + (half * crossZ);
                vtx->v.cn[3] = alpha;
                vtx++;
                vtx->v.ob[0] = gWakeParticle->posX - (half * crossX);
                vtx->v.ob[1] = gWakeParticle->posY - (half * crossY);
                vtx->v.ob[2] = gWakeParticle->posZ - (half * crossZ);
                vtx->v.cn[3] = alpha;
                vtx++;
            }
            gWakeParticle--;
        }
    }
    gWake->sprayCount = 0;
    if (index == gPlayer1Craft) {
        vtx = gScratchPool->unk81C0;
        gSprayParticle = &gSprayParticles[63];
        for (i = 63; i >= 0; i--) {
            if (gSprayParticle->isActive != 0) {
                size = gSprayParticle->size;
                alpha = 255 - (gSprayParticle->age * 32);
                if (alpha < 0) {
                    alpha = 0;
                }
                posX = gSprayParticle->posX;
                vtx->v.ob[0] = posX;
                posY = gSprayParticle->posY;
                vtx->v.ob[1] = posY;
                posZ = gSprayParticle->posZ;
                vtx->v.ob[2] = posZ;
                vtx->v.cn[3] = alpha;
                vtx++;
                vtx->v.ob[0] = (gWakeView1RightX * size) + posX;
                vtx->v.ob[1] = (gWakeView1RightY * size) + posY;
                vtx->v.ob[2] = (gWakeView1RightZ * size) + posZ;
                vtx->v.cn[3] = alpha;
                vtx++;
                vtx->v.ob[0] = (gWakeView1UpX * size) + posX;
                vtx->v.ob[1] = (gWakeView1UpY * size) + posY;
                vtx->v.ob[2] = (gWakeView1UpZ * size) + posZ;
                vtx->v.cn[3] = alpha;
                vtx++;
                gWake->sprayCount++;
            }
            gSprayParticle--;
        }
    }
    vtx = gScratchPool->unk8DC0[index];
    gCraftSplash = gCraftSplashes;
    for (i = 0; i < 4; i++) {
        if (gCraftSplash->isActive != 0) {
            posX = gCraftSplash->posX;
            posY = gCraftSplash->posY;
            posZ = gCraftSplash->posZ;
            size = gCraftSplash->size;
            if (gWakeHasDolphin != 0 && index == gRiders) {
                size *= 2.0f;
            }
            half = size / 2;
            posX -= half * (gWakeView1RightX + gWakeView1UpX);
            posY -= half * (gWakeView1RightY + gWakeView1UpY);
            posZ -= half * (gWakeView1RightZ + gWakeView1UpZ);
            vtx->v.ob[0] = posX;
            vtx->v.ob[1] = posY;
            vtx->v.ob[2] = posZ;
            vtx++;
            vtx->v.ob[0] = (size * gWakeView1RightX) + posX;
            vtx->v.ob[1] = (size * gWakeView1RightY) + posY;
            vtx->v.ob[2] = (size * gWakeView1RightZ) + posZ;
            vtx++;
            vtx->v.ob[0] = ((gWakeView1RightX + gWakeView1UpX) * size) + posX;
            vtx->v.ob[1] = ((gWakeView1RightY + gWakeView1UpY) * size) + posY;
            vtx->v.ob[2] = ((gWakeView1RightZ + gWakeView1UpZ) * size) + posZ;
            vtx++;
            vtx->v.ob[0] = (size * gWakeView1UpX) + posX;
            vtx->v.ob[1] = (size * gWakeView1UpY) + posY;
            vtx->v.ob[2] = (size * gWakeView1UpZ) + posZ;
            vtx++;
        }
        gCraftSplash++;
    }
    if (gPlayers == 2) {
        vtx = gScratchPool->unk8DC0[index + 2];
        gCraftSplash = gCraftSplashes;
        for (i = 0; i < 4; i++) {
            if (gCraftSplash->isActive != 0) {
                posX = gCraftSplash->posX;
                posY = gCraftSplash->posY;
                posZ = gCraftSplash->posZ;
                size = gCraftSplash->size;
                half = size / 2;
                posX -= half * (gWakeView2RightX + gWakeView2UpX);
                posY -= half * (gWakeView2RightY + gWakeView2UpY);
                posZ -= half * (gWakeView2RightZ + gWakeView2UpZ);
                vtx->v.ob[0] = posX;
                vtx->v.ob[1] = posY;
                vtx->v.ob[2] = posZ;
                vtx++;
                vtx->v.ob[0] = (size * gWakeView2RightX) + posX;
                vtx->v.ob[1] = (size * gWakeView2RightY) + posY;
                vtx->v.ob[2] = (size * gWakeView2RightZ) + posZ;
                vtx++;
                vtx->v.ob[0] = ((gWakeView2RightX + gWakeView2UpX) * size) + posX;
                vtx->v.ob[1] = ((gWakeView2RightY + gWakeView2UpY) * size) + posY;
                vtx->v.ob[2] = ((gWakeView2RightZ + gWakeView2UpZ) * size) + posZ;
                vtx++;
                vtx->v.ob[0] = (size * gWakeView2UpX) + posX;
                vtx->v.ob[1] = (size * gWakeView2UpY) + posY;
                vtx->v.ob[2] = (size * gWakeView2UpZ) + posZ;
                vtx++;
            }
            gCraftSplash++;
        }
    }
    vtx = gScratchPool->unk91C0[index];
    for (i = 7; i >= 0; i--) {
        edgeIndex = gWake->edgeHead + i;
        gWakeEdge = &gWakeEdges[edgeIndex % 8];
        alpha = 255 - ((gWakeEdge->age + 1) * 32);
        if (alpha < 0) {
            alpha = 0;
        }
        vtx->v.ob[0] = gWakeEdge->leftX;
        vtx->v.ob[1] = gWakeEdge->leftY;
        vtx->v.ob[2] = gWakeEdge->leftZ;
        vtx->v.cn[3] = 255;
        vtx++;
        vtx->v.ob[0] = gWakeEdge->rightX;
        vtx->v.ob[1] = gWakeEdge->rightY;
        vtx->v.ob[2] = gWakeEdge->rightZ;
        vtx->v.cn[3] = 255;
        vtx++;
        gWakeEdge->age++;
    }
}

/* Move the particles of one craft's wake and make new ones. How much water it throws up follows from its
   speed, its change of speed, its sideways speed and its turn, and is split between the left and the right side;
   the same numbers give the volume of the wake's sound. Wakes that are far away or behind the camera make fewer
   particles or none. isFullWake is set in modes 4 and 10 of gScreen, where a craft always counts as in the
   water and is drawn in full detail. */
/* The match depends on how each constant is written. The compiler keeps constants with different
   text (1.0f, 1.f, 1.00f and the integer 1) apart, and which of them share a register follows
   from that. The two empty tests leave no instructions, but they are needed as well. */
void Wake_UpdateCraft(s32 index) {
    s32 i;
    s32 count;
    s32 j;
    s32 level;
    s32 isSplit;
    s32 isFullWake;
    s32 visible;
    s32 half;
    s32 alpha;
    s32 particleCount;
    s32 pad1;
    s32 pad2;
    s32 isLocal;
    f32 x;
    f32 y;
    f32 z;
    f32 length;
    f32 speed;
    f32 base;
    f32 extra;
    f32 low;
    f32 radius;
    f32 shape;
    f32 dot;
    f32 distance;
    f32 absDot;
    f32 clamped;
    f32 offsetX;
    f32 ratio;
    f32 back;
    f32 growth;
    f32 steps;
    f32 loss;
    f32 rise;
    f32 power;
    f32 left;
    f32 right;
    f32 heading;
    f32 angle;
    f32 step;
    f32 gain;
    f32 pad5[4];
    f32 sideways;
    f32 scale;
    f32 pad6;
    f32 dirX;
    f32 dirZ;
    f32 pad7[2];
    f32 sideX;
    f32 sideY;
    f32 sideZ;

    isLocal = index == gPlayer1Craft || (gPlayers == 2 && index == gPlayer2Craft);
    isSplit = gPlayers == 2 && gScreen == 1;
    isFullWake = gScreen == 4 || gScreen == 10;
    offsetX = gWakePosX - gWakeCamera->eyeX;
    y = gWakePosY - gWakeCamera->eyeY;
    z = gWakePosZ - gWakeCamera->eyeZ;
    distance = sqrtf((offsetX * offsetX) + (y * y) + (z * z));
    level = 0;
    gWake->isVisible = 0;
    if (isSplit) {
        gWake->isVisible = 1;
        level = 1;
    } else if (distance < 800.0f && distance > 16.0f) {
        offsetX /= distance;
        y /= distance;
        z /= distance;
        if (gPlayers == 2 || (offsetX * gWakeView1ForwardX) + (y * gWakeView1ForwardY) + (z * gWakeView1ForwardZ) > 0.707107f) {
            gWake->isVisible = 1;
            if (isFullWake || (gPlayers == 1 && index == gPlayer1Craft && gRaceRiders[index].finished != 0)) {
                if (distance < 200.0f) {
                    level = 3;
                } else if (distance < 400.0f) {
                    level = 2;
                } else {
                    level = 1;
                }
            } else {
                if (distance < 200.0f || gScreen == 0) {
                    level = 2;
                } else if (distance < 400.0f) {
                    level = 1;
                }
            }
        }
    }
    if (isFullWake) {
        level = 3;
    }
    if (gWakeHasDolphin != 0 && index == gRiders && level < 2) {
        level = 2;
    }
    if (gWakeMoveX != 0.0f || gWakeMoveZ != 0.0f) {
        Vec_CrossNormalized(gWakeMoveX, gWakeMoveY, gWakeMoveZ, 0.0f, 1.f, 0.0f, &sideX, &sideY, &sideZ);
    } else {
        sideX = 1.00f;
        sideY = sideZ = 0.0f;
    }
    sqrtf((gWakeRightX * gWakeRightX) + (gWakeRightZ * gWakeRightZ));
    length = sqrtf((gWakeForwardX * gWakeForwardX) + (gWakeForwardZ * gWakeForwardZ));
    if (length > 0.0f) {
        dirX = gWakeForwardX / length;
        dirZ = gWakeForwardZ / length;
    } else {
        dirX = dirZ = 0.0f;
    }
    speed = sqrtf((gWakeMoveX * gWakeMoveX) + (gWakeMoveZ * gWakeMoveZ));
    if (length > 0.0f && speed > 0.0f) {
        dot = ((gWakeForwardX * gWakeMoveX) + (gWakeForwardZ * gWakeMoveZ)) / length / speed;
    } else {
        dot = 1.f;
    }
    if (gWakeSpeed < 8) {
        scale = 8 - gWakeSpeed;
        clamped = (gWakeTurnSpeed * scale) + dot;
        if (clamped > 1.f) {
            clamped = 1.f;
        }
    } else {
        clamped = dot;
    }
    absDot = dot >= 0 ? dot : -dot;
    gWake->wasInWater = gWake->inWater;
    if (!isFullWake) {
        gWake->inWater = gWakePosY <= gWakeWaterHeight;
    } else {
        gWake->inWater = 1;
    }
    gWake->justLanded = gWake->wasInWater == 0 && gWake->inWater != 0;
    if (gWake->inWater != 0) {
        gWake->airTime = 0;
    } else if (gWake->airTime < 0x7FFF) {
        gWake->airTime++;
    }
    gWakeParticle = &gWakeParticles[63];
    for (i = 63; i >= 0; i--) {
        if (gWakeParticle->isActive != 0) {
            alpha = 255 - (gWakeParticle->age * 24);
            if (alpha < 0) {
                alpha = 0;
            }
            gWakeParticle->age++;
            gWakeParticle->size += gWakeParticle->growth;
            if (gWakeParticle->size > 128.0f) {
                gWakeParticle->size = 128.0f;
            }
            gWakeParticle->forwardOffset += gWakeParticle->forwardSpeed;
            gWakeParticle->posX = (gWakeParticle->sideOffset * gWakeRightX) + gWakePosX + (gWakeParticle->forwardOffset * gWakeForwardX);
            gWakeParticle->posZ = (gWakeParticle->sideOffset * gWakeRightZ) + gWakePosZ + (gWakeParticle->forwardOffset * gWakeForwardZ);
            gWakeParticle->velX = (gWakeParticle->sideSpeed * gWakeRightX) + (gWakeParticle->forwardSpeed / 2.0f * gWakeForwardX);
            gWakeParticle->velZ = (gWakeParticle->sideSpeed * gWakeRightZ) + (gWakeParticle->forwardSpeed / 2.0f * gWakeForwardZ);
            if (gWake->onLand != 0) {
                gWakeParticle->posY = gWakePosY + 4 - gWakeParticle->growth;
                gWakeParticle->velY -= 0.5f;
            } else {
                gWakeParticle->velY -= 1.0f;
            }
            if ((gWakeParticle->posY < gWakeWaterHeight - 16 && gWakeParticle->velY < 0.0f) || gWakeParticle->velY <= 0.0f ||
                alpha == 0) {
                gWakeParticle->isActive = 0;
            }
        }
        gWakeParticle--;
    }
    if (index == gPlayer1Craft) {
        gSprayParticle = &gSprayParticles[63];
        for (i = 63; i >= 0; i--) {
            if (gSprayParticle->isActive != 0) {
                gSprayParticle->age++;
                gSprayParticle->posX += gSprayParticle->velX + gWakeShiftX;
                gSprayParticle->posY += gSprayParticle->velY;
                if (gSprayParticle->posY < gWakeWaterHeight) {
                    gSprayParticle->isActive = 0;
                }
                gSprayParticle->posZ += gSprayParticle->velZ + gWakeShiftZ;
                gSprayParticle->velY -= 1.0f;
            }
            gSprayParticle--;
        }
    }
    gCraftSplash = &gCraftSplashes[3];
    for (i = 3; i >= 0; i--) {
        if (gCraftSplash->isActive != 0) {
            gCraftSplash->posX += gCraftSplash->velX + gWakeShiftX;
            gCraftSplash->posY += gCraftSplash->velY;
            gCraftSplash->posZ += gCraftSplash->velZ + gWakeShiftZ;
            gCraftSplash->age++;
            if (gCraftSplash->age >= 8) {
                gCraftSplash->isActive = 0;
            }
        }
        gCraftSplash--;
    }
    for (i = 7; i >= 0; i--) {
        j = gWake->edgeHead + i;
        gWakeEdge = &gWakeEdges[j % 8];
        gWakeEdge->age++;
        gWakeEdge->leftX += gWakeEdge->velX;
        gWakeEdge->leftZ += gWakeEdge->velZ;
        gWakeEdge->rightX += gWakeEdge->velX;
        gWakeEdge->rightZ += gWakeEdge->velZ;
    }
    if (isFullWake) {
        if (gWakeSpeed < 10.0f) {
            base = gWakeSpeed * 5;
        } else {
            base = ((gWakeSpeed - 10.0f) * 0.6f) + 50.0f;
        }
    } else {
        if (gWakeSpeed < 10.0f) {
            base = gWakeSpeed * 3;
        } else {
            base = ((gWakeSpeed - 10.0f) * 0.6f) + 30.0f;
        }
    }
    if (isFullWake || !isLocal) {
        extra = 0.0f;
    } else {
        extra = (8.f - gWakeSpeed) * 7.5f * gWakeTurnSpeed;
        if (extra < 0.0f) {
            extra = 0.0f;
        }
    }
    gWake->power = ((gWakeSpeed >= gWake->lastSpeed ? gWakeSpeed - gWake->lastSpeed
                                                                  : -(gWakeSpeed - gWake->lastSpeed)) * 1.5f) + base + (2.0f * gWakeSideSpeed) + extra;
    length = gWake->power / 50.0f * 4;
    gWake->lastSpeed = gWakeSpeed;
    if (gWake->inWater == 0 || gWake->isVisible == 0) {
        length = 0.0f;
        gWake->splashesLeft = 0;
    } else if (gWake->justLanded != 0 && (gWakeMoveY >= 0 ? gWakeMoveY : -gWakeMoveY) > 1) {
        gWake->dampFrames = 0;
        length *= 2.0f;
        if (gWakeMoveY < 0.0f) {
            gWake->splashesLeft = 4;
        } else {
            gWake->splashesLeft = 2;
        }
    } else if (gWake->lastMoveY < 0.0f && gWakeMoveY > 0.0f) {
        gWake->dampFrames = 2;
    } else if (gWake->lastMoveY > 0.0f && gWakeMoveY < 0.0f) {
        length *= 1.2f;
        gWake->dampFrames = 0;
    }
    if (gWake->onLand != 0) {
        length *= 1.2f;
        if (index < gRiders && gCrafts[index].throttle != 0) {
            gWake->splashesLeft = 1;
        }
    }
    gWake->lastMoveY = gWakeMoveY;
    if (gWake->dampFrames != 0) {
        gWake->dampFrames--;
        length /= 2.0f;
    }
    if (!isSplit && level < 2 && (gUnpausedFrames & 1)) {
        visible = 0;
    } else if (isSplit && (gUnpausedFrames & 1)) {
        visible = 0;
    } else {
        visible = 1;
    }
    if (gWake->justLanded == 0 && gWakePosY < gWakeWaterHeight - 16) {
        visible = 0;
    }
    power = length;
    if (dot * dot < 1.0f) {
        length = sqrtf(1.0f - (dot * dot));
    } else {
        length = 0.0f;
    }
    speed = (gWakeForwardZ * gWakeMoveX) - (gWakeForwardX * gWakeMoveZ);
    if (speed >= 0.0f) {
        ratio = (length / 2.0f) + 0.5f;
    } else {
        ratio = 0.5f - (length * 0.5f);
    }
    left = 2.0f * (power * ratio);
    loss = 1.0f - ratio;
    right = 2.0f * (power * loss);
    if (power > 0.1f && visible && level != 0) {
        if (!isSplit) {
            if (level == 3) {
                particleCount = 6;
            } else {
                particleCount = 4;
            }
        } else {
            particleCount = 4;
        }
        if (index == gPlayer1Craft || (gPlayers == 2 && index == gPlayer2Craft)) {
            if (left > 4.f) {
                if ((gWake->volumeLeft = left / 8.0f * 127.0f) >= 128) {
                    gWake->volumeLeft = 127;
                }
            } else {
                gWake->volumeLeft = 0;
            }
            if (right > 4.f) {
                if ((gWake->volumeRight = right / 8.0f * 127.0f) >= 128) {
                    gWake->volumeRight = 127;
                }
            } else {
                gWake->volumeRight = 0;
            }
        }
        angle = Math_Atan2(gWakeForwardZ, gWakeForwardX);
        if (particleCount >= 3) {
            angle -= 90.0f;
        } else {
            angle -= 67.5f;
        }
        if (particleCount >= 3) {
            step = 90.0f / (particleCount - 2);
        } else {
            step = 90.0f;
        }
        angle += Math_RandomF32(32.0f) - 16.0f;
        power = left;
        count = 0;
        gWakeParticle = &gWakeParticles[63];
        for (i = 63; i >= 0; i--) {
            if (gWakeParticle->isActive == 0) {
                gWakeParticle->isActive = 1;
                gWakeParticle->age = 0;
                half = particleCount / 2;
                growth = power * 1.2f;
                steps = half - 1;
                if (count < half) {
                    length = half - count - 1;
                } else {
                    length = count - half;
                }
                shape = length / steps;
                low = ratio < 1.0f - ratio ? ratio : 1.0f - ratio;
                shape = (2.0f * ((shape - 1.0f) * low)) + 1.0f;
                gWakeParticle->size = ((shape + 0.5f) * power) + 2.0f;
                gWakeParticle->growth = growth;
                back = 32.0f - (shape * 16) - ((1.0f - clamped) * 16 * 0.5f);
                if (count < half) {
                    x = -1.0f;
                } else {
                    x = 1.0f;
                }
                sideways = power / 1.6f * 3.2f;
                y = (power / 1.5f * shape) + 8.0f + ((1.0f - absDot) * power * 0.5f);
                z = ((1.0f - clamped) * 8.0f * 0.5f) + -6.0f;
                if (dot != clamped) {
                    z += 2.0f;
                }
                if (gWake->onLand != 0) {
                    sideways /= 32.0f;
                    y /= 6;
                    z /= 3.0f;
                }
                if (isFullWake) {
                    gWakeParticle->size += 14.0f;
                    gWakeParticle->growth = power;
                    back -= 4.0f;
                }
                gWakeParticle->sideOffset = ((shape * 6.0f) + 6.0f) * x;
                gWakeParticle->forwardOffset = back;
                gWakeParticle->posX = (gWakeParticle->sideOffset * gWakeRightX) + gWakePosX + (gWakeParticle->forwardOffset * gWakeForwardX);
                gWakeParticle->posZ = (gWakeParticle->sideOffset * gWakeRightZ) + gWakePosZ + (gWakeParticle->forwardOffset * gWakeForwardZ);
                gWakeParticle->posY = gWakePosY + 4 - power;
                gWakeParticle->sideSpeed = sideways * x;
                gWakeParticle->forwardSpeed = z * 1.2f;
                gWakeParticle->velX = (gWakeParticle->sideSpeed * gWakeRightX) + (gWakeParticle->forwardSpeed / 2.0f * gWakeForwardX);
                gWakeParticle->velZ = (gWakeParticle->sideSpeed * gWakeRightZ) + (gWakeParticle->forwardSpeed / 2.0f * gWakeForwardZ);
                gWakeParticle->velY = (Math_RandomF32(0.5f) + 1) * y;
                count++;
                if (count >= particleCount) {
                    break;
                }
                if (count == half) {
                    angle += 90;
                    power = right;
                    if (particleCount == 2) {
                        angle += 45.0f;
                    }
                } else {
                    angle += step;
                }
            }
            gWakeParticle--;
        }
        if (particleCount != 0) {}
    }
    if (index == gPlayer1Craft && gPlayers == 1) {
        heading = Math_Atan2(gWakeForwardZ, gWakeForwardX);
        level = 8;
        half = level / 2;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                power = left;
                angle = heading - 90;
                step = 45.0f / (level - 1);
            } else {
                power = right;
                angle = heading + 90;
                step = -45.0f / (level - 1);
            }
            visible = power >= 3.0f && ((absDot < 0.94f && gWake->sprayRest != 0) || gWake->justLanded != 0);
            if (visible && gWake->sprayRest != 0 && gWake->justLanded == 0) {
                gWake->sprayRest--;
            }
            if (!visible) {
                gWake->sprayRest++;
                if (gWake->sprayRest > 24) {
                    gWake->sprayRest = 24;
                }
            } else {
                count = 0;
                gSprayParticle = &gSprayParticles[63];
                for (i = 63; i >= 0; i--) {
                    if (gSprayParticle->isActive == 0) {
                        gSprayParticle->isActive = 1;
                        gSprayParticle->age = 0;
                        gain = power * 0.5f;
                        rise = 2.0f * power;
                        gSprayParticle->size = Math_RandomF32(power / 3.0f) + 1.0f;
                        gSprayParticle->strength = 0.0f;
                        if (count < half) {
                            length = half - count - 1;
                        } else {
                            length = count - half;
                        }
                        shape = length / (half - 1);
                        low = ratio < 1.0f - ratio ? ratio : 1.0f - ratio;
                        length = (shape - 1.0f) * low;
                        shape = (2.0f * length) + 1.0f;
                        radius = 24.0f + power - (shape * 8.0f);
                        back = 32.0f + power;
                        gSprayParticle->posX = (gSinTable[((s32) (angle / 360.0f * 4096.0f) + 0x400) & 0xFFF] * radius) +
                                           (gWakePosX - (dirX * back));
                        gSprayParticle->posY = Math_RandomF32(power) + (gWakePosY + 8.00f) + rise;
                        gSprayParticle->posZ = (gSinTable[(s32) (angle / 360.0f * 4096.0f) & 0xFFF] * radius) +
                                           (gWakePosZ - (dirZ * back));
                        z = Math_RandomF32(gain);
                        speed = Math_RandomF32(gain);
                        gSprayParticle->velX = (gSinTable[((s32) (angle / 360.0f * 4096.0f) + 0x400) & 0xFFF] * z) + (gWakeMoveX * 0.8);
                        gSprayParticle->velY = speed + (power / 1.2);
                        gSprayParticle->velZ = (gSinTable[(s32) (angle / 360.0f * 4096.0f) & 0xFFF] * z) + (gWakeMoveZ * 0.8);
                        angle += step;
                        count++;
                        if (count >= level) {
                            break;
                        }
                    }
                    gSprayParticle--;
                }
                if ((angle * 0.5f) + (angle / 2.0f) + (angle * 6.0f) > 16.0f) {}
            }
        }
    }
    if (gWake->splashesLeft != 0 && power > 1.0f && gWake->isVisible != 0) {
        gWake->splashesLeft--;
        i = gWake->nextSplash++;
        gWake->nextSplash = gWake->nextSplash % 4;
        if (gCraftSplashes[i].isActive == 0 && (gWake->onLand == 0 || gWakeOnDolphin == 0)) {
            scale = (power - 1.0f) / 4.0f;
            gCraftSplash = &gCraftSplashes[i];
            gCraftSplash->isActive = 1;
            gCraftSplash->age = 0;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            gCraftSplash->strength = scale;
            gCraftSplash->size = Math_RandomF32(8.0f * scale) + (48.0f * scale);
            if (gWake->onLand != 0) {
                length = (Math_RandomF32(16.0f) + -8.0f) * scale;
                low = -36.0f;
                x = 4.0f;
            } else {
                length = 12.0f + ((8.0f - Math_RandomF32(12.0f)) * scale) + Math_RandomF32(4.0f) - 2.0f;
                if (i >= 2) {
                    length = -length;
                }
                low = -16 - ((8.0f + Math_RandomF32(16.0f)) * scale) + Math_RandomF32(4.0f) - 2.0f;
                x = (scale * 12.0f) + 4.0f;
            }
            gCraftSplash->posX = (length * gWakeRightX) + gWakePosX + (low * gWakeForwardX);
            gCraftSplash->posY = (length * gWakeRightY) + gWakePosY + (low * gWakeForwardY) + x;
            gCraftSplash->posZ = (length * gWakeRightZ) + gWakePosZ + (low * gWakeForwardZ);
            gCraftSplash->velX = gWakeMoveX * 0.85f;
            gCraftSplash->velY = scale;
            gCraftSplash->velZ = gWakeMoveZ * 0.85f;
        }
    }
    length = (power - 1.0f) / 5.0f * 32.0f;
    if (length > 32.0f) {
        length = 32.0f;
    }
    if (gWake->trailWidth < length && gWake->inWater != 0) {
        gWake->trailWidth += 4.0f;
        if (gWake->trailWidth > length) {
            gWake->trailWidth = length;
        }
    } else {
        if (gWakePosY > gWakeWaterHeight) {
            gWake->trailWidth -= 1.0f;
        } else {
            gWake->trailWidth -= 1.0f;
        }
        if (gWake->trailWidth < 0.0f) {
            gWake->trailWidth = 0.0f;
        }
    }
    gWakeEdge = gWakeEdges;
    for (i = 7; i >= 0; i--) {
        gWakeEdge->leftX += gWakeShiftX;
        gWakeEdge->leftZ += gWakeShiftZ;
        gWakeEdge->rightX += gWakeShiftX;
        gWakeEdge->rightZ += gWakeShiftZ;
        gWakeEdge++;
    }
    if (gWake->trailWidth > 0.0f && gWake->onLand == 0) {
        length = ((1.0f - absDot) * 32.0f) + 22.5f;
    } else {
        length = 0.0f;
    }
    if (gWake->trailWidth < 4.0f) {
        length *= gWake->trailWidth / 4.0f;
    }
    low = (dot * 16.0f) + 16.0f;
    if (gWakeHasDolphin != 0 && index == gRiders) {
        length *= 2.0f;
        x = gWakePosY;
        if (x > gWakeWaterHeight) {
            x = gWakeWaterHeight;
        }
    } else if (gWakeOnDolphin != 0) {
        if (gWakeWaterHeight < (x = gWakePosY)) {
            x = gWakeWaterHeight;
        }
    } else {
        x = gWakeWaterHeight;
        if (gWakePosY < gWakeWaterHeight) {
            low += gWakeWaterHeight - gWakePosY;
        }
    }
    if (gWakePosY > gWakeWaterHeight + 16.0f) {
        length = 0.0f;
    }
    if (gWakePosY > gWakeWaterHeight) {
        length *= (16.0f - (gWakePosY - gWakeWaterHeight)) / 16.0f;
    }
    length *= 0.75f;
    gWakeEdge = &gWakeEdges[gWake->edgeHead];
    gWakeEdge->leftX = gWakePosX - (length * sideX) - (low * gWakeForwardX);
    gWakeEdge->leftY = x;
    gWakeEdge->leftZ = gWakePosZ - (length * sideZ) - (low * gWakeForwardZ);
    gWakeEdge->rightX = (length * sideX) + gWakePosX - (low * gWakeForwardX);
    gWakeEdge->rightY = x;
    gWakeEdge->rightZ = (length * sideZ) + gWakePosZ - (low * gWakeForwardZ);
    gWakeEdge->velX = gWakeMoveX * 0.6f;
    gWakeEdge->velY = gWakeMoveY * 0.6f;
    gWakeEdge->velZ = gWakeMoveZ * 0.6f;
    gWake->edgeHead++;
    gWake->edgeHead = gWake->edgeHead % 8;
}

/* read the cameras, then update the wake of every craft and measure the time it takes */
void Wake_Update(void) {
    s32 i;
    s32 pad[5];
    u64 time;

    gWakeUpdateTime = osGetTime();
    gWakeCamera = &gCameras[gCameraIndexP1];
    Vec_Normalize(gWakeCamera->forwardX, gWakeCamera->forwardY, gWakeCamera->forwardZ, &gWakeView1ForwardX, &gWakeView1ForwardY, &gWakeView1ForwardZ);
    if (gWakeCamera->forwardX != 0.0f || gWakeCamera->forwardZ != 0.0f) {
        Vec_CrossNormalized(gWakeCamera->forwardX, gWakeCamera->forwardY, gWakeCamera->forwardZ, 0.0f, 1.0f, 0.0f, &gWakeView1RightX,
                      &gWakeView1RightY, &gWakeView1RightZ);
        Vec_CrossNormalized(gWakeView1RightX, gWakeView1RightY, gWakeView1RightZ, gWakeCamera->forwardX, gWakeCamera->forwardY, gWakeCamera->forwardZ,
                      &gWakeView1UpX, &gWakeView1UpY, &gWakeView1UpZ);
    } else {
        gWakeView1RightX = 1.0f;
        gWakeView1RightY = 0.0f;
        gWakeView1RightZ = 0.0f;
        gWakeView1UpX = 0.0f;
        gWakeView1UpY = 0.0f;
        gWakeView1UpZ = 1.0f;
    }
    if (gPlayers == 2) {
        gWakeCamera = &gCameras[gCameraIndexP2];
        Vec_Normalize(gWakeCamera->forwardX, gWakeCamera->forwardY, gWakeCamera->forwardZ, &gWakeView2ForwardX, &gWakeView2ForwardY,
                      &gWakeView2ForwardZ);
        if (gWakeCamera->forwardX != 0.0f || gWakeCamera->forwardZ != 0.0f) {
            Vec_CrossNormalized(gWakeCamera->forwardX, gWakeCamera->forwardY, gWakeCamera->forwardZ, 0.0f, 1.0f, 0.0f, &gWakeView2RightX,
                          &gWakeView2RightY, &gWakeView2RightZ);
            Vec_CrossNormalized(gWakeView2RightX, gWakeView2RightY, gWakeView2RightZ, gWakeCamera->forwardX, gWakeCamera->forwardY,
                          gWakeCamera->forwardZ, &gWakeView2UpX, &gWakeView2UpY, &gWakeView2UpZ);
        } else {
            gWakeView2RightX = 1.0f;
            gWakeView2RightY = 0.0f;
            gWakeView2RightZ = 0.0f;
            gWakeView2UpX = 0.0f;
            gWakeView2UpY = 0.0f;
            gWakeView2UpZ = 1.0f;
        }
    }
    for (i = 0; i < gWakeCount; i++) {
        gWake = &gWakes[i];
        gWakeParticles = gWakes[i].wake;
        gSprayParticles = gWake->spray;
        gCraftSplashes = gWake->splash;
        gWakeEdges = gWake->edges;
        Wake_ReadCraft(i);
        if (gPlayers == 1 || (gPlayers == 2 && i != gPlayer2Craft)) {
            gWakeCamera = &gCameras[gCameraIndexP1];
        } else {
            gWakeCamera = &gCameras[gCameraIndexP2];
        }
        gWakeCamera1 = &gCameras[gCameraIndexP1];
        gWakeCamera2 = &gCameras[gCameraIndexP2];
        if (gCurrentPauseMenuOption == -1) {
            Wake_UpdateCraft(i);
        }
        Wake_BuildVertices(i);
    }
    gWakeUpdateTime = osGetTime() - gWakeUpdateTime;
    time = gWakeUpdateTime; gWakeUpdateTimeTotal += time;
    gWakeUpdateTimeCount++;
    if (gWakeUpdateTimeMax < time) {
        gWakeUpdateTimeMax = time;
    }
    Wake_UpdateSplashes();
}

/* draw every wake: wake particles in four passes (one per picture), splashes, trails, spray. The commands go
   to the display list of the frame that gScratchGfx points into. */
void Wake_Draw(Gfx **gfxPtr) {
    s32 i;
    s32 j;
    s32 split;
    s32 k;
    s32 n;
    s32 m;
    s32 offset;
    s32 phase;
    s32 index;
    u8 *image;
    Vtx *vtx;
    Gfx *gfx;
    Gfx *list;

    gWakeDrawTime = osGetTime();
    list = *gfxPtr;
    gSPDisplayList(list++, &gScratchPoolSeg.unk0[((u32) gScratchGfx - (u32) gScratchPool) / 8]);
    *gfxPtr = list;
    gfx = gScratchGfx;
    gSPDisplayList(gfx++, segment1_dl_514D0);
    offset = gViewIndex * 2;
    split = gPlayers == 2 && gScreen == 1;
    gDPSetCombineLERP(gfx++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0,
                      TEXEL0, 0, SHADE, 0);
    gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    gSPMatrix(gfx++, &gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    for (i = 0; i < gWakeCount; i++) {
        if (split && i == gViewIndex) {
            continue;
        }
        gWake = &gWakes[i];
        gWakeParticles = gWake->wake;
        gDPPipeSync(gfx++);
        if (gWake->useSandColor != 0) {
            gDPSetEnvColor(gfx++, 235, 227, 209, 255);
        } else {
            gDPSetEnvColor(gfx++, gWakeRed, gWakeGreen, gWakeBlue, 255);
        }
        for (j = 1; j < 5; j++) {
            n = 0;
            switch (j) {
                case 1:
                    image = spray_0;
                    break;
                case 2:
                    image = spray_1;
                    break;
                case 3:
                    image = spray_2;
                    break;
                case 4:
                    image = spray_3;
                    break;
            }
            gDPLoadTextureBlock(gfx++, image, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP | G_TX_NOMIRROR,
                                G_TX_CLAMP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            for (k = 63; k >= 0; k--) {
                if (gWakeParticles[k].isActive != 0) {
                    gWakeParticle = &gWakeParticles[k];
                    phase = gWakeParticle->age + k;
                    phase = (phase & 3) + 1;
                    if (phase != j) {
                        n += 3;
                    } else {
                        index = i + offset;
                        gSPVertex5(gfx++, &gScratchPoolSeg.unk51C0[index][n], 3, 0);
                        gSPTriangle5(gfx++, 0, 1, 2);
                        n += 3;
                    }
                }
            }
        }
    }
    for (i = 0; i < gWakeCount; i++) {
        gWake = &gWakes[i];
        gCraftSplashes = gWake->splash;
        gDPPipeSync(gfx++);
        if (gWake->useSandColor != 0) {
            gDPSetEnvColor(gfx++, 235, 227, 209, 255);
        } else {
            gDPSetEnvColor(gfx++, gWakeRed, gWakeGreen, gWakeBlue, 255);
        }
        m = 0;
        for (k = 0; k < 4; k++) {
            if (gCraftSplashes[k].isActive != 0) {
                switch (gCraftSplashes[k].age) {
                    case 1:
                        image = spray_4;
                        break;
                    case 2:
                        image = spray_5;
                        break;
                    case 3:
                        image = spray_6;
                        break;
                    case 4:
                        image = spray_7;
                        break;
                    case 5:
                        image = spray_8;
                        break;
                    case 6:
                        image = spray_9;
                        break;
                    case 7:
                    default:
                        image = spray_10;
                        break;
                }
                gDPLoadTextureBlock(gfx++, image, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_NOMIRROR,
                                    G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gSPVertex5(gfx++, &gScratchPoolSeg.unk8DC0[i + offset][m], 4, 0);
                gSPQuad5(gfx++, 0, 1, 2, 3);
                m += 4;
            }
        }
    }
    gDPPipeSync(gfx++);
    gDPSetEnvColor(gfx++, gWakeRed, gWakeGreen, gWakeBlue, 255);
    switch (gUnpausedFrames & 3) {
        case 0:
            image = wake_0;
            break;
        case 1:
            image = wake_1;
            break;
        case 2:
            image = wake_2;
            break;
        case 3:
            image = wake_3;
            break;
    }
    gDPLoadTextureBlock(gfx++, image, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 64, 0, G_TX_WRAP | G_TX_NOMIRROR,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gWakeCount; i++) {
        if (split && i == gViewIndex) {
            continue;
        }
        gSPVertex5(gfx++, gScratchPoolSeg.unk91C0[i], 16, 0);
        for (k = 0; k < 7; k++) {
            j = k * 2;
            gSPQuad5(gfx++, j, j + 2, j + 3, j + 1);
        }
    }
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gDPLoadTextureBlock(gfx++, segment1_tex_47458, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_NOMIRROR,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < gWakeCount; i++) {
        if (i != gPlayer1Craft) {
            continue;
        }
        gWake = &gWakes[i];
        if (gWake->useSandColor != 0) {
            gDPSetEnvColor(gfx++, 235, 227, 209, 255);
        } else {
            gDPSetEnvColor(gfx++, gWakeRed, gWakeGreen, gWakeBlue, 255);
        }
        n = gWake->sprayCount / 5;
        vtx = gScratchPoolSeg.unk81C0;
        if (n != 0) {
            for (k = 0; k < n; k++) {
                gSPVertex5(gfx++, vtx, 15, 0);
                gSPTriangle5(gfx++, 0, 1, 2);
                gSPTriangle5(gfx++, 3, 4, 5);
                gSPTriangle5(gfx++, 6, 7, 8);
                gSPTriangle5(gfx++, 9, 10, 11);
                gSPTriangle5(gfx++, 12, 13, 14);
                vtx += 15;
            }
        }
        n = gWake->sprayCount % 5;
        if (n != 0) {
            gSPVertex5(gfx++, vtx, n * 3, 0);
            j = 0;
            for (k = 0; k < n; k++) {
                gSPTriangle5(gfx++, j, j + 1, j + 2);
                j += 3;
            }
        }
    }
    Wake_DrawSplashes(&gfx);
    gSPEndDisplayList(gfx++);
    gScratchGfx = gfx;
    gWakeDrawTime = osGetTime() - gWakeDrawTime;
    gWakeDrawTimeTotal += gWakeDrawTime;
    gWakeDrawTimeCount++;
    if (gWakeDrawTimeMax < gWakeDrawTime) {
        gWakeDrawTimeMax = gWakeDrawTime;
    }
    if (gWakeTimeMax < gWakeUpdateTime + gWakeDrawTime) {
        gWakeTimeMax = gWakeUpdateTime + gWakeDrawTime;
    }
    if (gWakeParticlesMax < gWakes[gPlayer1Craft].wakeCount) {
        gWakeParticlesMax = gWakes[gPlayer1Craft].wakeCount;
    }
    gWakeGfxCount = gfx - gScratchPool->unk0;
    if (gWakeGfxCountMax < gWakeGfxCount) {
        gWakeGfxCountMax = gWakeGfxCount;
    }
}

/* draw one of the seven splash pictures at a place, turned towards the camera; no code calls it */
void Wake_DrawSplashPicture(Gfx **gfxPtr, f32 x0, f32 y0, f32 z0, f32 size, s32 picture) {
    struct Camera *camera;
    f32 x;
    f32 y;
    f32 z;
    f32 upX;
    f32 upZ;
    u8 *image;
    Gfx *gfx;
    s32 pad;
    f32 mtx[4][4];

    gfx = *gfxPtr;
    gSPDisplayList(gfx++, segment1_dl_514D0);
    gDPSetCombineLERP(gfx++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0,
                      TEXEL0, 0, SHADE, 0);
    gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    gDPSetEnvColor(gfx++, gWakeRed, gWakeGreen, gWakeBlue, 255);
    camera = &gCameras[gCameraIndexP1];
    x = camera->eyeX - x0;
    y = camera->eyeY - y0;
    z = camera->eyeZ - z0;
    if (x != 0.0f || z != 0.0f) {
        upX = 1.0f;
        upZ = 0.0f;
    } else {
        upX = 0.0f;
        upZ = 1.0f;
    }
    Mtx_FromVectors(&gScratchPool->unk4140[gScratchMtxCount], mtx, x, y, z, 0.0f, upX, upZ, x0, y0, z0);
    gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount++], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    Math_MtxScale(&gScratchPool->unk4140[gScratchMtxCount], size, size, size);
    gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount++], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    switch (picture) {
        default:
        case 0:
            image = spray_4;
            break;
        case 1:
            image = spray_5;
            break;
        case 2:
            image = spray_6;
            break;
        case 3:
            image = spray_7;
            break;
        case 4:
            image = spray_8;
            break;
        case 5:
            image = spray_9;
            break;
        case 6:
            image = spray_10;
            break;
    }
    gDPLoadTextureBlock(gfx++, image, G_IM_FMT_IA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_NOMIRROR,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPDisplayList(gfx++, segment1_dl_51580);
    *gfxPtr = gfx;
}
