#include "common.h"
#include "course.h"

/* a point of a body: position, force, weight */
typedef struct BodyPoint {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 moveX;
    /* 0x10 */ f32 moveY;
    /* 0x14 */ f32 moveZ;
    /* 0x18 */ f32 slide;
    /* 0x1C */ s32 flags;
} BodyPoint;                                   /* size = 0x20 */

/* a spring between two points and its rest length */
typedef struct BodySpring {
    /* 0x0 */ BodyPoint *pointA;
    /* 0x4 */ BodyPoint *pointB;
    /* 0x8 */ f32 restLength;
} BodySpring;                                  /* size = 0xC */

typedef struct Body {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 slideMin;
    /* 0x08 */ f32 slideMax;
    /* 0x0C */ f32 stepScale;
    /* 0x10 */ f32 waterKeepY;                           /* drag under water, vertical and level */
    /* 0x14 */ f32 waterKeepLevel;
    /* 0x18 */ f32 lift;                           /* lift for each unit of depth */
    /* 0x1C */ f32 liftDepthLimit;
    /* 0x20 */ f32 softness;
    /* 0x24 */ s32 iterations;
    /* 0x28 */ s32 lastPoint;                           /* index of the last point */
    /* 0x2C */ s32 lastSpring;                           /* index of the last spring */
    /* 0x30 */ BodyPoint *points;
    /* 0x34 */ BodySpring *springs;
    /* 0x38 */ f32 *firstLengths;                          /* first length of each spring */
    /* 0x3C */ f32 shortestLength;                           /* shortest */
    /* 0x40 */ f32 longestLength;                           /* longest */
    /* 0x44 */ f32 posX;                           /* centre */
    /* 0x48 */ f32 posY;
    /* 0x4C */ f32 posZ;
    /* 0x50 */ f32 moveX;                           /* movement of the centre */
    /* 0x54 */ f32 moveY;
    /* 0x58 */ f32 moveZ;
    /* 0x5C */ f32 moveDirX;                           /* its direction */
    /* 0x60 */ f32 moveDirY;
    /* 0x64 */ f32 moveDirZ;
    /* 0x68 */ f32 speed;                           /* its length */
    /* 0x6C */ f32 forwardX;                           /* the way the body faces */
    /* 0x70 */ f32 forwardY;
    /* 0x74 */ f32 forwardZ;
} Body;

/* one point of the wave grid: height and speed of the water */
typedef struct WaveCell {
    /* 0x0 */ s16 height;
    /* 0x2 */ s16 velocity;
} WaveCell;                                    /* size = 0x4 */

/* the water of one player: position of the grid and what is left of it */
typedef struct WaterGrid {
    /* 0x00 */ s32 originX;
    /* 0x04 */ s32 originZ;
    /* 0x08 */ f32 centerX;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 radiusSq;
    /* 0x14 */ f32 snapX;
    /* 0x18 */ f32 snapZ;
} WaterGrid;                                    /* size = 0x1C */

typedef struct WaveMeshCoord {
    /* 0x0 */ s8 column;
    /* 0x1 */ s8 row;
} WaveMeshCoord;                                    /* size = 0x2 */

typedef struct WaveMeshPoint {
    /* 0x0 */ s32 cellOffset;                             /* offset in gWaveCells */
    /* 0x4 */ s16 offsetX;                             /* position in the drawn hexagon */
    /* 0x6 */ s16 offsetZ;
} WaveMeshPoint;                                   /* size = 0x8 */

typedef struct Camera {
    /* 0x00 */ u8 pad0[0x4C];
    /* 0x4C */ f32 eyeX;
    /* 0x50 */ f32 eyeY;
    /* 0x54 */ f32 eyeZ;
    /* 0x58 */ u8 pad58[0x64 - 0x58];
    /* 0x64 */ f32 forwardX;                           /* forward */
    /* 0x68 */ f32 forwardY;
    /* 0x6C */ f32 forwardZ;
    /* 0x70 */ f32 upX;                           /* up */
    /* 0x74 */ f32 upY;
    /* 0x78 */ f32 upZ;
    /* 0x7C */ u8 pad7C[0x88 - 0x7C];
    /* 0x88 */ f32 fov;                           /* angle of view */
    /* 0x8C */ u8 pad8C[0x94 - 0x8C];
    /* 0x94 */ f32 shiftX;                           /* shift of the picture's middle */
    /* 0x98 */ f32 shiftY;
    /* 0x9C */ f32 near;                           /* distance */
    /* 0xA0 */ u8 padA0[0xF0 - 0xA0];
    /* 0xF0 */ f32 levelForwardX;
    /* 0xF4 */ f32 levelForwardZ;
    /* 0xF8 */ u8 padF8[0x10C - 0xF8];
} Camera;                                    /* size = 0x10C */

/* a wave that runs through a patch of the grid */
typedef struct WaveTrain {
    /* 0x00 */ f32 x;                            /* first point */
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 stepX;                            /* step along a crest */
    /* 0x0C */ f32 stepZ;
    /* 0x10 */ f32 crestStepX;                           /* step from crest to crest */
    /* 0x14 */ f32 crestStepZ;
    /* 0x18 */ f32 amplitude;                           /* height */
    /* 0x1C */ s32 pointCount;                           /* points along a crest */
    /* 0x20 */ s32 crestCount;                           /* number of crests */
    /* 0x24 */ s32 phaseStep;                           /* phase step */
    /* 0x28 */ s32 phase;                           /* phase */
    /* 0x2C */ s32 speed;                           /* speed */
    /* 0x30 */ s32 period;                           /* period */
    /* 0x34 */ s32 phaseMin;                           /* first and last phase with a wave */
    /* 0x38 */ s32 phaseMax;
    /* 0x3C */ s32 unk3C;
} WaveTrain;                                    /* size = 0x40 */

/* the vertices of the water in the memory of one frame */
typedef struct GfxPool {
    /* 0x00000 */ u8 pad0[0x13D68];
    /* 0x13D68 */ Vtx waterVtx0[0x337];
    /* 0x170D8 */ Vtx waterVtx1[0x1F1];
} GfxPool;                                   /* size = 0x18FE8 */

u32 gWaveTimedInterval = 9;
s32 gWaterMeshCornerTables[39] = {
    0x196, 0x331, 0x332, 0x333, 0x334, 0x335, 0x336, 0,
    0x10, 0x1A8, 0x330, 0x320, 0x188, 0xEA, 0x1D5, 0x1D6, 0x1D7, 0x1D8, 0x1D9, 0x1DA, 0,
    0xC, 0xF6, 0x1D4, 0x1C8, 0xDE, 0xA5, 0x14B, 0x14C, 0x14D, 0x14E, 0x14F, 0x150, 0,
    0xA, 0xAF, 0x14A, 0x140, 0x9B,
};
s32 gWaterRadius = 1500;
s32 gWaveCalmShift[2] = { 9, 32 };
s32 gWaveSpringShift = 5;
s32 gWaveDampingShift[2] = { 6, 255 };
f32 gCloudAlphaSlope = -0.055f;
f32 gCloudAlphaBase = 450.0f;
f32 gCloudHeight = 400.0f;
f32 gCloudRadius = 3000.0f;
s32 gCloudScrollSpeedS = 1;
s32 gCloudScrollSpeedT = 1;
f32 gCloudTextureHeight = 5000.0f;
s32 gCloudTileS = 1;
s32 gCloudTileT = 2;
s32 gCloudScrollS = 0;
s32 gCloudScrollT = 0;
f32 D_800D4764 = 0.7f;
f32 gWaterFloorTextureHeight = -70.0f;
s32 gWaterFloorTileS = 32;
s32 gWaterFloorTileT = 5;
s32 D_800D4774 = 0;
s32 D_800D4778 = 0;
f32 D_800D477C = 0.75f;
f32 D_800D4780[7] = { 0.0f, 0.0f, -51.2f, 38.4f, 38.4f, 51.2f, 50.0f };     /* not used */
s32 D_800D479C[9] = { 30, 30, 100, 0, 30, 0, 0, 0, 0 };                     /* not used */
extern s32 gSwellHeight;
extern s32 gCourseID;
extern s32 gPlayers;
extern GfxPool gGfxPools[2];
extern GfxPool *gGfxPool;
extern u32 gFrameCounter;
extern f32 gSinTable[];
extern s32 gTideLap;
extern s32 gScreen;
extern s32 gRiderControl;
extern s32 gSceneKind;
extern s16 gWaveCondition;
extern s32 gCameraIndexP1;
extern s32 gCameraIndexP2;
extern Camera gCameras[];

