#include "common.h"

typedef struct Mtx_s {
    /* 0x00 */ s16 i[4][4];
    /* 0x20 */ u16 f[4][4];
} Mtx_s;                                            /* size = 0x40 */

typedef struct PadState {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 pressed;
    /* 0x4 */ u16 released;
    /* 0x6 */ u16 lastButtons;
    /* 0x8 */ s8 stickX;
    /* 0x9 */ s8 stickY;
} PadState;                                         /* size = 0xA */

/* a light and the ambient light before it, with signed padding bytes */
typedef struct LightColors {
    /* 0x0 */ s8 color[3];
    /* 0x3 */ s8 pad3;
    /* 0x4 */ s8 colorCopy[3];
    /* 0x7 */ s8 pad7;
    /* 0x8 */ s8 direction[3];
    /* 0xB */ s8 padB;
} LightColors;

typedef struct LightSet {
    /* 0x00 */ s8 ambient[3];
    /* 0x03 */ s8 pad3;
    /* 0x04 */ s8 ambientCopy[3];
    /* 0x07 */ s8 pad7;
    /* 0x08 */ LightColors light;
} LightSet;                                         /* size = 0x14 */

s32 gRandomSeed = 1;                                /* set from the clock when the game starts */
extern OSMesgQueue gControllerQueue;

/* .bss, 0x801542E0-0x8015844F */
OSContStatus gControllerStatus[4];
OSContPad gControllers[4];
PadState gPads[4];
s32 gPadPorts[4];                                   /* the ports with a controller */
u8 gPadBits;                                        /* one bit for each such port */
s32 gPadCount;                                      /* number of them */
OSMesg gPadMesg;
f32 gSinTable[0x1000];                              /* sine */
u16 gReliefColors[125];                             /* used by Gfx_MakeRelief only */

void Mtx_Rotate(Mtx *dst, f32 mf[4][4], f32 angleX, f32 angleY, f32 angleZ);

#define SIN(x) gSinTable[(x) & 0xFFF]
#define COS(x) gSinTable[((x) + 0x400) & 0xFFF]
#define RAD_TO_INDEX(x) ((s32) ((x) * 4096.0f / 6.283186f + 0.5f))
#define DEG_TO_INDEX(x) ((s32) ((x) * 4096.0f / 360.0f))


/* the nearest whole number; a half goes away from zero */
s32 Math_Round(f32 value) {
    if (value < 0.0f) {
        return (s32) (value - 0.5f);
    }
    return (s32) (value + 0.5f);
}

/* fill the sine table from the power series; a full turn is 4096 steps */
void Math_InitSinTable(void) {
    s32 i;
    s32 k;
    f64 x;
    f64 x2;
    f64 term;
    f64 fact;

    for (i = 0; i < 0x1000; i++) {
        x = i * 6.283185307 / 4096;
        term = -x * x * x;
        x2 = -x * x;
        fact = 6;
        for (k = 2; k < 14; k++) {
            x += term / fact;
            term *= x2;
            fact *= k * ((k << 2) + 2);
        }
        gSinTable[i] = x;
    }
}

/* set the start of the random numbers */
void Math_Srand(s32 seed) {
    gRandomSeed = seed;
}

/* the next random number, 32 bits */
u32 Math_Rand(void) {
    return gRandomSeed = gRandomSeed * 0x41C64E6D + 0x3039;
}

/* a matrix of the graphics processor as floating point numbers */
void Mtx_ToFloat(Mtx *src, f32 dst[4][4]) {
    s32 i;
    s32 j;
    Mtx_s *mtx;

    mtx = (Mtx_s *) src;
    for (i = 3; i >= 0; i--) {
        for (j = 3; j >= 0; j--) {
            dst[i][j] = ((mtx->i[i][j] << 0x10) | mtx->f[i][j]) / 65536.0f;
        }
    }
}

/* a matrix in the format of the graphics processor, 16 bits before the point and 16 after it */
void Mtx_ToFixed(f32 src[4][4], Mtx *dst) {
    s32 i;
    s32 j;
    s32 value;
    Mtx_s *mtx;

    mtx = (Mtx_s *) dst;
    for (i = 3; i >= 0; i--) {
        for (j = 3; j >= 0; j--) {
            value = src[i][j] * 65536.0f;
            mtx->i[i][j] = value >> 0x10;
            mtx->f[i][j] = value & 0xFFFF;
        }
    }
}

/* the ambient colour of a light set, 0 to 255 */
void Gfx_SetAmbientColor(LightSet *lights, s32 r, s32 g, s32 b) {
    lights->ambient[0] = lights->ambientCopy[0] = r;
    lights->ambient[1] = lights->ambientCopy[1] = g;
    lights->ambient[2] = lights->ambientCopy[2] = b;
}

