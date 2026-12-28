#include "common.h"

/* Contact with the collision grid of the course. main/2C670 (Course_Load) builds the grid. */

/* One collision point: position, then the movement that the contact functions correct. */
struct S_80192690_f_F0 {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 velX;
    f32 velY;
    f32 velZ;
    f32 crossKeep;
    f32 flags;
};

struct S_80192690_f {
    char pad0[0xC4C];
    f32 groundHit;
    char padC50[0x964];
    f32 hitNormalX;
    f32 hitNormalY;
    f32 hitNormalZ;
};

/* A body made of twelve or more points; lastPoint is the number of the last one tested. */
struct S_8007F030 {
    char pad0[0x28];
    s32 lastPoint;
    char pad2C[4];
    struct S_80192690_f_F0 *points;
};

/* One triangle of the ground or of a fixed part of the course. The normal points out of it. edge0, edge1 and
   edge2 lie in its plane at a right angle to its edges; the first two edges meet in the corner. The cells of the
   grid hold lists of triangle numbers, counted from 1 and closed by zero. */
struct CollisionTriangle {
    f32 cornerX;
    f32 cornerY;
    f32 cornerZ;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    f32 edge0X;
    f32 edge0Y;
    f32 edge0Z;
    f32 edge1X;
    f32 edge1Y;
    f32 edge1Z;
    f32 edge2X;
    f32 edge2Y;
    f32 edge2Z;
    f32 edge2Limit;
};
/* .bss, 0x801C3B40-0x801C3B8F. main/2C670 (Course_Load) fills it in; the words without a reader
   here are written only. */
s16 gTriangleGridZFirst;
s32 gTriangleGridMinX;
s32 gTriangleGridMaxX;
s32 gTriangleGridSizeX;
s32 gTriangleGridMinZ;
s32 gTriangleGridMaxZ;
s32 gTriangleGridSizeZ;
s32 gTriangleGridCountX;
s32 gTriangleGridCountShiftX;
s32 gTriangleGridCountZ;
s32 gTriangleGridCountShiftZ;
s32 gTriangleGridCellSizeX;
s32 gTriangleGridCellShiftX;
s32 gTriangleGridCellSizeZ;
s32 gTriangleGridCellShiftZ;
u16 *gTriangleGridCells;
u16 *gTriangleGridLists;
struct CollisionTriangle *gTriangles;

/* Keep the points of a body out of the ground and the fixed parts of the course. A point up to 16 units under
   a triangle and still moving into it loses that part of its movement, and the first twelve points are
   moved out together. The hardest impact and the normal of its triangle are left in the craft. x, y and z
   go from the point to the corner, later along the way out; z is the speed into the triangle in between. */
