#include "common.h"
#include "animal.h"
#include "course.h"

struct AnimPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
};                                                  /* size = 0x6 */

/* the view the camera drives, gCutsceneCameras points at one per view */
struct S_52CD0_5 {
    /* 0x00 */ char pad0[0x4C];
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ char pad58[0x18];
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ f32 unk84;
    /* 0x88 */ f32 unk88;
    /* 0x8C */ char pad8C[0x5C];
    /* 0xE8 */ s32 unkE8;
};

/* one player, gCrafts */
struct Craft {
    /* 0x0000 */ char pad0[0x44];
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ char pad50[0xC];
    /* 0x005C */ f32 moveDirX;
    /* 0x0060 */ f32 moveDirY;
    /* 0x0064 */ f32 moveDirZ;
    /* 0x0068 */ char pad68[4];
    /* 0x006C */ f32 forwardX;
    /* 0x0070 */ f32 forwardY;
    /* 0x0074 */ f32 forwardZ;
    /* 0x0078 */ char pad78[0xB00];
    /* 0x0B78 */ f32 velX;
    /* 0x0B7C */ f32 velY;
    /* 0x0B80 */ f32 velZ;
    /* 0x0B84 */ char padB84[0xB4];
    /* 0x0C38 */ f32 buoyHit;
    /* 0x0C3C */ f32 postHit;
    /* 0x0C40 */ f32 craftHit;
    /* 0x0C44 */ f32 wallHit;
    /* 0x0C48 */ f32 boxHit;
    /* 0x0C4C */ f32 groundHit;
    /* 0x0C50 */ f32 objectHit;
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ char padC58[0xAC0];
};                                                  /* size = 0x1718 */

/* one animal, or the helicopter */
struct Animal {
    /* 0x00 */ s32 type;                            /* AnimalType */
    /* 0x04 */ s32 typeOffset;                      /* added to the type when drawing, always 0 */
    /* 0x08 */ s32 state;                           /* AnimalState */
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 heading;                         /* degrees: 0 is +x, 90 is +z */
    /* 0x1C */ f32 roll;                            /* degrees */
    /* 0x20 */ f32 pitch;                           /* degrees, positive is nose down */
    /* 0x24 */ f32 moveX;                           /* movement in one frame */
    /* 0x28 */ f32 moveY;
    /* 0x2C */ f32 moveZ;
    /* 0x30 */ f32 forwardX;                        /* written for the dolphins of Dolphin Park and for posed animals only */
    /* 0x34 */ f32 forwardY;
    /* 0x38 */ f32 forwardZ;
    /* 0x3C */ f32 upX;                             /* posed animals only */
    /* 0x40 */ f32 upY;
    /* 0x44 */ f32 upZ;
    /* 0x48 */ f32 scale;                           /* posed animals only */
    /* 0x4C */ f32 wantedSpeed;                     /* units a frame */
    /* 0x50 */ s32 motion;                          /* AnimalMotion */
    /* 0x54 */ s32 motionTime;                      /* frames since the motion began */
    /* 0x58 */ f32 unk58;                           /* only set to 0, as are unk60, unk90, unk94 and unkA0 */
    /* 0x5C */ f32 riseSpeed;                       /* units a frame, upwards */
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 bodyX;                           /* position with the height the animation adds; Dolphin Park only */
    /* 0x68 */ f32 bodyY;
    /* 0x6C */ f32 bodyZ;
    /* 0x70 */ f32 range;                           /* distance at which it takes fright, or radius of the circle it flies */
    /* 0x74 */ s32 anim;
    /* 0x78 */ s32 animFrame;
    /* 0x7C */ s32 leader;                          /* index of the animal it follows, or ANIMAL_NO_LEADER */
    /* 0x80 */ f32 homeX;                           /* its place; for ducks the offset from the point of the path */
    /* 0x84 */ f32 homeY;
    /* 0x88 */ f32 homeZ;
    /* 0x8C */ f32 angle;                           /* degrees: place on the circle, or the heading to turn to */
    /* 0x90 */ f32 unk90;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ s32 perch;                           /* index of the buoy or object it rests on; stays 0 */
    /* 0x9C */ s32 target;                          /* index of the path point, buoy or place it heads for */
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 timer;                           /* frames; for the dolphin: 1 once it has made for buoy 3 */
    /* 0xA8 */ s32 timeLimit;                       /* frames */
    /* 0xAC */ s32 delay;                           /* frames until a duck takes off */
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 isPosed;                         /* 1: placed by Animal_PlacePosed for this frame */
};                                                  /* size = 0xBC */

/* a pose of one part: its place and two axes, 127 being the length 1 */
struct AnimPose {
    /* 0x0 */ struct AnimPos pos;
    /* 0x6 */ s8 forwardX;
    /* 0x7 */ s8 forwardY;
    /* 0x8 */ s8 forwardZ;
    /* 0x9 */ s8 upX;
    /* 0xA */ s8 upY;
    /* 0xB */ s8 upZ;
};                                                  /* size = 0xC */

/* an animation: a frame count, the poses, and for each part which pose each frame shows. Which part of the
   animal part1 is differs between the models. */
struct Animation {
    /* 0x00 */ s16 frameCount;
    /* 0x04 */ struct AnimPose *poses;
    /* 0x08 */ s16 *part1;
    /* 0x0C */ s16 *part2;
    /* 0x10 */ s16 *part3;
    /* 0x14 */ s16 *part4;
    /* 0x18 */ s16 *part5;
    /* 0x1C */ s16 *part6;
    /* 0x20 */ s16 *part7;
};                                                  /* size = 0x24 */

/* one of the two buffers of matrices, gEnvFrames */
struct EnvFrame {
    /* 0x0000 */ char pad0[0x5D0];
    /* 0x05D0 */ Mtx matrices[0xC1];
    /* 0x3610 */ char pad3610[0x20];
};                                                  /* size = 0x3630 */

/* a point of a path the animals follow, lists in gAnimalPaths */
struct AnimalPathPoint {
    /* 0x00 */ s32 next;                            /* index of the next point */
    /* 0x04 */ s32 nextReverse;                     /* the next point for an orca while gReverseCourses is 1 */
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 speed;                           /* from here on; -1: no change; -2, -3, -4: the player's speed plus 0, 10, 20 */
    /* 0x14 */ f32 motion;                          /* AnimalMotion to start here; -1: none; -2: jump to the next point at once */
    /* 0x18 */ f32 playerRange;                     /* goes on only when the player is nearer than this */
};                                                  /* size = 0x1C */

/* a circle on the course, gWaterGrids */
struct S_52CD0_17 {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
};                                                  /* size = 0x14 */

/* gBuoys */
struct Buoy {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ char padC[0x8C];
    /* 0x98 */ s32 type;
    /* 0x9C */ char pad9C[4];
    /* 0xA0 */ s32 next;
    /* 0xA4 */ char padA4[0x1C];
    /* 0xC0 */ s32 use;
    /* 0xC4 */ char padC4[0x40];
};                                                  /* size = 0x104 */

/* gCourseObjects */
struct CourseObj {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ char padC[0xB8];
};                                                  /* size = 0xC4 */

/* gRaceRiders, one per racer; D_801C293C (S_52CD0_8) is the same array from its second word */
struct RaceRider {
    /* 0x000 */ s32 lapCount;
    /* 0x004 */ s32 racePosition;
    /* 0x008 */ char pad8[4];
    /* 0x00C */ s32 nextBuoy;
    /* 0x010 */ char pad10[0x2E4];
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ char pad2F8[0x80];
};                                                  /* size = 0x378 */

/* gGfxPool */
struct GfxPool {
    /* 0x00000 */ char pad0[0x13D68];
    /* 0x13D68 */ struct {
        /* 0x0 */ s16 unk0;
        /* 0x2 */ char pad2[2];
        /* 0x4 */ s16 unk4;
        /* 0x6 */ char pad6[0xA];
    } waterVtx0[1];
};

/* how many animals of a type to add, for Animal_AddByType */
struct AnimalCount {
    /* 0x0 */ s32 type;
    /* 0x4 */ s32 count;
};                                                  /* size = 0x8 */

struct S_52CD0_10 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ struct Animation **unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
};                                                  /* size = 0x2C */

struct Camera {
    /* 0x000 */ char pad0[0x4C];
    /* 0x04C */ f32 eyeX;
    /* 0x050 */ f32 eyeY;
    /* 0x054 */ f32 eyeZ;
    /* 0x058 */ char pad58[0x98];
    /* 0x0F0 */ f32 levelForwardX;
    /* 0x0F4 */ f32 levelForwardZ;
    /* 0x0F8 */ char padF8[0x14];
};                                                  /* size = 0x10C */

/* an animal with a fixed pose, for Animal_PlacePosed */
struct AnimalPlacement {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 anim;
    /* 0x08 */ s32 animFrame;
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 forwardX;
    /* 0x1C */ f32 forwardY;
    /* 0x20 */ f32 forwardZ;
    /* 0x24 */ f32 upX;
    /* 0x28 */ f32 upY;
    /* 0x2C */ f32 upZ;
    /* 0x30 */ f32 scale;
};                                                  /* size = 0x34 */

extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
extern s32 gCourseID;
extern f32 gSinTable[];                             /* the sine table, 4096 steps and a quarter turn */
extern struct Craft gCrafts[];
extern s32 gGameMode;
extern s16 gCurrentPauseMenuOption;
extern s32 gScreen;
extern s32 gStartPhase;
extern s32 gLapCount;
extern s16 gAnimalSlots;
extern s16 D_801CE76A;
extern s16 D_801CE76E;
extern s16 D_801CE774;
extern s16 D_801CE778;
extern s16 gWarmUpCount;
extern s16 D_801CE776;
extern struct S_52CD0_10 gAnimalModels[];
extern struct EnvFrame gEnvFrames[];
extern struct EnvFrame gEnvFrameSeg;
extern s32 gFrameIndex;
extern s16 D_801CE76C;
extern s16 D_801CE770;
f32 Animal_LengthSq(f32 x, f32 z);
f32 Animal_Wrap360(f32 angle);
f32 Animal_Length(f32 x, f32 z);
f32 Animal_GetHeading(f32 x, f32 z);
f32 Animal_Wrap180(f32 angle);
extern s16 gReverseCourses;
extern struct S_52CD0_17 gWaterGrids;
extern s32 gWaterRadius;
extern struct Buoy gBuoys[];
extern struct CourseObj gCourseObjects[];
extern s32 gPlayers;
extern struct GfxPool *gGfxPool;
extern s32 gWaterMeshCorners[];
extern struct RaceRider gRaceRiders[];
void Animal_UpdateParkDolphin(s32 index);
void Animal_UpdatePerchedGull(s32 index);
extern s32 gTotalPoints;
struct AnimPose *Animal_GetBodyPose(s32 type, s32 animIndex, s32 frame);
extern struct S_52CD0_5 *gCutsceneCameras[];
extern s32 gCameraIndexP1;
extern struct Camera gCameras[];
extern struct Buoy gAltBuoys[];
extern s32 gAltBuoyCount;

/* what main/79B70 (Sfx_InitDolphin, Sfx_UpdateDolphin) needs for the sound of the dolphin */
struct DolphinSound {
    /* 0x0 */ f32 distance;                         /* to the first player, in units of 100 */
    /* 0x4 */ s8 lastUnderwater;
    /* 0x5 */ s8 isUnderwater;
    /* 0x6 */ s8 speed;                             /* 120 at 90 units a frame */
    /* 0x7 */ s8 pan;
    /* 0x8 */ s8 cry;                               /* 0xA starts a cry */
};                                                  /* size = 0xC */

/* .bss, 0x801CF060-0x801D078F. The four words without a reference hold their place. */
struct Animal gAnimals[ANIMAL_MAX];
struct DolphinSound gDolphinSound;
Mtx gAnimalMirrorMtx;                               /* gAnimalMirror as a fixed point matrix */
s32 gAnimalMtxCount;                                /* matrices used in this frame, 192 at most */
f32 gAnimalPlayer1PosX;                             /* the first player, read once a frame */
f32 gAnimalPlayer1PosY;
f32 gAnimalPlayer1PosZ;
f32 gAnimalPlayer1DirX;                             /* direction of its movement */
f32 gAnimalPlayer1DirY;
f32 gAnimalPlayer1DirZ;
f32 gAnimalPlayer1Speed;                            /* units a frame, level */
f32 gAnimalPlayer1MoveX;
f32 gAnimalPlayer1MoveY;
f32 gAnimalPlayer1MoveZ;
f32 gAnimalPlayer1LastX;                            /* position in the frame before */
f32 gAnimalPlayer1LastY;
f32 gAnimalPlayer1LastZ;
f32 gAnimalPlayer2PosX;                             /* the second player, or the first again */
f32 gAnimalPlayer2PosY;
f32 gAnimalPlayer2PosZ;
f32 gAnimalPlayer2DirX;
f32 gAnimalPlayer2DirY;
f32 gAnimalPlayer2DirZ;
f32 gAnimalPlayer2Speed;                            /* computed from the first player's movement */
f32 gAnimalPlayer2MoveX;
f32 gAnimalPlayer2MoveY;
f32 gAnimalPlayer2MoveZ;
f32 gAnimalPlayer2LastX;
f32 gAnimalPlayer2LastY;
f32 gAnimalPlayer2LastZ;
f32 gAnimalPlayer1TopSpeed;                         /* 30 to 70 */
f32 gAnimalPlayer2TopSpeed;
s32 D_801D072C;                                     /* no reference */
s32 D_801D0730;                                     /* words of gRaceRiders that nothing reads, as are 0734, 073C, 0744, 0748, 0750 */
s32 D_801D0734;
s32 gAnimalPlayer1Laps;
s32 D_801D073C;
s32 D_801D0740;                                     /* no reference */
s32 D_801D0744;
s32 D_801D0748;
s32 gAnimalPlayer2Laps;
s32 D_801D0750;
f32 gAnimalTemp0;                                   /* scratch values, each function uses them for its own purpose */
f32 gAnimalTemp1;
f32 gAnimalTemp2;
f32 gAnimalTemp3;
f32 gAnimalTemp4;
f32 gAnimalTemp5;
f32 gAnimalTemp6;
f32 gAnimalTemp7;
f32 gAnimalTemp8;
f32 D_801D0778;                                     /* x and z of the middle of the water of each view; nothing reads them */
f32 D_801D077C;                                     /* no reference */
f32 D_801D0780;
f32 D_801D0784;
f32 D_801D0788;                                     /* no reference */
f32 D_801D078C;
Gfx *Animal_LoadMatrix(Gfx *gfx, s32 index, f32 scale);
void Animal_FollowPath(s32 index, f32 reach);
void Animal_RunMotion(s32 index);
f32 Animal_DistanceTo(s32 index, f32 x, f32 z);

/* .data, 0x800E6240-0x800E6D5F */
f32 D_800E6240[4][4] = {                            /* nothing reads this one */
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, -1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};
/* mirrors z, for the penguin's second foot or flipper */
f32 gAnimalMirror[4][4] = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};
s32 D_800E62C0 = 0;                                 /* changes between 0 and 1 at every call of Animal_Draw; nothing reads it */
s32 gAnimalClock = 0;                               /* counts the calls, the phase of every swinging motion */
s32 gAnimalKeptCount = 0;                           /* the animals of the course; the entries after them last one frame */
s32 gAnimalCount = 0;                               /* how many entries of gAnimals are in use */
s32 gDolphinLaps = 0;                               /* laps the first dolphin has led without losing the player */
s32 gDolphinsEarned = 0;                            /* 0 to 3: dolphins that joined after 3, 5 and 7 laps; kept between races */