/* the colour of a light, 0 to 255 */
void Gfx_SetLightColor(LightColors *light, s32 r, s32 g, s32 b) {
    light->color[0] = light->colorCopy[0] = r;
    light->color[1] = light->colorCopy[1] = g;
    light->color[2] = light->colorCopy[2] = b;
}

/* the direction to a light, -128 to 127 */
void Gfx_SetLightDirection(LightColors *light, s32 x, s32 y, s32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}

/* fill a light set: ambient colour, colour of the light and direction to it */
void Gfx_SetLights(LightSet *lights, s32 ambientR, s32 ambientG, s32 ambientB, s32 r, s32 g, s32 b, s32 x, s32 y, s32 z) {
    lights->pad3 = lights->pad7 = lights->light.pad3 = lights->light.pad7 = lights->light.padB = 0;
    Gfx_SetAmbientColor(lights, ambientR, ambientG, ambientB);
    Gfx_SetLightColor(&lights->light, r, g, b);
    Gfx_SetLightDirection(&lights->light, x, y, z);
}

/* a colour from hue (0 to 0x5FF, 0x100 for each sixth of the circle), saturation and value (0 to 255) */
void Gfx_HsvToRgb(s32 hue, s32 saturation, s32 value, s32 *r, s32 *g, s32 *b) {
    s32 sector;
    s32 frac;
    s32 scale;
    s32 base;

    sector = hue >> 8;
    if (sector & 1) {
        frac = 0xFF - (hue & 0xFF);
    } else {
        frac = hue & 0xFF;
    }
    switch (sector) {
        case 0:
            *r = 0xFF;
            *g = frac;
            *b = 0;
            break;
        case 1:
            *r = frac;
            *g = 0xFF;
            *b = 0;
            break;
        case 2:
            *r = 0;
            *g = 0xFF;
            *b = frac;
            break;
        case 3:
            *r = 0;
            *g = frac;
            *b = 0xFF;
            break;
        case 4:
            *r = frac;
            *g = 0;
            *b = 0xFF;
            break;
        case 5:
            *r = 0xFF;
            *g = 0;
            *b = frac;
            break;
    }
    scale = saturation * value;
    base = value * 0xFE01 - scale * 0xFF;
    *r = (*r * scale + base) / 0xFE01;
    *g = (*g * scale + base) / 0xFE01;
    *b = (*b * scale + base) / 0xFE01;
}

/* A perspective projection and the number the graphics processor scales w by. fovY is the vertical angle of view in
   degrees; shiftX and shiftY move the middle of the picture, in units on the near plane. */
void Mtx_Perspective(Mtx *dst, u16 *perspNorm, f32 fovY, f32 aspect, f32 near, f32 far, f32 shiftX, f32 shiftY) {
    s32 angle;
    f32 size;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    s32 m20;
    s32 m21;
    s32 m00;
    s32 m11;
    s32 m22;
    s32 m32;

    angle = Math_Round(fovY / 720.0f * 4096.0f);
    size = SIN(angle) / COS(angle) * near;
    top = shiftY + size;
    bottom = shiftY - size;
    size *= aspect;
    right = shiftX + size;
    left = shiftX - size;
    size = 131072.0f * near;
    m00 = Math_Round(size / (right - left));
    dst->m[0][0] = m00 & 0xFFFF0000;
    dst->m[2][0] = m00 << 0x10;
    m11 = Math_Round(size / (top - bottom));
    dst->m[0][2] = (u32) m11 >> 0x10;
    dst->m[2][2] = m11 & 0xFFFF;
    m20 = Math_Round((right + left) * 65536.0f / (right - left));
    m21 = Math_Round((top + bottom) * 65536.0f / (top - bottom));
    dst->m[1][0] = (m20 & 0xFFFF0000) | ((u32) m21 >> 0x10);
    dst->m[3][0] = (m20 << 0x10) | (m21 & 0xFFFF);
    m22 = Math_Round((far + near) * 65536.0f / (near - far));
    dst->m[1][1] = (m22 & 0xFFFF0000) | 0xFFFF;
    dst->m[3][1] = m22 << 0x10;
    m32 = Math_Round(size * far / (near - far));
    dst->m[1][3] = m32 & 0xFFFF0000;
    dst->m[3][3] = m32 << 0x10;
    dst->m[0][1] = 0;
    dst->m[2][1] = 0;
    dst->m[0][3] = 0;
    dst->m[2][3] = 0;
    dst->m[1][2] = 0;
    dst->m[3][2] = 0;
    if (far + near > 2.0f) {
        if ((*perspNorm = 131072.0f / (far + near)) == 0) {
            *perspNorm = 1;
        }
    } else {
        *perspNorm = 0xFFFF;
    }
}

