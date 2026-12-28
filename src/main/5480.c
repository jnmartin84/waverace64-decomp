#include "common.h"

/* a point of a body */
typedef struct BodyPoint {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 moveX;                           /* movement in one frame; the correction while Body_Step runs */
    /* 0x10 */ f32 moveY;
    /* 0x14 */ f32 moveZ;
    /* 0x18 */ f32 slide;                           /* share of the sideways movement it keeps, 0 to 1 */
    /* 0x1C */ s32 flags;                           /* 1: under water */
} BodyPoint;                                        /* size = 0x20 */

/* a spring between two points and its rest length */
typedef struct BodySpring {
    /* 0x0 */ BodyPoint *pointA;
    /* 0x4 */ BodyPoint *pointB;
    /* 0x8 */ f32 restLength;
} BodySpring;                                       /* size = 0xC */

/* points held together by springs; the start of a craft is one */
typedef struct Body {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 slideMin;
    /* 0x08 */ f32 slideMax;
    /* 0x0C */ f32 stepScale;                       /* part of the movement that is made in one frame */
    /* 0x10 */ s32 unk10[4];
    /* 0x20 */ f32 softness;                        /* the larger, the less a spring corrects at once */
    /* 0x24 */ s32 iterations;                      /* turns of the springs in one frame */
    /* 0x28 */ s32 lastPoint;                       /* index of the last point */
    /* 0x2C */ s32 lastSpring;                      /* index of the last spring */
    /* 0x30 */ BodyPoint *points;
    /* 0x34 */ BodySpring *springs;
    /* 0x38 */ f32 *firstLengths;                   /* first length of each spring */
    /* 0x3C */ f32 shortestLength;
    /* 0x40 */ f32 longestLength;
    /* 0x44 */ f32 posX;                            /* centre */
    /* 0x48 */ f32 posY;
    /* 0x4C */ f32 posZ;
    /* 0x50 */ f32 moveX;                           /* movement of the centre */
    /* 0x54 */ f32 moveY;
    /* 0x58 */ f32 moveZ;
    /* 0x5C */ f32 moveDirX;                        /* its direction */
    /* 0x60 */ f32 moveDirY;
    /* 0x64 */ f32 moveDirZ;
    /* 0x68 */ f32 speed;                           /* its length */
} Body;

typedef struct Vec_80158450 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec_80158450;                                     /* size = 0xC */

typedef struct PadState {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 pressed;
    /* 0x4 */ u16 released;
    /* 0x6 */ u16 lastButtons;
    /* 0x8 */ s8 stickX;
    /* 0x9 */ s8 stickY;
} PadState;                                   /* size = 0xA */

/* a dot of the picture, in pixels */
typedef struct GridDot {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 firstX;
    /* 0x0C */ s32 firstY;
    /* 0x10 */ s32 offsetX;
    /* 0x14 */ s32 offsetY;
    /* 0x18 */ s32 anchorDistance;
    /* 0x1C */ s32 pullerDistance;
} GridDot;                                          /* size = 0x20 */

/* one frame's display list and vertices */
typedef struct GfxPool {
    /* 0x00000 */ Gfx unk0[0x1FC1];
    /* 0x0FE08 */ Vtx screenGridVtx[0x3F6];
    /* 0x13D68 */ Gfx unk13D68[0xA50];
} GfxPool;                                   /* size = 0x18FE8 */

extern s32 gFrameBufferMode;
extern Mtx gScreenGridOrthoMtx;
extern Mtx gScreenGridMtx;
extern s16 D_8011F8AA;
extern GfxPool gGfxPools[2];
extern GfxPool *gGfxPool;
extern s32 gRetraceCount;
extern PadState gPads[4];
extern s32 gPadPorts[4];
extern f32 gSinTable[0x1000];

#define SIN(x) gSinTable[(x) & 0xFFF]
#define COS(x) gSinTable[((x) + 0x400) & 0xFFF]

u32 gGridColorIndex = 0;
s32 gGridColorTimer = 0;
/* pairs of 16-bit fill colours */
u32 gGridColors[6] = { 0x31493149, 0x310B310B, 0x218B218B, 0x29892989, 0x214D214D, 0x290D290D };

