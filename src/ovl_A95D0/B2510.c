/* The ready-made texts of the menus, each one picture, and the function that draws them. include/menu.h
 * names them. */
#include "common.h"
#include "menu.h"

struct TextImage {
    /* 0x0 */ u32 texture;                             /* texture, a segment address */
    /* 0x4 */ u32 width;                             /* its width */
}; /* size = 0x8 */

/* .data, 0x802263C0-0x80226B7F: the texts drawn by Menu_DrawTextImage, one table for each of its five kinds */
struct TextImage gTextImagesSmall[39] = {
    { 0x080645A0, 56 }, { 0x08064768, 96 }, { 0, 0 }, { 0x0106E7E0, 48 },
    { 0, 0 }, { 0, 0 }, { 0x080BD540, 32 }, { 0x080BD648, 40 },
    { 0, 0 }, { 0x080BD790, 32 }, { 0x080BD898, 48 }, { 0x080BDB68, 32 },
    { 0x080BDA20, 40 }, { 0x0106E208, 48 }, { 0x0106E390, 56 }, { 0, 0 },
    { 0, 0 }, { 0x0106E968, 32 }, { 0x0106EA70, 48 }, { 0, 0 },
    { 0, 0 }, { 0x08010D00, 32 }, { 0x0804E148, 88 }, { 0, 0 },
    { 0x0106ED80, 40 }, { 0x0106E558, 80 }, { 0x080B0980, 88 }, { 0x0106EEC8, 40 },
    { 0, 0 }, { 0, 0 }, { 0x080A69D8, 64 }, { 0x08061D40, 24 },
    { 0x080A6BE0, 56 }, { 0x08061BB8, 48 }, { 0x08061A70, 40 }, { 0x080618A8, 56 },
    { 0x0106EBF8, 48 }, { 0x080BDC70, 128 }, { 0x080BE078, 48 },
};
struct TextImage gTextImagesSettings[14] = {
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0x080BCF88, 64 }, { 0x080BD3F8, 32 }, { 0x080BD210, 48 },
    { 0x0106DD98, 48 }, { 0x0106DF80, 64 },
};
struct TextImage gTextImagesNormal[101] = {
    { 0x08062DF8, 40 }, { 0x08062F90, 48 }, { 0x08063178, 80 }, { 0x010617B8, 32 },
    { 0x010620F8, 64 }, { 0x01062380, 56 }, { 0x010625B8, 152 }, { 0x01062BB0, 72 },
    { 0x0105EE08, 80 }, { 0x0105F130, 80 }, { 0x0105F458, 72 }, { 0x0105FA08, 96 },
    { 0x0105F730, 72 }, { 0x0105FDD0, 64 }, { 0x01060058, 80 }, { 0x010606F8, 96 },
    { 0x01060380, 88 }, { 0x01061DC8, 40 }, { 0x08038008, 96 }, { 0x080383D0, 80 },
    { 0x08038C58, 40 }, { 0x080386F8, 56 }, { 0x01060AC0, 56 }, { 0x01060CF8, 40 },
    { 0x01060E90, 56 }, { 0x08000008, 104 }, { 0x08000420, 96 }, { 0x080007E8, 144 },
    { 0x08000D90, 40 }, { 0x08000F28, 168 }, { 0x080015C0, 104 }, { 0x01061C30, 40 },
    { 0x01061F60, 40 }, { 0x080102E0, 120 }, { 0x08010798, 64 }, { 0x08010A20, 40 },
    { 0x08010BB8, 40 }, { 0x08010D50, 56 }, { 0x0806F698, 48 }, { 0x0806F880, 48 },
    { 0, 0 }, { 0x08010F88, 128 }, { 0x08011490, 112 }, { 0, 0 },
    { 0x01065928, 48 }, { 0x01063CC0, 144 }, { 0x01064268, 104 }, { 0x01063110, 72 },
    { 0x01062E88, 64 }, { 0x010633E8, 48 }, { 0x01063A38, 64 }, { 0x08010D00, 104 },
    { 0x08010008, 56 }, { 0x08010240, 40 }, { 0x08010700, 40 }, { 0x01065B10, 24 },
    { 0x01065C08, 24 }, { 0x08010898, 112 }, { 0x01064680, 48 }, { 0x08038930, 80 },
    { 0x080B0008, 40 }, { 0x080B01A0, 56 }, { 0x01061900, 48 }, { 0x01061AE8, 32 },
    { 0x080634A0, 88 }, { 0x080118F8, 64 }, { 0, 0 }, { 0, 0 },
    { 0x08011B80, 192 }, { 0x01061350, 112 }, { 0x08038DF0, 64 }, { 0x0105D680, 56 },
    { 0x0105D8F0, 56 }, { 0x0105DB60, 56 }, { 0x0105DDD0, 56 }, { 0x0105E040, 56 },
    { 0x0105E2B0, 56 }, { 0x0105E520, 56 }, { 0x0105E790, 56 }, { 0x01064868, 88 },
    { 0x01064BE0, 24 }, { 0x01064CD8, 104 }, { 0x010650F0, 104 }, { 0x01065508, 96 },
    { 0x010658D0, 8 }, { 0x080103D8, 80 }, { 0x08039078, 136 }, { 0x0105EA38, 88 },
    { 0x0803DC18, 128 }, { 0x010610C8, 64 }, { 0, 0 }, { 0, 0 },
    { 0x08010008, 72 }, { 0x08090A98, 56 }, { 0x08090CD0, 72 }, { 0x08090FA8, 72 },
    { 0x08091280, 72 }, { 0, 0 }, { 0x08092DC8, 24 }, { 0x08091558, 192 },
    { 0x010635D0, 112 },
};
struct TextImage gTextImagesTips[55] = {
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0x08060CB8, 224 }, { 0x08061AC0, 200 }, { 0, 0 }, { 0x0806DF08, 184 },
    { 0, 0 }, { 0x0806EA90, 192 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0x08064A70, 96 },
    { 0x08066AC0, 88 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0x080396E0, 384 }, { 0x0803B4E8, 424 },
    { 0x08062748, 224 }, { 0x08024008, 256 }, { 0x08024E10, 264 }, { 0x08025C88, 208 },
    { 0x080267F0, 280 }, { 0x08027748, 240 }, { 0x08028470, 392 }, { 0x080299E8, 256 },
    { 0x0802A7F0, 216 }, { 0x0802B3C8, 240 }, { 0x0802C0F0, 256 }, { 0x0802CEF8, 384 },
    { 0x0802E400, 384 }, { 0x0802F908, 216 }, { 0x080304E0, 384 }, { 0x080319E8, 272 },
    { 0x080328D0, 240 }, { 0x080335F8, 192 }, { 0x08034080, 280 }, { 0x08034FD8, 296 },
    { 0x08036010, 176 }, { 0x080369B8, 272 }, { 0x080378A0, 416 },
};
struct TextImage gTextImagesTitle[39] = {
    { 0x08063818, 192 }, { 0, 112 }, { 0, 96 }, { 0x080BC320, 176 },
    { 0x080A5C50, 192 }, { 0x080019D8, 104 }, { 0x08060BB0, 184 }, { 0x08060050, 176 },
    { 0x01065D00, 168 }, { 0x010668D8, 168 }, { 0x010674B0, 144 }, { 0x01067ED8, 184 },
    { 0x01068BD0, 144 }, { 0x010695F8, 128 }, { 0x01069F00, 168 }, { 0x0106AAD8, 160 },
    { 0x08012308, 248 }, { 0x08010008, 256 }, { 0x08010008, 184 }, { 0x08011118, 72 },
    { 0x0106C318, 176 }, { 0x0106CF80, 200 }, { 0x0106B620, 184 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0x080B03D8, 80 }, { 0x08060008, 176 }, { 0x0804A468, 224 }, { 0x0804B430, 192 },
    { 0x0804C1B8, 216 }, { 0x0804D0F0, 232 }, { 0x08049800, 176 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0x08091CE0, 240 },
};