/* .bss, 0x80160430-0x801924EF */
WaveMeshCoord gWaveMeshCoords[817];                      /* a hexagon of 16 rings has 817 points */
WaveMeshPoint gWaveMeshPoints[817];
WaveCell gWaveCells[0x180 * 0x80];
WaterGrid gWaterGrids[2];
s32 gWaterLevel;                                     /* height of the still water */
s32 gWaterMeshCorners[13];                                 /* vertex numbers: middle, six corners, six more */
s32 gWaveGridRings;                                     /* number of rings */
s32 gWaveGridRadius;
s32 gWaveGridPointCount;
s32 D_801924A0;
s32 D_801924A4;
s32 D_801924A8;
f32 D_801924AC;
f32 D_801924B0;
f32 D_801924B4;
f32 D_801924B8;
f32 D_801924BC;
f32 D_801924C0;
f32 D_801924C4;
f32 D_801924C8;
f32 D_801924CC;
f32 D_801924D0;
s32 D_801924D8[2];                                  /* not used */
u32 gWaveTimedLast[4];

void Wave_DragBody(Body *body);
void Wave_Step(void);
void Wave_SetHeight(f32 worldX, f32 worldZ, s32 newHeight);
void Water_BuildMesh(s32 viewIdx, Vtx *out);
void Water_FindGridCenter(Camera *view, f32 *outX, f32 *outZ);
void Water_UpdateGrid(s32 viewIdx, f32 worldX, f32 worldZ);

/* the grid point at column x and row z; the columns are a parallelogram of 45 degrees */
#define WAVE(x, z) (WaveCell *)((s32)gWaveCells + ((((z + ((x) & ~0x7F) + 0x600) % 384) << 7) + ((x) & 0x7F)) * 4)
#define WAVE2(x, z) (WaveCell *)((s32)gWaveCells + ((((z + ((x) & ~0x7F) + 0x601) % 384) << 7) + ((x) & 0x7F)) * 4)

/* the distance at which the ray through one corner of the picture meets the water */
#define CORNER(cornerX, cornerY, cornerZ)                                                          \
    down = y + cornerY;                                                                            \
    if (down > 5.0f) {                                                                             \
        temp = height / down * ((x + cornerX) * view->levelForwardX + (z + cornerZ) * view->levelForwardZ);        \
        if (temp < scale) {                                                                        \
            scale = temp;                                                                          \
        }                                                                                          \
    }

/* The cloud layer: a hexagon gCloudHeight above the ground, as far ahead as the upper corners of the
   picture need. Its texture is laid out as if it hung at gCloudTextureHeight, drifts, and fades with the
   distance. */
void Sky_BuildCloudVertices(s32 viewIdx, Vtx *out) {
    Camera *view;
    Vtx *vtx;
    f32 temp;
    s32 i;
    s32 angle;
    f32 halfWidth;
    f32 halfHeight;
    f32 height;
    f32 scale;
    f32 leftX;
    f32 leftY;
    f32 leftZ;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 x;
    f32 y;
    f32 z;
    f32 down;
    f32 unused[2];
    f32 frontX;
    f32 frontY;
    f32 frontZ;

    if (viewIdx != 0) {
        view = &gCameras[gCameraIndexP2];
    } else {
        view = &gCameras[gCameraIndexP1];
    }
    angle = Math_Round(view->fov / 720.0f * 4096.0f);
    halfHeight = view->near * gSinTable[angle & 0xFFF] / gSinTable[(angle + 0x400) & 0xFFF];
    halfWidth = halfHeight * 320.0f / 240.0f;
    if (gPlayers == 2 && gScreen == 1) {
        halfHeight *= 0.5f;
    }
    x = view->upY * view->forwardZ - view->upZ * view->forwardY;
    y = view->upZ * view->forwardX - view->upX * view->forwardZ;
    z = view->upX * view->forwardY - view->upY * view->forwardX;
    temp = view->shiftX + halfWidth;
    rightX = temp * x;
    rightY = temp * y;
    rightZ = temp * z;
    temp = view->shiftX - halfWidth;
    leftX = temp * x;
    leftY = temp * y;
    leftZ = temp * z;
    frontX = view->near * view->forwardX;
    frontY = view->near * view->forwardY;
    frontZ = view->near * view->forwardZ;
    height = gCloudHeight - view->eyeY;
    scale = view->near * gCloudRadius * 1.732f / 320.0f;
    temp = view->shiftY - halfHeight;
    x = view->upX * temp + frontX;
    y = view->upY * temp + frontY;
    z = view->upZ * temp + frontZ;
    CORNER(rightX, rightY, rightZ)
    CORNER(leftX, leftY, leftZ)
    temp = view->shiftY + halfHeight;
    x = view->upX * temp + frontX;
    y = view->upY * temp + frontY;
    z = view->upZ * temp + frontZ;
    CORNER(rightX, rightY, rightZ)
    CORNER(leftX, leftY, leftZ)
    temp = gCloudRadius * 0.866f + scale;
    x = view->eyeX + temp * view->levelForwardX;
    z = view->eyeZ + temp * view->levelForwardZ;
    temp = gCloudRadius * D_800D4764;
    out[6].v.ob[0] = Math_Round(x - gCloudRadius);
    out[1].v.ob[0] = out[5].v.ob[0] = Math_Round(x - gCloudRadius * 0.5f);
    out[0].v.ob[0] = Math_Round(x - view->levelForwardX * temp);
    out[2].v.ob[0] = out[4].v.ob[0] = Math_Round(x + gCloudRadius * 0.5f);
    out[3].v.ob[0] = Math_Round(x + gCloudRadius);
    out[0].v.ob[1] = out[1].v.ob[1] = out[2].v.ob[1] = out[3].v.ob[1] = out[4].v.ob[1] = out[5].v.ob[1] = out[6].v.ob[1] = Math_Round(gCloudHeight);
    out[1].v.ob[2] = out[2].v.ob[2] = Math_Round(z - gCloudRadius * 0.866f);
    out[0].v.ob[2] = Math_Round(z - view->levelForwardZ * temp);
    out[3].v.ob[2] = out[6].v.ob[2] = Math_Round(z);
    out[4].v.ob[2] = out[5].v.ob[2] = Math_Round(z + gCloudRadius * 0.866f);
    if (gCourseID == DOLPHIN_PARK) {
        gCloudScrollS = gCloudScrollT = 0;
    } else if (gScreen == 0x15) {
        gCloudScrollS = 0x708;
        gCloudScrollT = 0x76C;
    } else {
        gCloudScrollS = (gCloudScrollS + gCloudScrollSpeedS) & 0xFFF;
        gCloudScrollT = (gCloudScrollT + gCloudScrollSpeedT) & 0x7FF;
    }
    D_801924C4 = D_801924B4 / (gCloudTileS << 12);
    D_801924C8 = D_801924C0 / (gCloudTileT << 11);
    temp = gCloudHeight - view->eyeY;
    if (temp == 0.0f) {
        scale = 1.0f;
    } else {
        scale = (gCloudTextureHeight - view->eyeY) / temp;
    }
    for (i = 6; i >= 0; i--) {
        vtx = &out[i];
        x = vtx->v.ob[0] - view->eyeX;
        z = vtx->v.ob[2] - view->eyeZ;
        temp = sqrtf(x * x + z * z) * gCloudAlphaSlope + gCloudAlphaBase;
        if (temp < 0.5f) {
            vtx->v.cn[3] = 0;
        } else if (temp > 254.5f) {
            vtx->v.cn[3] = 0xFF;
        } else {
            vtx->v.cn[3] = (s32) (temp + 0.5f);
        }
        vtx->v.tc[0] = (Math_Round((view->eyeX + scale * x) / D_801924C4) + gCloudScrollS) & 0xFFFF;
        vtx->v.tc[1] = (Math_Round((view->eyeZ + scale * z) / D_801924C8) + gCloudScrollT) & 0xFFFF;
    }
}