/* the view from an eye to a point; an up vector says where the top of the picture is */
void Mtx_LookAt(Mtx *dst, f32 mf[4][4], f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ, f32 upX, f32 upY, f32 upZ) {
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 trueUpX;
    f32 trueUpY;
    f32 trueUpZ;

    x = eyeX - atX;
    y = eyeY - atY;
    z = eyeZ - atZ;
    if (x * x + y * y + z * z <= 0.0f) {
        return;
    }
    scale = 1.0f / sqrtf(x * x + y * y + z * z);
    mf[3][2] = -eyeX * (mf[0][2] = x * scale) - eyeY * (mf[1][2] = y * scale) - (mf[2][2] = z * scale) * eyeZ;
    rightX = upY * z - upZ * y;
    rightY = upZ * x - upX * z;
    rightZ = upX * y - upY * x;
    if (rightX * rightX + rightY * rightY + rightZ * rightZ <= 0.0f) {
        return;
    }
    scale = 1.0f / sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    mf[3][0] = -eyeX * (mf[0][0] = rightX * scale) - eyeY * (mf[1][0] = rightY * scale) - (mf[2][0] = rightZ * scale) * eyeZ;
    trueUpX = y * rightZ - z * rightY;
    trueUpY = z * rightX - x * rightZ;
    trueUpZ = x * rightY - y * rightX;
    if (trueUpX * trueUpX + trueUpY * trueUpY + trueUpZ * trueUpZ <= 0.0f) {
        return;
    }
    scale = 1.0f / sqrtf(trueUpX * trueUpX + trueUpY * trueUpY + trueUpZ * trueUpZ);
    mf[3][1] = -eyeX * (mf[0][1] = trueUpX * scale) - eyeY * (mf[1][1] = trueUpY * scale) - (mf[2][1] = trueUpZ * scale) * eyeZ;
    mf[0][3] = mf[1][3] = mf[2][3] = 0;
    mf[3][3] = 1.0f;
    Mtx_ToFixed(mf, dst);
}