/* .bss, 0x80158450-0x8016042F; the last variable is a static of DotGrid_Update */
Vec_80158450 gBodyOldPositions[17];
GridDot gGridDots[0x3F6];
GridDot gGridAnchor;                                /* the dots near it stay where they are */
GridDot gGridPuller;                                /* the point that pulls the dots or pushes them away */

extern Gfx segment1_dl_0140[];
extern Gfx segment1_dl_01E0[];


/* set how much of a sideways movement each point keeps, from slideMin at the given place to slideMax at the
   point that is farthest from it */
void Body_SetSlide(Body *body, f32 x, f32 y, f32 z) {
    f32 dist[15];
    f32 max;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scale;
    s32 i;

    max = 0.0f;
    for (i = body->lastPoint; i >= 0; i--) {
        dx = body->points[i].posX - x;
        dy = body->points[i].posY - y;
        dz = body->points[i].posZ - z;
        dist[i] = sqrtf(dx * dx + dy * dy + dz * dz);
        if (max < dist[i]) {
            max = dist[i];
        }
    }
    scale = (body->slideMax - body->slideMin) / max;
    for (i = body->lastPoint; i >= 0; i--) {
        body->points[i].slide = dist[i] * scale + body->slideMin;
    }
}

/* set the springs' rest lengths from their first lengths and the softness */
void Body_ScaleSprings(Body *body) {
    BodySpring *spring;
    f32 *length;
    f32 scale;

    scale = 0.5f / (body->softness * (u32) (body->lastPoint - 1) + 1.0f);
    spring = &body->springs[body->lastSpring];
    length = &body->firstLengths[body->lastSpring];
    while (spring >= body->springs) {
        spring->restLength = *length * scale;
        spring--;
        length--;
    }
}

/* take the distances between the points as the springs' first lengths, and set the rest lengths from them */
void Body_MeasureSprings(Body *body) {
    BodySpring *spring;
    BodyPoint *a;
    BodyPoint *b;
    f32 *length;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;

    scale = 0.5f / (body->softness * (u32) (body->lastPoint - 1) + 1.0f);
    body->shortestLength = 99999.9f;
    body->longestLength = 0.0f;
    spring = &body->springs[body->lastSpring];
    length = &body->firstLengths[body->lastSpring];
    while (spring >= body->springs) {
        a = spring->pointA;
        b = spring->pointB;
        dx = b->posX - a->posX;
        dy = b->posY - a->posY;
        dz = b->posZ - a->posZ;
        *length = sqrtf(dx * dx + dy * dy + dz * dz);
        if (*length < body->shortestLength) {
            body->shortestLength = *length;
        }
        if (body->longestLength < *length) {
            body->longestLength = *length;
        }
        spring->restLength = *length * scale;
        spring--;
        length--;
    }
}

/* put a spring between every two of the points `first` to `last`, starting at the body's first spring */
void Body_ConnectPoints(Body *body, s32 first, s32 last) {
    BodySpring *spring;
    s32 i;
    s32 j;

    spring = body->springs;
    for (i = first; i <= last - 1; i++) {
        for (j = i + 1; j <= last; j++) {
            spring->pointA = &body->points[i];
            spring->pointB = &body->points[j];
            spring++;
        }
    }
}

/* stop a body and find its middle */
void Body_Reset(Body *body) {
    BodyPoint *point;
    f32 x;
    f32 y;
    f32 z;
    f32 count;

    x = y = z = 0.0f;
    body->speed = body->moveX = body->moveY = body->moveZ = body->moveDirX = body->moveDirY = body->moveDirZ = 0.0f;
    point = &body->points[body->lastPoint];
    while (point >= body->points) {
        point->moveX = point->moveY = point->moveZ = 0.0f;
        point->flags = 0;
        x += point->posX;
        y += point->posY;
        z += point->posZ;
        point--;
    }
    count = (u32) (body->lastPoint + 1);
    body->posX = x / count;
    body->posY = y / count;
    body->posZ = z / count;
}

