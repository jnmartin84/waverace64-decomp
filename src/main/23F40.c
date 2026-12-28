#include "common.h"

/*
 * The turning model of a course as the round intro (ovl_1BC890) and the course select (ovl_1BE0B0) show it: a record for each
 * course, two functions that copy a record and a triple of factors, and the function that sets up the
 * view from the copies.
 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct MtxF {
    /* 0x00 */ f32 m[4][4];
} MtxF; /* size = 0x40 */

typedef struct CourseModelView {
    /* 0x00 */ f32 scale; /* scale of the model */
    /* 0x04 */ f32 fov; /* vertical angle of view in degrees */
    /* 0x08 */ Vec3f at; /* the point looked at */
    /* 0x14 */ f32 distance; /* distance of the eye from it */
    /* 0x18 */ f32 yaw; /* direction of the eye in degrees */
    /* 0x1C */ f32 yawSpeed; /* added to the direction in each frame */
    /* 0x20 */ f32 elevation; /* elevation of the eye in degrees */
    /* 0x24 */ f32 unk24; /* no code reads it */
    /* 0x28 */ Lights1 lights;
} CourseModelView; /* size = 0x40 */

/* factors a menu applies to three fields of a record */
typedef struct CourseModelFactors {
    /* 0x0 */ f32 scale;
    /* 0x4 */ f32 distance;
    /* 0x8 */ f32 yawSpeed;
} CourseModelFactors; /* size = 0xC */

extern f32 gSinTable[];

/* .data, 0x800D4AF0-0x800D4AFF: near and far plane of the view */
f32 gCourseModelNear = 64.0f;
f32 gCourseModelFar = 8192.0f;

/* .bss, 0x80198300-0x8019835F */
s32 D_80198300[4]; /* no code refers to it */
CourseModelView gCourseModelView; /* the copy Gfx_CopyCourseModelView makes for the menus */
CourseModelFactors gCourseModelFactors; /* the copy Gfx_CopyCourseModelFactors makes for them */

/* .rodata, 0x800E9870-0x800E9B27: the nine courses, reached through gCourseModelViews (main/4C750) */
const CourseModelView gModelViewDolphinPark = {
    1.0f, 65.0f, { 0.0f, -100.0f, 0.0f }, 1400.0f, 220.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(20, 20, 20, 255, 255, 255, 50, 60, 20),
};
const CourseModelView gModelViewSunnyBeach = {
    1.0f, 65.0f, { -20.0f, -100.0f, 0.0f }, 2000.0f, 140.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(20, 20, 20, 255, 255, 255, 50, 60, 20),
};
const CourseModelView gModelViewSunsetBay = {
    1.0f, 61.0f, { -20.0f, -90.0f, 40.0f }, 1600.0f, 220.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(20, 20, 20, 255, 255, 255, 50, 60, 20),
};
const CourseModelView gModelViewMarineFortress = {
    1.0f, 65.0f, { 0.0f, -120.0f, -90.0f }, 1700.0f, 228.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(20, 20, 20, 255, 255, 255, 50, 60, 20),
};
const CourseModelView gModelViewDrakeLake = {
    1.0f, 65.0f, { 0.0f, -100.0f, 60.0f }, 1850.0f, 45.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(20, 20, 20, 255, 255, 255, 50, 60, 20),
};
const CourseModelView gModelViewPortBlue = {
    1.0f, 65.0f, { 0.0f, -120.0f, 120.0f }, 2050.0f, 144.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(50, 50, 50, 255, 255, 255, 30, 30, 60),
};
const CourseModelView gModelViewTwilightCity = {
    1.0f, 65.0f, { 0.0f, -150.0f, 0.0f }, 2200.0f, 236.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(50, 50, 50, 255, 255, 255, 50, 50, 80),
};
const CourseModelView gModelViewSouthernIsland = {
    1.0f, 65.0f, { 0.0f, -130.0f, 0.0f }, 1950.0f, 46.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(40, 40, 40, 255, 255, 255, 50, 60, 20),
};
const CourseModelView gModelViewGlacierCoast = {
    1.0f, 65.0f, { 0.0f, -110.0f, 90.0f }, 1800.0f, 135.0f, -1.0f, 45.0f, 0.0f,
    gdSPDefLights1(50, 50, 80, 255, 255, 255, 50, 50, 0),
};