/* the matrix of an object at a place, with its z axis along the forward vector and its y axis near the up vector */
void Mtx_FromVectors(Mtx *dst, f32 mf[4][4], f32 forwardX, f32 forwardY, f32 forwardZ, f32 upX, f32 upY, f32 upZ, f32 posX, f32 posY, f32 posZ) {
    f32 lengthSq;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 trueUpX;
    f32 trueUpY;
    f32 trueUpZ;
    f32 scale;

    lengthSq = forwardX * forwardX + forwardY * forwardY + forwardZ * forwardZ;
    if (lengthSq == 0.0f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    mf[2][0] = scale * forwardX;
    mf[2][1] = scale * forwardY;
    mf[2][2] = scale * forwardZ;
    rightX = upY * forwardZ - upZ * forwardY;
    rightY = upZ * forwardX - upX * forwardZ;
    rightZ = upX * forwardY - upY * forwardX;
    lengthSq = rightX * rightX + rightY * rightY + rightZ * rightZ;
    if (lengthSq == 0.0f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    mf[0][0] = scale * rightX;
    mf[0][1] = scale * rightY;
    mf[0][2] = scale * rightZ;
    trueUpX = forwardY * rightZ - forwardZ * rightY;
    trueUpY = forwardZ * rightX - forwardX * rightZ;
    trueUpZ = forwardX * rightY - forwardY * rightX;
    lengthSq = trueUpX * trueUpX + trueUpY * trueUpY + trueUpZ * trueUpZ;
    if (lengthSq == 0.0f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    mf[1][0] = scale * trueUpX;
    mf[1][1] = scale * trueUpY;
    mf[1][2] = scale * trueUpZ;
    mf[3][0] = posX;
    mf[3][1] = posY;
    mf[3][2] = posZ;
    mf[0][3] = mf[1][3] = mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
    Mtx_ToFixed(mf, dst);
}

/* the same with a scale, without the floating point copy */
void Mtx_FromVectorsScaled(Mtx *dst, f32 forwardX, f32 forwardY, f32 forwardZ, f32 upX, f32 upY, f32 upZ, f32 posX, f32 posY, f32 posZ, f32 scale) {
    f32 mag;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 trueUpX;
    f32 trueUpY;
    f32 trueUpZ;
    s32 x;
    s32 y;
    s32 z;

    mag = forwardX * forwardX + forwardY * forwardY + forwardZ * forwardZ;
    if (mag == 0.0f) {
        return;
    }
    mag = scale * 65536.0f / sqrtf(mag);
    x = forwardX * mag;
    y = forwardY * mag;
    z = forwardZ * mag;
    dst->m[1][0] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[1][1] = z & 0xFFFF0000;
    dst->m[3][0] = (x << 0x10) | (y & 0xFFFF);
    dst->m[3][1] = z << 0x10;
    rightX = upY * forwardZ - upZ * forwardY;
    rightY = upZ * forwardX - upX * forwardZ;
    rightZ = upX * forwardY - upY * forwardX;
    mag = rightX * rightX + rightY * rightY + rightZ * rightZ;
    if (mag == 0.0f) {
        return;
    }
    mag = scale * 65536.0f / sqrtf(mag);
    x = rightX * mag;
    y = rightY * mag;
    z = rightZ * mag;
    dst->m[0][0] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[0][1] = z & 0xFFFF0000;
    dst->m[2][0] = (x << 0x10) | (y & 0xFFFF);
    dst->m[2][1] = z << 0x10;
    trueUpX = forwardY * rightZ - forwardZ * rightY;
    trueUpY = forwardZ * rightX - forwardX * rightZ;
    trueUpZ = forwardX * rightY - forwardY * rightX;
    mag = trueUpX * trueUpX + trueUpY * trueUpY + trueUpZ * trueUpZ;
    if (mag == 0.0f) {
        return;
    }
    mag = scale * 65536.0f / sqrtf(mag);
    x = trueUpX * mag;
    y = trueUpY * mag;
    z = trueUpZ * mag;
    dst->m[0][2] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[0][3] = z & 0xFFFF0000;
    dst->m[2][2] = (x << 0x10) | (y & 0xFFFF);
    dst->m[2][3] = z << 0x10;
    x = 65536.0f * posX;
    y = 65536.0f * posY;
    z = 65536.0f * posZ;
    dst->m[1][2] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[1][3] = (z & 0xFFFF0000) | 1;
    dst->m[3][2] = (x << 0x10) | (y & 0xFFFF);
    dst->m[3][3] = z << 0x10;
}

/* give a vertex the normal of the triangle of three vertices, 110 long; no code calls it */
void Gfx_SetVertexNormal(Vtx *vertices, s32 target, s32 corner0, s32 corner1, s32 corner2) {
    s32 x0;
    s32 y0;
    s32 z0;
    s32 x1;
    s32 y1;
    s32 z1;
    s32 x2;
    s32 y2;
    s32 z2;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 mag;
    Vtx *vtx;

    vtx = &vertices[corner0];
    x0 = vtx->v.ob[0];
    y0 = vtx->v.ob[1];
    z0 = vtx->v.ob[2];
    vtx = &vertices[corner1];
    x1 = vtx->v.ob[0];
    y1 = vtx->v.ob[1];
    z1 = vtx->v.ob[2];
    vtx = &vertices[corner2];
    x2 = vtx->v.ob[0];
    y2 = vtx->v.ob[1];
    z2 = vtx->v.ob[2];
    nx = (z0 - z1) * (y2 - y1) - (y0 - y1) * (z2 - z1);
    ny = (x0 - x1) * (z2 - z1) - (z0 - z1) * (x2 - x1);
    nz = (y0 - y1) * (x2 - x1) - (x0 - x1) * (y2 - y1);
    mag = nx * nx + ny * ny + nz * nz;
    if (mag < 0.1f) {
        return;
    }
    mag = 110.0f / sqrtf(mag);
    vtx = &vertices[target];
    vtx->v.cn[0] = (u32) (nx * mag);
    vtx->v.cn[1] = (u32) (ny * mag);
    vtx->v.cn[2] = (u32) (nz * mag);
}

#define ELEMENT(mtx, row, column) ((((Mtx_s *) (mtx))->i[row][column] << 0x10) | ((Mtx_s *) (mtx))->f[row][column])

/* a matrix between from (t = 0) and to (t = 1), made orthogonal again; no code calls it */
void Mtx_Interpolate(Mtx *from, Mtx *to, Mtx *dst, f32 t) {
    f32 mag;
    f32 toValue;
    s32 x;
    s32 y;
    s32 z;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 upX;
    f32 upY;
    f32 upZ;
    f32 forwardX;
    f32 forwardY;
    f32 forwardZ;

    mag = ELEMENT(from, 1, 0) / 65536.0f;
    toValue = ELEMENT(to, 1, 0) / 65536.0f;
    upX = (toValue - mag) * t + mag;
    mag = ELEMENT(from, 1, 1) / 65536.0f;
    toValue = ELEMENT(to, 1, 1) / 65536.0f;
    upY = (toValue - mag) * t + mag;
    mag = ELEMENT(from, 1, 2) / 65536.0f;
    toValue = ELEMENT(to, 1, 2) / 65536.0f;
    upZ = (toValue - mag) * t + mag;
    mag = upX * upX + upY * upY + upZ * upZ;
    if (mag == 0.0f) {
        return;
    }
    mag = 65536.0f / sqrtf(mag);
    x = upX * mag;
    y = upY * mag;
    z = upZ * mag;
    dst->m[0][2] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[0][3] = z & 0xFFFF0000;
    dst->m[2][2] = (x << 0x10) | (y & 0xFFFF);
    dst->m[2][3] = z << 0x10;
    mag = ELEMENT(from, 2, 0) / 65536.0f;
    toValue = ELEMENT(to, 2, 0) / 65536.0f;
    forwardX = (toValue - mag) * t + mag;
    mag = ELEMENT(from, 2, 1) / 65536.0f;
    toValue = ELEMENT(to, 2, 1) / 65536.0f;
    forwardY = (toValue - mag) * t + mag;
    mag = ELEMENT(from, 2, 2) / 65536.0f;
    toValue = ELEMENT(to, 2, 2) / 65536.0f;
    forwardZ = (toValue - mag) * t + mag;
    rightX = (forwardZ - upZ) * upY - upZ * (forwardY - upY);
    rightY = (forwardX - upX) * upZ - upX * (forwardZ - upZ);
    rightZ = (forwardY - upY) * upX - upY * (forwardX - upX);
    mag = rightX * rightX + rightY * rightY + rightZ * rightZ;
    if (mag == 0.0f) {
        return;
    }
    mag = 65536.0f / sqrtf(mag);
    x = rightX * mag;
    y = rightY * mag;
    z = rightZ * mag;
    dst->m[0][0] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[0][1] = z & 0xFFFF0000;
    dst->m[2][0] = (x << 0x10) | (y & 0xFFFF);
    dst->m[2][1] = z << 0x10;
    forwardX = (upZ - rightZ) * rightY - rightZ * (upY - rightY);
    forwardY = (upX - rightX) * rightZ - rightX * (upZ - rightZ);
    forwardZ = (upY - rightY) * rightX - rightY * (upX - rightX);
    mag = forwardX * forwardX + forwardY * forwardY + forwardZ * forwardZ;
    if (mag == 0.0f) {
        return;
    }
    mag = 65536.0f / sqrtf(mag);
    x = forwardX * mag;
    y = forwardY * mag;
    z = forwardZ * mag;
    dst->m[1][0] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[1][1] = z & 0xFFFF0000;
    dst->m[3][0] = (x << 0x10) | (y & 0xFFFF);
    dst->m[3][1] = z << 0x10;
    mag = ELEMENT(from, 3, 0) / 65536.0f;
    toValue = ELEMENT(to, 3, 0) / 65536.0f;
    x = ((toValue - mag) * t + mag) * 65536.0f;
    mag = ELEMENT(from, 3, 1) / 65536.0f;
    toValue = ELEMENT(to, 3, 1) / 65536.0f;
    y = ((toValue - mag) * t + mag) * 65536.0f;
    mag = ELEMENT(from, 3, 2) / 65536.0f;
    toValue = ELEMENT(to, 3, 2) / 65536.0f;
    z = ((toValue - mag) * t + mag) * 65536.0f;
    dst->m[1][2] = (x & 0xFFFF0000) | ((u32) y >> 0x10);
    dst->m[1][3] = (z & 0xFFFF0000) | 1;
    dst->m[3][2] = (x << 0x10) | (y & 0xFFFF);
    dst->m[3][3] = z << 0x10;
}

/* a matrix that moves each point along a direction onto a plane, which is given by a point and its normal (as
   for a shadow); no code calls it */
void Mtx_ProjectOntoPlane(Mtx *dst, f32 mf[4][4], f32 dirX, f32 dirY, f32 dirZ, f32 pointX, f32 pointY, f32 pointZ, f32 normalX, f32 normalY, f32 normalZ) {
    f32 dot;
    f32 w;

    dot = dirX * normalX + dirY * normalY + dirZ * normalZ;
    if (dot * dot < 0.01) {
        return;
    }
    dot = -1.0f / dot;
    w = (-normalX * pointX - normalY * pointY - normalZ * pointZ) * dot;
    normalX *= dot;
    normalY *= dot;
    normalZ *= dot;
    mf[0][0] = normalX * dirX + 1.0f;
    mf[0][1] = normalX * dirY;
    mf[0][2] = normalX * dirZ;
    mf[1][0] = normalY * dirX;
    mf[1][1] = normalY * dirY + 1.0f;
    mf[1][2] = normalY * dirZ;
    mf[2][0] = normalZ * dirX;
    mf[2][1] = normalZ * dirY;
    mf[2][2] = normalZ * dirZ + 1.0f;
    mf[3][0] = w * dirX;
    mf[3][1] = w * dirY;
    mf[3][2] = w * dirZ;
    mf[0][3] = mf[1][3] = mf[2][3] = 0.0f;
    mf[3][3] = 1;
    Mtx_ToFixed(mf, dst);
}

/* the rotation around z, then x, then y; angles in radians */
void Mtx_Rotate(Mtx *dst, f32 mf[4][4], f32 angleX, f32 angleY, f32 angleZ) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 sysz;
    f32 t2;
    f32 t3;
    f32 cycz;
    s32 ix;
    s32 iy;
    s32 iz;

    ix = RAD_TO_INDEX(angleX);
    sx = SIN(ix);
    mf[2][1] = -sx;
    iy = RAD_TO_INDEX(angleY);
    sy = t2 = SIN(iy);
    cx = COS(ix);
    mf[2][0] = cx * t2;
    cy = COS(iy);
    mf[2][2] = cy * cx;
    iz = RAD_TO_INDEX(angleZ);
    sz = SIN(iz);
    mf[0][1] = sz * cx;
    cz = COS(iz);
    mf[1][1] = cz * cx;
    sysz = t2 = t2 * sz;
    mf[0][0] = (cycz = cy * cz) + sx * t2;
    t2 = sy * cz;
    t3 = sz * cy;
    mf[1][0] = sx * t2 - t3;
    mf[0][2] = sx * t3 - t2;
    mf[1][2] = sx * cycz + sysz;
    mf[3][0] = 0.0f;
    mf[3][1] = 0.0f;
    mf[3][2] = 0.0f;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
    Mtx_ToFixed(mf, dst);
}

/* the same with a place; angles in radians */
void Mtx_RotateTranslate(Mtx *dst, f32 mf[4][4], f32 angleX, f32 angleY, f32 angleZ, f32 posX, f32 posY, f32 posZ) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 sysz;
    f32 t2;
    f32 t3;
    f32 cycz;
    s32 ix;
    s32 iy;
    s32 iz;

    ix = RAD_TO_INDEX(angleX);
    sx = SIN(ix);
    mf[2][1] = -sx;
    iy = RAD_TO_INDEX(angleY);
    sy = t2 = SIN(iy);
    cx = COS(ix);
    mf[2][0] = cx * t2;
    cy = COS(iy);
    mf[2][2] = cy * cx;
    iz = RAD_TO_INDEX(angleZ);
    sz = SIN(iz);
    mf[0][1] = sz * cx;
    cz = COS(iz);
    mf[1][1] = cz * cx;
    sysz = t2 = t2 * sz;
    mf[0][0] = (cycz = cy * cz) + sx * t2;
    t2 = sy * cz;
    t3 = sz * cy;
    mf[1][0] = sx * t2 - t3;
    mf[0][2] = sx * t3 - t2;
    mf[1][2] = sx * cycz + sysz;
    mf[3][0] = posX;
    mf[3][1] = posY;
    mf[3][2] = posZ;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
    Mtx_ToFixed(mf, dst);
}

/* the same with a scale; angles in degrees */
void Mtx_RotateTranslateScale(Mtx *dst, f32 angleX, f32 angleY, f32 angleZ, f32 posX, f32 posY, f32 posZ, f32 scale) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 sysz;
    f32 t2;
    f32 t3;
    f32 cycz;
    s32 ix;
    s32 iy;
    s32 iz;
    f32 mf[4][4];

    ix = DEG_TO_INDEX(angleX);
    sx = SIN(ix);
    mf[2][1] = -sx * scale;
    iy = DEG_TO_INDEX(angleY);
    sy = t2 = SIN(iy);
    cx = COS(ix);
    mf[2][0] = cx * t2 * scale;
    cy = COS(iy);
    mf[2][2] = cy * cx * scale;
    iz = DEG_TO_INDEX(angleZ);
    sz = SIN(iz);
    mf[0][1] = sz * cx * scale;
    cz = COS(iz);
    mf[1][1] = cz * cx * scale;
    sysz = t2 = t2 * sz;
    mf[0][0] = ((cycz = cy * cz) + sx * sysz) * scale;
    t3 = sy * cz;
    t2 = sz * cy;
    mf[1][0] = (sx * t3 - t2) * scale;
    mf[0][2] = (sx * t2 - t3) * scale;
    mf[1][2] = (sx * cycz + sysz) * scale;
    mf[3][0] = posX;
    mf[3][1] = posY;
    mf[3][2] = posZ;
    mf[0][3] = mf[1][3] = t2 = mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
    Mtx_ToFixed(mf, dst);
}

