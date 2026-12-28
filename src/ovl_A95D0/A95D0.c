#include "common.h"
#include "camera.h"
#include "course.h"

/*
 * The cameras: one per player, in one of the modes of include/camera.h. gCameras holds what the rest of the
 * game reads; gCameraStates holds the pose and how it moves; gCameraScripts plays the prepared moves of
 * ovl_A95D0/F1F60 before a race and after the finish. The first functions move the birds, the dolphin and
 * the other animals of the scenes before the races and of the ceremony.
 */

/* where the camera is, and the goals that Camera_EasePose moves it to */
struct CameraPose {
    /* 0x00 */ f32 at[3];
    /* 0x0C */ f32 eye[3];
    /* 0x18 */ f32 up[3];
    /* 0x24 */ f32 upGoal[3];
    /* 0x30 */ f32 upRate;
    /* 0x34 */ f32 fov;
    /* 0x38 */ f32 fovGoal;
    /* 0x3C */ f32 fovRate;
    /* 0x40 */ f32 shift[2];
    /* 0x48 */ f32 shiftGoal[2];
    /* 0x50 */ f32 shiftRate[2];
}; /* size = 0x58 */
/* CAMERA_MOTION_FREE */
struct CameraFree {
    /* 0x00 */ f32 atGoal[3];
    /* 0x0C */ f32 atRate;
    /* 0x10 */ f32 eyeGoal[3];
    /* 0x1C */ f32 eyeRate;
}; /* size = 0x20 */
/* a value that moves by the given part of the remaining way each frame */
struct CameraEase {
    /* 0x0 */ f32 value;
    /* 0x4 */ f32 goal;
    /* 0x8 */ f32 rate;
}; /* size = 0xC */
/* CAMERA_MOTION_ORBIT and CAMERA_MOTION_LOOK_AROUND; angles in degrees */
struct CameraOrbit {
    /* 0x00 */ f32 center[3];
    /* 0x0C */ f32 baseYaw;
    /* 0x10 */ f32 basePitch;
    /* 0x14 */ struct CameraEase distance;
    /* 0x20 */ struct CameraEase yaw;
    /* 0x2C */ struct CameraEase pitch;
}; /* size = 0x38 */
/* CAMERA_MOTION_FOLLOW. trail is a point pulled along behind the target at the distance trailLength; it
 * gives the direction the camera looks in. axes are the indices of the two level axes and the upright one. */
struct CameraFollow {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 waterLevel;
    /* 0x10 */ f32 lowHeight;
    /* 0x14 */ f32 highHeight;
    /* 0x18 */ f32 trail[2];
    /* 0x20 */ f32 trailLength;
    /* 0x24 */ f32 facing[2];
    /* 0x2C */ f32 lookGain;
    /* 0x30 */ f32 lookMax;
    /* 0x34 */ f32 speed;
    /* 0x38 */ f32 speedScale;
    /* 0x3C */ f32 fullSpeed;
    /* 0x40 */ f32 lowHeightFactor;
    /* 0x44 */ f32 highHeightFactor;
    /* 0x48 */ struct CameraEase distance;
    /* 0x54 */ struct CameraEase yaw;
    /* 0x60 */ struct CameraEase pitch;
    /* 0x6C */ f32 eyeHeightFactor;
    /* 0x70 */ f32 tiltGain;
    /* 0x74 */ s32 axes[3];
    /* 0x80 */ s32 tiltWithTurns;
}; /* size = 0x84 */
/* gCameraStates, one per camera: the pose and what the motion works towards */
struct CameraState {
    /* 0x00 */ s32 motion;
    /* 0x04 */ struct CameraPose pose;
    /* 0x5C */ union {
        struct CameraFree m1;
        struct CameraOrbit m2;
        struct CameraFollow m5;
    } params;
}; /* size = 0xE0 */
struct CameraFreeInit {
    /* 0x00 */ struct CameraPose pose;
    /* 0x58 */ struct CameraFree params;
}; /* size = 0x78 */
struct CameraOrbitInit {
    /* 0x00 */ struct CameraPose pose;
    /* 0x58 */ struct CameraOrbit params;
}; /* size = 0x90 */
struct CameraFollowInit {
    /* 0x00 */ struct CameraPose pose;
    /* 0x58 */ struct CameraFollow params;
}; /* size = 0xDC */
struct CameraScript;
/* one step of a script; see include/camera.h for the special values of frames */
struct CameraStep {
    /* 0x0 */ s32 frames;
    /* 0x4 */ void (*command)(struct CameraScript *, void *);
    /* 0x8 */ void *arg;
}; /* size = 0xC */
/* the place in a track: frame of the segment, and the segment or -1 when the track is over */
struct TrackTime {
    /* 0x0 */ s32 frame;
    /* 0x4 */ s32 segment;
}; /* size = 0x8 */
/* gCameraScripts, one per camera: the script being played and the variables of the craft it follows */
struct CameraScript {
    /* 0x00 */ struct CameraState *state;
    /* 0x04 */ struct CameraStep *step;
    /* 0x08 */ s32 frame;
    /* 0x0C */ struct TrackTime *times;
    /* 0x10 */ f32 *subjectPos[3];
    /* 0x1C */ f32 *subjectForward[3];
    /* 0x28 */ f32 *subjectMove[3];
    /* 0x34 */ f32 *waterLevel;
}; /* size = 0x38 */
/* curves of three coordinates and of one: count control points, count - 3 segment lengths in frames */
struct Track3 {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 *points[3];
    /* 0x10 */ s32 *frames;
}; /* size = 0x14 */
struct Track1 {
    /* 0x0 */ s32 count;
    /* 0x4 */ f32 *points;
    /* 0x8 */ s32 *frames;
}; /* size = 0xC */
/* gCameras, one per player */
struct Camera {
    /* 0x000 */ s32 mode;
    /* 0x004 */ f32 target[3];
    /* 0x010 */ f32 targetMove[3];
    /* 0x01C */ f32 targetForward[3];
    /* 0x028 */ char pad28[0x24];
    /* 0x04C */ f32 eye[3];
    /* 0x058 */ f32 move[3];
    /* 0x064 */ f32 forward[3];
    /* 0x070 */ f32 up[3];
    /* 0x07C */ f32 at[3];
    /* 0x088 */ f32 fov;
    /* 0x08C */ f32 levelDistance;
    /* 0x090 */ f32 heightAboveTarget;
    /* 0x094 */ f32 shiftX;
    /* 0x098 */ f32 shiftY;
    /* 0x09C */ f32 near;
    /* 0x0A0 */ f32 far;
    /* 0x0A4 */ f32 viewMtx[4][4];
    /* 0x0E4 */ u16 perspNorm;
    /* 0x0E8 */ s32 index;
    /* 0x0EC */ s32 view;
    /* 0x0F0 */ f32 levelForwardX;
    /* 0x0F4 */ f32 levelForwardZ;
    /* 0x0F8 */ s32 tiltWithTurns;
    /* 0x0FC */ f32 targetHeight;
    /* 0x100 */ char pad100[0xC];
}; /* size = 0x10C */
/* gSceneAnimals: one record per animal, handed over to main/57B40 each frame, which draws it */
struct SceneAnimal {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 animation;
    /* 0x08 */ s32 frame;
    /* 0x0C */ f32 pos[3];
    /* 0x18 */ f32 forward[3];
    /* 0x24 */ f32 up[3];
    /* 0x30 */ f32 scale;
}; /* size = 0x34 */
/* a flight straight from one place towards another */
struct FlightMove {
    /* 0x00 */ f32 from[3];
    /* 0x0C */ f32 to[3];
    /* 0x18 */ f32 speed;
    /* 0x1C */ s32 frames;
}; /* size = 0x20 */
/* a flight and the frames of the scene it lasts */
struct FlightSpan {
    /* 0x00 */ s32 firstFrame;
    /* 0x04 */ s32 endFrame;
    /* 0x08 */ struct FlightMove move;
}; /* size = 0x28 */
/* a flock that circles a centre. startOffset and startSize: the box the birds start in. params: speed,
 * turn in degrees per frame, step of the rise and fall in degrees per frame, steepness of the rise */
struct FlockRange {
    /* 0x00 */ f32 center[3];
    /* 0x0C */ f32 startOffset[3];
    /* 0x18 */ f32 startSize[3];
    /* 0x24 */ f32 params[4];
}; /* size = 0x34 */
struct FlightPath {
    /* 0x00 */ f32 start[3];
    /* 0x0C */ f32 direction[3];
}; /* size = 0x18 */
/* a flock and the records of gSceneAnimals it uses, first to end - 1 */
struct FlockGroup {
    /* 0x00 */ s32 first;
    /* 0x04 */ s32 end;
    /* 0x08 */ struct FlockRange range;
}; /* size = 0x3C */
/* phaseOrSpeed is the phase of the rise and fall in a flock, and the speed of the four birds of
 * SceneAnimal_CeremonyExpertFirst. The flock of Drake Lake uses the whole array as speeds only. */