/* one frame of a body: move the points, then `iterations` times let every spring pull or push its two points
   towards its length. The new movement of a point is what it really moved; of the part across the
   direction of the whole body only the share `slide` is kept. At the end find the middle of the body, its
   movement, direction and speed. */
void Body_Step(Body *body) {
    f32 scale;
    f32 temp;
    f32 x;
    f32 y;
    f32 z;
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 w;
    BodyPoint *point;
    BodyPoint *other;
    BodySpring *spring;
    Vec_80158450 *old;
    s32 i;

    scale = body->stepScale;
    point = &body->points[body->lastPoint];
    old = &gBodyOldPositions[body->lastPoint];
    while (point >= body->points) {
        point->posX = (old->x = point->posX) + scale * point->moveX;
        point->posY = (old->y = point->posY) + scale * point->moveY;
        point->posZ = (old->z = point->posZ) + scale * point->moveZ;
        point--;
        old--;
    }
    scale = 0.5f / (body->softness * (u32) (body->lastPoint - 1) + 1.0f);
    for (i = body->iterations; i != 0; i--) {
        point = &body->points[body->lastPoint];
        while (point >= body->points) {
            point->moveX = point->moveY = point->moveZ = 0.0f;
            point--;
        }
        spring = &body->springs[body->lastSpring];
        while (spring >= body->springs) {
            point = spring->pointA;
            other = spring->pointB;
            dx = other->posX - point->posX;
            dy = other->posY - point->posY;
            dz = other->posZ - point->posZ;
            temp = spring->restLength / sqrtf(dx * dx + dy * dy + dz * dz) - scale;
            other->moveX += (dx *= temp);
            other->moveY += (dy *= temp);
            other->moveZ += (dz *= temp);
            point->moveX -= dx;
            point->moveY -= dy;
            point->moveZ -= dz;
            spring--;
        }
        point = &body->points[body->lastPoint];
        while (point >= body->points) {
            point->posX += point->moveX;
            point->posY += point->moveY;
            point->posZ += point->moveZ;
            point--;
        }
    }
    x = y = z = 0;
    point = &body->points[body->lastPoint];
    old = &gBodyOldPositions[body->lastPoint];
    while (point >= body->points) {
        x += (dx = point->posX);
        dx -= old->x;
        y += (dy = point->posY);
        dy -= old->y;
        z += (dz = point->posZ);
        dz -= old->z;
        temp = (1.0f - (w = point->slide)) * (dx * body->moveDirX + dy * body->moveDirY + dz * body->moveDirZ);
        point->moveX = body->moveDirX * temp + w * dx;
        point->moveY = body->moveDirY * temp + w * dy;
        point->moveZ = body->moveDirZ * temp + w * dz;
        point--;
        old--;
    }
    temp = (u32) (body->lastPoint + 1);
    oldX = body->posX;
    body->moveX = dx = (body->posX = x / temp) - oldX;
    oldY = body->posY;
    body->moveY = dy = (body->posY = y / temp) - oldY;
    oldZ = body->posZ;
    body->moveZ = dz = (body->posZ = z / temp) - oldZ;
    if ((temp = dx * dx + dy * dy + dz * dz) != 0) {
        w = sqrtf(temp);
        body->speed = w;
        body->moveDirX = dx / w;
        body->moveDirY = dy / w;
        body->moveDirZ = dz / w;
    } else {
        body->moveDirZ = 0;
        body->moveDirY = 0;
        body->moveDirX = 0;
        body->speed = 0;
    }
}

void func_8004B680(void) {
}

void func_8004B688(void) {
}

