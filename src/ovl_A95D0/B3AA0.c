/* The pictures that move over the race: FINISH!, the place, NEW RECORD, RETIRE and TIME UP; and the
 * spinning cursor of the title and pause menus. Up to five are shown at once (gBanners). */
#include "common.h"
#include "menu.h"
struct Banner {
    /* 0x00 */ u16 kind;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 slot;
    /* 0x06 */ u16 visible;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 bounceSpeed;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 bounceCount;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 baseY;
    /* 0x28 */ s32 variant;
}; /* size = 0x2C */

struct S_B3AA0_1 {
    /* 0x000 */ char pad0[0x900];
    /* 0x900 */ Mtx unk900[1];
};

struct RaceRiderFromPosition {
    /* 0x000 */ s32 racePosition;
    /* 0x004 */ char pad4[0x374];
}; /* size = 0x378 */

/* A textured rectangle whose corners are clamped at zero; the texture coordinates move by the
 * part that was cut off. */
#define SCIS_RECT(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                                                 \
    {                                                                                                          \
        Gfx *_g = (Gfx *) (pkt);                                                                               \
                                                                                                               \
        _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((xh), 0), 12, 12) |                            \
                        _SHIFTL(MAX((yh), 0), 0, 12));                                                         \
        _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((xl), 0), 12, 12) |                               \
                        _SHIFTL(MAX((yl), 0), 0, 12));                                                         \
        gImmp1(pkt, G_RDPHALF_2,                                                                               \
               (_SHIFTL(((s) - MIN((((xl) * (dsdx)) >> 7), 0)), 16, 16) |                                      \
                _SHIFTL(((t) - MIN((((yl) * (dtdy)) >> 7), 0)), 0, 16)));                                      \
        gImmp1(pkt, G_RDPHALF_CONT, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16)));                       \
    }

/* The same rectangle without the clamping. */
#define TEX_RECT(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                                                  \
    {                                                                                                          \
        Gfx *_g = (Gfx *) (pkt);                                                                               \
                                                                                                               \
        _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12));                 \
        _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12));                      \
        gImmp1(pkt, G_RDPHALF_2, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16)));                                    \
        gImmp1(pkt, G_RDPHALF_CONT, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)));                           \
    }

extern Gfx segment1_dl_6F030[];
extern Gfx segment1_dl_6F0A8[];
extern Gfx segment1_dl_6F3A0[];
extern Gfx segment1_dl_6F408[];
extern struct S_B3AA0_1 gMenuPoolSeg;
extern u32 banner_finish[];
extern u32 banner_new_record[];
extern u32 banner_place_0[];
extern u32 banner_retire[];
extern u32 banner_time_up[];
extern s32 gPlayer1Craft;
extern struct RaceRiderFromPosition D_801C293C[];
struct Banner gEmptyBanner = { 0, 0, 0, 0, 0, 0, 0, 0.0f, 0, 0, 0, 0, 0 }; /* .data: an empty entry of gBanners */
struct Banner gBanners[5]; /* .bss */
extern s32 gTimeRecordRank;
extern struct S_B3AA0_1 *gMenuPool;
extern s32 gGameSettings;
extern s16 gCurrentPauseMenuOption;
extern char *gTitleMenuTopY;
extern s32 gTitleMenuCursor;

void Menu_AddBanner(u16 kind, u16 variant);
void Menu_UpdateBanners(void);
void Menu_UpdateFinishBanner(struct Banner *banner);
void Menu_UpdatePlaceBanner(struct Banner *banner);
void Menu_UpdateCursorBanner(struct Banner *banner);
void Menu_UpdateRetireBanner(struct Banner *banner);
s32 Menu_FindFreeBanner(void);

/* Moves every banner in use by one frame. */
void Menu_UpdateBanners(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        switch (gBanners[i].kind) {
        case BANNER_FINISH:
            gBanners[i].visible = 1;
            Menu_UpdateFinishBanner(&gBanners[i]);
            break;
        case BANNER_PLACE:
            gBanners[i].visible = 1;
            Menu_UpdatePlaceBanner(&gBanners[i]);
            break;
        case BANNER_CURSOR:
            gBanners[i].visible = 1;
            Menu_UpdateCursorBanner(&gBanners[i]);
            break;
        case BANNER_RETIRE:
            gBanners[i].visible = 1;
            Menu_UpdateRetireBanner(&gBanners[i]);
            break;
        }
    }
}

/* Draws every visible banner. While a banner grows it is drawn with its matrix, afterwards as plain
 * rectangles. */