/* The paths, one list per course in gAnimalPaths. Most of the second members only play a part for orcas. */
struct AnimalPathPoint gAnimalPathDolphinPark[1] = { { 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
struct AnimalPathPoint gAnimalPathSunnyBeach[1] = { { 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
struct AnimalPathPoint gAnimalPathSunsetBay[46] = {
    { 1, 9, 4800.0f, 4000.0f, -1.0f, -1.0f, 12000.0f },
    { 2, 0, 4400.0f, 3500.0f, -1.0f, -1.0f, 12000.0f },
    { 3, 1, 4800.0f, 3000.0f, 20.0f, 0.0f, 12000.0f },
    { 4, 2, 5200.0f, 3500.0f, -1.0f, -1.0f, 12000.0f },
    { 5, 3, 5200.0f, 3500.0f, 40.0f, 14.0f, 12000.0f },
    { 6, 4, 4800.0f, 4000.0f, -1.0f, -1.0f, 12000.0f },
    { 7, 5, 4400.0f, 4500.0f, -1.0f, -1.0f, 12000.0f },
    { 8, 6, 4800.0f, 5000.0f, 20.0f, 0.0f, 12000.0f },
    { 9, 7, 5200.0f, 4500.0f, -1.0f, -1.0f, 12000.0f },
    { 0, 8, 5200.0f, 4500.0f, 40.0f, 14.0f, 12000.0f },
    { 13, 17, -3500.0f, -5100.0f, -2.0f, 0.0f, 2200.0f },
    { 13, 17, -3500.0f, -4300.0f, -2.0f, 0.0f, 2500.0f },
    { 13, 17, -3500.0f, -3800.0f, -2.0f, 0.0f, 2800.0f },
    { 14, 12, -3200.0f, -2000.0f, 60.0f, 6.0f, 12000.0f },
    { 15, 13, -3000.0f, 2000.0f, -1.0f, 0.0f, 12000.0f },
    { 16, 14, -3300.0f, 4200.0f, 50.0f, 0.0f, 12000.0f },
    { 17, 15, -6000.0f, 100.0f, 50.0f, 0.0f, 12000.0f },
    { 18, 16, -5000.0f, -4200.0f, 10.0f, -1.0f, 12000.0f },
    { 10, 17, -5000.0f, -4200.0f, -1.0f, -1.0f, 12000.0f },
    { 22, 0, 2200.0f, 2800.0f, 50.0f, 1.0f, 2000.0f },
    { 23, 0, 2000.0f, 2900.0f, 50.0f, 1.0f, 1800.0f },
    { 24, 0, 1800.0f, 3000.0f, 50.0f, 1.0f, 1600.0f },
    { 25, 19, 350.0f, 1800.0f, 50.0f, 1.0f, 12000.0f },
    { 26, 20, 450.0f, 2100.0f, 50.0f, 1.0f, 12000.0f },
    { 27, 21, 150.0f, 2000.0f, 50.0f, 1.0f, 12000.0f },
    { -1, 22, 350.0f, 1200.0f, 50.0f, 1.0f, 12000.0f },
    { -1, 23, 380.0f, 1500.0f, 50.0f, 1.0f, 12000.0f },
    { -1, 24, -50.0f, 1300.0f, 50.0f, 1.0f, 12000.0f },
    { 31, 27, 52.0f, -1753.0f, 40.0f, 1.0f, 1000.0f },
    { 32, 27, -48.0f, -1853.0f, 40.0f, 1.0f, 1000.0f },
    { 33, 27, -148.0f, -1953.0f, 40.0f, 1.0f, 1000.0f },
    { 34, 27, -1682.0f, -5100.0f, 40.0f, 1.0f, 1000.0f },
    { 35, 27, -1782.0f, -5200.0f, 40.0f, 1.0f, 1000.0f },
    { 36, 27, -1882.0f, -5300.0f, 40.0f, 1.0f, 1000.0f },
    { 37, 27, -4281.0f, -3170.0f, 40.0f, 1.0f, 1000.0f },
    { 38, 27, -4381.0f, -3270.0f, 40.0f, 1.0f, 1000.0f },
    { 39, 27, -4481.0f, -3370.0f, 40.0f, 1.0f, 1000.0f },
    { 40, 27, -4088.0f, 1274.0f, 40.0f, 1.0f, 1000.0f },
    { 41, 27, -4188.0f, 1174.0f, 40.0f, 1.0f, 1000.0f },
    { 42, 27, -4288.0f, 1074.0f, 40.0f, 1.0f, 1000.0f },
    { 43, 27, -2090.0f, 4400.0f, 40.0f, 1.0f, 1000.0f },
    { 44, 27, -2190.0f, 4300.0f, 40.0f, 1.0f, 1000.0f },
    { 45, 27, -2290.0f, 4200.0f, 40.0f, 1.0f, 1000.0f },
    { 28, 27, 3918.0f, 4333.0f, 40.0f, 1.0f, 1000.0f },
    { 29, 27, 3818.0f, 4233.0f, 40.0f, 1.0f, 1000.0f },
    { 30, 27, 3718.0f, 4133.0f, 40.0f, 1.0f, 1000.0f },
};
struct AnimalPathPoint gAnimalPathMarineFortress[1] = { { 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
struct AnimalPathPoint gAnimalPathDrakeLake[8] = {
    { 1, 1, 3700.0f, -2500.0f, 0.0f, 0.0f, 0.0f },
    { 2, 0, 4200.0f, -3000.0f, 0.0f, 0.0f, 0.0f },
    { 3, 0, 4500.0f, -3500.0f, 0.0f, 0.0f, 0.0f },
    { 4, 0, 2500.0f, -4000.0f, 0.0f, 0.0f, 0.0f },
    { 5, 0, -3200.0f, 3700.0f, 0.0f, 0.0f, 0.0f },
    { 6, 0, -2800.0f, 4500.0f, 0.0f, 0.0f, 0.0f },
    { 7, 0, -1500.0f, 5300.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0, -1300.0f, 5200.0f, 0.0f, 0.0f, 0.0f },
};
struct AnimalPathPoint gAnimalPathPortBlue[11] = {
    { 1, 1, -4000.0f, -5000.0f, 20.0f, 9.0f, 5000.0f },
    { 2, 0, -5400.0f, -5000.0f, 30.0f, 9.0f, 12000.0f },
    { 3, 1, -7500.0f, -5000.0f, 13.0f, 9.0f, 12000.0f },
    { 4, 9, -7500.0f, 7400.0f, 30.0f, 9.0f, 12000.0f },
    { 5, 3, -3000.0f, 7800.0f, 10.0f, 10.0f, 12000.0f },
    { 6, 4, -1542.0f, 7900.0f, 5.0f, 10.0f, 12000.0f },
    { 7, 4, -1500.0f, 7700.0f, 50.0f, 9.0f, 5000.0f },
    { 8, 4, -4000.0f, 6700.0f, 70.0f, 10.0f, 12000.0f },
    { 9, 9, -7500.0f, 3500.0f, 10.0f, 10.0f, 12000.0f },
    { 10, 10, -7800.0f, -7800.0f, 10.0f, 10.0f, 12000.0f },
    { 3, 11, -7500.0f, -7500.0f, 0.0f, 10.0f, 12000.0f },
};
struct AnimalPathPoint gAnimalPathTwilightCity[1] = { { 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
struct AnimalPathPoint gAnimalPathSouthernIsland[8] = {
    { 1, 7, 5500.0f, 1100.0f, 40.0f, 15.0f, 12000.0f },
    { 2, 0, 5500.0f, -6400.0f, 40.0f, 16.0f, 12000.0f },
    { 3, 1, 2500.0f, -7500.0f, 40.0f, 16.0f, 12000.0f },
    { 4, 2, -1900.0f, -5300.0f, 40.0f, 15.0f, 12000.0f },
    { 5, 3, -4300.0f, -820.0f, 40.0f, 16.0f, 12000.0f },
    { 6, 4, -3200.0f, 4600.0f, 40.0f, 16.0f, 12000.0f },
    { 7, 5, 330.0f, 7000.0f, 40.0f, 15.0f, 12000.0f },
    { 0, 6, 4000.0f, 5900.0f, 40.0f, 16.0f, 12000.0f },
};
struct AnimalPathPoint gAnimalPathGlacierCoast[11] = {
    { 1, 0, -4900.0f, 3790.0f, 50.0f, 18.0f, 12000.0f },
    { 2, 0, -4975.0f, -2140.0f, 50.0f, 18.0f, 12000.0f },
    { 3, 0, -4346.0f, -4151.0f, 50.0f, 19.0f, 12000.0f },
    { 4, 0, 3368.0f, -4100.0f, 50.0f, 19.0f, 12000.0f },
    { 5, 0, 4122.0f, -3516.0f, 50.0f, 18.0f, 12000.0f },
    { 6, 0, 1255.0f, 723.0f, 50.0f, 18.0f, 12000.0f },
    { 7, 0, 1953.0f, 3691.0f, 50.0f, 18.0f, 12000.0f },
    { 8, 0, 1551.0f, 5065.0f, 50.0f, 18.0f, 12000.0f },
    { 9, 0, -85.0f, 6657.0f, 50.0f, 18.0f, 12000.0f },
    { 10, 0, -1961.0f, 7034.0f, 50.0f, 18.0f, 12000.0f },
    { 0, 0, -3807.0f, 6258.0f, 50.0f, 18.0f, 12000.0f },
};
struct AnimalPathPoint *gAnimalPaths[9] = {
    gAnimalPathDolphinPark, gAnimalPathSunnyBeach, gAnimalPathSunsetBay, gAnimalPathMarineFortress, gAnimalPathDrakeLake, gAnimalPathPortBlue, gAnimalPathTwilightCity, gAnimalPathSouthernIsland, gAnimalPathGlacierCoast,
};

/* the drawing state for the animals, with lighting and without (the fish) */
Gfx gAnimalSetupLitDL[] = {
    gsSPClearGeometryMode(0xFFFFFFFF),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_LIGHTING),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_PASS2),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPEndDisplayList(),
};
Gfx gAnimalSetupUnlitDL[] = {
    gsSPClearGeometryMode(0xFFFFFFFF),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_PASS2),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPEndDisplayList(),
};
s32 D_800E6D50[4] = { 0, 0, 0, 0 };                 /* nothing reads these; they may belong to the next file */

/* empty loops, 500 turns in all; no code calls it */
void func_8009D340(void) {
    s32 i;

    for (i = 0; i < 100; i++) {
    }
    for (i = 0; i < 100; i++) {
    }
    for (i = 0; i < 100; i++) {
    }
    for (i = 0; i < 100; i++) {
    }
    for (i = 0; i < 100; i++) {
    }
}

/* the heading of a direction in whole degrees, 0 to 360: 0 is +x and 90 is +z when z is passed with its
   sign changed, as the callers do */
f32 Animal_GetHeading(f32 x, f32 z) {
    f32 heading;
    f32 scale;
    f32 lengthSq;

    lengthSq = (x * x) + (z * z);
    if (sqrtf(lengthSq) != 0.0f) {
        scale = 1.0f / sqrtf(lengthSq);
    } else {
        return 0;
    }
    if ((scale * z) <= 0) {
        heading = (s32) Math_Acos(scale * x);
    } else {
        heading = (s32) (360.0f - Math_Acos(scale * x));
    }
    return heading;
}

/* length of a level vector */
f32 Animal_Length(f32 x, f32 z) {
    return sqrtf((x * x) + (z * z));
}

/* square of the length of a level vector */
f32 Animal_LengthSq(f32 x, f32 z) {
    return (x * x) + (z * z);
}

/* bring an angle in degrees to -180..180 */
f32 Animal_Wrap180(f32 angle) {
    if (angle > 180.0f) {
        do {
            angle -= 360.0f;
        } while (angle > 180.0f);
    }
    if (angle < -180.0f) {
        do {
            angle += 360.0f;
        } while (angle < -180.0f);
    }
    return angle;
}

/* bring an angle in degrees to 0..360 */
f32 Animal_Wrap360(f32 angle) {
    if (angle >= 360.0f) {
        do {
            angle -= 360.0f;
        } while (angle >= 360.0f);
    }
    if (angle < 0.0f) {
        do {
            angle += 360.0f;
        } while (angle < 0.0f);
    }
    return angle;
}

/* empty the whole table of animals */
void Animal_ClearAll(void) {
    s32 i;

    for (i = 0; i < ANIMAL_MAX; i++) {
        gAnimals[i].timer = gAnimals[i].timeLimit = gAnimals[i].delay = gAnimals[i].type = gAnimals[i].typeOffset = 0;
        gAnimals[i].posX = gAnimals[i].posY = gAnimals[i].posZ = gAnimals[i].homeX = gAnimals[i].homeY = gAnimals[i].homeZ = gAnimals[i].moveX = gAnimals[i].moveY = gAnimals[i].moveZ = gAnimals[i].forwardX = gAnimals[i].forwardY = gAnimals[i].forwardZ = gAnimals[i].upX = gAnimals[i].upY = gAnimals[i].upZ = gAnimals[i].unk58 = gAnimals[i].riseSpeed = gAnimals[i].unk60 = gAnimals[i].anim = gAnimals[i].animFrame = gAnimals[i].motion = gAnimals[i].motionTime = gAnimals[i].heading = gAnimals[i].roll = gAnimals[i].pitch = gAnimals[i].angle = gAnimals[i].unk90 = gAnimals[i].unk94 = gAnimals[i].perch = gAnimals[i].target = gAnimals[i].unkA0 = gAnimals[i].range = 0.0f;
        gAnimals[i].isPosed = 0;
    }
}

/* the pose of the body in one frame of an animation. gAnimalSlots tells which of the two loaded model files
   holds each kind of model. */
struct AnimPose *Animal_GetBodyPose(s32 type, s32 animIndex, s32 frame) {
    s32 slot;
    struct Animation **anims;
    struct Animation *anim;
    s32 pose;
    s32 pad;
    s32 model;

    switch (type) {
    case ANIMAL_DOLPHIN:
        model = 0;
        break;
    case ANIMAL_ORCA:
        model = 1;
        break;
    case ANIMAL_FISH_A:
    case ANIMAL_FISH_B:
    case ANIMAL_FISH_C:
        model = 2;
        break;
    case ANIMAL_GULL_FLYING:
    case ANIMAL_GULL_RESTING:
        model = 3;
        break;
    case ANIMAL_LAKE_FISH:
        model = 4;
        break;
    case ANIMAL_DUCK_FLYING:
    case ANIMAL_DUCK_RESTING:
        model = 6;
        break;
    case ANIMAL_HELICOPTER:
        model = 7;
        break;
    }
    slot = (&gAnimalSlots)[model];
    switch (type) {
    case ANIMAL_DOLPHIN:
        anims = gAnimalModels[slot].unk4;
        anim = anims[animIndex];
        pose = anim->part1[frame];
        return &anim->poses[pose];
    case ANIMAL_ORCA:
        anims = gAnimalModels[slot].unk4;
        anim = anims[animIndex];
        pose = anim->part3[frame];
        return &anim->poses[pose];
    case ANIMAL_FISH_A:
    case ANIMAL_FISH_B:
    case ANIMAL_FISH_C:
        anims = gAnimalModels[slot].unk4;
        anim = anims[animIndex];
        pose = anim->part2[frame];
        return &anim->poses[pose];
    case ANIMAL_GULL_FLYING:
        anims = gAnimalModels[slot].unk4;
        anim = anims[animIndex];
        pose = anim->part1[frame];
        return &anim->poses[pose];
    case ANIMAL_LAKE_FISH:
        anims = gAnimalModels[slot].unk4;
        anim = anims[animIndex];
        pose = anim->part2[frame];
        return &anim->poses[pose];
    case ANIMAL_DUCK_FLYING:
        anims = gAnimalModels[slot].unk4;
        anim = anims[animIndex];
        pose = anim->part1[frame];
        return &anim->poses[pose];
    }
}

/* build the matrix of an animal and load it: from its angles, or from its two axes if it was placed by
   Animal_PlacePosed (`scale` is not used then) */
Gfx *Animal_LoadMatrix(Gfx *gfx, s32 index, f32 scale) {
    f32 yaw;

    if (gAnimals[index].isPosed == 0) {
        yaw = gAnimals[index].heading;
        switch (gAnimals[index].type) {
        case ANIMAL_DUCK_FLYING:
        case ANIMAL_DUCK_RESTING:
        case ANIMAL_GULL_FLYING:
        case ANIMAL_GULL_RESTING:
        case ANIMAL_ORCA:
        case ANIMAL_DOLPHIN:
        case ANIMAL_HELICOPTER:
        case ANIMAL_PENGUIN:
            yaw = -(yaw - 90.0f);
            break;
        case ANIMAL_FISH_A:
        case ANIMAL_FISH_B:
        case ANIMAL_FISH_C:
        case ANIMAL_LAKE_FISH:
            yaw = 90.0f - yaw;
            break;
        }
        Mtx_RotateTranslateScale(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], Animal_Wrap360(gAnimals[index].pitch), Animal_Wrap360(yaw), Animal_Wrap360(gAnimals[index].roll), gAnimals[index].posX, gAnimals[index].posY, gAnimals[index].posZ, scale);
    } else {
        Mtx_FromVectorsScaled(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], gAnimals[index].forwardX, gAnimals[index].forwardY, gAnimals[index].forwardZ, gAnimals[index].upX, gAnimals[index].upY, gAnimals[index].upZ, gAnimals[index].posX, gAnimals[index].posY, gAnimals[index].posZ, gAnimals[index].scale);
    }
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gAnimalMtxCount++;
    return gfx;
}

/* one model without moving parts */
Gfx *Animal_DrawRestingDuck(Gfx *gfx, s32 index) {
    s32 pad;
    s32 slot;

    slot = D_801CE774;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    gfx = Animal_LoadMatrix(gfx, index, 0.1f);
    gSPDisplayList(gfx++, gAnimalModels[slot].unk18);
    return gfx;
}

/* body and two wings of three parts each; runs the animation too */
Gfx *Animal_DrawFlyingDuck(Gfx *gfx, s32 index) {
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 frame;
    s32 pose;

    slot = D_801CE774;
    anims = gAnimalModels[slot].unk4;
    anim = anims[0];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    gfx = Animal_LoadMatrix(gfx, index, 0.1f);
    pose = anim->part4[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part7[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part6[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part5[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* one model without moving parts */
Gfx *Animal_DrawRestingGull(Gfx *gfx, s32 index) {
    s32 pad;
    s32 slot;

    slot = D_801CE76E;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    gfx = Animal_LoadMatrix(gfx, index, 0.2f);
    gSPDisplayList(gfx++, gAnimalModels[slot].unk18);
    return gfx;
}

/* body and two wings of three parts each; runs the animation too */
Gfx *Animal_DrawFlyingGull(Gfx *gfx, s32 index) {
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 frame;
    s32 pose;

    slot = D_801CE76E;
    anims = gAnimalModels[slot].unk4;
    anim = anims[0];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    gfx = Animal_LoadMatrix(gfx, index, 0.2f);
    pose = anim->part4[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part7[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part6[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part5[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* five parts. An orca that follows another is drawn at a quarter of the size. After its last frame an
   animation goes back to animation 0. */
Gfx *Animal_DrawOrca(Gfx *gfx, s32 index) {
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 frame;
    s32 animIndex;
    s32 pose;

    slot = D_801CE76A;
    animIndex = gAnimals[index].anim % 3;
    anims = gAnimalModels[slot].unk4;
    anim = anims[animIndex];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
        if (gAnimals[index].animFrame == 0) {
            gAnimals[index].anim = 0;
        }
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    if (gAnimals[index].leader == ANIMAL_NO_LEADER) {
        gfx = Animal_LoadMatrix(gfx, index, 0.2f);
    } else {
        gfx = Animal_LoadMatrix(gfx, index, 0.05f);
    }
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part5[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part4[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* five parts. On Dolphin Park the first dolphin is smaller for 20 of 100 values of gWarmUpCount, and the
   dolphins that follow it are less than half as large. After its last frame an animation goes back to 0. */
Gfx *Animal_DrawDolphin(Gfx *gfx, s32 index) {
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 frame;
    s32 animIndex;
    s32 pose;
    s32 percent;
    s32 pad[8];

    slot = gAnimalSlots;
    animIndex = gAnimals[index].anim;
    anims = gAnimalModels[slot].unk4;
    anim = anims[animIndex % 8];
    if ((gAnimals[index].isPosed == 0) && (gCurrentPauseMenuOption == -1)) {
        frame = gAnimals[index].animFrame++;
        if (frame >= (anim->frameCount - 1)) {
            gAnimals[index].anim = 0;
            gAnimals[index].animFrame = 0;
        }
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    if (gCourseID == DOLPHIN_PARK) {
        if (gAnimals[index].leader == ANIMAL_NO_LEADER) {
            percent = gWarmUpCount % 100;
            if (percent < 20) {
                gfx = Animal_LoadMatrix(gfx, index, 0.15f);
            }
            if (percent >= 20) {
                gfx = Animal_LoadMatrix(gfx, index, 0.25f);
            }
        } else {
            gfx = Animal_LoadMatrix(gfx, index, 0.07f);
        }
    } else {
        gfx = Animal_LoadMatrix(gfx, index, 0.15f);
    }
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk18);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part5[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk1C);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part4[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* six parts; the last one is the mirror image of the second, so its front faces are culled.
   The swimming penguin is drawn four times as large as the others. */
Gfx *Animal_DrawPenguin(Gfx *gfx, s32 index) {
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 frame;
    s32 animIndex;
    s32 pose;
    s32 pad[3];

    slot = D_801CE778;
    animIndex = gAnimals[index].anim;
    anims = gAnimalModels[slot].unk4;
    anim = anims[animIndex % 2];
    if (gCurrentPauseMenuOption == -1) {
        frame = gAnimals[index].animFrame;
        if (frame >= anim->frameCount) {
            gAnimals[index].animFrame = 0;
        }
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    if (gAnimals[index].state == ANIMAL_STATE_REST) {
        gfx = Animal_LoadMatrix(gfx, index, 0.15f);
    } else {
        gfx = Animal_LoadMatrix(gfx, index, 0.6f);
    }
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part4[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part5[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part6[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_FRONT | G_FOG | G_LIGHTING);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPMatrix(gfx++, &gAnimalMirrorMtx, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* three parts; larger for the first 12 entries, those that Animal_InitCourse makes */
Gfx *Animal_DrawFishA(Gfx *gfx, s32 index) {
    s32 pad[3];
    s32 frame;
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 pose;
    s32 pad2;

    slot = D_801CE76C;
    anims = gAnimalModels[slot].unk4;
    anim = anims[0];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupUnlitDL);
    if (index < 12) {
        gfx = Animal_LoadMatrix(gfx, index, 0.3f);
    } else {
        gfx = Animal_LoadMatrix(gfx, index, 0.2f);
    }
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* as Animal_DrawFishA, with the second model and animation */
Gfx *Animal_DrawFishB(Gfx *gfx, s32 index) {
    s32 pad[3];
    s32 frame;
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 pose;
    s32 pad2;

    slot = D_801CE76C;
    anims = gAnimalModels[slot].unk4;
    anim = anims[1];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupUnlitDL);
    if (index < 12) {
        gfx = Animal_LoadMatrix(gfx, index, 0.3f);
    } else {
        gfx = Animal_LoadMatrix(gfx, index, 0.2f);
    }
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk14);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk1C);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk18);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* as Animal_DrawFishA, with the third model */
Gfx *Animal_DrawFishC(Gfx *gfx, s32 index) {
    s32 pad[3];
    s32 frame;
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 pose;
    s32 pad2;

    slot = D_801CE76C;
    anims = gAnimalModels[slot].unk4;
    anim = anims[0];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupUnlitDL);
    if (index < 12) {
        gfx = Animal_LoadMatrix(gfx, index, 0.3f);
    } else {
        gfx = Animal_LoadMatrix(gfx, index, 0.2f);
    }
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk20);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk28);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk24);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* three parts */
Gfx *Animal_DrawLakeFish(Gfx *gfx, s32 index) {
    s32 pad[3];
    s32 frame;
    s32 slot;
    struct Animation *anim;
    struct Animation **anims;
    s32 pose;
    s32 pad2;

    slot = D_801CE770;
    anims = gAnimalModels[slot].unk4;
    anim = anims[0];
    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % anim->frameCount;
    }
    frame = gAnimals[index].animFrame % anim->frameCount;
    gSPDisplayList(gfx++, gAnimalSetupUnlitDL);
    gfx = Animal_LoadMatrix(gfx, index, 0.1f);
    pose = anim->part2[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part1[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    pose = anim->part3[frame];
    Model_MakePoseMatrix(&gEnvFrames[gFrameIndex].matrices[gAnimalMtxCount], anim->poses[pose].forwardX, anim->poses[pose].forwardY, anim->poses[pose].forwardZ, anim->poses[pose].upX, anim->poses[pose].upY, anim->poses[pose].upZ, anim->poses[pose].pos.x, anim->poses[pose].pos.y, anim->poses[pose].pos.z, 1.0f);
    gSPMatrix(gfx++, &gEnvFrameSeg.matrices[gAnimalMtxCount], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gAnimalMtxCount++;
    gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}

/* the body, then one of two pictures of the turning rotors, by turns */
Gfx *Animal_DrawHelicopter(Gfx *gfx, s32 index) {
    s32 sp6C;
    s32 slot;
    s32 pad[3];

    if (gCurrentPauseMenuOption == -1) {
        gAnimals[index].animFrame = (gAnimals[index].animFrame + 1) % 2;
    }
    slot = D_801CE776;
    gSPDisplayList(gfx++, gAnimalSetupLitDL);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_LIGHTING);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_OPA_SURF2);
    gfx = Animal_LoadMatrix(gfx, index, 0.4f);
    gSPDisplayList(gfx++, gAnimalModels[slot].unk8);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_PASS2);
    gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_XLU_SURF2);
    if (gAnimals[index].animFrame == 0) {
        gSPDisplayList(gfx++, gAnimalModels[slot].unkC);
    } else {
        gSPDisplayList(gfx++, gAnimalModels[slot].unk10);
    }
    return gfx;
}

/* one frame of the vertical motion of an animal: riseSpeed is pushed towards the wanted height (for most of
   them 20 below the surface of the water), with extra pushes at set times for a jump. The pitch follows from
   riseSpeed. motionTime counts the frames since the motion began. */
void Animal_RunMotion(s32 index) {
    struct Camera *camera;

    camera = &gCameras[gCameraIndexP1];
    switch (gAnimals[index].motion) {
    case ANIMAL_MOTION_FLOAT:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll) * 0.6;
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].pitch) * 0.9;
        if (Animal_Wrap180(gAnimals[index].pitch) > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (Animal_Wrap180(gAnimals[index].pitch) < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].pitch = Animal_Wrap360(gAnimals[index].pitch);
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        break;
    case ANIMAL_MOTION_LEAP:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime == 1) {
            gAnimals[index].riseSpeed += -10.0f;
        }
        if (gAnimals[index].motionTime == 7) {
            gAnimals[index].riseSpeed += 120.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(-gAnimals[index].riseSpeed);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_LEAP_NOW:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime == 1) {
            gAnimals[index].riseSpeed += 120.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(-gAnimals[index].riseSpeed);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        if (gAnimals[index].motionTime == 1) {
            gAnimals[index].anim = 3;
            gAnimals[index].animFrame = 0;
        }
        break;
    case ANIMAL_MOTION_SOMERSAULT:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 3.0f;
            } else {
                gAnimals[index].riseSpeed += 1.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 3.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime < 3) {
            gAnimals[index].riseSpeed -= 8.0f;
        }
        if ((gAnimals[index].motionTime >= 10) && (gAnimals[index].motionTime < 15)) {
            gAnimals[index].riseSpeed += 25.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.0);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        if ((gAnimals[index].motionTime > 10) && (gAnimals[index].motionTime < 40)) {
            gAnimals[index].pitch = Animal_Wrap180((gAnimals[index].motionTime - 10) * -12.0f);
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_ROLL:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 3.0f;
            } else {
                gAnimals[index].riseSpeed += 1.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime < 3) {
            gAnimals[index].riseSpeed -= 10.0f;
        }
        if ((gAnimals[index].motionTime >= 10) && (gAnimals[index].motionTime < 14)) {
            gAnimals[index].riseSpeed += 25.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.0);
        gAnimals[index].roll = 0.0f;
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        if ((gAnimals[index].motionTime > 15) && (gAnimals[index].motionTime < 45)) {
            gAnimals[index].roll = Animal_Wrap180(((gAnimals[index].motionTime - 15) * -12.0f) * 2.0f);
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        if (gAnimals[index].motionTime == 15) {
            gAnimals[index].anim = 3;
            gAnimals[index].animFrame = 0;
        }
        break;
    case ANIMAL_MOTION_JUMP:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime < 3) {
            gAnimals[index].riseSpeed -= 10.0f;
        }
        if ((gAnimals[index].motionTime >= 10) && (gAnimals[index].motionTime < 16)) {
            gAnimals[index].riseSpeed += 30.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.0);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_JUMP_BEND:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.5;
            } else {
                gAnimals[index].riseSpeed += 1.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 7.5;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime < 3) {
            gAnimals[index].riseSpeed -= 8.0f;
        }
        if ((gAnimals[index].motionTime >= 10) && (gAnimals[index].motionTime < 14)) {
            gAnimals[index].riseSpeed += 27.0f;
            gAnimals[index].anim = 3;
            gAnimals[index].animFrame = 0;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(-gAnimals[index].riseSpeed);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_STAND:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].roll = Animal_Wrap360(Animal_Wrap180(gAnimals[index].roll) * 0.9);
        gAnimals[index].anim = 5;
        gAnimals[index].animFrame = gAnimals[index].motionTime;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 80;
        break;
    case ANIMAL_MOTION_SMALL_LEAPS:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 3.5f;
            } else {
                gAnimals[index].riseSpeed += 1.5f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 0.5f;
        } else {
            gAnimals[index].riseSpeed += 0.5f;
        }
        if (gAnimals[index].motionTime == 1) {
            gAnimals[index].riseSpeed += -5.0f;
        }
        if (gAnimals[index].motionTime == 7) {
            gAnimals[index].riseSpeed += 50.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(-gAnimals[index].riseSpeed);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 30;
        break;
    case ANIMAL_MOTION_FLY_HIGH:
        if (gAnimals[index].posY >= 1000.0f) {
            gAnimalTemp1 = gAnimals[index].posY - 1000.0f;
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - 1000.0f);
        }
        if (gAnimalTemp1 > 30.0f) {
            if (gAnimals[index].posY > 1000) {
                gAnimals[index].riseSpeed -= 5.0f;
            } else {
                gAnimals[index].riseSpeed += 5.0f;
            }
        } else if (gAnimals[index].posY > 1000.0f) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        break;
    case ANIMAL_MOTION_FLY_LOW:
        if (gAnimals[index].posY >= 600.0f) {
            gAnimalTemp1 = gAnimals[index].posY - 600.0f;
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - 600.0f);
        }
        if (gAnimalTemp1 > 30.0f) {
            if (gAnimals[index].posY > 600.0f) {
                gAnimals[index].riseSpeed -= 5.0f;
            } else {
                gAnimals[index].riseSpeed += 5.0f;
            }
        } else if (gAnimals[index].posY > 600.0f) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        break;
    case ANIMAL_MOTION_HOLD:
        gAnimals[index].anim = 0;
        gAnimals[index].pitch = 0.0f;
        gAnimals[index].roll = 0.0f;
        gAnimals[index].riseSpeed = 0.0f;
        gAnimals[index].posY = 75.0f;
        break;
    case ANIMAL_MOTION_DIVE:
        if (gAnimals[index].posY >= -200.0) {
            gAnimalTemp1 = gAnimals[index].posY - -200.0;
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - -200.0);
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > -200.0f) {
                gAnimals[index].riseSpeed -= 3.0f;
            } else {
                gAnimals[index].riseSpeed += 1.5f;
            }
        } else if (gAnimals[index].posY > -200.0f) {
            gAnimals[index].riseSpeed -= 0.5f;
        } else {
            gAnimals[index].riseSpeed += 0.5f;
        }
        if (gAnimals[index].motionTime == 1) {
            gAnimals[index].riseSpeed = 5.0f;
            gAnimals[index].anim = 1;
            gAnimals[index].animFrame = 0;
        }
        if (gAnimals[index].pitch < 90.0) {
            gAnimals[index].pitch = gAnimals[index].pitch + ((90.0f - gAnimals[index].pitch) * 0.1);
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_JUMP_STEEP:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 7.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 1.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime < 3) {
            gAnimals[index].riseSpeed -= 10.0f;
        }
        if ((gAnimals[index].motionTime >= 10) && (gAnimals[index].motionTime < 14)) {
            gAnimals[index].riseSpeed += 30.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(-gAnimals[index].riseSpeed * 1.5);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_BREACH_ROLL:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 8.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 0.3f;
        } else {
            gAnimals[index].riseSpeed += 0.1f;
        }
        if (gAnimals[index].motionTime < 7) {
            gAnimals[index].riseSpeed -= 5.5f;
        }
        if ((gAnimals[index].motionTime >= 20) && (gAnimals[index].motionTime < 24)) {
            gAnimals[index].riseSpeed += 14.0f;
        }
        if (gAnimals[index].motionTime == 32) {
            Sfx_PlayOrcaSplash(Animal_Length(camera->eyeX - gAnimals[index].posX, camera->eyeZ - gAnimals[index].posZ) / 100.0f, 0x40);
        }
        gAnimals[index].riseSpeed *= 0.9;
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.5);
        gAnimals[index].roll = 0.0f;
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        if ((gAnimals[index].motionTime > 20) && (gAnimals[index].motionTime < 80)) {
            gAnimals[index].roll = Animal_Wrap180((gAnimals[index].motionTime - 20) * -6.0f);
            gAnimals[index].pitch = Animal_Wrap180(((gAnimals[index].riseSpeed >= 0.0f) ? gAnimals[index].riseSpeed : -gAnimals[index].riseSpeed) * -1.2);
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_BREACH:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
                gAnimals[index].riseSpeed -= 8.0f;
            } else {
                gAnimals[index].riseSpeed += 3.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 20.0f)) {
            gAnimals[index].riseSpeed -= 0.3f;
        } else {
            gAnimals[index].riseSpeed += 0.1f;
        }
        if (gAnimals[index].motionTime < 7) {
            gAnimals[index].riseSpeed -= 5.5f;
        }
        if ((gAnimals[index].motionTime >= 20) && (gAnimals[index].motionTime < 24)) {
            gAnimals[index].riseSpeed += 14.0f;
        }
        if (gAnimals[index].motionTime == 32) {
            Sfx_PlayOrcaSplash(Animal_Length(camera->eyeX - gAnimals[index].posX, camera->eyeZ - gAnimals[index].posZ) / 100.0f, 0x40);
        }
        gAnimals[index].riseSpeed *= 0.9;
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.5);
        gAnimals[index].roll = 0.0f;
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        if ((gAnimals[index].motionTime > 20) && (gAnimals[index].motionTime < 80)) {
            gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.2);
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        if (gAnimals[index].motionTime == 20) {
            gAnimals[index].anim = 1;
            gAnimals[index].animFrame = 0;
        }
        break;
    case ANIMAL_MOTION_SMALL_JUMP:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 40.0f)) {
                gAnimals[index].riseSpeed -= 3.0f;
            } else {
                gAnimals[index].riseSpeed += 1.0f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - 40.0f)) {
            gAnimals[index].riseSpeed -= 3.0f;
        } else {
            gAnimals[index].riseSpeed += 1.0f;
        }
        if (gAnimals[index].motionTime < 3) {
            gAnimals[index].riseSpeed -= 5.0f;
        }
        if ((gAnimals[index].motionTime >= 10) && (gAnimals[index].motionTime < 16)) {
            gAnimals[index].riseSpeed += 15.0f;
        }
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].pitch = Animal_Wrap180(-gAnimals[index].riseSpeed);
        if (gAnimals[index].pitch > 90.0) {
            gAnimals[index].pitch = 90.0f;
        }
        if (gAnimals[index].pitch < -90.0) {
            gAnimals[index].pitch = -90.0f;
        }
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        gAnimals[index].motionTime = (gAnimals[index].motionTime + 1) % 65535;
        break;
    case ANIMAL_MOTION_SWIM:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - ((gSinTable[(gAnimalClock * 200) & 0xFFF] * 20.0f) + 70.0f))) {
                gAnimals[index].riseSpeed -= 3.0f;
            } else {
                gAnimals[index].riseSpeed += 1.5f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - ((gSinTable[(gAnimalClock * 200) & 0xFFF] * 20.0f) + 70.0f))) {
            gAnimals[index].riseSpeed -= 0.5f;
        } else {
            gAnimals[index].riseSpeed += 0.5f;
        }
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.2);
        gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll) * 0.6;
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        break;
    case ANIMAL_MOTION_SWIM_DEEP:
        if (gAnimals[index].posY >= Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
            gAnimalTemp1 = gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ);
        } else {
            gAnimalTemp1 = -(gAnimals[index].posY - Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ));
        }
        if (gAnimalTemp1 > 40.0f) {
            if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - ((gSinTable[(gAnimalClock * 200) & 0xFFF] * 20.0f) + 200.0f))) {
                gAnimals[index].riseSpeed -= 3.0f;
            } else {
                gAnimals[index].riseSpeed += 1.5f;
            }
        } else if (gAnimals[index].posY > (Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) - ((gSinTable[(gAnimalClock * 200) & 0xFFF] * 20.0f) + 200.0f))) {
            gAnimals[index].riseSpeed -= 0.5f;
        } else {
            gAnimals[index].riseSpeed += 0.5f;
        }
        gAnimals[index].pitch = Animal_Wrap180(gAnimals[index].riseSpeed * -1.2);
        gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll) * 0.6;
        gAnimals[index].riseSpeed *= 0.8;
        gAnimals[index].posY += gAnimals[index].riseSpeed;
        break;
    }
}