/* A textured rectangle whose corners are clamped at zero; the texture coordinates move by the
 * part that was cut off. The ROM's form has no s16 casts and no test on the sign of the corner. */
#define SCIS_RECT(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                                                 \
    {                                                                                                          \
        Gfx *_g = (Gfx *) (pkt);                                                                               \
                                                                                                               \
        _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s32) (xh), 0), 12, 12) |                      \
                        _SHIFTL(MAX((s32) (yh), 0), 0, 12));                                                   \
        _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s32) (xl), 0), 12, 12) |                         \
                        _SHIFTL(MAX((s32) (yl), 0), 0, 12));                                                   \
        gImmp1(pkt, G_RDPHALF_2,                                                                               \
               (_SHIFTL(((s) - MIN((((s32) (xl) * (s32) (dsdx)) >> 7), 0)), 16, 16) |                          \
                _SHIFTL(((t) - MIN((((s32) (yl) * (s32) (dtdy)) >> 7), 0)), 0, 16)));                          \
        gImmp1(pkt, G_RDPHALF_CONT, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16)));                          \
    }

/* Draws one text. kind is the table (enum TextImageKind), index the text in it, x and y the upper left
 * corner. extraHeight is added to the height of TEXT_NORMAL and TEXT_TIP texts, for pictures that are
 * higher than the rest. Large pictures are drawn in strips to fit the texture memory. */
Gfx *Menu_DrawTextImage(Gfx *gfx, s32 kind, s32 index, s32 x, s32 y, s32 extraHeight) {
    s32 i;
    s32 height;
    s32 wholeBlock = 1;
    s32 numStrips = 1;
    struct TextImage *image;

    switch (kind) {
    case TEXT_SMALL:
        height = 8;
        image = &gTextImagesSmall[index];
        break;
    case TEXT_SETTING:
        height = 10;
        image = &gTextImagesSettings[index];
        break;
    case TEXT_NORMAL:
        height = extraHeight + 10;
        image = &gTextImagesNormal[index];
        wholeBlock = 0;
        if (gTextImagesNormal[index].width) {}
        break;
    case TEXT_TITLE:
        height = 18;
        image = &gTextImagesTitle[index];
        wholeBlock = 0;
        if ((s32) image->width >= 228) {
            numStrips = 2;
            height = 9;
        }
        break;
    case TEXT_TIP:
        height = extraHeight + 14;
        image = &gTextImagesTips[index];
        wholeBlock = 0;
        if (extraHeight == 6) {
            numStrips = 5;
            height = 4;
        } else if ((s32) gTextImagesTips[index].width >= 291) {
            numStrips = 2;
            height = 7;
        }
        break;
    }
    for (i = 0; i < numStrips; i++) {
        if (wholeBlock) {
            gDPLoadTextureBlock(gfx++, image->texture, G_IM_FMT_IA, G_IM_SIZ_8b, image->width, height, 0, G_TX_CLAMP, G_TX_CLAMP,
                                0, 0, 0, 0);
        } else {
            gDPLoadTextureTile(gfx++, image->texture + image->width * height * i, G_IM_FMT_IA, G_IM_SIZ_8b, image->width, height, 0, 0,
                               image->width - 1, height - 1U, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
        }
        SCIS_RECT(gfx++, x << 2, (y + height * i) << 2, (image->width + x) << 2, (y + height * i + height) << 2, 0, 0, 0,
                  0x400, 0x400);
    }
    return gfx;
}
