#include "common.h"
#include "course.h"
#include "cutscene.h"

/* The scripted camera: before a race, after a race of two players, on the title screen and in the award
   ceremony. A cutscene is a script, a list of shots; a shot is a function that runs for a number of frames.
   Most shots follow two paths, one for the eye and one for the point it looks at. Angles are in degrees. */

/* a point, a direction or a set of angles */
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};                                                  /* size = 0xC */

/* a point of a path */
struct Vec3s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
};                                                  /* size = 0x6 */

/* a place and its angles: x pitch, y yaw */
struct CutscenePose {
    /* 0x00 */ struct Vec3f pos;
    /* 0x0C */ struct Vec3f angle;
};                                                  /* size = 0x18 */

/* one point of a camera path */
struct CutscenePathPoint {
    /* 0x0 */ s8 base;                               /* enum CutsceneBase; -1 ends the path */
    /* 0x1 */ s8 frames;                             /* 0 in the paths of the eye */
    /* 0x2 */ s8 roll;
    /* 0x4 */ struct Vec3s pos;
};                                                  /* size = 0xA */

/* the camera of one view while a cutscene runs, gCutsceneStates; the arrays of three hold pitch, yaw and roll */
struct CutsceneState {
    /* 0x00 */ struct Vec3f at;
    /* 0x0C */ struct Vec3f eye;
    /* 0x18 */ f32 roll;
    /* 0x1C */ u8 cutscene;
    /* 0x20 */ struct Vec3f lastAt;
    /* 0x2C */ struct Vec3f lastEye;
    /* 0x38 */ struct Vec3f lastUp;
    /* 0x44 */ f32 shakeAmplitude[3];                /* degrees */
    /* 0x50 */ f32 shakePhase[3];
    /* 0x5C */ f32 shakeStep[3];
    /* 0x68 */ f32 shakeDecay[3];
    /* 0x74 */ char pad74[0x1C];
    /* 0x90 */ f32 lastImpact;
    /* 0x94 */ u8 jumpTimer;
};                                                  /* size = 0x98 */

