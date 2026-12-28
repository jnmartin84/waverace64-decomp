#include "common.h"
#include "course.h"
#include "rider.h"
typedef struct Vec3f { /* 0x0 */ f32 x, y, z; } Vec3f;
typedef struct MtxF { /* 0x0 */ f32 m[4][4]; } MtxF;

/* position, forward and up vector of one body part */
typedef struct Frame {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f at;
    /* 0x18 */ Vec3f up;
} Frame; /* size 0x24 */

/* a Frame packed as key-frame data */
typedef struct FrameKey {
    /* 0x0 */ s16 pos[3];
    /* 0x6 */ s8 at[3];
    /* 0x9 */ s8 up[3];
} FrameKey; /* size 0xC */

typedef struct DolphinObject {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 anim;
    /* 0x08 */ s32 frame;
    /* 0x0C */ Vec3f pos;
    /* 0x18 */ Vec3f forward;
    /* 0x24 */ Vec3f up;
    /* 0x30 */ f32 scale;
} DolphinObject; /* size 0x34 */

typedef struct AnimHeader {
    /* 0x00 */ s16 count;
    /* 0x04 */ FrameKey *keys;
    /* 0x08 */ s16 *index[18];
} AnimHeader; /* size 0x50 */

/* one frame's matrices */
typedef struct GfxPool {
    /* 0x0000 */ char pad0[0xE108];
    /* 0xE108 */ Mtx bodyPartMtx[18][4];
    /* 0xF308 */ Mtx chainPartMtx[5][4];
    /* 0xF808 */ Mtx shadowMtx[4];
} GfxPool;

typedef struct RaceRider {
    /* 0x000 */ s32 lapCount;
    /* 0x004 */ s32 racePosition;
    /* 0x008 */ char pad8[4];
    /* 0x00C */ s32 nextBuoy;
    /* 0x010 */ char pad10[0x11C];
    /* 0x12C */ s32 power;
    /* 0x130 */ char pad130[0x6C];
    /* 0x19C */ s32 raceTime;
    /* 0x1A0 */ char pad1A0[0x124];
    /* 0x2C4 */ s32 timeLeft;
    /* 0x2C8 */ s32 engineLevel;
    /* 0x2CC */ char pad2CC[0x20];
    /* 0x2EC */ s32 retired;
    /* 0x2F0 */ char pad2F0[4];
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ char pad2F8[0x18];
    /* 0x310 */ s32 nearestBuoy;
    /* 0x314 */ char pad314[4];
    /* 0x318 */ s32 inDragZone;
    /* 0x31C */ s32 inTunnel;
    /* 0x320 */ char pad320[0xC];
    /* 0x32C */ f32 progress;
    /* 0x330 */ f32 gapToRival;
    /* 0x334 */ char pad334[4];
    /* 0x338 */ s32 championshipRank;
    /* 0x33C */ char pad33C[0x3C];
} RaceRider; /* size 0x378 */

/* what the sound code (main/79B70) is told about one rider: signed bytes scaled to fit */
typedef struct RiderSound {
    /* 0x00 */ s8 speed;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ s8 sideSlip;                         /* -15 to 15 */
    /* 0x03 */ s8 splash;                           /* on landing its strength, else 1 in the water and 0 in the air */
    /* 0x04 */ s8 throttle;
    /* 0x05 */ char pad5[9];
    /* 0x0E */ s8 power;                            /* power meter */
    /* 0x0F */ s8 sternDepth;
    /* 0x10 */ s8 unk10;
    /* 0x11 */ s8 unk11;
    /* 0x12 */ s8 hitSound;                         /* which sound, by what was hit */
    /* 0x13 */ s8 hitLoudness;
    /* 0x14 */ s8 unk14;
    /* 0x15 */ s8 riderState;                       /* 0 on the craft, 1 hanging on, 2 thrown off */
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s8 riderSplash;                      /* 1 when the rider meets the water */
    /* 0x19 */ s8 place;
    /* 0x1A */ char pad1A[1];
    /* 0x1B */ s8 riderId;
    /* 0x1C */ s8 climbedBack;
} RiderSound;

typedef struct WakeState {
    /* 0x0000 */ char pad0[0x1C5C];
    /* 0x1C5C */ s32 volumeLeft;
    /* 0x1C60 */ s32 volumeRight;
    /* 0x1C64 */ char pad1C64[0x10];
} WakeState; /* size 0x1C74 */

typedef struct Camera {
    /* 0x000 */ char pad0[4];
    /* 0x004 */ f32 targetX;
    /* 0x008 */ f32 targetY;
    /* 0x00C */ f32 targetZ;
    /* 0x010 */ f32 targetMoveX;
    /* 0x014 */ f32 targetMoveY;
    /* 0x018 */ f32 targetMoveZ;
    /* 0x01C */ f32 targetForwardX;
    /* 0x020 */ f32 targetForwardY;
    /* 0x024 */ f32 targetForwardZ;
    /* 0x028 */ f32 targetUpX;
    /* 0x02C */ f32 targetUpY;
    /* 0x030 */ f32 targetUpZ;
    /* 0x034 */ f32 targetSideX;
    /* 0x038 */ f32 targetSideY;
    /* 0x03C */ f32 targetSideZ;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ Vec3f eye;
    /* 0x058 */ char pad58[0xC];
    /* 0x064 */ Vec3f forward;
    /* 0x070 */ Vec3f up;
    /* 0x07C */ Vec3f at;
    /* 0x088 */ char pad88[0x68];
    /* 0x0F0 */ f32 levelForwardX;
    /* 0x0F4 */ f32 levelForwardZ;
    /* 0x0F8 */ char padF8[0x14];
} Camera; /* size 0x10C */

typedef struct RiderModel {
    /* 0x00 */ Gfx *parts[17];
} RiderModel; /* size 0x44 */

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
    /* 0x18 */ f32 crossKeep;                       /* part of the speed across the path of the body that stays */
    /* 0x1C */ f32 flags;                           /* really an integer: bit 0 says under water */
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
    /* 0x00 */ s32 mode;                            /* JointMode */
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f target;                        /* where the pose wants it */
    /* 0x1C */ Vec3f vel;                           /* how far it has left the last pose; while the links are pulled
                                                       tight, the correction of the round */
} Joint; /* size 0x28 */

/* distance to keep between two joints; len is prepared by Rider_InitLinkLengths */
typedef struct Link {
    /* 0x0 */ Joint *a;
    /* 0x4 */ Joint *b;
    /* 0x8 */ f32 len;
} Link; /* size 0xC */

typedef struct Craft {
    /* the mass and spring body: 12 points joined by 66 springs */
    /* 0x0000 */ f32 gravity;
    /* 0x0004 */ f32 crossKeepNear;                 /* part of a point's movement across the path of the craft that stays, nearest point */
    /* 0x0008 */ f32 crossKeepFar;                  /* the same for the farthest point */
    /* 0x000C */ f32 velocityKeep;
    /* 0x0010 */ f32 sinkKeep;                      /* vertical speed kept by a point under water */
    /* 0x0014 */ f32 sideKeep;                      /* level speed across the way the craft faces, kept by a point under water */
    /* 0x0018 */ f32 lift;                          /* upward force for each unit of depth */
    /* 0x001C */ f32 liftLimit;
    /* 0x0020 */ f32 springSoftness;
    /* 0x0024 */ s32 iterations;
    /* 0x0028 */ s32 lastPoint;
    /* 0x002C */ s32 lastSpring;
    /* 0x0030 */ Particle *points;
    /* 0x0034 */ Spring *springs;
    /* 0x0038 */ f32 *springLengths;                /* first length of each spring */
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
    /* 0x0090 */ Particle hull[12];                 /* the 12 points, order in include/rider.h */
    /* 0x0210 */ Spring hullSprings[66];
    /* 0x0528 */ f32 hullLengths[66];
    /* 0x0630 */ f32 savedCrossKeep[12];
    /* the rider's joints */
    /* 0x0660 */ Joint joints[25];
    /* 0x0A48 */ Link links[22];
    /* control */
    /* 0x0B50 */ OSContPad cont;
    /* 0x0B56 */ PadState pad;
    /* 0x0B60 */ s32 steer;                         /* stick x, changes by at most 15 in a frame */
    /* 0x0B64 */ s32 statsRider;                    /* row of the rider tables: 0 in two of the game modes, else riderId */
    /* 0x0B68 */ s32 riderId;
    /* 0x0B6C */ s32 handling;                      /* machine settings, 0 to 11 */
    /* 0x0B70 */ s32 engine;
    /* 0x0B74 */ s32 grip;
    /* movement over a whole frame */
    /* 0x0B78 */ f32 velX;
    /* 0x0B7C */ f32 velY;
    /* 0x0B80 */ f32 velZ;
    /* 0x0B84 */ f32 accelX;
    /* 0x0B88 */ f32 accelY;
    /* 0x0B8C */ f32 accelZ;
    /* 0x0B90 */ f32 frameSpeed;
    /* 0x0B94 */ f32 topSpeed;
    /* engine */
    /* 0x0B98 */ f32 thrust;
    /* 0x0B9C */ f32 powerThrust;                   /* added for the power meter */
    /* 0x0BA0 */ f32 steerForwardX;                 /* forward part of the direction the thrust pushes in */
    /* 0x0BA4 */ f32 steerForwardY;
    /* 0x0BA8 */ f32 steerForwardZ;
    /* 0x0BAC */ f32 steerSideX;                    /* its side part */
    /* 0x0BB0 */ f32 steerSideY;
    /* 0x0BB4 */ f32 steerSideZ;
    /* 0x0BB8 */ f32 maxSteerAngle;
    /* 0x0BBC */ f32 maxThrust;
    /* 0x0BC0 */ f32 standstillThrust;
    /* 0x0BC4 */ f32 peakThrust;
    /* 0x0BC8 */ f32 lowSpeedRatio;                 /* thrust at speed 0, as a part of the peak */
    /* 0x0BCC */ f32 highSpeedRatio;                /* thrust well above the peak speed, as a part of the peak */
    /* 0x0BD0 */ f32 peakSpeed;                     /* speed with the most thrust */
    /* 0x0BD4 */ f32 lowCurveScale;
    /* 0x0BD8 */ f32 lowCurveDepth;
    /* 0x0BDC */ f32 highCurveScale;
    /* 0x0BE0 */ f32 highCurveDepth;
    /* 0x0BE4 */ f32 prevPosX;
    /* 0x0BE8 */ f32 prevPosY;
    /* 0x0BEC */ f32 prevPosZ;
    /* 0x0BF0 */ f32 shiftX;                        /* moved by hand this frame: border of the course, or a reset */
    /* 0x0BF4 */ f32 shiftZ;
    /* 0x0BF8 */ f32 slowTurnForce;
    /* 0x0BFC */ f32 sideSpeed;
    /* where the rider stands or sits */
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
    /* the hardest hit of this frame, by what was hit (closing speed, 0 for none) */
    /* 0x0C38 */ f32 buoyHit;
    /* 0x0C3C */ f32 postHit;
    /* 0x0C40 */ f32 craftHit;
    /* 0x0C44 */ f32 wallHit;
    /* 0x0C48 */ f32 boxHit;
    /* 0x0C4C */ f32 groundHit;
    /* 0x0C50 */ f32 objectHit;
    /* animation */
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ s32 animFrame;
    /* 0x0C5C */ s32 nextAnim;
    /* 0x0C60 */ s32 nextAnimFrame;
    /* 0x0C64 */ u16 nextAnimHeld;                  /* the next animation stands still during the blend */
    /* 0x0C66 */ u16 throttle;
    /* 0x0C68 */ s32 barsSprung;                    /* the handlebars follow the stick; 0: they follow the pose */
    /* 0x0C6C */ s32 idleFrames;
    /* 0x0C70 */ s32 jumpWaveFrame;                 /* -1: no wave */
    /* 0x0C74 */ s32 swimTime;                      /* time since the thrown rider met the water, 4 for each frame; -1: not yet */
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
    /* 0x1444 */ u16 unk1444;                       /* set while climbing on or deep in the water; nothing reads it */
    /* 0x1446 */ s16 resultDelay;
    /* 0x1448 */ Frame ponytail[6];
    /* 0x1520 */ Vec3f ponytailVel[6];
    /* steering, lean, stunts */
    /* 0x1568 */ f32 pitchLoss;
    /* 0x156C */ f32 pitchForward;                  /* pitch force with the stick forward */
    /* 0x1570 */ f32 pitchBack;
    /* 0x1574 */ s32 hangFrames;
    /* 0x1578 */ f32 power;
    /* 0x157C */ s32 climbFromHanging;              /* 1: the rider climbs back on from hanging, 0: from the water */
    /* 0x1580 */ f32 slowSteerSpeed;                /* below this speed the steering angle grows */
    /* 0x1584 */ f32 slowSteerGain;
    /* 0x1588 */ f32 steerAngle;
    /* 0x158C */ f32 leanGain;
    /* 0x1590 */ f32 rollGain;
    /* 0x1594 */ f32 rollGainBase;
    /* 0x1598 */ s32 airStunt;
    /* 0x159C */ s32 lastLeftFrame;                 /* frame number at which the stick was last pushed this way */
    /* 0x15A0 */ s32 lastRightFrame;
    /* 0x15A4 */ s32 lastUpFrame;
    /* 0x15A8 */ s32 lastDownFrame;
    /* 0x15AC */ f32 stuntTorque;
    /* 0x15B0 */ s32 recordWaveFrame;               /* -1: no wave */
    /* 0x15B4 */ Vec3f hitNormal;
    /* 0x15C0 */ s32 riderOff;                      /* 0 on the craft, 1 hanging on, 2 thrown off */
    /* 0x15C4 */ f32 pitchForce;
    /* 0x15C8 */ s32 diveTimer;
    /* 0x15CC */ f32 slowRollForce;
    /* 0x15D0 */ f32 wakeDepth;
    /* 0x15D4 */ f32 floatLevel;
    /* 0x15D8 */ f32 crouch;                        /* 1 upright, less when crouching */
    /* 0x15DC */ s16 controllable;
    /* 0x15DE */ s16 onRamp;                        /* touches a box marked as a ramp */
    /* 0x15E0 */ f32 steerCos;
    /* 0x15E4 */ f32 steerSin;
    /* 0x15E8 */ f32 sideKeepBase;
    /* 0x15EC */ f32 stuntTurn;                     /* how far the craft has turned in this stunt, rolls counted 2.8 times */
    /* 0x15F0 */ s32 lastPullFrame;                 /* last frame with the stick back and no throttle */
    /* 0x15F4 */ u16 stickPressed;
    /* 0x15F6 */ u16 stickHeld;
    /* 0x15F8 */ u16 leftQuarterTurns;              /* counterclockwise quarter turns of the stick */
    /* 0x15FA */ u16 rightQuarterTurns;
    /* 0x15FC */ u16 lastStickDir;
    /* 0x15FE */ u16 quarterTurnTimer;
    /* 0x1600 */ u16 stickMovedAside;
    /* 0x1602 */ u16 fallState;                     /* 1 thrown, 2 tipping back */
    /* 0x1604 */ s16 stunt;
    /* 0x1606 */ s16 landingTimer;
    /* 0x1608 */ u16 throwTimer;
    /* 0x160A */ u16 crossKeepSaved;                /* savedCrossKeep holds the values to put back */
    /* 0x160C */ Ball balls[4];
    /* speeds of a hit that throw the rider off */
    /* 0x169C */ f32 buoyThrowLimit;
    /* 0x16A0 */ f32 postThrowLimit;
    /* 0x16A4 */ f32 wallThrowLimit;
    /* 0x16A8 */ f32 groundThrowLimit;
    /* 0x16AC */ f32 boxThrowLimit;
    /* 0x16B0 */ f32 craftThrowLimit;
    /* 0x16B4 */ s32 stuckFrames;
    /* 0x16B8 */ f32 lean;                          /* -1 to 1 */
    /* 0x16BC */ f32 pelvisHeightRatio;
    /* 0x16C0 */ f32 pelvisForwardRatio;
    /* 0x16C4 */ s32 idleKind;
    /* 0x16C8 */ s32 resultAnim;
    /* 0x16CC */ u16 ridesDolphin;
    /* 0x16CE */ u16 computerStats;
    /* 0x16D0 */ s32 agroundFrames;
    /* 0x16D4 */ s32 flips;
    /* 0x16D8 */ s32 objectHitKind;                 /* 0 solid, 1 touched something breakable, 2 broke it */
    /* 0x16DC */ s32 airFrames;
    /* 0x16E0 */ u16 fallTimer;
    /* 0x16E2 */ s16 stuntActive;
    /* 0x16E4 */ s32 podiumLoops;
    /* 0x16E8 */ s32 dolphinAnim;
    /* 0x16EC */ s32 dolphinFrame;
    /* 0x16F0 */ s16 upsideDown;
    /* 0x16F2 */ s16 wasUpsideDown;
    /* 0x16F4 */ s16 wantedStunt;                   /* stunt a computer rider asks for */
    /* 0x16F6 */ char pad16F6[0x22];
} Craft; /* size 0x1718 */
extern s32 gRiderControl;
extern Craft *gAiCraft;
extern s32 gWaterLevel;
s32 Rider_PoseOnBars(s32 craftId, Frame *pose, s32 animId, s32 frame, s32 leftOnBars, s32 rightOnBars);
void Rider_OrthonormalizePart(Frame *part);
void Craft_ProcessInput(Craft *craft);
void Craft_ReadComputerInput(s32 craftId);
void Rider_PlaceKey(Craft *craft, FrameKey *key, Frame *part);
void Rider_PlaceKeyLevel(Craft *craft, FrameKey *key, Frame *part);
void Rider_BlendPart(Frame *out, f32 amount, Frame *from, Frame *to);
void Rider_BlendPose(Frame *out, f32 amount, Frame *from, Frame *to);
s32 Rider_PoseFromAnim(s32 craftId, Frame *pose, s32 animId, s32 frame);
void Rider_SetJointModes(s32 craftId, s32 animId);
void Rider_PartToMtx(Frame *part, Mtx *mtx, s32 mirrored);
Gfx *Craft_Draw(Gfx *gfx, s32 model, s32 craftId);
Gfx *Craft_BuildDisplayList(Gfx *gfx, s32 model, s32 craftId);
s32 Craft_BuildShadowMtx(Craft *craft, Mtx *out);
Gfx *Craft_DrawShadow(Gfx *gfx, s32 craftId);
s32 Craft_CurveStick(f32 value);
extern AnimHeader *gRiderAnims[];
extern s32 gKeyFrameCounts[];
extern FrameKey gKeyFrame[];
extern GfxPool *gGfxPool;
extern Camera gCameras[];
extern s32 gCameraIndexP1;
extern s32 gCourseID;
extern s32 gPlayers;
extern s32 gScreen;
extern s32 gSceneKind;
extern Gfx gSegment2[];
extern s32 gPadCount;
extern s32 gPadPorts[];
extern OSContPad gControllers[];
extern f32 gSinTable[];
extern Gfx segment1_dl_68B0[];
extern GfxPool gGfxPoolSeg;
extern RiderModel gRiderModels[];
s32 Rider_PoseFromAnimLevel(s32 craftId, Frame *pose, s32 animId, s32 frame);
s32 Rider_PoseIdle(s32 craftId, Frame *pose, s32 animId, s32 frame, s32 leftOnBars, s32 rightOnBars);
s32 Rider_PoseFromStreamedAnim(s32 craftId, Frame *pose, s32 animId, s32 frame);
s32 Rider_PoseStand(s32 craftId, Frame *pose, s32 animId, s32 frame);
s32 Rider_PoseBackwards(s32 craftId, Frame *pose, s32 animId, s32 frame);
s32 Rider_PoseHandstand(s32 craftId, Frame *pose, s32 animId, s32 frame);
void Rider_PoseRiding(s32 craftId, Frame *pose);
void Rider_PoseThrown(s32 craftId, Frame *pose);
void Rider_PoseHanging(s32 craftId, Frame *pose);
void Rider_PoseOnDolphin(s32 craftId, Frame *pose);
void Rider_InitLinkLengths(Craft *craft);
void Craft_TranslatePoints(Craft *craft, f32 dx, f32 dy, f32 dz);
void Rider_WriteMatrices(s32 craftId, Frame *pose);
s32 Rider_StartAnim(s32 craftId, s32 animId, s32 frame, f32 blendStep, u16 held);
extern Gfx segment1_dl_7968[];
extern s16 gAlternateSuit[];
extern s16 gDolphinUnlocked;
extern s16 gRideDolphin;
extern s32 gGameMode;
extern s32 gBeatBestLapNow;

/* the 18 body parts by name: a constant index into an array counts as a heavier operand than a
   member, and the compiler then puts it first in a sum or product */
typedef struct FrameSet {
    /* 0x000 */ Frame leftFoot;
    /* 0x024 */ Frame leftShin;
    /* 0x048 */ Frame leftThigh;
    /* 0x06C */ Frame rightFoot;
    /* 0x090 */ Frame rightShin;
    /* 0x0B4 */ Frame rightThigh;
    /* 0x0D8 */ Frame pelvis;
    /* 0x0FC */ Frame head;
    /* 0x120 */ Frame leftHand;
    /* 0x144 */ Frame leftForearm;
    /* 0x168 */ Frame leftUpperArm;
    /* 0x18C */ Frame rightHand;
    /* 0x1B0 */ Frame rightForearm;
    /* 0x1D4 */ Frame rightUpperArm;
    /* 0x1F8 */ Frame torso;
    /* 0x21C */ Frame handlebars;
    /* 0x240 */ Frame column;
    /* 0x264 */ Frame craft;
} FrameSet; /* size 0x288 */

/* the joints of a Craft by name */
typedef struct JointSet {
    /* 0x000 */ char pad0[0x660];
    /* 0x660 */ Joint gaze;
    /* 0x688 */ Joint head;
    /* 0x6B0 */ Joint pelvis;
    /* 0x6D8 */ Joint leftShoulder;
    /* 0x700 */ Joint leftElbow;
    /* 0x728 */ Joint leftHand;
    /* 0x750 */ Joint leftFingers;
    /* 0x778 */ Joint leftHip;
    /* 0x7A0 */ Joint leftKnee;
    /* 0x7C8 */ Joint leftAnkle;
    /* 0x7F0 */ Joint leftToe;
    /* 0x818 */ Joint rightShoulder;
    /* 0x840 */ Joint rightElbow;
    /* 0x868 */ Joint rightHand;
    /* 0x890 */ Joint rightFingers;
    /* 0x8B8 */ Joint rightHip;
    /* 0x8E0 */ Joint rightKnee;
    /* 0x908 */ Joint rightAnkle;
    /* 0x930 */ Joint rightToe;
    /* 0x958 */ Joint craft;
    /* 0x980 */ Joint column;
    /* 0x9A8 */ Joint handlebars;
} JointSet;

#define F(part) (((FrameSet *) pose)->part)
#define J(joint) (((JointSet *) craft)->joint)

void Craft_Reset(s32 craftId, MtxF *mtx, s32 recordShift);
void Craft_LoadStats(Craft *craft);
extern f32 D_800D93D0[];
extern f32 gPitchForceForward[];
extern f32 gPitchForceBack[];
extern f32 D_800D9420[];
extern f32 D_800D9430[];
extern f32 D_800D9440[];
extern f32 D_800D9450[];
extern f32 gSlowSteerSpeed[];
extern f32 gSlowSteerBoost[];
extern f32 gWakeDepth[];
extern f32 gSteerAngle0[];
extern f32 gSteerAngle11[];
extern f32 gSteerAngleAi[];
extern f32 gStartThrust0[];
extern f32 gStartThrust11[];
extern f32 gStartThrustAi[];
extern f32 gTopThrust0[];
extern f32 gTopThrust11[];
extern f32 gTopThrustAi[];
extern f32 gFullThrustSpeed[];
extern f32 gFullThrustSpeedAi[];
extern f32 gSideSlip0[];
extern f32 gSideSlip11[];
extern f32 gSideSlipAi[];
extern f32 gThrust0[];
extern f32 gThrust11[];
extern f32 gThrustAi[];
extern f32 gPowerThrust[];
extern f32 gPowerThrustAi[];
extern f32 gCraftLean0[];
extern f32 gCraftLean11[];
extern f32 gCraftLeanAi[];
extern f32 gRiderLean0[];
extern f32 gRiderLean11[];
extern f32 gRiderLeanAi[];
extern s32 gFrameCounter;
extern s32 gCameraIndexP2;
void Craft_Init(s32 craftId, MtxF *mtx);
void Craft_BuildDisplayLists(void);
extern RaceRider gRaceRiders[];
extern WakeState gWakes[];
extern s32 gDifficulty;
extern f32 D_801924AC;
extern f32 D_801924B0;
extern f32 D_801924B4;
extern f32 D_801924B8;
extern f32 D_801924BC;
extern f32 D_801924C0;
void Craft_Translate(Craft *craft, f32 dx, f32 dy, f32 dz);
void Rider_Update(s32 craftId);
void Rider_UpdatePonytail(s32 craftId);
void Craft_RepairPoints(s32 craftId);
extern s32 D_801C2C70[][0xDE];
extern Gfx segment1_dl_79F0[];
extern Gfx gSegment2Seg[][2][0x29];
extern s32 gViewIndex;
/* position of one water grid and what follows it */
typedef struct S_80192420 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ char pad8[0x14];
} S_80192420; /* size 0x1C */
extern S_80192420 gWaterGrids[];
extern s32 gWaveGridRadius;
extern f32 gCourseRadius;
void Craft_UpdateParams(s32 craftId);
void Craft_StepPhysics(s32 craftId);
void Rider_SolveMiddleJoint(f32 *outX, f32 *outY, f32 *outZ, f32 fromX, f32 fromY, f32 fromZ, f32 toX, f32 toY, f32 toZ, f32 fromLengthSq, f32 toLengthSq, f32 hintX, f32 hintY, f32 hintZ);
extern f32 gThrowTilt[];
extern f32 gSlipImpactFloat[];
extern f32 gSlipImpactPost[];
extern f32 gSlipImpactCraft[];
extern f32 gSlipImpactWall[];
extern f32 gSlipImpactBox[];
extern f32 gSlipImpactGround[];
extern f32 gSlipTilt[];
extern s32 gTimeRecordRank;
extern s32 gStuntRecordRank;
extern s16 gRiderAdvances[];
extern s32 gStartPhase;
extern s32 gForcedFinishGesture;
extern f32 gThrowImpactFloat[];
extern f32 gThrowImpactPost[];
extern f32 gThrowImpactCraft[];
extern f32 gThrowImpactWall[];
extern f32 gThrowImpactBox[];
extern f32 gThrowImpactGround[];
extern f32 gRollForce[];
extern f32 gFlipForce[];
extern f32 gSlowTurnForce[];
extern f32 gGroundThrust;
/* state of one computer player (3AC00.c has the full layout) */
typedef struct AiRider {
    /* 0x00 */ char pad0[0xB4];
    /* 0xB4 */ s32 feelsWaves;
    /* 0xB8 */ char padB8[0x30];
} AiRider; /* size 0xE8 */
extern AiRider gAiRiders[];
extern s16 gCeremonyRiderLoopsFirst[]; /* main/52CD0 */
extern s16 gCeremonyRiderLoopsSecond[];
extern s16 gCeremonyRiderLoopsThird[];
extern s16 gCeremonyRiderLoopsFourth[];

/* the file's data, 0x800D4800 to 0x800D4AEF. Most of it is single constants that tune the riders. */
s32 gResultAnims[6] = { 1, 2, 3, 4, 5, 6 };         /* pose after the race, by place */
s32 gResultAnims2P[2] = { 1, 4 };                   /* the same with two players: winner and loser */
s32 gJumpWaveAnims[4] = { 11, 12, 13, 14 };         /* wave during a high jump, by rider */
s16 *gPodiumLoops[4] = { gCeremonyRiderLoopsFirst, gCeremonyRiderLoopsSecond, gCeremonyRiderLoopsThird, gCeremonyRiderLoopsFourth }; /* for Craft.anim of 18 to 21 */
/* places of the hull points: left, up, forward of the centre */
f32 gHullShape[12][3] = {
    { -12.0f, -7.0f, -36.0f }, { 0.0f, 14.0f, -36.0f }, { 12.0f, -7.0f, -36.0f },
    { -12.0f, -7.0f, 36.0f }, { 0.0f, 14.0f, 36.0f }, { 12.0f, -7.0f, 36.0f },
    { -12.0f, -7.0f, 12.0f }, { 12.0f, -7.0f, 12.0f }, { 0.0f, 14.0f, 12.0f },
    { -12.0f, -7.0f, -12.0f }, { 12.0f, -7.0f, -12.0f }, { 0.0f, 14.0f, -12.0f },
};
/* textures of the shining object on the podium */
u32 gReflectionTextures[3] = { 0x01007A68, 0x01007A78, 0x01007A88 }; /* segment 1 addresses */
s32 gPlayer1Craft = 0;                              /* index of player 1's craft in gCrafts */
s32 gPlayer2Craft = 1;                              /* of player 2's craft */
f32 gPonytailLengths[5] = { 2.08f, 2.66f, 3.58f, 3.1f, 1.6f };/* length of each link */
f32 gPonytailLengthsAlt[5] = { 2.08f, 2.66f, 3.58f, 3.1f, 1.6f };/* for the other set of models */
f32 gPonytailGravityRoot = -1.2f;                   /* per frame */
f32 gPonytailGravityTip = -0.7f;
f32 gPonytailKeepRoot = 0.92f;                      /* part of the speed kept */
f32 gPonytailKeepTip = 0.96f;
f32 gPonytailBendRoot = 0.92f;                      /* cosine of the largest bend from link to link */
f32 gPonytailBendTip = 0.87f;
s32 gPhysicsSteps = 5;                              /* in one frame */
s16 gDolphinDemo = 0;                               /* the dolphin appears in every other demo on Dolphin Park */
s16 gReflectionAlpha = 255;
s32 gReflectionTexture = 2;                         /* index into gReflectionTextures */
s32 gReflectionScale = 0x800;
f32 gTippingSideKeep = 0.6f;                        /* how much Craft.sideKeep goes up while the rider is losing balance */
f32 gTippingRecoverLimit = 0.6f;                    /* between the limit for losing balance (0) and upright (1): above this the rider recovers */
f32 gCrouchPull = -1.1f;                            /* downward push on the joints while crouching */
u32 gStuntInputFrames = 3;                          /* the stick must cross from one side to the other in fewer frames than this */
s32 D_800D4948 = 30;                                /* two uses: longest dive under water in frames, and distance of the dolphin in front of the centre */
f32 gSlowRollScale = 0.0f;                          /* 0, so steering does not roll the craft at low speed */
f32 gEmptyCraftLift = 0.15f;                        /* turns a craft without its rider upright */
f32 gFloatRise = 3.0f;                              /* the hull floats this much higher at 60 kilometres per hour or more */
f32 gHandstandLeanShift = -10.0f;                   /* how far a full lean shifts the body */
f32 gBackwardsLeanShift = -20.0f;
f32 gStandLeanShift = -20.0f;
u16 gComputerControl = 0;                           /* the computer steers for the players too; no code sets it */
u16 gCraftCollisions = 1;                           /* no code clears it */
u16 gWallCollisions = 1;
u16 gHandicap = 1;                                  /* with two players, the one in front gets less power and the other more */
u16 gGroundCollisions = 1;
u16 gBuoyCollisions = 1;                            /* buoys and the posts of the same table; off in stunt mode */
s32 gThrowDelay = 5;                                /* frames from the hit to flying off */
s32 gFallDelay = 26;                                /* frames of losing balance before the rider falls */
f32 gJointMaxLag = 50.0f;                           /* farthest a sprung joint may be from its place in the pose */
f32 gNoseLiftScale = -0.3f;                         /* turns height of the nose times speed into the choice between the next lift values */
f32 gGlideScale = -0.0045f;                         /* push along the up vector in the air, by the speed in that direction */
s32 gSwimTimeMin = 10;                              /* the rider swims at least this long */
s32 gSwimTimeStep = 4;                              /* per frame */
s32 gIdleDelay = 100;                               /* frames of rest before the idle animation */
f32 gJumpWaveHeight = 100.0f;                       /* above the water: the wave starts here going up */
f32 gJumpWaveEndHeight = 80.0f;                     /* and ends here going down */
f32 gLowDetailDistance2P = 123.0f;                  /* from here on the simple model, with two players */
f32 gLowDetailDistance = 234.0f;                    /* with one player */
s32 gSwellPeriod = 20;                              /* frames */
s32 gSwellHeight = 20;
s32 D_800D49B4 = 127; /* no code refers to it */
f32 gCraftPushShare = 0.3f; /* read by main/355D0 only */
f32 D_800D49BC = 2.0f; /* no code refers to it */
f32 gSubmergedPower = 0.45f;                        /* engine power while the whole hull is under water */
f32 gSternOutThrust = 0.75f;                        /* while both lower stern points are out of the water */
f32 gThrustDecay = 0.005f;                          /* per physics step after the throttle is released */
f32 D_800D49CC = 0.2f; /* no code refers to it */
f32 gLiftNoseUp = 0.03f;                            /* lift for each unit of depth */
f32 gLiftNoseDown = 0.004f;
f32 gLiftDive = 0.003f;
s32 gSteerRate = 15;                                /* largest change of Craft.steer in a frame */
f32 gPelvisStickDivisor = 40.0f;                    /* stick forward or back, divided by this, moves the rider */
f32 gBarsTurn = 0.5f;                               /* part of the steering angle that the handlebars show */
f32 gHeadTurn = 1.2f;                               /* 4096ths of a turn for each step of the stick */
f32 gElbowSpread = 1.5f;                            /* how far the elbows point outwards */
f32 gJointSpring = 0.4f;                            /* part of the way, along the up vector, that a sprung joint makes good in a frame */
f32 gThrownVelocityKeep = 0.95f;                    /* of the joints of a thrown rider */
f32 gJointKeepUp = 0.0f;                            /* speed along the up vector that a sprung joint keeps, going up */
f32 gJointKeepDown = 0.6f;                          /* and going down */
f32 gThrownGravity = -3.5f;
f32 gLinkSoftness = 0.1f;                           /* 0 would be stiff */
s32 gLinkIterationsPlayer = 8;                      /* rounds of pulling the links tight */
s32 gLinkIterationsComputer = 3;
f32 gHangBarsGravity = -4.0f;                       /* while the rider hangs on: the handlebars */
f32 gHangBarsKeep = 0.94f;
f32 gHangGravity = -4.0f;                           /* and the body */
f32 gHangVelocityKeep = 0.82f;
f32 D_800D4A20 = 10.0f; /* no code refers to it */
f32 gPelvisHeightGain = -2.5f;                      /* how the pelvis answers to bumps */
f32 gPelvisForwardGain = 5.0f;                      /* and to speeding up */
f32 D_800D4A2C = 0.2f; /* no code refers to it */
f32 gPelvisDropRate = 0.3f;                         /* part of the way made good in a frame */
f32 gPelvisRiseRate = 0.2f;
f32 gPelvisForwardRate = 0.2f;
/* the 22 links between joints of a rider: the two joints, then the square of the length */
s8 gRiderLinks[22][2] = {
    { 0, 1 }, { 1, 3 }, { 1, 11 }, { 1, 2 }, { 3, 11 }, { 3, 2 }, { 3, 4 }, { 4, 5 },
    { 5, 6 }, { 11, 2 }, { 11, 12 }, { 12, 13 }, { 13, 14 }, { 2, 7 }, { 2, 15 }, { 7, 15 },
    { 7, 8 }, { 8, 9 }, { 9, 10 }, { 15, 16 }, { 16, 17 }, { 17, 18 },
};
/* the squares of the lengths, in the order of gRiderLinks */
f32 gRiderLinkLengthsSq[22] = {
    625.0f, 52.750412f, 52.750412f, 209.75734f, 196.0f, 206.41225f, 72.98288f, 109.34885f,
    12.25f, 206.41225f, 72.98288f, 109.34885f, 12.25f, 17.265783f, 17.265783f, 39.262756f,
    298.01123f, 355.76913f, 100.0f, 298.01123f, 355.76913f, 100.0f,
};
f32 gCraftGravity = -0.192f;                        /* per physics step */
f32 gCraftVelocityKeep = 0.992f;                    /* part of the speed kept in a physics step */
f32 gCraftVelocityKeepSlow = 0.973f;                /* near one of the slowing points of Drake Lake (gDrakeLakeRoughSpots) */
f32 gSinkKeepStickBack = 0.91f;                     /* vertical speed kept under water, by the stick */
f32 gSinkKeepCentred = 0.85f;
f32 gSinkKeepStickForward = 0.745f;
f32 gCraftLift = 0.03f;
f32 gCraftLiftLimit = 0.8f;                         /* times the length of the longest spring */
f32 gCraftSoftness = 0.4f;
s32 gCraftIterations = 1;

/* the file's uninitialised data, 0x80192540 to 0x801982FF: laid out in the order of definition */
DolphinObject gDolphinObjects[4];                   /* the dolphins ridden in place of the craft */
RiderSound gPlayerSound;                            /* sent to the sound code */
RiderSound gRivalSound;                             /* the same for player 2, or for the rival nearest to the player */
f32 gPlayerSoundPos[4];                             /* the first three are x, y and z */
f32 gPlayerSoundVel[4]; /* Craft_UpdateAll shares one address half between its first two elements only when it is defined here */
f32 gRivalSoundPos[4];
f32 gRivalSoundVel[4];
Craft gCrafts[4];                                   /* one for each rider */
s32 gRiders; /* number of riders */

/* put the hull points back in their places if one of them has crossed to the wrong side of the craft */
void Craft_RepairPoints(s32 craftId) {
    Craft *craft;
    Particle *point;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 centreX;
    f32 centreY;
    f32 centreZ;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 z2;
    f32 x2;
    f32 y2;
    f32 z1;
    f32 x1;
    f32 y1;
    f32 z0;
    f32 x0;
    f32 y0;
    f32 z5;
    f32 x5;
    f32 y5;
    f32 z4;
    f32 x4;
    f32 y4;
    f32 z3;
    f32 x3;
    f32 y3;
    s32 i;

    craft = &gCrafts[craftId];
    centreX = craft->posX;
    centreY = craft->posY;
    centreZ = craft->posZ;
    point = craft->hull;
    if (1) {
    }
    axisX = craft->sideX;
    axisY = craft->sideY;
    axisZ = craft->sideZ;
    z2 = point[2].pos.z - centreZ;
    x2 = point[2].pos.x - centreX;
    y2 = point[2].pos.y - centreY;
    if (z2 * axisZ + (axisX * x2 + axisY * y2) < 0.0f) {
        goto reset;
    }
    z5 = point[5].pos.z - centreZ;
    x5 = point[5].pos.x - centreX;
    y5 = point[5].pos.y - centreY;
    if (z5 * axisZ + (axisX * x5 + axisY * y5) < 0.0f) {
        goto reset;
    }
    z0 = point[0].pos.z - centreZ;
    x0 = point[0].pos.x - centreX;
    y0 = point[0].pos.y - centreY;
    if (z0 * axisZ + (axisX * x0 + axisY * y0) > 0.0f) {
        goto reset;
    }
    z3 = point[3].pos.z - centreZ;
    x3 = point[3].pos.x - centreX;
    y3 = point[3].pos.y - centreY;
    if (z3 * axisZ + (axisX * x3 + axisY * y3) > 0.0f) {
        goto reset;
    }
    axisX = craft->upX;
    axisY = craft->upY;
    axisZ = craft->upZ;
    z1 = point[1].pos.z - centreZ;
    x1 = point[1].pos.x - centreX;
    y1 = point[1].pos.y - centreY;
    if (z1 * axisZ + (axisX * x1 + axisY * y1) < 0.0f) {
        goto reset;
    }
    z4 = point[4].pos.z - centreZ;
    x4 = point[4].pos.x - centreX;
    y4 = point[4].pos.y - centreY;
    if (z4 * axisZ + (axisX * x4 + axisY * y4) < 0.0f) {
        goto reset;
    }
    if (z0 * axisZ + (axisX * x0 + axisY * y0) > 0.0f) {
        goto reset;
    }
    if (z2 * axisZ + (axisX * x2 + axisY * y2) > 0.0f) {
        goto reset;
    }
    if (z3 * axisZ + (axisX * x3 + axisY * y3) > 0.0f) {
        goto reset;
    }
    if (z5 * axisZ + (axisX * x5 + axisY * y5) > 0.0f) {
        goto reset;
    }
    axisX = craft->forwardX;
    axisY = craft->forwardY;
    axisZ = craft->forwardZ;
    if (z3 * axisZ + (axisX * x3 + axisY * y3) < 0.0f) {
        goto reset;
    }
    if (z4 * axisZ + (axisX * x4 + axisY * y4) < 0.0f) {
        goto reset;
    }
    if (z5 * axisZ + (axisX * x5 + axisY * y5) < 0.0f) {
        goto reset;
    }
    if (z0 * axisZ + (axisX * x0 + axisY * y0) > 0.0f) {
        goto reset;
    }
    if (z1 * axisZ + (axisX * x1 + axisY * y1) > 0.0f) {
        goto reset;
    }
    if (z2 * axisZ + (axisX * x2 + axisY * y2) > 0.0f) {
        goto reset;
    }
    return;
reset:
    point = craft->hull;
    for (i = 0; i < 12; i++, point++) {
        offsetX = gHullShape[i][0];
        offsetY = gHullShape[i][1];
        offsetZ = gHullShape[i][2];
        point->pos.x = craft->sideX * offsetX + craft->upX * offsetY + craft->forwardX * offsetZ + centreX;
        point->pos.y = craft->sideY * offsetX + craft->upY * offsetY + craft->forwardY * offsetZ + centreY;
        point->pos.z = craft->sideZ * offsetX + craft->upZ * offsetY + craft->forwardZ * offsetZ + centreZ;
    }
}

/* what the sound code needs to know about one craft this frame. The hits are tried in a fixed order, so only one
   of them is heard. */
void Craft_FillSoundState(s32 craftId, RiderSound *sound) {
    s32 value;
    s32 depth;
    f32 x;
    f32 y;
    f32 z;

    sound->speed = gCrafts[craftId].frameSpeed * 1.4399999f;
    sound->unk1 = gRaceRiders[craftId].engineLevel * 0.44444445f;
    value = gCrafts[craftId].sideSpeed * 5.0f;
    if (value < -15) {
        value = -15;
    } else if (value >= 16) {
        value = 15;
    }
    sound->sideSlip = value;
    if (gCrafts[craftId].enteredWater != 0) {
        value = gCrafts[craftId].wetPoints * 10 + (s32) (gCrafts[craftId].velY * -3.0f);
        if (value < 0) {
            value = 1;
        } else if (value >= 128) {
            value = 127;
        }
    } else {
        value = gCrafts[craftId].inWater;
    }
    sound->splash = value;
    if (gCrafts[craftId].pad.held & BUTTON_THROTTLE) {
        sound->throttle = 1;
    } else {
        sound->throttle = 0;
    }
    if (gCrafts[craftId].anim == ANIM_CLIMB_ON && gCrafts[craftId].animFrame == 0x3A) {
        sound->climbedBack = 1;
    }
    x = (gCrafts[craftId].hull[HULL_STERN_LEFT].pos.x + gCrafts[craftId].hull[HULL_STERN_RIGHT].pos.x) * 0.5f;
    y = (gCrafts[craftId].hull[HULL_STERN_LEFT].pos.y + gCrafts[craftId].hull[HULL_STERN_RIGHT].pos.y) * 0.5f;
    z = (gCrafts[craftId].hull[HULL_STERN_LEFT].pos.z + gCrafts[craftId].hull[HULL_STERN_RIGHT].pos.z) * 0.5f;
    depth = (Wave_GetHeight(x, z) - y - 7.0f) * 20.0f;
    value = depth;
    if (value < 0) {
        value = 0;
    } else if (value >= 128) {
        value = 127;
    }
    sound->sternDepth = value;
    if (gCrafts[craftId].riderWasInWater == 0 && gCrafts[craftId].riderInWater == 1) {
        sound->riderSplash = 1;
    } else {
        sound->riderSplash = 0;
    }
    sound->power = gRaceRiders[craftId].power;
    if (gCrafts[craftId].craftHit != 0.0f) {
        sound->hitSound = 20;
        value = gCrafts[craftId].craftHit * 19050.0f;
    } else if (gCrafts[craftId].buoyHit != 0.0f) {
        sound->hitSound = 24;
        value = gCrafts[craftId].buoyHit * 6350.0f;
    } else if (gCrafts[craftId].objectHit != 0.0f) {
        if (gCrafts[craftId].objectHitKind == 1) {
            sound->hitSound = 60;
        } else if (gCrafts[craftId].objectHitKind == 2) {
            sound->hitSound = 2;
        } else {
            sound->hitSound = 28;
        }
        value = gCrafts[craftId].objectHit * 6350.0f;
    } else if (gCrafts[craftId].wallHit != 0.0f) {
        sound->hitSound = 28;
        value = gCrafts[craftId].wallHit * 234.0f;
    } else if (gCrafts[craftId].groundHit != 0.0f) {
        sound->hitSound = 65;
        value = gCrafts[craftId].groundHit * 234.0f;
    } else if (gCrafts[craftId].boxHit != 0.0f) {
        if (gCrafts[craftId].onRamp != 0) {
            sound->hitSound = 64;
            value = gCrafts[craftId].boxHit * 468.0f;
        } else {
            sound->hitSound = 16;
            value = gCrafts[craftId].boxHit * 234.0f;
        }
    } else if (gCrafts[craftId].postHit != 0.0f) {
        sound->hitSound = 16;
        value = gCrafts[craftId].postHit * 6350.0f;
    } else if (gRaceRiders[craftId].inDragZone != 0) {
        sound->hitSound = 40;
        value = gCrafts[craftId].frameSpeed * 127.0f / 55.555557f;
    } else {
        value = 0;
    }
    if (value >= 128) {
        value = 127;
    }
    sound->hitLoudness = value;
    sound->unk14 = 1;
    if (gWakes[craftId].volumeRight < gWakes[craftId].volumeLeft) {
        sound->unk11 = gWakes[craftId].volumeLeft;
    } else {
        sound->unk11 = gWakes[craftId].volumeRight;
    }
    sound->unk10 = 1;
    sound->place = gRaceRiders[craftId].racePosition;
    sound->riderId = gCrafts[craftId].riderId;
    if (gCrafts[craftId].throwTimer != 0 || gCrafts[craftId].anim == ANIM_THROWN || (gCrafts[craftId].anim == ANIM_CLIMB_ON && gCrafts[craftId].animFrame < 0x38)) {
        sound->riderState = 2;
    } else if (gCrafts[craftId].anim == ANIM_HANG_ON) {
        sound->riderState = 1;
    } else {
        sound->riderState = 0;
    }
}

/* make `at` and `up` unit vectors at a right angle; `at` keeps its direction */
void Rider_OrthonormalizePart(Frame *part) {
    f32 x;
    f32 y;
    f32 z;

    x = part->at.x * part->at.x + part->at.y * part->at.y + part->at.z * part->at.z;
    if (x != 0.0f) {
        x = 1.0f / sqrtf(x);
        part->at.x *= x;
        part->at.y *= x;
        part->at.z *= x;
        x = part->up.y * part->at.z - part->up.z * part->at.y;
        y = part->up.z * part->at.x - part->up.x * part->at.z;
        z = part->up.x * part->at.y - part->up.y * part->at.x;
        part->up.x = part->at.y * z - part->at.z * y;
        part->up.y = part->at.z * x - part->at.x * z;
        part->up.z = part->at.x * y - part->at.y * x;
        x = part->up.x * part->up.x + part->up.y * part->up.y + part->up.z * part->up.z;
        if (x != 0.0f) {
            x = 1.0f / sqrtf(x);
            part->up.x *= x;
            part->up.y *= x;
            part->up.z *= x;
        }
    }
}

/* the same for all 18 parts */
void Rider_OrthonormalizePose(Frame *pose) {
    Rider_OrthonormalizePart(&pose[PART_CRAFT]);
    Rider_OrthonormalizePart(&pose[PART_COLUMN]);
    Rider_OrthonormalizePart(&pose[PART_HANDLEBARS]);
    Rider_OrthonormalizePart(&pose[PART_HEAD]);
    Rider_OrthonormalizePart(&pose[PART_TORSO]);
    Rider_OrthonormalizePart(&pose[PART_PELVIS]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_FOREARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_FOREARM]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_HAND]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_HAND]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_SHIN]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_SHIN]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_FOOT]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_FOOT]);
}

/* unpack one key and place it on the craft. Positions are stored in tenths, directions in 127ths. */
void Rider_PlaceKey(Craft *craft, FrameKey *key, Frame *part) {
    f32 x;
    f32 y;
    f32 z;

    x = key->pos[0] * 0.1f;
    y = key->pos[1] * 0.1f;
    z = key->pos[2] * 0.1f;
    part->pos.x = craft->sideX * x + craft->upX * y + craft->forwardX * z + craft->posX;
    part->pos.y = craft->sideY * x + craft->upY * y + craft->forwardY * z + craft->posY;
    part->pos.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z + craft->posZ;
    x = key->at[0] * 0.00787402f;
    y = key->at[1] * 0.00787402f;
    z = key->at[2] * 0.00787402f;
    part->at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
    part->at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
    part->at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    x = key->up[0] * 0.00787402f;
    y = key->up[1] * 0.00787402f;
    z = key->up[2] * 0.00787402f;
    part->up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
    part->up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
    part->up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
}

/* the whole pose from one frame of a key-frame animation, fixed to the craft. Returns the next frame, or -1
   after the last one. */
s32 Rider_PoseFromAnim(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    AnimHeader *anim;

    anim = gRiderAnims[animId];
    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_CRAFT][frame]], &pose[PART_CRAFT]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_COLUMN][frame]], &pose[PART_COLUMN]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_HANDLEBARS][frame]], &pose[PART_HANDLEBARS]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_HEAD][frame]], &pose[PART_HEAD]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_TORSO][frame]], &pose[PART_TORSO]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_PELVIS][frame]], &pose[PART_PELVIS]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_UPPER_ARM][frame]], &pose[PART_LEFT_UPPER_ARM]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_UPPER_ARM][frame]], &pose[PART_RIGHT_UPPER_ARM]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_THIGH][frame]], &pose[PART_LEFT_THIGH]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_THIGH][frame]], &pose[PART_RIGHT_THIGH]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_SHIN][frame]], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_SHIN][frame]], &pose[PART_RIGHT_SHIN]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_FOOT][frame]], &pose[PART_LEFT_FOOT]);
    Rider_PlaceKey(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_FOOT][frame]], &pose[PART_RIGHT_FOOT]);
    frame++;
    if (frame >= anim->count) {
        frame = -1;
    }
    return frame;
}

/* the same for the podium animations, which are loaded one frame at a time */
s32 Rider_PoseFromStreamedAnim(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    s32 stream = animId - ANIM_PODIUM_1;
    s32 pad;
    Craft *craft;

    if (frame >= gKeyFrameCounts[stream]) {
        frame = gKeyFrameCounts[stream] - 1;
    }
    Asset_ReadKeyFrame(stream, frame);
    craft = &gCrafts[craftId];
    Rider_PlaceKey(craft, &gKeyFrame[1], &pose[PART_CRAFT]);
    Rider_PlaceKey(craft, &gKeyFrame[0], &pose[PART_COLUMN]);
    Rider_PlaceKey(craft, &gKeyFrame[15], &pose[PART_HANDLEBARS]);
    Rider_PlaceKey(craft, &gKeyFrame[7], &pose[PART_HEAD]);
    Rider_PlaceKey(craft, &gKeyFrame[14], &pose[PART_TORSO]);
    Rider_PlaceKey(craft, &gKeyFrame[6], &pose[PART_PELVIS]);
    Rider_PlaceKey(craft, &gKeyFrame[10], &pose[PART_LEFT_UPPER_ARM]);
    Rider_PlaceKey(craft, &gKeyFrame[13], &pose[PART_RIGHT_UPPER_ARM]);
    Rider_PlaceKey(craft, &gKeyFrame[9], &pose[PART_LEFT_FOREARM]);
    Rider_PlaceKey(craft, &gKeyFrame[12], &pose[PART_RIGHT_FOREARM]);
    Rider_PlaceKey(craft, &gKeyFrame[8], &pose[PART_LEFT_HAND]);
    Rider_PlaceKey(craft, &gKeyFrame[11], &pose[PART_RIGHT_HAND]);
    Rider_PlaceKey(craft, &gKeyFrame[2], &pose[PART_LEFT_THIGH]);
    Rider_PlaceKey(craft, &gKeyFrame[5], &pose[PART_RIGHT_THIGH]);
    Rider_PlaceKey(craft, &gKeyFrame[1], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKey(craft, &gKeyFrame[4], &pose[PART_RIGHT_SHIN]);
    Rider_PlaceKey(craft, &gKeyFrame[0], &pose[PART_LEFT_FOOT]);
    Rider_PlaceKey(craft, &gKeyFrame[3], &pose[PART_RIGHT_FOOT]);
    frame++;
    if (frame >= gKeyFrameCounts[stream]) {
        frame = -1;
    }
    return frame;
}

/* two-bone inverse kinematics: place an elbow or knee between two given joints. The lengths of both bones come
   squared; the joint bends towards the hint. If the two joints are too far apart, it lies on the line between them. */
void Rider_SolveMiddleJoint(f32 *outX, f32 *outY, f32 *outZ, f32 fromX, f32 fromY, f32 fromZ, f32 toX, f32 toY, f32 toZ, f32 fromLengthSq, f32 toLengthSq, f32 hintX, f32 hintY, f32 hintZ) {
    f32 k;
    f32 x;
    f32 y;
    f32 z;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    f32 footX;
    f32 footY;
    f32 footZ;

    x = toX - fromX;
    y = toY - fromY;
    z = toZ - fromZ;
    k = x * x + y * y + z * z;
    if (k < 0.000001) {
        goto straight;
    }
    k = 0.5 / k * (fromLengthSq - toLengthSq + k);
    footX = k * x + fromX;
    footY = k * y + fromY;
    footZ = k * z + fromZ;
    k = fromLengthSq - (footX - fromX) * (footX - fromX) - (footY - fromY) * (footY - fromY) - (footZ - fromZ) * (footZ - fromZ);
    if (k <= 0.0f) {
        goto straight;
    }
    if (1) {
    }
    normalX = hintY * z - hintZ * y;
    normalY = hintZ * x - hintX * z;
    normalZ = hintX * y - hintY * x;
    hintX = y * normalZ - z * normalY;
    hintY = z * normalX - x * normalZ;
    hintZ = x * normalY - y * normalX;
    normalX = hintX * hintX + hintY * hintY + hintZ * hintZ;
    if (normalX == 0.0f) {
        goto straight;
    }
    k = sqrtf(k / normalX);
    *outX = k * hintX + footX;
    *outY = k * hintY + footY;
    *outZ = k * hintZ + footZ;
    return;

straight:
    fromLengthSq = sqrtf(fromLengthSq);
    k = sqrtf(toLengthSq);
    normalX = fromLengthSq / (fromLengthSq + k);
    *outX = normalX * x + fromX;
    *outY = normalX * y + fromY;
    *outZ = normalX * z + fromZ;
}

/* mix two frames of a part: 0 gives `from`, 1 gives `to` */
void Rider_BlendPart(Frame *out, f32 amount, Frame *from, Frame *to) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;

    out->pos.x = (to->pos.x - from->pos.x) * amount + from->pos.x;
    out->pos.y = (to->pos.y - from->pos.y) * amount + from->pos.y;
    out->pos.z = (to->pos.z - from->pos.z) * amount + from->pos.z;
    x = (to->at.x - from->at.x) * amount + from->at.x;
    y = (to->at.y - from->at.y) * amount + from->at.y;
    z = (to->at.z - from->at.z) * amount + from->at.z;
    len = x * x + y * y + z * z;
    if (len != 0.0f) {
        len = 1.0f / sqrtf(len);
        out->at.x = len * x;
        out->at.y = len * y;
        out->at.z = len * z;
        x = (to->up.x - from->up.x) * amount + from->up.x;
        y = (to->up.y - from->up.y) * amount + from->up.y;
        z = (to->up.z - from->up.z) * amount + from->up.z;
        len = x * x + y * y + z * z;
        if (len != 0.0f) {
            len = 1.0f / sqrtf(len);
            out->up.x = len * x;
            out->up.y = len * y;
            out->up.z = len * z;
            x = out->up.y * out->at.z - out->up.z * out->at.y;
            y = out->up.z * out->at.x - out->up.x * out->at.z;
            z = out->up.x * out->at.y - out->up.y * out->at.x;
            len = x * x + y * y + z * z;
            if (len != 0.0f) {
                len = 1.0f / sqrtf(len);
                x *= len;
                y *= len;
                z *= len;
                out->up.x = out->at.y * z - out->at.z * y;
                out->up.y = out->at.z * x - out->at.x * z;
                out->up.z = out->at.x * y - out->at.y * x;
            }
        }
    }
}

/* the same for all 18 parts */
void Rider_BlendPose(Frame *out, f32 amount, Frame *from, Frame *to) {
    Rider_BlendPart(&out[PART_CRAFT], amount, &from[PART_CRAFT], &to[PART_CRAFT]);
    Rider_BlendPart(&out[PART_COLUMN], amount, &from[PART_COLUMN], &to[PART_COLUMN]);
    Rider_BlendPart(&out[PART_HANDLEBARS], amount, &from[PART_HANDLEBARS], &to[PART_HANDLEBARS]);
    Rider_BlendPart(&out[PART_HEAD], amount, &from[PART_HEAD], &to[PART_HEAD]);
    Rider_BlendPart(&out[PART_TORSO], amount, &from[PART_TORSO], &to[PART_TORSO]);
    Rider_BlendPart(&out[PART_PELVIS], amount, &from[PART_PELVIS], &to[PART_PELVIS]);
    Rider_BlendPart(&out[PART_LEFT_UPPER_ARM], amount, &from[PART_LEFT_UPPER_ARM], &to[PART_LEFT_UPPER_ARM]);
    Rider_BlendPart(&out[PART_RIGHT_UPPER_ARM], amount, &from[PART_RIGHT_UPPER_ARM], &to[PART_RIGHT_UPPER_ARM]);
    Rider_BlendPart(&out[PART_LEFT_FOREARM], amount, &from[PART_LEFT_FOREARM], &to[PART_LEFT_FOREARM]);
    Rider_BlendPart(&out[PART_RIGHT_FOREARM], amount, &from[PART_RIGHT_FOREARM], &to[PART_RIGHT_FOREARM]);
    Rider_BlendPart(&out[PART_LEFT_HAND], amount, &from[PART_LEFT_HAND], &to[PART_LEFT_HAND]);
    Rider_BlendPart(&out[PART_RIGHT_HAND], amount, &from[PART_RIGHT_HAND], &to[PART_RIGHT_HAND]);
    Rider_BlendPart(&out[PART_LEFT_THIGH], amount, &from[PART_LEFT_THIGH], &to[PART_LEFT_THIGH]);
    Rider_BlendPart(&out[PART_RIGHT_THIGH], amount, &from[PART_RIGHT_THIGH], &to[PART_RIGHT_THIGH]);
    Rider_BlendPart(&out[PART_LEFT_SHIN], amount, &from[PART_LEFT_SHIN], &to[PART_LEFT_SHIN]);
    Rider_BlendPart(&out[PART_RIGHT_SHIN], amount, &from[PART_RIGHT_SHIN], &to[PART_RIGHT_SHIN]);
    Rider_BlendPart(&out[PART_LEFT_FOOT], amount, &from[PART_LEFT_FOOT], &to[PART_LEFT_FOOT]);
    Rider_BlendPart(&out[PART_RIGHT_FOOT], amount, &from[PART_RIGHT_FOOT], &to[PART_RIGHT_FOOT]);
}

/* decide for an animation which joints are fixed to the pose, which follow it on a spring and which hold the
   handlebars. -1, used during a blend, leaves them all sprung. */
void Rider_SetJointModes(s32 craftId, s32 animId) {
    Craft *craft;
    Joint *joint;

    craft = &gCrafts[craftId];
    if (animId >= ANIM_PODIUM_1 && animId < ANIM_RIDE) {
        craft->barsSprung = 0;
    } else {
        craft->barsSprung = 1;
    }
    if (animId == ANIM_THROWN || animId == ANIM_HANG_ON || animId == ANIM_STAND || (animId >= ANIM_PODIUM_1 && animId < ANIM_RIDE)) {
        for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
            joint->mode = JOINT_FIXED;
        }
        if (animId == ANIM_HANG_ON) {
            craft->hangFrames = 0;
        }
    } else {
        for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
            joint->mode = JOINT_SPRUNG;
        }
    }
    switch (animId) {
    case ANIM_RIDE:
    case ANIM_DIVE:
        if (craft->ridesDolphin == 0) {
            craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_ON_DECK;
            craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_ON_DECK;
            craft->joints[JOINT_RIGHT_TOE].mode = JOINT_ON_DECK;
            craft->joints[JOINT_LEFT_TOE].mode = JOINT_ON_DECK;
            craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
            craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        } else {
            craft->joints[JOINT_RIGHT_HIP].mode = JOINT_FIXED;
            craft->joints[JOINT_LEFT_HIP].mode = JOINT_FIXED;
            craft->joints[JOINT_PELVIS].mode = JOINT_FIXED;
            craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_FIXED;
            craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_FIXED;
        }
        break;
    case ANIM_HANG_ON:
        craft->joints[JOINT_PELVIS].mode = JOINT_ABOVE_DECK;
        craft->joints[JOINT_RIGHT_HIP].mode = JOINT_ABOVE_DECK;
        craft->joints[JOINT_LEFT_HIP].mode = JOINT_ABOVE_DECK;
        craft->joints[JOINT_RIGHT_SHOULDER].mode = JOINT_ABOVE_DECK;
        craft->joints[JOINT_LEFT_SHOULDER].mode = JOINT_ABOVE_DECK;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        break;
    case ANIM_IDLE:
        craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        break;
    case ANIM_WAIT_FOR_START:
        craft->joints[JOINT_RIGHT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_PELVIS].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        break;
    case ANIM_HANDSTAND:
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_PELVIS].mode = JOINT_FIXED;
        craft->barsSprung = 0;
        break;
    case ANIM_STAND:
        craft->barsSprung = 0;
        break;
    case ANIM_CLIMB_ON:
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_PELVIS].mode = JOINT_FIXED;
        craft->joints[JOINT_HEAD].mode = JOINT_FIXED;
        craft->joints[JOINT_GAZE].mode = JOINT_FIXED;
        break;
    case ANIM_LEFT_FIST_UP:
        craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        break;
    case ANIM_RIDE_BACKWARDS:
        craft->joints[JOINT_RIGHT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_HIP].mode = JOINT_FIXED;
        craft->joints[JOINT_PELVIS].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_KNEE].mode = JOINT_FIXED;
        break;
    case ANIM_BOTH_ARMS_UP:
    case ANIM_RECORD_POSE:
        craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_FIXED;
        break;
    case ANIM_HAND_AT_HIP:
        craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        break;
    case ANIM_SHAKE_HEAD:
        craft->joints[JOINT_RIGHT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_RIGHT_ANKLE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_KNEE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_TOE].mode = JOINT_FIXED;
        craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_FIXED;
        break;
    }
}

/* start an animation: at once if blendStep is 1, else mixed in by that much more each frame. Returns -1 if it is
   already running. */
s32 Rider_StartAnim(s32 craftId, s32 animId, s32 frame, f32 blendStep, u16 held) {
    Craft *craft;

    if (blendStep == 1.0f) {
        craft = &gCrafts[craftId];
        if (craft->anim == animId) {
            return -1;
        }
        craft->anim = animId;
        craft->nextAnim = -1;
        craft->animFrame = frame;
        craft->idleFrames = 0;
        craft->blend = 0.0f;
        Rider_SetJointModes(craftId, animId);
    } else {
        craft = &gCrafts[craftId];
        if (craft->nextAnim == animId) {
            return -1;
        }
        craft->nextAnim = animId;
        craft->nextAnimFrame = frame;
        craft->idleFrames = 0;
        craft->blend = craft->blendStep = blendStep;
        craft->nextAnimHeld = held;
        Rider_SetJointModes(craftId, -1);
    }
    return 0;
}

/* like Rider_PlaceKey, but only the heading of the craft counts: the part stays upright when the craft tilts */
void Rider_PlaceKeyLevel(Craft *craft, FrameKey *key, Frame *part) {
    f32 x;
    f32 y;
    f32 z;

    x = key->pos[0] * 0.1f;
    y = key->pos[1] * 0.1f;
    z = key->pos[2] * 0.1f;
    part->pos.x = craft->levelSideX * x + craft->levelForwardX * z + craft->posX;
    part->pos.y = craft->posY + y;
    part->pos.z = craft->levelSideZ * x + craft->levelForwardZ * z + craft->posZ;
    x = key->at[0] * 0.00787402f;
    y = key->at[1] * 0.00787402f;
    z = key->at[2] * 0.00787402f;
    part->at.x = craft->levelSideX * x + craft->levelForwardX * z;
    part->at.y = y;
    part->at.z = craft->levelSideZ * x + craft->levelForwardZ * z;
    x = key->up[0] * 0.00787402f;
    y = key->up[1] * 0.00787402f;
    z = key->up[2] * 0.00787402f;
    part->up.x = craft->levelSideX * x + craft->levelForwardX * z;
    part->up.y = y;
    part->up.z = craft->levelSideZ * x + craft->levelForwardZ * z;
}

/* a pose with the body upright and the feet on the craft. A hand marked as on the bars stays there: shoulders and
   torso are pulled within reach (three rounds), then the elbow is solved. */
s32 Rider_PoseOnBars(s32 craftId, Frame *pose, s32 animId, s32 frame, s32 leftOnBars, s32 rightOnBars) {
    Craft *craft;
    AnimHeader *anim;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 d;
    f32 midX;
    f32 midY;
    f32 length;
    s32 i;

    anim = gRiderAnims[animId];
    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    craft = &gCrafts[craftId];
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_PELVIS][frame]], &pose[PART_PELVIS]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_THIGH][frame]], &pose[PART_LEFT_THIGH]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_THIGH][frame]], &pose[PART_RIGHT_THIGH]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOOT][frame]], &pose[PART_LEFT_FOOT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOOT][frame]], &pose[PART_RIGHT_FOOT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_SHIN][frame]], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_SHIN][frame]], &pose[PART_RIGHT_SHIN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_CRAFT][frame]], &pose[PART_CRAFT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_COLUMN][frame]], &pose[PART_COLUMN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_HANDLEBARS][frame]], &pose[PART_HANDLEBARS]);
    if (leftOnBars != 0) {
        Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    } else {
        Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    }
    if (rightOnBars != 0) {
        Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    } else {
        Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    }
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_TORSO][frame]], &pose[PART_TORSO]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_UPPER_ARM][frame]], &pose[PART_LEFT_UPPER_ARM]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_UPPER_ARM][frame]], &pose[PART_RIGHT_UPPER_ARM]);
    for (i = 3; i != 0; i--) {
        if (leftOnBars != 0) {
            x = pose[PART_LEFT_UPPER_ARM].pos.x - pose[PART_LEFT_HAND].pos.x;
            y = pose[PART_LEFT_UPPER_ARM].pos.y - pose[PART_LEFT_HAND].pos.y;
            z = pose[PART_LEFT_UPPER_ARM].pos.z - pose[PART_LEFT_HAND].pos.z;
            t = x * x + y * y + z * z;
            if (t > (14.483002 + 4.517) * (14.483002 + 4.517)) {
                t = (14.483002 + 4.517) / sqrtf(t);
                pose[PART_LEFT_UPPER_ARM].pos.x = pose[PART_LEFT_HAND].pos.x + t * x;
                pose[PART_LEFT_UPPER_ARM].pos.y = pose[PART_LEFT_HAND].pos.y + t * y;
                pose[PART_LEFT_UPPER_ARM].pos.z = pose[PART_LEFT_HAND].pos.z + t * z;
            }
            x = pose[PART_LEFT_UPPER_ARM].pos.x - pose[PART_TORSO].pos.x;
            y = pose[PART_LEFT_UPPER_ARM].pos.y - pose[PART_TORSO].pos.y;
            z = pose[PART_LEFT_UPPER_ARM].pos.z - pose[PART_TORSO].pos.z;
            t = 14.367054f / sqrtf(x * x + y * y + z * z);
            pose[PART_LEFT_UPPER_ARM].pos.x = pose[PART_TORSO].pos.x + t * x;
            pose[PART_LEFT_UPPER_ARM].pos.y = pose[PART_TORSO].pos.y + t * y;
            pose[PART_LEFT_UPPER_ARM].pos.z = pose[PART_TORSO].pos.z + t * z;
        }
        if (rightOnBars != 0) {
            x = pose[PART_RIGHT_UPPER_ARM].pos.x - pose[PART_RIGHT_HAND].pos.x;
            y = pose[PART_RIGHT_UPPER_ARM].pos.y - pose[PART_RIGHT_HAND].pos.y;
            z = pose[PART_RIGHT_UPPER_ARM].pos.z - pose[PART_RIGHT_HAND].pos.z;
            t = x * x + y * y + z * z;
            if (t > (14.483002 + 4.517) * (14.483002 + 4.517)) {
                t = (14.483002 + 4.517) / sqrtf(t);
                pose[PART_RIGHT_UPPER_ARM].pos.x = pose[PART_RIGHT_HAND].pos.x + t * x;
                pose[PART_RIGHT_UPPER_ARM].pos.y = pose[PART_RIGHT_HAND].pos.y + t * y;
                pose[PART_RIGHT_UPPER_ARM].pos.z = pose[PART_RIGHT_HAND].pos.z + t * z;
            }
            x = pose[PART_RIGHT_UPPER_ARM].pos.x - pose[PART_TORSO].pos.x;
            y = pose[PART_RIGHT_UPPER_ARM].pos.y - pose[PART_TORSO].pos.y;
            z = pose[PART_RIGHT_UPPER_ARM].pos.z - pose[PART_TORSO].pos.z;
            t = 14.367054f / sqrtf(x * x + y * y + z * z);
            pose[PART_RIGHT_UPPER_ARM].pos.x = pose[PART_TORSO].pos.x + t * x;
            pose[PART_RIGHT_UPPER_ARM].pos.y = pose[PART_TORSO].pos.y + t * y;
            pose[PART_RIGHT_UPPER_ARM].pos.z = pose[PART_TORSO].pos.z + t * z;
        }
        x = pose[PART_LEFT_UPPER_ARM].pos.x - pose[PART_RIGHT_UPPER_ARM].pos.x;
        y = pose[PART_LEFT_UPPER_ARM].pos.y - pose[PART_RIGHT_UPPER_ARM].pos.y;
        z = pose[PART_LEFT_UPPER_ARM].pos.z - pose[PART_RIGHT_UPPER_ARM].pos.z;
        length = sqrtf(x * x + y * y + z * z);
        midX = (pose[PART_RIGHT_UPPER_ARM].pos.x + pose[PART_LEFT_UPPER_ARM].pos.x) * 0.5;
        x *= (f32) (7.0 / length);
        pose[PART_LEFT_UPPER_ARM].pos.x = x + midX;
        midY = (pose[PART_RIGHT_UPPER_ARM].pos.y + pose[PART_LEFT_UPPER_ARM].pos.y) * 0.5;
        y *= (f32) (7.0 / length);
        pose[PART_LEFT_UPPER_ARM].pos.y = y + midY;
        if (1) {}
        t = (pose[PART_RIGHT_UPPER_ARM].pos.z + pose[PART_LEFT_UPPER_ARM].pos.z) * 0.5;
        z *= (f32) (7.0 / length);
        pose[PART_LEFT_UPPER_ARM].pos.z = z + t;
        pose[PART_RIGHT_UPPER_ARM].pos.x = midX - x;
        pose[PART_RIGHT_UPPER_ARM].pos.y = midY - y;
        pose[PART_RIGHT_UPPER_ARM].pos.z = t - z;
    }
    x = (pose[PART_LEFT_UPPER_ARM].pos.x + pose[PART_RIGHT_UPPER_ARM].pos.x) * 0.5 - pose[PART_TORSO].pos.x;
    y = (pose[PART_LEFT_UPPER_ARM].pos.y + pose[PART_RIGHT_UPPER_ARM].pos.y) * 0.5 - pose[PART_TORSO].pos.y;
    z = (pose[PART_LEFT_UPPER_ARM].pos.z + pose[PART_RIGHT_UPPER_ARM].pos.z) * 0.5 - pose[PART_TORSO].pos.z;
    t = 1.0f / sqrtf(x * x + y * y + z * z);
    pose[PART_TORSO].at.x = t * x;
    pose[PART_TORSO].at.y = t * y;
    pose[PART_TORSO].at.z = t * z;
    x = (pose[PART_RIGHT_UPPER_ARM].pos.z - pose[PART_TORSO].pos.z) * (pose[PART_LEFT_UPPER_ARM].pos.y - pose[PART_TORSO].pos.y) - (pose[PART_LEFT_UPPER_ARM].pos.z - pose[PART_TORSO].pos.z) * (pose[PART_RIGHT_UPPER_ARM].pos.y - pose[PART_TORSO].pos.y);
    y = (pose[PART_RIGHT_UPPER_ARM].pos.x - pose[PART_TORSO].pos.x) * (pose[PART_LEFT_UPPER_ARM].pos.z - pose[PART_TORSO].pos.z) - (pose[PART_LEFT_UPPER_ARM].pos.x - pose[PART_TORSO].pos.x) * (pose[PART_RIGHT_UPPER_ARM].pos.z - pose[PART_TORSO].pos.z);
    z = (pose[PART_RIGHT_UPPER_ARM].pos.y - pose[PART_TORSO].pos.y) * (pose[PART_LEFT_UPPER_ARM].pos.x - pose[PART_TORSO].pos.x) - (pose[PART_LEFT_UPPER_ARM].pos.y - pose[PART_TORSO].pos.y) * (pose[PART_RIGHT_UPPER_ARM].pos.x - pose[PART_TORSO].pos.x);
    t = 1.0f / sqrtf(x * x + y * y + z * z);
    pose[PART_TORSO].up.x = t * x;
    pose[PART_TORSO].up.y = t * y;
    pose[PART_TORSO].up.z = t * z;
    if (leftOnBars != 0) {
        Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
        Rider_SolveMiddleJoint(&pose[PART_LEFT_FOREARM].pos.x, &pose[PART_LEFT_FOREARM].pos.y, &pose[PART_LEFT_FOREARM].pos.z, pose[PART_LEFT_UPPER_ARM].pos.x, pose[PART_LEFT_UPPER_ARM].pos.y, pose[PART_LEFT_UPPER_ARM].pos.z,
                      pose[PART_LEFT_HAND].pos.x, pose[PART_LEFT_HAND].pos.y, pose[PART_LEFT_HAND].pos.z, 72.98288f, 109.348846f,
                      -(0.5 * (pose[PART_LEFT_HAND].pos.x + pose[PART_LEFT_UPPER_ARM].pos.x)) + pose[PART_LEFT_FOREARM].pos.x,
                      -(0.5 * (pose[PART_LEFT_HAND].pos.y + pose[PART_LEFT_UPPER_ARM].pos.y)) + pose[PART_LEFT_FOREARM].pos.y,
                      -(0.5 * (pose[PART_LEFT_HAND].pos.z + pose[PART_LEFT_UPPER_ARM].pos.z)) + pose[PART_LEFT_FOREARM].pos.z);
        pose[PART_LEFT_UPPER_ARM].at.x = pose[PART_LEFT_FOREARM].pos.x - pose[PART_LEFT_UPPER_ARM].pos.x;
        pose[PART_LEFT_UPPER_ARM].at.y = pose[PART_LEFT_FOREARM].pos.y - pose[PART_LEFT_UPPER_ARM].pos.y;
        pose[PART_LEFT_UPPER_ARM].at.z = pose[PART_LEFT_FOREARM].pos.z - pose[PART_LEFT_UPPER_ARM].pos.z;
        pose[PART_LEFT_UPPER_ARM].up.x = craft->forwardX;
        pose[PART_LEFT_UPPER_ARM].up.y = craft->forwardY;
        pose[PART_LEFT_UPPER_ARM].up.z = craft->forwardZ;
        Rider_OrthonormalizePart(&pose[PART_LEFT_UPPER_ARM]);
        pose[PART_LEFT_FOREARM].at.x = pose[PART_LEFT_HAND].pos.x - pose[PART_LEFT_FOREARM].pos.x;
        pose[PART_LEFT_FOREARM].at.y = pose[PART_LEFT_HAND].pos.y - pose[PART_LEFT_FOREARM].pos.y;
        pose[PART_LEFT_FOREARM].at.z = pose[PART_LEFT_HAND].pos.z - pose[PART_LEFT_FOREARM].pos.z;
        pose[PART_LEFT_FOREARM].up.x = craft->upX;
        pose[PART_LEFT_FOREARM].up.y = craft->upY;
        pose[PART_LEFT_FOREARM].up.z = craft->upZ;
        Rider_OrthonormalizePart(&pose[PART_LEFT_FOREARM]);
    } else {
        Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
    }
    if (rightOnBars != 0) {
        Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
        Rider_SolveMiddleJoint(&pose[PART_RIGHT_FOREARM].pos.x, &pose[PART_RIGHT_FOREARM].pos.y, &pose[PART_RIGHT_FOREARM].pos.z, pose[PART_RIGHT_UPPER_ARM].pos.x, pose[PART_RIGHT_UPPER_ARM].pos.y, pose[PART_RIGHT_UPPER_ARM].pos.z,
                      pose[PART_RIGHT_HAND].pos.x, pose[PART_RIGHT_HAND].pos.y, pose[PART_RIGHT_HAND].pos.z, 72.98288f, 109.348846f,
                      -(0.5 * (pose[PART_RIGHT_HAND].pos.x + pose[PART_RIGHT_UPPER_ARM].pos.x)) + pose[PART_RIGHT_FOREARM].pos.x,
                      -(0.5 * (pose[PART_RIGHT_HAND].pos.y + pose[PART_RIGHT_UPPER_ARM].pos.y)) + pose[PART_RIGHT_FOREARM].pos.y,
                      -(0.5 * (pose[PART_RIGHT_HAND].pos.z + pose[PART_RIGHT_UPPER_ARM].pos.z)) + pose[PART_RIGHT_FOREARM].pos.z);
        pose[PART_RIGHT_UPPER_ARM].at.x = pose[PART_RIGHT_FOREARM].pos.x - pose[PART_RIGHT_UPPER_ARM].pos.x;
        pose[PART_RIGHT_UPPER_ARM].at.y = pose[PART_RIGHT_FOREARM].pos.y - pose[PART_RIGHT_UPPER_ARM].pos.y;
        pose[PART_RIGHT_UPPER_ARM].at.z = pose[PART_RIGHT_FOREARM].pos.z - pose[PART_RIGHT_UPPER_ARM].pos.z;
        pose[PART_RIGHT_UPPER_ARM].up.x = craft->forwardX;
        pose[PART_RIGHT_UPPER_ARM].up.y = craft->forwardY;
        pose[PART_RIGHT_UPPER_ARM].up.z = craft->forwardZ;
        Rider_OrthonormalizePart(&pose[PART_RIGHT_UPPER_ARM]);
        pose[PART_RIGHT_FOREARM].at.x = pose[PART_RIGHT_HAND].pos.x - pose[PART_RIGHT_FOREARM].pos.x;
        pose[PART_RIGHT_FOREARM].at.y = pose[PART_RIGHT_HAND].pos.y - pose[PART_RIGHT_FOREARM].pos.y;
        pose[PART_RIGHT_FOREARM].at.z = pose[PART_RIGHT_HAND].pos.z - pose[PART_RIGHT_FOREARM].pos.z;
        pose[PART_RIGHT_FOREARM].up.x = craft->upX;
        pose[PART_RIGHT_FOREARM].up.y = craft->upY;
        pose[PART_RIGHT_FOREARM].up.z = craft->upZ;
        Rider_OrthonormalizePart(&pose[PART_RIGHT_FOREARM]);
    } else {
        Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
    }
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_HEAD][frame]], &pose[PART_HEAD]);
    pose[PART_HEAD].pos.x = 14.483002 * pose[PART_TORSO].at.x + pose[PART_TORSO].pos.x;
    pose[PART_HEAD].pos.y = 14.483002 * pose[PART_TORSO].at.y + pose[PART_TORSO].pos.y;
    pose[PART_HEAD].pos.z = 14.483002 * pose[PART_TORSO].at.z + pose[PART_TORSO].pos.z;
    frame++;
    if (frame >= anim->count) {
        frame = -1;
    }
    return frame;
}

/* the whole pose from a key-frame animation, upright whatever the tilt of the craft */
s32 Rider_PoseFromAnimLevel(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    AnimHeader *anim;

    anim = gRiderAnims[animId];
    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_CRAFT][frame]], &pose[PART_CRAFT]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_COLUMN][frame]], &pose[PART_COLUMN]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_HANDLEBARS][frame]], &pose[PART_HANDLEBARS]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_HEAD][frame]], &pose[PART_HEAD]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_TORSO][frame]], &pose[PART_TORSO]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_PELVIS][frame]], &pose[PART_PELVIS]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_UPPER_ARM][frame]], &pose[PART_LEFT_UPPER_ARM]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_UPPER_ARM][frame]], &pose[PART_RIGHT_UPPER_ARM]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_THIGH][frame]], &pose[PART_LEFT_THIGH]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_THIGH][frame]], &pose[PART_RIGHT_THIGH]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_SHIN][frame]], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_SHIN][frame]], &pose[PART_RIGHT_SHIN]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_LEFT_FOOT][frame]], &pose[PART_LEFT_FOOT]);
    Rider_PlaceKeyLevel(&gCrafts[craftId], &anim->keys[anim->index[PART_RIGHT_FOOT][frame]], &pose[PART_RIGHT_FOOT]);
    frame++;
    if (frame >= anim->count) {
        frame = -1;
    }
    return frame;
}

/* shifting the feet while the craft rests. The kind, chosen at random, says which half of the animation plays and
   whether it repeats. */
s32 Rider_PoseIdle(s32 craftId, Frame *pose, s32 animId, s32 frame, s32 leftOnBars, s32 rightOnBars) {
    s32 next;

    next = Rider_PoseOnBars(craftId, pose, animId, frame, leftOnBars, rightOnBars);
    if (next == 0x19) {
        if (gAiCraft->idleKind == 2 || gAiCraft->idleKind == 1) {
            next = -1;
        }
    } else if (next < 0) {
        if (gAiCraft->idleKind == 1) {
            next = 1;
        }
    }
    return next;
}

/* standing on the seat: the pelvis moves with the lean and with the bumps of the craft, then knees and elbows are
   solved. Frame 0x26 ends the plain stand; the somersault lies behind it. */
s32 Rider_PoseStand(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    Craft *craft;
    AnimHeader *anim;
    f32 x;
    f32 y;
    f32 z;
    f32 pad;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 t;

    anim = gRiderAnims[animId];
    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    craft = &gCrafts[craftId];
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_CRAFT][frame]], &pose[PART_CRAFT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_COLUMN][frame]], &pose[PART_COLUMN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_HANDLEBARS][frame]], &pose[PART_HANDLEBARS]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_PELVIS][frame]], &pose[PART_PELVIS]);
    x = pose[PART_PELVIS].pos.x - craft->posX;
    y = pose[PART_PELVIS].pos.y - craft->posY;
    z = pose[PART_PELVIS].pos.z - craft->posZ;
    t = craft->lean * gStandLeanShift;
    offsetX = craft->sideX * t;
    offsetY = craft->sideY * t;
    offsetZ = craft->sideZ * t;
    t = (craft->pelvisHeightRatio * 0.9f - 0.9f) * (x * craft->upX + y * craft->upY + z * craft->upZ);
    x += craft->posX + t * craft->upX + offsetX;
    offsetX = x - pose[PART_PELVIS].pos.x;
    y += craft->posY + t * craft->upY + offsetY;
    offsetY = y - pose[PART_PELVIS].pos.y;
    z += craft->posZ + t * craft->upZ + offsetZ;
    offsetZ = z - pose[PART_PELVIS].pos.z;
    pose[PART_PELVIS].pos.x = x;
    pose[PART_PELVIS].pos.y = y;
    pose[PART_PELVIS].pos.z = z;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_THIGH][frame]], &pose[PART_LEFT_THIGH]);
    pose[PART_LEFT_THIGH].pos.x += offsetX;
    pose[PART_LEFT_THIGH].pos.y += offsetY;
    pose[PART_LEFT_THIGH].pos.z += offsetZ;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_THIGH][frame]], &pose[PART_RIGHT_THIGH]);
    pose[PART_RIGHT_THIGH].pos.x += offsetX;
    pose[PART_RIGHT_THIGH].pos.y += offsetY;
    pose[PART_RIGHT_THIGH].pos.z += offsetZ;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOOT][frame]], &pose[PART_LEFT_FOOT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOOT][frame]], &pose[PART_RIGHT_FOOT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_SHIN][frame]], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_SHIN][frame]], &pose[PART_RIGHT_SHIN]);
    Rider_SolveMiddleJoint(&pose[PART_LEFT_SHIN].pos.x, &pose[PART_LEFT_SHIN].pos.y, &pose[PART_LEFT_SHIN].pos.z, pose[PART_LEFT_THIGH].pos.x, pose[PART_LEFT_THIGH].pos.y, pose[PART_LEFT_THIGH].pos.z,
                  pose[PART_LEFT_FOOT].pos.x, pose[PART_LEFT_FOOT].pos.y, pose[PART_LEFT_FOOT].pos.z, 298.01123f, 355.76913f, pose[PART_LEFT_THIGH].up.x, pose[PART_LEFT_THIGH].up.y, pose[PART_LEFT_THIGH].up.z);
    Rider_SolveMiddleJoint(&pose[PART_RIGHT_SHIN].pos.x, &pose[PART_RIGHT_SHIN].pos.y, &pose[PART_RIGHT_SHIN].pos.z, pose[PART_RIGHT_THIGH].pos.x, pose[PART_RIGHT_THIGH].pos.y, pose[PART_RIGHT_THIGH].pos.z,
                  pose[PART_RIGHT_FOOT].pos.x, pose[PART_RIGHT_FOOT].pos.y, pose[PART_RIGHT_FOOT].pos.z, 298.01123f, 355.76913f, pose[PART_RIGHT_THIGH].up.x, pose[PART_RIGHT_THIGH].up.y, pose[PART_RIGHT_THIGH].up.z);
    pose[PART_LEFT_THIGH].at.x = pose[PART_LEFT_SHIN].pos.x - pose[PART_LEFT_THIGH].pos.x;
    pose[PART_LEFT_THIGH].at.y = pose[PART_LEFT_SHIN].pos.y - pose[PART_LEFT_THIGH].pos.y;
    pose[PART_LEFT_THIGH].at.z = pose[PART_LEFT_SHIN].pos.z - pose[PART_LEFT_THIGH].pos.z;
    pose[PART_RIGHT_THIGH].at.x = pose[PART_RIGHT_SHIN].pos.x - pose[PART_RIGHT_THIGH].pos.x;
    pose[PART_RIGHT_THIGH].at.y = pose[PART_RIGHT_SHIN].pos.y - pose[PART_RIGHT_THIGH].pos.y;
    pose[PART_RIGHT_THIGH].at.z = pose[PART_RIGHT_SHIN].pos.z - pose[PART_RIGHT_THIGH].pos.z;
    pose[PART_LEFT_SHIN].at.x = pose[PART_LEFT_FOOT].pos.x - pose[PART_LEFT_SHIN].pos.x;
    pose[PART_LEFT_SHIN].at.y = pose[PART_LEFT_FOOT].pos.y - pose[PART_LEFT_SHIN].pos.y;
    pose[PART_LEFT_SHIN].at.z = pose[PART_LEFT_FOOT].pos.z - pose[PART_LEFT_SHIN].pos.z;
    pose[PART_RIGHT_SHIN].at.x = pose[PART_RIGHT_FOOT].pos.x - pose[PART_RIGHT_SHIN].pos.x;
    pose[PART_RIGHT_SHIN].at.y = pose[PART_RIGHT_FOOT].pos.y - pose[PART_RIGHT_SHIN].pos.y;
    pose[PART_RIGHT_SHIN].at.z = pose[PART_RIGHT_FOOT].pos.z - pose[PART_RIGHT_SHIN].pos.z;
    Rider_OrthonormalizePart(&pose[PART_LEFT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_SHIN]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_SHIN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_TORSO][frame]], &pose[PART_TORSO]);
    t = pose[PART_PELVIS].pos.x - pose[PART_TORSO].pos.x;
    offsetX = t;
    pose[PART_TORSO].pos.x += t;
    t = pose[PART_PELVIS].pos.y - pose[PART_TORSO].pos.y;
    offsetY = t;
    pose[PART_TORSO].pos.y += t;
    t = pose[PART_PELVIS].pos.z - pose[PART_TORSO].pos.z;
    pose[PART_TORSO].pos.z += t;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_HEAD][frame]], &pose[PART_HEAD]);
    pose[PART_HEAD].pos.x += offsetX;
    pose[PART_HEAD].pos.y += offsetY;
    pose[PART_HEAD].pos.z += t;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_UPPER_ARM][frame]], &pose[PART_LEFT_UPPER_ARM]);
    pose[PART_LEFT_UPPER_ARM].pos.x += offsetX;
    pose[PART_LEFT_UPPER_ARM].pos.y += offsetY;
    pose[PART_LEFT_UPPER_ARM].pos.z += t;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_UPPER_ARM][frame]], &pose[PART_RIGHT_UPPER_ARM]);
    pose[PART_RIGHT_UPPER_ARM].pos.x += offsetX;
    pose[PART_RIGHT_UPPER_ARM].pos.y += offsetY;
    pose[PART_RIGHT_UPPER_ARM].pos.z += t;
    Rider_SolveMiddleJoint(&pose[PART_LEFT_FOREARM].pos.x, &pose[PART_LEFT_FOREARM].pos.y, &pose[PART_LEFT_FOREARM].pos.z, pose[PART_LEFT_UPPER_ARM].pos.x, pose[PART_LEFT_UPPER_ARM].pos.y, pose[PART_LEFT_UPPER_ARM].pos.z,
                  pose[PART_LEFT_HAND].pos.x, pose[PART_LEFT_HAND].pos.y, pose[PART_LEFT_HAND].pos.z, 72.98288f, 109.348846f, -pose[PART_LEFT_UPPER_ARM].up.x, -pose[PART_LEFT_UPPER_ARM].up.y, -pose[PART_LEFT_UPPER_ARM].up.z);
    Rider_SolveMiddleJoint(&pose[PART_RIGHT_FOREARM].pos.x, &pose[PART_RIGHT_FOREARM].pos.y, &pose[PART_RIGHT_FOREARM].pos.z, pose[PART_RIGHT_UPPER_ARM].pos.x, pose[PART_RIGHT_UPPER_ARM].pos.y, pose[PART_RIGHT_UPPER_ARM].pos.z,
                  pose[PART_RIGHT_HAND].pos.x, pose[PART_RIGHT_HAND].pos.y, pose[PART_RIGHT_HAND].pos.z, 72.98288f, 109.348846f, -pose[PART_RIGHT_UPPER_ARM].up.x, -pose[PART_RIGHT_UPPER_ARM].up.y, -pose[PART_RIGHT_UPPER_ARM].up.z);
    pose[PART_LEFT_UPPER_ARM].at.x = pose[PART_LEFT_FOREARM].pos.x - pose[PART_LEFT_UPPER_ARM].pos.x;
    pose[PART_LEFT_UPPER_ARM].at.y = pose[PART_LEFT_FOREARM].pos.y - pose[PART_LEFT_UPPER_ARM].pos.y;
    pose[PART_LEFT_UPPER_ARM].at.z = pose[PART_LEFT_FOREARM].pos.z - pose[PART_LEFT_UPPER_ARM].pos.z;
    pose[PART_LEFT_FOREARM].at.x = pose[PART_LEFT_HAND].pos.x - pose[PART_LEFT_FOREARM].pos.x;
    pose[PART_LEFT_FOREARM].at.y = pose[PART_LEFT_HAND].pos.y - pose[PART_LEFT_FOREARM].pos.y;
    pose[PART_LEFT_FOREARM].at.z = pose[PART_LEFT_HAND].pos.z - pose[PART_LEFT_FOREARM].pos.z;
    pose[PART_RIGHT_UPPER_ARM].at.x = pose[PART_RIGHT_FOREARM].pos.x - pose[PART_RIGHT_UPPER_ARM].pos.x;
    pose[PART_RIGHT_UPPER_ARM].at.y = pose[PART_RIGHT_FOREARM].pos.y - pose[PART_RIGHT_UPPER_ARM].pos.y;
    pose[PART_RIGHT_UPPER_ARM].at.z = pose[PART_RIGHT_FOREARM].pos.z - pose[PART_RIGHT_UPPER_ARM].pos.z;
    pose[PART_RIGHT_FOREARM].at.x = pose[PART_RIGHT_HAND].pos.x - pose[PART_RIGHT_FOREARM].pos.x;
    pose[PART_RIGHT_FOREARM].at.y = pose[PART_RIGHT_HAND].pos.y - pose[PART_RIGHT_FOREARM].pos.y;
    pose[PART_RIGHT_FOREARM].at.z = pose[PART_RIGHT_HAND].pos.z - pose[PART_RIGHT_FOREARM].pos.z;
    Rider_OrthonormalizePart(&pose[PART_LEFT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_FOREARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_FOREARM]);
    frame++;
    if (frame >= anim->count || frame == 0x26) {
        frame = -1;
    }
    return frame;
}

/* riding backwards. The lean counts only around frame 45, the middle of the ride. */
s32 Rider_PoseBackwards(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    Craft *craft;
    AnimHeader *anim;
    f32 shift;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 w;

    anim = gRiderAnims[animId];
    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    craft = &gCrafts[craftId];
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_CRAFT][frame]], &pose[PART_CRAFT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_COLUMN][frame]], &pose[PART_COLUMN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_HANDLEBARS][frame]], &pose[PART_HANDLEBARS]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_PELVIS][frame]], &pose[PART_PELVIS]);
    if (frame < 45) {
        if (frame < 36) {
            shift = 0.0f;
        } else {
            shift = 1.0f - (45 - frame) / 10.0f;
        }
    } else if (frame >= 55) {
        shift = 0.0f;
    } else {
        shift = 1.0f - (frame - 45) / 10.0f;
    }
    shift *= gBackwardsLeanShift * craft->lean;
    offsetX = craft->sideX * shift;
    offsetY = craft->sideY * shift;
    offsetZ = craft->sideZ * shift;
    pose[PART_PELVIS].pos.x += offsetX;
    pose[PART_PELVIS].pos.y += offsetY;
    pose[PART_PELVIS].pos.z += offsetZ;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_THIGH][frame]], &pose[PART_LEFT_THIGH]);
    pose[PART_LEFT_THIGH].pos.x += offsetX;
    pose[PART_LEFT_THIGH].pos.y += offsetY;
    pose[PART_LEFT_THIGH].pos.z += offsetZ;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_THIGH][frame]], &pose[PART_RIGHT_THIGH]);
    pose[PART_RIGHT_THIGH].pos.x += offsetX;
    pose[PART_RIGHT_THIGH].pos.y += offsetY;
    pose[PART_RIGHT_THIGH].pos.z += offsetZ;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOOT][frame]], &pose[PART_LEFT_FOOT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOOT][frame]], &pose[PART_RIGHT_FOOT]);
    if (shift < 0.0f) {
        pose[PART_RIGHT_FOOT].pos.x -= shift * craft->upX;
        pose[PART_RIGHT_FOOT].pos.y -= shift * craft->upY;
        pose[PART_RIGHT_FOOT].pos.z -= shift * craft->upZ;
    } else {
        pose[PART_LEFT_FOOT].pos.x += shift * craft->upX;
        pose[PART_LEFT_FOOT].pos.y += shift * craft->upY;
        pose[PART_LEFT_FOOT].pos.z += shift * craft->upZ;
    }
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_SHIN][frame]], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_SHIN][frame]], &pose[PART_RIGHT_SHIN]);
    Rider_SolveMiddleJoint(&pose[PART_LEFT_SHIN].pos.x, &pose[PART_LEFT_SHIN].pos.y, &pose[PART_LEFT_SHIN].pos.z, pose[PART_LEFT_THIGH].pos.x, pose[PART_LEFT_THIGH].pos.y, pose[PART_LEFT_THIGH].pos.z,
                  pose[PART_LEFT_FOOT].pos.x, pose[PART_LEFT_FOOT].pos.y, pose[PART_LEFT_FOOT].pos.z, 298.01123f, 355.76913f, pose[PART_LEFT_THIGH].up.x, pose[PART_LEFT_THIGH].up.y, pose[PART_LEFT_THIGH].up.z);
    Rider_SolveMiddleJoint(&pose[PART_RIGHT_SHIN].pos.x, &pose[PART_RIGHT_SHIN].pos.y, &pose[PART_RIGHT_SHIN].pos.z, pose[PART_RIGHT_THIGH].pos.x, pose[PART_RIGHT_THIGH].pos.y, pose[PART_RIGHT_THIGH].pos.z,
                  pose[PART_RIGHT_FOOT].pos.x, pose[PART_RIGHT_FOOT].pos.y, pose[PART_RIGHT_FOOT].pos.z, 298.01123f, 355.76913f, pose[PART_RIGHT_THIGH].up.x, pose[PART_RIGHT_THIGH].up.y, pose[PART_RIGHT_THIGH].up.z);
    pose[PART_LEFT_THIGH].at.x = pose[PART_LEFT_SHIN].pos.x - pose[PART_LEFT_THIGH].pos.x;
    pose[PART_LEFT_THIGH].at.y = pose[PART_LEFT_SHIN].pos.y - pose[PART_LEFT_THIGH].pos.y;
    pose[PART_LEFT_THIGH].at.z = pose[PART_LEFT_SHIN].pos.z - pose[PART_LEFT_THIGH].pos.z;
    pose[PART_RIGHT_THIGH].at.x = pose[PART_RIGHT_SHIN].pos.x - pose[PART_RIGHT_THIGH].pos.x;
    pose[PART_RIGHT_THIGH].at.y = pose[PART_RIGHT_SHIN].pos.y - pose[PART_RIGHT_THIGH].pos.y;
    pose[PART_RIGHT_THIGH].at.z = pose[PART_RIGHT_SHIN].pos.z - pose[PART_RIGHT_THIGH].pos.z;
    pose[PART_LEFT_SHIN].at.x = pose[PART_LEFT_FOOT].pos.x - pose[PART_LEFT_SHIN].pos.x;
    pose[PART_LEFT_SHIN].at.y = pose[PART_LEFT_FOOT].pos.y - pose[PART_LEFT_SHIN].pos.y;
    pose[PART_LEFT_SHIN].at.z = pose[PART_LEFT_FOOT].pos.z - pose[PART_LEFT_SHIN].pos.z;
    pose[PART_RIGHT_SHIN].at.x = pose[PART_RIGHT_FOOT].pos.x - pose[PART_RIGHT_SHIN].pos.x;
    pose[PART_RIGHT_SHIN].at.y = pose[PART_RIGHT_FOOT].pos.y - pose[PART_RIGHT_SHIN].pos.y;
    pose[PART_RIGHT_SHIN].at.z = pose[PART_RIGHT_FOOT].pos.z - pose[PART_RIGHT_SHIN].pos.z;
    Rider_OrthonormalizePart(&pose[PART_LEFT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_SHIN]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_SHIN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_TORSO][frame]], &pose[PART_TORSO]);
    w = pose[PART_PELVIS].pos.x - pose[PART_TORSO].pos.x;
    offsetX = w;
    pose[PART_TORSO].pos.x += w;
    w = pose[PART_PELVIS].pos.y - pose[PART_TORSO].pos.y;
    offsetY = w;
    pose[PART_TORSO].pos.y += w;
    w = pose[PART_PELVIS].pos.z - pose[PART_TORSO].pos.z;
    pose[PART_TORSO].pos.z += w;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_HEAD][frame]], &pose[PART_HEAD]);
    pose[PART_HEAD].pos.x += offsetX;
    pose[PART_HEAD].pos.y += offsetY;
    pose[PART_HEAD].pos.z += w;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_UPPER_ARM][frame]], &pose[PART_LEFT_UPPER_ARM]);
    pose[PART_LEFT_UPPER_ARM].pos.x += offsetX;
    pose[PART_LEFT_UPPER_ARM].pos.y += offsetY;
    pose[PART_LEFT_UPPER_ARM].pos.z += w;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_UPPER_ARM][frame]], &pose[PART_RIGHT_UPPER_ARM]);
    pose[PART_RIGHT_UPPER_ARM].pos.x += offsetX;
    pose[PART_RIGHT_UPPER_ARM].pos.y += offsetY;
    pose[PART_RIGHT_UPPER_ARM].pos.z += w;
    Rider_SolveMiddleJoint(&pose[PART_LEFT_FOREARM].pos.x, &pose[PART_LEFT_FOREARM].pos.y, &pose[PART_LEFT_FOREARM].pos.z, pose[PART_LEFT_UPPER_ARM].pos.x, pose[PART_LEFT_UPPER_ARM].pos.y, pose[PART_LEFT_UPPER_ARM].pos.z,
                  pose[PART_LEFT_HAND].pos.x, pose[PART_LEFT_HAND].pos.y, pose[PART_LEFT_HAND].pos.z, 72.98288f, 109.348846f, -pose[PART_LEFT_UPPER_ARM].up.x, -pose[PART_LEFT_UPPER_ARM].up.y, -pose[PART_LEFT_UPPER_ARM].up.z);
    Rider_SolveMiddleJoint(&pose[PART_RIGHT_FOREARM].pos.x, &pose[PART_RIGHT_FOREARM].pos.y, &pose[PART_RIGHT_FOREARM].pos.z, pose[PART_RIGHT_UPPER_ARM].pos.x, pose[PART_RIGHT_UPPER_ARM].pos.y, pose[PART_RIGHT_UPPER_ARM].pos.z,
                  pose[PART_RIGHT_HAND].pos.x, pose[PART_RIGHT_HAND].pos.y, pose[PART_RIGHT_HAND].pos.z, 72.98288f, 109.348846f, -pose[PART_RIGHT_UPPER_ARM].up.x, -pose[PART_RIGHT_UPPER_ARM].up.y, -pose[PART_RIGHT_UPPER_ARM].up.z);
    pose[PART_LEFT_UPPER_ARM].at.x = pose[PART_LEFT_FOREARM].pos.x - pose[PART_LEFT_UPPER_ARM].pos.x;
    pose[PART_LEFT_UPPER_ARM].at.y = pose[PART_LEFT_FOREARM].pos.y - pose[PART_LEFT_UPPER_ARM].pos.y;
    pose[PART_LEFT_UPPER_ARM].at.z = pose[PART_LEFT_FOREARM].pos.z - pose[PART_LEFT_UPPER_ARM].pos.z;
    pose[PART_LEFT_FOREARM].at.x = pose[PART_LEFT_HAND].pos.x - pose[PART_LEFT_FOREARM].pos.x;
    pose[PART_LEFT_FOREARM].at.y = pose[PART_LEFT_HAND].pos.y - pose[PART_LEFT_FOREARM].pos.y;
    pose[PART_LEFT_FOREARM].at.z = pose[PART_LEFT_HAND].pos.z - pose[PART_LEFT_FOREARM].pos.z;
    pose[PART_RIGHT_UPPER_ARM].at.x = pose[PART_RIGHT_FOREARM].pos.x - pose[PART_RIGHT_UPPER_ARM].pos.x;
    pose[PART_RIGHT_UPPER_ARM].at.y = pose[PART_RIGHT_FOREARM].pos.y - pose[PART_RIGHT_UPPER_ARM].pos.y;
    pose[PART_RIGHT_UPPER_ARM].at.z = pose[PART_RIGHT_FOREARM].pos.z - pose[PART_RIGHT_UPPER_ARM].pos.z;
    pose[PART_RIGHT_FOREARM].at.x = pose[PART_RIGHT_HAND].pos.x - pose[PART_RIGHT_FOREARM].pos.x;
    pose[PART_RIGHT_FOREARM].at.y = pose[PART_RIGHT_HAND].pos.y - pose[PART_RIGHT_FOREARM].pos.y;
    pose[PART_RIGHT_FOREARM].at.z = pose[PART_RIGHT_HAND].pos.z - pose[PART_RIGHT_FOREARM].pos.z;
    Rider_OrthonormalizePart(&pose[PART_LEFT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_FOREARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_FOREARM]);
    frame++;
    if (frame >= anim->count) {
        frame = -1;
    }
    return frame;
}

/* handstand on the handlebars. Outside frames 14 to 46 the plain animation; between them arms and body follow the
   lean and the bumps, with ten frames of blending at both ends. */
s32 Rider_PoseHandstand(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    Craft *craft;
    AnimHeader *anim;
    f32 t;
    f32 x;
    f32 y;
    f32 z;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    Frame keyPose[18];
    f32 w;

    if (frame < 14 || frame >= 47) {
        return Rider_PoseFromAnim(craftId, pose, animId, frame);
    }
    anim = gRiderAnims[animId];
    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    craft = &gCrafts[craftId];
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_CRAFT][frame]], &pose[PART_CRAFT]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_COLUMN][frame]], &pose[PART_COLUMN]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_HANDLEBARS][frame]], &pose[PART_HANDLEBARS]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_HAND][frame]], &pose[PART_LEFT_HAND]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_HAND][frame]], &pose[PART_RIGHT_HAND]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_UPPER_ARM][frame]], &pose[PART_LEFT_UPPER_ARM]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_UPPER_ARM][frame]], &pose[PART_RIGHT_UPPER_ARM]);
    t = craft->lean * gHandstandLeanShift;
    offsetX = craft->sideX * t;
    offsetY = craft->sideY * t;
    offsetZ = craft->sideZ * t;
    x = pose[PART_LEFT_UPPER_ARM].pos.x - craft->posX;
    y = pose[PART_LEFT_UPPER_ARM].pos.y - craft->posY;
    z = pose[PART_LEFT_UPPER_ARM].pos.z - craft->posZ;
    t = (craft->pelvisHeightRatio - 1.0f) * (x * craft->upX + y * craft->upY + z * craft->upZ);
    w = craft->posX + x + t * craft->upX + offsetX;
    pose[PART_LEFT_FOREARM].pos.x = w;
    x = w - pose[PART_LEFT_HAND].pos.x;
    w = craft->posY + y + t * craft->upY + offsetY;
    pose[PART_LEFT_FOREARM].pos.y = w;
    y = w - pose[PART_LEFT_HAND].pos.y;
    w = craft->posZ + z + t * craft->upZ + offsetZ;
    pose[PART_LEFT_FOREARM].pos.z = w;
    z = w - pose[PART_LEFT_HAND].pos.z;
    t = x * x + y * y + z * z;
    if (t > (14.483002 + 4.517) * (14.483002 + 4.517)) {
        t = (14.483002 + 4.517) / sqrtf(t);
        pose[PART_LEFT_FOREARM].pos.x = pose[PART_LEFT_HAND].pos.x + t * x;
        pose[PART_LEFT_FOREARM].pos.y = pose[PART_LEFT_HAND].pos.y + t * y;
        pose[PART_LEFT_FOREARM].pos.z = pose[PART_LEFT_HAND].pos.z + t * z;
    }
    x = pose[PART_RIGHT_UPPER_ARM].pos.x - craft->posX;
    y = pose[PART_RIGHT_UPPER_ARM].pos.y - craft->posY;
    z = pose[PART_RIGHT_UPPER_ARM].pos.z - craft->posZ;
    t = (craft->pelvisHeightRatio - 1.0f) * (x * craft->upX + y * craft->upY + z * craft->upZ);
    w = craft->posX + x + t * craft->upX + offsetX;
    pose[PART_RIGHT_FOREARM].pos.x = w;
    x = w - pose[PART_RIGHT_HAND].pos.x;
    w = craft->posY + y + t * craft->upY + offsetY;
    pose[PART_RIGHT_FOREARM].pos.y = w;
    y = w - pose[PART_RIGHT_HAND].pos.y;
    w = craft->posZ + z + t * craft->upZ + offsetZ;
    pose[PART_RIGHT_FOREARM].pos.z = w;
    z = w - pose[PART_RIGHT_HAND].pos.z;
    t = x * x + y * y + z * z;
    if (t > (14.483002 + 4.517) * (14.483002 + 4.517)) {
        t = (14.483002 + 4.517) / sqrtf(t);
        pose[PART_RIGHT_FOREARM].pos.x = pose[PART_RIGHT_HAND].pos.x + t * x;
        pose[PART_RIGHT_FOREARM].pos.y = pose[PART_RIGHT_HAND].pos.y + t * y;
        pose[PART_RIGHT_FOREARM].pos.z = pose[PART_RIGHT_HAND].pos.z + t * z;
    }
    offsetX = (pose[PART_LEFT_FOREARM].pos.x - pose[PART_LEFT_UPPER_ARM].pos.x + pose[PART_RIGHT_FOREARM].pos.x - pose[PART_RIGHT_UPPER_ARM].pos.x) * 0.5f;
    offsetY = (pose[PART_LEFT_FOREARM].pos.y - pose[PART_LEFT_UPPER_ARM].pos.y + pose[PART_RIGHT_FOREARM].pos.y - pose[PART_RIGHT_UPPER_ARM].pos.y) * 0.5f;
    offsetZ = (pose[PART_LEFT_FOREARM].pos.z - pose[PART_LEFT_UPPER_ARM].pos.z + pose[PART_RIGHT_FOREARM].pos.z - pose[PART_RIGHT_UPPER_ARM].pos.z) * 0.5f;
    pose[PART_LEFT_UPPER_ARM].pos.x += offsetX;
    pose[PART_LEFT_UPPER_ARM].pos.y += offsetY;
    pose[PART_LEFT_UPPER_ARM].pos.z += offsetZ;
    pose[PART_RIGHT_UPPER_ARM].pos.x += offsetX;
    pose[PART_RIGHT_UPPER_ARM].pos.y += offsetY;
    pose[PART_RIGHT_UPPER_ARM].pos.z += offsetZ;
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_FOREARM][frame]], &pose[PART_LEFT_FOREARM]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_FOREARM][frame]], &pose[PART_RIGHT_FOREARM]);
    Rider_SolveMiddleJoint(&pose[PART_LEFT_FOREARM].pos.x, &pose[PART_LEFT_FOREARM].pos.y, &pose[PART_LEFT_FOREARM].pos.z, pose[PART_LEFT_UPPER_ARM].pos.x, pose[PART_LEFT_UPPER_ARM].pos.y, pose[PART_LEFT_UPPER_ARM].pos.z,
                  pose[PART_LEFT_HAND].pos.x, pose[PART_LEFT_HAND].pos.y, pose[PART_LEFT_HAND].pos.z, 72.98288f, 109.348846f, -pose[PART_LEFT_UPPER_ARM].up.x, -pose[PART_LEFT_UPPER_ARM].up.y, -pose[PART_LEFT_UPPER_ARM].up.z);
    Rider_SolveMiddleJoint(&pose[PART_RIGHT_FOREARM].pos.x, &pose[PART_RIGHT_FOREARM].pos.y, &pose[PART_RIGHT_FOREARM].pos.z, pose[PART_RIGHT_UPPER_ARM].pos.x, pose[PART_RIGHT_UPPER_ARM].pos.y, pose[PART_RIGHT_UPPER_ARM].pos.z,
                  pose[PART_RIGHT_HAND].pos.x, pose[PART_RIGHT_HAND].pos.y, pose[PART_RIGHT_HAND].pos.z, 72.98288f, 109.348846f, -pose[PART_RIGHT_UPPER_ARM].up.x, -pose[PART_RIGHT_UPPER_ARM].up.y, -pose[PART_RIGHT_UPPER_ARM].up.z);
    pose[PART_LEFT_UPPER_ARM].at.x = pose[PART_LEFT_FOREARM].pos.x - pose[PART_LEFT_UPPER_ARM].pos.x;
    pose[PART_LEFT_UPPER_ARM].at.y = pose[PART_LEFT_FOREARM].pos.y - pose[PART_LEFT_UPPER_ARM].pos.y;
    pose[PART_LEFT_UPPER_ARM].at.z = pose[PART_LEFT_FOREARM].pos.z - pose[PART_LEFT_UPPER_ARM].pos.z;
    pose[PART_LEFT_FOREARM].at.x = pose[PART_LEFT_HAND].pos.x - pose[PART_LEFT_FOREARM].pos.x;
    pose[PART_LEFT_FOREARM].at.y = pose[PART_LEFT_HAND].pos.y - pose[PART_LEFT_FOREARM].pos.y;
    pose[PART_LEFT_FOREARM].at.z = pose[PART_LEFT_HAND].pos.z - pose[PART_LEFT_FOREARM].pos.z;
    pose[PART_RIGHT_UPPER_ARM].at.x = pose[PART_RIGHT_FOREARM].pos.x - pose[PART_RIGHT_UPPER_ARM].pos.x;
    pose[PART_RIGHT_UPPER_ARM].at.y = pose[PART_RIGHT_FOREARM].pos.y - pose[PART_RIGHT_UPPER_ARM].pos.y;
    pose[PART_RIGHT_UPPER_ARM].at.z = pose[PART_RIGHT_FOREARM].pos.z - pose[PART_RIGHT_UPPER_ARM].pos.z;
    pose[PART_RIGHT_FOREARM].at.x = pose[PART_RIGHT_HAND].pos.x - pose[PART_RIGHT_FOREARM].pos.x;
    pose[PART_RIGHT_FOREARM].at.y = pose[PART_RIGHT_HAND].pos.y - pose[PART_RIGHT_FOREARM].pos.y;
    pose[PART_RIGHT_FOREARM].at.z = pose[PART_RIGHT_HAND].pos.z - pose[PART_RIGHT_FOREARM].pos.z;
    Rider_OrthonormalizePart(&pose[PART_LEFT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_FOREARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_UPPER_ARM]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_FOREARM]);
    Rider_PlaceKey(craft, &anim->keys[anim->index[PART_TORSO][frame]], &pose[PART_TORSO]);
    pose[PART_TORSO].pos.x += offsetX;
    pose[PART_TORSO].pos.y += offsetY;
    pose[PART_TORSO].pos.z += offsetZ;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_HEAD][frame]], &pose[PART_HEAD]);
    pose[PART_HEAD].pos.x = 14.483002 * pose[PART_TORSO].at.x + pose[PART_TORSO].pos.x;
    pose[PART_HEAD].pos.y = 14.483002 * pose[PART_TORSO].at.y + pose[PART_TORSO].pos.y;
    pose[PART_HEAD].pos.z = 14.483002 * pose[PART_TORSO].at.z + pose[PART_TORSO].pos.z;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_PELVIS][frame]], &pose[PART_PELVIS]);
    offsetX = pose[PART_TORSO].pos.x - pose[PART_PELVIS].pos.x;
    offsetY = pose[PART_TORSO].pos.y - pose[PART_PELVIS].pos.y;
    offsetZ = pose[PART_TORSO].pos.z - pose[PART_PELVIS].pos.z;
    pose[PART_PELVIS].pos.x = pose[PART_TORSO].pos.x;
    pose[PART_PELVIS].pos.y = pose[PART_TORSO].pos.y;
    pose[PART_PELVIS].pos.z = pose[PART_TORSO].pos.z;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_THIGH][frame]], &pose[PART_LEFT_THIGH]);
    pose[PART_LEFT_THIGH].pos.x += offsetX;
    pose[PART_LEFT_THIGH].pos.y += offsetY;
    pose[PART_LEFT_THIGH].pos.z += offsetZ;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_THIGH][frame]], &pose[PART_RIGHT_THIGH]);
    pose[PART_RIGHT_THIGH].pos.x += offsetX;
    pose[PART_RIGHT_THIGH].pos.y += offsetY;
    pose[PART_RIGHT_THIGH].pos.z += offsetZ;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_FOOT][frame]], &pose[PART_LEFT_FOOT]);
    x = pose[PART_LEFT_FOOT].pos.x + offsetX - craft->posX;
    y = pose[PART_LEFT_FOOT].pos.y + offsetY - craft->posY;
    z = pose[PART_LEFT_FOOT].pos.z + offsetZ - craft->posZ;
    t = (craft->pelvisHeightRatio * 0.9f - 0.9f) * (x * craft->upX + y * craft->upY + z * craft->upZ);
    pose[PART_LEFT_FOOT].pos.x = craft->posX + x + t * craft->upX;
    pose[PART_LEFT_FOOT].pos.y = craft->posY + y + t * craft->upY;
    pose[PART_LEFT_FOOT].pos.z = craft->posZ + z + t * craft->upZ;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_FOOT][frame]], &pose[PART_RIGHT_FOOT]);
    x = pose[PART_RIGHT_FOOT].pos.x + offsetX - craft->posX;
    y = pose[PART_RIGHT_FOOT].pos.y + offsetY - craft->posY;
    z = pose[PART_RIGHT_FOOT].pos.z + offsetZ - craft->posZ;
    t = (craft->pelvisHeightRatio * 0.9f - 0.9f) * (x * craft->upX + y * craft->upY + z * craft->upZ);
    pose[PART_RIGHT_FOOT].pos.x = craft->posX + x + t * craft->upX;
    pose[PART_RIGHT_FOOT].pos.y = craft->posY + y + t * craft->upY;
    pose[PART_RIGHT_FOOT].pos.z = craft->posZ + z + t * craft->upZ;
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_LEFT_SHIN][frame]], &pose[PART_LEFT_SHIN]);
    Rider_PlaceKeyLevel(craft, &anim->keys[anim->index[PART_RIGHT_SHIN][frame]], &pose[PART_RIGHT_SHIN]);
    Rider_SolveMiddleJoint(&pose[PART_LEFT_SHIN].pos.x, &pose[PART_LEFT_SHIN].pos.y, &pose[PART_LEFT_SHIN].pos.z, pose[PART_LEFT_THIGH].pos.x, pose[PART_LEFT_THIGH].pos.y, pose[PART_LEFT_THIGH].pos.z,
                  pose[PART_LEFT_FOOT].pos.x, pose[PART_LEFT_FOOT].pos.y, pose[PART_LEFT_FOOT].pos.z, 298.01123f, 355.76913f, pose[PART_LEFT_THIGH].up.x, pose[PART_LEFT_THIGH].up.y, pose[PART_LEFT_THIGH].up.z);
    Rider_SolveMiddleJoint(&pose[PART_RIGHT_SHIN].pos.x, &pose[PART_RIGHT_SHIN].pos.y, &pose[PART_RIGHT_SHIN].pos.z, pose[PART_RIGHT_THIGH].pos.x, pose[PART_RIGHT_THIGH].pos.y, pose[PART_RIGHT_THIGH].pos.z,
                  pose[PART_RIGHT_FOOT].pos.x, pose[PART_RIGHT_FOOT].pos.y, pose[PART_RIGHT_FOOT].pos.z, 298.01123f, 355.76913f, pose[PART_RIGHT_THIGH].up.x, pose[PART_RIGHT_THIGH].up.y, pose[PART_RIGHT_THIGH].up.z);
    pose[PART_LEFT_THIGH].at.x = pose[PART_LEFT_SHIN].pos.x - pose[PART_LEFT_THIGH].pos.x;
    pose[PART_LEFT_THIGH].at.y = pose[PART_LEFT_SHIN].pos.y - pose[PART_LEFT_THIGH].pos.y;
    pose[PART_LEFT_THIGH].at.z = pose[PART_LEFT_SHIN].pos.z - pose[PART_LEFT_THIGH].pos.z;
    pose[PART_RIGHT_THIGH].at.x = pose[PART_RIGHT_SHIN].pos.x - pose[PART_RIGHT_THIGH].pos.x;
    pose[PART_RIGHT_THIGH].at.y = pose[PART_RIGHT_SHIN].pos.y - pose[PART_RIGHT_THIGH].pos.y;
    pose[PART_RIGHT_THIGH].at.z = pose[PART_RIGHT_SHIN].pos.z - pose[PART_RIGHT_THIGH].pos.z;
    pose[PART_LEFT_SHIN].at.x = pose[PART_LEFT_FOOT].pos.x - pose[PART_LEFT_SHIN].pos.x;
    pose[PART_LEFT_SHIN].at.y = pose[PART_LEFT_FOOT].pos.y - pose[PART_LEFT_SHIN].pos.y;
    pose[PART_LEFT_SHIN].at.z = pose[PART_LEFT_FOOT].pos.z - pose[PART_LEFT_SHIN].pos.z;
    pose[PART_RIGHT_SHIN].at.x = pose[PART_RIGHT_FOOT].pos.x - pose[PART_RIGHT_SHIN].pos.x;
    pose[PART_RIGHT_SHIN].at.y = pose[PART_RIGHT_FOOT].pos.y - pose[PART_RIGHT_SHIN].pos.y;
    pose[PART_RIGHT_SHIN].at.z = pose[PART_RIGHT_FOOT].pos.z - pose[PART_RIGHT_SHIN].pos.z;
    Rider_OrthonormalizePart(&pose[PART_LEFT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_THIGH]);
    Rider_OrthonormalizePart(&pose[PART_LEFT_SHIN]);
    Rider_OrthonormalizePart(&pose[PART_RIGHT_SHIN]);
    if (frame < 23) {
        frame = Rider_PoseFromAnim(craftId, keyPose, animId, frame);
        Rider_BlendPose(pose, (frame - 13) / 10.0f, keyPose, pose);
    } else if (frame >= 38) {
        frame = Rider_PoseFromAnim(craftId, keyPose, animId, frame);
        Rider_BlendPose(pose, (frame - 37) / 10.0f, pose, keyPose);
    } else {
        frame++;
        if (frame >= anim->count) {
            frame = -1;
        }
    }
    return frame;
}

/* place two keys on the craft and mix them */
void Rider_PlaceBlendedKeys(Craft *craft, Frame *out, FrameKey *fromKey, FrameKey *toKey, f32 amount) {
    Frame from;
    Frame to;
    f32 x;
    f32 y;
    f32 z;

    x = fromKey->pos[0] * 0.1f;
    y = fromKey->pos[1] * 0.1f;
    z = fromKey->pos[2] * 0.1f;
    from.pos.x = craft->posX + craft->sideX * x + craft->upX * y + craft->forwardX * z;
    from.pos.y = craft->posY + craft->sideY * x + craft->upY * y + craft->forwardY * z;
    from.pos.z = craft->posZ + craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    x = fromKey->at[0] * 0.00787402f;
    y = fromKey->at[1] * 0.00787402f;
    z = fromKey->at[2] * 0.00787402f;
    from.at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
    from.at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
    from.at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    x = fromKey->up[0] * 0.00787402f;
    y = fromKey->up[1] * 0.00787402f;
    z = fromKey->up[2] * 0.00787402f;
    from.up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
    from.up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
    from.up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    x = toKey->pos[0] * 0.1f;
    y = toKey->pos[1] * 0.1f;
    z = toKey->pos[2] * 0.1f;
    to.pos.x = craft->posX + craft->sideX * x + craft->upX * y + craft->forwardX * z;
    to.pos.y = craft->posY + craft->sideY * x + craft->upY * y + craft->forwardY * z;
    to.pos.z = craft->posZ + craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    x = toKey->at[0] * 0.00787402f;
    y = toKey->at[1] * 0.00787402f;
    z = toKey->at[2] * 0.00787402f;
    to.at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
    to.at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
    to.at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    x = toKey->up[0] * 0.00787402f;
    y = toKey->up[1] * 0.00787402f;
    z = toKey->up[2] * 0.00787402f;
    to.up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
    to.up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
    to.up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
    Rider_BlendPart(out, amount, &from, &to);
}

/* riding the dolphin: the sitting pose mixed with the lean to one side, the head turned into the curve */
void Rider_PoseOnDolphin(s32 craftId, Frame *pose) {
    Craft *craft;
    f32 a;
    f32 b;
    s32 leanFrame;
    s32 angle;
    s32 pad;
    Frame leanPose[18];

    craft = &gCrafts[craftId];
    if (craft->lean < 0.0f) {
        leanFrame = 7;
        b = craft->lean * -1.5f;
    } else {
        leanFrame = 6;
        b = craft->lean * 1.5f;
    }
    if (b > 1.0f) {
        b = 1.0f;
    }
    Rider_PoseFromAnim(craftId, pose, ANIM_RIDING_KEYS, 5);
    Rider_PoseFromAnim(craftId, leanPose, ANIM_RIDING_KEYS, leanFrame);
    Rider_BlendPose(pose, b, pose, leanPose);
    angle = Math_Round(craft->steer * gHeadTurn) + 0x400;
    a = craft->forwardX * craft->forwardX + craft->forwardZ * craft->forwardZ;
    b = craft->sideX * craft->sideX + craft->sideZ * craft->sideZ;
    if (a != 0.0f && b != 0.0f) {
        a = gSinTable[angle & 0xFFF] / sqrtf(a);
        b = gSinTable[(angle + 0x400) & 0xFFF] / sqrtf(b);
        pose[PART_HEAD].at.x = craft->forwardX * a + b * craft->sideX;
        pose[PART_HEAD].at.y = 0;
        pose[PART_HEAD].at.z = craft->forwardZ * a + b * craft->sideZ;
        pose[PART_HEAD].up.x = 0;
        pose[PART_HEAD].up.y = 1.0f;
        pose[PART_HEAD].up.z = 0;
    }
}

/* the normal riding pose, worked out anew each frame: pelvis from lean and bumps, column and handlebars from the
   steering, then torso, arms and knees to fit. The left arm may wave, after a high jump or a new lap record. Below
   16.7 units a frame the upright pose with both hands on the bars is mixed in. */
void Rider_PoseRiding(s32 craftId, Frame *pose) {
    Craft *craft;
    AnimHeader *anim;
    f32 t;
    f32 x;
    f32 y;
    f32 z;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 amount;
    f32 a;
    f32 b;
    s32 leanFrame;
    FrameKey *key;
    s32 angle;
    Frame slowPose[18];

    craft = &gCrafts[craftId];
    anim = gRiderAnims[ANIM_RIDING_KEYS];
    if (craft->lean < 0.0f) {
        leanFrame = 3;
        amount = -craft->lean;
        if (amount > 0.2f) {
            craft->joints[JOINT_LEFT_TOE].mode = craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_SPRUNG;
        } else {
            craft->joints[JOINT_LEFT_TOE].mode = craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_ON_DECK;
        }
    } else {
        leanFrame = 2;
        amount = craft->lean;
        craft->joints[JOINT_LEFT_TOE].mode = craft->joints[JOINT_LEFT_ANKLE].mode = JOINT_ON_DECK;
    }
    Rider_PlaceBlendedKeys(craft, &F(pelvis), &anim->keys[anim->index[PART_PELVIS][0]], &anim->keys[anim->index[PART_PELVIS][leanFrame]], amount);
    x = F(pelvis).pos.x - craft->posX;
    y = F(pelvis).pos.y - craft->posY;
    z = F(pelvis).pos.z - craft->posZ;
    a = x * craft->sideX + y * craft->sideY + z * craft->sideZ;
    b = craft->pelvisHeightRatio * (x * craft->upX + y * craft->upY + z * craft->upZ);
    t = craft->pelvisForwardRatio;
    if (t > 1.0f) {
        t = 1.0f;
    }
    t *= x * craft->forwardX + y * craft->forwardY + z * craft->forwardZ;
    F(pelvis).pos.x = craft->posX + a * craft->sideX + b * craft->upX + t * craft->forwardX;
    F(pelvis).pos.y = craft->posY + a * craft->sideY + b * craft->upY + t * craft->forwardY;
    F(pelvis).pos.z = craft->posZ + a * craft->sideZ + b * craft->upZ + t * craft->forwardZ;
    Rider_PlaceBlendedKeys(craft, &F(leftThigh), &anim->keys[anim->index[PART_LEFT_THIGH][0]], &anim->keys[anim->index[PART_LEFT_THIGH][leanFrame]], amount);
    Rider_PlaceBlendedKeys(craft, &F(leftShin), &anim->keys[anim->index[PART_LEFT_SHIN][0]], &anim->keys[anim->index[PART_LEFT_SHIN][leanFrame]], amount);
    Rider_PlaceBlendedKeys(craft, &F(leftFoot), &anim->keys[anim->index[PART_LEFT_FOOT][0]], &anim->keys[anim->index[PART_LEFT_FOOT][leanFrame]], amount);
    Rider_PlaceBlendedKeys(craft, &F(rightThigh), &anim->keys[anim->index[PART_RIGHT_THIGH][0]], &anim->keys[anim->index[PART_RIGHT_THIGH][leanFrame]], amount);
    Rider_PlaceBlendedKeys(craft, &F(rightShin), &anim->keys[anim->index[PART_RIGHT_SHIN][0]], &anim->keys[anim->index[PART_RIGHT_SHIN][leanFrame]], amount);
    Rider_PlaceBlendedKeys(craft, &F(rightFoot), &anim->keys[anim->index[PART_RIGHT_FOOT][0]], &anim->keys[anim->index[PART_RIGHT_FOOT][leanFrame]], amount);
    x = F(pelvis).pos.x + 2.729486 * F(pelvis).at.x;
    y = F(pelvis).pos.y + 2.729486 * F(pelvis).at.y;
    z = F(pelvis).pos.z + 2.729486 * F(pelvis).at.z;
    offsetX = (F(pelvis).up.y * F(pelvis).at.z - F(pelvis).up.z * F(pelvis).at.y) * 3.133;
    offsetY = (F(pelvis).up.z * F(pelvis).at.x - F(pelvis).up.x * F(pelvis).at.z) * 3.133;
    offsetZ = (F(pelvis).up.x * F(pelvis).at.y - F(pelvis).up.y * F(pelvis).at.x) * 3.133;
    F(leftThigh).pos.x = x + offsetX;
    F(leftThigh).pos.y = y + offsetY;
    F(leftThigh).pos.z = z + offsetZ;
    F(rightThigh).pos.x = x - offsetX;
    F(rightThigh).pos.y = y - offsetY;
    F(rightThigh).pos.z = z - offsetZ;
    Rider_SolveMiddleJoint(&F(leftShin).pos.x, &F(leftShin).pos.y, &F(leftShin).pos.z, F(leftThigh).pos.x, F(leftThigh).pos.y, F(leftThigh).pos.z,
                  F(leftFoot).pos.x, F(leftFoot).pos.y, F(leftFoot).pos.z, 298.01123f, 355.76913f,
                  F(leftShin).pos.x - 0.5 * (F(leftThigh).pos.x + F(leftFoot).pos.x),
                  F(leftShin).pos.y - 0.5 * (F(leftThigh).pos.y + F(leftFoot).pos.y),
                  F(leftShin).pos.z - 0.5 * (F(leftThigh).pos.z + F(leftFoot).pos.z));
    Rider_SolveMiddleJoint(&F(rightShin).pos.x, &F(rightShin).pos.y, &F(rightShin).pos.z, F(rightThigh).pos.x, F(rightThigh).pos.y, F(rightThigh).pos.z,
                  F(rightFoot).pos.x, F(rightFoot).pos.y, F(rightFoot).pos.z, 298.01123f, 355.76913f, F(rightFoot).at.x, F(rightFoot).at.y, F(rightFoot).at.z);
    F(leftThigh).at.x = F(leftShin).pos.x - F(leftThigh).pos.x;
    F(leftThigh).at.y = F(leftShin).pos.y - F(leftThigh).pos.y;
    F(leftThigh).at.z = F(leftShin).pos.z - F(leftThigh).pos.z;
    Rider_OrthonormalizePart(&F(leftThigh));
    F(leftShin).at.x = F(leftFoot).pos.x - F(leftShin).pos.x;
    F(leftShin).at.y = F(leftFoot).pos.y - F(leftShin).pos.y;
    F(leftShin).at.z = F(leftFoot).pos.z - F(leftShin).pos.z;
    Rider_OrthonormalizePart(&F(leftShin));
    F(rightThigh).at.x = F(rightShin).pos.x - F(rightThigh).pos.x;
    F(rightThigh).at.y = F(rightShin).pos.y - F(rightThigh).pos.y;
    F(rightThigh).at.z = F(rightShin).pos.z - F(rightThigh).pos.z;
    Rider_OrthonormalizePart(&F(rightThigh));
    F(rightShin).at.x = F(rightFoot).pos.x - F(rightShin).pos.x;
    F(rightShin).at.y = F(rightFoot).pos.y - F(rightShin).pos.y;
    F(rightShin).at.z = F(rightFoot).pos.z - F(rightShin).pos.z;
    Rider_OrthonormalizePart(&F(rightShin));
    Rider_PlaceBlendedKeys(craft, &F(craft), &anim->keys[anim->index[PART_CRAFT][0]], &anim->keys[anim->index[PART_CRAFT][leanFrame]], amount);
    Rider_PlaceBlendedKeys(craft, &F(column), &anim->keys[anim->index[PART_COLUMN][0]], &anim->keys[anim->index[PART_COLUMN][leanFrame]], amount);
    b = craft->pelvisHeightRatio * (F(column).at.x * F(craft).up.x + F(column).at.y * F(craft).up.y + F(column).at.z * F(craft).up.z);
    t = F(column).at.x * F(craft).at.x + F(column).at.y * F(craft).at.y + F(column).at.z * F(craft).at.z;
    F(column).at.x = b * craft->upX + t * craft->forwardX;
    F(column).at.y = b * craft->upY + t * craft->forwardY;
    F(column).at.z = b * craft->upZ + t * craft->forwardZ;
    F(column).up.x = craft->upX;
    F(column).up.y = craft->upY;
    F(column).up.z = craft->upZ;
    F(column).pos.x = craft->posX + 37.0 * craft->forwardX + 13.0 * craft->upX;
    F(column).pos.y = craft->posY + 37.0 * craft->forwardY + 13.0 * craft->upY;
    F(column).pos.z = craft->posZ + 37.0 * craft->forwardZ + 13.0 * craft->upZ;
    Rider_OrthonormalizePart(&F(column));
    F(craft).pos.x = craft->posX;
    F(craft).pos.y = craft->posY;
    F(craft).pos.z = craft->posZ;
    F(craft).at.x = craft->forwardX;
    F(craft).at.y = craft->forwardY;
    F(craft).at.z = craft->forwardZ;
    F(craft).up.x = craft->upX;
    F(craft).up.y = craft->upY;
    F(craft).up.z = craft->upZ;
    F(handlebars).pos.x = F(column).pos.x + 41.070999 * F(column).at.x;
    F(handlebars).pos.y = F(column).pos.y + 41.070999 * F(column).at.y;
    F(handlebars).pos.z = F(column).pos.z + 41.070999 * F(column).at.z;
    offsetX = craft->steerSideX * gBarsTurn - craft->steerForwardX;
    offsetY = craft->steerSideY * gBarsTurn - craft->steerForwardY;
    offsetZ = craft->steerSideZ * gBarsTurn - craft->steerForwardZ;
    x = craft->upZ * offsetY - craft->upY * offsetZ;
    y = craft->upX * offsetZ - craft->upZ * offsetX;
    z = craft->upY * offsetX - craft->upX * offsetY;
    t = 1.0f / sqrtf(x * x + y * y + z * z);
    F(handlebars).at.x = t * x;
    F(handlebars).at.y = t * y;
    F(handlebars).at.z = t * z;
    F(handlebars).up.x = craft->upX;
    F(handlebars).up.y = craft->upY;
    F(handlebars).up.z = craft->upZ;
    x = F(handlebars).pos.x - (F(leftHand).at.x = F(rightHand).at.x = F(handlebars).up.z * F(handlebars).at.y - F(handlebars).up.y * F(handlebars).at.z) * 5.367542;
    y = F(handlebars).pos.y - (F(leftHand).at.y = F(rightHand).at.y = F(handlebars).up.x * F(handlebars).at.z - F(handlebars).up.z * F(handlebars).at.x) * 5.367542;
    z = F(handlebars).pos.z - (F(leftHand).at.z = F(rightHand).at.z = F(handlebars).up.y * F(handlebars).at.x - F(handlebars).up.x * F(handlebars).at.y) * 5.367542;
    offsetX = F(handlebars).at.x * 10.135;
    offsetY = F(handlebars).at.y * 10.135;
    offsetZ = F(handlebars).at.z * 10.135;
    F(leftHand).pos.x = x + offsetX;
    F(leftHand).pos.y = y + offsetY;
    F(leftHand).pos.z = z + offsetZ;
    F(rightHand).pos.x = x - offsetX;
    F(rightHand).pos.y = y - offsetY;
    F(rightHand).pos.z = z - offsetZ;
    F(leftHand).up.x = F(rightHand).up.x = F(handlebars).up.x;
    F(leftHand).up.y = F(rightHand).up.y = F(handlebars).up.y;
    F(leftHand).up.z = F(rightHand).up.z = F(handlebars).up.z;
    Rider_PlaceBlendedKeys(craft, &F(torso), &anim->keys[anim->index[PART_TORSO][0]], &anim->keys[anim->index[PART_TORSO][leanFrame]], amount);
    F(torso).pos.x = F(pelvis).pos.x;
    F(torso).pos.y = F(pelvis).pos.y;
    F(torso).pos.z = F(pelvis).pos.z;
    x = F(torso).pos.x + 12.546404 * F(torso).at.x;
    y = F(torso).pos.y + 12.546404 * F(torso).at.y;
    z = F(torso).pos.z + 12.546404 * F(torso).at.z;
    offsetX = (F(torso).up.y * F(torso).at.z - F(torso).up.z * F(torso).at.y) * 7.0;
    offsetY = (F(torso).up.z * F(torso).at.x - F(torso).up.x * F(torso).at.z) * 7.0;
    offsetZ = (F(torso).up.x * F(torso).at.y - F(torso).up.y * F(torso).at.x) * 7.0;
    F(leftUpperArm).pos.x = x - offsetX;
    F(leftUpperArm).pos.y = y - offsetY;
    F(leftUpperArm).pos.z = z - offsetZ;
    F(rightUpperArm).pos.x = x + offsetX;
    F(rightUpperArm).pos.y = y + offsetY;
    F(rightUpperArm).pos.z = z + offsetZ;
    for (angle = 3; angle != 0; angle--) {
        x = F(leftUpperArm).pos.x - F(leftHand).pos.x;
        y = F(leftUpperArm).pos.y - F(leftHand).pos.y;
        z = F(leftUpperArm).pos.z - F(leftHand).pos.z;
        t = x * x + y * y + z * z;
        if (t > (14.483002 + 4.517) * (14.483002 + 4.517)) {
            t = (14.483002 + 4.517) / sqrtf(t);
            F(leftUpperArm).pos.x = F(leftHand).pos.x + t * x;
            F(leftUpperArm).pos.y = F(leftHand).pos.y + t * y;
            F(leftUpperArm).pos.z = F(leftHand).pos.z + t * z;
        }
        x = F(rightUpperArm).pos.x - F(rightHand).pos.x;
        y = F(rightUpperArm).pos.y - F(rightHand).pos.y;
        z = F(rightUpperArm).pos.z - F(rightHand).pos.z;
        t = x * x + y * y + z * z;
        if (t > (14.483002 + 4.517) * (14.483002 + 4.517)) {
            t = (14.483002 + 4.517) / sqrtf(t);
            F(rightUpperArm).pos.x = F(rightHand).pos.x + t * x;
            F(rightUpperArm).pos.y = F(rightHand).pos.y + t * y;
            F(rightUpperArm).pos.z = F(rightHand).pos.z + t * z;
        }
        x = F(leftUpperArm).pos.x - F(torso).pos.x;
        y = F(leftUpperArm).pos.y - F(torso).pos.y;
        z = F(leftUpperArm).pos.z - F(torso).pos.z;
        t = 14.367054f / sqrtf(x * x + y * y + z * z);
        F(leftUpperArm).pos.x = F(torso).pos.x + t * x;
        F(leftUpperArm).pos.y = F(torso).pos.y + t * y;
        F(leftUpperArm).pos.z = F(torso).pos.z + t * z;
        x = F(rightUpperArm).pos.x - F(torso).pos.x;
        y = F(rightUpperArm).pos.y - F(torso).pos.y;
        z = F(rightUpperArm).pos.z - F(torso).pos.z;
        t = 14.367054f / sqrtf(x * x + y * y + z * z);
        F(rightUpperArm).pos.x = F(torso).pos.x + t * x;
        F(rightUpperArm).pos.y = F(torso).pos.y + t * y;
        F(rightUpperArm).pos.z = F(torso).pos.z + t * z;
        x = F(leftUpperArm).pos.x - F(rightUpperArm).pos.x;
        y = F(leftUpperArm).pos.y - F(rightUpperArm).pos.y;
        z = F(leftUpperArm).pos.z - F(rightUpperArm).pos.z;
        t = 7.0 / sqrtf(x * x + y * y + z * z);
        F(leftUpperArm).pos.x = (offsetX = (F(leftUpperArm).pos.x + F(rightUpperArm).pos.x) * 0.5) + (x *= t);
        F(leftUpperArm).pos.y = (offsetY = (F(leftUpperArm).pos.y + F(rightUpperArm).pos.y) * 0.5) + (y *= t);
        F(leftUpperArm).pos.z = (offsetZ = (F(leftUpperArm).pos.z + F(rightUpperArm).pos.z) * 0.5) + (z *= t);
        F(rightUpperArm).pos.x = offsetX - x;
        F(rightUpperArm).pos.y = offsetY - y;
        F(rightUpperArm).pos.z = offsetZ - z;
    }
    x = (F(leftUpperArm).pos.x + F(rightUpperArm).pos.x) * 0.5 - F(torso).pos.x;
    y = (F(leftUpperArm).pos.y + F(rightUpperArm).pos.y) * 0.5 - F(torso).pos.y;
    z = (F(leftUpperArm).pos.z + F(rightUpperArm).pos.z) * 0.5 - F(torso).pos.z;
    t = 1.0f / sqrtf(x * x + y * y + z * z);
    F(torso).at.x = t * x;
    F(torso).at.y = t * y;
    F(torso).at.z = t * z;
    x = (F(rightUpperArm).pos.z - F(torso).pos.z) * (F(leftUpperArm).pos.y - F(torso).pos.y) - (F(rightUpperArm).pos.y - F(torso).pos.y) * (F(leftUpperArm).pos.z - F(torso).pos.z);
    y = (F(rightUpperArm).pos.x - F(torso).pos.x) * (F(leftUpperArm).pos.z - F(torso).pos.z) - (F(rightUpperArm).pos.z - F(torso).pos.z) * (F(leftUpperArm).pos.x - F(torso).pos.x);
    z = (F(rightUpperArm).pos.y - F(torso).pos.y) * (F(leftUpperArm).pos.x - F(torso).pos.x) - (F(rightUpperArm).pos.x - F(torso).pos.x) * (F(leftUpperArm).pos.y - F(torso).pos.y);
    t = 1.0f / sqrtf(x * x + y * y + z * z);
    F(torso).up.x = t * x;
    F(torso).up.y = t * y;
    F(torso).up.z = t * z;
    if (gGameMode == 0) {
        if (craft->recordWaveFrame < 0) {
            if (gBeatBestLapNow != 0 && craft->jumpWaveFrame < 0) {
                craft->recordWaveFrame = 0;
                anim = gRiderAnims[ANIM_RECORD_WAVE];
            }
        } else {
            anim = gRiderAnims[ANIM_RECORD_WAVE];
            craft->recordWaveFrame++;
            if (craft->recordWaveFrame >= anim->count) {
                craft->recordWaveFrame = -1;
            }
        }
    }
    if (craft->jumpWaveFrame < 0) {
        if (craft->posY > gJumpWaveHeight + gWaterLevel && craft->velY > 0 && craft->recordWaveFrame < 0 && craft->groundHit == 0 && craft->boxHit == 0) {
            craft->jumpWaveFrame = 0;
            anim = gRiderAnims[gJumpWaveAnims[craft->riderId]];
            if (craftId == gPlayer1Craft) {
                Sfx_PlayCrowd(0);
            }
        }
    } else {
        anim = gRiderAnims[gJumpWaveAnims[craft->riderId]];
        if (craft->posY < gJumpWaveEndHeight + gWaterLevel && craft->velY < 0) {
            if (craft->jumpWaveFrame == 5) {
                craft->jumpWaveFrame = 6;
            } else {
                craft->jumpWaveFrame++;
                if (craft->jumpWaveFrame >= anim->count) {
                    craft->jumpWaveFrame = -1;
                }
            }
        } else if (craft->jumpWaveFrame != 5) {
            craft->jumpWaveFrame++;
            if (craft->jumpWaveFrame >= anim->count) {
                craft->jumpWaveFrame = -1;
            }
        }
    }
    if (craft->jumpWaveFrame >= 0) {
        key = &anim->keys[anim->index[PART_LEFT_UPPER_ARM][craft->jumpWaveFrame]];
        x = key->pos[0] * 0.1f;
        y = key->pos[1] * 0.1f;
        z = key->pos[2] * 0.1f;
        offsetX = F(leftUpperArm).pos.x - (craft->sideX * x + craft->upX * y + craft->forwardX * z);
        offsetY = F(leftUpperArm).pos.y - (craft->sideY * x + craft->upY * y + craft->forwardY * z);
        offsetZ = F(leftUpperArm).pos.z - (craft->sideZ * x + craft->upZ * y + craft->forwardZ * z);
        x = key->at[0] * 0.00787402f;
        y = key->at[1] * 0.00787402f;
        z = key->at[2] * 0.00787402f;
        F(leftUpperArm).at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftUpperArm).at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftUpperArm).at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        x = key->up[0] * 0.00787402f;
        y = key->up[1] * 0.00787402f;
        z = key->up[2] * 0.00787402f;
        F(leftUpperArm).up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftUpperArm).up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftUpperArm).up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        key = &anim->keys[anim->index[PART_LEFT_FOREARM][craft->jumpWaveFrame]];
        x = key->pos[0] * 0.1f;
        y = key->pos[1] * 0.1f;
        z = key->pos[2] * 0.1f;
        F(leftForearm).pos.x = craft->sideX * x + offsetX + craft->upX * y + craft->forwardX * z;
        F(leftForearm).pos.y = craft->sideY * x + offsetY + craft->upY * y + craft->forwardY * z;
        F(leftForearm).pos.z = craft->sideZ * x + offsetZ + craft->upZ * y + craft->forwardZ * z;
        x = key->at[0] * 0.00787402f;
        y = key->at[1] * 0.00787402f;
        z = key->at[2] * 0.00787402f;
        F(leftForearm).at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftForearm).at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftForearm).at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        x = key->up[0] * 0.00787402f;
        y = key->up[1] * 0.00787402f;
        z = key->up[2] * 0.00787402f;
        F(leftForearm).up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftForearm).up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftForearm).up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        key = &anim->keys[anim->index[PART_LEFT_HAND][craft->jumpWaveFrame]];
        x = key->pos[0] * 0.1f;
        y = key->pos[1] * 0.1f;
        z = key->pos[2] * 0.1f;
        F(leftHand).pos.x = craft->sideX * x + offsetX + craft->upX * y + craft->forwardX * z;
        F(leftHand).pos.y = craft->sideY * x + offsetY + craft->upY * y + craft->forwardY * z;
        F(leftHand).pos.z = craft->sideZ * x + offsetZ + craft->upZ * y + craft->forwardZ * z;
        x = key->at[0] * 0.00787402f;
        y = key->at[1] * 0.00787402f;
        z = key->at[2] * 0.00787402f;
        F(leftHand).at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftHand).at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftHand).at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        x = key->up[0] * 0.00787402f;
        y = key->up[1] * 0.00787402f;
        z = key->up[2] * 0.00787402f;
        F(leftHand).up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftHand).up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftHand).up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_SPRUNG;
    } else if (craft->recordWaveFrame >= 0) {
        key = &anim->keys[anim->index[PART_LEFT_UPPER_ARM][craft->recordWaveFrame]];
        x = key->pos[0] * 0.1f;
        y = key->pos[1] * 0.1f;
        z = key->pos[2] * 0.1f;
        offsetX = F(leftUpperArm).pos.x - (craft->sideX * x + craft->upX * y + craft->forwardX * z);
        offsetY = F(leftUpperArm).pos.y - (craft->sideY * x + craft->upY * y + craft->forwardY * z);
        offsetZ = F(leftUpperArm).pos.z - (craft->sideZ * x + craft->upZ * y + craft->forwardZ * z);
        x = key->at[0] * 0.00787402f;
        y = key->at[1] * 0.00787402f;
        z = key->at[2] * 0.00787402f;
        F(leftUpperArm).at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftUpperArm).at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftUpperArm).at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        x = key->up[0] * 0.00787402f;
        y = key->up[1] * 0.00787402f;
        z = key->up[2] * 0.00787402f;
        F(leftUpperArm).up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftUpperArm).up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftUpperArm).up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        key = &anim->keys[anim->index[PART_LEFT_FOREARM][craft->recordWaveFrame]];
        x = key->pos[0] * 0.1f;
        y = key->pos[1] * 0.1f;
        z = key->pos[2] * 0.1f;
        F(leftForearm).pos.x = craft->sideX * x + offsetX + craft->upX * y + craft->forwardX * z;
        F(leftForearm).pos.y = craft->sideY * x + offsetY + craft->upY * y + craft->forwardY * z;
        F(leftForearm).pos.z = craft->sideZ * x + offsetZ + craft->upZ * y + craft->forwardZ * z;
        x = key->at[0] * 0.00787402f;
        y = key->at[1] * 0.00787402f;
        z = key->at[2] * 0.00787402f;
        F(leftForearm).at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftForearm).at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftForearm).at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        x = key->up[0] * 0.00787402f;
        y = key->up[1] * 0.00787402f;
        z = key->up[2] * 0.00787402f;
        F(leftForearm).up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftForearm).up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftForearm).up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        key = &anim->keys[anim->index[PART_LEFT_HAND][craft->recordWaveFrame]];
        x = key->pos[0] * 0.1f;
        y = key->pos[1] * 0.1f;
        z = key->pos[2] * 0.1f;
        F(leftHand).pos.x = craft->sideX * x + offsetX + craft->upX * y + craft->forwardX * z;
        F(leftHand).pos.y = craft->sideY * x + offsetY + craft->upY * y + craft->forwardY * z;
        F(leftHand).pos.z = craft->sideZ * x + offsetZ + craft->upZ * y + craft->forwardZ * z;
        x = key->at[0] * 0.00787402f;
        y = key->at[1] * 0.00787402f;
        z = key->at[2] * 0.00787402f;
        F(leftHand).at.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftHand).at.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftHand).at.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        x = key->up[0] * 0.00787402f;
        y = key->up[1] * 0.00787402f;
        z = key->up[2] * 0.00787402f;
        F(leftHand).up.x = craft->sideX * x + craft->upX * y + craft->forwardX * z;
        F(leftHand).up.y = craft->sideY * x + craft->upY * y + craft->forwardY * z;
        F(leftHand).up.z = craft->sideZ * x + craft->upZ * y + craft->forwardZ * z;
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_SPRUNG;
    } else {
        Rider_SolveMiddleJoint(&F(leftForearm).pos.x, &F(leftForearm).pos.y, &F(leftForearm).pos.z, F(leftUpperArm).pos.x, F(leftUpperArm).pos.y, F(leftUpperArm).pos.z,
                      F(leftHand).pos.x, F(leftHand).pos.y, F(leftHand).pos.z, 72.98288f, 109.348846f,
                      -craft->forwardX - craft->upX + gElbowSpread * craft->sideX,
                      -craft->forwardY - craft->upY + gElbowSpread * craft->sideY,
                      -craft->forwardZ - craft->upZ + gElbowSpread * craft->sideZ);
        F(leftUpperArm).at.x = F(leftForearm).pos.x - F(leftUpperArm).pos.x;
        F(leftUpperArm).at.y = F(leftForearm).pos.y - F(leftUpperArm).pos.y;
        F(leftUpperArm).at.z = F(leftForearm).pos.z - F(leftUpperArm).pos.z;
        F(leftUpperArm).up.x = craft->forwardX;
        F(leftUpperArm).up.y = craft->forwardY;
        F(leftUpperArm).up.z = craft->forwardZ;
        Rider_OrthonormalizePart(&F(leftUpperArm));
        F(leftForearm).at.x = F(leftHand).pos.x - F(leftForearm).pos.x;
        F(leftForearm).at.y = F(leftHand).pos.y - F(leftForearm).pos.y;
        F(leftForearm).at.z = F(leftHand).pos.z - F(leftForearm).pos.z;
        F(leftForearm).up.x = craft->upX;
        F(leftForearm).up.y = craft->upY;
        F(leftForearm).up.z = craft->upZ;
        Rider_OrthonormalizePart(&F(leftForearm));
        craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
    }
    Rider_SolveMiddleJoint(&F(rightForearm).pos.x, &F(rightForearm).pos.y, &F(rightForearm).pos.z, F(rightUpperArm).pos.x, F(rightUpperArm).pos.y, F(rightUpperArm).pos.z,
                  F(rightHand).pos.x, F(rightHand).pos.y, F(rightHand).pos.z, 72.98288f, 109.348846f,
                  -craft->forwardX - craft->upX - gElbowSpread * craft->sideX,
                  -craft->forwardY - craft->upY - gElbowSpread * craft->sideY,
                  -craft->forwardZ - craft->upZ - gElbowSpread * craft->sideZ);
    F(rightUpperArm).at.x = F(rightForearm).pos.x - F(rightUpperArm).pos.x;
    F(rightUpperArm).at.y = F(rightForearm).pos.y - F(rightUpperArm).pos.y;
    F(rightUpperArm).at.z = F(rightForearm).pos.z - F(rightUpperArm).pos.z;
    F(rightUpperArm).up.x = craft->forwardX;
    F(rightUpperArm).up.y = craft->forwardY;
    F(rightUpperArm).up.z = craft->forwardZ;
    Rider_OrthonormalizePart(&F(rightUpperArm));
    F(rightForearm).at.x = F(rightHand).pos.x - F(rightForearm).pos.x;
    F(rightForearm).at.y = F(rightHand).pos.y - F(rightForearm).pos.y;
    F(rightForearm).at.z = F(rightHand).pos.z - F(rightForearm).pos.z;
    F(rightForearm).up.x = craft->upX;
    F(rightForearm).up.y = craft->upY;
    F(rightForearm).up.z = craft->upZ;
    Rider_OrthonormalizePart(&F(rightForearm));
    F(head).pos.x = F(torso).pos.x + 14.483002 * F(torso).at.x;
    F(head).pos.y = F(torso).pos.y + 14.483002 * F(torso).at.y;
    F(head).pos.z = F(torso).pos.z + 14.483002 * F(torso).at.z;
    angle = Math_Round(craft->steer * gHeadTurn) + 0x400;
    a = craft->forwardX * craft->forwardX + craft->forwardZ * craft->forwardZ;
    b = craft->sideX * craft->sideX + craft->sideZ * craft->sideZ;
    if (a != 0 && b != 0) {
        a = gSinTable[angle & 0xFFF] / sqrtf(a);
        b = gSinTable[(angle + 0x400) & 0xFFF] / sqrtf(b);
        F(head).at.x = craft->forwardX * a + b * craft->sideX;
        F(head).at.y = 0.0f;
        F(head).at.z = craft->forwardZ * a + b * craft->sideZ;
        F(head).up.x = 0.0f;
        F(head).up.y = 1.0f;
        F(head).up.z = 0.0f;
    }
    a = sqrtf(craft->velX * craft->velX + craft->velZ * craft->velZ);
    if (!(a >= 16.666667f)) {
        Rider_PoseOnBars(craftId, slowPose, ANIM_RIDING_KEYS, 0, 1, 1);
        Rider_BlendPose(pose, a / 16.666667f, slowPose, pose);
    }
}

/* the point at a given distance from one point on the way to another */
void Rider_PlaceAtDistance(Vec3f *from, Vec3f *toward, f32 distance, Vec3f *out) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;

    x = toward->x - from->x;
    y = toward->y - from->y;
    z = toward->z - from->z;
    len = x * x + y * y + z * z;
    if (len != 0.0f) {
        len = distance / sqrtf(len);
        out->x = from->x + len * x;
        out->y = from->y + len * y;
        out->z = from->z + len * z;
    }
}

/* the rider flying or swimming: every joint keeps its speed and falls, then the body is put together again from
   the head down. Arms and legs are pushed away from the opposite hip and from the head so that they do not fold in. */
void Rider_PoseThrown(s32 craftId, Frame *pose) {
    Craft *craft;
    Joint *joint;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 x0;
    f32 y0;
    f32 z0;
    f32 t;
    Joint *head;

    craft = &gCrafts[craftId];
    pose[PART_CRAFT].pos.x = craft->posX;
    pose[PART_CRAFT].pos.y = craft->posY;
    pose[PART_CRAFT].pos.z = craft->posZ;
    pose[PART_CRAFT].at.x = craft->forwardX;
    pose[PART_CRAFT].at.y = craft->forwardY;
    pose[PART_CRAFT].at.z = craft->forwardZ;
    scale = craft->upX;
    pose[PART_CRAFT].up.x = scale;
    pose[PART_HANDLEBARS].up.x = scale;
    pose[PART_COLUMN].up.x = pose[PART_HANDLEBARS].up.x + craft->forwardX;
    scale = craft->upY;
    pose[PART_CRAFT].up.y = scale;
    pose[PART_HANDLEBARS].up.y = scale;
    pose[PART_COLUMN].up.y = pose[PART_HANDLEBARS].up.y + craft->forwardY;
    t = craft->upZ;
    pose[PART_CRAFT].up.z = t;
    pose[PART_HANDLEBARS].up.z = t;
    pose[PART_COLUMN].up.z = pose[PART_HANDLEBARS].up.z + craft->forwardZ;
    pose[PART_HANDLEBARS].at.x = craft->sideX;
    pose[PART_HANDLEBARS].at.y = craft->sideY;
    pose[PART_HANDLEBARS].at.z = craft->sideZ;
    scale = craft->posX + 13.0 * craft->upX + 37.0 * craft->forwardX;
    pose[PART_COLUMN].pos.x = scale;
    t = -craft->forwardX;
    pose[PART_COLUMN].at.x = t;
    pose[PART_HANDLEBARS].pos.x = t * 41.070999 + scale;
    scale = craft->posY + 13.0 * craft->upY + 37.0 * craft->forwardY;
    pose[PART_COLUMN].pos.y = scale;
    t = -craft->forwardY;
    pose[PART_COLUMN].at.y = t;
    pose[PART_HANDLEBARS].pos.y = t * 41.070999 + scale;
    scale = craft->posZ + 13.0 * craft->upZ + 37.0 * craft->forwardZ;
    pose[PART_COLUMN].pos.z = scale;
    t = -craft->forwardZ;
    pose[PART_COLUMN].at.z = t;
    pose[PART_HANDLEBARS].pos.z = t * 41.070999 + scale;

    for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
        joint->target.x = joint->pos.x + joint->vel.x * gThrownVelocityKeep;
        joint->target.y = joint->pos.y + joint->vel.y * gThrownVelocityKeep + gThrownGravity;
        if (joint->target.y < -16000.0f) {
            joint->target.y = -16000.0f;
        }
        joint->target.z = joint->pos.z + joint->vel.z * gThrownVelocityKeep;
    }

    x = craft->joints[JOINT_HEAD].target.x - craft->joints[JOINT_PELVIS].target.x;
    y = craft->joints[JOINT_HEAD].target.y - craft->joints[JOINT_PELVIS].target.y;
    z = craft->joints[JOINT_HEAD].target.z - craft->joints[JOINT_PELVIS].target.z;
    scale = 14.483002 / sqrtf(x * x + y * y + z * z);
    x *= scale;
    head = &craft->joints[JOINT_HEAD];
    head->target.x = x;
    head->target.x += craft->joints[JOINT_PELVIS].target.x;
    y *= scale;
    head->target.y = y;
    head->target.y += craft->joints[JOINT_PELVIS].target.y;
    z *= scale;
    head->target.z = z;
    head->target.z += craft->joints[JOINT_PELVIS].target.z;
    x0 = craft->joints[JOINT_PELVIS].target.x + 0.8662848f * x;
    y0 = craft->joints[JOINT_PELVIS].target.y + 0.8662848f * y;
    z0 = craft->joints[JOINT_PELVIS].target.z + 0.8662848f * z;
    x = craft->joints[JOINT_LEFT_SHOULDER].target.x - craft->joints[JOINT_RIGHT_SHOULDER].target.x;
    y = craft->joints[JOINT_LEFT_SHOULDER].target.y - craft->joints[JOINT_RIGHT_SHOULDER].target.y;
    z = craft->joints[JOINT_LEFT_SHOULDER].target.z - craft->joints[JOINT_RIGHT_SHOULDER].target.z;
    scale = 7.0 / sqrtf(x * x + y * y + z * z);
    x *= scale;
    y *= scale;
    z *= scale;
    craft->joints[JOINT_LEFT_SHOULDER].target.x = x + x0;
    craft->joints[JOINT_LEFT_SHOULDER].target.y = y + y0;
    craft->joints[JOINT_LEFT_SHOULDER].target.z = z + z0;
    craft->joints[JOINT_RIGHT_SHOULDER].target.x = x0 - x;
    craft->joints[JOINT_RIGHT_SHOULDER].target.y = y0 - y;
    craft->joints[JOINT_RIGHT_SHOULDER].target.z = z0 - z;
    x = 0.5 * (craft->joints[JOINT_LEFT_HIP].target.x + craft->joints[JOINT_RIGHT_HIP].target.x) - craft->joints[JOINT_HEAD].target.x;
    y = 0.5 * (craft->joints[JOINT_LEFT_HIP].target.y + craft->joints[JOINT_RIGHT_HIP].target.y) - craft->joints[JOINT_HEAD].target.y;
    z = 0.5 * (craft->joints[JOINT_LEFT_HIP].target.z + craft->joints[JOINT_RIGHT_HIP].target.z) - craft->joints[JOINT_HEAD].target.z;
    scale = 2.729486 / sqrtf(x * x + y * y + z * z);
    x0 = craft->joints[JOINT_PELVIS].target.x + scale * x;
    y0 = craft->joints[JOINT_PELVIS].target.y + scale * y;
    z0 = craft->joints[JOINT_PELVIS].target.z + scale * z;
    x = craft->joints[JOINT_LEFT_HIP].target.x - craft->joints[JOINT_RIGHT_HIP].target.x;
    y = craft->joints[JOINT_LEFT_HIP].target.y - craft->joints[JOINT_RIGHT_HIP].target.y;
    z = craft->joints[JOINT_LEFT_HIP].target.z - craft->joints[JOINT_RIGHT_HIP].target.z;
    scale = 3.133 / sqrtf(x * x + y * y + z * z);
    x *= scale;
    y *= scale;
    z *= scale;
    craft->joints[JOINT_LEFT_HIP].target.x = x + x0;
    craft->joints[JOINT_LEFT_HIP].target.y = y + y0;
    craft->joints[JOINT_LEFT_HIP].target.z = z + z0;
    craft->joints[JOINT_RIGHT_HIP].target.x = x0 - x;
    craft->joints[JOINT_RIGHT_HIP].target.y = y0 - y;
    craft->joints[JOINT_RIGHT_HIP].target.z = z0 - z;

    x = craft->joints[JOINT_LEFT_ELBOW].target.x - craft->joints[JOINT_RIGHT_HIP].target.x;
    y = craft->joints[JOINT_LEFT_ELBOW].target.y - craft->joints[JOINT_RIGHT_HIP].target.y;
    z = craft->joints[JOINT_LEFT_ELBOW].target.z - craft->joints[JOINT_RIGHT_HIP].target.z;
    scale = 2.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_LEFT_ELBOW].target.x += scale * x;
    craft->joints[JOINT_LEFT_ELBOW].target.y += scale * y;
    craft->joints[JOINT_LEFT_ELBOW].target.z += scale * z;
    x = craft->joints[JOINT_LEFT_HAND].target.x - craft->joints[JOINT_RIGHT_HIP].target.x;
    y = craft->joints[JOINT_LEFT_HAND].target.y - craft->joints[JOINT_RIGHT_HIP].target.y;
    z = craft->joints[JOINT_LEFT_HAND].target.z - craft->joints[JOINT_RIGHT_HIP].target.z;
    scale = 4.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_LEFT_HAND].target.x += scale * x;
    craft->joints[JOINT_LEFT_HAND].target.y += scale * y;
    craft->joints[JOINT_LEFT_HAND].target.z += scale * z;
    x = craft->joints[JOINT_LEFT_FINGERS].target.x - craft->joints[JOINT_RIGHT_HIP].target.x;
    y = craft->joints[JOINT_LEFT_FINGERS].target.y - craft->joints[JOINT_RIGHT_HIP].target.y;
    z = craft->joints[JOINT_LEFT_FINGERS].target.z - craft->joints[JOINT_RIGHT_HIP].target.z;
    scale = 6.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_LEFT_FINGERS].target.x += scale * x;
    craft->joints[JOINT_LEFT_FINGERS].target.y += scale * y;
    craft->joints[JOINT_LEFT_FINGERS].target.z += scale * z;
    x = craft->joints[JOINT_RIGHT_ELBOW].target.x - craft->joints[JOINT_LEFT_HIP].target.x;
    y = craft->joints[JOINT_RIGHT_ELBOW].target.y - craft->joints[JOINT_LEFT_HIP].target.y;
    z = craft->joints[JOINT_RIGHT_ELBOW].target.z - craft->joints[JOINT_LEFT_HIP].target.z;
    scale = 2.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_RIGHT_ELBOW].target.x += scale * x;
    craft->joints[JOINT_RIGHT_ELBOW].target.y += scale * y;
    craft->joints[JOINT_RIGHT_ELBOW].target.z += scale * z;
    x = craft->joints[JOINT_RIGHT_HAND].target.x - craft->joints[JOINT_LEFT_HIP].target.x;
    y = craft->joints[JOINT_RIGHT_HAND].target.y - craft->joints[JOINT_LEFT_HIP].target.y;
    z = craft->joints[JOINT_RIGHT_HAND].target.z - craft->joints[JOINT_LEFT_HIP].target.z;
    scale = 4.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_RIGHT_HAND].target.x += scale * x;
    craft->joints[JOINT_RIGHT_HAND].target.y += scale * y;
    craft->joints[JOINT_RIGHT_HAND].target.z += scale * z;
    x = craft->joints[JOINT_RIGHT_FINGERS].target.x - craft->joints[JOINT_LEFT_HIP].target.x;
    y = craft->joints[JOINT_RIGHT_FINGERS].target.y - craft->joints[JOINT_LEFT_HIP].target.y;
    z = craft->joints[JOINT_RIGHT_FINGERS].target.z - craft->joints[JOINT_LEFT_HIP].target.z;
    scale = 6.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_RIGHT_FINGERS].target.x += scale * x;
    craft->joints[JOINT_RIGHT_FINGERS].target.y += scale * y;
    craft->joints[JOINT_RIGHT_FINGERS].target.z += scale * z;
    x = craft->joints[JOINT_LEFT_KNEE].target.x - craft->joints[JOINT_HEAD].target.x;
    y = craft->joints[JOINT_LEFT_KNEE].target.y - craft->joints[JOINT_HEAD].target.y;
    z = craft->joints[JOINT_LEFT_KNEE].target.z - craft->joints[JOINT_HEAD].target.z;
    scale = 2.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_LEFT_KNEE].target.x += scale * x;
    craft->joints[JOINT_LEFT_KNEE].target.y += scale * y;
    craft->joints[JOINT_LEFT_KNEE].target.z += scale * z;
    x = craft->joints[JOINT_LEFT_ANKLE].target.x - craft->joints[JOINT_HEAD].target.x;
    y = craft->joints[JOINT_LEFT_ANKLE].target.y - craft->joints[JOINT_HEAD].target.y;
    z = craft->joints[JOINT_LEFT_ANKLE].target.z - craft->joints[JOINT_HEAD].target.z;
    scale = 4.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_LEFT_ANKLE].target.x += scale * x;
    craft->joints[JOINT_LEFT_ANKLE].target.y += scale * y;
    craft->joints[JOINT_LEFT_ANKLE].target.z += scale * z;
    x = craft->joints[JOINT_LEFT_TOE].target.x - craft->joints[JOINT_HEAD].target.x;
    y = craft->joints[JOINT_LEFT_TOE].target.y - craft->joints[JOINT_HEAD].target.y;
    z = craft->joints[JOINT_LEFT_TOE].target.z - craft->joints[JOINT_HEAD].target.z;
    scale = 6.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_LEFT_TOE].target.x += scale * x;
    craft->joints[JOINT_LEFT_TOE].target.y += scale * y;
    craft->joints[JOINT_LEFT_TOE].target.z += scale * z;
    x = craft->joints[JOINT_RIGHT_KNEE].target.x - craft->joints[JOINT_HEAD].target.x;
    y = craft->joints[JOINT_RIGHT_KNEE].target.y - craft->joints[JOINT_HEAD].target.y;
    z = craft->joints[JOINT_RIGHT_KNEE].target.z - craft->joints[JOINT_HEAD].target.z;
    scale = 2.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_RIGHT_KNEE].target.x += scale * x;
    craft->joints[JOINT_RIGHT_KNEE].target.y += scale * y;
    craft->joints[JOINT_RIGHT_KNEE].target.z += scale * z;
    x = craft->joints[JOINT_RIGHT_ANKLE].target.x - craft->joints[JOINT_HEAD].target.x;
    y = craft->joints[JOINT_RIGHT_ANKLE].target.y - craft->joints[JOINT_HEAD].target.y;
    z = craft->joints[JOINT_RIGHT_ANKLE].target.z - craft->joints[JOINT_HEAD].target.z;
    scale = 4.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_RIGHT_ANKLE].target.x += scale * x;
    craft->joints[JOINT_RIGHT_ANKLE].target.y += scale * y;
    craft->joints[JOINT_RIGHT_ANKLE].target.z += scale * z;
    x = craft->joints[JOINT_RIGHT_TOE].target.x - craft->joints[JOINT_HEAD].target.x;
    y = craft->joints[JOINT_RIGHT_TOE].target.y - craft->joints[JOINT_HEAD].target.y;
    z = craft->joints[JOINT_RIGHT_TOE].target.z - craft->joints[JOINT_HEAD].target.z;
    scale = 6.0f / sqrtf(x * x + y * y + z * z);
    craft->joints[JOINT_RIGHT_TOE].target.x += scale * x;
    craft->joints[JOINT_RIGHT_TOE].target.y += scale * y;
    craft->joints[JOINT_RIGHT_TOE].target.z += scale * z;

    Rider_PlaceAtDistance(&craft->joints[JOINT_HEAD].target, &craft->joints[JOINT_GAZE].target, 25.0f, &craft->joints[JOINT_GAZE].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_LEFT_SHOULDER].target, &craft->joints[JOINT_LEFT_ELBOW].target, 8.543002f, &craft->joints[JOINT_LEFT_ELBOW].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_RIGHT_SHOULDER].target, &craft->joints[JOINT_RIGHT_ELBOW].target, 8.543002f, &craft->joints[JOINT_RIGHT_ELBOW].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_LEFT_ELBOW].target, &craft->joints[JOINT_LEFT_HAND].target, 10.457f, &craft->joints[JOINT_LEFT_HAND].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_RIGHT_ELBOW].target, &craft->joints[JOINT_RIGHT_HAND].target, 10.457f, &craft->joints[JOINT_RIGHT_HAND].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_LEFT_HAND].target, &craft->joints[JOINT_LEFT_FINGERS].target, 3.5f, &craft->joints[JOINT_LEFT_FINGERS].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_RIGHT_HAND].target, &craft->joints[JOINT_RIGHT_FINGERS].target, 3.5f, &craft->joints[JOINT_RIGHT_FINGERS].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_LEFT_HIP].target, &craft->joints[JOINT_LEFT_KNEE].target, 17.263002f, &craft->joints[JOINT_LEFT_KNEE].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_RIGHT_HIP].target, &craft->joints[JOINT_RIGHT_KNEE].target, 17.263002f, &craft->joints[JOINT_RIGHT_KNEE].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_LEFT_KNEE].target, &craft->joints[JOINT_LEFT_ANKLE].target, 18.861843f, &craft->joints[JOINT_LEFT_ANKLE].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_RIGHT_KNEE].target, &craft->joints[JOINT_RIGHT_ANKLE].target, 18.861843f, &craft->joints[JOINT_RIGHT_ANKLE].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_LEFT_ANKLE].target, &craft->joints[JOINT_LEFT_TOE].target, 10.0f, &craft->joints[JOINT_LEFT_TOE].target);
    Rider_PlaceAtDistance(&craft->joints[JOINT_RIGHT_ANKLE].target, &craft->joints[JOINT_RIGHT_TOE].target, 10.0f, &craft->joints[JOINT_RIGHT_TOE].target);

    pose[PART_HEAD].pos.x = craft->joints[JOINT_HEAD].target.x;
    pose[PART_HEAD].pos.y = craft->joints[JOINT_HEAD].target.y;
    pose[PART_HEAD].pos.z = craft->joints[JOINT_HEAD].target.z;
    t = craft->joints[JOINT_PELVIS].target.x;
    pose[PART_TORSO].pos.x = t;
    pose[PART_PELVIS].pos.x = t;
    t = craft->joints[JOINT_PELVIS].target.y;
    pose[PART_TORSO].pos.y = t;
    pose[PART_PELVIS].pos.y = t;
    t = craft->joints[JOINT_PELVIS].target.z;
    pose[PART_TORSO].pos.z = t;
    pose[PART_PELVIS].pos.z = t;
    pose[PART_LEFT_UPPER_ARM].pos.x = craft->joints[JOINT_LEFT_SHOULDER].target.x;
    pose[PART_LEFT_UPPER_ARM].pos.y = craft->joints[JOINT_LEFT_SHOULDER].target.y;
    pose[PART_LEFT_UPPER_ARM].pos.z = craft->joints[JOINT_LEFT_SHOULDER].target.z;
    pose[PART_LEFT_FOREARM].pos.x = craft->joints[JOINT_LEFT_ELBOW].target.x;
    pose[PART_LEFT_FOREARM].pos.y = craft->joints[JOINT_LEFT_ELBOW].target.y;
    pose[PART_LEFT_FOREARM].pos.z = craft->joints[JOINT_LEFT_ELBOW].target.z;
    pose[PART_LEFT_HAND].pos.x = craft->joints[JOINT_LEFT_HAND].target.x;
    pose[PART_LEFT_HAND].pos.y = craft->joints[JOINT_LEFT_HAND].target.y;
    pose[PART_LEFT_HAND].pos.z = craft->joints[JOINT_LEFT_HAND].target.z;
    pose[PART_LEFT_THIGH].pos.x = craft->joints[JOINT_LEFT_HIP].target.x;
    pose[PART_LEFT_THIGH].pos.y = craft->joints[JOINT_LEFT_HIP].target.y;
    pose[PART_LEFT_THIGH].pos.z = craft->joints[JOINT_LEFT_HIP].target.z;
    pose[PART_LEFT_SHIN].pos.x = craft->joints[JOINT_LEFT_KNEE].target.x;
    pose[PART_LEFT_SHIN].pos.y = craft->joints[JOINT_LEFT_KNEE].target.y;
    pose[PART_LEFT_SHIN].pos.z = craft->joints[JOINT_LEFT_KNEE].target.z;
    pose[PART_LEFT_FOOT].pos.x = craft->joints[JOINT_LEFT_ANKLE].target.x;
    pose[PART_LEFT_FOOT].pos.y = craft->joints[JOINT_LEFT_ANKLE].target.y;
    pose[PART_LEFT_FOOT].pos.z = craft->joints[JOINT_LEFT_ANKLE].target.z;
    pose[PART_RIGHT_UPPER_ARM].pos.x = craft->joints[JOINT_RIGHT_SHOULDER].target.x;
    pose[PART_RIGHT_UPPER_ARM].pos.y = craft->joints[JOINT_RIGHT_SHOULDER].target.y;
    pose[PART_RIGHT_UPPER_ARM].pos.z = craft->joints[JOINT_RIGHT_SHOULDER].target.z;
    pose[PART_RIGHT_FOREARM].pos.x = craft->joints[JOINT_RIGHT_ELBOW].target.x;
    pose[PART_RIGHT_FOREARM].pos.y = craft->joints[JOINT_RIGHT_ELBOW].target.y;
    pose[PART_RIGHT_FOREARM].pos.z = craft->joints[JOINT_RIGHT_ELBOW].target.z;
    pose[PART_RIGHT_HAND].pos.x = craft->joints[JOINT_RIGHT_HAND].target.x;
    pose[PART_RIGHT_HAND].pos.y = craft->joints[JOINT_RIGHT_HAND].target.y;
    pose[PART_RIGHT_HAND].pos.z = craft->joints[JOINT_RIGHT_HAND].target.z;
    pose[PART_RIGHT_THIGH].pos.x = craft->joints[JOINT_RIGHT_HIP].target.x;
    pose[PART_RIGHT_THIGH].pos.y = craft->joints[JOINT_RIGHT_HIP].target.y;
    pose[PART_RIGHT_THIGH].pos.z = craft->joints[JOINT_RIGHT_HIP].target.z;
    pose[PART_RIGHT_SHIN].pos.x = craft->joints[JOINT_RIGHT_KNEE].target.x;
    pose[PART_RIGHT_SHIN].pos.y = craft->joints[JOINT_RIGHT_KNEE].target.y;
    pose[PART_RIGHT_SHIN].pos.z = craft->joints[JOINT_RIGHT_KNEE].target.z;
    pose[PART_RIGHT_FOOT].pos.x = craft->joints[JOINT_RIGHT_ANKLE].target.x;
    pose[PART_RIGHT_FOOT].pos.y = craft->joints[JOINT_RIGHT_ANKLE].target.y;
    pose[PART_RIGHT_FOOT].pos.z = craft->joints[JOINT_RIGHT_ANKLE].target.z;

    pose[PART_HEAD].at.x = craft->joints[JOINT_GAZE].target.x - craft->joints[JOINT_HEAD].target.x;
    pose[PART_HEAD].at.y = craft->joints[JOINT_GAZE].target.y - craft->joints[JOINT_HEAD].target.y;
    pose[PART_HEAD].at.z = craft->joints[JOINT_GAZE].target.z - craft->joints[JOINT_HEAD].target.z;
    pose[PART_TORSO].at.x = craft->joints[JOINT_HEAD].target.x - craft->joints[JOINT_PELVIS].target.x;
    pose[PART_TORSO].at.y = craft->joints[JOINT_HEAD].target.y - craft->joints[JOINT_PELVIS].target.y;
    pose[PART_TORSO].at.z = craft->joints[JOINT_HEAD].target.z - craft->joints[JOINT_PELVIS].target.z;
    pose[PART_PELVIS].at.x = 0.5 * (craft->joints[JOINT_LEFT_HIP].target.x + craft->joints[JOINT_RIGHT_HIP].target.x) - craft->joints[JOINT_PELVIS].target.x;
    pose[PART_PELVIS].at.y = 0.5 * (craft->joints[JOINT_LEFT_HIP].target.y + craft->joints[JOINT_RIGHT_HIP].target.y) - craft->joints[JOINT_PELVIS].target.y;
    pose[PART_PELVIS].at.z = 0.5 * (craft->joints[JOINT_LEFT_HIP].target.z + craft->joints[JOINT_RIGHT_HIP].target.z) - craft->joints[JOINT_PELVIS].target.z;
    pose[PART_LEFT_UPPER_ARM].at.x = craft->joints[JOINT_LEFT_ELBOW].target.x - craft->joints[JOINT_LEFT_SHOULDER].target.x;
    pose[PART_LEFT_UPPER_ARM].at.y = craft->joints[JOINT_LEFT_ELBOW].target.y - craft->joints[JOINT_LEFT_SHOULDER].target.y;
    pose[PART_LEFT_UPPER_ARM].at.z = craft->joints[JOINT_LEFT_ELBOW].target.z - craft->joints[JOINT_LEFT_SHOULDER].target.z;
    pose[PART_LEFT_FOREARM].at.x = craft->joints[JOINT_LEFT_HAND].target.x - craft->joints[JOINT_LEFT_ELBOW].target.x;
    pose[PART_LEFT_FOREARM].at.y = craft->joints[JOINT_LEFT_HAND].target.y - craft->joints[JOINT_LEFT_ELBOW].target.y;
    pose[PART_LEFT_FOREARM].at.z = craft->joints[JOINT_LEFT_HAND].target.z - craft->joints[JOINT_LEFT_ELBOW].target.z;
    pose[PART_LEFT_HAND].at.x = craft->joints[JOINT_LEFT_FINGERS].target.x - craft->joints[JOINT_LEFT_HAND].target.x;
    pose[PART_LEFT_HAND].at.y = craft->joints[JOINT_LEFT_FINGERS].target.y - craft->joints[JOINT_LEFT_HAND].target.y;
    pose[PART_LEFT_HAND].at.z = craft->joints[JOINT_LEFT_FINGERS].target.z - craft->joints[JOINT_LEFT_HAND].target.z;
    pose[PART_LEFT_THIGH].at.x = craft->joints[JOINT_LEFT_KNEE].target.x - craft->joints[JOINT_LEFT_HIP].target.x;
    pose[PART_LEFT_THIGH].at.y = craft->joints[JOINT_LEFT_KNEE].target.y - craft->joints[JOINT_LEFT_HIP].target.y;
    pose[PART_LEFT_THIGH].at.z = craft->joints[JOINT_LEFT_KNEE].target.z - craft->joints[JOINT_LEFT_HIP].target.z;
    pose[PART_LEFT_SHIN].at.x = craft->joints[JOINT_LEFT_ANKLE].target.x - craft->joints[JOINT_LEFT_KNEE].target.x;
    pose[PART_LEFT_SHIN].at.y = craft->joints[JOINT_LEFT_ANKLE].target.y - craft->joints[JOINT_LEFT_KNEE].target.y;
    pose[PART_LEFT_SHIN].at.z = craft->joints[JOINT_LEFT_ANKLE].target.z - craft->joints[JOINT_LEFT_KNEE].target.z;
    pose[PART_LEFT_FOOT].at.x = craft->joints[JOINT_LEFT_TOE].target.x - craft->joints[JOINT_LEFT_ANKLE].target.x;
    pose[PART_LEFT_FOOT].at.y = craft->joints[JOINT_LEFT_TOE].target.y - craft->joints[JOINT_LEFT_ANKLE].target.y;
    pose[PART_LEFT_FOOT].at.z = craft->joints[JOINT_LEFT_TOE].target.z - craft->joints[JOINT_LEFT_ANKLE].target.z;
    pose[PART_RIGHT_UPPER_ARM].at.x = craft->joints[JOINT_RIGHT_ELBOW].target.x - craft->joints[JOINT_RIGHT_SHOULDER].target.x;
    pose[PART_RIGHT_UPPER_ARM].at.y = craft->joints[JOINT_RIGHT_ELBOW].target.y - craft->joints[JOINT_RIGHT_SHOULDER].target.y;
    pose[PART_RIGHT_UPPER_ARM].at.z = craft->joints[JOINT_RIGHT_ELBOW].target.z - craft->joints[JOINT_RIGHT_SHOULDER].target.z;
    pose[PART_RIGHT_FOREARM].at.x = craft->joints[JOINT_RIGHT_HAND].target.x - craft->joints[JOINT_RIGHT_ELBOW].target.x;
    pose[PART_RIGHT_FOREARM].at.y = craft->joints[JOINT_RIGHT_HAND].target.y - craft->joints[JOINT_RIGHT_ELBOW].target.y;
    pose[PART_RIGHT_FOREARM].at.z = craft->joints[JOINT_RIGHT_HAND].target.z - craft->joints[JOINT_RIGHT_ELBOW].target.z;
    pose[PART_RIGHT_HAND].at.x = craft->joints[JOINT_RIGHT_FINGERS].target.x - craft->joints[JOINT_RIGHT_HAND].target.x;
    pose[PART_RIGHT_HAND].at.y = craft->joints[JOINT_RIGHT_FINGERS].target.y - craft->joints[JOINT_RIGHT_HAND].target.y;
    pose[PART_RIGHT_HAND].at.z = craft->joints[JOINT_RIGHT_FINGERS].target.z - craft->joints[JOINT_RIGHT_HAND].target.z;
    pose[PART_RIGHT_THIGH].at.x = craft->joints[JOINT_RIGHT_KNEE].target.x - craft->joints[JOINT_RIGHT_HIP].target.x;
    pose[PART_RIGHT_THIGH].at.y = craft->joints[JOINT_RIGHT_KNEE].target.y - craft->joints[JOINT_RIGHT_HIP].target.y;
    pose[PART_RIGHT_THIGH].at.z = craft->joints[JOINT_RIGHT_KNEE].target.z - craft->joints[JOINT_RIGHT_HIP].target.z;
    pose[PART_RIGHT_SHIN].at.x = craft->joints[JOINT_RIGHT_ANKLE].target.x - craft->joints[JOINT_RIGHT_KNEE].target.x;
    pose[PART_RIGHT_SHIN].at.y = craft->joints[JOINT_RIGHT_ANKLE].target.y - craft->joints[JOINT_RIGHT_KNEE].target.y;
    pose[PART_RIGHT_SHIN].at.z = craft->joints[JOINT_RIGHT_ANKLE].target.z - craft->joints[JOINT_RIGHT_KNEE].target.z;
    pose[PART_RIGHT_FOOT].at.x = craft->joints[JOINT_RIGHT_TOE].target.x - craft->joints[JOINT_RIGHT_ANKLE].target.x;
    pose[PART_RIGHT_FOOT].at.y = craft->joints[JOINT_RIGHT_TOE].target.y - craft->joints[JOINT_RIGHT_ANKLE].target.y;
    pose[PART_RIGHT_FOOT].at.z = craft->joints[JOINT_RIGHT_TOE].target.z - craft->joints[JOINT_RIGHT_ANKLE].target.z;

    pose[PART_HEAD].up.x = craft->poses[0][PART_HEAD].up.x;
    pose[PART_HEAD].up.y = craft->poses[0][PART_HEAD].up.y;
    pose[PART_HEAD].up.z = craft->poses[0][PART_HEAD].up.z;
    pose[PART_TORSO].up.x = craft->poses[0][PART_TORSO].up.x;
    pose[PART_TORSO].up.y = craft->poses[0][PART_TORSO].up.y;
    pose[PART_TORSO].up.z = craft->poses[0][PART_TORSO].up.z;
    pose[PART_PELVIS].up.x = craft->poses[0][PART_PELVIS].up.x;
    pose[PART_PELVIS].up.y = craft->poses[0][PART_PELVIS].up.y;
    pose[PART_PELVIS].up.z = craft->poses[0][PART_PELVIS].up.z;
    pose[PART_LEFT_UPPER_ARM].up.x = craft->poses[0][PART_LEFT_UPPER_ARM].up.x;
    pose[PART_LEFT_UPPER_ARM].up.y = craft->poses[0][PART_LEFT_UPPER_ARM].up.y;
    pose[PART_LEFT_UPPER_ARM].up.z = craft->poses[0][PART_LEFT_UPPER_ARM].up.z;
    pose[PART_RIGHT_UPPER_ARM].up.x = craft->poses[0][PART_RIGHT_UPPER_ARM].up.x;
    pose[PART_RIGHT_UPPER_ARM].up.y = craft->poses[0][PART_RIGHT_UPPER_ARM].up.y;
    pose[PART_RIGHT_UPPER_ARM].up.z = craft->poses[0][PART_RIGHT_UPPER_ARM].up.z;
    pose[PART_LEFT_FOREARM].up.x = craft->poses[0][PART_LEFT_FOREARM].up.x;
    pose[PART_LEFT_FOREARM].up.y = craft->poses[0][PART_LEFT_FOREARM].up.y;
    pose[PART_LEFT_FOREARM].up.z = craft->poses[0][PART_LEFT_FOREARM].up.z;
    pose[PART_RIGHT_FOREARM].up.x = craft->poses[0][PART_RIGHT_FOREARM].up.x;
    pose[PART_RIGHT_FOREARM].up.y = craft->poses[0][PART_RIGHT_FOREARM].up.y;
    pose[PART_RIGHT_FOREARM].up.z = craft->poses[0][PART_RIGHT_FOREARM].up.z;
    pose[PART_LEFT_HAND].up.x = craft->poses[0][PART_LEFT_HAND].up.x;
    pose[PART_LEFT_HAND].up.y = craft->poses[0][PART_LEFT_HAND].up.y;
    pose[PART_LEFT_HAND].up.z = craft->poses[0][PART_LEFT_HAND].up.z;
    pose[PART_RIGHT_HAND].up.x = craft->poses[0][PART_RIGHT_HAND].up.x;
    pose[PART_RIGHT_HAND].up.y = craft->poses[0][PART_RIGHT_HAND].up.y;
    pose[PART_RIGHT_HAND].up.z = craft->poses[0][PART_RIGHT_HAND].up.z;
    pose[PART_LEFT_THIGH].up.x = craft->poses[0][PART_LEFT_THIGH].up.x;
    pose[PART_LEFT_THIGH].up.y = craft->poses[0][PART_LEFT_THIGH].up.y;
    pose[PART_LEFT_THIGH].up.z = craft->poses[0][PART_LEFT_THIGH].up.z;
    pose[PART_RIGHT_THIGH].up.x = craft->poses[0][PART_RIGHT_THIGH].up.x;
    pose[PART_RIGHT_THIGH].up.y = craft->poses[0][PART_RIGHT_THIGH].up.y;
    pose[PART_RIGHT_THIGH].up.z = craft->poses[0][PART_RIGHT_THIGH].up.z;
    pose[PART_LEFT_SHIN].up.x = craft->poses[0][PART_LEFT_SHIN].up.x;
    pose[PART_LEFT_SHIN].up.y = craft->poses[0][PART_LEFT_SHIN].up.y;
    pose[PART_LEFT_SHIN].up.z = craft->poses[0][PART_LEFT_SHIN].up.z;
    pose[PART_RIGHT_SHIN].up.x = craft->poses[0][PART_RIGHT_SHIN].up.x;
    pose[PART_RIGHT_SHIN].up.y = craft->poses[0][PART_RIGHT_SHIN].up.y;
    pose[PART_RIGHT_SHIN].up.z = craft->poses[0][PART_RIGHT_SHIN].up.z;
    pose[PART_LEFT_FOOT].up.x = craft->poses[0][PART_LEFT_FOOT].up.x;
    pose[PART_LEFT_FOOT].up.y = craft->poses[0][PART_LEFT_FOOT].up.y;
    pose[PART_LEFT_FOOT].up.z = craft->poses[0][PART_LEFT_FOOT].up.z;
    pose[PART_RIGHT_FOOT].up.x = craft->poses[0][PART_RIGHT_FOOT].up.x;
    pose[PART_RIGHT_FOOT].up.y = craft->poses[0][PART_RIGHT_FOOT].up.y;
    pose[PART_RIGHT_FOOT].up.z = craft->poses[0][PART_RIGHT_FOOT].up.z;
    Rider_OrthonormalizePose(pose);
}

/* the rider holding on to the handlebars behind the craft: the hands stay, the rest trails behind and falls */
void Rider_PoseHanging(s32 craftId, Frame *pose) {
    Craft *craft;
    AnimHeader *anim;
    f32 t;
    f32 x;
    f32 y;
    f32 z;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 centreX;
    f32 centreY;
    f32 centreZ;
    s32 i;

    craft = &gCrafts[craftId];
    F(craft).pos.x = craft->posX;
    F(craft).pos.y = craft->posY;
    F(craft).pos.z = craft->posZ;
    F(craft).at.x = craft->forwardX;
    F(craft).at.y = craft->forwardY;
    F(craft).at.z = craft->forwardZ;
    F(column).up.x = (F(handlebars).up.x = F(craft).up.x = craft->upX) + craft->forwardX;
    F(column).up.y = (F(handlebars).up.y = F(craft).up.y = craft->upY) + craft->forwardY;
    F(column).up.z = (F(handlebars).up.z = F(craft).up.z = craft->upZ) + craft->forwardZ;
    F(handlebars).at.x = craft->sideX;
    F(handlebars).at.y = craft->sideY;
    F(handlebars).at.z = craft->sideZ;
    offsetX = J(handlebars).pos.x + gHangBarsKeep * J(handlebars).vel.x + gHangBarsGravity * craft->upX -
         (F(column).pos.x = craft->posX + 13.0 * craft->upX + 37.0 * craft->forwardX);
    offsetY = J(handlebars).pos.y + gHangBarsKeep * J(handlebars).vel.y + gHangBarsGravity * craft->upY -
         (F(column).pos.y = craft->posY + 13.0 * craft->upY + 37.0 * craft->forwardY);
    offsetZ = J(handlebars).pos.z + gHangBarsKeep * J(handlebars).vel.z + gHangBarsGravity * craft->upZ -
         (F(column).pos.z = craft->posZ + 13.0 * craft->upZ + 37.0 * craft->forwardZ);
    t = craft->forwardX * offsetX + offsetY * craft->forwardY + offsetZ * craft->forwardZ;
    if (t > -0.1) {
        t = -0.1f;
    }
    x = craft->forwardX * t;
    y = craft->forwardY * t;
    z = craft->forwardZ * t;
    t = craft->upX * offsetX + offsetY * craft->upY + offsetZ * craft->upZ;
    if (t < 0.0f) {
        t = 0.0f;
    }
    x += t * craft->upX;
    y += t * craft->upY;
    z += t * craft->upZ;
    t = 1.0f / sqrtf(x * x + y * y + z * z);
    F(column).at.x = t * x;
    F(handlebars).pos.x = F(column).at.x * 41.070999 + F(column).pos.x;
    F(column).at.y = t * y;
    F(handlebars).pos.y = F(column).at.y * 41.070999 + F(column).pos.y;
    F(column).at.z = t * z;
    F(handlebars).pos.z = F(column).at.z * 41.070999 + F(column).pos.z;
    Rider_OrthonormalizePart(&F(column));
    if (craft->ridesDolphin == 0) {
        J(leftFingers).target.x = (centreX = F(handlebars).pos.x - 1.867542 * F(craft).at.x) + (x = F(handlebars).at.x * 10.135);
        J(leftFingers).target.y = (centreY = F(handlebars).pos.y - 1.867542 * F(craft).at.y) + (y = F(handlebars).at.y * 10.135);
        J(leftFingers).target.z = (centreZ = F(handlebars).pos.z - 1.867542 * F(craft).at.z) + (z = F(handlebars).at.z * 10.135);
        J(rightFingers).target.x = centreX - x;
        J(rightFingers).target.y = centreY - y;
        J(rightFingers).target.z = centreZ - z;
    } else {
        anim = gRiderAnims[ANIM_RIDING_KEYS];
        Rider_PlaceKey(craft, &anim->keys[anim->index[PART_LEFT_HAND][5]], &F(leftHand));
        anim = gRiderAnims[ANIM_RIDING_KEYS];
        Rider_PlaceKey(craft, &anim->keys[anim->index[PART_RIGHT_HAND][5]], &F(rightHand));
        J(leftFingers).target.x = F(leftHand).pos.x;
        J(leftFingers).target.y = F(leftHand).pos.y;
        J(leftFingers).target.z = F(leftHand).pos.z;
        J(rightFingers).target.x = F(rightHand).pos.x;
        J(rightFingers).target.y = F(rightHand).pos.y;
        J(rightFingers).target.z = F(rightHand).pos.z;
    }
    i = 3;
    J(leftShoulder).target.x = J(leftShoulder).vel.x * gHangVelocityKeep + J(leftShoulder).pos.x;
    J(leftShoulder).target.y = J(leftShoulder).vel.y * gHangVelocityKeep + J(leftShoulder).pos.y + gHangGravity;
    J(leftShoulder).target.z = J(leftShoulder).vel.z * gHangVelocityKeep + J(leftShoulder).pos.z;
    J(rightShoulder).target.x = J(rightShoulder).vel.x * gHangVelocityKeep + J(rightShoulder).pos.x;
    J(rightShoulder).target.y = J(rightShoulder).vel.y * gHangVelocityKeep + J(rightShoulder).pos.y + gHangGravity;
    J(rightShoulder).target.z = J(rightShoulder).vel.z * gHangVelocityKeep + J(rightShoulder).pos.z;
    x = J(leftShoulder).target.x - J(rightShoulder).target.x;
    y = J(leftShoulder).target.y - J(rightShoulder).target.y;
    z = J(leftShoulder).target.z - J(rightShoulder).target.z;
    if (craft->sideX * x + y * craft->sideY + z * craft->sideZ < 0.0f) {
        x = J(leftShoulder).target.x;
        y = J(leftShoulder).target.y;
        z = J(leftShoulder).target.z;
        J(leftShoulder).target.x = J(rightShoulder).target.x;
        J(leftShoulder).target.y = J(rightShoulder).target.y;
        J(leftShoulder).target.z = J(rightShoulder).target.z;
        J(rightShoulder).target.x = x;
        J(rightShoulder).target.y = y;
        J(rightShoulder).target.z = z;
    }
    F(leftUpperArm).pos.x = (x = F(handlebars).at.x * 5.0f) + J(leftShoulder).target.x;
    F(leftUpperArm).pos.y = (y = F(handlebars).at.y * 5.0f) + J(leftShoulder).target.y;
    F(leftUpperArm).pos.z = (z = F(handlebars).at.z * 5.0f) + J(leftShoulder).target.z;
    F(rightUpperArm).pos.x = J(rightShoulder).target.x - x;
    F(rightUpperArm).pos.y = J(rightShoulder).target.y - y;
    F(rightUpperArm).pos.z = J(rightShoulder).target.z - z;
    do {
        x = F(leftUpperArm).pos.x - J(leftFingers).target.x;
        y = F(leftUpperArm).pos.y - J(leftFingers).target.y;
        z = F(leftUpperArm).pos.z - J(leftFingers).target.z;
        if (x * x + y * y + z * z > (14.483002 + 6.017) * (14.483002 + 6.017)) {
            t = (14.483002 + 6.017) / sqrtf(x * x + y * y + z * z);
            F(leftUpperArm).pos.x = J(leftFingers).target.x + t * x;
            F(leftUpperArm).pos.y = J(leftFingers).target.y + t * y;
            F(leftUpperArm).pos.z = J(leftFingers).target.z + t * z;
        } else if (x * x + y * y + z * z < 10.457 * 10.457) {
            t = 10.457 / sqrtf(x * x + y * y + z * z);
            F(leftUpperArm).pos.x = J(leftFingers).target.x + t * x;
            F(leftUpperArm).pos.y = J(leftFingers).target.y + t * y;
            F(leftUpperArm).pos.z = J(leftFingers).target.z + t * z;
        }
        x = F(rightUpperArm).pos.x - J(rightFingers).target.x;
        y = F(rightUpperArm).pos.y - J(rightFingers).target.y;
        z = F(rightUpperArm).pos.z - J(rightFingers).target.z;
        if (x * x + y * y + z * z > (14.483002 + 6.017) * (14.483002 + 6.017)) {
            t = (14.483002 + 6.017) / sqrtf(x * x + y * y + z * z);
            F(rightUpperArm).pos.x = J(rightFingers).target.x + t * x;
            F(rightUpperArm).pos.y = J(rightFingers).target.y + t * y;
            F(rightUpperArm).pos.z = J(rightFingers).target.z + t * z;
        } else if (x * x + y * y + z * z < 10.457 * 10.457) {
            t = 10.457 / sqrtf(x * x + y * y + z * z);
            F(rightUpperArm).pos.x = J(rightFingers).target.x + t * x;
            F(rightUpperArm).pos.y = J(rightFingers).target.y + t * y;
            F(rightUpperArm).pos.z = J(rightFingers).target.z + t * z;
        }
        offsetX = F(rightUpperArm).pos.x - F(leftUpperArm).pos.x;
        offsetY = F(rightUpperArm).pos.y - F(leftUpperArm).pos.y;
        offsetZ = F(rightUpperArm).pos.z - F(leftUpperArm).pos.z;
        t = 7.0 / sqrtf(x * x + y * y + z * z);
        F(rightUpperArm).pos.x = (centreX = (F(leftUpperArm).pos.x + F(rightUpperArm).pos.x) * 0.5f) + (offsetX *= t);
        F(rightUpperArm).pos.y = (centreY = (F(leftUpperArm).pos.y + F(rightUpperArm).pos.y) * 0.5f) + (offsetY *= t);
        F(rightUpperArm).pos.z = (centreZ = (F(leftUpperArm).pos.z + F(rightUpperArm).pos.z) * 0.5f) + (offsetZ *= t);
        F(leftUpperArm).pos.x = centreX - offsetX;
        F(leftUpperArm).pos.y = centreY - offsetY;
        F(leftUpperArm).pos.z = centreZ - offsetZ;
    } while (--i);
    J(pelvis).target.x = J(pelvis).vel.x * gHangVelocityKeep + J(pelvis).pos.x;
    J(pelvis).target.y = J(pelvis).vel.y * gHangVelocityKeep + J(pelvis).pos.y + gHangGravity;
    J(pelvis).target.z = J(pelvis).vel.z * gHangVelocityKeep + J(pelvis).pos.z;
    x = centreX - J(pelvis).target.x;
    y = centreY - J(pelvis).target.y;
    z = centreZ - J(pelvis).target.z;
    F(torso).up.x = y * offsetZ - z * offsetY;
    F(torso).up.y = z * offsetX - x * offsetZ;
    F(torso).up.z = x * offsetY - y * offsetX;
    F(torso).at.x = F(torso).up.z * offsetY - offsetZ * F(torso).up.y;
    F(torso).at.y = F(torso).up.x * offsetZ - offsetX * F(torso).up.z;
    F(torso).at.z = F(torso).up.y * offsetX - offsetY * F(torso).up.x;
    Rider_OrthonormalizePart(&F(torso));
    F(torso).pos.x = F(pelvis).pos.x = centreX - 12.546404 * F(torso).at.x;
    F(torso).pos.y = F(pelvis).pos.y = centreY - 12.546404 * F(torso).at.y;
    F(torso).pos.z = F(pelvis).pos.z = centreZ - 12.546404 * F(torso).at.z;
    F(head).pos.x = centreX + 1.936598 * F(torso).at.x;
    F(head).pos.y = centreY + 1.936598 * F(torso).at.y;
    F(head).pos.z = centreZ + 1.936598 * F(torso).at.z;
    F(head).at.x = craft->levelForwardX;
    F(head).at.y = 0.0f;
    F(head).at.z = craft->levelForwardZ;
    F(head).up.x = 0.0f;
    F(head).up.y = 1.0f;
    F(head).up.z = 0.0f;
    x = J(leftFingers).target.x - F(leftUpperArm).pos.x;
    y = J(leftFingers).target.y - F(leftUpperArm).pos.y;
    z = J(leftFingers).target.z - F(leftUpperArm).pos.z;
    t = 3.5 / sqrtf(x * x + y * y + z * z);
    F(leftHand).pos.x = J(leftFingers).target.x - (F(leftHand).at.x = t * x);
    F(leftHand).pos.y = J(leftFingers).target.y - (F(leftHand).at.y = t * y);
    F(leftHand).pos.z = J(leftFingers).target.z - (F(leftHand).at.z = t * z);
    x = J(rightFingers).target.x - F(rightUpperArm).pos.x;
    y = J(rightFingers).target.y - F(rightUpperArm).pos.y;
    z = J(rightFingers).target.z - F(rightUpperArm).pos.z;
    t = 3.5 / sqrtf(x * x + y * y + z * z);
    F(rightHand).pos.x = J(rightFingers).target.x - (F(rightHand).at.x = t * x);
    F(rightHand).pos.y = J(rightFingers).target.y - (F(rightHand).at.y = t * y);
    F(rightHand).pos.z = J(rightFingers).target.z - (F(rightHand).at.z = t * z);
    F(leftHand).up.x = F(rightHand).up.x = F(craft).up.x;
    F(leftHand).up.y = F(rightHand).up.y = F(craft).up.y;
    F(leftHand).up.z = F(rightHand).up.z = F(craft).up.z;
    Rider_OrthonormalizePart(&F(leftHand));
    Rider_OrthonormalizePart(&F(rightHand));
    t = 1.0f / sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
    offsetX *= t;
    offsetY *= t;
    offsetZ *= t;
    Rider_SolveMiddleJoint(&F(leftForearm).pos.x, &F(leftForearm).pos.y, &F(leftForearm).pos.z, F(leftUpperArm).pos.x, F(leftUpperArm).pos.y, F(leftUpperArm).pos.z,
                  F(leftHand).pos.x, F(leftHand).pos.y, F(leftHand).pos.z, 72.98288f, 109.348846f, F(torso).up.x - offsetX, F(torso).up.y - offsetY, F(torso).up.z - offsetZ);
    Rider_SolveMiddleJoint(&F(rightForearm).pos.x, &F(rightForearm).pos.y, &F(rightForearm).pos.z, F(rightUpperArm).pos.x, F(rightUpperArm).pos.y, F(rightUpperArm).pos.z,
                  F(rightHand).pos.x, F(rightHand).pos.y, F(rightHand).pos.z, 72.98288f, 109.348846f, F(torso).up.x + offsetX, F(torso).up.y + offsetY, F(torso).up.z + offsetZ);
    F(leftUpperArm).at.x = F(leftForearm).pos.x - F(leftUpperArm).pos.x;
    F(leftUpperArm).at.y = F(leftForearm).pos.y - F(leftUpperArm).pos.y;
    F(leftUpperArm).at.z = F(leftForearm).pos.z - F(leftUpperArm).pos.z;
    F(leftForearm).at.x = F(leftHand).pos.x - F(leftForearm).pos.x;
    F(leftForearm).at.y = F(leftHand).pos.y - F(leftForearm).pos.y;
    F(leftForearm).at.z = F(leftHand).pos.z - F(leftForearm).pos.z;
    F(rightUpperArm).at.x = F(rightForearm).pos.x - F(rightUpperArm).pos.x;
    F(rightUpperArm).at.y = F(rightForearm).pos.y - F(rightUpperArm).pos.y;
    F(rightUpperArm).at.z = F(rightForearm).pos.z - F(rightUpperArm).pos.z;
    F(rightForearm).at.x = F(rightHand).pos.x - F(rightForearm).pos.x;
    F(rightForearm).at.y = F(rightHand).pos.y - F(rightForearm).pos.y;
    F(rightForearm).at.z = F(rightHand).pos.z - F(rightForearm).pos.z;
    F(leftUpperArm).up.x = F(leftForearm).up.x = F(leftHand).up.x;
    F(leftUpperArm).up.y = F(leftForearm).up.y = F(leftHand).up.y;
    F(leftUpperArm).up.z = F(leftForearm).up.z = F(leftHand).up.z;
    F(rightUpperArm).up.x = F(rightForearm).up.x = F(rightHand).up.x;
    F(rightUpperArm).up.y = F(rightForearm).up.y = F(rightHand).up.y;
    F(rightUpperArm).up.z = F(rightForearm).up.z = F(rightHand).up.z;
    Rider_OrthonormalizePart(&F(leftUpperArm));
    Rider_OrthonormalizePart(&F(rightUpperArm));
    Rider_OrthonormalizePart(&F(leftForearm));
    Rider_OrthonormalizePart(&F(rightForearm));
    J(leftHip).target.x = J(leftHip).vel.x * gHangVelocityKeep + J(leftHip).pos.x;
    J(leftHip).target.y = J(leftHip).vel.y * gHangVelocityKeep + J(leftHip).pos.y + gHangGravity;
    J(leftHip).target.z = J(leftHip).vel.z * gHangVelocityKeep + J(leftHip).pos.z;
    J(rightHip).target.x = J(rightHip).vel.x * gHangVelocityKeep + J(rightHip).pos.x;
    J(rightHip).target.y = J(rightHip).vel.y * gHangVelocityKeep + J(rightHip).pos.y + gHangGravity;
    J(rightHip).target.z = J(rightHip).vel.z * gHangVelocityKeep + J(rightHip).pos.z;
    x = (J(rightHip).target.x + J(leftHip).target.x) * 0.5f - F(pelvis).pos.x;
    y = (J(rightHip).target.y + J(leftHip).target.y) * 0.5f - F(pelvis).pos.y;
    z = (J(rightHip).target.z + J(leftHip).target.z) * 0.5f - F(pelvis).pos.z;
    t = 2.729486 / sqrtf(x * x + y * y + z * z);
    F(pelvis).at.x = t * x;
    F(pelvis).at.y = t * y;
    F(pelvis).at.z = t * z;
    F(pelvis).up.x = F(pelvis).at.y * F(handlebars).at.z - F(pelvis).at.z * F(handlebars).at.y;
    F(pelvis).up.y = F(pelvis).at.z * F(handlebars).at.x - F(pelvis).at.x * F(handlebars).at.z;
    F(pelvis).up.z = F(pelvis).at.x * F(handlebars).at.y - F(pelvis).at.y * F(handlebars).at.x;
    offsetX = F(pelvis).up.y * F(pelvis).at.z - F(pelvis).up.z * F(pelvis).at.y;
    offsetY = F(pelvis).up.z * F(pelvis).at.x - F(pelvis).up.x * F(pelvis).at.z;
    offsetZ = F(pelvis).up.x * F(pelvis).at.y - F(pelvis).up.y * F(pelvis).at.x;
    t = 3.133 / sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
    F(leftThigh).pos.x = (centreX = F(pelvis).pos.x + F(pelvis).at.x) + (offsetX *= t);
    F(leftThigh).pos.y = (centreY = F(pelvis).pos.y + F(pelvis).at.y) + (offsetY *= t);
    F(leftThigh).pos.z = (centreZ = F(pelvis).pos.z + F(pelvis).at.z) + (offsetZ *= t);
    F(rightThigh).pos.x = centreX - offsetX;
    F(rightThigh).pos.y = centreY - offsetY;
    F(rightThigh).pos.z = centreZ - offsetZ;
    Rider_OrthonormalizePart(&F(pelvis));
    J(leftAnkle).target.x = J(leftAnkle).vel.x * gHangVelocityKeep + J(leftAnkle).pos.x;
    J(leftAnkle).target.y = J(leftAnkle).vel.y * gHangVelocityKeep + J(leftAnkle).pos.y + 0.5f * gHangGravity;
    J(leftAnkle).target.z = J(leftAnkle).vel.z * gHangVelocityKeep + J(leftAnkle).pos.z;
    J(rightAnkle).target.x = J(rightAnkle).vel.x * gHangVelocityKeep + J(rightAnkle).pos.x;
    J(rightAnkle).target.y = J(rightAnkle).vel.y * gHangVelocityKeep + J(rightAnkle).pos.y + 0.5f * gHangGravity;
    J(rightAnkle).target.z = J(rightAnkle).vel.z * gHangVelocityKeep + J(rightAnkle).pos.z;
    x = F(leftThigh).pos.x - F(rightThigh).pos.x;
    y = F(leftThigh).pos.y - F(rightThigh).pos.y;
    z = F(leftThigh).pos.z - F(rightThigh).pos.z;
    t = 0.5f / sqrtf(x * x + y * y + z * z);
    J(leftAnkle).target.x += (x *= t);
    J(leftAnkle).target.y += (y *= t);
    J(leftAnkle).target.z += (z *= t);
    J(rightAnkle).target.x -= x;
    J(rightAnkle).target.y -= y;
    J(rightAnkle).target.z -= z;
    x = J(leftAnkle).target.x - F(leftThigh).pos.x;
    y = J(leftAnkle).target.y - F(leftThigh).pos.y;
    z = J(leftAnkle).target.z - F(leftThigh).pos.z;
    t = x * x + y * y + z * z;
    if (t > 34.124845 * 34.124845) {
        t = 34.124845 / sqrtf(t);
        x *= t;
        y *= t;
        z *= t;
    }
    F(leftFoot).pos.x = F(leftThigh).pos.x + x;
    F(leftFoot).pos.y = F(leftThigh).pos.y + y;
    F(leftFoot).pos.z = F(leftThigh).pos.z + z;
    x = J(rightAnkle).target.x - F(rightThigh).pos.x;
    y = J(rightAnkle).target.y - F(rightThigh).pos.y;
    z = J(rightAnkle).target.z - F(rightThigh).pos.z;
    t = x * x + y * y + z * z;
    if (t > 34.124845 * 34.124845) {
        t = 34.124845 / sqrtf(t);
        x *= t;
        y *= t;
        z *= t;
    }
    F(rightFoot).pos.x = F(rightThigh).pos.x + x;
    F(rightFoot).pos.y = F(rightThigh).pos.y + y;
    F(rightFoot).pos.z = F(rightThigh).pos.z + z;
    t = 0.1f / sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
    offsetX *= t;
    offsetY *= t;
    offsetZ *= t;
    Rider_SolveMiddleJoint(&F(leftShin).pos.x, &F(leftShin).pos.y, &F(leftShin).pos.z, F(leftThigh).pos.x, F(leftThigh).pos.y, F(leftThigh).pos.z,
                  F(leftFoot).pos.x, F(leftFoot).pos.y, F(leftFoot).pos.z, 298.01123f, 355.76913f, F(pelvis).up.x + offsetX, F(pelvis).up.y + offsetY, F(pelvis).up.z + offsetZ);
    Rider_SolveMiddleJoint(&F(rightShin).pos.x, &F(rightShin).pos.y, &F(rightShin).pos.z, F(rightThigh).pos.x, F(rightThigh).pos.y, F(rightThigh).pos.z,
                  F(rightFoot).pos.x, F(rightFoot).pos.y, F(rightFoot).pos.z, 298.01123f, 355.76913f, F(pelvis).up.x - offsetX, F(pelvis).up.y - offsetY, F(pelvis).up.z - offsetZ);
    F(leftFoot).at.x = F(leftThigh).at.x = F(leftShin).pos.x - F(leftThigh).pos.x;
    F(leftFoot).at.y = F(leftThigh).at.y = F(leftShin).pos.y - F(leftThigh).pos.y;
    F(leftFoot).at.z = F(leftThigh).at.z = F(leftShin).pos.z - F(leftThigh).pos.z;
    F(rightFoot).at.x = F(rightThigh).at.x = F(rightShin).pos.x - F(rightThigh).pos.x;
    F(rightFoot).at.y = F(rightThigh).at.y = F(rightShin).pos.y - F(rightThigh).pos.y;
    F(rightFoot).at.z = F(rightThigh).at.z = F(rightShin).pos.z - F(rightThigh).pos.z;
    F(leftShin).at.x = F(leftFoot).pos.x - F(leftShin).pos.x;
    F(leftShin).at.y = F(leftFoot).pos.y - F(leftShin).pos.y;
    F(leftShin).at.z = F(leftFoot).pos.z - F(leftShin).pos.z;
    F(rightShin).at.x = F(rightFoot).pos.x - F(rightShin).pos.x;
    F(rightShin).at.y = F(rightFoot).pos.y - F(rightShin).pos.y;
    F(rightShin).at.z = F(rightFoot).pos.z - F(rightShin).pos.z;
    F(leftFoot).up.x = F(leftThigh).up.x = F(leftShin).up.x = F(leftShin).pos.x - 0.5 * (F(leftThigh).pos.x + F(leftFoot).pos.x);
    F(leftFoot).up.y = F(leftThigh).up.y = F(leftShin).up.y = F(leftShin).pos.y - 0.5 * (F(leftThigh).pos.y + F(leftFoot).pos.y);
    F(leftFoot).up.z = F(leftThigh).up.z = F(leftShin).up.z = F(leftShin).pos.z - 0.5 * (F(leftThigh).pos.z + F(leftFoot).pos.z);
    F(rightFoot).up.x = F(rightThigh).up.x = F(rightShin).up.x = F(rightShin).pos.x - 0.5 * (F(rightThigh).pos.x + F(rightFoot).pos.x);
    F(rightFoot).up.y = F(rightThigh).up.y = F(rightShin).up.y = F(rightShin).pos.y - 0.5 * (F(rightThigh).pos.y + F(rightFoot).pos.y);
    F(rightFoot).up.z = F(rightThigh).up.z = F(rightShin).up.z = F(rightShin).pos.z - 0.5 * (F(rightThigh).pos.z + F(rightFoot).pos.z);
    Rider_OrthonormalizePart(&F(leftThigh));
    Rider_OrthonormalizePart(&F(rightThigh));
    Rider_OrthonormalizePart(&F(leftShin));
    Rider_OrthonormalizePart(&F(rightShin));
    Rider_OrthonormalizePart(&F(leftFoot));
    Rider_OrthonormalizePart(&F(rightFoot));
}

/* the pose of one animation frame. Returns the next frame, -1 after the last, 0 for poses without frames. */
s32 Rider_BuildPose(s32 craftId, Frame *pose, s32 animId, s32 frame) {
    switch (animId) {
    case ANIM_RIDE:
        if (gCrafts[craftId].ridesDolphin == 0) {
            Rider_PoseRiding(craftId, pose);
        } else {
            Rider_PoseOnDolphin(craftId, pose);
        }
        return 0;
    case ANIM_HANG_ON:
        Rider_PoseHanging(craftId, pose);
        return 0;
    case ANIM_THROWN:
        Rider_PoseThrown(craftId, pose);
        return 0;
    case ANIM_CLIMB_ON:
        return Rider_PoseFromAnimLevel(craftId, pose, animId, frame);
    case ANIM_IDLE:
        return Rider_PoseIdle(craftId, pose, animId, frame, 1, 1);
    case ANIM_WAIT_FOR_START:
        return Rider_PoseOnBars(craftId, pose, ANIM_CLIMB_ON, frame, 1, 1);
    case ANIM_HANDSTAND:
        return Rider_PoseHandstand(craftId, pose, animId, frame);
    case ANIM_LEFT_FIST_UP:
    case ANIM_HAND_AT_HIP:
        return Rider_PoseOnBars(craftId, pose, animId, frame, 0, 1);
    case ANIM_BOTH_ARMS_UP:
    case ANIM_SHAKE_HEAD:
    case ANIM_RECORD_POSE:
        return Rider_PoseOnBars(craftId, pose, animId, frame, 0, 0);
    case ANIM_DIVE:
        if (gCrafts[craftId].ridesDolphin == 0) {
            Rider_PoseFromAnim(craftId, pose, ANIM_RIDING_KEYS, 4);
        } else {
            Rider_PoseFromAnim(craftId, pose, ANIM_RIDING_KEYS, 8);
        }
        return 0;
    case ANIM_RIDE_BACKWARDS:
        return Rider_PoseBackwards(craftId, pose, animId, frame);
    case ANIM_STAND:
        return Rider_PoseStand(craftId, pose, animId, frame);
    case ANIM_PODIUM_1:
    case ANIM_PODIUM_2:
    case ANIM_PODIUM_3:
    case ANIM_PODIUM_4:
        return Rider_PoseFromStreamedAnim(craftId, pose, animId, frame);
    default:
        return Rider_PoseFromAnim(craftId, pose, animId, frame);
    }
}

/* where a pose wants the 25 joints to be */
void Rider_PoseToJointTargets(Frame *pose, Joint *joints) {
    joints[JOINT_GAZE].target.x = 25.0f * pose[PART_HEAD].at.x + pose[PART_HEAD].pos.x;
    joints[JOINT_GAZE].target.y = 25.0f * pose[PART_HEAD].at.y + pose[PART_HEAD].pos.y;
    joints[JOINT_GAZE].target.z = 25.0f * pose[PART_HEAD].at.z + pose[PART_HEAD].pos.z;
    joints[JOINT_HEAD].target.x = pose[PART_HEAD].pos.x;
    joints[JOINT_HEAD].target.y = pose[PART_HEAD].pos.y;
    joints[JOINT_HEAD].target.z = pose[PART_HEAD].pos.z;
    joints[JOINT_PELVIS].target.x = pose[PART_PELVIS].pos.x;
    joints[JOINT_PELVIS].target.y = pose[PART_PELVIS].pos.y;
    joints[JOINT_PELVIS].target.z = pose[PART_PELVIS].pos.z;
    joints[JOINT_LEFT_SHOULDER].target.x = pose[PART_LEFT_UPPER_ARM].pos.x;
    joints[JOINT_LEFT_SHOULDER].target.y = pose[PART_LEFT_UPPER_ARM].pos.y;
    joints[JOINT_LEFT_SHOULDER].target.z = pose[PART_LEFT_UPPER_ARM].pos.z;
    joints[JOINT_LEFT_ELBOW].target.x = pose[PART_LEFT_FOREARM].pos.x;
    joints[JOINT_LEFT_ELBOW].target.y = pose[PART_LEFT_FOREARM].pos.y;
    joints[JOINT_LEFT_ELBOW].target.z = pose[PART_LEFT_FOREARM].pos.z;
    joints[JOINT_LEFT_HAND].target.x = pose[PART_LEFT_HAND].pos.x;
    joints[JOINT_LEFT_HAND].target.y = pose[PART_LEFT_HAND].pos.y;
    joints[JOINT_LEFT_HAND].target.z = pose[PART_LEFT_HAND].pos.z;
    joints[JOINT_LEFT_FINGERS].target.x = 3.5 * pose[PART_LEFT_HAND].at.x + pose[PART_LEFT_HAND].pos.x;
    joints[JOINT_LEFT_FINGERS].target.y = 3.5 * pose[PART_LEFT_HAND].at.y + pose[PART_LEFT_HAND].pos.y;
    joints[JOINT_LEFT_FINGERS].target.z = 3.5 * pose[PART_LEFT_HAND].at.z + pose[PART_LEFT_HAND].pos.z;
    joints[JOINT_LEFT_HIP].target.x = pose[PART_LEFT_THIGH].pos.x;
    joints[JOINT_LEFT_HIP].target.y = pose[PART_LEFT_THIGH].pos.y;
    joints[JOINT_LEFT_HIP].target.z = pose[PART_LEFT_THIGH].pos.z;
    joints[JOINT_LEFT_KNEE].target.x = pose[PART_LEFT_SHIN].pos.x;
    joints[JOINT_LEFT_KNEE].target.y = pose[PART_LEFT_SHIN].pos.y;
    joints[JOINT_LEFT_KNEE].target.z = pose[PART_LEFT_SHIN].pos.z;
    joints[JOINT_LEFT_ANKLE].target.x = pose[PART_LEFT_FOOT].pos.x;
    joints[JOINT_LEFT_ANKLE].target.y = pose[PART_LEFT_FOOT].pos.y;
    joints[JOINT_LEFT_ANKLE].target.z = pose[PART_LEFT_FOOT].pos.z;
    joints[JOINT_LEFT_TOE].target.x = 10.0f * pose[PART_LEFT_FOOT].at.x + pose[PART_LEFT_FOOT].pos.x;
    joints[JOINT_LEFT_TOE].target.y = 10.0f * pose[PART_LEFT_FOOT].at.y + pose[PART_LEFT_FOOT].pos.y;
    joints[JOINT_LEFT_TOE].target.z = 10.0f * pose[PART_LEFT_FOOT].at.z + pose[PART_LEFT_FOOT].pos.z;
    joints[JOINT_RIGHT_SHOULDER].target.x = pose[PART_RIGHT_UPPER_ARM].pos.x;
    joints[JOINT_RIGHT_SHOULDER].target.y = pose[PART_RIGHT_UPPER_ARM].pos.y;
    joints[JOINT_RIGHT_SHOULDER].target.z = pose[PART_RIGHT_UPPER_ARM].pos.z;
    joints[JOINT_RIGHT_ELBOW].target.x = pose[PART_RIGHT_FOREARM].pos.x;
    joints[JOINT_RIGHT_ELBOW].target.y = pose[PART_RIGHT_FOREARM].pos.y;
    joints[JOINT_RIGHT_ELBOW].target.z = pose[PART_RIGHT_FOREARM].pos.z;
    joints[JOINT_RIGHT_HAND].target.x = pose[PART_RIGHT_HAND].pos.x;
    joints[JOINT_RIGHT_HAND].target.y = pose[PART_RIGHT_HAND].pos.y;
    joints[JOINT_RIGHT_HAND].target.z = pose[PART_RIGHT_HAND].pos.z;
    joints[JOINT_RIGHT_FINGERS].target.x = 3.5 * pose[PART_RIGHT_HAND].at.x + pose[PART_RIGHT_HAND].pos.x;
    joints[JOINT_RIGHT_FINGERS].target.y = 3.5 * pose[PART_RIGHT_HAND].at.y + pose[PART_RIGHT_HAND].pos.y;
    joints[JOINT_RIGHT_FINGERS].target.z = 3.5 * pose[PART_RIGHT_HAND].at.z + pose[PART_RIGHT_HAND].pos.z;
    joints[JOINT_RIGHT_HIP].target.x = pose[PART_RIGHT_THIGH].pos.x;
    joints[JOINT_RIGHT_HIP].target.y = pose[PART_RIGHT_THIGH].pos.y;
    joints[JOINT_RIGHT_HIP].target.z = pose[PART_RIGHT_THIGH].pos.z;
    joints[JOINT_RIGHT_KNEE].target.x = pose[PART_RIGHT_SHIN].pos.x;
    joints[JOINT_RIGHT_KNEE].target.y = pose[PART_RIGHT_SHIN].pos.y;
    joints[JOINT_RIGHT_KNEE].target.z = pose[PART_RIGHT_SHIN].pos.z;
    joints[JOINT_RIGHT_ANKLE].target.x = pose[PART_RIGHT_FOOT].pos.x;
    joints[JOINT_RIGHT_ANKLE].target.y = pose[PART_RIGHT_FOOT].pos.y;
    joints[JOINT_RIGHT_ANKLE].target.z = pose[PART_RIGHT_FOOT].pos.z;
    joints[JOINT_RIGHT_TOE].target.x = 10.0f * pose[PART_RIGHT_FOOT].at.x + pose[PART_RIGHT_FOOT].pos.x;
    joints[JOINT_RIGHT_TOE].target.y = 10.0f * pose[PART_RIGHT_FOOT].at.y + pose[PART_RIGHT_FOOT].pos.y;
    joints[JOINT_RIGHT_TOE].target.z = 10.0f * pose[PART_RIGHT_FOOT].at.z + pose[PART_RIGHT_FOOT].pos.z;
    joints[JOINT_CRAFT].target.x = pose[PART_CRAFT].pos.x;
    joints[JOINT_CRAFT].target.y = pose[PART_CRAFT].pos.y;
    joints[JOINT_CRAFT].target.z = pose[PART_CRAFT].pos.z;
    joints[JOINT_BOW].target.x = 10.0f * pose[PART_CRAFT].at.x + pose[PART_CRAFT].pos.x;
    joints[JOINT_BOW].target.y = 10.0f * pose[PART_CRAFT].at.y + pose[PART_CRAFT].pos.y;
    joints[JOINT_BOW].target.z = 10.0f * pose[PART_CRAFT].at.z + pose[PART_CRAFT].pos.z;
    joints[JOINT_COLUMN].target.x = pose[PART_COLUMN].pos.x;
    joints[JOINT_COLUMN].target.y = pose[PART_COLUMN].pos.y;
    joints[JOINT_COLUMN].target.z = pose[PART_COLUMN].pos.z;
    joints[JOINT_HANDLEBARS].target.x = pose[PART_HANDLEBARS].pos.x;
    joints[JOINT_HANDLEBARS].target.y = pose[PART_HANDLEBARS].pos.y;
    joints[JOINT_HANDLEBARS].target.z = pose[PART_HANDLEBARS].pos.z;
    joints[JOINT_LEFT_GRIP].target.x = 10.135 * pose[PART_HANDLEBARS].at.x + (1.867542 * pose[PART_COLUMN].at.x + pose[PART_HANDLEBARS].pos.x);
    joints[JOINT_LEFT_GRIP].target.y = 10.135 * pose[PART_HANDLEBARS].at.y + (1.867542 * pose[PART_COLUMN].at.y + pose[PART_HANDLEBARS].pos.y);
    joints[JOINT_LEFT_GRIP].target.z = 10.135 * pose[PART_HANDLEBARS].at.z + (1.867542 * pose[PART_COLUMN].at.z + pose[PART_HANDLEBARS].pos.z);
    joints[JOINT_RIGHT_GRIP].target.x = -(10.135 * pose[PART_HANDLEBARS].at.x) + (1.867542 * pose[PART_COLUMN].at.x + pose[PART_HANDLEBARS].pos.x);
    joints[JOINT_RIGHT_GRIP].target.y = -(10.135 * pose[PART_HANDLEBARS].at.y) + (1.867542 * pose[PART_COLUMN].at.y + pose[PART_HANDLEBARS].pos.y);
    joints[JOINT_RIGHT_GRIP].target.z = -(10.135 * pose[PART_HANDLEBARS].at.z) + (1.867542 * pose[PART_COLUMN].at.z + pose[PART_HANDLEBARS].pos.z);
}

/* put the joints there at once */
void Rider_PoseToJointPositions(Frame *pose, Joint *joints) {
    joints[JOINT_GAZE].pos.x = 25.0f * pose[PART_HEAD].at.x + pose[PART_HEAD].pos.x;
    joints[JOINT_GAZE].pos.y = 25.0f * pose[PART_HEAD].at.y + pose[PART_HEAD].pos.y;
    joints[JOINT_GAZE].pos.z = 25.0f * pose[PART_HEAD].at.z + pose[PART_HEAD].pos.z;
    joints[JOINT_HEAD].pos.x = pose[PART_HEAD].pos.x;
    joints[JOINT_HEAD].pos.y = pose[PART_HEAD].pos.y;
    joints[JOINT_HEAD].pos.z = pose[PART_HEAD].pos.z;
    joints[JOINT_PELVIS].pos.x = pose[PART_PELVIS].pos.x;
    joints[JOINT_PELVIS].pos.y = pose[PART_PELVIS].pos.y;
    joints[JOINT_PELVIS].pos.z = pose[PART_PELVIS].pos.z;
    joints[JOINT_LEFT_SHOULDER].pos.x = pose[PART_LEFT_UPPER_ARM].pos.x;
    joints[JOINT_LEFT_SHOULDER].pos.y = pose[PART_LEFT_UPPER_ARM].pos.y;
    joints[JOINT_LEFT_SHOULDER].pos.z = pose[PART_LEFT_UPPER_ARM].pos.z;
    joints[JOINT_LEFT_ELBOW].pos.x = pose[PART_LEFT_FOREARM].pos.x;
    joints[JOINT_LEFT_ELBOW].pos.y = pose[PART_LEFT_FOREARM].pos.y;
    joints[JOINT_LEFT_ELBOW].pos.z = pose[PART_LEFT_FOREARM].pos.z;
    joints[JOINT_LEFT_HAND].pos.x = pose[PART_LEFT_HAND].pos.x;
    joints[JOINT_LEFT_HAND].pos.y = pose[PART_LEFT_HAND].pos.y;
    joints[JOINT_LEFT_HAND].pos.z = pose[PART_LEFT_HAND].pos.z;
    joints[JOINT_LEFT_FINGERS].pos.x = 3.5 * pose[PART_LEFT_HAND].at.x + pose[PART_LEFT_HAND].pos.x;
    joints[JOINT_LEFT_FINGERS].pos.y = 3.5 * pose[PART_LEFT_HAND].at.y + pose[PART_LEFT_HAND].pos.y;
    joints[JOINT_LEFT_FINGERS].pos.z = 3.5 * pose[PART_LEFT_HAND].at.z + pose[PART_LEFT_HAND].pos.z;
    joints[JOINT_LEFT_HIP].pos.x = pose[PART_LEFT_THIGH].pos.x;
    joints[JOINT_LEFT_HIP].pos.y = pose[PART_LEFT_THIGH].pos.y;
    joints[JOINT_LEFT_HIP].pos.z = pose[PART_LEFT_THIGH].pos.z;
    joints[JOINT_LEFT_KNEE].pos.x = pose[PART_LEFT_SHIN].pos.x;
    joints[JOINT_LEFT_KNEE].pos.y = pose[PART_LEFT_SHIN].pos.y;
    joints[JOINT_LEFT_KNEE].pos.z = pose[PART_LEFT_SHIN].pos.z;
    joints[JOINT_LEFT_ANKLE].pos.x = pose[PART_LEFT_FOOT].pos.x;
    joints[JOINT_LEFT_ANKLE].pos.y = pose[PART_LEFT_FOOT].pos.y;
    joints[JOINT_LEFT_ANKLE].pos.z = pose[PART_LEFT_FOOT].pos.z;
    joints[JOINT_LEFT_TOE].pos.x = 10.0f * pose[PART_LEFT_FOOT].at.x + pose[PART_LEFT_FOOT].pos.x;
    joints[JOINT_LEFT_TOE].pos.y = 10.0f * pose[PART_LEFT_FOOT].at.y + pose[PART_LEFT_FOOT].pos.y;
    joints[JOINT_LEFT_TOE].pos.z = 10.0f * pose[PART_LEFT_FOOT].at.z + pose[PART_LEFT_FOOT].pos.z;
    joints[JOINT_RIGHT_SHOULDER].pos.x = pose[PART_RIGHT_UPPER_ARM].pos.x;
    joints[JOINT_RIGHT_SHOULDER].pos.y = pose[PART_RIGHT_UPPER_ARM].pos.y;
    joints[JOINT_RIGHT_SHOULDER].pos.z = pose[PART_RIGHT_UPPER_ARM].pos.z;
    joints[JOINT_RIGHT_ELBOW].pos.x = pose[PART_RIGHT_FOREARM].pos.x;
    joints[JOINT_RIGHT_ELBOW].pos.y = pose[PART_RIGHT_FOREARM].pos.y;
    joints[JOINT_RIGHT_ELBOW].pos.z = pose[PART_RIGHT_FOREARM].pos.z;
    joints[JOINT_RIGHT_HAND].pos.x = pose[PART_RIGHT_HAND].pos.x;
    joints[JOINT_RIGHT_HAND].pos.y = pose[PART_RIGHT_HAND].pos.y;
    joints[JOINT_RIGHT_HAND].pos.z = pose[PART_RIGHT_HAND].pos.z;
    joints[JOINT_RIGHT_FINGERS].pos.x = 3.5 * pose[PART_RIGHT_HAND].at.x + pose[PART_RIGHT_HAND].pos.x;
    joints[JOINT_RIGHT_FINGERS].pos.y = 3.5 * pose[PART_RIGHT_HAND].at.y + pose[PART_RIGHT_HAND].pos.y;
    joints[JOINT_RIGHT_FINGERS].pos.z = 3.5 * pose[PART_RIGHT_HAND].at.z + pose[PART_RIGHT_HAND].pos.z;
    joints[JOINT_RIGHT_HIP].pos.x = pose[PART_RIGHT_THIGH].pos.x;
    joints[JOINT_RIGHT_HIP].pos.y = pose[PART_RIGHT_THIGH].pos.y;
    joints[JOINT_RIGHT_HIP].pos.z = pose[PART_RIGHT_THIGH].pos.z;
    joints[JOINT_RIGHT_KNEE].pos.x = pose[PART_RIGHT_SHIN].pos.x;
    joints[JOINT_RIGHT_KNEE].pos.y = pose[PART_RIGHT_SHIN].pos.y;
    joints[JOINT_RIGHT_KNEE].pos.z = pose[PART_RIGHT_SHIN].pos.z;
    joints[JOINT_RIGHT_ANKLE].pos.x = pose[PART_RIGHT_FOOT].pos.x;
    joints[JOINT_RIGHT_ANKLE].pos.y = pose[PART_RIGHT_FOOT].pos.y;
    joints[JOINT_RIGHT_ANKLE].pos.z = pose[PART_RIGHT_FOOT].pos.z;
    joints[JOINT_RIGHT_TOE].pos.x = 10.0f * pose[PART_RIGHT_FOOT].at.x + pose[PART_RIGHT_FOOT].pos.x;
    joints[JOINT_RIGHT_TOE].pos.y = 10.0f * pose[PART_RIGHT_FOOT].at.y + pose[PART_RIGHT_FOOT].pos.y;
    joints[JOINT_RIGHT_TOE].pos.z = 10.0f * pose[PART_RIGHT_FOOT].at.z + pose[PART_RIGHT_FOOT].pos.z;
    joints[JOINT_CRAFT].pos.x = pose[PART_CRAFT].pos.x;
    joints[JOINT_CRAFT].pos.y = pose[PART_CRAFT].pos.y;
    joints[JOINT_CRAFT].pos.z = pose[PART_CRAFT].pos.z;
    joints[JOINT_BOW].pos.x = 10.0f * pose[PART_CRAFT].at.x + pose[PART_CRAFT].pos.x;
    joints[JOINT_BOW].pos.y = 10.0f * pose[PART_CRAFT].at.y + pose[PART_CRAFT].pos.y;
    joints[JOINT_BOW].pos.z = 10.0f * pose[PART_CRAFT].at.z + pose[PART_CRAFT].pos.z;
    joints[JOINT_COLUMN].pos.x = pose[PART_COLUMN].pos.x;
    joints[JOINT_COLUMN].pos.y = pose[PART_COLUMN].pos.y;
    joints[JOINT_COLUMN].pos.z = pose[PART_COLUMN].pos.z;
    joints[JOINT_HANDLEBARS].pos.x = pose[PART_HANDLEBARS].pos.x;
    joints[JOINT_HANDLEBARS].pos.y = pose[PART_HANDLEBARS].pos.y;
    joints[JOINT_HANDLEBARS].pos.z = pose[PART_HANDLEBARS].pos.z;
    joints[JOINT_LEFT_GRIP].pos.x = 10.135 * pose[PART_HANDLEBARS].at.x + (1.867542 * pose[PART_COLUMN].at.x + pose[PART_HANDLEBARS].pos.x);
    joints[JOINT_LEFT_GRIP].pos.y = 10.135 * pose[PART_HANDLEBARS].at.y + (1.867542 * pose[PART_COLUMN].at.y + pose[PART_HANDLEBARS].pos.y);
    joints[JOINT_LEFT_GRIP].pos.z = 10.135 * pose[PART_HANDLEBARS].at.z + (1.867542 * pose[PART_COLUMN].at.z + pose[PART_HANDLEBARS].pos.z);
    joints[JOINT_RIGHT_GRIP].pos.x = -(10.135 * pose[PART_HANDLEBARS].at.x) + (1.867542 * pose[PART_COLUMN].at.x + pose[PART_HANDLEBARS].pos.x);
    joints[JOINT_RIGHT_GRIP].pos.y = -(10.135 * pose[PART_HANDLEBARS].at.y) + (1.867542 * pose[PART_COLUMN].at.y + pose[PART_HANDLEBARS].pos.y);
    joints[JOINT_RIGHT_GRIP].pos.z = -(10.135 * pose[PART_HANDLEBARS].at.z) + (1.867542 * pose[PART_COLUMN].at.z + pose[PART_HANDLEBARS].pos.z);
}

/* a part as a fixed-point matrix at a tenth of the size; mirrored for the right limbs, which use the left models */
void Rider_PartToMtx(Frame *part, Mtx *mtx, s32 mirrored) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;
    s32 a;
    s32 b;
    s32 c;

    a = part->at.x * 6553.6f;
    b = part->at.y * 6553.6f;
    c = part->at.z * 6553.6f;
    mtx->m[1][0] = (a & 0xFFFF0000) | ((u32) b >> 16);
    mtx->m[1][1] = c & 0xFFFF0000;
    mtx->m[3][0] = (a << 16) | (b & 0xFFFF);
    mtx->m[3][1] = c << 16;
    x = part->up.y * part->at.z - part->up.z * part->at.y;
    y = part->up.z * part->at.x - part->up.x * part->at.z;
    z = part->up.x * part->at.y - part->up.y * part->at.x;
    len = x * x + y * y + z * z;
    if (len != 0.0f) {
        if (mirrored != 0) {
            len = -6553.6f / sqrtf(len);
        } else {
            len = 6553.6f / sqrtf(len);
        }
        a = x * len;
        b = y * len;
        c = z * len;
        mtx->m[0][0] = (a & 0xFFFF0000) | ((u32) b >> 16);
        mtx->m[0][1] = c & 0xFFFF0000;
        mtx->m[2][0] = (a << 16) | (b & 0xFFFF);
        mtx->m[2][1] = c << 16;
        a = part->up.x * 6553.6f;
        b = part->up.y * 6553.6f;
        c = part->up.z * 6553.6f;
        mtx->m[0][2] = (a & 0xFFFF0000) | ((u32) b >> 16);
        mtx->m[0][3] = c & 0xFFFF0000;
        mtx->m[2][2] = (a << 16) | (b & 0xFFFF);
        mtx->m[2][3] = c << 16;
        a = part->pos.x * 65536.0f;
        b = part->pos.y * 65536.0f;
        c = part->pos.z * 65536.0f;
        mtx->m[1][2] = (a & 0xFFFF0000) | ((u32) b >> 16);
        mtx->m[1][3] = (c & 0xFFFF0000) | 1;
        mtx->m[3][2] = (a << 16) | (b & 0xFFFF);
        mtx->m[3][3] = c << 16;
    }
}

/* the matrices of all parts, in the order of the models */
void Rider_WriteMatrices(s32 craftId, Frame *pose) {
    Rider_PartToMtx(&pose[PART_CRAFT], &gGfxPool->bodyPartMtx[MTX_CRAFT][craftId], 0);
    Rider_PartToMtx(&pose[PART_COLUMN], &gGfxPool->bodyPartMtx[MTX_COLUMN][craftId], 0);
    Rider_PartToMtx(&pose[PART_HANDLEBARS], &gGfxPool->bodyPartMtx[MTX_HANDLEBARS][craftId], 0);
    Rider_PartToMtx(&pose[PART_HEAD], &gGfxPool->bodyPartMtx[MTX_HEAD][craftId], 0);
    Rider_PartToMtx(&pose[PART_TORSO], &gGfxPool->bodyPartMtx[MTX_TORSO][craftId], 0);
    Rider_PartToMtx(&pose[PART_PELVIS], &gGfxPool->bodyPartMtx[MTX_PELVIS][craftId], 0);
    Rider_PartToMtx(&pose[PART_LEFT_UPPER_ARM], &gGfxPool->bodyPartMtx[MTX_LEFT_UPPER_ARM][craftId], 0);
    Rider_PartToMtx(&pose[PART_RIGHT_UPPER_ARM], &gGfxPool->bodyPartMtx[MTX_RIGHT_UPPER_ARM][craftId], 1);
    Rider_PartToMtx(&pose[PART_LEFT_FOREARM], &gGfxPool->bodyPartMtx[MTX_LEFT_FOREARM][craftId], 0);
    Rider_PartToMtx(&pose[PART_RIGHT_FOREARM], &gGfxPool->bodyPartMtx[MTX_RIGHT_FOREARM][craftId], 1);
    Rider_PartToMtx(&pose[PART_LEFT_HAND], &gGfxPool->bodyPartMtx[MTX_LEFT_HAND][craftId], 0);
    Rider_PartToMtx(&pose[PART_RIGHT_HAND], &gGfxPool->bodyPartMtx[MTX_RIGHT_HAND][craftId], 1);
    Rider_PartToMtx(&pose[PART_LEFT_THIGH], &gGfxPool->bodyPartMtx[MTX_LEFT_THIGH][craftId], 0);
    Rider_PartToMtx(&pose[PART_RIGHT_THIGH], &gGfxPool->bodyPartMtx[MTX_RIGHT_THIGH][craftId], 1);
    Rider_PartToMtx(&pose[PART_LEFT_SHIN], &gGfxPool->bodyPartMtx[MTX_LEFT_SHIN][craftId], 0);
    Rider_PartToMtx(&pose[PART_RIGHT_SHIN], &gGfxPool->bodyPartMtx[MTX_RIGHT_SHIN][craftId], 1);
    Rider_PartToMtx(&pose[PART_LEFT_FOOT], &gGfxPool->bodyPartMtx[MTX_LEFT_FOOT][craftId], 0);
    Rider_PartToMtx(&pose[PART_RIGHT_FOOT], &gGfxPool->bodyPartMtx[MTX_RIGHT_FOOT][craftId], 1);
}

/* whether there is ground or a box between a point and 50 units under the water level, tried every 16 units */
s32 Craft_IsGroundBelow(f32 x, f32 y, f32 z) {
    f32 bottom;
    f32 normalX;
    f32 normalY;
    f32 normalZ;

    bottom = gWaterLevel - 0x32;
    for (y -= 10.0f; y > bottom; y -= 16.0f) {
        if (Collision_TestTriangles(x, y, z, &normalX, &normalY, &normalZ) != 0.0f) {
            return 1;
        }
        if (Collision_TestBoxes(x, y, z, &normalX, &normalY, &normalZ) != 0.0f) {
            return 1;
        }
    }
    return 0;
}

/* one frame of the rider: lean and crouch from the movement of the craft, the pose for the result of the race,
   being thrown off, hanging on, swimming and climbing back, starting a stunt, the frames of the animation, then the
   joints with their springs and links, and from them the pose that is drawn */
void Rider_Update(s32 craftId) {
    Craft *craft;
    Joint *joint;
    Link *link;
    Joint *other;
    s32 n;
    f32 t;
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 *saved;
    Particle *point;
    Frame *pose;
    s16 *loops;

    craft = &gCrafts[craftId];
    if (gRiderControl == 0) {
        Rider_WriteMatrices(craftId, craft->poses[craft->curPose]);
        return;
    }
    n = craft->prevPose;
    craft->prevPose = craft->curPose;
    craft->curPose = craft->blendPose;
    craft->blendPose = n;
    craft->lean = craft->leanGain * (craft->sideX * craft->seatVelX + craft->sideY * craft->seatVelY + craft->sideZ * craft->seatVelZ);
    if (craft->lean < -1.0f) {
        craft->lean = -1.0f;
    } else if (craft->lean > 1.0f) {
        craft->lean = 1.0f;
    }
    t = craft->pelvisRest + gPelvisHeightGain * (craft->upX * craft->seatAccelX + craft->upY * craft->seatAccelY + craft->upZ * craft->seatAccelZ);
    u = t - craft->smoothPelvisHeight;
    if (u < 0.0f) {
        craft->smoothPelvisHeight += u * gPelvisDropRate;
    } else {
        craft->smoothPelvisHeight += u * gPelvisRiseRate;
    }
    if (craft->smoothPelvisHeight < 10.0f) {
        craft->smoothPelvisHeight = 10.0f;
    }
    craft->pelvisHeightRatio = craft->smoothPelvisHeight / craft->pelvisRest;
    t = (craft->forwardX * craft->seatAccelX + craft->forwardY * craft->seatAccelY + craft->forwardZ * craft->seatAccelZ) * gPelvisForwardGain + -27.300001;
    u = t - craft->smoothPelvisForward;
    craft->smoothPelvisForward += u * gPelvisForwardRate + craft->pad.y / gPelvisStickDivisor;
    craft->pelvisForwardRatio = craft->smoothPelvisForward / -27.300001;
    if (craft->resultAnim < 0) {
        if (gRaceRiders[craftId].finished != 0) {
            if (gGameMode == 0) {
                if (gTimeRecordRank == 1) {
                    craft->resultAnim = ANIM_RECORD_POSE;
                } else {
                    craft->resultAnim = ANIM_HAND_AT_HIP;
                }
            } else if (gGameMode == 11) {
                if (gStuntRecordRank == 0) {
                    craft->resultAnim = ANIM_HAND_AT_HIP;
                } else if (gStuntRecordRank == 1) {
                    craft->resultAnim = ANIM_BOTH_ARMS_UP;
                } else {
                    craft->resultAnim = ANIM_LEFT_FIST_UP;
                }
            } else if (gPlayers == 1) {
                if (gRiderAdvances[craftId] == 0) {
                    craft->resultAnim = ANIM_SHAKE_HEAD;
                } else {
                    craft->resultAnim = gResultAnims[gRaceRiders[craftId].racePosition];
                    if (craft->resultAnim == ANIM_SHAKE_HEAD) {
                        craft->resultAnim = ANIM_HAND_AT_HIP;
                    }
                }
            } else if (gRaceRiders[gPlayer1Craft].finished != 0 && gRaceRiders[gPlayer2Craft].finished != 0 && gRaceRiders[gPlayer1Craft].raceTime == gRaceRiders[gPlayer2Craft].raceTime) {
                gCrafts[gPlayer1Craft].resultAnim = gCrafts[gPlayer2Craft].resultAnim = ANIM_HAND_AT_HIP;
            } else {
                gCrafts[gPlayer1Craft].resultAnim = gResultAnims2P[gRaceRiders[gPlayer1Craft].racePosition];
                gCrafts[gPlayer2Craft].resultAnim = gResultAnims2P[gRaceRiders[gPlayer2Craft].racePosition];
            }
        } else if (gRaceRiders[craftId].retired != 0 && gRiderControl != 1) {
            if (gPlayers == 1) {
                if (Craft_IsGroundBelow(craft->hull[HULL_STERN_RIGHT].pos.x, craft->hull[HULL_STERN_RIGHT].pos.y, craft->hull[HULL_STERN_RIGHT].pos.z) != 0) {
                    craft->resultAnim = ANIM_SHAKE_HEAD;
                } else {
                    craft->resultAnim = ANIM_FALL_BACKWARDS;
                }
            } else if (gRaceRiders[gPlayer1Craft].retired != 0 && gRaceRiders[gPlayer2Craft].retired != 0) {
                gCrafts[gPlayer1Craft].resultAnim = gCrafts[gPlayer2Craft].resultAnim = ANIM_HAND_AT_HIP;
            } else if (craftId == gPlayer1Craft) {
                gCrafts[gPlayer1Craft].resultAnim = ANIM_SHAKE_HEAD;
                gCrafts[gPlayer2Craft].resultAnim = ANIM_BOTH_ARMS_UP;
            } else {
                gCrafts[gPlayer1Craft].resultAnim = ANIM_BOTH_ARMS_UP;
                gCrafts[gPlayer2Craft].resultAnim = ANIM_SHAKE_HEAD;
            }
        } else if (gForcedFinishGesture != 0) {
            craft->resultAnim = gResultAnims[gForcedFinishGesture - 1];
        }
    }
    n = craft->statsRider;
    if (craft->throwTimer != 0) {
        craft->throwTimer--;
        if (craft->throwTimer == 0) {
            Rider_StartAnim(craftId, ANIM_THROWN, 0, 1, 0);
            for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
                joint->vel.x *= 0.8f;
                joint->vel.z *= 0.8f;
                if (joint->vel.y < 0.0f && craft->upY > 0.6f) {
                    joint->vel.y = 0;
                }
            }
            craft->swimTime = craft->jumpWaveFrame = -1;
        }
    } else if (craft->fallTimer != 0) {
        craft->fallTimer--;
        if (craft->fallTimer == 0 || craft->airStunt != AIR_STUNT_NONE) {
            Rider_StartAnim(craftId, ANIM_HANG_ON, 0, 1, 1);
            for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
                joint->vel.x *= 0.8f;
                joint->vel.z *= 0.8f;
                if (joint->vel.y < 0.0f && craft->upY > 0.6f) {
                    joint->vel.y = 0;
                }
                joint->vel.x -= craft->forwardX;
                joint->vel.y -= craft->forwardY;
                joint->vel.z -= craft->forwardZ;
            }
            craft->swimTime = craft->jumpWaveFrame = -1;
            craft->fallTimer = craft->fallState = 0;
        } else if (craft->upY > gSlipTilt[n] * (1 - gTippingRecoverLimit) + gTippingRecoverLimit) {
            craft->fallTimer = 0;
            craft->fallState = 0;
        }
    } else if (((craft->frameSpeed > 22.222223f && gRaceRiders[craftId].finished == 0 && (craft->buoyThrowLimit < craft->buoyHit || craft->buoyThrowLimit < craft->objectHit || craft->postThrowLimit < craft->postHit || craft->wallThrowLimit < craft->wallHit || craft->groundThrowLimit < craft->groundHit || craft->boxThrowLimit < craft->boxHit)) || (craft->wetPoints > 0 && craft->wetPoints < 8 && craft->upY < gThrowTilt[n]) || craft->craftThrowLimit < craft->craftHit) && craft->anim != ANIM_CLIMB_ON && craft->anim != ANIM_THROWN) {
        craft->throwTimer = gThrowDelay;
        if (craft->crossKeepSaved == 0) {
            for (point = &craft->hull[HULL_REAR_TOP]; point >= craft->hull; point--) {
                point->crossKeep = 0.999f;
                u = (craft->hitNormal.x * point->vel.x + craft->hitNormal.y * point->vel.y + craft->hitNormal.z * point->vel.z) * -1.0f;
                point->vel.x = point->vel.x * 1.5f + u * craft->hitNormal.x;
                point->vel.y = point->vel.y * 1.5f + u * craft->hitNormal.y;
                point->vel.z = point->vel.z * 1.5f + u * craft->hitNormal.z;
            }
            craft->crossKeepSaved = 1;
        }
        if (craft->fallState == 0) {
            craft->fallState = 1;
        }
    } else if (craft->anim == ANIM_RIDE || craft->anim == ANIM_WAIT_FOR_START) {
        if (craft->resultAnim >= 0 && craft->resultDelay >= 0) {
            if (craft->resultDelay == 0) {
                Rider_StartAnim(craftId, craft->resultAnim, 1, 0.15f, 1);
            } else {
                craft->resultDelay--;
            }
        } else if (((craft->frameSpeed > 22.222223f && gRaceRiders[craftId].finished == 0 && (gSlipImpactFloat[n] < craft->objectHit || gSlipImpactPost[n] < craft->postHit || gSlipImpactWall[n] < craft->wallHit || gSlipImpactGround[n] < craft->groundHit || gSlipImpactBox[n] < craft->boxHit)) || gSlipImpactCraft[n] < craft->craftHit) && craft->anim != ANIM_CLIMB_ON && craft->anim != ANIM_HANG_ON) {
            craft->fallTimer = 1;
        } else if (((craft->frameSpeed > 22.222223f && gRaceRiders[craftId].finished == 0 && gSlipImpactFloat[n] < craft->buoyHit) || (craft->inWater != 0 && craft->upY < gSlipTilt[n])) && craft->anim != ANIM_CLIMB_ON && craft->anim != ANIM_HANG_ON) {
            craft->fallTimer = gFallDelay;
            if (craft->fallState == 0) {
                craft->fallState = 2;
            }
        } else if (craft->airStunt == AIR_STUNT_DIVE) {
            Rider_StartAnim(craftId, ANIM_DIVE, 0, 0.15f, 0);
        } else if ((!(craft->pad.held & BUTTON_THROTTLE) && craft->cont.stick_y >= 70 && (u32) (gFrameCounter - craft->lastPullFrame) < gStuntInputFrames && craft->stickMovedAside == 0) || craft->wantedStunt == STUNT_HANDSTAND) {
            craft->wantedStunt = STUNT_NONE;
            if (craft->ridesDolphin == 0 && gStartPhase == 3) {
                Rider_StartAnim(craftId, ANIM_HANDSTAND, 1, 0.15f, 1);
            }
        } else if (craft->rightQuarterTurns >= 4 || craft->wantedStunt == STUNT_RIDE_BACKWARDS) {
            craft->wantedStunt = STUNT_NONE;
            if (craft->ridesDolphin == 0 && gStartPhase == 3) {
                Rider_StartAnim(craftId, ANIM_RIDE_BACKWARDS, 1, 0.15f, 1);
            }
        } else if (craft->leftQuarterTurns >= 4 || craft->wantedStunt == STUNT_STAND) {
            craft->wantedStunt = STUNT_NONE;
            if (craft->ridesDolphin == 0 && gStartPhase == 3) {
                Rider_StartAnim(craftId, ANIM_STAND, 1, 0.15f, 1);
            }
        } else if (craft->anim == ANIM_RIDE && craft->ridesDolphin == 0 && craft->frameSpeed < 2.777778f && craft->upY > 0.95 && craft->pad.x < 12 && craft->pad.x > -12 && craft->pad.y < 12 && craft->pad.y > -12) {
            craft->idleFrames++;
            if (craft->idleFrames > gIdleDelay) {
                craft->idleKind = Math_Rand() & 3;
                if (craft->idleKind == 0 || craft->idleKind == 1) {
                    Rider_StartAnim(craftId, ANIM_IDLE, 0x1A, 1.0f, 1);
                } else {
                    Rider_StartAnim(craftId, ANIM_IDLE, 1, 1.0f, 1);
                }
            }
        }
    } else if (craft->anim == ANIM_HANG_ON) {
        if (craft->inWater != 0 || craft->groundHit != 0.0f || craft->boxHit != 0.0f) {
            craft->hangFrames++;
            if (craft->hangFrames > 40 || (craft->hangFrames > 10 && (craft->throttle == 0 || craft->frameSpeed < 11.111112f))) {
                if (craft->ridesDolphin == 0) {
                    craft->climbFromHanging = 1;
                    Rider_StartAnim(craftId, ANIM_CLIMB_ON, 0x39, 0.15f, 0);
                } else {
                    Rider_StartAnim(craftId, ANIM_RIDE, 0, 0.075f, 0);
                }
            }
        }
    } else if (craft->anim == ANIM_THROWN) {
        if (craft->swimTime < 0) {
            if (craft->joints[JOINT_PELVIS].pos.y < gWaterLevel) {
                craft->swimTime = 0;
            }
        } else {
            craft->swimTime += gSwimTimeStep;
            if (craft->swimTime >= 100 || (craft->swimTime >= gSwimTimeMin && craft->wetPoints >= 8 && craft->upY > 0.9f && craft->frameSpeed < 8.333334f)) {
                for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
                    joint->vel.x = joint->vel.y = joint->vel.z = 0.0f;
                }
                craft->climbFromHanging = 0;
                if (Rider_StartAnim(craftId, ANIM_CLIMB_ON, 0, 1.0f, 0) == 0) {
                    craft->swimTime = -1;
                }
                if (craft->fallState != 0) {
                    craft->fallState = 0;
                }
            }
        }
    } else if (craft->anim == ANIM_DIVE) {
        if (craft->airStunt == AIR_STUNT_NONE) {
            Rider_StartAnim(craftId, ANIM_RIDE, 0, 0.15f, 0);
            craft->jumpWaveFrame = -1;
        }
    } else if (craft->anim == ANIM_FALL_BACKWARDS && craft->animFrame == 0x1D) {
        Wake_StartSplash(craft->joints[JOINT_PELVIS].pos.x, craft->joints[JOINT_PELVIS].pos.y, craft->joints[JOINT_PELVIS].pos.z);
    }
    n = Rider_BuildPose(craftId, craft->poses[craft->curPose], craft->anim, craft->animFrame);
    if (craft->blend != 0.0f) {
        if (n >= 0) {
            craft->animFrame = n;
        }
        n = Rider_BuildPose(craftId, craft->poses[craft->blendPose], craft->nextAnim, craft->nextAnimFrame);
        if (craft->nextAnimHeld == 0 && n >= 0) {
            craft->nextAnimFrame = n;
        }
        Rider_BlendPose(craft->poses[craft->curPose], craft->blend, craft->poses[craft->curPose], craft->poses[craft->blendPose]);
        craft->blend += craft->blendStep;
        if (craft->blend >= 1.0f) {
            craft->blend = 0.0f;
            craft->anim = craft->nextAnim;
            craft->nextAnim = -1;
            craft->animFrame = craft->nextAnimFrame;
            Rider_SetJointModes(craftId, craft->anim);
        }
    } else if (n < 0) {
        if (craft->anim > ANIM_RIDING_KEYS && craft->anim < ANIM_CLIMB_ON) {
            craft->resultDelay = -1;
        }
        if (craft->anim == ANIM_FALL_BACKWARDS) {
            craft->climbFromHanging = 0;
            Rider_StartAnim(craftId, ANIM_CLIMB_ON, 0, 0.05f, 1);
        } else if (craft->anim >= ANIM_PODIUM_1 && craft->anim < ANIM_RIDE) {
            craft->animFrame = gPodiumLoops[craft->anim - ANIM_PODIUM_1][0] - 1;
        } else {
            Rider_StartAnim(craftId, ANIM_RIDE, 0, 0.15f, 0);
        }
    } else if (craft->anim == ANIM_WAIT_FOR_START) {
        if (gStartPhase == 2 || gStartPhase == 3) {
            craft->animFrame = n;
        }
    } else if (craft->anim == ANIM_CLIMB_ON) {
        if (n >= 0x4D) {
            Rider_StartAnim(craftId, ANIM_RIDE, 0, 0.15f, 0);
        } else if (n >= 0x38) {
            if (craft->crossKeepSaved != 0) {
                for (point = &craft->hull[HULL_REAR_TOP], saved = &craft->savedCrossKeep[11]; point >= craft->hull; point--, saved--) {
                    point->crossKeep = *saved;
                }
                craft->crossKeepSaved = 0;
            }
        }
        if (craft->climbFromHanging == 0) {
            if ((craft->pad.pressed | craft->pad.released) & BUTTON_THROTTLE) {
                craft->animFrame = n + 1;
            } else {
                craft->animFrame = n;
            }
        } else {
            craft->animFrame = n;
        }
    } else if (craft->anim == ANIM_IDLE) {
        if (craft->pad.held != 0 || craft->pad.x > 12 || craft->pad.x < -12 || craft->pad.y > 12 || craft->pad.y < -12) {
            Rider_StartAnim(craftId, ANIM_RIDE, 0, 0.15f, 0);
        }
        craft->animFrame = n;
    } else if (craft->anim == ANIM_STAND) {
        if (n == 0x17) {
            craft->animFrame = n;
            if (craftId == gPlayer1Craft && gRiderControl != 1) {
                Audio_PlayNiceAction();
            }
            for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
                joint->mode = JOINT_SPRUNG;
            }
            craft->barsSprung = 1;
            craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
            craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
            craft->joints[JOINT_LEFT_ANKLE].mode = craft->joints[JOINT_LEFT_TOE].mode = craft->joints[JOINT_RIGHT_ANKLE].mode = craft->joints[JOINT_RIGHT_TOE].mode = JOINT_FIXED;
        } else if (n == 0x18) {
            if (gRaceRiders[craftId].finished != 0 || gRaceRiders[craftId].retired != 0) {
                craft->animFrame = n;
            } else if (craft->cont.stick_y < 35) {
                craft->barsSprung = 0;
                for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
                    joint->mode = JOINT_FIXED;
                }
                if (craft->cont.stick_y < -35) {
                    craft->animFrame = 0x28;
                } else {
                    craft->animFrame = n;
                }
            }
        } else {
            craft->animFrame = n;
        }
    } else if (craft->anim == ANIM_RIDE_BACKWARDS) {
        if (n >= 0x54) {
            craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
            craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
        } else if (n >= 0x3C) {
            craft->joints[JOINT_LEFT_FINGERS].mode = craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_SPRUNG;
        } else if (n >= 0x17) {
            craft->joints[JOINT_LEFT_FINGERS].mode = JOINT_AT_RIGHT_GRIP;
            craft->joints[JOINT_RIGHT_FINGERS].mode = JOINT_AT_LEFT_GRIP;
        }
        if (n == 0x19) {
            if (craft->stickHeld & STICK_DOWN) {
                craft->animFrame = n;
            } else {
                craft->animFrame = 0x3E;
            }
            if (craftId == gPlayer1Craft && gRiderControl != 1) {
                Audio_PlayNiceAction();
            }
        } else if (n == 0x2E) {
            if (craft->cont.stick_y > -35 || gRaceRiders[craftId].finished != 0 || gRaceRiders[craftId].retired != 0) {
                craft->animFrame = n;
            }
        } else {
            craft->animFrame = n;
        }
    } else if (craft->anim == ANIM_HANDSTAND) {
        if (n == 0x1E) {
            craft->animFrame = n;
            if (craftId == gPlayer1Craft && gRiderControl != 1) {
                Audio_PlayNiceAction();
            }
        } else if (n == 0x1F) {
            if (craft->cont.stick_y < 35 || gRaceRiders[craftId].finished != 0 || gRaceRiders[craftId].retired != 0) {
                craft->animFrame = n;
            }
        } else {
            craft->animFrame = n;
        }
    } else if (craft->anim >= ANIM_PODIUM_1 && craft->anim < ANIM_RIDE) {
        craft->animFrame = n;
        loops = gPodiumLoops[craft->anim - ANIM_PODIUM_1];
        n = 1;
        while (loops[n] != 0) {
            if (craft->animFrame == loops[n + 1]) {
                craft->podiumLoops++;
                if (craft->podiumLoops == loops[n + 2]) {
                    craft->podiumLoops = 0;
                } else {
                    craft->animFrame = loops[n] - 1;
                }
                break;
            }
            n += 3;
        }
    } else {
        craft->animFrame = n;
    }
    Rider_PoseToJointTargets(craft->poses[craft->curPose], craft->joints);
    craft->joints[JOINT_CRAFT].pos = craft->joints[JOINT_CRAFT].target;
    craft->joints[JOINT_BOW].pos = craft->joints[JOINT_BOW].target;
    craft->joints[JOINT_COLUMN].pos = craft->joints[JOINT_COLUMN].target;
    if (1) {}
    switch (craft->barsSprung) {
        case 0:
            craft->joints[JOINT_HANDLEBARS].pos = craft->joints[JOINT_HANDLEBARS].target;
            craft->joints[JOINT_LEFT_GRIP].pos = craft->joints[JOINT_LEFT_GRIP].target;
            craft->joints[JOINT_RIGHT_GRIP].pos = craft->joints[JOINT_RIGHT_GRIP].target;
            break;
        case 1:
            dx = craft->joints[JOINT_HANDLEBARS].target.x - craft->joints[JOINT_HANDLEBARS].pos.x;
            dy = craft->joints[JOINT_HANDLEBARS].target.y - craft->joints[JOINT_HANDLEBARS].pos.y;
            dz = craft->joints[JOINT_HANDLEBARS].target.z - craft->joints[JOINT_HANDLEBARS].pos.z;
            t = craft->upX * craft->joints[JOINT_HANDLEBARS].vel.x + craft->upY * craft->joints[JOINT_HANDLEBARS].vel.y + craft->upZ * craft->joints[JOINT_HANDLEBARS].vel.z;
            if (t < 0.0f) {
                t *= gJointKeepDown;
            } else {
                t *= gJointKeepUp;
            }
            t += (craft->upX * dx + craft->upY * dy + craft->upZ * dz) * (gJointSpring - 1.0f);
            craft->joints[JOINT_HANDLEBARS].pos.x += dx + t * craft->upX;
            craft->joints[JOINT_HANDLEBARS].pos.y += dy + t * craft->upY;
            craft->joints[JOINT_HANDLEBARS].pos.z += dz + t * craft->upZ;
            break;
    }
    if (craft->barsSprung != 0) {
        x = craft->joints[JOINT_COLUMN].pos.x - craft->joints[JOINT_BOW].pos.x;
        y = craft->joints[JOINT_COLUMN].pos.y - craft->joints[JOINT_BOW].pos.y;
        z = craft->joints[JOINT_COLUMN].pos.z - craft->joints[JOINT_BOW].pos.z;
        nx = craft->joints[JOINT_BOW].pos.x - craft->joints[JOINT_CRAFT].pos.x;
        ny = craft->joints[JOINT_BOW].pos.y - craft->joints[JOINT_CRAFT].pos.y;
        nz = craft->joints[JOINT_BOW].pos.z - craft->joints[JOINT_CRAFT].pos.z;
        dx = y * nz - z * ny;
        dy = z * nx - x * nz;
        dz = x * ny - y * nx;
        x = ny * dz - nz * dy;
        y = nz * dx - nx * dz;
        z = nx * dy - ny * dx;
        nx = craft->joints[JOINT_HANDLEBARS].pos.x - craft->joints[JOINT_COLUMN].pos.x;
        ny = craft->joints[JOINT_HANDLEBARS].pos.y - craft->joints[JOINT_COLUMN].pos.y;
        nz = craft->joints[JOINT_HANDLEBARS].pos.z - craft->joints[JOINT_COLUMN].pos.z;
        if (nx * x + ny * y + nz * z < 0.0f) {
            x = craft->joints[JOINT_BOW].pos.x - craft->joints[JOINT_CRAFT].pos.x;
            y = craft->joints[JOINT_BOW].pos.y - craft->joints[JOINT_CRAFT].pos.y;
            z = craft->joints[JOINT_BOW].pos.z - craft->joints[JOINT_CRAFT].pos.z;
            if (nx * x + ny * y + nz * z < 0.0f) {
                t = -41.071f;
            } else {
                t = 41.071f;
            }
        } else {
            t = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
            dx *= t;
            dy *= t;
            dz *= t;
            t = nx * dx + ny * dy + nz * dz;
            nx -= t * dx;
            ny -= t * dy;
            nz -= t * dz;
            craft->joints[JOINT_HANDLEBARS].pos.x = craft->joints[JOINT_COLUMN].pos.x + nx;
            craft->joints[JOINT_HANDLEBARS].pos.y = craft->joints[JOINT_COLUMN].pos.y + ny;
            craft->joints[JOINT_HANDLEBARS].pos.z = craft->joints[JOINT_COLUMN].pos.z + nz;
            x = craft->joints[JOINT_HANDLEBARS].pos.x - craft->joints[JOINT_COLUMN].pos.x;
            y = craft->joints[JOINT_HANDLEBARS].pos.y - craft->joints[JOINT_COLUMN].pos.y;
            z = craft->joints[JOINT_HANDLEBARS].pos.z - craft->joints[JOINT_COLUMN].pos.z;
            t = 41.071f;
        }
        t /= sqrtf(x * x + y * y + z * z);
        craft->joints[JOINT_HANDLEBARS].pos.x = craft->joints[JOINT_COLUMN].pos.x + t * x;
        craft->joints[JOINT_HANDLEBARS].pos.y = craft->joints[JOINT_COLUMN].pos.y + t * y;
        craft->joints[JOINT_HANDLEBARS].pos.z = craft->joints[JOINT_COLUMN].pos.z + t * z;
        x = craft->joints[JOINT_HANDLEBARS].pos.x - craft->joints[JOINT_HANDLEBARS].target.x;
        y = craft->joints[JOINT_HANDLEBARS].pos.y - craft->joints[JOINT_HANDLEBARS].target.y;
        z = craft->joints[JOINT_HANDLEBARS].pos.z - craft->joints[JOINT_HANDLEBARS].target.z;
        craft->joints[JOINT_LEFT_GRIP].pos.x = craft->joints[JOINT_LEFT_GRIP].target.x + x;
        craft->joints[JOINT_LEFT_GRIP].pos.y = craft->joints[JOINT_LEFT_GRIP].target.y + y;
        craft->joints[JOINT_LEFT_GRIP].pos.z = craft->joints[JOINT_LEFT_GRIP].target.z + z;
        craft->joints[JOINT_RIGHT_GRIP].pos.x = craft->joints[JOINT_RIGHT_GRIP].target.x + x;
        craft->joints[JOINT_RIGHT_GRIP].pos.y = craft->joints[JOINT_RIGHT_GRIP].target.y + y;
        craft->joints[JOINT_RIGHT_GRIP].pos.z = craft->joints[JOINT_RIGHT_GRIP].target.z + z;
    }
    if (craft->crouch < 1.0f) {
        for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
            x = joint->target.x - craft->posX;
            y = joint->target.y - craft->posY;
            z = joint->target.z - craft->posZ;
            t = x * craft->upX + y * craft->upY + z * craft->upZ;
            u = (t - 0.1806645) * craft->crouch + 0.1806645;
            joint->target.x = craft->posX + u * craft->upX + (x - t * craft->upX);
            joint->target.y = craft->posY + u * craft->upY + (y - t * craft->upY);
            joint->target.z = craft->posZ + u * craft->upZ + (z - t * craft->upZ);
            joint->vel.x += gCrouchPull * craft->upX;
            joint->vel.y += gCrouchPull * craft->upY;
            joint->vel.z += gCrouchPull * craft->upZ;
        }
        if (craft->pad.held & BUTTON_CROUCH) {
            craft->crouch += 0.01f;
            if (craft->crouch > 1.0f) {
                craft->crouch = 1.0f;
            }
        } else {
            craft->crouch = 1.0f;
        }
    }
    nx = craft->upX;
    ny = craft->upY;
    nz = craft->upZ;
    for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
        switch (joint->mode) {
            case JOINT_FIXED:
                joint->pos = joint->target;
                break;
            case JOINT_SPRUNG:
                dx = joint->target.x - joint->pos.x;
                dy = joint->target.y - joint->pos.y;
                dz = joint->target.z - joint->pos.z;
                if (dx * dx + dy * dy + dz * dz > gJointMaxLag * gJointMaxLag) {
                    t = gJointMaxLag / sqrtf(dx * dx + dy * dy + dz * dz);
                    dx *= t;
                    dy *= t;
                    dz *= t;
                    joint->pos.x = joint->target.x - dx;
                    joint->pos.y = joint->target.y - dy;
                    joint->pos.z = joint->target.z - dz;
                }
                t = nx * joint->vel.x + ny * joint->vel.y + nz * joint->vel.z;
                if (t < 0.0f) {
                    t *= gJointKeepDown;
                } else {
                    t *= gJointKeepUp;
                }
                t += (nx * dx + ny * dy + nz * dz) * (gJointSpring - 1.0f);
                joint->pos.x += dx + t * nx;
                joint->pos.y += dy + t * ny;
                joint->pos.z += dz + t * nz;
                break;
            case JOINT_AT_LEFT_GRIP:
                joint->pos = craft->joints[JOINT_LEFT_GRIP].pos;
                break;
            case JOINT_AT_RIGHT_GRIP:
                joint->pos = craft->joints[JOINT_RIGHT_GRIP].pos;
                break;
            case JOINT_ON_DECK:
            case JOINT_ABOVE_DECK:
                dx = joint->target.x - joint->pos.x;
                dy = joint->target.y - joint->pos.y;
                dz = joint->target.z - joint->pos.z;
                t = nx * joint->vel.x + ny * joint->vel.y + nz * joint->vel.z;
                if (t < 0.0f) {
                    t *= gJointKeepDown;
                } else {
                    t *= gJointKeepUp;
                }
                t += (nx * dx + ny * dy + nz * dz) * (gJointSpring - 1.0f);
                joint->pos.x += dx + t * nx;
                joint->pos.y += dy + t * ny;
                joint->pos.z += dz + t * nz;
                t = (joint->pos.x - craft->posX) * nx + (joint->pos.y - craft->posY) * ny + (joint->pos.z - craft->posZ) * nz;
                if (joint->mode == JOINT_ON_DECK) {
                    u = 0.107405f;
                } else {
                    u = 3.107405f;
                }
                if (t < u) {
                    t = u - t;
                    joint->pos.x += t * nx;
                    joint->pos.y += t * ny;
                    joint->pos.z += t * nz;
                }
                break;
        }
    }
    u = 0.5f / (gLinkSoftness * 17.0f + 1.0f);
    if (craftId == gPlayer1Craft || (gPlayers == 2 && craftId == gPlayer2Craft)) {
        n = gLinkIterationsPlayer;
    } else {
        n = gLinkIterationsComputer;
    }
    while (n != 0) {
        for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
            joint->vel.x = joint->vel.y = joint->vel.z = 0;
        }
        for (link = &craft->links[21]; link >= craft->links; link--) {
            joint = link->a;
            other = link->b;
            x = other->pos.x - joint->pos.x;
            y = other->pos.y - joint->pos.y;
            z = other->pos.z - joint->pos.z;
            t = link->len / sqrtf(x * x + y * y + z * z) - u;
            if (joint->mode == JOINT_FIXED || joint->mode == JOINT_AT_LEFT_GRIP || joint->mode == JOINT_AT_RIGHT_GRIP) {
                t *= 2;
                other->vel.x += t * x;
                other->vel.y += t * y;
                other->vel.z += t * z;
            } else if (other->mode == JOINT_FIXED || other->mode == JOINT_AT_LEFT_GRIP || other->mode == JOINT_AT_RIGHT_GRIP) {
                t *= 2;
                joint->vel.x -= t * x;
                joint->vel.y -= t * y;
                joint->vel.z -= t * z;
            } else {
                other->vel.x += (x *= t);
                other->vel.y += (y *= t);
                other->vel.z += (z *= t);
                joint->vel.x -= x;
                joint->vel.y -= y;
                joint->vel.z -= z;
            }
        }
        for (joint = &craft->joints[JOINT_RIGHT_TOE]; joint >= craft->joints; joint--) {
            joint->pos.x += joint->vel.x;
            joint->pos.y += joint->vel.y;
            joint->pos.z += joint->vel.z;
        }
        n--;
    }
    Rider_PoseToJointTargets(craft->poses[craft->prevPose], craft->joints);
    for (joint = &craft->joints[JOINT_BOW]; joint >= craft->joints; joint--) {
        joint->vel.x = joint->pos.x - joint->target.x;
        joint->vel.y = joint->pos.y - joint->target.y;
        joint->vel.z = joint->pos.z - joint->target.z;
    }
    pose = craft->poses[craft->curPose];
    craft->pelvisHeight = craft->upX * (craft->joints[JOINT_PELVIS].pos.x - craft->posX) + craft->upY * (craft->joints[JOINT_PELVIS].pos.y - craft->posY) + craft->upZ * (craft->joints[JOINT_PELVIS].pos.z - craft->posZ);
    pose[PART_HEAD].pos.x = craft->joints[JOINT_HEAD].pos.x;
    pose[PART_HEAD].pos.y = craft->joints[JOINT_HEAD].pos.y;
    pose[PART_HEAD].pos.z = craft->joints[JOINT_HEAD].pos.z;
    pose[PART_PELVIS].pos.x = pose[PART_TORSO].pos.x = craft->joints[JOINT_PELVIS].pos.x;
    pose[PART_PELVIS].pos.y = pose[PART_TORSO].pos.y = craft->joints[JOINT_PELVIS].pos.y;
    pose[PART_PELVIS].pos.z = pose[PART_TORSO].pos.z = craft->joints[JOINT_PELVIS].pos.z;
    pose[PART_LEFT_UPPER_ARM].pos.x = craft->joints[JOINT_LEFT_SHOULDER].pos.x;
    pose[PART_LEFT_UPPER_ARM].pos.y = craft->joints[JOINT_LEFT_SHOULDER].pos.y;
    pose[PART_LEFT_UPPER_ARM].pos.z = craft->joints[JOINT_LEFT_SHOULDER].pos.z;
    pose[PART_LEFT_FOREARM].pos.x = craft->joints[JOINT_LEFT_ELBOW].pos.x;
    pose[PART_LEFT_FOREARM].pos.y = craft->joints[JOINT_LEFT_ELBOW].pos.y;
    pose[PART_LEFT_FOREARM].pos.z = craft->joints[JOINT_LEFT_ELBOW].pos.z;
    pose[PART_LEFT_HAND].pos.x = craft->joints[JOINT_LEFT_HAND].pos.x;
    pose[PART_LEFT_HAND].pos.y = craft->joints[JOINT_LEFT_HAND].pos.y;
    pose[PART_LEFT_HAND].pos.z = craft->joints[JOINT_LEFT_HAND].pos.z;
    pose[PART_LEFT_THIGH].pos.x = craft->joints[JOINT_LEFT_HIP].pos.x;
    pose[PART_LEFT_THIGH].pos.y = craft->joints[JOINT_LEFT_HIP].pos.y;
    pose[PART_LEFT_THIGH].pos.z = craft->joints[JOINT_LEFT_HIP].pos.z;
    pose[PART_LEFT_SHIN].pos.x = craft->joints[JOINT_LEFT_KNEE].pos.x;
    pose[PART_LEFT_SHIN].pos.y = craft->joints[JOINT_LEFT_KNEE].pos.y;
    pose[PART_LEFT_SHIN].pos.z = craft->joints[JOINT_LEFT_KNEE].pos.z;
    pose[PART_LEFT_FOOT].pos.x = craft->joints[JOINT_LEFT_ANKLE].pos.x;
    pose[PART_LEFT_FOOT].pos.y = craft->joints[JOINT_LEFT_ANKLE].pos.y;
    pose[PART_LEFT_FOOT].pos.z = craft->joints[JOINT_LEFT_ANKLE].pos.z;
    pose[PART_RIGHT_UPPER_ARM].pos.x = craft->joints[JOINT_RIGHT_SHOULDER].pos.x;
    pose[PART_RIGHT_UPPER_ARM].pos.y = craft->joints[JOINT_RIGHT_SHOULDER].pos.y;
    pose[PART_RIGHT_UPPER_ARM].pos.z = craft->joints[JOINT_RIGHT_SHOULDER].pos.z;
    pose[PART_RIGHT_FOREARM].pos.x = craft->joints[JOINT_RIGHT_ELBOW].pos.x;
    pose[PART_RIGHT_FOREARM].pos.y = craft->joints[JOINT_RIGHT_ELBOW].pos.y;
    pose[PART_RIGHT_FOREARM].pos.z = craft->joints[JOINT_RIGHT_ELBOW].pos.z;
    pose[PART_RIGHT_HAND].pos.x = craft->joints[JOINT_RIGHT_HAND].pos.x;
    pose[PART_RIGHT_HAND].pos.y = craft->joints[JOINT_RIGHT_HAND].pos.y;
    pose[PART_RIGHT_HAND].pos.z = craft->joints[JOINT_RIGHT_HAND].pos.z;
    pose[PART_RIGHT_THIGH].pos.x = craft->joints[JOINT_RIGHT_HIP].pos.x;
    pose[PART_RIGHT_THIGH].pos.y = craft->joints[JOINT_RIGHT_HIP].pos.y;
    pose[PART_RIGHT_THIGH].pos.z = craft->joints[JOINT_RIGHT_HIP].pos.z;
    pose[PART_RIGHT_SHIN].pos.x = craft->joints[JOINT_RIGHT_KNEE].pos.x;
    pose[PART_RIGHT_SHIN].pos.y = craft->joints[JOINT_RIGHT_KNEE].pos.y;
    pose[PART_RIGHT_SHIN].pos.z = craft->joints[JOINT_RIGHT_KNEE].pos.z;
    pose[PART_RIGHT_FOOT].pos.x = craft->joints[JOINT_RIGHT_ANKLE].pos.x;
    pose[PART_RIGHT_FOOT].pos.y = craft->joints[JOINT_RIGHT_ANKLE].pos.y;
    pose[PART_RIGHT_FOOT].pos.z = craft->joints[JOINT_RIGHT_ANKLE].pos.z;
    pose[PART_CRAFT].pos.x = craft->joints[JOINT_CRAFT].pos.x;
    pose[PART_CRAFT].pos.y = craft->joints[JOINT_CRAFT].pos.y;
    pose[PART_CRAFT].pos.z = craft->joints[JOINT_CRAFT].pos.z;
    pose[PART_COLUMN].pos.x = craft->joints[JOINT_COLUMN].pos.x;
    pose[PART_COLUMN].pos.y = craft->joints[JOINT_COLUMN].pos.y;
    pose[PART_COLUMN].pos.z = craft->joints[JOINT_COLUMN].pos.z;
    pose[PART_HANDLEBARS].pos.x = craft->joints[JOINT_HANDLEBARS].pos.x;
    pose[PART_HANDLEBARS].pos.y = craft->joints[JOINT_HANDLEBARS].pos.y;
    pose[PART_HANDLEBARS].pos.z = craft->joints[JOINT_HANDLEBARS].pos.z;
    pose[PART_HEAD].at.x = craft->joints[JOINT_GAZE].pos.x - craft->joints[JOINT_HEAD].pos.x;
    pose[PART_HEAD].at.y = craft->joints[JOINT_GAZE].pos.y - craft->joints[JOINT_HEAD].pos.y;
    pose[PART_HEAD].at.z = craft->joints[JOINT_GAZE].pos.z - craft->joints[JOINT_HEAD].pos.z;
    pose[PART_TORSO].at.x = craft->joints[JOINT_HEAD].pos.x - craft->joints[JOINT_PELVIS].pos.x;
    pose[PART_TORSO].at.y = craft->joints[JOINT_HEAD].pos.y - craft->joints[JOINT_PELVIS].pos.y;
    pose[PART_TORSO].at.z = craft->joints[JOINT_HEAD].pos.z - craft->joints[JOINT_PELVIS].pos.z;
    pose[PART_PELVIS].at.x = 0.5 * (craft->joints[JOINT_LEFT_HIP].pos.x + craft->joints[JOINT_RIGHT_HIP].pos.x) - craft->joints[JOINT_PELVIS].pos.x;
    pose[PART_PELVIS].at.y = 0.5 * (craft->joints[JOINT_LEFT_HIP].pos.y + craft->joints[JOINT_RIGHT_HIP].pos.y) - craft->joints[JOINT_PELVIS].pos.y;
    pose[PART_PELVIS].at.z = 0.5 * (craft->joints[JOINT_LEFT_HIP].pos.z + craft->joints[JOINT_RIGHT_HIP].pos.z) - craft->joints[JOINT_PELVIS].pos.z;
    pose[PART_LEFT_UPPER_ARM].at.x = craft->joints[JOINT_LEFT_ELBOW].pos.x - craft->joints[JOINT_LEFT_SHOULDER].pos.x;
    pose[PART_LEFT_UPPER_ARM].at.y = craft->joints[JOINT_LEFT_ELBOW].pos.y - craft->joints[JOINT_LEFT_SHOULDER].pos.y;
    pose[PART_LEFT_UPPER_ARM].at.z = craft->joints[JOINT_LEFT_ELBOW].pos.z - craft->joints[JOINT_LEFT_SHOULDER].pos.z;
    pose[PART_LEFT_FOREARM].at.x = craft->joints[JOINT_LEFT_HAND].pos.x - craft->joints[JOINT_LEFT_ELBOW].pos.x;
    pose[PART_LEFT_FOREARM].at.y = craft->joints[JOINT_LEFT_HAND].pos.y - craft->joints[JOINT_LEFT_ELBOW].pos.y;
    pose[PART_LEFT_FOREARM].at.z = craft->joints[JOINT_LEFT_HAND].pos.z - craft->joints[JOINT_LEFT_ELBOW].pos.z;
    pose[PART_LEFT_HAND].at.x = craft->joints[JOINT_LEFT_FINGERS].pos.x - craft->joints[JOINT_LEFT_HAND].pos.x;
    pose[PART_LEFT_HAND].at.y = craft->joints[JOINT_LEFT_FINGERS].pos.y - craft->joints[JOINT_LEFT_HAND].pos.y;
    pose[PART_LEFT_HAND].at.z = craft->joints[JOINT_LEFT_FINGERS].pos.z - craft->joints[JOINT_LEFT_HAND].pos.z;
    pose[PART_LEFT_THIGH].at.x = craft->joints[JOINT_LEFT_KNEE].pos.x - craft->joints[JOINT_LEFT_HIP].pos.x;
    pose[PART_LEFT_THIGH].at.y = craft->joints[JOINT_LEFT_KNEE].pos.y - craft->joints[JOINT_LEFT_HIP].pos.y;
    pose[PART_LEFT_THIGH].at.z = craft->joints[JOINT_LEFT_KNEE].pos.z - craft->joints[JOINT_LEFT_HIP].pos.z;
    pose[PART_LEFT_SHIN].at.x = craft->joints[JOINT_LEFT_ANKLE].pos.x - craft->joints[JOINT_LEFT_KNEE].pos.x;
    pose[PART_LEFT_SHIN].at.y = craft->joints[JOINT_LEFT_ANKLE].pos.y - craft->joints[JOINT_LEFT_KNEE].pos.y;
    pose[PART_LEFT_SHIN].at.z = craft->joints[JOINT_LEFT_ANKLE].pos.z - craft->joints[JOINT_LEFT_KNEE].pos.z;
    pose[PART_LEFT_FOOT].at.x = craft->joints[JOINT_LEFT_TOE].pos.x - craft->joints[JOINT_LEFT_ANKLE].pos.x;
    pose[PART_LEFT_FOOT].at.y = craft->joints[JOINT_LEFT_TOE].pos.y - craft->joints[JOINT_LEFT_ANKLE].pos.y;
    pose[PART_LEFT_FOOT].at.z = craft->joints[JOINT_LEFT_TOE].pos.z - craft->joints[JOINT_LEFT_ANKLE].pos.z;
    pose[PART_RIGHT_UPPER_ARM].at.x = craft->joints[JOINT_RIGHT_ELBOW].pos.x - craft->joints[JOINT_RIGHT_SHOULDER].pos.x;
    pose[PART_RIGHT_UPPER_ARM].at.y = craft->joints[JOINT_RIGHT_ELBOW].pos.y - craft->joints[JOINT_RIGHT_SHOULDER].pos.y;
    pose[PART_RIGHT_UPPER_ARM].at.z = craft->joints[JOINT_RIGHT_ELBOW].pos.z - craft->joints[JOINT_RIGHT_SHOULDER].pos.z;
    pose[PART_RIGHT_FOREARM].at.x = craft->joints[JOINT_RIGHT_HAND].pos.x - craft->joints[JOINT_RIGHT_ELBOW].pos.x;
    pose[PART_RIGHT_FOREARM].at.y = craft->joints[JOINT_RIGHT_HAND].pos.y - craft->joints[JOINT_RIGHT_ELBOW].pos.y;
    pose[PART_RIGHT_FOREARM].at.z = craft->joints[JOINT_RIGHT_HAND].pos.z - craft->joints[JOINT_RIGHT_ELBOW].pos.z;
    pose[PART_RIGHT_HAND].at.x = craft->joints[JOINT_RIGHT_FINGERS].pos.x - craft->joints[JOINT_RIGHT_HAND].pos.x;
    pose[PART_RIGHT_HAND].at.y = craft->joints[JOINT_RIGHT_FINGERS].pos.y - craft->joints[JOINT_RIGHT_HAND].pos.y;
    pose[PART_RIGHT_HAND].at.z = craft->joints[JOINT_RIGHT_FINGERS].pos.z - craft->joints[JOINT_RIGHT_HAND].pos.z;
    pose[PART_RIGHT_THIGH].at.x = craft->joints[JOINT_RIGHT_KNEE].pos.x - craft->joints[JOINT_RIGHT_HIP].pos.x;
    pose[PART_RIGHT_THIGH].at.y = craft->joints[JOINT_RIGHT_KNEE].pos.y - craft->joints[JOINT_RIGHT_HIP].pos.y;
    pose[PART_RIGHT_THIGH].at.z = craft->joints[JOINT_RIGHT_KNEE].pos.z - craft->joints[JOINT_RIGHT_HIP].pos.z;
    pose[PART_RIGHT_SHIN].at.x = craft->joints[JOINT_RIGHT_ANKLE].pos.x - craft->joints[JOINT_RIGHT_KNEE].pos.x;
    pose[PART_RIGHT_SHIN].at.y = craft->joints[JOINT_RIGHT_ANKLE].pos.y - craft->joints[JOINT_RIGHT_KNEE].pos.y;
    pose[PART_RIGHT_SHIN].at.z = craft->joints[JOINT_RIGHT_ANKLE].pos.z - craft->joints[JOINT_RIGHT_KNEE].pos.z;
    pose[PART_RIGHT_FOOT].at.x = craft->joints[JOINT_RIGHT_TOE].pos.x - craft->joints[JOINT_RIGHT_ANKLE].pos.x;
    pose[PART_RIGHT_FOOT].at.y = craft->joints[JOINT_RIGHT_TOE].pos.y - craft->joints[JOINT_RIGHT_ANKLE].pos.y;
    pose[PART_RIGHT_FOOT].at.z = craft->joints[JOINT_RIGHT_TOE].pos.z - craft->joints[JOINT_RIGHT_ANKLE].pos.z;
    pose[PART_CRAFT].at.x = craft->joints[JOINT_BOW].pos.x - craft->joints[JOINT_CRAFT].pos.x;
    pose[PART_CRAFT].at.y = craft->joints[JOINT_BOW].pos.y - craft->joints[JOINT_CRAFT].pos.y;
    pose[PART_CRAFT].at.z = craft->joints[JOINT_BOW].pos.z - craft->joints[JOINT_CRAFT].pos.z;
    pose[PART_COLUMN].at.x = craft->joints[JOINT_HANDLEBARS].pos.x - craft->joints[JOINT_COLUMN].pos.x;
    pose[PART_COLUMN].at.y = craft->joints[JOINT_HANDLEBARS].pos.y - craft->joints[JOINT_COLUMN].pos.y;
    pose[PART_COLUMN].at.z = craft->joints[JOINT_HANDLEBARS].pos.z - craft->joints[JOINT_COLUMN].pos.z;
    pose[PART_HANDLEBARS].at.x = craft->joints[JOINT_LEFT_GRIP].pos.x - craft->joints[JOINT_RIGHT_GRIP].pos.x;
    pose[PART_HANDLEBARS].at.y = craft->joints[JOINT_LEFT_GRIP].pos.y - craft->joints[JOINT_RIGHT_GRIP].pos.y;
    pose[PART_HANDLEBARS].at.z = craft->joints[JOINT_LEFT_GRIP].pos.z - craft->joints[JOINT_RIGHT_GRIP].pos.z;
    Rider_OrthonormalizePose(pose);
    Rider_WriteMatrices(craftId, pose);
}

/* five links that trail behind the head. Gravity, kept speed and the largest bend change evenly from root to tip. */
void Rider_UpdatePonytail(s32 craftId) {
    Craft *craft;
    Frame *cur;
    Frame *prev;
    f32 *lengths;
    s32 i;
    f32 sideX;
    f32 sideY;
    f32 sideZ;
    f32 x;
    f32 y;
    f32 z;
    f32 gravity;
    f32 gravityStep;
    f32 keep;
    f32 keepStep;
    f32 bend;
    f32 bendStep;
    f32 k;
    f32 t;

    craft = &gCrafts[craftId];
    gravity = gPonytailGravityRoot;
    gravityStep = (gPonytailGravityTip - gPonytailGravityRoot) / 4;
    keep = gPonytailKeepRoot;
    keepStep = (gPonytailKeepTip - gPonytailKeepRoot) / 4;
    bend = gPonytailBendRoot;
    bendStep = (gPonytailBendTip - gPonytailBendRoot) / 4;
    prev = &craft->poses[craft->curPose][PART_HEAD];
    cur = &craft->ponytail[0];
    sideX = prev->up.y * prev->at.z - prev->up.z * prev->at.y;
    sideY = prev->up.z * prev->at.x - prev->up.x * prev->at.z;
    sideZ = prev->up.x * prev->at.y - prev->up.y * prev->at.x;
    if (gScreen == 0x15) {
        y = 7.942f;
        z = -2.746f;
    } else {
        y = 2.0f;
        z = -2.1f;
    }
    cur->pos.x = craft->joints[JOINT_HEAD].pos.x + y * prev->up.x + z * prev->at.x;
    cur->pos.y = craft->joints[JOINT_HEAD].pos.y + y * prev->up.y + z * prev->at.y;
    cur->pos.z = craft->joints[JOINT_HEAD].pos.z + y * prev->up.z + z * prev->at.z;
    x = craft->poses[craft->curPose][PART_TORSO].up.x + prev->at.x;
    y = craft->poses[craft->curPose][PART_TORSO].up.y + prev->at.y;
    z = craft->poses[craft->curPose][PART_TORSO].up.z + prev->at.z;
    k = 1.0f / sqrtf(x * x + y * y + z * z);
    cur->at.x = k * x;
    cur->at.y = k * y;
    cur->at.z = k * z;
    if (craftId == gPlayer1Craft) {
        if (gAlternateSuit[0] != 0) {
            lengths = gPonytailLengthsAlt;
        } else {
            lengths = gPonytailLengths;
        }
    } else if (craftId == gPlayer2Craft) {
        if (gAlternateSuit[1] != 0) {
            lengths = gPonytailLengthsAlt;
        } else {
            lengths = gPonytailLengths;
        }
    } else {
        lengths = gPonytailLengths;
    }
    for (i = 1; i < 6; i++) {
        prev = cur;
        cur = &craft->ponytail[i];
        x = prev->pos.x - (craft->ponytail[i].pos.x + craft->ponytailVel[i].x * keep);
        y = prev->pos.y - (craft->ponytail[i].pos.y + craft->ponytailVel[i].y * keep + gravity);
        z = prev->pos.z - (craft->ponytail[i].pos.z + craft->ponytailVel[i].z * keep);
        t = x * x + y * y + z * z;
        if (0.0f != t) {
            k = 1.0f / sqrtf(t);
            cur->at.x = k * x;
            cur->at.y = k * y;
            cur->at.z = k * z;
            k = cur->at.x * prev->at.x + cur->at.y * prev->at.y + cur->at.z * prev->at.z;
            if (k < bend) {
                x = cur->at.x - k * prev->at.x;
                y = cur->at.y - k * prev->at.y;
                z = cur->at.z - k * prev->at.z;
                t = x * x + y * y + z * z;
                if (t != 0.0f) {
                    k = sqrtf((1.0f - bend * bend) / t);
                    cur->at.x = prev->at.x * bend + k * x;
                    cur->at.y = prev->at.y * bend + k * y;
                    cur->at.z = prev->at.z * bend + k * z;
                }
            }
            cur->up.x = cur->at.y * sideZ - cur->at.z * sideY;
            cur->up.y = cur->at.z * sideX - cur->at.x * sideZ;
            cur->up.z = cur->at.x * sideY - cur->at.y * sideX;
            k = lengths[i - 1];
            x = cur->pos.x;
            y = cur->pos.y;
            z = cur->pos.z;
            t = prev->pos.x - k * cur->at.x;
            cur->pos.x = t;
            craft->ponytailVel[i].x = t - x;
            t = prev->pos.y - k * cur->at.y;
            cur->pos.y = t;
            craft->ponytailVel[i].y = t - y;
            t = prev->pos.z - k * cur->at.z;
            cur->pos.z = t;
            craft->ponytailVel[i].z = t - z;
            Rider_OrthonormalizePart(cur);
        }
        gravity += gravityStep;
        keep += keepStep;
        bend += bendStep;
    }
    Mtx_FromVectorsScaled(&gGfxPool->chainPartMtx[0][craftId], craft->ponytail[1].at.x, craft->ponytail[1].at.y, craft->ponytail[1].at.z, craft->ponytail[1].up.x, craft->ponytail[1].up.y, craft->ponytail[1].up.z,
                  craft->ponytail[1].pos.x, craft->ponytail[1].pos.y, craft->ponytail[1].pos.z, 0.1f);
    Mtx_FromVectorsScaled(&gGfxPool->chainPartMtx[1][craftId], craft->ponytail[2].at.x, craft->ponytail[2].at.y, craft->ponytail[2].at.z, craft->ponytail[2].up.x, craft->ponytail[2].up.y, craft->ponytail[2].up.z,
                  craft->ponytail[2].pos.x, craft->ponytail[2].pos.y, craft->ponytail[2].pos.z, 0.1f);
    Mtx_FromVectorsScaled(&gGfxPool->chainPartMtx[2][craftId], craft->ponytail[3].at.x, craft->ponytail[3].at.y, craft->ponytail[3].at.z, craft->ponytail[3].up.x, craft->ponytail[3].up.y, craft->ponytail[3].up.z,
                  craft->ponytail[3].pos.x, craft->ponytail[3].pos.y, craft->ponytail[3].pos.z, 0.1f);
    Mtx_FromVectorsScaled(&gGfxPool->chainPartMtx[3][craftId], craft->ponytail[4].at.x, craft->ponytail[4].at.y, craft->ponytail[4].at.z, craft->ponytail[4].up.x, craft->ponytail[4].up.y, craft->ponytail[4].up.z,
                  craft->ponytail[4].pos.x, craft->ponytail[4].pos.y, craft->ponytail[4].pos.z, 0.1f);
    Mtx_FromVectorsScaled(&gGfxPool->chainPartMtx[4][craftId], craft->ponytail[5].at.x, craft->ponytail[5].at.y, craft->ponytail[5].at.z, craft->ponytail[5].up.x, craft->ponytail[5].up.y, craft->ponytail[5].up.z,
                  craft->ponytail[5].pos.x, craft->ponytail[5].pos.y, craft->ponytail[5].pos.z, 0.1f);
}

/* work out the pad state from the controller. While the rider is off the craft or the race is not running there is
   no throttle and no steering. Also counts the quarter turns of the stick that start a stunt. */
void Craft_ProcessInput(Craft *craft) {
    PadState *pad;
    OSContPad *cont;
    s32 change;
    u16 dir;

    pad = &craft->pad;
    cont = &craft->cont;
    pad->prev = pad->held;
    pad->held = cont->button;
    dir = pad->prev ^ pad->held;
    pad->pressed = dir & pad->held;
    pad->released = dir & pad->prev;
    pad->x = cont->stick_x;
    pad->y = cont->stick_y;
    change = cont->stick_x - craft->steer;
    if (change < -gSteerRate) {
        change = -gSteerRate;
    } else if (change > gSteerRate) {
        change = gSteerRate;
    }
    craft->steer += change;
    craft->throttle = pad->held & BUTTON_THROTTLE;
    if (craft->anim == ANIM_THROWN || craft->throwTimer != 0 || (craft->anim == ANIM_CLIMB_ON && craft->animFrame < 0x38)
        || (craft->anim > ANIM_RIDING_KEYS && craft->anim < ANIM_CLIMB_ON) || gRiderControl == 0 || gRiderControl == 1) {
        pad->x = pad->y = 0;
        craft->throttle = 0;
        craft->controllable = 0;
        if (craft->anim == ANIM_CLIMB_ON || (craft->anim == ANIM_THROWN && craft->joints[JOINT_GAZE].pos.y < 0.0f)) {
            craft->unk1444 = 1;
        } else {
            craft->unk1444 = 0;
        }
    } else {
        craft->controllable = 1;
        craft->unk1444 = 0;
        if (craft->anim == ANIM_HANG_ON) {
            craft->power *= 0.3f;
        } else if (craft->anim == ANIM_RIDE_BACKWARDS || craft->anim == ANIM_STAND) {
            craft->power *= 0.9f;
        } else if (craft->anim == ANIM_HANDSTAND) {
            pad->x = Math_Round(pad->x * 0.8f);
            craft->power *= 0.85f;
        }
    }
    if (pad->x < -14) {
        craft->lastLeftFrame = gFrameCounter;
    } else if (pad->x > 14) {
        craft->lastRightFrame = gFrameCounter;
    }
    if (pad->y < -14) {
        craft->lastDownFrame = gFrameCounter;
        if (!(pad->held & BUTTON_THROTTLE)) {
            craft->lastPullFrame = gFrameCounter;
            craft->stickMovedAside = 0;
        }
    } else if (pad->y > 14) {
        craft->lastUpFrame = gFrameCounter;
    }
    dir = 0;
    if (cont->stick_x < -64) {
        dir |= STICK_LEFT;
        craft->stickMovedAside = 1;
    }
    if (cont->stick_x > 64) {
        dir |= STICK_RIGHT;
        craft->stickMovedAside = 1;
    }
    if (cont->stick_y > 64) {
        dir |= STICK_UP;
    }
    if (cont->stick_y < -64) {
        dir |= STICK_DOWN;
    }
    craft->stickPressed = (craft->stickHeld ^ dir) & dir;
    craft->stickHeld = dir;
    if (craft->anim == ANIM_RIDE || craft->anim == ANIM_WAIT_FOR_START) {
        if (craft->throttle == 0 && craft->stickPressed != 0) {
            if (craft->leftQuarterTurns == 0) {
                craft->leftQuarterTurns++;
            } else {
                switch (craft->lastStickDir) {
                case STICK_UP:
                    if (craft->stickPressed & STICK_LEFT) {
                        craft->leftQuarterTurns++;
                    } else {
                        craft->leftQuarterTurns = 0;
                    }
                    break;
                case STICK_RIGHT:
                    if (craft->stickPressed & STICK_UP) {
                        craft->leftQuarterTurns++;
                    } else {
                        craft->leftQuarterTurns = 0;
                    }
                    break;
                case STICK_DOWN:
                    if (craft->stickPressed & STICK_RIGHT) {
                        craft->leftQuarterTurns++;
                    } else {
                        craft->leftQuarterTurns = 0;
                    }
                    break;
                case STICK_LEFT:
                    if (craft->stickPressed & STICK_DOWN) {
                        craft->leftQuarterTurns++;
                    } else {
                        craft->leftQuarterTurns = 0;
                    }
                    break;
                }
            }
            if (craft->rightQuarterTurns == 0) {
                craft->rightQuarterTurns++;
            } else {
                switch (craft->lastStickDir) {
                case STICK_UP:
                    if (craft->stickPressed & STICK_RIGHT) {
                        craft->rightQuarterTurns++;
                    } else {
                        craft->rightQuarterTurns = 0;
                    }
                    break;
                case STICK_RIGHT:
                    if (craft->stickPressed & STICK_DOWN) {
                        craft->rightQuarterTurns++;
                    } else {
                        craft->rightQuarterTurns = 0;
                    }
                    break;
                case STICK_DOWN:
                    if (craft->stickPressed & STICK_LEFT) {
                        craft->rightQuarterTurns++;
                    } else {
                        craft->rightQuarterTurns = 0;
                    }
                    break;
                case STICK_LEFT:
                    if (craft->stickPressed & STICK_UP) {
                        craft->rightQuarterTurns++;
                    } else {
                        craft->rightQuarterTurns = 0;
                    }
                    break;
                }
            }
            craft->lastStickDir = craft->stickPressed;
            craft->quarterTurnTimer = 0;
        } else {
            craft->quarterTurnTimer++;
            if (craft->quarterTurnTimer > 4) {
                craft->rightQuarterTurns = 0;
                craft->leftQuarterTurns = 0;
            }
        }
    } else {
        craft->rightQuarterTurns = 0;
        craft->leftQuarterTurns = 0;
    }
}

/* square a stick value, keep its sign, and limit it to 70 */
s32 Craft_CurveStick(f32 value) {
    s32 result;

    value /= 70.0f;
    result = (s32) ((value * value * 70.0f) + 0.5);
    if (result >= 0x47) {
        result = 0x46;
    }
    if (value < 0.0f) {
        return -result;
    }
    return result;
}

/* let the computer steer */
void Craft_ReadComputerInput(s32 craftId) {
    Ai_Update(craftId);
    Craft_ProcessInput(&gCrafts[craftId]);
}

/* read a player's controller and even out the stick, so that it reaches 70 in every direction. After the finish the
   computer takes over. */
void Craft_ReadPlayerInput(s32 craftId, s32 player) {
    f32 len;
    f32 scale;
    f32 x;
    f32 y;
    Craft *craft;

    craft = &gCrafts[craftId];
    if (craft->resultDelay < 0) {
        Craft_ReadComputerInput(craftId);
        return;
    }
    if (player < gPadCount) {
        craft->cont = gControllers[gPadPorts[player]];
    } else {
        craft->cont.stick_x = craft->cont.stick_y = craft->cont.button = 0;
    }
    craft->power = 1.0f;
    Craft_ProcessInput(craft);
    x = (craft->pad.x < 0) ? -craft->pad.x : craft->pad.x;
    y = (craft->pad.y < 0) ? -craft->pad.y : craft->pad.y;
    len = x * x + y * y;
    if (len != 0.0f) {
        len = sqrtf(len);
        if (x > y) {
            scale = 70.0f / (70.0f / len * x);
        } else {
            scale = 70.0f / (70.0f / len * y);
        }
        craft->pad.x = Craft_CurveStick(craft->pad.x * scale);
        craft->pad.y = Craft_CurveStick(craft->pad.y * scale);
    }
}

/* move a craft and its rider, with everything that remembers a position */
void Craft_Translate(Craft *craft, f32 dx, f32 dy, f32 dz) {
    Joint *joint;
    Particle *point;
    Frame *pose;

    for (joint = &craft->joints[JOINT_BOW]; joint >= &craft->joints[JOINT_GAZE]; joint--) {
        joint->pos.x += dx;
        joint->target.x += dx;
        joint->pos.y += dy;
        joint->target.y += dy;
        joint->pos.z += dz;
        joint->target.z += dz;
    }
    for (point = &craft->hull[craft->lastPoint]; point >= &craft->hull[HULL_STERN_RIGHT]; point--) {
        point->pos.x += dx;
        point->pos.y += dy;
        point->pos.z += dz;
    }
    craft->seatX += dx;
    craft->seatY += dy;
    craft->seatZ += dz;
    craft->posX += dx;
    craft->posY += dy;
    craft->posZ += dz;
    craft->prevPosX += dx;
    craft->prevPosY += dy;
    craft->prevPosZ += dz;
    for (pose = craft->poses[0]; pose <= craft->poses[2]; pose += 18) {
        pose[PART_CRAFT].pos.x += dx;
        pose[PART_CRAFT].pos.y += dy;
        pose[PART_CRAFT].pos.z += dz;
        pose[PART_COLUMN].pos.x += dx;
        pose[PART_COLUMN].pos.y += dy;
        pose[PART_COLUMN].pos.z += dz;
        pose[PART_HANDLEBARS].pos.x += dx;
        pose[PART_HANDLEBARS].pos.y += dy;
        pose[PART_HANDLEBARS].pos.z += dz;
        pose[PART_HEAD].pos.x += dx;
        pose[PART_HEAD].pos.y += dy;
        pose[PART_HEAD].pos.z += dz;
        pose[PART_TORSO].pos.x += dx;
        pose[PART_TORSO].pos.y += dy;
        pose[PART_TORSO].pos.z += dz;
        pose[PART_PELVIS].pos.x += dx;
        pose[PART_PELVIS].pos.y += dy;
        pose[PART_PELVIS].pos.z += dz;
        pose[PART_LEFT_UPPER_ARM].pos.x += dx;
        pose[PART_LEFT_UPPER_ARM].pos.y += dy;
        pose[PART_LEFT_UPPER_ARM].pos.z += dz;
        pose[PART_RIGHT_UPPER_ARM].pos.x += dx;
        pose[PART_RIGHT_UPPER_ARM].pos.y += dy;
        pose[PART_RIGHT_UPPER_ARM].pos.z += dz;
        pose[PART_LEFT_FOREARM].pos.x += dx;
        pose[PART_LEFT_FOREARM].pos.y += dy;
        pose[PART_LEFT_FOREARM].pos.z += dz;
        pose[PART_RIGHT_FOREARM].pos.x += dx;
        pose[PART_RIGHT_FOREARM].pos.y += dy;
        pose[PART_RIGHT_FOREARM].pos.z += dz;
        pose[PART_LEFT_HAND].pos.x += dx;
        pose[PART_LEFT_HAND].pos.y += dy;
        pose[PART_LEFT_HAND].pos.z += dz;
        pose[PART_RIGHT_HAND].pos.x += dx;
        pose[PART_RIGHT_HAND].pos.y += dy;
        pose[PART_RIGHT_HAND].pos.z += dz;
        pose[PART_LEFT_THIGH].pos.x += dx;
        pose[PART_LEFT_THIGH].pos.y += dy;
        pose[PART_LEFT_THIGH].pos.z += dz;
        pose[PART_RIGHT_THIGH].pos.x += dx;
        pose[PART_RIGHT_THIGH].pos.y += dy;
        pose[PART_RIGHT_THIGH].pos.z += dz;
        pose[PART_LEFT_SHIN].pos.x += dx;
        pose[PART_LEFT_SHIN].pos.y += dy;
        pose[PART_LEFT_SHIN].pos.z += dz;
        pose[PART_RIGHT_SHIN].pos.x += dx;
        pose[PART_RIGHT_SHIN].pos.y += dy;
        pose[PART_RIGHT_SHIN].pos.z += dz;
        pose[PART_LEFT_FOOT].pos.x += dx;
        pose[PART_LEFT_FOOT].pos.y += dy;
        pose[PART_LEFT_FOOT].pos.z += dz;
        pose[PART_RIGHT_FOOT].pos.x += dx;
        pose[PART_RIGHT_FOOT].pos.y += dy;
        pose[PART_RIGHT_FOOT].pos.z += dz;
    }
}

/* push craft apart that touch. Each has four balls of radius 12 along its length. */
void Craft_CollideAll(void) {
    Craft *a;
    Craft *b;
    Ball *ballA;
    Ball *ballB;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    f32 v;

    for (a = gCrafts; a <= &gCrafts[gRiders - 2]; a++) {
        for (b = a + 1; b <= &gCrafts[gRiders - 1]; b++) {
            dx = a->posX - b->posX;
            dz = a->posZ - b->posZ;
            if (dx * dx + dz * dz > 6084.0f) {
                continue;
            }
            for (ballA = a->balls; ballA <= &a->balls[3]; ballA++) {
                for (ballB = b->balls; ballB <= &b->balls[3]; ballB++) {
                    dx = ballA->pos.x - ballB->pos.x;
                    dz = ballA->pos.z - ballB->pos.z;
                    d = dx * dx + dz * dz;
                    if (d >= 576.0f) {
                        continue;
                    }
                    dy = ballA->pos.y - ballB->pos.y;
                    d += dy * dy;
                    if (d >= 576.0f) {
                        continue;
                    }
                    d = sqrtf(d);
                    v = 1.0f / d;
                    dx *= v;
                    dy *= v;
                    dz *= v;
                    v = (ballB->vel.x - ballA->vel.x) * dx + dy * (ballB->vel.y - ballA->vel.y) + dz * (ballB->vel.z - ballA->vel.z);
                    if (v > a->craftHit) {
                        a->craftHit = v;
                        a->hitNormal.x = dx;
                        a->hitNormal.y = dy;
                        a->hitNormal.z = dz;
                    }
                    if (v > b->craftHit) {
                        b->craftHit = v;
                        b->hitNormal.x = -dx;
                        b->hitNormal.y = -dy;
                        b->hitNormal.z = -dz;
                    }
                    v = (24.0f - d) * 0.5f;
                    dx *= v;
                    dy *= v;
                    dz *= v;
                    ballA->pt[0]->vel.x += dx;
                    ballA->pt[0]->vel.y += dy;
                    ballA->pt[0]->vel.z += dz;
                    ballA->pt[1]->vel.x += dx;
                    ballA->pt[1]->vel.y += dy;
                    ballA->pt[1]->vel.z += dz;
                    ballA->pt[2]->vel.x += dx;
                    ballA->pt[2]->vel.y += dy;
                    ballA->pt[2]->vel.z += dz;
                    ballB->pt[0]->vel.x -= dx;
                    ballB->pt[0]->vel.y -= dy;
                    ballB->pt[0]->vel.z -= dz;
                    ballB->pt[1]->vel.x -= dx;
                    ballB->pt[1]->vel.y -= dy;
                    ballB->pt[1]->vel.z -= dz;
                    ballB->pt[2]->vel.x -= dx;
                    ballB->pt[2]->vel.y -= dy;
                    ballB->pt[2]->vel.z -= dz;
                    Craft_TranslatePoints(a, dx, dy, dz);
                    Craft_TranslatePoints(b, -dx, -dy, -dz);
                }
            }
        }
    }
}

/* move the hull points only */
void Craft_TranslatePoints(Craft *craft, f32 dx, f32 dy, f32 dz) {
    Particle *point;

    for (point = craft->hull; point < &craft->hull[12]; point++) {
        point->pos.x += dx;
        point->pos.y += dy;
        point->pos.z += dz;
    }
}

/* forward, up and side from the hull points, the level heading, the speed sideways, and the four collision balls */
void Craft_UpdateAxes(Craft *craft) {
    f32 x;
    f32 y;
    f32 z;
    f32 d;
    f32 n;

    craft->forwardX = craft->hull[HULL_FRONT_TOP].pos.x - craft->hull[HULL_REAR_TOP].pos.x;
    craft->forwardY = craft->hull[HULL_FRONT_TOP].pos.y - craft->hull[HULL_REAR_TOP].pos.y;
    craft->forwardZ = craft->hull[HULL_FRONT_TOP].pos.z - craft->hull[HULL_REAR_TOP].pos.z;
    d = 1.0f / sqrtf(craft->forwardX * craft->forwardX + craft->forwardY * craft->forwardY + craft->forwardZ * craft->forwardZ);
    craft->forwardX *= d;
    craft->forwardY *= d;
    craft->forwardZ *= d;
    craft->upX = craft->hull[HULL_REAR_TOP].pos.x - (craft->hull[HULL_REAR_RIGHT].pos.x + craft->hull[HULL_REAR_LEFT].pos.x) * 0.5;
    craft->upY = craft->hull[HULL_REAR_TOP].pos.y - (craft->hull[HULL_REAR_RIGHT].pos.y + craft->hull[HULL_REAR_LEFT].pos.y) * 0.5;
    craft->upZ = craft->hull[HULL_REAR_TOP].pos.z - (craft->hull[HULL_REAR_RIGHT].pos.z + craft->hull[HULL_REAR_LEFT].pos.z) * 0.5;
    craft->sideX = craft->upY * craft->forwardZ - craft->upZ * craft->forwardY;
    craft->sideY = craft->upZ * craft->forwardX - craft->upX * craft->forwardZ;
    craft->sideZ = craft->upX * craft->forwardY - craft->upY * craft->forwardX;
    d = 1.0f / sqrtf(craft->sideX * craft->sideX + craft->sideY * craft->sideY + craft->sideZ * craft->sideZ);
    craft->sideX *= d;
    craft->sideY *= d;
    craft->sideZ *= d;
    craft->upX = craft->forwardY * craft->sideZ - craft->forwardZ * craft->sideY;
    craft->upY = craft->forwardZ * craft->sideX - craft->forwardX * craft->sideZ;
    craft->upZ = craft->forwardX * craft->sideY - craft->forwardY * craft->sideX;
    d = craft->forwardX * craft->forwardX + craft->forwardZ * craft->forwardZ;
    if (d != 0) {
        d = 1.0f / sqrtf(d);
        n = craft->forwardX * d;
        craft->levelForwardX = n;
        craft->levelSideZ = -n;
        n = craft->forwardZ * d;
        craft->levelForwardZ = n;
        craft->levelSideX = n;
    }
    d = 1.0f - craft->sideY * craft->sideY;
    if (d > 0.0f) {
        craft->sideSpeed = (craft->moveX * craft->sideX + craft->moveZ * craft->sideZ) / sqrtf(d);
    }
    x = craft->posX + craft->upX * 2.0f;
    y = craft->posY + craft->upY * 2.0f;
    z = craft->posZ + craft->upZ * 2.0f;
    d = craft->balls[0].pos.x;
    n = craft->forwardX * 27.0f + x;
    craft->balls[0].pos.x = n;
    craft->balls[0].vel.x = n - d;
    d = craft->balls[0].pos.y;
    n = craft->forwardY * 27.0f + y;
    craft->balls[0].pos.y = n;
    craft->balls[0].vel.y = n - d;
    d = craft->balls[0].pos.z;
    n = craft->forwardZ * 27.0f + z;
    craft->balls[0].pos.z = n;
    craft->balls[0].vel.z = n - d;
    d = craft->balls[1].pos.x;
    n = craft->forwardX * 9.0f + x;
    craft->balls[1].pos.x = n;
    craft->balls[1].vel.x = n - d;
    d = craft->balls[1].pos.y;
    n = craft->forwardY * 9.0f + y;
    craft->balls[1].pos.y = n;
    craft->balls[1].vel.y = n - d;
    d = craft->balls[1].pos.z;
    n = craft->forwardZ * 9.0f + z;
    craft->balls[1].pos.z = n;
    craft->balls[1].vel.z = n - d;
    d = craft->balls[2].pos.x;
    n = craft->forwardX * -9.0f + x;
    craft->balls[2].pos.x = n;
    craft->balls[2].vel.x = n - d;
    d = craft->balls[2].pos.y;
    n = craft->forwardY * -9.0f + y;
    craft->balls[2].pos.y = n;
    craft->balls[2].vel.y = n - d;
    d = craft->balls[2].pos.z;
    n = craft->forwardZ * -9.0f + z;
    craft->balls[2].pos.z = n;
    craft->balls[2].vel.z = n - d;
    d = craft->balls[3].pos.x;
    n = craft->forwardX * -27.0f + x;
    craft->balls[3].pos.x = n;
    craft->balls[3].vel.x = n - d;
    d = craft->balls[3].pos.y;
    n = craft->forwardY * -27.0f + y;
    craft->balls[3].pos.y = n;
    craft->balls[3].vel.y = n - d;
    d = craft->balls[3].pos.z;
    n = craft->forwardZ * -27.0f + z;
    craft->balls[3].pos.z = n;
    craft->balls[3].vel.z = n - d;
}

/* link lengths in the form the solver uses */
void Rider_InitLinkLengths(Craft *craft) {
    f32 scale;
    s32 i;

    scale = 0.5f / (gLinkSoftness * 17.0f + 1.0f);
    for (i = 0; i < 22; i++) {
        craft->links[i].len = sqrtf(gRiderLinkLengthsSq[i]) * scale;
    }
}

/* read the rider's tables. A player's values lie between a low and a high one, set by the machine settings
   (0 to 11); the computer has its own tables. */
void Craft_LoadStats(Craft *craft) {
    f32 t;
    s32 i;

    if (craft->computerStats != 0) {
        craft->crossKeepNear = D_800D9440[craft->statsRider];
        craft->crossKeepFar = D_800D9450[craft->statsRider];
        craft->sideKeepBase = gSideSlipAi[craft->statsRider];
    } else {
        craft->crossKeepNear = D_800D9420[craft->statsRider];
        craft->crossKeepFar = D_800D9430[craft->statsRider];
        craft->sideKeepBase = (gSideSlip11[craft->statsRider] - gSideSlip0[craft->statsRider]) * craft->grip / 11.0f + gSideSlip0[craft->statsRider];
    }
    craft->sideKeep = craft->sideKeepBase;
    craft->wakeDepth = gWakeDepth[craft->riderId];
    craft->pitchLoss = D_800D93D0[craft->statsRider];
    craft->pitchForward = gPitchForceForward[craft->statsRider];
    craft->pitchBack = gPitchForceBack[craft->statsRider];
    craft->slowSteerSpeed = gSlowSteerSpeed[craft->statsRider];
    craft->slowSteerGain = gSlowSteerBoost[craft->statsRider];
    if (craft->computerStats != 0) {
        craft->maxSteerAngle = gSteerAngleAi[craft->statsRider];
        craft->rollGain = craft->rollGainBase = gCraftLeanAi[craft->statsRider];
        craft->leanGain = gRiderLeanAi[craft->statsRider];
    } else {
        craft->maxSteerAngle = (gSteerAngle11[craft->statsRider] - gSteerAngle0[craft->statsRider]) * craft->handling / 11.0f + gSteerAngle0[craft->statsRider];
        craft->rollGain = craft->rollGainBase = (gCraftLean11[craft->statsRider] - gCraftLean0[craft->statsRider]) * craft->grip / 11.0f + gCraftLean0[craft->statsRider];
        craft->leanGain = (gRiderLean11[craft->statsRider] - gRiderLean0[craft->statsRider]) * craft->grip / 11.0f + gRiderLean0[craft->statsRider];
    }
    t = craft->engine / 11.0f;
    if (craft->computerStats != 0) {
        craft->lowSpeedRatio = gStartThrustAi[craft->statsRider];
        craft->highSpeedRatio = gTopThrustAi[craft->statsRider];
        craft->peakSpeed = (100.0f - gFullThrustSpeedAi[craft->statsRider]) / 1.8f / 5.0f * t + gFullThrustSpeedAi[craft->statsRider] / 1.8f / 5.0f;
        craft->peakThrust = gThrustAi[craft->statsRider];
        craft->maxThrust = gPowerThrustAi[craft->statsRider] + craft->peakThrust;
    } else {
        craft->lowSpeedRatio = (gStartThrust11[craft->statsRider] - gStartThrust0[craft->statsRider]) * t + gStartThrust0[craft->statsRider];
        craft->highSpeedRatio = (gTopThrust11[craft->statsRider] - gTopThrust0[craft->statsRider]) * t + gTopThrust0[craft->statsRider];
        craft->peakSpeed = (100.0f - gFullThrustSpeed[craft->statsRider]) / 1.8f / 5.0f * t + gFullThrustSpeed[craft->statsRider] / 1.8f / 5.0f;
        craft->peakThrust = (gThrust11[craft->statsRider] - gThrust0[craft->statsRider]) * craft->grip / 11.0f + gThrust0[craft->statsRider];
        craft->maxThrust = gPowerThrust[craft->statsRider] + craft->peakThrust;
    }
    craft->standstillThrust = craft->peakThrust * craft->lowSpeedRatio;
    if (craft->peakSpeed != 0.0f) {
        craft->lowCurveScale = 2048.0f / craft->peakSpeed;
        craft->lowCurveDepth = (1.0f - craft->lowSpeedRatio) * 0.5f;
    }
    t = 11.111112f - craft->peakSpeed;
    if (t != 0.0f) {
        craft->highCurveScale = 1024.0f / t;
        craft->highCurveDepth = 1.0f - craft->highSpeedRatio;
    }
    Body_SetSlide(craft, craft->posX, craft->posY, craft->posZ);
    for (i = 11; i >= 0; i--) {
        craft->savedCrossKeep[i] = craft->hull[i].crossKeep;
    }
}

/* place a craft at rest with its rider ready. recordShift: remember how far it was moved, for the wake. */
void Craft_Reset(s32 craftId, MtxF *mtx, s32 recordShift) {
    Craft *craft;
    Particle *point;
    Joint *joint;
    f32 x;
    f32 y;
    f32 z;
    MtxF m;
    s32 i;
    f32 *lengths;
    s32 now;

    craft = &gCrafts[craftId];
    if (recordShift != 0) {
        craft->prevPosX = craft->posX;
        craft->prevPosZ = craft->posZ;
    } else {
        craft->shiftX = craft->shiftZ = 0;
    }
    point = craft->points;
    for (i = 0; i < 12; i++, point++) {
        point->pos.x = gHullShape[i][0];
        point->pos.y = gHullShape[i][1];
        point->pos.z = gHullShape[i][2];
    }
    Body_Reset(craft);
    Mtx_ToFloat(mtx, &m);
    x = craft->posX;
    y = craft->posY;
    z = craft->posZ;
    craft->posX = m.m[0][0] * x + m.m[1][0] * y + m.m[2][0] * z + m.m[3][0];
    craft->posY = m.m[0][1] * x + m.m[1][1] * y + m.m[2][1] * z + m.m[3][1];
    craft->posZ = m.m[0][2] * x + m.m[1][2] * y + m.m[2][2] * z + m.m[3][2];
    if (recordShift != 0) {
        craft->shiftX = craft->posX - craft->prevPosX;
        craft->shiftZ = craft->posZ - craft->prevPosZ;
    }
    for (i = 11; i >= 0; i--) {
        x = craft->hull[i].pos.x;
        y = craft->hull[i].pos.y;
        z = craft->hull[i].pos.z;
        craft->hull[i].pos.x = m.m[0][0] * x + m.m[1][0] * y + m.m[2][0] * z + m.m[3][0];
        craft->hull[i].pos.y = m.m[0][1] * x + m.m[1][1] * y + m.m[2][1] * z + m.m[3][1];
        craft->hull[i].pos.z = m.m[0][2] * x + m.m[1][2] * y + m.m[2][2] * z + m.m[3][2];
    }
    craft->frameSpeed = craft->topSpeed = craft->velX = craft->velY = craft->velZ = craft->accelX = craft->accelY = craft->accelZ =
        craft->pad.x = craft->pad.y = craft->pad.held = craft->pad.pressed = craft->cont.stick_x = craft->cont.stick_y =
        craft->cont.button = craft->riderWasInWater = craft->riderInWater = craft->steer = craft->dolphinAnim = craft->dolphinFrame = craft->animFrame = craft->idleFrames =
        craft->hangFrames = craft->stuckFrames = craft->agroundFrames = craft->podiumLoops = craft->landingTimer = craft->stuntActive = craft->throwTimer = craft->fallTimer =
        craft->crossKeepSaved = craft->fallState = craft->leftQuarterTurns = craft->rightQuarterTurns = craft->unk1444 = craft->thrust = craft->sideSpeed = craft->blend = 0;
    craft->upsideDown = craft->wasUpsideDown = 0;
    craft->resultDelay = 10;
    craft->resultAnim = -1;
    craft->lastStickDir = STICK_UP;
    craft->airStunt = AIR_STUNT_NONE;
    craft->wantedStunt = craft->stunt = STUNT_NONE;
    craft->crouch = 1.0f;
    now = gFrameCounter;
    craft->swimTime = craft->jumpWaveFrame = craft->recordWaveFrame = -1;
    craft->enteredWater = craft->leftWater = 0;
    craft->inWater = craft->wasInWater = 1;
    craft->wetPoints = 8;
    craft->power = 1.0f;
    craft->lastLeftFrame = craft->lastRightFrame = craft->lastUpFrame = craft->lastDownFrame = craft->lastPullFrame = now;
    craft->pelvisRest = 34.11f;
    craft->anim = ANIM_RIDE;
    Craft_UpdateAxes(craft);
    craft->steerForwardX = craft->forwardX;
    craft->steerForwardY = craft->forwardY;
    craft->steerForwardZ = craft->forwardZ;
    craft->steerSideX = craft->steerSideY = craft->steerSideZ = 0;
    craft->barsSprung = 1;
    x = craft->posX + 2.0f * craft->upX;
    y = craft->posY + 2.0f * craft->upY;
    z = craft->posZ + 2.0f * craft->upZ;
    craft->balls[0].pos.x = craft->forwardX * 27.0f + x;
    craft->balls[0].pos.y = craft->forwardY * 27.0f + y;
    craft->balls[0].pos.z = craft->forwardZ * 27.0f + z;
    craft->balls[1].pos.x = craft->forwardX * 9.0f + x;
    craft->balls[1].pos.y = craft->forwardY * 9.0f + y;
    craft->balls[1].pos.z = craft->forwardZ * 9.0f + z;
    craft->balls[2].pos.x = craft->forwardX * -9.0f + x;
    craft->balls[2].pos.y = craft->forwardY * -9.0f + y;
    craft->balls[2].pos.z = craft->forwardZ * -9.0f + z;
    craft->balls[3].pos.x = craft->forwardX * -27.0f + x;
    craft->balls[3].pos.y = craft->forwardY * -27.0f + y;
    craft->balls[3].pos.z = craft->forwardZ * -27.0f + z;
    craft->balls[0].vel.x = 0.0f;
    craft->balls[0].vel.y = 0.0f;
    craft->balls[0].vel.z = 0.0f;
    craft->balls[1].vel.x = 0.0f;
    craft->balls[1].vel.y = 0.0f;
    craft->balls[1].vel.z = 0.0f;
    craft->balls[2].vel.x = 0.0f;
    craft->balls[2].vel.y = 0.0f;
    craft->balls[2].vel.z = 0.0f;
    craft->balls[3].vel.x = 0.0f;
    craft->balls[3].vel.y = 0.0f;
    craft->balls[3].vel.z = 0.0f;
    for (joint = &craft->joints[JOINT_BOW]; joint >= craft->joints; joint--) {
        joint->vel.x = joint->vel.y = joint->vel.z = 0.0f;
    }
    craft->prevPose = 0;
    craft->curPose = 1;
    craft->blendPose = 2;
    craft->anim = craft->nextAnim = -1;
    if (gScreen == 1 && craft->ridesDolphin == 0) {
        Rider_StartAnim(craftId, ANIM_WAIT_FOR_START, 0x38, 1.0f, 0);
    } else if (gScreen == 0x15) {
        Rider_StartAnim(craftId, D_801C2C70[craftId][0] + ANIM_PODIUM_1, 0, 1.0f, 0);
    } else {
        Rider_StartAnim(craftId, ANIM_RIDE, 0, 1.0f, 0);
    }
    craft->animFrame = Rider_BuildPose(craftId, craft->poses[craft->curPose], craft->anim, craft->animFrame) - 1;
    Rider_PoseToJointPositions(craft->poses[craft->curPose], craft->joints);
    craft->seatVelX = craft->seatVelY = craft->seatVelZ = 0;
    craft->seatAccelX = craft->seatAccelY = craft->seatAccelZ = 0;
    craft->unkC08 = 0;
    craft->seatX = craft->posX + -26.9998535 * craft->forwardX + 0.1806645 * craft->upX;
    craft->seatY = craft->posY + -26.9998535 * craft->forwardY + 0.1806645 * craft->upY;
    craft->seatZ = craft->posZ + -26.9998535 * craft->forwardZ + 0.1806645 * craft->upZ;
    craft->smoothPelvisHeight = 34.11f;
    craft->smoothPelvisForward = -27.300001f;
    craft->pelvisHeight = 34.11f;
    craft->ponytail[0].pos.x = craft->joints[JOINT_HEAD].pos.x + 2.0f * craft->poses[craft->curPose][PART_HEAD].up.x + (craft->ponytail[0].at.x = craft->poses[craft->curPose][PART_HEAD].at.x) * -2.1f;
    craft->ponytail[0].pos.y = craft->joints[JOINT_HEAD].pos.y + 2.0f * craft->poses[craft->curPose][PART_HEAD].up.y + (craft->ponytail[0].at.y = craft->poses[craft->curPose][PART_HEAD].at.y) * -2.1f;
    craft->ponytail[0].pos.z = craft->joints[JOINT_HEAD].pos.z + 2.0f * craft->poses[craft->curPose][PART_HEAD].up.z + (craft->ponytail[0].at.z = craft->poses[craft->curPose][PART_HEAD].at.z) * -2.1f;
    if (craftId == gPlayer1Craft) {
        if (gAlternateSuit[0] != 0) {
            lengths = gPonytailLengthsAlt;
        } else {
            lengths = gPonytailLengths;
        }
    } else if (craftId == gPlayer2Craft) {
        if (gAlternateSuit[1] != 0) {
            lengths = gPonytailLengthsAlt;
        } else {
            lengths = gPonytailLengths;
        }
    } else {
        lengths = gPonytailLengths;
    }
    /* reads the table one entry too far on (Rider_UpdatePonytail uses i - 1); the first frame corrects it */
    for (i = 1; i < 6; i++) {
        craft->ponytail[i].pos.x = craft->ponytail[i - 1].pos.x - lengths[i] * (craft->ponytail[i].at.x = craft->poses[craft->curPose][PART_HEAD].at.x);
        craft->ponytail[i].pos.y = craft->ponytail[i - 1].pos.y - lengths[i] * (craft->ponytail[i].at.y = craft->poses[craft->curPose][PART_HEAD].at.y);
        craft->ponytail[i].pos.z = craft->ponytail[i - 1].pos.z - lengths[i] * (craft->ponytail[i].at.z = craft->poses[craft->curPose][PART_HEAD].at.z);
        craft->ponytail[i].up.x = craft->poses[craft->curPose][PART_HEAD].up.x;
        craft->ponytail[i].up.y = craft->poses[craft->curPose][PART_HEAD].up.y;
        craft->ponytail[i].up.z = craft->poses[craft->curPose][PART_HEAD].up.z;
        craft->ponytailVel[i].x = craft->ponytailVel[i].y = craft->ponytailVel[i].z = 0.0f;
    }
}

/* set up one craft: constants, points, springs, links and collision balls */
void Craft_Init(s32 craftId, MtxF *mtx) {
    Craft *craft;
    s32 i;
    Link *link;
    s32 pad;

    if (gCourseID == DOLPHIN_PARK && gDolphinUnlocked != 0 && gGameMode != 0xB
        && (gRideDolphin != 0 || (gScreen == 0 && gDolphinDemo != 0))) {
        craft = gCrafts;
        craft += craftId;
        craft->ridesDolphin = 1;
    } else {
        craft = gCrafts;
        craft += craftId;
        craft->ridesDolphin = 0;
    }
    if (gScreen == 0 || gScreen == 8) {
        craft->statsRider = 0;
    } else {
        craft->statsRider = craft->riderId;
    }
    craft->gravity = gCraftGravity;
    craft->velocityKeep = gCraftVelocityKeep;
    craft->sinkKeep = gSinkKeepCentred;
    craft->lift = gCraftLift;
    craft->liftLimit = gCraftLiftLimit;
    craft->springSoftness = gCraftSoftness;
    craft->iterations = gCraftIterations;
    craft->lastPoint = 0xB;
    craft->lastSpring = 0x41;
    craft->points = craft->hull;
    craft->springs = craft->hullSprings;
    craft->springLengths = craft->hullLengths;
    Craft_Reset(craftId, mtx, 0);
    Body_ConnectPoints(craft, 0, 0xB);
    Body_MeasureSprings(craft);
    craft->balls[0].pt[0] = &craft->hull[HULL_BOW_TOP];
    craft->balls[0].pt[1] = &craft->hull[HULL_BOW_LEFT];
    craft->balls[0].pt[2] = &craft->hull[HULL_BOW_RIGHT];
    craft->balls[1].pt[0] = &craft->hull[HULL_FRONT_TOP];
    craft->balls[1].pt[1] = &craft->hull[HULL_FRONT_LEFT];
    craft->balls[1].pt[2] = &craft->hull[HULL_FRONT_RIGHT];
    craft->balls[2].pt[0] = &craft->hull[HULL_REAR_TOP];
    craft->balls[2].pt[1] = &craft->hull[HULL_REAR_LEFT];
    craft->balls[2].pt[2] = &craft->hull[HULL_REAR_RIGHT];
    craft->balls[3].pt[0] = &craft->hull[HULL_STERN_TOP];
    craft->balls[3].pt[1] = &craft->hull[HULL_STERN_LEFT];
    craft->balls[3].pt[2] = &craft->hull[HULL_STERN_RIGHT];
    Craft_LoadStats(craft);
    link = craft->links;
    for (i = 0; i < 22; i++, link++) {
        link->a = &craft->joints[gRiderLinks[i][0]];
        link->b = &craft->joints[gRiderLinks[i][1]];
    }
    Rider_InitLinkLengths(craft);
}

/* once per frame before the physics: gravity, drag, power, steering angle, pitch and roll from the controls and from
   the state of the rider; also starts and ends the stunts in the air */
void Craft_UpdateParams(s32 craftId) {
    Craft *craft;
    f32 f;
    RaceRider *racer;
    f32 t;
    f32 d;
    s32 i;
    Craft *first;
    Craft *second;

    if (gScreen == 4) {
        gCrafts[craftId].statsRider = gCrafts[craftId].riderId;
        Craft_LoadStats(&gCrafts[craftId]);
    }
    craft = &gCrafts[craftId];
    racer = &gRaceRiders[craftId];
    if (racer->inDragZone != 0) {
        craft->velocityKeep = gCraftVelocityKeepSlow;
    } else {
        craft->velocityKeep = gCraftVelocityKeep;
    }
    if (craft->pad.held & BUTTON_SLIDE) {
        craft->sideKeep = craft->sideKeepBase * 0.2f + 0.8f;
    } else if (craft->fallState != 0) {
        if (craft->fallState == 1) {
            craft->sideKeep = 0.999f;
        } else {
            craft->sideKeep = (1.0f - craft->sideKeepBase) * gTippingSideKeep + craft->sideKeepBase;
        }
        craft->rollGain = craft->rollGainBase * 0.01f;
    } else {
        f = craft->sideKeepBase - craft->sideKeep;
        if (f < -0.01f) {
            f = -0.01f;
        } else if (f > 0.01f) {
            f = 0.01f;
        }
        craft->sideKeep += f;
        craft->rollGain = craft->rollGainBase;
    }
    if (craft->anim == ANIM_HANDSTAND) {
        f = 0.1f;
    } else if (craft->anim == ANIM_RIDE_BACKWARDS) {
        f = 0.15f;
    } else if (craft->anim == ANIM_STAND) {
        f = 0.2f;
    } else {
        f = 1;
    }
    i = craft->statsRider;
    craft->buoyThrowLimit = gThrowImpactFloat[i] * f;
    craft->postThrowLimit = gThrowImpactPost[i] * f;
    craft->wallThrowLimit = gThrowImpactWall[i] * f;
    craft->groundThrowLimit = gThrowImpactGround[i] * f;
    craft->boxThrowLimit = gThrowImpactBox[i] * f;
    craft->craftThrowLimit = gThrowImpactCraft[i] * f;
    if ((craft->pad.pressed & BUTTON_CROUCH) && craft->anim == ANIM_RIDE && craft->crouch == 1.0f) {
        craft->crouch = 0.9f;
    }
    if (craft->statsRider == MARINER) {
        if (craft->inWater != 0) {
            f = gCraftGravity;
        } else {
            f = 1.2f * gCraftGravity;
        }
    } else if (craft->statsRider == STEWART) {
        if (craft->inWater != 0) {
            f = gCraftGravity;
        } else {
            f = 0.9f * gCraftGravity;
        }
    } else {
        f = gCraftGravity;
    }
    if (craft->anim == ANIM_THROWN) {
        f *= 0.7f;
    }
    if (craft->crouch < 1.0f) {
        f *= (1.0f - craft->crouch) * 7.5f + 1.0f;
    }
    craft->gravity = f;
    if (craft->frameSpeed >= craft->slowSteerSpeed) {
        craft->steerAngle = craft->maxSteerAngle;
    } else {
        craft->steerAngle = ((1.0f - craft->frameSpeed / craft->slowSteerSpeed) * craft->slowSteerGain + 1.0f) * craft->maxSteerAngle;
    }
    if (racer->timeLeft == 0) {
        craft->power = 0.0f;
    } else {
        if (craft->computerStats != 0) {
            f = gPowerThrustAi[craft->statsRider];
        } else {
            f = gPowerThrust[craft->statsRider];
        }
        craft->powerThrust = racer->power / 5.0f * f;
        if (gPlayers == 2 && gHandicap != 0) {
            if (racer->racePosition != 0) {
                first = &gCrafts[gPlayer1Craft]; second = &gCrafts[gPlayer2Craft];                f = first->posX - second->posX;
                d = f * f;
                f = first->posZ - second->posZ;
                d += f * f;
                if (craft->statsRider == MARINER) {
                    t = 1.05f;
                } else if (craft->statsRider == STEWART) {
                    t = 1.15f;
                } else {
                    t = 1.1f;
                }
                f = sqrtf(d) * (t - 0.9f) / 200.0f + 0.9f;
                if (f > t) {
                    f = t;
                }
            } else {
                f = 0.9;
            }
            craft->power *= f;
            if (craft->statsRider == HAYAMI) {
                craft->steerAngle /= f;
            } else if (craft->statsRider == MARINER) {
                craft->steerAngle /= sqrtf(f);
            } else if (craft->statsRider == STEWART) {
                craft->steerAngle /= f * f;
            } else {
                craft->steerAngle /= f * sqrtf(f);
            }
        }
        if (craft->wetPoints == 12) {
            craft->power *= gSubmergedPower;
        }
    }
    i = craft->pad.x * craft->steerAngle / 70.0f * 4096.0f / 360.0f;
    craft->steerSin = gSinTable[i & 0xFFF];
    craft->steerCos = gSinTable[(i + 0x400) & 0xFFF];
    if (craft->airStunt != AIR_STUNT_NONE) {
        craft->steerSin = 0.0f;
        craft->steerCos = 1.0f;
    }
    if ((craft->frameSpeed < 11.111112f && (craft->anim == ANIM_RIDE || craft->anim == ANIM_CLIMB_ON)) || craft->wallHit != 0) {
        craft->slowTurnForce = gSlowTurnForce[craft->statsRider] * craft->pad.x;
    } else {
        craft->slowTurnForce = 0.0f;
    }
    t = sqrtf(craft->velX * craft->velX + craft->velZ * craft->velZ);
    if (craft->groundHit != 0.0f || craft->boxHit != 0.0f) {
        if (craft->forwardY > 0.8f) {
            craft->pitchForce = craft->pitchForward * 70.0f;
        } else {
            craft->pitchForce = 0.0f;
        }
    } else if (craft->wetPoints == 12 || (craft->anim != ANIM_RIDE && craft->anim != ANIM_DIVE)) {
        craft->pitchForce = 0.0f;
    } else {
        craft->pitchForce = sqrtf(craft->forwardX * craft->forwardX + craft->forwardZ * craft->forwardZ) * craft->pad.y;
        if (craft->pitchForce < 0) {
            craft->pitchForce *= craft->pitchBack;
        } else {
            craft->pitchForce *= craft->pitchForward;
            if (craft->inWater != 0) {
                craft->pitchForce *= 0.5f;
            }
            craft->pitchForce *= 1.0f - 0.25f * craft->pad.x * craft->pad.x / 4900.0f;
        }
        if (t < 16.666668f) {
            f = t / 16.666668f;
            if (f < 0.7f) {
                f = 0.7f;
            }
            craft->pitchForce *= f;
        }
    }
    if (t < 16.666668f) {
        f = 1.0f - t / 16.666668f;
        craft->slowRollForce = gSlowRollScale * f * craft->pad.x;
    } else {
        craft->slowRollForce = 0.0f;
    }
    if (craft->ridesDolphin != 0) {
        craft->floatLevel = gWaterLevel - 10.0f;
    } else {
        if (t < 33.333336f) {
            craft->floatLevel = gWaterLevel + gFloatRise * (t / 33.333336f);
        } else {
            craft->floatLevel = gWaterLevel + gFloatRise;
        }
        if (craft->riderId == MARINER) {
            craft->floatLevel -= 5.0f;
        } else if (craft->riderId == STEWART) {
            craft->floatLevel += 2.0f;
        }
    }
    craft->wasUpsideDown = craft->upsideDown;
    if (craft->upY < 0.0f) {
        craft->upsideDown = 1;
    } else {
        craft->upsideDown = 0;
    }
    if (craft->wasUpsideDown != craft->upsideDown &&craft->anim == ANIM_RIDE) {
        craft->flips++;
    }
    if (craft->anim == ANIM_RIDE || craft->anim == ANIM_DIVE) {
        switch (craft->airStunt) {
        case AIR_STUNT_NONE:
            if (craft->wetPoints == 0 && craft->frameSpeed > 33.333336f && craft->throttle != 0) {
                if (craft->cont.stick_x < -69) {
                    if (gFrameCounter - craft->lastRightFrame < gStuntInputFrames || craft->wantedStunt == STUNT_ROLL_LEFT) {
                        craft->wantedStunt = STUNT_NONE;
                        craft->airStunt = AIR_STUNT_ROLL_LEFT;
                        craft->stuntTorque = -gRollForce[craft->statsRider];
                        if (craft->stuntActive == 0) {
                            craft->flips = 0;
                            craft->airFrames = 0;
                            craft->stuntActive = 1;
                            craft->stuntTurn = 0.0f;
                        }
                        craft->dolphinAnim = 3;
                        craft->dolphinFrame = 0;
                    }
                } else if (craft->cont.stick_x > 69) {
                    if (gFrameCounter - craft->lastLeftFrame < gStuntInputFrames || craft->wantedStunt == STUNT_ROLL_RIGHT) {
                        craft->wantedStunt = STUNT_NONE;
                        craft->airStunt = AIR_STUNT_ROLL_RIGHT;
                        craft->stuntTorque = gRollForce[craft->statsRider];
                        if (craft->stuntActive == 0) {
                            craft->flips = 0;
                            craft->airFrames = 0;
                            craft->stuntActive = 1;
                            craft->stuntTurn = 0.0f;
                        }
                        craft->dolphinAnim = 3;
                        craft->dolphinFrame = 0;
                    }
                } else if (craft->cont.stick_y < -69) {
                    if (gFrameCounter - craft->lastUpFrame < gStuntInputFrames || craft->wantedStunt == STUNT_BACKFLIP) {
                        craft->wantedStunt = STUNT_NONE;
                        craft->airStunt = AIR_STUNT_BACKFLIP;
                        craft->stuntTorque = gFlipForce[craft->statsRider];
                        if (craft->stuntActive == 0) {
                            craft->flips = 0;
                            craft->airFrames = 0;
                            craft->stuntActive = 1;
                            craft->stuntTurn = 0.0f;
                        }
                        craft->dolphinAnim = 3;
                        craft->dolphinFrame = 0;
                    }
                } else if (craft->cont.stick_y > 69) {
                    if (gFrameCounter - craft->lastDownFrame < gStuntInputFrames) {
                        craft->airStunt = AIR_STUNT_DIVE;
                        craft->diveTimer = 0;
                        if (craft->stuntActive == 0) {
                            craft->flips = 0;
                            craft->airFrames = 0;
                            craft->stuntActive = 1;
                            craft->stuntTurn = 0.0f;
                        }
                    }
                }
            }
            break;
        case AIR_STUNT_ROLL_LEFT:
            if (craft->cont.stick_x >= -69 || ((craft->groundHit != 0.0f || craft->boxHit != 0.0f) && craft->airFrames >= 6)) {
                craft->airStunt = AIR_STUNT_NONE;
                craft->landingTimer = -1;
            } else {
                craft->pad.x = 0;
            }
            break;
        case AIR_STUNT_ROLL_RIGHT:
            if (craft->cont.stick_x <= 69 || ((craft->groundHit != 0.0f || craft->boxHit != 0.0f) && craft->airFrames >= 6)) {
                craft->airStunt = AIR_STUNT_NONE;
                craft->landingTimer = -1;
            } else {
                craft->pad.x = 0;
            }
            break;
        case AIR_STUNT_DIVE:
            if (craft->wetPoints >= 8) {
                craft->diveTimer++;
                if (craft->diveTimer > D_800D4948) {
                    craft->airStunt = AIR_STUNT_NONE;
                }
            }
            if (craft->cont.stick_y <= 69) {
                craft->airStunt = AIR_STUNT_NONE;
            }
            break;
        case AIR_STUNT_BACKFLIP:
            if (craft->cont.stick_y >= -69 || ((craft->groundHit != 0.0f || craft->boxHit != 0.0f) && craft->airFrames >= 6)) {
                craft->airStunt = AIR_STUNT_NONE;
                craft->landingTimer = -1;
            } else {
                craft->pad.y = 0;
            }
            break;
        }
    } else if (craft->airStunt != AIR_STUNT_NONE) {
        craft->airStunt = AIR_STUNT_NONE;
        craft->landingTimer = -1;
    }
    craft->prevPosX = craft->posX;
    craft->prevPosY = craft->posY;
    craft->prevPosZ = craft->posZ;
    if (craft->groundHit + craft->boxHit + craft->wallHit + craft->craftHit + craft->postHit + craft->objectHit + craft->buoyHit != 0.0f) {
        Craft_RepairPoints(craftId);
    }
    if (gRiderControl != 0) {
        craft->onRamp = 0;
        craft->groundHit = craft->boxHit = craft->wallHit = craft->craftHit = craft->postHit = craft->objectHit = craft->buoyHit = 0.0f;
        craft->hitNormal.x = craft->hitNormal.y = craft->hitNormal.z = 0.0f;
    }
}

/* one of the physics steps of a frame: engine, pitch, roll, stunt and water forces, then the collisions, then the body */
void Craft_StepPhysics(s32 craftId) {
    Craft *craft;
    f32 v;
    f32 s;
    f32 t;
    Particle *point;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    craft = &gCrafts[craftId];
    if (craft->stuckFrames >= 40) {
        t = craft->maxThrust;
    } else if (craft->groundHit != 0.0f) {
        t = craft->maxThrust * gGroundThrust;
    } else {
        if (craft->speed >= 11.111112f) {
            t = craft->highSpeedRatio * craft->peakThrust;
        } else if (craft->speed >= craft->peakSpeed) {
            i = (craft->speed - craft->peakSpeed) * craft->highCurveScale;
            t = (1.0f - (1.0f - gSinTable[(i + 0x400) & 0xFFF]) * craft->highCurveDepth) * craft->peakThrust;
        } else {
            i = (craft->peakSpeed - craft->speed) * craft->lowCurveScale;
            t = (1.0f - (1.0f - gSinTable[(i + 0x400) & 0xFFF]) * craft->lowCurveDepth) * craft->peakThrust;
        }
        t += craft->powerThrust;
        s = sqrtf(1.0f - craft->forwardY * craft->forwardY);
        t *= s;
        if (!((*(s32 *) &craft->hull[HULL_STERN_LEFT].flags | *(s32 *) &craft->hull[HULL_STERN_RIGHT].flags) & 1)) {
            t *= gSternOutThrust;
        }
        t *= craft->power;
    }
    if (craft->throttle != 0) {
        craft->thrust = t;
    } else if (craft->thrust > gThrustDecay && craft->anim != ANIM_THROWN) {
        craft->thrust -= gThrustDecay;
    } else {
        craft->thrust = 0.0f;
    }
    craft->steerForwardX = craft->steerCos * craft->forwardX;
    craft->steerForwardY = craft->steerCos * craft->forwardY;
    craft->steerForwardZ = craft->steerCos * craft->forwardZ;
    craft->steerSideX = craft->steerSin * craft->sideX;
    craft->steerSideY = craft->steerSin * craft->sideY;
    craft->steerSideZ = craft->steerSin * craft->sideZ;
    x = craft->steerForwardX + craft->steerSideX;
    y = craft->steerForwardY + craft->steerSideY;
    z = craft->steerForwardZ + craft->steerSideZ;
    s = x * x + z * z;
    if (s != 0.0f) {
        t = craft->thrust / sqrtf(s);
    } else {
        t = 0.0f;
    }
    x *= t;
    y *= craft->thrust;
    z *= t;
    craft->hull[HULL_STERN_LEFT].vel.x += x;
    craft->hull[HULL_STERN_LEFT].vel.y += y;
    craft->hull[HULL_STERN_LEFT].vel.z += z;
    craft->hull[HULL_STERN_RIGHT].vel.x += x;
    craft->hull[HULL_STERN_RIGHT].vel.y += y;
    craft->hull[HULL_STERN_RIGHT].vel.z += z;
    if (craft->pitchForce != 0.0f) {
        x = craft->joints[JOINT_PELVIS].pos.x - craft->posX;
        y = craft->joints[JOINT_PELVIS].pos.y - craft->posY;
        z = craft->joints[JOINT_PELVIS].pos.z - craft->posZ;
        t = craft->forwardX * x + y * craft->forwardY + z * craft->forwardZ;
        x -= t * craft->forwardX;
        y -= t * craft->forwardY;
        z -= t * craft->forwardZ;
        s = 1.0f / sqrtf(x * x + y * y + z * z);
        x *= s;
        y *= s;
        z *= s;
        t = craft->upX * x + y * craft->upY + z * craft->upZ;
        t *= t;
        if (t > 1.0f) {
            t = 1.0f;
        }
        t = (1.0f - sqrtf(1.0f - t * t) * craft->pitchLoss) * craft->pitchForce;
        x *= t;
        y *= t;
        z *= t;
        craft->hull[HULL_FRONT_LEFT].vel.x -= x;
        craft->hull[HULL_FRONT_LEFT].vel.y -= y;
        craft->hull[HULL_FRONT_LEFT].vel.z -= z;
        craft->hull[HULL_FRONT_RIGHT].vel.x -= x;
        craft->hull[HULL_FRONT_RIGHT].vel.y -= y;
        craft->hull[HULL_FRONT_RIGHT].vel.z -= z;
        craft->hull[HULL_REAR_LEFT].vel.x += x;
        craft->hull[HULL_REAR_LEFT].vel.y += y;
        craft->hull[HULL_REAR_LEFT].vel.z += z;
        craft->hull[HULL_REAR_RIGHT].vel.x += x;
        craft->hull[HULL_REAR_RIGHT].vel.y += y;
        craft->hull[HULL_REAR_RIGHT].vel.z += z;
        x *= 3.0f;
        y *= 3.0f;
        z *= 3.0f;
        craft->hull[HULL_BOW_LEFT].vel.x -= x;
        craft->hull[HULL_BOW_LEFT].vel.y -= y;
        craft->hull[HULL_BOW_LEFT].vel.z -= z;
        craft->hull[HULL_BOW_RIGHT].vel.x -= x;
        craft->hull[HULL_BOW_RIGHT].vel.y -= y;
        craft->hull[HULL_BOW_RIGHT].vel.z -= z;
        craft->hull[HULL_STERN_LEFT].vel.x += x;
        craft->hull[HULL_STERN_LEFT].vel.y += y;
        craft->hull[HULL_STERN_LEFT].vel.z += z;
        craft->hull[HULL_STERN_RIGHT].vel.x += x;
        craft->hull[HULL_STERN_RIGHT].vel.y += y;
        craft->hull[HULL_STERN_RIGHT].vel.z += z;
    }
    if (craft->anim == ANIM_THROWN) {
        if (craft->upY < 0.6f && craft->upY > -0.6f && ((craft->frameSpeed < 8.333334f && craft->wetPoints >= 4) || craft->swimTime >= gSwimTimeMin)) {
            v = craft->gravity;
            craft->hull[HULL_STERN_TOP].vel.y += gEmptyCraftLift;
            craft->hull[HULL_BOW_TOP].vel.y += gEmptyCraftLift;
            craft->hull[HULL_FRONT_TOP].vel.y += gEmptyCraftLift;
            craft->hull[HULL_REAR_TOP].vel.y += gEmptyCraftLift;
        } else {
            v = craft->gravity * 0.6666667f;
            craft->hull[HULL_STERN_TOP].vel.y += v;
            craft->hull[HULL_BOW_TOP].vel.y += v;
            craft->hull[HULL_FRONT_TOP].vel.y += v;
            craft->hull[HULL_REAR_TOP].vel.y += v;
        }
        craft->hull[HULL_BOW_LEFT].vel.y += v;
        craft->hull[HULL_FRONT_LEFT].vel.y += v;
        craft->hull[HULL_REAR_LEFT].vel.y += v;
        craft->hull[HULL_STERN_LEFT].vel.y += v;
        craft->hull[HULL_BOW_RIGHT].vel.y += v;
        craft->hull[HULL_FRONT_RIGHT].vel.y += v;
        craft->hull[HULL_REAR_RIGHT].vel.y += v;
        craft->hull[HULL_STERN_RIGHT].vel.y += v;
    } else {
        t = craft->rollGain * (craft->sideX * craft->seatVelX + craft->sideY * craft->seatVelY + craft->sideZ * craft->seatVelZ) + craft->slowRollForce;
        v = craft->gravity + t;
        craft->hull[HULL_BOW_LEFT].vel.y += v;
        craft->hull[HULL_FRONT_LEFT].vel.y += v;
        craft->hull[HULL_REAR_LEFT].vel.y += v;
        craft->hull[HULL_STERN_LEFT].vel.y += v;
        v = craft->gravity - t;
        craft->hull[HULL_BOW_RIGHT].vel.y += v;
        craft->hull[HULL_FRONT_RIGHT].vel.y += v;
        craft->hull[HULL_REAR_RIGHT].vel.y += v;
        craft->hull[HULL_STERN_RIGHT].vel.y += v;
    }
    if (craft->slowTurnForce != 0.0f) {
        x = craft->slowTurnForce * craft->sideX;
        y = craft->slowTurnForce * craft->sideY;
        z = craft->slowTurnForce * craft->sideZ;
        craft->hull[HULL_BOW_RIGHT].vel.x -= x;
        craft->hull[HULL_BOW_RIGHT].vel.y -= y;
        craft->hull[HULL_BOW_RIGHT].vel.z -= z;
        craft->hull[HULL_BOW_TOP].vel.x -= x;
        craft->hull[HULL_BOW_TOP].vel.y -= y;
        craft->hull[HULL_BOW_TOP].vel.z -= z;
        craft->hull[HULL_BOW_LEFT].vel.x -= x;
        craft->hull[HULL_BOW_LEFT].vel.y -= y;
        craft->hull[HULL_BOW_LEFT].vel.z -= z;
        craft->hull[HULL_STERN_RIGHT].vel.x += x;
        craft->hull[HULL_STERN_RIGHT].vel.y += y;
        craft->hull[HULL_STERN_RIGHT].vel.z += z;
        craft->hull[HULL_STERN_TOP].vel.x += x;
        craft->hull[HULL_STERN_TOP].vel.y += y;
        craft->hull[HULL_STERN_TOP].vel.z += z;
        craft->hull[HULL_STERN_LEFT].vel.x += x;
        craft->hull[HULL_STERN_LEFT].vel.y += y;
        craft->hull[HULL_STERN_LEFT].vel.z += z;
    }
    if (craft->airStunt == AIR_STUNT_ROLL_LEFT || craft->airStunt == AIR_STUNT_ROLL_RIGHT) {
        x = craft->stuntTorque * craft->sideX;
        y = craft->stuntTorque * craft->sideY;
        z = craft->stuntTorque * craft->sideZ;
        t = craft->gravity * 0.5f;
        craft->hull[HULL_STERN_LEFT].vel.x += x;
        craft->hull[HULL_STERN_LEFT].vel.y += y - t;
        craft->hull[HULL_STERN_LEFT].vel.z += z;
        craft->hull[HULL_REAR_LEFT].vel.x += x;
        craft->hull[HULL_REAR_LEFT].vel.y += y - t;
        craft->hull[HULL_REAR_LEFT].vel.z += z;
        craft->hull[HULL_STERN_RIGHT].vel.x += x;
        craft->hull[HULL_STERN_RIGHT].vel.y += y - t;
        craft->hull[HULL_STERN_RIGHT].vel.z += z;
        craft->hull[HULL_REAR_RIGHT].vel.x += x;
        craft->hull[HULL_REAR_RIGHT].vel.y += y - t;
        craft->hull[HULL_REAR_RIGHT].vel.z += z;
        craft->hull[HULL_STERN_TOP].vel.x -= x;
        craft->hull[HULL_STERN_TOP].vel.y -= y - t;
        craft->hull[HULL_STERN_TOP].vel.z -= z;
        craft->hull[HULL_REAR_TOP].vel.x -= x;
        craft->hull[HULL_REAR_TOP].vel.y -= y - t;
        craft->hull[HULL_REAR_TOP].vel.z -= z;
        craft->hull[HULL_BOW_TOP].vel.y += t;
        craft->hull[HULL_FRONT_TOP].vel.y += t;
    } else if (craft->airStunt == AIR_STUNT_BACKFLIP) {
        x = craft->stuntTorque * craft->upX;
        y = craft->stuntTorque * craft->upY;
        z = craft->stuntTorque * craft->upZ;
        t = craft->gravity * 0.5f;
        craft->hull[HULL_BOW_RIGHT].vel.x += x;
        craft->hull[HULL_BOW_RIGHT].vel.y += y - t;
        craft->hull[HULL_BOW_RIGHT].vel.z += z;
        craft->hull[HULL_BOW_TOP].vel.x += x;
        craft->hull[HULL_BOW_TOP].vel.y += y + t;
        craft->hull[HULL_BOW_TOP].vel.z += z;
        craft->hull[HULL_BOW_LEFT].vel.x += x;
        craft->hull[HULL_BOW_LEFT].vel.y += y - t;
        craft->hull[HULL_BOW_LEFT].vel.z += z;
        craft->hull[HULL_STERN_RIGHT].vel.x -= x;
        craft->hull[HULL_STERN_RIGHT].vel.y -= y + t;
        craft->hull[HULL_STERN_RIGHT].vel.z -= z;
        craft->hull[HULL_STERN_TOP].vel.x -= x;
        craft->hull[HULL_STERN_TOP].vel.y -= y - t;
        craft->hull[HULL_STERN_TOP].vel.z -= z;
        craft->hull[HULL_STERN_LEFT].vel.x -= x;
        craft->hull[HULL_STERN_LEFT].vel.y -= y + t;
        craft->hull[HULL_STERN_LEFT].vel.z -= z;
        craft->hull[HULL_FRONT_TOP].vel.y += t;
        craft->hull[HULL_REAR_TOP].vel.y += t;
        craft->hull[HULL_FRONT_RIGHT].vel.y -= t;
        craft->hull[HULL_FRONT_LEFT].vel.y -= t;
        craft->hull[HULL_REAR_RIGHT].vel.y -= t;
        craft->hull[HULL_REAR_LEFT].vel.y -= t;
    }
    if (craft->wetPoints == 0 && craft->airStunt == AIR_STUNT_NONE) {
        t = (craft->moveX * craft->upX + craft->moveZ * craft->upZ) * gGlideScale;
        x = craft->upX * t * 0.1;
        y = craft->upY * t;
        z = craft->upZ * t * 0.1;
        for (point = &craft->hull[craft->lastPoint]; point >= craft->hull; point--) {
            point->vel.x += x;
            point->vel.y += y;
            point->vel.z += z;
        }
    }
    if (craft->airStunt == AIR_STUNT_DIVE) {
        craft->lift = gLiftDive;
    } else {
        t = craft->forwardY * gNoseLiftScale * (craft->moveX * craft->forwardX + craft->moveY * craft->forwardY + craft->moveZ * craft->forwardZ);
        if (t < 0.0f) {
            t = gLiftNoseUp;
        } else if (t > 1.0f) {
            t = gLiftNoseDown;
        } else {
            t = (gLiftNoseDown - gLiftNoseUp) * t + gLiftNoseUp;
        }
        if (craft->lift < gLiftNoseDown) {
            craft->lift += 0.001f;
        } else {
            craft->lift = t;
        }
    }
    if (gAiRiders[craftId].feelsWaves != 0) {
        Wave_FloatBody((struct Body *) craft, craft->floatLevel);
    } else {
        Wave_FloatBodyFlat((struct Body *) craft, craft->floatLevel);
    }
    t = craft->pad.y / 70.0f;
    if (t < 0.0f) {
        t *= t;
        craft->sinkKeep = (gSinkKeepStickBack - gSinkKeepCentred) * t + gSinkKeepCentred;
    } else {
        t *= (craft->lift - gLiftNoseDown) / (gLiftNoseUp - gLiftNoseDown);
        craft->sinkKeep = (gSinkKeepStickForward - gSinkKeepCentred) * t + gSinkKeepCentred;
    }
    if (gWallCollisions != 0) {
        Collision_PushBodyFromWalls((struct Struct_80051740 *) craft, (struct Body *) craft);
    }
    if (gGroundCollisions != 0) {
        Collision_PushBodyFromTriangles((struct S_80192690_f *) craft, (struct S_8007F030 *) craft);
    }
    Collision_PushBodyFromBoxes((struct S_8007F700 *) craft);
    if (gBuoyCollisions != 0) {
        Race_CollideCraftBuoys((struct S_80192690_f *) craft);
    }
    Race_CollideCraftPosts((struct S_80192690_f *) craft);
    Race_CollideCraftObjects((struct S_80192690_f *) craft);
    Body_Step(craft);
    Craft_UpdateAxes(craft);
    if (craft->inWater != 0) {
        t = craft->frameSpeed * -0.018f;
        if (t < -1.0f) {
            t = -1.0f;
        } else if (t > -0.5f && craft->throttle != 0) {
            t = -0.5f;
        }
        Wave_PushDown(craft->posX - 120.0f * craft->moveDirX, craft->posZ - 120.0f * craft->moveDirZ, craft->wakeDepth * t);
    }
}

/* once per frame after the physics: wrap at the border of the course, speeds, water contact, how far a stunt has
   turned, the rider, and the number of the stunt for the scoring */
void Craft_FinishFrame(s32 craftId) {
    Craft *craft;
    Particle *point;
    s32 n;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 k;
    f32 v;
    f32 dx;
    f32 dz;
    f32 dy;

    craft = &gCrafts[craftId];
    if (craft->posX < D_801924B0) {
        x = D_801924B4;
    } else if (craft->posX > D_801924AC) {
        x = -D_801924B4;
    } else {
        x = 0.0f;
    }
    if (craft->posZ < D_801924BC) {
        z = D_801924C0;
    } else if (craft->posZ > D_801924B8) {
        z = -D_801924C0;
    } else {
        z = 0.0f;
    }
    craft->shiftX = x;
    craft->shiftZ = z;
    if (craftId == gPlayer1Craft) {
        gCameras[gCameraIndexP1].eye.x += x;
        gCameras[gCameraIndexP1].eye.z += z;
    } else if (gPlayers == 2 && craftId == gPlayer2Craft) {
        gCameras[gCameraIndexP2].eye.x += x;
        gCameras[gCameraIndexP2].eye.z += z;
    }
    Craft_Translate(craft, x, 0.0f, z);
    if (gRiderControl != 0) {
        x = craft->posX - craft->prevPosX;
        craft->accelX = x - craft->velX;
        craft->velX = x;
        y = craft->posY - craft->prevPosY;
        craft->accelY = y - craft->velY;
        craft->velY = y;
        z = craft->posZ - craft->prevPosZ;
        craft->accelZ = z - craft->velZ;
        craft->velZ = z;
        k = sqrtf(x * x + y * y + z * z);
        craft->frameSpeed = k;
        if (k > craft->topSpeed) {
            craft->topSpeed = k;
        }
    }
    if ((craft->groundHit != 0.0f || craft->boxHit != 0.0f) && craft->throttle != 0) {
        if (craft->stuckFrames < 40 && craft->frameSpeed < 2.7777779f) {
            craft->stuckFrames++;
        }
    } else {
        craft->stuckFrames = 0;
    }
    if (gRiderControl != 0) {
        x = craft->seatX;
        y = craft->seatVelX;
        v = craft->posX + 0.1806645 * craft->upX + -26.9998535 * craft->forwardX;
        dx = v - x;
        craft->seatX = v;
        craft->seatVelX = dx;
        craft->seatAccelX = dx - y;
        x = craft->seatY;
        y = craft->seatVelY;
        v = craft->posY + 0.1806645 * craft->upY + -26.9998535 * craft->forwardY;
        dy = v - x;
        craft->seatY = v;
        craft->seatVelY = dy;
        craft->seatAccelY = dy - y;
        x = craft->seatZ;
        y = craft->seatVelZ;
        v = craft->posZ + 0.1806645 * craft->upZ + -26.9998535 * craft->forwardZ;
        dz = v - x;
        craft->seatZ = v;
        craft->seatVelZ = dz;
        craft->seatAccelZ = dz - y;
    }
    n = 0;
    for (point = &craft->hull[HULL_REAR_TOP]; point >= craft->hull; point--) {
        if (*(s32 *) &point->flags & 1) {
            n++;
        }
    }
    craft->wasInWater = craft->inWater;
    if (n != 0) {
        craft->inWater = 1;
    } else {
        craft->inWater = 0;
    }
    craft->wetPoints = n;
    n = craft->wasInWater ^ craft->inWater;
    craft->enteredWater = craft->inWater & n;
    craft->leftWater = craft->wasInWater & n;
    if (craft->inWater == 0) {
        if (craft->groundHit != 0.0f || (craft->boxHit != 0.0f && craft->onRamp == 0) || craft->wallHit != 0.0f) {
            craft->agroundFrames++;
        } else {
            craft->agroundFrames = 0;
        }
    } else {
        craft->agroundFrames = 0;
    }
    if (craft->inWater != 0 || craft->groundHit + craft->boxHit + craft->wallHit != 0.0f) {
        if (craft->airStunt == AIR_STUNT_NONE) {
            craft->stuntActive = 0;
            craft->flips = 0;
        }
    } else {
        craft->airFrames++;
    }
    if (craft->stuntActive != 0 && gRiderControl != 0) {
        x = craft->hull[HULL_BOW_TOP].vel.x - craft->moveX;
        y = craft->hull[HULL_BOW_TOP].vel.y - craft->moveY;
        z = craft->hull[HULL_BOW_TOP].vel.z - craft->moveZ;
        t = sqrtf(x * x + y * y + z * z);
        x = craft->hull[HULL_STERN_TOP].vel.x - craft->moveX;
        y = craft->hull[HULL_STERN_TOP].vel.y - craft->moveY;
        z = craft->hull[HULL_STERN_TOP].vel.z - craft->moveZ;
        t += sqrtf(x * x + y * y + z * z);
        if (craft->sideY < 0.0f) {
            k = 1.0 - craft->sideY * 0.5f;
        } else {
            k = craft->sideY * 0.5f + 1.0;
        }
        t *= k;
        if (craft->airStunt == AIR_STUNT_ROLL_LEFT || craft->airStunt == AIR_STUNT_ROLL_RIGHT) {
            craft->stuntTurn += 2.8f * t;
        } else {
            craft->stuntTurn += t;
        }
    }
    if (craft->computerStats != 0) {
        if (craft->craftHit != 0.0f) {
            craft->fallState = 1;
        } else {
            craft->fallState = 0;
        }
    }
    Rider_Update(craftId);
    if (craft->riderId == STEWART || gSceneKind == 2) {
        Rider_UpdatePonytail(craftId);
    }
    craft->riderWasInWater = craft->riderInWater;
    if (craft->anim == ANIM_THROWN || craft->anim == ANIM_FALL_BACKWARDS) {
        if (craft->joints[JOINT_PELVIS].pos.y < Wave_GetHeight(craft->joints[JOINT_PELVIS].pos.x, craft->joints[JOINT_PELVIS].pos.z)) {
            craft->riderInWater = 1;
        } else {
            craft->riderInWater = 0;
        }
    } else {
        craft->riderInWater = 0;
    }
    if (craft->landingTimer > 0 && --craft->landingTimer == 0) {
        if ((craft->anim == ANIM_CLIMB_ON && craft->climbFromHanging == 0) || craft->anim == ANIM_THROWN || craft->throwTimer != 0) {
            craft->stunt = STUNT_THROWN;
        } else if ((craft->anim == ANIM_CLIMB_ON && craft->climbFromHanging == 1) || craft->anim == ANIM_HANG_ON || craft->fallTimer != 0) {
            craft->stunt = STUNT_LANDED_HANGING;
        } else {
            craft->stunt = STUNT_LANDED;
            craft->stuntTurn *= craft->upY;
            if (craftId == gPlayer1Craft) {
                Audio_PlayNiceJump();
            }
        }
        Craft_RepairPoints(craftId);
    } else {
        if (craft->landingTimer < 0 && (craft->inWater != 0 || ((craft->groundHit != 0.0f || craft->boxHit != 0.0f) && craft->airFrames >= 6))) {
            craft->landingTimer = 5;
        }
        if (craft->anim == ANIM_HANDSTAND) {
            craft->stunt = STUNT_HANDSTAND;
        } else if (craft->anim == ANIM_RIDE_BACKWARDS) {
            craft->stunt = STUNT_RIDE_BACKWARDS;
        } else if (craft->anim == ANIM_STAND) {
            if (craft->animFrame == 0x3C) {
                craft->stunt = STUNT_SOMERSAULT;
            } else if (craft->animFrame == 0x25) {
                craft->stunt = STUNT_NONE;
            } else {
                craft->stunt = STUNT_STAND;
            }
        } else if (craft->airStunt == AIR_STUNT_ROLL_LEFT) {
            craft->stunt = STUNT_ROLL_LEFT;
        } else if (craft->airStunt == AIR_STUNT_ROLL_RIGHT) {
            craft->stunt = STUNT_ROLL_RIGHT;
        } else if (craft->airStunt == AIR_STUNT_BACKFLIP) {
            craft->stunt = STUNT_BACKFLIP;
        } else if (craft->airStunt == AIR_STUNT_DIVE && craft->wetPoints == 12) {
            craft->stunt = STUNT_DIVE;
        } else {
            craft->stunt = STUNT_NONE;
        }
    }
    if (craft->anim == ANIM_THROWN) {
        craft->riderOff = 2;
    } else if (craft->anim == ANIM_HANG_ON) {
        craft->riderOff = 1;
    } else if (craft->anim == ANIM_CLIMB_ON) {
        if (craft->climbFromHanging == 0) {
            craft->riderOff = 2;
        } else {
            craft->riderOff = 1;
        }
    } else {
        craft->riderOff = 0;
    }
}

/* one frame of all craft. Also passes the player and the nearest rival to the sound code, runs the swell in front of
   the camera and tells the cameras what they follow. */
void Craft_UpdateAll(void) {
    s32 i;
    s32 n;
    s32 nearest;
    u8 pan;
    f32 dx;
    f32 min;
    f32 dz;
    f32 x;
    f32 d;
    f32 z;
    Camera *camera;
    Craft *player;

    if (gScreen != 0x15) {
        for (i = gRiders - 1; i >= 0; i--) {
            if (i == gPlayer1Craft) {
                if (gComputerControl != 0 || gRiderControl == 2) {
                    Craft_ReadComputerInput(i);
                } else {
                    Craft_ReadPlayerInput(i, 0);
                }
            } else if (i == gPlayer2Craft) {
                if (gComputerControl != 0 || gRiderControl == 2 || gPlayers == 1) {
                    Craft_ReadComputerInput(i);
                } else {
                    Craft_ReadPlayerInput(i, 1);
                }
            } else {
                Craft_ReadComputerInput(i);
            }
        }
    }
    for (i = gRiders - 1; i >= 0; i--) {
        Craft_UpdateParams(i);
    }
    if (gScreen != 0x15 && gRiderControl != 0) {
        for (n = gPhysicsSteps; n != 0; n--) {
            if (gCraftCollisions != 0) {
                Craft_CollideAll();
            }
            for (i = gRiders - 1; i >= 0; i--) {
                Craft_StepPhysics(i);
            }
        }
    }
    for (i = gRiders - 1; i >= 0; i--) {
        Craft_FinishFrame(i);
    }
    Craft_FillSoundState(gPlayer1Craft, &gPlayerSound);
    Sfx_UpdateEngine1((struct S_79B70_0 *) &gPlayerSound);
    if (gPlayers == 2) {
        Craft_FillSoundState(gPlayer2Craft, &gRivalSound);
        Sfx_UpdateEngine2((struct S_79B70_0 *) &gRivalSound);
    } else if (gRiders >= 2) {
        min = 1e10f;
        player = &gCrafts[gPlayer1Craft];
        x = player->posX;
        z = player->posZ;
        for (i = gRiders - 1; i >= 0; i--) {
            if (i != gPlayer1Craft) {
                dx = x - gCrafts[i].posX;
                dz = z - gCrafts[i].posZ;
                d = dx * dx + dz * dz;
                if (d < min) {
                    min = d;
                    nearest = i;
                }
            }
        }
        Craft_FillSoundState(nearest, &gRivalSound);
        Sfx_UpdateEngine2((struct S_79B70_0 *) &gRivalSound);
        gPlayerSoundPos[0] = player->posX;
        gPlayerSoundPos[1] = player->posY;
        gPlayerSoundPos[2] = player->posZ;
        gPlayerSoundVel[0] = player->velX;
        gPlayerSoundVel[1] = player->velY;
        gPlayerSoundVel[2] = player->velZ;
        gRivalSoundPos[0] = gCrafts[nearest].posX;
        gRivalSoundPos[1] = gCrafts[nearest].posY;
        gRivalSoundPos[2] = gCrafts[nearest].posZ;
        gRivalSoundVel[0] = gCrafts[nearest].velX;
        gRivalSoundVel[1] = gCrafts[nearest].velY;
        gRivalSoundVel[2] = gCrafts[nearest].velZ;
        dx = gRivalSoundPos[0] - gPlayerSoundPos[0];
        dz = gRivalSoundPos[2] - gPlayerSoundPos[2];
        d = dx * dx + dz * dz;
        if (d == 0.0f) {
            pan = 0x40;
        } else {
            d = sqrtf(d);
            min = 1.0f / d;
            min *= gCameras[gCameraIndexP1].levelForwardZ * dx - gCameras[gCameraIndexP1].levelForwardX * dz;
            pan = 127 - (s32) ((min + 1.0f) * 63.5f + 0.5f);
        }
        Sfx_SetRivalPosition(gPlayerSoundPos, gRivalSoundPos, gPlayerSoundVel, gRivalSoundVel, pan);
    }
    if (gRiderControl != 0) {
        camera = &gCameras[gCameraIndexP1];
        x = gWaterGrids[0].unk0 + gWaveGridRadius * camera->levelForwardX;
        z = gWaterGrids[0].unk4 + gWaveGridRadius * camera->levelForwardZ;
        if (gPlayers == 1) {
            d = (s32) sqrtf(gCrafts[gPlayer1Craft].posX * gCrafts[gPlayer1Craft].posX + gCrafts[gPlayer1Craft].posZ * gCrafts[gPlayer1Craft].posZ);
            if (d <= gCourseRadius) {
                i = gSwellHeight;
            } else {
                min = gCourseRadius + 4000.0f;
                if (D_801924AC < min) {
                    min = D_801924AC;
                }
                if (d < min) {
                    i = (d - gCourseRadius) * (60 - gSwellHeight) / (min - gCourseRadius) + gSwellHeight;
                } else {
                    i = 60;
                }
            }
            Wave_RunSwell(x, z, i, gSwellPeriod, 1);
        } else {
            n = 1;
            dx = x - gCrafts[gPlayer2Craft].posX;
            dz = z - gCrafts[gPlayer2Craft].posZ;
            if (dx * dx + dz * dz > gWaveGridRadius * gWaveGridRadius) {
                Wave_RunSwell(x, z, gSwellHeight, gSwellPeriod, n--);
            }
            camera = &gCameras[gCameraIndexP2];
            x = gWaterGrids[1].unk0 + gWaveGridRadius * camera->levelForwardX;
            z = gWaterGrids[1].unk4 + gWaveGridRadius * camera->levelForwardZ;
            dx = x - gCrafts[gPlayer1Craft].posX;
            dz = z - gCrafts[gPlayer1Craft].posZ;
            if (dx * dx + dz * dz > gWaveGridRadius * gWaveGridRadius) {
                Wave_RunSwell(x, z, gSwellHeight, gSwellPeriod, n);
            }
        }
    }
    camera = &gCameras[gCameraIndexP1];
    camera->unk40.x = gCrafts[gPlayer1Craft].poses[gCrafts[gPlayer1Craft].curPose][PART_HEAD].pos.x;
    camera->unk40.y = gCrafts[gPlayer1Craft].poses[gCrafts[gPlayer1Craft].curPose][PART_HEAD].pos.y;
    camera->unk40.z = gCrafts[gPlayer1Craft].poses[gCrafts[gPlayer1Craft].curPose][PART_HEAD].pos.z;
    camera->targetX = gCrafts[gPlayer1Craft].posX;
    camera->targetY = gCrafts[gPlayer1Craft].posY;
    camera->targetZ = gCrafts[gPlayer1Craft].posZ;
    camera->targetMoveX = gCrafts[gPlayer1Craft].velX;
    camera->targetMoveY = gCrafts[gPlayer1Craft].velY;
    camera->targetMoveZ = gCrafts[gPlayer1Craft].velZ;
    camera->targetForwardX = gCrafts[gPlayer1Craft].forwardX;
    camera->targetForwardY = gCrafts[gPlayer1Craft].forwardY;
    camera->targetForwardZ = gCrafts[gPlayer1Craft].forwardZ;
    camera->targetUpX = gCrafts[gPlayer1Craft].upX;
    camera->targetUpY = gCrafts[gPlayer1Craft].upY;
    camera->targetUpZ = gCrafts[gPlayer1Craft].upZ;
    camera->targetSideX = gCrafts[gPlayer1Craft].sideX;
    camera->targetSideY = gCrafts[gPlayer1Craft].sideY;
    camera->targetSideZ = gCrafts[gPlayer1Craft].sideZ;
    if (gPlayers == 2) {
        camera = &gCameras[gCameraIndexP2];
        camera->unk40.x = gCrafts[gPlayer2Craft].poses[gCrafts[gPlayer2Craft].curPose][PART_HEAD].pos.x;
        camera->unk40.y = gCrafts[gPlayer2Craft].poses[gCrafts[gPlayer2Craft].curPose][PART_HEAD].pos.y;
        camera->unk40.z = gCrafts[gPlayer2Craft].poses[gCrafts[gPlayer2Craft].curPose][PART_HEAD].pos.z;
        camera->targetX = gCrafts[gPlayer2Craft].posX;
        camera->targetY = gCrafts[gPlayer2Craft].posY;
        camera->targetZ = gCrafts[gPlayer2Craft].posZ;
        camera->targetMoveX = gCrafts[gPlayer2Craft].velX;
        camera->targetMoveY = gCrafts[gPlayer2Craft].velY;
        camera->targetMoveZ = gCrafts[gPlayer2Craft].velZ;
        camera->targetForwardX = gCrafts[gPlayer2Craft].forwardX;
        camera->targetForwardY = gCrafts[gPlayer2Craft].forwardY;
        camera->targetForwardZ = gCrafts[gPlayer2Craft].forwardZ;
        camera->targetUpX = gCrafts[gPlayer2Craft].upX;
        camera->targetUpY = gCrafts[gPlayer2Craft].upY;
        camera->targetUpZ = gCrafts[gPlayer2Craft].upZ;
        camera->targetSideX = gCrafts[gPlayer2Craft].sideX;
        camera->targetSideY = gCrafts[gPlayer2Craft].sideY;
        camera->targetSideZ = gCrafts[gPlayer2Craft].sideZ;
    }
}

/* draw a rider without the craft. The winner may hold a shining object, drawn with the matrix of the handlebars. */
Gfx *Craft_DrawOnPodium(Gfx *gfx, s32 craftId) {
    gSPClearGeometryMode(gfx++, G_CULL_FRONT);
    gSPSetGeometryMode(gfx++, G_CULL_BACK);
    if (gRaceRiders[craftId].championshipRank == 0 && gDifficulty == 2) {
        guLookAtReflect(&gGfxPool->bodyPartMtx[MTX_CRAFT][craftId], (LookAt *) &gGfxPool->bodyPartMtx[MTX_COLUMN][craftId],
                      gCameras[gCameraIndexP1].eye.x, gCameras[gCameraIndexP1].eye.y, gCameras[gCameraIndexP1].eye.z,
                      gCameras[gCameraIndexP1].at.x, gCameras[gCameraIndexP1].at.y, gCameras[gCameraIndexP1].at.z,
                      gCameras[gCameraIndexP1].up.x, gCameras[gCameraIndexP1].up.y, gCameras[gCameraIndexP1].up.z);
        gSPSetGeometryMode(gfx++, G_TEXTURE_GEN);
        gSPLookAt(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_COLUMN][craftId]);
        gSPTexture(gfx++, gReflectionScale, gReflectionScale, 0, G_TX_RENDERTILE, G_ON);
        gDPPipeSync(gfx++);
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPSetEnvColor(gfx++, 255, 255, 255, gReflectionAlpha);
        gDPLoadMultiBlock(gfx++, gReflectionTextures[gReflectionTexture], 0, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0,
                          G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, COMBINED, ENV_ALPHA, COMBINED, 0, 0, 0, SHADE);
        gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_HANDLEBARS][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_HANDLEBARS]);
        gSPClearGeometryMode(gfx++, G_TEXTURE_GEN);
        gDPPipeSync(gfx++);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_PASS2);
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    }
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_HEAD][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_HEAD]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_TORSO][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_TORSO]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_PELVIS][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_PELVIS]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_HAND][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_HAND]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_UPPER_ARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_UPPER_ARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_FOREARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_FOREARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_THIGH][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_THIGH]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_SHIN][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_SHIN]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_FOOT][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_FOOT]);
    gSPClearGeometryMode(gfx++, G_CULL_BACK);
    gSPSetGeometryMode(gfx++, G_CULL_FRONT);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_HAND][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_HAND]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_UPPER_ARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_UPPER_ARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_FOREARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_FOREARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_THIGH][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_THIGH]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_SHIN][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_SHIN]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_FOOT][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[craftId].parts[MODEL_FOOT]);
    return gfx;
}

/* draw a craft and its rider from their matrices: the right limbs last, with the other side of the faces culled */
Gfx *Craft_Draw(Gfx *gfx, s32 model, s32 craftId) {
    gSPClearGeometryMode(gfx++, G_CULL_FRONT);
    gSPSetGeometryMode(gfx++, G_CULL_BACK);
    if (gCrafts[craftId].ridesDolphin == 0) {
        gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_CRAFT][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_CRAFT]);
        gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_COLUMN][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_COLUMN]);
        gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_HANDLEBARS][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_HANDLEBARS]);
    }
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_HEAD][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_HEAD]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_TORSO][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_TORSO]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_PELVIS][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_PELVIS]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_UPPER_ARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_UPPER_ARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_FOREARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_FOREARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_HAND][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_HAND]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_THIGH][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_THIGH]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_SHIN][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_SHIN]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_LEFT_FOOT][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_FOOT]);
    gSPClearGeometryMode(gfx++, G_CULL_BACK);
    gSPSetGeometryMode(gfx++, G_CULL_FRONT);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_UPPER_ARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_UPPER_ARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_FOREARM][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_FOREARM]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_HAND][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_HAND]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_THIGH][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_THIGH]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_SHIN][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_SHIN]);
    gSPMatrix(gfx++, &gGfxPoolSeg.bodyPartMtx[MTX_RIGHT_FOOT][craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_FOOT]);
    return gfx;
}

/* the same, closed as a display list. All lists have one length, so the dolphin rider's leaves six commands unused. */
Gfx *Craft_BuildDisplayList(Gfx *gfx, s32 model, s32 craftId) {
    gfx = Craft_Draw(gfx, model, craftId);
    gSPEndDisplayList(gfx++);
    if (gCrafts[craftId].ridesDolphin != 0) {
        gfx += 6;
    }
    return gfx;
}

/* build the display lists that Craft_DrawAll calls: two for each craft, near and far */
void Craft_BuildDisplayLists(void) {
    Gfx *gfx;
    s32 i;
    s32 model;

    gfx = gSegment2;
    if (gScreen == 0 || (gScreen == 8 && gCourseID != SUNNY_BEACH)) {
        gfx = Craft_BuildDisplayList(gfx, 0, gPlayer1Craft);
        gfx = Craft_BuildDisplayList(gfx, 1, gPlayer2Craft);
    } else if (gSceneKind != 2) {
        if (gPlayers == 1 || (gScreen == 8 && gCourseID == SUNNY_BEACH)) {
            model = 1;
            for (i = 0; i < gRiders; i++) {
                if (i == gPlayer1Craft) {
                    gfx = Craft_BuildDisplayList(gfx, 0, i);
                    gfx = Craft_BuildDisplayList(gfx, 0, i);
                } else {
                    gfx = Craft_BuildDisplayList(gfx, model, i);
                    gfx = Craft_BuildDisplayList(gfx, model + 1, i);
                    model += 2;
                }
            }
        } else {
            gfx = Craft_BuildDisplayList(gfx, 0, gPlayer1Craft);
            gfx = Craft_BuildDisplayList(gfx, 1, gPlayer2Craft);
            gfx = Craft_BuildDisplayList(gfx, 2, gPlayer1Craft);
            gfx = Craft_BuildDisplayList(gfx, 3, gPlayer2Craft);
            gfx = Craft_BuildDisplayList(gfx, 4, gPlayer1Craft);
            gfx = Craft_BuildDisplayList(gfx, 5, gPlayer2Craft);
        }
    }
}

/* set up all craft at the start of a race, choose the collisions that count, and point the cameras at the players */
void Craft_InitAll(void) {
    s32 i;
    Camera *camera;
    MtxF m;
    s32 pad[2];

    if (gScreen == 0 && gDolphinUnlocked != 0) {
        gDolphinDemo ^= 1;
    }
    for (i = gRiders - 1; i >= 0; i--) {
        if (gScreen == 0 || gScreen == 8) {
            gCrafts[i].computerStats = 1;
        } else if (i == gPlayer1Craft) {
            if ((gComputerControl != 0 || gRiderControl == 2) && gScreen != 4) {
                gCrafts[i].computerStats = 1;
            } else {
                gCrafts[i].computerStats = 0;
            }
        } else if (i == gPlayer2Craft) {
            if (gRiderControl == 2 || gPlayers == 1) {
                gCrafts[i].computerStats = 1;
            } else {
                gCrafts[i].computerStats = 0;
            }
        } else {
            gCrafts[i].computerStats = 1;
        }
        Course_GetStartMatrix(i, &m);
        Craft_Init(i, &m);
    }
    if (gCourseID < COURSE_RIDER_SELECT && gScreen != 0x15) {
        gGroundCollisions = gWallCollisions = 1;
    } else {
        gGroundCollisions = gWallCollisions = 0;
    }
    if (gScreen == 4) {
        gBuoyCollisions = 0;
    } else {
        gBuoyCollisions = 1;
    }
    Craft_BuildDisplayLists();
    camera = gCameras;
    camera += gCameraIndexP1;
    camera->targetX = gCrafts[gPlayer1Craft].posX;
    camera->targetY = gCrafts[gPlayer1Craft].posY;
    camera->targetZ = gCrafts[gPlayer1Craft].posZ;
    camera->targetMoveX = gCrafts[gPlayer1Craft].moveX;
    camera->targetMoveY = gCrafts[gPlayer1Craft].moveY;
    camera->targetMoveZ = gCrafts[gPlayer1Craft].moveZ;
    camera->targetForwardX = gCrafts[gPlayer1Craft].forwardX;
    camera->targetForwardY = gCrafts[gPlayer1Craft].forwardY;
    camera->targetForwardZ = gCrafts[gPlayer1Craft].forwardZ;
    camera->targetUpX = gCrafts[gPlayer1Craft].upX;
    camera->targetUpY = gCrafts[gPlayer1Craft].upY;
    camera->targetUpZ = gCrafts[gPlayer1Craft].upZ;
    camera->targetSideX = gCrafts[gPlayer1Craft].sideX;
    camera->targetSideY = gCrafts[gPlayer1Craft].sideY;
    camera->targetSideZ = gCrafts[gPlayer1Craft].sideZ;
    camera = gCameras;
    camera += gCameraIndexP2;
    camera->targetX = gCrafts[gPlayer2Craft].posX;
    camera->targetY = gCrafts[gPlayer2Craft].posY;
    camera->targetZ = gCrafts[gPlayer2Craft].posZ;
    camera->targetMoveX = gCrafts[gPlayer2Craft].moveX;
    camera->targetMoveY = gCrafts[gPlayer2Craft].moveY;
    camera->targetMoveZ = gCrafts[gPlayer2Craft].moveZ;
    camera->targetForwardX = gCrafts[gPlayer2Craft].forwardX;
    camera->targetForwardY = gCrafts[gPlayer2Craft].forwardY;
    camera->targetForwardZ = gCrafts[gPlayer2Craft].forwardZ;
    camera->targetUpX = gCrafts[gPlayer2Craft].upX;
    camera->targetUpY = gCrafts[gPlayer2Craft].upY;
    camera->targetUpZ = gCrafts[gPlayer2Craft].upZ;
    camera->targetSideX = gCrafts[gPlayer2Craft].sideX;
    camera->targetSideY = gCrafts[gPlayer2Craft].sideY;
    camera->targetSideZ = gCrafts[gPlayer2Craft].sideZ;
}

/* hand the dolphin that replaces the craft to the object code and move its animation on */
void Craft_DrawDolphin(s32 craftId) {
    Craft *craft;

    craft = &gCrafts[craftId];
    gDolphinObjects[craftId].type = 6;
    gDolphinObjects[craftId].anim = craft->dolphinAnim;
    gDolphinObjects[craftId].frame = craft->dolphinFrame;
    gDolphinObjects[craftId].pos.x = craft->posX + D_800D4948 * craft->forwardX;
    gDolphinObjects[craftId].pos.y = craft->posY + D_800D4948 * craft->forwardY;
    gDolphinObjects[craftId].pos.z = craft->posZ + D_800D4948 * craft->forwardZ;
    gDolphinObjects[craftId].forward.x = craft->forwardX;
    gDolphinObjects[craftId].forward.y = craft->forwardY;
    gDolphinObjects[craftId].forward.z = craft->forwardZ;
    gDolphinObjects[craftId].up.x = craft->upX;
    gDolphinObjects[craftId].up.y = craft->upY;
    gDolphinObjects[craftId].up.z = craft->upZ;
    gDolphinObjects[craftId].scale = 0.1f;
    Animal_PlacePosed(&gDolphinObjects[craftId], 1);
    if (gRiderControl != 0) {
        if (craft->dolphinAnim == 0) {
            if (craft->inWater != 0) {
                if (craft->throttle != 0) {
                    craft->dolphinFrame += 2;
                } else {
                    craft->dolphinFrame += 1;
                }
            }
        } else {
            craft->dolphinFrame += 1;
        }
        if (craft->dolphinFrame >= 0x10) {
            craft->dolphinFrame = 0;
            if (craft->dolphinAnim == 3) {
                craft->dolphinAnim = 0;
            }
        }
    }
}

/* draw the ponytail of each rider that has one */
Gfx *Rider_DrawPonytails(Gfx *gfx) {
    s32 i;
    s32 model;

    gSPDisplayList(gfx++, segment1_dl_7968);
    for (i = 0; i < gRiders; i++) {
        if (gCrafts[i].riderId != STEWART) {
            continue;
        }
        if (i == gPlayer1Craft) {
            if (gAlternateSuit[0] != 0) {
                model = 1;
            } else {
                model = 0;
            }
        } else if (i == gPlayer2Craft && gPlayers == 2) {
            if (gAlternateSuit[1] != 0) {
                model = 1;
            } else {
                model = 0;
            }
        } else {
            model = 0;
        }
        gSPClearGeometryMode(gfx++, G_CULL_BOTH);
        if (model == 0) {
            gSPSetGeometryMode(gfx++, G_CULL_BACK);
        }
        gSPMatrix(gfx++, &gGfxPoolSeg.chainPartMtx[0][i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_PONYTAIL]);
        gSPMatrix(gfx++, &gGfxPoolSeg.chainPartMtx[1][i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_PONYTAIL + 1]);
        gSPMatrix(gfx++, &gGfxPoolSeg.chainPartMtx[2][i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_PONYTAIL + 2]);
        gSPMatrix(gfx++, &gGfxPoolSeg.chainPartMtx[3][i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_PONYTAIL + 3]);
        gSPMatrix(gfx++, &gGfxPoolSeg.chainPartMtx[4][i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, gRiderModels[model].parts[MODEL_PONYTAIL + 4]);
    }
    return gfx;
}

/* draw all craft: with fog beyond 1000 units and with the simple model when far away */
Gfx *Craft_DrawAll(Gfx *gfx) {
    s32 i;
    f32 depth;

    gSPDisplayList(gfx++, segment1_dl_79F0);
    gfx = Env_SetLightsAndFog(gfx);
    if (gSceneKind == 2) {
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
        gSPClearGeometryMode(gfx++, G_FOG);
        if (gViewIndex != 0) {
            i = gCrafts[gPlayer2Craft].riderId;
            if (gAlternateSuit[1] != 0) {
                i += 4;
            }
            gfx = Craft_Draw(gfx, i, gPlayer2Craft);
        } else {
            i = gCrafts[gPlayer1Craft].riderId;
            if (gAlternateSuit[0] != 0) {
                i += 4;
            }
            gfx = Craft_Draw(gfx, i, gPlayer1Craft);
        }
    } else if (gScreen == 0 || (gScreen == 8 && gCourseID != SUNNY_BEACH)) {
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_PASS2);
        gSPSetGeometryMode(gfx++, G_FOG);
        gSPDisplayList(gfx++, gSegment2Seg[0][0]);
        if (gScreen != 8 || gCourseID == SUNSET_BAY) {
            gSPDisplayList(gfx++, gSegment2Seg[0][1]);
        }
    } else if (gPlayers == 2) {
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
        gSPClearGeometryMode(gfx++, G_FOG);
        if (gViewIndex != 0) {
            gSPDisplayList(gfx++, gSegment2Seg[1][1]);
            gDPPipeSync(gfx++);
            depth = (gCrafts[gPlayer1Craft].posX - gCameras[gCameraIndexP2].eye.x) * gCameras[gCameraIndexP2].forward.x
              + (gCrafts[gPlayer1Craft].posY - gCameras[gCameraIndexP2].eye.y) * gCameras[gCameraIndexP2].forward.y
              + (gCrafts[gPlayer1Craft].posZ - gCameras[gCameraIndexP2].eye.z) * gCameras[gCameraIndexP2].forward.z;
            if (depth > 1000.0f) {
                gDPSetCycleType(gfx++, G_CYC_2CYCLE);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
                gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_PASS2);
                gSPSetGeometryMode(gfx++, G_FOG);
            } else if (depth > 0.0f) {
                gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
                gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
                gSPClearGeometryMode(gfx++, G_FOG);
            }
            if (depth > gLowDetailDistance) {
                gSPDisplayList(gfx++, gSegment2Seg[2][0]);
            } else if (depth > gLowDetailDistance2P) {
                gSPDisplayList(gfx++, gSegment2Seg[2][0]);
            } else if (depth > 0.0f) {
                gSPDisplayList(gfx++, gSegment2Seg[1][0]);
            }
        } else {
            gSPDisplayList(gfx++, gSegment2Seg[1][0]);
            gDPPipeSync(gfx++);
            depth = (gCrafts[gPlayer2Craft].posX - gCameras[gCameraIndexP1].eye.x) * gCameras[gCameraIndexP1].forward.x
              + (gCrafts[gPlayer2Craft].posY - gCameras[gCameraIndexP1].eye.y) * gCameras[gCameraIndexP1].forward.y
              + (gCrafts[gPlayer2Craft].posZ - gCameras[gCameraIndexP1].eye.z) * gCameras[gCameraIndexP1].forward.z;
            if (depth > 1000.0f) {
                gDPSetCycleType(gfx++, G_CYC_2CYCLE);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
                gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_PASS2);
                gSPSetGeometryMode(gfx++, G_FOG);
            } else if (depth > 0.0f) {
                gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
                gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
                gSPClearGeometryMode(gfx++, G_FOG);
            }
            if (depth > gLowDetailDistance) {
                gSPDisplayList(gfx++, gSegment2Seg[2][1]);
            } else if (depth > gLowDetailDistance2P) {
                gSPDisplayList(gfx++, gSegment2Seg[2][1]);
            } else if (depth > 0.0f) {
                gSPDisplayList(gfx++, gSegment2Seg[1][1]);
            }
        }
    } else if (gScreen != 0x15) {
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
        gSPDisplayList(gfx++, gSegment2Seg[0][0] + gPlayer1Craft * 41 * 2);
        gSPClearGeometryMode(gfx++, G_FOG);
        for (i = 0; i < gRiders; i++) {
            if (i == gPlayer1Craft) {
                continue;
            }
            gDPPipeSync(gfx++);
            if (i == 1) {
                gfx = Env_SetMainLight(gfx);
            }
            depth = (gCrafts[i].posX - gCameras[gCameraIndexP1].eye.x) * gCameras[gCameraIndexP1].forward.x
              + (gCrafts[i].posY - gCameras[gCameraIndexP1].eye.y) * gCameras[gCameraIndexP1].forward.y
              + (gCrafts[i].posZ - gCameras[gCameraIndexP1].eye.z) * gCameras[gCameraIndexP1].forward.z;
            if (depth > 1000.0f) {
                gDPSetCycleType(gfx++, G_CYC_2CYCLE);
                gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
                gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_PASS2);
                gSPSetGeometryMode(gfx++, G_FOG);
            } else if (depth > 0.0f) {
                gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
                gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
                gSPClearGeometryMode(gfx++, G_FOG);
            } else {
                continue;
            }
            if (depth > gLowDetailDistance) {
                gSPDisplayList(gfx++, gSegment2Seg[0][0] + i * 41 * 2 + 41);
            } else {
                gSPDisplayList(gfx++, gSegment2Seg[0][0] + i * 41 * 2);
            }
        }
    } else {
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_PASS2);
        gSPSetGeometryMode(gfx++, G_FOG);
        gfx = Craft_DrawOnPodium(gfx, 0);
        gfx = Craft_DrawOnPodium(gfx, 1);
        gfx = Craft_DrawOnPodium(gfx, 2);
        gfx = Craft_DrawOnPodium(gfx, 3);
    }
    for (i = 0; i < gRiders; i++) {
        if (gCrafts[i].ridesDolphin != 0) {
            Craft_DrawDolphin(i);
        }
    }
    return gfx;
}

/* a level matrix at water height under the craft. Returns -1 if it points straight up or down. */
s32 Craft_BuildShadowMtx(Craft *craft, Mtx *out) {
    MtxF mf;

    mf.m[2][0] = craft->forwardX;
    mf.m[2][2] = craft->forwardZ;
    if ((mf.m[3][3] = craft->forwardX * craft->forwardX + craft->forwardZ * craft->forwardZ) == 0.0f) {
        return -1;
    }
    mf.m[3][3] = 1.0f / sqrtf(mf.m[3][3]);
    mf.m[0][0] = mf.m[3][3] * craft->forwardZ;
    mf.m[0][2] = mf.m[3][3] * -craft->forwardX;
    mf.m[3][0] = mf.m[0][2] * craft->forwardY;
    mf.m[3][1] = craft->forwardZ * mf.m[0][0] - mf.m[0][2] * craft->forwardX;
    mf.m[3][2] = mf.m[0][0] * -craft->forwardY;
    if ((mf.m[3][3] = mf.m[3][0] * mf.m[3][0] + mf.m[3][1] * mf.m[3][1] + mf.m[3][2] * mf.m[3][2]) == 0.0f) {
        return -1;
    }
    mf.m[3][3] = 1.0f / sqrtf(mf.m[3][3]);
    mf.m[1][0] = mf.m[3][3] * mf.m[3][0];
    mf.m[1][2] = mf.m[3][3] * mf.m[3][2];
    mf.m[3][0] = craft->posX;
    mf.m[3][1] = Wave_GetHeight(craft->posX, craft->posZ);
    mf.m[3][2] = craft->posZ;
    mf.m[0][1] = mf.m[1][1] = mf.m[2][1] = mf.m[0][3] = mf.m[1][3] = mf.m[2][3] = 0;
    mf.m[3][3] = 1;
    Mtx_ToFixed(&mf, out);
    return 0;
}

/* draw it, unless four or more of the hull points are in the water */
Gfx *Craft_DrawShadow(Gfx *gfx, s32 craftId) {
    if (gCrafts[craftId].wetPoints < 4) {
        if (Craft_BuildShadowMtx(&gCrafts[craftId], &gGfxPool->shadowMtx[craftId]) == 0) {
            gSPMatrix(gfx++, &gGfxPoolSeg.shadowMtx[craftId], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(gfx++, segment1_dl_68B0);
        }
    }
    return gfx;
}

/* shadows of the player and of the rivals in view, with one player and not on Drake Lake */
Gfx *Craft_DrawShadows(Gfx *gfx) {
    s32 i;
    f32 depth;

    if (gPlayers == 2 || gCourseID == DRAKE_LAKE || gScreen == 0x15) {
        return gfx;
    }
    gfx = Craft_DrawShadow(gfx, gPlayer1Craft);
    for (i = 0; i < gRiders; i++) {
        if (i == gPlayer1Craft) {
            continue;
        }
        depth = (gCrafts[i].posX - gCameras[gCameraIndexP1].eye.x) * gCameras[gCameraIndexP1].forward.x
          + (gCrafts[i].posY - gCameras[gCameraIndexP1].eye.y) * gCameras[gCameraIndexP1].forward.y
          + (gCrafts[i].posZ - gCameras[gCameraIndexP1].eye.z) * gCameras[gCameraIndexP1].forward.z;
        if (depth > 0.0f && depth < 1000.0f) {
            gfx = Craft_DrawShadow(gfx, i);
        }
    }
    return gfx;
}
