#include "common.h"
#include "camera.h"

/*
 * Camera numbers, the four race views, and the scripted camera moves that ovl_A95D0/A95D0 plays: one script
 * before the race for each course, one for each of the rider's six gestures at the finish. Data only.
 *
 * A script is an array of steps: duration in frames, function, argument. Duration 0 goes straight on to
 * the next step, -2 stays on the step. The tracks are curves for Camera_EvalSpline: n control values per
 * coordinate and n - 3 segment lengths in frames. The names give the script, the move in it, and the value;
 * Distance, Yaw and Pitch are the place of the eye (or of the point looked at) around a centre, angles in
 * degrees.
 */

struct CameraScript;
struct CameraFreeInit;
struct CameraOrbitInit;
struct CameraFollowInit;
struct CameraStep {
    /* 0x0 */ s32 frames;
    /* 0x4 */ void (*command)(struct CameraScript *, void *);
    /* 0x8 */ void *arg;
}; /* size = 0xC */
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
/* two or three curves of three coordinates, then one of a single value */
struct Tracks2And1 {
    /* 0x00 */ struct Track3 vectors[2];
    /* 0x28 */ struct Track1 value;
}; /* size = 0x34 */
struct Tracks3And1 {
    /* 0x00 */ struct Track3 vectors[3];
    /* 0x3C */ struct Track1 value;
}; /* size = 0x48 */

extern struct CameraFreeInit gCameraFreeDefaults;
extern struct CameraOrbitInit gCameraOrbitDefaults;
extern struct CameraFollowInit gCameraFollowDefaults;

/* indices into gCameras: the camera of player 1 and of player 2 */
s32 gCameraIndexP1 = 0;
s32 gCameraIndexP2 = 1;

/* overlay 1BC890 shows its texts and ends the scene before a race by itself only if this is not 0. Nothing
 * changes it. */
s32 D_80223938 = 1;
/* 1 to 6 would give every rider this gesture (main/C6C0). Nothing changes it. */
s32 gForcedFinishGesture = 0;

/* the four views a player can choose: field of view, distance, angle of elevation, target height */
f32 gCameraViewFov[4] = { 72.0f, 75.0f, 90.0f, 90.0f };
f32 gCameraViewDistance[4] = { 200.0f, 140.0f, 90.0f, 80.0f };
f32 gCameraViewPitch[4] = { 23.0f, 23.0f, 23.0f, 30.0f };
f32 gCameraViewHeight[4] = { 0.0f, 0.0f, 12.0f, 62.0f };