struct SceneAnimalMotion {
    /* 0x0 */ f32 yaw;
    /* 0x4 */ f32 phaseOrSpeed;
}; /* size = 0x8 */
struct GfxPool {
    /* 0x0000 */ char pad0[0xE008];
    /* 0xE008 */ Mtx projectionMtx[2];
    /* 0xE088 */ Mtx viewMtx[2];
};
#define DEG(x) ((x) * 4096.0f / 360.0f)
#define SIN(x) gSinTable[(s32) (x) & 0xFFF]
#define COS(x) gSinTable[((s32) (x) + 0x400) & 0xFFF]
extern f32 gSinTable[0x1000];
extern struct CameraStep gIntroDolphinParkScript[];
extern struct CameraStep gIntroSunsetBayScript[];
extern struct CameraStep gIntroSunnyBeachExpertScript[];
extern s32 gPlayers;
void SceneAnimal_StepFrame(struct SceneAnimal *animal);
void SceneAnimal_StartFlight(struct SceneAnimal *animal, struct FlightMove *flight, s32 *framesLeft);
void SceneAnimal_UpdateFlight(struct SceneAnimal *animal, struct FlightMove *flight, s32 *framesLeft);
void SceneAnimal_StartFlock(struct SceneAnimal *animal, struct FlockRange *range, struct SceneAnimalMotion *motions, s32 count);
void SceneAnimal_UpdateFlock(struct SceneAnimal *animal, struct FlockRange *range, struct SceneAnimalMotion *motions, s32 count);
void Camera_Start(struct Camera *camera, struct CameraState *state, struct CameraScript *script);
void Camera_Update(struct Camera *camera, struct CameraState *state, struct CameraScript *script);
f32 Camera_EvalSpline(f32 t, s32 segment, f32 *points, s32 count);
void Camera_ResetTracks(struct TrackTime *times, s32 count);
void Camera_StepTrack1(f32 *out, struct TrackTime *time, struct Track1 *track);
void Camera_StepTrack3(f32 *out, struct TrackTime *time, struct Track3 *track);
void Camera_StepTracks2(f32 *out, struct TrackTime *times, struct Track3 *tracks);
void Camera_StepTracks3(f32 *out, struct TrackTime *times, struct Track3 *tracks);
void Camera_StepTracks2And1(f32 *out, struct TrackTime *times, struct Track3 *tracks);
void Camera_StepTracks3And1(f32 *out, struct TrackTime *times, struct Track3 *tracks);
void Camera_EasePose(struct CameraState *state);
void Camera_InitFree(struct CameraState *state, struct CameraFreeInit *init);
void Camera_SetFreeGoals(struct CameraState *state, f32 *at, f32 *eye, f32 *up, f32 *fov);
void Camera_UpdateFree(struct CameraState *state);
void Camera_InitOrbit(struct CameraState *state, s32 motion, struct CameraOrbitInit *init);
void Camera_SetOrbitGoals(struct CameraState *state, f32 *center, f32 *polar, f32 *up, f32 *fov);
void Camera_UpdateOrbit(struct CameraState *state);
void Camera_InitFollow(struct CameraState *state, struct CameraFollowInit *init);
void Camera_SetFollowGoals(struct CameraState *state, f32 *target, f32 *facing, f32 *speed, f32 *polar, f32 *up, f32 *fov);
void Camera_UpdateFollow(struct CameraState *state);
extern s32 gCourseID;
extern s32 gGameState;
extern s32 gWaterLevel;
extern s32 gGameMode;
extern struct GfxPool *gGfxPool;
extern struct CameraStep gFinish1Script[];
extern struct CameraStep gFinish2Script[];
extern struct CameraStep gFinish3Script[];
extern struct CameraStep gFinish4Script[];
extern struct CameraStep gFinish5Script[];
extern struct CameraStep gFinish6Script[];
extern struct GfxPool gGfxPools;
extern struct GfxPool D_801388D0;
extern struct CameraStep gIntroSunnyBeachNormalScript[];
extern struct CameraStep gIntroMarineFortressScript[];
extern struct CameraStep gIntroDrakeLakeScript[];
extern struct CameraStep gIntroPortBlueScript[];
extern struct CameraStep gIntroTwilightCityScript[];
extern struct CameraStep gIntroSouthernIslandScript[];
extern struct CameraStep gIntroGlacierCoastScript[];
extern struct CameraStep gIntroSunnyBeachHardScript[];
extern s32 D_801C2C70;
extern s32 gDifficulty;
extern s32 gScreen;
void SceneAnimal_CeremonyExpertFirst(struct CameraScript *script);
void SceneAnimal_IntroDolphinPark(struct CameraScript *script);
void SceneAnimal_IntroSunnyBeachExpert(struct CameraScript *script);
void SceneAnimal_IntroDrakeLake(struct CameraScript *script);
void SceneAnimal_IntroPortBlue(struct CameraScript *script);
void SceneAnimal_IntroSouthernIsland(struct CameraScript *script);
void SceneAnimal_UpdateAll(struct CameraScript *script);
struct PadState {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 pressed;
    /* 0x4 */ char pad4[0x6];
}; /* size = 0xA */
struct Craft {
    /* 0x0000 */ char pad0[0xC54];
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ s32 animFrame;
    /* 0x0C5C */ char padC5C[0xA6C];
    /* 0x16C8 */ s32 resultAnim;
    /* 0x16CC */ char pad16CC[0x4C];
}; /* size = 0x1718 */
extern struct PadState gPads[];
extern s32 gPadPorts[];
extern struct Craft gCrafts[];
extern f32 gCameraViewFov[];
extern f32 gCameraViewDistance[];
extern f32 gCameraViewPitch[];
extern f32 gCameraViewHeight[];