/* dst = first * second for matrices without perspective: a point goes through first, then through second */
void Mtx_Multiply(f32 second[4][4], f32 first[4][4], f32 dst[4][4]) {
    dst[0][0] = second[0][0] * first[0][0] + second[1][0] * first[0][1] + second[2][0] * first[0][2];
    dst[0][1] = second[0][1] * first[0][0] + second[1][1] * first[0][1] + second[2][1] * first[0][2];
    dst[0][2] = second[0][2] * first[0][0] + second[1][2] * first[0][1] + second[2][2] * first[0][2];
    dst[1][0] = second[0][0] * first[1][0] + second[1][0] * first[1][1] + second[2][0] * first[1][2];
    dst[1][1] = second[0][1] * first[1][0] + second[1][1] * first[1][1] + second[2][1] * first[1][2];
    dst[1][2] = second[0][2] * first[1][0] + second[1][2] * first[1][1] + second[2][2] * first[1][2];
    dst[2][0] = second[0][0] * first[2][0] + second[1][0] * first[2][1] + second[2][0] * first[2][2];
    dst[2][1] = second[0][1] * first[2][0] + second[1][1] * first[2][1] + second[2][1] * first[2][2];
    dst[2][2] = second[0][2] * first[2][0] + second[1][2] * first[2][1] + second[2][2] * first[2][2];
    dst[3][0] = second[0][0] * first[3][0] + second[1][0] * first[3][1] + second[2][0] * first[3][2] + second[3][0];
    dst[3][1] = second[0][1] * first[3][0] + second[1][1] * first[3][1] + second[2][1] * first[3][2] + second[3][1];
    dst[3][2] = second[0][2] * first[3][0] + second[1][2] * first[3][1] + second[2][2] * first[3][2] + second[3][2];
    dst[0][3] = dst[1][3] = dst[2][3] = 0.0f;
    dst[3][3] = 1.0f;
}