/* The coloured floor under the translucent waves: the hexagon of the wave mesh at the water level, with its
   texture laid out as if it lay at gWaterFloorTextureHeight. */
void Water_BuildFloorVertices(s32 viewIdx, Vtx *out) {
    Vtx *water;
    Vtx *vtx;
    Camera *view;
    f32 scale;
    f32 temp;
    s32 i;

    if (viewIdx != 0) {
        water = gGfxPool->waterVtx1;
        view = &gCameras[gCameraIndexP2];
    } else {
        water = gGfxPool->waterVtx0;
        view = &gCameras[gCameraIndexP1];
    }
    D_801924CC = D_801924B4 / (gWaterFloorTileS << 10);
    D_801924D0 = D_801924C0 / (gWaterFloorTileT << 13);
    temp = gWaterLevel - view->eyeY;
    if (temp == 0.0f) {
        scale = 1.0f;
    } else {
        scale = (gWaterFloorTextureHeight - view->eyeY) / temp;
    }
    for (i = 6; i >= 0; i--) {
        vtx = &out[i];
        vtx->v.ob[0] = water[gWaterMeshCorners[i]].v.ob[0];
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = water[gWaterMeshCorners[i]].v.ob[2];
        if (i == 0) {
            temp = gWaveGridRadius * D_800D477C;
            vtx->v.ob[0] -= (s32) (temp * view->levelForwardX);
            vtx->v.ob[2] -= (s32) (temp * view->levelForwardZ);
        }
        vtx->v.tc[1] = (Math_Round(((vtx->v.ob[0] - view->eyeX) * scale + view->eyeX) / D_801924CC) + D_800D4774) & 0xFFFF;
        vtx->v.tc[0] = (Math_Round(((vtx->v.ob[2] - view->eyeZ) * scale + view->eyeZ) / D_801924D0) + D_800D4778) & 0xFFFF;
    }
}

/* move a train of sine waves on and press its crests into the grid */
void Wave_RunTrain(WaveTrain *train) {
    s32 period;
    s32 from;
    s32 to;
    s32 step;
    s32 phase;
    s32 height;
    s32 n;
    s32 m;
    f32 px;
    f32 pz;
    f32 lineX;
    f32 lineZ;
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    s32 dz;
    WaveCell *a;
    WaveCell *b;
    WaveCell *c;

    if (gWaveCondition == 1) {
        return;
    }
    period = train->period << 11;
    from = train->phaseMin << 11;
    to = train->phaseMax << 11;
    train->phase -= train->speed << 2;
    if (train->phase < 0) {
        train->phase += period;
    }
    phase = train->phase;
    step = train->phaseStep << 2;
    lineX = train->x;
    lineZ = train->z;
    for (n = 0; n < train->crestCount; n++) {
        phase += step;
        if (phase >= period) {
            phase -= period;
        }
        if (phase >= from && phase <= to) {
            height = (s32) (gSinTable[phase & 0xFFF] * train->amplitude) << 8;
            px = lineX;
            pz = lineZ;
            for (m = 0; m < train->pointCount; m++) {
                x = (s32) (0.57735026f * pz + px) % 24576;
                z = (s32) (1.1547005f * pz) % 24576;
                dz = z - ((z >> 6) << 6);
                j = z >> 6;
                i = x >> 6;
                if (x - (i << 6) < dz) {
                    a = WAVE2(i, j);
                } else {
                    a = WAVE(i + 1, j);
                }
                c = WAVE(i, j);
                b = WAVE2(i + 1, j);
                a->height = c->height = b->height = height;
                a->velocity = c->velocity = b->velocity = 0;
                px += train->stepX;
                pz += train->stepZ;
            }
        }
        lineX += train->crestStepX;
        lineZ += train->crestStepZ;
    }
}

/* one sine wave that rises and falls along a diagonal line through (x0, z0) */
void Wave_RunSwell(f32 x0, f32 z0, s32 height, s32 period, s32 step) {
    static s32 D_800D47C0 = 0;
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    s32 dz;
    f32 end;
    WaveCell *a;
    WaveCell *b;
    WaveCell *c;

    D_800D47C0 += step;
    if (D_800D47C0 >= period) {
        D_800D47C0 -= period;
    }
    height = (s32) (gSinTable[(D_800D47C0 << 12) / period & 0xFFF] * height) << 8;
    end = x0 + (gWaveGridRadius >> 2);
    x0 -= gWaveGridRadius >> 2;
    z0 -= gWaveGridRadius >> 2;
    while (x0 <= end) {
        x = (s32) (0.57735026f * z0 + x0) % 24576;
        z = (s32) (1.1547005f * z0) % 24576;
        dz = z - ((z >> 6) << 6);
        j = z >> 6;
        i = x >> 6;
        if (x - (i << 6) < dz) {
            a = WAVE2(i, j);
        } else {
            a = WAVE(i + 1, j);
        }
        c = WAVE(i, j);
        b = WAVE2(i + 1, j);
        a->height = c->height = b->height = height;
        a->velocity = c->velocity = b->velocity = 0;
        x0 += 64.0f;
        z0 += 64.0f;
    }
}

/* the height of the water surface at a place, waves included */
f32 Wave_GetHeight(f32 worldX, f32 worldZ) {
    s32 x;
    s32 height;
    s32 z;
    s32 slopeX;
    s32 slopeZ;
    s32 dx;
    s32 dz;

    x = (s32) (0.57735026f * worldZ + worldX) % 24576;
    z = (s32) (1.1547005f * worldZ) % 24576;
    dx = ((x >> 6) << 6) - x;
    dz = ((z >> 6) << 6) - z;
    height = (WAVE((x >> 6), (z >> 6)))->height >> 8;
    if (dz < dx) {
        slopeX = (WAVE2((x >> 6), (z >> 6)))->height >> 8;
        slopeZ = height - slopeX;
        slopeX -= (WAVE2((x >> 6) + 1, (z >> 6)))->height >> 8;
    } else {
        slopeZ = (WAVE((x >> 6) + 1, (z >> 6)))->height >> 8;
        slopeX = height - slopeZ;
        slopeZ -= (WAVE2((x >> 6) + 1, (z >> 6)))->height >> 8;
    }
    return (f32) (slopeX * dx + ((gWaterLevel + height) << 12) + slopeZ * dz) / sqrtf((slopeX * slopeX + slopeZ * slopeZ + 0x1000) << 12);
}