f32 gIntroDolphinParkDistance[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gIntroDolphinParkYaw[4] = { 23.0f, 23.0f, -61.0f, -61.0f };
f32 gIntroDolphinParkPitch[4] = { 17.0f, 17.0f, 49.0f, 49.0f };
s32 gIntroDolphinParkPolarFrames[1] = { 210 };
f32 gIntroDolphinParkCenterX[4] = { -620.0f, -620.0f, -620.0f, -620.0f };
f32 gIntroDolphinParkCenterY[4] = { 8.0f, 8.0f, 167.0f, 258.0f };
f32 gIntroDolphinParkCenterZ[4] = { -821.0f, -821.0f, -821.0f, -821.0f };
s32 gIntroDolphinParkCenterFrames[1] = { 210 };
f32 gIntroDolphinParkFov[4] = { 60.000076f, 60.000076f, 50.000107f, 50.000107f };
s32 gIntroDolphinParkFovFrames[1] = { 210 };
struct Tracks2And1 gIntroDolphinParkTracks = {
    {
        { 4, { gIntroDolphinParkDistance, gIntroDolphinParkYaw, gIntroDolphinParkPitch }, gIntroDolphinParkPolarFrames },
        { 4, { gIntroDolphinParkCenterX, gIntroDolphinParkCenterY, gIntroDolphinParkCenterZ }, gIntroDolphinParkCenterFrames },
    },
    { 4, gIntroDolphinParkFov, gIntroDolphinParkFovFrames },
};
/* the scenes before the races */
struct CameraStep gIntroDolphinParkScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 210, Camera_CmdPolarCenterFov, &gIntroDolphinParkTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroSunnyBeachNormalMove1Distance[4] = { 130.0f, 130.0f, 130.0f, 130.0f };
f32 gIntroSunnyBeachNormalMove1Yaw[4] = { -526.4999f, -526.4999f, -526.4999f, -526.4999f };
f32 gIntroSunnyBeachNormalMove1Pitch[4] = { 7.200001f, 7.200001f, 7.200001f, 7.200001f };
s32 gIntroSunnyBeachNormalMove1PolarFrames[1] = { 60 };
f32 gIntroSunnyBeachNormalMove1CenterX[4] = { -8342.564f, -8342.564f, -8342.564f, -8342.564f };
f32 gIntroSunnyBeachNormalMove1CenterY[4] = { 78.800064f, 78.800064f, 78.800064f, 78.800064f };
f32 gIntroSunnyBeachNormalMove1CenterZ[4] = { -133.9105f, -133.9105f, -133.9105f, -133.9105f };
s32 gIntroSunnyBeachNormalMove1CenterFrames[1] = { 60 };
f32 gIntroSunnyBeachNormalMove1UpX[4] = { 0.3f, 0.3f, 0.3f, 0.3f };
f32 gIntroSunnyBeachNormalMove1UpY[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 gIntroSunnyBeachNormalMove1UpZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gIntroSunnyBeachNormalMove1UpFrames[1] = { 60 };
f32 gIntroSunnyBeachNormalMove1Fov[4] = { 90.0f, 90.0f, 90.0f, 90.0f };
s32 gIntroSunnyBeachNormalMove1FovFrames[1] = { 60 };
struct Tracks3And1 gIntroSunnyBeachNormalMove1Tracks = {
    {
        { 4, { gIntroSunnyBeachNormalMove1Distance, gIntroSunnyBeachNormalMove1Yaw, gIntroSunnyBeachNormalMove1Pitch }, gIntroSunnyBeachNormalMove1PolarFrames },
        { 4, { gIntroSunnyBeachNormalMove1CenterX, gIntroSunnyBeachNormalMove1CenterY, gIntroSunnyBeachNormalMove1CenterZ }, gIntroSunnyBeachNormalMove1CenterFrames },
        { 4, { gIntroSunnyBeachNormalMove1UpX, gIntroSunnyBeachNormalMove1UpY, gIntroSunnyBeachNormalMove1UpZ }, gIntroSunnyBeachNormalMove1UpFrames },
    },
    { 4, gIntroSunnyBeachNormalMove1Fov, gIntroSunnyBeachNormalMove1FovFrames },
};
f32 gIntroSunnyBeachNormalMove2Distance[4] = { 130.0f, 130.0f, 130.0f, 130.0f };
f32 gIntroSunnyBeachNormalMove2Yaw[4] = { -270.0f, -270.0f, -239.0f, -239.0f };
f32 gIntroSunnyBeachNormalMove2Pitch[4] = { 20.0f, 20.0f, 19.0f, 19.0f };
s32 gIntroSunnyBeachNormalMove2PolarFrames[1] = { 60 };
f32 gIntroSunnyBeachNormalMove2CenterX[7] = { -2200.0f, -2300.0f, -2400.0f, -2500.0f, -2600.0f, -2600.0f, -2600.0f };
f32 gIntroSunnyBeachNormalMove2CenterY[7] = { 170.0f, 145.0f, 120.0f, 95.0f, 70.0f, 70.0f, 70.0f };
f32 gIntroSunnyBeachNormalMove2CenterZ[7] = { -320.0f, -330.0f, -340.0f, -350.0f, -360.0f, -360.0f, -360.0f };
s32 gIntroSunnyBeachNormalMove2CenterFrames[4] = { 80, 30, 30, 30 };
struct Track3 gIntroSunnyBeachNormalMove2Tracks[2] = {
    { 4, { gIntroSunnyBeachNormalMove2Distance, gIntroSunnyBeachNormalMove2Yaw, gIntroSunnyBeachNormalMove2Pitch }, gIntroSunnyBeachNormalMove2PolarFrames },
    { 7, { gIntroSunnyBeachNormalMove2CenterX, gIntroSunnyBeachNormalMove2CenterY, gIntroSunnyBeachNormalMove2CenterZ }, gIntroSunnyBeachNormalMove2CenterFrames },
};
f32 gIntroSunnyBeachNormalMove3AtX[4] = { -2148.0f, -2148.0f, -2148.0f, -2148.0f };
f32 gIntroSunnyBeachNormalMove3AtY[4] = { 43.0f, 43.0f, 43.0f, 43.0f };
f32 gIntroSunnyBeachNormalMove3AtZ[4] = { 711.0f, 711.0f, 711.0f, 711.0f };
s32 gIntroSunnyBeachNormalMove3AtFrames[1] = { 50 };
f32 gIntroSunnyBeachNormalMove3EyeX[4] = { -2325.331f, -2325.331f, -2252.331f, -2252.331f };
f32 gIntroSunnyBeachNormalMove3EyeY[4] = { 24.0f, 24.0f, 24.0f, 24.0f };
f32 gIntroSunnyBeachNormalMove3EyeZ[4] = { 892.19604f, 892.19604f, 819.19604f, 819.19604f };
s32 gIntroSunnyBeachNormalMove3EyeFrames[1] = { 80 };
struct Track3 gIntroSunnyBeachNormalMove3Tracks[2] = {
    { 4, { gIntroSunnyBeachNormalMove3AtX, gIntroSunnyBeachNormalMove3AtY, gIntroSunnyBeachNormalMove3AtZ }, gIntroSunnyBeachNormalMove3AtFrames },
    { 4, { gIntroSunnyBeachNormalMove3EyeX, gIntroSunnyBeachNormalMove3EyeY, gIntroSunnyBeachNormalMove3EyeZ }, gIntroSunnyBeachNormalMove3EyeFrames },
};
f32 gIntroSunnyBeachNormalMove4Distance[4] = { 550.0f, 550.0f, 550.0f, 550.0f };
f32 gIntroSunnyBeachNormalMove4Yaw[4] = { 180.0f, 180.0f, 180.0f, 180.0f };
f32 gIntroSunnyBeachNormalMove4Pitch[4] = { 27.0f, 31.0f, 10.0f, 10.0f };
s32 gIntroSunnyBeachNormalMove4PolarFrames[1] = { 100 };
f32 gIntroSunnyBeachNormalMove4CenterX[4] = { -1355.6985f, -1355.6985f, -1983.6985f, -1983.6985f };
f32 gIntroSunnyBeachNormalMove4CenterY[4] = { 111.40001f, 111.40001f, -20.59999f, -20.59999f };
f32 gIntroSunnyBeachNormalMove4CenterZ[4] = { 760.69934f, 760.69934f, 760.69934f, 760.69934f };
s32 gIntroSunnyBeachNormalMove4CenterFrames[1] = { 100 };
struct Track3 gIntroSunnyBeachNormalMove4Tracks[2] = {
    { 4, { gIntroSunnyBeachNormalMove4Distance, gIntroSunnyBeachNormalMove4Yaw, gIntroSunnyBeachNormalMove4Pitch }, gIntroSunnyBeachNormalMove4PolarFrames },
    { 4, { gIntroSunnyBeachNormalMove4CenterX, gIntroSunnyBeachNormalMove4CenterY, gIntroSunnyBeachNormalMove4CenterZ }, gIntroSunnyBeachNormalMove4CenterFrames },
};
struct CameraStep gIntroSunnyBeachNormalScript[13] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 4 },
    { 60, Camera_CmdPolarCenterUpFov, &gIntroSunnyBeachNormalMove1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 60, Camera_CmdPolarCenter, gIntroSunnyBeachNormalMove2Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartFree, &gCameraFreeDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 50, Camera_CmdFree, gIntroSunnyBeachNormalMove3Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 100, Camera_CmdPolarCenter, gIntroSunnyBeachNormalMove4Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroSunsetBayMove1Distance[4] = { 20.0f, 20.0f, 20.0f, 20.0f };
f32 gIntroSunsetBayMove1Yaw[4] = { -167.0f, -167.0f, -167.0f, -167.0f };
f32 gIntroSunsetBayMove1Pitch[4] = { 13.0f, 13.0f, 13.0f, 13.0f };
s32 gIntroSunsetBayMove1PolarFrames[1] = { 100 };
f32 gIntroSunsetBayMove1CenterX[4] = { -1198.0f, -1198.0f, -1116.0f, -1116.0f };
f32 gIntroSunsetBayMove1CenterY[4] = { 228.0f, 228.0f, 228.0f, 228.0f };
f32 gIntroSunsetBayMove1CenterZ[4] = { -217.0f, -217.0f, -98.0f, -98.0f };
s32 gIntroSunsetBayMove1CenterFrames[1] = { 100 };
struct Track3 gIntroSunsetBayMove1Tracks[2] = {
    { 4, { gIntroSunsetBayMove1Distance, gIntroSunsetBayMove1Yaw, gIntroSunsetBayMove1Pitch }, gIntroSunsetBayMove1PolarFrames },
    { 4, { gIntroSunsetBayMove1CenterX, gIntroSunsetBayMove1CenterY, gIntroSunsetBayMove1CenterZ }, gIntroSunsetBayMove1CenterFrames },
};
f32 gIntroSunsetBayMove2Distance[6] = { 17.0f, 17.0f, 17.0f, 17.0f, 17.0f, 17.0f };
f32 gIntroSunsetBayMove2Yaw[6] = { 14.0f, 14.0f, -29.0f, -29.0f, -29.0f, -29.0f };
f32 gIntroSunsetBayMove2Pitch[6] = { 17.0f, 17.0f, 13.0f, 13.0f, 13.0f, 13.0f };
s32 gIntroSunsetBayMove2PolarFrames[3] = { 60, 50, 40 };
f32 gIntroSunsetBayMove2CenterX[6] = { 3312.0f, 3311.999f, 3311.999f, 3311.999f, 3311.999f, 3311.999f };
f32 gIntroSunsetBayMove2CenterY[6] = { 48.0f, 47.599854f, 47.599854f, 47.599854f, 47.599854f, 47.599854f };
f32 gIntroSunsetBayMove2CenterZ[6] = { 4055.0f, 4055.2039f, 4055.2039f, 4055.2039f, 4055.2039f, 4055.2039f };
s32 gIntroSunsetBayMove2CenterFrames[3] = { 60, 50, 40 };
f32 gIntroSunsetBayMove2UpX[4] = { 0.0f, 0.0f, 0.0f, -5.799958f };
f32 gIntroSunsetBayMove2UpY[4] = { 1.0f, 1.0f, 1.0f, 21.300068f };
f32 gIntroSunsetBayMove2UpZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gIntroSunsetBayMove2UpFrames[1] = { 110 };
struct Track3 gIntroSunsetBayMove2Tracks[3] = {
    { 6, { gIntroSunsetBayMove2Distance, gIntroSunsetBayMove2Yaw, gIntroSunsetBayMove2Pitch }, gIntroSunsetBayMove2PolarFrames },
    { 6, { gIntroSunsetBayMove2CenterX, gIntroSunsetBayMove2CenterY, gIntroSunsetBayMove2CenterZ }, gIntroSunsetBayMove2CenterFrames },
    { 4, { gIntroSunsetBayMove2UpX, gIntroSunsetBayMove2UpY, gIntroSunsetBayMove2UpZ }, gIntroSunsetBayMove2UpFrames },
};
struct CameraStep gIntroSunsetBayScript[7] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 100, Camera_CmdPolarCenter, gIntroSunsetBayMove1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 100, Camera_CmdPolarCenterUp, gIntroSunsetBayMove2Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroMarineFortressDistance[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gIntroMarineFortressYaw[4] = { 100.0f, 100.0f, 203.0f, 213.0f };
f32 gIntroMarineFortressPitch[4] = { -33.0f, -33.0f, 4.0f, 15.0f };
s32 gIntroMarineFortressPolarFrames[1] = { 210 };
f32 gIntroMarineFortressCenterX[4] = { 1716.2023f, 1716.2023f, 689.2023f, 689.2023f };
f32 gIntroMarineFortressCenterY[4] = { 141.0f, 141.0f, 34.0f, 34.0f };
f32 gIntroMarineFortressCenterZ[4] = { -1461.8097f, -1461.8097f, -1461.8097f, -1461.8097f };
s32 gIntroMarineFortressCenterFrames[1] = { 210 };
struct Track3 gIntroMarineFortressTracks[2] = {
    { 4, { gIntroMarineFortressDistance, gIntroMarineFortressYaw, gIntroMarineFortressPitch }, gIntroMarineFortressPolarFrames },
    { 4, { gIntroMarineFortressCenterX, gIntroMarineFortressCenterY, gIntroMarineFortressCenterZ }, gIntroMarineFortressCenterFrames },
};
struct CameraStep gIntroMarineFortressScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 210, Camera_CmdPolarCenter, gIntroMarineFortressTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroDrakeLakeDistance[12] = {
    200.0f, 200.0f, 200.0f, 200.0f, 200.0f, 200.0f, 200.0f, 200.0f,
    200.0f, 200.0f, 200.0f, 200.0f,
};
f32 gIntroDrakeLakeYaw[12] = {
    135.0f, 135.0f, 135.0f, 135.0f, 105.0f, 75.0f, 65.0f, 60.0f,
    65.0f, 80.0f, 85.0f, 90.0f,
};
f32 gIntroDrakeLakePitch[12] = {
    0.0f, 0.0f, 0.0f, 0.0f, 5.0f, 10.0f, 15.0f, 22.0f,
    28.0f, 30.0f, 30.0f, 30.0f,
};
s32 gIntroDrakeLakePolarFrames[9] = {
    20, 20, 20, 20, 25, 25, 30, 30,
    30,
};
f32 gIntroDrakeLakeCenterX[4] = { -3143.0f, -3143.0f, -3143.0f, -3143.0f };
f32 gIntroDrakeLakeCenterY[4] = { 75.0f, 75.0f, 75.0f, 75.0f };
f32 gIntroDrakeLakeCenterZ[4] = { -4753.0f, -4753.0f, -4753.0f, -4753.0f };
s32 gIntroDrakeLakeCenterFrames[1] = { 220 };
f32 gIntroDrakeLakeFov[8] = { 60.0f, 60.0f, 60.0f, 60.0f, 60.0f, 40.0f, 30.0f, 30.0f };
s32 gIntroDrakeLakeFovFrames[5] = { 20, 15, 15, 60, 110 };
struct Tracks2And1 gIntroDrakeLakeTracks = {
    {
        { 12, { gIntroDrakeLakeDistance, gIntroDrakeLakeYaw, gIntroDrakeLakePitch }, gIntroDrakeLakePolarFrames },
        { 4, { gIntroDrakeLakeCenterX, gIntroDrakeLakeCenterY, gIntroDrakeLakeCenterZ }, gIntroDrakeLakeCenterFrames },
    },
    { 8, gIntroDrakeLakeFov, gIntroDrakeLakeFovFrames },
};
struct CameraStep gIntroDrakeLakeScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 220, Camera_CmdPolarCenterFov, &gIntroDrakeLakeTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroPortBlueDistance[4] = { 27.0f, 27.0f, 27.0f, 27.0f };
f32 gIntroPortBlueYaw[4] = { -1.0f, -4.0f, 23.0f, 23.0f };
f32 gIntroPortBluePitch[4] = { 13.0f, 13.0f, 11.0f, 23.0f };
s32 gIntroPortBluePolarFrames[1] = { 210 };
f32 gIntroPortBlueCenterX[4] = { -5506.0f, -5080.0f, -3017.0f, -3017.0f };
f32 gIntroPortBlueCenterY[4] = { 387.0f, 58.0f, 9.0f, 9.0f };
f32 gIntroPortBlueCenterZ[4] = { -5743.0f, -6135.0f, -6285.0f, -6285.0f };
s32 gIntroPortBlueCenterFrames[1] = { 210 };
f32 gIntroPortBlueFov[4] = { 60.0f, 60.0f, 34.0f, 34.0f };
s32 gIntroPortBlueFovFrames[1] = { 210 };
struct Tracks2And1 gIntroPortBlueTracks = {
    {
        { 4, { gIntroPortBlueDistance, gIntroPortBlueYaw, gIntroPortBluePitch }, gIntroPortBluePolarFrames },
        { 4, { gIntroPortBlueCenterX, gIntroPortBlueCenterY, gIntroPortBlueCenterZ }, gIntroPortBlueCenterFrames },
    },
    { 4, gIntroPortBlueFov, gIntroPortBlueFovFrames },
};
struct CameraStep gIntroPortBlueScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 210, Camera_CmdPolarCenterFov, &gIntroPortBlueTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroTwilightCityMove1Distance[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gIntroTwilightCityMove1Yaw[4] = { 268.70016f, 268.70016f, 221.70016f, 221.70016f };
f32 gIntroTwilightCityMove1Pitch[4] = { 37.89996f, 37.89996f, 37.89996f, 37.89996f };
s32 gIntroTwilightCityMove1PolarFrames[1] = { 110 };
f32 gIntroTwilightCityMove1CenterX[4] = { 41.400017f, 41.400017f, 41.400017f, 41.400017f };
f32 gIntroTwilightCityMove1CenterY[4] = { 365.8f, 365.8f, 365.8f, 365.8f };
f32 gIntroTwilightCityMove1CenterZ[4] = { -8167.8804f, -8167.8804f, -8167.8804f, -8167.8804f };
s32 gIntroTwilightCityMove1CenterFrames[1] = { 110 };
struct Track3 gIntroTwilightCityMove1Tracks[2] = {
    { 4, { gIntroTwilightCityMove1Distance, gIntroTwilightCityMove1Yaw, gIntroTwilightCityMove1Pitch }, gIntroTwilightCityMove1PolarFrames },
    { 4, { gIntroTwilightCityMove1CenterX, gIntroTwilightCityMove1CenterY, gIntroTwilightCityMove1CenterZ }, gIntroTwilightCityMove1CenterFrames },
};
f32 gIntroTwilightCityMove2Distance[5] = { 26.0f, 26.0f, 26.0f, 26.0f, 26.0f };
f32 gIntroTwilightCityMove2Yaw[5] = { -93.20065f, -93.20065f, -93.20065f, -93.20065f, -93.20065f };
f32 gIntroTwilightCityMove2Pitch[5] = { 12.799988f, 12.799988f, 12.799988f, 8.79999f, 8.79999f };
s32 gIntroTwilightCityMove2PolarFrames[2] = { 50, 50 };
f32 gIntroTwilightCityMove2CenterX[5] = { -274.43274f, -274.43274f, -274.43274f, -274.43274f, -274.43274f };
f32 gIntroTwilightCityMove2CenterY[5] = { 171.5f, 171.5f, 171.5f, -12.5f, -12.5f };
f32 gIntroTwilightCityMove2CenterZ[5] = { -4807.48f, -4807.48f, -4807.48f, -4660.48f, -4660.48f };
s32 gIntroTwilightCityMove2CenterFrames[2] = { 50, 50 };
struct Track3 gIntroTwilightCityMove2Tracks[2] = {
    { 5, { gIntroTwilightCityMove2Distance, gIntroTwilightCityMove2Yaw, gIntroTwilightCityMove2Pitch }, gIntroTwilightCityMove2PolarFrames },
    { 5, { gIntroTwilightCityMove2CenterX, gIntroTwilightCityMove2CenterY, gIntroTwilightCityMove2CenterZ }, gIntroTwilightCityMove2CenterFrames },
};
struct CameraStep gIntroTwilightCityScript[7] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 110, Camera_CmdPolarCenter, gIntroTwilightCityMove1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 100, Camera_CmdPolarCenter, gIntroTwilightCityMove2Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroSouthernIslandDistance[9] = {
    144.0f, 144.0f, 144.0f, 144.0f, 140.0f, 140.0f, 140.0f, 140.0f,
    140.0f,
};
f32 gIntroSouthernIslandYaw[9] = {
    -1245.0f, -1245.0f, -1245.0f, -1245.0f, -1205.0f, -1205.0f, -1205.0f, -1205.0f,
    -1205.0f,
};
f32 gIntroSouthernIslandPitch[9] = {
    -223.0f, -223.0f, -223.0f, -223.0f, -180.0f, -180.0f, -180.0f, -180.0f,
    -180.0f,
};
s32 gIntroSouthernIslandPolarFrames[6] = { 10, 60, 60, 60, 10, 0 };
f32 gIntroSouthernIslandCenterX[9] = {
    -139.39032f, -139.39032f, -139.39032f, -139.39032f, 105.0f, 105.0f, 105.0f, 105.0f,
    105.0f,
};
f32 gIntroSouthernIslandCenterY[9] = {
    24.0f, 24.0f, 24.0f, 24.0f, 24.0f, 24.0f, 24.0f, 24.0f,
    24.0f,
};
f32 gIntroSouthernIslandCenterZ[9] = {
    -4702.725f, -4702.725f, -4702.725f, -4702.725f, -4977.0f, -4977.0f, -4977.0f, -4977.0f,
    -4977.0f,
};
s32 gIntroSouthernIslandCenterFrames[6] = { 10, 60, 60, 60, 10, 0 };
struct Track3 gIntroSouthernIslandTracks[2] = {
    { 9, { gIntroSouthernIslandDistance, gIntroSouthernIslandYaw, gIntroSouthernIslandPitch }, gIntroSouthernIslandPolarFrames },
    { 9, { gIntroSouthernIslandCenterX, gIntroSouthernIslandCenterY, gIntroSouthernIslandCenterZ }, gIntroSouthernIslandCenterFrames },
};
struct CameraStep gIntroSouthernIslandScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 200, Camera_CmdPolarCenter, gIntroSouthernIslandTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroGlacierCoastDistance[5] = { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f };
f32 gIntroGlacierCoastYaw[5] = { 67.2f, 67.2f, 77.2f, 22.199997f, 22.199997f };
f32 gIntroGlacierCoastPitch[5] = { 9.200024f, 18.200024f, 11.200024f, 11.200024f, 2.200024f };
s32 gIntroGlacierCoastPolarFrames[2] = { 100, 100 };
f32 gIntroGlacierCoastCenterX[5] = { -3807.5693f, -3807.5693f, -4476.0f, -4476.0f, -4476.0f };
f32 gIntroGlacierCoastCenterY[5] = { 51.0f, 51.0f, 2.0f, 100.0f, 100.0f };
f32 gIntroGlacierCoastCenterZ[5] = { -4899.574f, -4899.574f, -4758.0f, -4758.0f, -4758.0f };
s32 gIntroGlacierCoastCenterFrames[2] = { 101, 100 };
f32 gIntroGlacierCoastFov[4] = { 50.0f, 60.0f, 60.0f, 60.0f };
s32 gIntroGlacierCoastFovFrames[1] = { 200 };
struct Tracks2And1 gIntroGlacierCoastTracks = {
    {
        { 5, { gIntroGlacierCoastDistance, gIntroGlacierCoastYaw, gIntroGlacierCoastPitch }, gIntroGlacierCoastPolarFrames },
        { 5, { gIntroGlacierCoastCenterX, gIntroGlacierCoastCenterY, gIntroGlacierCoastCenterZ }, gIntroGlacierCoastCenterFrames },
    },
    { 4, gIntroGlacierCoastFov, gIntroGlacierCoastFovFrames },
};
struct CameraStep gIntroGlacierCoastScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 200, Camera_CmdPolarCenterFov, &gIntroGlacierCoastTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroSunnyBeachHardMove1Distance[4] = { 130.0f, 130.0f, 130.0f, 130.0f };
f32 gIntroSunnyBeachHardMove1Yaw[4] = { 852.6989f, 852.6989f, 852.6989f, 852.6989f };
f32 gIntroSunnyBeachHardMove1Pitch[4] = { 31.900085f, 31.900085f, 31.900085f, 31.900085f };
s32 gIntroSunnyBeachHardMove1PolarFrames[1] = { 60 };
f32 gIntroSunnyBeachHardMove1CenterX[4] = { 623.85895f, 623.85895f, 623.85895f, 623.85895f };
f32 gIntroSunnyBeachHardMove1CenterY[4] = { 77.20001f, 77.20001f, 77.20001f, 77.20001f };
f32 gIntroSunnyBeachHardMove1CenterZ[4] = { -2351.8105f, -2351.8105f, -2351.8105f, -2351.8105f };
s32 gIntroSunnyBeachHardMove1CenterFrames[1] = { 60 };
f32 gIntroSunnyBeachHardMove1UpX[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gIntroSunnyBeachHardMove1UpY[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 gIntroSunnyBeachHardMove1UpZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gIntroSunnyBeachHardMove1UpFrames[1] = { 60 };
f32 gIntroSunnyBeachHardMove1Fov[4] = { 90.00011f, 90.00011f, 90.00011f, 90.00011f };
s32 gIntroSunnyBeachHardMove1FovFrames[1] = { 60 };
struct Tracks3And1 gIntroSunnyBeachHardMove1Tracks = {
    {
        { 4, { gIntroSunnyBeachHardMove1Distance, gIntroSunnyBeachHardMove1Yaw, gIntroSunnyBeachHardMove1Pitch }, gIntroSunnyBeachHardMove1PolarFrames },
        { 4, { gIntroSunnyBeachHardMove1CenterX, gIntroSunnyBeachHardMove1CenterY, gIntroSunnyBeachHardMove1CenterZ }, gIntroSunnyBeachHardMove1CenterFrames },
        { 4, { gIntroSunnyBeachHardMove1UpX, gIntroSunnyBeachHardMove1UpY, gIntroSunnyBeachHardMove1UpZ }, gIntroSunnyBeachHardMove1UpFrames },
    },
    { 4, gIntroSunnyBeachHardMove1Fov, gIntroSunnyBeachHardMove1FovFrames },
};
f32 gIntroSunnyBeachHardMove2Distance[4] = { 174.59998f, 174.59998f, 174.59998f, 174.59998f };
f32 gIntroSunnyBeachHardMove2Yaw[4] = { -124.00018f, -124.00018f, -124.00018f, -124.00018f };
f32 gIntroSunnyBeachHardMove2Pitch[4] = { 5.000001f, 5.000001f, 5.000001f, 5.000001f };
s32 gIntroSunnyBeachHardMove2PolarFrames[1] = { 140 };
f32 gIntroSunnyBeachHardMove2CenterX[4] = { -2339.987f, -2339.987f, -1973.987f, -1973.987f };
f32 gIntroSunnyBeachHardMove2CenterY[4] = { 10.599945f, 10.599945f, 10.599945f, 10.599945f };
f32 gIntroSunnyBeachHardMove2CenterZ[4] = { 909.2981f, 909.2981f, 909.2981f, 909.2981f };
s32 gIntroSunnyBeachHardMove2CenterFrames[1] = { 140 };
struct Track3 gIntroSunnyBeachHardMove2Tracks[2] = {
    { 4, { gIntroSunnyBeachHardMove2Distance, gIntroSunnyBeachHardMove2Yaw, gIntroSunnyBeachHardMove2Pitch }, gIntroSunnyBeachHardMove2PolarFrames },
    { 4, { gIntroSunnyBeachHardMove2CenterX, gIntroSunnyBeachHardMove2CenterY, gIntroSunnyBeachHardMove2CenterZ }, gIntroSunnyBeachHardMove2CenterFrames },
};
f32 gIntroSunnyBeachHardMove3Distance[4] = { 555.0f, 555.0f, 555.0f, 555.0f };
f32 gIntroSunnyBeachHardMove3Yaw[4] = { 166.0f, 166.0f, 166.0f, 166.0f };
f32 gIntroSunnyBeachHardMove3Pitch[4] = { 13.0f, 13.0f, 13.0f, 13.0f };
s32 gIntroSunnyBeachHardMove3PolarFrames[1] = { 70 };
f32 gIntroSunnyBeachHardMove3CenterX[4] = { -1338.6985f, -1338.6985f, -1443.6985f, -1443.6985f };
f32 gIntroSunnyBeachHardMove3CenterY[4] = { 18.400024f, 18.400024f, 18.400024f, 18.400024f };
f32 gIntroSunnyBeachHardMove3CenterZ[4] = { 641.69934f, 641.69934f, 641.69934f, 641.69934f };
s32 gIntroSunnyBeachHardMove3CenterFrames[1] = { 70 };
f32 gIntroSunnyBeachHardMove3UpX[4] = { -0.4f, -0.4f, 0.2f, 0.2f };
f32 gIntroSunnyBeachHardMove3UpY[4] = { 0.9f, 0.9f, 1.0f, 1.0f };
f32 gIntroSunnyBeachHardMove3UpZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gIntroSunnyBeachHardMove3UpFrames[1] = { 70 };
struct Track3 gIntroSunnyBeachHardMove3Tracks[3] = {
    { 4, { gIntroSunnyBeachHardMove3Distance, gIntroSunnyBeachHardMove3Yaw, gIntroSunnyBeachHardMove3Pitch }, gIntroSunnyBeachHardMove3PolarFrames },
    { 4, { gIntroSunnyBeachHardMove3CenterX, gIntroSunnyBeachHardMove3CenterY, gIntroSunnyBeachHardMove3CenterZ }, gIntroSunnyBeachHardMove3CenterFrames },
    { 4, { gIntroSunnyBeachHardMove3UpX, gIntroSunnyBeachHardMove3UpY, gIntroSunnyBeachHardMove3UpZ }, gIntroSunnyBeachHardMove3UpFrames },
};
struct CameraStep gIntroSunnyBeachHardScript[10] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 4 },
    { 60, Camera_CmdPolarCenterUpFov, &gIntroSunnyBeachHardMove1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 140, Camera_CmdPolarCenter, gIntroSunnyBeachHardMove2Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 70, Camera_CmdPolarCenterUp, gIntroSunnyBeachHardMove3Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gIntroSunnyBeachExpertDistance[7] = { 130.0f, 130.0f, 130.0f, 130.0f, 130.0f, 130.0f, 130.0f };
f32 gIntroSunnyBeachExpertYaw[7] = { -509.69983f, -509.69983f, -509.69983f, -495.6006f, -548.0f, -548.0f, -548.0f };
f32 gIntroSunnyBeachExpertPitch[7] = { 74.40003f, 74.40003f, 74.40003f, 37.000126f, 23.0f, 23.0f, 23.0f };
s32 gIntroSunnyBeachExpertPolarFrames[4] = { 60, 70, 70, 70 };
f32 gIntroSunnyBeachExpertCenterX[7] = { -2063.551f, -2063.551f, -2063.551f, -2063.551f, -1575.551f, -1575.551f, -1575.551f };
f32 gIntroSunnyBeachExpertCenterY[7] = { 94.90005f, 94.90005f, 94.90005f, 94.90005f, 7.900047f, 7.900047f, 7.900047f };
f32 gIntroSunnyBeachExpertCenterZ[7] = { 721.4923f, 721.4923f, 721.4923f, 721.4923f, 721.4923f, 721.4923f, 721.4923f };
s32 gIntroSunnyBeachExpertCenterFrames[4] = { 60, 70, 70, 70 };
f32 gIntroSunnyBeachExpertUpX[4] = { 0.5f, 0.5f, 0.0f, 0.0f };
f32 gIntroSunnyBeachExpertUpY[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 gIntroSunnyBeachExpertUpZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gIntroSunnyBeachExpertUpFrames[1] = { 270 };
f32 gIntroSunnyBeachExpertFov[4] = { 60.0f, 90.0f, 90.0f, 90.0f };
s32 gIntroSunnyBeachExpertFovFrames[1] = { 270 };
struct Tracks3And1 gIntroSunnyBeachExpertTracks = {
    {
        { 7, { gIntroSunnyBeachExpertDistance, gIntroSunnyBeachExpertYaw, gIntroSunnyBeachExpertPitch }, gIntroSunnyBeachExpertPolarFrames },
        { 7, { gIntroSunnyBeachExpertCenterX, gIntroSunnyBeachExpertCenterY, gIntroSunnyBeachExpertCenterZ }, gIntroSunnyBeachExpertCenterFrames },
        { 4, { gIntroSunnyBeachExpertUpX, gIntroSunnyBeachExpertUpY, gIntroSunnyBeachExpertUpZ }, gIntroSunnyBeachExpertUpFrames },
    },
    { 4, gIntroSunnyBeachExpertFov, gIntroSunnyBeachExpertFovFrames },
};
struct CameraStep gIntroSunnyBeachExpertScript[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartLookAround, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 4 },
    { 270, Camera_CmdPolarCenterUpFov, &gIntroSunnyBeachExpertTracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gFinish1Move1CenterDistance[6] = { 45.0f, 45.0f, 30.0f, 30.0f, 30.0f, 30.0f };
f32 gFinish1Move1CenterYaw[6] = { -11.0f, -11.0f, -11.2f, -11.2f, -11.2f, -11.2f };
f32 gFinish1Move1CenterPitch[6] = { 110.0f, 110.0f, 110.1f, 110.1f, 110.1f, 110.1f };
s32 gFinish1Move1CenterFrames[3] = { 15, 10, 50 };
f32 gFinish1Move1Distance[6] = { 37.0f, 37.0f, 37.0f, 53.0f, 53.0f, 53.0f };
f32 gFinish1Move1Yaw[6] = { -10.0f, -10.0f, -10.0f, -10.0f, -10.0f, -10.0f };
f32 gFinish1Move1Pitch[6] = { -2.0f, -2.0f, -2.0f, -2.0f, -2.0f, -2.0f };
s32 gFinish1Move1PolarFrames[3] = { 15, 10, 50 };
f32 gFinish1Move1UpX[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish1Move1UpY[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 gFinish1Move1UpZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gFinish1Move1UpFrames[1] = { 75 };
f32 gFinish1Move1Fov[4] = { 100.0f, 100.0f, 12.0f, 12.0f };
s32 gFinish1Move1FovFrames[1] = { 75 };
struct Tracks3And1 gFinish1Move1Tracks = {
    {
        { 6, { gFinish1Move1CenterDistance, gFinish1Move1CenterYaw, gFinish1Move1CenterPitch }, gFinish1Move1CenterFrames },
        { 6, { gFinish1Move1Distance, gFinish1Move1Yaw, gFinish1Move1Pitch }, gFinish1Move1PolarFrames },
        { 4, { gFinish1Move1UpX, gFinish1Move1UpY, gFinish1Move1UpZ }, gFinish1Move1UpFrames },
    },
    { 4, gFinish1Move1Fov, gFinish1Move1FovFrames },
};
f32 gFinish1Move2TargetDistance[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gFinish1Move2TargetYaw[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gFinish1Move2TargetPitch[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
s32 gFinish1Move2TargetFrames[1] = { 355 };
f32 gFinish1Move2Distance[11] = {
    182.0f, 182.0f, 88.0f, 88.0f, 88.0f, 88.0f, 88.0f, 88.0f,
    88.0f, 88.0f, 88.0f,
};
f32 gFinish1Move2Yaw[11] = {
    203.0f, 203.0f, 203.0f, 270.0f, 270.0f, 270.0f, 270.0f, 270.0f,
    210.0f, 210.0f, 210.0f,
};
f32 gFinish1Move2Pitch[11] = {
    20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 15.0f, 15.0f, 15.0f,
    15.0f, 15.0f, 15.0f,
};
s32 gFinish1Move2PolarFrames[8] = { 20, 20, 20, 50, 45, 30, 30, 140 };
f32 gFinish1Move2Fov[4] = { 60.0f, 60.0f, 60.0f, 60.0f };
s32 gFinish1Move2FovFrames[1] = { 355 };
struct Tracks2And1 gFinish1Move2Tracks = {
    {
        { 4, { gFinish1Move2TargetDistance, gFinish1Move2TargetYaw, gFinish1Move2TargetPitch }, gFinish1Move2TargetFrames },
        { 11, { gFinish1Move2Distance, gFinish1Move2Yaw, gFinish1Move2Pitch }, gFinish1Move2PolarFrames },
    },
    { 4, gFinish1Move2Fov, gFinish1Move2FovFrames },
};
/* gesture 1, a win: arms up */
struct CameraStep gFinish1Script[9] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartOrbit, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 4 },
    { 75, Camera_CmdOrbitSubjectUpFov, &gFinish1Move1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartFollow, &gCameraFollowDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 355, Camera_CmdFollowSubjectFov, &gFinish1Move2Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gFinish2CenterDistance[11] = {
    8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f,
    8.0f, 8.0f, 8.0f,
};
f32 gFinish2CenterYaw[11] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f,
};
f32 gFinish2CenterPitch[11] = {
    90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f,
    90.0f, 90.0f, 90.0f,
};
s32 gFinish2CenterFrames[8] = { 25, 25, 25, 25, 100, 30, 30, 140 };
f32 gFinish2Distance[11] = {
    144.0f, 144.0f, 73.0f, 73.0f, 98.0f, 98.0f, 98.0f, 98.0f,
    98.0f, 98.0f, 98.0f,
};
f32 gFinish2Yaw[11] = {
    15.0f, 15.0f, 15.0f, -90.0f, -180.0f, -270.0f, -270.0f, -270.0f,
    -334.0f, -334.0f, -334.0f,
};
f32 gFinish2Pitch[11] = {
    14.0f, 14.0f, 14.0f, 14.0f, 14.0f, 14.0f, 14.0f, 14.0f,
    14.0f, 14.0f, 14.0f,
};
s32 gFinish2PolarFrames[8] = { 25, 25, 25, 25, 100, 30, 30, 140 };
f32 gFinish2Fov[4] = { 90.0f, 60.0f, 60.0f, 60.0f };
s32 gFinish2FovFrames[1] = { 400 };
struct Tracks2And1 gFinish2Tracks = {
    {
        { 11, { gFinish2CenterDistance, gFinish2CenterYaw, gFinish2CenterPitch }, gFinish2CenterFrames },
        { 11, { gFinish2Distance, gFinish2Yaw, gFinish2Pitch }, gFinish2PolarFrames },
    },
    { 4, gFinish2Fov, gFinish2FovFrames },
};
/* gesture 2, second place: raises a hand, comes forward */
struct CameraStep gFinish2Script[5] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartOrbit, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 400, Camera_CmdOrbitSubjectFov, &gFinish2Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gFinish3TargetDistance[9] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f,
};
f32 gFinish3TargetYaw[9] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f,
};
f32 gFinish3TargetPitch[9] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f,
};
s32 gFinish3TargetFrames[6] = { 20, 20, 20, 140, 60, 140 };
f32 gFinish3Distance[9] = {
    90.0f, 73.0f, 94.0f, 123.0f, 123.0f, 123.0f, 123.0f, 123.0f,
    123.0f,
};
f32 gFinish3Yaw[9] = {
    0.0f, 0.0f, 90.0f, 156.0f, 156.0f, 156.0f, 216.0f, 216.0f,
    216.0f,
};
f32 gFinish3Pitch[9] = {
    23.0f, 23.0f, 25.0f, 25.0f, 25.0f, 25.0f, 25.0f, 25.0f,
    25.0f,
};
s32 gFinish3PolarFrames[6] = { 20, 20, 20, 140, 60, 140 };
f32 gFinish3Fov[5] = { 90.0f, 60.0f, 60.0f, 60.0f, 60.0f };
s32 gFinish3FovFrames[2] = { 40, 360 };
struct Tracks2And1 gFinish3Tracks = {
    {
        { 9, { gFinish3TargetDistance, gFinish3TargetYaw, gFinish3TargetPitch }, gFinish3TargetFrames },
        { 9, { gFinish3Distance, gFinish3Yaw, gFinish3Pitch }, gFinish3PolarFrames },
    },
    { 5, gFinish3Fov, gFinish3FovFrames },
};
/* gesture 3, third place, a tie, or a race without rivals: straightens up */
struct CameraStep gFinish3Script[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 400, Camera_CmdFollowSubjectFov, &gFinish3Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gFinish4TargetDistance[9] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f,
};
f32 gFinish4TargetYaw[9] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f,
};
f32 gFinish4TargetPitch[9] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f,
};
s32 gFinish4TargetFrames[6] = { 30, 30, 20, 120, 60, 140 };
f32 gFinish4Distance[9] = {
    90.0f, 73.0f, 94.0f, 94.0f, 94.0f, 94.0f, 94.0f, 94.0f,
    94.0f,
};
f32 gFinish4Yaw[9] = {
    0.0f, 0.0f, -90.0f, -100.0f, -100.0f, -100.0f, -157.0f, -157.0f,
    -157.0f,
};
f32 gFinish4Pitch[9] = {
    23.0f, 23.0f, 27.0f, 27.0f, 27.0f, 27.0f, 27.0f, 27.0f,
    27.0f,
};
s32 gFinish4PolarFrames[6] = { 30, 30, 20, 120, 60, 140 };
f32 gFinish4Fov[5] = { 90.0f, 60.0f, 60.0f, 60.0f, 60.0f };
s32 gFinish4FovFrames[2] = { 40, 360 };
struct Tracks2And1 gFinish4Tracks = {
    {
        { 9, { gFinish4TargetDistance, gFinish4TargetYaw, gFinish4TargetPitch }, gFinish4TargetFrames },
        { 9, { gFinish4Distance, gFinish4Yaw, gFinish4Pitch }, gFinish4PolarFrames },
    },
    { 5, gFinish4Fov, gFinish4FovFrames },
};
/* gesture 4, a defeat: sits down with the head low */
struct CameraStep gFinish4Script[4] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 400, Camera_CmdFollowSubjectFov, &gFinish4Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gFinish5Move1TargetDistance[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish5Move1TargetYaw[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish5Move1TargetPitch[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gFinish5Move1TargetFrames[1] = { 38 };
f32 gFinish5Move1Distance[4] = { 90.0f, 90.0f, 90.0f, 90.0f };
f32 gFinish5Move1Yaw[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish5Move1Pitch[4] = { 23.0f, 23.0f, 23.0f, 23.0f };
s32 gFinish5Move1PolarFrames[1] = { 38 };
f32 gFinish5Move1Fov[4] = { 90.0f, 90.0f, 90.0f, 90.0f };
s32 gFinish5Move1FovFrames[1] = { 38 };
struct Tracks2And1 gFinish5Move1Tracks = {
    {
        { 4, { gFinish5Move1TargetDistance, gFinish5Move1TargetYaw, gFinish5Move1TargetPitch }, gFinish5Move1TargetFrames },
        { 4, { gFinish5Move1Distance, gFinish5Move1Yaw, gFinish5Move1Pitch }, gFinish5Move1PolarFrames },
    },
    { 4, gFinish5Move1Fov, gFinish5Move1FovFrames },
};
f32 gFinish5Move2TargetDistance[4] = { 5.0f, 5.0f, 5.0f, 5.0f };
f32 gFinish5Move2TargetYaw[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish5Move2TargetPitch[4] = { -90.0f, -90.0f, -90.0f, -90.0f };
s32 gFinish5Move2TargetFrames[1] = { 162 };
f32 gFinish5Move2Distance[4] = { 97.0f, 97.0f, 97.0f, 97.0f };
f32 gFinish5Move2Yaw[4] = { 197.0f, 197.0f, 197.0f, 197.0f };
f32 gFinish5Move2Pitch[4] = { 21.0f, 21.0f, 21.0f, 21.0f };
s32 gFinish5Move2PolarFrames[1] = { 162 };
struct Track3 gFinish5Move2Tracks[2] = {
    { 4, { gFinish5Move2TargetDistance, gFinish5Move2TargetYaw, gFinish5Move2TargetPitch }, gFinish5Move2TargetFrames },
    { 4, { gFinish5Move2Distance, gFinish5Move2Yaw, gFinish5Move2Pitch }, gFinish5Move2PolarFrames },
};
f32 gFinish5Move3TargetDistance[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish5Move3TargetYaw[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish5Move3TargetPitch[6] = { -90.0f, -90.0f, -90.0f, -90.0f, -90.0f, -90.0f };
s32 gFinish5Move3TargetFrames[3] = { 40, 60, 100 };
f32 gFinish5Move3Distance[6] = { 116.0f, 116.0f, 116.0f, 116.0f, 116.0f, 116.0f };
f32 gFinish5Move3Yaw[6] = { 270.0f, 270.0f, 270.0f, 210.0f, 210.0f, 210.0f };
f32 gFinish5Move3Pitch[6] = { 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f };
s32 gFinish5Move3PolarFrames[3] = { 40, 60, 100 };
struct Track3 gFinish5Move3Tracks[2] = {
    { 6, { gFinish5Move3TargetDistance, gFinish5Move3TargetYaw, gFinish5Move3TargetPitch }, gFinish5Move3TargetFrames },
    { 6, { gFinish5Move3Distance, gFinish5Move3Yaw, gFinish5Move3Pitch }, gFinish5Move3PolarFrames },
};
/* gesture 5, retired or out: falls backwards into the water and climbs back */
struct CameraStep gFinish5Script[12] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 38, Camera_CmdFollowSubjectFov, &gFinish5Move1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartFollow, &gCameraFollowDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 162, Camera_CmdFollowSubject, gFinish5Move2Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartFollow, &gCameraFollowDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 2 },
    { 200, Camera_CmdFollowSubject, gFinish5Move3Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};

f32 gFinish6Move1TargetDistance[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish6Move1TargetYaw[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish6Move1TargetPitch[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gFinish6Move1TargetFrames[1] = { 18 };
f32 gFinish6Move1Distance[4] = { 90.0f, 90.0f, 90.0f, 90.0f };
f32 gFinish6Move1Yaw[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFinish6Move1Pitch[4] = { 23.0f, 23.0f, 23.0f, 23.0f };
s32 gFinish6Move1PolarFrames[1] = { 18 };
f32 gFinish6Move1Fov[4] = { 90.0f, 90.0f, 90.0f, 90.0f };
s32 gFinish6Move1FovFrames[1] = { 18 };
struct Tracks2And1 gFinish6Move1Tracks = {
    {
        { 4, { gFinish6Move1TargetDistance, gFinish6Move1TargetYaw, gFinish6Move1TargetPitch }, gFinish6Move1TargetFrames },
        { 4, { gFinish6Move1Distance, gFinish6Move1Yaw, gFinish6Move1Pitch }, gFinish6Move1PolarFrames },
    },
    { 4, gFinish6Move1Fov, gFinish6Move1FovFrames },
};
f32 gFinish6Move2CenterDistance[6] = { 30.0f, 30.0f, 30.0f, 30.0f, 30.0f, 30.0f };
f32 gFinish6Move2CenterYaw[6] = { -11.2f, -11.3f, -11.2f, -11.2f, -11.2f, -11.2f };
f32 gFinish6Move2CenterPitch[6] = { 110.1f, 110.0f, 110.1f, 110.1f, 110.1f, 110.1f };
s32 gFinish6Move2CenterFrames[3] = { 5, 10, 15 };
f32 gFinish6Move2Distance[6] = { 25.0f, 25.0f, 25.0f, 75.0f, 75.0f, 75.0f };
f32 gFinish6Move2Yaw[6] = { -2.0f, -2.0f, -2.0f, -2.0f, -2.0f, -2.0f };
f32 gFinish6Move2Pitch[6] = { -2.0f, -2.0f, -2.0f, -2.0f, -2.0f, -2.0f };
s32 gFinish6Move2PolarFrames[3] = { 6, 10, 15 };
f32 gFinish6Move2Fov[4] = { 80.0f, 80.0f, 60.0f, 60.0f };
s32 gFinish6Move2FovFrames[1] = { 30 };
struct Tracks2And1 gFinish6Move2Tracks = {
    {
        { 6, { gFinish6Move2CenterDistance, gFinish6Move2CenterYaw, gFinish6Move2CenterPitch }, gFinish6Move2CenterFrames },
        { 6, { gFinish6Move2Distance, gFinish6Move2Yaw, gFinish6Move2Pitch }, gFinish6Move2PolarFrames },
    },
    { 4, gFinish6Move2Fov, gFinish6Move2FovFrames },
};
f32 gFinish6Move3TargetDistance[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gFinish6Move3TargetYaw[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
f32 gFinish6Move3TargetPitch[4] = { 10.0f, 10.0f, 10.0f, 10.0f };
s32 gFinish6Move3TargetFrames[1] = { 152 };
f32 gFinish6Move3Distance[7] = { 182.0f, 182.0f, 88.0f, 88.0f, 88.0f, 88.0f, 88.0f };
f32 gFinish6Move3Yaw[7] = { 203.0f, 203.0f, 203.0f, 270.0f, 270.0f, 270.0f, 270.0f };
f32 gFinish6Move3Pitch[7] = { 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f };
s32 gFinish6Move3PolarFrames[4] = { 20, 20, 20, 92 };
f32 gFinish6Move3Fov[4] = { 60.0f, 60.0f, 60.0f, 60.0f };
s32 gFinish6Move3FovFrames[1] = { 252 };
struct Tracks2And1 gFinish6Move3Tracks = {
    {
        { 4, { gFinish6Move3TargetDistance, gFinish6Move3TargetYaw, gFinish6Move3TargetPitch }, gFinish6Move3TargetFrames },
        { 7, { gFinish6Move3Distance, gFinish6Move3Yaw, gFinish6Move3Pitch }, gFinish6Move3PolarFrames },
    },
    { 4, gFinish6Move3Fov, gFinish6Move3FovFrames },
};
/* gesture 6: leans over the handlebar */
struct CameraStep gFinish6Script[12] = {
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 18, Camera_CmdFollowSubjectFov, &gFinish6Move1Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartOrbit, &gCameraOrbitDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 30, Camera_CmdOrbitSubjectFov, &gFinish6Move2Tracks },
    { CAMERA_STEP_AT_ONCE, Camera_CmdStartFollow, &gCameraFollowDefaults },
    { CAMERA_STEP_AT_ONCE, Camera_CmdLowerSubject, NULL },
    { CAMERA_STEP_AT_ONCE, Camera_CmdResetTracks, (void *) 3 },
    { 152, Camera_CmdFollowSubjectFov, &gFinish6Move3Tracks },
    { CAMERA_STEP_STAY, NULL, NULL },
};