Gfx *Menu_DrawBanners(Gfx *gfx) {
    s32 i;
    struct Banner *banner;
    s32 j;
    s32 x;
    u32 width;
    s32 pad;
    u32 *tex;
    s32 height;

    for (i = 0; i < 5; i++) {
        banner = &gBanners[i];
        if (banner->visible != 0) {
            switch (banner->kind) {
            case BANNER_FINISH:
                if (banner->state == 1) {
                    gSPDisplayList(gfx++, segment1_dl_6F030);
                } else {
                    gSPDisplayList(gfx++, segment1_dl_6F0A8);
                    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                    gSPMatrix(gfx++, &gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPMatrix(gfx++, &gMenuPoolSeg.unk900[banner->slot], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                }
                x = 0;
                tex = banner_finish;
                for (j = 0; j < 8; j++) {
                    gDPLoadTextureTile(gfx++, tex + 160 * 5 * j, G_IM_FMT_RGBA, G_IM_SIZ_32b, 160, 5, 0, 0, 159, 4, 0,
                                       G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
                    if (banner->state == 1) {
                        TEX_RECT(gfx++, (banner->x + x) << 2, (banner->y + j * 5) << 2,
                                 (banner->x + x + 160) << 2, (banner->y + j * 5 + 5) << 2, 0, 0, 0, 0x400, 0x400);
                    } else {
                        gfx = Font_DrawGlyphQuad(gfx, 160, 6, 0, j * 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                             0xFF, 0xFF, 1.0f);
                    }
                }
                break;
            case BANNER_PLACE:
                if (banner->state == 1) {
                    gSPDisplayList(gfx++, segment1_dl_6F030);
                } else {
                    gSPDisplayList(gfx++, segment1_dl_6F0A8);
                    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                    gSPMatrix(gfx++, &gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPMatrix(gfx++, &gMenuPoolSeg.unk900[banner->slot], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                }
                if (banner->variant != 0) {
                    x = 0;
                    tex = banner_new_record;
                    for (j = 0; j < 6; j++) {
                        gDPLoadTextureTile(gfx++, tex + 204 * 5 * j, G_IM_FMT_RGBA, G_IM_SIZ_32b, 204, 5, 0, 0, 203, 4,
                                           0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
                        if (banner->state == 1) {
                            TEX_RECT(gfx++, (banner->x + x) << 2, (banner->y + j * 5) << 2,
                                     (banner->x + x + 204) << 2, (banner->y + j * 5 + 5) << 2, 0, 0, 0, 0x400, 0x400);
                        } else {
                            if (j == 5) {
                                height = 4;
                            } else {
                                height = 6;
                            }
                            gfx = Font_DrawGlyphQuad(gfx, 204, height, 0, j * 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                                 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1.0f);
                        }
                    }
                } else {
                    x = 0;
                    tex = banner_place_0;
                    for (j = 0; j < 20; j++) {
                        gDPLoadTextureTile(gfx++, tex + D_801C293C[gPlayer1Craft].racePosition * 80 * 40 + 80 * 2 * j, G_IM_FMT_RGBA,
                                           G_IM_SIZ_32b, 80, 2, 0, 0, 79, 2, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
                        if (j == 19) {
                            height = 1;
                        } else {
                            height = 3;
                        }
                        if (banner->state == 1) {
                            TEX_RECT(gfx++, (banner->x + x) << 2, (banner->y + j * 2) << 2,
                                     (banner->x + x + 80) << 2, (banner->y + j * 2 + 2) << 2, 0, 0, 0, 0x400, 0x400);
                        } else {
                            gfx = Font_DrawGlyphQuad(gfx, 80, height, 0, j * 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                                 0xFF, 0xFF, 0xFF, 1.0f);
                        }
                    }
                }
                break;
            case BANNER_CURSOR:
                gSPMatrix(gfx++, &gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPMatrix(gfx++, &gMenuPoolSeg.unk900[banner->slot], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(gfx++, segment1_dl_6F3A0);
                gSPDisplayList(gfx++, segment1_dl_6F408);
                break;
            case BANNER_RETIRE:
                if (banner->variant != 0) {
                    x = -8;
                    width = 176;
                    tex = banner_time_up;
                } else {
                    x = 0;
                    width = 160;
                    tex = banner_retire;
                }
                gSPDisplayList(gfx++, segment1_dl_6F030);
                for (j = 0; j < 8; j++) {
                    gDPLoadTextureTile(gfx++, tex + width * 5 * j, G_IM_FMT_RGBA, G_IM_SIZ_32b, width, 5, 0, 0, width - 1, 4, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, 0, 0, 0, 0);
                    SCIS_RECT(gfx++, (banner->x + x) << 2, (banner->y + j * 5) << 2,
                              (banner->x + x + width) << 2, (banner->y + j * 5 + 5) << 2, 0, 0, 0, 0x400, 0x400);
                }
                break;
            }
        }
    }
    return gfx;
}

/* FINISH! grows for 6 frames and stands for 11. In a championship the place follows, in time trials NEW
 * RECORD if the time is a new best one. */
void Menu_UpdateFinishBanner(struct Banner *banner) {
    f32 mtx[4][4];
    f32 size;

    switch (banner->state) {
    case 0:
        size = banner->timer / 5.0f * 1.5f;
        banner->x = (1 - size) * 74.0f + 80.0f;
        banner->y = (1 - size) * 20.0f + 93.0f;
        Mtx_FromVectorsScaled(&gMenuPool->unk900[banner->slot], 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, banner->x, banner->y, 0.0f, size);
        banner->timer++;
        if (banner->timer >= 6) {
            banner->state = 1;
            banner->x = 0x50;
            banner->y = 0x5D;
            banner->timer = 0;
        }
        break;
    case 1:
        Mtx_FromVectors(&gMenuPool->unk900[banner->slot], mtx, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, banner->x, banner->y, 0.0f);
        banner->timer++;
        if (gGameSettings == 4) {
            if (banner->timer >= 0xB) {
                banner->kind = BANNER_NONE;
                Menu_AddBanner(BANNER_PLACE, 0);
            }
        } else if (gGameSettings == 0) {
            if (banner->timer >= 0xB) {
                banner->kind = BANNER_NONE;
                if (gTimeRecordRank == 1) {
                    Menu_AddBanner(BANNER_PLACE, 1);
                }
            }
        }
        break;
    }
}

/* The place, or NEW RECORD, grows for 6 frames and stands for 31. */
void Menu_UpdatePlaceBanner(struct Banner *banner) {
    f32 mtx[4][4];
    f32 size;

    switch (banner->state) {
    case 0:
        size = banner->timer / 5.0f * 1.5f;
        if (banner->variant != 0) {
            banner->x = (u32) ((1 - size) * 102.0f + 58.0f);
            banner->y = (u32) ((1 - size) * 15.0f + 93.0f);
        } else {
            banner->x = (u32) ((1 - size) * 38.0f + 120.0f);
            banner->y = (u32) ((1 - size) * 20.0f + 93.0f);
        }
        Mtx_FromVectorsScaled(&gMenuPool->unk900[banner->slot], 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, banner->x, banner->y, 0.0f, size);
        banner->timer++;
        if (banner->timer >= 6) {
            banner->state = 1;
            if (banner->variant != 0) {
                banner->x = 0x3A;
            } else {
                banner->x = 0x78;
            }
            banner->y = 0x5D;
            banner->timer = 0;
        }
        break;
    case 1:
        Mtx_FromVectors(&gMenuPool->unk900[banner->slot], mtx, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, banner->x, banner->y, 0.0f);
        banner->timer++;
        if (banner->timer >= 0x1F) {
            banner->kind = BANNER_NONE;
        }
        break;
    }
}

/* Turns the cursor once in 40 frames and moves it to the chosen item. State 0 follows the menu of the title
 * screen, state 1 the pause menu. */
void Menu_UpdateCursorBanner(struct Banner *banner) {
    f32 mtx[4][4];
    f32 pad[2][4][4];
    f32 angle;

    switch (banner->state) {
    case 0:
        banner->y = (s32) gTitleMenuTopY + gTitleMenuCursor * 20 + 6;
        angle = 2.0f * (banner->timer / 40.0f) * 3.1415927f;
        Mtx_RotateTranslate(&gMenuPool->unk900[banner->slot], mtx, angle, angle, 0.0f, banner->x, banner->y, 0);
        banner->timer++;
        if (banner->timer >= 0x28) {
            banner->timer -= 0x28;
        }
        banner->unk20 += 4;
        break;
    case 1:
        if (gCurrentPauseMenuOption == -1) {
            banner->kind = BANNER_NONE;
        } else {
            banner->y = banner->baseY + gCurrentPauseMenuOption * 0xF;
            angle = 2.0f * (banner->timer / 40.0f) * 3.1415927f;
            Mtx_RotateTranslate(&gMenuPool->unk900[banner->slot], mtx, angle, angle, 0.0f, banner->x, banner->y, 0);
            banner->timer++;
            if (banner->timer >= 0x28) {
                banner->timer -= 0x28;
            }
            banner->unk20 += 4;
        }
        break;
    }
}

/* RETIRE or TIME UP falls from the top and bounces until it is too slow. */
void Menu_UpdateRetireBanner(struct Banner *banner) {
    switch (banner->state) {
    case 0:
        banner->y = (s32) (banner->timer * 3.0f * banner->timer) - 0x28;
        banner->timer++;
        if (banner->y >= 0x3F) {
            banner->state = 1;
            banner->y = 0x3F;
            banner->timer = 1;
            banner->bounceCount = 1;
            banner->bounceSpeed = 16.0f;
            Audio_PlayRetireFanfare();
        }
        break;
    case 1:
        banner->y = 0x3F - (s32) (banner->bounceSpeed * banner->timer) + (s32) (1.5f * banner->timer * banner->timer);
        banner->timer++;
        if (banner->y >= 0x40) {
            banner->y = 0x3F;
            banner->bounceSpeed *= 0.7f;
            banner->timer = 1;
            banner->bounceCount++;
            if (banner->bounceSpeed < 1.5f) {
                banner->state = 2;
                banner->bounceCount = 0;
                banner->timer = 0;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Adds a banner (enum BannerKind). BANNER_NONE with variant 0 removes all. For BANNER_CURSOR, variants 0
 * and 1 are the left and right cursor of the title menu, the higher ones those of the pause menu at three
 * heights. */
void Menu_AddBanner(u16 kind, u16 variant) {
    s32 slot;
    s32 i;

    switch (kind) {
    case BANNER_NONE:
        if (variant == 0) {
            for (i = 0; i < 5; i++) {
                gBanners[i] = gEmptyBanner;
            }
        }
        break;
    case BANNER_FINISH:
        slot = Menu_FindFreeBanner();
        if (slot != -1) {
            gBanners[slot] = gEmptyBanner;
            gBanners[slot].slot = slot;
            gBanners[slot].kind = BANNER_FINISH;
            gBanners[slot].state = 0;
            gBanners[slot].x = 0x50;
            gBanners[slot].y = 0x5D;
            gBanners[slot].timer = 0;
        }
        break;
    case BANNER_PLACE:
        slot = Menu_FindFreeBanner();
        if (slot != -1) {
            gBanners[slot] = gEmptyBanner;
            gBanners[slot].slot = slot;
            gBanners[slot].kind = BANNER_PLACE;
            gBanners[slot].state = 0;
            if (variant) {
                gBanners[slot].x = 0x3A;
            } else {
                gBanners[slot].x = 0x78;
            }
            gBanners[slot].y = 0x5D;
            gBanners[slot].variant = variant;
        }
        break;
    case BANNER_CURSOR:
        slot = Menu_FindFreeBanner();
        if (slot != -1) {
            gBanners[slot] = gEmptyBanner;
            gBanners[slot].slot = slot;
            gBanners[slot].kind = BANNER_CURSOR;
            switch (variant) {
            case 0:
                gBanners[slot].state = 0;
                gBanners[slot].x = 0x52;
                gBanners[slot].y = 0x54;
                break;
            case 1:
                gBanners[slot].state = 0;
                gBanners[slot].x = 0xEF;
                gBanners[slot].y = 0x54;
                break;
            case 2:
            case 4:
            case 6:
                gBanners[slot].state = 1;
                gBanners[slot].x = 0x50;
                if (variant == 2) {
                    gBanners[slot].y = 0x65;
                } else if (variant == 4) {
                    gBanners[slot].y = 0x4C;
                } else {
                    gBanners[slot].y = 0xBA;
                }
                gBanners[slot].baseY = gBanners[slot].y;
                break;
            case 3:
            case 5:
            case 7:
                gBanners[slot].state = 1;
                gBanners[slot].x = 0xF0;
                if (variant == 3) {
                    gBanners[slot].y = 0x65;
                } else if (variant == 5) {
                    gBanners[slot].y = 0x4C;
                } else {
                    gBanners[slot].y = 0xBA;
                }
                gBanners[slot].baseY = gBanners[slot].y;
                break;
            }
            gBanners[slot].unk20 = 0xFF;
        }
        break;
    case BANNER_RETIRE:
        slot = Menu_FindFreeBanner();
        if (slot != -1) {
            gBanners[slot] = gEmptyBanner;
            gBanners[slot].slot = slot;
            gBanners[slot].kind = BANNER_RETIRE;
            gBanners[slot].state = 0;
            gBanners[slot].x = 0x50;
            gBanners[slot].y = -0x28;
            gBanners[slot].variant = variant;
        }
        break;
    }
}

/* Returns the first unused entry of gBanners, or -1. */
s32 Menu_FindFreeBanner(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (gBanners[i].kind == BANNER_NONE) {
            break;
        }
    }
    return i == 5 ? -1 : i;
}