/* lift and slow down every point of a body that lies under the waves at gWaterLevel; no code calls it */
void Wave_FloatBodyWithDrag(Body *body) {
    BodyPoint *point;
    f32 max;
    f32 scale;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    f32 px;
    f32 pz;
    f32 force;
    s32 x;
    s32 z;
    s32 height;
    s32 slopeX;
    s32 slopeZ;
    s32 dx;
    s32 dz;

    point = &body->points[body->lastPoint];
    max = body->liftDepthLimit * body->longestLength * body->lift;
    for (; (u32) point >= (u32) body->points; point--) {
        px = point->posX;
        pz = point->posZ;
        x = (s32) (0.57735026f * pz + px) % 24576;
        dx = ((x >> 6) << 6) - x;
        z = (s32) (1.1547005f * pz) % 24576;
        dz = ((z >> 6) << 6) - z;
        height = (WAVE((x >> 6), (z >> 6)))->height >> 8;
        if (((z >> 6) << 6) - z < ((x >> 6) << 6) - x) {
            slopeX = (WAVE2((x >> 6), (z >> 6)))->height >> 8;
            slopeZ = height - slopeX;
            slopeX -= (WAVE2((x >> 6) + 1, (z >> 6)))->height >> 8;
        } else {
            slopeZ = (WAVE((x >> 6) + 1, (z >> 6)))->height >> 8;
            slopeX = height - slopeZ;
            slopeZ -= (WAVE2((x >> 6) + 1, (z >> 6)))->height >> 8;
        }
        pz = sqrtf((slopeX * slopeX + slopeZ * slopeZ + 0x1000) << 12);
        scale = 1.0f / pz;
        normalX = slopeX * scale;
        normalY = 4096.0f * scale;
        normalZ = slopeZ * scale;
        force = dx * normalX + normalY * (gWaterLevel + height - point->posY) + normalZ * dz;
        if (force >= 0.0f) {
            point->flags |= 1;
            point->moveX *= body->waterKeepLevel;
            point->moveY *= body->waterKeepY;
            point->moveZ *= body->waterKeepLevel;
            force *= body->lift;
            if (max < force) {
                force = max;
            }
            point->moveX += force * (normalX - 0.5f * normalZ);
            point->moveY += force * normalY;
            point->moveZ += force * (0.8660254f * normalZ);
        } else {
            point->flags &= 0xFFFE;
        }
    }
}

/* slow down a point, less so along the direction (dirX, dirZ) */
#define DRAG(p) \
    dot = (p)->moveX * dirX + (p)->moveZ * dirZ; \
    (p)->moveX = dot * dirX * rest + body->waterKeepLevel * (p)->moveX; \
    (p)->moveY *= body->waterKeepY; \
    (p)->moveZ = dot * dirZ * rest + body->waterKeepLevel * (p)->moveZ

/* slow down the points of a body that are under water */
void Wave_DragBody(Body *body) {
    BodyPoint *a;
    BodyPoint *b;
    f32 dot;
    f32 dirX;
    f32 dirZ;
    f32 rest;

    rest = 1.0f - body->waterKeepLevel;
    dot = body->forwardX * body->forwardX + body->forwardZ * body->forwardZ;
    if (dot == 0.0f) {
        dirX = dirZ = 0;
    } else {
        dot = 1.0f / sqrtf(dot);
        dirX = body->forwardX * dot;
        dirZ = body->forwardZ * dot;
    }
    a = &body->points[1];
    if (a->flags & 1) {
        DRAG(a);
    }
    a = &body->points[4];
    if (a->flags & 1) {
        DRAG(a);
    }
    a = &body->points[8];
    if (a->flags & 1) {
        DRAG(a);
    }
    a = &body->points[11];
    if (a->flags & 1) {
        DRAG(a);
    }
    a = &body->points[3];
    b = &body->points[5];
    if ((a->flags | b->flags) & 1) {
        DRAG(a);
        DRAG(b);
    }
    a = &body->points[6];
    b = &body->points[7];
    if ((a->flags | b->flags) & 1) {
        DRAG(a);
        DRAG(b);
    }
    a = &body->points[9];
    b = &body->points[10];
    if ((a->flags | b->flags) & 1) {
        DRAG(a);
        DRAG(b);
    }
    a = &body->points[0];
    b = &body->points[2];
    if ((a->flags | b->flags) & 1) {
        a->moveY *= body->waterKeepY;
        b->moveY *= body->waterKeepY;
    }
}

/* lift every point of a body (the watercraft) that lies under the waves, then slow it down */
void Wave_FloatBody(Body *body, f32 waterLevel) {
    BodyPoint *point;
    f32 max;
    f32 scale;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    f32 px;
    f32 pz;
    f32 force;
    s32 x;
    s32 z;
    s32 height;
    s32 slopeX;
    s32 slopeZ;
    s32 dx;
    s32 dz;

    point = &body->points[body->lastPoint];
    max = body->liftDepthLimit * body->longestLength * body->lift;
    for (; (u32) point >= (u32) body->points; point--) {
        px = point->posX;
        pz = point->posZ;
        x = (s32) (0.57735026f * pz + px) % 24576;
        dx = ((x >> 6) << 6) - x;
        z = (s32) (1.1547005f * pz) % 24576;
        dz = ((z >> 6) << 6) - z;
        height = (WAVE((x >> 6), (z >> 6)))->height >> 8;
        if (((z >> 6) << 6) - z < ((x >> 6) << 6) - x) {
            slopeX = (WAVE2((x >> 6), (z >> 6)))->height >> 8;
            slopeZ = height - slopeX;
            slopeX -= (WAVE2((x >> 6) + 1, (z >> 6)))->height >> 8;
        } else {
            slopeZ = (WAVE((x >> 6) + 1, (z >> 6)))->height >> 8;
            slopeX = height - slopeZ;
            slopeZ -= (WAVE2((x >> 6) + 1, (z >> 6)))->height >> 8;
        }
        pz = sqrtf((slopeX * slopeX + slopeZ * slopeZ + 0x1000) << 12);
        scale = 1.0f / pz;
        normalX = slopeX * scale;
        normalY = 4096.0f * scale;
        normalZ = slopeZ * scale;
        force = dx * normalX + normalY * (waterLevel + height - point->posY) + normalZ * dz;
        if (force >= 0.0f) {
            point->flags |= 1;
            force *= body->lift;
            if (max < force) {
                force = max;
            }
            point->moveX += force * (normalX - 0.5f * normalZ);
            point->moveY += force * normalY;
            point->moveZ += force * (0.8660254f * normalZ);
        } else {
            point->flags &= 0xFFFE;
        }
    }
    Wave_DragBody(body);
}

/* the same for flat water: the waves are left out */
void Wave_FloatBodyFlat(Body *body, f32 waterLevel) {
    BodyPoint *point;
    f32 max;
    f32 force;

    point = &body->points[body->lastPoint];
    max = body->liftDepthLimit * body->longestLength * body->lift;
    for (; (u32)point >= (u32)body->points; point--) {
        force = waterLevel - point->posY;
        if (force >= 0.0f) {
            point->flags |= 1;
            force *= body->lift;
            if (max < force) {
                force = max;
            }
            point->moveY += force;
        } else {
            point->flags &= 0xFFFE;
        }
    }
    Wave_DragBody(body);
}

/* lay out the hexagon: grid column and row of each point, and its distance from the middle */
void Wave_InitMesh(void) {
    s32 i;
    s32 k;
    s32 last;
    s32 j;

    k = 0;
    for (j = -gWaveGridRings; j < 0; j++) {
        last = gWaveGridRings * 2;
        for (i = 0; i <= last + j; i++) {
            gWaveMeshCoords[k].column = -gWaveGridRings + i;
            gWaveMeshCoords[k].row = j;
            k++;
        }
    }
    for (j = 0; j <= gWaveGridRings; j++) {
        last = gWaveGridRings * 2;
        for (i = 0; i <= last - j; i++) {
            gWaveMeshCoords[k].column = -gWaveGridRings + j + i;
            gWaveMeshCoords[k].row = j;
            k++;
        }
    }
    k = 0;
    for (j = -gWaveGridRings; j <= gWaveGridRings; j++) {
        last = gWaveGridRings * 2 - (s32) sqrtf(j * j);
        for (i = 0; i <= last; i++) {
            if (j % 2 == 0) {
                gWaveMeshPoints[k].offsetX = (i - last / 2) * 64;
                k++;
            } else {
                gWaveMeshPoints[k].offsetX = (i - last / 2) * 64 - 32;
                k++;
            }
        }
    }
    k = 0;
    for (j = -gWaveGridRings; j < 0; j++) {
        last = gWaveGridRings * 2 - (s32) sqrtf(j * j);
        for (i = 0; i <= last; i++) {
            gWaveMeshPoints[k].offsetZ = sqrtf(3.0f) * 64 / 2 * j - 0.5;
            k++;
        }
    }
    for (j = 0; j <= gWaveGridRings; j++) {
        last = gWaveGridRings * 2 - (s32) sqrtf(j * j);
        for (i = 0; i <= last; i++) {
            gWaveMeshPoints[k].offsetZ = sqrtf(3.0f) * 64 / 2 * j + 0.5;
            k++;
        }
    }
}

