#include "common.h"
#include "fade.h"
#include "font.h"

/*
 * AUDIO: stereo, mono or headphones, music on or off, and a list of the pieces of music to listen to. Game
 * state 0x48, and 0x49 while it is left. Entered from the options through Mode_StartAudioOptions. The three values are in
 * gAudioSettings; the first two are also kept in gSaveFlags, bits 6 and 7 the output, bit 5 set for music off.
 */

struct AudioMenuItem { /* 0x0 */ s16 shiftX; /* 0x4 */ s32 text; };

struct AudioMenuLimits { /* 0x0 */ s32 min; /* 0x4 */ s32 max; };
struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void AudioMenu_Leave(s32 nextState);
extern s32 gAudioSettings[];
extern s8 gSaveFlags;
extern struct InputRecord gInput[];
extern s32 gViewIndex;
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F550[];
extern Gfx segment1_dl_6F628[];
extern s16 gFadeTransitionDone;

s32 gAudioMenuCursor = 0; /* 0 output, 1 music, 2 listen to music, 3 end */
s32 gAudioMenuDefaults[3] = { 0, 1, 0 };
struct AudioMenuItem gAudioMenuItems[3] = { { 0, 0x33 }, { 0, 0x36 }, { 0, 0x39 } };
s32 gAudioMenuOutputTexts[3] = { 0x34, 0x35, 0x55 };
s32 gAudioMenuMusicTexts[2] = { 0x38, 0x37 };
struct AudioMenuLimits gAudioMenuLimits[4] = { { 0, 2 }, { 0, 1 }, { 0, 0x19 }, { 0, 0 } };
s32 D_802C61C0_ovl_1CA480[4]; /* not used */

/* One frame of the screen: draws the lines and their values, then reads the buttons, or saves and goes
 * back to the options when the fade is over. */
Gfx *AudioMenu_Run(Gfx *gfx) {
    s32 i;
    s32 style;
    s32 text;
    s32 isNumber;
    s32 *value;
    struct AudioMenuItem *item;
    s8 buf[0xC];

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x48) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < 3; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x1C, i * 0x15 + 0x64, 0x94, 0x10);
        gfx = Gfx_DrawPanel(gfx, 0, 0xB2, i * 0x15 + 0x64, 0x69, 0x10);
    }
    gfx = Gfx_DrawPanel(gfx, 0, 0x6A, 0xA3, 0x6B, 0x10);
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, 0x13, 0x7A, 0x32, 0);
    for (i = 0, item = gAudioMenuItems, value = gAudioSettings; i < 3; i++, item++, value++) {
        if (i == gAudioMenuCursor) {
            style = 6;
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, 1, item->text, item->shiftX + 0x26, i * 0x15 + 0x67, 0);
        gfx = Font_DrawString(gfx, 2, ">", 0x9E, i * 0x15 + 0x66);
        if (i == gAudioMenuCursor) {
            if (*value == gAudioMenuDefaults[i]) {
                style = 6;
            } else if (i == 2) {
                style = 6;
            } else {
                style = 4;
            }
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (i == 0) {
            isNumber = 0;
            text = gAudioMenuOutputTexts[*value];
        } else if (i == 1) {
            isNumber = 0;
            text = gAudioMenuMusicTexts[*value];
        } else {
            isNumber = 1;
            sprintf(buf, "%d", *value);
        }
        if (isNumber == 0) {
            gfx = Menu_DrawTextImage(gfx, 1, text, 0xBC, i * 0x15 + 0x67, 0);
        } else {
            gfx = Font_DrawString(gfx, 2, buf, 0xBC, i * 0x15 + 0x66);
        }
    }
    if (gAudioMenuCursor == 3) {
        style = 6;
    } else {
        style = 0;
    }
    gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 1, 0x3F, 0x90, 0xA6, 0);
    if (gGameState == 0x48) {
        AudioMenu_UpdateInput();
    } else if (gFadeTransitionDone == 1) {
        Mode_StartOptions();
        Save_WriteProgress();
    }
    return gfx;
}

/* The buttons: up and down move the mark, left and right change a value, A, Z or Start plays the piece of
 * music or ends, B ends. On the first two lines playSound is read without a value. */
void AudioMenu_UpdateInput(void) {
    struct AudioMenuLimits *limits;
    s32 playSound;

    if (gInput[2].pressed & 0xB000) {
        if (gAudioMenuCursor == 2) {
            playSound = 1;
            Audio_PlaySoundTest(gAudioSettings[gAudioMenuCursor]);
        } else if (gAudioMenuCursor == 3) {
            playSound = 1;
            AudioMenu_Leave(0x3C);
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x11, 0);
        }
    } else if (gInput[2].pressed & 0x4000) {
            AudioMenu_Leave(0x3C);
            Audio_PlayEvent(0x16, 0);
        } else if (gInput->pressed & 0x800) {
            gAudioMenuCursor -= 1;
            if (gAudioMenuCursor < 0) {
                gAudioMenuCursor = 3;
            }
            Audio_PlayEvent(0x10, 0);
        } else if (gInput->pressed & 0x400) {
            gAudioMenuCursor += 1;
            if (gAudioMenuCursor >= 4) {
                gAudioMenuCursor = 0;
            }
            Audio_PlayEvent(0x10, 0);
        } else if (gInput->pressed & 0x200) {
            if (gAudioMenuCursor != 3) {
                limits = &gAudioMenuLimits[gAudioMenuCursor];
                gAudioSettings[gAudioMenuCursor] -= 1;
                if (gAudioSettings[gAudioMenuCursor] < limits->min) {
                    gAudioSettings[gAudioMenuCursor] = limits->max;
                }
                AudioMenu_ApplySetting();
            }
            Audio_PlayEvent(0x10, 0);
        } else if (gInput->pressed & 0x100) {
            if (gAudioMenuCursor != 3) {
                limits = &gAudioMenuLimits[gAudioMenuCursor];
                gAudioSettings[gAudioMenuCursor] += 1;
                if (limits->max < gAudioSettings[gAudioMenuCursor]) {
                    gAudioSettings[gAudioMenuCursor] = limits->min;
                }
                AudioMenu_ApplySetting();
            }
            Audio_PlayEvent(0x10, 0);
        }
}

/* Hands a changed output or music setting to the audio code and keeps it in gSaveFlags. */
void AudioMenu_ApplySetting(void) {
    if (gAudioMenuCursor == 0) {
        if (gAudioSettings[gAudioMenuCursor] == 0) {
            Audio_SetSoundMode(0);
            gSaveFlags &= 0x3F;
        } else if (gAudioSettings[gAudioMenuCursor] == 1) {
            Audio_SetSoundMode(3);
            gSaveFlags &= 0x3F;
            gSaveFlags |= 0x40;
        } else {
            Audio_SetSoundMode(1);
            gSaveFlags &= 0x3F;
            gSaveFlags |= 0x80;
        }
    } else if (gAudioMenuCursor == 1) {
        if (gAudioSettings[gAudioMenuCursor] == 1) {
            Audio_EnableMusic();
            gSaveFlags &= 0xDF;
        } else {
            Audio_DisableMusic();
            gSaveFlags |= 0x20;
        }
    }
}


/* Begins to leave the screen for a game state: starts the fade and fades the music. */
void AudioMenu_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x49;
    gScreen = 0x14;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(FADE_OUT_TO_BLACK, 4, 0);
    Menu_AddBanner(0, 0);
    if (gNextGameState == 0x3C) {
        Audio_FadeOutScene(9);
    }
}