/* the camera of the game, gCutsceneCameras points at one for each view */
struct Camera {
    /* 0x00 */ char pad0[0x4C];
    /* 0x4C */ f32 eyeX;
    /* 0x50 */ f32 eyeY;
    /* 0x54 */ f32 eyeZ;
    /* 0x58 */ char pad58[0x18];
    /* 0x70 */ f32 upX;
    /* 0x74 */ f32 upY;
    /* 0x78 */ f32 upZ;
    /* 0x7C */ f32 atX;
    /* 0x80 */ f32 atY;
    /* 0x84 */ f32 atZ;
    /* 0x88 */ f32 fov;
    /* 0x8C */ char pad8C[0x5C];
    /* 0xE8 */ s32 view;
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

/* Offsets that hide a change of camera, gCutsceneBlends: `start` from the cutscene to the camera of the game,
   when a cutscene begins, and `end` the other way round. They fade away. unk18 and unk3C are only cleared. */
struct CutsceneBlend {
    /* 0x00 */ struct Vec3f endAt;
    /* 0x0C */ struct Vec3f endEye;
    /* 0x18 */ struct Vec3f unk18;
    /* 0x24 */ struct Vec3f startAt;
    /* 0x30 */ struct Vec3f startEye;
    /* 0x3C */ struct Vec3f unk3C;
};                                                  /* size = 0x48 */

/* gRaceRiders, four bytes on */
struct RaceRiderFromPosition {
    /* 0x000 */ s32 racePosition;
    /* 0x004 */ char pad4[0x330];
    /* 0x334 */ s32 championshipRank;
    /* 0x338 */ char pad338[0x40];
};                                                  /* size = 0x378 */

/* one shot of a cutscene: the function to call and for how many frames; 0x7FFF and -1 have no end */
struct CutsceneShot {
    /* 0x0 */ void (*func)(struct CutsceneState *);
    /* 0x4 */ s16 frames;
};                                                  /* size = 0x8 */

extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
extern s32 gCourseID;
extern f32 gSinTable[];                            /* the sine table, 4096 steps and a quarter turn */
extern s32 gWaterLevel;
extern struct Craft gCrafts[];
extern s32 gGateOpenSide;
extern struct RaceRiderFromPosition D_801C293C[];
extern s32 gDifficulty;
extern s32 gGameMode;
extern s16 gCurrentPauseMenuOption;
extern s32 gScreen;
/* .bss, 0x801CEA90-0x801CF05F; the arrays of two have one element for each view */
s32 D_801CEA90;                                     /* no reference; it holds the place */
s16 gCutsceneShot[2];                               /* index into the script */
s16 gCutsceneTimer[2];                              /* frame of the shot; 0x4000 new shot, 0x8000 the end */
s16 D_801CEA9C[2];                                  /* only cleared */
s32 D_801CEAA0;                                     /* only cleared */
u8 gCutsceneIds[2];                                 /* enum Cutscene, 0 for none */
u8 gCutsceneBlendStart[2];                          /* measure the offsets of gCutsceneBlends anew */
u8 gTitleJumpCount;                                 /* jumps shown since the title began */
struct CutsceneState gCutsceneStates[2];
struct CutsceneBlend gCutsceneBlends[2];
struct CutscenePose gCutscenePoints[10];            /* scratch for the shot that runs */
struct CutscenePathPoint gCutsceneEyePath[32];      /* the paths in use, copied by Cutscene_CopyPath */
struct CutscenePathPoint gCutsceneAtPath[32];
f32 gCutscenePathProgress[2];                       /* 0 to 1 within the segment */
s16 gCutscenePathSegment[2];
s16 D_801CEFEC[2];                                  /* only cleared */
u8 D_801CEFF0[2];                                   /* only cleared */
struct CutscenePose gCutsceneCraftPoses[4];         /* the four craft as the cutscene sees them */
struct Camera *gCutsceneCameras[2];
f32 Math_AbsF32(f32 value);
void func_80098564(void);
void Vec_RotateY(struct Vec3f *dst, struct Vec3f *src, s32 degrees);
void Vec_RotateX(struct Vec3f *dst, struct Vec3f *src, s32 degrees);
s32 Math_EaseToF32(f32 *value, f32 target, f32 rate);
s32 Math_EaseToS16(s16 *value, s16 target, s16 divisor);
s32 Math_StepToF32(f32 *value, f32 target, f32 step);
void Cutscene_ResetPath(s32 view);
f32 Cutscene_GetCraftPitch(s32 player);
f32 Cutscene_GetCraftYaw(s32 player);
void Cutscene_AddCraftMovement(struct Vec3f *pos, s32 player, f32 scaleX, f32 scaleY, f32 scaleZ);
void Cutscene_ClearCraftPoses(void);
void Cutscene_UpdateCraftPoses(u8 posX, u8 posY, u8 posZ, u8 pitch, u8 yaw);
void Cutscene_ToWorld(struct Vec3f *point, s32 player, s8 base);
void Vec_EaseToZero(struct Vec3f *vec);
void Cutscene_UpdateBlend(struct CutsceneState *state, struct Vec3f *gameEye, struct Vec3f *gameAt, struct Vec3f *gameUp);
void Vec_GetPolar(struct Vec3f *from, struct Vec3f *to, f32 *distance, f32 *pitch, f32 *yaw);
void Vec_SetPolar(struct Vec3f *from, struct Vec3f *to, f32 distance, f32 pitch, f32 yaw);
void Vec_OffsetRotated(struct Vec3f *dst, struct Vec3f *origin, struct Vec3f *offset, struct Vec3f *angle);
s32 Cutscene_FollowPath(struct Vec3f *dst, f32 *dstRoll, struct CutscenePathPoint *path, s16 *segment, f32 *progress);
void Cutscene_SetPathPoint(struct CutscenePathPoint *dst, s8 base, u8 frames, s8 roll, struct Vec3s *pos, s32 mirrored);
void Cutscene_CopyPath(struct CutscenePathPoint *dst, struct CutscenePathPoint *src, s32 mirrored);
s32 Cutscene_FollowPaths(struct CutsceneState *state, struct CutscenePathPoint *eyePath, struct CutscenePathPoint *atPath, s32 mirrored);
void Cutscene_StartShake(s32 axis, struct CutsceneState *state, f32 amplitude, f32 decay, f32 step);
void Cutscene_ShakeView(s32 view, s16 kind);
void Cutscene_ShakeFromImpact(struct CutsceneState *state, f32 impact);
void Cutscene_Start(u8 cutscene, s16 shot);
s32 Cutscene_CallBetween(void (*func)(struct CutsceneState *), struct CutsceneState *state, s16 firstFrame, s16 lastFrame);
void Cutscene_End(struct CutsceneState *state);
void Cutscene_CheckTitleFall(struct CutsceneState *state);
void Cutscene_CheckTitleJump(struct CutsceneState *state);
void Cutscene_FollowJump(struct CutsceneState *state, f32 shareX, f32 shareY, f32 shareZ);
void Cutscene_PlaceJumpCamera(struct CutsceneState *state, struct CutscenePathPoint *eyePath, f32 offsetX, f32 offsetY, f32 offsetZ);
void Cutscene_PlaceJumpCameraA(struct CutsceneState *state);
void Cutscene_FollowJumpA(struct CutsceneState *state);
void Cutscene_JumpLanding(struct CutsceneState *state);
void Cutscene_PlaceJumpCameraB(struct CutsceneState *state);
void Cutscene_FollowJumpB(struct CutsceneState *state);
void Cutscene_FinishShot(struct CutsceneState *state);
void Cutscene_PlaceChaseCamera(struct CutsceneState *state);
void Cutscene_ChaseCraft(struct CutsceneState *state, f32 shareX, f32 shareZ);
void Cutscene_BeginCeremonyShot(struct CutsceneState *state);
void Cutscene_PlayCeremonyPaths(struct CutsceneState *state, struct CutscenePathPoint *eyePath, struct CutscenePathPoint *atPath, f32 fov);
void Cutscene_InitView(struct CutsceneState *state, s32 view);
u8 Cutscene_Select(struct CutsceneState *state, struct Camera *camera);
u8 Cutscene_Update(struct Camera *camera);
void Cutscene_RunScript(struct CutsceneState *state);
void Cutscene_ChampionshipStart(struct CutsceneState *state);
void Cutscene_VsStart(struct CutsceneState *state);
void Cutscene_VsWin(struct CutsceneState *state);
void Cutscene_VsLose(struct CutsceneState *state);
void Cutscene_VsRetire(struct CutsceneState *state);
void Cutscene_JumpAShot0(struct CutsceneState *state);
void Cutscene_JumpAShot1(struct CutsceneState *state);
void Cutscene_JumpBShot0(struct CutsceneState *state);
void Cutscene_JumpBShot1(struct CutsceneState *state);
void Cutscene_TitleShot0(struct CutsceneState *state);
void Cutscene_TitleShot5(struct CutsceneState *state);
void Cutscene_TitleShot4(struct CutsceneState *state);
void Cutscene_TitleShot1(struct CutsceneState *state);
void Cutscene_TitleShot2(struct CutsceneState *state);
void Cutscene_TitleShot3(struct CutsceneState *state);
void Cutscene_TitleShot8(struct CutsceneState *state);
void Cutscene_TitleShot9(struct CutsceneState *state);
void Cutscene_TitleShot6(struct CutsceneState *state);
void Cutscene_TitleShot10(struct CutsceneState *state);
void Cutscene_TitleShot7(struct CutsceneState *state);
void Cutscene_TitleShot11(struct CutsceneState *state);
void Cutscene_TitleShot12(struct CutsceneState *state);
void Cutscene_CeremonyOpeningExpert(struct CutsceneState *state);
void Cutscene_CeremonyOpening(struct CutsceneState *state);
void Cutscene_CeremonyFirstShot2(struct CutsceneState *state);
void Cutscene_CeremonySecondShot2(struct CutsceneState *state);
void Cutscene_CeremonyThirdShot2(struct CutsceneState *state);
void Cutscene_CeremonyFirstShot1(struct CutsceneState *state);
void Cutscene_CeremonySecondShot1(struct CutsceneState *state);
void Cutscene_CeremonyThirdShot1(struct CutsceneState *state);
void Cutscene_CeremonyExpertFirstShot1(struct CutsceneState *state);
void Cutscene_CeremonyExpertFirstShot2(struct CutsceneState *state);
void Cutscene_CeremonyExpertFirstShot3(struct CutsceneState *state);
void Cutscene_CeremonyExpertFirstShot4(struct CutsceneState *state);
void Cutscene_CeremonyExpertSecondShot1(struct CutsceneState *state);
void Cutscene_CeremonyExpertSecondShot2(struct CutsceneState *state);
void Cutscene_CeremonyExpertThirdShot1(struct CutsceneState *state);
void Cutscene_CeremonyExpertThirdShot2(struct CutsceneState *state);
void Cutscene_CeremonyFourthShot1(struct CutsceneState *state);

/* .data, 0x800E5130-0x800E623F */
f32 gCeremonyCameraDistance = -1.0f;                /* only written */
u8 gTitleCutsceneToggle = 0;                        /* 1: the next title screen has no title sequence */
s32 gCutsceneView = 0;                                 /* the view Cutscene_Update works on */
s32 D_800E513C = 0;                                 /* nothing reads this word or the next two */
s32 D_800E5140 = 0;
s32 D_800E5144 = 0;
u8 gTitleMusicCue = 0;                              /* the music has reached the change of camera */
u8 gTitleShot7Played = 0;
/* by difficulty and final place in the championship */
u8 gCeremonyCutscenes[3][4] = {
    { CUTSCENE_CEREMONY_FIRST, CUTSCENE_CEREMONY_SECOND, CUTSCENE_CEREMONY_THIRD, CUTSCENE_CEREMONY_FOURTH },
    { CUTSCENE_CEREMONY_FIRST, CUTSCENE_CEREMONY_SECOND, CUTSCENE_CEREMONY_THIRD, CUTSCENE_CEREMONY_FOURTH },
    { CUTSCENE_CEREMONY_EXPERT_FIRST, CUTSCENE_CEREMONY_EXPERT_SECOND, CUTSCENE_CEREMONY_EXPERT_THIRD,
      CUTSCENE_CEREMONY_FOURTH },
};

/* The camera paths, in pairs: the eye, then the point it looks at. The members of a point are base, frames,
   roll and position; a point whose base is -1 ends the path.
   Nothing reads D_800E54F0, D_800E5504, D_800E5C2C and D_800E5C4C. */
struct CutscenePathPoint gPathStart4Eye[7] = {
    { 2, 0, 17, { 115, 118, 445 } }, { 2, 0, 13, { 25, 60, 284 } },
    { 2, 0, 12, { -20, 39, 137 } }, { 2, 0, 12, { -23, 19, 40 } },
    { 2, 0, 12, { -39, 32, -12 } }, { 2, 0, 6, { -16, 31, -73 } },
    { -1, 0, 0, { -2, 55, -123 } },
};
struct CutscenePathPoint gPathStart4At[7] = {
    { 2, 18, 17, { 188, -215, 80 } }, { 2, 18, 13, { 166, -204, -115 } },
    { 2, 11, 12, { 234, -193, -224 } }, { 2, 13, 12, { 323, -229, -219 } },
    { 2, 10, 12, { 322, -275, 143 } }, { 2, 8, 6, { 140, -201, 340 } },
    { -1, 6, 0, { -2, 1, 16 } },
};
struct CutscenePathPoint gPathStart3Eye[6] = {
    { 2, 0, 4, { 64, 47, 356 } }, { 2, 0, 4, { 0, 33, 169 } },
    { 2, 0, 4, { -20, 24, 72 } }, { 2, 0, 4, { -26, 13, 22 } },
    { 2, 0, 4, { -35, 10, -36 } }, { -1, 0, 0, { -2, 55, -123 } },
};
struct CutscenePathPoint gPathStart3At[6] = {
    { 2, 20, 4, { -88, -169, -85 } }, { 2, 16, 4, { -160, -150, -277 } },
    { 2, 16, 4, { -117, -172, -384 } }, { 2, 9, 4, { 306, -158, -311 } },
    { 2, 13, 4, { 332, -143, 263 } }, { -1, 15, 0, { -2, 1, 16 } },
};
struct CutscenePathPoint gPathStart2Eye[4] = {
    { 2, 0, -14, { 300, 207, -182 } }, { 2, 0, -1, { 128, 37, -36 } },
    { 2, 0, -1, { 41, 22, -44 } }, { -1, 0, 0, { -2, 55, -123 } },
};
struct CutscenePathPoint gPathStart2At[4] = {
    { 2, 25, -14, { 1, -175, -68 } }, { 2, 25, -1, { -249, -289, -28 } },
    { 2, 25, -1, { -125, -249, 339 } }, { -1, 15, 0, { -2, 1, 16 } },
};
struct CutscenePathPoint gPathStart1Eye[5] = {
    { 2, 0, -4, { -191, 44, -271 } }, { 2, 0, -4, { -9, 48, -103 } },
    { 2, 0, -4, { 46, 31, 24 } }, { 2, 0, -4, { 42, 19, -3 } },
    { -1, 0, 0, { -2, 55, -123 } },
};
struct CutscenePathPoint gPathStart1At[5] = {
    { 2, 21, -4, { -281, -363, -576 } }, { 2, 19, -4, { -338, -154, -437 } },
    { 2, 19, -4, { -254, -191, -317 } }, { 2, 18, -4, { -350, -161, 251 } },
    { -1, 15, 0, { -2, 1, 16 } },
};
struct CutscenePathPoint gPathVsStartView0Eye[4] = {
    { 2, 0, 0, { 36, 44, 301 } }, { 2, 0, 0, { 93, 27, 9 } },
    { 2, 0, 0, { 47, 23, -85 } }, { -1, 0, 0, { 0, 54, -128 } },
};
struct CutscenePathPoint gPathVsStartView0At[4] = {
    { 2, 21, 0, { -145, -64, -151 } }, { 2, 20, 0, { -327, -152, -190 } },
    { 2, 20, 0, { -88, -161, 358 } }, { -1, 15, 0, { 0, 0, 0 } },
};
struct CutscenePathPoint gPathVsStartView1Eye[4] = {
    { 2, 0, 0, { 5, 41, 295 } }, { 2, 0, 0, { 93, 27, 9 } },
    { 2, 0, 0, { 47, 23, -85 } }, { -1, 0, 0, { 0, 54, -128 } },
};
struct CutscenePathPoint gPathVsStartView1At[4] = {
    { 2, 21, 0, { 92, -58, -185 } }, { 2, 20, 0, { -327, -152, -190 } },
    { 2, 20, 0, { -88, -161, 358 } }, { -1, 15, 0, { 0, 0, 0 } },
};
struct CutscenePathPoint gPathVsWinEye[3] = {
    { 1, 0, 0, { 23, 60, 316 } }, { 1, 0, 0, { 21, 47, 83 } },
    { -1, 0, 0, { 19, 33, 15 } },
};
struct CutscenePathPoint gPathVsWinAt[3] = {
    { 1, 18, 0, { -197, -162, -72 } }, { 1, 18, 0, { -215, -97, -331 } },
    { -1, 18, 0, { -321, 188, -316 } },
};
struct CutscenePathPoint gPathVsLoseEye[4] = {
    { 2, 0, 10, { 7, 28, 36 } }, { 2, 0, 10, { 11, 30, 50 } },
    { 2, 0, 22, { 26, 48, 93 } }, { -1, 0, 22, { 26, 48, 93 } },
};
struct CutscenePathPoint gPathVsLoseAt[4] = {
    { 2, 13, 10, { -131, 82, -435 } }, { 2, 5, 10, { -133, -91, -416 } },
    { 2, 3, 22, { -122, -179, -326 } }, { -1, 4, 22, { -122, -179, -326 } },
};
struct CutscenePathPoint gPathVsRetireEye[4] = {
    { 2, 0, 10, { 7, 28, 36 } }, { 2, 0, 10, { 11, 30, 50 } },
    { 2, 0, 22, { 26, 48, 93 } }, { -1, 0, 22, { 26, 48, 93 } },
};
struct CutscenePathPoint gPathVsRetireAt[4] = {
    { 2, 57, 10, { -131, 82, -435 } }, { 2, 7, 10, { -133, -91, -416 } },
    { 2, 4, 22, { -122, -179, -326 } }, { -1, 4, 22, { -122, -179, -326 } },
};
struct CutscenePathPoint gPathJumpAEye[2] = {
    { 3, 0, 0, { 44, 105, 180 } }, { -1, 0, 0, { 44, 105, 180 } },
};
struct CutscenePathPoint gPathJumpLandingEye[3] = {
    { 3, 0, 0, { 16, 48, -57 } }, { 3, 0, 0, { 9, 53, -85 } },
    { -1, 0, 0, { -2, 55, -123 } },
};
struct CutscenePathPoint gPathJumpLandingAt[3] = {
    { 3, 11, 0, { 9, -273, 184 } }, { 3, 11, 0, { 48, -244, 167 } },
    { -1, 15, 0, { 0, 0, 0 } },
};
struct CutscenePathPoint D_800E54F0[2] = {
    { 2, 0, 0, { 64, 51, -104 } }, { -1, 0, 0, { 64, 51, -104 } },
};
struct CutscenePathPoint D_800E5504[2] = {
    { 2, 30, 0, { -119, -183, 295 } }, { -1, 30, 0, { -119, -183, 295 } },
};
struct CutscenePathPoint gPathJumpBEye[2] = {
    { 3, 0, 0, { 36, 102, -91 } }, { -1, 0, 0, { 36, 102, -91 } },
};
struct CutscenePathPoint gPathTitle0Eye[8] = {
    { 0, 0, 0, { 11603, 441, 9796 } }, { 0, 0, -1, { 7781, 66, 7034 } },
    { 0, 0, -1, { 3903, 31, 4140 } }, { 0, 0, -14, { 3304, 58, 3705 } },
    { 0, 0, -22, { 2645, 118, 3331 } }, { 0, 0, -18, { 2645, 118, 3331 } },
    { 0, 0, 0, { 2645, 118, 3331 } }, { -1, 0, 0, { 2645, 118, 3331 } },
};
struct CutscenePathPoint gPathTitle0At[8] = {
    { 0, 70, 0, { 11341, 54, 9616 } }, { 0, 70, -1, { 7482, -258, 6800 } },
    { 0, 51, -1, { 3492, -56, 3869 } }, { 0, 11, -7, { 2857, 186, 3519 } },
    { 0, 3, -22, { 2506, 464, 2998 } }, { 0, 5, -18, { 2418, 537, 3181 } },
    { 0, 2, 0, { 2411, 532, 3177 } }, { -1, 0, 0, { 2411, 532, 3177 } },
};
struct CutscenePathPoint gPathTitle5Eye[3] = {
    { 0, 0, 0, { -593, 63, -272 } }, { 0, 0, 0, { -593, 63, -272 } },
    { -1, 0, 0, { -505, 53, -284 } },
};
struct CutscenePathPoint gPathTitle5At[3] = {
    { 0, 10, 0, { -245, -5, -624 } }, { 0, 4, 0, { -133, 31, -465 } },
    { -1, 20, 0, { -26, 170, -370 } },
};
struct CutscenePathPoint gPathTitle4Eye[2] = {
    { 2, 0, 45, { 35, 33, -43 } }, { -1, 0, 45, { 35, 33, -43 } },
};
struct CutscenePathPoint gPathTitle4At[2] = {
    { 2, 30, 45, { -260, -159, 310 } }, { -1, 30, 45, { -261, -159, 309 } },
};
struct CutscenePathPoint gPathTitle1Eye[2] = {
    { 2, 0, 22, { -43, 33, 199 } }, { -1, 0, 22, { -43, 33, 199 } },
};
struct CutscenePathPoint gPathTitle1At[2] = {
    { 2, 30, 22, { 190, -134, -207 } }, { -1, 30, 22, { 190, -134, -207 } },
};
struct CutscenePathPoint gPathTitle2Eye[2] = {
    { 2, 0, 22, { 49, 41, -11 } }, { -1, 0, 22, { 49, 41, -11 } },
};
struct CutscenePathPoint gPathTitle2At[2] = {
    { 2, 30, 22, { -137, -136, 416 } }, { -1, 30, 22, { -137, -136, 416 } },
};
struct CutscenePathPoint gPathTitle3Eye[2] = {
    { 2, 0, 18, { -22, 17, 33 } }, { -1, 0, 18, { -22, 17, 33 } },
};
struct CutscenePathPoint gPathTitle3At[2] = {
    { 2, 30, 18, { 238, 25, -393 } }, { -1, 30, 18, { 238, 25, -393 } },
};
struct CutscenePathPoint gPathTitle6Eye[5] = {
    { 3, 0, -4, { 689, 69, 192 } }, { 3, 0, -4, { 689, 69, 192 } },
    { 3, 0, -4, { 549, 60, 169 } }, { 3, 0, -4, { 106, 56, 65 } },
    { -1, 0, -4, { -59, 40, 29 } },
};
struct CutscenePathPoint gPathTitle6At[5] = {
    { 3, 30, -4, { 190, -93, 154 } }, { 3, 37, -4, { 190, -93, 154 } },
    { 3, 45, -4, { 69, -114, 63 } }, { 3, 20, -4, { -319, -143, -101 } },
    { -1, 8, -4, { -523, -102, -88 } },
};
struct CutscenePathPoint gPathTitle10Eye[4] = {
    { 3, 0, 0, { -25, 42, 422 } }, { 3, 0, 0, { -25, 42, 422 } },
    { 3, 0, 0, { -144, 124, 624 } }, { -1, 0, 0, { -172, 398, 791 } },
};
struct CutscenePathPoint gPathTitle10At[4] = {
    { 3, 10, 0, { 8, -180, -24 } }, { 3, 20, 0, { -6, -173, -28 } },
    { 3, 20, 0, { -71, -207, 257 } }, { -1, 20, 0, { -111, 6, 487 } },
};
struct CutscenePathPoint gPathTitle7Eye[5] = {
    { 1, 0, -3, { 41, 68, 125 } }, { 1, 0, -2, { 41, 68, 125 } },
    { 1, 0, 0, { 138, 63, 47 } }, { 1, 0, 2, { 150, 65, -60 } },
    { -1, 0, 3, { 144, 40, -100 } },
};
struct CutscenePathPoint gPathTitle7At[5] = {
    { 1, 50, -3, { -124, -197, -262 } }, { 1, 50, -2, { -124, -199, -261 } },
    { 1, 38, 0, { -284, -172, -78 } }, { 1, 30, 2, { -261, -178, 85 } },
    { -1, 30, 3, { -263, -107, 147 } },
};
struct CutscenePathPoint gPathTitle11Eye[4] = {
    { 3, 0, 0, { -121, 43, 54 } }, { 3, 0, 0, { -13, 58, 133 } },
    { 3, 0, -9, { 80, 41, 155 } }, { -1, 0, -9, { 80, 41, 155 } },
};
struct CutscenePathPoint gPathTitle11At[4] = {
    { 3, 30, 0, { -68, -128, -411 } }, { 3, 30, 0, { 51, -190, -295 } },
    { 3, 30, -9, { -32, -110, -307 } }, { -1, 0, -9, { -32, -110, -307 } },
};
struct CutscenePathPoint gPathTitle12Eye[15] = {
    { 3, 0, 0, { 72, 21, 6 } }, { 3, 0, 12, { 51, 64, -64 } },
    { 3, 0, 12, { 38, 73, -104 } }, { 3, 0, 3, { -17, 90, -97 } },
    { 3, 0, 13, { -69, 100, -92 } }, { 3, 0, 13, { -10, 29, -48 } },
    { 3, 0, 4, { 39, 58, -172 } }, { 3, 0, 7, { 39, 58, -172 } },
    { 3, 0, 6, { 4, 43, -75 } }, { 3, 0, 6, { -14, 43, -92 } },
    { 3, 0, -10, { -55, 50, -147 } }, { 3, 0, 7, { 22, 50, -164 } },
    { 3, 0, 6, { 51, 78, 18 } }, { 3, 0, 6, { 33, 51, -94 } },
    { -1, 0, 6, { 34, 48, -141 } },
};
struct CutscenePathPoint gPathTitle12At[15] = {
    { 3, 20, 0, { -44, -228, 424 } }, { 3, 15, 12, { -38, -249, 315 } },
    { 3, 15, 12, { 2, -232, 289 } }, { 3, 20, 3, { 75, -308, 190 } },
    { 3, 20, 13, { 168, -270, 143 } }, { 3, 13, 13, { 201, -127, 375 } },
    { 3, 20, 4, { 31, -93, 304 } }, { 3, 34, 7, { 21, -101, 300 } },
    { 3, 25, 6, { -9, -228, 393 } }, { 3, 20, 6, { -37, -120, 379 } },
    { 3, 18, -10, { 43, -178, 285 } }, { 3, 16, 7, { 87, -155, 286 } },
    { 3, 18, 6, { -31, -279, 418 } }, { 3, 30, 6, { 54, -249, 303 } },
    { -1, 23, 6, { -13, -170, 304 } },
};
struct CutscenePathPoint gPathCeremonyFirst2Eye[4] = {
    { 0, 0, 0, { 2651, 40, 1011 } }, { 0, 0, 0, { 2651, 40, 1011 } },
    { 0, 0, 0, { 2651, 40, 1011 } }, { -1, 0, 0, { 2651, 40, 1011 } },
};
struct CutscenePathPoint gPathCeremonyFirst2At[4] = {
    { 0, 20, 0, { 3082, 272, 962 } }, { 0, 30, 0, { 3082, 287, 962 } },
    { 0, 97, 0, { 3082, 287, 962 } }, { -1, 50, 0, { 2815, 511, 982 } },
};
struct CutscenePathPoint gPathCeremonySecond2Eye[4] = {
    { 0, 0, 0, { 2668, 46, 1077 } }, { 0, 0, 0, { 2668, 46, 1077 } },
    { 0, 0, 0, { 2668, 46, 1077 } }, { -1, 0, 0, { 2668, 46, 1077 } },
};
struct CutscenePathPoint gPathCeremonySecond2At[4] = {
    { 0, 16, 0, { 3095, 173, 887 } }, { 0, 50, 0, { 3095, 223, 887 } },
    { 0, 97, 0, { 3095, 223, 887 } }, { -1, 50, 0, { 2994, 402, 1206 } },
};
struct CutscenePathPoint gPathCeremonyThird2Eye[4] = {
    { 0, 0, 0, { 2644, 57, 903 } }, { 0, 0, 0, { 2644, 57, 903 } },
    { 0, 0, 0, { 2644, 57, 903 } }, { -1, 0, 0, { 2644, 57, 903 } },
};
struct CutscenePathPoint gPathCeremonyThird2At[4] = {
    { 0, 50, 0, { 3087, 150, 1113 } }, { 0, 30, 0, { 3086, 150, 1116 } },
    { 0, 97, 0, { 3086, 150, 1116 } }, { -1, 50, 0, { 2953, 446, 849 } },
};
struct CutscenePathPoint gPathCeremonyExpertOpeningEye[7] = {
    { 0, 0, 0, { 2960, -38, 991 } }, { 0, 0, 0, { 2986, 42, 990 } },
    { 0, 0, 0, { 2828, 59, 1160 } }, { 0, 0, 0, { 2620, 59, 1086 } },
    { 0, 0, 0, { 2658, 50, 867 } }, { 0, 0, 0, { 2850, 47, 890 } },
    { -1, 0, 0, { 2868, 41, 956 } },
};
struct CutscenePathPoint gPathCeremonyExpertOpeningAt[7] = {
    { 0, 60, 0, { 2471, 67, 988 } }, { 0, 60, 0, { 2503, 172, 997 } },
    { 0, 50, 0, { 2664, 149, 696 } }, { 0, 50, 0, { 3053, 157, 856 } },
    { 0, 50, 0, { 2933, 195, 1258 } }, { 0, 50, 0, { 2530, 192, 1245 } },
    { -1, 48, 0, { 2433, 241, 1100 } },
};
struct CutscenePathPoint gPathCeremonyOpeningEye[8] = {
    { 0, 0, 0, { 3306, -22, 1041 } }, { 0, 0, 0, { 3306, -22, 1041 } },
    { 0, 0, 0, { 3306, -22, 1041 } }, { 0, 0, 0, { 3306, -22, 1041 } },
    { 0, 0, 0, { 3306, -22, 1041 } }, { 0, 0, 0, { 3306, -22, 1041 } },
    { 0, 0, 0, { 3121, 17, 1026 } }, { -1, 0, 0, { 3121, 17, 1026 } },
};
struct CutscenePathPoint gPathCeremonyOpeningAt[8] = {
    { 0, 37, 0, { 3138, 409, 850 } }, { 0, 50, 0, { 3056, 318, 772 } },
    { 0, 50, 0, { 2975, 286, 827 } }, { 0, 50, 0, { 2831, 124, 986 } },
    { 0, 50, 0, { 2831, 124, 986 } }, { 0, 50, 0, { 2831, 124, 986 } },
    { 0, 52, 0, { 2631, 112, 992 } }, { -1, 30, 0, { 2631, 113, 994 } },
};
struct CutscenePathPoint gPathCeremonyFirst1Eye[3] = {
    { 0, 0, 0, { 2827, 51, 1001 } }, { 0, 0, 0, { 2827, 51, 1001 } },
    { -1, 0, 0, { 2827, 51, 1001 } },
};
struct CutscenePathPoint gPathCeremonyFirst1At[3] = {
    { 0, 64, 0, { 2331, 119, 1005 } }, { 0, 30, 0, { 2329, 100, 1008 } },
    { -1, 100, 0, { 2399, 310, 1001 } },
};
struct CutscenePathPoint gPathCeremonySecond1Eye[3] = {
    { 0, 0, 0, { 2806, 90, 1052 } }, { 0, 0, 0, { 2806, 90, 1052 } },
    { -1, 0, 0, { 2808, 113, 1053 } },
};
struct CutscenePathPoint gPathCeremonySecond1At[3] = {
    { 0, 30, 0, { 2477, -241, 875 } }, { 0, 61, 0, { 2470, -233, 871 } },
    { -1, 30, 0, { 2355, 13, 864 } },
};
struct CutscenePathPoint gPathCeremonyThird1Eye[3] = {
    { 0, 0, 0, { 2815, 52, 980 } }, { 0, 0, 0, { 2815, 52, 980 } },
    { -1, 0, 0, { 2851, 66, 906 } },
};
struct CutscenePathPoint gPathCeremonyThird1At[3] = {
    { 0, 30, 0, { 2325, 56, 880 } }, { 0, 52, 0, { 2329, 54, 862 } },
    { -1, 43, 0, { 2467, 168, 1209 } },
};
struct CutscenePathPoint D_800E5C2C[3] = {
    { 0, 0, 0, { 2917, 119, 1000 } }, { 0, 0, 0, { 2917, 119, 1000 } },
    { -1, 0, 0, { 2917, 119, 1000 } },
};
struct CutscenePathPoint D_800E5C4C[3] = {
    { 0, 30, 0, { 2488, 14, 1001 } }, { 0, 30, 0, { 2489, 12, 1001 } },
    { -1, 0, 0, { 2490, 10, 1001 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst1Eye[3] = {
    { 0, 0, 0, { 2851, 46, 971 } }, { 0, 0, 0, { 2851, 46, 971 } },
    { -1, 0, 0, { 2851, 46, 971 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst1At[3] = {
    { 0, 30, 0, { 2388, 165, 1118 } }, { 0, 30, 0, { 2388, 167, 1117 } },
    { -1, 30, 0, { 2403, 241, 1079 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst2Eye[2] = {
    { 0, 0, 0, { 2635, 29, 1072 } }, { -1, 0, 0, { 2635, 29, 1072 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst2At[2] = {
    { 0, 30, 0, { 3033, 253, 870 } }, { -1, 30, 0, { 3033, 254, 870 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst3Eye[12] = {
    { 0, 0, 0, { 2851, 41, 928 } }, { 0, 0, 0, { 2848, 71, 930 } },
    { 0, 0, 0, { 2823, 47, 968 } }, { 0, 0, 0, { 2826, 47, 1021 } },
    { 0, 0, 0, { 2826, 47, 1021 } }, { 0, 0, 0, { 2826, 47, 1021 } },
    { 0, 0, 0, { 2826, 47, 1021 } }, { 0, 0, 0, { 2826, 47, 1021 } },
    { 0, 0, 0, { 2826, 47, 1021 } }, { 0, 0, 0, { 2826, 47, 1021 } },
    { 0, 0, 0, { 2805, 85, 1014 } }, { -1, 0, 0, { 2815, 117, 1017 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst3At[12] = {
    { 0, 60, 0, { 2483, 278, 1170 } }, { 0, 30, 0, { 2505, -77, 1262 } },
    { 0, 30, 0, { 2427, 143, 1257 } }, { 0, 30, 0, { 2384, 201, 843 } },
    { 0, 79, 0, { 2369, 203, 889 } }, { 0, 30, 0, { 2367, 209, 906 } },
    { 0, 15, 0, { 2488, 401, 916 } }, { 0, 50, 0, { 2465, 381, 928 } },
    { 0, 50, 0, { 2465, 381, 928 } }, { 0, 50, 0, { 2465, 381, 928 } },
    { 0, 30, 0, { 2526, 492, 936 } }, { -1, 30, 0, { 2722, 607, 991 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst4Eye[7] = {
    { 0, 0, 0, { 2828, 145, 1020 } }, { 0, 0, 0, { 2828, 145, 1020 } },
    { 0, 0, 0, { 2830, 87, 1021 } }, { 0, 0, 0, { 2830, 87, 1021 } },
    { 0, 0, 0, { 2830, 87, 1021 } }, { 0, 0, 0, { 2824, 134, 1019 } },
    { -1, 0, 0, { 2824, 134, 1019 } },
};
struct CutscenePathPoint gPathCeremonyExpertFirst4At[7] = {
    { 0, 30, 0, { 2396, -65, 884 } }, { 0, 30, 0, { 2396, -65, 884 } },
    { 0, 30, 0, { 2383, 263, 879 } }, { 0, 113, 0, { 2386, 269, 880 } },
    { 0, 46, 0, { 2388, 253, 856 } }, { 0, 30, 0, { 2652, 583, 881 } },
    { -1, 30, 0, { 2784, 632, 999 } },
};
struct CutscenePathPoint gPathCeremonyExpertSecond1Eye[3] = {
    { 0, 0, 0, { 2830, 48, 958 } }, { 0, 0, 0, { 2832, 46, 1009 } },
    { -1, 0, 0, { 2824, 65, 1010 } },
};
struct CutscenePathPoint gPathCeremonyExpertSecond1At[3] = {
    { 0, 60, 0, { 2341, 112, 1042 } }, { 0, 60, 0, { 2380, 104, 1215 } },
    { -1, 60, 0, { 2368, 244, 1112 } },
};
struct CutscenePathPoint gPathCeremonyExpertSecond2Eye[5] = {
    { 0, 0, 0, { 2790, 84, 1088 } }, { 0, 0, 0, { 2790, 84, 1088 } },
    { 0, 0, 0, { 2852, 51, 1137 } }, { 0, 0, 0, { 3074, 55, 1316 } },
    { -1, 0, 0, { 3154, 69, 1378 } },
};
struct CutscenePathPoint gPathCeremonyExpertSecond2At[5] = {
    { 0, 65, 0, { 2544, 174, 662 } }, { 0, 65, 0, { 2537, 172, 665 } },
    { 0, 65, 0, { 2564, 179, 748 } }, { 0, 67, 0, { 2974, 198, 847 } },
    { -1, 67, 0, { 3362, 301, 987 } },
};
struct CutscenePathPoint gPathCeremonyExpertThird1Eye[5] = {
    { 0, 0, 0, { 2642, 45, 794 } }, { 0, 0, 0, { 2642, 45, 794 } },
    { 0, 0, 0, { 2667, 41, 900 } }, { 0, 0, 0, { 2686, 73, 998 } },
    { -1, 0, 0, { 2707, 76, 1017 } },
};
struct CutscenePathPoint gPathCeremonyExpertThird1At[5] = {
    { 0, 50, 0, { 2962, 194, 1147 } }, { 0, 50, 0, { 2951, 197, 1156 } },
    { 0, 50, 0, { 3026, 241, 1183 } }, { 0, 54, 0, { 3114, 240, 803 } },
    { -1, 62, 0, { 3043, 267, 700 } },
};
struct CutscenePathPoint gPathCeremonyExpertThird2Eye[6] = {
    { 0, 0, 0, { 2806, 88, 907 } }, { 0, 0, 0, { 2806, 88, 907 } },
    { 0, 0, 0, { 2881, 60, 849 } }, { 0, 0, 0, { 3065, 76, 731 } },
    { 0, 0, 0, { 3274, 52, 645 } }, { -1, 0, 0, { 3360, 20, 602 } },
};
struct CutscenePathPoint gPathCeremonyExpertThird2At[6] = {
    { 0, 50, 0, { 2499, 118, 1300 } }, { 0, 50, 0, { 2499, 118, 1300 } },
    { 0, 50, 0, { 2618, 145, 1265 } }, { 0, 50, 0, { 2776, 159, 1130 } },
    { 0, 45, 0, { 3189, 258, 1092 } }, { -1, 35, 0, { 3519, 270, 1005 } },
};
struct CutscenePathPoint gPathCeremonyFourth1Eye[6] = {
    { 0, 0, 0, { 3185, 36, 537 } }, { 0, 0, 0, { 3185, 36, 537 } },
    { 0, 0, -1, { 3185, 36, 537 } }, { 0, 0, -1, { 3367, 35, 279 } },
    { 0, 0, -1, { 3390, -64, 284 } }, { -1, 0, -1, { 3390, -93, 283 } },
};
struct CutscenePathPoint gPathCeremonyFourth1At[6] = {
    { 0, 30, 0, { 2859, 173, 890 } }, { 0, 30, 0, { 2859, 173, 890 } },
    { 0, 30, -1, { 2830, 158, 868 } }, { 0, 30, -1, { 2883, 28, 151 } },
    { 0, 30, -1, { 3294, -34, -206 } }, { -1, 30, -1, { 3472, -46, -207 } },
};

/* How the four riders move in the award ceremony, by final place. main/C6C0 reads them through gPodiumLoops for the
   rider animations 18 to 21: the frame to go back to when the animation is over, then loops of first frame,
   last frame and number of times, then a zero. */
s16 gCeremonyRiderLoopsFirst[17] = { 458, 1, 1, 5, 27, 32, 32, 120, 120, 10, 150, 150, 111, 310, 310, 60, 0 };
s16 gCeremonyRiderLoopsSecond[23] = { 400, 1, 1, 28, 20, 28, 20, 65, 75, 7, 115, 115, 20, 140, 140, 27, 290, 290, 30, 330, 330, 81, 0 };
s16 gCeremonyRiderLoopsThird[20] = { 335, 70, 76, 9, 140, 146, 4, 180, 185, 51, 230, 230, 73, 245, 245, 46, 285, 290, 5, 0 };
s16 gCeremonyRiderLoopsFourth[5] = { 40, 1, 1, 473, 0 };

/* the scripts; gCutsceneShot of the view is the index */
struct CutsceneShot gScriptChampionshipStart[1] = { { Cutscene_ChampionshipStart, 0x7FFF } };
struct CutsceneShot gScriptVsStart[1] = { { Cutscene_VsStart, 0x7FFF } };
struct CutsceneShot gScriptVsWin[1] = { { Cutscene_VsWin, 0x7FFF } };
struct CutsceneShot gScriptVsLose[1] = { { Cutscene_VsLose, 0x7FFF } };
struct CutsceneShot gScriptVsRetire[1] = { { Cutscene_VsRetire, 0x7FFF } };
struct CutsceneShot gScriptTitleJumpA[2] = { { Cutscene_JumpAShot0, 20 }, { Cutscene_JumpAShot1, -1 } };
struct CutsceneShot gScriptTitleJumpB[2] = { { Cutscene_JumpBShot0, 20 }, { Cutscene_JumpBShot1, -1 } };
struct CutsceneShot gScriptTitle[13] = {
    { Cutscene_TitleShot0, 0x3FFF }, { Cutscene_TitleShot1, 8 }, { Cutscene_TitleShot2, 7 },
    { Cutscene_TitleShot3, 8 }, { Cutscene_TitleShot4, 7 }, { Cutscene_TitleShot5, 57 },
    { Cutscene_TitleShot6, 120 }, { Cutscene_TitleShot7, 100 }, { Cutscene_TitleShot8, 55 },
    { Cutscene_TitleShot9, 82 }, { Cutscene_TitleShot10, 100 }, { Cutscene_TitleShot11, 100 },
    { Cutscene_TitleShot12, 0x3FFF },
};
struct CutsceneShot gScriptCeremonyFirst[3] = { { Cutscene_CeremonyOpening, 328 }, { Cutscene_CeremonyFirstShot1, 84 }, { Cutscene_CeremonyFirstShot2, 0x7FFF } };
struct CutsceneShot gScriptCeremonyExpertFirst[5] = {
    { Cutscene_CeremonyOpeningExpert, 328 }, { Cutscene_CeremonyExpertFirstShot1, 123 }, { Cutscene_CeremonyExpertFirstShot2, 114 },
    { Cutscene_CeremonyExpertFirstShot3, 145 }, { Cutscene_CeremonyExpertFirstShot4, 0x7FFF },
};
struct CutsceneShot gScriptCeremonySecond[3] = { { Cutscene_CeremonyOpening, 328 }, { Cutscene_CeremonySecondShot1, 88 }, { Cutscene_CeremonySecondShot2, 0x7FFF } };
struct CutsceneShot gScriptCeremonyExpertSecond[3] = { { Cutscene_CeremonyOpeningExpert, 328 }, { Cutscene_CeremonyExpertSecondShot1, 238 }, { Cutscene_CeremonyExpertSecondShot2, 0x7FFF } };
struct CutsceneShot gScriptCeremonyThird[3] = { { Cutscene_CeremonyOpening, 328 }, { Cutscene_CeremonyThirdShot1, 115 }, { Cutscene_CeremonyThirdShot2, 0x7FFF } };
struct CutsceneShot gScriptCeremonyExpertThird[3] = { { Cutscene_CeremonyOpeningExpert, 328 }, { Cutscene_CeremonyExpertThirdShot1, 232 }, { Cutscene_CeremonyExpertThirdShot2, 0x7FFF } };
struct CutsceneShot gScriptCeremonyFourth[2] = { { Cutscene_CeremonyOpening, 328 }, { Cutscene_CeremonyFourthShot1, 0x7FFF } };

/* the value without its sign */
f32 Math_AbsF32(f32 value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

void Vec_Set(struct Vec3f *dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void Vec_SetZero(struct Vec3f *dst) {
    dst->x = 0.0f;
    dst->y = 0.0f;
    dst->z = 0.0f;
}

void Vec_Copy(struct Vec3f *dst, struct Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void Vec_CopyS16(struct Vec3s *dst, struct Vec3s *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_80098564(void) {
}

void func_8009856C(void) {
}

/* turn a vector about the vertical axis */
void Vec_RotateY(struct Vec3f *dst, struct Vec3f *src, s32 degrees) {
    struct Vec3f in;

    Vec_Copy(&in, src);
    dst->x = (in.z * gSinTable[(s32) (((f32) degrees / 360.0f) * 4096.0f) & 0xFFF]) + (gSinTable[((s32) (((f32) degrees / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * in.x);
    dst->y = in.y;
    dst->z = (in.z * gSinTable[((s32) (((f32) degrees / 360.0f) * 4096.0f) + 0x400) & 0xFFF]) - (gSinTable[(s32) (((f32) degrees / 360.0f) * 4096.0f) & 0xFFF] * in.x);
}

/* tilt a vector about the x axis; a positive angle raises what lies ahead (+z) */
void Vec_RotateX(struct Vec3f *dst, struct Vec3f *src, s32 degrees) {
    struct Vec3f in;

    Vec_Copy(&in, src);
    dst->z = (in.z * gSinTable[((s32) (((f32) degrees / 360.0f) * 4096.0f) + 0x400) & 0xFFF]) - (gSinTable[(s32) (((f32) degrees / 360.0f) * 4096.0f) & 0xFFF] * in.y);
    dst->y = (in.z * gSinTable[(s32) (((f32) degrees / 360.0f) * 4096.0f) & 0xFFF]) + (gSinTable[((s32) (((f32) degrees / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * in.y);
    dst->x = in.x;
}

/* move a value by a share (0 to 1) of what is left to the target; 0 when it is there */
s32 Math_EaseToF32(f32 *value, f32 target, f32 rate) {
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    *value = *value + ((target - *value) * rate);
    if (target == *value) {
        return 0;
    }
    return 1;
}

/* move a value by one part in `divisor` of what is left to the target; 0 when it is there */
s32 Math_EaseToS16(s16 *value, s16 target, s16 divisor) {
    s16 cur;

    cur = *value;
    if (divisor == 0) {
        *value = target;
    } else {
        cur -= target;
        cur -= cur / divisor;
        cur += target;
        *value = cur;
    }
    if (target == *value) {
        return 0;
    }
    return 1;
}

/* move a value towards the target by at most `step`; 0 when it is there */
s32 Math_StepToF32(f32 *value, f32 target, f32 step) {
    f32 left;

    left = target - *value;
    if (step < 0.0f) {
        step = -1.0f * step;
    }
    if (left > 0.0f) {
        left -= step;
        if (left > 0.0f) {
            *value = target - left;
        } else {
            *value = target;
        }
    } else {
        left += step;
        if (left < 0.0f) {
            *value = target - left;
        } else {
            *value = target;
        }
    }
    if (target == *value) {
        return 0;
    }
    return 1;
}

/* go back to the start of the path */
void Cutscene_ResetPath(s32 view) {
    gCutscenePathSegment[view] = 0;
    gCutscenePathProgress[view] = 0.0f;
    D_801CEFEC[view] = 0;
    D_801CEFF0[view] = 0;
}

/* how far the craft points up, in degrees */
f32 Cutscene_GetCraftPitch(s32 player) {
    f32 level;
    struct Craft *craft;

    craft = &gCrafts[player];
    level = sqrtf((craft->forwardX * craft->forwardX) + (craft->forwardZ * craft->forwardZ));
    return Math_Atan2(craft->forwardY, level);
}

/* the compass direction of the craft, in degrees */
f32 Cutscene_GetCraftYaw(s32 player) {
    return Math_Atan2(gCrafts[player].forwardX, gCrafts[player].forwardZ);
}

/* move a point by a share of what the craft moved in this frame */
void Cutscene_AddCraftMovement(struct Vec3f *pos, s32 player, f32 scaleX, f32 scaleY, f32 scaleZ) {
    pos->x += gCrafts[player].velX * scaleX;
    pos->y += gCrafts[player].velY * scaleY;
    pos->z += gCrafts[player].velZ * scaleZ;
}

void func_80098A5C(void) {
}

void Cutscene_ClearCraftPoses(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Vec_SetZero(&gCutsceneCraftPoses[i].pos);
        Vec_SetZero(&gCutsceneCraftPoses[i].angle);
    }
}

/* Copy the chosen parts of where the four craft are and how they lie into gCutsceneCraftPoses. A part
   that is not chosen stays as it was, so that the camera lets go of the craft; only the pitch becomes 0. */
void Cutscene_UpdateCraftPoses(u8 posX, u8 posY, u8 posZ, u8 pitch, u8 yaw) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (posX) {
            gCutsceneCraftPoses[i].pos.x = gCrafts[i].posX;
        }
        if (posY) {
            gCutsceneCraftPoses[i].pos.y = gCrafts[i].posY;
        }
        if (posZ) {
            gCutsceneCraftPoses[i].pos.z = gCrafts[i].posZ;
        }
        if (pitch) {
            gCutsceneCraftPoses[i].angle.x = Cutscene_GetCraftPitch(i);
        } else {
            gCutsceneCraftPoses[i].angle.x = 0.0f;
        }
        if (yaw) {
            gCutsceneCraftPoses[i].angle.y = Cutscene_GetCraftYaw(i);
        }
    }
}

void func_80098BFC(void) {
}

/* Change a path point to world coordinates. base says what it is relative to: see enum CutsceneBase. */
void Cutscene_ToWorld(struct Vec3f *point, s32 player, s8 base) {
    struct CutscenePose *pose;

    switch (base) {
    case BASE_CRAFT_YAW_LOW:
        pose = &gCutsceneCraftPoses[player];
        Vec_RotateY(point, point, (s32) pose->angle.y);
        point->x += pose->pos.x;
        point->y = (((point->y + pose->pos.y) - (f32) gWaterLevel) * 0.7f) + (f32) gWaterLevel;
        point->z += pose->pos.z;
        break;
    case BASE_CRAFT_YAW_WATER:
        pose = &gCutsceneCraftPoses[player];
        Vec_RotateY(point, point, (s32) pose->angle.y);
        point->x += pose->pos.x;
        point->y += (f32) gWaterLevel;
        point->z += pose->pos.z;
        break;
    case BASE_CRAFT_POSE:
        pose = &gCutsceneCraftPoses[player];
        Vec_RotateX(point, point, (s32) pose->angle.x);
        Vec_RotateY(point, point, (s32) pose->angle.y);
        point->x += pose->pos.x;
        point->y += pose->pos.y;
        point->z += pose->pos.z;
        break;
    }
}

/* take a twentieth off each part of a vector */
void Vec_EaseToZero(struct Vec3f *vec) {
    Math_EaseToF32(&vec->x, 0.0f, 0.05f);
    Math_EaseToF32(&vec->y, 0.0f, 0.05f);
    Math_EaseToF32(&vec->z, 0.0f, 0.05f);
}

void Vec_Subtract(struct Vec3f *dst, struct Vec3f *a, struct Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

/* When a cutscene begins or ends, keep how far its camera is from the camera of the game. The offsets then
   fade away by a twentieth in each frame, and the picture moves over instead of cutting. */
void Cutscene_UpdateBlend(struct CutsceneState *state, struct Vec3f *gameEye, struct Vec3f *gameAt, struct Vec3f *gameUp) {
    if (gCutsceneBlendStart[gCutsceneView] != 0) {
        if (gCutsceneIds[gCutsceneView] == 0) {
            Vec_Subtract(&gCutsceneBlends[gCutsceneView].endEye, &state->eye, gameEye);
            Vec_Subtract(&gCutsceneBlends[gCutsceneView].endAt, &state->at, gameAt);
        } else {
            Vec_Subtract(&gCutsceneBlends[gCutsceneView].startEye, &state->eye, gameEye);
            Vec_Subtract(&gCutsceneBlends[gCutsceneView].startAt, &state->at, gameAt);
        }
        gCutsceneBlendStart[gCutsceneView] = 0;
    }
    Vec_EaseToZero(&gCutsceneBlends[gCutsceneView].endEye);
    Vec_EaseToZero(&gCutsceneBlends[gCutsceneView].endAt);
    Vec_EaseToZero(&gCutsceneBlends[gCutsceneView].startEye);
    Vec_EaseToZero(&gCutsceneBlends[gCutsceneView].startAt);
}

/* distance and direction from one point to another; angles in degrees, 0 to 360, yaw 0 along +z */
void Vec_GetPolar(struct Vec3f *from, struct Vec3f *to, f32 *distance, f32 *pitch, f32 *yaw) {
    f32 dx;
    f32 dy;
    f32 dz;

    dx = to->x - from->x;
    dy = to->y - from->y;
    dz = to->z - from->z;
    *distance = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    *pitch = Math_Atan2(dy, sqrtf((dx * dx) + (dz * dz)));
    *yaw = Math_Atan2(dx, dz);
}

/* the reverse: the point at a distance and direction from another */
void Vec_SetPolar(struct Vec3f *from, struct Vec3f *to, f32 distance, f32 pitch, f32 yaw) {
    to->x = (distance * gSinTable[((s32) ((pitch / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * gSinTable[(s32) ((yaw / 360.0f) * 4096.0f) & 0xFFF]) + from->x;
    to->y = (distance * gSinTable[(s32) ((pitch / 360.0f) * 4096.0f) & 0xFFF]) + from->y;
    to->z = (distance * gSinTable[((s32) ((pitch / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * gSinTable[((s32) ((yaw / 360.0f) * 4096.0f) + 0x400) & 0xFFF]) + from->z;
}

/* a point given relative to an origin that is pitched and turned; ahead of it is -z */
void Vec_OffsetRotated(struct Vec3f *dst, struct Vec3f *origin, struct Vec3f *offset, struct Vec3f *angle) {
    struct Vec3f unused;
    f32 turned[3];

    Vec_Copy(&unused, origin);
    turned[2] = -((offset->z * gSinTable[((s32) ((angle->x / 360.0f) * 4096.0f) + 0x400) & 0xFFF]) - (gSinTable[(s32) ((angle->x / 360.0f) * 4096.0f) & 0xFFF] * offset->y));
    turned[1] = (offset->z * gSinTable[(s32) ((angle->x / 360.0f) * 4096.0f) & 0xFFF]) + (gSinTable[((s32) ((angle->x / 360.0f) * 4096.0f) + 0x400) & 0xFFF] * offset->y);
    turned[0] = offset->x;
    dst->x = (origin->x + (turned[2] * gSinTable[(s32) ((angle->y / 360.0f) * 4096.0f) & 0xFFF])) + (turned[0] * gSinTable[((s32) ((angle->y / 360.0f) * 4096.0f) + 0x400) & 0xFFF]);
    dst->y = turned[1] + origin->y;
    dst->z = (origin->z + (turned[2] * gSinTable[((s32) ((angle->y / 360.0f) * 4096.0f) + 0x400) & 0xFFF])) - (turned[0] * gSinTable[(s32) ((angle->y / 360.0f) * 4096.0f) & 0xFFF]);
}

/* one point of a uniform cubic B-spline: x, y, z and the roll; t runs from 0 to 1 */
void Cutscene_EvalSpline(f32 t, struct Vec3f *dst, f32 *dstRoll, f32 *p0, f32 *p1, f32 *p2, f32 *p3) {
    f32 weight[4];

    if (t > 1.0f) {
        t = 1.0f;
    }
    weight[0] = ((1.0f - t) * (1.0f - t) * (1.0f - t)) / 6.0f;
    weight[1] = ((t * t * t * 0.5f) - (t * t)) + 0.6666667f;
    weight[2] = (-t * t * t * 0.5f) + (t * t * 0.5f) + (t * 0.5f) + 0.16666667f;
    weight[3] = (t * t * t) / 6.0f;
    dst->x = (weight[0] * p0[0]) + (weight[1] * p1[0]) + (weight[2] * p2[0]) + (weight[3] * p3[0]);
    dst->y = (weight[0] * p0[1]) + (weight[1] * p1[1]) + (weight[2] * p2[1]) + (weight[3] * p3[1]);
    dst->z = (weight[0] * p0[2]) + (weight[1] * p1[2]) + (weight[2] * p2[2]) + (weight[3] * p3[2]);
    *dstRoll = (weight[0] * p0[3]) + (weight[1] * p1[3]) + (weight[2] * p2[3]) + (weight[3] * p3[3]);
}

/* The place on a path, in world coordinates, and then one frame further along it. Each segment takes about
   as many frames as its points say; a path of zeros does not advance. Returns 1 at the end. */
s32 Cutscene_FollowPath(struct Vec3f *dst, f32 *dstRoll, struct CutscenePathPoint *path, s16 *segment, f32 *progress) {
    s32 done;
    f32 points[4][4];
    s32 i;
    f32 speed;
    f32 t;
    f32 speedStart;
    f32 speedEnd;
    s32 first;
    s32 base;

    done = 0;
    t = *progress;
    first = *segment;
    speedStart = 0.0f;
    speedEnd = 0.0f;
    base = path[first].base;
    if (*segment < 0) {
        first = 0;
        t = 0.0f;
    }
    if ((path[first].base == -1) || (path[first + 1].base == -1) || (path[first + 2].base == -1)) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        points[i][0] = path[first + i].pos.x;
        points[i][1] = path[first + i].pos.y;
        points[i][2] = path[first + i].pos.z;
        points[i][3] = path[first + i].roll;
    }
    Cutscene_EvalSpline(t, dst, dstRoll, points[0], points[1], points[2], points[3]);
    if (path[*segment + 1].frames != 0) {
        speedStart = 1 / (f32) path[*segment + 1].frames;
    }
    if (path[*segment + 2].frames != 0) {
        speedEnd = 1 / (f32) path[*segment + 2].frames;
    }
    speed = (*progress * (speedEnd - speedStart)) + speedStart;
    *progress += speed;
    if (*progress >= 1.0f) {
        (*segment)++;
        if (path[*segment + 3].base == -1) {
            *segment = 0;
            done = 1;
        }
        *progress -= 1.0f;
    }
    if (gCutsceneView == 0) {
        Cutscene_ToWorld(dst, gPlayer1Craft, base);
    } else {
        Cutscene_ToWorld(dst, gPlayer2Craft, base);
    }
    return done;
}

/* fill in one path point, with x reversed on a mirrored course */
void Cutscene_SetPathPoint(struct CutscenePathPoint *dst, s8 base, u8 frames, s8 roll, struct Vec3s *pos, s32 mirrored) {
    dst->base = base;
    dst->frames = frames;
    dst->roll = roll;
    if (mirrored != 0) {
        dst->pos.x = -pos->x;
    } else {
        dst->pos.x = pos->x;
    }
    dst->pos.y = pos->y;
    dst->pos.z = pos->z;
}

/* Copy a path and repeat its first and last points, so that the spline starts and ends at them. The copy
   has room for 32 points. */
void Cutscene_CopyPath(struct CutscenePathPoint *dst, struct CutscenePathPoint *src, s32 mirrored) {
    s32 i;
    s32 j;

    Cutscene_SetPathPoint(&dst[0], src[0].base, src[0].frames, src[0].roll, &src[0].pos, mirrored);
    i = 1;
    j = 0;
    do {
        Cutscene_SetPathPoint(&dst[i], src[j].base, src[j].frames, src[j].roll, &src[j].pos, mirrored);
        i++;
        j++;
    } while ((src[j].base != -1) || (i + 3 >= 0x1F));
    Cutscene_SetPathPoint(&dst[i], src[0].base, src[j].frames, src[j].roll, &src[j].pos, mirrored);
    Cutscene_SetPathPoint(&dst[i + 1], src[0].base, 0, src[j].roll, &src[j].pos, mirrored);
    Cutscene_SetPathPoint(&dst[i + 2], src[0].base, 0, src[j].roll, &src[j].pos, mirrored);
    Cutscene_SetPathPoint(&dst[i + 3], -1, 0, src[j].roll, &src[j].pos, mirrored);
}

/* Follow the path of the eye and the path of the point it looks at. Both share one progress; only the
   second path gives frame counts. Returns 1 at the end. */
s32 Cutscene_FollowPaths(struct CutsceneState *state, struct CutscenePathPoint *eyePath, struct CutscenePathPoint *atPath, s32 mirrored) {
    s32 pad;

    Cutscene_CopyPath(gCutsceneEyePath, eyePath, mirrored);
    Cutscene_CopyPath(gCutsceneAtPath, atPath, mirrored);
    return Cutscene_FollowPath(&state->eye, &state->roll, gCutsceneEyePath, &gCutscenePathSegment[gCutsceneView], &gCutscenePathProgress[gCutsceneView]) | Cutscene_FollowPath(&state->at, &state->roll, gCutsceneAtPath, &gCutscenePathSegment[gCutsceneView], &gCutscenePathProgress[gCutsceneView]);
}

/* Shake the camera about an axis (0 pitch, 1 yaw, 2 roll), unless it shakes harder already. The amplitude is
   in degrees and loses `decay` in each frame; the phase moves by `step` degrees. */
void Cutscene_StartShake(s32 axis, struct CutsceneState *state, f32 amplitude, f32 decay, f32 step) {
    if ((axis >= 0) && (axis < 3)) {
        if (state->shakeAmplitude[axis] < amplitude) {
            state->shakeAmplitude[axis] = amplitude;
            state->shakeDecay[axis] = decay;
            state->shakeStep[axis] = step;
        }
    }
}

/* move the phase on; a step of 180 changes between 90 and -90, the two peaks of the sine */
void Cutscene_StepShakePhase(f32 *phase, f32 step) {
    f32 value;

    if (step == 180.0f) {
        if (*phase > 0.0f) {
            *phase = -90.0f;
        } else {
            *phase = 90.0f;
        }
    } else {
        *phase += step;
    }
    value = *phase;
    *phase = value - ((f32) (s32) (value / 360.0f) * 360.0f);
}

/* swing the point the camera looks at up and down (axis 0) or from side to side (axis 1) */
void Cutscene_ApplyShake(s32 axis, struct CutsceneState *state, struct Camera *camera) {
    f32 distance;
    f32 angle[4];
    struct Vec3f eye;
    struct Vec3f at;

    Vec_Set(&eye, camera->eyeX, camera->eyeY, camera->eyeZ);
    Vec_Set(&at, camera->atX, camera->atY, camera->atZ);
    if ((axis == 0) || (axis == 1)) {
        if ((state->shakeAmplitude[0] != 0.0f) || (state->shakeAmplitude[1] != 0.0f)) {
            Vec_GetPolar(&eye, &at, &distance, &angle[0], &angle[1]);
            angle[axis] += state->shakeAmplitude[axis] * gSinTable[(s32) ((state->shakePhase[axis] / 360.0f) * 4096.0f) & 0xFFF];
            if ((Math_AbsF32(angle[0] - 90.0f) > 10.0f) && (Math_AbsF32(angle[0] - 270.0f) > 10.0f)) {
                Vec_SetPolar(&eye, &at, distance, angle[0], angle[1]);
            }
            Cutscene_StepShakePhase(&state->shakePhase[axis], state->shakeStep[axis]);
            if (Math_StepToF32(&state->shakeAmplitude[axis], 0.0f, state->shakeDecay[axis]) == 0) {
                state->shakePhase[axis] = 0.0f;
            }
        }
        camera->atX = at.x;
        camera->atY = at.y;
        camera->atZ = at.z;
    }
}

/* tilt the camera to the left and right by changing its up vector */
void Cutscene_ApplyRollShake(struct CutsceneState *state, struct Camera *camera) {
    f32 sp84;
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 upPitch;
    f32 upYaw;
    f32 sp60;
    f32 upLength;
    struct Vec3f sp50;
    struct Vec3f sp44;
    struct Vec3f origin;
    struct Vec3f up;

    Vec_SetZero(&origin);
    Vec_Set(&up, camera->upX, camera->upY, camera->upZ);
    if (state->shakeAmplitude[2] != 0.0f) {
        dx = camera->atX - camera->eyeX;
        dy = camera->atY - camera->eyeY;
        dz = camera->atZ - camera->eyeZ;
        pitch = Math_Atan2(dy, sqrtf((dx * dx) + (dz * dz)));
        yaw = Math_Atan2(dx, dz);
        if ((Math_AbsF32(pitch - 90.0f) > 10.0f) && (Math_AbsF32(pitch - 270.0f) > 10.0f)) {
            Vec_GetPolar(&origin, &up, &upLength, &upPitch, &upYaw);
            Vec_SetPolar(&origin, &up, upLength, upPitch, upYaw - yaw);
            roll = Math_Atan2(-up.x, up.y);
            if (camera->upY == 7.0f) {
                roll = 0.0f;
            }
            Cutscene_StepShakePhase(&state->shakePhase[2], state->shakeStep[2]);
            roll += state->shakeAmplitude[2] * gSinTable[(s32) ((state->shakePhase[2] / 360.0f) * 4096.0f) & 0xFFF];
            if (Math_StepToF32(&state->shakeAmplitude[2], 0.0f, state->shakeDecay[2]) == 0) {
                state->shakePhase[2] = 0.0f;
            }
            camera->upZ = gSinTable[(s32) ((roll / 360.0f) * 4096.0f) & 0xFFF] * gSinTable[(s32) ((yaw / 360.0f) * 4096.0f) & 0xFFF];
            camera->upY = gSinTable[((s32) ((roll / 360.0f) * 4096.0f) + 0x400) & 0xFFF];
            camera->upX = -gSinTable[(s32) ((roll / 360.0f) * 4096.0f) & 0xFFF] * gSinTable[((s32) ((yaw / 360.0f) * 4096.0f) + 0x400) & 0xFFF];
        }
    }
}

/* start one of the prepared shakes, enum CutsceneShake */
void Cutscene_ShakeView(s32 view, s16 kind) {
    struct CutsceneState *state;

    switch (kind) {
    case SHAKE_YAW_ROLL:
        state = &gCutsceneStates[view & 1];
        Cutscene_StartShake(1, state, 3.0f, 0.4f, 90.0f);
        Cutscene_StartShake(2, state, 2.0f, 0.3f, 180.0f);
        break;
    case SHAKE_PITCH_ROLL:
        state = &gCutsceneStates[view & 1];
        Cutscene_StartShake(0, state, 5.0f, 0.2f, 30.0f);
        Cutscene_StartShake(2, state, 4.0f, 0.3f, 20.0f);
        break;
    case SHAKE_PITCH_LIGHT:
        state = &gCutsceneStates[view & 1];
        Cutscene_StartShake(0, state, 3.0f, 0.2f, 30.0f);
        break;
    }
}

/* shake by up to 2 degrees for a blow to the craft, if it is harder than the last one */
void Cutscene_ShakeFromImpact(struct CutsceneState *state, f32 impact) {
    f32 yaw;
    f32 roll;

    yaw = (2.0f * impact) / 7.0f;
    roll = impact / 7.0f;
    if (yaw > 2.0f) {
        yaw = 2.0f;
    }
    if (yaw > 1.0f) {
        roll = 1.0f;
    }
    impact -= 2.0f;
    if (impact < 0.0f) {
        impact = 0.0f;
    }
    if (state->lastImpact < impact) {
        Cutscene_StartShake(1, state, yaw, yaw / 10.0f, 90.0f);
        Cutscene_StartShake(2, state, roll, roll / 10.0f, 180.0f);
        state->lastImpact = impact;
    }
}

/* shake the camera of the game when the craft of this view hits something */
void Cutscene_ShakeFromCraft(struct CutsceneState *state) {
    struct Craft *craft;

    craft = &gCrafts[(gCutsceneView == 0) ? gPlayer1Craft : gPlayer2Craft];
    if ((craft->objectHit + (craft->postHit + craft->wallHit + craft->boxHit + craft->groundHit)) != 0.0f) {
        Cutscene_ShakeFromImpact(state, craft->buoyHit / 2.0f);
        Cutscene_ShakeFromImpact(state, craft->postHit);
        Cutscene_ShakeFromImpact(state, craft->craftHit / 2.0f);
        Cutscene_ShakeFromImpact(state, craft->wallHit);
        Cutscene_ShakeFromImpact(state, craft->objectHit);
    } else {
        state->lastImpact = 0.0f;
    }
}

/* change to a shot of a cutscene */
void Cutscene_Start(u8 cutscene, s16 shot) {
    gCutsceneIds[gCutsceneView] = cutscene;
    gCutsceneShot[gCutsceneView] = shot;
    gCutsceneTimer[gCutsceneView] = 0x4000;
    Cutscene_ResetPath(gCutsceneView);
}

/* call a function only in these frames of the shot; a last frame of -1 has no end */
s32 Cutscene_CallBetween(void (*func)(struct CutsceneState *), struct CutsceneState *state, s16 firstFrame, s16 lastFrame) {
    s16 frame;

    frame = gCutsceneTimer[gCutsceneView];
    if ((frame >= firstFrame) && ((lastFrame == -1) || (lastFrame >= frame))) {
        func(state);
    }
    return 0;
}

/* first frame of the cutscenes before a race */
void Cutscene_BeginRaceStart(struct CutsceneState *state) {
    Cutscene_ResetPath(gCutsceneView);
    Cutscene_UpdateCraftPoses(1, 1, 1, 1, 1);
}

/* stop the cutscene and let the view move over to the camera of the game */
void Cutscene_End(struct CutsceneState *state) {
    gCutsceneBlendStart[gCutsceneView] = 1;
    gCutsceneTimer[gCutsceneView] = -0x8000;
}

/* CUTSCENE_CHAMPIONSHIP_START: around the player at the start line, one path for each starting position */
void Cutscene_ChampionshipStart(struct CutsceneState *state) {
    Cutscene_CallBetween(Cutscene_BeginRaceStart, state, 0, 0);
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 0);
    if (gGameMode == 4) {
        switch (D_801C293C[gPlayer1Craft].racePosition) {
        case 0:
            Cutscene_FollowPaths(state, gPathStart1Eye, gPathStart1At, gGateOpenSide);
            break;
        case 1:
            Cutscene_FollowPaths(state, gPathStart2Eye, gPathStart2At, gGateOpenSide);
            break;
        case 2:
            Cutscene_FollowPaths(state, gPathStart3Eye, gPathStart3At, gGateOpenSide);
            break;
        default:
            Cutscene_FollowPaths(state, gPathStart4Eye, gPathStart4At, gGateOpenSide);
            break;
        }
        Cutscene_CallBetween(Cutscene_End, state, 0x59, 0x59);
    }
}

/* CUTSCENE_VS_START: the same for two players, each in their own view */
void Cutscene_VsStart(struct CutsceneState *state) {
    Cutscene_CallBetween(Cutscene_BeginRaceStart, state, 0, 0);
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 0);
    if (gCutsceneView == 0) {
        Cutscene_FollowPaths(state, gPathVsStartView0Eye, gPathVsStartView0At, gGateOpenSide);
    } else {
        Cutscene_FollowPaths(state, gPathVsStartView1Eye, gPathVsStartView1At, gGateOpenSide);
    }
    Cutscene_CallBetween(Cutscene_End, state, 0x43, 0x43);
}

/* first frame of the cutscenes after a two-player race */
void Cutscene_BeginVsFinish(struct CutsceneState *state) {
    Cutscene_ResetPath(gCutsceneView);
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
}

/* CUTSCENE_VS_WIN: towards the rider who celebrates */
void Cutscene_VsWin(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_CallBetween(Cutscene_BeginVsFinish, state, 0, 0);
    Cutscene_FollowPaths(state, gPathVsWinEye, gPathVsWinAt, gGateOpenSide);
}

void Cutscene_VsLoseShake(struct CutsceneState *state) {
    Cutscene_ShakeView(gCutsceneView, SHAKE_PITCH_LIGHT);
}

/* CUTSCENE_VS_LOSE: away from the rider who lost, with a shake in frame 13 */
void Cutscene_VsLose(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 0);
    Cutscene_CallBetween(Cutscene_BeginVsFinish, state, 0, 0);
    Cutscene_CallBetween(Cutscene_VsLoseShake, state, 0xD, 0xD);
    Cutscene_FollowPaths(state, gPathVsLoseEye, gPathVsLoseAt, gGateOpenSide);
}

void Cutscene_VsRetireShake(struct CutsceneState *state) {
    Cutscene_ShakeView(gCutsceneView, SHAKE_PITCH_ROLL);
}

/* CUTSCENE_VS_RETIRE: nearly the same paths, and a shake in frame 29 */
void Cutscene_VsRetire(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_CallBetween(Cutscene_BeginVsFinish, state, 0, 0);
    Cutscene_CallBetween(Cutscene_VsRetireShake, state, 0x1D, 0x1D);
    Cutscene_FollowPaths(state, gPathVsRetireEye, gPathVsRetireAt, gGateOpenSide);
}

/* if the rider falls off (animations 0x17 and 0x18), the title sequence goes on with shot 6 */
void Cutscene_CheckTitleFall(struct CutsceneState *state) {
    if ((gScreen == 0) && ((gCrafts[gPlayer1Craft].anim == 0x18) || (gCrafts[gPlayer1Craft].anim == 0x17))) {
        Cutscene_Start(CUTSCENE_TITLE, 6);
    }
}

void Cutscene_GoToTitleShot10(struct CutsceneState *state) {
    Cutscene_Start(CUTSCENE_TITLE, 0xA);
}

/* If the craft lies more than 100 above the water within 16 frames of a blow from below, show the jump with
   one of the two jump cameras in turn. */
void Cutscene_CheckTitleJump(struct CutsceneState *state) {
    if (gScreen == 0) {
        if (gCrafts[gPlayer1Craft].boxHit > 0.0f) {
            state->jumpTimer = 0x10;
        }
        if (state->jumpTimer > 0) {
            state->jumpTimer--;
            if ((gCrafts[gPlayer1Craft].posY - (f32) gWaterLevel) > 100.0f) {
                if (gCutsceneIds[0] == CUTSCENE_TITLE_JUMP_A) {
                    Cutscene_Start(CUTSCENE_TITLE_JUMP_B, 0);
                } else {
                    Cutscene_Start(CUTSCENE_TITLE_JUMP_A, 0);
                }
                gTitleJumpCount++;
            }
        }
    }
}

/* The camera flies along with a share of the speed of the craft and looks at a point beside it. Points used:
   0 the eye and its angles, 1 the point it looks at, 2 the offset of that point from the craft. */
void Cutscene_FollowJump(struct CutsceneState *state, f32 shareX, f32 shareY, f32 shareZ) {
    struct Vec3f craftPos;
    struct Vec3f unused1;
    struct Vec3f unused2;

    Cutscene_AddCraftMovement(&gCutscenePoints[0].pos, gPlayer1Craft, shareX, shareY, shareZ);
    Vec_Set(&craftPos, gCrafts[gPlayer1Craft].posX, gCrafts[gPlayer1Craft].posY, gCrafts[gPlayer1Craft].posZ);
    Vec_OffsetRotated(&gCutscenePoints[1].pos, &craftPos, &gCutscenePoints[2].pos, &gCutscenePoints[0].angle);
    gCutscenePoints[1].pos.y = ((gCrafts[gPlayer1Craft].posY - state->at.y) * 0.8f) + state->at.y;
    Vec_Copy(&state->eye, &gCutscenePoints[0].pos);
    Vec_Copy(&state->at, &gCutscenePoints[1].pos);
}

void Cutscene_PlaceJumpCamera(struct CutsceneState *state, struct CutscenePathPoint *eyePath, f32 offsetX, f32 offsetY, f32 offsetZ) {
    Vec_Set(&gCutscenePoints[2].pos, offsetX, offsetY, offsetZ);
    Vec_Set(&gCutscenePoints[0].angle, 0.0f, Cutscene_GetCraftYaw(gPlayer1Craft), 0.0f);
    Cutscene_CopyPath(gCutsceneEyePath, eyePath, 0);
    Cutscene_FollowPath(&gCutscenePoints[0].pos, &state->roll, gCutsceneEyePath, &gCutscenePathSegment[gCutsceneView], &gCutscenePathProgress[gCutsceneView]);
}

void Cutscene_BeginJump(struct CutsceneState *state) {
    Cutscene_ResetPath(gCutsceneView);
}

void Cutscene_PlaceJumpCameraA(struct CutsceneState *state) {
    Cutscene_PlaceJumpCamera(state, gPathJumpAEye, -150.0f, 0.0f, 100.0f);
}

void Cutscene_FollowJumpA(struct CutsceneState *state) {
    Cutscene_FollowJump(state, 0.65f, 0.47f, 0.65f);
}

/* second shot of both jump cameras: behind the craft as it lands */
void Cutscene_JumpLanding(struct CutsceneState *state) {
    f32 atY;

    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_CallBetween(Cutscene_BeginJump, state, 0, 0);
    Cutscene_FollowPaths(state, gPathJumpLandingEye, gPathJumpLandingAt, 0);
    atY = state->at.y;
    state->at.y = ((gCrafts[gPlayer1Craft].posY - atY) * 0.5f) + atY;
}

void Cutscene_GoToTitleShot6(struct CutsceneState *state) {
    Cutscene_Start(CUTSCENE_TITLE, 6);
}

/* CUTSCENE_TITLE_JUMP_A: from ahead of the flying craft, looking back */
void Cutscene_JumpAShot0(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 1, 1);
    Cutscene_CallBetween(Cutscene_BeginJump, state, 0, 0);
    Cutscene_CallBetween(Cutscene_PlaceJumpCameraA, state, 0, 0);
    Cutscene_CallBetween(Cutscene_FollowJumpA, state, 0, -1);
}

/* the landing; another jump after frame 30 starts the other jump camera */
void Cutscene_JumpAShot1(struct CutsceneState *state) {
    Cutscene_JumpLanding(state);
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0x1E, -1);
    Cutscene_CallBetween(Cutscene_GoToTitleShot6, state, 0x50, 0x50);
}

void Cutscene_PlaceJumpCameraB(struct CutsceneState *state) {
    Cutscene_PlaceJumpCamera(state, gPathJumpBEye, 0.0f, 0.0f, -50.0f);
}

void Cutscene_FollowJumpB(struct CutsceneState *state) {
    Cutscene_FollowJump(state, 0.74f, 0.47f, 0.74f);
    state->at.y = ((gCrafts[gPlayer1Craft].posY - state->eye.y) * 0.7f) + state->eye.y;
}

/* CUTSCENE_TITLE_JUMP_B: from behind the flying craft */
void Cutscene_JumpBShot0(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 1, 1);
    Cutscene_CallBetween(Cutscene_BeginJump, state, 0, 0);
    Cutscene_CallBetween(Cutscene_PlaceJumpCameraB, state, 0, 0);
    Cutscene_CallBetween(Cutscene_FollowJumpB, state, 0, -1);
    gCutscenePoints[1].pos.x -= 20.0f;
}

void Cutscene_JumpBShot1(struct CutsceneState *state) {
    Cutscene_JumpLanding(state);
    Cutscene_CallBetween(Cutscene_GoToTitleShot6, state, 0x3C, 0x3C);
}

void func_8009B100(void) {
}

/* the title sequence starts again with shot 6 */
void Cutscene_RepeatTitleShots(struct CutsceneState *state) {
    Cutscene_Start(CUTSCENE_TITLE, 6);
}

void Cutscene_BeginTitleShot(struct CutsceneState *state) {
    Cutscene_ResetPath(gCutsceneView);
    Cutscene_UpdateCraftPoses(1, 1, 1, 1, 1);
    gTitleMusicCue = 0;
}

/* make this the last frame of a shot of 0x3FFF frames */
void Cutscene_FinishShot(struct CutsceneState *state) {
    gCutsceneTimer[gCutsceneView] = 0x3FFF;
}

/* Title sequence, shot 0: the flight in over the water. It lasts until the music gives the cue. */
void Cutscene_TitleShot0(struct CutsceneState *state) {
    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle0Eye, gPathTitle0At, 0);
    if (gTitleMusicCue != 0) {
        Cutscene_FinishShot(state);
        gTitleMusicCue = 0;
    }
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0xA0, -1);
}

/* shot 5: at a fixed place on the course */
void Cutscene_TitleShot5(struct CutsceneState *state) {
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle5Eye, gPathTitle5At, 0);
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0, -1);
}

/* shot 4: close to the craft, tilted by 45 degrees */
void Cutscene_TitleShot4(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle4Eye, gPathTitle4At, 0);
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0, -1);
}

/* shot 1: from ahead, drifting along with 0.4 of the speed of the craft */
void Cutscene_TitleShot1(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(0, 1, 0, 0, 0);
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle1Eye, gPathTitle1At, 0);
    Cutscene_AddCraftMovement(&gCutsceneCraftPoses[gPlayer1Craft].pos, gPlayer1Craft, 0.4f, 0.0f, 0.4f);
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0, -1);
}

/* shot 2: from beside the craft, looking forward, with 0.2 of its speed */
void Cutscene_TitleShot2(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(0, 1, 0, 0, 0);
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle2Eye, gPathTitle2At, 0);
    Cutscene_AddCraftMovement(&gCutsceneCraftPoses[gPlayer1Craft].pos, gPlayer1Craft, 0.2f, 0.0f, 0.2f);
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0, -1);
}

/* shot 3: close to the craft, fixed to it */
void Cutscene_TitleShot3(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle3Eye, gPathTitle3At, 0);
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0, -1);
}

/* shots 8 and 9: where the eye and the point it looks at lie from the craft */
void Cutscene_SetChaseOffsets(struct CutsceneState *state) {
    Vec_Set(&gCutscenePoints[0].pos, 56.0f, 50.0f, -238.0f);
    Vec_Set(&gCutscenePoints[1].pos, -100.0f, -80.0f, -50.0f);
}

void Cutscene_PlaceChaseCamera(struct CutsceneState *state) {
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_ResetPath(gCutsceneView);
    Vec_OffsetRotated(&gCutscenePoints[2].pos, &gCutsceneCraftPoses[gPlayer1Craft].pos, &gCutscenePoints[0].pos, &gCutsceneCraftPoses[gPlayer1Craft].angle);
    Vec_OffsetRotated(&gCutscenePoints[3].pos, &gCutsceneCraftPoses[gPlayer1Craft].pos, &gCutscenePoints[1].pos, &gCutsceneCraftPoses[gPlayer1Craft].angle);
    gCutscenePoints[2].pos.y = gCutscenePoints[0].pos.y + (f32) gWaterLevel;
}

/* The craft catches up with the camera: that starts ahead of it, moves with a share of its speed and looks
   at a point near it that it follows with a delay. It always looks at least 18 degrees down. Points used:
   2 the eye, 3 the point. */
void Cutscene_ChaseCraft(struct CutsceneState *state, f32 shareX, f32 shareZ) {
    struct Vec3f unused;
    struct Vec3f target;
    f32 pitch;
    f32 yaw;
    f32 distance;

    Vec_Copy(&state->eye, &gCutscenePoints[2].pos);
    Vec_Copy(&state->at, &gCutscenePoints[3].pos);
    Vec_GetPolar(&state->eye, &state->at, &distance, &pitch, &yaw);
    if ((pitch >= 0.0f) && (pitch <= 90.0f)) {
        pitch = 342.0f;
    }
    if (pitch > 342.0f) {
        pitch = 342.0f;
    }
    pitch = ((pitch - 342.0f) * 0.75f) + 342.0f;
    Vec_SetPolar(&state->eye, &state->at, distance, pitch, yaw);
    Cutscene_UpdateCraftPoses(1, 0, 1, 0, 0);
    Vec_OffsetRotated(&target, &gCutsceneCraftPoses[gPlayer1Craft].pos, &gCutscenePoints[1].pos, &gCutsceneCraftPoses[gPlayer1Craft].angle);
    Math_EaseToF32(&gCutscenePoints[3].pos.x, target.x, 0.3f);
    Math_EaseToF32(&gCutscenePoints[3].pos.z, target.z, 0.3f);
    Cutscene_AddCraftMovement(&gCutscenePoints[2].pos, gPlayer1Craft, shareX, 0.0f, shareZ);
    Cutscene_AddCraftMovement(&gCutscenePoints[3].pos, gPlayer1Craft, shareX, 0.0f, shareZ);
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0xA, -1);
}

/* shot 8: the craft passes a slower camera */
void Cutscene_TitleShot8(struct CutsceneState *state) {
    Cutscene_CallBetween(Cutscene_SetChaseOffsets, state, 0, 0);
    Cutscene_CallBetween(Cutscene_PlaceChaseCamera, state, 0, 0);
    Cutscene_ChaseCraft(state, 0.6f, 0.6f);
    state->roll = 3.0f;
}

/* shot 9: the same with other shares and tilted the other way */
void Cutscene_TitleShot9(struct CutsceneState *state) {
    Cutscene_CallBetween(Cutscene_SetChaseOffsets, state, 0, 0);
    Cutscene_CallBetween(Cutscene_PlaceChaseCamera, state, 0, 0);
    Cutscene_ChaseCraft(state, 0.3f, 0.7f);
    state->roll = -4.0f;
}

/* Shot 6: from far ahead, past the craft. Until the first jump the direction is 165 degrees. Once shot 7 has
   been shown, shot 10 follows. */
void Cutscene_TitleShot6(struct CutsceneState *state) {
    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 0);
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    if (gTitleJumpCount == 0) {
        gCutsceneCraftPoses[gPlayer1Craft].angle.y = 165.0f;
    }
    Cutscene_FollowPaths(state, gPathTitle6Eye, gPathTitle6At, 0);
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0xA, -1);
    if (gTitleShot7Played != 0) {
        Cutscene_CallBetween(Cutscene_GoToTitleShot10, state, 0x77, 0x77);
    }
}

/* shot 10: rises ahead of the craft with 0.85 of its speed */
void Cutscene_TitleShot10(struct CutsceneState *state) {
    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_AddCraftMovement(&gCutsceneCraftPoses[gPlayer1Craft].pos, gPlayer1Craft, 0.85f, 0.0f, 0.85f);
    Cutscene_FollowPaths(state, gPathTitle10Eye, gPathTitle10At, 0);
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0xA, -1);
}

/* shot 7: from ahead of the craft around its side */
void Cutscene_TitleShot7(struct CutsceneState *state) {
    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_FollowPaths(state, gPathTitle7Eye, gPathTitle7At, 0);
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0xA, -1);
    gTitleShot7Played = 1;
}

/* shot 11: from beside the craft to ahead of it, up and down with 0.7 of its height */
void Cutscene_TitleShot11(struct CutsceneState *state) {
    f32 rise;

    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 0);
    Cutscene_FollowPaths(state, gPathTitle11Eye, gPathTitle11At, 0);
    rise = (gCutsceneCraftPoses[gPlayer1Craft].pos.y - (f32) gWaterLevel) * 0.7f;
    state->eye.y += rise;
    state->at.y += rise;
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0xA, -1);
}

/* shot 12: a long ride close to the craft, looking forward; in frame 280 the sequence goes back to shot 6 */
void Cutscene_TitleShot12(struct CutsceneState *state) {
    f32 rise;

    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_CallBetween(Cutscene_BeginTitleShot, state, 0, 0);
    Cutscene_UpdateCraftPoses(1, 1, 1, 0, 1);
    Cutscene_FollowPaths(state, gPathTitle12Eye, gPathTitle12At, 0);
    rise = (gCutsceneCraftPoses[gPlayer1Craft].pos.y - (f32) gWaterLevel) * 0.75f;
    state->eye.y += rise;
    state->at.y += rise;
    Cutscene_CallBetween(Cutscene_CheckTitleJump, state, 0, -1);
    Cutscene_CallBetween(Cutscene_RepeatTitleShots, state, 0x118, 0x118);
    Cutscene_CallBetween(Cutscene_CheckTitleFall, state, 0x14, -1);
}

void Cutscene_BeginCeremonyShot(struct CutsceneState *state) {
    Cutscene_ResetPath(gCutsceneView);
    Vec_Set(&gCutsceneCraftPoses[gPlayer1Craft].pos, 0.0f, 0.0f, 0.0f);
}

void Cutscene_PlayCeremonyPaths(struct CutsceneState *state, struct CutscenePathPoint *eyePath, struct CutscenePathPoint *atPath, f32 fov) {
    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = fov;
    }
    Cutscene_CallBetween(Cutscene_BeginCeremonyShot, state, 0, 0);
    Cutscene_FollowPaths(state, eyePath, atPath, 0);
}

void func_8009BEB4(void) {
}

/* Award ceremony, first shot after the Expert championship */
void Cutscene_CeremonyOpeningExpert(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertOpeningEye, gPathCeremonyExpertOpeningAt, 45.0f);
}

/* first shot of all the other ceremonies */
void Cutscene_CeremonyOpening(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyOpeningEye, gPathCeremonyOpeningAt, 45.0f);
}

/* the later shots, named by final place and number */
void Cutscene_CeremonyFirstShot2(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyFirst2Eye, gPathCeremonyFirst2At, 45.0f);
}

void Cutscene_CeremonySecondShot2(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonySecond2Eye, gPathCeremonySecond2At, 45.0f);
}

void Cutscene_CeremonyThirdShot2(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyThird2Eye, gPathCeremonyThird2At, 45.0f);
}

void Cutscene_CeremonyFirstShot1(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyFirst1Eye, gPathCeremonyFirst1At, 45.0f);
}

void Cutscene_CeremonySecondShot1(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonySecond1Eye, gPathCeremonySecond1At, 45.0f);
}

void Cutscene_CeremonyThirdShot1(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyThird1Eye, gPathCeremonyThird1At, 45.0f);
}

void func_8009C03C(void) {
}

void Cutscene_CeremonyExpertFirstShot1(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertFirst1Eye, gPathCeremonyExpertFirst1At, 45.0f);
}

void Cutscene_CeremonyExpertFirstShot2(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertFirst2Eye, gPathCeremonyExpertFirst2At, 45.0f);
}

void Cutscene_CeremonyExpertFirstShot3(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertFirst3Eye, gPathCeremonyExpertFirst3At, 45.0f);
}

void Cutscene_CeremonyExpertFirstShot4(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertFirst4Eye, gPathCeremonyExpertFirst4At, 45.0f);
}

void Cutscene_CeremonyExpertSecondShot1(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertSecond1Eye, gPathCeremonyExpertSecond1At, 45.0f);
}