/* swim or fly to the point `target` of the course's path: turn, lean into the turn, change the speed
   slowly. Within `reach` of the point, and with the player near enough, take the motion and the speed of the
   point and go on to the next one. With a negative target it circles the first player at a distance of
   `range`. The helicopter turns more slowly than the others. */
void Animal_FollowPath(s32 index, f32 reach) {
    if (gAnimals[index].target >= 0) {
        gAnimalTemp0 = gAnimalPaths[gCourseID][gAnimals[index].target].x;
        gAnimalTemp2 = gAnimalPaths[gCourseID][gAnimals[index].target].z;
    } else {
        gAnimalTemp1 = Animal_Wrap180(Animal_GetHeading(gAnimals[index].posX - gAnimals[index].homeX, -(gAnimals[index].posZ - gAnimals[index].homeZ)));
        gAnimalTemp0 = (gAnimals[index].range * gSinTable[((s32) ((gAnimalTemp1 / 360.0f) * 4096.0f) + 0x400) & 0xFFF]) + gAnimalPlayer1PosX;
        gAnimalTemp2 = (gAnimals[index].range * gSinTable[(s32) ((gAnimalTemp1 / 360.0f) * 4096.0f) & 0xFFF]) + gAnimalPlayer1PosZ;
        gAnimals[index].wantedSpeed = Animal_Length(gAnimalTemp0 - gAnimals[index].posX, gAnimalTemp2 - gAnimals[index].posZ) / 10.0f;
        if (gAnimals[index].wantedSpeed > 70) {
            gAnimals[index].wantedSpeed = 70.0f;
        }
    }
    gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
    if (gAnimals[index].type != 0xC) {
        if (gAnimalTemp3 >= 2) {
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 2.0f);
            if (gAnimalTemp3 > 45) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 5.0f);
            }
        }
        if (gAnimalTemp3 <= -2) {
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 2.0f);
            if (gAnimalTemp3 < -45) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 5.0f);
            }
        }
        if (((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3) < 2) {
            gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)));
        }
    } else {
        if (gAnimalTemp3 >= 0.5) {
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 0.5f);
            if (gAnimalTemp3 > 45) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 2.0f);
            }
        }
        if (gAnimalTemp3 <= -0.5) {
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 0.5f);
            if (gAnimalTemp3 < -45) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 2.0f);
            }
        }
        if (((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3) < 0.5) {
            gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)));
        }
    }
    gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180((gAnimalTemp3 / 3.0f) - gAnimals[index].roll) * 0.1));
    if (gAnimals[index].roll > 45) {
        gAnimals[index].roll = 45.0f;
    }
    if (gAnimals[index].roll < -45) {
        gAnimals[index].roll = -45.0f;
    }
    gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
    gAnimalTemp5 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
    if (gAnimals[index].type == ANIMAL_HELICOPTER) {
        gAnimals[index].pitch = gAnimalTemp5 / 7.0f;
    }
    gAnimalTemp4 = (((((180 - ((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * gAnimals[index].wantedSpeed) - gAnimalTemp5) * 0.15) + gAnimalTemp5;
    if ((Animal_LengthSq(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) < (reach * reach)) && (gAnimals[index].target >= 0)) {
        if (Animal_Length(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ) < gAnimalPaths[gCourseID][gAnimals[index].target].playerRange) {
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            if (gAnimalPaths[gCourseID][gAnimals[index].target].motion > -1.0f) {
                gAnimals[index].motion = gAnimalPaths[gCourseID][gAnimals[index].target].motion;
                gAnimals[index].motionTime = 0;
            }
            if (gAnimalPaths[gCourseID][gAnimals[index].target].speed != -1.0f) {
                gAnimals[index].wantedSpeed = gAnimalPaths[gCourseID][gAnimals[index].target].speed;
            }
            if (gAnimalPaths[gCourseID][gAnimals[index].target].speed == -2.0f) {
                gAnimals[index].wantedSpeed = gAnimalPlayer1Speed;
                if (gAnimals[index].wantedSpeed < 30.0f) {
                    gAnimals[index].wantedSpeed = 30.0f;
                }
            }
            if (gAnimalPaths[gCourseID][gAnimals[index].target].speed == -3.0f) {
                gAnimals[index].wantedSpeed = gAnimalPlayer1Speed + 10.0;
                if (gAnimals[index].wantedSpeed < 40.0f) {
                    gAnimals[index].wantedSpeed = 40.0f;
                }
            }
            if (gAnimalPaths[gCourseID][gAnimals[index].target].speed == -4.0f) {
                gAnimals[index].wantedSpeed = gAnimalPlayer1Speed + 20.0;
                if (gAnimals[index].wantedSpeed < 50.0f) {
                    gAnimals[index].wantedSpeed = 50.0f;
                }
            }
            if (gAnimalPaths[gCourseID][gAnimals[index].target].motion == -2.0f) {
                gAnimals[index].posX = gAnimalPaths[gCourseID][gAnimalPaths[gCourseID][gAnimals[index].target].next].x;
                gAnimals[index].posZ = gAnimalPaths[gCourseID][gAnimalPaths[gCourseID][gAnimals[index].target].next].z;
            }
            if ((gReverseCourses == 1) && (gAnimals[index].type == ANIMAL_ORCA)) {
                gAnimals[index].target = gAnimalPaths[gCourseID][gAnimals[index].target].nextReverse;
            } else {
                gAnimals[index].target = gAnimalPaths[gCourseID][gAnimals[index].target].next;
            }
        }
    } else {
        gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
        gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
    }
    Animal_RunMotion(index);
}

/* set the volume of the ducks' wings from the distance of the nearest flying duck to the camera */
void Animal_UpdateDuckSound(void) {
    struct Camera *camera;
    f32 nearest;
    f32 distance;
    s32 i;

    nearest = 1600000.0f;
    camera = &gCameras[gCameraIndexP1];
    for (i = 0; i < ANIMAL_MAX; i++) {
        if (gAnimals[i].type == ANIMAL_DUCK_FLYING) {
            distance = Animal_Length(camera->eyeX - gAnimals[i].posX, camera->eyeZ - gAnimals[i].posZ);
            if (distance < nearest) {
                nearest = distance;
            }
        }
    }
    nearest /= 40.0f;
    if (nearest > 50.0f) {
        Sfx_StopFlock();
    }
    Sfx_SetFlockDistance(nearest);
}

/* a fish swims to a point ahead of the first player and flees when it comes too close. Far outside the
   water around the camera it is put back somewhere near the edge. */
void Animal_UpdateFish(s32 index) {
    struct Camera *camera;
    u32 angle;

    camera = &gCameras[gCameraIndexP1];
    if (gCurrentPauseMenuOption == -1) {
        if (gAnimals[index].state == ANIMAL_STATE_CIRCLE) {
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].angle + 90.0f);
            gAnimals[index].posX = gAnimals[index].homeX + (gAnimals[index].range * gSinTable[((s32) ((gAnimals[index].angle / 360.0f) * 4096.0f) + 0x400) & 0xFFF]);
            gAnimals[index].posZ = gAnimals[index].homeZ + (gAnimals[index].range * gSinTable[(s32) ((gAnimals[index].angle / 360.0f) * 4096.0f) & 0xFFF]);
            gAnimals[index].angle += 0.5f;
        } else if ((gAnimals[index].state == ANIMAL_STATE_STAY_NEAR) || (gAnimals[index].state == ANIMAL_STATE_FLEE)) {
            gAnimals[index].anim = 0;
            gAnimalTemp3 = Animal_Wrap360(-Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
            if (gAnimals[index].leader == ANIMAL_NO_LEADER) {
                if ((gAnimals[index].state == ANIMAL_STATE_STAY_NEAR) || (gAnimals[index].state == ANIMAL_STATE_FLEE)) {
                    gAnimalTemp0 = gAnimalPlayer1PosX + ((300.0f + (gAnimalPlayer1Speed * 10.0f)) * gSinTable[((s32) ((gAnimalTemp3 / 360.0f) * 4096.0f) + 0x400) & 0xFFF]);
                    gAnimalTemp2 = gAnimalPlayer1PosZ + ((300.0f + (gAnimalPlayer1Speed * 10.0f)) * gSinTable[(s32) ((gAnimalTemp3 / 360.0f) * 4096.0f) & 0xFFF]);
                }
            } else {
                gAnimalTemp0 = gAnimals[gAnimals[index].leader].posX;
                gAnimalTemp2 = gAnimals[gAnimals[index].leader].posZ;
            }
            if (gAnimals[index].state == ANIMAL_STATE_STAY_NEAR) {
                gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            }
            if (gAnimals[index].state == ANIMAL_STATE_FLEE) {
                gAnimalTemp3 = Animal_Wrap180((Animal_GetHeading(gAnimalPlayer1PosX - gAnimals[index].posX, -(gAnimalPlayer1PosZ - gAnimals[index].posZ)) - gAnimals[index].heading) + 180.0f);
            }
            if (gAnimals[index].type == ANIMAL_FISH_A) {
                gAnimalTemp4 = 0.5f;
            }
            if (gAnimals[index].type == ANIMAL_FISH_B) {
                gAnimalTemp4 = 0.7f;
            }
            if (gAnimals[index].type == ANIMAL_FISH_C) {
                gAnimalTemp4 = 1.0f;
            }
            if (gAnimals[index].type == ANIMAL_LAKE_FISH) {
                gAnimalTemp4 = 0.7f;
            }
            if (gAnimals[index].state == ANIMAL_STATE_STAY_NEAR) {
                if (gAnimalTemp3 > 0) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + gAnimalTemp4);
                    if (gAnimalTemp3 > 45) {
                        gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + (gAnimalTemp4 * 2));
                    }
                }
                if (gAnimalTemp3 < 0) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - gAnimalTemp4);
                    if (gAnimalTemp3 < -45) {
                        gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - (gAnimalTemp4 * 2));
                    }
                }
                gAnimalTemp4 = ((180 - ((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * 10.0f;
            }
            if (gAnimals[index].state == ANIMAL_STATE_FLEE) {
                if (gAnimalTemp3 > 0) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + (gAnimalTemp4 * 3.0f));
                    if (gAnimalTemp3 > 45) {
                        gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + (gAnimalTemp4 * 6.0f));
                    }
                }
                if (gAnimalTemp3 < 0) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - (gAnimalTemp4 * 3.0f));
                    if (gAnimalTemp3 < -45) {
                        gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - (gAnimalTemp4 * 6.0f));
                    }
                }
                gAnimalTemp4 = ((180 - ((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * 25.0f;
            }
            gAnimalTemp3 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp3 + ((gAnimalTemp4 - gAnimalTemp3) * 0.1);
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            if (gAnimals[index].state == ANIMAL_STATE_STAY_NEAR) {
                if (Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ) < ((gAnimalPlayer1Speed * 500.0f) * (gAnimalPlayer1Speed * 500.0f))) {
                    gAnimals[index].state = ANIMAL_STATE_FLEE;
                }
            }
            if (gAnimals[index].state == ANIMAL_STATE_FLEE) {
                if (Animal_LengthSq(gAnimalPlayer1PosX - gAnimals[index].posX, gAnimalPlayer1PosZ - gAnimals[index].posZ) > 1000000.0f) {
                    gAnimals[index].state = ANIMAL_STATE_STAY_NEAR;
                }
            }
            gAnimalTemp0 = gWaterGrids.unk8 - gAnimals[index].posX;
            gAnimalTemp1 = gWaterGrids.unkC - gAnimals[index].posZ;
            if (Animal_LengthSq(gAnimalTemp0, gAnimalTemp1) > ((gWaterGrids.unk10 * 0.9) * 0.9)) {
                angle = Math_Rand() % 4095U;
                gAnimals[index].posX = (gSinTable[angle & 0xFFF] * (gWaterRadius * 0.8)) + gWaterGrids.unk8;
                gAnimals[index].posZ = (gSinTable[(angle + 0x400) & 0xFFF] * (gWaterRadius * 0.8)) + gWaterGrids.unkC;
                gAnimals[index].heading = (s32) (Math_Rand() & 0xFF);
            }
        }
    }
}