/* the grid point of a cell of the hexagon */
#define POINT(cell) (WaveCell *)((s32)gWaveCells + (cell)->cellOffset)
/* the cell `offset` bytes behind another one */
#define CELL(cell, offset) ((WaveMeshPoint *)((s32)(cell) + offset))
/* the cell `offset` bytes before another one */
#define BACK(cell, offset) ((WaveMeshPoint *)((s32)(cell) - offset))
/* pull two neighbours together and towards the calm water; the force is left in one of the heights */
#define PULL(force) \
    damp = (heightA + heightB) >> gWaveCalmShift[0]; \
    force = (heightB - heightA) >> gWaveSpringShift
/* move a point and slow it down */
#define MOVE(p, value) (p)->height += (p)->velocity = value
#define SLOW(p) (p)->velocity -= (p)->velocity >> gWaveDampingShift[0]

/* one step of the waves inside the hexagon: every point pulls at its right and its lower neighbours */
void Wave_Step(void) {
    WaveMeshPoint *from;
    s32 j;
    s32 k;
    WaveCell *a;
    WaveCell *b;
    s32 heightA;
    s32 heightB;
    s32 damp;
    WaveMeshPoint *end;

    from = gWaveMeshPoints;
    for (j = -gWaveGridRings; j < 0; j++) {
        k = gWaveGridRings * 2 + j + 2;
        k *= 8;
        a = POINT(from);
        heightA = a->height;
        b = POINT(CELL(from, k - 8));
        heightB = b->height;
        PULL(heightB);
        a->velocity = a->velocity + heightB - damp;
        b->velocity = b->velocity - heightB - damp;
        end = from + gWaveGridRings * 2 + j;
        while (from < end) {
            b = POINT(CELL(from, k));
            heightB = b->height;
            PULL(heightA);
            a->velocity = a->velocity + heightA - damp;
            b->velocity = b->velocity - heightA - damp;
            from++;
            a = POINT(from);
            heightA = a->height;
            PULL(heightB);
            a->velocity = a->velocity + heightB - damp;
            b->velocity = b->velocity - heightB - damp;
            b = POINT((from - 1));
            heightB = b->height;
            PULL(heightB);
            a->velocity = a->velocity + heightB - damp;
            MOVE(b, b->velocity - heightB - damp);
            SLOW(b);
        }
        b = POINT(CELL(from, k));
        heightB = b->height;
        PULL(heightB);
        MOVE(a, a->velocity + heightB - damp);
        b->velocity = b->velocity - heightB - damp;
        SLOW(a);
        from++;
    }
    for (j = 0; j < gWaveGridRings; j++) {
        k = (gWaveGridRings << 1) - j + 1;
        k *= 8;
        a = POINT(from);
        heightA = a->height;
        end = from + gWaveGridRings * 2 - j;
        while (from < end) {
            b = POINT(CELL(from, k));
            heightB = b->height;
            PULL(heightA);
            a->velocity = a->velocity + heightA - damp;
            b->velocity = b->velocity - heightA - damp;
            from++;
            a = POINT(from);
            heightA = a->height;
            PULL(heightB);
            a->velocity = a->velocity + heightB - damp;
            b->velocity = b->velocity - heightB - damp;
            b = POINT((from - 1));
            heightB = b->height;
            PULL(heightB);
            a->velocity = a->velocity + heightB - damp;
            MOVE(b, b->velocity - heightB - damp);
            SLOW(b);
        }
        a->height += a->velocity;
        SLOW(a);
        from++;
    }
    a = POINT(from);
    heightA = a->height;
    end = from + gWaveGridRings;
    while (from < end) {
        b = POINT(&from[1]);
        heightB = b->height;
        PULL(heightA);
        MOVE(a, a->velocity + heightA - damp);
        b->velocity = b->velocity - heightA - damp;
        SLOW(a);
        from += 2;
        a = POINT(&from[0]);
        heightA = a->height;
        PULL(heightB);
        a->velocity = a->velocity + heightB - damp;
        MOVE(b, b->velocity - heightB - damp);
        SLOW(b);
    }
    a->height += a->velocity;
    SLOW(a);
}

/* set the triangle of grid points around a place to a height, at rest */
void Wave_SetHeight(f32 worldX, f32 worldZ, s32 newHeight) {
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    WaveCell *a;
    WaveCell *b;
    WaveCell *c;

    x = (s32) (0.57735026f * worldZ + worldX) % 24576;
    z = (s32) (1.1547005f * worldZ) % 24576;
    j = z >> 6;
    i = x >> 6;
    if (x - (i << 6) < z - (j << 6)) {
        a = WAVE2(i, j);
    } else {
        a = WAVE(i + 1, j);
    }
    c = WAVE(i, j);
    b = WAVE2(i + 1, j);
    a->height = c->height = b->height = newHeight << 8;
    a->velocity = c->velocity = b->velocity = 0;
}

/* the same, but each channel only once in gWaveTimedInterval frames */
void Wave_SetHeightTimed(f32 worldX, f32 worldZ, s32 newHeight, s32 channel) {
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    WaveCell *a;
    WaveCell *b;
    WaveCell *c;

    x = (s32) (0.57735026f * worldZ + worldX) % 24576;
    z = (s32) (1.1547005f * worldZ) % 24576;
    j = z >> 6;
    i = x >> 6;
    if (x - (i << 6) < z - (j << 6)) {
        a = WAVE2(i, j);
    } else {
        a = WAVE(i + 1, j);
    }
    if (gFrameCounter - gWaveTimedLast[channel] >= gWaveTimedInterval) {
        gWaveTimedLast[channel] = gFrameCounter;
        b = WAVE2(i + 1, j);
        c = WAVE(i, j);
        a->height = c->height = b->height = newHeight << 8;
        a->velocity = c->velocity = b->velocity = 0;
    }
}

/* lower the nearest grid point by a (negative) push, unless it already lies as low as that */
void Wave_PushDown(f32 worldX, f32 worldZ, s32 push) {
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    s32 height;
    WaveCell *a;

    x = (s32) (0.57735026f * worldZ + worldX) % 24576;
    z = (s32) (1.1547005f * worldZ) % 24576;
    j = z >> 6;
    i = x >> 6;
    if (x - (i << 6) < z - (j << 6)) {
        a = WAVE2(i, j);
    } else {
        a = WAVE(i + 1, j);
    }
    height = push << 8;
    if (height < a->height) {
        a->height += height;
        a->velocity = 0;
    }
}