/* .data, 0x802258A0-0x80225CB3; the initial values of local variables follow it to 0x80225F0F */
struct CameraFreeInit gCameraFreeDefaults = {
    {
        { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
        1.0f, 60.0f, 60.0f, 1.0f,
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f },
    },
    { { 0.0f, 0.0f, 0.0f }, 1.0f, { 1.0f, 1.0f, 1.0f }, 1.0f },
};
struct CameraOrbitInit gCameraOrbitDefaults = {
    {
        { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
        1.0f, 60.0f, 60.0f, 1.0f,
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f },
    },
    { { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f } },
};
struct CameraFollowInit gCameraFollowDefaults = {
    {
        { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
        1.0f, 60.0f, 60.0f, 1.0f,
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f },
    },
    {
        { 0.0f, 0.0f, 0.0f }, 0.0f, 50.0f, 300.0f, { 100.0f, 100.0f }, 77.0f, { 0.0f, 0.0f },
        40.0f, 40.0f, 0.0f, 1.0f, 40.0f, 0.7f, 0.9f,
        { 60.0f, 60.0f, 1.0f }, { 0.0f, 0.0f, 1.0f }, { 25.0f, 25.0f, 1.0f }, 0.5f, 0.0f,
        { 0, 2, 1 }, 0,
    },
};
struct CameraFreeInit gCameraOverheadInit = {
    {
        { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, -1.0f },
        1.0f, 50.0f, 50.0f, 1.0f,
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f },
    },
    { { 0.0f, 0.0f, 0.0f }, 1.0f, { 0.0f, 1000.0f, 1.0f }, 1.0f },
};
struct CameraFollowInit gCameraTurntableInit = {
    {
        { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
        1.0f, 50.0f, 50.0f, 1.0f,
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f },
    },
    {
        { 0.0f, 0.0f, 0.0f }, 0.0f, 50.0f, 300.0f, { 1.0f, 1.0f }, 77.0f, { 1.0f, 1.0f },
        40.0f, 40.0f, 0.0f, 1.0f, 40.0f, 0.7f, 0.9f,
        { 220.0f, 220.0f, 1.0f }, { 0.0f, 0.0f, 1.0f }, { 5.0f, 5.0f, 1.0f }, 0.5f, 0.0f,
        { 0, 2, 1 }, 0,
    },
};
struct CameraFollowInit gCameraRaceInit = {
    {
        { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
        1.0f, 75.0f, 75.0f, 0.2f,
        { 0.0f, 3.0f }, { 0.0f, 3.0f }, { 1.0f, 1.0f },
    },
    {
        { 0.0f, 0.0f, 0.0f }, 0.0f, 50.0f, 300.0f, { 1.0f, 1.0f }, 77.0f, { 0.0f, 0.0f },
        45.0f, 45.0f, 0.0f, 1.0f, 40.0f, 0.7f, 0.9f,
        { 140.0f, 140.0f, 0.2f }, { 0.0f, 0.0f, 1.0f }, { 23.0f, 23.0f, 0.2f }, 0.5f, 0.15f,
        { 0, 2, 1 }, 0,
    },
};

/* .bss, 0x80227C80-0x802287DF; the last 0x30 bytes are the statics of SceneAnimal_IntroPortBlue */
struct Camera gCameras[2];
struct CameraState gCameraStates[2];
struct CameraScript gCameraScripts[2];
struct TrackTime gCameraTrackTimes[2][4];
f32 gCameraWaterLevel;
s32 gSceneAnimalCounters[4];
struct SceneAnimalMotion gSceneAnimalMotions[14];
struct SceneAnimal gSceneAnimals[30];
s32 gSceneAnimalCount;
s32 gSceneFlightCount;

/* Script command: moves the picture so that the subject stands a little below the middle of the screen. */
void Camera_CmdLowerSubject(struct CameraScript *script, void *unused) {
    script->state->pose.shiftGoal[1] = 3.0f;
}


/* Starts the wings at a random frame: mostly in the wing beat (0 to 14), else in the glide (25 to 43). */
void SceneAnimal_RandomizeFrame(struct SceneAnimal *animal) {
    if (Math_Rand() & 7) {
        animal->frame = Math_Rand() % 15U;
        return;
    }
    animal->frame = (Math_Rand() % 19U) + 0x19;
}

/* Steps the wings of a bird: beats (frames 0 to 15, two per frame) and glides (25 to 44) repeat a random
 * number of times, the frames between lead from one to the other. */
void SceneAnimal_StepFrame(struct SceneAnimal *animal) {
    if (animal->frame >= 0 && animal->frame < 0x10) {
        animal->frame += 2;
        if (animal->frame >= 0x10) {
            if (Math_Rand() & 7) {
                animal->frame = 0;
            } else {
                animal->frame = 0x10;
            }
        }
    } else if (animal->frame >= 0x19 && animal->frame < 0x2D) {
        animal->frame += 1;
        if (animal->frame >= 0x2D) {
            if (Math_Rand() & 0xF) {
                animal->frame = 0x2D;
            } else {
                animal->frame = 0x19;
            }
        }
    } else {
        animal->frame += 1;
        if (animal->frame >= 0x37) {
            animal->frame = 0;
        }
    }
}

/* Starts a bird at one place, heading straight for another. */
void SceneAnimal_StartFlight(struct SceneAnimal *animal, struct FlightMove *flight, s32 *framesLeft) {
    f32 path[3];
    s32 i;
    f32 len;

    animal->kind = 3;
    animal->animation = 0;
    SceneAnimal_RandomizeFrame(animal);
    for (i = 0; i < 3; i++) {
        animal->pos[i] = flight->from[i];
        path[i] = flight->to[i] - flight->from[i];
    }
    len = sqrtf(path[0] * path[0] + path[1] * path[1] + path[2] * path[2]);
    for (i = 0; i < 3; i++) {
        animal->forward[i] = path[i] / len;
    }
    animal->up[0] = 0.0f;
    animal->up[1] = 1.0f;
    animal->up[2] = 0.0f;
    animal->scale = 0.1f;
    *framesLeft = flight->frames;
}

/* Moves a bird of SceneAnimal_StartFlight on by one frame, and removes it when its time is over. Nothing
 * in this file counts the time down. */
void SceneAnimal_UpdateFlight(struct SceneAnimal *animal, struct FlightMove *flight, s32 *framesLeft) {
    s32 i;

    SceneAnimal_StepFrame(animal);
    if (*framesLeft > 0) {
        for (i = 0; i < 3; i++) {
            animal->pos[i] += animal->forward[i] * flight->speed;
        }
    } else {
        animal->kind = 0;
    }
}

/* Spreads count birds at random over the box of the flock, each with a random heading. */
void SceneAnimal_StartFlock(struct SceneAnimal *animal, struct FlockRange *range, struct SceneAnimalMotion *motions, s32 count) {
    s32 i;
    s32 j;

    for (i = 0; i < count; i++, animal++) {
        animal->kind = 3;
        animal->animation = 0;
        SceneAnimal_RandomizeFrame(animal);
        for (j = 0; j < 3; j++) {
            animal->pos[j] = range->center[j] + range->startOffset[j] - range->startSize[j] * 0.5f + ((Math_Rand() & 0xFF) / (f32) 256) * range->startSize[j];
        }
        animal->scale = 0.1f;
        motions[i].yaw = Math_Rand() % 360U;
        motions[i].phaseOrSpeed = Math_Rand() % 360U;
    }
}

/* Moves the birds of a flock by one frame. Each always turns towards the centre of the flock, so it
 * circles it, rises and falls on a sine, and leans into the turn. */
void SceneAnimal_UpdateFlock(struct SceneAnimal *animal, struct FlockRange *range, struct SceneAnimalMotion *motions, s32 count) {
    s32 i;
    s32 j;
    f32 dir[3];
    f32 len;

    for (i = 0; i < count; i++, animal++) {
        SceneAnimal_StepFrame(animal);
        dir[0] = COS(DEG(motions[i].yaw));
        dir[2] = SIN(DEG(motions[i].yaw));
        dir[1] = SIN(DEG(motions[i].phaseOrSpeed)) * range->params[3] * (1.0f - (Math_Rand() & 3) / 20.0f);
        if (dir[1] * (range->center[1] - animal->pos[1]) > 0) {
            dir[1] *= 1.2f;
        }
        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        for (j = 0; j < 3; j++) {
            animal->forward[j] = dir[j] / len;
            animal->pos[j] += animal->forward[j] * (range->params[0] + (Math_Rand() & 1));
        }
        dir[0] = range->center[0] - animal->pos[0];
        dir[2] = range->center[2] - animal->pos[2];
        len = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
        if (len > 0.0f) {
            len = 1 / len;
        }
        dir[0] *= len * 3.0f;
        dir[2] *= len * 3.0f;
        dir[1] = range->params[0] / range->params[1];
        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        animal->up[0] = dir[0] / len;
        animal->up[1] = dir[1] / len;
        animal->up[2] = dir[2] / len;
        len = animal->forward[0] * dir[2] - animal->forward[2] * dir[0];
        motions[i].yaw += (len >= 0 ? 1.0f : -1.0f) * (range->params[1] + (Math_Rand() % 31U) / 8.0f);
        motions[i].yaw += (motions[i].yaw > 360.0f ? -360.0f : 0.0f) + (motions[i].yaw < 0.0f ? 360.0f : 0.0f);
        motions[i].phaseOrSpeed += range->params[2] * (0.9f + (Math_Rand() & 3) / 20.0f);
        motions[i].phaseOrSpeed += motions[i].phaseOrSpeed > 360.0f ? -360.0f : 0.0f;
    }
}

/* The birds of the ceremony after first place on the expert circuit: four fly past from frame 860 to 1500,
 * seven circle from frame 800 on. */
void SceneAnimal_CeremonyExpertFirst(struct CameraScript *script) {
    struct SceneAnimal *animal;
    s32 i;
    s32 j;
    f32 dir[3];
    f32 len;
    f32 start[3] = { 1400.0f, 580.0f, 910.0f };
    struct FlockRange flock = {
        { 2845.0f, 922.0f, 826.0f }, { 800.0f, -50.0f, 0.0f }, { 300.0f, 30.0f, 300.0f }, { 9.0f, 2.5f, 17.2f, 0.5f },
    };

    if (script->frame == 0) {
        Animal_RemoveAll();
    }
    gSceneAnimalCount = 11;
    if (script->frame >= 860 && script->frame < 1501) {
        if (script->frame == 860) {
            for (i = 0, animal = gSceneAnimals; i < 4; i++, animal++) {
                animal->kind = 3;
                animal->animation = 0;
                animal->frame = Math_Rand() % 15U;
                animal->pos[0] = start[0] + i * 35.0f + (Math_Rand() & 7);
                animal->pos[1] = start[1] + sqrtf((Math_Rand() & 0x7FF) * i) * 3.2f;
                animal->pos[2] = start[2] + sqrtf((Math_Rand() & 0x1FF) * i) * ((i & 4) ? 1.0f : -1.0f);
                animal->up[0] = 0.0f;
                animal->up[1] = 1.0f;
                animal->up[2] = 0.0f;
                animal->scale = 0.1f;
                gSceneAnimalCounters[i] = (Math_Rand() & 0xF) + 3;
                gSceneAnimalMotions[i].yaw = 0.0f;
                gSceneAnimalMotions[i].phaseOrSpeed = 11.0f + ((Math_Rand() & 3) + 1) * 2.0f * sqrtf(i / (f32) 4);
            }
            for (i = 0; i < (Math_Rand() & 3) + 2; i++) {
                j = sqrtf(sqrtf((Math_Rand() & 3) / (f32) 4)) * 4;
                gSceneAnimalCounters[j] = 0xFFFF;
                ((f32 *) gSceneAnimalMotions)[j * 2 + 1] = 12.5f + (Math_Rand() & 3);
            }
        }
        for (i = 0, animal = gSceneAnimals; i < 4; i++, animal++) {
            animal->frame += animal->frame < 16 ? 2 : 1;
            if (gSceneAnimalCounters[i] > 0) {
                if (animal->frame >= 16) {
                    animal->frame = 0;
                    gSceneAnimalCounters[i]--;
                }
            } else if (animal->frame >= 45) {
                animal->frame = 25;
            }
            dir[0] = COS(DEG(gSceneAnimalMotions[i].yaw));
            dir[1] = 0.1f;
            dir[2] = SIN(DEG(gSceneAnimalMotions[i].yaw));
            len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            for (j = 0; j < 3; j++) {
                animal->forward[j] = dir[j] / len;
            }
            for (j = 0; j < 3; j++) {
                animal->pos[j] += animal->forward[j] * gSceneAnimalMotions[i].phaseOrSpeed;
            }
            len = animal->pos[2] - start[2];
            gSceneAnimalMotions[i].yaw += (len >= 0.0f ? sqrtf(len) : -sqrtf(-len)) / 180.0f;
        }
    } else {
        for (i = 0, animal = gSceneAnimals; i < 4; i++, animal++) {
            animal->kind = 0;
        }
    }
    if (script->frame >= 800) {
        if (script->frame == 800) {
            SceneAnimal_StartFlock(&gSceneAnimals[4], &flock, &gSceneAnimalMotions[4], 7);
        }
        SceneAnimal_UpdateFlock(&gSceneAnimals[4], &flock, &gSceneAnimalMotions[4], 7);
    } else {
        for (i = 4, animal = &gSceneAnimals[4]; i < 11; i++, animal++) {
            animal->kind = 0;
        }
    }
}

/* The bird of the ceremony after second (four flights) or third place (three) on the expert circuit. */
void SceneAnimal_CeremonyExpertPlaced(struct CameraScript *script) {
    s32 i;
    struct FlightSpan spans[4] = {
        { 800, 1000, { { 4100.0f, 310.0f, 1200.0f }, { 3362.0f, 271.0f, 957.0f }, 11.0f, 200 } },
        { 1000, 1200, { { 2500.0f, 330.0f, 1000.0f }, { 3382.0f, 261.0f, 987.0f }, 11.0f, 200 } },
        { 1200, 1300, { { 4000.0f, 470.0f, 850.0f }, { 3382.0f, 256.0f, 987.0f }, 12.0f, 200 } },
        { 1420, 1800, { { 3550.0f, 170.0f, 1250.0f }, { 3382.0f, 351.0f, 987.0f }, 10.0f, 450 } },
    };

    if (script->frame == 0) {
        Animal_RemoveAll();
    }
    for (i = 0; i < gSceneFlightCount; i++) {
        if (script->frame >= spans[i].firstFrame && script->frame < spans[i].endFrame) {
            gSceneAnimalCount = 1;
            if (script->frame == spans[i].firstFrame) {
                SceneAnimal_StartFlight(gSceneAnimals, &spans[i].move, gSceneAnimalCounters);
            }
            SceneAnimal_UpdateFlight(gSceneAnimals, &spans[i].move, gSceneAnimalCounters);
        }
    }
}

/* The birds of the ceremony after the first three places on the normal and hard circuits: one makes three
 * flights, another one flight. */
void SceneAnimal_CeremonyPlaced(struct CameraScript *script) {
    s32 i;
    struct FlightSpan spans[3] = {
        { 600, 800, { { 2500.0f, 430.0f, 1000.0f }, { 3014.0f, 402.0f, 1206.0f }, 11.0f, 200 } },
        { 800, 950, { { 2500.0f, 480.0f, 1200.0f }, { 2777.0f, 524.0f, 957.0f }, 11.0f, 200 } },
        { 950, 1400, { { 3650.0f, 370.0f, 1000.0f }, { 2993.0f, 446.0f, 889.0f }, 10.0f, 450 } },
    };
    struct FlightSpan second = { 950, 1300, { { 2350.0f, 360.0f, 1300.0f }, { 2994.0f, 402.0f, 1206.0f }, 12.0f, 400 } };

    if (script->frame == 0) {
        Animal_RemoveAll();
    }
    for (i = 0; i < 3; i++) {
        if (script->frame >= spans[i].firstFrame && script->frame < spans[i].endFrame) {
            gSceneAnimalCount++;
            if (script->frame == spans[i].firstFrame) {
                SceneAnimal_StartFlight(&gSceneAnimals[0], &spans[i].move, &gSceneAnimalCounters[0]);
            }
            SceneAnimal_UpdateFlight(&gSceneAnimals[0], &spans[i].move, &gSceneAnimalCounters[0]);
        }
    }
    if (script->frame >= second.firstFrame && script->frame < second.endFrame) {
        gSceneAnimalCount++;
        if (script->frame == second.firstFrame) {
            SceneAnimal_StartFlight(&gSceneAnimals[1], &second.move, &gSceneAnimalCounters[1]);
        }
        SceneAnimal_UpdateFlight(&gSceneAnimals[1], &second.move, &gSceneAnimalCounters[1]);
    }
}

/* The dolphin in the scene before Dolphin Park: swims straight on by 8 units per frame. The step is found
 * from the script, whose third step is the move. */
void SceneAnimal_IntroDolphinPark(struct CameraScript *script) {
    struct SceneAnimal *animal = gSceneAnimals;
    f32 dir[3];
    s32 i;
    f32 len;

    i = script->step - gIntroDolphinParkScript;
    if (i == 2) {
        gSceneAnimalCount = 1;
        if (script->frame == 1) {
            Animal_RemoveAll();
            animal->kind = 6;
            animal->animation = 2;
            animal->frame = 0;
            animal->scale = 0.1f;
            animal->pos[0] = -300.0f;
            animal->pos[1] = 0.0f;
            animal->pos[2] = -540.0f;
            animal->up[0] = 0.0f;
            animal->up[1] = 1.0f;
            animal->up[2] = 0.0f;
        }
        animal->frame++;
        dir[0] = -3.0f;
        dir[1] = 0.0f;
        dir[2] = -5.0f;
        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        for (i = 0; i < 3; i++) {
            animal->forward[i] = dir[i] / len;
            animal->pos[i] += animal->forward[i] * 8.0f;
        }
    }
}

/* The eight birds in the scene before Sunny Beach on the expert circuit. The centre of the flock should
 * move along with t, but the quotient is one of whole numbers and stays 0 until the last frame. */
void SceneAnimal_IntroSunnyBeachExpert(struct CameraScript *script) {
    s32 step;
    f32 t;
    struct FlockRange init = {
        { -2150.0f, 350.0f, 700.0f }, { 0.0f, 0.0f, 0.0f }, { 300.0f, 30.0f, 300.0f }, { 9.0f, 2.0f, 8.3f, 0.3f },
    };
    struct FlockRange flock = init;

    step = script->step - gIntroSunnyBeachExpertScript;
    switch (step) {
    case 2:
        gSceneAnimalCount = 8;
        if (script->frame == 1) {
            Animal_RemoveAll();
            SceneAnimal_StartFlock(gSceneAnimals, &flock, gSceneAnimalMotions, 8);
        }
        t = script->frame / script->step->frames;
        flock.center[0] += 300.0f * t;
        flock.center[1] += -200.0f * t;
        flock.center[2] += -200.0f * t;
        SceneAnimal_UpdateFlock(gSceneAnimals, &flock, gSceneAnimalMotions, 8);
        break;
    }
}

/* The scene before Sunset Bay: main/57B40 sets up its own three animals for the argument 1. */
void SceneAnimal_IntroSunsetBay(struct CameraScript *script) {
    s32 step;

    step = script->step - gIntroSunsetBayScript;
    if (step == 2 && script->frame == 1) {
        Animal_RemoveAll();
        Animal_AddByType(1, 0);
    }
}

/* The 24 birds in the scene before Drake Lake. They start in a row beside the camera and stand still for
 * 30 frames. Then the first one flies a curve and the others steer for it, each at its own speed. */
void SceneAnimal_IntroDrakeLake(struct CameraScript *script) {
    struct SceneAnimal *animal;
    struct CameraFree *look;
    s32 j;
    f32 dir[3];
    f32 len;
    s32 i;
    struct CameraStep *step = script->step;

    look = &script->state->params.m1;
    i = script->step - gIntroDrakeLakeScript;
    if (i == 2) {
        gSceneAnimalCount = 24;
        if (script->frame == 1) {
            Animal_RemoveAll();
            for (i = 0, animal = gSceneAnimals; i < 24; i++, animal++) {
                animal->kind = 1;
                animal->animation = 0;
                animal->frame = Math_Rand() % 10U;
                animal->pos[0] = look->atGoal[0] - i * 30.0f - Math_Rand() % 7U - 300.0f;
                animal->pos[1] = look->atGoal[1] - i * (Math_Rand() & 0x1F) + (Math_Rand() & 0x3F) * 1.2f * SIN(DEG(i / 24.0f * 180.0f));
                animal->pos[2] = look->atGoal[2] - (Math_Rand() & 0x7F) * SIN(DEG(i / 24.0f * 180.0f));
                animal->forward[0] = 0.0f;
                animal->forward[1] = 0.0f;
                animal->forward[2] = 1.0f;
                animal->up[0] = 0.0f;
                animal->up[1] = 1.0f;
                animal->up[2] = 0.0f;
                animal->scale = 0.1f;
                if (i == 0) {
                    ((f32 *) gSceneAnimalMotions)[i] = 17.0f;
                } else {
                    ((f32 *) gSceneAnimalMotions)[i] = 15.0f + (Math_Rand() & 3) + ((Math_Rand() & 3) + 1) * sqrtf(i / 24.0f);
                }
            }
        } else {
            i = script->frame - 30;
            if (i >= 0) {
                j = step->frames - 30;
                dir[0] = 4.0f - i * 0.04f;
                dir[1] = SIN(DEG((f32) i / j * 180.0f));
                dir[2] = 1.0f;
                len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                for (j = 0; j < 3; j++) {
                    gSceneAnimals[0].forward[j] = dir[j] / len;
                }
                for (i = 0, animal = gSceneAnimals; i < 24; i++, animal++) {
                    animal->frame = (animal->frame + (((f32 *) gSceneAnimalMotions)[i] > 16.0f ? 1 : 0) + (((f32 *) gSceneAnimalMotions)[i] > 17.0f ? 1 : 0) + (((f32 *) gSceneAnimalMotions)[i] > 18.0f ? 1 : 0) + 1) % 10;
                    if (i > 0) {
                        for (j = 0; j < 3; j++) {
                            dir[j] = gSceneAnimals[0].pos[j] - animal->pos[j];
                        }
                        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                        if (len < 0.1f) {
                            for (j = 0; j < 3; j++) {
                                dir[j] = gSceneAnimals[0].forward[j];
                            }
                            len = 1.0f;
                        }
                        dir[0] = (gSceneAnimals[0].forward[0] * 7.0f + dir[0] / len) / 8.0f;
                        dir[1] = (gSceneAnimals[0].forward[1] * 5.0f + dir[1] / len) / 6.0f;
                        dir[2] = (gSceneAnimals[0].forward[2] * 7.0f + dir[2] / len) / 8.0f;
                        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                        for (j = 0; j < 3; j++) {
                            animal->forward[j] = dir[j] / len;
                        }
                    }
                    for (j = 0; j < 3; j++) {
                        animal->pos[j] += animal->forward[j] * ((f32 *) gSceneAnimalMotions)[i];
                    }
                    dir[0] = look->atGoal[0] - animal->pos[0];
                    dir[1] = 1200.0f;
                    dir[2] = 0.0f;
                    len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                    for (j = 0; j < 3; j++) {
                        animal->up[j] = dir[j] / len;
                    }
                    ((f32 *) gSceneAnimalMotions)[i] -= 0.018f;
                }
            }
        }
    }
}

/* The flying thing in the scene before Port Blue (kind 12, a model with two alternating pictures):
 * approaches a point above the harbour, sways around it and turns by 160 degrees during the scene. */
void SceneAnimal_IntroPortBlue(struct CameraScript *script) {
    static f32 sPos[3];
    static f32 sTarget[3];
    static f32 sVec[3];
    static f32 sLen;
    struct SceneAnimal *animal = gSceneAnimals;
    struct SceneAnimalMotion *motion = gSceneAnimalMotions;
    s32 i;
    s32 yaw;

    i = script->step - gIntroPortBlueScript;
    if (i == 2) {
        gSceneAnimalCount = 1;
        sTarget[0] = -2050.0f;
        sTarget[1] = 650.0f + (script->frame < 150 ? sqrtf(150 - script->frame) * 12.0f : 0.0f);
        sTarget[2] = -5650.0f;
        if (script->frame == 1) {
            Animal_RemoveAll();
            animal->kind = 0xC;
            animal->animation = 0;
            animal->frame = 0;
            sPos[0] = sTarget[0] - 2600.0f;
            sPos[1] = sTarget[1] + 450.0f;
            sPos[2] = sTarget[2] - 950.0f;
            motion->yaw = 70.0f;
            animal->scale = 0.25f;
        }
        for (i = 0; i < 3; i++) {
            sLen = sTarget[i] - sPos[i];
            sPos[i] += (sLen >= 0.0f ? sqrtf(sLen) : -sqrtf(-sLen)) * 0.3f;
        }
        animal->pos[0] = sPos[0] - SIN(DEG((script->frame - 150) * 8.0f)) * 20.0f;
        animal->pos[1] = sPos[1] - SIN(DEG((script->frame - 150) * 4.5f)) * 12.0f;
        animal->pos[2] = sPos[2] - SIN(DEG((script->frame - 150) * 7.5f)) * 25.0f;
        yaw = DEG(motion->yaw);
        sVec[0] = COS(yaw);
        sVec[1] = script->frame / script->step->frames * 0.9f + -0.2f;
        sVec[2] = SIN(yaw);
        sLen = sqrtf(sVec[0] * sVec[0] + sVec[1] * sVec[1] + sVec[2] * sVec[2]);
        for (i = 0; i < 3; i++) {
            animal->forward[i] = sVec[i] / sLen;
        }
        motion->yaw += 160.0f / script->step->frames;
        sVec[0] = sPos[0] - animal->pos[0];
        sVec[1] = 600.0f + (Math_Rand() & 0x1F);
        sVec[2] = sPos[2] - animal->pos[2];
        sLen = sqrtf(sVec[0] * sVec[0] + sVec[1] * sVec[1] + sVec[2] * sVec[2]);
        for (i = 0; i < 3; i++) {
            animal->up[i] = sVec[i] / sLen;
        }
        animal->frame = (animal->frame + 1) % 2;
    }
}

/* The birds in the scene before Southern Island: two that fly straight on, and two flocks of six and
 * eight. */
void SceneAnimal_IntroSouthernIsland(struct CameraScript *script) {
    struct SceneAnimal *animal;
    f32 dir[3];
    s32 i;
    s32 j;
    f32 len;
    struct FlightPath paths[2] = {
        { { 290.0f, 700.0f, -4160.0f }, { -370.0f, -800.0f, -840.0f } },
        { { 1900.0f, 0.0f, -5000.0f }, { -1000.0f, 20.0f, 60.0f } },
    };
    struct FlockGroup flocks[2] = {
        { 2, 8, { { 370.0f, 820.0f, -4210.0f }, { 20.0f, 0.0f, 0.0f }, { 400.0f, 20.0f, 400.0f }, { 10.0f, 2.0f, 8.4f, 0.2f } } },
        { 8, 16, { { 1350.0f, 380.0f, -4400.0f }, { 50.0f, 0.0f, -50.0f }, { 250.0f, 50.0f, 250.0f }, { 10.0f, 3.0f, 12.3f, 0.4f } } },
    };

    i = script->step - gIntroSouthernIslandScript;
    if (i == 2) {
        gSceneAnimalCount = 0x10;
        if (script->frame == 1) {
            Animal_RemoveAll();
            for (i = 0, animal = gSceneAnimals; i < 2; i++, animal++) {
                animal->kind = 3;
                animal->animation = 0;
                animal->frame = 0;
                for (j = 0; j < 3; j++) {
                    animal->pos[j] = paths[i].start[j];
                }
                animal->up[0] = 0.0f;
                animal->up[1] = 1.0f;
                animal->up[2] = 0.0f;
                animal->scale = 0.1f;
                if (i == 0) {
                    gSceneAnimalCounters[i] = 6;
                } else {
                    gSceneAnimalCounters[i] = 0xFFFF;
                }
            }
            for (i = 0; i < 2; i++) {
                animal = gSceneAnimals;
                SceneAnimal_StartFlock(&animal[flocks[i].first], &flocks[i].range, gSceneAnimalMotions, flocks[i].end - flocks[i].first);
            }
        }
        for (i = 0, animal = gSceneAnimals; i < 2; i++, animal++) {
            animal->frame += animal->frame < 0x10 ? 2 : 1;
            if (gSceneAnimalCounters[i] > 0) {
                if (animal->frame >= 0x10) {
                    animal->frame = 0;
                    gSceneAnimalCounters[i]--;
                }
            } else if (animal->frame >= 0x2D) {
                animal->frame = 0x19;
            }
            for (j = 0; j < 3; j++) {
                dir[j] = paths[i].direction[j] + (Math_Rand() & 3);
            }
            len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            for (j = 0; j < 3; j++) {
                animal->forward[j] = dir[j] / len;
                animal->pos[j] += animal->forward[j] * 12.0f;
            }
        }
        for (i = 0; i < 2; i++) {
            animal = gSceneAnimals;
            SceneAnimal_UpdateFlock(&animal[flocks[i].first], &flocks[i].range, gSceneAnimalMotions, flocks[i].end - flocks[i].first);
        }
    }
}

/* Runs the animals of the scene that is on: the one before a race, by course, or the ceremony, by circuit
 * and place. Then hands them over to be drawn. */
void SceneAnimal_UpdateAll(struct CameraScript *script) {
    void (*update)(struct CameraScript *) = NULL;

    gSceneAnimalCount = 0;
    switch (gScreen) {
    case 8:
        switch (gCourseID) {
        case DOLPHIN_PARK:
            update = SceneAnimal_IntroDolphinPark;
            break;
        case SUNNY_BEACH:
            if (gDifficulty == 2) {
                update = SceneAnimal_IntroSunnyBeachExpert;
            }
            break;
        case SUNSET_BAY:
            update = SceneAnimal_IntroSunsetBay;
            break;
        case DRAKE_LAKE:
            update = SceneAnimal_IntroDrakeLake;
            break;
        case PORT_BLUE:
            update = SceneAnimal_IntroPortBlue;
            break;
        case SOUTHERN_ISLAND:
            update = SceneAnimal_IntroSouthernIsland;
            break;
        }
        break;
    case 0x15:
        switch (gDifficulty) {
        case 0:
        case 1:
            gSceneFlightCount = D_801C2C70;
            if (gSceneFlightCount < 3) {
                update = SceneAnimal_CeremonyPlaced;
            }
            break;
        case 2:
            switch (D_801C2C70) {
            case 0:
                update = SceneAnimal_CeremonyExpertFirst;
                break;
            case 1:
                gSceneFlightCount = 4;
                update = SceneAnimal_CeremonyExpertPlaced;
                break;
            case 2:
                gSceneFlightCount = 3;
                update = SceneAnimal_CeremonyExpertPlaced;
                break;
            }
            break;
        }
        break;
    }
    if (update != NULL) {
        update(script);
        Animal_PlacePosed(gSceneAnimals, gSceneAnimalCount);
    }
}

/* Sets up both cameras once: their numbers, the second of the four views, and the variables that their
 * scripts read the craft from. */
void Camera_InitAll(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        gCameras[i].index = i;
        gCameras[i].view = 1;
        gCameras[i].tiltWithTurns = 0;
        gCameras[i].targetHeight = 0.0f;
        Camera_SetScriptState(&gCameraScripts[i], &gCameraStates[i]);
        Camera_SetScriptTimes(&gCameraScripts[i], gCameraTrackTimes[i]);
        Camera_SetScriptSubject(&gCameraScripts[i], &gCameras[i].target[0], &gCameras[i].target[1], &gCameras[i].target[2], &gCameras[i].targetForward[0], &gCameras[i].targetForward[1], &gCameras[i].targetForward[2], &gCameras[i].targetMove[0], &gCameras[i].targetMove[1], &gCameras[i].targetMove[2], &gCameraWaterLevel);
    }
}