/* level distance of an animal from a place */
f32 Animal_DistanceTo(s32 index, f32 x, f32 z) {
    return Animal_Length(gAnimals[index].posX - x, gAnimals[index].posZ - z);
}

/* 1 if the dolphin is in one of ten circles of Dolphin Park where it must not be put or stop */
s32 Animal_IsInClosedArea(s32 index) {
    if (Animal_DistanceTo(index, 112.0f, 5108.0f) < 1100.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 3252.0f, 3922.0f) < 1200.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, -3520.0f, -85.0f) < 1770.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 179.0f, -2485.0f) < 1400.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 3063.0f, -1319.0f) < 2200.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 1425.0f, 3603.0f) < 1000.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 1159.0f, 4182.0f) < 1000.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 2441.0f, -5018.0f) < 1000.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, 32.0f, -4958.0f) < 1000.0f) {
        return 1;
    }
    if (Animal_DistanceTo(index, -2511.0f, -4971.0f) < 1000.0f) {
        return 1;
    }
    return 0;
}

/* the dolphins of Dolphin Park. The first one swims from buoy to buoy while the player follows; when the
   player turns away, slows down or falls behind, it comes to a place 600 ahead of the player, stands up in
   the water and cries. If it gets far out of view it is put next to the camera. Each lap of the buoys it
   leads is counted, and after 3, 5 and 7 laps one more dolphin joins; those swim beside the first. */
