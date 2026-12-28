#include "common.h"

/* one wall of the course, seen from above: a start point, the normal on the side of the water, the direction
   and the length. The grid lists the numbers of the walls near each cell, closed by zero. */
typedef struct Wall {
    /* 0x00 */ f32 startX;
    /* 0x04 */ f32 startZ;
    /* 0x08 */ f32 normalX;
    /* 0x0C */ f32 normalZ;
    /* 0x10 */ f32 dirX;
    /* 0x14 */ f32 dirZ;
    /* 0x18 */ f32 length;
    /* 0x1C */ s32 unk1C;
} Wall;                                    /* size = 0x20 */

typedef struct BodyPoint {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 velX;
    /* 0x10 */ f32 velY;
    /* 0x14 */ f32 velZ;
    /* 0x18 */ f32 slide;
    /* 0x1C */ f32 unk1C;
} BodyPoint;                                   /* size = 0x20 */

typedef struct Body {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 lastPoint;
    /* 0x2C */ s32 lastSpring;
    /* 0x30 */ BodyPoint *points;
} Body;

typedef struct Struct_80051740 {
    /* 0x0000 */ u8 pad0[0xC44];
    /* 0x0C44 */ f32 wallHit;
    /* 0x0C48 */ u8 padC48[0x15B4 - 0xC48];
    /* 0x15B4 */ f32 hitNormalX;
    /* 0x15B8 */ f32 hitNormalY;
    /* 0x15BC */ f32 hitNormalZ;
} Struct_80051740;

/* .bss, 0x801924F0-0x8019253F: the grid of walls. Course_Load (main/2C670) fills it. */
s32 gWallGridZFirst;
s32 gWallGridMinX;
s32 gWallGridMaxX; /* written by main/2C670, never read */
s32 gWallGridSizeX;
s32 gWallGridMinZ;
s32 gWallGridMaxZ; /* the same */
s32 gWallGridSizeZ;
s32 gWallGridCountX; /* the same */
s32 gWallGridCountShiftX;
s32 gWallGridCountZ; /* the same */
s32 gWallGridCountShiftZ;
s32 gWallGridCellSizeX; /* the same */
s32 gWallGridCellShiftX;
s32 gWallGridCellSizeZ; /* the same */
s32 gWallGridCellShiftZ;
f32 D_8019252C; /* the same */
s16 (*gWallGridCells)[];
u8 *gWallGridLists;
Wall (*gWalls)[];

/* Keep the points of a body out of the walls. A point up to 16 units behind a wall and still moving into it
   loses that part of its movement, and the first twelve points are moved out together. The hardest impact
   and the normal of its wall are left in the craft. temp is in turn the place along the wall, the speed
   into it and the way out along x; depth ends as the way out along z. */
void Collision_PushBodyFromWalls(Struct_80051740 *craft, Body *body) {
    BodyPoint *point;
    BodyPoint *moved;
    Wall *wall;
    s16 *cell;
    u8 *wallNum;
    s32 offsetX;
    s32 offsetZ;
    f32 depth;
    f32 temp;

    for (point = body->points + body->lastPoint; (u32)point >= (u32)body->points; point--) {
        offsetX = (s32) point->posX - gWallGridMinX;
        if (offsetX < 0 || offsetX >= gWallGridSizeX) {
            continue;
        }
        offsetZ = (s32) point->posZ - gWallGridMinZ;
        if (offsetZ < 0 || offsetZ >= gWallGridSizeZ) {
            continue;
        }
        if (gWallGridZFirst != 0) {
            cell = &(*gWallGridCells)[(offsetZ >> gWallGridCellShiftZ) | ((offsetX >> gWallGridCellShiftX) << gWallGridCountShiftZ)];
        } else {
            cell = &(*gWallGridCells)[(offsetX >> gWallGridCellShiftX) | ((offsetZ >> gWallGridCellShiftZ) << gWallGridCountShiftX)];
        }
        for (wallNum = &gWallGridLists[*cell]; *wallNum != 0; wallNum++) {
            wall = &(*gWalls)[*wallNum];
            depth = (wall->startX - point->posX) * wall->normalX + (wall->startZ - point->posZ) * wall->normalZ;
            if (depth > 0.0f && depth < 16.0f) {
                temp = (point->posX - wall->startX) * wall->dirX + (point->posZ - wall->startZ) * wall->dirZ;
                if (temp > 0.0f && temp < wall->length) {
                    temp = -point->velX * wall->normalX - point->velZ * wall->normalZ;
                    if (temp > 0.0f) {
                        if (craft->wallHit < temp) {
                            craft->wallHit = temp;
                            craft->hitNormalX = wall->normalX;
                            craft->hitNormalY = 0;
                            craft->hitNormalZ = wall->normalZ;
                        }
                        point->velX += temp * wall->normalX;
                        point->velZ += temp * wall->normalZ;
                        temp = wall->normalX * depth;
                        depth = wall->normalZ * depth;
                        for (moved = body->points; moved < &body->points[12]; moved++) {
                            moved->posX += temp;
                            moved->posZ += depth;
                        }
                    }
                }
            }
        }
    }
}