/* set the height at `count` places along a line */
void Wave_SetHeightLine(f32 newHeight, f32 startX, f32 startZ, f32 stepX, f32 stepZ, s32 count) {
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    s32 dz;
    s32 height;
    f32 px = startX;
    f32 pz = startZ;
    WaveCell *a;
    WaveCell *b;
    WaveCell *c;

    height = (s32) newHeight << 8;
    while (count != 0) {
        count--;
        x = (s32) (0.57735026f * pz + px) % 24576;
        z = (s32) (1.1547005f * pz) % 24576;
        dz = z - ((z >> 6) << 6);
        j = z >> 6;
        i = x >> 6;
        if (x - (i << 6) < dz) {
            a = WAVE2(i, j);
        } else {
            a = WAVE(i + 1, j);
        }
        c = WAVE(i, j);
        b = WAVE2(i + 1, j);
        a->height = c->height = b->height = height;
        a->velocity = c->velocity = b->velocity = 0;
        px += stepX;
        pz += stepZ;
    }
}

/* fill the wave grid with noise: the sum of two passes of six random numbers */
void Wave_FillNoise(s32 amplitude) {
    s32 i;
    s32 j;
    s32 k;
    s32 bit;
    s32 sum;
    s32 pad[2];
    s32 random[6];

    for (k = 5; k >= 0; k--) {
        random[k] = Math_Rand() & 0x7FFF;
    }
    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < 0x180; j++) {
            bit = 1;
            sum = 0;
            for (k = 5; k >= 0; k--) {
                if (bit & 1) {
                    random[k] = Math_Rand() & 0x7FFF;
                }
                bit *= 2;
                sum += random[k];
            }
            gWaveCells[(j << 7) + i].height = Math_Round((f32) amplitude * (sum / 6.0f / 16383.5f - 1.0f)) << 8;
            gWaveCells[(j << 7) + i].velocity = 0;
        }
    }
    for (k = 5; k >= 0; k--) {
        random[k] = Math_Rand() & 0x7FFF;
    }
    for (j = 0; j < 0x180; j++) {
        for (i = 0; i < 0x80; i++) {
            bit = 1;
            sum = 0;
            for (k = 5; k >= 0; k--) {
                if (bit & 1) {
                    random[k] = Math_Rand() & 0x7FFF;
                }
                bit *= 2;
                sum += random[k];
            }
            gWaveCells[(j << 7) + i].height += Math_Round((f32) amplitude * (sum / 6.0f / 16383.5f - 1.0f)) << 8;
        }
    }
}

/* choose the size and stiffness of the grid for the mode, fill it with noise, prepare the vertices */
void Water_Init(s32 waterLevel, s32 amplitude) {
    s32 j;
    s32 step;
    s32 i;
    s32 left;
    s32 right;
    s32 left2;
    s32 right2;
    s32 last;
    GfxPool *frame;

    if (gSceneKind == 1) {
        gWaveCalmShift[0] = 10;
        gWaveSpringShift = 4;
        gWaveDampingShift[0] = 5;
        gWaveGridRings = 16;
        right2 = 0;
    } else {
        gWaveCalmShift[0] = 9;
        gWaveSpringShift = 5;
        gWaveDampingShift[0] = 6;
        if (gSceneKind == 2 || gPlayers == 2) {
            gWaveGridRings = 10;
            right2 = 26;
        } else {
            gWaveGridRings = 12;
            right2 = 13;
        }
    }
    gWaterGrids[0].originX = gWaterGrids[0].originZ = gWaterGrids[1].originX = gWaterGrids[1].originZ = 0;
    gWaterGrids[0].centerX = gWaterGrids[0].centerZ = gWaterGrids[0].radiusSq = gWaterGrids[0].snapX = gWaterGrids[0].snapZ =
        gWaterGrids[1].centerX = gWaterGrids[1].centerZ = gWaterGrids[1].radiusSq = gWaterGrids[1].snapX = gWaterGrids[1].snapZ = 0;
    for (i = 0; i < 13; i++) {
        gWaterMeshCorners[i] = gWaterMeshCornerTables[right2++];
    }
    D_801924A0 = 0x8000;
    D_801924A4 = 0x8000;
    D_801924A8 = 0x800;
    gWaveGridRadius = gWaveGridRings << 6;
    gWaveGridPointCount = gWaveGridRings * 3 * (gWaveGridRings + 1) + 1;
    gWaterLevel = waterLevel;
    Wave_InitMesh();
    Wave_FillNoise(amplitude);
    i = (D_801924A8 * 2 + D_801924A0) / 49152.0f + 0.9;
    left = (D_801924A4 + D_801924A8 * 2) / (sqrtf(3.0f) * 2 * 8192) + 0.9;
    D_801924AC = i * 0x6000 - 1.0;
    D_801924B8 = sqrtf(3.0f) * left * 8192 - 1.0;
    D_801924B0 = -i * 0x6000;
    D_801924BC = sqrtf(3.0f) * -left * 8192;
    D_801924B4 = D_801924AC - D_801924B0 + 1.0;
    D_801924C0 = D_801924B8 - D_801924BC + 1.0;
    for (j = 1; j >= 0; j--) {
        frame = &gGfxPools[j];
        for (step = gWaveGridPointCount + 5; step >= 0; step--) {
            frame->waterVtx0[step].v.cn[0] = 0xFF;
            frame->waterVtx0[step].v.cn[1] = 0xFF;
            frame->waterVtx0[step].v.cn[2] = 0xFF;
            frame->waterVtx0[step].v.cn[3] = 0xB0;
        }
        if (gPlayers == 2) {
            for (step = gWaveGridPointCount + 5; step >= 0; step--) {
                frame->waterVtx1[step].v.cn[0] = 0xFF;
                frame->waterVtx1[step].v.cn[1] = 0xFF;
                frame->waterVtx1[step].v.cn[2] = 0xFF;
                frame->waterVtx1[step].v.cn[3] = 0xB0;
            }
        }
        /* the vertices on the hexagon's six edges get their own texture point */
        i = gWaveGridRings - 1;
        last = gWaveGridPointCount - 1;
        right = gWaveGridRings;
        right2 = gWaveGridPointCount - gWaveGridRings - 1;
        left2 = gWaveGridPointCount - gWaveGridRings - 2;
        left = gWaveGridRings + 1;
        step = gWaveGridRings + 2;
        for (; i >= 0; i--) {
            frame->waterVtx0[i].v.tc[0] = frame->waterVtx0[i].v.tc[1] = frame->waterVtx0[left].v.tc[0] =
                frame->waterVtx0[left].v.tc[1] = frame->waterVtx0[right].v.tc[0] = frame->waterVtx0[right].v.tc[1] =
                    frame->waterVtx0[right2].v.tc[0] = frame->waterVtx0[right2].v.tc[1] = frame->waterVtx0[left2].v.tc[0] =
                        frame->waterVtx0[left2].v.tc[1] = frame->waterVtx0[last].v.tc[0] = frame->waterVtx0[last].v.tc[1] =
                            0x400;
            left += step;
            right += step;
            right2 -= step;
            left2 -= step;
            last--;
            step++;
        }
        frame->waterVtx0[gWaterMeshCorners[1]].v.tc[0] = frame->waterVtx0[gWaterMeshCorners[1]].v.tc[1] =
            frame->waterVtx0[gWaterMeshCorners[2]].v.tc[0] = frame->waterVtx0[gWaterMeshCorners[2]].v.tc[1] =
                frame->waterVtx0[gWaterMeshCorners[3]].v.tc[0] = frame->waterVtx0[gWaterMeshCorners[3]].v.tc[1] =
                    frame->waterVtx0[gWaterMeshCorners[4]].v.tc[0] = frame->waterVtx0[gWaterMeshCorners[4]].v.tc[1] =
                        frame->waterVtx0[gWaterMeshCorners[5]].v.tc[0] = frame->waterVtx0[gWaterMeshCorners[5]].v.tc[1] =
                            frame->waterVtx0[gWaterMeshCorners[6]].v.tc[0] = frame->waterVtx0[gWaterMeshCorners[6]].v.tc[1] = 0x400;
        if (gPlayers == 2) {
            i = gWaveGridRings - 1;
            last = gWaveGridPointCount - 1;
            right = gWaveGridRings;
            right2 = gWaveGridPointCount - gWaveGridRings - 1;
            left2 = gWaveGridPointCount - gWaveGridRings - 2;
            left = gWaveGridRings + 1;
            step = gWaveGridRings + 2;
            for (; i >= 0; i--) {
                frame->waterVtx1[i].v.tc[0] = frame->waterVtx1[i].v.tc[1] = frame->waterVtx1[left].v.tc[0] =
                    frame->waterVtx1[left].v.tc[1] = frame->waterVtx1[right].v.tc[0] = frame->waterVtx1[right].v.tc[1] =
                        frame->waterVtx1[right2].v.tc[0] = frame->waterVtx1[right2].v.tc[1] =
                            frame->waterVtx1[left2].v.tc[0] = frame->waterVtx1[left2].v.tc[1] =
                                frame->waterVtx1[last].v.tc[0] = frame->waterVtx1[last].v.tc[1] = 0x400;
                left += step;
                right += step;
                right2 -= step;
                left2 -= step;
                last--;
                step++;
            }
            frame->waterVtx1[gWaterMeshCorners[1]].v.tc[0] = frame->waterVtx1[gWaterMeshCorners[1]].v.tc[1] =
                frame->waterVtx1[gWaterMeshCorners[2]].v.tc[0] = frame->waterVtx1[gWaterMeshCorners[2]].v.tc[1] =
                    frame->waterVtx1[gWaterMeshCorners[3]].v.tc[0] = frame->waterVtx1[gWaterMeshCorners[3]].v.tc[1] =
                        frame->waterVtx1[gWaterMeshCorners[4]].v.tc[0] = frame->waterVtx1[gWaterMeshCorners[4]].v.tc[1] =
                            frame->waterVtx1[gWaterMeshCorners[5]].v.tc[0] = frame->waterVtx1[gWaterMeshCorners[5]].v.tc[1] =
                                frame->waterVtx1[gWaterMeshCorners[6]].v.tc[0] = frame->waterVtx1[gWaterMeshCorners[6]].v.tc[1] = 0x400;
        }
    }
}

