#include "common.h"
#include "course.h"
#include "course_data.h"
#include "courseobj.h"
typedef struct Vec3f { /* 0x0 */ f32 x, y, z; } Vec3f;
typedef struct MtxF { /* 0x0 */ f32 m[4][4]; } MtxF;
typedef struct Frame {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f at;
    /* 0x18 */ Vec3f up;
} Frame; /* size 0x24 */
/* controller state derived once per frame */
typedef struct PadState {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 pressed;
    /* 0x4 */ u16 released;
    /* 0x6 */ u16 prev;
    /* 0x8 */ s8 x;
    /* 0x9 */ s8 y;
} PadState; /* size 0xA */

/* one point mass of a mass and spring body */
typedef struct Particle {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f vel;
    /* 0x18 */ f32 crossKeep;
    /* 0x1C */ f32 flags;
} Particle; /* size 0x20 */

/* rest length between two points */
typedef struct Spring {
    /* 0x0 */ Particle *a;
    /* 0x4 */ Particle *b;
    /* 0x8 */ f32 len;
} Spring; /* size 0xC */

/* one collision ball, carried by three points */
typedef struct Ball {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f vel;
    /* 0x18 */ Particle *pt[3];
} Ball; /* size 0x24 */

/* one animated joint of a rider */
typedef struct Joint {
    /* 0x00 */ s32 mode;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f target;
    /* 0x1C */ Vec3f vel;
} Joint; /* size 0x28 */

/* distance to keep between two joints */
typedef struct Link {
    /* 0x0 */ Joint *a;
    /* 0x4 */ Joint *b;
    /* 0x8 */ f32 len;
} Link; /* size 0xC */
typedef struct Craft {
    /* 0x0000 */ f32 gravity;
    /* 0x0004 */ f32 crossKeepNear;
    /* 0x0008 */ f32 crossKeepFar;
    /* 0x000C */ f32 velocityKeep;
    /* 0x0010 */ f32 sinkKeep;
    /* 0x0014 */ f32 sideKeep;
    /* 0x0018 */ f32 lift;
    /* 0x001C */ f32 liftLimit;
    /* 0x0020 */ f32 springSoftness;
    /* 0x0024 */ s32 iterations;
    /* 0x0028 */ s32 lastPoint;
    /* 0x002C */ s32 lastSpring;
    /* 0x0030 */ Particle *points;
    /* 0x0034 */ Spring *springs;
    /* 0x0038 */ f32 *springLengths;
    /* 0x003C */ f32 shortestSpring;
    /* 0x0040 */ f32 longestSpring;
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ f32 moveX;
    /* 0x0054 */ f32 moveY;
    /* 0x0058 */ f32 moveZ;
    /* 0x005C */ f32 moveDirX;
    /* 0x0060 */ f32 moveDirY;
    /* 0x0064 */ f32 moveDirZ;
    /* 0x0068 */ f32 speed;
    /* 0x006C */ f32 forwardX;
    /* 0x0070 */ f32 forwardY;
    /* 0x0074 */ f32 forwardZ;
    /* 0x0078 */ f32 upX;
    /* 0x007C */ f32 upY;
    /* 0x0080 */ f32 upZ;
    /* 0x0084 */ f32 sideX;
    /* 0x0088 */ f32 sideY;
    /* 0x008C */ f32 sideZ;
    /* 0x0090 */ Particle hull[12];
    /* 0x0210 */ Spring hullSprings[66];
    /* 0x0528 */ f32 hullLengths[66];
    /* 0x0630 */ f32 savedCrossKeep[12];
    /* 0x0660 */ Joint joints[25];
    /* 0x0A48 */ Link links[22];
    /* 0x0B50 */ OSContPad cont;
    /* 0x0B56 */ PadState pad;
    /* 0x0B60 */ s32 steer;
    /* 0x0B64 */ s32 statsRider;
    /* 0x0B68 */ s32 riderId;
    /* 0x0B6C */ s32 handling;
    /* 0x0B70 */ s32 engine;
    /* 0x0B74 */ s32 grip;
    /* 0x0B78 */ f32 velX;
    /* 0x0B7C */ f32 velY;
    /* 0x0B80 */ f32 velZ;
    /* 0x0B84 */ f32 accelX;
    /* 0x0B88 */ f32 accelY;
    /* 0x0B8C */ f32 accelZ;
    /* 0x0B90 */ f32 frameSpeed;
    /* 0x0B94 */ f32 topSpeed;
    /* 0x0B98 */ f32 thrust;
    /* 0x0B9C */ f32 powerThrust;
    /* 0x0BA0 */ f32 steerForwardX;
    /* 0x0BA4 */ f32 steerForwardY;
    /* 0x0BA8 */ f32 steerForwardZ;
    /* 0x0BAC */ f32 steerSideX;
    /* 0x0BB0 */ f32 steerSideY;
    /* 0x0BB4 */ f32 steerSideZ;
    /* 0x0BB8 */ f32 maxSteerAngle;
    /* 0x0BBC */ f32 maxThrust;
    /* 0x0BC0 */ f32 standstillThrust;
    /* 0x0BC4 */ f32 peakThrust;
    /* 0x0BC8 */ f32 lowSpeedRatio;
    /* 0x0BCC */ f32 highSpeedRatio;
    /* 0x0BD0 */ f32 peakSpeed;
    /* 0x0BD4 */ f32 lowCurveScale;
    /* 0x0BD8 */ f32 lowCurveDepth;
    /* 0x0BDC */ f32 highCurveScale;
    /* 0x0BE0 */ f32 highCurveDepth;
    /* 0x0BE4 */ f32 prevPosX;
    /* 0x0BE8 */ f32 prevPosY;
    /* 0x0BEC */ f32 prevPosZ;
    /* 0x0BF0 */ f32 shiftX;
    /* 0x0BF4 */ f32 shiftZ;
    /* 0x0BF8 */ f32 slowTurnForce;
    /* 0x0BFC */ f32 sideSpeed;
    /* 0x0C00 */ f32 pelvisRest;
    /* 0x0C04 */ f32 pelvisHeight;
    /* 0x0C08 */ f32 unkC08;
    /* 0x0C0C */ f32 smoothPelvisHeight;
    /* 0x0C10 */ f32 smoothPelvisForward;
    /* 0x0C14 */ f32 seatX;
    /* 0x0C18 */ f32 seatY;
    /* 0x0C1C */ f32 seatZ;
    /* 0x0C20 */ f32 seatVelX;
    /* 0x0C24 */ f32 seatVelY;
    /* 0x0C28 */ f32 seatVelZ;
    /* 0x0C2C */ f32 seatAccelX;
    /* 0x0C30 */ f32 seatAccelY;
    /* 0x0C34 */ f32 seatAccelZ;
    /* 0x0C38 */ f32 buoyHit;
    /* 0x0C3C */ f32 postHit;
    /* 0x0C40 */ f32 craftHit;
    /* 0x0C44 */ f32 wallHit;
    /* 0x0C48 */ f32 boxHit;
    /* 0x0C4C */ f32 groundHit;
    /* 0x0C50 */ f32 objectHit;
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ s32 animFrame;
    /* 0x0C5C */ s32 nextAnim;
    /* 0x0C60 */ s32 nextAnimFrame;
    /* 0x0C64 */ u16 nextAnimHeld;
    /* 0x0C66 */ u16 throttle;
    /* 0x0C68 */ s32 barsSprung;
    /* 0x0C6C */ s32 idleFrames;
    /* 0x0C70 */ s32 jumpWaveFrame;
    /* 0x0C74 */ s32 swimTime;
    /* 0x0C78 */ s32 wetPoints;
    /* 0x0C7C */ u16 inWater;
    /* 0x0C7E */ u16 enteredWater;
    /* 0x0C80 */ u16 leftWater;
    /* 0x0C82 */ u16 wasInWater;
    /* 0x0C84 */ u16 riderWasInWater;
    /* 0x0C86 */ u16 riderInWater;
    /* 0x0C88 */ Frame poses[3][18];
    /* 0x1420 */ s32 prevPose;
    /* 0x1424 */ s32 curPose;
    /* 0x1428 */ s32 blendPose;
    /* 0x142C */ f32 blend;
    /* 0x1430 */ f32 blendStep;
    /* 0x1434 */ f32 levelForwardX;
    /* 0x1438 */ f32 levelForwardZ;
    /* 0x143C */ f32 levelSideX;
    /* 0x1440 */ f32 levelSideZ;
    /* 0x1444 */ u16 unk1444;
    /* 0x1446 */ s16 resultDelay;
    /* 0x1448 */ Frame ponytail[6];
    /* 0x1520 */ Vec3f ponytailVel[6];
    /* 0x1568 */ f32 pitchLoss;
    /* 0x156C */ f32 pitchForward;
    /* 0x1570 */ f32 pitchBack;
    /* 0x1574 */ s32 hangFrames;
    /* 0x1578 */ f32 power;
    /* 0x157C */ s32 climbFromHanging;
    /* 0x1580 */ f32 slowSteerSpeed;
    /* 0x1584 */ f32 slowSteerGain;
    /* 0x1588 */ f32 steerAngle;
    /* 0x158C */ f32 leanGain;
    /* 0x1590 */ f32 rollGain;
    /* 0x1594 */ f32 rollGainBase;
    /* 0x1598 */ s32 airStunt;
    /* 0x159C */ s32 lastLeftFrame;
    /* 0x15A0 */ s32 lastRightFrame;
    /* 0x15A4 */ s32 lastUpFrame;
    /* 0x15A8 */ s32 lastDownFrame;
    /* 0x15AC */ f32 stuntTorque;
    /* 0x15B0 */ s32 recordWaveFrame;
    /* 0x15B4 */ Vec3f hitNormal;
    /* 0x15C0 */ s32 riderOff;
    /* 0x15C4 */ f32 pitchForce;
    /* 0x15C8 */ s32 diveTimer;
    /* 0x15CC */ f32 slowRollForce;
    /* 0x15D0 */ f32 wakeDepth;
    /* 0x15D4 */ f32 floatLevel;
    /* 0x15D8 */ f32 crouch;
    /* 0x15DC */ s16 controllable;
    /* 0x15DE */ s16 onRamp;
    /* 0x15E0 */ f32 steerCos;
    /* 0x15E4 */ f32 steerSin;
    /* 0x15E8 */ f32 sideKeepBase;
    /* 0x15EC */ f32 stuntTurn;
    /* 0x15F0 */ s32 lastPullFrame;
    /* 0x15F4 */ u16 stickPressed;
    /* 0x15F6 */ u16 stickHeld;
    /* 0x15F8 */ u16 leftQuarterTurns;
    /* 0x15FA */ u16 rightQuarterTurns;
    /* 0x15FC */ u16 lastStickDir;
    /* 0x15FE */ u16 quarterTurnTimer;
    /* 0x1600 */ u16 stickMovedAside;
    /* 0x1602 */ u16 fallState;
    /* 0x1604 */ s16 stunt;
    /* 0x1606 */ s16 landingTimer;
    /* 0x1608 */ u16 throwTimer;
    /* 0x160A */ u16 crossKeepSaved;
    /* 0x160C */ Ball balls[4];
    /* 0x169C */ f32 buoyThrowLimit;
    /* 0x16A0 */ f32 postThrowLimit;
    /* 0x16A4 */ f32 wallThrowLimit;
    /* 0x16A8 */ f32 groundThrowLimit;
    /* 0x16AC */ f32 boxThrowLimit;
    /* 0x16B0 */ f32 craftThrowLimit;
    /* 0x16B4 */ s32 stuckFrames;
    /* 0x16B8 */ f32 lean;
    /* 0x16BC */ f32 pelvisHeightRatio;
    /* 0x16C0 */ f32 pelvisForwardRatio;
    /* 0x16C4 */ s32 idleKind;
    /* 0x16C8 */ s32 resultAnim;
    /* 0x16CC */ u16 ridesDolphin;
    /* 0x16CE */ u16 computerStats;
    /* 0x16D0 */ s32 agroundFrames;
    /* 0x16D4 */ s32 flips;
    /* 0x16D8 */ s32 objectHitKind;
    /* 0x16DC */ s32 airFrames;
    /* 0x16E0 */ u16 fallTimer;
    /* 0x16E2 */ s16 stuntActive;
    /* 0x16E4 */ s32 podiumLoops;
    /* 0x16E8 */ s32 dolphinAnim;
    /* 0x16EC */ s32 dolphinFrame;
    /* 0x16F0 */ s16 upsideDown;
    /* 0x16F2 */ s16 wasUpsideDown;
    /* 0x16F4 */ s16 wantedStunt;
    /* 0x16F6 */ char pad16F6[0x22];
} Craft; /* size 0x1718 */

/* A buoy, a gate or an unmarked place of the course; include/courseobj.h has the kinds. cone.y is measured from
   gWaterLevel. */
typedef struct Buoy {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f left;
    /* 0x18 */ Vec3f right;
    /* 0x24 */ f32 homeX;
    /* 0x28 */ f32 homeZ;
    /* 0x2C */ f32 leftHomeX;
    /* 0x30 */ f32 leftHomeZ;
    /* 0x34 */ f32 rightHomeX;
    /* 0x38 */ f32 rightHomeZ;
    /* 0x3C */ Vec3f vel;
    /* 0x48 */ Vec3f unk48;
    /* 0x54 */ Vec3f unk54;
    /* 0x60 */ Vec3f cone;
    /* 0x6C */ f32 angle;
    /* 0x70 */ f32 dirX;
    /* 0x74 */ f32 dirZ;
    /* 0x78 */ f32 sideX;
    /* 0x7C */ f32 sideZ;
    /* 0x80 */ f32 passX;
    /* 0x84 */ f32 passZ;
    /* 0x88 */ f32 nextDist;
    /* 0x8C */ f32 halfWidth;
    /* 0x90 */ f32 nextSteerDist;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ s32 type;
    /* 0x9C */ s32 isGate;
    /* 0xA0 */ s32 next;
    /* 0xA4 */ s32 altNext;
    /* 0xA8 */ s32 prev;
    /* 0xAC */ s32 nextSteer;
    /* 0xB0 */ s32 prevSteer;
    /* 0xB4 */ s32 nextInList;
    /* 0xB8 */ s32 prevInList;
    /* 0xBC */ s32 isHidden;
    /* 0xC0 */ s32 use;
    /* 0xC4 */ s32 isSolid;
    /* 0xC8 */ s32 isActive;
    /* 0xCC */ s32 nextOnPath[4];
    /* 0xDC */ char padDC[8];
    /* 0xE4 */ f32 legX;
    /* 0xE8 */ f32 legZ;
    /* 0xEC */ f32 legPassX;
    /* 0xF0 */ f32 legPassZ;
    /* 0xF4 */ s32 prevOnPath[4];
} Buoy; /* size 0x104 */

/* race progress of one rider */
typedef struct RaceRider {
    /* 0x000 */ s32 lapCount;
    /* 0x004 */ s32 racePosition;
    /* 0x008 */ s32 courseSegment;
    /* 0x00C */ s32 nextBuoy;
    /* 0x010 */ s32 aiNextBuoy;
    /* 0x014 */ char pad14[8];
    /* 0x01C */ s32 passSide;
    /* 0x020 */ s32 passArmed;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 buoyResult;
    /* 0x02C */ s32 passedBuoy[0x40];
    /* 0x12C */ s32 power;
    /* 0x130 */ s32 missesThisLap;
    /* 0x134 */ s32 totalMisses;
    /* 0x138 */ s32 shownPower;
    /* 0x13C */ s32 outOfMisses;
    /* 0x140 */ s32 lapMisses[9];
    /* 0x164 */ s32 splitIndex;
    /* 0x168 */ s32 currentLapTime;
    /* 0x16C */ s32 clockFrame;
    /* 0x170 */ s32 bestLapTime;
    /* 0x174 */ s32 bestLap;
    /* 0x178 */ s32 lapTime[9];
    /* 0x19C */ s32 raceTime;
    /* 0x1A0 */ char pad1A0[4];
    /* 0x1A4 */ s32 splitTime[9][8];
    /* 0x2C4 */ s32 timeLeft;
    /* 0x2C8 */ s32 engineLevel;
    /* 0x2CC */ char pad2CC[4];
    /* 0x2D0 */ s32 arrowAngle;
    /* 0x2D4 */ char pad2D4[4];
    /* 0x2D8 */ s32 arrowWantedFrames;
    /* 0x2DC */ s32 arrowFade;
    /* 0x2E0 */ s32 arrowHoldTimer;
    /* 0x2E4 */ s32 courseOut;
    /* 0x2E8 */ s32 courseOutTimer;
    /* 0x2EC */ s32 retired;
    /* 0x2F0 */ s32 missedGate;
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ s32 splitDiff;
    /* 0x2FC */ s32 splitDiffKind;
    /* 0x300 */ s32 splitDiffTimer;
    /* 0x304 */ s32 finishChecked;
    /* 0x308 */ s32 lapMessagePending;
    /* 0x30C */ s32 unk30C;
    /* 0x310 */ s32 nearestBuoy;
    /* 0x314 */ s32 powerGained;
    /* 0x318 */ s32 inDragZone;
    /* 0x31C */ s32 inTunnel;
    /* 0x320 */ s32 progressLap;
    /* 0x324 */ s32 pastStartLine;
    /* 0x328 */ s32 wrongWayFrames;
    /* 0x32C */ f32 progress;
    /* 0x330 */ f32 gapToRival;
    /* 0x334 */ s32 framesWithoutTime;
    /* 0x338 */ s32 championshipRank;
    /* 0x33C */ s32 splitRival;
    /* 0x340 */ char pad340[0x10];
    /* 0x350 */ Buoy *buoys;
    /* 0x354 */ char pad354[0x24];
} RaceRider; /* size 0x378 */

/* a rectangle in the horizontal plane; lists end with x0 == x1 */
typedef struct Rect {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 x1;
    /* 0x8 */ f32 z0;
    /* 0xC */ f32 z1;
} Rect; /* size 0x10 */

typedef struct CoursePoint {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 radius;
    /* 0x10 */ s32 type;
    /* 0x14 */ s32 unk14;
} CoursePoint; /* size 0x18 */