void Animal_UpdateParkDolphin(s32 index) {
    s32 i;
    s32 nearest;
    s32 choice;
    s32 pad;
    s32 nearestBuoy;
    struct Camera *camera;
    struct AnimPose *pose;

    camera = &gCameras[gCameraIndexP1];
    pose = Animal_GetBodyPose(gAnimals[index].type, gAnimals[index].anim, gAnimals[index].animFrame);
    gAnimals[index].moveY = (gAnimals[index].posY + (pose->pos.y * 0.1)) - gAnimals[index].bodyY;
    gAnimals[index].bodyX = gAnimals[index].posX;
    gAnimals[index].bodyY = gAnimals[index].posY + (pose->pos.y * 0.1);
    gAnimals[index].bodyZ = gAnimals[index].posZ;
    if (gAnimals[index].bodyY > Wave_GetHeight(gAnimals[index].bodyX, gAnimals[index].bodyZ)) {
        gDolphinSound.isUnderwater = 0;
    } else {
        gDolphinSound.isUnderwater = 1;
    }
    gDolphinSound.distance = Animal_Length(gAnimals[index].bodyX - gAnimalPlayer1PosX, gAnimals[index].bodyZ - gAnimalPlayer1PosZ) / 100.0f;
    gDolphinSound.speed = (Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ) / 90.0f) * 120.0f;
    gAnimals[index].forwardX = gSinTable[((s32) ((gAnimals[index].heading / 360) * 4096.0f) + 0x400) & 0xFFF];
    gAnimals[index].forwardZ = gSinTable[(s32) ((gAnimals[index].heading / 360) * 4096.0f) & 0xFFF];
    gAnimals[index].forwardY = 0.0f;
    if ((gStartPhase == 3) && (gCurrentPauseMenuOption == -1)) {
        if ((gAnimals[index].anim == 0) && (Animal_LengthSq(gAnimals[index].moveX, gAnimals[index].moveZ) > 2500)) {
            gAnimals[index].animFrame++;
        }
        if (gAnimals[index].leader != ANIMAL_NO_LEADER) {
            gAnimalTemp1 = gAnimals[gAnimals[index].leader].heading - 180.0f;
            switch (index) {
            case 1:
                gAnimalTemp0 = gAnimals[gAnimals[index].leader].posX + (gSinTable[((s32) (((gAnimalTemp1 - 30.0f) / 360) * 4096.0f) + 0x400) & 0xFFF] * 150.0f);
                gAnimalTemp2 = gAnimals[gAnimals[index].leader].posZ + (gSinTable[(s32) (((gAnimalTemp1 - 30.0f) / 360) * 4096.0f) & 0xFFF] * 150.0f);
                break;
            case 2:
                gAnimalTemp0 = gAnimals[gAnimals[index].leader].posX + (gSinTable[((s32) (((gAnimalTemp1 + 30.0f) / 360) * 4096.0f) + 0x400) & 0xFFF] * 200.0f);
                gAnimalTemp2 = gAnimals[gAnimals[index].leader].posZ + (gSinTable[(s32) (((gAnimalTemp1 + 30.0f) / 360) * 4096.0f) & 0xFFF] * 200.0f);
                break;
            case 3:
                gAnimalTemp0 = gAnimals[gAnimals[index].leader].posX + (gSinTable[((s32) ((gAnimalTemp1 / 360) * 4096.0f) + 0x400) & 0xFFF] * 220.0f);
                gAnimalTemp2 = gAnimals[gAnimals[index].leader].posZ + (gSinTable[(s32) ((gAnimalTemp1 / 360) * 4096.0f) & 0xFFF] * 220.0f);
                break;
            }
            gAnimals[index].wantedSpeed = Animal_Length(gAnimalTemp0 - gAnimals[index].posX, gAnimalTemp2 - gAnimals[index].posZ) / 10.0f;
            if (gAnimals[index].wantedSpeed > 80) {
                gAnimals[index].wantedSpeed = 80.0f;
            }
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (gAnimalTemp3 >= 2) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 2.0f);
                if (gAnimalTemp3 > 45) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 5.0f);
                }
            }
            if (gAnimalTemp3 <= -2) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 2.0f);
                if (gAnimalTemp3 < -45) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 5.0f);
                }
            }
            if (((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3) < 2) {
                gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)));
            }
            gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180((gAnimalTemp3 / 3.0f) - gAnimals[index].roll) * 0.1));
            if (gAnimals[index].roll > 45) {
                gAnimals[index].roll = 45.0f;
            }
            if (gAnimals[index].roll < -45.0f) {
                gAnimals[index].roll = -45.0f;
            }
            gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            gAnimalTemp5 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp5 + (((((180 - ((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * gAnimals[index].wantedSpeed) - gAnimalTemp5) * 0.15);
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            Animal_RunMotion(index);
        } else if (gAnimals[index].state == ANIMAL_STATE_TRAVEL) {
            gAnimalTemp0 = gAltBuoys[gAnimals[index].target].posX;
            gAnimalTemp1 = (gAltBuoys[gAnimals[index].target].posY - 20.0f) + Wave_GetHeight(gAnimals[index].bodyX, gAnimals[index].bodyZ);
            gAnimalTemp2 = gAltBuoys[gAnimals[index].target].posZ;
            if ((gAnimalPlayer1PosX > 0.0f) && (gAnimalPlayer1PosZ < -4000.0f)) {
                gAnimalTemp0 = 7000.0f;
                gAnimalTemp2 = -2650.0f;
                gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            }
            if ((gAnimalPlayer1PosX <= 0.0f) && (gAnimalPlayer1PosZ < -4000.0f)) {
                gAnimalTemp0 = -7000.0f;
                gAnimalTemp2 = -2650.0f;
                gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            }
            if ((gAnimalPlayer1PosX > 0.0f) && (gAnimalPlayer1PosZ > -4000.0f) && (gAnimalPlayer1PosZ < -1300.0f)) {
                gAnimalTemp0 = 5600.0f;
                gAnimalTemp2 = 0.0f;
                gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            }
            if ((gAnimalPlayer1PosX <= 0.0f) && (gAnimalPlayer1PosZ > -4000.0f) && (gAnimalPlayer1PosZ < -1300.0f)) {
                gAnimalTemp0 = -5600.0f;
                gAnimalTemp2 = 2000.0f;
                gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            }
            if ((gAnimalPlayer1PosX > 3300.0f) && (gAnimalPlayer1PosZ > -1300.0f) && (gAnimalPlayer1PosZ < 1000)) {
                gAnimalTemp0 = 5000.0f;
                gAnimalTemp2 = 1000.0f;
                gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            }
            if ((gAnimalPlayer1PosX <= -3700.0f) && (gAnimalPlayer1PosZ > -1300.0f) && (gAnimalPlayer1PosZ < 2000)) {
                gAnimalTemp0 = -5000.0f;
                gAnimalTemp2 = 2500.0f;
                gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            }
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (gAnimalTemp3 >= 2) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 2.0f);
                if (gAnimalTemp3 > 45) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 5.0f);
                }
            }
            if (gAnimalTemp3 <= -2) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 2.0f);
                if (gAnimalTemp3 < -45) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 5.0f);
                }
            }
            if (((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3) < 2) {
                gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)));
            }
            gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180((gAnimalTemp3 / 3.0f) - gAnimals[index].roll) * 0.1));
            if (gAnimals[index].roll > 45) {
                gAnimals[index].roll = 45.0f;
            }
            if (gAnimals[index].roll < -45) {
                gAnimals[index].roll = -45.0f;
            }
            gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            gAnimals[index].posY += 0.03 * (gAnimalTemp1 - gAnimals[index].posY);
            gAnimalTemp6 = 0.2f;
            gAnimalTemp7 = Animal_Length(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ);
            if (gAnimalTemp7 < 1000.0f) {
                gAnimalTemp6 = ((((1000.0f - gAnimalTemp7) + (gSinTable[(gAnimalClock * 2) & 0xFFF] * 200.0f)) / 1000.0f) * 1.5) + 0.2;
            }
            if (gAltBuoys[gAnimals[index].target - 1].type == 9) {
                gAnimalTemp6 = 1.0f;
            }
            if (gAnimalTemp6 > 1.2) {
                gAnimalTemp6 = 1.2f;
            }
            gAnimalTemp5 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp5 + (((((180 - ((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * gAnimalPlayer1TopSpeed * gAnimalTemp6) - gAnimalTemp5) * 0.15);
            if (gAnimals[index].bodyY < Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
                gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
                gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            } else {
                gAnimals[index].posX += gAnimals[index].moveX;
                gAnimals[index].posZ += gAnimals[index].moveZ;
            }
            if (Animal_LengthSq(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) < 160000.0f) {
                gAnimals[index].target = gAltBuoys[gAnimals[index].target].next;
                if (gAnimals[index].motionTime > 100) {
                    gAnimals[index].motion = ANIMAL_MOTION_FLOAT;
                    gAnimals[index].motionTime = 0;
                }
                if (gAnimals[index].target == 3) {
                    if (gAnimals[index].timer == 1) {
                        gAnimals[index].motion = ANIMAL_MOTION_SOMERSAULT;
                        gAnimals[index].motionTime = 0;
                        Sfx_PlayCrowd(2);
                        gDolphinLaps++;
                        if (gDolphinLaps == 3) {
                            gAnimals[1].type = ANIMAL_DOLPHIN;
                            if (gDolphinsEarned < 1) {
                                gDolphinsEarned = 1;
                            }
                        }
                        if (gDolphinLaps == 5) {
                            gAnimals[2].type = ANIMAL_DOLPHIN;
                            if (gDolphinsEarned < 2) {
                                gDolphinsEarned = 2;
                            }
                        }
                        if (gDolphinLaps == 7) {
                            gAnimals[3].type = ANIMAL_DOLPHIN;
                            if (gDolphinsEarned < 3) {
                                gDolphinsEarned = 3;
                            }
                        }
                    }
                    gAnimals[index].timer = 1;
                }
                if (gAltBuoys[gAnimals[index].target - 1].type == 9) {
                    gAnimals[index].anim = 0;
                    gAnimals[index].animFrame = 0;
                    choice = gWarmUpCount % 9;
                    if ((choice >= 0) && (choice < 3)) {
                        gAnimals[index].motion = ANIMAL_MOTION_SMALL_JUMP;
                    }
                    if ((choice >= 3) && (choice < 6)) {
                        gAnimals[index].motion = ANIMAL_MOTION_SOMERSAULT;
                    }
                    if ((choice >= 6) && (choice < 9)) {
                        gAnimals[index].motion = ANIMAL_MOTION_ROLL;
                    }
                    gAnimals[index].motionTime = 0;
                }
            }
            Animal_RunMotion(index);
            gAnimalTemp2 = Animal_Wrap180(-Animal_GetHeading(gAnimalPlayer1DirX, gAnimalPlayer1DirZ) - Animal_GetHeading(gAnimals[index].posX - gAnimalPlayer1PosX, -(gAnimals[index].posZ - gAnimalPlayer1PosZ)));
            if ((((gAnimalTemp2 >= 0.0f) ? gAnimalTemp2 : -gAnimalTemp2) > 120.0f) || (gAnimalPlayer1Speed < 10.0f) || (Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ) > 4000000.0f)) {
                gAnimals[index].state = ANIMAL_STATE_STAY_NEAR;
                gAnimals[index].motion = ANIMAL_MOTION_FLOAT;
                nearest = -1;
                gAnimalTemp0 = 2000000000.0f;
                for (i = 0; i < gAltBuoyCount; i++) {
                    gAnimalTemp1 = Animal_LengthSq(gAnimalPlayer1PosX - gBuoys[i].posX, gAnimalPlayer1PosZ - gBuoys[i].posZ);
                    if ((gAnimalTemp1 < gAnimalTemp0) && (gBuoys[i].use < 2)) {
                        nearest = i;
                        gAnimalTemp0 = gAnimalTemp1;
                    }
                }
                gAnimals[index].target = nearest;
            }
            gAnimalTemp0 = camera->eyeX - gAnimals[index].posX;
            gAnimalTemp1 = camera->eyeZ - gAnimals[index].posZ;
            gAnimalTemp2 = Animal_Wrap360(-Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
            gAnimalTemp3 = Animal_Wrap360(Animal_GetHeading(gAnimals[index].posX - camera->eyeX, -(gAnimals[index].posZ - camera->eyeZ)));
            if ((Animal_LengthSq(gAnimalTemp0, gAnimalTemp1) > 16000000.0f) || ((((Animal_Wrap180(gAnimalTemp3 - gAnimalTemp2) >= 0.0f) ? Animal_Wrap180(gAnimalTemp3 - gAnimalTemp2) : -Animal_Wrap180(gAnimalTemp3 - gAnimalTemp2)) > 100.0f) && (Animal_LengthSq(gAnimalTemp0, gAnimalTemp1) > 250000.0f))) {
                gAnimalTemp0 = gAnimals[index].posX;
                gAnimalTemp1 = gAnimals[index].posZ;
                gAnimalTemp4 = Animal_Wrap360(180.0f - Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
                gAnimals[index].posX = camera->eyeX + (gSinTable[((s32) ((gAnimalTemp4 / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * 200.0f);
                gAnimals[index].posZ = camera->eyeZ + (gSinTable[(s32) ((gAnimalTemp4 / 360.0f) * 4096.0f) & 0xFFF] * 200.0f);
                if (Animal_IsInClosedArea(index)) {
                    gAnimals[index].posX = gAnimalTemp0;
                    gAnimals[index].posZ = gAnimalTemp1;
                }
            }
            if (gAnimals[index].anim == 5) {
                gAnimals[index].animFrame++;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_STAY_NEAR) {
            gAnimals[index].timer = 0;
            gDolphinLaps = 0;
            gAnimalTemp4 = Animal_Wrap360(-Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
            gAnimalTemp0 = gAnimalPlayer1PosX + (gSinTable[((s32) ((gAnimalTemp4 / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * 600.0f);
            gAnimalTemp1 = gAnimalPlayer1PosZ + (gSinTable[(s32) ((gAnimalTemp4 / 360.0f) * 4096.0f) & 0xFFF] * 600.0f);
            gAnimalTemp2 = gAltBuoys[gAnimals[index].target].posX;
            gAnimalTemp3 = gAltBuoys[gAnimals[index].target].posZ;
            if ((gAnimalPlayer1PosX > 0.0f) && (gAnimalPlayer1PosZ < -4000.0f)) {
                gAnimalTemp2 = 7000.0f;
                gAnimalTemp3 = -2650.0f;
            }
            if ((gAnimalPlayer1PosX <= 0.0f) && (gAnimalPlayer1PosZ < -4000.0f)) {
                gAnimalTemp2 = -7000.0f;
                gAnimalTemp3 = -2650.0f;
            }
            if ((gAnimalPlayer1PosX > 0.0f) && (gAnimalPlayer1PosZ > -4000.0f) && (gAnimalPlayer1PosZ < -1300.0f)) {
                gAnimalTemp2 = 5600.0f;
                gAnimalTemp3 = 0.0f;
            }
            if ((gAnimalPlayer1PosX <= 0.0f) && (gAnimalPlayer1PosZ > -4000.0f) && (gAnimalPlayer1PosZ < -1300.0f)) {
                gAnimalTemp2 = -5600.0f;
                gAnimalTemp3 = 2000.0f;
            }
            if ((gAnimalPlayer1PosX > 3300.0f) && (gAnimalPlayer1PosZ > -1300.0f) && (gAnimalPlayer1PosZ < 1000)) {
                gAnimalTemp2 = 5000.0f;
                gAnimalTemp3 = 1000.0f;
            }
            if ((gAnimalPlayer1PosX <= -3700.0f) && (gAnimalPlayer1PosZ > -1300.0f) && (gAnimalPlayer1PosZ < 2000)) {
                gAnimalTemp2 = -5000.0f;
                gAnimalTemp3 = 2500.0f;
            }
            gAnimalTemp5 = Animal_Length(gAnimalTemp0 - gAnimalTemp2, gAnimalTemp1 - gAnimalTemp3);
            if (gAnimalTemp5 > 500.0f) {
                gAnimalTemp5 = 500.0f;
            }
            gAnimalTemp3 = Animal_Wrap360(Animal_GetHeading(gAnimalTemp2 - gAnimalTemp0, -(gAnimalTemp3 - gAnimalTemp1)));
            if (Animal_Wrap180(gAnimalTemp3 - gAnimalTemp4) > 90) {
                gAnimalTemp3 = Animal_Wrap360(gAnimalTemp4 + 90.0f);
            }
            if (Animal_Wrap180(gAnimalTemp3 - gAnimalTemp4) < -90) {
                gAnimalTemp3 = Animal_Wrap360(gAnimalTemp4 - 90.0f);
            }
            gAnimalTemp0 = gAnimalTemp0 + (gSinTable[((s32) ((gAnimalTemp3 / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * gAnimalTemp5);
            gAnimalTemp2 = gAnimalTemp1 + (gSinTable[(s32) ((gAnimalTemp3 / 360.0f) * 4096.0f) & 0xFFF] * gAnimalTemp5);
            gAnimalTemp1 = Wave_GetHeight(gAnimalTemp0, gAnimalTemp2) - 20.0f;
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (gAnimals[index].anim != 5) {
                if (gAnimalTemp3 >= 2) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 2.0f);
                    if (gAnimalTemp3 > 45) {
                        gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 5.0f);
                    }
                }
                if (gAnimalTemp3 <= -2) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 2.0f);
                    if (gAnimalTemp3 < -45) {
                        gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 5.0f);
                    }
                }
                if (((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3) < 2) {
                    gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)));
                }
            }
            gAnimals[index].posY += 0.03 * (gAnimalTemp1 - gAnimals[index].posY);
            gAnimalTemp6 = gAnimalPlayer1Speed / gAnimalPlayer1TopSpeed;
            gAnimalTemp7 = Animal_Length(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2);
            if (gAnimalTemp7 < 2000) {
                gAnimalTemp6 = ((gAnimalTemp7 / 2000.0f) * 1.2) + gAnimalTemp6;
            }
            if ((gAnimals[index].anim == 5) && ((gAnimals[index].animFrame == 0x23) || (gAnimals[index].animFrame == 0x2D)) && (gGameMode == 4)) {
                gDolphinSound.cry = 0xA;
            }
            if (Animal_LengthSq(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) < 2500.0f) {
                gAnimalTemp6 = 0.0f;
                if (!Animal_IsInClosedArea(index) && (gAnimals[index].anim != 5)) {
                    gAnimals[index].anim = 5;
                    gAnimals[index].animFrame = 0;
                }
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + (Animal_Wrap180(Animal_GetHeading(gAnimals[index].posX - gAnimalPlayer1PosX, -(gAnimals[index].posZ - gAnimalPlayer1PosZ)) - gAnimals[index].heading) * 0.1));
            } else {
                gAnimals[index].motion = ANIMAL_MOTION_FLOAT;
            }
            if (gAnimals[index].anim != 5) {
                gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180((gAnimalTemp3 / 3.0f) - gAnimals[index].roll) * 0.1));
                if (gAnimals[index].roll > 45) {
                    gAnimals[index].roll = 45.0f;
                }
                if (gAnimals[index].roll < -45) {
                    gAnimals[index].roll = -45.0f;
                }
                gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            } else {
                gAnimals[index].roll = 0.0f;
                gAnimals[index].pitch = 0.0f;
            }
            if (gAnimalTemp6 > 1.5) {
                gAnimalTemp6 = 1.5f;
            }
            gAnimalTemp5 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp5 + (((((180 - ((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * gAnimalPlayer1TopSpeed * gAnimalTemp6) - gAnimalTemp5) * 0.15);
            gAnimalTemp0 = gAnimals[index].posX;
            gAnimalTemp1 = gAnimals[index].posY;
            gAnimalTemp2 = gAnimals[index].posZ;
            if (gAnimals[index].bodyY < Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ)) {
                gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
                gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            } else {
                gAnimals[index].posX += gAnimals[index].moveX;
                gAnimals[index].posZ += gAnimals[index].moveZ;
            }
            for (i = 0; i < 8; i++) {
                gAnimalTemp6 = gAnimalTemp0 + (((gAnimals[index].posX + (gAnimals[index].forwardX * 500.0f)) - gAnimalTemp0) / 8.0f * i);
                gAnimalTemp7 = gAnimals[index].posY - 10.0f;
                gAnimalTemp8 = gAnimalTemp2 + (((gAnimals[index].posZ + (gAnimals[index].forwardZ * 500.0f)) - gAnimalTemp2) / 8.0f * i);
                if ((Collision_TestTriangles(gAnimalTemp6, gAnimalTemp7, gAnimalTemp8, &gAnimalTemp3, &gAnimalTemp4, &gAnimalTemp5) + Collision_TestBoxes(gAnimalTemp6, gAnimalTemp7, gAnimalTemp8, &gAnimalTemp3, &gAnimalTemp4, &gAnimalTemp5) + Collision_TestWalls(gAnimalTemp6, gAnimalTemp8, &gAnimalTemp3, &gAnimalTemp5)) > 0.0) {
                    gAnimals[index].posX = gAnimalTemp0;
                    gAnimals[index].posY = gAnimalTemp1;
                    gAnimals[index].posZ = gAnimalTemp2;
                    gAnimals[index].moveX = 0.0f;
                    gAnimals[index].moveY = 0.0f;
                    gAnimals[index].moveZ = 0.0f;
                }
            }
            Animal_RunMotion(index);
            gAnimalTemp0 = Animal_Length(gAnimals[index].posX - gAltBuoys[gAnimals[index].target].posX, gAnimals[index].posZ - gAltBuoys[gAnimals[index].target].posZ);
            if ((gAnimalTemp0 < 1000.0f) && (gAnimalPlayer1Speed > 11.0f)) {
                gAnimals[index].state = ANIMAL_STATE_TRAVEL;
                gAnimals[index].target = gAltBuoys[gAnimals[index].target].next;
                gAnimals[index].motion = ANIMAL_MOTION_FLOAT;
            }
            if (gAnimalTemp0 > 3000.0f) {
                nearestBuoy = -1;
                gAnimalTemp0 = 2000000000.0f;
                for (i = 0; i < gAltBuoyCount; i++) {
                    gAnimalTemp1 = Animal_LengthSq(gAnimalPlayer1PosX - gAltBuoys[i].posX, gAnimalPlayer1PosZ - gAltBuoys[i].posZ);
                    if ((gAnimalTemp1 < gAnimalTemp0) && (gAltBuoys[i].use < 2)) {
                        nearestBuoy = i;
                        gAnimalTemp0 = gAnimalTemp1;
                    }
                }
                gAnimals[index].target = nearestBuoy;
            }
            gAnimalTemp0 = camera->eyeX - gAnimals[index].posX;
            gAnimalTemp1 = camera->eyeZ - gAnimals[index].posZ;
            gAnimalTemp2 = Animal_Wrap360(-Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
            gAnimalTemp3 = Animal_Wrap360(Animal_GetHeading(gAnimals[index].posX - camera->eyeX, -(gAnimals[index].posZ - camera->eyeZ)));
            if ((Animal_LengthSq(gAnimalTemp0, gAnimalTemp1) > 16000000.0f) || ((((Animal_Wrap180(gAnimalTemp3 - gAnimalTemp2) >= 0.0f) ? Animal_Wrap180(gAnimalTemp3 - gAnimalTemp2) : -Animal_Wrap180(gAnimalTemp3 - gAnimalTemp2)) > 100.0f) && (Animal_LengthSq(gAnimalTemp0, gAnimalTemp1) > 250000.0f))) {
                gAnimalTemp0 = gAnimals[index].posX;
                gAnimalTemp1 = gAnimals[index].posZ;
                gAnimalTemp4 = Animal_Wrap360(180.0f - Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
                gAnimals[index].posX = camera->eyeX + (gSinTable[((s32) ((gAnimalTemp4 / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * 200.0f);
                gAnimals[index].posZ = camera->eyeZ + (gSinTable[(s32) ((gAnimalTemp4 / 360.0f) * 4096.0f) & 0xFFF] * 200.0f);
                if (Animal_IsInClosedArea(index)) {
                    gAnimals[index].posX = gAnimalTemp0;
                    gAnimals[index].posZ = gAnimalTemp1;
                }
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_TURN) {
            gAnimalTemp0 = Animal_Wrap180(gAnimals[index].angle - gAnimals[index].heading);
            if (gAnimalTemp0 >= 10) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 10.0f);
            }
            if (gAnimalTemp0 <= -10) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 10.0f);
            }
            gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180((gAnimalTemp3 / 3.0f) - gAnimals[index].roll) * 0.1));
            if (gAnimals[index].roll > 45) {
                gAnimals[index].roll = 45.0f;
            }
            if (gAnimals[index].roll < -45) {
                gAnimals[index].roll = -45.0f;
            }
            gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            gAnimalTemp6 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            if (gAnimalTemp6 > 100.0) {
                gAnimalTemp6 = 100.0f;
            }
            Animal_RunMotion(index);
            if (((gAnimalTemp0 >= 0.0f) ? gAnimalTemp0 : -gAnimalTemp0) < 10.0f) {
                gAnimals[index].state = ANIMAL_STATE_STAY_NEAR;
            }
            gAnimalTemp0 = gAnimals[index].posX;
            gAnimalTemp1 = gAnimals[index].posY;
            gAnimalTemp2 = gAnimals[index].posZ;
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp6);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp6);
            for (i = 0; i < 4; i++) {
                gAnimalTemp6 = gAnimalTemp0 + ((gAnimals[index].posX - gAnimalTemp0) / 4.0f * i);
                gAnimalTemp7 = gAnimals[index].posY - 20.0f;
                gAnimalTemp6 = gAnimalTemp2 + ((gAnimals[index].posZ - gAnimalTemp2) / 4.0f * i);
                if ((Collision_TestTriangles(gAnimalTemp6, gAnimalTemp7, gAnimalTemp8, &gAnimalTemp3, &gAnimalTemp4, &gAnimalTemp5) + Collision_TestBoxes(gAnimalTemp6, gAnimalTemp7, gAnimalTemp8, &gAnimalTemp3, &gAnimalTemp4, &gAnimalTemp5) + Collision_TestWalls(gAnimalTemp6, gAnimalTemp8, &gAnimalTemp3, &gAnimalTemp5)) > 0.0) {
                    gAnimals[index].posX = gAnimalTemp0;
                    gAnimals[index].posY = gAnimalTemp1;
                    gAnimals[index].posZ = gAnimalTemp2;
                    gAnimals[index].moveX *= 0.5f;
                    gAnimals[index].moveY *= 0.5f;
                    gAnimals[index].moveZ *= 0.5f;
                }
            }
        }
    }
}

/* the three dolphins of Sunset Bay follow the course's path. In the last lap they gather near x 4800,
   z 4000: the first circles, the second mirrors it and the third stays between them and jumps. */
void Animal_UpdateBayDolphin(s32 index) {
    struct Animal *animal;
    s32 pad;

    animal = &gAnimals[index];
    if ((gStartPhase == 3) && (gCurrentPauseMenuOption == -1)) {
        if (animal->state == ANIMAL_STATE_TRAVEL) {
            Animal_FollowPath(index, 200.0f);
            if (gLapCount == (gAnimalPlayer1Laps + 1U)) {
                /* the end of gCutsceneCameras is the address of gAnimals[0] */
                if ((s32) animal == (s32) &gCutsceneCameras[2]) {
                    gAnimals[0].posX = 6000.0f;
                    gAnimals[0].posZ = 4000.0f;
                    gAnimals[0].heading = 90.0f;
                    gAnimals[0].wantedSpeed = 25.0f;
                    gAnimals[0].target = 0;
                    gAnimals[0].state = ANIMAL_STATE_CIRCLE;
                    gAnimals[0].type = ANIMAL_DOLPHIN;
                }
                if ((s32) animal == (s32) &gAnimals[1]) {
                    gAnimals[1].state = ANIMAL_STATE_MIRROR;
                    gAnimals[1].type = ANIMAL_DOLPHIN;
                    gAnimals[1].leader = 0;
                }
                if ((s32) animal == (s32) &gAnimals[2]) {
                    gAnimals[2].posX = 4800.0f;
                    gAnimals[2].leader = 0;
                    gAnimals[2].posZ = 4000.0f;
                    gAnimals[2].heading = 180.0f;
                    gAnimals[2].state = ANIMAL_STATE_REST;
                    gAnimals[2].type = ANIMAL_DOLPHIN;
                }
            }
        } else if (animal->state == ANIMAL_STATE_CIRCLE) {
            Animal_FollowPath(index, 100.0f);
        } else if (animal->state == ANIMAL_STATE_MIRROR) {
            animal->posX = gAnimals[animal->leader].posX + 50.0f;
            animal->posY = gAnimals[animal->leader].posY;
            animal->posZ = 4000.0f - (gAnimals[animal->leader].posZ - 4000.0f);
            animal->heading = -gAnimals[animal->leader].heading;
            animal->roll = gAnimals[animal->leader].roll;
            animal->pitch = gAnimals[animal->leader].pitch;
        } else if (animal->state == ANIMAL_STATE_REST) {
            if (((gAnimals[animal->leader].target == 0) || (gAnimals[animal->leader].target == 5)) && (gAnimals[animal->leader].motionTime == 1)) {
                animal->motion = ANIMAL_MOTION_JUMP_STEEP;
                animal->motionTime = 0;
                animal->anim = animal->animFrame = 0;
            }
            if ((gAnimals[animal->leader].target == 1) || (gAnimals[animal->leader].target == 6)) {
                animal->motion = ANIMAL_MOTION_FLOAT;
                animal->motionTime = 0;
                animal->anim = 6;
                animal->animFrame = 0xA;
            }
            Animal_RunMotion(index);
        } else if (animal->state == ANIMAL_STATE_STAY_NEAR) {
            Animal_FollowPath(index, 200.0f);
        }
    }
}

/* the helicopter of Port Blue follows its path; its sound depends on the distance to the player */
void Animal_UpdateHelicopter(s32 index) {
    gAnimalTemp0 = Animal_Length(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ) / 40.0f;
    gAnimalTemp1 = 0.0f;
    Sfx_SetHelicopterDistance(gAnimalTemp0, gAnimalTemp1);
    if ((gCurrentPauseMenuOption == -1) && (gAnimals[index].state == ANIMAL_STATE_TRAVEL)) {
        Animal_FollowPath(index, 400.0f);
    }
}

/* gulls circle about one of two places of the course. When the first player comes within 1000 of it, they
   move to the other place. */
void Animal_UpdateGullFlock(s32 index) {
    if (gCurrentPauseMenuOption == -1) {
        if (gAnimals[index].state == ANIMAL_STATE_TRAVEL) {
            gAnimals[index].anim = 0;
            switch (gCourseID) {
            case SUNNY_BEACH:
                if (gAnimals[index].target == 0) {
                    gAnimalTemp0 = 3000.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = 1100.0f;
                } else {
                    gAnimalTemp0 = -3500.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = -1100.0f;
                }
                break;
            case SOUTHERN_ISLAND:
                if (gAnimals[index].target == 0) {
                    gAnimalTemp0 = 4000.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = -2600.0f;
                } else {
                    gAnimalTemp0 = -290.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = 4800.0f;
                }
                break;
            }
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3) > 170) {
                if (!(index & 1)) {
                    gAnimalTemp3 = 170.0f;
                } else {
                    gAnimalTemp3 = -170.0f;
                }
            }
            if (!(index & 1)) {
                if (gAnimalTemp3 > 0) {
                    gAnimals[index].heading += 2.0f;
                    if (gAnimalTemp3 > 45) {
                        gAnimals[index].heading += 3.0f;
                    }
                }
                if (gAnimalTemp3 < 0) {
                    gAnimals[index].heading -= 2.0f;
                    if (gAnimalTemp3 < -45) {
                        gAnimals[index].heading -= 3.0f;
                    }
                }
            } else {
                if (gAnimalTemp3 < 0) {
                    gAnimals[index].heading -= 2.0f;
                    if (gAnimalTemp3 < -45) {
                        gAnimals[index].heading -= 3.0f;
                    }
                }
                if (gAnimalTemp3 > 0) {
                    gAnimals[index].heading += 2.0f;
                    if (gAnimalTemp3 > 45) {
                        gAnimals[index].heading += 3.0f;
                    }
                }
            }
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading);
            gAnimals[index].posY += 0.05 * (gAnimalTemp1 - gAnimals[index].posY);
            gAnimalTemp4 = ((180 - ((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * 30.0f;
            gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180(gAnimalTemp3 - gAnimals[index].roll) * 0.1));
            if (gAnimals[index].roll > 45) {
                gAnimals[index].roll = 45.0f;
            }
            if (gAnimals[index].roll < -45) {
                gAnimals[index].roll = -45.0f;
            }
            gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            gAnimalTemp3 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp3 + ((gAnimalTemp4 - gAnimalTemp3) * 0.1);
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            if (Animal_Length(gAnimalTemp0 - gAnimals[index].posX, gAnimalTemp2 - gAnimals[index].posZ) < gAnimals[index].range) {
                gAnimals[index].state = ANIMAL_STATE_FLY_STRAIGHT;
                gAnimals[index].timer = 0;
                gAnimals[index].timeLimit = (Math_Rand() & 0xF) + 0xA;
                gAnimals[index].range = ((Math_Rand() & 0xF) * 10.0f) + 200.0f;
            }
            if (Animal_Length(gAnimalPlayer1PosX - gAnimalTemp0, gAnimalPlayer1PosZ - gAnimalTemp2) < 1000) {
                gAnimals[index].target = (gAnimals[index].target + 1) % 2;
                gAnimals[index].state = ANIMAL_STATE_FLY_STRAIGHT;
                gAnimals[index].timer = 0;
                gAnimals[index].timeLimit = (Math_Rand() & 0xF) + 0xA;
            }
            if (gAnimals[index].animFrame == 0xF) {
                gAnimals[index].animFrame = 0;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_FLY_STRAIGHT) {
            switch (gCourseID) {
            case SUNNY_BEACH:
                if (gAnimals[index].target == 0) {
                    gAnimalTemp0 = 3000.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = 1100.0f;
                } else {
                    gAnimalTemp0 = -3500.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = -1100.0f;
                }
                break;
            case SOUTHERN_ISLAND:
                if (gAnimals[index].target == 0) {
                    gAnimalTemp0 = 4000.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = -2600.0f;
                } else {
                    gAnimalTemp0 = -290.0f;
                    gAnimalTemp1 = gAnimals[index].posY;
                    gAnimalTemp2 = 4800.0f;
                }
                break;
            }
            if (Animal_LengthSq(gAnimals[index].moveZ, gAnimals[index].moveZ) < 1600) {
                gAnimals[index].moveX = gAnimals[index].moveX + (gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * 2);
                gAnimals[index].moveZ = gAnimals[index].moveZ + (gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * 2);
            }
            gAnimals[index].posX += gAnimals[index].moveX;
            gAnimals[index].posY += gAnimals[index].moveY;
            gAnimals[index].posZ += gAnimals[index].moveZ;
            gAnimals[index].timer++;
            if (gAnimals[index].timer >= gAnimals[index].timeLimit) {
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
                gAnimals[index].state = ANIMAL_STATE_TRAVEL;
            }
            if (Animal_LengthSq(gAnimalPlayer1PosX - gAnimalTemp0, gAnimalPlayer1PosZ - gAnimalTemp2) < 1000000.0f) {
                gAnimals[index].target = (gAnimals[index].target + 1) % 2;
            }
        }
    }
}

/* a gull rests on its perch, flies away when a player comes within `range`, and returns. Animal_Update uses
   it on Marine Fortress only; the cases for Sunny Beach and Drake Lake, where the perch is a buoy or another
   object of the course, do not run. */
void Animal_UpdatePerchedGull(s32 index) {
    if (gCurrentPauseMenuOption == -1) {
        if (gAnimals[index].state == ANIMAL_STATE_REST) {
            switch (gCourseID) {
            case SUNNY_BEACH:
                switch (gGameMode) {
                case 0:
                case 4:
                    gAnimals[index].posX = gBuoys[gAnimals[index].perch].posX;
                    gAnimals[index].posZ = gBuoys[gAnimals[index].perch].posZ;
                    gAnimals[index].posY = gBuoys[gAnimals[index].perch].posY + 50.0f;
                    break;
                case 11:
                    gAnimals[index].posX = gCourseObjects[gAnimals[index].perch].posX;
                    gAnimals[index].posZ = gCourseObjects[gAnimals[index].perch].posZ;
                    gAnimals[index].posY = gCourseObjects[gAnimals[index].perch].posY + 135.0f;
                    break;
                }
                break;
            case MARINE_FORTRESS:
                gAnimals[index].posX = gAnimals[index].homeX;
                gAnimals[index].posY = gAnimals[index].homeY;
                gAnimals[index].posZ = gAnimals[index].homeZ;
                break;
            case DRAKE_LAKE:
                switch (gGameMode) {
                case 0:
                case 4:
                    gAnimals[index].posX = gBuoys[gAnimals[index].perch].posX;
                    gAnimals[index].posZ = gBuoys[gAnimals[index].perch].posZ;
                    gAnimals[index].posY = gBuoys[gAnimals[index].perch].posY;
                    break;
                case 11:
                    gAnimals[index].posX = gCourseObjects[gAnimals[index].perch].posX;
                    gAnimals[index].posZ = gCourseObjects[gAnimals[index].perch].posZ;
                    gAnimals[index].posY = gCourseObjects[gAnimals[index].perch].posY + 135.0f;
                    break;
                }
                break;
            }
            gAnimals[index].roll = 0.0f;
            gAnimalTemp0 = Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ);
            gAnimalTemp1 = Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer2PosX, gAnimals[index].posZ - gAnimalPlayer2PosZ);
            if (gAnimalTemp0 < (gAnimals[index].range * gAnimals[index].range)) {
                if (gCourseID != MARINE_FORTRESS) {
                    gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimals[index].posX - gAnimalPlayer1PosX, -(gAnimals[index].posZ - gAnimalPlayer1PosZ)));
                } else {
                    gAnimals[index].heading = Animal_Wrap180(Animal_GetHeading(gAnimals[index].posX - gAnimalPlayer1PosX, -(gAnimals[index].posZ - gAnimalPlayer1PosZ)) + ((s32) (Math_Rand() & 0xFF) - 0x80));
                }
            }
            if (gAnimalTemp1 < (gAnimals[index].range * gAnimals[index].range)) {
                if (gCourseID != MARINE_FORTRESS) {
                    gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimals[index].posX - gAnimalPlayer2PosX, -(gAnimals[index].posZ - gAnimalPlayer2PosZ)));
                } else {
                    gAnimals[index].heading = Animal_Wrap180(Animal_GetHeading(gAnimals[index].posX - gAnimalPlayer2PosX, -(gAnimals[index].posZ - gAnimalPlayer2PosZ)) + ((s32) (Math_Rand() & 0xFF) - 0x80));
                }
            }
            if ((gAnimalTemp0 < (gAnimals[index].range * gAnimals[index].range)) || (gAnimalTemp1 < (gAnimals[index].range * gAnimals[index].range))) {
                gAnimals[index].state = ANIMAL_STATE_TAKE_OFF;
                gAnimals[index].anim = 0;
                gAnimals[index].animFrame = 0;
                gAnimals[index].moveX = gAnimals[index].moveZ = 0.0f;
                gAnimals[index].moveY = 10.0f;
                if (gAnimals[index].type == ANIMAL_DUCK_RESTING) {
                    gAnimals[index].type = ANIMAL_DUCK_FLYING;
                }
                if (gAnimals[index].type == ANIMAL_GULL_RESTING) {
                    gAnimals[index].type = ANIMAL_GULL_FLYING;
                }
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_TAKE_OFF) {
            gAnimals[index].anim = 1;
            gAnimals[index].posY += gAnimals[index].moveY;
            gAnimals[index].timer++;
            gAnimals[index].animFrame += 3;
            if (gAnimals[index].animFrame > 20) {
                gAnimals[index].animFrame = 1;
            }
            if (gAnimals[index].timer > 10) {
                gAnimals[index].state = ANIMAL_STATE_FLY_STRAIGHT;
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_FLY_STRAIGHT) {
            if (Animal_LengthSq(gAnimals[index].moveX, gAnimals[index].moveZ) < 400) {
                gAnimals[index].moveX = gAnimals[index].moveX + (gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * 1);
                gAnimals[index].moveZ = gAnimals[index].moveZ + (gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * 1);
            } else {
                gAnimals[index].moveX = (gAnimals[index].moveX / Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ)) * 20.0f;
                gAnimals[index].moveZ = (gAnimals[index].moveZ / Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ)) * 20.0f;
            }
            gAnimals[index].posX += gAnimals[index].moveX;
            gAnimals[index].posY += gAnimals[index].moveY;
            gAnimals[index].posZ += gAnimals[index].moveZ;
            gAnimals[index].timer++;
            if (gAnimals[index].timer >= 4) {
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
                gAnimals[index].state = ANIMAL_STATE_RETURN;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_RETURN) {
            gAnimals[index].anim = 0;
            switch (gCourseID) {
            case SUNNY_BEACH:
                switch (gGameMode) {
                case 0:
                case 4:
                    gAnimalTemp0 = gBuoys[gAnimals[index].perch].posX;
                    gAnimalTemp1 = gBuoys[gAnimals[index].perch].posY + 50.0f;
                    gAnimalTemp2 = gBuoys[gAnimals[index].perch].posZ;
                    break;
                case 11:
                    gAnimalTemp0 = gCourseObjects[gAnimals[index].perch].posX;
                    gAnimalTemp1 = gCourseObjects[gAnimals[index].perch].posY + 135.0f;
                    gAnimalTemp2 = gCourseObjects[gAnimals[index].perch].posZ;
                    break;
                }
                break;
            case MARINE_FORTRESS:
                gAnimalTemp0 = gAnimals[index].homeX;
                gAnimalTemp1 = gAnimals[index].homeY;
                gAnimalTemp2 = gAnimals[index].homeZ;
                break;
            case DRAKE_LAKE:
                switch (gGameMode) {
                case 0:
                case 4:
                    gAnimalTemp0 = gBuoys[gAnimals[index].perch].posX;
                    gAnimalTemp1 = gBuoys[gAnimals[index].perch].posY;
                    gAnimalTemp2 = gBuoys[gAnimals[index].perch].posZ;
                    break;
                case 11:
                    gAnimalTemp0 = gCourseObjects[gAnimals[index].perch].posX;
                    gAnimalTemp1 = gCourseObjects[gAnimals[index].perch].posY + 135.0f;
                    gAnimalTemp2 = gCourseObjects[gAnimals[index].perch].posZ;
                    break;
                }
                break;
            }
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (gAnimalTemp3 > 0.0f) {
                gAnimals[index].heading += 2.0f;
                if (gAnimalTemp3 > 45) {
                    gAnimals[index].heading += 3.0f;
                }
            }
            if (gAnimalTemp3 < 0.0f) {
                gAnimals[index].heading -= 2.0f;
                if (gAnimalTemp3 < -45) {
                    gAnimals[index].heading -= 3.0f;
                }
            }
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading);
            gAnimals[index].posY += 0.05 * (gAnimalTemp1 - gAnimals[index].posY);
            gAnimalTemp4 = ((180 - ((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * 20.0f;
            if (Animal_LengthSq(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) < 80000.0f) {
                gAnimalTemp4 = gAnimalTemp4 * (Animal_Length(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) * 0.005);
                gAnimals[index].posX += 0.05 * (gAnimalTemp0 - gAnimals[index].posX);
                gAnimals[index].posZ += 0.05 * (gAnimalTemp2 - gAnimals[index].posZ);
            }
            gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180(gAnimalTemp3 - gAnimals[index].roll) * 0.1));
            if (gAnimals[index].roll > 45.0f) {
                gAnimals[index].roll = 45.0f;
            }
            if (gAnimals[index].roll < -45.0f) {
                gAnimals[index].roll = -45.0f;
            }
            gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            gAnimalTemp3 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp3 + ((gAnimalTemp4 - gAnimalTemp3) * 0.1);
            if (Animal_LengthSq(gAnimals[index].moveX, gAnimals[index].moveZ) < 900) {
                gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
                gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            } else {
                gAnimals[index].posX += (gAnimals[index].moveX = (gAnimals[index].moveX / Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ)) * 30.0f);
                gAnimals[index].posZ += (gAnimals[index].moveZ = (gAnimals[index].moveZ / Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ)) * 30.0f);
            }
            if (Animal_LengthSq(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) < 200) {
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
                gAnimals[index].state = ANIMAL_STATE_REST;
                if (gAnimals[index].type == ANIMAL_DUCK_FLYING) {
                    gAnimals[index].type = ANIMAL_DUCK_RESTING;
                }
                if (gAnimals[index].type == ANIMAL_GULL_FLYING) {
                    gAnimals[index].type = ANIMAL_GULL_RESTING;
                }
            }
            if ((Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ) < 4000000.0f) || (Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer2PosX, gAnimals[index].posZ - gAnimalPlayer2PosZ) < 4000000.0f)) {
                gAnimals[index].state = ANIMAL_STATE_FLY_STRAIGHT;
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
                gAnimals[index].moveY = 5.0f;
            }
        }
    }
}