/* The vertices of the water from the grid. The rim stays flat at the water level; inside, the slope picks
   the point of the highlight texture. The six corners are then moved out to gWaterRadius. */
void Water_BuildMesh(s32 viewIdx, Vtx *out) {
    WaterGrid *grid;
    WaveMeshPoint *cell;
    WaveMeshPoint *end;
    Vtx *vtx;
    s32 pad;
    s32 width;
    s32 i;
    s32 dx;
    s32 row;
    f32 x;
    f32 z;
    s32 dz;
    f32 scale;

    grid = &gWaterGrids[viewIdx];
    vtx = out;
    cell = gWaveMeshPoints;
    width = (s32) &gWaveMeshPoints[gWaveGridRings];
    while (cell <= (WaveMeshPoint *) width) {
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        cell++;
        vtx++;
    }
    for (row = 1 - gWaveGridRings; row < 0; row++) {
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        cell++;
        vtx++;
        width = (gWaveGridRings << 1) + row + 1;
        width *= 8;
        end = CELL(cell, ((gWaveGridRings * 2 + row - 2) << 3));
        while (cell <= end) {
            /* the slope between the neighbours gives the point of the texture */
            i = (POINT(BACK(cell, width)))->height;
            i >>= 7;
            dx = (POINT(CELL(cell, width)))->height;
            dx >>= 7;
            dz = (((i + dx) >> 1) - ((POINT(cell + 1))->height >> 7)) * 64;
            dx = (i - dx) * 55;
            scale = 992.0f / sqrtf(dz * dz + dx * dx + 0xC00000);
            vtx->v.tc[0] = (s32) (dz * scale) + 0x400;
            vtx->v.tc[1] = (s32) (dx * scale) + 0x400;
            vtx->v.ob[1] = ((POINT(cell))->height >> 8) + gWaterLevel;
            vtx->v.ob[0] = grid->originX + cell->offsetX;
            vtx->v.ob[2] = cell->offsetZ + grid->originZ;
            vtx++;
            cell++;
        }
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        vtx++;
        cell++;
    }
    vtx->v.ob[0] = grid->originX + cell->offsetX;
    vtx->v.ob[1] = gWaterLevel;
    vtx->v.ob[2] = cell->offsetZ + grid->originZ;
    cell++;
    vtx++;
    end = CELL(cell, ((gWaveGridRings * 2 - 2) << 3));
    while (cell <= end) {
        i = (POINT(BACK(cell, ((gWaveGridRings * 2 + 1) << 3))))->height;
        i >>= 7;
        dx = (POINT(CELL(cell, gWaveGridRings * 2 * 8)))->height;
        dx >>= 7;
        dz = (((i + dx) >> 1) - ((POINT(cell + 1))->height >> 7)) * 64;
        dx = (i - dx) * 55;
        scale = 992.0f / sqrtf(dz * dz + dx * dx + 0xC00000);
        vtx->v.tc[0] = (s32) (dz * scale) + 0x400;
        vtx->v.tc[1] = (s32) (dx * scale) + 0x400;
        vtx->v.ob[1] = ((POINT(cell))->height >> 8) + gWaterLevel;
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        vtx++;
        cell++;
    }
    vtx->v.ob[0] = grid->originX + cell->offsetX;
    vtx->v.ob[1] = gWaterLevel;
    vtx->v.ob[2] = cell->offsetZ + grid->originZ;
    vtx++;
    cell++;
    for (row = 1; row < gWaveGridRings; row++) {
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        cell++;
        vtx++;
        width = (gWaveGridRings << 1) - row;
        width *= 8;
        end = CELL(cell, ((gWaveGridRings * 2 - row - 2) << 3));
        while (cell <= end) {
            i = (POINT(BACK(cell, width - 16)))->height;
            i >>= 7;
            dx = (POINT(CELL(cell, width)))->height;
            dx >>= 7;
            dz = (((i + dx) >> 1) - ((POINT(cell + 1))->height >> 7)) * 64;
            dx = (i - dx) * 55;
            scale = 992.0f / sqrtf(dz * dz + dx * dx + 0xC00000);
            vtx->v.tc[0] = (s32) (dz * scale) + 0x400;
            vtx->v.tc[1] = (s32) (dx * scale) + 0x400;
            vtx->v.ob[1] = ((POINT(cell))->height >> 8) + gWaterLevel;
            vtx->v.ob[0] = grid->originX + cell->offsetX;
            vtx->v.ob[2] = cell->offsetZ + grid->originZ;
            vtx++;
            cell++;
        }
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        vtx++;
        cell++;
    }
    width = (s32) &gWaveMeshPoints[gWaveGridPointCount - 1];
    while (cell <= (WaveMeshPoint *) width) {
        vtx->v.ob[0] = grid->originX + cell->offsetX;
        vtx->v.ob[1] = gWaterLevel;
        vtx->v.ob[2] = cell->offsetZ + grid->originZ;
        cell++;
        vtx++;
    }
    /* move the corners outwards to the edge of the water */
    scale = (f32) gWaterRadius / gWaveGridRadius;
    for (i = 1; i < 7; i++) {
        vtx = &out[gWaterMeshCorners[i + 6]];
        x = vtx->v.ob[0] - out[gWaterMeshCorners[0]].v.ob[0];
        z = vtx->v.ob[2] - out[gWaterMeshCorners[0]].v.ob[2];
        vtx = &out[gWaterMeshCorners[i]];
        vtx->v.ob[0] = out[gWaterMeshCorners[0]].v.ob[0] + (s32) (scale * x);
        vtx->v.ob[2] = out[gWaterMeshCorners[0]].v.ob[2] + (s32) (scale * z);
        vtx->v.ob[1] = gWaterLevel;
    }
    if (grid != gWaterGrids) {
        x = gCameras[1].levelForwardX;
        z = gCameras[1].levelForwardZ;
    } else {
        x = gCameras[0].levelForwardX;
        z = gCameras[0].levelForwardZ;
    }
    scale = (gWaterRadius - gWaveGridRadius) * 0.866f;
    dx = Math_Round(scale * x);
    dz = Math_Round(scale * z);
    for (i = 1; i < 7; i++) {
        vtx = &out[gWaterMeshCorners[i]];
        vtx->v.ob[0] += dx;
        vtx->v.ob[2] += dz;
    }
    i = gWaterMeshCorners[1];
    dx = gWaterMeshCorners[4];
    grid->centerX = (out[i].v.ob[0] + out[dx].v.ob[0]) * 0.5f - grid->snapX;
    grid->centerZ = (out[i].v.ob[2] + out[dx].v.ob[2]) * 0.5f - grid->snapZ;
    grid->radiusSq = gWaterRadius * gWaterRadius;
}

