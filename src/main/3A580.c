#include "common.h"
#include "course.h"

struct PlainVertex {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
};
struct FloatingPatchFrame {
    struct PlainVertex vertices[16][8];
    char unk800[0x187E8];
};
/* a flat patch that floats on the water, 52.48 by 34.56 units */
struct FloatingPatch {
    f32 x;
    f32 z;
    s32 angle;                                      /* 4096 is a full turn */
};
/* The dynamic buffer of one frame, also seen by the graphics processor as segment 3. */
struct GfxPool {
    char unk0[0x185E8];
    struct PlainVertex floatingPatchVtx[128];
};
struct WaterGrid {
    s32 originX;
    s32 originZ;
    f32 centerX;
    f32 centerZ;
    f32 radiusSq;
};
extern struct GfxPool *gGfxPool;
extern struct GfxPool gGfxPoolSeg;
extern Gfx course_shared_port_blue_dl_10F28[];
extern Mtx gIdentityMtxSeg;
extern struct WaterGrid gWaterGrids;
extern f32 gSinTable[];
extern s32 gCourseID;
Gfx *Gfx_DrawFloatingPatches(Gfx *gfx);

/* This game's vertex and triangle commands: five times the index, and (n << 9) in the length. */
#define gSPVertexW(pkt, v, n, v0) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = _SHIFTL(G_VTX, 24, 8) | _SHIFTL((v0) * 5, 16, 8) | _SHIFTL(((n) << 9) | (sizeof(Vtx) * (n) - 1), 0, 16); _g->words.w1 = (u32) (v); }
#define gSP1TriangleW(pkt, v0, v1, v2) { Gfx *_g = (Gfx *) (pkt); _g->words.w0 = _SHIFTL(G_TRI1, 24, 8); _g->words.w1 = _SHIFTL((v0) * 5, 16, 8) | _SHIFTL((v1) * 5, 8, 8) | _SHIFTL((v2) * 5, 0, 8); }

extern struct FloatingPatchFrame D_80137ED0[2];
/* .bss, 0x801C3B90-0x801C3C4F */
struct FloatingPatch gFloatingPatches[16];
/* .data, 0x800D9640-0x800D967F: x and z of the sixteen patches */
s16 gFloatingPatchPositions[32] = {
    500, -3500, 500, -3000, 300, -290, 300, -280,
    300, -270, -300, -1500, -200, -1400, -100, -1500,
    700, -1700, 1000, -1500, 900, -1400, 1100, -1200,
    -4535, 3570, -4466, 3594, -4630, 3637, -4572, 3675,
};
void Gfx_InitFloatingPatches(void);

/* place the sixteen patches, give each a random direction, and set the texture coordinates in both frames */
void Gfx_InitFloatingPatches(void) {
    s32 i;
    s32 j;
    struct PlainVertex *vtx;

    for (i = 0; i < 16; i++) {
        gFloatingPatches[i].x = gFloatingPatchPositions[i << 1];
        gFloatingPatches[i].z = gFloatingPatchPositions[(i << 1) + 1];
        gFloatingPatches[i].angle = Math_Rand() & 0xFFF;
    }
    for (j = 1; j >= 0; j--) {
        vtx = D_80137ED0[j].vertices[0];
        for (i = 0; i < 16; i++) {
            vtx[0].tc[0] = vtx[3].tc[0] = vtx[5].tc[0] = vtx[0].tc[1] = vtx[1].tc[1] = vtx[2].tc[1] = 0;
            vtx[1].tc[0] = vtx[6].tc[0] = 0x7E0;
            vtx[2].tc[0] = vtx[4].tc[0] = vtx[7].tc[0] = 0xFC0;
            vtx[3].tc[1] = vtx[4].tc[1] = 0x3E0;
            vtx[5].tc[1] = vtx[6].tc[1] = vtx[7].tc[1] = 0x7C0;
            vtx += 8;
        }
    }
}

/* Draw the patches near the middle of the water grid, on Port Blue only. Each is a rectangle of eight vertices around the
   middle of the patch, and each vertex lies on the water. */
Gfx *Gfx_DrawFloatingPatches(Gfx *gfx) {
    s32 i;
    struct FloatingPatch *patch;
    struct PlainVertex *vtx;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;
    f32 alongX;
    f32 alongZ;
    f32 acrossX;
    f32 acrossZ;

    if (gCourseID != PORT_BLUE) {
        return gfx;
    }
    gSPDisplayList(gfx++, course_shared_port_blue_dl_10F28);
    gSPMatrix(gfx++, &gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    i = 0;
    for (patch = gFloatingPatches; patch < &gFloatingPatches[16]; patch++, i += 8) {
        dx = patch->x - gWaterGrids.centerX;
        dz = patch->z - gWaterGrids.centerZ;
        if (dx * dx + dz * dz >= gWaterGrids.radiusSq) {
            continue;
        }
        dx = gSinTable[(patch->angle + 0x400) & 0xFFF];
        dz = gSinTable[patch->angle & 0xFFF];
        alongX = 26.24f * dx;
        alongZ = 26.24f * dz;
        acrossX = -17.28f * dz;
        acrossZ = 17.28f * dx;
        vtx = &gGfxPool->floatingPatchVtx[i];
        x = patch->x - alongX;
        vtx[3].ob[0] = x;
        z = patch->z - alongZ;
        vtx[3].ob[2] = z;
        vtx[3].ob[1] = Wave_GetHeight(x, z);
        dx = x - acrossX;
        dz = z - acrossZ;
        vtx[0].ob[0] = dx;
        vtx[0].ob[2] = dz;
        vtx[0].ob[1] = Wave_GetHeight(dx, dz);
        dx = x + acrossX;
        dz = z + acrossZ;
        vtx[5].ob[0] = dx;
        vtx[5].ob[2] = dz;
        vtx[5].ob[1] = Wave_GetHeight(dx, dz);
        dx = patch->x - acrossX;
        vtx[1].ob[0] = dx;
        dz = patch->z - acrossZ;
        vtx[1].ob[2] = dz;
        vtx[1].ob[1] = Wave_GetHeight(dx, dz);
        dx = patch->x + acrossX;
        vtx[6].ob[0] = dx;
        dz = patch->z + acrossZ;
        vtx[6].ob[2] = dz;
        vtx[6].ob[1] = Wave_GetHeight(dx, dz);
        x = patch->x + alongX;
        vtx[4].ob[0] = x;
        z = patch->z + alongZ;
        vtx[4].ob[2] = z;
        vtx[4].ob[1] = Wave_GetHeight(x, z);
        dx = x - acrossX;
        dz = z - acrossZ;
        vtx[2].ob[0] = dx;
        vtx[2].ob[2] = dz;
        vtx[2].ob[1] = Wave_GetHeight(dx, dz);
        dx = x + acrossX;
        dz = z + acrossZ;
        vtx[7].ob[0] = dx;
        vtx[7].ob[2] = dz;
        vtx[7].ob[1] = Wave_GetHeight(dx, dz);
        gSPVertexW(gfx++, &gGfxPoolSeg.floatingPatchVtx[i], 8, 0);
        gSP1TriangleW(gfx++, 0, 3, 1);
        gSP1TriangleW(gfx++, 1, 3, 6);
        gSP1TriangleW(gfx++, 6, 3, 5);
        gSP1TriangleW(gfx++, 6, 7, 4);
        gSP1TriangleW(gfx++, 6, 4, 1);
        gSP1TriangleW(gfx++, 1, 4, 2);
    }
    return gfx;
}