void func_8004B690(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {

}

void func_8004B6A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {

}

void func_8004B6B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {

}

void func_8004B6CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {

}

/* choose new places for the anchor and the puller, put the dots back and measure the distance of every dot to both */
void DotGrid_Start(void) {
    s32 i;
    s32 dx;
    s32 dy;
    GridDot *dot;

    if (gFrameBufferMode == 1) {
        gGridAnchor.x = ((Math_Rand() >> 16) * 0x260 >> 16) - 0x90;
        gGridPuller.x = ((Math_Rand() >> 16) * 0x260 >> 16) - 0x90;
        gGridAnchor.y = ((Math_Rand() >> 16) * 0x190 >> 16) - 0x50;
        gGridPuller.y = ((Math_Rand() >> 16) * 0x190 >> 16) - 0x50;
    } else {
        gGridAnchor.x = ((Math_Rand() & 0x3FFF) * 0x130 >> 14) + 8;
        gGridAnchor.y = ((Math_Rand() & 0x3FFF) * 0xC8 >> 14) + 0x14;
        do {
            gGridPuller.x = ((Math_Rand() & 0x3FFF) * 0x130 >> 13) - 0x90;
            gGridPuller.y = ((Math_Rand() & 0x3FFF) * 0xC8 >> 13) - 0x50;
        } while (gGridPuller.x >= 8 && gGridPuller.x < 0x138 && gGridPuller.y >= 0x14 && gGridPuller.y < 0xDC);
    }
    for (i = 0; i < 0x3F6; i++) {
        gGridDots[i].x = i % 39 * 8 + 8;
        gGridDots[i].y = i / 39 * 8 + 0x14;
    }
    for (i = 0; i < 0x3F6; i++) {
        gGridDots[i].firstX = gGridDots[i].x;
        gGridDots[i].firstY = gGridDots[i].y;
        gGridDots[i].offsetY = gGridDots[i].offsetX = 0;
    }
    gGridAnchor.firstX = gGridAnchor.x;
    gGridAnchor.firstY = gGridAnchor.y;
    gGridAnchor.offsetX = gGridAnchor.offsetY = 0;
    gGridPuller.firstX = gGridPuller.x;
    gGridPuller.firstY = gGridPuller.y;
    gGridPuller.offsetX = gGridPuller.offsetY = 0;
    for (i = 0; i < 0x3F6; i++) {
        dx = gGridDots[i].firstX - gGridAnchor.firstX;
        dy = gGridDots[i].firstY - gGridAnchor.firstY;
        gGridDots[i].anchorDistance = sqrtf(dx * dx + dy * dy) + 0.5;
        dx = gGridDots[i].firstX - gGridPuller.firstX;
        dy = gGridDots[i].firstY - gGridPuller.firstY;
        gGridDots[i].pullerDistance = sqrtf(dx * dx + dy * dy) + 0.5;
    }
}

/* set up the vertices of the picture (39 by 26 dots, 8 apart) and the matrices to draw it with */
void DotGrid_Init(void) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    Vtx *vtx;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x3F6; i++) {
            vtx = &gGfxPools[j].screenGridVtx[i];
            x = i % 39 * 8;
            y = i / 39 * 8;
            gGfxPools[j].screenGridVtx[i].v.ob[0] = x + 8;
            gGfxPools[j].screenGridVtx[i].v.ob[1] = y + 0x14;
            gGfxPools[j].screenGridVtx[i].v.ob[2] = 0;
            gGfxPools[j].screenGridVtx[i].v.tc[0] = x * 0x59 + 0x2F4;
            gGfxPools[j].screenGridVtx[i].v.tc[1] = y * 0x59 + 0x720;
            if (i % 39 == 38) {
                vtx->v.tc[0] -= 0xDE;
            }
            if (i / 39 == 25) {
                vtx->v.tc[1] -= 0xDE;
            }
            if (j == 0) {
                vtx->v.cn[0] = Math_Rand() & 0xFF;
                vtx->v.cn[1] = Math_Rand() & 0xFF;
                vtx->v.cn[2] = Math_Rand() & 0xFF;
            } else {
                vtx->v.cn[0] = gGfxPools[0].screenGridVtx[i].v.cn[0];
                vtx->v.cn[1] = gGfxPools[0].screenGridVtx[i].v.cn[1];
                vtx->v.cn[2] = gGfxPools[0].screenGridVtx[i].v.cn[2];
            }
            vtx->v.cn[3] = 0xFF;
        }
    }
    guOrtho(&gScreenGridOrthoMtx, -160.0f, 160.0f, -120.0f, 120.0f, 0.0f, 2.0f, 1.0f);
    guTranslate(&gScreenGridMtx, -160.0f, 120.0f, -1.0f);
    D_8011F8AA = -1;
    DotGrid_Start();
}

