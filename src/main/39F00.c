#include "common.h"

/* A box in any position: the corner where the three outward normals axis0, axis1 and axis2 meet, and the size
   along each of them. */
struct CollisionBox {
    f32 cornerX;
    f32 cornerY;
    f32 cornerZ;
    f32 axis0X;
    f32 axis0Y;
    f32 axis0Z;
    f32 axis1X;
    f32 axis1Y;
    f32 axis1Z;
    f32 axis2X;
    f32 axis2Y;
    f32 axis2Z;
    f32 size0;
    f32 size1;
    f32 size2;
    s32 isRamp;
};

/* The twelve body points of a player, and the fields the box contact writes. */
struct S_8007F700_90 {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 velX;
    f32 velY;
    f32 velZ;
    f32 crossKeep;
    f32 flags;
};

struct S_8007F700 {
    char pad0[0x28];
    s32 lastPoint;
    char pad2C[0x64];
    struct S_8007F700_90 points[12];
    char pad210[0xA38];
    f32 boxHit;
    char padC4C[0x968];
    f32 hitNormalX;
    f32 hitNormalY;
    f32 hitNormalZ;
    char pad15C0[0x1E];
    s16 onRamp;
};
extern struct CollisionBox gCollisionBoxes[32];
extern s32 gCollisionBoxCount;
f32 Collision_TestBoxes(f32 posX, f32 posY, f32 posZ, f32 *normalX, f32 *normalY, f32 *normalZ);

/* Keep the points of a craft out of the collision boxes. A point inside a box is moved out through the
   nearest face, whose normal ends up in x, y and z, and loses its movement across that face. The points 1, 8
   and 11 are not pushed out through a face that does not look upward. A box of a ramp counts with 0.4 of the
   impact only. depth, along1 and along2 are the distances to the faces of the three axes; along1 is later
   the speed into the face and along2 the impact. */
void Collision_PushBodyFromBoxes(struct S_8007F700 *craft) {
    struct CollisionBox *box;
    struct S_8007F700_90 *point;
    struct S_8007F700_90 *moved;
    s32 pointNum;
    f32 x;
    f32 y;
    f32 z;
    f32 depth;
    f32 along1;
    f32 along2;

    for (box = &gCollisionBoxes[gCollisionBoxCount - 1]; (u32) box >= (u32) gCollisionBoxes; box--) {
        pointNum = craft->lastPoint;
        for (point = &craft->points[pointNum]; (u32) point >= (u32) craft->points; point--, pointNum--) {
            x = box->cornerX - point->posX;
            y = box->cornerY - point->posY;
            z = box->cornerZ - point->posZ;
            depth = box->axis0X * x + y * box->axis0Y + z * box->axis0Z;
            if ((depth < 0.0f) || (depth >= box->size0)) {
                continue;
            }
            along1 = box->axis1X * x + y * box->axis1Y + z * box->axis1Z;
            if ((along1 < 0.0f) || (along1 >= box->size1)) {
                continue;
            }
            along2 = box->axis2X * x + y * box->axis2Y + z * box->axis2Z;
            if ((along2 < 0.0f) || (along2 >= box->size2)) {
                continue;
            }
            if (box->size0 - depth < depth) {
                depth = box->size0 - depth;
                x = -box->axis0X;
                y = -box->axis0Y;
                z = -box->axis0Z;
            } else {
                x = box->axis0X;
                y = box->axis0Y;
                z = box->axis0Z;
            }
            if (along1 < depth) {
                depth = along1;
                x = box->axis1X;
                y = box->axis1Y;
                z = box->axis1Z;
            }
            if (box->size1 - along1 < depth) {
                depth = box->size1 - along1;
                x = -box->axis1X;
                y = -box->axis1Y;
                z = -box->axis1Z;
            }
            if (along2 < depth) {
                depth = along2;
                x = box->axis2X;
                y = box->axis2Y;
                z = box->axis2Z;
            }
            if (box->size2 - along2 < depth) {
                depth = box->size2 - along2;
                x = -box->axis2X;
                y = -box->axis2Y;
                z = -box->axis2Z;
            }
            if ((y <= 0.0f) && ((pointNum == 1) || (pointNum == 8) || (pointNum == 11))) {
                continue;
            }
            along1 = -x * point->velX - y * point->velY - z * point->velZ;
            if (box->isRamp != 0) {
                craft->onRamp = 1;
                along2 = 0.4f * along1;
            } else {
                along2 = along1;
            }
            if (along2 > craft->boxHit) {
                craft->boxHit = along2;
                craft->hitNormalX = x;
                craft->hitNormalY = y;
                craft->hitNormalZ = z;
            }
            point->velX += along1 * x;
            point->velY += along1 * y;
            point->velZ += along1 * z;
            x *= depth;
            y *= depth;
            z *= depth;
            for (moved = craft->points; (u32) moved < (u32) &craft->points[12]; moved++) {
                moved->posX += x;
                moved->posY += y;
                moved->posZ += z;
            }
        }
    }
}

/* The same test for one point: the distance to the nearest face of the box it is in, and the outward normal
   of that face; 0 if it is in no box. */
f32 Collision_TestBoxes(f32 posX, f32 posY, f32 posZ, f32 *normalX, f32 *normalY, f32 *normalZ) {
    struct CollisionBox *box;
    f32 x;
    f32 y;
    f32 z;
    f32 depth;
    f32 along1;
    f32 along2;

    for (box = &gCollisionBoxes[gCollisionBoxCount - 1]; (u32) box >= (u32) gCollisionBoxes; box--) {
        x = box->cornerX - posX;
        y = box->cornerY - posY;
        z = box->cornerZ - posZ;
        depth = box->axis0X * x + y * box->axis0Y + z * box->axis0Z;
        if ((depth < 0.0f) || (depth >= box->size0)) {
            continue;
        }
        along1 = box->axis1X * x + y * box->axis1Y + z * box->axis1Z;
        if (!(along1 < 0.0f) && !(along1 >= box->size1)) {
            along2 = box->axis2X * x + y * box->axis2Y + z * box->axis2Z;
            if (!(along2 < 0.0f) && !(along2 >= box->size2)) {
                if (box->size0 - depth < depth) {
                    depth = box->size0 - depth;
                    x = -box->axis0X;
                    y = -box->axis0Y;
                    z = -box->axis0Z;
                } else {
                    x = box->axis0X;
                    y = box->axis0Y;
                    z = box->axis0Z;
                }
                if (along1 < depth) {
                    depth = along1;
                    x = box->axis1X;
                    y = box->axis1Y;
                    z = box->axis1Z;
                }
                if (box->size1 - along1 < depth) {
                    depth = box->size1 - along1;
                    x = -box->axis1X;
                    y = -box->axis1Y;
                    z = -box->axis1Z;
                }
                if (along2 < depth) {
                    depth = along2;
                    x = box->axis2X;
                    y = box->axis2Y;
                    z = box->axis2Z;
                }
                if (box->size2 - along2 < depth) {
                    depth = box->size2 - along2;
                    x = -box->axis2X;
                    y = -box->axis2Y;
                    z = -box->axis2Z;
                }
                *normalX = x;
                *normalY = y;
                *normalZ = z;
                return depth;
            }
        }
    }
    return 0.0f;
}
