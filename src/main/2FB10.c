#include "common.h"
#include "course.h"
#include "race.h"
#include "rider.h"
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

/* one node of the course path */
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
    /* 0x6C */ char pad6C[4];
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
    /* 0x000 */ s32 lapCount; /* number of the current lap; 0 before the start line */
    /* 0x004 */ s32 racePosition; /* 0 is the first */
    /* 0x008 */ s32 courseSegment; /* last buoy whose line the rider is past */
    /* 0x00C */ s32 nextBuoy; /* buoy or gate to pass next */
    /* 0x010 */ s32 aiNextBuoy; /* next one on the path of a computer rider (main/3AC00) */
    /* 0x014 */ char pad14[8];
    /* 0x01C */ s32 passSide; /* -1 before the line of nextBuoy; past it 1 on the left of the buoy, 0 on the right */
    /* 0x020 */ s32 passArmed; /* 0 after a pass that did not count, until the rider is before the line again */
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 buoyResult; /* BuoyResult, for one update */
    /* 0x02C */ s32 passedBuoy[0x40]; /* 1 for each one passed in this lap */
    /* 0x12C */ s32 power; /* 0 to 5 */
    /* 0x130 */ s32 missesThisLap;
    /* 0x134 */ s32 totalMisses;
    /* 0x138 */ s32 shownPower; /* follows power by one step an update */
    /* 0x13C */ s32 outOfMisses;
    /* 0x140 */ s32 lapMisses[9]; /* misses in each finished lap */
    /* 0x164 */ s32 splitIndex; /* gate of the lap, in stunt mode */
    /* 0x168 */ s32 currentLapTime;
    /* 0x16C */ s32 clockFrame; /* frame counter; gives the last two digits of a running clock their movement */
    /* 0x170 */ s32 bestLapTime;
    /* 0x174 */ s32 bestLap; /* its number */
    /* 0x178 */ s32 lapTime[9]; /* of the finished laps; of the last nine in a longer race */
    /* 0x19C */ s32 raceTime;
    /* 0x1A0 */ char pad1A0[4];
    /* 0x1A4 */ s32 splitTime[9][8]; /* raceTime at each gate of each lap */
    /* 0x2C4 */ s32 timeLeft; /* stunt mode counts it down; the craft has no thrust at 0 */
    /* 0x2C8 */ s32 engineLevel; /* 0 to 180, follows the thrust; the engine sound uses it */
    /* 0x2CC */ char pad2CC[4];
    /* 0x2D0 */ s32 arrowAngle; /* arrow to the next buoy, in degrees */
    /* 0x2D4 */ char pad2D4[4];
    /* 0x2D8 */ s32 arrowWantedFrames; /* how long the arrow has been needed; it appears after 8 updates */
    /* 0x2DC */ s32 arrowFade; /* 0 hidden to 4 opaque */
    /* 0x2E0 */ s32 arrowHoldTimer;
    /* 0x2E4 */ s32 courseOut; /* 1 while the words COURSE OUT count down */
    /* 0x2E8 */ s32 courseOutTimer; /* 20 for each second */
    /* 0x2EC */ s32 retired; /* Retired */
    /* 0x2F0 */ s32 missedGate; /* stunt mode: went past nextBuoy outside its gate; the arrow points back to it */
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ s32 splitDiff; /* difference to a rival or to the record at the last gate */
    /* 0x2FC */ s32 splitDiffKind; /* SplitDiffKind */
    /* 0x300 */ s32 splitDiffTimer; /* updates for which it is still shown */
    /* 0x304 */ s32 finishChecked; /* order at the finish compared with the times */
    /* 0x308 */ s32 lapMessagePending; /* show LAP n or FINAL LAP */
    /* 0x30C */ s32 unk30C;
    /* 0x310 */ s32 nearestBuoy;
    /* 0x314 */ s32 powerGained; /* for one update */
    /* 0x318 */ s32 inDragZone; /* in a slow place of Drake Lake: more drag, a sound of its own */
    /* 0x31C */ s32 inTunnel; /* more echo, no arrow */
    /* 0x320 */ s32 progressLap; /* goes up and down with each crossing of the start line */
    /* 0x324 */ s32 pastStartLine; /* on the far side of the start line at the last update */
    /* 0x328 */ s32 wrongWayFrames; /* how long the rider has faced away from the next buoy */
    /* 0x32C */ f32 progress; /* 1000 a lap and 10 a buoy; the highest one leads */
    /* 0x330 */ f32 gapToRival; /* distance along the course to the other player, positive when behind */
    /* 0x334 */ s32 framesWithoutTime; /* updates since timeLeft reached 0 */
    /* 0x338 */ s32 championshipRank; /* in the whole championship, 0 is the first */
    /* 0x33C */ s32 splitRival; /* rider that splitDiff compares with */
    /* 0x340 */ char pad340[0x10];
    /* 0x350 */ Buoy *buoys; /* path of a computer rider, one of three */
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
extern CoursePoint gCoursePoints[];
extern s32 gBuoyCount;
extern s32 gAltBuoyCount;
extern s32 gAltBuoyCount2;
extern s32 gCoursePointCount;
extern s32 gGameMode; /* mode of the game: 0 time trial, 1 two players, 4 championship, 11 stunts */
extern s32 gScreen;
extern s32 gLapCount; /* number of laps */
extern s32 gRiders;
extern s32 gCourseID;
extern s32 gPlayer1Craft; /* index of the first player's rider */
extern s32 gPlayer2Craft; /* index of the second player's rider */
extern s32 gPlayers;
void Race_Init(void);
typedef struct S_801C3720 {
    /* 0x00 */ Vec3f unk0;
    /* 0x0C */ char padC[0xC];
} S_801C3720; /* size 0x18 */
extern s32 gDifficulty;
extern f32 gDrakeLakeRoughSpots[][2];
extern Rect gTunnelAreaPortBlue;
extern Rect gTunnelAreaTwilightCity;
extern s32 gFinishBuoy;

/* one time in a table of best times */
typedef struct TimeRecord {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 rider; /* number of the character */
    /* 0x08 */ s32 customMachine; /* 0 is shown as N, 1 (the player's own machine settings) as C */
    /* 0x0C */ s32 difficulty; /* gDifficulty at the time */
    /* 0x10 */ s8 initials[4];
} TimeRecord; /* size 0x14 */
typedef struct StuntRecord {
    /* 0x0 */ s32 score;
    /* 0x4 */ s32 rider;
    /* 0x8 */ s32 customMachine;
    /* 0xC */ s8 initials[4];
} StuntRecord; /* size 0x10 */
/* a placed object; its quads are described in 2C670.c */
typedef struct CourseObj {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char padC[0x40];
    /* 0x4C */ s32 type;
    /* 0x50 */ char pad50[0x74];
} CourseObj; /* size 0xC4 */
/* full description in C6C0.c */
typedef struct Camera {
    /* 0x000 */ char pad0[0x4C];
    /* 0x04C */ Vec3f eye;
    /* 0x058 */ char pad58[0xB4];
} Camera; /* size 0x10C */
extern Camera gCameras[];
extern s32 gCameraIndexP1;
extern s32 gCameraIndexP2;
extern s32 gNewBestLap;
extern s32 gRacerRiders;
extern s32 gUseCustomWatercraft;
extern s32 gRecordsDisabled;
extern s16 gCurrentPauseMenuOption;
extern s32 gStartPhase;
extern s32 gTimeExtendTimer;
extern s32 gHudRankChange;
typedef struct ScorePopup {
    /* 0x00 */ s32 kind;
    /* 0x04 */ char pad4[0x18];
} ScorePopup; /* size 0x1C */
extern ScorePopup gScorePopups[];
extern s32 gRingCount;
extern s32 gTimePoints;
extern s32 gTrickPoints[];
extern s16 gDolphinUnlocked;
void Stunt_UpdateRider(s32 riderIndex);
extern s16 gPauseResult;
extern u16 gBuoyMissesOn;
extern s32 gUnpausedFrames;
extern s32 gMaxMisses; /* number of misses allowed */
extern s32 gNoLapLimit;
extern s32 gSkipCourseLists;
extern TimeRecord gFirstTimeRecord;
extern StuntRecord gFirstPointsRecord;
extern CourseObj gCourseObjects[];
extern s32 gCourseObjectCount;
extern s32 gRecordsNeedInit;
extern s32 gForcedGridPlace;
extern s32 gRaceClockStopped; /* 1 until the start signal: the clocks stand still */
extern f32 gGateLeeways[];
extern u8 gStuntTimeLimits[][4];
extern s32 gStartRotation;
extern s16 gReverseCourses; /* 1 when the course is ridden in the reverse direction */
extern s32 gChampionshipStarted;