/* Starts the cameras of all players in the mode their screen has chosen. */
void Camera_StartAll(void) {
    s32 i;

    for (i = 0; i < gPlayers; i++) {
        Camera_Start(&gCameras[i], &gCameraStates[i], &gCameraScripts[i]);
    }
}

/* Sets a camera up for its mode: the pose to begin with, or the script to play. Then builds its matrices
 * in both frame buffers of display lists. */
void Camera_Start(struct Camera *camera, struct CameraState *state, struct CameraScript *script) {
    struct CameraStep *step;

    camera->near = 10.0f;
    camera->far = 16138.0f;
    gCameraWaterLevel = gWaterLevel;
    switch (camera->mode) {
    case CAMERA_MODE_OVERHEAD:
        Camera_InitFree(state, &gCameraOverheadInit);
        break;
    case CAMERA_MODE_TURNTABLE:
        Camera_InitFollow(state, &gCameraTurntableInit);
        state->params.m5.waterLevel = gCameraWaterLevel;
        state->params.m5.trail[0] = camera->target[0] - camera->targetForward[0] * 100.0f;
        state->params.m5.trail[1] = camera->target[2] - camera->targetForward[2] * 100.0f;
        state->params.m5.yaw.goal = 90.0f;
        break;
    case CAMERA_MODE_RACE_START:
    reset:
        Camera_InitFollow(state, &gCameraRaceInit);
        state->params.m5.waterLevel = gCameraWaterLevel;
        state->params.m5.trail[0] = camera->target[0] - camera->targetForward[0] * 100.0f;
        state->params.m5.trail[1] = camera->target[2] - camera->targetForward[2] * 100.0f;
        if (gGameState == 7 || gGameState == 8) {
            camera->targetHeight = 0.0f;
        } else {
            state->pose.fov = gCameraViewFov[camera->view];
            state->params.m5.distance.value = gCameraViewDistance[camera->view];
            state->params.m5.pitch.value = gCameraViewPitch[camera->view];
            camera->targetHeight = gCameraViewHeight[camera->view];
        }
        camera->mode = CAMERA_MODE_RACE;
        break;
    case CAMERA_MODE_INTRO_START:
        switch (gScreen) {
        case 0:
            camera->mode = CAMERA_MODE_RACE_START;
            goto reset;
        case 8:
        default:
            camera->mode = CAMERA_MODE_INTRO;
        }
        switch (gCourseID) {
        case DOLPHIN_PARK:
            step = gIntroDolphinParkScript;
            break;
        case SUNNY_BEACH:
            switch (gDifficulty) {
            case 0:
                step = gIntroSunnyBeachNormalScript;
                break;
            case 1:
                step = gIntroSunnyBeachHardScript;
                break;
            case 2:
                step = gIntroSunnyBeachExpertScript;
                break;
            }
            break;
        case SUNSET_BAY:
            step = gIntroSunsetBayScript;
            break;
        case MARINE_FORTRESS:
            step = gIntroMarineFortressScript;
            break;
        case DRAKE_LAKE:
            step = gIntroDrakeLakeScript;
            break;
        case PORT_BLUE:
            step = gIntroPortBlueScript;
            break;
        case TWILIGHT_CITY:
            step = gIntroTwilightCityScript;
            break;
        case SOUTHERN_ISLAND:
            step = gIntroSouthernIslandScript;
            break;
        case GLACIER_COAST:
            step = gIntroGlacierCoastScript;
            break;
        }
        Camera_StartScript(script, step);
        break;
    case CAMERA_MODE_EXTERNAL:
        script->frame = 0;
        camera->near = 32.0f;
        camera->shiftX = 0.0f;
        camera->shiftY = 0.0f;
        camera->far = 4096.0f;
        break;
    }
    Camera_ApplyPose(camera, state);
    Camera_ComputeAxes(camera);
    Camera_BuildMatrices(&gGfxPools, camera);
    Camera_BuildMatrices(&D_801388D0, camera);
}