/* find the ports with a controller */
void Input_Init(void) {
    s32 i;
    s32 count;
    u8 bit;

    count = 0;
    osContInit(&gControllerQueue, &gPadBits, gControllerStatus);
    for (bit = 1, i = 0; i < 4; i++, bit <<= 1) {
        if (gPadBits & bit) {
            gPadPorts[count++] = i;
        }
    }
    gPadCount = count;
}

/* forget all buttons and sticks */
void Input_Clear(void) {
    s32 i;
    u8 bit = 1;

    for (i = 0; i < 4; i++, bit <<= 1) {
        if (gPadBits & bit) {
            gPads[i].held = gPads[i].pressed = gPads[i].released = gPads[i].lastButtons = 0;
            gPads[i].stickX = gPads[i].stickY = 0;
        }
    }
}

/* wait for the controllers and work out which buttons went down or up since the last frame */
void Input_Read(void) {
    s32 i;
    u8 bit = 1;

    osRecvMesg(&gControllerQueue, &gPadMesg, OS_MESG_BLOCK);
    osContGetReadData(gControllers);
    for (i = 0; i < 4;) {
        if (gPadBits & bit) {
            u16 changed;
            gPads[i].lastButtons = gPads[i].held;
            gPads[i].held = gControllers[i].button;
            changed = gPads[i].lastButtons ^ gPads[i].held;
            gPads[i].pressed = gPads[i].held & changed;
            gPads[i].released = gPads[i].lastButtons & changed;
            gPads[i].stickX = gControllers[i].stick_x;
            gPads[i].stickY = gControllers[i].stick_y;
        }
        i++;
        bit <<= 1;
    }
}