/* fill with one of the six background colours; no code calls it */
Gfx *DotGrid_FillBackground(Gfx *gfx) {
    gSPDisplayList(gfx++, segment1_dl_0140);
    gDPSetFillColor(gfx++, gGridColors[gGridColorIndex]);
    gSPDisplayList(gfx++, segment1_dl_01E0);
    return gfx;
}

/* move the dots. The puller goes round in a small circle, or follows the stick while the R button is held;
   every dot moves towards it or away from it, the more the nearer it is. When 300 is reached in the count
   of gRetraceCount, or when R is pressed, a new pair of places is chosen. The up button of the cross stops
   the circle or starts it again. No code calls it. */
void DotGrid_Update(void) {
    static s32 sPushAway = 0;
    static s32 sFrames = 0;
    static f32 sRadius = 6.0f;
    static u16 sIsMoving = 1;
    static s32 sLastTime;
    Vtx *vtx;
    s32 i;
    s32 dx;
    s32 dy;
    s32 move;
    s32 dist;
    f32 scale;
    s32 angle;

    if (gPads[gPadPorts[0]].pressed & 0x800) {
        sIsMoving ^= 1;
    }
    if (gPads[gPadPorts[0]].pressed & 0x10) {
        DotGrid_Start();
        sPushAway ^= 1;
    }
    if (gPads[gPadPorts[0]].held & 0x10) {
        gGridPuller.offsetX = gPads[gPadPorts[0]].stickX * 5;
        gGridPuller.offsetY = gPads[gPadPorts[0]].stickY * -5;
    } else {
        sFrames = sFrames + gRetraceCount - sLastTime;
        sLastTime = gRetraceCount;
        if (sFrames > 300) {
            gGridColorTimer++;
            if (gGridColorTimer == 7) {
                gGridColorIndex = (Math_Rand() & 0xFFFF) * 6 >> 16;
                gGridColorTimer = 0;
            }
            sFrames = 0;
            DotGrid_Start();
            sPushAway ^= 1;
            if (gFrameBufferMode == 1) {
                sRadius = (Math_Rand() >> 16) * 50 / 65536.0 + 50.0;
            } else {
                sRadius = (Math_Rand() >> 16) * 5 / 65536.0 + 7.0;
            }
        }
        angle = gRetraceCount;
        angle *= 8;
        gGridPuller.offsetX = COS(angle) * sRadius;
        gGridPuller.offsetY = SIN(angle) * sRadius;
        if (sIsMoving == 0) {
            gGridPuller.offsetX = gGridPuller.offsetY = 0;
        }
    }
    gGridPuller.x = gGridPuller.firstX + gGridPuller.offsetX;
    gGridPuller.y = gGridPuller.firstY + gGridPuller.offsetY;
    for (i = 0; i < 0x3F6; i++) {
        vtx = &gGfxPool->screenGridVtx[i];
        dx = gGridPuller.offsetX;
        dy = gGridPuller.offsetY;
        move = sqrtf(dx * dx + dy * dy) + 0.5;
        dx = gGridPuller.x - gGridDots[i].firstX;
        dy = gGridPuller.y - gGridDots[i].firstY;
        dist = sqrtf(dx * dx + dy * dy) + 0.5;
        scale = (gGridDots[i].anchorDistance + gGridDots[i].pullerDistance) * dist;
        if (scale != 0.0f) {
            scale = gGridDots[i].anchorDistance * move / scale;
            if (sPushAway != 0) {
                gGridDots[i].offsetX = 0.5 - dx * scale;
                gGridDots[i].offsetY = 0.5 - dy * scale;
            } else {
                gGridDots[i].offsetX = dx * scale + 0.5;
                gGridDots[i].offsetY = dy * scale + 0.5;
            }
        }
        vtx->v.ob[0] = gGridDots[i].x = gGridDots[i].firstX + gGridDots[i].offsetX;
        vtx->v.ob[1] = gGridDots[i].y = gGridDots[i].firstY + gGridDots[i].offsetY;
    }
}