/* Moves the cameras of all players by one frame. */
void Camera_UpdateAll(void) {
    s32 i;

    for (i = 0; i < gPlayers; i++) {
        Camera_Update(&gCameras[i], &gCameraStates[i], &gCameraScripts[i]);
    }
}

/* Moves one camera by one frame, by its mode, and builds its matrices for this frame. While a race is on
 * it looks for the rider's gesture at the finish and starts the script for it; when that script stays on
 * its last step the camera circles the craft. */
void Camera_Update(struct Camera *camera, struct CameraState *state, struct CameraScript *script) {
    struct CameraStep *step;
    s32 pad;
    f32 oldX;
    f32 oldY;
    f32 oldZ;

    gCameraWaterLevel = gWaterLevel;
    oldX = camera->eye[0];
    oldY = camera->eye[1];
    oldZ = camera->eye[2];
    switch (camera->mode) {
    case CAMERA_MODE_OVERHEAD:
        break;
    case CAMERA_MODE_TURNTABLE:
        state->params.m5.target[0] = camera->target[0];
        state->params.m5.target[1] = camera->target[1] + 30.0f;
        state->params.m5.target[2] = camera->target[2];
        state->params.m5.waterLevel = gCameraWaterLevel;
        state->params.m5.facing[0] = camera->targetForward[0];
        state->params.m5.facing[1] = camera->targetForward[2];
        state->params.m5.yaw.goal += 1.0f;
        break;
    case CAMERA_MODE_RACE:
        step = NULL;
        if (gGameMode == 0 || gGameMode == 4 || gGameMode == 0xB) {
            switch (gCrafts[camera->index].resultAnim) {
            case 1:
                step = gFinish1Script;
                break;
            case 2:
                step = gFinish2Script;
                break;
            case 3:
                step = gFinish3Script;
                break;
            case 4:
                step = gFinish4Script;
                break;
            case 5:
                step = gFinish5Script;
                break;
            case 6:
                step = gFinish6Script;
                break;
            }
        }
        if (step != NULL) {
            state->params.m5.tiltWithTurns = 0;
            state->pose.upGoal[0] = 0.0f;
            state->pose.upGoal[1] = 1.0f;
            state->pose.upGoal[2] = 0.0f;
            Camera_StartScript(script, step);
            camera->mode = CAMERA_MODE_FINISH;
            goto demo;
        }
        state->params.m5.target[0] = camera->target[0];
        state->params.m5.target[1] = camera->target[1] + camera->targetHeight;
        state->params.m5.target[2] = camera->target[2];
        state->params.m5.waterLevel = gCameraWaterLevel;
        state->params.m5.facing[0] = camera->targetForward[0];
        state->params.m5.facing[1] = camera->targetForward[2];
        state->params.m5.speed = sqrtf(camera->targetMove[2] * camera->targetMove[2] + camera->targetMove[0] * camera->targetMove[0]);
        break;
    case CAMERA_MODE_FINISH:
    demo:
        camera->targetHeight += (0.0f - camera->targetHeight) * 0.15f;
        if (script->step->frames == CAMERA_STEP_STAY) {
            if (script->frame == 0) {
                Camera_InitFollow(state, &gCameraRaceInit);
                state->params.m5.trail[0] = camera->target[0] - camera->targetForward[0] * 100.0f;
                state->params.m5.trail[1] = camera->target[2] - camera->targetForward[2] * 100.0f;
            }
            script->frame = 1;
            state->params.m5.target[0] = camera->target[0];
            state->params.m5.target[1] = camera->target[1] + camera->targetHeight;
            state->params.m5.target[2] = camera->target[2];
            state->params.m5.waterLevel = gCameraWaterLevel;
            state->params.m5.facing[0] = camera->targetForward[0];
            state->params.m5.facing[1] = camera->targetForward[2];
            state->params.m5.speed = sqrtf(camera->targetMove[2] * camera->targetMove[2] + camera->targetMove[0] * camera->targetMove[0]);
            state->params.m5.yaw.goal += 1.2f;
            if (state->params.m5.yaw.goal > 360.0f) {
                state->params.m5.yaw.goal -= 360.0f;
            }
        } else {
            camera->target[1] += camera->targetHeight;
            Camera_RunScript(script);
            camera->target[1] -= camera->targetHeight;
            if (script->state->motion == CAMERA_MOTION_FOLLOW) {
                state->pose.fovRate += 0.1;
                if (state->pose.fovRate > 1.0f) {
                    state->pose.fovRate = 1.0f;
                }
                state->params.m5.distance.rate += 0.1;
                if (state->params.m5.distance.rate > 1.0f) {
                    state->params.m5.distance.rate = 1.0f;
                }
                state->params.m5.pitch.rate += 0.1;
                if (state->params.m5.pitch.rate > 1.0f) {
                    state->params.m5.pitch.rate = 1.0f;
                }
            }
        }
        break;
    case CAMERA_MODE_INTRO:
        Camera_RunScript(script);
        SceneAnimal_UpdateAll(script);
        break;
    case CAMERA_MODE_EXTERNAL:
        SceneAnimal_UpdateAll(script);
        script->frame++;
        goto skip;
    }
    Camera_UpdateState(state);
skip:
    Camera_ApplyPose(camera, state);
    func_8009CB68();
    Cutscene_UpdateIfAllowed(camera);
    camera->move[0] = camera->eye[0] - oldX;
    camera->move[1] = camera->eye[1] - oldY;
    camera->move[2] = camera->eye[2] - oldZ;
    Camera_ComputeAxes(camera);
    Camera_BuildMatrices(gGfxPool, camera);
}

/* Lets each player choose the view during a race. C up and C down step through the four views; C left and
 * C right switch the tilt in turns on or off. The height of the target also depends on what the rider
 * does. */
void Camera_UpdateViewInput(void) {
    s32 i;
    s32 view;
    u16 *pressed;
    f32 rate;
    f32 height;
    struct CameraFollow *follow;

    for (i = 0; i < gPlayers; i++) {
        view = gCameras[i].view;
        follow = &gCameraStates[i].params.m5;
        pressed = &gPads[gPadPorts[i]].pressed;
        rate = 0.2f;
        if (*pressed & 3) {
            gCameras[i].tiltWithTurns ^= 1;
            if (gCameras[i].tiltWithTurns) {
                Audio_PlayEvent(0x11, i);
            } else {
                Audio_PlayEvent(0x16, i);
            }
        }
        follow->tiltWithTurns = gCameras[i].tiltWithTurns;
        if (*pressed & 8) {
            view++;
        }
        if (*pressed & 4) {
            view--;
        }
        if (view < 0) {
            view = 3;
            rate = 0.3f;
        } else if (view >= 4) {
            view = 0;
            rate = 0.3f;
        }
        if (gCameras[i].view < view) {
            Audio_PlayEvent(0x1D, i);
        } else if (gCameras[i].view > view) {
            Audio_PlayEvent(0x1E, i);
        }
        gCameraStates[i].pose.fovRate = follow->distance.rate = follow->pitch.rate = rate;
        gCameraStates[i].pose.fovGoal = gCameraViewFov[view];
        follow->distance.goal = gCameraViewDistance[view];
        follow->pitch.goal = gCameraViewPitch[view];
        if (gCameras[i].view == view) {
            rate = 0.07f;
        }
        switch (gCrafts[i].anim) {
        case 23:
        case 24:
            rate = 0.15f;
            /* fallthrough */
        case 25:
            if (view >= 2) {
                height = 10.0f;
            } else {
                height = 0.0f;
            }
            break;
        case 7:
            if (gCrafts[i].animFrame < 0x38) {
                height = 0.0f;
            } else {
                height = gCameraViewHeight[view];
            }
            break;
        default:
            height = gCameraViewHeight[view];
        }
        gCameras[i].view = view;
        gCameras[i].targetHeight += (height - gCameras[i].targetHeight) * rate;
    }
}