/* read the controllers at once; no code calls it */
void Input_StartAndRead(void) {
    osContStartReadData(&gControllerQueue);
    Input_Read();
}

/* the rotation around an axis through the origin; angle in radians, the axis need not have length 1 */
void Mtx_RotateAxis(Mtx *dst, f32 mf[4][4], f32 axisX, f32 axisY, f32 axisZ, f32 angle) {
    s32 index;
    f32 length;
    f32 cosine;
    f32 sine;
    f32 x;
    f32 y;
    f32 d;
    f32 a;
    f32 b;
    f32 z;
    f32 na;
    f32 nb;
    f32 len2;
    f32 sum1;
    f32 diff1;
    f32 sum2;
    f32 diff2;
    f32 sum3;
    f32 diff3;

    index = (s32) (angle * 4096.0f / 3.141593f / 2.0f + 0.5f);
    cosine = COS(index);
    sine = SIN(index);
    if (axisY == 0.0f) {
        if (axisX == 0.0f) {
            if (axisZ < 0.0f) {
                Mtx_Rotate(dst, mf, 0.0f, 0.0f, -angle);
            } else {
                Mtx_Rotate(dst, mf, 0.0f, 0.0f, angle);
            }
            return;
        }
        length = sqrtf(axisX * axisX + axisZ * axisZ);
        z = axisZ / length;
        mf[0][1] = sine * z;
        mf[1][0] = -mf[0][1];
        x = axisX / length;
        na = -x;
        mf[2][1] = sine * na;
        mf[1][2] = -mf[2][1];
        mf[1][1] = cosine;
        mf[0][0] = cosine * z * z + x * x;
        mf[2][2] = cosine * na * na + z * z;
        mf[0][2] = mf[2][0] = cosine * z * na + x * z;
    } else if (axisZ == 0.0f) {
        length = sqrtf(axisX * axisX + axisY * axisY);
        y = axisY / length;
        na = -y;
        mf[0][2] = sine * na;
        mf[2][0] = -mf[0][2];
        x = axisX / length;
        mf[1][2] = sine * x;
        mf[2][1] = -mf[1][2];
        mf[2][2] = cosine;
        mf[0][0] = cosine * na * na + x * x;
        mf[1][1] = cosine * x * x + y * y;
        mf[0][1] = mf[1][0] = cosine * na * x + x * y;
    } else if (axisX == 0.0f) {
        length = sqrtf(axisY * axisY + axisZ * axisZ);
        mf[0][0] = cosine;
        z = axisZ / length;
        y = axisY / length;
        na = -z;
        mf[1][0] = sine * na;
        mf[0][1] = -mf[1][0];
        mf[2][0] = sine * y;
        mf[0][2] = -mf[2][0];
        mf[1][1] = cosine * na * na + y * y;
        mf[2][2] = cosine * y * y + z * z;
        mf[1][2] = mf[2][1] = cosine * na * y + y * z;
    } else {
        length = sqrtf(axisX * axisX + axisY * axisY + axisZ * axisZ);
        x = axisX / length;
        y = axisY / length;
        z = axisZ / length;
        a = -y;
        b = x;
        len2 = sqrtf(a * a + b * b);
        b /= len2;
        a /= len2;
        d = (y - b) * a - b * (x - a);
        na = b * z;
        nb = -a * z;
        mf[0][0] = (na * na + a * a) * cosine + x * x;
        mf[1][1] = (nb * nb + b * b) * cosine + y * y;
        mf[2][2] = cosine * d * d + z * z;
        sum1 = (na * nb + a * b) * cosine + x * y;
        diff1 = (nb * a - na * b) * sine;
        mf[1][0] = sum1 + diff1;
        mf[0][1] = sum1 - diff1;
        sum2 = cosine * na * d + x * z;
        diff2 = sine * d * a;
        mf[2][0] = sum2 + diff2;
        mf[0][2] = sum2 - diff2;
        sum3 = cosine * nb * d + y * z;
        diff3 = sine * d * b;
        mf[2][1] = sum3 + diff3;
        mf[1][2] = sum3 - diff3;
    }
    mf[0][3] = mf[1][3] = mf[2][3] = 0;
    mf[3][0] = mf[3][1] = mf[3][2] = 0;
    mf[3][3] = 1.0f;
    Mtx_ToFixed(mf, dst);
}