/* the file's uninitialised data, 0x801C1F90 to 0x801C3ACF: laid out in the order of definition */
s32 gGateOpenSide; /* a pass wide of a gate still counts beyond its second post if 0, beyond its first if 1 */
f32 gCourseHalfSize; /* largest distance of a buoy from the origin on one axis, at least 4096 */
f32 gMapScale; /* scale of a map 160 units wide; nothing reads it */
f32 gCourseMinX;
f32 gCourseMaxX;
f32 gCourseMinZ;
f32 gCourseMaxZ;
f32 gCourseSizeX;
f32 gCourseSizeZ;
f32 gCourseRadius; /* circle around the course plus 2048; the swell changes outside it (main/C6C0) */
f32 D_801C1FB8;
f32 D_801C1FBC;
s32 gGateCount;
s32 D_801C1FC4; /* always 0 */
s32 gFortressGateRising; /* Marine Fortress: set on the second lap, main/24B00 lifts the barrier */
s32 gTideLap;
s32 gLakeFogLifting; /* Drake Lake: set after 50 seconds of the race */
s32 gRaceSettled; /* the positions are final */
s32 gPlayerDone; /* the player's result has been taken; with two players, one of them is done */
s32 gFramesSinceFinish; /* championship only */
s32 gBestLapToBeat; /* becomes shorter with each better lap */
s32 gShownBestTime; /* BEST TIME and BEST LAP on the screen */
s32 gShownBestLap;
TimeRecord gTimeRecords[12][3]; /* three best times of each course */
TimeRecord gLapRecords[12]; /* best lap of each course */
TimeRecord gReverseRecords[12]; /* best time of each course in the reverse direction */
s32 gRecordSplits[12][9]; /* time at the end of each lap of the best race */
s32 gTimeRecordRank; /* 1 to 3 if the race just run is a record, or 0 */
s32 gIsNewLapRecord;
s32 gBeatBestLapNow; /* for one update; the rider cheers */
s32 gTimeRecordRanks[12]; /* the same as gTimeRecordRank for each course of a championship */
s32 gNewLapRecords[12];
s32 gRiderPositions[4]; /* positions at the end of the last race, and on the next starting grid */
s32 gStuntScore; /* the sum of the three below */
s32 gStuntTimePoints; /* for the time left at gates */
s32 gStuntRingPoints;
s32 gStuntTrickPoints;
s32 gAirStunt; /* trick in the air: 1 roll to the left, 2 roll to the right, 3 backflip */
s32 gPendingTrickPoints; /* of the trick in progress */
StuntRecord gStuntRecords[12][3]; /* three best scores of each course */
s32 gStuntRecordRank; /* 1 to 3 if the score is a record, or 0 */
s32 gRingsPassed;
s32 gDolphinConditionMet; /* Dolphin Park: every ring and every trick in one run */
RaceRider gRaceRiders[4];
s32 D_801C3718;
S_801C3720 D_801C3720[4]; /* positions to use in state 2 of gScreen; nothing writes them */
f32 gRiderPosX; /* position of the rider that is being updated */
f32 gRiderPosY;
f32 gRiderPosZ;
s32 gMapBuoyCount; /* nothing reads this list */
s32 gMapBuoys[64]; /* buoys of the main path in their order */
s32 gBuoyIsMerge[64]; /* 0 if exactly one buoy leads to it, else 1 */
s32 gRidersByPosition[4];
f32 gSegmentDistance[4]; /* how far each rider is past the buoy courseSegment */
f32 gFinishProgress; /* progress for the next rider who finishes; goes down by 10000 */
f32 gRetireProgress; /* progress for the next rider who drops out; goes up by 10000 */
s32 D_801C39B8;
s32 D_801C39BC; /* no code refers to it */
s32 gFortressGateObject; /* Marine Fortress: index in gCourseObjects of the barrier that rises */
f32 gGateTolerance; /* how far outside a gate a pass still counts */
s32 gLastStunt; /* Stunt at the last update */
s32 gFinalTrickPoints; /* of a trick in progress at the finish, given after gFinalTrickTimer updates */
s32 gFinalTrickTimer;
s32 gFinalTimePoints; /* for the time left at the finish */
s32 gHandstandUsed; /* these four: scored since the last gate */
s32 gRideBackwardsUsed;
s32 gStandUsed;
s32 gDiveUsed;
s32 gDidHandstand; /* these eight: done in this run */
s32 gDidRideBackwards;
s32 gDidStand;
s32 gDidSomersault;
s32 gDidDive;
s32 gDidRollLeft;
s32 gDidRollRight;
s32 gDidBackflip;
/* Length of the last Race_Update in ticks; nothing reads it. Race_Update shares one address half between its two
   words only when it is defined here. */
u64 gRaceUpdateTime;
s32 D_801C3A10[48]; /* a course number comes first; nothing writes it, nothing refers to the rest. Owner not certain */
/*
 * The rules of the race. Times are in milliseconds and grow by 50 with each update. The line through a buoy
 * or gate is crossed between two updates; the time since the crossing is worked out from the distances before
 * and after it, so that laps and splits are exact to the millisecond.
 */
#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

/* Before a race: empty records on the first call, the extent of the course, the riders' state, the best times
   to show, and the order on the starting grid. */
void Race_Init(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 limit;
    s32 m;
    s32 count;
    RaceRider *rider;
    s32 startType;
    f32 extent;
    s32 pad[2];

    if (gRecordsNeedInit != 0) {
        gRecordsNeedInit = 0;
        for (i = 9; i < 12; i++) {
            for (j = 0; j < 3; j++) {
                gTimeRecords[i][j] = gFirstTimeRecord;
            }
            gLapRecords[i] = gFirstTimeRecord;
            for (j = 0; j < 9; j++) {
                gRecordSplits[i][j] = -1;
            }
            gReverseRecords[i] = gFirstTimeRecord;
        }
        for (i = 9; i < 12; i++) {
            for (j = 0; j < 3; j++) {
                gStuntRecords[i][j] = gFirstPointsRecord;
            }
        }
        for (i = 0; i < 4; i++) {
            gRiderPositions[i] = 3 - i;
        }
    }
    D_801C1FC4 = 0;
    gCourseMinX = gCourseMinZ = 32767.0f;
    gCourseMaxX = gCourseMaxZ = -32768.0f;
    gCourseHalfSize = 0;
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoys[i].homeX < gCourseMinX) {
            gCourseMinX = gBuoys[i].homeX;
        }
        if (gBuoys[i].homeX > gCourseMaxX) {
            gCourseMaxX = gBuoys[i].homeX;
        }
        if (gBuoys[i].homeZ < gCourseMinZ) {
            gCourseMinZ = gBuoys[i].homeZ;
        }
        if (gBuoys[i].homeZ > gCourseMaxZ) {
            gCourseMaxZ = gBuoys[i].homeZ;
        }
        if ((extent = ABS(gBuoys[i].homeX)) > gCourseHalfSize) {
            gCourseHalfSize = extent;
        }
        if ((extent = ABS(gBuoys[i].homeZ)) > gCourseHalfSize) {
            gCourseHalfSize = extent;
        }
    }
    for (i = 0; i < gCoursePointCount; i++) {
        if (gCoursePoints[i].pos.x < gCourseMinX) {
            gCourseMinX = gCoursePoints[i].pos.x;
        }
        if (gCoursePoints[i].pos.x > gCourseMaxX) {
            gCourseMaxX = gCoursePoints[i].pos.x;
        }
        if (gCoursePoints[i].pos.z < gCourseMinZ) {
            gCourseMinZ = gCoursePoints[i].pos.z;
        }
        if (gCoursePoints[i].pos.z > gCourseMaxZ) {
            gCourseMaxZ = gCoursePoints[i].pos.z;
        }
        if ((extent = ABS(gCoursePoints[i].pos.x)) > gCourseHalfSize) {
            gCourseHalfSize = extent;
        }
        if ((extent = ABS(gCoursePoints[i].pos.z)) > gCourseHalfSize) {
            gCourseHalfSize = extent;
        }
    }
    if (gCourseHalfSize < 4096.0f) {
        gCourseHalfSize = 4096.0f;
        gCourseMinX = -4096.0f;
        gCourseMinZ = -4096.0f;
        gCourseMaxX = -gCourseMinX;
        gCourseMaxZ = -gCourseMinZ;
    }
    gCourseSizeX = gCourseMaxX - gCourseMinX;
    gCourseSizeZ = gCourseMaxZ - gCourseMinZ;
    gMapScale = 160.0f / (2.0f * gCourseHalfSize);
    gCourseRadius = gCourseHalfSize * 1.4142f + 2048.0f;
    for (i = 0; i < gBuoyCount; i++) {
        gBuoyIsMerge[i] = 0;
    }
    for (i = 0; i < gBuoyCount; i++) {
        gBuoyIsMerge[gBuoys[i].next]++;
        if (gBuoys[i].altNext != -1) {
            gBuoyIsMerge[gBuoys[i].altNext]++;
        }
    }
    for (i = 0; i < gBuoyCount; i++) {
        gBuoyIsMerge[i] = (gBuoyIsMerge[i] == 1) ? 0 : 1;
    }
    count = 0;
    j = 0;
    i = gFinishBuoy;
    do {
        if (gBuoys[i].type != 6) {
            if (gBuoyIsMerge[i] != 0 && count > 0) {
                count--;
            }
            if (count == 0) {
                gMapBuoys[j] = i;
                j++;
            }
        } else {
            if (count == 0) {
                gMapBuoys[j] = i;
                j++;
            }
            count++;
        }
        i = gBuoys[i].next;
    } while (i != gFinishBuoy);
    gMapBuoyCount = j;
    gGateCount = 0;
    for (i = 0; i < gBuoyCount; i++) {
        if (gBuoys[i].isGate == 1) {
            gGateCount++;
        }
    }
    D_801C3718 = gRiders;
    for (i = 0; i < gRiders; i++) {
        rider = &gRaceRiders[i];
        rider->bestLap = 0;
        rider->lapCount = 0;
        rider->racePosition = 0;
        rider->pastStartLine = 0;
        rider->courseSegment = 0;
        rider->progressLap = 0;
        rider->progress = 0;
        rider->nextBuoy = rider->aiNextBuoy = rider->nearestBuoy = gFinishBuoy;
        rider->passSide = -1;
        rider->passArmed = 0;
        rider->unk24 = 0;
        rider->buoyResult = BUOY_NONE;
        rider->power = (gCourseID == DOLPHIN_PARK || gGameMode == 11) ? 5 : 0;
        rider->shownPower = 0;
        rider->missesThisLap = 0;
        rider->totalMisses = 0;
        rider->outOfMisses = 0;
        rider->splitIndex = (gGameMode == 11) ? 1 : 0;
        rider->splitRival = 0;
        rider->splitDiff = 0;
        rider->splitDiffTimer = 0;
        rider->splitDiffKind = SPLIT_DIFF_NONE;
        rider->engineLevel = 0;
        rider->arrowHoldTimer = 0;
        rider->arrowFade = 0;
        rider->arrowWantedFrames = 0;
        rider->arrowAngle = 0;
        rider->wrongWayFrames = 0;
        rider->courseOutTimer = 0;
        rider->courseOut = 0;
        rider->framesWithoutTime = 0;
        rider->retired = NOT_RETIRED;
        rider->missedGate = 0;
        rider->finished = 0;
        rider->finishChecked = 0;
        for (j = 0; j < gBuoyCount; j++) {
            rider->passedBuoy[j] = 0;
        }
        rider->currentLapTime = 0;
        rider->clockFrame = 0;
        rider->raceTime = 0;
        rider->bestLapTime = 599999;
        rider->timeLeft = gStuntTimeLimits[gCourseID][0] * 1000;
        for (j = 0; j < 9; j++) {
            rider->lapMisses[j] = 0;
            rider->lapTime[j] = 0;
            for (k = 0; k < 8; k++) {
                rider->splitTime[j][k] = 0;
            }
        }
        rider->gapToRival = 0.0f;
        rider->lapMessagePending = 0;
        rider->unk30C = 0;
        rider->inTunnel = 0;
        rider->powerGained = 0;
        rider->inDragZone = 0;
        rider->buoys = gBuoys;
        if (gScreen == 8) {
            j = (i + gStartRotation) & 3;
            switch (j) {
            case 0:
                startType = 11;
                break;
            case 1:
                startType = 12;
                break;
            case 2:
                startType = 13;
                break;
            case 3:
                startType = 14;
                break;
            }
            for (k = 0; k < gBuoyCount; k++) {
                if (gBuoys[k].type == startType) {
                    break;
                }
            }
            if (k >= gBuoyCount) {
                k = gFinishBuoy;
            } else {
                k = gBuoys[k].nextInList;
            }
            j = k;
            limit = gBuoyCount;
            while (gBuoys[j].type >= 2 && --limit > 0) {
                j = gBuoys[j].nextInList;
            }
            rider->nextBuoy = rider->nearestBuoy = j;
            j = k;
            limit = gBuoyCount;
            while (gBuoys[j].type == 1 && --limit > 0) {
                j = gBuoys[j].nextInList;
            }
            rider->aiNextBuoy = j;
        }
    }
    gRaceClockStopped = 1;
    gRaceSettled = gPlayerDone = 0;
    gFramesSinceFinish = 0;
    gGateTolerance = gGateLeeways[gCourseID];
    if (gDifficulty == 0) {
        D_801C39B8 = 0;
    } else if (gDifficulty == 1) {
        D_801C39B8 = 4;
    } else {
        D_801C39B8 = 5;
    }
    gFortressGateRising = gTideLap = gLakeFogLifting = 0;
    if (gCourseID == MARINE_FORTRESS) {
        for (i = 0; i < gCourseObjectCount; i++) {
            if (gCourseObjects[i].type == 2) {
                break;
            }
        }
        if (i < gCourseObjectCount) {
            gFortressGateObject = i;
        } else {
            gFortressGateObject = 0;
        }
    }
    gDolphinConditionMet = 0;
    if (gGameMode == 11) {
        gStuntScore = gStuntTimePoints = gStuntRingPoints = gStuntTrickPoints = 0;
        gAirStunt = gPendingTrickPoints = 0;
        gFinalTrickPoints = gFinalTrickTimer = gFinalTimePoints = 0;
        gHandstandUsed = gRideBackwardsUsed = gStandUsed = gDiveUsed = 0;
        gDidHandstand = gDidRideBackwards = gDidStand = gDidSomersault = gDidDive = 0;
        gDidRollLeft = gDidRollRight = gDidBackflip = 0;
        gRingsPassed = 0;
        gLastStunt = 0;
    }
    gFinishProgress = 100000.0f;
    gRetireProgress = -100000.0f;
    gTimeRecordRank = gIsNewLapRecord = gBeatBestLapNow = gStuntRecordRank = 0;
    if (gReverseCourses == 0) {
        gShownBestTime = gTimeRecords[gCourseID][0].time;
        gBestLapToBeat = gShownBestLap = gLapRecords[gCourseID].time;
    } else {
        gShownBestTime = gReverseRecords[gCourseID].time;
        gBestLapToBeat = gShownBestLap = 0;
    }
    if (gChampionshipStarted != 0) {
        for (i = 0; i < 4; i++) {
            gRiderPositions[i] = 3 - i;
        }
        gRiderPositions[1] = 0;
        gRiderPositions[3] = 2;
        for (i = 0; i < 12; i++) {
            gNewLapRecords[i] = 0;
            gTimeRecordRanks[i] = 0;
        }
    } else if (gGameMode == 1) {
        for (i = 0; i < gRiders; i++) {
            gRiderPositions[i] = i;
        }
    } else if (gCourseID == COURSE_RIDER_SELECT) {
        for (i = 0; i < gRiders; i++) {
            gRiderPositions[i] = i;
        }
    }
    if (gForcedGridPlace != 0) {
        for (i = 0; i < gRiders; i++) {
            if (gRiderPositions[i] == gForcedGridPlace - 1) {
                break;
            }
        }
        if (i < gRiders && i != gPlayer1Craft) {
            gRiderPositions[i] = gRiderPositions[gPlayer1Craft];
            gRiderPositions[gPlayer1Craft] = gForcedGridPlace - 1;
        }
    }
    if (gCourseID != DOLPHIN_PARK) {
        for (i = 0; i < gRiders; i++) {
            gRaceRiders[i].racePosition = gRiderPositions[i];
        }
    }
    Hud_Init();
}