/* The value of a cubic B-spline curve in one segment, t from 0 to 1. The two segments at each end have
 * weights of their own, so that the curve starts and ends exactly in the first and last point. */
f32 Camera_EvalSpline(f32 t, s32 segment, f32 *points, s32 count) {
    f32 t1;
    f32 t2;
    f32 t3;
    f32 *p;
    s32 pad;
    f32 weights[4];

    if (segment == 0) {
        t1 = 1.0f - t;
        t2 = t * t;
        t3 = t2 * t;
        weights[0] = t1 * t1 * t1;
        weights[1] = t3 * 21.0f / 12.0f - t2 * 9.0f * 0.5f + t * 3.0f;
        weights[2] = -t3 * 11.0f / 12.0f + t2 * 3.0f * 0.5f;
        weights[3] = t3 / 6.0f;
    } else if (segment == 1) {
        t1 = 1.0f - t;
        t2 = t * t;
        t3 = t2 * t;
        weights[0] = t1 * t1 * t1 * 0.25f;
        weights[1] = t3 * 7.0f / 12.0f - t2 * 5.0f * 0.25f + t * 0.25f + (7.0f / 12.0f);
        weights[2] = -t3 * 0.5f + t2 * 0.5f + t * 0.5f + (1.0f / 6.0f);
        weights[3] = t3 / 6.0f;
    } else if (count < 7 || segment < count - 5) {
        t1 = 1.0f - t;
        t2 = t * t;
        t3 = t2 * t;
        weights[0] = t1 * t1 * t1 / 6.0f;
        weights[1] = t3 * 0.5f - t2 + (2.0f / 3.0f);
        weights[2] = -t3 * 0.5f + t2 * 0.5f + t * 0.5f + (1.0f / 6.0f);
        weights[3] = t3 / 6.0f;
    } else if (segment == count - 5) {
        t1 = 1.0f - t;
        t2 = t1 * t1;
        t3 = t2 * t1;
        weights[0] = t3 / 6.0f;
        weights[1] = -t3 * 0.5f + t2 * 0.5f + t1 * 0.5f + (1.0f / 6.0f);
        weights[2] = t3 * 7.0f / 12.0f - t2 * 5.0f * 0.25f + t1 * 0.25f + (7.0f / 12.0f);
        weights[3] = t * t * t * 0.25f;
    } else if (segment == count - 4) {
        t1 = 1.0f - t;
        t2 = t1 * t1;
        t3 = t2 * t1;
        weights[0] = t3 / 6.0f;
        weights[1] = -t3 * 11.0f / 12.0f + t2 * 3.0f * 0.5f;
        weights[2] = t3 * 21.0f / 12.0f - t2 * 9.0f * 0.5f + t1 * 3.0f;
        weights[3] = t * t * t;
    }
    return weights[0] * points[segment] + weights[1] * points[segment + 1] + weights[2] * points[segment + 2] + weights[3] * points[segment + 3];
}

/* Sets the first count tracks of a script back to their start. */
void Camera_ResetTracks(struct TrackTime *times, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        times[i].segment = 0;
        times[i].frame = 0;
    }
}

/* Reads a track of one value and moves on by one frame. Segments of length 0 are skipped. */
void Camera_StepTrack1(f32 *out, struct TrackTime *time, struct Track1 *track) {
    while (track->frames[time->segment] == 0) {
        time->segment++;
    }
    *out = Camera_EvalSpline((f32) time->frame / (f32) track->frames[time->segment], time->segment, track->points, track->count);
    time->frame++;
    if (time->frame >= track->frames[time->segment]) {
        time->frame = 0;
        time->segment++;
        if (time->segment >= track->count - 3) {
            time->segment = -1;
        }
    }
}

/* Reads a track of three values and moves on by one frame. Segments of length 0 are skipped. */
void Camera_StepTrack3(f32 *out, struct TrackTime *time, struct Track3 *track) {
    s32 i;

    while (track->frames[time->segment] == 0) {
        time->segment++;
    }
    for (i = 0; i < 3; i++) {
        out[i] = Camera_EvalSpline((f32) time->frame / (f32) track->frames[time->segment], time->segment, track->points[i], track->count);
    }
    time->frame++;
    if (time->frame >= track->frames[time->segment]) {
        time->frame = 0;
        time->segment++;
        if (time->segment >= track->count - 3) {
            time->segment = -1;
        }
    }
}

/* Reads two tracks of three values: six values. */
void Camera_StepTracks2(f32 *out, struct TrackTime *times, struct Track3 *tracks) {
    Camera_StepTrack3(&out[0], &times[0], &tracks[0]);
    Camera_StepTrack3(&out[3], &times[1], &tracks[1]);
}

/* Reads three tracks of three values: nine values. */
void Camera_StepTracks3(f32 *out, struct TrackTime *times, struct Track3 *tracks) {
    Camera_StepTrack3(&out[0], &times[0], &tracks[0]);
    Camera_StepTrack3(&out[3], &times[1], &tracks[1]);
    Camera_StepTrack3(&out[6], &times[2], &tracks[2]);
}

/* Reads two tracks of three values and one of one: seven values. */
void Camera_StepTracks2And1(f32 *out, struct TrackTime *times, struct Track3 *tracks) {
    Camera_StepTrack3(&out[0], &times[0], &tracks[0]);
    Camera_StepTrack3(&out[3], &times[1], &tracks[1]);
    Camera_StepTrack1(&out[6], &times[2], (struct Track1 *) &tracks[2]);
}

/* Reads three tracks of three values and one of one: ten values. */
void Camera_StepTracks3And1(f32 *out, struct TrackTime *times, struct Track3 *tracks) {
    Camera_StepTrack3(&out[0], &times[0], &tracks[0]);
    Camera_StepTrack3(&out[3], &times[1], &tracks[1]);
    Camera_StepTrack3(&out[6], &times[2], &tracks[2]);
    Camera_StepTrack1(&out[9], &times[3], (struct Track1 *) &tracks[3]);
}

/* Moves the up vector, the field of view and the shift of the picture towards their goals. */
void Camera_EasePose(struct CameraState *state) {
    struct CameraPose *pose;
    s32 i;

    pose = &state->pose;
    for (i = 0; i < 3; i++) {
        pose->up[i] += (pose->upGoal[i] - pose->up[i]) * pose->upRate;
    }
    pose->fov += (pose->fovGoal - pose->fov) * pose->fovRate;
    for (i = 0; i < 2; i++) {
        pose->shift[i] += (pose->shiftGoal[i] - pose->shift[i]) * pose->shiftRate[i];
    }
}

/* Starts the free motion from two separate records. */
void Camera_SetFree(struct CameraState *state, struct CameraPose *pose, struct CameraFree *params) {
    state->motion = CAMERA_MOTION_FREE;
    state->pose = *pose;
    state->params.m1 = *params;
}

/* Starts the free motion from one record. */
void Camera_InitFree(struct CameraState *state, struct CameraFreeInit *init) {
    state->motion = CAMERA_MOTION_FREE;
    state->pose = init->pose;
    state->params.m1 = init->params;
}

/* Gives the free motion new goals; NULL leaves a goal as it is. */
void Camera_SetFreeGoals(struct CameraState *state, f32 *at, f32 *eye, f32 *up, f32 *fov) {
    struct CameraFree *free;
    struct CameraPose *pose;
    s32 i;

    if (at != NULL) {
        free = &state->params.m1;
        for (i = 0; i < 3; i++) {
            free->atGoal[i] = at[i];
        }
    }
    if (eye != NULL) {
        free = &state->params.m1;
        for (i = 0; i < 3; i++) {
            free->eyeGoal[i] = eye[i];
        }
    }
    if (up != NULL) {
        pose = &state->pose;
        for (i = 0; i < 3; i++) {
            pose->upGoal[i] = up[i];
        }
    }
    if (fov != NULL) {
        state->pose.fovGoal = *fov;
    }
}

/* One frame of the free motion: the eye and the point looked at move to their goals. */
void Camera_UpdateFree(struct CameraState *state) {
    struct CameraPose *pose;
    struct CameraFree *free;
    s32 i;

    pose = &state->pose;
    free = &state->params.m1;
    for (i = 0; i < 3; i++) {
        pose->at[i] += (free->atGoal[i] - pose->at[i]) * free->atRate;
        pose->eye[i] += (free->eyeGoal[i] - pose->eye[i]) * free->eyeRate;
    }
    Camera_EasePose(state);
}

/* Starts the orbit or the look-around motion from two separate records. */
void Camera_SetOrbit(struct CameraState *state, s32 motion, struct CameraPose *pose, struct CameraOrbit *params) {
    state->motion = motion;
    state->pose = *pose;
    state->params.m2 = *params;
}

/* Starts the orbit or the look-around motion from one record. */
void Camera_InitOrbit(struct CameraState *state, s32 motion, struct CameraOrbitInit *init) {
    state->motion = motion;
    state->pose = init->pose;
    state->params.m2 = init->params;
}

/* Gives the orbit new goals; NULL leaves a goal as it is. polar is distance, yaw and pitch. The centre is
 * taken over at once. */
void Camera_SetOrbitGoals(struct CameraState *state, f32 *center, f32 *polar, f32 *up, f32 *fov) {
    struct CameraOrbit *orbit;
    struct CameraPose *pose;
    s32 i;

    orbit = &state->params.m2;
    pose = &state->pose;
    if (center != NULL) {
        for (i = 0; i < 3; i++) {
            orbit->center[i] = center[i];
        }
    }
    if (polar != NULL) {
        orbit->distance.goal = polar[0];
        orbit->yaw.goal = polar[1];
        orbit->pitch.goal = polar[2];
    }
    if (up != NULL) {
        for (i = 0; i < 3; i++) {
            pose->upGoal[i] = up[i];
        }
    }
    if (fov != NULL) {
        pose->fovGoal = *fov;
    }
}

/* One frame of the orbit or the look-around motion: either the eye or the point looked at is at the
 * distance and angles from the centre. */
void Camera_UpdateOrbit(struct CameraState *state) {
    struct CameraOrbit *orbit = &state->params.m2;
    struct CameraPose *pose = &state->pose;
    f32 yaw;
    f32 pitch;
    f32 offset[3];
    s32 i;

    orbit->distance.value += (orbit->distance.goal - orbit->distance.value) * orbit->distance.rate;
    orbit->yaw.value += (orbit->yaw.goal - orbit->yaw.value) * orbit->yaw.rate;
    orbit->pitch.value += (orbit->pitch.goal - orbit->pitch.value) * orbit->pitch.rate;
    yaw = orbit->baseYaw + orbit->yaw.value;
    pitch = orbit->basePitch + orbit->pitch.value;
    offset[0] = orbit->distance.value * COS(DEG(pitch)) * COS(DEG(yaw));
    offset[1] = orbit->distance.value * SIN(DEG(pitch));
    offset[2] = orbit->distance.value * COS(DEG(pitch)) * SIN(DEG(yaw));
    switch (state->motion) {
    case CAMERA_MOTION_ORBIT:
        for (i = 0; i < 3; i++) {
            pose->at[i] = orbit->center[i];
            pose->eye[i] = orbit->center[i] + offset[i];
        }
        break;
    case CAMERA_MOTION_LOOK_AROUND:
        for (i = 0; i < 3; i++) {
            pose->eye[i] = orbit->center[i];
            pose->at[i] = orbit->center[i] + offset[i];
        }
        break;
    }
    Camera_EasePose(state);
}