/* the brightness of a 16-bit pixel, 0 to 0x1F00 */
#define LUMA(pixel) (((pixel) >> 11) * 77 + (((pixel) >> 6) & 0x1F) * 151 + (((pixel) >> 1) & 0x1F) * 28)

/* turn the picture into a relief: each pixel shows its difference in brightness from the one below it; no code calls it */
void Gfx_MakeRelief(u16 *picture) {
    static s16 sReliefColorsNeeded = 1;
    s32 i;
    s32 value;
    s32 luma;
    s32 table;
    u16 *top;
    u16 *end;
    u16 *first;
    u16 *p;

    if (sReliefColorsNeeded) {
        for (i = 0; i < 125; i++) {
            value = i * 2 - 108;
            if (value >= 32) {
                value = 31;
            } else if (value < 0) {
                value = 0;
            }
            gReliefColors[i] = (value << 11) | ((value / 2) << 6) | ((value / 3) << 1) | 1;
        }
        sReliefColorsNeeded = 0;
    }
    picture += 20 * 320;
    table = (s32) gReliefColors;
    top = picture + 8;
    end = picture + 311;
    do {
        i =top[198 * 320];
        value = LUMA(i);
        top[198 * 320] = gReliefColors[62];
        p = top + 197 * 320;
        first = top;
        top++;
        do {
            i = *p;
            luma = LUMA(i);
            i = luma - value + 16000;
            *p = *(u16 *) (((i >> 8) << 1) + table);
            value = luma;
            p -= 320;
        } while (p >= first);
    } while (top < end);
}