/* 1 if two points share one of the course's zones. Course_FindZones gives the zones of a point, at most two. */
s32 Race_IsSameZone(f32 x0, f32 z0, f32 x1, f32 z1) {
    s32 zoneA0;
    s32 zoneA1;
    s32 zoneB0;
    s32 zoneB1;

    Course_FindZones(x0, z0, &zoneA0, &zoneA1);
    Course_FindZones(x1, z1, &zoneB0, &zoneB1);
    if (zoneA0 != -1 && (zoneA0 == zoneB0 || zoneA0 == zoneB1)) {
        return 1;
    }
    if (zoneA1 != -1 && (zoneA1 == zoneB0 || zoneA1 == zoneB1)) {
        return 1;
    }
    return 0;
}

/* Take a rider out of the race. Each one who drops out ranks above those who dropped out before. */
void Race_RetireRider(RaceRider *rider) {
    if (gScreen == 1) {
        if (gGameMode == 0xB && rider->timeLeft <= 0) {
            rider->retired = RETIRED_TIME_UP;
        } else if (rider->raceTime >= 599999) {
            rider->retired = RETIRED_TIME_UP;
        } else {
            rider->retired = RETIRED_OUT;
        }
        if (gGameMode != 1 || rider->retired != RETIRED_TIME_UP) {
            rider->progress = gRetireProgress;
            gRetireProgress += 10000.0f;
        }
    }
}

/* Store the rider's position for the functions below, follow the nearest buoy, and see whether the rider is in
   one of the slow places of Drake Lake or in the tunnel of Port Blue or Twilight City. */
void Race_LocateRider(s32 riderIndex) {
    s32 i;
    s32 side;
    s32 zoneCount;
    s32 pad1; 
    s32 prev;
    s32 next;
    s32 cur;
    s32 zoneA0;
    s32 zoneA1;
    s32 zoneB0;
    s32 zoneB1;
    f32 minDistSq;
    f32 dz0;
    f32 dx0;
    f32 dz1;
    f32 dx1;
    f32 dz2;
    f32 dx2;
    Rect *rect;
    s32 isHuman;
    RaceRider *rider;

    if (gScreen == 2) {
        gRiderPosX = D_801C3720[riderIndex].unk0.x;
        gRiderPosY = 0.0f;
        gRiderPosZ = D_801C3720[riderIndex].unk0.z;
    } else {
        gRiderPosX = gCrafts[riderIndex].posX;
        gRiderPosY = gCrafts[riderIndex].posY;
        gRiderPosZ = gCrafts[riderIndex].posZ;
    }
    isHuman = riderIndex == gPlayer1Craft || (gPlayers == 2 && riderIndex == gPlayer2Craft);
    if (gScreen == 1) {
        rider = gRaceRiders;
        rider += riderIndex;
        cur = rider->nearestBuoy;
        i = cur;
        prev = gBuoys[cur].prev;
        next = gBuoys[cur].next;
        dx1 = gBuoys[prev].pos.x - gRiderPosX;
        dz1 = gBuoys[prev].pos.z - gRiderPosZ;
        dx0 = gBuoys[cur].pos.x - gRiderPosX;
        dz0 = gBuoys[cur].pos.z - gRiderPosZ;
        dx2 = gBuoys[next].pos.x - gRiderPosX;
        dz2 = gBuoys[next].pos.z - gRiderPosZ;
        minDistSq = dx0 * dx0 + dz0 * dz0;
        if (dx1 * dx1 + dz1 * dz1 < minDistSq) {
            minDistSq = dx1 * dx1 + dz1 * dz1;
            i = prev;
        }
        if (dx2 * dx2 + dz2 * dz2 < minDistSq) {
            i = next;
        }
        Course_FindZones(gRiderPosX, gRiderPosZ, &zoneA0, &zoneA1);
        if (cur != i) {
            Course_FindZones(gBuoys[i].pos.x, gBuoys[i].pos.z, &zoneB0, &zoneB1);
            if (zoneA0 != -1 && (zoneA0 == zoneB0 || zoneA0 == zoneB1)) {
                rider->nearestBuoy = i;
            } else if (zoneA1 != -1 && (zoneA1 == zoneB0 || zoneA1 == zoneB1)) {
                rider->nearestBuoy = i;
            }
        }
    }
    if (gCourseID == DRAKE_LAKE) {
        rider = gRaceRiders;
        rider += riderIndex;
        rider->inDragZone = 0;
        if (gDifficulty < 2) {
            zoneCount = 3;
        } else {
            zoneCount = 6;
        }
        for (i = 0; i < zoneCount; i++) {
            if (gRiderPosY > 40.0f) {
                continue;
            }
            dx0 = gRiderPosX - gDrakeLakeRoughSpots[i][0];
            dz0 = gRiderPosZ - gDrakeLakeRoughSpots[i][1];
            if (dx0 * dx0 + dz0 * dz0 <= 22500.0f) {
                rider->inDragZone = 1;
                break;
            }
        }
    }
    if (gCourseID == PORT_BLUE || gCourseID == TWILIGHT_CITY) {
        rider = gRaceRiders;
        rider += riderIndex;
        next = rider->inTunnel;
        if (gCourseID == PORT_BLUE) {
            rect = &gTunnelAreaPortBlue;
        } else {
            rect = &gTunnelAreaTwilightCity;
        }
        if (rect->x0 <= gRiderPosX && gRiderPosX <= rect->x1 && rect->z0 <= gRiderPosZ && gRiderPosZ <= rect->z1) {
            rider->inTunnel = 1;
        } else {
            rider->inTunnel = 0;
        }
        if (isHuman && next != rider->inTunnel) {
            if (riderIndex == gPlayer1Craft) {
                side = 0;
            } else {
                side = 1;
            }
            if (rider->inTunnel != 0) {
                Sfx_EnterEcho(side);
            } else {
                Sfx_LeaveEcho(side);
            }
        }
    }
}