/* Starts the following motion from two separate records. */
void Camera_SetFollow(struct CameraState *state, struct CameraPose *pose, struct CameraFollow *params) {
    state->motion = CAMERA_MOTION_FOLLOW;
    state->pose = *pose;
    state->params.m5 = *params;
}

/* Starts the following motion from one record. */
void Camera_InitFollow(struct CameraState *state, struct CameraFollowInit *init) {
    state->motion = CAMERA_MOTION_FOLLOW;
    state->pose = init->pose;
    state->params.m5 = init->params;
}

/* Gives the following motion its target and new goals; NULL leaves a value as it is. polar is distance,
 * yaw and pitch. */
void Camera_SetFollowGoals(struct CameraState *state, f32 *target, f32 *facing, f32 *speed, f32 *polar, f32 *up, f32 *fov) {
    struct CameraFollow *follow;
    struct CameraPose *pose;
    s32 i;

    follow = &state->params.m5;
    pose = &state->pose;
    if (target != NULL) {
        for (i = 0; i < 3; i++) {
            follow->target[i] = target[i];
        }
    }
    if (facing != NULL) {
        follow->facing[0] = facing[follow->axes[0]];
        follow->facing[1] = facing[follow->axes[1]];
    }
    if (speed != NULL) {
        follow->speed = *speed;
    }
    if (polar != NULL) {
        follow->distance.goal = polar[0];
        follow->yaw.goal = polar[1];
        follow->pitch.goal = polar[2];
    }
    if (up != NULL) {
        for (i = 0; i < 3; i++) {
            pose->upGoal[i] = up[i];
        }
    }
    if (fov != NULL) {
        pose->fovGoal = *fov;
    }
}

/* One frame of the following motion. The trail point is pulled along behind the target and the eye stands
 * on its side, yaw degrees around. The camera looks past the target into the turn, the more the faster the
 * craft goes, and can tilt with it. The heights of the eye and of the point looked at take only part of
 * the target's height above the water, so that jumps move the picture less. */
void Camera_UpdateFollow(struct CameraState *state) {
    f32 len;
    f32 t;
    f32 toTrail[2];
    f32 turned[2];
    struct CameraPose *pose = &state->pose;
    struct CameraFollow *follow = &state->params.m5;

    follow->distance.value += (follow->distance.goal - follow->distance.value) * follow->distance.rate;
    follow->pitch.value += (follow->pitch.goal - follow->pitch.value) * follow->pitch.rate;
    follow->yaw.value += (follow->yaw.goal - follow->yaw.value) * follow->yaw.rate;
    toTrail[0] = follow->trail[0] - follow->target[follow->axes[0]];
    toTrail[1] = follow->trail[1] - follow->target[follow->axes[1]];
    t = follow->trailLength / sqrtf(toTrail[0] * toTrail[0] + toTrail[1] * toTrail[1]);
    follow->trail[0] = follow->target[follow->axes[0]] + toTrail[0] * t;
    follow->trail[1] = follow->target[follow->axes[1]] + toTrail[1] * t;
    t = Math_Atan2(toTrail[1], toTrail[0]) + follow->yaw.value;
    pose->eye[follow->axes[0]] = follow->target[follow->axes[0]] + follow->distance.value * COS(DEG(follow->pitch.value)) * COS(DEG(t));
    pose->eye[follow->axes[1]] = follow->target[follow->axes[1]] + follow->distance.value * COS(DEG(follow->pitch.value)) * SIN(DEG(t));
    pose->eye[follow->axes[2]] = (follow->target[follow->axes[2]] - follow->waterLevel) * follow->eyeHeightFactor + follow->waterLevel + follow->distance.value * SIN(DEG(follow->pitch.value));
    t = follow->speed * follow->speedScale;
    if (t < follow->fullSpeed) {
        t /= follow->fullSpeed;
    } else {
        t = 1.0f;
    }
    t = -2.0f * t * t * t + 3.0f * t * t;
    turned[0] = follow->facing[0] * t;
    turned[1] = follow->facing[1] * t;
    len = -(toTrail[0] * turned[0] + toTrail[1] * turned[1]) / (toTrail[0] * toTrail[0] + toTrail[1] * toTrail[1]);
    toTrail[0] = (turned[0] + toTrail[0] * len) * follow->lookGain;
    toTrail[1] = (turned[1] + toTrail[1] * len) * follow->lookGain;
    len = sqrtf(toTrail[0] * toTrail[0] + toTrail[1] * toTrail[1]);
    if (len > follow->lookMax) {
        t = follow->lookMax / len;
        toTrail[0] *= t;
        toTrail[1] *= t;
    }
    pose->at[follow->axes[0]] = follow->target[follow->axes[0]] + toTrail[0];
    pose->at[follow->axes[1]] = follow->target[follow->axes[1]] + toTrail[1];
    if (follow->tiltWithTurns != 0) {
        state->pose.upGoal[0] = toTrail[0] * follow->tiltGain;
        state->pose.upGoal[1] = follow->lookMax;
        state->pose.upGoal[2] = toTrail[1] * follow->tiltGain;
    } else {
        state->pose.upGoal[0] = 0.0f;
        state->pose.upGoal[1] = 1.0f;
        state->pose.upGoal[2] = 0.0f;
    }
    if (follow->target[follow->axes[2]] <= follow->lowHeight) {
        t = follow->lowHeightFactor;
    } else if (follow->target[follow->axes[2]] >= follow->highHeight) {
        t = follow->highHeightFactor;
    } else {
        t = (follow->target[follow->axes[2]] - follow->lowHeight) / (follow->highHeight - follow->lowHeight);
        t = t * t * (follow->highHeightFactor - follow->lowHeightFactor) + follow->lowHeightFactor;
    }
    pose->at[follow->axes[2]] = (follow->target[follow->axes[2]] - follow->waterLevel) * t + follow->waterLevel;
    Camera_EasePose(state);
}


/* Runs one frame of whatever motion the camera has. */
void Camera_UpdateState(struct CameraState *state) {
    switch (state->motion) {
    case CAMERA_MOTION_FREE:
        Camera_UpdateFree(state);
        return;
    case CAMERA_MOTION_ORBIT:
    case CAMERA_MOTION_LOOK_AROUND:
        Camera_UpdateOrbit(state);
        return;
    case CAMERA_MOTION_FOLLOW:
        Camera_UpdateFollow(state);
        return;
    }
}

/* Runs one frame of a script: the command of the present step, and before it all steps that take no time. */
void Camera_RunScript(struct CameraScript *script) {
    struct CameraStep *step;

loop:
    step = script->step;
    if (step == NULL) {
        return;
    }
    if (step->command != NULL) {
        step->command(script, step->arg);
    }
    switch (step->frames) {
    case CAMERA_STEP_AT_ONCE:
        script->step++;
        goto loop;
    case CAMERA_STEP_END:
        step = NULL;
        script->frame = 0;
        break;
    case CAMERA_STEP_STAY:
        script->frame++;
        break;
    default:
        script->frame++;
        if (script->frame >= step->frames) {
            step++;
            script->frame = 0;
        }
        break;
    }
    script->step = step;
}

/* Tells a script which camera state it moves. */
void Camera_SetScriptState(struct CameraScript *script, struct CameraState *state) {
    script->state = state;
}

/* Starts a script at the given step. */
void Camera_StartScript(struct CameraScript *script, struct CameraStep *step) {
    script->step = step;
    script->frame = 0;
}

/* Gives a script its four track positions. */
void Camera_SetScriptTimes(struct CameraScript *script, struct TrackTime *times) {
    script->times = times;
}

/* Tells a script where to read the craft's position, heading and movement and the water level. */
void Camera_SetScriptSubject(struct CameraScript *script, f32 *posX, f32 *posY, f32 *posZ, f32 *forwardX, f32 *forwardY, f32 *forwardZ, f32 *moveX, f32 *moveY, f32 *moveZ, f32 *waterLevel) {
    script->subjectPos[0] = posX;
    script->subjectPos[1] = posY;
    script->subjectPos[2] = posZ;
    script->subjectForward[0] = forwardX;
    script->subjectForward[1] = forwardY;
    script->subjectForward[2] = forwardZ;
    script->subjectMove[0] = moveX;
    script->subjectMove[1] = moveY;
    script->subjectMove[2] = moveZ;
    script->waterLevel = waterLevel;
}

/* Script command: sets the first count tracks back to their start. */
void Camera_CmdResetTracks(struct CameraScript *script, s32 count) {
    Camera_ResetTracks(script->times, count);
}

/* Script command: starts the free motion. */
void Camera_CmdStartFree(struct CameraScript *script, struct CameraFreeInit *init) {
    Camera_InitFree(script->state, init);
}

/* Script command: starts the orbit motion. */
void Camera_CmdStartOrbit(struct CameraScript *script, struct CameraOrbitInit *init) {
    Camera_InitOrbit(script->state, CAMERA_MOTION_ORBIT, init);
}

/* Script command: starts the look-around motion. */
void Camera_CmdStartLookAround(struct CameraScript *script, struct CameraOrbitInit *init) {
    Camera_InitOrbit(script->state, CAMERA_MOTION_LOOK_AROUND, init);
}

/* Script command: starts the following motion behind the craft, with the trail point 100 units behind it. */
void Camera_CmdStartFollow(struct CameraScript *script, struct CameraFollowInit *init) {
    struct CameraFollow *follow;
    s32 i;
    s32 axis;

    Camera_InitFollow(script->state, init);
    follow = &script->state->params.m5;
    for (i = 0; i < 3; i++) {
        follow->target[i] = *script->subjectPos[i];
    }
    for (i = 0; i < 2; i++) {
        axis = follow->axes[i];
        follow->trail[i] = *script->subjectPos[axis] - *script->subjectForward[axis] * 100.0f;
    }
}

/* Script command for the free motion. Tracks: point looked at, eye. */
void Camera_CmdFree(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[6];

    Camera_StepTracks2(goals, script->times, tracks);
    Camera_SetFreeGoals(script->state, &goals[0], &goals[3], NULL, NULL);
}

/* The same with a track for the up vector. */
void Camera_CmdFreeUp(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[9];

    Camera_StepTracks3(goals, script->times, tracks);
    Camera_SetFreeGoals(script->state, &goals[0], &goals[3], &goals[6], NULL);
}

/* The same with a track for the field of view. */
void Camera_CmdFreeFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[7];

    Camera_StepTracks2And1(goals, script->times, tracks);
    Camera_SetFreeGoals(script->state, &goals[0], &goals[3], NULL, &goals[6]);
}

/* The same with tracks for the up vector and the field of view. */
void Camera_CmdFreeUpFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[10];

    Camera_StepTracks3And1(goals, script->times, tracks);
    Camera_SetFreeGoals(script->state, &goals[0], &goals[3], &goals[6], &goals[9]);
}

/* Script command for the orbit and look-around motions. Tracks: centre; distance, yaw and pitch. No script
 * uses it or the next three. */