/* ducks swim at a point of the path. When the first player comes near one, all of them take off, fly past
   the next points and land at every fourth one. */
void Animal_UpdateDuck(s32 index) {
    s32 i;

    if (gCurrentPauseMenuOption == -1) {
        if (gAnimals[index].state == ANIMAL_STATE_REST) {
            gAnimals[index].posX = gAnimalPaths[gCourseID][gAnimals[index].target].x + gAnimals[index].homeX;
            gAnimals[index].posZ = gAnimalPaths[gCourseID][gAnimals[index].target].z + gAnimals[index].homeZ;
            gAnimals[index].posY = Wave_GetHeight(gAnimals[index].posX, gAnimals[index].posZ) + 20.0f;
            gAnimals[index].roll = 0.0f;
            gAnimalTemp0 = Animal_LengthSq(gAnimals[index].posX - gAnimalPlayer1PosX, gAnimals[index].posZ - gAnimalPlayer1PosZ);
            if (gAnimalTemp0 < (gAnimals[index].range * gAnimals[index].range)) {
                for (i = 0; i < ANIMAL_MAX; i++) {
                    if (gAnimals[i].type == ANIMAL_DUCK_RESTING) {
                        gAnimals[i].heading = Animal_Wrap180(Animal_GetHeading(gAnimalPaths[gCourseID][gAnimalPaths[gCourseID][gAnimals[i].target].next].x - gAnimals[i].posX, -(gAnimalPaths[gCourseID][gAnimalPaths[gCourseID][gAnimals[i].target].next].z - gAnimals[i].posZ)));
                        gAnimals[i].moveX = gAnimals[index].moveZ = 0.0f;
                        gAnimals[i].moveY = (s32) ((Math_Rand() & 3) + 1);
                        gAnimals[i].state = ANIMAL_STATE_TAKE_OFF;
                        gAnimals[index].anim = 0;
                        gAnimals[i].animFrame = 0;
                        gAnimals[i].type = ANIMAL_DUCK_FLYING;
                        gAnimals[i].timer = gAnimals[index].timeLimit = 0;
                        gAnimals[i].delay = (Math_Rand() & 0xF) + 3;
                    }
                }
                Sfx_StartFlock();
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_TAKE_OFF) {
            if (gAnimals[index].delay != 0) {
                gAnimals[index].delay--;
                return;
            }
            gAnimals[index].anim = 1;
            gAnimals[index].timer++;
            gAnimals[index].animFrame += 3;
            if (gAnimals[index].animFrame > 20) {
                gAnimals[index].animFrame = 1;
            }
            if (gAnimals[index].timer >= 3) {
                gAnimals[index].state = ANIMAL_STATE_FLY_STRAIGHT;
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_FLY_STRAIGHT) {
            if (Animal_LengthSq(gAnimals[index].moveZ, gAnimals[index].moveZ) < 4900.0f) {
                gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * 4.0f;
                gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * 4.0f;
            }
            gAnimals[index].pitch -= 1.0f;
            gAnimals[index].posX += gAnimals[index].moveX + gAnimalPlayer1MoveX;
            gAnimals[index].posZ += gAnimals[index].moveZ + gAnimalPlayer1MoveZ;
            gAnimals[index].timer++;
            if (gAnimals[index].timer >= 10) {
                gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
                gAnimals[index].state = ANIMAL_STATE_RETURN;
                gAnimals[index].target = gAnimalPaths[gCourseID][gAnimals[index].target].next;
            }
        } else if (gAnimals[index].state == ANIMAL_STATE_RETURN) {
            gAnimals[index].anim = 0;
            gAnimalTemp0 = gAnimalPaths[gCourseID][gAnimals[index].target].x + gAnimals[index].homeX;
            gAnimalTemp2 = gAnimalPaths[gCourseID][gAnimals[index].target].z + gAnimals[index].homeZ;
            gAnimalTemp1 = gAnimals[index].posY + gAnimals[index].moveY;
            gAnimals[index].pitch *= 0.8;
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (gAnimalTemp3 > 0.0f) {
                gAnimals[index].heading += 2.0f;
                if (gAnimalTemp3 > 45) {
                    gAnimals[index].heading += 3.0f;
                }
            }
            if (gAnimalTemp3 < 0.0f) {
                gAnimals[index].heading -= 2.0f;
                if (gAnimalTemp3 < -45) {
                    gAnimals[index].heading -= 3.0f;
                }
            }
            gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading);
            gAnimals[index].posY += gAnimals[index].moveY;
            gAnimalTemp4 = ((180 - ((gAnimalTemp3 >= 0.0f) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * 50.0f;
            gAnimals[index].roll = Animal_Wrap180(gAnimals[index].roll + (Animal_Wrap180(gAnimalTemp3 - gAnimals[index].roll) * 0.2));
            if (gAnimals[index].roll > 60.0f) {
                gAnimals[index].roll = 60.0f;
            }
            if (gAnimals[index].roll < -60.0f) {
                gAnimals[index].roll = -60.0f;
            }
            gAnimals[index].roll = Animal_Wrap360(gAnimals[index].roll);
            gAnimalTemp3 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = gAnimalTemp3 + ((gAnimalTemp4 - gAnimalTemp3) * 0.15);
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            if (Animal_LengthSq(gAnimals[index].posX - gAnimalTemp0, gAnimals[index].posZ - gAnimalTemp2) < 360000.0f) {
                if (!(gAnimals[index].target & 3)) {
                    gAnimals[index].timer = gAnimals[index].timeLimit = gAnimals[index].delay = 0;
                    gAnimals[index].state = ANIMAL_STATE_REST;
                    Sfx_StopFlock();
                    gAnimals[index].type = ANIMAL_DUCK_RESTING;
                } else {
                    gAnimals[index].target = gAnimalPaths[gCourseID][gAnimals[index].target].next;
                }
            }
        }
    }
}

/* the first orca follows the course's path, the others swim behind it and leap 50 and 55 frames after it */
void Animal_UpdateOrca(s32 index) {
    if ((gStartPhase == 3) && (gCurrentPauseMenuOption == -1)) {
        if (gAnimals[index].leader != ANIMAL_NO_LEADER) {
            gAnimalTemp1 = gAnimals[gAnimals[index].leader].heading - 180.0f;
            switch (index) {
            case 1:
                gAnimalTemp0 = gAnimals[gAnimals[index].leader].posX + ((400.0f + (200.0f * gSinTable[(gAnimalClock * 2) & 0xFFF])) * gSinTable[((s32) (((gAnimalTemp1 - 20.0f) / 360.0f) * 4096.0f) + 0x400) & 0xFFF]);
                gAnimalTemp2 = gAnimals[gAnimals[index].leader].posZ + ((400.0f + (200.0f * gSinTable[(gAnimalClock * 2) & 0xFFF])) * gSinTable[(s32) (((gAnimalTemp1 - 20.0f) / 360.0f) * 4096.0f) & 0xFFF]);
                if ((gAnimals[gAnimals[index].leader].motion == ANIMAL_MOTION_BREACH_ROLL) && (gAnimals[gAnimals[index].leader].motionTime == 0x32)) {
                    gAnimals[index].motion = ANIMAL_MOTION_BREACH_ROLL;
                    gAnimals[index].motionTime = 0;
                }
                if ((gAnimals[gAnimals[index].leader].motion == ANIMAL_MOTION_BREACH) && (gAnimals[gAnimals[index].leader].motionTime == 0x32)) {
                    gAnimals[index].motion = ANIMAL_MOTION_BREACH;
                    gAnimals[index].motionTime = 0;
                }
                break;
            case 2:
                gAnimalTemp0 = gAnimals[gAnimals[index].leader].posX + ((400.0f + (200.0f * gSinTable[(gAnimalClock * 2) & 0xFFF])) * gSinTable[((s32) (((gAnimalTemp1 + 20.0f) / 360.0f) * 4096.0f) + 0x400) & 0xFFF]);
                gAnimalTemp2 = gAnimals[gAnimals[index].leader].posZ + ((400.0f + (200.0f * gSinTable[(gAnimalClock * 2) & 0xFFF])) * gSinTable[(s32) (((gAnimalTemp1 + 20.0f) / 360.0f) * 4096.0f) & 0xFFF]);
                if ((gAnimals[gAnimals[index].leader].motion == ANIMAL_MOTION_BREACH_ROLL) && (gAnimals[gAnimals[index].leader].motionTime == 0x37)) {
                    gAnimals[index].motion = ANIMAL_MOTION_BREACH_ROLL;
                    gAnimals[index].motionTime = 0;
                }
                if ((gAnimals[gAnimals[index].leader].motion == ANIMAL_MOTION_BREACH) && (gAnimals[gAnimals[index].leader].motionTime == 0x37)) {
                    gAnimals[index].motion = ANIMAL_MOTION_BREACH;
                    gAnimals[index].motionTime = 0;
                }
                break;
            }
            gAnimals[index].wantedSpeed = Animal_Length(gAnimalTemp0 - gAnimals[index].posX, gAnimalTemp2 - gAnimals[index].posZ) / 10.0f;
            if (gAnimals[index].wantedSpeed > 80) {
                gAnimals[index].wantedSpeed = 80.0f;
            }
            gAnimalTemp3 = Animal_Wrap180(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)) - gAnimals[index].heading);
            if (gAnimalTemp3 >= 2) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 2.0f);
                if (gAnimalTemp3 > 45) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading + 5.0f);
                }
            }
            if (gAnimalTemp3 <= -2) {
                gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 2.0f);
                if (gAnimalTemp3 < -45) {
                    gAnimals[index].heading = Animal_Wrap360(gAnimals[index].heading - 5.0f);
                }
            }
            if (((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3) < 2) {
                gAnimals[index].heading = Animal_Wrap360(Animal_GetHeading(gAnimalTemp0 - gAnimals[index].posX, -(gAnimalTemp2 - gAnimals[index].posZ)));
            }
            gAnimals[index].roll = 0.0f;
            gAnimalTemp5 = Animal_Length(gAnimals[index].moveX, gAnimals[index].moveZ);
            gAnimalTemp4 = (((((180 - ((gAnimalTemp3 >= 0) ? gAnimalTemp3 : -gAnimalTemp3)) / 180.0f) * gAnimals[index].wantedSpeed) - gAnimalTemp5) * 0.15) + gAnimalTemp5;
            gAnimals[index].posX += (gAnimals[index].moveX = gSinTable[((s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) + 0x400) & 0xFFF] * gAnimalTemp4);
            gAnimals[index].posZ += (gAnimals[index].moveZ = gSinTable[(s32) ((gAnimals[index].heading * 4096.0f) / 360.0f) & 0xFFF] * gAnimalTemp4);
            Animal_RunMotion(index);
        } else if (gAnimals[index].state == ANIMAL_STATE_TRAVEL) {
            Animal_FollowPath(index, 200.0f);
        }
    }
}

/* the penguins on the ice stand and move, the one in the water follows the course's path */
void Animal_UpdatePenguin(s32 index) {
    if ((gStartPhase == 3) && (gCurrentPauseMenuOption == -1)) {
        if (gAnimals[index].state == ANIMAL_STATE_REST) {
            gAnimals[index].animFrame++;
        } else if (gAnimals[index].state == ANIMAL_STATE_TRAVEL) {
            gAnimals[index].anim = 1;
            gAnimals[index].animFrame++;
            Animal_FollowPath(index, 200.0f);
        }
    }
}

/* remove every animal */
void Animal_RemoveAll(void) {
    gAnimalKeptCount = gAnimalCount = 0;
    Animal_ClearAll();
}

/* add animals after those of the course, or with 1 in place of a list set up the three dolphins of the last
   lap of Sunset Bay. It also reads the players, as Animal_Update does. */