/* One update of a rider outside stunt mode: clocks, buoys and gates passed, power, misses, laps, the finish, and
   the progress along the course that decides the positions. */
void Race_UpdateRider(s32 riderIndex) {
    s32 i;
    s32 j;
    RaceRider *rider;
    s32 n;
    s32 isPlayer;
    s32 type;
    s32 buoy;
    s32 soundArg;
    s32 passed;
    s32 near;
    s32 insideGate;
    s32 index;
    s32 zoneA0;
    s32 zoneA1;
    s32 zoneB0;
    s32 zoneB1;
    s32 sameZone;
    s32 next1;
    s32 next2;
    s32 next3;
    s32 next4;
    s32 recordSplit;
    s32 inFront;
    s32 cur;
    s32 prev;
    s32 next;
    f32 frac;
    s32 time;
    s32 msPastLine;
    f32 d1;
    f32 d2;
    s32 pad3[4];
    f32 dot;
    f32 len;
    f32 dist;
    f32 prevX;
    f32 prevZ;
    f32 x;
    s32 pad4[2];
    f32 lineX;
    f32 lineZ;
    f32 dirX;
    f32 dirZ;
    f32 gateDirX;
    f32 gateDirZ;
    f32 dx;
    f32 dz;
    f32 z;
    s32 nearStart;

    index = riderIndex;
    if (riderIndex == gPlayer1Craft) {
        gBeatBestLapNow = 0;
    }
    isPlayer = (riderIndex == gPlayer1Craft) || (gPlayers == 2 && riderIndex == gPlayer2Craft);
    rider = &gRaceRiders[index];
    index = 0;
    rider->powerGained = 0;
    if (rider->splitDiffTimer != 0) {
        rider->splitDiffTimer--;
    }
    if (gCourseID == DRAKE_LAKE && gLakeFogLifting == 0 && isPlayer && rider->raceTime > 50000) {
        gLakeFogLifting = 1;
    }
    if (gCourseID == SOUTHERN_ISLAND) {
        if (gTideLap >= 2) {
            rider->buoys = gAltBuoys2;
        } else if (gTideLap > 0) {
            rider->buoys = gAltBuoys;
        }
    }
    if (gCourseID == COURSE_RIDER_SELECT && riderIndex == gPlayer2Craft) {
        rider->buoys = gAltBuoys;
    }
    if ((gPauseResult == 1 && riderIndex == gPlayer1Craft) || (gPlayers == 2 && gPauseResult == 2 && riderIndex == gPlayer2Craft)) {
        if (rider->retired == NOT_RETIRED) {
            Race_RetireRider(rider);
        }
        return;
    }
    if (gScreen == 1 && rider->finished == 0 && rider->retired == NOT_RETIRED && gRaceClockStopped == 0 && gRaceSettled == 0) {
        rider->currentLapTime += 50;
        if (rider->currentLapTime >= 599999) {
            rider->currentLapTime = 599999;
        }
        rider->raceTime += 50;
        if (rider->raceTime >= 599999) {
            rider->raceTime = 599999;
            if (gCourseID != DOLPHIN_PARK) {
                Race_RetireRider(rider);
                return;
            }
        }
        rider->clockFrame = gUnpausedFrames & 0xFFFF;
    }
    buoy = rider->nextBuoy;
    lineX = gBuoys[buoy].pos.x - gBuoys[buoy].passX * 50.0f * 0.5f;
    lineZ = gBuoys[buoy].pos.z - gBuoys[buoy].passZ * 50.0f * 0.5f;
    if (gBuoys[buoy].isGate == 1) {
        gateDirX = gBuoys[buoy].left.x - gBuoys[buoy].right.x;
        gateDirZ = gBuoys[buoy].left.z - gBuoys[buoy].right.z;
        if ((d1 = sqrtf(gateDirX * gateDirX + gateDirZ * gateDirZ)) > 0.0f) {
            gateDirX /= d1;
            gateDirZ /= d1;
        }
        x = gRiderPosX - gBuoys[buoy].right.x;
        z = gRiderPosZ - gBuoys[buoy].right.z;
        dist = x * gateDirX + z * gateDirZ;
        near = dist >= 0.0f && dist <= d1;
        if (gGateOpenSide == 0) {
            insideGate = dist <= gBuoys[buoy].halfWidth * 2 + gGateTolerance;
        } else {
            insideGate = -gGateTolerance <= dist;
        }
    } else if (gBuoys[buoy].type == 8 || gBuoys[buoy].type == 9) {
        d1 = (gRiderPosZ - gBuoys[buoy].pos.z) * gBuoys[buoy].sideZ +
             gBuoys[buoy].sideX * (gRiderPosX - gBuoys[buoy].pos.x);
        d1 = ABS(d1);
        if (d1 <= gBuoys[buoy].halfWidth) {
            near = 1;
        } else {
            near = 0;
        }
    }
    dirX = gBuoys[buoy].dirX;
    dirZ = gBuoys[buoy].dirZ;
    dx = gRiderPosX - lineX;
    dz = gRiderPosZ - lineZ;
    d1 = dx * dx + dz * dz;
    d1 = sqrtf(d1);
    if (d1 > 0.0f) {
        dx /= d1;
        dz /= d1;
    }
    if (rider->passSide == -1 && dirX * dx + dirZ * dz > 0.0f) {
        if (dirZ * dx + -(dirX * dz) >= 0.0f) {
            rider->passSide = 1;
        } else {
            rider->passSide = 0;
        }
    } else if (dirX * dx + dirZ * dz <= 0.0f) {
        rider->passSide = -1;
    }
    if (rider->passArmed == 0 && rider->passSide == -1) {
        rider->passArmed = 1;
    }
    Course_FindZones(gRiderPosX, gRiderPosZ, &zoneA0, &zoneA1);
    Course_FindZones(gBuoys[buoy].pos.x, gBuoys[buoy].pos.z, &zoneB0, &zoneB1);
    if (zoneA0 != -1 && (zoneA0 == zoneB0 || zoneA0 == zoneB1)) {
        sameZone = 1;
    } else if (zoneA1 != -1 && (zoneA1 == zoneB0 || zoneA1 == zoneB1)) {
        sameZone = 1;
    } else {
        sameZone = 0;
    }
    passed = 0;
    rider->buoyResult = BUOY_NONE;
    if (rider->passArmed != 0 && rider->passSide >= 0) {
        type = gBuoys[buoy].type;
        if (rider->lapCount != rider->progressLap) {
            rider->passArmed = 0;
        } else if (gBuoys[buoy].isGate == 1 && insideGate == 0) {
            rider->passArmed = 0;
        } else if (gBuoys[buoy].isActive != 0 && sameZone == 0) {
            rider->passArmed = 0;
        } else if (gCourseID == MARINE_FORTRESS && gGameMode != 11 && gBuoys[buoy].type == 4 && sameZone == 0) {
            rider->passArmed = 0;
        } else {
            passed = 1;
            rider->missedGate = 0;
            if (gBuoys[buoy].isGate == 0 && rider->finished == 0 && rider->retired == NOT_RETIRED && type != 8 && type != 9) {
                if ((type == 0 && rider->passSide == 0) || (type == 1 && rider->passSide == 1)) {
                    if (gBuoys[buoy].isActive != 0) {
                        if (rider->power < 5) {
                            rider->power++;
                            rider->powerGained = 1;
                        }
                        rider->buoyResult = BUOY_PASSED;
                        if (isPlayer) {
                            soundArg = (gPlayers == 2 && riderIndex == gPlayer2Craft) ? 0x80 : 0;
                            if (type == 0) {
                                Audio_PlayEvent(0x26, soundArg);
                            } else {
                                Audio_PlayEvent(0x27, soundArg);
                            }
                        }
                    }
                } else if (type == 0 || type == 1) {
                    if (gBuoyMissesOn != 0 && gScreen == 1 && gBuoys[buoy].isActive != 0) {
                        if (isPlayer) {
                            rider->missesThisLap++;
                            rider->totalMisses++;
                        }
                        if (rider->totalMisses >= gMaxMisses) {
                            rider->outOfMisses = 1;
                            if (isPlayer && gMaxMisses == 0) {
                                Race_RetireRider(rider);
                                return;
                            }
                        }
                        rider->buoyResult = BUOY_MISSED;
                        if (isPlayer) {
                            soundArg = gMaxMisses - rider->totalMisses;
                            if (soundArg < 0) {
                                soundArg = 0;
                            }
                            if (gPlayers == 2 && riderIndex == gPlayer2Craft) {
                                soundArg += 0x80;
                            }
                            if (type == 0) {
                                Audio_PlayEvent(0x29, soundArg);
                            } else {
                                Audio_PlayEvent(0x28, soundArg);
                            }
                        }
                    }
                }
            }
            rider->nextBuoy = gBuoys[buoy].next;
            if (sameZone) {
                rider->nearestBuoy = buoy;
            }
            rider->passSide = -1;
            rider->passArmed = 1;
            if (gCourseID == MARINE_FORTRESS && gDifficulty > 0 && gFortressGateRising == 0 && rider->lapCount >= 2 &&
                ((gReverseCourses == 0 && gBuoys[buoy].type == 6) || gReverseCourses != 0)) {
                gFortressGateRising = 1;
                x = gCourseObjects[gFortressGateObject].pos.x - gCameras[gCameraIndexP1].eye.x;
                z = gCourseObjects[gFortressGateObject].pos.z - gCameras[gCameraIndexP1].eye.z;
                if (x * x + z * z < 16000000.0f) {
                    Sfx_PlayBarrier();
                } else if (gPlayers == 2) {
                    x = gCourseObjects[gFortressGateObject].pos.x - gCameras[gCameraIndexP2].eye.x;
                    z = gCourseObjects[gFortressGateObject].pos.z - gCameras[gCameraIndexP2].eye.z;
                    if (x * x + z * z < 16000000.0f) {
                        Sfx_PlayBarrier();
                    }
                }
            }
        }
    }
    if (passed && rider->outOfMisses == 0 && rider->finished == 0 && rider->retired == NOT_RETIRED && gCourseID != DOLPHIN_PARK) {
        if (gBuoys[buoy].isGate == 1 && rider->lapCount > 0) {
            x = gRiderPosX - gBuoys[buoy].pos.x;
            z = gRiderPosZ - gBuoys[buoy].pos.z;
            dist = x * dirX + z * dirZ;
            d1 = dist;
            d1 = ABS(d1);
            prevX = gCrafts[riderIndex].prevPosX - gBuoys[buoy].pos.x;
            prevZ = gCrafts[riderIndex].prevPosZ - gBuoys[buoy].pos.z;
            d2 = prevX * dirX + prevZ * dirZ;
            d2 = ABS(d2);
            d1 = d1 / (d1 + d2);
            msPastLine = d1 * 50.0f;
            if (gBuoys[buoy].type == 3) {
                rider->splitIndex = 0;
            }
            time = rider->raceTime - msPastLine;
            rider->splitTime[rider->lapCount - 1][rider->splitIndex] = time;
            if (gScreen == 1 && D_801C1FC4 == 0 && gPlayerDone == 0 && (buoy != gFinishBuoy || rider->lapCount < gLapCount)) {
                if (gGameMode == 0 && gReverseCourses == 0 && buoy == gFinishBuoy && rider->lapCount < 3) {
                    recordSplit = gRecordSplits[gCourseID][rider->lapCount - 1];
                    if (recordSplit > 0) {
                        if (recordSplit < time) {
                            rider->splitDiffKind = SPLIT_DIFF_BEHIND;
                            rider->splitDiff = time - recordSplit;
                        } else {
                            rider->splitDiffKind = SPLIT_DIFF_AHEAD;
                            rider->splitDiff = recordSplit - time;
                        }
                        rider->splitDiffTimer = 40;
                    }
                } else if (gGameMode == 4 || gGameMode == 1) {
                    rider->splitDiffKind = SPLIT_DIFF_PENDING;
                } else {
                    rider->splitDiffKind = SPLIT_DIFF_NONE;
                }
            }
        }
        if (buoy == gFinishBuoy) {
            if (rider->lapCount > 0) {
                rider->currentLapTime -= msPastLine;
                if (gScreen == 1) {
                    if (rider->lapCount < 10) {
                        rider->lapTime[rider->lapCount - 1] = rider->currentLapTime;
                        rider->lapMisses[rider->lapCount - 1] = rider->missesThisLap;
                    } else {
                        for (j = 0; j < 8; j++) {
                            rider->lapTime[j] = rider->lapTime[j + 1];
                            rider->lapMisses[j] = rider->lapMisses[j + 1];
                        }
                        rider->lapTime[8] = rider->currentLapTime;
                        rider->lapMisses[8] = rider->missesThisLap;
                    }
                    if (rider->currentLapTime < rider->bestLapTime) {
                        rider->bestLapTime = rider->currentLapTime;
                        rider->bestLap = rider->lapCount;
                    }
                    if (gPlayers == 1 && riderIndex == gPlayer1Craft) {
                        if (rider->bestLapTime < gBestLapToBeat) {
                            /* gBestLapToBeat, the word after gFramesSinceFinish */
                            (&gFramesSinceFinish)[1] = rider->bestLapTime;
                            gBeatBestLapNow = 1;
                            if (gGameMode == 0 && rider->lapCount < gLapCount) {
                                gNewBestLap = 1;
                            }
                            if (rider->lapCount < gLapCount) {
                                if (gLapCount == rider->lapCount + 1) {
                                    soundArg = 0x81;
                                } else {
                                    soundArg = 1;
                                }
                                Audio_PlayEvent(0x21, soundArg);
                            }
                        } else if (rider->lapCount < gLapCount) {
                            if (gLapCount == rider->lapCount + 1) {
                                soundArg = 0x80;
                            } else {
                                soundArg = 0;
                            }
                            if (gGameMode == 0 && rider->splitDiffKind == SPLIT_DIFF_AHEAD) {
                                soundArg += 2;
                            }
                            Audio_PlayEvent(0x21, soundArg);
                        }
                    } else if (gPlayers == 2 && isPlayer) {
                        if (rider->lapCount < gLapCount) {
                            if (gLapCount == rider->lapCount + 1) {
                                soundArg = 0x80;
                            } else {
                                soundArg = 0;
                            }
                            Audio_PlayEvent(0x21, soundArg);
                        }
                    }
                }
                rider->currentLapTime = msPastLine;
                if (gCourseID == MARINE_FORTRESS && gDifficulty > 0 && gSkipCourseLists == 0 && rider->lapCount > 0) {
                    rider->buoys = gAltBuoys;
                }
                if (gCourseID == SOUTHERN_ISLAND && isPlayer && gTideLap < rider->lapCount) {
                    gTideLap++;
                }
                if (isPlayer && rider->lapCount < gLapCount) {
                    switch (rider->racePosition) {
                        case 0:
                            Sfx_PlayCrowd(2);
                            break;
                        case 1:
                            Sfx_PlayCrowd(1);
                            break;
                        case 2:
                            Sfx_PlayCrowd(0);
                            break;
                    }
                }
                if (rider->lapCount >= gLapCount && gNoLapLimit == 0 && gRaceSettled == 0) {
                    rider->finished = 1;
                    rider->progress = gFinishProgress;
                    gFinishProgress -= 10000.0f;
                    prev = gLapCount;
                    if (prev >= 10) {
                        prev = 9;
                    }
                    rider->raceTime = 0;
                    for (i = 0; i < prev; i++) {
                        rider->raceTime += rider->lapTime[i];
                    }
                    if (!isPlayer) {
                        rider->power = 0;
                    }
                }
            }
            if (gNoLapLimit == 0 || rider->lapCount == 0) {
                if (rider->lapCount < gLapCount) {
                    rider->lapCount++;
                    rider->progressLap = rider->lapCount;
                }
            }
            rider->missesThisLap = 0;
            for (j = 1; j < gBuoyCount; j++) {
                rider->passedBuoy[j] = 0;
            }
            if (rider->lapCount >= 2 && rider->finished == 0) {
                rider->lapMessagePending = 1;
            }
        }
        rider->passedBuoy[buoy] = 1;
    }
    if (rider->shownPower != rider->power) {
        rider->shownPower += (rider->power - rider->shownPower == 0) ? 0 : (rider->power - rider->shownPower > 0) ? 1 : -1;
    }
    if (gScreen != 1 || gCourseID == DOLPHIN_PARK) {
        rider->courseSegment = 0;
        rider->progress = 0;
        gSegmentDistance[riderIndex] = 0;
        return;
    }
    x = gRiderPosX - gBuoys[gFinishBuoy].pos.x;
    z = gRiderPosZ - gBuoys[gFinishBuoy].pos.z;
    next1 = gBuoys[rider->nearestBuoy].next;
    next2 = gBuoys[next1].next;
    next3 = gBuoys[next2].next;
    next4 = gBuoys[next3].next;
    inFront = x * gBuoys[gFinishBuoy].dirX + z * gBuoys[gFinishBuoy].dirZ > 0.0f;
    i = 0;
    nearStart = gFinishBuoy == rider->nearestBuoy || next1 == gFinishBuoy;
    if (gCourseID == SUNSET_BAY) {
        nearStart = nearStart || next2 == gFinishBuoy || next3 == gFinishBuoy || next4 == gFinishBuoy;
    }
    if (Race_IsSameZone(gRiderPosX, gRiderPosZ, gBuoys[gFinishBuoy].pos.x, gBuoys[gFinishBuoy].pos.z) && nearStart) {
        if (inFront && rider->pastStartLine == 0 && rider->progressLap < rider->lapCount) {
            rider->progressLap++;
        } else if (!inFront && rider->pastStartLine != 0 && rider->progressLap > -50) {
            rider->progressLap--;
        }
    }
    rider->pastStartLine = inFront;
    cur = rider->nearestBuoy;
    dot = 0.0f;
    dist = 0.0f;
    for (; i < gBuoyCount; i++, cur = gBuoys[cur].prev) {
        dx = gRiderPosX - gBuoys[cur].pos.x;
        dz = gRiderPosZ - gBuoys[cur].pos.z;
        if (dx * gBuoys[cur].dirX + dz * gBuoys[cur].dirZ <= 0.0f) {
            continue;
        }
        next = gBuoys[cur].next;
        if (gCourseID == MARINE_FORTRESS && gBuoys[cur].type == 4 && gBuoys[cur].use == 1 &&
            Course_IsGuideOff(gRiderPosX, gRiderPosZ)) {
            prev = gBuoys[cur].prev;
        } else {
            prev = cur;
        }
        dirX = gBuoys[next].pos.x - gBuoys[prev].pos.x;
        dirZ = gBuoys[next].pos.z - gBuoys[prev].pos.z;
        d1 = sqrtf(dirX * dirX + dirZ * dirZ);
        dist = d1;
        if (d1 > 0.0f) {
            dirX /= d1;
            dirZ /= d1;
        }
        dot = dx * dirX + dz * dirZ;
        break;
    }
    rider->courseSegment = cur;
    if (dist > 0.0f) {
        d1 = dot / dist;
    } else {
        d1 = 0.0f;
    }
    if (d1 >= 1.0f) {
        d1 = 1.0f;
    }
    if (rider->finished == 0 && rider->retired == NOT_RETIRED) {
        rider->progress = (f32) (rider->progressLap * 1000 + cur * 10) + d1;
        gSegmentDistance[riderIndex] = dot;
    }
    len = len + ABS(len);
}