/* the middle of the grid for a camera: ahead of it, starting at the nearest water in the picture */
void Water_FindGridCenter(Camera *view, f32 *outX, f32 *outZ) {
    s32 angle;
    f32 height;
    f32 best;
    f32 half;
    f32 t;
    f32 y;
    f32 leftX;
    f32 leftY;
    f32 leftZ;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 px;
    f32 py;
    f32 pz;
    f32 scale;
    f32 width;
    f32 unused;
    f32 farX;
    f32 farY;
    f32 farZ;

    angle = Math_Round(view->fov / 720.0f * 4096.0f);
    half = view->near * gSinTable[angle & 0xFFF] / gSinTable[(angle + 0x400) & 0xFFF];
    width = half * 320.0f / 240.0f;
    px = view->upY * view->forwardZ - view->upZ * view->forwardY;
    py = view->upZ * view->forwardX - view->upX * view->forwardZ;
    pz = view->upX * view->forwardY - view->upY * view->forwardX;
    scale = view->shiftX + width;
    rightX = scale * px;
    rightY = scale * py;
    rightZ = scale * pz;
    scale = view->shiftX - width;
    leftX = scale * px;
    leftY = scale * py;
    leftZ = scale * pz;
    farX = view->near * view->forwardX;
    farY = view->near * view->forwardY;
    farZ = view->near * view->forwardZ;
    height = gWaterLevel + gSwellHeight - view->eyeY;
    best = view->near * D_801924A8 * 1.732f / 320.0f;
    scale = view->shiftY - half;
    px = view->upX * scale + farX;
    py = view->upY * scale + farY;
    pz = view->upZ * scale + farZ;
    y = py + rightY;
    if (y < -5.0f) {
        t = height / y * ((px + rightX) * view->levelForwardX + (pz + rightZ) * view->levelForwardZ);
        if (t < best) {
            best = t;
        }
    }
    y = py + leftY;
    if (y < -5.0f) {
        t = height / y * ((px + leftX) * view->levelForwardX + (pz + leftZ) * view->levelForwardZ);
        if (t < best) {
            best = t;
        }
    }
    scale = view->shiftY + half;
    px = view->upX * scale + farX;
    py = view->upY * scale + farY;
    pz = view->upZ * scale + farZ;
    y = py + rightY;
    if (y < -5.0f) {
        t = height / y * ((px + rightX) * view->levelForwardX + (pz + rightZ) * view->levelForwardZ);
        if (t < best) {
            best = t;
        }
    }
    y = py + leftY;
    if (y < -5.0f) {
        t = height / y * ((px + leftX) * view->levelForwardX + (pz + leftZ) * view->levelForwardZ);
        if (t < best) {
            best = t;
        }
    }
    t = gWaveGridRadius * 0.866f + best - 32.0f;
    *outX = view->eyeX + t * view->levelForwardX;
    *outZ = view->eyeZ + t * view->levelForwardZ;
}

/* move the grid to a place, run the waves one step (not while paused) and build the vertices */
void Water_UpdateGrid(s32 viewIdx, f32 worldX, f32 worldZ) {
    WaterGrid *grid;
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    f32 gridX;
    f32 gridZ;
    f32 realZ;
    s32 column;
    s32 row;
    WaveMeshCoord *from;
    WaveMeshPoint *to;

    grid = &gWaterGrids[viewIdx];
    x = (s32) (0.57735026f * worldZ + worldX) % 24576;
    i = (x + 0x20) >> 6;
    z = (s32) (1.1547005f * worldZ) % 24576;
    j = (z + 0x20) >> 6;
    gridX = i << 6;
    gridZ = j << 6;
    realZ = z;
    grid->snapX = (gridX - 0.5f * gridZ) - (x - 0.5f * realZ);
    grid->originX = grid->snapX + worldX;
    grid->snapZ = 0.8660254f * gridZ - 0.8660254f * realZ;
    grid->originZ = grid->snapZ + worldZ;
    from = &gWaveMeshCoords[gWaveGridPointCount - 1];
    for (to = &gWaveMeshPoints[gWaveGridPointCount - 1]; from >= gWaveMeshCoords; from--, to--) {
        column = from->column + (i & 0x7F);
        row = from->row + (j + ((i >> 7) << 7) + 0x600) % 384;
        to->cellOffset = (((((column & ~0x7F) + row + 0x600) % 384) << 7) + (column & 0x7F)) * 4;
    }
    if (gRiderControl != 0) {
        Wave_Step();
    }
    if (grid == gWaterGrids) {
        Water_BuildMesh(0, gGfxPool->waterVtx0);
    } else {
        Water_BuildMesh(1, gGfxPool->waterVtx1);
    }
}

/* Once in every frame. On Southern Island the tide falls after each lap. In mode 1 of gSceneKind a single
   wandering disturbance replaces the players. */
void Water_Update(void) {
    static s32 D_800D47C4 = 0;
    static s32 D_800D47C8 = 1;
    static f32 D_800D47CC = 1024.0f;
    static f32 D_800D47D0 = 1024.0f;
    s32 angle;
    f32 x;
    f32 z;

    if (gCourseID == SOUTHERN_ISLAND && gRiderControl != 0 && gScreen == 1) {
        if (gTideLap == 1) {
            if (gWaterLevel >= -99) {
                gWaterLevel--;
            }
        } else if (gTideLap == 2) {
            if (gWaterLevel >= -149) {
                gWaterLevel--;
            }
        }
    }
    if (gSceneKind == 1) {
        if (gScreen != 6) {
            D_800D47C4 = (D_800D47C4 + D_800D47C8 + 0x1000) & 0xFFF;
            D_800D47CC += 51.2 * gSinTable[(D_800D47C4 + 0x400) & 0xFFF];
            D_800D47D0 += 51.2 * gSinTable[D_800D47C4 & 0xFFF];
            if (gWaveGridRadius * gWaveGridRadius < D_800D47CC * D_800D47CC + D_800D47D0 * D_800D47D0) {
                D_800D47C4 = Math_Rand() & 0xFFF;
                D_800D47CC = gSinTable[(D_800D47C4 + 0x400) & 0xFFF] * gWaveGridRadius;
                D_800D47D0 = gSinTable[D_800D47C4 & 0xFFF] * gWaveGridRadius;
                D_800D47C4 = Math_Rand() & 0xFFF;
                D_800D47C8 = (s32) ((Math_Rand() & 0x3FFF) * 14.0f / 16383.0) - 7;
            }
            Wave_SetHeight(D_800D47CC, D_800D47D0, -50);
        }
        Water_UpdateGrid(0, 0.0f, 0.0f);
    } else {
        if (gPlayers == 2) {
            Water_FindGridCenter(&gCameras[1], &x, &z);
            Water_UpdateGrid(1, x, z);
        }
        Water_FindGridCenter(&gCameras[0], &x, &z);
        Water_UpdateGrid(0, x, z);
    }
}