void Animal_AddByType(struct AnimalCount *list, s32 listLength) {
    s32 k;
    s32 pad1;
    s32 pad2;
    s32 i;
    s32 j;
    struct Craft *player1;
    struct Craft *player2;
    struct GfxPool *frame;
    s32 pad3[6];
    struct Camera *camera;

    camera = &gCameras[gCameraIndexP1];
    player1 = &gCrafts[gPlayer1Craft];
    if (gPlayers == 2) {
        player2 = &gCrafts[gPlayer2Craft];
    } else {
        player2 = &gCrafts[gPlayer1Craft];
    }
    frame = gGfxPool;
    gAnimalClock++;
    D_801D0778 = frame->waterVtx0[gWaterMeshCorners[0]].unk0;
    D_801D0780 = frame->waterVtx0[gWaterMeshCorners[0]].unk4;
    gAnimalPlayer1PosX = player1->posX;
    gAnimalPlayer1PosY = player1->posY;
    gAnimalPlayer1PosZ = player1->posZ;
    gAnimalPlayer1DirX = player1->moveDirX;
    gAnimalPlayer1DirY = player1->moveDirY;
    gAnimalPlayer1DirZ = player1->moveDirZ;
    gAnimalPlayer1MoveX = gAnimalPlayer1PosX - gAnimalPlayer1LastX;
    gAnimalPlayer1MoveY = gAnimalPlayer1PosY - gAnimalPlayer1LastY;
    gAnimalPlayer1MoveZ = gAnimalPlayer1PosZ - gAnimalPlayer1LastZ;
    gAnimalPlayer1LastX = gAnimalPlayer1PosX;
    gAnimalPlayer1LastY = gAnimalPlayer1PosY;
    gAnimalPlayer1LastZ = gAnimalPlayer1PosZ;
    gAnimalPlayer1Speed = sqrtf((gAnimalPlayer1MoveX * gAnimalPlayer1MoveX) + (gAnimalPlayer1MoveZ * gAnimalPlayer1MoveZ));
    if (gAnimalPlayer1Speed > gAnimalPlayer1TopSpeed) {
        gAnimalPlayer1TopSpeed = gAnimalPlayer1Speed;
    }
    D_801D0730 = gRaceRiders[gPlayer1Craft].nextBuoy;
    gAnimalPlayer1Laps = gRaceRiders[gPlayer1Craft].lapCount;
    D_801D0734 = gRaceRiders[gPlayer1Craft].racePosition;
    D_801D073C = gRaceRiders[gPlayer1Craft].finished;
    if (gPlayers == 2) {
        D_801D0784 = frame->waterVtx0[gWaterMeshCorners[1]].unk0;
        D_801D078C = frame->waterVtx0[gWaterMeshCorners[1]].unk4;
    } else {
        D_801D0784 = frame->waterVtx0[gWaterMeshCorners[0]].unk0;
        D_801D078C = frame->waterVtx0[gWaterMeshCorners[0]].unk4;
    }
    gAnimalPlayer2PosX = player2->posX;
    gAnimalPlayer2PosY = player2->posY;
    gAnimalPlayer2PosZ = player2->posZ;
    gAnimalPlayer2DirX = player2->moveDirX;
    gAnimalPlayer2DirY = player2->moveDirY;
    gAnimalPlayer2DirZ = player2->moveDirZ;
    gAnimalPlayer2MoveX = gAnimalPlayer2PosX - gAnimalPlayer2LastX;
    gAnimalPlayer2MoveY = gAnimalPlayer2PosY - gAnimalPlayer2LastY;
    gAnimalPlayer2MoveZ = gAnimalPlayer2PosZ - gAnimalPlayer2LastZ;
    gAnimalPlayer2LastX = gAnimalPlayer2PosX;
    gAnimalPlayer2LastY = gAnimalPlayer2PosY;
    gAnimalPlayer2LastZ = gAnimalPlayer2PosZ;
    gAnimalPlayer2Speed = sqrtf((gAnimalPlayer1MoveX * gAnimalPlayer1MoveX) + (gAnimalPlayer1MoveZ * gAnimalPlayer1MoveZ));
    if (gAnimalPlayer2Speed > gAnimalPlayer2TopSpeed) {
        gAnimalPlayer2TopSpeed = gAnimalPlayer2Speed;
    }
    if (gPlayers == 2) {
        D_801D0744 = gRaceRiders[gPlayer2Craft].nextBuoy;
        gAnimalPlayer2Laps = gRaceRiders[gPlayer2Craft].lapCount;
        D_801D0748 = gRaceRiders[gPlayer2Craft].racePosition;
        D_801D0750 = gRaceRiders[gPlayer2Craft].finished;
    } else {
        D_801D0744 = gRaceRiders[gPlayer1Craft].nextBuoy;
        gAnimalPlayer2Laps = gRaceRiders[gPlayer1Craft].lapCount;
        D_801D0748 = gRaceRiders[gPlayer1Craft].racePosition;
        D_801D0750 = gRaceRiders[gPlayer1Craft].finished;
    }
    if (gAnimalCount >= ANIMAL_MAX) {
        return;
    }
    if (list == (struct AnimalCount *) 1) {
        gAnimals[0].posX = 6000.0f;
        gAnimals[0].posZ = 4000.0f;
        gAnimals[0].heading = 90.0f;
        gAnimals[0].wantedSpeed = 25.0f;
        gAnimals[0].target = 2;
        gAnimals[0].state = ANIMAL_STATE_CIRCLE;
        gAnimals[0].type = ANIMAL_DOLPHIN;
        gAnimals[1].state = ANIMAL_STATE_MIRROR;
        gAnimals[1].type = ANIMAL_DOLPHIN;
        gAnimals[1].leader = 0;
        gAnimals[2].posX = 4800.0f;
        gAnimals[2].leader = 0;
        gAnimals[2].posZ = 4000.0f;
        gAnimals[2].heading = 180.0f;
        gAnimals[2].state = ANIMAL_STATE_REST;
        gAnimals[2].type = ANIMAL_DOLPHIN;
        gAnimalKeptCount = gAnimalCount = 3;
        return;
    }
    for (i = 0; i < listLength; i++) {
        for (j = 0; j < list[i].count; j++) {
            /* k is never set: the ROM reads its stack slot */
            gAnimals[gAnimalKeptCount].type = list[k].type;
            if ((gAnimals[gAnimalKeptCount].type == ANIMAL_FISH_A) || (gAnimals[gAnimalKeptCount].type == ANIMAL_FISH_B) || (gAnimals[gAnimalKeptCount].type == ANIMAL_FISH_C) || (gAnimals[gAnimalKeptCount].type == ANIMAL_LAKE_FISH)) {
                gAnimals[gAnimalKeptCount].posX = camera->eyeX + (gSinTable[((Math_Rand() % 4096) + 0x400) & 0xFFF] * 500.0f);
                gAnimals[gAnimalKeptCount].posZ = camera->eyeX + (gSinTable[(Math_Rand() % 4096) & 0xFFF] * 500.0f);
                gAnimals[gAnimalKeptCount].leader = ANIMAL_NO_LEADER;
                gAnimals[gAnimalKeptCount].posY = -80.0f - (s32) (Math_Rand() & 0x3F);
                gAnimals[gAnimalKeptCount].state = ANIMAL_STATE_STAY_NEAR;
                gAnimals[gAnimalKeptCount].homeX = 100000.0f;
                gAnimals[gAnimalKeptCount].homeY = 100000.0f;
                gAnimals[gAnimalKeptCount].homeZ = 100000.0f;
            }
            gAnimalKeptCount++;
            gAnimalCount++;
            if (gAnimalCount >= ANIMAL_MAX) {
                return;
            }
        }
    }
}

/* place animals for this frame only, each with a fixed pose; they have no behaviour of their own */
void Animal_PlacePosed(struct AnimalPlacement *rows, s32 count) {
    s32 i;
    s32 k;

    if (gAnimalCount < ANIMAL_MAX) {
        k = 0;
        for (i = gAnimalCount; i < gAnimalCount + count; i++) {
            gAnimals[i].type = rows[k].type;
            gAnimals[i].isPosed = 1;
            gAnimals[i].anim = rows[k].anim;
            gAnimals[i].animFrame = rows[k].animFrame;
            gAnimals[i].posX = rows[k].posX;
            gAnimals[i].posY = rows[k].posY;
            gAnimals[i].posZ = rows[k].posZ;
            gAnimals[i].forwardX = rows[k].forwardX;
            gAnimals[i].forwardY = rows[k].forwardY;
            gAnimals[i].forwardZ = rows[k].forwardZ;
            gAnimals[i].upX = rows[k].upX;
            gAnimals[i].upY = rows[k].upY;
            gAnimals[i].upZ = rows[k].upZ;
            gAnimals[i].scale = rows[k].scale;
            k++;
            if (gAnimalCount + k >= ANIMAL_MAX) {
                return;
            }
        }
        gAnimalCount += count;
    }
}

/* clear the table and set up the animals of the course. With two players there are none. */
void Animal_InitCourse(void) {
    struct Craft *player1;
    struct Craft *player2;
    struct GfxPool *frame;
    s32 i;
    s32 pad[7];

    player1 = &gCrafts[gPlayer1Craft];
    if (gPlayers == 2) {
        player2 = &gCrafts[gPlayer2Craft];
    } else {
        player2 = &gCrafts[gPlayer1Craft];
    }
    frame = gGfxPool;
    gAnimalClock++;
    D_801D0778 = frame->waterVtx0[gWaterMeshCorners[0]].unk0;
    D_801D0780 = frame->waterVtx0[gWaterMeshCorners[0]].unk4;
    gAnimalPlayer1PosX = player1->posX;
    gAnimalPlayer1PosY = player1->posY;
    gAnimalPlayer1PosZ = player1->posZ;
    gAnimalPlayer1DirX = player1->moveDirX;
    gAnimalPlayer1DirY = player1->moveDirY;
    gAnimalPlayer1DirZ = player1->moveDirZ;
    gAnimalPlayer1MoveX = 0.0f;
    gAnimalPlayer1MoveY = 0.0f;
    gAnimalPlayer1MoveZ = 0.0f;
    gAnimalPlayer1LastX = gAnimalPlayer1PosX;
    gAnimalPlayer1LastY = gAnimalPlayer1PosY;
    gAnimalPlayer1LastZ = gAnimalPlayer1PosZ;
    gAnimalPlayer1Speed = sqrtf((gAnimalPlayer1MoveX * gAnimalPlayer1MoveX) + (gAnimalPlayer1MoveZ * gAnimalPlayer1MoveZ));
    if (gAnimalPlayer1Speed > gAnimalPlayer1TopSpeed) {
        gAnimalPlayer1TopSpeed = gAnimalPlayer1Speed;
    }
    D_801D0730 = gRaceRiders[gPlayer1Craft].nextBuoy;
    gAnimalPlayer1Laps = gRaceRiders[gPlayer1Craft].lapCount;
    D_801D0734 = gRaceRiders[gPlayer1Craft].racePosition;
    D_801D073C = gRaceRiders[gPlayer1Craft].finished;
    if (gPlayers == 2) {
        D_801D0784 = frame->waterVtx0[gWaterMeshCorners[1]].unk0;
        D_801D078C = frame->waterVtx0[gWaterMeshCorners[1]].unk4;
    } else {
        D_801D0784 = frame->waterVtx0[gWaterMeshCorners[0]].unk0;
        D_801D078C = frame->waterVtx0[gWaterMeshCorners[0]].unk4;
    }
    gAnimalPlayer2PosX = player2->posX;
    gAnimalPlayer2PosY = player2->posY;
    gAnimalPlayer2PosZ = player2->posZ;
    gAnimalPlayer2DirX = player2->moveDirX;
    gAnimalPlayer2DirY = player2->moveDirY;
    gAnimalPlayer2DirZ = player2->moveDirZ;
    gAnimalPlayer2MoveX = 0.0f;
    gAnimalPlayer2MoveY = 0.0f;
    gAnimalPlayer2MoveZ = 0.0f;
    gAnimalPlayer2LastX = gAnimalPlayer2PosX;
    gAnimalPlayer2LastY = gAnimalPlayer2PosY;
    gAnimalPlayer2LastZ = gAnimalPlayer2PosZ;
    gAnimalPlayer2Speed = sqrtf((gAnimalPlayer1MoveX * gAnimalPlayer1MoveX) + (gAnimalPlayer1MoveZ * gAnimalPlayer1MoveZ));
    if (gAnimalPlayer2Speed > gAnimalPlayer2TopSpeed) {
        gAnimalPlayer2TopSpeed = gAnimalPlayer2Speed;
    }
    if (gPlayers == 2) {
        D_801D0744 = gRaceRiders[gPlayer2Craft].nextBuoy;
        gAnimalPlayer2Laps = gRaceRiders[gPlayer2Craft].lapCount;
        D_801D0748 = gRaceRiders[gPlayer2Craft].racePosition;
        D_801D0750 = gRaceRiders[gPlayer2Craft].finished;
    } else {
        D_801D0744 = gRaceRiders[gPlayer1Craft].nextBuoy;
        gAnimalPlayer2Laps = gRaceRiders[gPlayer1Craft].lapCount;
        D_801D0748 = gRaceRiders[gPlayer1Craft].racePosition;
        D_801D0750 = gRaceRiders[gPlayer1Craft].finished;
    }
    Animal_ClearAll();
    Mtx_ToFixed(gAnimalMirror, &gAnimalMirrorMtx);
    if ((gScreen == 8) || (gScreen == 0x15)) {
        return;
    }
    if (gPlayers == 2) {
        gAnimalKeptCount = gAnimalCount = 0;
        return;
    }
    gAnimalPlayer1TopSpeed = gAnimalPlayer2TopSpeed = 30.0f;
    switch (gCourseID) {
    case DOLPHIN_PARK:
        Sfx_InitDolphin(&gDolphinSound);
        gDolphinLaps = 0;
        if (gPlayers == 1) {
            gAnimals[0].type = ANIMAL_DOLPHIN;
            gAnimals[0].leader = ANIMAL_NO_LEADER;
            gAnimals[0].state = ANIMAL_STATE_STAY_NEAR;
            gAnimals[0].target = 1;
            gAnimals[0].bodyY = gAnimals[0].posY = -20.0f;
            gAnimals[0].bodyZ = gAnimals[0].posZ = gBuoys[0].posZ + 100.0f;
            gAnimals[0].bodyX = gAnimals[0].posX = gBuoys[0].posX - 200.0f;
            gAnimals[0].motion = ANIMAL_MOTION_FLOAT;
            gAnimals[0].motionTime = 0;
            gAnimals[0].anim = 5;
            gAnimals[0].animFrame = 0xA;
            gAnimals[0].heading = 0.0f;
            gAnimals[0].roll = gAnimals[0].moveX = gAnimals[0].moveY = gAnimals[0].moveZ = 0.0f;
            if (gDolphinsEarned >= 1) {
                gAnimals[1].type = ANIMAL_DOLPHIN;
            }
            if (gDolphinsEarned >= 2) {
                gAnimals[2].type = ANIMAL_DOLPHIN;
            }
            if (gDolphinsEarned >= 3) {
                gAnimals[3].type = ANIMAL_DOLPHIN;
            }
            for (i = 1; i < 4; i++) {
                gAnimals[i].leader = 0;
                gAnimals[i].state = ANIMAL_STATE_STAY_NEAR;
                gAnimals[i].roll = gAnimals[i].moveX = gAnimals[i].moveY = gAnimals[i].moveZ = 0.0f;
                gAnimals[i].target = 1;
                gAnimals[i].bodyY = gAnimals[i].posY = -20.0f;
                gAnimals[i].bodyZ = gAnimals[i].posZ = 5000;
                gAnimals[i].bodyX = gAnimals[i].posX = 47.0f;
                gAnimals[i].motion = ANIMAL_MOTION_JUMP;
                gAnimals[i].motionTime = 0x14;
                gAnimals[i].heading = 180.0f;
            }
            if (gScreen != 0) {
                for (i = 4; i < 12; i++) {
                    gAnimals[i].leader = ANIMAL_NO_LEADER;
                    gAnimals[i].posX = ((s32) (Math_Rand() & 0x3FF) - 0x200) + gAnimalPlayer1PosX;
                    gAnimals[i].posZ = ((s32) (Math_Rand() & 0x3FF) - 0x200) + gAnimalPlayer1PosZ;
                    gAnimals[i].posY = -80.0f - (s32) (Math_Rand() & 0x3F);
                    gAnimals[i].state = ANIMAL_STATE_STAY_NEAR;
                    gAnimals[i].homeX = 100000.0f;
                    gAnimals[i].homeY = 100000.0f;
                    gAnimals[i].homeZ = 100000.0f;
                    if ((i % 3) == 0) {
                        gAnimals[i].type = ANIMAL_FISH_A;
                    }
                    if ((i % 3) == 1) {
                        gAnimals[i].type = ANIMAL_FISH_B;
                    }
                    if ((i % 3) == 2) {
                        gAnimals[i].type = ANIMAL_FISH_C;
                    }
                    gAnimals[i].anim = 0;
                    gAnimals[i].animFrame = 0;
                }
            }
        }
        gAnimalKeptCount = gAnimalCount = 12;
        break;
    case SUNNY_BEACH:
        if (gPlayers == 1) {
            for (i = 0; i < 6; i++) {
                gAnimals[i].leader = ANIMAL_NO_LEADER;
                gAnimals[i].posX = ((s32) (Math_Rand() & 0x3FF) - 0x200) + gAnimalPlayer1PosX;
                gAnimals[i].posZ = ((s32) (Math_Rand() & 0x3FF) - 0x200) + gAnimalPlayer1PosZ;
                gAnimals[i].posY = -80.0f - (s32) (Math_Rand() & 0x3F);
                gAnimals[i].state = ANIMAL_STATE_STAY_NEAR;
                gAnimals[i].homeX = 100000.0f;
                gAnimals[i].homeY = 100000.0f;
                gAnimals[i].homeZ = 100000.0f;
                if ((i % 3) == 0) {
                    gAnimals[i].type = ANIMAL_FISH_A;
                }
                if ((i % 3) == 1) {
                    gAnimals[i].type = ANIMAL_FISH_B;
                }
                if ((i % 3) == 2) {
                    gAnimals[i].type = ANIMAL_FISH_C;
                }
                gAnimals[i].anim = 0;
                gAnimals[i].animFrame = 0;
            }
            for (i = 6; i < 11; i++) {
                gAnimals[i].type = ANIMAL_GULL_FLYING;
                gAnimals[i].leader = ANIMAL_NO_LEADER;
                gAnimals[i].state = ANIMAL_STATE_TRAVEL;
                gAnimals[i].posX = (gSinTable[((i * 200) + 0x400) & 0xFFF] * 200.0f) + 3000.0f;
                gAnimals[i].posZ = (gSinTable[(i * 300) & 0xFFF] * 300.0f) + 1100.0f;
                gAnimals[i].posY = ((i - 6) * 50) + 100;
                gAnimals[i].heading = 90.0f;
                gAnimals[i].anim = 0;
                gAnimals[i].animFrame = Math_Rand() & 0x3F;
                gAnimals[i].range = ((Math_Rand() & 0xF) * 10.0f) + 200.0f;
            }
        }
        gAnimalKeptCount = gAnimalCount = 12;
        break;
    case SUNSET_BAY:
        if (gPlayers == 1) {
            if (gReverseCourses == 0) {
                for (i = 0; i < 3; i++) {
                    gAnimals[i].posX = -4300.0f;
                    gAnimals[i].posZ = -800.0f;
                    gAnimals[i].state = ANIMAL_STATE_TRAVEL;
                    gAnimals[i].type = ANIMAL_DOLPHIN;
                    gAnimals[i].wantedSpeed = 40.0f;
                    gAnimals[i].homeX = gSinTable[((((i * 120) / 360) << 12) + 0x400) & 0xFFF] * 200;
                    gAnimals[i].homeY = 100000.0f;
                    gAnimals[i].homeZ = gSinTable[(((i * 120) / 360) << 12) & 0xFFF] * 200;
                }
                gAnimals[0].target = 0xA;
                gAnimals[1].target = 0xB;
                gAnimals[2].target = 0xC;
            } else {
                gAnimals[0].posX = 6000.0f;
                gAnimals[0].posZ = 4000.0f;
                gAnimals[0].heading = 90.0f;
                gAnimals[0].wantedSpeed = 25.0f;
                gAnimals[0].target = 0;
                gAnimals[0].state = ANIMAL_STATE_CIRCLE;
                gAnimals[0].type = ANIMAL_DOLPHIN;
                gAnimals[1].state = ANIMAL_STATE_MIRROR;
                gAnimals[1].type = ANIMAL_DOLPHIN;
                gAnimals[1].leader = 0;
                gAnimals[2].posX = 4800.0f;
                gAnimals[2].leader = 0;
                gAnimals[2].posZ = 4000.0f;
                gAnimals[2].heading = 180.0f;
                gAnimals[2].state = ANIMAL_STATE_REST;
                gAnimals[2].type = ANIMAL_DOLPHIN;
            }
        }
        gAnimalKeptCount = gAnimalCount = 3;
        break;
    case MARINE_FORTRESS:
        if (gPlayers == 1) {
            for (i = 0; i < 5; i++) {
                gAnimals[i].type = ANIMAL_GULL_RESTING;
                gAnimals[i].leader = ANIMAL_NO_LEADER;
                gAnimals[i].state = ANIMAL_STATE_REST;
                gAnimals[i].posX = gAnimals[i].homeX = (i * 100) - 4000;
                gAnimals[i].posY = gAnimals[i].homeY = 80.0f;
                gAnimals[i].posZ = gAnimals[i].homeZ = -2400.0f;
                gAnimals[i].heading = 270.0f;
                gAnimals[i].anim = 0;
                gAnimals[i].animFrame = 0;
                gAnimals[i].range = 2000 - (s32) (Math_Rand() & 0x3FF);
            }
        }
        gAnimalKeptCount = gAnimalCount = 6;
        break;
    case DRAKE_LAKE:
        if (gPlayers == 1) {
            for (i = 0; i < 6; i++) {
                gAnimals[i].type = ANIMAL_DUCK_RESTING;
                gAnimals[i].leader = ANIMAL_NO_LEADER;
                gAnimals[i].state = ANIMAL_STATE_REST;
                gAnimals[i].homeX = (s32) (Math_Rand() & 0x1FF) - 0x100;
                gAnimals[i].homeZ = (s32) (Math_Rand() & 0xFF) - 0x80;
                gAnimals[i].heading = 0.0f;
                gAnimals[i].anim = 0;
                gAnimals[i].animFrame = 0;
                gAnimals[i].range = (s32) (Math_Rand() & 0x3FF) + 1000;
                gAnimals[i].target = 0;
            }
            for (i = 6; i < 10; i++) {
                gAnimals[i].leader = ANIMAL_NO_LEADER;
                gAnimals[i].posX = ((s32) (Math_Rand() & 0x3FF) - 0x200) + gAnimalPlayer1PosX;
                gAnimals[i].posZ = ((s32) (Math_Rand() & 0x3FF) - 0x200) + gAnimalPlayer1PosZ;
                gAnimals[i].posY = -50.0f - (s32) (Math_Rand() & 0x3F);
                gAnimals[i].state = ANIMAL_STATE_STAY_NEAR;
                gAnimals[i].homeX = 100000.0f;
                gAnimals[i].homeY = 100000.0f;
                gAnimals[i].homeZ = 100000.0f;
                gAnimals[i].type = ANIMAL_LAKE_FISH;
                gAnimals[i].anim = 0;
                gAnimals[i].animFrame = 0;
                gAnimals[i].angle = i * 90;
            }
        }
        gAnimalKeptCount = gAnimalCount = 11;
        break;
    case PORT_BLUE:
        if (gPlayers == 1) {
            Sfx_StartHelicopter();
            gAnimals[0].type = ANIMAL_HELICOPTER;
            gAnimals[0].leader = ANIMAL_NO_LEADER;
            gAnimals[0].state = ANIMAL_STATE_TRAVEL;
            gAnimals[0].posX = -2000.0f;
            gAnimals[0].posY = 50.0f;
            gAnimals[0].posZ = -5000.0f;
            gAnimals[0].heading = 135.0f;
            gAnimals[0].moveX = gAnimals[0].moveY = gAnimals[0].moveZ = 0.0f;
            gAnimals[0].wantedSpeed = 10.0f;
            gAnimals[0].target = 0;
            gAnimals[0].anim = 0;
            gAnimals[0].animFrame = 0;
            gAnimals[0].motion = ANIMAL_MOTION_FLY_LOW;
            gAnimals[0].motionTime = 0;
        }
        gAnimalKeptCount = gAnimalCount = 2;
        break;
    case TWILIGHT_CITY:
        gAnimalKeptCount = gAnimalCount = 0;
        break;
    case SOUTHERN_ISLAND:
        if (gPlayers == 1) {
            if (gGameMode == 4) {
                gAnimals[0].type = ANIMAL_ORCA;
                gAnimals[0].leader = ANIMAL_NO_LEADER;
                gAnimals[0].state = ANIMAL_STATE_TRAVEL;
                gAnimals[0].target = 6;
                gAnimals[0].posX = -3200.0f;
                gAnimals[0].posY = -500.0f;
                gAnimals[0].posZ = 4600.0f;
                gAnimals[0].heading = 180.0f;
                gAnimals[0].wantedSpeed = 50.0f;
                if (gTotalPoints >= 35) {
                    gAnimals[1].type = ANIMAL_ORCA;
                    gAnimals[1].leader = 0;
                    gAnimals[1].state = ANIMAL_STATE_TRAVEL;
                    gAnimals[1].posX = -3200.0f;
                    gAnimals[1].posY = -500.0f;
                    gAnimals[1].posZ = 4600.0f;
                    gAnimals[1].heading = 180.0f;
                    gAnimals[1].wantedSpeed = 50.0f;
                }
                if (gTotalPoints >= 45) {
                    gAnimals[2].type = ANIMAL_ORCA;
                    gAnimals[2].leader = 0;
                    gAnimals[2].state = ANIMAL_STATE_TRAVEL;
                    gAnimals[2].posX = -3200.0f;
                    gAnimals[2].posY = -500.0f;
                    gAnimals[2].posZ = 4600.0f;
                    gAnimals[2].heading = 180.0f;
                    gAnimals[2].wantedSpeed = 50.0f;
                }
            }
            for (i = 3; i < 8; i++) {
                gAnimals[i].type = ANIMAL_GULL_FLYING;
                gAnimals[i].leader = ANIMAL_NO_LEADER;
                gAnimals[i].state = ANIMAL_STATE_TRAVEL;
                gAnimals[i].posX = (gSinTable[((i * 200) + 0x400) & 0xFFF] * 200.0f) + 5000.0f;
                gAnimals[i].posZ = (gSinTable[(i * 300) & 0xFFF] * 300.0f) + -2600.0f;
                gAnimals[i].posY = ((i - 3) * 10) + 270;
                gAnimals[i].heading = 90.0f;
                gAnimals[i].anim = 0;
                gAnimals[i].animFrame = Math_Rand() & 0x3F;
                gAnimals[i].range = ((Math_Rand() & 0xF) * 10.0f) + 200.0f;
            }
        }
        gAnimalKeptCount = gAnimalCount = 9;
        break;
    case GLACIER_COAST:
        if (gPlayers == 1) {
            gAnimals[0].type = gAnimals[1].type = gAnimals[2].type = gAnimals[3].type = gAnimals[4].type = ANIMAL_PENGUIN;
            gAnimals[0].leader = gAnimals[1].leader = gAnimals[2].leader = gAnimals[3].leader = gAnimals[4].leader = ANIMAL_NO_LEADER;
            gAnimals[0].state = gAnimals[1].state = gAnimals[2].state = gAnimals[3].state = gAnimals[4].state = ANIMAL_STATE_REST;
            gAnimals[0].heading = gAnimals[1].heading = gAnimals[2].heading = gAnimals[3].heading = gAnimals[4].heading = 45.0f;
            gAnimals[0].posX = 2260.0f;
            gAnimals[0].posY = gAnimals[0].homeY = 94.0f;
            gAnimals[0].posZ = -2630.0f;
            gAnimals[1].posX = 2140.0f;
            gAnimals[1].posY = gAnimals[1].homeY = 94.0f;
            gAnimals[1].posZ = -2500.0f;
            gAnimals[2].posX = 1900.0f;
            gAnimals[2].posY = gAnimals[2].homeY = 100.0f;
            gAnimals[2].posZ = -2330.0f;
            gAnimals[3].posX = 1670.0f;
            gAnimals[3].posY = gAnimals[3].homeY = 80.0f;
            gAnimals[3].posZ = -2100.0f;
            gAnimals[4].posX = 1550.0f;
            gAnimals[4].posY = gAnimals[4].homeY = 70.0f;
            gAnimals[4].posZ = -1900.0f;
            if ((gGameMode == 4) && (gReverseCourses == 0) && (gTotalPoints >= 40)) {
                gAnimals[5].type = ANIMAL_PENGUIN;
                gAnimals[5].leader = ANIMAL_NO_LEADER;
                gAnimals[5].state = ANIMAL_STATE_TRAVEL;
                gAnimals[5].anim = 1;
                gAnimals[5].heading = 180.0f;
                gAnimals[5].posX = -2571.0f;
                gAnimals[5].posY = gAnimals[5].homeY = gAnimalPlayer1PosY - 500.0f;
                gAnimals[5].posZ = 5120.0f;
                gAnimals[5].wantedSpeed = 30.0f;
                gAnimals[5].motion = ANIMAL_MOTION_SWIM;
                gAnimals[5].pitch = 90.0f;
            }
        }
        gAnimalKeptCount = gAnimalCount = 6;
        break;
    }
}

