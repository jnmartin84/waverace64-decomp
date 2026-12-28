#include "common.h"

/* the texture rectangle of libultra 2.0D: its second and third words are RDPHALF_2 and RDPHALF_CONT */
#define gSPTextureRectangle_2D(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) \
    { \
        Gfx *_r = (Gfx *)(pkt); \
        _r->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12); \
        _r->words.w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12); \
        gImmp1(pkt, 0xB3, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
        gImmp1(pkt, 0xB2, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); \
    }

s32 gScreenCloudMode = 1;                           /* 0 off, 1 and 2 two ways to blend */
s32 D_800D47E4 = 2;                                 /* not used */
s16 gScreenCloudRed = 0xFF;
s16 gScreenCloudGreen = 0xFF;
s16 gScreenCloudBlue = 0xFF;
s16 gScreenCloudAlpha = 0x21;
s16 D_800D47F8 = 0xFF;                              /* not used */

extern u8 screen_clouds_1[];
extern Gfx segment1_dl_6748[];

void func_80051530(void) {
}

/* a cloud texture over the whole screen, scrolled by one step a frame */
Gfx *Gfx_DrawScreenClouds(Gfx *gfx) {
    static s32 sScreenCloudScroll = 0;

    if (gScreenCloudMode == 0) {
        return gfx;
    }
    gSPDisplayList(gfx++, segment1_dl_6748);
    gDPLoadTextureBlock(gfx++, screen_clouds_1, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0, G_TX_WRAP, G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetEnvColor(gfx++, gScreenCloudRed, gScreenCloudGreen, gScreenCloudBlue, gScreenCloudAlpha);
    if (gScreenCloudMode == 1) {
        gDPSetRenderMode(gfx++, 0x5F501148, 0);
    } else {
        gDPSetRenderMode(gfx++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    }
    sScreenCloudScroll--;
    sScreenCloudScroll &= 0x7F;
    gSPTextureRectangle_2D(gfx++, 9 << 2, 21 << 2, 310 << 2, 218 << 2, G_TX_RENDERTILE, sScreenCloudScroll << 5, 0, 1 << 10, 1 << 10);
    return gfx;
}
