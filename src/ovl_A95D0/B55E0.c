#include "common.h"
#include "fade.h"

/*
 * The change from one screen to the next: fades to and from black or white, and wipes, in which a picture
 * moves over the screen. Also the coloured rectangles that other files draw. There is one transition,
 * gFadeTransition. A screen starts it with FadeTransition_Set and goes on when gFadeTransitionDone is 1.
 */

/* done: 2 while it runs, 1 for one frame at the end. delay, length and holdTime in frames; a wipe has a fixed
 * speed and uses length to choose the picture. x, y: place of the picture. flicker is counted but not read.
 * drawPass: the value of gFadeDrawPass in which it is drawn. main/4C750 draws only with the value 1, at the
 * end of a frame. */
struct FadeTransition {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 phase;
    /* 0x04 */ s16 active;
    /* 0x06 */ s16 done;
    /* 0x08 */ s16 timer;
    /* 0x0A */ s16 delay;
    /* 0x0C */ s16 length;
    /* 0x0E */ s16 holdTime;
    /* 0x10 */ s16 r;
    /* 0x12 */ s16 g;
    /* 0x14 */ s16 b;
    /* 0x16 */ s16 alpha;
    /* 0x18 */ s16 x;
    /* 0x1A */ s16 y;
    /* 0x1C */ s16 flicker;
    /* 0x1E */ s16 flickerTimer;
    /* 0x20 */ s16 drawPass;
    /* 0x22 */ s16 isWipe;
}; /* size = 0x24 */

extern s32 gMenuPool;
extern s32 gScreen;
struct FadeTransition gFadeTransitionDefaults = { 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0 }; /* .data */
Gfx *gWipeDisplayListsA[2][2] = {
    { (Gfx *) 0x0105A798, (Gfx *) 0x0105A6B8 }, { (Gfx *) 0x0105B3C8, (Gfx *) 0x0105B2E8 },
};
Gfx *gWipeDisplayListsB[2][2] = {
    { (Gfx *) 0x0105BFF8, (Gfx *) 0x0105BF18 }, { (Gfx *) 0x0105CC28, (Gfx *) 0x0105CB48 },
};
struct FadeTransition gFadeTransition; /* .bss */
u16 gWipePerspNorm;
s16 gFadeDrawPass;

void FadeTransition_StepOut(struct FadeTransition *fade);
void FadeTransition_StepIn(struct FadeTransition *fade);
void FadeTransition_StepWipeOut(struct FadeTransition *fade);
void FadeTransition_StepWipeIn(struct FadeTransition *fade);
extern Vp segment1_viewport_6F008;
extern Mtx gMenuPoolSeg_1300;
extern Mtx gMenuPoolSeg_1340;
extern Gfx segment1_dl_6F5B0[];
extern s32 gPlayers;
void FadeTransition_Set(s32 type, u32 length, s32 delay);
void FadeTransition_Update(void);
Gfx *FadeTransition_Draw(Gfx *gfx);
Gfx *Rect_DrawBlended(Gfx *gfx, u32 left, u32 top, u32 right, u32 bottom, u32 r, u32 g, u32 b, u32 alpha);
Gfx *Rect_SetColor(Gfx *gfx, s32 r, s32 g, s32 b, s32 alpha);
Gfx *Rect_Fill(Gfx *gfx, s32 left, s32 top, s32 right, s32 bottom);