/* stop the sound of the ducks or of the helicopter */
void Animal_StopSounds(void) {
    switch (gCourseID) {                           /* irregular */
    case DRAKE_LAKE:
        Sfx_StopFlock();
        return;
    case PORT_BLUE:
        Sfx_StopHelicopter();
        return;
    }
}

/* read the players, then move every animal of the course */
void Animal_Update(void) {
    struct GfxPool *frame;
    struct Craft *player1;
    struct Craft *player2;
    s32 i;

    player1 = &gCrafts[gPlayer1Craft];
    for (i = 0; i < ANIMAL_MAX; i += 2) {
    }
    if (gPlayers == 2) {
        player2 = &gCrafts[gPlayer2Craft];
    } else {
        player2 = &gCrafts[gPlayer1Craft];
    }
    frame = gGfxPool;
    gAnimalClock++;
    D_801D0778 = frame->waterVtx0[gWaterMeshCorners[0]].unk0;
    D_801D0780 = frame->waterVtx0[gWaterMeshCorners[0]].unk4;
    gAnimalPlayer1PosX = player1->posX;
    gAnimalPlayer1PosY = player1->posY;
    gAnimalPlayer1PosZ = player1->posZ;
    gAnimalTemp0 = Animal_Length(player1->moveDirX, gAnimalPlayer1PosZ - gAnimalPlayer1LastZ);
    if (gAnimalTemp0 < 0.01) {
        gAnimalTemp0 = 0.01f;
    }
    gAnimalPlayer1DirX = player1->moveDirX / gAnimalTemp0;
    gAnimalPlayer1DirY = player1->moveDirY;
    gAnimalPlayer1DirZ = player1->moveDirZ / gAnimalTemp0;
    gAnimalPlayer1MoveX = gAnimalPlayer1PosX - gAnimalPlayer1LastX;
    gAnimalPlayer1MoveY = gAnimalPlayer1PosY - gAnimalPlayer1LastY;
    gAnimalPlayer1MoveZ = gAnimalPlayer1PosZ - gAnimalPlayer1LastZ;
    gAnimalPlayer1LastX = gAnimalPlayer1PosX;
    gAnimalPlayer1LastY = gAnimalPlayer1PosY;
    gAnimalPlayer1LastZ = gAnimalPlayer1PosZ;
    gAnimalPlayer1Speed = Animal_Length(gAnimalPlayer1MoveX, gAnimalPlayer1MoveZ);
    if (gAnimalPlayer1Speed > gAnimalPlayer1TopSpeed) {
        gAnimalPlayer1TopSpeed = gAnimalPlayer1Speed;
    }
    if (gAnimalPlayer1TopSpeed > 70.0f) {
        gAnimalPlayer1TopSpeed = 70.0f;
    }
    D_801D0730 = gRaceRiders[gPlayer1Craft].nextBuoy;
    gAnimalPlayer1Laps = gRaceRiders[gPlayer1Craft].lapCount;
    D_801D0734 = gRaceRiders[gPlayer1Craft].racePosition;
    D_801D073C = gRaceRiders[gPlayer1Craft].finished;
    if (gPlayers == 2) {
        D_801D0784 = frame->waterVtx0[gWaterMeshCorners[1]].unk0;
        D_801D078C = frame->waterVtx0[gWaterMeshCorners[1]].unk4;
    } else {
        D_801D0784 = frame->waterVtx0[gWaterMeshCorners[0]].unk0;
        D_801D078C = frame->waterVtx0[gWaterMeshCorners[0]].unk4;
    }
    gAnimalPlayer2PosX = player2->posX;
    gAnimalPlayer2PosY = player2->posY;
    gAnimalPlayer2PosZ = player2->posZ;
    gAnimalPlayer2DirX = player2->moveDirX;
    gAnimalPlayer2DirY = player2->moveDirY;
    gAnimalPlayer2DirZ = player2->moveDirZ;
    gAnimalPlayer2MoveX = gAnimalPlayer2PosX - gAnimalPlayer2LastX;
    gAnimalPlayer2MoveY = gAnimalPlayer2PosY - gAnimalPlayer2LastY;
    gAnimalPlayer2MoveZ = gAnimalPlayer2PosZ - gAnimalPlayer2LastZ;
    gAnimalPlayer2LastX = gAnimalPlayer2PosX;
    gAnimalPlayer2LastY = gAnimalPlayer2PosY;
    gAnimalPlayer2LastZ = gAnimalPlayer2PosZ;
    gAnimalPlayer2Speed = Animal_Length(gAnimalPlayer1MoveX, gAnimalPlayer1MoveZ);
    if (gAnimalPlayer2Speed > gAnimalPlayer2TopSpeed) {
        gAnimalPlayer2TopSpeed = gAnimalPlayer2Speed;
    }
    if (gAnimalPlayer2TopSpeed > 70.0f) {
        gAnimalPlayer2TopSpeed = 70.0f;
    }
    if (gPlayers == 2) {
        D_801D0744 = gRaceRiders[gPlayer2Craft].nextBuoy;
        gAnimalPlayer2Laps = gRaceRiders[gPlayer2Craft].lapCount;
        D_801D0748 = gRaceRiders[gPlayer2Craft].racePosition;
        D_801D0750 = gRaceRiders[gPlayer2Craft].finished;
    } else {
        D_801D0744 = gRaceRiders[gPlayer1Craft].nextBuoy;
        gAnimalPlayer2Laps = gRaceRiders[gPlayer1Craft].lapCount;
        D_801D0748 = gRaceRiders[gPlayer1Craft].racePosition;
        D_801D0750 = gRaceRiders[gPlayer1Craft].finished;
    }
    switch (gCourseID) {
    case DOLPHIN_PARK:
        Sfx_UpdateDolphin(&gDolphinSound);
        for (i = 0; i < ANIMAL_MAX; i++) {
            switch (gAnimals[i].type) {
            case ANIMAL_DOLPHIN:
                if (gAnimals[i].isPosed == 0) {
                    Animal_UpdateParkDolphin(i);
                }
                break;
            case ANIMAL_FISH_A:
            case ANIMAL_FISH_B:
            case ANIMAL_FISH_C:
                if (gAnimals[i].isPosed == 0) {
                    Animal_UpdateFish(i);
                }
                break;
            }
        }
        break;
    case SUNNY_BEACH:
        Sfx_UpdateAmbientCalls();
        for (i = 0; i < ANIMAL_MAX; i++) {
            switch (gAnimals[i].type) {
            case ANIMAL_GULL_FLYING:
            case ANIMAL_GULL_RESTING:
                if (gAnimals[i].isPosed == 0) {
                    Animal_UpdateGullFlock(i);
                }
                break;
            case ANIMAL_FISH_A:
            case ANIMAL_FISH_B:
            case ANIMAL_FISH_C:
                if (gAnimals[i].isPosed == 0) {
                    Animal_UpdateFish(i);
                }
                break;
            }
        }
        break;
    case SOUTHERN_ISLAND:
        for (i = 0; i < ANIMAL_MAX; i++) {
            switch (gAnimals[i].type) {
            case ANIMAL_GULL_FLYING:
                if (gAnimals[i].isPosed == 0) {
                    Animal_UpdateGullFlock(i);
                }
                break;
            case ANIMAL_ORCA:
                if (gAnimals[i].isPosed == 0) {
                    Animal_UpdateOrca(i);
                }
                break;
            }
        }
        break;
    case SUNSET_BAY:
        for (i = 0; i < ANIMAL_MAX; i++) {
            if ((gAnimals[i].type == ANIMAL_DOLPHIN) && (gAnimals[i].isPosed == 0)) {
                Animal_UpdateBayDolphin(i);
            }
        }
        break;
    case MARINE_FORTRESS:
        Sfx_UpdateAmbientCalls();
        for (i = 0; i < ANIMAL_MAX; i++) {
            if (((gAnimals[i].type == ANIMAL_GULL_FLYING) || (gAnimals[i].type == ANIMAL_GULL_RESTING)) && (gAnimals[i].isPosed == 0)) {
                Animal_UpdatePerchedGull(i);
            }
        }
        break;
    case DRAKE_LAKE:
        if (gCurrentPauseMenuOption == -1) {
            Animal_UpdateDuckSound();
        for (i = 0; i < ANIMAL_MAX; i++) {
            if (gAnimals[i].type == ANIMAL_LAKE_FISH) {
                Animal_UpdateFish(i);
            }
            if (((gAnimals[i].type == ANIMAL_DUCK_FLYING) || (gAnimals[i].type == ANIMAL_DUCK_RESTING)) && (gAnimals[i].isPosed == 0)) {
                Animal_UpdateDuck(i);
            }
        }
        }
        break;
    case PORT_BLUE:
        for (i = 0; i < ANIMAL_MAX; i++) {
            if ((gAnimals[i].type == ANIMAL_HELICOPTER) && (gAnimals[i].isPosed == 0)) {
                Animal_UpdateHelicopter(i);
            }
        }
        break;
    case GLACIER_COAST:
        for (i = 0; i < ANIMAL_MAX; i++) {
            if ((gAnimals[i].type == ANIMAL_PENGUIN) && (gAnimals[i].isPosed == 0)) {
                Animal_UpdatePenguin(i);
            }
        }
        break;
    }
}

/* how many matrices will be in use after an animal of this type has been drawn */
s32 Animal_PredictMtxCount(s32 type) {
    s32 count;

    count = gAnimalMtxCount;
    switch (type) {
    case ANIMAL_DUCK_FLYING:
        count += 8;
        break;
    case ANIMAL_DUCK_RESTING:
        count += 1;
        break;
    case ANIMAL_GULL_FLYING:
        count += 8;
        break;
    case ANIMAL_GULL_RESTING:
        count += 1;
        break;
    case ANIMAL_ORCA:
        count += 6;
        break;
    case ANIMAL_DOLPHIN:
        count += 6;
        break;
    case ANIMAL_FISH_A:
        count += 4;
        break;
    case ANIMAL_FISH_B:
        count += 4;
        break;
    case ANIMAL_FISH_C:
        count += 4;
        break;
    case ANIMAL_LAKE_FISH:
        count += 4;
        break;
    case ANIMAL_HELICOPTER:
        count += 1;
        break;
    }
    return count;
}

/* keep every animal inside the course. For a height out of range it sets posZ, not posY. */
void Animal_ClampPositions(void) {
    s32 i;

    for (i = 0; i < ANIMAL_MAX; i++) {
        if ((gAnimals[i].isPosed == 0) && (gAnimals[i].type != 0)) {
            if (gAnimals[i].posX > 8000) {
                gAnimals[i].posX = 8000.0f;
            }
            if (gAnimals[i].posX < -8000) {
                gAnimals[i].posX = -8000.0f;
            }
            if (gAnimals[i].posZ > 8000) {
                gAnimals[i].posZ = 8000.0f;
            }
            if (gAnimals[i].posZ < -8000) {
                gAnimals[i].posZ = -8000.0f;
            }
            if (gAnimals[i].posY > 4000) {
                gAnimals[i].posZ = 4000.0f;
            }
            if (gAnimals[i].posY < -4000) {
                gAnimals[i].posZ = -4000.0f;
            }
        }
    }
}

/* 1 if the animal is less than 100 degrees from the direction of the camera. A dolphin or a posed animal
   always counts as in view. */
s32 Animal_IsInView(s32 index) {
    struct Camera *camera;
    f32 angle;

    if (gAnimals[index].isPosed != 0) {
        return 1;
    }
    if (gAnimals[index].type != 0) {
        camera = &gCameras[gCameraIndexP1];
        gAnimalTemp0 = Animal_Wrap360(-Animal_GetHeading(camera->levelForwardX, camera->levelForwardZ));
        gAnimalTemp1 = Animal_Wrap360(Animal_GetHeading(gAnimals[index].posX - camera->eyeX, -(gAnimals[index].posZ - camera->eyeZ)));
        if (gAnimals[index].type == ANIMAL_DOLPHIN) {
            return 1;
        }
        if (Animal_Wrap180(gAnimalTemp1 - gAnimalTemp0) >= 0.0f) {
            angle = Animal_Wrap180(gAnimalTemp1 - gAnimalTemp0);
        } else {
            angle = -Animal_Wrap180(gAnimalTemp1 - gAnimalTemp0);
        }
        if (angle < 100.0f) {
            return 1;
        }
    }
    return 0;
}

/* draw the animals until the 192 matrices are used up, then drop the ones that were placed for this frame */
Gfx *Animal_Draw(Gfx *gfx) {
    s32 i;

    if (D_800E62C0 == 1) {
        D_800E62C0 = 0;
    } else {
        D_800E62C0 = 1;
    }
    gfx = Env_SetLightsAndFog(gfx);
    Animal_ClampPositions();
    gAnimalMtxCount = 0;
    for (i = 0; i < ANIMAL_MAX; i++) {
        if (Animal_PredictMtxCount(gAnimals[i].type + gAnimals[i].typeOffset) >= 0xC0) {
            break;
        }
        if (Animal_IsInView(i) == 1) {
            switch (gAnimals[i].type + gAnimals[i].typeOffset) {
            case ANIMAL_DUCK_FLYING:
                gfx = Animal_DrawFlyingDuck(gfx, i);
                break;
            case ANIMAL_DUCK_RESTING:
                gfx = Animal_DrawRestingDuck(gfx, i);
                break;
            case ANIMAL_GULL_FLYING:
                gfx = Animal_DrawFlyingGull(gfx, i);
                break;
            case ANIMAL_GULL_RESTING:
                gfx = Animal_DrawRestingGull(gfx, i);
                break;
            case ANIMAL_ORCA:
                gfx = Animal_DrawOrca(gfx, i);
                break;
            case ANIMAL_DOLPHIN:
                gfx = Animal_DrawDolphin(gfx, i);
                break;
            case ANIMAL_FISH_A:
                gfx = Animal_DrawFishA(gfx, i);
                break;
            case ANIMAL_FISH_B:
                gfx = Animal_DrawFishB(gfx, i);
                break;
            case ANIMAL_FISH_C:
                gfx = Animal_DrawFishC(gfx, i);
                break;
            case ANIMAL_LAKE_FISH:
                gfx = Animal_DrawLakeFish(gfx, i);
                break;
            case ANIMAL_HELICOPTER:
                gfx = Animal_DrawHelicopter(gfx, i);
                break;
            case ANIMAL_PENGUIN:
                gfx = Animal_DrawPenguin(gfx, i);
                break;
            }
        }
    }
    gAnimalCount = gAnimalKeptCount;
    for (i = gAnimalKeptCount; i < ANIMAL_MAX; i++) {
        gAnimals[i].type = ANIMAL_NONE;
    }
    return gfx;
}