/* Move a point out of every wall it is up to 32 units behind; returns 1 if there was one. No code calls it. */
s32 Collision_PushPointFromWalls(f32 *posX, f32 *posZ) {
    s32 offsetX;
    s32 offsetZ;
    s32 hit;
    s16 *cell;
    u8 *wallNum;
    Wall *wall;
    f32 depth;
    f32 along;

    offsetX = (s32) *posX - gWallGridMinX;
    if (offsetX < 0 || offsetX >= gWallGridSizeX) {
        return 0;
    }
    offsetZ = (s32) *posZ - gWallGridMinZ;
    if (offsetZ < 0 || offsetZ >= gWallGridSizeZ) {
        return 0;
    }
    if (gWallGridZFirst != 0) {
        cell = &(*gWallGridCells)[(offsetZ >> gWallGridCellShiftZ) | ((offsetX >> gWallGridCellShiftX) << gWallGridCountShiftZ)];
    } else {
        cell = &(*gWallGridCells)[(offsetX >> gWallGridCellShiftX) | ((offsetZ >> gWallGridCellShiftZ) << gWallGridCountShiftX)];
    }
    hit = 0;
    for (wallNum = &gWallGridLists[*cell]; *wallNum != 0; wallNum++) {
        wall = &(*gWalls)[*wallNum];
        depth = (wall->startX - *posX) * wall->normalX + (wall->startZ - *posZ) * wall->normalZ;
        if (depth > 0.0f && depth < 32.0f) {
            along = (*posX - wall->startX) * wall->dirX + (*posZ - wall->startZ) * wall->dirZ;
            if (along > 0.0f && along < wall->length) {
                hit = 1;
                *posX += depth * wall->normalX;
                *posZ += depth * wall->normalZ;
            }
        }
    }
    return hit;
}

/* How far a point is behind a wall, up to 32 units, and the normal of that wall; 0 if it is behind none. */
f32 Collision_TestWalls(f32 posX, f32 posZ, f32 *normalX, f32 *normalZ) {
    s32 offsetX;
    s32 offsetZ;
    s16 *cell;
    u8 *wallNum;
    Wall *wall;
    f32 depth;
    f32 along;

    offsetX = (s32) posX - gWallGridMinX;
    if (offsetX < 0 || offsetX >= gWallGridSizeX) {
        return 0.0f;
    }
    offsetZ = (s32) posZ - gWallGridMinZ;
    if (offsetZ < 0 || offsetZ >= gWallGridSizeZ) {
        return 0.0f;
    }
    if (gWallGridZFirst != 0) {
        cell = &(*gWallGridCells)[(offsetZ >> gWallGridCellShiftZ) | ((offsetX >> gWallGridCellShiftX) << gWallGridCountShiftZ)];
    } else {
        cell = &(*gWallGridCells)[(offsetX >> gWallGridCellShiftX) | ((offsetZ >> gWallGridCellShiftZ) << gWallGridCountShiftX)];
    }
    for (wallNum = &gWallGridLists[*cell]; *wallNum != 0; wallNum++) {
        wall = &(*gWalls)[*wallNum];
        depth = (wall->startX - posX) * wall->normalX + (wall->startZ - posZ) * wall->normalZ;
        if (depth > 0.0f && depth < 32.0f) {
            along = (posX - wall->startX) * wall->dirX + (posZ - wall->startZ) * wall->dirZ;
            if (along > 0.0f && along < wall->length) {
                *normalX = wall->normalX;
                *normalZ = wall->normalZ;
                return depth;
            }
        }
    }
    return 0.0f;
}