void Cutscene_CeremonyExpertSecondShot2(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertSecond2Eye, gPathCeremonyExpertSecond2At, 45.0f);
}

void Cutscene_CeremonyExpertThirdShot1(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertThird1Eye, gPathCeremonyExpertThird1At, 45.0f);
}

void Cutscene_CeremonyExpertThirdShot2(struct CutsceneState *state) {
    Cutscene_PlayCeremonyPaths(state, gPathCeremonyExpertThird2Eye, gPathCeremonyExpertThird2At, 45.0f);
}

void Cutscene_CeremonyFourthShot1(struct CutsceneState *state) {
    if (gCutsceneCameras[gCutsceneView] != NULL) {
        gCutsceneCameras[gCutsceneView]->fov = 45.0f;
    }
    Cutscene_CallBetween(Cutscene_BeginCeremonyShot, state, 0, 0);
    Cutscene_FollowPaths(state, gPathCeremonyFourth1Eye, gPathCeremonyFourth1At, 0);
}

/* distance of the camera from the point (2755, 60, 1000) of the ceremony; no code uses it */
void Cutscene_MeasureCeremonyDistance(struct CutsceneState *state) {
    f32 dz;
    f32 dx;
    f32 dy;

    if (gScreen == 0x15) {
        dx = 2755.0f - state->eye.x;
        dy = 60.0f - state->eye.y;
        dz = 1000.0f - state->eye.z;
        gCeremonyCameraDistance = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        return;
    }
    gCeremonyCameraDistance = -1.0f;
}