void Camera_CmdCenterPolar(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[6];

    Camera_StepTracks2(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[0], &goals[3], NULL, NULL);
}

/* The same with a track for the up vector. */
void Camera_CmdCenterPolarUp(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[9];

    Camera_StepTracks3(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[0], &goals[3], &goals[6], NULL);
}

/* The same with a track for the field of view. */
void Camera_CmdCenterPolarFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[7];

    Camera_StepTracks2And1(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[0], &goals[3], NULL, &goals[6]);
}

/* The same with tracks for the up vector and the field of view. */
void Camera_CmdCenterPolarUpFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[10];

    Camera_StepTracks3And1(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[0], &goals[3], &goals[6], &goals[9]);
}

/* Script command for the orbit and look-around motions with the tracks the other way round: distance, yaw
 * and pitch; centre. The scenes before the races use this one and the next three. */
void Camera_CmdPolarCenter(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[6];

    Camera_StepTracks2(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[3], &goals[0], NULL, NULL);
}

/* The same with a track for the up vector. */
void Camera_CmdPolarCenterUp(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[9];

    Camera_StepTracks3(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[3], &goals[0], &goals[6], NULL);
}

/* The same with a track for the field of view. */
void Camera_CmdPolarCenterFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[7];

    Camera_StepTracks2And1(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[3], &goals[0], NULL, &goals[6]);
}

/* The same with tracks for the up vector and the field of view. */
void Camera_CmdPolarCenterUpFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[10];

    Camera_StepTracks3And1(goals, script->times, tracks);
    Camera_SetOrbitGoals(script->state, &goals[3], &goals[0], &goals[6], &goals[9]);
}

/* Script command: an orbit around the craft. Tracks: distance, yaw and pitch of the centre as seen from
 * the craft, relative to its heading; the same three of the eye as seen from the centre. */
void Camera_CmdOrbitSubject(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[6];
    f32 center[3];
    f32 yaw;
    f32 pitch;
    struct CameraOrbit *orbit;

    Camera_StepTracks2(goals, script->times, tracks);
    orbit = &script->state->params.m2;
    orbit->baseYaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]);
    yaw = goals[1] + orbit->baseYaw;
    orbit->basePitch = 0.0f;
    pitch = goals[2];
    center[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    center[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    center[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    Camera_SetOrbitGoals(script->state, center, &goals[3], NULL, NULL);
}

/* The same with a track for the up vector. */
void Camera_CmdOrbitSubjectUp(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[9];
    f32 center[3];
    f32 yaw;
    f32 pitch;
    struct CameraOrbit *orbit;

    Camera_StepTracks3(goals, script->times, tracks);
    orbit = &script->state->params.m2;
    orbit->baseYaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]);
    yaw = goals[1] + orbit->baseYaw;
    orbit->basePitch = 0.0f;
    pitch = goals[2];
    center[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    center[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    center[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    Camera_SetOrbitGoals(script->state, center, &goals[3], &goals[6], NULL);
}

/* The same with a track for the field of view. */
void Camera_CmdOrbitSubjectFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[7];
    f32 center[3];
    f32 yaw;
    f32 pitch;
    struct CameraOrbit *orbit;

    Camera_StepTracks2And1(goals, script->times, tracks);
    orbit = &script->state->params.m2;
    orbit->baseYaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]);
    yaw = goals[1] + orbit->baseYaw;
    orbit->basePitch = 0.0f;
    pitch = goals[2];
    center[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    center[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    center[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    Camera_SetOrbitGoals(script->state, center, &goals[3], NULL, &goals[6]);
}

/* The same with tracks for the up vector and the field of view. */
void Camera_CmdOrbitSubjectUpFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[10];
    f32 center[3];
    f32 yaw;
    f32 pitch;
    struct CameraOrbit *orbit;

    Camera_StepTracks3And1(goals, script->times, tracks);
    orbit = &script->state->params.m2;
    orbit->baseYaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]);
    yaw = goals[1] + orbit->baseYaw;
    orbit->basePitch = 0.0f;
    pitch = goals[2];
    center[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    center[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    center[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    Camera_SetOrbitGoals(script->state, center, &goals[3], &goals[6], &goals[9]);
}

/* Script command: follows the craft. Tracks: distance, yaw and pitch of the target as seen from the craft,
 * relative to its heading; the same three of the eye as seen from the target. */
void Camera_CmdFollowSubject(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[6];
    f32 target[3];
    f32 yaw;
    f32 pitch;
    struct CameraFollow *follow;

    Camera_StepTracks2(goals, script->times, tracks);
    follow = &script->state->params.m5;
    yaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]) + goals[1];
    pitch = goals[2];
    target[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    target[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    target[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    follow->waterLevel = *script->waterLevel;
    follow->facing[0] = *script->subjectForward[follow->axes[0]];
    follow->facing[1] = *script->subjectForward[follow->axes[1]];
    follow->speed = sqrtf(*script->subjectMove[follow->axes[0]] * *script->subjectMove[follow->axes[0]] + *script->subjectMove[follow->axes[1]] * *script->subjectMove[follow->axes[1]]);
    Camera_SetFollowGoals(script->state, target, NULL, NULL, &goals[3], NULL, NULL);
}

/* The same with a track for the up vector. */
void Camera_CmdFollowSubjectUp(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[9];
    f32 target[3];
    f32 yaw;
    f32 pitch;
    struct CameraFollow *follow;

    Camera_StepTracks3(goals, script->times, tracks);
    follow = &script->state->params.m5;
    yaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]) + goals[1];
    pitch = goals[2];
    target[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    target[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    target[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    follow->waterLevel = *script->waterLevel;
    follow->facing[0] = *script->subjectForward[follow->axes[0]];
    follow->facing[1] = *script->subjectForward[follow->axes[1]];
    follow->speed = sqrtf(*script->subjectMove[follow->axes[0]] * *script->subjectMove[follow->axes[0]] + *script->subjectMove[follow->axes[1]] * *script->subjectMove[follow->axes[1]]);
    Camera_SetFollowGoals(script->state, target, NULL, NULL, &goals[3], &goals[6], NULL);
}

/* The same with a track for the field of view. */
void Camera_CmdFollowSubjectFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[7];
    f32 target[3];
    f32 yaw;
    f32 pitch;
    struct CameraFollow *follow;

    Camera_StepTracks2And1(goals, script->times, tracks);
    follow = &script->state->params.m5;
    yaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]) + goals[1];
    pitch = goals[2];
    target[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    target[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    target[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    follow->waterLevel = *script->waterLevel;
    follow->facing[0] = *script->subjectForward[follow->axes[0]];
    follow->facing[1] = *script->subjectForward[follow->axes[1]];
    follow->speed = sqrtf(*script->subjectMove[follow->axes[0]] * *script->subjectMove[follow->axes[0]] + *script->subjectMove[follow->axes[1]] * *script->subjectMove[follow->axes[1]]);
    Camera_SetFollowGoals(script->state, target, NULL, NULL, &goals[3], NULL, &goals[6]);
}

/* The same with tracks for the up vector and the field of view. */
void Camera_CmdFollowSubjectUpFov(struct CameraScript *script, struct Track3 *tracks) {
    f32 goals[10];
    f32 target[3];
    f32 yaw;
    f32 pitch;
    struct CameraFollow *follow;

    Camera_StepTracks3And1(goals, script->times, tracks);
    follow = &script->state->params.m5;
    yaw = Math_Atan2(*script->subjectForward[2], *script->subjectForward[0]) + goals[1];
    pitch = goals[2];
    target[0] = *script->subjectPos[0] + goals[0] * COS(DEG(pitch)) * COS(DEG(yaw));
    target[1] = *script->subjectPos[1] + goals[0] * SIN(DEG(pitch));
    target[2] = *script->subjectPos[2] + goals[0] * COS(DEG(pitch)) * SIN(DEG(yaw));
    follow->waterLevel = *script->waterLevel;
    follow->facing[0] = *script->subjectForward[follow->axes[0]];
    follow->facing[1] = *script->subjectForward[follow->axes[1]];
    follow->speed = sqrtf(*script->subjectMove[follow->axes[0]] * *script->subjectMove[follow->axes[0]] + *script->subjectMove[follow->axes[1]] * *script->subjectMove[follow->axes[1]]);
    Camera_SetFollowGoals(script->state, target, NULL, NULL, &goals[3], &goals[6], &goals[9]);
}



/* Copies the pose of a state into the camera the rest of the game reads. */
void Camera_ApplyPose(struct Camera *camera, struct CameraState *state) {
    camera->eye[0] = state->pose.eye[0];
    camera->eye[1] = state->pose.eye[1];
    camera->eye[2] = state->pose.eye[2];
    camera->at[0] = state->pose.at[0];
    camera->at[1] = state->pose.at[1];
    camera->at[2] = state->pose.at[2];
    camera->up[0] = state->pose.up[0];
    camera->up[1] = state->pose.up[1];
    camera->up[2] = state->pose.up[2];
    camera->fov = state->pose.fov;
    camera->shiftX = state->pose.shift[0];
    camera->shiftY = state->pose.shift[1];
}

/* From the eye and the point looked at: the unit forward vector, its level direction, an up vector square
 * to it, the level distance and the height above the target. */
void Camera_ComputeAxes(struct Camera *camera) {
    f32 len;
    f32 t;

    camera->forward[0] = camera->at[0] - camera->eye[0];
    camera->forward[1] = camera->at[1] - camera->eye[1];
    camera->forward[2] = camera->at[2] - camera->eye[2];
    len = sqrtf(camera->forward[2] * camera->forward[2] + (camera->forward[1] * camera->forward[1] + camera->forward[0] * camera->forward[0]));
    camera->forward[0] /= len;
    camera->forward[1] /= len;
    camera->forward[2] /= len;
    len = sqrtf(camera->forward[2] * camera->forward[2] + camera->forward[0] * camera->forward[0]);
    camera->levelForwardX = camera->forward[0] / len;
    camera->levelForwardZ = camera->forward[2] / len;
    t = camera->forward[2] * camera->forward[2] + (camera->forward[1] * camera->forward[1] + camera->forward[0] * camera->forward[0]);
    t = -(camera->forward[2] * camera->up[2] + (camera->forward[1] * camera->up[1] + camera->up[0] * camera->forward[0])) / t;
    camera->up[0] += camera->forward[0] * t;
    camera->up[1] += camera->forward[1] * t;
    camera->up[2] += camera->forward[2] * t;
    len = sqrtf(camera->up[2] * camera->up[2] + (camera->up[1] * camera->up[1] + camera->up[0] * camera->up[0]));
    camera->up[0] /= len;
    camera->up[1] /= len;
    camera->up[2] /= len;
    camera->levelDistance = sqrtf((camera->eye[2] - camera->at[2]) * (camera->eye[2] - camera->at[2]) + (camera->eye[0] - camera->at[0]) * (camera->eye[0] - camera->at[0]));
    camera->heightAboveTarget = camera->eye[1] - camera->at[1];
}

/* Builds the projection and the viewing matrix of a camera in a frame's display list buffer. */
void Camera_BuildMatrices(struct GfxPool *frame, struct Camera *camera) {
    Mtx_Perspective(&frame->projectionMtx[camera->index], &camera->perspNorm, camera->fov, 1.3333334f, camera->near, camera->far, camera->shiftX, camera->shiftY);
    Mtx_LookAt(&frame->viewMtx[camera->index], camera->viewMtx, camera->eye[0], camera->eye[1], camera->eye[2], camera->at[0], camera->at[1], camera->at[2], camera->up[0], camera->up[1], camera->up[2]);
}
