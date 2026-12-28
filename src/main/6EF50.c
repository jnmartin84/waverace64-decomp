#include "common.h"

/*
 * The blocks of ice on Glacier Coast. When a craft hits one hard enough (main/355D0), the block, an object of
 * kind 10 in gCourseObjects, is no longer drawn and eight pieces fly off from its place.
 */

struct IcePiece {
    /* 0x00 */ s32 isActive;
    /* 0x04 */ s32 age;                             /* frames */
    /* 0x08 */ f32 posX;
    /* 0x0C */ f32 posY;
    /* 0x10 */ f32 posZ;
    /* 0x14 */ f32 velX;
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 velZ;
    /* 0x20 */ Gfx *displayList;
}; /* size 0x24 */

struct IcePieceOffset {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; /* size 0xC */

struct UnkStruct_801AE948 {
    /* 0x0000 */ u8 pad0[0x4140];
    /* 0x4140 */ Mtx unk4140[1];
};

/* where each piece sits in the block */
struct IcePieceOffset gIcePieceOffsets[8] = {
    { -18.01f, -25.4f, -17.09f },
    { -22.05f, 24.17f, -17.21f },
    { 13.67f, 32.0f, -13.67f },
    { 19.99f, -15.4f, -22.43f },
    { 16.67f, 24.5f, 10.67f },
    { 11.39f, -20.76f, 22.76f },
    { -22.8f, 24.4f, 6.4f },
    { -24.29f, 2.59f, 28.3f },
};
Gfx *gIcePieceDLs[8] = {
    (Gfx *) 0x0E0098E8, (Gfx *) 0x0E0099B0, (Gfx *) 0x0E009A68, (Gfx *) 0x0E009B40,
    (Gfx *) 0x0E009BF8, (Gfx *) 0x0E009CD8, (Gfx *) 0x0E009D80, (Gfx *) 0x0E009E50,
};
extern struct UnkStruct_801AE948 *gScratchPool;
extern s32 gScratchMtxCount;
/* .bss, 0x801D7B70-0x801D7DBF */
struct IcePiece gIcePieces[16];                     /* enough for two blocks */
s32 gIcePieceNext;                                  /* index of the next entry to use */
extern struct UnkStruct_801AE948 gScratchPoolSeg;



void Ice_Init(void);
void Ice_AddPiece(s32 pieceIndex, f32 x, f32 y, f32 z, f32 velX, f32 velY, f32 velZ);
void Ice_Break(f32 x, f32 y, f32 z, f32 velX, f32 velY, f32 velZ);
void Ice_Update(void);
void Ice_Draw(Gfx **gfxPtr);

/* no pieces fly */
void Ice_Init(void) {
    s32 i;

    gIcePieceNext = 0;
    for (i = 0; i < 16; i++) {
        gIcePieces[i].isActive = 0;
    }
}

/* let one of the eight pieces of the block at x, y, z fly off: outwards with a speed of 12, upwards with 8
   or more, and with the given movement added */
void Ice_AddPiece(s32 pieceIndex, f32 x, f32 y, f32 z, f32 velX, f32 velY, f32 velZ) {
    struct IcePiece *piece;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scale;

    piece = &gIcePieces[gIcePieceNext];
    piece->isActive = 1;
    piece->age = 0;
    piece->displayList = gIcePieceDLs[pieceIndex];
    dx = gIcePieceOffsets[pieceIndex].x;
    dy = gIcePieceOffsets[pieceIndex].y;
    dz = gIcePieceOffsets[pieceIndex].z;
    piece->posX = x + dx;
    piece->posY = y + dy;
    piece->posZ = z + dz;
    Math_RandomF32(8.0f);
    scale = sqrtf((dx * dx) + (dz * dz));
    if (scale > 0.0f) {
        scale = 12.0f / scale;
    }
    dx *= scale;
    dz *= scale;
    dy = Math_RandomS32(12) + 8.0f;
    piece->velX = dx + velX;
    piece->velY = dy + velY;
    piece->velZ = dz + velZ;
    gIcePieceNext++;
    gIcePieceNext %= 16;
}

/* break a block of ice into its eight pieces, with a splash */
void Ice_Break(f32 x, f32 y, f32 z, f32 velX, f32 velY, f32 velZ) {
    s32 i;

    for (i = 0; i < 8; i++) {
        Ice_AddPiece(i, x, y, z, velX, velY, velZ);
    }
    Wake_StartBigSplash(x, y + 24.0f, z);
}

/* move the pieces; their fall grows by 6 in each frame, and they end far below the water */
void Ice_Update(void) {
    struct IcePiece *piece;
    s32 i;

    for (i = 0; i < 16; i++) {
        piece = &gIcePieces[i];
        if (piece->isActive != 0) {
            piece->posX += piece->velX;
            piece->posY += piece->velY;
            piece->posZ += piece->velZ;
            piece->velY -= 6.0f;
            piece->age++;
            if (piece->posY < -128.0f) {
                piece->isActive = 0;
            }
        }
    }
}

/* draw the pieces; each one turns with its age */
void Ice_Draw(Gfx **gfxPtr) {
    Gfx *gfx;
    struct IcePiece *piece;
    s32 i;

    gfx = *gfxPtr;
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_LIGHTING);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGBA, G_CC_MODULATERGBA2);
    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    for (i = 0; i < 16; i++) {
        piece = &gIcePieces[i];
        if (piece->isActive != 0) {
            Math_MtxRotateAxisTranslate(&gScratchPool->unk4140[gScratchMtxCount], -piece->age * 8, -piece->velZ, 0.0f,
                          piece->velX, piece->posX, piece->posY, piece->posZ);
            gSPMatrix(gfx++, &gScratchPoolSeg.unk4140[gScratchMtxCount], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gScratchMtxCount++;
            gSPDisplayList(gfx++, piece->displayList);
        }
    }
    *gfxPtr = gfx;
}
