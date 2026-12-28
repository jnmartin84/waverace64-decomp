#ifndef ASSETDATA_H
#define ASSETDATA_H

/* The records of the asset files that are no graphics. The code that reads them has its own copies of these. */

/* place and two axes of one part of a model, 127 being the length 1 (main/4F850, main/57B40, ovl_1BFF50) */
typedef struct AssetPose {
    /* 0x0 */ s16 pos[3];
    /* 0x6 */ s8 forward[3];
    /* 0x9 */ s8 up[3];
} AssetPose; /* size 0xC */

/* the course tables of main/2C670; each list ends with a record of -1 */
typedef struct AssetPlace { s16 x, z; } AssetPlace;
typedef struct AssetBuoy { s16 x, z, type, angle; } AssetBuoy;
typedef struct AssetRamp { s16 x, z, variant, motion, angle; } AssetRamp;
typedef struct AssetObject { s16 x, y, z, type, angle; } AssetObject;
typedef struct AssetRing { s16 x, y, z, variant, number, angle; } AssetRing;
typedef struct AssetPoint { s16 x, z, type; } AssetPoint;
typedef struct AssetHiddenPoint { s16 x, y, z; } AssetHiddenPoint;

/* a wall seen from above, the grid that finds the walls near a place, and the same two for triangles (main/BF40, 39830) */
typedef struct AssetWall {
    f32 startX, startZ, normalX, normalZ, dirX, dirZ, length;
    s32 unk1C;
} AssetWall; /* size 0x20 */

typedef struct AssetWallGrid {
    s32 minX, maxX, sizeX, minZ, maxZ, sizeZ;
    s32 countX, countShiftX, countZ, countShiftZ;
    s32 cellSizeX, cellShiftX, cellSizeZ, cellShiftZ;
    f32 unk38;
    s32 zFirst;
} AssetWallGrid; /* size 0x40 */

typedef struct AssetTriangle {
    f32 corner[3], normal[3], edge0[3], edge1[3], edge2[3];
    f32 edge2Limit;
} AssetTriangle; /* size 0x40 */

typedef struct AssetTriangleGrid {
    s32 minX, minZ, maxX, maxZ, sizeX, sizeZ;
    s32 countX, countZ, countShiftX, countShiftZ;
    s32 cellSizeX, cellSizeZ, cellShiftX, cellShiftZ;
    s16 zFirst;
} AssetTriangleGrid; /* size 0x3C */

#endif