/* for the round intro, whatever the course */
const CourseModelFactors gModelFactorsRoundIntro = { 1.0f, 1.0f, 1.0f };

/* for the course select, one for each course, reached through gCourseSelectModelFactors */
const CourseModelFactors gModelFactorsDolphinPark = { 1.0f, 1.45f, 1.0f };
const CourseModelFactors gModelFactorsSunnyBeach = { 1.0f, 1.14f, 1.0f };
const CourseModelFactors gModelFactorsSunsetBay = { 1.0f, 1.2f, 1.0f };
const CourseModelFactors gModelFactorsMarineFortress = { 1.0f, 1.23f, 1.0f };
const CourseModelFactors gModelFactorsDrakeLake = { 1.0f, 1.3f, 1.0f };
const CourseModelFactors gModelFactorsPortBlue = { 1.0f, 1.25f, 1.0f };
const CourseModelFactors gModelFactorsTwilightCity = { 1.0f, 1.2f, 1.0f };
const CourseModelFactors gModelFactorsSouthernIsland = { 1.0f, 1.32f, 1.0f };
const CourseModelFactors gModelFactorsGlacierCoast = { 1.0f, 1.3f, 1.0f };

/* copy the record of a course */
void Gfx_CopyCourseModelView(CourseModelView *dst, CourseModelView *src) {
    *dst = *src;
}

/* copy the factors of a menu */
void Gfx_CopyCourseModelFactors(CourseModelFactors *dst, CourseModelFactors *src) {
    *dst = *src;
}

/* make the matrices and lights for the model of a course, and turn it by one step */
void Gfx_SetupCourseModelView(Mtx *modelMtx, Lights1 *lights, Mtx *projectionMtx, u16 *perspNorm, CourseModelView *view, CourseModelFactors *factors) {
    f32 eye[3];
    f32 value;
    MtxF viewMtx;
    MtxF scaleMtx;
    MtxF outMtx;

    value = view->distance * factors->distance;
    eye[0] = value * gSinTable[((s32) (view->elevation * 4096.0f / 360.0f) + 0x400) & 0xFFF] * gSinTable[((s32) (view->yaw * 4096.0f / 360.0f) + 0x400) & 0xFFF] + view->at.x;
    eye[1] = value * gSinTable[(s32) (view->elevation * 4096.0f / 360.0f) & 0xFFF] + view->at.y;
    eye[2] = value * gSinTable[((s32) (view->elevation * 4096.0f / 360.0f) + 0x400) & 0xFFF] * gSinTable[(s32) (view->yaw * 4096.0f / 360.0f) & 0xFFF] + view->at.z;
    value = view->yaw + view->yawSpeed * factors->yawSpeed;
    view->yaw = value + ((value > 360.0f) ? -360.0f : 0.0f) + ((value < 0.0f) ? 360.0f : 0.0f);
    Mtx_LookAt(modelMtx, &viewMtx, eye[0], eye[1], eye[2], view->at.x, view->at.y, view->at.z, 0.0f, 1.0f, 0.0f);
    value = view->scale * factors->scale;
    Math_MtxFScale((struct S_B66E0_0 *) &scaleMtx, value, value, value);
    Mtx_Multiply(&viewMtx, &scaleMtx, &outMtx);
    Mtx_ToFixed(&outMtx, modelMtx);
    *lights = view->lights;
    Mtx_Perspective(projectionMtx, perspNorm, view->fov, 1.0f, gCourseModelNear, gCourseModelFar, 0.0f, 0.0f);
}