/* End the race for riders who are still on the course: estimate their times from the distance left, at a speed
   of 80 minus 5 for each position, and make times and positions agree. */
void Race_SettleResults(void) {
    s32 i;
    f32 distance;
    f32 speed;
    RaceRider *rider;
    s32 j;
    s32 temp;

    if (gRaceSettled == 0) {
        gRaceSettled = 1;
        rider = gRaceRiders;
        for (i = 0; i < gRiders; i++, rider++) {
            if (rider->finished == 0 && rider->retired == NOT_RETIRED) {
                j = rider->nextBuoy;
                temp = gBuoys[j].prev;
                distance = (gCrafts[i].posX - gBuoys[temp].pos.x) * gBuoys[temp].dirX
                    + (gCrafts[i].posZ - gBuoys[temp].pos.z) * gBuoys[temp].dirZ;
                if (distance < 0.0f) {
                    distance = 0.0f;
                }
                distance = 1.0f - distance / gBuoys[temp].nextDist;
                if (distance < 0.0f) {
                    distance = 0.0f;
                }
                distance *= 20.0f;
                speed = 80.0f - rider->racePosition * 5.0f;
                temp = rider->lapCount;
                while (gBuoys[j].type != 3 || temp < gLapCount) {
                    if (gBuoys[j].type == 3) {
                        temp++;
                    }
                    distance += gBuoys[j].nextDist;
                    j = gBuoys[j].next;
                }
                rider->raceTime += distance / (speed / 1.8f) * 50.0f;
            }
        }
        for (i = 0; i < gRiders; i++) {
            if (gRaceRiders[i].raceTime >= 600000) {
                gRaceRiders[i].raceTime = 599999;
            }
            if (gRaceRiders[i].finished == 0 && gRaceRiders[i].retired == NOT_RETIRED) {
                for (j = 0; j < gRiders; j++) {
                    if (gRaceRiders[j].finished == 0 && gRaceRiders[j].retired == NOT_RETIRED && j != i) {
                        if (gRaceRiders[i].racePosition < gRaceRiders[j].racePosition && gRaceRiders[j].raceTime < gRaceRiders[i].raceTime) {
                            temp = gRaceRiders[i].racePosition;
                            gRaceRiders[i].racePosition = gRaceRiders[j].racePosition;
                            gRaceRiders[j].racePosition = temp;
                        }
                    }
                }
            }
        }
        if (gCourseID != DOLPHIN_PARK) {
            for (i = 0; i < gRiders; i++) {
                gRiderPositions[i] = gRaceRiders[i].racePosition;
            }
        }
    }
}