/* Starts a transition of the given type (FadeType). length and delay are in frames. */
void FadeTransition_Set(s32 type, u32 length, s32 delay) {
    struct FadeTransition *fade = &gFadeTransition;

    gFadeTransition = gFadeTransitionDefaults;
    switch (type) {
    case FADE_OUT_TO_BLACK:
        fade->type = FADE_OUT_TO_BLACK;
        fade->phase = 0;
        fade->delay = delay;
        fade->length = length;
        fade->holdTime = 0;
        fade->r = 0;
        fade->g = 0;
        fade->b = 0;
        fade->alpha = 0;
        break;
    case FADE_IN_FROM_BLACK:
        fade->type = FADE_IN_FROM_BLACK;
        fade->phase = 0;
        fade->delay = delay;
        fade->length = length;
        fade->holdTime = 0;
        fade->r = 0;
        fade->g = 0;
        fade->b = 0;
        fade->alpha = 0xFF;
        break;
    case FADE_IN_FROM_WHITE:
        fade->type = FADE_IN_FROM_WHITE;
        fade->phase = 0;
        fade->delay = delay;
        fade->length = length;
        fade->holdTime = 0;
        fade->r = 0xFF; fade->g = 0xFF; fade->b = 0xFF; /* one line: the store order depends on it */
        fade->alpha = 0xFF;
        break;
    case FADE_OUT_TO_WHITE:
        fade->type = FADE_OUT_TO_WHITE;
        fade->phase = 0;
        fade->delay = delay;
        fade->length = length;
        fade->holdTime = 0;
        fade->r = 0xFF; fade->g = 0xFF; fade->b = 0xFF; /* one line: the store order depends on it */
        fade->alpha = 0;
        break;
    case FADE_WIPE_AWAY_EARLY:
        fade->drawPass = 0;
    case FADE_WIPE_AWAY:
        fade->type = FADE_WIPE_AWAY;
        fade->phase = 0;
        fade->delay = delay;
        fade->length = length;
        fade->holdTime = 1;
        fade->x = 0x46;
        fade->y = 0x41;
        fade->isWipe = 1;
        break;
    case FADE_WIPE_OVER:
        fade->type = FADE_WIPE_OVER;
        fade->phase = 0;
        fade->delay = delay;
        fade->length = length;
        fade->holdTime = 1;
        fade->x = -0x109;
        fade->y = 0x41;
        fade->isWipe = 1;
        break;
    }
}

/* Moves the transition on by one frame, if there is one. */
void FadeTransition_Update(void) {
    struct FadeTransition *fade = &gFadeTransition;

    if (fade->done == 1) {
        fade->done = 0;
    }
    switch (fade->type) {
    case FADE_OUT_TO_BLACK:
    case FADE_OUT_TO_WHITE:
        fade->active = 1;
        fade->done = 2;
        FadeTransition_StepOut(&gFadeTransition);
        break;
    case FADE_IN_FROM_BLACK:
    case FADE_IN_FROM_WHITE:
        fade->active = 1;
        fade->done = 2;
        FadeTransition_StepIn(&gFadeTransition);
        break;
    case FADE_WIPE_AWAY:
    case FADE_WIPE_AWAY_EARLY:
        fade->active = 1;
        fade->done = 2;
        FadeTransition_StepWipeOut(&gFadeTransition);
        break;
    case FADE_WIPE_OVER:
        fade->active = 1;
        fade->done = 2;
        FadeTransition_StepWipeIn(&gFadeTransition);
        break;
    }
}

/* One frame of a fade that covers the picture: the opacity grows from 0 to 255. */
void FadeTransition_StepOut(struct FadeTransition *fade) {
    switch (fade->phase) {
    case FADE_PHASE_DELAY:
        if (fade->timer >= fade->delay) {
            fade->phase = FADE_PHASE_MOVE;
            fade->timer = 0;
        } else {
            fade->alpha = 0;
            fade->timer++;
        }
        break;
    case FADE_PHASE_MOVE:
        if (fade->timer <= fade->length) {
            fade->alpha = fade->timer * 255.0f / fade->length;
            fade->timer++;
        } else {
            fade->phase = FADE_PHASE_HOLD;
            fade->timer = 0;
            fade->alpha = 0xFF;
        }
        break;
    case FADE_PHASE_HOLD:
        if (fade->timer >= fade->holdTime) {
            gFadeTransition = gFadeTransitionDefaults;
            fade->done = 1;
        } else {
            fade->timer++;
        }
        break;
    }
}

/* One frame of a fade that uncovers the picture: the opacity falls from 255 to 0. */
void FadeTransition_StepIn(struct FadeTransition *fade) {
    switch (fade->phase) {
    case FADE_PHASE_DELAY:
        if (fade->timer >= fade->delay) {
            fade->phase = FADE_PHASE_MOVE;
            fade->timer = 0;
        } else {
            fade->alpha = 0;
            fade->timer++;
        }
        break;
    case FADE_PHASE_MOVE:
        if (fade->timer <= fade->length) {
            fade->alpha = (f32) (fade->length - fade->timer) / fade->length * 255.0f;
            fade->timer++;
        } else {
            fade->phase = FADE_PHASE_HOLD;
            fade->timer = 0;
            fade->alpha = 0;
        }
        break;
    case FADE_PHASE_HOLD:
        if (fade->timer >= fade->holdTime) {
            gFadeTransition = gFadeTransitionDefaults;
            fade->done = 1;
        } else {
            fade->timer++;
        }
        break;
    }
}

