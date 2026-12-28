#include "common.h"

/*
 * Draws a watercraft without its rider, for the menus and the ceremony.
 */

#define MTX_HI(a, b) (((s32) (a) & 0xFFFF0000) | ((u32) (s32) (b) >> 16))
#define MTX_LO(a, b) (((s32) (a) << 16) | ((s32) (b) & 0xFFFF))
#define MTX_HI0(a) ((s32) (a) & 0xFFFF0000)
#define MTX_LO0(a) ((s32) (a) << 16)

/* a key of an animation, 127 standing for 1.0; ovl_A95D0/CAE70 has the animations */
struct FrameKey {
    /* 0x0 */ s16 posX;
    /* 0x2 */ s16 posY;
    /* 0x4 */ s16 posZ;
    /* 0x6 */ s8 forwardX;
    /* 0x7 */ s8 forwardY;
    /* 0x8 */ s8 forwardZ;
    /* 0x9 */ s8 upX;
    /* 0xA */ s8 upY;
    /* 0xB */ s8 upZ;
}; /* size = 0xC */

struct AnimHeader {
    /* 0x00 */ s32 count;
    /* 0x04 */ struct FrameKey *keys;
    /* 0x08 */ char pad8[0x3C];
    /* 0x44 */ s16 *handlebar;
    /* 0x48 */ s16 *steering;
    /* 0x4C */ s16 *hull;
};

struct RiderModel {
    /* 0x00 */ Gfx *hull;
    /* 0x04 */ Gfx *steering;
    /* 0x08 */ Gfx *handlebar;
    /* 0x0C */ char padC[0x38];
}; /* size = 0x44 */

extern s32 gScreen;
extern Gfx *gCeremonyHeadLists[];
extern struct AnimHeader *gRiderAnims[];
extern struct RiderModel gRiderModels[];
s32 gModelAnimFrame = 0; /* .data: the frame of the animation; it is set to 0 but never counted up */
void Model_MakePoseMatrix(Mtx *mtx, f32 forwardX, f32 forwardY, f32 forwardZ, f32 upX, f32 upY, f32 upZ, f32 posX, f32 posY, f32 posZ, f32 scale);
Gfx *Model_DrawWatercraft(Gfx *gfx, s32 rider, s32 animIndex, s32 unused, Mtx *mtx);

/* Builds a matrix from a position, a forward and an up vector of length 127 and a scale. The up vector is
 * made square to the forward one. If the two are parallel only the row of the forward vector is written. */
void Model_MakePoseMatrix(Mtx *mtx, f32 forwardX, f32 forwardY, f32 forwardZ, f32 upX, f32 upY, f32 upZ, f32 posX, f32 posY, f32 posZ, f32 scale) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;
    s32 i0;
    s32 i1;
    s32 i2;

    forwardX = forwardX / 127.0;
    forwardY = forwardY / 127.0;
    forwardZ = forwardZ / 127.0;
    upX = upX / 127.0;
    upY = upY / 127.0;
    upZ = upZ / 127.0;
    len = scale * 65536.0f;
    i0 = forwardX * len;
    i1 = forwardY * len;
    i2 = forwardZ * len;
    mtx->m[1][0] = MTX_HI(i0, i1);
    mtx->m[1][1] = MTX_HI0(i2);
    mtx->m[3][0] = MTX_LO(i0, i1);
    mtx->m[3][1] = MTX_LO0(i2);
    x = upY * forwardZ - upZ * forwardY;
    y = upZ * forwardX - upX * forwardZ;
    z = upX * forwardY - upY * forwardX;
    len = x * x + y * y + z * z;
    if (len != 0.0) {
        len = (scale * 65536.0f) / sqrtf(len);
        i0 = x * len;
        i1 = y * len;
        i2 = z * len;
        mtx->m[0][0] = MTX_HI(i0, i1);
        mtx->m[0][1] = MTX_HI0(i2);
        mtx->m[2][0] = MTX_LO(i0, i1);
        mtx->m[2][1] = MTX_LO0(i2);
        upX = forwardY * z - forwardZ * y;
        upY = forwardZ * x - forwardX * z;
        upZ = forwardX * y - forwardY * x;
        len = 1.0 / sqrtf(upX * upX + upY * upY + upZ * upZ);
        upX *= len;
        upY *= len;
        upZ *= len;
        len = scale * 65536.0f;
        i0 = upX * len;
        i1 = upY * len;
        i2 = upZ * len;
        mtx->m[0][2] = MTX_HI(i0, i1);
        mtx->m[0][3] = MTX_HI0(i2);
        mtx->m[2][2] = MTX_LO(i0, i1);
        mtx->m[2][3] = MTX_LO0(i2);
        i0 = 65536.0f * posX;
        i1 = 65536.0f * posY;
        i2 = 65536.0f * posZ;
        mtx->m[1][2] = MTX_HI(i0, i1);
        mtx->m[1][3] = MTX_HI0(i2) | 1;
        mtx->m[3][2] = MTX_LO(i0, i1);
        mtx->m[3][3] = MTX_LO0(i2);
    }
}

/* Draws the handlebar, the steering column and the hull of a rider's craft in the pose of an animation.
 * mtx has room for three matrices. In the ceremony the handlebar comes from gCeremonyHeadLists. */
Gfx *Model_DrawWatercraft(Gfx *gfx, s32 rider, s32 animIndex, s32 unused, Mtx *mtx) {
    struct AnimHeader *anim;
    s32 key;
    static s32 sPrev;

    if (animIndex != sPrev) {
        gModelAnimFrame = 0;
    }
    anim = gRiderAnims[sPrev = animIndex];
    key = anim->handlebar[gModelAnimFrame];
    Model_MakePoseMatrix(mtx, anim->keys[key].forwardX, anim->keys[key].forwardY, anim->keys[key].forwardZ, anim->keys[key].upX, anim->keys[key].upY, anim->keys[key].upZ, anim->keys[key].posX, anim->keys[key].posY, anim->keys[key].posZ, 1.0f);
    gSPMatrix(gfx++, (u32) mtx & 0x1FFFFFFF, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    if (gScreen == 0x15) {
        gSPDisplayList(gfx++, gCeremonyHeadLists[rider]);
    } else {
        gSPDisplayList(gfx++, gRiderModels[rider].handlebar);
    }
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    key = anim->steering[gModelAnimFrame];
    Model_MakePoseMatrix(mtx + 1, anim->keys[key].forwardX, anim->keys[key].forwardY, anim->keys[key].forwardZ, anim->keys[key].upX, anim->keys[key].upY, anim->keys[key].upZ, anim->keys[key].posX, anim->keys[key].posY, anim->keys[key].posZ, 1.0f);
    gSPMatrix(gfx++, (u32) (mtx + 1) & 0x1FFFFFFF, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(gfx++, gRiderModels[rider].steering);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    key = anim->hull[gModelAnimFrame];
    Model_MakePoseMatrix(mtx + 2, anim->keys[key].forwardX, anim->keys[key].forwardY, anim->keys[key].forwardZ, anim->keys[key].upX, anim->keys[key].upY, anim->keys[key].upZ, anim->keys[key].posX, anim->keys[key].posY, anim->keys[key].posZ, 1.0f);
    gSPMatrix(gfx++, (u32) (mtx + 2) & 0x1FFFFFFF, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(gfx++, gRiderModels[rider].hull);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    return gfx;
}