/* Two players: the distance along the course between them. */
void Race_UpdateRivalGap(void) {
    RaceRider *player1;
    RaceRider *player2;
    s32 lap1;
    s32 lap2;
    s32 buoy1;
    s32 buoy2;
    s32 limit;
    f32 distance;

    limit = gBuoyCount;
    distance = 0.0f;
    player1 = &gRaceRiders[gPlayer1Craft];
    player2 = &gRaceRiders[gPlayer2Craft];
    lap1 = player1->lapCount;
    lap2 = player2->lapCount;
    buoy1 = player1->nextBuoy;
    buoy2 = player2->nextBuoy;
    if (player2->racePosition >= player1->racePosition) {
        while ((lap1 != lap2 || buoy1 != buoy2) && limit-- > 0) {
            distance += gBuoys[buoy2].nextDist;
            if (gBuoys[buoy2].type == 3) {
                lap2++;
            }
            buoy2 = gBuoys[buoy2].next;
        }
        player1->gapToRival = -distance;
        player2->gapToRival = distance;
    } else {
        while ((lap1 != lap2 || buoy1 != buoy2) && limit-- > 0) {
            distance += gBuoys[buoy1].nextDist;
            if (gBuoys[buoy1].type == 3) {
                lap1++;
            }
            buoy1 = gBuoys[buoy1].next;
        }
        player1->gapToRival = distance;
        player2->gapToRival = -distance;
    }
}

/* One update of the rider in stunt mode: time left, points for tricks, gates, and the finish. A trick scores
   when it ends. The same trick scores only 10 if it is repeated before the next gate. */