/* One frame of a wipe that uncovers the screen: the picture moves to the right, 20 units per frame, until
 * it is out of sight. Builds its matrices in the frame's display list buffer. */
void FadeTransition_StepWipeOut(struct FadeTransition *fade) {
    switch (fade->phase) {
    case FADE_PHASE_DELAY:
        if (fade->timer >= fade->delay) {
            fade->phase = FADE_PHASE_MOVE;
            fade->timer = 0;
        } else {
            fade->timer++;
        }
        break;
    case FADE_PHASE_MOVE:
        fade->timer++;
        if (fade->length == 0) {
            fade->x += 0x14;
        } else {
            fade->x += 0x14;
        }
        if (fade->x >= 0xFA) {
            fade->phase = FADE_PHASE_HOLD;
            fade->x = 0xFA;
            fade->timer = 0;
        }
        break;
    case FADE_PHASE_HOLD:
        if (fade->timer >= fade->holdTime) {
            gFadeTransition = gFadeTransitionDefaults;
            fade->done = 1;
        } else {
            fade->timer++;
        }
        break;
    }
    Mtx_Perspective(gMenuPool + 0x1300, &gWipePerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(gMenuPool + 0x1340, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, fade->x, fade->y, -250.0f, 0.05f);
    fade->flickerTimer++;
    if (fade->flickerTimer >= 2) {
        fade->flickerTimer = 0;
        fade->flicker ^= 1;
    }
}

/* One frame of a wipe that covers the screen: the picture comes in from the left, 20 units per frame, with
 * a sound at the start. Builds its matrices in the frame's display list buffer. */
void FadeTransition_StepWipeIn(struct FadeTransition *fade) {
    switch (fade->phase) {
    case FADE_PHASE_DELAY:
        if (fade->timer >= fade->delay) {
            fade->phase = FADE_PHASE_MOVE;
            fade->timer = 0;
            if (gScreen != 8) {
                if (fade->length == 2) {
                    Audio_PlayEvent(0x38, 0);
                } else {
                    Audio_PlayEvent(0x2A, 0);
                }
            }
        } else {
            fade->timer++;
        }
        break;
    case FADE_PHASE_MOVE:
        fade->timer++;
        if (fade->length == 0) {
            fade->x += 0x14;
        } else {
            fade->x += 0x14;
        }
        if (fade->x >= -0x55) {
            fade->phase = FADE_PHASE_HOLD;
            fade->x = -0x55;
            fade->timer = 0;
        }
        break;
    case FADE_PHASE_HOLD:
        if (fade->timer >= fade->holdTime) {
            gFadeTransition = gFadeTransitionDefaults;
            fade->done = 1;
        } else {
            fade->timer++;
        }
        break;
    }
    Mtx_Perspective(gMenuPool + 0x1300, &gWipePerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(gMenuPool + 0x1340, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, fade->x, fade->y, -250.0f, 0.05f);
    fade->flickerTimer++;
    if (fade->flickerTimer >= 2) {
        fade->flickerTimer = 0;
        fade->flicker ^= 1;
    }
}

/* Draws the transition, if this is its draw pass: a blended rectangle over the screen, or the picture of
 * the wipe, of which two versions alternate from frame to frame. */
Gfx *FadeTransition_Draw(Gfx *gfx) {
    struct FadeTransition *fade = &gFadeTransition;

    Gfx **dl;
    Gfx *first;
    Gfx *second;

    if (fade->type == FADE_NONE || fade->active == 0) {
        return gfx;
    }
    if (fade->drawPass != gFadeDrawPass) {
        return gfx;
    }
    switch (fade->type) {
    case FADE_OUT_TO_BLACK:
    case FADE_IN_FROM_BLACK:
        if (gPlayers == 1) {
            gfx = Rect_DrawBlended(gfx, 8, 0x14, 0x136, 0xDA, fade->r, fade->g, fade->b, fade->alpha);
        } else {
            gfx = Rect_DrawBlended(gfx, 8, 0xC, 0x136, 0xE4, fade->r, fade->g, fade->b, fade->alpha);
        }
        break;
    case FADE_OUT_TO_WHITE:
    case FADE_IN_FROM_WHITE:
        if (gPlayers == 1) {
            gfx = Rect_DrawBlended(gfx, 8, 0x14, 0x136, 0xDA, fade->r, fade->g, fade->b, fade->alpha);
        } else {
            gfx = Rect_DrawBlended(gfx, 8, 0xC, 0x136, 0xE4, fade->r, fade->g, fade->b, fade->alpha);
        }
        break;
    case FADE_WIPE_AWAY:
    case FADE_WIPE_OVER:
    case FADE_WIPE_AWAY_EARLY:
        gImmp1(gfx++, G_RDPHALF_1, gWipePerspNorm);
        gSPMatrix(gfx++, &gMenuPoolSeg_1300, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(gfx++, &gMenuPoolSeg_1340, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, segment1_dl_6F5B0);
        if (fade->length == 0) {
            dl = gWipeDisplayListsA[fade->timer & 1];
        } else {
            dl = gWipeDisplayListsB[fade->timer & 1];
        }
        first = dl[0];
        second = dl[1];
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, first);
        gDPPipeSync(gfx++);
        gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_XLU_SURF2);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
        gSPDisplayList(gfx++, second);
        break;
    }
    return gfx;
}

/* Draws one rectangle in a colour with an opacity, 0 to 255, and sets up everything it needs. The right
 * and bottom edges are part of it. */
Gfx *Rect_DrawBlended(Gfx *gfx, u32 left, u32 top, u32 right, u32 bottom, u32 r, u32 g, u32 b, u32 alpha) {
    if (r > 0xFF) {
        r = 0xFF;
    }
    if (g > 0xFF) {
        g = 0xFF;
    }
    if (b > 0xFF) {
        b = 0xFF;
    }
    if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    if (left >= 0x140 && right >= 0x140) {
        return gfx;
    }
    if (top >= 0xF0 && bottom >= 0xF0) {
        return gfx;
    }
    if (left >= 0x140) {
        left = 0;
    }
    if (right >= 0x140) {
        right = 0x13F;
    }
    if (top >= 0xF0) {
        top = 0;
    }
    if (bottom >= 0xF0) {
        bottom = 0xF0;
    }
    gSPViewport(gfx++, &segment1_viewport_6F008);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_SHADE);
    gSPTexture(gfx++, 0, 0, 0, 0, G_OFF);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetPrimColor(gfx++, 0, 0, r, g, b, alpha);
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPFillRectangle(gfx++, left, top, right + 1, bottom + 1);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    return gfx;
}