extern Craft gCrafts[];
extern Buoy gBuoys[];
extern Buoy gAltBuoys[];
extern Buoy gAltBuoys2[];
extern RaceRider gRaceRiders[];
extern CoursePoint gCoursePoints[];
extern s32 gBuoyCount;
extern s32 gAltBuoyCount;
extern s32 gAltBuoyCount2;
extern s32 gCoursePointCount;
/* .bss, 0x801C0CD0-0x801C1F8B */
MtxF gObjectMatrices[64];                                /* one for each placed object */
s32 gLitList;                                     /* six display lists of the course */
s32 gLitCutoutList;
s32 gUnlitList;
s32 gUnlitCutoutList;
s32 gNoFogList;
s32 gNoFogTranslucentList;
f32 gPointGridMinX;                                     /* the area the course points cover: smallest and largest x and z, size */
f32 gPointGridMinZ;
f32 gPointGridMaxX;
f32 gPointGridMaxZ;
f32 gPointGridSizeX;
f32 gPointGridSizeZ;
s8 gPointGridLists[0x200];                               /* the points of each cell, one list after the other */
s32 gPointGridStarts[4][4];                               /* where the list of a cell starts */
s32 gPointGridCounts[4][4];                               /* how many it holds */
Rect *gCourseBounds;
Rect *gCourseZones;
Rect *gGuideOffAreas;
extern s32 gRiderPositions[];
extern f32 gRetireProgress;
extern s32 gGameMode;
extern s32 gScreen;
extern s32 gLapCount;
extern s32 gRiders;
extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
extern s32 gPlayers;
void Course_Load(void);
void Buoy_InitList(Buoy *list, s32 count);
void Course_BuildPointGrid(void);
void Course_InitObjects(void);
void Course_FindZones(f32 posX, f32 posZ, s32 *zone0, s32 *zone1);
typedef struct S_801C3720 {
    /* 0x00 */ Vec3f unk0;
    /* 0x0C */ char padC[0xC];
} S_801C3720; /* size 0x18 */
extern S_801C3720 D_801C3720[];
extern f32 gRiderPosX;
extern f32 gRiderPosY;
extern f32 gRiderPosZ;
extern s32 gDifficulty;
extern s32 gFinishBuoy;

/* a box to collide with: the corner where the three outward normals meet, and the size along each of them */
typedef struct CollisionBox {
    /* 0x00 */ Vec3f corner;
    /* 0x0C */ Vec3f axis0;
    /* 0x18 */ Vec3f axis1;
    /* 0x24 */ Vec3f axis2;
    /* 0x30 */ f32 size0;
    /* 0x34 */ f32 size1;
    /* 0x38 */ f32 size2;
    /* 0x3C */ s32 isRamp;
} CollisionBox; /* size 0x40 */
typedef struct CourseObj {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ f32 velZ;
    /* 0x24 */ Vec3f home;
    /* 0x30 */ f32 dirX;
    /* 0x34 */ f32 dirZ;
    /* 0x38 */ f32 sideX;
    /* 0x3C */ f32 sideZ;
    /* 0x40 */ f32 radius;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 angle;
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
    /* 0xB4 */ void *solidList;
    /* 0xB8 */ void *cutoutList;
    /* 0xBC */ s32 isHit;
    /* 0xC0 */ s32 ringNumber;
} CourseObj; /* size 0xC4 */
extern CourseObj gCourseObjects[];
extern s32 gCourseObjectCount;
extern CollisionBox gCollisionBoxes[];
extern s32 gCollisionBoxCount;
extern f32 gSinTable[];
extern s16 gReverseCourses;
extern u8 segment1_dl_1CB08[];
extern u8 segment1_dl_1CB18[];
extern u8 segment1_dl_1EA48[];
extern u8 course_drake_lake_dl_E858[];
extern u8 course_dolphin_park_dl_2BDE8[];
extern u8 course_dolphin_park_dl_2BDF8[];
extern u8 course_shared_glacier_coast_dl_9808[];
extern u8 course_shared_drake_lake_dl_98B0[];
extern u8 course_shared_marine_fortress_dl_D5D8[];
extern u8 course_shared_marine_fortress_dl_D678[];
extern u8 course_shared_marine_fortress_dl_D720[];
extern u8 course_shared_marine_fortress_dl_D7C8[];
extern u8 course_shared_marine_fortress_dl_D8A8[];
extern u8 course_shared_twilight_city_dl_F2C0[];
extern u8 course_shared_twilight_city_dl_F348[];
extern u8 course_shared_twilight_city_dl_F3D8[];
extern u8 course_shared_twilight_city_dl_F460[];
extern u8 course_shared_port_blue_dl_109C0[];
extern u8 course_shared_port_blue_dl_10AE0[];
extern u8 course_shared_port_blue_dl_10C00[];
extern u8 course_shared_port_blue_dl_10D20[];
extern u8 course_shared_southern_island_dl_1B660[];
extern u8 course_shared_southern_island_dl_1B7D0[];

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
} WaveLine; /* size 0x24 */

typedef struct WaveTrain {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 stepX;
    /* 0x0C */ f32 stepZ;
    /* 0x10 */ f32 crestStepX;
    /* 0x14 */ f32 crestStepZ;
    /* 0x18 */ f32 amplitude;
    /* 0x1C */ s32 pointCount;
    /* 0x20 */ s32 crestCount;
    /* 0x24 */ s32 phaseStep;
    /* 0x28 */ s32 phase;
    /* 0x2C */ s32 speed;
    /* 0x30 */ s32 period;
    /* 0x34 */ s32 phaseMin;
    /* 0x38 */ s32 phaseMax;
    /* 0x3C */ s16 unk3C;
} WaveTrain; /* size 0x40 */

/* course tables in the initialised data; every list ends with -1 */
typedef struct WallGridInfo {
    /* 0x00 */ s32 minX;
    /* 0x04 */ s32 maxX;
    /* 0x08 */ s32 sizeX;
    /* 0x0C */ s32 minZ;
    /* 0x10 */ s32 maxZ;
    /* 0x14 */ s32 sizeZ;
    /* 0x18 */ s32 countX;
    /* 0x1C */ s32 countShiftX;
    /* 0x20 */ s32 countZ;
    /* 0x24 */ s32 countShiftZ;
    /* 0x28 */ s32 cellSizeX;
    /* 0x2C */ s32 cellShiftX;
    /* 0x30 */ s32 cellSizeZ;
    /* 0x34 */ s32 cellShiftZ;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 zFirst;
} WallGridInfo;

typedef struct TriangleGridInfo {
    /* 0x00 */ s32 minX;
    /* 0x04 */ s32 minZ;
    /* 0x08 */ s32 maxX;
    /* 0x0C */ s32 maxZ;
    /* 0x10 */ s32 sizeX;
    /* 0x14 */ s32 sizeZ;
    /* 0x18 */ s32 countX;
    /* 0x1C */ s32 countZ;
    /* 0x20 */ s32 countShiftX;
    /* 0x24 */ s32 countShiftZ;
    /* 0x28 */ s32 cellSizeX;
    /* 0x2C */ s32 cellSizeZ;
    /* 0x30 */ s32 cellShiftX;
    /* 0x34 */ s32 cellShiftZ;
    /* 0x38 */ s16 zFirst;
} TriangleGridInfo;

typedef struct WaveLineSpawn { s16 x, z, angle, length, height, period, moves; } WaveLineSpawn; /* size 0xE */
typedef struct WaveTrainSpawn {
    s16 x, z, crestStepAngle, stepAngle, amplitude, pointCount, crestCount, phaseStep, speed, period, phaseMin, phaseMax, skipFlags;
} WaveTrainSpawn; /* size 0x1A */
typedef struct PlaceXZ { s16 x, z; } PlaceXZ;                         /* size 0x4 */
typedef struct BuoySpawn { s16 x, z, type, angle; } BuoySpawn;             /* size 0x8 */
typedef struct ObjectSpawn { s16 x, unk2, unk4, unk6, angle; } ObjectSpawn;       /* size 0xA */
typedef struct RingSpawn { s16 x, y, z, variant, number, angle; } RingSpawn; /* size 0xC */
typedef struct PointSpawn { s16 x, unk2, unk4; } PointSpawn;                   /* size 0x6 */

extern WaveLine gWaveLines[];
extern WaveTrain gWaveTrains[];
extern s32 gWaveLineCount;
extern s32 gWaveTrainCount;
extern f32 gSinTable[];
/* waves along a line (main/92F40, main/93380, main/936F0) */
extern WaveLineSpawn gSwellsDolphinPark[], gSwellsSunnyBeach[], gSwellsSunsetBay[], gSwellsMarineFortress[], gSwellsDrakeLake[], gSwellsPortBlue[];
extern WaveLineSpawn gSwellsTwilightCity[], gSwellsSouthernIsland[], gSwellsGlacierCoast[];
extern WaveLineSpawn gRoundIntroSwellsDolphinPark[], gRoundIntroSwellsSunnyBeach[], gRoundIntroSwellsSunsetBay[], gRoundIntroSwellsMarineFortress[], gRoundIntroSwellsDrakeLake[], gRoundIntroSwellsPortBlue[];
extern WaveLineSpawn gRoundIntroSwellsTwilightCity[], gRoundIntroSwellsSouthernIsland[], gRoundIntroSwellsGlacierCoast[];
extern WaveLineSpawn gStuntSwellsDolphinPark[], gStuntSwellsSunnyBeach[], gStuntSwellsSunsetBay[], gStuntSwellsMarineFortress[], gStuntSwellsDrakeLake[], gStuntSwellsPortBlue[];
extern WaveLineSpawn gStuntSwellsTwilightCity[], gStuntSwellsSouthernIsland[], gStuntSwellsGlacierCoast[];
/* trains of waves (the same files) */
extern WaveTrainSpawn gTrainsDolphinPark[], gTrainsSunnyBeach[], gTrainsSunsetBay[], gTrainsMarineFortress[], gTrainsDrakeLake[], gTrainsPortBlue[];
extern WaveTrainSpawn gTrainsTwilightCity[], gTrainsSouthernIsland[], gTrainsGlacierCoast[];
extern WaveTrainSpawn gRoundIntroTrainsDolphinPark[], gRoundIntroTrainsSunnyBeach[], gRoundIntroTrainsSunsetBay[], gRoundIntroTrainsMarineFortress[], gRoundIntroTrainsDrakeLake[], gRoundIntroTrainsPortBlue[];
extern WaveTrainSpawn gRoundIntroTrainsTwilightCity[], gRoundIntroTrainsSouthernIsland[], gRoundIntroTrainsGlacierCoast[];
extern WaveTrainSpawn gStuntWavesDolphinPark[], gStuntWavesSunnyBeach[], gStuntWavesSunsetBay[], gStuntWavesMarineFortress[], gStuntWavesDrakeLake[], gStuntWavesPortBlue[];
extern WaveTrainSpawn gStuntWavesTwilightCity[], gStuntWavesSouthernIsland[], gStuntWavesGlacierCoast[];
extern f32 gGroundThrust;
extern s16 gReverseCourses;
extern s32 gWallGridZFirst, gWallGridMinX, gWallGridMaxX, gWallGridSizeX, gWallGridMinZ, gWallGridMaxZ, gWallGridSizeZ;
extern s32 gWallGridCountX, gWallGridCountShiftX, gWallGridCountZ, gWallGridCountShiftZ, gWallGridCellSizeX, gWallGridCellShiftX, gWallGridCellSizeZ;
extern s32 gWallGridCellShiftZ;
extern f32 D_8019252C;
extern s32 gWallGridCells, gWallGridLists, gWalls;
extern s32 D_801BB130;
extern s32 gRingCount;
extern s32 gGateOpenSide;
extern f32 D_801C1FB8;
extern f32 D_801C1FBC;
extern s16 gTriangleGridZFirst;
extern s32 gTriangleGridMinX, gTriangleGridMaxX, gTriangleGridSizeX, gTriangleGridMinZ, gTriangleGridMaxZ, gTriangleGridSizeZ, gTriangleGridCountX;
extern s32 gTriangleGridCountShiftX, gTriangleGridCountZ, gTriangleGridCountShiftZ, gTriangleGridCellSizeX, gTriangleGridCellShiftX, gTriangleGridCellSizeZ, gTriangleGridCellShiftZ;
extern s32 gTriangleGridCells, gTriangleGridLists, gTriangles;
extern u8 course_ceremony_dl_19AC8[];
extern u8 course_ceremony_dl_1AD10[];

/* one time in a table of best times */
typedef struct S_801C1FF0 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s8 unk10[4];
} S_801C1FF0; /* size 0x14 */
typedef struct S_801C26E8 {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s8 unkC[4];
} S_801C26E8; /* size 0x10 */

/* sine and cosine of an angle in degrees, from the 4096-entry table */
#define TABLE_SIN(x) gSinTable[(s32) ((x) / 360.0f * 4096.0f) & 0xFFF]
#define TABLE_COS(x) gSinTable[((s32) ((x) / 360.0f * 4096.0f) + 0x400) & 0xFFF]

/* segment addresses, one for each course */
s32 gLitLists1P[12] = {
    0x0D028D10, 0x0D0154D0, 0x0D018D80, 0x0D01C478, 0x0D00DBA0, 0x0D011748,
    0x0D015DA0, 0x0D0122A8, 0x0D016A78, 0, 0, 0,
};
s32 gLitCutoutLists1P[12] = {
    0x0D026F98, 0x0D0131D0, 0x0D016C98, 0x0D01A1D8, 0x0D00C778, 0x0D00FEC8,
    0x0D014640, 0x0D00FC40, 0x0D0155A8, 0, 0, 0,
};
s32 gLitLists2P[12] = {
    0, 0x0D0064D0, 0x0D004A78, 0x0D005DE8, 0x0D007728, 0x0D007628,
    0x0D006650, 0x0D00C5A0, 0x0D006710, 0, 0, 0,
};
s32 gLitCutoutLists2P[12] = {
    0, 0x0D0047E0, 0x0D003578, 0x0D004BA0, 0x0D006558, 0x0D005F30,
    0x0D0056C0, 0x0D00A298, 0x0D005860, 0, 0, 0,
};
s32 gUnlitLists1P[12] = {
    0x0D02B1E8, 0x0D015A38, 0, 0, 0x0D00E780, 0x0D011B08,
    0, 0, 0, 0, 0, 0,
};
s32 gUnlitCutoutLists1P[12] = {
    0x0D02A170, 0x0D0158D8, 0, 0, 0x0D00E738, 0x0D011B20,
    0, 0, 0, 0, 0, 0,
};
s32 gUnlitLists2P[12] = {
    0, 0, 0, 0, 0x0D007F90, 0,
    0, 0, 0, 0, 0, 0,
};
s32 gUnlitCutoutLists2P[12] = {
    0, 0, 0, 0, 0x0D007F50, 0,
    0, 0, 0, 0, 0, 0,
};
s32 gNoFogLists1P[12] = {
    0, 0, 0, 0, 0, 0,
    0x0D0172B0, 0, 0, 0, 0, 0,
};
s32 gNoFogTranslucentLists1P[12] = {
    0, 0, 0, 0, 0, 0,
    0x0D0164D8, 0, 0, 0, 0, 0,
};
s32 gNoFogLists2P[12] = {
    0, 0, 0, 0, 0, 0,
    0x0D007008, 0, 0, 0, 0, 0,
};
s32 gNoFogTranslucentLists2P[12] = {
    0, 0, 0, 0, 0, 0,
    0x0D006930, 0, 0, 0, 0, 0,
};