void Stunt_UpdateRider(s32 riderIndex) {
    s32 passed;
    s32 n;
    s32 k;
    s32 j;
    s32 m;
    s32 msPastLine;
    s32 bonus;
    s32 timePoints;
    s32 stunt;
    s32 time;
    s32 limit;
    s32 buoy;
    s32 pad2[3];
    s32 insideGate;
    f32 d;
    f32 side;
    f32 b;
    f32 prevX;
    f32 prevZ;
    s32 pad3;
    f32 dx;
    f32 dz;
    Craft *craft;
    RaceRider *rider;
    s32 isHuman;
    Buoy *gate;

    bonus = riderIndex;
    isHuman = riderIndex == gPlayer1Craft || (gPlayers == 2 && riderIndex == gPlayer2Craft); /* never read */
    rider = &gRaceRiders[riderIndex];
    rider->powerGained = 0;
    if (gCourseID == COURSE_RIDER_SELECT && riderIndex == gPlayer2Craft) {
        rider->buoys = gAltBuoys;
    }
    if ((gPauseResult == 1 && riderIndex == gPlayer1Craft) || (gPlayers == 2 && gPauseResult == 2 && riderIndex == gPlayer2Craft)) {
        if (rider->retired == NOT_RETIRED) {
            Race_RetireRider(rider);
        }
        return;
    }
    if (gFinalTrickTimer > 0) {
        gFinalTrickTimer--;
        if (gFinalTrickTimer <= 0) {
            Popup_AddScore(2, gFinalTrickPoints, 1);
            gFinalTrickPoints = 0;
        }
    }
    if (rider->finished == 0 && rider->retired == NOT_RETIRED && gRaceClockStopped == 0 && gRaceSettled == 0) {
        rider->currentLapTime += 50;
        if (rider->currentLapTime >= 299999) {
            rider->currentLapTime = 299999;
        }
        rider->raceTime += 50;
        if (rider->raceTime >= 299999) {
            rider->raceTime = 299999;
        }
        rider->clockFrame = gUnpausedFrames & 0xFFFF;
        rider->timeLeft -= 50;
        if (rider->timeLeft <= 0) {
            rider->timeLeft = 0;
        }
        if (rider->timeLeft <= 0) {
            rider->framesWithoutTime++;
            if (gCrafts[riderIndex].frameSpeed * 1.8f < 10.0f || rider->framesWithoutTime > 200) {
                Race_RetireRider(rider);
                return;
            }
        } else {
            rider->framesWithoutTime = 0;
        }
    }
    if (rider->shownPower != rider->power) {
        rider->shownPower += (rider->power - rider->shownPower == 0) ? 0 : ((rider->power - rider->shownPower > 0) ? 1 : -1);
    }
    if (rider->finished == 0 && rider->retired == NOT_RETIRED) {
        craft = &gCrafts[bonus];
        bonus = 0;
        stunt = craft->stunt;
        if (stunt == STUNT_ROLL_LEFT) {
            gAirStunt = 1;
        } else if (stunt == STUNT_ROLL_RIGHT) {
            gAirStunt = 2;
        } else if (stunt == STUNT_BACKFLIP) {
            gAirStunt = 3;
        } else if (stunt == STUNT_LANDED) {
            bonus = gCrafts[gPlayer1Craft].stuntTurn * 14.3f;
            if (bonus > 0) {
                switch (gAirStunt) {
                case 1:
                    gDidRollLeft = 1;
                    break;
                case 2:
                    gDidRollRight = 1;
                    break;
                case 3:
                    gDidBackflip = 1;
                    break;
                }
            }
            gAirStunt = 0;
        } else if (stunt == STUNT_LANDED_HANGING) {
            bonus = gCrafts[gPlayer1Craft].stuntTurn * 7.15f;
            gAirStunt = 0;
        } else if (stunt == STUNT_THROWN) {
            gAirStunt = 0;
        } else if (gAirStunt == 0 && gLastStunt != STUNT_NONE && stunt == STUNT_NONE) {
            switch (gLastStunt) {
            case STUNT_HANDSTAND:
                if (gHandstandUsed == 0) {
                    gHandstandUsed = 1;
                    bonus = gPendingTrickPoints;
                } else {
                    bonus = 10;
                }
                gAirStunt = 0;
                gDidHandstand = 1;
                break;
            case STUNT_RIDE_BACKWARDS:
                if (gRideBackwardsUsed == 0) {
                    gRideBackwardsUsed = 1;
                    bonus = gPendingTrickPoints;
                } else {
                    bonus = 10;
                }
                gAirStunt = 0;
                gDidRideBackwards = 1;
                break;
            case STUNT_STAND:
                if (gStandUsed == 0) {
                    gStandUsed = 1;
                    bonus = gPendingTrickPoints;
                } else {
                    bonus = 10;
                }
                gAirStunt = 0;
                gDidStand = 1;
                break;
            case STUNT_DIVE:
                if (gDiveUsed == 0) {
                    gDiveUsed = 1;
                    bonus = gPendingTrickPoints;
                } else {
                    bonus = 10;
                }
                gAirStunt = 0;
                gDidDive = 1;
                break;
            }
        } else if (gLastStunt == STUNT_STAND && stunt == STUNT_SOMERSAULT) {
            if (gStandUsed == 0) {
                gStandUsed = 1;
                bonus += gPendingTrickPoints + gTrickPoints[8];
            } else {
                bonus = 10;
            }
            gAirStunt = 0;
            gDidStand = 1;
            gDidSomersault = 1;
        }
        if (bonus > 0) {
            Popup_AddScore(2, bonus, 0);
            gPendingTrickPoints = 0;
        }
        if (gAirStunt == 0) {
            switch (stunt) {
            case STUNT_HANDSTAND:
                if (gLastStunt == STUNT_NONE) {
                    gPendingTrickPoints += gTrickPoints[0];
                } else {
                    gPendingTrickPoints += gTrickPoints[1];
                }
                break;
            case STUNT_RIDE_BACKWARDS:
                if (gLastStunt == STUNT_NONE) {
                    gPendingTrickPoints += gTrickPoints[2];
                } else {
                    gPendingTrickPoints += gTrickPoints[3];
                }
                break;
            case STUNT_ROLL_LEFT:
            case STUNT_ROLL_RIGHT:
                gPendingTrickPoints += gTrickPoints[4];
                break;
            case STUNT_BACKFLIP:
                gPendingTrickPoints += gTrickPoints[5];
                break;
            case STUNT_STAND:
                if (gLastStunt == STUNT_NONE) {
                    gPendingTrickPoints += gTrickPoints[6];
                } else {
                    gPendingTrickPoints += gTrickPoints[7];
                }
                break;
            case STUNT_DIVE:
                if (gLastStunt == STUNT_NONE) {
                    gPendingTrickPoints += gTrickPoints[9];
                } else {
                    gPendingTrickPoints += gTrickPoints[10];
                }
                break;
            default:
                gPendingTrickPoints = 0;
                break;
            }
        } else {
            switch (gAirStunt) {
            case 1:
            case 2:
                gPendingTrickPoints += gTrickPoints[4];
                break;
            case 3:
                gPendingTrickPoints += gTrickPoints[5];
                break;
            }
        }
        gLastStunt = stunt;
    }
    buoy = rider->nextBuoy;
    gate = &gBuoys[buoy];
    if (gate->isGate == 1) {
        dx = gRiderPosX - gate->right.x;
        dz = gRiderPosZ - gate->right.z;
        d = gate->sideX * dx + dz * gate->sideZ;
        insideGate = d >= 0.0f && d <= 2.0f * gate->halfWidth;
    }
    dx = gRiderPosX - gate->pos.x;
    dz = gRiderPosZ - gate->pos.z;
    d = sqrtf(dx * dx + dz * dz);
    if (d > 0.0f) {
        dx /= d;
        dz /= d;
    }
    d = gate->dirX * dx + gate->dirZ * dz;
    side = gate->dirZ * dx - gate->dirX * dz;
    passed = 0;
    if (rider->passSide == -1 && d > 0.0f) {
        if (side >= 0.0f) {
            rider->passSide = 1;
        } else {
            rider->passSide = 0;
        }
    } else if (d <= 0.0f) {
        rider->passSide = -1;
    }
    if (rider->passArmed == 0 && rider->passSide == -1) {
        rider->passArmed = 1;
    }
    rider->buoyResult = BUOY_NONE;
    if (rider->passArmed != 0 && rider->passSide >= 0) {
        if (gate->isGate == 1 && !insideGate) {
            rider->passArmed = 0;
            rider->missedGate = 1;
        } else {
            passed = 1;
            rider->missedGate = 0;
        }
    }
    if (passed) {
        rider->nextBuoy = gate->next;
        rider->passSide = -1;
        rider->passArmed = 1;
    }
    if (passed && rider->finished == 0 && rider->retired == NOT_RETIRED) {
        if (gate->isGate == 1 && rider->lapCount > 0) {
            if (buoy != gFinishBuoy) {
                gHandstandUsed = gRideBackwardsUsed = gStandUsed = gDiveUsed = 0;
            }
            dx = gRiderPosX - gate->pos.x;
            dz = gRiderPosZ - gate->pos.z;
            d = gate->dirX * dx + dz * gate->dirZ;
            d = ABS(d);
            prevX = gCrafts[riderIndex].prevPosX - gate->pos.x;
            prevZ = gCrafts[riderIndex].prevPosZ - gate->pos.z;
            b = gate->dirX * prevX + prevZ * gate->dirZ;
            b = ABS(b);
            d = d / (d + b);
            msPastLine = d * 50.0f;
            time = rider->raceTime - msPastLine;
            rider->splitTime[rider->lapCount - 1][rider->splitIndex] = time;
            timePoints = rider->timeLeft + msPastLine / 2;
            timePoints /= 100;
            timePoints *= gTimePoints;
            rider->framesWithoutTime = 0;
            if (timePoints > 0) {
                if (buoy == gFinishBuoy) {
                    k = 1;
                } else {
                    k = 0;
                }
                Popup_AddScore(1, timePoints, k);
            }
            if (buoy == gFinishBuoy) {
                gFinalTimePoints = timePoints;
            }
            if (buoy != gFinishBuoy) {
                passed = gStuntTimeLimits[gCourseID][rider->splitIndex];
                rider->timeLeft = passed * 1000;
                gTimeExtendTimer = 20;
                n = (gPlayers == 2 && riderIndex == gPlayer2Craft) ? 0x80 : 0; /* never read; without it gFinalTrickTimer gets another register */
                Audio_PlayEvent(0x33, 0);
            }
            rider->splitIndex++;
            if (gate->type == 3) {
                rider->splitIndex = 0;
            }
        }
        if (buoy == gFinishBuoy) {
            if (rider->lapCount > 0) {
                rider->currentLapTime = msPastLine;
                if (rider->lapCount >= gLapCount && gNoLapLimit == 0) {
                    rider->finished = 1;
                    if (gPendingTrickPoints > 0) {
                        switch (stunt) {
                        case STUNT_HANDSTAND:
                            gDidHandstand = 1;
                            break;
                        case STUNT_RIDE_BACKWARDS:
                            gDidRideBackwards = 1;
                            break;
                        case STUNT_STAND:
                            gDidStand = 1;
                            break;
                        case STUNT_SOMERSAULT:
                            gDidStand = 1;
                            gDidSomersault = 1;
                            break;
                        case STUNT_DIVE:
                            gDidDive = 1;
                            break;
                        }
                        if ((stunt == STUNT_HANDSTAND && gHandstandUsed != 0) || (stunt == STUNT_RIDE_BACKWARDS && gRideBackwardsUsed != 0) || (stunt == STUNT_STAND && gStandUsed != 0) || (stunt == STUNT_SOMERSAULT && gStandUsed != 0) || (stunt == STUNT_DIVE && gDiveUsed != 0)) {
                            gFinalTrickPoints = 10;
                        } else {
                            gFinalTrickPoints = gPendingTrickPoints;
                        }
                        gFinalTrickTimer = 20;
                        gPendingTrickPoints = 0;
                    } else {
                        gFinalTrickPoints = 0;
                    }
                    if (gDolphinConditionMet == 0 && gCourseID == DOLPHIN_PARK && gRingsPassed >= gRingCount && gDidHandstand != 0 && gDidRideBackwards != 0 && gDidStand != 0 && gDidSomersault != 0 && gDidDive != 0 && gDidRollLeft != 0 && gDidRollRight != 0 && gDidBackflip != 0) {
                        gDolphinConditionMet = 1;
                        do {
                            ("dolphin condition full at goal\n"); /* debug print compiled out: the string stays in .rodata */
                        } while (0);
                    }
                    k = gLapCount;
                    if (k >= 10) {
                        k = 9;
                    }
                    rider->raceTime = 0;
                    for (m = 0; m < k; m++) {
                        rider->raceTime += rider->lapTime[m];
                    }
                    gStuntRecordRank = 0;
                    timePoints = gStuntScore + gFinalTrickPoints + gFinalTimePoints;
                    if (gRecordsDisabled == 0) {
                        for (m = 0; m < 3; m++) {
                            if (gStuntRecords[gCourseID][m].score < timePoints) {
                                gStuntRecordRank = m + 1;
                                break;
                            }
                        }
                    }
                    k = (gStuntRecordRank == 1) ? 0 : 1;
                    if (gDolphinUnlocked == 0 && gDolphinConditionMet != 0) {
                        k += 0x80;
                    }
                    Audio_FadeOutScene(6);
                    Audio_SetScene(6, k);
                }
            }
            if (gNoLapLimit == 0 || rider->lapCount == 0) {
                if (rider->lapCount < gLapCount) {
                    rider->lapCount++;
                }
            }
            rider->progressLap = rider->lapCount;
            for (j = 1; j < gBuoyCount; j++) {
                rider->passedBuoy[j] = 0;
            }
        }
        rider->passedBuoy[buoy] = 1;
    }
    if (gDolphinConditionMet == 0 && gCourseID == DOLPHIN_PARK && gRingsPassed >= gRingCount && gDidHandstand != 0 && gDidRideBackwards != 0 && gDidStand != 0 && gDidSomersault != 0 && gDidDive != 0 && gDidRollLeft != 0 && gDidRollRight != 0 && gDidBackflip != 0) {
        gDolphinConditionMet = 1;
        do {
            ("dolphin condition full\n");
        } while (0);
    }
}

/* One update of the whole race: every rider, new records, positions, time differences to a rival, and then the
   displays that depend on them. */