/* Run the current shot of the cutscene and count its frames; after the last one comes the next shot. A shot
   can leave 0x4000 in the timer (a new shot was chosen) or 0x8000 (the cutscene is over). */
void Cutscene_RunScript(struct CutsceneState *state) {
    s32 pad[3];
    s16 frames;

    switch (state->cutscene) {
    case CUTSCENE_CHAMPIONSHIP_START:
        frames = gScriptChampionshipStart[gCutsceneShot[gCutsceneView]].frames;
        gScriptChampionshipStart[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_VS_START:
        frames = gScriptVsStart[gCutsceneShot[gCutsceneView]].frames;
        gScriptVsStart[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_VS_WIN:
        frames = gScriptVsWin[gCutsceneShot[gCutsceneView]].frames;
        gScriptVsWin[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_VS_LOSE:
        frames = gScriptVsLose[gCutsceneShot[gCutsceneView]].frames;
        gScriptVsLose[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_VS_RETIRE:
        frames = gScriptVsRetire[gCutsceneShot[gCutsceneView]].frames;
        gScriptVsRetire[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_TITLE_JUMP_A:
        frames = gScriptTitleJumpA[gCutsceneShot[gCutsceneView]].frames;
        gScriptTitleJumpA[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_TITLE_JUMP_B:
        frames = gScriptTitleJumpB[gCutsceneShot[gCutsceneView]].frames;
        gScriptTitleJumpB[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_TITLE:
        if (gCutsceneCameras[gCutsceneView] != NULL) {
            gCutsceneCameras[gCutsceneView]->fov = 75.0f;
        }
        frames = gScriptTitle[gCutsceneShot[gCutsceneView]].frames;
        gScriptTitle[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_FIRST:
        frames = gScriptCeremonyFirst[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonyFirst[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_SECOND:
        frames = gScriptCeremonySecond[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonySecond[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_THIRD:
        frames = gScriptCeremonyThird[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonyThird[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_FOURTH:
        frames = gScriptCeremonyFourth[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonyFourth[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_EXPERT_FIRST:
        frames = gScriptCeremonyExpertFirst[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonyExpertFirst[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_EXPERT_SECOND:
        frames = gScriptCeremonyExpertSecond[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonyExpertSecond[gCutsceneShot[gCutsceneView]].func(state);
        break;
    case CUTSCENE_CEREMONY_EXPERT_THIRD:
        frames = gScriptCeremonyExpertThird[gCutsceneShot[gCutsceneView]].frames;
        gScriptCeremonyExpertThird[gCutsceneShot[gCutsceneView]].func(state);
        break;
    }
    if ((frames != 0) && !(gCutsceneTimer[gCutsceneView] & 0xC000)) {
        if (gCutsceneTimer[gCutsceneView] < 0x3FFF) {
            gCutsceneTimer[gCutsceneView]++;
        }
        if (frames == gCutsceneTimer[gCutsceneView]) {
            gCutsceneTimer[gCutsceneView] = 0;
            gCutsceneShot[gCutsceneView]++;
            Cutscene_ResetPath(gCutsceneView);
        }
    } else if (gCutsceneTimer[gCutsceneView] & 0x4000) {
        gCutsceneTimer[gCutsceneView] = 0;
        Cutscene_ResetPath(gCutsceneView);
    } else {
        gCutsceneIds[gCutsceneView] = 0;
        gCutsceneShot[gCutsceneView] = 0;
        gCutsceneTimer[gCutsceneView] = 0;
        Cutscene_ResetPath(gCutsceneView);
    }
    Cutscene_MeasureCeremonyDistance(state);
}

void Cutscene_InitView(struct CutsceneState *state, s32 view) {
    gCutsceneCameras[view] = NULL;
    gCutsceneIds[view] = 0;
    Vec_SetZero((struct Vec3f *) state->shakeAmplitude);
    Vec_SetZero((struct Vec3f *) state->shakePhase);
    Vec_SetZero((struct Vec3f *) state->shakeStep);
    Vec_SetZero((struct Vec3f *) state->shakeDecay);
    state->cutscene = 0;
    state->jumpTimer = 0;
    state->lastImpact = 0.0f;
    Vec_SetZero(&state->eye);
    Vec_Set(&state->at, 0.0f, 0.0f, 500.0f);
    Vec_SetZero(&state->lastEye);
    Vec_Set(&state->lastAt, 0.0f, 0.0f, 500.0f);
    Vec_Set(&state->lastUp, 0.0f, 1.0f, 0.0f);
    state->roll = 0.0f;
    gCutsceneShot[view] = 0;
    gCutsceneTimer[view] = 0;
    D_801CEA9C[view] = 0;
    gCutsceneBlendStart[view] = 0;
    Vec_SetZero(&gCutsceneBlends[view].endEye);
    Vec_SetZero(&gCutsceneBlends[view].endAt);
    Vec_SetZero(&gCutsceneBlends[view].unk18);
    Vec_SetZero(&gCutsceneBlends[view].startEye);
    Vec_SetZero(&gCutsceneBlends[view].startAt);
    Vec_SetZero(&gCutsceneBlends[view].unk3C);
}

/* Forget everything and choose the cutscene the mode begins with, if any. The title sequence is shown only every
   second time. */
void Cutscene_Init(void) {
    s32 i;

    gTitleMusicCue = 0;
    gTitleShot7Played = 0;
    Cutscene_InitView(&gCutsceneStates[0], 0);
    Cutscene_InitView(&gCutsceneStates[1], 1);
    D_801CEAA0 = 0;
    Cutscene_ResetPath(0);
    Cutscene_ResetPath(1);
    for (i = 0; i < 32; i++) {
        gCutsceneEyePath[i].base = -1;
        gCutsceneAtPath[i].base = -1;
    }
    for (i = 0; i < 10; i++) {
        Vec_SetZero(&gCutscenePoints[i].pos);
        Vec_SetZero(&gCutscenePoints[i].angle);
    }
    Cutscene_ClearCraftPoses();
    if (gScreen == 0) {
        if ((gTitleCutsceneToggle & 1) == 0) {
            gCutsceneIds[0] = CUTSCENE_TITLE;
        }
        gTitleCutsceneToggle++;
        gTitleCutsceneToggle &= 1;
    } else {
        gTitleCutsceneToggle = 0;
    }
    if ((gGameMode == 4) && (gCourseID != DOLPHIN_PARK)) {
        gCutsceneIds[0] = CUTSCENE_CHAMPIONSHIP_START;
    }
    if ((gGameMode == 1) && (gCourseID != DOLPHIN_PARK) && (gScreen == 1)) {
        gCutsceneIds[0] = CUTSCENE_VS_START;
        gCutsceneIds[1] = CUTSCENE_VS_START;
    }
    gCeremonyCameraDistance = -1.0f;
    gTitleJumpCount = 0;
    if (gScreen == 0x15) {
        gCutsceneIds[0] = gCeremonyCutscenes[gDifficulty][D_801C293C[gPlayer1Craft].championshipRank];
    }
}

s32 func_8009CB68(void) {
    return 0;
}

/* The cutscene that runs in the view. After a two-player race one starts when the rider changes to the
   animation for winning (1), losing (4) or retiring (5). */
u8 Cutscene_Select(struct CutsceneState *state, struct Camera *camera) {
    s32 player;

    if (gCutsceneIds[camera->view] == 0) {
        D_801CEAA0 = 0;
        if (gCutsceneIds[camera->view] != 0) {
            Vec_Set(&state->lastEye, camera->eyeX, camera->eyeY, camera->eyeZ);
            Vec_Set(&state->lastAt, camera->atX, camera->atY, camera->atZ);
            Vec_Set(&state->lastUp, camera->upX, camera->upY, camera->upZ);
        }
        if ((gGameMode == 1) && (gCourseID != DOLPHIN_PARK) && (gScreen == 1)) {
            player = (gCutsceneView != 0) ? gPlayer2Craft : gPlayer1Craft;
            if (gCrafts[player].anim == 1) {
                gCutsceneIds[gCutsceneView] = CUTSCENE_VS_WIN;
            }
            if (gCrafts[player].anim == 4) {
                gCutsceneIds[gCutsceneView] = CUTSCENE_VS_LOSE;
            }
            if (gCrafts[player].anim == 5) {
                gCutsceneIds[gCutsceneView] = CUTSCENE_VS_RETIRE;
            }
        }
    } else {
        goto end;
    }
    if (gCutsceneIds[camera->view]) {
    }
end:
    return gCutsceneIds[camera->view];
}

/* cutscenes run only in the title (0), a race (1) and the award ceremony (0x15) */
u8 Cutscene_UpdateIfAllowed(struct Camera *camera) {
    if ((gScreen == 1) || (gScreen == 0x15) || (gScreen == 0)) {
        Cutscene_Update(camera);
    } else {
        gCutsceneIds[camera->view] = 0;
    }
    return gCutsceneIds[camera->view];
}

/* Once in every frame for each view, after the camera of the game was set: if a cutscene runs, it replaces that
   camera. Then come the offsets that hide the change and the shaking. While the game is paused the camera of a
   cutscene stands still. */
u8 Cutscene_Update(struct Camera *camera) {
    f32 pitch;
    f32 yaw;
    f32 distance;
    struct Vec3f gameEye;
    struct Vec3f gameAt;
    struct Vec3f gameUp;
    struct CutsceneState *state;

    state = &gCutsceneStates[camera->view];
    gCutsceneView = camera->view;
    gCutsceneCameras[gCutsceneView] = camera;
    Vec_Set(&gameEye, camera->eyeX, camera->eyeY, camera->eyeZ);
    Vec_Set(&gameAt, camera->atX, camera->atY, camera->atZ);
    Vec_Set(&gameUp, camera->upX, camera->upY, camera->upZ);
    camera->eyeX += gCutsceneBlends[gCutsceneView].endEye.x;
    camera->eyeY += gCutsceneBlends[gCutsceneView].endEye.y;
    camera->eyeZ += gCutsceneBlends[gCutsceneView].endEye.z;
    camera->atX += gCutsceneBlends[gCutsceneView].endAt.x;
    camera->atY += gCutsceneBlends[gCutsceneView].endAt.y;
    camera->atZ += gCutsceneBlends[gCutsceneView].endAt.z;
    if (gCurrentPauseMenuOption == -1) {
        state->cutscene = Cutscene_Select(state, camera);
        if (state->cutscene != 0) {
            state->eye.x = camera->eyeX;
            state->eye.y = camera->eyeY;
            state->eye.z = camera->eyeZ;
            state->at.x = camera->atX;
            state->at.y = camera->atY;
            state->at.z = camera->atZ;
            Cutscene_RunScript(state);
            Vec_GetPolar(&state->eye, &state->at, &distance, &pitch, &yaw);
            if ((pitch >= 80.0f) && (pitch < 180.0f)) {
                pitch = 80.0f;
            }
            if ((pitch >= 180.0f) && (pitch < 280.0f)) {
                pitch = 280.0f;
            }
            if ((pitch == 80.0f) || (pitch == 280.0f)) {
                Vec_SetPolar(&state->eye, &state->at, distance, pitch, yaw);
            }
            camera->upZ = gSinTable[(s32) ((state->roll / 360.0f) * 4096.0f) & 0xFFF] * gSinTable[(s32) ((yaw / 360.0f) * 4096.0f) & 0xFFF];
            camera->upY = gSinTable[((s32) ((state->roll / 360.0f) * 4096.0f) + 0x400) & 0xFFF];
            camera->upX = -gSinTable[(s32) ((state->roll / 360.0f) * 4096.0f) & 0xFFF] * gSinTable[((s32) ((yaw / 360.0f) * 4096.0f) + 0x400) & 0xFFF];
            camera->eyeX = state->eye.x;
            camera->eyeY = state->eye.y;
            camera->eyeZ = state->eye.z;
            camera->atX = state->at.x;
            camera->atY = state->at.y;
            camera->atZ = state->at.z;
        }
        Cutscene_UpdateBlend(state, &gameEye, &gameAt, &gameUp);
        camera->eyeX -= gCutsceneBlends[gCutsceneView].startEye.x;
        camera->eyeY -= gCutsceneBlends[gCutsceneView].startEye.y;
        camera->eyeZ -= gCutsceneBlends[gCutsceneView].startEye.z;
        camera->atX -= gCutsceneBlends[gCutsceneView].startAt.x;
        camera->atY -= gCutsceneBlends[gCutsceneView].startAt.y;
        camera->atZ -= gCutsceneBlends[gCutsceneView].startAt.z;
        Cutscene_ApplyRollShake(state, camera);
        Cutscene_ApplyShake(0, state, camera);
        Cutscene_ApplyShake(1, state, camera);
        Vec_Set(&state->lastEye, camera->eyeX, camera->eyeY, camera->eyeZ);
        Vec_Set(&state->lastAt, camera->atX, camera->atY, camera->atZ);
        Vec_Set(&state->lastUp, camera->upX, camera->upY, camera->upZ);
    } else if (gCutsceneIds[gCutsceneView] != 0) {
        camera->eyeX = state->lastEye.x;
        camera->eyeY = state->lastEye.y;
        camera->eyeZ = state->lastEye.z;
        camera->atX = state->lastAt.x;
        camera->atY = state->lastAt.y;
        camera->atZ = state->lastAt.z;
        camera->upX = state->lastUp.x;
        camera->upY = state->lastUp.y;
        camera->upZ = state->lastUp.z;
    }
    if (gCutsceneIds[gCutsceneView] == 0) {
        Cutscene_ShakeFromCraft(state);
    }
    return gCutsceneIds[camera->view];
}

/* called by the sound code for its message "Camera Change"; ends shot 0 of the title sequence */
void Cutscene_SignalMusicCue(void) {
    if (gTitleMusicCue == 0) {
        gTitleMusicCue += 1;
    }
}