/* tables of the course whose data is not loaded, and lists without an entry */
s32 D_800D56B0 = 0;
PlaceXZ gNoStartPlace[1] = {
    { 0, 0 },
};
BuoySpawn gRiderSelectionBuoys[9] = {
    { -401, 1966, 3, 88 },
    { 1330, 1920, 4, 136 },
    { 1396, 711, 4, 176 },
    { -1251, -959, 5, 183 },
    { 142, -2329, 5, 94 },
    { 1477, -1104, 5, 0 },
    { -1161, 737, 4, 0 },
    { -1203, 1922, 4, 48 },
    { -1, -1, -1, -1 },
};
BuoySpawn gRiderSelectionAltBuoys[9] = {
    { 7599, 1966, 3, 88 },
    { 9330, 1920, 4, 136 },
    { 9396, 711, 4, 176 },
    { 6749, -959, 5, 183 },
    { 8142, -2329, 5, 94 },
    { 9477, -1104, 5, 0 },
    { 6839, 737, 4, 0 },
    { 6797, 1922, 4, 48 },
    { -1, -1, -1, -1 },
};
ObjectSpawn gNoRamps[1] = {
    { -1, -1, -1, -1, -1 },
};
ObjectSpawn gNoRings[1] = { /* read as a list of RingSpawn */
    { -1, -1, -1, -1, -1 },
};
PointSpawn gNoPoints[1] = {
    { -1, -1, -1 },
};
PlaceXZ gNoBoundaryPoints[1] = {
    { -1, -1 },
};
PointSpawn gNoHiddenPoints[1] = {
    { -1, -1, -1 },
};
BuoySpawn gNoObjects[1] = { /* read as a list of ObjectSpawn */
    { -1, -1, -1, -1 },
};
WaveLineSpawn gNoWaveLines[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
WaveTrainSpawn gNoWaveTrains[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
WallGridInfo gNoWallGridInfo = { 0, 0, 0, 0, 0, 0, 64, 6, 70, 6, 128, 7, 128, 7,
    20.0f, 0 };
s32 gNoWalls[8] = {
    0, 0, 0, 0, 0, 0,
    0, 0,
};
s32 gNoWallLists = 0;
s32 gNoWallCells = 0;
TriangleGridInfo gNoTriangleGridInfo = { 0, 0, 0, 0, 0, 0, 8, 21, 3, 5, 256, 256, 8, 8, 0 };
s32 gNoTriangleCells = 0;
s32 gNoTriangleLists = 0;
f32 gNoTriangles[16] = {
    -1125.0f, 80.0f, 248.0f, 0.024913f, 0.996536f, -0.079342f,
    0.844176f, 0.021542f, 0.535634f, -0.99969f, 0.024835f, -0.001977f,
    -0.001983f, -0.079317f, -0.996847f, -629.9861f,
};
f32 gGroundContactFactors[12] = {
    0.25f, 0.25f, 0.25f, 0.25f, 0.5f, 0.25f,
    0.25f, 0.25f, 1.0f, 0.25f, 0.25f, 0.25f,
};

/* rectangles of the courses */
Rect gBoundsDolphinPark[2] = {
    { -30000.0f, 30000.0f, -30000.0f, 30000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsSunnyBeach[8] = {
    { -7000.0f, -6900.0f, -1300.0f, 4000.0f },
    { -6900.0f, -6800.0f, -1500.0f, 4000.0f },
    { -6800.0f, -6700.0f, -1600.0f, 4000.0f },
    { -6700.0f, -6600.0f, -1700.0f, 4000.0f },
    { -6600.0f, -6400.0f, -1800.0f, 4000.0f },
    { -6400.0f, -6200.0f, -1900.0f, 4000.0f },
    { -6200.0f, 8500.0f, -2000.0f, 4000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsSunsetBay[12] = {
    { 1100.0f, 1600.0f, 1400.0f, 2200.0f },
    { -4000.0f, 1100.0f, -2800.0f, 5500.0f },
    { -4000.0f, -100.0f, -5907.0f, -2800.0f },
    { 1100.0f, 4300.0f, 2200.0f, 5500.0f },
    { 1600.0f, 1800.0f, 1600.0f, 2200.0f },
    { -100.0f, 400.0f, -5100.0f, -2800.0f },
    { 400.0f, 900.0f, -4000.0f, -2800.0f },
    { 1100.0f, 1300.0f, 900.0f, 1200.0f },
    { 1100.0f, 1400.0f, 1200.0f, 1400.0f },
    { 2100.0f, 2900.0f, 2000.0f, 2200.0f },
    { 1800.0f, 2100.0f, 1800.0f, 2200.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsMarineFortress[20] = {
    { 2500.0f, 3600.0f, -1900.0f, 1600.0f },
    { -300.0f, 1200.0f, 3000.0f, 6400.0f },
    { -5400.0f, -300.0f, -2700.0f, 8000.0f },
    { -5400.0f, -1000.0f, -5300.0f, -2700.0f },
    { 3600.0f, 4200.0f, -1700.0f, 1100.0f },
    { 4200.0f, 4700.0f, -1500.0f, 800.0f },
    { -300.0f, 2150.0f, 2450.0f, 3000.0f },
    { 1200.0f, 2000.0f, 3000.0f, 6000.0f },
    { 2500.0f, 3000.0f, 1600.0f, 2200.0f },
    { 2500.0f, 2700.0f, 2200.0f, 2450.0f },
    { 2150.0f, 2450.0f, 2450.0f, 2750.0f },
    { -300.0f, 800.0f, 6400.0f, 7000.0f },
    { -300.0f, 200.0f, 7000.0f, 7500.0f },
    { 2400.0f, 3100.0f, -2100.0f, -1900.0f },
    { -300.0f, 100.0f, -2400.0f, -2200.0f },
    { -1000.0f, -650.0f, -3100.0f, -2700.0f },
    { 3600.0f, 3900.0f, 1100.0f, 1400.0f },
    { 3000.0f, 3400.0f, 1600.0f, 1900.0f },
    { -300.0f, 2500.0f, -2200.0f, 2450.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsDrakeLake[2] = {
    { -10000.0f, 10000.0f, -10000.0f, 10000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsPortBlue[5] = {
    { -5500.0f, 5500.0f, -7250.0f, -6750.0f },
    { -5500.0f, -500.0f, 7250.0f, 7750.0f },
    { -6000.0f, 0.0f, 1300.0f, 7250.0f },
    { -6000.0f, 5500.0f, -6750.0f, 1300.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsTwilightCity[2] = {
    { -30000.0f, 30000.0f, -30000.0f, 30000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsSouthernIsland[29] = {
    { 1250.0f, 3750.0f, -8500.0f, -8250.0f },
    { 750.0f, 4250.0f, -8250.0f, -8000.0f },
    { 250.0f, 4400.0f, -8000.0f, -7750.0f },
    { -249.0f, 4500.0f, -7750.0f, -7500.0f },
    { -749.0f, 4650.0f, -7500.0f, -7250.0f },
    { -1249.0f, 4750.0f, -7250.0f, -7000.0f },
    { -1749.0f, 5000.0f, -7000.0f, -6750.0f },
    { -2249.0f, 5000.0f, -6750.0f, -6250.0f },
    { -2749.0f, 5000.0f, -6250.0f, -5750.0f },
    { -3249.0f, 5000.0f, -5750.0f, -5250.0f },
    { -3749.0f, 5000.0f, -5250.0f, -4750.0f },
    { -3999.0f, 5000.0f, -4750.0f, 3249.0f },
    { -4249.0f, 5000.0f, -4250.0f, 2749.0f },
    { -4499.0f, 5000.0f, -3750.0f, 2249.0f },
    { -4749.0f, 5000.0f, -3250.0f, 1749.0f },
    { -4999.0f, 5000.0f, -2750.0f, 1249.0f },
    { -5249.0f, 5000.0f, -2250.0f, 749.0f },
    { -3499.0f, 5000.0f, 3249.0f, 3749.0f },
    { -2999.0f, 5000.0f, 3749.0f, 4249.0f },
    { -2499.0f, 5000.0f, 4249.0f, 4749.0f },
    { -1999.0f, 5000.0f, 4749.0f, 5249.0f },
    { -1499.0f, 5000.0f, 5249.0f, 5749.0f },
    { -999.0f, 5000.0f, 5749.0f, 6249.0f },
    { -499.0f, 5000.0f, 6249.0f, 6749.0f },
    { 0.0f, 4900.0f, 6749.0f, 6999.0f },
    { 200.0f, 4750.0f, 6999.0f, 7249.0f },
    { 500.0f, 4650.0f, 7249.0f, 7499.0f },
    { 1000.0f, 4500.0f, 7499.0f, 7749.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gBoundsGlacierCoast[17] = {
    { -5500.0f, -5150.0f, -5700.0f, -700.0f },
    { 700.0f, 7200.0f, -6200.0f, -4700.0f },
    { -5150.0f, 700.0f, -5700.0f, 3300.0f },
    { -4900.0f, -1400.0f, 3300.0f, 9000.0f },
    { 700.0f, 6300.0f, -4700.0f, -3700.0f },
    { -1400.0f, 3200.0f, 3200.0f, 5300.0f },
    { 700.0f, 5600.0f, -3700.0f, -2700.0f },
    { 700.0f, 2600.0f, 300.0f, 1300.0f },
    { -1400.0f, 2500.0f, 5300.0f, 6300.0f },
    { -1400.0f, 1100.0f, 6300.0f, 7300.0f },
    { -1400.0f, -350.0f, 7300.0f, 8050.0f },
    { 700.0f, 1800.0f, 1300.0f, 2400.0f },
    { 700.0f, 4800.0f, -2700.0f, -1700.0f },
    { 700.0f, 4100.0f, -1700.0f, -700.0f },
    { 700.0f, 3300.0f, -700.0f, 300.0f },
    { 700.0f, 2700.0f, 2400.0f, 3200.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect *gCourseBoundsLists[12] = {
    gBoundsDolphinPark, gBoundsSunnyBeach, gBoundsSunsetBay, gBoundsMarineFortress,
    gBoundsDrakeLake, gBoundsPortBlue, gBoundsTwilightCity, gBoundsSouthernIsland,
    gBoundsGlacierCoast, gBoundsDolphinPark, gBoundsDolphinPark, gBoundsDolphinPark,
};
Rect gZonesDolphinPark[2] = {
    { -32768.0f, 32767.0f, -32768.0f, 32767.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesSunnyBeach[5] = {
    { -30000.0f, 1000.0f, -50.0f, 30000.0f },
    { -30000.0f, 1000.0f, -30000.0f, 50.0f },
    { 500.0f, 30000.0f, -50.0f, 30000.0f },
    { 500.0f, 30000.0f, -30000.0f, 50.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesSunsetBay[4] = {
    { -30000.0f, -1800.0f, -30000.0f, 3950.0f },
    { -30000.0f, 30000.0f, 3950.0f, 30000.0f },
    { -1800.0f, 30000.0f, -30000.0f, 3950.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesMarineFortress[6] = {
    { -2951.0f, 799.0f, -250.0f, 30000.0f },
    { -30000.0f, -2800.0f, -30000.0f, -250.0f },
    { -2800.0f, 30000.0f, -30000.0f, -250.0f },
    { -2607.0f, 30000.0f, -250.0f, 30000.0f },
    { -30000.0f, -2800.0f, -250.0f, 30000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesDrakeLake[5] = {
    { -1000.0f, 12000.0f, -1000.0f, 29000.0f },
    { -12000.0f, 1000.0f, -29000.0f, 1000.0f },
    { -1000.0f, 12000.0f, -29000.0f, 1000.0f },
    { -12000.0f, 1000.0f, -1000.0f, 29000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesPortBlue[5] = {
    { -30000.0f, -600.0f, -30000.0f, -1250.0f },
    { -3750.0f, 30000.0f, -3250.0f, 27500.0f },
    { -3750.0f, 30000.0f, -30000.0f, -1250.0f },
    { -30000.0f, -2000.0f, -3250.0f, 27500.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesTwilightCity[5] = {
    { 700.0f, 30000.0f, -1800.0f, 30000.0f },
    { -30000.0f, 1250.0f, -1800.0f, 30000.0f },
    { 700.0f, 30000.0f, -30000.0f, 200.0f },
    { -30000.0f, 1250.0f, -30000.0f, 200.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesSouthernIsland[5] = {
    { 2420.0f, 30000.0f, -30000.0f, 1000.0f },
    { -30000.0f, 2580.0f, -1000.0f, 30000.0f },
    { -30000.0f, 2580.0f, -30000.0f, 1000.0f },
    { 2420.0f, 30000.0f, -1000.0f, 30000.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gZonesGlacierCoast[6] = {
    { -2600.0f, 29200.0f, -26600.0f, -3600.0f },
    { -28800.0f, -600.0f, -27000.0f, 2000.0f },
    { -28800.0f, -600.0f, -2000.0f, 26500.0f },
    { -2600.0f, 29200.0f, -4000.0f, 2000.0f },
    { -2600.0f, 29200.0f, -2000.0f, 26500.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect *gCourseZoneLists[12] = {
    gZonesDolphinPark, gZonesSunnyBeach, gZonesSunsetBay, gZonesMarineFortress,
    gZonesDrakeLake, gZonesPortBlue, gZonesTwilightCity, gZonesSouthernIsland,
    gZonesGlacierCoast, gZonesDolphinPark, gZonesDolphinPark, gZonesDolphinPark,
};
Rect gGuideOffNone[2] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gGuideOffMarineFortress[3] = {
    { -2600.0f, 800.0f, -100.0f, 3600.0f },
    { 600.0f, 1900.0f, -200.0f, 1500.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gGuideOffPortBlue[2] = {
    { -2400.0f, 5400.0f, -7400.0f, 1400.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect gGuideOffTwilightCity[2] = {
    { -649.0f, 650.0f, -2800.0f, 949.0f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
};
Rect *gGuideOffLists[12] = {
    gGuideOffNone, gGuideOffNone, gGuideOffNone, gGuideOffMarineFortress,
    gGuideOffNone, gGuideOffPortBlue, gGuideOffTwilightCity, gGuideOffNone,
    gGuideOffNone, gGuideOffNone, gGuideOffNone, gGuideOffNone,
};

/* the tables of each course; addresses 0x8030xxxx are in the course data loaded at 0x80306800 */
s32 *D_800D62A4[12] = {
    (s32 *) dolphin_park_gate_open_side, (s32 *) sunny_beach_gate_open_side, (s32 *) sunset_bay_gate_open_side, (s32 *) marine_fortress_gate_open_side,
    (s32 *) drake_lake_gate_open_side, (s32 *) port_blue_gate_open_side, (s32 *) twilight_city_gate_open_side, (s32 *) southern_island_gate_open_side,
    (s32 *) glacier_coast_gate_open_side, &D_800D56B0, &D_800D56B0, &D_800D56B0,
};
s32 *D_800D62D4[12] = {
    &D_800D56B0, (s32 *) sunny_beach_gate_open_side, (s32 *) sunset_bay_2p_gate_open_side, (s32 *) marine_fortress_gate_open_side,
    (s32 *) drake_lake_gate_open_side, (s32 *) port_blue_2p_gate_open_side, (s32 *) twilight_city_gate_open_side, (s32 *) southern_island_gate_open_side,
    (s32 *) glacier_coast_gate_open_side, &D_800D56B0, &D_800D56B0, &D_800D56B0,
};
PlaceXZ *gStartPlaces[12] = {
    (PlaceXZ *) dolphin_park_start_places, (PlaceXZ *) sunny_beach_start_places,
    (PlaceXZ *) sunset_bay_start_places, (PlaceXZ *) marine_fortress_start_places,
    (PlaceXZ *) drake_lake_start_places, (PlaceXZ *) port_blue_start_places,
    (PlaceXZ *) twilight_city_start_places, (PlaceXZ *) southern_island_start_places,
    (PlaceXZ *) glacier_coast_start_places, gNoStartPlace,
    gNoStartPlace, gNoStartPlace,
};
BuoySpawn *gBuoysNormal[10] = {
    (BuoySpawn *) dolphin_park_buoys_normal, (BuoySpawn *) sunny_beach_buoys_normal,
    (BuoySpawn *) sunset_bay_buoys_normal, (BuoySpawn *) marine_fortress_buoys_normal,
    (BuoySpawn *) drake_lake_buoys_normal, (BuoySpawn *) port_blue_buoys_normal,
    (BuoySpawn *) twilight_city_buoys_normal, (BuoySpawn *) southern_island_buoys_normal,
    (BuoySpawn *) glacier_coast_buoys_normal, gRiderSelectionBuoys,
};
BuoySpawn *gAltBuoysNormal[10] = {
    (BuoySpawn *) dolphin_park_alt_buoys_normal, NULL,
    NULL, (BuoySpawn *) marine_fortress_alt_buoys_normal,
    NULL, (BuoySpawn *) port_blue_alt_buoys_normal,
    (BuoySpawn *) twilight_city_alt_buoys_normal, (BuoySpawn *) southern_island_alt_buoys_normal,
    NULL, gRiderSelectionAltBuoys,
};
BuoySpawn *gAltBuoys2Normal[10] = {
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, (BuoySpawn *) southern_island_alt_buoys_2_normal,
    NULL, NULL,
};
BuoySpawn *gBuoysHard[10] = {
    (BuoySpawn *) dolphin_park_buoys_normal, (BuoySpawn *) sunny_beach_buoys_hard,
    (BuoySpawn *) sunset_bay_buoys_hard, (BuoySpawn *) marine_fortress_buoys_hard,
    (BuoySpawn *) drake_lake_buoys_hard, (BuoySpawn *) port_blue_buoys_hard,
    (BuoySpawn *) twilight_city_buoys_hard, (BuoySpawn *) southern_island_buoys_hard,
    (BuoySpawn *) glacier_coast_buoys_hard, gRiderSelectionBuoys,
};
BuoySpawn *gAltBuoysHard[10] = {
    NULL, NULL,
    NULL, (BuoySpawn *) marine_fortress_alt_buoys_hard,
    NULL, (BuoySpawn *) port_blue_alt_buoys_hard,
    (BuoySpawn *) twilight_city_alt_buoys_hard, (BuoySpawn *) southern_island_alt_buoys_hard,
    NULL, gRiderSelectionAltBuoys,
};
BuoySpawn *gAltBuoys2Hard[10] = {
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, (BuoySpawn *) southern_island_alt_buoys_2_hard,
    NULL, NULL,
};
BuoySpawn *gBuoysExpert[10] = {
    (BuoySpawn *) dolphin_park_buoys_normal, (BuoySpawn *) sunny_beach_buoys_expert,
    (BuoySpawn *) sunset_bay_buoys_expert, (BuoySpawn *) marine_fortress_buoys_expert,
    (BuoySpawn *) drake_lake_buoys_expert, (BuoySpawn *) port_blue_buoys_expert,
    (BuoySpawn *) twilight_city_buoys_expert, (BuoySpawn *) southern_island_buoys_expert,
    (BuoySpawn *) glacier_coast_buoys_expert, gRiderSelectionBuoys,
};
BuoySpawn *gAltBuoysExpert[10] = {
    NULL, NULL,
    NULL, (BuoySpawn *) marine_fortress_alt_buoys_expert,
    NULL, (BuoySpawn *) port_blue_alt_buoys_expert,
    (BuoySpawn *) twilight_city_alt_buoys_expert, (BuoySpawn *) southern_island_alt_buoys_expert,
    NULL, gRiderSelectionAltBuoys,
};
BuoySpawn *gAltBuoys2Expert[10] = {
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, (BuoySpawn *) southern_island_alt_buoys_2_expert,
    NULL, NULL,
};
BuoySpawn *gBuoysNormal2P[10] = {
    gRiderSelectionBuoys, (BuoySpawn *) sunny_beach_buoys_normal,
    (BuoySpawn *) sunset_bay_2p_buoys_normal, (BuoySpawn *) marine_fortress_buoys_normal,
    (BuoySpawn *) drake_lake_buoys_normal, (BuoySpawn *) port_blue_2p_buoys_normal,
    (BuoySpawn *) twilight_city_buoys_normal, (BuoySpawn *) southern_island_buoys_normal,
    (BuoySpawn *) glacier_coast_buoys_normal, gRiderSelectionBuoys,
};
BuoySpawn *gBuoysHard2P[10] = {
    gRiderSelectionBuoys, (BuoySpawn *) sunny_beach_buoys_hard,
    (BuoySpawn *) sunset_bay_2p_buoys_hard, (BuoySpawn *) marine_fortress_buoys_hard,
    (BuoySpawn *) drake_lake_buoys_hard, (BuoySpawn *) port_blue_2p_buoys_hard,
    (BuoySpawn *) twilight_city_buoys_hard, (BuoySpawn *) southern_island_buoys_hard,
    (BuoySpawn *) glacier_coast_buoys_hard, gRiderSelectionBuoys,
};
BuoySpawn *gBuoysExpert2P[10] = {
    gRiderSelectionBuoys, (BuoySpawn *) sunny_beach_buoys_expert,
    (BuoySpawn *) sunset_bay_2p_buoys_expert, (BuoySpawn *) marine_fortress_buoys_expert,
    (BuoySpawn *) drake_lake_buoys_expert, (BuoySpawn *) port_blue_2p_buoys_expert,
    (BuoySpawn *) twilight_city_buoys_expert, (BuoySpawn *) southern_island_buoys_expert,
    (BuoySpawn *) glacier_coast_buoys_expert, gRiderSelectionBuoys,
};
BuoySpawn *gBuoysRoundIntro[10] = {
    (BuoySpawn *) dolphin_park_buoys_round_intro, (BuoySpawn *) sunny_beach_buoys_round_intro,
    (BuoySpawn *) sunset_bay_buoys_round_intro, (BuoySpawn *) marine_fortress_buoys_round_intro,
    (BuoySpawn *) drake_lake_buoys_round_intro, (BuoySpawn *) port_blue_buoys_round_intro,
    (BuoySpawn *) twilight_city_buoys_round_intro, (BuoySpawn *) southern_island_buoys_round_intro,
    (BuoySpawn *) glacier_coast_buoys_round_intro, gRiderSelectionBuoys,
};
BuoySpawn *gBuoysStunt[10] = {
    (BuoySpawn *) dolphin_park_buoys_stunt, (BuoySpawn *) sunny_beach_buoys_stunt,
    (BuoySpawn *) sunset_bay_buoys_stunt, (BuoySpawn *) marine_fortress_buoys_stunt,
    (BuoySpawn *) drake_lake_buoys_stunt, (BuoySpawn *) port_blue_buoys_stunt,
    (BuoySpawn *) twilight_city_buoys_stunt, (BuoySpawn *) southern_island_buoys_stunt,
    (BuoySpawn *) glacier_coast_buoys_stunt, gRiderSelectionBuoys,
};
BuoySpawn *gBuoysReverse[10] = {
    gRiderSelectionBuoys, (BuoySpawn *) sunny_beach_buoys_reverse,
    (BuoySpawn *) sunset_bay_buoys_reverse, (BuoySpawn *) marine_fortress_buoys_reverse,
    (BuoySpawn *) drake_lake_buoys_reverse, (BuoySpawn *) port_blue_buoys_reverse,
    (BuoySpawn *) twilight_city_buoys_reverse, (BuoySpawn *) southern_island_buoys_reverse,
    (BuoySpawn *) glacier_coast_buoys_reverse, gRiderSelectionBuoys,
};
BuoySpawn *gAltBuoysReverse[10] = {
    NULL, NULL,
    NULL, (BuoySpawn *) marine_fortress_alt_buoys_reverse,
    NULL, (BuoySpawn *) port_blue_alt_buoys_reverse,
    (BuoySpawn *) twilight_city_alt_buoys_reverse, (BuoySpawn *) southern_island_alt_buoys_reverse,
    NULL, gRiderSelectionAltBuoys,
};
BuoySpawn *gAltBuoys2Reverse[10] = {
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, (BuoySpawn *) southern_island_alt_buoys_2_reverse,
    NULL, NULL,
};
BuoySpawn *gBuoysReverse2P[10] = {
    gRiderSelectionBuoys, (BuoySpawn *) sunny_beach_buoys_reverse,
    (BuoySpawn *) sunset_bay_2p_buoys_reverse, (BuoySpawn *) marine_fortress_buoys_reverse,
    (BuoySpawn *) drake_lake_buoys_reverse, (BuoySpawn *) port_blue_2p_buoys_reverse,
    (BuoySpawn *) twilight_city_buoys_reverse, (BuoySpawn *) southern_island_buoys_reverse,
    (BuoySpawn *) glacier_coast_buoys_reverse, gRiderSelectionBuoys,
};
BuoySpawn *gAltBuoysReverse2P[10] = {
    NULL, NULL,
    NULL, (BuoySpawn *) marine_fortress_alt_buoys_reverse,
    NULL, (BuoySpawn *) port_blue_2p_alt_buoys_reverse,
    (BuoySpawn *) twilight_city_alt_buoys_reverse, (BuoySpawn *) southern_island_alt_buoys_reverse,
    NULL, gRiderSelectionAltBuoys,
};
BuoySpawn *gAltBuoys2Reverse2P[10] = {
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, (BuoySpawn *) southern_island_alt_buoys_2_reverse,
    NULL, NULL,
};
ObjectSpawn *gRamps1P[10] = {
    (ObjectSpawn *) dolphin_park_ramps, (ObjectSpawn *) sunny_beach_ramps,
    (ObjectSpawn *) sunset_bay_ramps, (ObjectSpawn *) marine_fortress_ramps,
    (ObjectSpawn *) drake_lake_ramps, (ObjectSpawn *) port_blue_ramps,
    (ObjectSpawn *) twilight_city_ramps, (ObjectSpawn *) southern_island_ramps,
    (ObjectSpawn *) glacier_coast_ramps, gNoRamps,
};
ObjectSpawn *gRamps2P[10] = {
    gNoRamps, (ObjectSpawn *) sunny_beach_ramps,
    (ObjectSpawn *) sunset_bay_2p_ramps, (ObjectSpawn *) marine_fortress_ramps,
    (ObjectSpawn *) drake_lake_ramps, (ObjectSpawn *) port_blue_2p_ramps,
    (ObjectSpawn *) twilight_city_ramps, (ObjectSpawn *) southern_island_ramps,
    (ObjectSpawn *) glacier_coast_ramps, gNoRamps,
};
ObjectSpawn *gRampsRoundIntro[10] = {
    (ObjectSpawn *) dolphin_park_ramps_round_intro, (ObjectSpawn *) sunny_beach_ramps_round_intro,
    (ObjectSpawn *) sunset_bay_ramps_round_intro, (ObjectSpawn *) marine_fortress_ramps_round_intro,
    (ObjectSpawn *) drake_lake_ramps_round_intro, (ObjectSpawn *) port_blue_ramps_round_intro,
    (ObjectSpawn *) twilight_city_ramps_round_intro, (ObjectSpawn *) southern_island_ramps_round_intro,
    (ObjectSpawn *) glacier_coast_ramps_round_intro, gNoRamps,
};
ObjectSpawn *gRampsStunt[10] = {
    (ObjectSpawn *) dolphin_park_ramps_stunt, (ObjectSpawn *) sunny_beach_ramps_stunt,
    (ObjectSpawn *) sunset_bay_ramps_stunt, (ObjectSpawn *) marine_fortress_ramps_stunt,
    (ObjectSpawn *) drake_lake_ramps_stunt, (ObjectSpawn *) port_blue_ramps_stunt,
    (ObjectSpawn *) twilight_city_ramps_stunt, (ObjectSpawn *) southern_island_ramps_stunt,
    (ObjectSpawn *) glacier_coast_ramps_stunt, gNoRamps,
};
PointSpawn *gPoints1P[10] = {
    (PointSpawn *) dolphin_park_points, (PointSpawn *) sunny_beach_points,
    (PointSpawn *) sunset_bay_points, (PointSpawn *) marine_fortress_points,
    (PointSpawn *) drake_lake_points, (PointSpawn *) port_blue_points,
    (PointSpawn *) twilight_city_points, (PointSpawn *) southern_island_points,
    (PointSpawn *) glacier_coast_points, gNoPoints,
};
PointSpawn *gPoints2P[10] = {
    gNoPoints, (PointSpawn *) sunny_beach_points,
    (PointSpawn *) sunset_bay_2p_points, (PointSpawn *) marine_fortress_points,
    (PointSpawn *) drake_lake_points, (PointSpawn *) port_blue_2p_points,
    (PointSpawn *) twilight_city_points, (PointSpawn *) southern_island_points,
    (PointSpawn *) glacier_coast_points, gNoPoints,
};
PointSpawn *gPointsRoundIntro[10] = {
    (PointSpawn *) dolphin_park_points_round_intro, (PointSpawn *) sunny_beach_points_round_intro,
    (PointSpawn *) sunset_bay_points_round_intro, (PointSpawn *) marine_fortress_points_round_intro,
    (PointSpawn *) drake_lake_points_round_intro, (PointSpawn *) port_blue_points_round_intro,
    (PointSpawn *) twilight_city_points_round_intro, (PointSpawn *) southern_island_points_round_intro,
    (PointSpawn *) glacier_coast_points_round_intro, gNoPoints,
};
PointSpawn *gPointsStunt[10] = {
    (PointSpawn *) dolphin_park_points_stunt, (PointSpawn *) sunny_beach_points_stunt,
    (PointSpawn *) sunset_bay_points_stunt, (PointSpawn *) marine_fortress_points_stunt,
    (PointSpawn *) drake_lake_points_stunt, (PointSpawn *) port_blue_points_stunt,
    (PointSpawn *) twilight_city_points_stunt, (PointSpawn *) southern_island_points_stunt,
    (PointSpawn *) glacier_coast_points_stunt, gNoPoints,
};
PlaceXZ *gBoundaryPoints1P[10] = {
    (PlaceXZ *) dolphin_park_boundary_points, (PlaceXZ *) sunny_beach_boundary_points,
    (PlaceXZ *) sunset_bay_boundary_points, (PlaceXZ *) marine_fortress_boundary_points,
    (PlaceXZ *) drake_lake_boundary_points, (PlaceXZ *) port_blue_boundary_points,
    (PlaceXZ *) twilight_city_boundary_points, (PlaceXZ *) southern_island_boundary_points,
    (PlaceXZ *) glacier_coast_boundary_points, gNoBoundaryPoints,
};
PlaceXZ *gBoundaryPoints2P[10] = {
    gNoBoundaryPoints, (PlaceXZ *) sunny_beach_boundary_points,
    (PlaceXZ *) sunset_bay_2p_boundary_points, (PlaceXZ *) marine_fortress_boundary_points,
    (PlaceXZ *) drake_lake_boundary_points, (PlaceXZ *) port_blue_2p_boundary_points,
    (PlaceXZ *) twilight_city_boundary_points, (PlaceXZ *) southern_island_boundary_points,
    (PlaceXZ *) glacier_coast_boundary_points, gNoBoundaryPoints,
};
PointSpawn *gHiddenPoints1P[10] = {
    (PointSpawn *) dolphin_park_hidden_points, (PointSpawn *) sunny_beach_hidden_points,
    (PointSpawn *) sunset_bay_hidden_points, (PointSpawn *) marine_fortress_hidden_points,
    gNoHiddenPoints, gNoHiddenPoints,
    gNoHiddenPoints, (PointSpawn *) southern_island_hidden_points,
    (PointSpawn *) glacier_coast_hidden_points, gNoHiddenPoints,
};
PointSpawn *gHiddenPoints2P[10] = {
    gNoHiddenPoints, (PointSpawn *) sunny_beach_hidden_points,
    (PointSpawn *) sunset_bay_2p_hidden_points, (PointSpawn *) marine_fortress_hidden_points,
    gNoHiddenPoints, gNoHiddenPoints,
    gNoHiddenPoints, gNoHiddenPoints,
    (PointSpawn *) glacier_coast_hidden_points, gNoHiddenPoints,
};
ObjectSpawn *gObjects1P[10] = {
    (ObjectSpawn *) dolphin_park_objects, (ObjectSpawn *) sunny_beach_objects,
    (ObjectSpawn *) sunset_bay_objects, (ObjectSpawn *) marine_fortress_objects,
    (ObjectSpawn *) drake_lake_objects, (ObjectSpawn *) port_blue_objects,
    (ObjectSpawn *) twilight_city_objects, (ObjectSpawn *) southern_island_objects,
    (ObjectSpawn *) glacier_coast_objects, (ObjectSpawn *) gNoObjects,
};
ObjectSpawn *gObjects2P[10] = {
    (ObjectSpawn *) gNoObjects, (ObjectSpawn *) sunny_beach_objects,
    (ObjectSpawn *) sunset_bay_2p_objects, (ObjectSpawn *) marine_fortress_objects,
    (ObjectSpawn *) drake_lake_objects, (ObjectSpawn *) port_blue_2p_objects,
    (ObjectSpawn *) twilight_city_objects, (ObjectSpawn *) southern_island_objects,
    (ObjectSpawn *) glacier_coast_objects, (ObjectSpawn *) gNoObjects,
};
RingSpawn *gRings[10] = {
    (RingSpawn *) dolphin_park_rings, (RingSpawn *) sunny_beach_rings,
    (RingSpawn *) sunset_bay_rings, (RingSpawn *) marine_fortress_rings,
    (RingSpawn *) drake_lake_rings, (RingSpawn *) port_blue_rings,
    (RingSpawn *) twilight_city_rings, (RingSpawn *) southern_island_rings,
    (RingSpawn *) glacier_coast_rings, (RingSpawn *) gNoRings,
};
WaveLineSpawn *gWaveLineLists[10] = {
    gSwellsDolphinPark, gSwellsSunnyBeach, gSwellsSunsetBay, gSwellsMarineFortress,
    gSwellsDrakeLake, gSwellsPortBlue, gSwellsTwilightCity, gSwellsSouthernIsland,
    gSwellsGlacierCoast, gNoWaveLines,
};
WaveTrainSpawn *gWaveTrainLists[10] = {
    gTrainsDolphinPark, gTrainsSunnyBeach, gTrainsSunsetBay, gTrainsMarineFortress,
    gTrainsDrakeLake, gTrainsPortBlue, gTrainsTwilightCity, gTrainsSouthernIsland,
    gTrainsGlacierCoast, gNoWaveTrains,
};
WaveLineSpawn *gWaveLineListsRoundIntro[10] = {
    gRoundIntroSwellsDolphinPark, gRoundIntroSwellsSunnyBeach, gRoundIntroSwellsSunsetBay, gRoundIntroSwellsMarineFortress,
    gRoundIntroSwellsDrakeLake, gRoundIntroSwellsPortBlue, gRoundIntroSwellsTwilightCity, gRoundIntroSwellsSouthernIsland,
    gRoundIntroSwellsGlacierCoast, gNoWaveLines,
};
WaveTrainSpawn *gWaveTrainListsRoundIntro[10] = {
    gRoundIntroTrainsDolphinPark, gRoundIntroTrainsSunnyBeach, gRoundIntroTrainsSunsetBay, gRoundIntroTrainsMarineFortress,
    gRoundIntroTrainsDrakeLake, gRoundIntroTrainsPortBlue, gRoundIntroTrainsTwilightCity, gRoundIntroTrainsSouthernIsland,
    gRoundIntroTrainsGlacierCoast, gNoWaveTrains,
};
WaveLineSpawn *gWaveLineListsStunt[10] = {
    gStuntSwellsDolphinPark, gStuntSwellsSunnyBeach, gStuntSwellsSunsetBay, gStuntSwellsMarineFortress,
    gStuntSwellsDrakeLake, gStuntSwellsPortBlue, gStuntSwellsTwilightCity, gStuntSwellsSouthernIsland,
    gStuntSwellsGlacierCoast, gNoWaveLines,
};
WaveTrainSpawn *gWaveTrainListsStunt[10] = {
    gStuntWavesDolphinPark, gStuntWavesSunnyBeach, gStuntWavesSunsetBay, gStuntWavesMarineFortress,
    gStuntWavesDrakeLake, gStuntWavesPortBlue, gStuntWavesTwilightCity, gStuntWavesSouthernIsland,
    gStuntWavesGlacierCoast, gNoWaveTrains,
};
WallGridInfo *gWallGridInfos1P[12] = {
    (WallGridInfo *) dolphin_park_wall_grid_infos, (WallGridInfo *) sunny_beach_wall_grid_infos,
    (WallGridInfo *) sunset_bay_wall_grid_infos, (WallGridInfo *) marine_fortress_wall_grid_infos,
    (WallGridInfo *) drake_lake_wall_grid_infos, (WallGridInfo *) port_blue_wall_grid_infos,
    (WallGridInfo *) twilight_city_wall_grid_infos, (WallGridInfo *) southern_island_wall_grid_infos,
    (WallGridInfo *) glacier_coast_wall_grid_infos, &gNoWallGridInfo,
    &gNoWallGridInfo, &gNoWallGridInfo,
};
s32 gWalls1P[12] = {
    (s32) dolphin_park_walls, (s32) sunny_beach_walls, (s32) sunset_bay_walls, (s32) marine_fortress_walls,
    (s32) drake_lake_walls, (s32) port_blue_walls, (s32) twilight_city_walls, (s32) southern_island_walls,
    (s32) glacier_coast_walls, (s32) gNoWalls, (s32) gNoWalls, (s32) gNoWalls,
};
s32 gWallLists1P[12] = {
    (s32) dolphin_park_wall_lists, (s32) sunny_beach_wall_lists, (s32) sunset_bay_wall_lists, (s32) marine_fortress_wall_lists,
    (s32) drake_lake_wall_lists, (s32) port_blue_wall_lists, (s32) twilight_city_wall_lists, (s32) southern_island_wall_lists,
    (s32) glacier_coast_wall_lists, (s32) &gNoWallLists, (s32) &gNoWallLists, (s32) &gNoWallLists,
};
s32 gWallCells1P[12] = {
    (s32) dolphin_park_wall_cells, (s32) sunny_beach_wall_cells, (s32) sunset_bay_wall_cells, (s32) marine_fortress_wall_cells,
    (s32) drake_lake_wall_cells, (s32) port_blue_wall_cells, (s32) twilight_city_wall_cells, (s32) southern_island_wall_cells,
    (s32) glacier_coast_wall_cells, (s32) &gNoWallCells, (s32) &gNoWallCells, (s32) &gNoWallCells,
};
WallGridInfo *gWallGridInfos2P[12] = {
    &gNoWallGridInfo, (WallGridInfo *) sunny_beach_wall_grid_infos,
    (WallGridInfo *) sunset_bay_2p_wall_grid_infos, (WallGridInfo *) marine_fortress_wall_grid_infos,
    (WallGridInfo *) drake_lake_wall_grid_infos, (WallGridInfo *) port_blue_2p_wall_grid_infos,
    (WallGridInfo *) twilight_city_wall_grid_infos, (WallGridInfo *) southern_island_wall_grid_infos,
    (WallGridInfo *) glacier_coast_wall_grid_infos, &gNoWallGridInfo,
    &gNoWallGridInfo, &gNoWallGridInfo,
};
s32 gWalls2P[12] = {
    (s32) gNoWalls, (s32) sunny_beach_walls, (s32) sunset_bay_2p_walls, (s32) marine_fortress_walls,
    (s32) drake_lake_walls, (s32) port_blue_2p_walls, (s32) twilight_city_walls, (s32) southern_island_walls,
    (s32) glacier_coast_walls, (s32) gNoWalls, (s32) gNoWalls, (s32) gNoWalls,
};
s32 gWallLists2P[12] = {
    (s32) &gNoWallLists, (s32) sunny_beach_wall_lists, (s32) sunset_bay_2p_wall_lists, (s32) marine_fortress_wall_lists,
    (s32) drake_lake_wall_lists, (s32) port_blue_2p_wall_lists, (s32) twilight_city_wall_lists, (s32) southern_island_wall_lists,
    (s32) glacier_coast_wall_lists, (s32) &gNoWallLists, (s32) &gNoWallLists, (s32) &gNoWallLists,
};
s32 gWallCells2P[12] = {
    (s32) &gNoWallCells, (s32) sunny_beach_wall_cells, (s32) sunset_bay_2p_wall_cells, (s32) marine_fortress_wall_cells,
    (s32) drake_lake_wall_cells, (s32) port_blue_2p_wall_cells, (s32) twilight_city_wall_cells, (s32) southern_island_wall_cells,
    (s32) glacier_coast_wall_cells, (s32) &gNoWallCells, (s32) &gNoWallCells, (s32) &gNoWallCells,
};
TriangleGridInfo *gTriangleGridInfos1P[12] = {
    (TriangleGridInfo *) dolphin_park_triangle_grid_infos, (TriangleGridInfo *) sunny_beach_triangle_grid_infos,
    (TriangleGridInfo *) sunset_bay_triangle_grid_infos, (TriangleGridInfo *) marine_fortress_triangle_grid_infos,
    (TriangleGridInfo *) drake_lake_triangle_grid_infos, (TriangleGridInfo *) port_blue_triangle_grid_infos,
    (TriangleGridInfo *) twilight_city_triangle_grid_infos, (TriangleGridInfo *) southern_island_triangle_grid_infos,
    (TriangleGridInfo *) glacier_coast_triangle_grid_infos, &gNoTriangleGridInfo,
    &gNoTriangleGridInfo, &gNoTriangleGridInfo,
};
s32 gTriangles1P[12] = {
    (s32) dolphin_park_triangles, (s32) sunny_beach_triangles, (s32) sunset_bay_triangles, (s32) marine_fortress_triangles,
    (s32) drake_lake_triangles, (s32) port_blue_triangles, (s32) twilight_city_triangles, (s32) southern_island_triangles,
    (s32) glacier_coast_triangles, (s32) gNoTriangles, (s32) gNoTriangles, (s32) gNoTriangles,
};
s32 gTriangleLists1P[12] = {
    (s32) dolphin_park_triangle_lists, (s32) sunny_beach_triangle_lists, (s32) sunset_bay_triangle_lists, (s32) marine_fortress_triangle_lists,
    (s32) drake_lake_triangle_lists, (s32) port_blue_triangle_lists, (s32) twilight_city_triangle_lists, (s32) southern_island_triangle_lists,
    (s32) glacier_coast_triangle_lists, (s32) &gNoTriangleLists, (s32) &gNoTriangleLists, (s32) &gNoTriangleLists,
};
s32 gTriangleCells1P[12] = {
    (s32) dolphin_park_triangle_cells, (s32) sunny_beach_triangle_cells, (s32) sunset_bay_triangle_cells, (s32) marine_fortress_triangle_cells,
    (s32) drake_lake_triangle_cells, (s32) port_blue_triangle_cells, (s32) twilight_city_triangle_cells, (s32) southern_island_triangle_cells,
    (s32) glacier_coast_triangle_cells, (s32) &gNoTriangleCells, (s32) &gNoTriangleCells, (s32) &gNoTriangleCells,
};
TriangleGridInfo *gTriangleGridInfos2P[12] = {
    &gNoTriangleGridInfo, (TriangleGridInfo *) sunny_beach_triangle_grid_infos,
    (TriangleGridInfo *) sunset_bay_2p_triangle_grid_infos, (TriangleGridInfo *) marine_fortress_triangle_grid_infos,
    (TriangleGridInfo *) drake_lake_triangle_grid_infos, (TriangleGridInfo *) port_blue_2p_triangle_grid_infos,
    (TriangleGridInfo *) twilight_city_triangle_grid_infos, (TriangleGridInfo *) southern_island_triangle_grid_infos,
    (TriangleGridInfo *) glacier_coast_triangle_grid_infos, &gNoTriangleGridInfo,
    &gNoTriangleGridInfo, &gNoTriangleGridInfo,
};
s32 gTriangles2P[12] = {
    (s32) gNoTriangles, (s32) sunny_beach_triangles, (s32) sunset_bay_2p_triangles, (s32) marine_fortress_triangles,
    (s32) drake_lake_triangles, (s32) port_blue_2p_triangles, (s32) twilight_city_triangles, (s32) southern_island_triangles,
    (s32) glacier_coast_triangles, (s32) gNoTriangles, (s32) gNoTriangles, (s32) gNoTriangles,
};
s32 gTriangleLists2P[12] = {
    (s32) &gNoTriangleLists, (s32) sunny_beach_triangle_lists, (s32) sunset_bay_2p_triangle_lists, (s32) marine_fortress_triangle_lists,
    (s32) drake_lake_triangle_lists, (s32) port_blue_2p_triangle_lists, (s32) twilight_city_triangle_lists, (s32) southern_island_triangle_lists,
    (s32) glacier_coast_triangle_lists, (s32) &gNoTriangleLists, (s32) &gNoTriangleLists, (s32) &gNoTriangleLists,
};
s32 gTriangleCells2P[12] = {
    (s32) &gNoTriangleCells, (s32) sunny_beach_triangle_cells, (s32) sunset_bay_2p_triangle_cells, (s32) marine_fortress_triangle_cells,
    (s32) drake_lake_triangle_cells, (s32) port_blue_2p_triangle_cells, (s32) twilight_city_triangle_cells, (s32) southern_island_triangle_cells,
    (s32) glacier_coast_triangle_cells, (s32) &gNoTriangleCells, (s32) &gNoTriangleCells, (s32) &gNoTriangleCells,
};

/* pictures of the spectators, by CourseObj.variant */
void *gSpectatorListsDolphinPark[12] = {
    (void *) 0x0D02B700, (void *) 0x0D02B810, (void *) 0x0D02B898, (void *) 0x0D02B920,
    (void *) 0x0D02B9A8, (void *) 0x0D02B788, (void *) 0x0D02BA30, (void *) 0x0D02BAB8,
    (void *) 0x0D02BB40, (void *) 0x0D02BBC8, (void *) 0x0D02BC50, (void *) 0x0D02BCD8,
};
void *gSpectatorLists[9] = {
    (void *) 0x0D015AC0, (void *) 0x0D015B48, (void *) 0x0D015BD0, (void *) 0x0D015C58,
    (void *) 0x0D015CE0, (void *) 0x0D015D68, (void *) 0x0D015DF0, (void *) 0x0D015E78,
    (void *) 0x0D015F00,
};

/* The collision boxes of the models, the ramps first, then the fixed boxes of four courses. Course_InitObjects
   puts them into gCollisionBoxes. */
CollisionBox gRampBoxes[6] = {
    { { -750.0f, 2.0f, 1.0f }, { 0.0f, 0.948683f, 0.316228f }, { 0.0f, 0.316228f, -0.948683f }, { -1.0f, 0.0f, 0.0f },
      234.00854f, 316.22775f, 1500.0f, 1 },
    { { -750.0f, -127.0f, -737.0f }, { 0.0f, 0.589537f, -0.807742f }, { 0.0f, -0.809524f, -0.587087f }, { -1.0f, 0.0f, 0.0f },
      261.22214f, 274.2353f, 1500.0f, 1 },
    { { -750.0f, 93.0f, -575.0f }, { 0.0f, -0.143429f, -0.989661f }, { 0.0f, 0.990188f, -0.139744f }, { -1.0f, 0.0f, 0.0f },
      69.72087f, 250.45758f, 1500.0f, 1 },
    { { 750.0f, 105.0f, -507.0f }, { 0.0f, 0.491013f, -0.871152f }, { 0.0f, 0.872437f, 0.488726f }, { 1.0f, 0.0f, 0.0f },
      189.40433f, 247.5823f, 1500.0f, 1 },
    { { 750.0f, 0.0f, -189.0f }, { 0.0f, 0.970628f, 0.240583f }, { 0.0f, -0.244452f, 0.969661f }, { 1.0f, 0.0f, 0.0f },
      241.0809f, 245.44653f, 1500.0f, 1 },
    { { -750.0f, 30.0f, -307.0f }, { 0.0f, 0.995285f, 0.096998f }, { 0.0f, 0.097257f, -0.995259f }, { -1.0f, 0.0f, 0.0f },
      237.11812f, 308.4623f, 1500.0f, 1 },
};
CollisionBox gRampBoxesDolphinPark[6] = {
    { { -500.0f, 30.0f, -160.0f }, { 0.0f, 0.969552f, -0.244887f }, { 0.0f, 0.241352f, 0.970438f }, { -1.0f, 0.0f, 0.0f },
      200.09248f, 397.75873f, 1000.0f, 1 },
    { { 500.0f, -15.0f, -249.0f }, { 0.0f, 0.895425f, -0.445211f }, { 0.0f, -0.449104f, -0.89348f }, { 1.0f, 0.0f, 0.0f },
      199.90498f, 211.5325f, 1000.0f, 1 },
    { { 500.0f, 88.0f, 0.0f }, { 0.0f, 0.164399f, 0.986394f }, { 0.0f, 0.986258f, -0.165211f }, { 1.0f, 0.0f, 0.0f },
      60.827625f, 199.74484f, 1000.0f, 1 },
    { { 500.0f, 88.0f, 0.0f }, { 0.0f, 0.164399f, -0.986394f }, { 0.0f, 0.986258f, 0.165211f }, { 1.0f, 0.0f, 0.0f },
      60.827625f, 199.74484f, 1000.0f, 1 },
    { { 500.0f, 80.0f, 60.0f }, { 0.0f, 0.895425f, 0.445211f }, { 0.0f, 0.449104f, -0.89348f }, { 1.0f, 0.0f, 0.0f },
      199.90498f, 211.5325f, 1000.0f, 1 },
    { { 500.0f, 30.0f, 160.0f }, { 0.0f, 0.969552f, 0.244887f }, { 0.0f, 0.241352f, -0.970438f }, { 1.0f, 0.0f, 0.0f },
      200.09248f, 397.75873f, 1000.0f, 1 },
};
CollisionBox gRampBoxesDrakeLake[5] = {
    { { -150.0f, -34.0f, -345.0f }, { 0.0f, -0.809104f, -0.587665f }, { 0.0f, 0.590642f, -0.806934f }, { -1.0f, 0.0f, 0.0f },
      117.0f, 120.0f, 300.0f, 1 },
    { { 150.0f, 71.0f, -207.0f }, { 0.0f, 0.143429f, 0.989661f }, { 0.0f, 0.988753f, -0.149559f }, { 1.0f, 0.0f, 0.0f },
      70.0f, 120.0f, 300.0f, 1 },
    { { -150.0f, -34.0f, -265.0f }, { 0.0f, 0.487068f, -0.873364f }, { 0.0f, -0.875334f, -0.483518f }, { -1.0f, 0.0f, 0.0f },
      119.0f, 120.0f, 300.0f, 1 },
    { { -150.0f, -85.0f, -179.0f }, { 0.0f, -0.970628f, -0.240583f }, { 0.0f, 0.238328f, -0.971185f }, { -1.0f, 0.0f, 0.0f },
      121.0f, 168.0f, 300.0f, 1 },
    { { -150.0f, -192.0f, 686.0f }, { 0.0f, -0.994954f, -0.100332f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -0.097418f, 0.995244f },
      120.0f, 300.0f, 760.0f, 1 },
};
CollisionBox gRampBoxesPortBlueExpert[5] = {
    { { -750.0f, -24.0f, -645.0f }, { 0.0f, -0.809104f, -0.587665f }, { 0.0f, 0.590642f, -0.806934f }, { -1.0f, 0.0f, 0.0f },
      117.413795f, 120.20815f, 1500.0f, 1 },
    { { -750.0f, 81.0f, -507.0f }, { 0.0f, 0.143429f, 0.989661f }, { 0.0f, 0.988753f, -0.149559f }, { -1.0f, 0.0f, 0.0f },
      69.72087f, 120.353645f, 1500.0f, 1 },
    { { 750.0f, -82.0f, -461.0f }, { 0.0f, -0.869783f, -0.493435f }, { 0.0f, -0.486343f, 0.873768f }, { 1.0f, 0.0f, 0.0f },
      119.57006f, 121.313644f, 1500.0f, 1 },
    { { -750.0f, -75.0f, -479.0f }, { 0.0f, -0.970628f, -0.240583f }, { 0.0f, 0.238328f, -0.971185f }, { -1.0f, 0.0f, 0.0f },
      120.54045f, 167.83623f, 1500.0f, 1 },
    { { 750.0f, -63.0f, 398.0f }, { 0.0f, 0.994954f, 0.100332f }, { 0.0f, -0.097418f, 0.995244f }, { 1.0f, 0.0f, 0.0f },
      119.60351f, 759.61304f, 1500.0f, 1 },
};
CollisionBox gRampBoxesPortBlueHard[5] = {
    { { -500.0f, -24.0f, -645.0f }, { 0.0f, -0.809104f, -0.587665f }, { 0.0f, 0.590642f, -0.806934f }, { -1.0f, 0.0f, 0.0f },
      117.413795f, 120.20815f, 1000.0f, 1 },
    { { -500.0f, 71.0f, -576.0f }, { 0.0f, -0.143429f, -0.989661f }, { 0.0f, 0.989949f, -0.141421f }, { -1.0f, 0.0f, 0.0f },
      69.72087f, 120.20815f, 1000.0f, 1 },
    { { -500.0f, -23.0f, -567.0f }, { 0.0f, -0.871797f, -0.489867f }, { 0.0f, 0.486343f, -0.873768f }, { -1.0f, 0.0f, 0.0f },
      120.44086f, 121.313644f, 1000.0f, 1 },
    { { -500.0f, -75.0f, -479.0f }, { 0.0f, -0.970628f, -0.240583f }, { 0.0f, 0.238328f, -0.971185f }, { -1.0f, 0.0f, 0.0f },
      120.54045f, 167.83623f, 1000.0f, 1 },
    { { -500.0f, -182.0f, 386.0f }, { 0.0f, -0.994954f, -0.100332f }, { 0.0f, -0.097418f, 0.995244f }, { -1.0f, 0.0f, 0.0f },
      119.60351f, 759.61304f, 1000.0f, 1 },
};
CollisionBox gRampBoxesPortBlueNormal[5] = {
    { { -250.0f, -24.0f, -645.0f }, { 0.0f, -0.809104f, -0.587665f }, { 0.0f, 0.590642f, -0.806934f }, { -1.0f, 0.0f, 0.0f },
      117.413795f, 120.20815f, 500.0f, 1 },
    { { -250.0f, 71.0f, -576.0f }, { 0.0f, -0.143429f, -0.989661f }, { 0.0f, 0.989949f, -0.141421f }, { -1.0f, 0.0f, 0.0f },
      69.72087f, 120.20815f, 500.0f, 1 },
    { { -250.0f, -23.0f, -567.0f }, { 0.0f, -0.871797f, -0.489867f }, { 0.0f, 0.486343f, -0.873768f }, { -1.0f, 0.0f, 0.0f },
      120.44086f, 121.313644f, 500.0f, 1 },
    { { -250.0f, -75.0f, -479.0f }, { 0.0f, -0.970628f, -0.240583f }, { 0.0f, 0.238328f, -0.971185f }, { -1.0f, 0.0f, 0.0f },
      120.54045f, 167.83623f, 500.0f, 1 },
    { { -250.0f, -182.0f, 386.0f }, { 0.0f, -0.994954f, -0.100332f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -0.097418f, 0.995244f },
      119.60351f, 500.0f, 759.61304f, 1 },
};
CollisionBox gRampBoxesTwilightCityNarrow[1] = {
    { { 100.0f, 150.0f, -305.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.940887f, 0.338719f }, { 0.0f, 0.336336f, -0.941742f },
      200.0f, 266.0f, 743.0f, 1 },
};
CollisionBox gRampBoxesTwilightCityWide[1] = {
    { { 200.0f, -350.0f, 305.0f }, { 0.0f, -0.940887f, -0.338719f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, -0.336336f, 0.941742f },
      266.0f, 400.0f, 743.0f, 1 },
};
CollisionBox gRampBoxesSouthernIsland[3] = {
    { { 150.0f, -50.0f, 115.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
      200.0f, 300.0f, 474.0f, 1 },
    { { -150.0f, 100.0f, -305.0f }, { 0.0f, 0.940887f, 0.338719f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.336336f, -0.941742f },
      159.0f, 300.0f, 446.0f, 1 },
    { { 150.0f, -50.0f, 115.0f }, { 0.0f, 1.0f, 0.0f }, { 0.707107f, 0.0f, 0.707107f }, { 0.707107f, 0.0f, -0.707107f },
      200.0f, 212.0f, 212.0f, 1 },
};
CollisionBox gFortressGateBoxes[1] = {
    { { 300.0f, 0.0f, -25.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f },
      50.0f, 220.0f, 600.0f, 0 },
};
CollisionBox gPlankBoxes[1] = {
    { { -77.0f, -33.0f, -16.0f }, { 0.0f, -1.0f, 0.0f }, { -0.50262f, 0.0f, 0.864507f }, { -0.864507f, 0.0f, -0.50262f },
      36.0f, 50.0f, 149.0f, 0 },
};
CollisionBox gCrateBoxes[1] = {
    { { -74.0f, -3.0f, 4.0f }, { -0.362768f, 0.866611f, 0.342614f }, { -0.413737f, -0.485071f, 0.770407f }, { -0.840908f, -0.133213f, -0.524527f },
      50.0f, 70.0f, 120.0f, 0 },
};
CollisionBox gFixedBoxesPortBlueExpert[2] = {
    { { 1400.0f, -100.0f, 450.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, -1.0f },
      200.0f, 650.0f, 700.0f, 0 },
    { { -950.0f, 550.0f, -4750.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f },
      200.0f, 600.0f, 650.0f, 0 },
};
CollisionBox gFixedBoxesPortBlueNormal[2] = {
    { { 1400.0f, -100.0f, -100.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f },
      50.0f, 350.0f, 700.0f, 0 },
    { { -950.0f, -100.0f, -4500.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, -1.0f },
      50.0f, 350.0f, 600.0f, 0 },
};
CollisionBox gFixedBoxesSunsetBay[2] = {
    { { -1985.0f, 116.0f, 592.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 0.0f },
      26.0f, 200.0f, 1640.0f, 0 },
    { { -3645.0f, 116.0f, -2408.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 0.0f },
      26.0f, 200.0f, 1640.0f, 0 },
};
CollisionBox gFixedBoxesTwilightCity[4] = {
    { { 1637.0f, 67.0f, -7400.0f }, { 0.707107f, -0.707107f, 0.0f }, { 0.697078f, 0.716995f, 0.0f }, { 0.0f, 0.0f, 1.0f },
      49.497475f, 50.20956f, 1000.0f, 0 },
    { { 1600.0f, 100.0f, -7400.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
      200.0f, 200.0f, 1000.0f, 0 },
    { { 400.0f, 72.0f, -1032.0f }, { 0.0f, -0.707107f, -0.707107f }, { 0.0f, 0.707107f, -0.707107f }, { 1.0f, 0.0f, 0.0f },
      42.426407f, 42.426407f, 900.0f, 0 },
    { { 400.0f, 100.0f, -1000.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f },
      100.0f, 120.0f, 900.0f, 0 },
};
CollisionBox gFixedBoxesSouthernIsland[32] = {
    { { 759.0f, -50.0f, -5541.0f }, { 0.238843f, 0.9428f, -0.232557f }, { -0.707107f, 0.0f, -0.707107f }, { -0.665916f, 0.336321f, 0.665916f },
      159.1006f, 299.81326f, 446.00223f, 1 },
    { { -2600.0f, -20.0f, 1415.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f },
      30.0f, 100.0f, 200.0f, 0 },
    { { -1800.0f, -20.0f, 1385.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f },
      30.0f, 100.0f, 200.0f, 0 },
    { { -2000.0f, -20.0f, 1985.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f },
      30.0f, 100.0f, 200.0f, 0 },
    { { -1400.0f, -120.0f, 1985.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f },
      30.0f, 100.0f, 200.0f, 0 },
    { { 1500.0f, 50.0f, 5050.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f },
      100.0f, 300.0f, 850.0f, 0 },
    { { 4470.0f, -150.0f, 980.0f }, { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f },
      40.0f, 60.0f, 420.0f, 0 },
    { { 3470.0f, 270.0f, 980.0f }, { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
      40.0f, 60.0f, 370.0f, 0 },
    { { 300.0f, -417.0f, -5339.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, -0.154968f, -0.98792f }, { 0.0f, -0.986466f, 0.163963f },
      25.0f, 51.62364f, 372.03494f, 0 },
    { { 175.0f, -700.0f, -5250.0f }, { -0.707107f, 0.0f, 0.707107f }, { -0.707107f, 0.0f, -0.707107f }, { 0.0f, -1.0f, 0.0f },
      141.42136f, 149.90663f, 650.0f, 0 },
    { { 400.0f, -700.0f, -5250.0f }, { 0.707107f, 0.0f, 0.707107f }, { 0.707107f, 0.0f, -0.707107f }, { 0.0f, -1.0f, 0.0f },
      141.42136f, 149.90663f, 650.0f, 0 },
    { { 450.0f, -700.0f, -5150.0f }, { 0.447214f, 0.0f, 0.894427f }, { 0.894427f, 0.0f, -0.447214f }, { 0.0f, -1.0f, 0.0f },
      111.8034f, 149.81656f, 650.0f, 0 },
    { { 125.0f, -700.0f, -5150.0f }, { -0.447214f, 0.0f, 0.894427f }, { -0.894427f, 0.0f, -0.447214f }, { 0.0f, -1.0f, 0.0f },
      111.8034f, 149.81656f, 650.0f, 0 },
    { { 125.0f, -700.0f, -4550.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, -1.0f, 0.0f },
      325.0f, 600.0f, 650.0f, 0 },
    { { -630.0f, 50.0f, 5050.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 0.0f },
      75.0f, 100.0f, 2130.0f, 0 },
    { { -100.0f, -25.0f, 5450.0f }, { 0.0f, -1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
      105.0f, 300.0f, 450.0f, 0 },
    { { -980.0f, -25.0f, 5150.0f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 0.0f },
      105.0f, 300.0f, 400.0f, 0 },
    { { -3450.0f, 42.0f, -1772.0f }, { 0.0f, -0.143429f, -0.989661f }, { 0.0f, 0.989444f, -0.144919f }, { 1.0f, 0.0f, 0.0f },
      69.72087f, 200.11247f, 700.0f, 0 },
    { { -4150.0f, 42.0f, -1772.0f }, { 0.0f, 0.351123f, 0.936329f }, { 0.0f, 0.937146f, -0.348937f }, { -1.0f, 0.0f, 0.0f },
      111.07205f, 200.60907f, 700.0f, 0 },
    { { -3450.0f, 52.0f, -1703.0f }, { 0.0f, 0.348187f, -0.937425f }, { 0.0f, 0.938769f, 0.344548f }, { 1.0f, 0.0f, 0.0f },
      112.00893f, 200.26233f, 700.0f, 0 },
    { { -3350.0f, 22.0f, 1154.0f }, { 0.0f, 0.993884f, 0.110432f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.109409f, -0.993997f },
      199.21848f, 700.0f, 859.1577f, 0 },
    { { -3450.0f, 22.0f, -1646.0f }, { 0.0f, 0.993884f, 0.110432f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.109409f, -0.993997f },
      199.21848f, 700.0f, 859.1577f, 0 },
    { { -4050.0f, -262.0f, -684.0f }, { 0.0f, -0.998187f, 0.060192f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -0.055307f, -0.998469f },
      199.36148f, 700.0f, 1699.6014f, 0 },
    { { -4150.0f, 31.0f, -1798.0f }, { 0.0f, 0.998476f, -0.055192f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.055275f, 0.998471f },
      199.30379f, 700.0f, 1700.5999f, 0 },
    { { -4050.0f, 42.0f, 1028.0f }, { 0.0f, 0.351123f, 0.936329f }, { 0.0f, 0.937146f, -0.348937f }, { -1.0f, 0.0f, 0.0f },
      111.07205f, 200.60907f, 700.0f, 0 },
    { { -4450.0f, 23.0f, -256.0f }, { 0.0f, 0.994423f, 0.105469f }, { -0.999999f, -0.001176f, -0.001176f }, { 0.0f, 0.109409f, -0.993997f },
      199.11052f, 850.00116f, 859.1577f, 0 },
    { { -4450.0f, 14.0f, -208.0f }, { 0.0f, -0.351123f, 0.936329f }, { 0.0f, 0.938769f, 0.344548f }, { -0.999999f, 0.0f, -0.001176f },
      111.07205f, 200.26233f, 850.0006f, 0 },
    { { -4450.0f, 43.0f, -381.0f }, { 0.0f, -0.143429f, -0.989661f }, { 0.0f, 0.990149f, -0.140021f }, { -1.0f, 0.0f, 0.0f },
      69.72087f, 199.97f, 850.0f, 0 },
    { { -4450.0f, 43.0f, -381.0f }, { 0.0f, 0.348187f, 0.937425f }, { 0.0f, 0.938769f, -0.344548f }, { -1.0f, 0.0f, 0.0f },
      112.00893f, 200.26233f, 850.0f, 0 },
    { { -4450.0f, 32.0f, -408.0f }, { 0.0f, 0.998491f, -0.054917f }, { -0.999999f, 0.0f, -0.001176f }, { 0.0f, 0.055307f, 0.998469f },
      200.30228f, 850.0006f, 1699.6014f, 0 },
    { { -4050.0f, 42.0f, 1028.0f }, { 0.0f, -0.143429f, -0.989661f }, { 0.0f, 0.989444f, -0.144919f }, { -1.0f, 0.0f, 0.0f },
      69.72087f, 200.11247f, 700.0f, 0 },
    { { -3350.0f, 52.0f, 1097.0f }, { 0.0f, 0.348187f, -0.937425f }, { 0.0f, 0.938769f, 0.344548f }, { 1.0f, 0.0f, 0.0f },
      112.00893f, 200.26233f, 700.0f, 0 },
};

s32 gCourseID = 0; /* number of the course */
s32 gMaxMisses = 5; /* how many buoys a rider may miss */
s32 gNoLapLimit = 0;
s32 gRaceClockStopped = 1;
f32 gGateLeeways[12] = { 
    256.0f, 256.0f, 1200.0f, 256.0f, 256.0f, 256.0f,
    512.0f, 1300.0f, 512.0f, 256.0f, 256.0f, 256.0f,
};
S_801C1FF0 gFirstTimeRecord = { 599999, 0, 0, 0, "INI" }; /* first entry of the time tables */
S_801C26E8 gFirstPointsRecord = { 0, 0, 0, "INI" };         /* the same for the points */
f32 gDrakeLakeRoughSpots[6][2] = {
    { -2130.0f, -3130.0f },
    { -60.0f, -2380.0f },
    { 10.0f, -3940.0f },
    { -3980.0f, 620.0f },
    { -4610.0f, 1620.0f },
    { -4690.0f, -490.0f },
};
Rect gTunnelAreaPortBlue = { -1000.0f, 2600.0f, -5450.0f, 1500.0f };
Rect gTunnelAreaTwilightCity = { -300.0f, 300.0f, 700.0f, 4400.0f };
s32 gRecordsNeedInit = 1;
s32 gForcedGridPlace = 0;
s32 D_800D822C = 11; /* nothing reads this one and the four after it */
s32 D_800D8230 = 99;
s32 D_800D8234 = 4;
s32 D_800D8238 = 0;
s32 D_800D823C = 0;
s32 gSkipCourseLists = 0; /* not 0: Course_Load keeps the buoys and objects as they are */
s32 D_800D8244 = 0; /* nothing reads it */
s32 gForceRoundIntroLists = 0; /* nothing sets this one and the four after it */
s32 gForceStuntLists = 0;
s32 gForceReverseLists = 0;
s32 gForceDifficulty = 0;
s32 gForcedDifficulty = 0;
s32 D_800D825C = 1; /* nothing reads it */

/* Look up everything that belongs to the course: display lists, collision grids, waves, areas, and the lists of
   buoys, points and objects, which depend on the mode, the difficulty (gDifficulty), the number of players and
   the direction of the race. gBuoys takes the first list of buoys and gAltBuoys and gAltBuoys2 the other two,
   which are kept only if they have as many buoys as the first (Dolphin Park aside). list counts the three
   lists of buoys; before that it holds the bit of the difficulty. value is the translated type or use of a
   buoy or point, or the difficulty. */
void Course_Load(void) {
    s32 list;
    s32 count;
    s32 k;
    s32 mask;
    s32 type;
    s32 value;
    WallGridInfo *wallGrid;
    TriangleGridInfo *triangleGrid;
    WaveLineSpawn *lineSpawns;
    WaveTrainSpawn *trainSpawns;
    PlaceXZ *startPlace;
    CourseObj *object;
    BuoySpawn *buoySpawns;
    BuoySpawn *altSpawns;
    BuoySpawn *altSpawns2;
    BuoySpawn *spawns;
    ObjectSpawn *rampSpawns;
    RingSpawn *ringSpawns;
    PointSpawn *pointSpawns;
    PlaceXZ *boundarySpawns;
    PointSpawn *hiddenSpawns;
    ObjectSpawn *objectSpawns;
    s32 angle;
    s32 kind;
    s32 trainCount;
    s32 pad1;
    s32 pad2;
    Buoy *nodes;

    if (gScreen == 0x15) {
        gLitList = (s32) course_ceremony_dl_1AD10;
        gLitCutoutList = (s32) course_ceremony_dl_19AC8;
        gUnlitList = 0;
        gUnlitCutoutList = 0;
        gNoFogList = 0;
        gNoFogTranslucentList = 0;
    } else if (gPlayers == 1) {
        gLitList = gLitLists1P[gCourseID];
        gLitCutoutList = gLitCutoutLists1P[gCourseID];
        gUnlitList = gUnlitLists1P[gCourseID];
        gUnlitCutoutList = gUnlitCutoutLists1P[gCourseID];
        gNoFogList = gNoFogLists1P[gCourseID];
        gNoFogTranslucentList = gNoFogTranslucentLists1P[gCourseID];
    } else {
        gLitList = gLitLists2P[gCourseID];
        gLitCutoutList = gLitCutoutLists2P[gCourseID];
        gUnlitList = gUnlitLists2P[gCourseID];
        gUnlitCutoutList = gUnlitCutoutLists2P[gCourseID];
        gNoFogList = gNoFogLists2P[gCourseID];
        gNoFogTranslucentList = gNoFogTranslucentLists2P[gCourseID];
    }
    if (gPlayers == 1) {
        wallGrid = gWallGridInfos1P[gCourseID];
        gWalls = gWalls1P[gCourseID];
        gWallGridLists = gWallLists1P[gCourseID];
        gWallGridCells = gWallCells1P[gCourseID];
    } else {
        wallGrid = gWallGridInfos2P[gCourseID];
        gWalls = gWalls2P[gCourseID];
        gWallGridLists = gWallLists2P[gCourseID];
        gWallGridCells = gWallCells2P[gCourseID];
    }
    gWallGridMinX = wallGrid->minX;
    gWallGridMaxX = wallGrid->maxX;
    gWallGridSizeX = wallGrid->sizeX;
    gWallGridMinZ = wallGrid->minZ;
    gWallGridMaxZ = wallGrid->maxZ;
    gWallGridSizeZ = wallGrid->sizeZ;
    gWallGridCountX = wallGrid->countX;
    gWallGridCountShiftX = wallGrid->countShiftX;
    gWallGridCountZ = wallGrid->countZ;
    gWallGridCountShiftZ = wallGrid->countShiftZ;
    gWallGridCellSizeX = wallGrid->cellSizeX;
    gWallGridCellShiftX = wallGrid->cellShiftX;
    gWallGridCellSizeZ = wallGrid->cellSizeZ;
    gWallGridCellShiftZ = wallGrid->cellShiftZ;
    D_8019252C = wallGrid->unk38;
    gWallGridZFirst = wallGrid->zFirst;
    if (gPlayers == 1) {
        triangleGrid = gTriangleGridInfos1P[gCourseID];
        gTriangles = gTriangles1P[gCourseID];
        gTriangleGridLists = gTriangleLists1P[gCourseID] - 2;
        gTriangleGridCells = gTriangleCells1P[gCourseID];
    } else {
        triangleGrid = gTriangleGridInfos2P[gCourseID];
        gTriangles = gTriangles2P[gCourseID];
        gTriangleGridLists = gTriangleLists2P[gCourseID] - 2;
        gTriangleGridCells = gTriangleCells2P[gCourseID];
    }
    gGroundThrust = gGroundContactFactors[gCourseID];
    gTriangleGridMinX = triangleGrid->minX;
    gTriangleGridMaxX = triangleGrid->maxX;
    gTriangleGridSizeX = triangleGrid->sizeX;
    gTriangleGridMinZ = triangleGrid->minZ;
    gTriangleGridMaxZ = triangleGrid->maxZ;
    gTriangleGridSizeZ = triangleGrid->sizeZ;
    gTriangleGridCountX = triangleGrid->countX;
    gTriangleGridCountShiftX = triangleGrid->countShiftX;
    gTriangleGridCountZ = triangleGrid->countZ;
    gTriangleGridCountShiftZ = triangleGrid->countShiftZ;
    gTriangleGridCellSizeX = triangleGrid->cellSizeX;
    gTriangleGridCellShiftX = triangleGrid->cellShiftX;
    gTriangleGridCellSizeZ = triangleGrid->cellSizeZ;
    gTriangleGridCellShiftZ = triangleGrid->cellShiftZ;
    gTriangleGridZFirst = triangleGrid->zFirst;
    gWaveLineCount = 0;
    gWaveTrainCount = 0;
    trainCount = 0;
    if (gScreen == 8) {
        lineSpawns = gWaveLineListsRoundIntro[gCourseID];
        trainSpawns = gWaveTrainListsRoundIntro[gCourseID];
    } else if (gGameMode == 0xB) {
        lineSpawns = gWaveLineListsStunt[gCourseID];
        trainSpawns = gWaveTrainListsStunt[gCourseID];
    } else {
        lineSpawns = gWaveLineLists[gCourseID];
        trainSpawns = gWaveTrainLists[gCourseID];
    }
    for (k = 0; lineSpawns[k].angle != -1; k++) {
        gWaveLines[gWaveLineCount].x = lineSpawns[k].x;
        gWaveLines[gWaveLineCount].z = lineSpawns[k].z;
        angle = lineSpawns[k].angle;
        gWaveLines[gWaveLineCount].stepX = TABLE_SIN(angle) * 64.0f;
        gWaveLines[gWaveLineCount].stepZ = TABLE_COS(angle) * 64.0f;
        gWaveLines[gWaveLineCount].pointCount = lineSpawns[k].length / 64;
        gWaveLines[gWaveLineCount].height = lineSpawns[k].height;
        gWaveLines[gWaveLineCount].period = lineSpawns[k].period;
        gWaveLines[gWaveLineCount].moves = lineSpawns[k].moves;
        gWaveLineCount++;
        if (gWaveLineCount >= 8) {
            break;
        }
    }
    list = 1 << gDifficulty;
    for (k = 0; trainSpawns[k].crestStepAngle != -1; k++) {
        if (trainSpawns[k].skipFlags & list) {
            continue;
        }
        if ((gReverseCourses != 0 || gForceReverseLists != 0) && (trainSpawns[k].skipFlags & 8)) {
            continue;
        }
        gWaveTrains[trainCount].x = trainSpawns[k].x;
        gWaveTrains[trainCount].z = trainSpawns[k].z;
        angle = trainSpawns[k].crestStepAngle;
        gWaveTrains[trainCount].crestStepX = TABLE_SIN(angle) * 64.0f;
        gWaveTrains[trainCount].crestStepZ = TABLE_COS(angle) * 64.0f;
        angle = trainSpawns[k].stepAngle;
        gWaveTrains[trainCount].stepX = TABLE_SIN(angle) * 64.0f;
        gWaveTrains[trainCount].stepZ = TABLE_COS(angle) * 64.0f;
        gWaveTrains[trainCount].amplitude = trainSpawns[k].amplitude;
        gWaveTrains[trainCount].pointCount = trainSpawns[k].pointCount;
        gWaveTrains[trainCount].crestCount = trainSpawns[k].crestCount;
        gWaveTrains[trainCount].phaseStep = trainSpawns[k].phaseStep;
        gWaveTrains[trainCount].speed = trainSpawns[k].speed;
        gWaveTrains[trainCount].period = trainSpawns[k].period;
        gWaveTrains[trainCount].phaseMin = trainSpawns[k].phaseMin;
        gWaveTrains[trainCount].phaseMax = trainSpawns[k].phaseMax;
        gWaveTrains[trainCount].phase = 0;
        gWaveTrains[trainCount].unk3C = trainSpawns[k].skipFlags;
        gWaveTrainCount = trainCount + 1;
        trainCount = gWaveTrainCount;
        if (trainCount >= 8) {
            break;
        }
    }
    gCourseBounds = gCourseBoundsLists[gCourseID];
    gCourseZones = gCourseZoneLists[gCourseID];
    gGuideOffAreas = gGuideOffLists[gCourseID];
    if (gSkipCourseLists != 0) {
        return;
    }
    gBuoyCount = gAltBuoyCount = gAltBuoyCount2 = gCoursePointCount = gCourseObjectCount = 0;
    gFinishBuoy = 0;
    gRingCount = D_801BB130 = 0;
    if (gScreen == 0x15) {
        return;
    }
    if (gGameMode == 1) {
        gGateOpenSide = *D_800D62D4[gCourseID];
        D_801C1FB8 = D_801C1FBC = 0.0f;
    } else {
        gGateOpenSide = *D_800D62A4[gCourseID];
        startPlace = gStartPlaces[gCourseID];
        D_801C1FB8 = startPlace->x;
        D_801C1FBC = startPlace->z;
    }
    if (gScreen != 8 && (gReverseCourses != 0 || gForceReverseLists != 0)) {
        gGateOpenSide ^= 1;
    }
    if (gScreen == 8 || gForceRoundIntroLists != 0) {
        buoySpawns = gBuoysRoundIntro[gCourseID];
        altSpawns = gBuoysRoundIntro[gCourseID];
        altSpawns2 = gBuoysRoundIntro[gCourseID];
        pointSpawns = gPointsRoundIntro[gCourseID];
        rampSpawns = gRampsRoundIntro[gCourseID];
    } else if (gGameMode == 0xB || gForceStuntLists != 0) {
        buoySpawns = gBuoysStunt[gCourseID];
        altSpawns = NULL;
        altSpawns2 = NULL;
        pointSpawns = gPointsStunt[gCourseID];
        rampSpawns = gRampsStunt[gCourseID];
        ringSpawns = gRings[gCourseID];
    } else if (gReverseCourses != 0 || gForceReverseLists != 0) {
        if (gPlayers == 1) {
            buoySpawns = gBuoysReverse[gCourseID];
            altSpawns = gAltBuoysReverse[gCourseID];
            altSpawns2 = gAltBuoys2Reverse[gCourseID];
            pointSpawns = gPoints1P[gCourseID];
            rampSpawns = gRamps1P[gCourseID];
        } else {
            buoySpawns = gBuoysReverse2P[gCourseID];
            altSpawns = gAltBuoysReverse2P[gCourseID];
            altSpawns2 = gAltBuoys2Reverse2P[gCourseID];
            pointSpawns = gPoints2P[gCourseID];
            rampSpawns = gRamps2P[gCourseID];
        }
    } else if (gPlayers == 2) {
        if (gDifficulty == 0) {
            buoySpawns = gBuoysNormal2P[gCourseID];
        } else if (gDifficulty == 1) {
            buoySpawns = gBuoysHard2P[gCourseID];
        } else {
            buoySpawns = gBuoysExpert2P[gCourseID];
        }
        pointSpawns = gPoints2P[gCourseID];
        rampSpawns = gRamps2P[gCourseID];
        if (gCourseID == COURSE_RIDER_SELECT) {
            altSpawns = gRiderSelectionAltBuoys;
        } else {
            altSpawns = NULL;
        }
        altSpawns2 = NULL;
    } else {
        if (gForceDifficulty == 0) {
            value = gDifficulty;
        } else {
            value = gForcedDifficulty;
        }
        if (value == 0 || gCourseID == DOLPHIN_PARK) {
            buoySpawns = gBuoysNormal[gCourseID];
            altSpawns = gAltBuoysNormal[gCourseID];
            altSpawns2 = gAltBuoys2Normal[gCourseID];
        } else if (value == 1) {
            buoySpawns = gBuoysHard[gCourseID];
            altSpawns = gAltBuoysHard[gCourseID];
            altSpawns2 = gAltBuoys2Hard[gCourseID];
        } else {
            buoySpawns = gBuoysExpert[gCourseID];
            altSpawns = gAltBuoysExpert[gCourseID];
            altSpawns2 = gAltBuoys2Expert[gCourseID];
        }
        pointSpawns = gPoints1P[gCourseID];
        rampSpawns = gRamps1P[gCourseID];
    }
    if (gPlayers == 2) {
        boundarySpawns = gBoundaryPoints2P[gCourseID];
        objectSpawns = gObjects2P[gCourseID];
        hiddenSpawns = gHiddenPoints2P[gCourseID];
    } else {
        boundarySpawns = gBoundaryPoints1P[gCourseID];
        objectSpawns = gObjects1P[gCourseID];
        hiddenSpawns = gHiddenPoints1P[gCourseID];
    }
    list = 0;
    do {
        switch (list) {
        case 0:
            nodes = gBuoys;
            spawns = buoySpawns;
            break;
        case 1:
            nodes = gAltBuoys;
            spawns = altSpawns;
            break;
        case 2:
            nodes = gAltBuoys2;
            spawns = altSpawns2;
            break;
        }
        if (spawns == NULL) {
            continue;
        }
        {
            count = 0;
            for (k = 0; spawns[k].angle != -1; k++) {
                nodes[count].homeX = spawns[k].x;
                nodes[count].homeZ = spawns[k].z;
                type = spawns[k].type;
                switch (type) {
                case 0:
                case 4:
                case 6:
                case 9:
                case 12:
                case 15:
                case 18:
                case 21:
                default:
                    value = BUOY_RED;
                    break;
                case 1:
                case 5:
                case 7:
                case 10:
                case 13:
                case 16:
                case 19:
                case 22:
                    value = BUOY_YELLOW;
                    break;
                case 2:
                    value = BUOY_GATE;
                    break;
                case 3:
                    value = BUOY_FINISH;
                    break;
                case 8:
                case 11:
                case 14:
                case 17:
                case 20:
                case 23:
                    value = BUOY_WAYPOINT;
                    break;
                case 24:
                    value = BUOY_WAYPOINT_6;
                    break;
                case 25:
                    value = BUOY_WAYPOINT_7;
                    break;
                case 26:
                    value = BUOY_ZONE_8;
                    break;
                case 27:
                    value = BUOY_ZONE_9;
                    break;
                case 28:
                    value = BUOY_WAYPOINT_10;
                    break;
                case 29:
                    value = BUOY_START_1;
                    break;
                case 30:
                    value = BUOY_START_2;
                    break;
                case 31:
                    value = BUOY_START_3;
                    break;
                case 32:
                    value = BUOY_START_4;
                    break;
                }
                nodes[count].type = value;
                nodes[count].nextInList = count + 1;
                nodes[count].altNext = -1;
                if (type == 4 || type == 5) {
                    nodes[count].isHidden = 1;
                } else {
                    nodes[count].isHidden = 0;
                }
                switch (type) {
                case 6:
                case 7:
                case 8:
                case 24:
                case 25:
                case 29:
                case 30:
                case 31:
                case 32:
                    value = BUOY_USE_RACE;
                    break;
                case 9:
                case 10:
                case 11:
                    value = BUOY_USE_STEER;
                    break;
                case 12:
                case 13:
                case 14:
                    value = BUOY_USE_PATH;
                    break;
                case 15:
                case 16:
                case 17:
                    value = BUOY_USE_PATH + 1;
                    break;
                case 18:
                case 19:
                case 20:
                    value = BUOY_USE_PATH + 2;
                    break;
                case 21:
                case 22:
                case 23:
                    value = BUOY_USE_PATH + 3;
                    break;
                default:
                    value = BUOY_USE_ALL;
                    break;
                }
                nodes[count].use = value;
                if (gCourseID == DOLPHIN_PARK && type == 27) {
                    nodes[count].use = BUOY_USE_RACE;
                }
                if (gCourseID != DOLPHIN_PARK && (type == 26 || type == 27)) {
                    nodes[count].use = BUOY_USE_STEER;
                }
                angle = spawns[k].angle;
                nodes[count].angle = angle;
                nodes[count].dirX = TABLE_SIN(angle);
                nodes[count].dirZ = TABLE_COS(angle);
                if (list == 0) {
                    if (nodes[count].type == BUOY_FINISH) {
                        gFinishBuoy = count;
                    }
                    if (nodes[count].type == BUOY_FINISH_5) {
                        D_801BB130 = count;
                    }
                }
                count++;
                if (count >= 0x40) {
                    break;
                }
            }
            if (count > 0) {
                nodes[count - 1].nextInList = 0;
            }
            if (list == 0) {
                gBuoyCount = count;
            } else if (list == 1) {
                gAltBuoyCount = count;
                if (gAltBuoyCount == gBuoyCount) {
                    continue;
                } else if (gCourseID == DOLPHIN_PARK) {
                    continue;
                } else {
                    gAltBuoyCount = 0;
                }
            } else {
                gAltBuoyCount2 = count;
                if (gAltBuoyCount2 == gBuoyCount) {
                    continue;
                } else if (gCourseID == DOLPHIN_PARK) {
                    continue;
                } else {
                    gAltBuoyCount2 = 0;
                }
            }
        }
    } while (++list < 3);
    for (k = 0; rampSpawns[k].angle != -1; k++) {
        object = &gCourseObjects[gCourseObjectCount];
        object->type = OBJ_RAMP;
        object->home.x = rampSpawns[k].x;
        object->home.y = 0.0f;
        object->home.z = rampSpawns[k].unk2;
        object->variant = rampSpawns[k].unk4;
        object->motion = rampSpawns[k].unk6;
        object->angle = rampSpawns[k].angle;
        if (object->variant == 2 && gDifficulty == 1 && gForceDifficulty == 0) {
            continue;
        }
        if (object->variant == 3 && gDifficulty == 2 && gForceDifficulty == 0) {
            continue;
        }
        gCourseObjectCount++;
        if (gCourseObjectCount >= 0x40) {
            break;
        }
    }
    if (gGameMode == 0xB || gForceStuntLists != 0) {
        for (k = 0; ringSpawns[k].angle != -1; k++) {
            object = &gCourseObjects[gCourseObjectCount];
            object->type = OBJ_RING;
            object->home.x = ringSpawns[k].x;
            object->home.y = ringSpawns[k].y;
            object->home.z = ringSpawns[k].z;
            object->variant = ringSpawns[k].variant;
            object->ringNumber = ringSpawns[k].number;
            object->angle = ringSpawns[k].angle;
            gRingCount++;
            gCourseObjectCount++;
            if (gCourseObjectCount >= 0x40) {
                break;
            }
        }
    }
    for (k = 0; objectSpawns[k].angle != -1; k++) {
        object = &gCourseObjects[gCourseObjectCount];
        type = objectSpawns[k].unk6;
        switch (type) {
        case 2:
            object->type = OBJ_REEDS;
            break;
        case 3:
            if (gDifficulty < 2) {
                continue;
            }
            object->type = OBJ_REEDS_EXPERT;
            break;
        case 1:
            object->type = OBJ_FORTRESS_GATE;
            break;
        case 4:
            object->type = OBJ_FLOATING_CRATE;
            break;
        case 5:
            if (gDifficulty < 1) {
                continue;
            }
            object->type = OBJ_FLOATING_PLANKS;
            break;
        case 6:
            if (gDifficulty < 2) {
                continue;
            }
            object->type = OBJ_LARGE_CRATE;
            break;
        case 8:
            object->type = OBJ_DRUM;
            break;
        case 9:
            object->type = OBJ_ICE;
            break;
        case 7:
            object->type = OBJ_RING;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if (gPlayers == 2) {
                continue;
            }
            object->type = OBJ_SPECTATOR;
            object->variant = type - 10;
            break;
        default:
            continue;
        }
        object->home.x = objectSpawns[k].x;
        object->home.y = objectSpawns[k].unk2;
        object->home.z = objectSpawns[k].unk4;
        object->angle = objectSpawns[k].angle;
        gCourseObjectCount++;
        if (gCourseObjectCount >= 0x40) {
            break;
        }
    }
    for (k = 0; pointSpawns[k].unk4 != -1; k++) {
        kind = pointSpawns[k].unk4;
        switch (kind) {
        case 0:
        default:
            value = POINT_PURPLE;
            break;
        case 1:
            value = POINT_PINK;
            break;
        case 2:
            value = POINT_MINE;
            if (gDifficulty < 1 && gForceDifficulty == 0) {
                continue;
            }
            break;
        case 3:
            if (gDifficulty < 2 && gForceDifficulty == 0) {
                continue;
            }
            value = POINT_MINE_EXPERT;
            if (gCourseID == TWILIGHT_CITY && (gReverseCourses != 0 || gForceReverseLists != 0)) {
                continue;
            }
            break;
        case 4:
            value = POINT_HIDDEN;
            break;
        }
        gCoursePoints[gCoursePointCount].type = value;
        gCoursePoints[gCoursePointCount].pos.x = pointSpawns[k].x;
        gCoursePoints[gCoursePointCount].pos.z = pointSpawns[k].unk2;
        gCoursePointCount++;
        if (gCoursePointCount >= 0x100) {
            break;
        }
    }
    k = 0;
    while (boundarySpawns[k].x != -1 || boundarySpawns[k].z != -1) {
        gCoursePoints[gCoursePointCount].type = POINT_PINK;
        gCoursePoints[gCoursePointCount].pos.x = boundarySpawns[k].x;
        gCoursePoints[gCoursePointCount].pos.z = boundarySpawns[k].z;
        gCoursePointCount++;
        if (gCoursePointCount >= 0x100) {
            ("Error: number of buoy2\n"); /* message of a compiled-out print call */
            break;
        }
        k++;
    }
    k = 0;
    while (hiddenSpawns[k].x != -1 || hiddenSpawns[k].unk4 != -1) {
        if (gCoursePointCount >= 0x100) {
            break;
        }
        gCoursePoints[gCoursePointCount].type = POINT_HIDDEN_FIXED;
        gCoursePoints[gCoursePointCount].pos.x = hiddenSpawns[k].x;
        gCoursePoints[gCoursePointCount].pos.y = hiddenSpawns[k].unk2;
        gCoursePoints[gCoursePointCount].pos.z = hiddenSpawns[k].unk4;
        k++;
        gCoursePointCount++;
    }
    if (gCoursePointCount >= 0x100) {
        ("Error: number of buoy3\n");
    }
    if (gScreen == 0x15) {
        gCoursePointCount = 0;
        gCourseObjectCount = 0;
    }
}

/* Finish a list of buoys: link the chains (all buoys, the ones that count for the race, the ones computer
   riders steer for, and one for each of the four characters), and work out what follows from the type of each buoy:
   the side to pass, the ends of a gate, the distance to the next one and the place of its cone, 142 units
   from the buoy on the side that is not to be passed. remaining bounds the walk along the list; at the end it is
   the buoy before this one. */
void Buoy_InitList(Buoy *list, s32 count) {
    s32 i;
    s32 other;
    s32 path;
    s32 remaining;
    f32 dx;
    f32 dz;
    f32 sideX;
    f32 sideZ;
    f32 width;
    f32 coneX;
    f32 coneZ;
    f32 dist;
    Buoy *buoy;
    f32 passX;
    f32 passZ;
    f32 angle;

    for (i = 0; i < count; i++) {
        buoy = i + list;
        buoy->pos.x = buoy->homeX;
        buoy->pos.y = 0.0f;
        buoy->pos.z = buoy->homeZ;
        list[buoy->nextInList].prevInList = i;
    }
    for (i = 0; i < count; i++) {
        buoy = i + list;
        buoy->next = buoy->nextSteer = buoy->nextInList;
        buoy->prev = buoy->prevSteer = buoy->prevInList;
        for (path = 0; path < 4; path++) {
            list[i].nextOnPath[path] = buoy->nextInList;
            list[i].prevOnPath[path] = buoy->prevInList;
        }
    }
    for (i = 0; i < count; i++) {
        if (list[i].use < BUOY_USE_STEER) {
            other = list[i].nextInList;
            remaining = count - 1;
            while (list[other].use >= BUOY_USE_STEER && remaining > 0) {
                other = list[other].nextInList;
                remaining--;
            }
            list[i].next = other;
            list[other].prev = i;
        }
    }
    for (i = 0; i < count; i++) {
        if (list[i].use != BUOY_USE_RACE) {
            other = list[i].nextInList;
            remaining = count - 1;
            while (list[other].use == BUOY_USE_RACE && remaining > 0) {
                other = list[other].nextInList;
                remaining--;
            }
            list[i].nextSteer = other;
            list[other].prevSteer = i;
        }
    }
    for (path = 0; path < 4; path++) {
        for (i = 0; i < count; i++) {
            if (list[i].use == BUOY_USE_ALL || list[i].use == BUOY_USE_STEER || list[i].use == path + BUOY_USE_PATH) {
                other = list[i].nextInList;
                if (list[other].use != BUOY_USE_ALL && list[other].use != BUOY_USE_STEER && list[other].use != path + BUOY_USE_PATH) {
                    remaining = count - 1;
                    if (1) {
                    }
                    if (1) {
                    }
                    if (remaining > 0) {
                        do {
                            other = list[other].nextInList;
                            remaining--;
                        } while (list[other].use != BUOY_USE_ALL && list[other].use != BUOY_USE_STEER && list[other].use != path + BUOY_USE_PATH && remaining > 0);
                    }
                }
                list[i].nextOnPath[path] = other;
                list[other].prevOnPath[path] = i;
            }
        }
    }
    for (i = 0; i < count; i++) {
        buoy = i + list;
        switch (buoy->type) {
        case BUOY_GATE:
        case BUOY_FINISH:
        case BUOY_FINISH_5:
            buoy->isGate = 1;
            break;
        default:
            buoy->isGate = 0;
            break;
        }
        if (buoy->use >= BUOY_USE_STEER || buoy->isHidden != 0) {
            buoy->isSolid = 0;
        } else {
            switch (buoy->type) {
            case BUOY_RED:
            case BUOY_YELLOW:
            case BUOY_GATE:
            case BUOY_FINISH:
                buoy->isSolid = 1;
                break;
            default:
                buoy->isSolid = 0;
                break;
            }
        }
        if (buoy->use >= BUOY_USE_STEER || buoy->isHidden != 0) {
            buoy->isActive = 0;
        } else {
            switch (buoy->type) {
            case BUOY_RED:
            case BUOY_YELLOW:
            case BUOY_GATE:
            case BUOY_FINISH:
                buoy->isActive = 1;
                break;
            default:
                buoy->isActive = 0;
                break;
            }
        }
        buoy->vel.x = buoy->vel.y = buoy->vel.z = 0.0f;
        buoy->unk48.x = buoy->unk48.y = buoy->unk48.z = 0.0f;
        buoy->unk54.x = buoy->unk54.y = buoy->unk54.z = 0.0f;
        sideX = buoy->dirZ;
        sideZ = -buoy->dirX;
        switch (buoy->type) {
        case BUOY_RED:
            passX = -sideX;
            passZ = -sideZ;
            break;
        case BUOY_YELLOW:
            passX = sideX;
            passZ = sideZ;
            break;
        default:
            passX = passZ = 0.0f;
            break;
        }
        buoy->sideX = sideX;
        buoy->sideZ = sideZ;
        buoy->passX = passX;
        buoy->passZ = passZ;
        switch (buoy->type) {
        case BUOY_GATE:
            width = 1600.0f;
            break;
        case BUOY_FINISH:
            if (gCourseID == DOLPHIN_PARK && gGameMode != 0xB) {
                width = 740.0f;
            } else {
                width = 1000.0f;
            }
            break;
        case BUOY_ZONE_8:
        case BUOY_ZONE_9:
            width = 800.0f;
            break;
        default:
            width = 0.0f;
            break;
        }
        width *= 0.5f;
        buoy->halfWidth = width;
        other = list[i].next;
        dx = list[other].pos.x - buoy->pos.x;
        dz = list[other].pos.z - buoy->pos.z;
        buoy->nextDist = sqrtf(dx * dx + dz * dz);
        other = list[i].nextSteer;
        dx = list[other].pos.x - buoy->pos.x;
        dz = list[other].pos.z - buoy->pos.z;
        buoy->nextSteerDist = sqrtf(dx * dx + dz * dz);
        if (buoy->nextSteerDist > 0.0f) {
            dx /= buoy->nextSteerDist;
            dz /= buoy->nextSteerDist;
        }
        angle = 2.0f * Math_Acos(dx * sideX + dz * sideZ);
        if (buoy->type == BUOY_RED) {
            angle = 360.0f - angle;
        }
        buoy->unk94 = angle;
        remaining = list[i].prevSteer;
        dx = buoy->pos.x - list[remaining].pos.x;
        dz = buoy->pos.z - list[remaining].pos.z;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > 0.0f) {
            dx /= dist;
            dz /= dist;
        }
        buoy->legX = dx;
        buoy->legZ = dz;
        switch (buoy->type) {
        case BUOY_RED:
            buoy->legPassX = -buoy->legZ;
            buoy->legPassZ = buoy->legX;
            break;
        case BUOY_YELLOW:
            buoy->legPassX = buoy->legZ;
            buoy->legPassZ = -buoy->legX;
            break;
        default:
            buoy->legPassX = buoy->legPassZ = 0.0f;
            break;
        }
        coneX = -142.0f * passX;
        coneZ = -142.0f * passZ;
        if (buoy->type == BUOY_WAYPOINT) {
            coneX = coneZ = 1.0f;
        }
        buoy->left.x = buoy->leftHomeX = buoy->pos.x + sideX * width;
        buoy->left.y = 0.0f;
        buoy->left.z = buoy->leftHomeZ = buoy->pos.z + sideZ * width;
        buoy->right.x = buoy->rightHomeX = buoy->pos.x - sideX * width;
        buoy->right.y = 0.0f;
        buoy->right.z = buoy->rightHomeZ = buoy->pos.z - sideZ * width;
        buoy->cone.x = buoy->pos.x + coneX;
        buoy->cone.y = 46.0f;
        buoy->cone.z = buoy->pos.z + coneZ;
        if (i == gFinishBuoy && gCourseID == SOUTHERN_ISLAND) {
            buoy->left.y = -110.0f;
            buoy->right.y = -160.0f;
        }
    }
}

/* Sort the course points into a grid of four by four cells over the area they cover, 25 units added to every
   side. A point near the edge of a cell is in the lists of both. */
void Course_BuildPointGrid(void) {
    s32 total;
    s32 i;
    s32 j;
    s32 count;
    s32 pointNum;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 dx;
    f32 dz;
    CoursePoint *point;

    gPointGridMinX = gPointGridMinZ = 524287.0f;
    gPointGridMaxX = gPointGridMaxZ = -524288.0f;
    for (pointNum = 0; pointNum < gCoursePointCount; pointNum++) {
        point = &gCoursePoints[pointNum];
        if (point->type != POINT_HIDDEN_FIXED) {
            point->pos.y = 0.0f;
        }
        if (point->pos.x < gPointGridMinX) {
            gPointGridMinX = point->pos.x;
        }
        if (point->pos.x > gPointGridMaxX) {
            gPointGridMaxX = point->pos.x;
        }
        if (point->pos.z < gPointGridMinZ) {
            gPointGridMinZ = point->pos.z;
        }
        if (point->pos.z > gPointGridMaxZ) {
            gPointGridMaxZ = point->pos.z;
        }
        point->radius = 25.0f;
        switch (point->type) {
        case POINT_MINE:
        case POINT_MINE_EXPERT:
        case POINT_HIDDEN:
            point->unk14 = 1;
            break;
        default:
            point->unk14 = 0;
            break;
        }
    }
    gPointGridMinX -= 25.0f;
    gPointGridMaxX += 25.0f;
    gPointGridMinZ -= 25.0f;
    gPointGridMaxZ += 25.0f;
    gPointGridSizeX = gPointGridMaxX - gPointGridMinX;
    gPointGridSizeZ = gPointGridMaxZ - gPointGridMinZ;
    total = 0;
    dx = gPointGridSizeX / 4;
    dz = gPointGridSizeZ / 4;
    for (i = 0; i < 4; i++) {
        x0 = i * dx + gPointGridMinX;
        x1 = x0 + dx;
        x0 -= 25.0f;
        x1 += 25.0f;
        for (j = 0; j < 4; j++) {
            z0 = j * dz + gPointGridMinZ;
            z1 = z0 + dz;
            z0 -= 25.0f;
            z1 += 25.0f;
            gPointGridStarts[i][j] = total;
            count = 0;
            for (pointNum = 0; pointNum < gCoursePointCount; pointNum++) {
                if (total < 0x1FF) {
                    if (x0 <= gCoursePoints[pointNum].pos.x && gCoursePoints[pointNum].pos.x <= x1
                        && z0 <= gCoursePoints[pointNum].pos.z && gCoursePoints[pointNum].pos.z <= z1) {
                        gPointGridLists[total] = pointNum;
                        total++;
                        count++;
                    }
                }
            }
            gPointGridCounts[i][j] = count;
        }
    }
}

/* the course points near a place: their number, and in *outList their indexes. The indexes go past 127, so
   the one reader takes them as unsigned. */
s32 Course_GetPointCell(f32 posX, f32 posZ, s8 **outList) {
    s32 cellX;
    s32 cellZ;

    cellX = (posX - gPointGridMinX) / gPointGridSizeX * 4.0f;
    cellZ = (posZ - gPointGridMinZ) / gPointGridSizeZ * 4.0f;
    if (cellX < 0 || cellX >= 4 || cellZ < 0 || cellZ >= 4) {
        return 0;
    }
    *outList = &gPointGridLists[gPointGridStarts[cellX][cellZ]];
    return gPointGridCounts[cellX][cellZ];
}

/* 1 if a place is outside the course: more than 7700 units from the middle of Dolphin Park, or in none of the
   rectangles of another course */
s32 Course_IsOutside(f32 posX, f32 posZ) {
    s32 i;
    s32 outside;

    outside = 1;
    if (gCourseID == DOLPHIN_PARK) {
        if (sqrtf(posX * posX + posZ * posZ) <= 7700.0f) {
            outside = 0;
        }
    } else {
        for (i = 0; gCourseBounds[i].x0 != gCourseBounds[i].x1; i++) {
            if (gCourseBounds[i].x0 <= posX && posX <= gCourseBounds[i].x1 && gCourseBounds[i].z0 <= posZ && posZ <= gCourseBounds[i].z1) {
                outside = 0;
                break;
            }
        }
    }
    return outside;
}

/* The one or two zones of the course a place is in, -1 for none. Zones overlap; a buoy counts as passed only
   if the rider is in a zone of the buoy. */
void Course_FindZones(f32 posX, f32 posZ, s32 *zone0, s32 *zone1) {
    s32 i;
    s32 found;

    *zone0 = *zone1 = -1;
    found = 0;
    for (i = 0; gCourseZones[i].x0 != gCourseZones[i].x1; i++) {
        if (gCourseZones[i].x0 <= posX && posX <= gCourseZones[i].x1 && gCourseZones[i].z0 <= posZ && posZ <= gCourseZones[i].z1) {
            if (found == 0) {
                *zone0 = i;
                found = 1;
            } else {
                *zone1 = i;
            }
        }
    }
}

/* 1 in the parts of Marine Fortress, Port Blue and Twilight City where the way winds too much for the direction
   to the next buoy to be of use: the arrow that shows it and the sound for the wrong way are left out there */
s32 Course_IsGuideOff(f32 posX, f32 posZ) {
    s32 i;
    s32 inside;

    inside = 0;
    for (i = 0; gGuideOffAreas[i].x0 != gGuideOffAreas[i].x1; i++) {
        if (gGuideOffAreas[i].x0 <= posX && posX <= gGuideOffAreas[i].x1 && gGuideOffAreas[i].z0 <= posZ && posZ <= gGuideOffAreas[i].z1) {
            inside = 1;
            break;
        }
    }
    return inside;
}

/* Put the objects of the course in their places, with model, motion and kind of contact by type, and turn the
   collision boxes of their models into boxes of the course. Four courses have fixed boxes of their own after
   those. */
void Course_InitObjects(void) {
    CourseObj *obj;
    CollisionBox *from;
    CollisionBox *to;
    s32 i;
    s32 j;

    gCollisionBoxCount = 0;
    for (i = 0; i < gCourseObjectCount; i++) {
        obj = &gCourseObjects[i];
        obj->pos.x = obj->home.x;
        obj->pos.y = obj->home.y;
        obj->pos.z = obj->home.z;
        obj->velX = obj->velY = obj->velZ = 0.0f;
        obj->rotX = 0.0f;
        obj->rotY = obj->angle + 180.0f;
        obj->rotZ = 0.0f;
        obj->dirX = gSinTable[(s32) (obj->angle / 360.0f * 4096.0f) & 0xFFF];
        obj->dirZ = gSinTable[((s32) (obj->angle / 360.0f * 4096.0f) + 0x400) & 0xFFF];
        obj->sideX = gSinTable[(s32) ((obj->angle + 90.0f) / 360.0f * 4096.0f) & 0xFFF];
        obj->sideZ = gSinTable[((s32) ((obj->angle + 90.0f) / 360.0f * 4096.0f) + 0x400) & 0xFFF];
        obj->radius = 0.0f;
        obj->unk44 = 0.0f;
        obj->isHit = 0;
        obj->hitFrames = 0;
        obj->unk70 = 0;
        obj->solidList = NULL;
        obj->cutoutList = NULL;
        obj->firstBox = 0;
        obj->boxCount = 0;
        obj->boxModel = NULL;
        switch (obj->type) {
        default:
            obj->drawKind = OBJ_DRAW_MODEL;
            break;
        case OBJ_REEDS:
        case OBJ_REEDS_EXPERT:
        case OBJ_SPECTATOR:
            obj->drawKind = OBJ_DRAW_BILLBOARD;
            break;
        case OBJ_RING:
            obj->drawKind = OBJ_DRAW_RING;
            break;
        }
        switch (obj->type) {
        case OBJ_RAMP:
            break;
        case OBJ_FORTRESS_GATE:
            obj->motion = OBJ_RISES;
            break;
        case OBJ_RING:
            obj->motion = OBJ_SPINS;
            break;
        case OBJ_FLOATING_CRATE:
        case OBJ_FLOATING_PLANKS:
        case OBJ_LARGE_CRATE:
        case OBJ_DRUM:
            obj->motion = OBJ_FLOATS;
            break;
        default:
            obj->motion = OBJ_STILL;
            break;
        }
        switch (obj->type) {
        case OBJ_RAMP:
        case OBJ_FORTRESS_GATE:
        case OBJ_FLOATING_PLANKS:
        case OBJ_LARGE_CRATE:
            obj->contact = OBJ_CONTACT_BOXES;
            break;
        case OBJ_FLOATING_CRATE:
        case OBJ_DRUM:
            obj->contact = OBJ_CONTACT_SPHERE;
            break;
        default:
            obj->contact = OBJ_CONTACT_NONE;
            break;
        }
        if (obj->type == OBJ_RAMP) {
            obj->hitFrames = 20;
            obj->unk70 = 0;
            obj->velX = 1.0f;
            obj->velY = -4.0f;
            obj->firstBox = gCollisionBoxCount;
            if (gCourseID == DOLPHIN_PARK) {
                obj->boxCount = 6;
                obj->boxModel = gRampBoxesDolphinPark;
                obj->solidList = course_dolphin_park_dl_2BDE8;
                obj->cutoutList = course_dolphin_park_dl_2BDF8;
            } else if (gCourseID == DRAKE_LAKE && gGameMode == 11) {
                obj->boxCount = 5;
                obj->boxModel = gRampBoxesDrakeLake;
                obj->solidList = course_drake_lake_dl_E858;
                obj->cutoutList = NULL;
            } else if (gCourseID == PORT_BLUE) {
                if (gDifficulty == 0 || gReverseCourses != 0 || gForceReverseLists != 0) {
                    obj->boxCount = 5;
                    obj->boxModel = gRampBoxesPortBlueNormal;
                    obj->solidList = course_shared_port_blue_dl_10D20;
                } else if (gDifficulty == 1) {
                    obj->boxCount = 5;
                    obj->boxModel = gRampBoxesPortBlueHard;
                    obj->solidList = course_shared_port_blue_dl_10C00;
                } else {
                    obj->boxCount = 5;
                    obj->boxModel = gRampBoxesPortBlueExpert;
                    obj->solidList = course_shared_port_blue_dl_10AE0;
                }
                obj->cutoutList = NULL;
            } else if (gCourseID == TWILIGHT_CITY) {
                if (obj->variant == 0 || (obj->variant == 1 && gDifficulty == 2)) {
                    obj->boxCount = 1;
                    obj->boxModel = gRampBoxesTwilightCityNarrow;
                    obj->solidList = course_shared_twilight_city_dl_F348;
                    obj->cutoutList = course_shared_twilight_city_dl_F2C0;
                } else {
                    obj->boxCount = 1;
                    obj->boxModel = gRampBoxesTwilightCityWide;
                    obj->solidList = course_shared_twilight_city_dl_F460;
                    obj->cutoutList = course_shared_twilight_city_dl_F3D8;
                }
            } else if (gCourseID == SOUTHERN_ISLAND) {
                obj->boxCount = 3;
                obj->boxModel = gRampBoxesSouthernIsland;
                obj->solidList = course_shared_southern_island_dl_1B7D0;
                obj->cutoutList = course_shared_southern_island_dl_1B660;
            } else {
                obj->boxCount = 6;
                obj->boxModel = gRampBoxes;
                obj->solidList = segment1_dl_1CB08;
                obj->cutoutList = segment1_dl_1CB18;
                obj->pos.y = -24.0f;
            }
        } else if (obj->type == OBJ_FORTRESS_GATE) {
            obj->firstBox = gCollisionBoxCount;
            obj->boxCount = 1;
            obj->boxModel = gFortressGateBoxes;
            obj->solidList = course_shared_marine_fortress_dl_D678;
            obj->cutoutList = course_shared_marine_fortress_dl_D5D8;
        } else if (obj->type == OBJ_FLOATING_CRATE) {
            obj->radius = 50.0f;
            obj->solidList = course_shared_marine_fortress_dl_D720;
            obj->cutoutList = NULL;
        } else if (obj->type == OBJ_FLOATING_PLANKS) {
            obj->firstBox = gCollisionBoxCount;
            obj->boxCount = 1;
            obj->boxModel = gPlankBoxes;
            obj->solidList = course_shared_marine_fortress_dl_D7C8;
            obj->cutoutList = NULL;
        } else if (obj->type == OBJ_LARGE_CRATE) {
            obj->firstBox = gCollisionBoxCount;
            obj->boxCount = 1;
            obj->boxModel = gCrateBoxes;
            obj->solidList = course_shared_marine_fortress_dl_D8A8;
            obj->cutoutList = NULL;
        } else if (obj->type == OBJ_DRUM) {
            obj->radius = 25.0f;
            obj->solidList = course_shared_port_blue_dl_109C0;
            obj->cutoutList = NULL;
        } else if (obj->type == OBJ_ICE) {
            obj->radius = 50.0f;
            obj->solidList = course_shared_glacier_coast_dl_9808;
            obj->cutoutList = NULL;
        } else if (obj->type == OBJ_REEDS || obj->type == OBJ_REEDS_EXPERT) {
            obj->solidList = NULL;
            obj->cutoutList = course_shared_drake_lake_dl_98B0;
        } else if (obj->type == OBJ_RING) {
            obj->solidList = segment1_dl_1EA48;
            obj->cutoutList = NULL;
        } else if (obj->type == OBJ_SPECTATOR) {
            obj->solidList = NULL;
            if (gCourseID == DOLPHIN_PARK) {
                obj->cutoutList = gSpectatorListsDolphinPark[obj->variant];
            } else {
                obj->cutoutList = gSpectatorLists[obj->variant];
            }
        } else {
            continue;
        }
        Math_MtxFRotateZXYTranslate(obj->mtx, obj->rotX, obj->rotY, obj->rotZ, obj->pos.x, obj->pos.y, obj->pos.z);
        Math_MtxFToMtx(obj->mtx, (struct S_B66E0_Mtx *) &gObjectMatrices[i]);
        for (j = 0; j < obj->boxCount; j++) {
            if (obj->boxCount + gCollisionBoxCount > 32) {
                break;
            }
            to = &gCollisionBoxes[gCollisionBoxCount];
            from = &obj->boxModel[j];
            Math_MtxFMulPoint((struct S_B66E0_0 *) obj->mtx, from->corner.x, from->corner.y, from->corner.z, &to->corner.x, &to->corner.y, &to->corner.z);
            Math_MtxFMulDirection((struct S_B66E0_0 *) obj->mtx, from->axis0.x, from->axis0.y, from->axis0.z, &to->axis0.x, &to->axis0.y, &to->axis0.z);
            Math_MtxFMulDirection((struct S_B66E0_0 *) obj->mtx, from->axis1.x, from->axis1.y, from->axis1.z, &to->axis1.x, &to->axis1.y, &to->axis1.z);
            Math_MtxFMulDirection((struct S_B66E0_0 *) obj->mtx, from->axis2.x, from->axis2.y, from->axis2.z, &to->axis2.x, &to->axis2.y, &to->axis2.z);
            to->size0 = from->size0;
            to->size1 = from->size1;
            to->size2 = from->size2;
            to->isRamp = from->isRamp;
            gCollisionBoxCount++;
        }
    }
    if (gCourseID == SUNSET_BAY && gPlayers == 1) {
        for (i = 0; i < 2; i++) {
            gCollisionBoxes[gCollisionBoxCount] = gFixedBoxesSunsetBay[i];
            gCollisionBoxCount++;
        }
    } else if (gCourseID == PORT_BLUE) {
        if (gGameMode == 11 || gDifficulty == 0) {
            for (i = 0; i < 2; i++) {
                gCollisionBoxes[gCollisionBoxCount] = gFixedBoxesPortBlueNormal[i];
                gCollisionBoxCount++;
            }
        } else if (gDifficulty == 2) {
            for (i = 0; i < 2; i++) {
                gCollisionBoxes[gCollisionBoxCount] = gFixedBoxesPortBlueExpert[i];
                gCollisionBoxCount++;
            }
        }
    } else if (gCourseID == TWILIGHT_CITY) {
        for (i = 0; i < 4; i++) {
            gCollisionBoxes[gCollisionBoxCount] = gFixedBoxesTwilightCity[i];
            gCollisionBoxCount++;
        }
    } else if (gCourseID == SOUTHERN_ISLAND) {
        for (i = 0; i < 17; i++) {
            gCollisionBoxes[gCollisionBoxCount] = gFixedBoxesSouthernIsland[i];
            gCollisionBoxCount++;
        }
    }
}

/* load the lists of the course and get everything on it ready */
void Course_Setup(void) {
    Course_Load();
    if (gScreen != 0x15) {
        Buoy_InitList(gBuoys, gBuoyCount);
        if (gAltBuoyCount != 0) {
            Buoy_InitList(gAltBuoys, gAltBuoyCount);
        }
        if (gAltBuoyCount2 != 0) {
            Buoy_InitList(gAltBuoys2, gAltBuoyCount2);
        }
        Course_BuildPointGrid();
        Course_InitObjects();
        Race_Init();
        func_801FAEA8();
    }
}