/* Sets everything up for a number of Rect_Fill calls in one colour. An alpha of 0xFF draws without
 * blending. */
Gfx *Rect_SetColor(Gfx *gfx, s32 r, s32 g, s32 b, s32 alpha) {
    gSPViewport(gfx++, &segment1_viewport_6F008);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_SHADE);
    gSPTexture(gfx++, 0, 0, 0, 0, G_OFF);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    if (alpha == 0xFF) {
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    }
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetPrimColor(gfx++, 0, 0, r, g, b, alpha);
    return gfx;
}

/* Draws one rectangle in the colour of Rect_SetColor, clipped to the screen. */
Gfx *Rect_Fill(Gfx *gfx, s32 left, s32 top, s32 right, s32 bottom) {
    s32 visible = 1;

    if (left >= 0x140) {
        visible = 0;
    } else if (right < 0) {
        visible = 0;
    } else if (top >= 0xF0) {
        visible = 0;
    } else if (bottom < 0) {
        visible = 0;
    }
    if (visible == 0) {
        return gfx;
    }
    if (left < 0) {
        left = 0;
    }
    if (right >= 0x140) {
        right = 0x13F;
    }
    if (top < 0) {
        top = 0;
    }
    if (bottom >= 0xF0) {
        bottom = 0xEF;
    }
    gDPFillRectangle(gfx++, left, top, right + 1, bottom + 1);
    return gfx;
}