void Race_Update(void) {
    s32 i;
    s32 j;
    s32 temp;
    s32 rank;
    s32 time;
    s32 rivalTime;
    RaceRider *rider;
    ScorePopup *popup;

    gRaceUpdateTime = osGetTime();
    if (gCurrentPauseMenuOption != -1) {
        return;
    }
    if (gGameMode == 0xB) {
        for (i = 0; i < gRiders; i++) {
            Race_LocateRider(i);
            Stunt_UpdateRider(i);
        }
        rank = 1;
        for (popup = gScorePopups; popup < &gScorePopups[4]; popup++) {
            if (popup->kind != 0) {
                rank = 0;
                break;
            }
        }
        if (gPlayerDone == 0 && gRaceRiders[gPlayer1Craft].finished != 0 && gScreen == 1 && gRecordsDisabled == 0 && gFinalTrickPoints == 0 && rank) {
            gPlayerDone = 1;
            gStuntRecordRank = 0;
            for (i = 0; i < 3; i++) {
                if (gStuntRecords[gCourseID][i].score < gStuntScore) {
                    gStuntRecordRank = i + 1;
                    for (j = 2; j > i; j--) {
                        gStuntRecords[gCourseID][j] = gStuntRecords[gCourseID][j - 1];
                    }
                    gStuntRecords[gCourseID][i].score = gStuntScore;
                    gStuntRecords[gCourseID][i].rider = gRacerRiders;
                    gStuntRecords[gCourseID][i].customMachine = gUseCustomWatercraft;
                    break;
                }
            }
        }
    } else {
        for (i = 0; i < gRiders; i++) {
            Race_LocateRider(i);
            Race_UpdateRider(i);
        }
        if (gScreen == 1 && gGameMode == 4) {
            for (i = 0; i < gRiders; i++) {
                if (gRaceRiders[i].finished != 0 && gRaceRiders[i].retired == NOT_RETIRED && gRaceRiders[i].finishChecked == 0) {
                    gRaceRiders[i].finishChecked = 1;
                    for (j = 0; j < gRiders; j++) {
                        if (gRaceRiders[j].finished != 0 && gRaceRiders[j].retired == NOT_RETIRED && j != i) {
                            if (gRaceRiders[i].progress < gRaceRiders[j].progress && gRaceRiders[i].raceTime < gRaceRiders[j].raceTime) {
                                temp = gRaceRiders[i].progress;
                                gRaceRiders[i].progress = gRaceRiders[j].progress;
                                gRaceRiders[j].progress = temp;
                                do {
                                    ("rank value adjust\n"); /* debug print compiled out: the string stays in .rodata */
                                } while (0);
                            } else if (gRaceRiders[i].raceTime == gRaceRiders[j].raceTime && gRaceRiders[i].racePosition < gRaceRiders[j].racePosition && j != gPlayer1Craft) {
                                gRaceRiders[j].raceTime++;
                                do {
                                    ("simultaneously goal !!\n");
                                } while (0);
                            }
                        }
                    }
                }
            }
        }
        if (gPlayerDone == 0 && gRaceRiders[gPlayer1Craft].finished != 0 && gScreen == 1 && gPlayers == 1 && gRecordsDisabled == 0) {
            gPlayerDone = 1;
            rider = &gRaceRiders[gPlayer1Craft];
            if (gReverseCourses == 0) {
                if (rider->bestLapTime < gLapRecords[gCourseID].time) {
                    gLapRecords[gCourseID].time = rider->bestLapTime;
                    gLapRecords[gCourseID].rider = gRacerRiders;
                    gLapRecords[gCourseID].customMachine = gUseCustomWatercraft;
                    gLapRecords[gCourseID].difficulty = gDifficulty;
                    gIsNewLapRecord = 1;
                }
                for (i = 0; i < 3; i++) {
                    if (rider->raceTime < gTimeRecords[gCourseID][i].time) {
                        gTimeRecordRank = i + 1;
                        for (j = 2; j > i; j--) {
                            gTimeRecords[gCourseID][j] = gTimeRecords[gCourseID][j - 1];
                        }
                        gTimeRecords[gCourseID][i].time = rider->raceTime;
                        gTimeRecords[gCourseID][i].rider = gRacerRiders;
                        gTimeRecords[gCourseID][i].customMachine = gUseCustomWatercraft;
                        gTimeRecords[gCourseID][i].difficulty = gDifficulty;
                        if (i + 1 == 1) {
                            for (j = 0; j < 9; j++) {
                                gRecordSplits[gCourseID][j] = rider->splitTime[j][0];
                            }
                        }
                        break;
                    }
                }
            } else {
                if (rider->raceTime < gReverseRecords[gCourseID].time) {
                    gReverseRecords[gCourseID].time = rider->raceTime;
                    gReverseRecords[gCourseID].rider = gRacerRiders;
                    gReverseRecords[gCourseID].customMachine = gUseCustomWatercraft;
                    gReverseRecords[gCourseID].difficulty = gDifficulty;
                    gTimeRecordRank = 1;
                }
            }
            gTimeRecordRanks[gCourseID] = gTimeRecordRank;
            gNewLapRecords[gCourseID] = gIsNewLapRecord;
        }
    }
    rank = gRaceRiders[gPlayer1Craft].racePosition;
    if (gScreen == 1 && gRaceSettled == 0 && gStartPhase == 3 && (gGameMode == 4 || gGameMode == 1)) {
        for (i = 0; i < gRiders; i++) {
            gRidersByPosition[i] = i;
        }
        for (i = 0; i < gRiders - 1; i++) {
            for (j = i + 1; j < gRiders; j++) {
                if (gRaceRiders[gRidersByPosition[i]].progress < gRaceRiders[gRidersByPosition[j]].progress) {
                    temp = gRidersByPosition[i];
                    gRidersByPosition[i] = gRidersByPosition[j];
                    gRidersByPosition[j] = temp;
                }
            }
        }
        for (i = 0; i < gRiders; i++) {
            gRaceRiders[gRidersByPosition[i]].racePosition = i;
        }
    }
    if (gGameMode == 4) {
        for (i = 0; i < gRiders; i++) {
            rider = &gRaceRiders[i];
            if (rider->splitDiffKind == SPLIT_DIFF_PENDING) {
                time = rider->splitTime[rider->lapCount - 2][rider->splitIndex];
                if (i == gPlayer1Craft && rider->racePosition > 0) {
                    for (j = 0; j < gRiders; j++) {
                        if (rider->racePosition - 1 == gRaceRiders[j].racePosition) {
                            break;
                        }
                    }
                    rivalTime = gRaceRiders[j].splitTime[rider->lapCount - 2][rider->splitIndex];
                    if (rivalTime > 0) {
                        rider->splitDiffKind = SPLIT_DIFF_BEHIND;
                        rider->splitDiff = time - rivalTime;
                        rider->splitDiffTimer = 40;
                        rider->splitRival = j;
                        if (rider->racePosition == 1) {
                            Audio_PlayLeadVoice(-((rider->splitDiff + 500) / 1000));
                        }
                    } else {
                        rider->splitDiffKind = SPLIT_DIFF_NONE;
                    }
                } else if (i != gPlayer1Craft && gRaceRiders[gPlayer1Craft].racePosition < rider->racePosition) {
                    rivalTime = gRaceRiders[gPlayer1Craft].splitTime[rider->lapCount - 2][rider->splitIndex];
                    if (rivalTime > 0) {
                        rider->splitDiffKind = SPLIT_DIFF_BEHIND;
                        rider->splitDiff = time - rivalTime;
                        rider->splitDiffTimer = 40;
                        if (gRaceRiders[gPlayer1Craft].racePosition == 0 && rider->racePosition == 1) {
                            Audio_PlayLeadVoice((rider->splitDiff + 500) / 1000);
                        }
                    } else {
                        rider->splitDiffKind = SPLIT_DIFF_NONE;
                    }
                } else {
                    rider->splitDiffKind = SPLIT_DIFF_NONE;
                }
            }
        }
    } else if (gGameMode == 1) {
        for (i = 0; i < gRiders; i++) {
            rider = &gRaceRiders[i];
            if (rider->splitDiffKind == SPLIT_DIFF_PENDING) {
                if (rider->racePosition == 1) {
                    time = rider->splitTime[rider->lapCount - 2][rider->splitIndex];
                    if (i == gPlayer1Craft) {
                        rivalTime = gRaceRiders[gPlayer2Craft].splitTime[rider->lapCount - 2][rider->splitIndex];
                        if (rivalTime == 0) {
                            rivalTime = time;
                        }
                        rider->splitDiffKind = SPLIT_DIFF_BEHIND;
                        rider->splitDiff = time - rivalTime;
                        rider->splitDiffTimer = 40;
                        gRaceRiders[gPlayer2Craft].splitDiffKind = SPLIT_DIFF_AHEAD;
                        gRaceRiders[gPlayer2Craft].splitDiff = time - rivalTime;
                        gRaceRiders[gPlayer2Craft].splitDiffTimer = 40;
                        Audio_PlayLeadVoice(-((rider->splitDiff + 500) / 1000));
                    } else {
                        rivalTime = gRaceRiders[gPlayer1Craft].splitTime[rider->lapCount - 2][rider->splitIndex];
                        if (rivalTime == 0) {
                            rivalTime = time;
                        }
                        rider->splitDiffKind = SPLIT_DIFF_BEHIND;
                        rider->splitDiff = time - rivalTime;
                        rider->splitDiffTimer = 40;
                        gRaceRiders[gPlayer1Craft].splitDiffKind = SPLIT_DIFF_AHEAD;
                        gRaceRiders[gPlayer1Craft].splitDiff = time - rivalTime;
                        gRaceRiders[gPlayer1Craft].splitDiffTimer = 40;
                        Audio_PlayLeadVoice(-((rider->splitDiff + 500) / 1000));
                    }
                } else {
                    rider->splitDiffKind = SPLIT_DIFF_NONE;
                }
            }
        }
    }
    if (gGameMode == 1 && gScreen == 1) {
        if (gRaceSettled == 0 && gRaceRiders[gPlayer1Craft].finished != 0 && gRaceRiders[gPlayer2Craft].finished != 0) {
            gRaceSettled = 1;
            if (gRaceRiders[gPlayer1Craft].raceTime <= gRaceRiders[gPlayer2Craft].raceTime) {
                gRaceRiders[gPlayer1Craft].racePosition = 0;
                gRaceRiders[gPlayer2Craft].racePosition = 1;
            } else {
                gRaceRiders[gPlayer1Craft].racePosition = 1;
                gRaceRiders[gPlayer2Craft].racePosition = 0;
            }
        }
        if (gPlayerDone == 0 && (gRaceRiders[gPlayer1Craft].finished != 0 || gRaceRiders[gPlayer1Craft].retired != NOT_RETIRED || gRaceRiders[gPlayer2Craft].finished != 0 || gRaceRiders[gPlayer2Craft].retired != NOT_RETIRED)) {
            gPlayerDone = 1;
        }
    }
    if (gGameMode == 4 && rank != gRaceRiders[gPlayer1Craft].racePosition) {
        gHudRankChange = 1;
    }
    if (gScreen == 1 && gGameMode == 1) {
        Race_UpdateRivalGap();
    }
    gRaceUpdateTime = osGetTime() - gRaceUpdateTime;
    if (gGameMode == 4 && gRaceRiders[gPlayer1Craft].finished != 0 && gFramesSinceFinish < 0x7FFFFFFF) {
        gFramesSinceFinish++;
    }
    Hud_UpdateSlideAndVsResult();
    Hud_UpdateGuideArrow();
    Hud_UpdateEngineLevel();
    if (gRaceRiders[gPlayer1Craft].retired == NOT_RETIRED && (gPlayers != 2 || gRaceRiders[gPlayer2Craft].retired == NOT_RETIRED) && gPauseResult == 0) {
        Hud_UpdateStartLights();
    }
    Hud_UpdateRiderPlates();
    Hud_UpdateRivalMarkers();
    Popup_UpdateMissAndPower();
    Hud_UpdateCourseOut();
}