void Collision_PushBodyFromTriangles(struct S_80192690_f *craft, struct S_8007F030 *body) {
    struct S_80192690_f_F0 *point;
    struct S_80192690_f_F0 *moved;
    s32 offsetX;
    s32 offsetZ;
    s32 triangleNum;
    u16 *cell;
    u16 *list;
    struct CollisionTriangle *triangle;
    f32 x;
    f32 y;
    f32 z;
    f32 depth;

    for (point = &body->points[body->lastPoint]; (u32) point >= (u32) body->points; point--) {
        offsetX = (s32) point->posX - gTriangleGridMinX;
        if ((offsetX < 0) || (offsetX >= gTriangleGridSizeX)) {
            continue;
        }
        offsetZ = (s32) point->posZ - gTriangleGridMinZ;
        if ((offsetZ < 0) || (offsetZ >= gTriangleGridSizeZ)) {
            continue;
        }
        if (gTriangleGridZFirst != 0) {
            cell = (u16 *) ((s32) gTriangleGridCells + ((offsetZ >> gTriangleGridCellShiftZ) | ((offsetX >> gTriangleGridCellShiftX) << gTriangleGridCountShiftZ)) * 2);
        } else {
            cell = (u16 *) ((s32) gTriangleGridCells + ((offsetX>> gTriangleGridCellShiftX) | ((offsetZ >> gTriangleGridCellShiftZ) << gTriangleGridCountShiftX)) * 2);
        }
        list = gTriangleGridLists + *cell;
        while ((triangleNum = *++list) != 0) {
            triangleNum--;
            triangle = gTriangles + triangleNum;
            x = triangle->cornerX - point->posX;
            y = triangle->cornerY - point->posY;
            z = triangle->cornerZ - point->posZ;
            if (triangle->edge0X * x + y * triangle->edge0Y + z * triangle->edge0Z < 0.0f) {
                continue;
            }
            if (triangle->edge1X * x + y * triangle->edge1Y + z * triangle->edge1Z < 0.0f) {
                continue;
            }
            depth = triangle->edge2X * x + y * triangle->edge2Y + z * triangle->edge2Z;
            if ((depth >= 0.0f) || (depth < triangle->edge2Limit)) {
                continue;
            }
            depth = triangle->normalX * x + y * triangle->normalY + z * triangle->normalZ;
            if ((depth < 0.0f) || (depth > 16.0f)) {
                continue;
            }
            z = -point->velX * triangle->normalX - point->velY * triangle->normalY - point->velZ * triangle->normalZ;
            if (z <= 0.0f) {
                continue;
            }
            if (z > craft->groundHit) {
                craft->groundHit = z;
                craft->hitNormalX = triangle->normalX;
                craft->hitNormalY = triangle->normalY;
                craft->hitNormalZ = triangle->normalZ;
            }
            point->velX += z * triangle->normalX;
            point->velY += z * triangle->normalY;
            point->velZ += z * triangle->normalZ;
            x = triangle->normalX * depth;
            y = triangle->normalY * depth;
            z = triangle->normalZ * depth;
            for (moved = body->points; moved < &body->points[12]; moved++) {
                moved->posX += x;
                moved->posY += y;
                moved->posZ += z;
            }
        }
    }
}

/* How far a point is under a triangle, up to 16 units, and the normal of that triangle; 0 if it is under
   none. */
f32 Collision_TestTriangles(f32 posX, f32 posY, f32 posZ, f32 *normalX, f32 *normalY, f32 *normalZ) {
    s32 offsetX;
    s32 offsetZ;
    s32 triangleNum;
    u16 *cell;
    u16 *list;
    struct CollisionTriangle *triangle;
    f32 x;
    f32 y;
    f32 z;
    f32 depth;

    offsetX = (s32) posX - gTriangleGridMinX;
    if ((offsetX < 0) || (offsetX >= gTriangleGridSizeX)) {
        return 0.0f;
    }
    offsetZ = (s32) posZ - gTriangleGridMinZ;
    if ((offsetZ < 0) || (offsetZ >= gTriangleGridSizeZ)) {
        return 0.0f;
    }
    if (gTriangleGridZFirst != 0) {
        cell = (u16 *) ((s32) gTriangleGridCells + ((offsetZ >> gTriangleGridCellShiftZ) | ((offsetX >> gTriangleGridCellShiftX) << gTriangleGridCountShiftZ)) * 2);
    } else {
        cell = (u16 *) ((s32) gTriangleGridCells + ((offsetX >> gTriangleGridCellShiftX) | ((offsetZ >> gTriangleGridCellShiftZ) << gTriangleGridCountShiftX)) * 2);
    }
    list = gTriangleGridLists + *cell;
    while ((triangleNum = *++list) != 0) {
        triangleNum--;
        triangle = gTriangles + triangleNum;
        x = triangle->cornerX - posX;
        y = triangle->cornerY - posY;
        z = triangle->cornerZ - posZ;
        if (triangle->edge0X * x + y * triangle->edge0Y + z * triangle->edge0Z < 0.0f) {
            continue;
        }
        if (triangle->edge1X * x + y * triangle->edge1Y + z * triangle->edge1Z < 0.0f) {
            continue;
        }
        depth = triangle->edge2X * x + y * triangle->edge2Y + z * triangle->edge2Z;
        if ((depth >= 0.0f) || (depth < triangle->edge2Limit)) {
            continue;
        }
        depth = triangle->normalX * x + y * triangle->normalY + z * triangle->normalZ;
        if ((depth < 0.0f) || (depth > 16.0f)) {
            continue;
        }
        *normalX = triangle->normalX;
        *normalY = triangle->normalY;
        *normalZ = triangle->normalZ;
        return depth;
    }
    return 0.0f;
}
