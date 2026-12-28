/* The SAVE AND LOAD screen of the options (game states 64 and 65): copies the watercraft settings of one
 * rider, or the times and scores, from one of Game Pak and Controller Pak to the other, or erases one of
 * them. gStateStep is the step (enum SaveLoadStep). gSaveLoadTarget is the pak that is written or erased. */
#include "common.h"
#include "menu.h"

struct ActionText { /* 0x0 */ s16 x; /* 0x4 */ s32 text; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[4]; };
#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2
extern u8 save_load_message_0[];
extern u8 save_load_message_2[];
extern u8 save_load_message_4[];
extern u8 save_load_message_5[];
extern u8 save_load_message_6[];
extern struct S_801CE5F8 *gMenuPool;
extern f32 gSinTable[];
Gfx *SaveLoad_DrawMessageText(Gfx *gfx, s32 steady);
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void SaveLoad_ShowProgress(s32 kind);
void SaveLoad_Leave(void);
Gfx *SaveLoad_DrawScreen(Gfx *gfx);
void SaveLoad_ShowError(s32 error);
Gfx *SaveLoad_DrawMessage(Gfx *gfx);
void SaveLoad_HandleInput(void);
void SaveLoad_UpdateMessage(void);
extern s32 gViewIndex;
extern s16 gFadeTransitionDone;
extern struct InputRecord gInput[];
extern s8 gSaveFlags;
extern s32 gAudioSettings[];
extern s32 gMusicOn;

s32 gSaveLoadAction = 0;                            /* 0 COPY, 1 ERASE, 2 END */
s32 gSaveLoadTarget = 0;                            /* pak written or erased: 0 Game Pak, 1 Controller Pak */
s32 gSaveLoadData = 0;                              /* 0 WATERCRAFT, 1 TIMES & SCORES */
s32 gSaveLoadRiderCursor = 0;
s32 gSaveLoadRiderFileIds[4] = { 1, 2, 3, 4 };
s32 gSaveLoadConfirm = 1;                           /* 0 EXECUTE, 1 CANCEL */
s32 gSaveLoadPakError = 0;
s32 gSaveLoadErrorStep = 0;
s32 D_802C8D7C_ovl_1CBAF0 = 0;
s32 gSaveLoadWorkReady = 0;
s32 gSaveLoadProgressStep = 0;
s32 gSaveLoadBlinkDirection = 0;
s32 gSaveLoadBlinkTimer = 0;
s32 gSaveLoadArrowStep = 0;
s32 gSaveLoadArrowTimer = 0;
s32 gSaveLoadTurnAngle = 0x200;
struct ActionText gSaveLoadActionTexts[3] = { { 0, 0 }, { -3, 1 }, { 4, 0x3F } };
s32 gSaveLoadHeadingShift[3] = { 1, -3, 5 };
s32 gSaveLoadMessageTimer = 0;
s32 gSaveLoadForPlayer2 = 0;
s32 gSaveLoadPanelVisible = 0;
s32 gSaveLoadPanelTimer = 0;
s32 gSaveLoadPanelStep = 0;                         /* 0 opens, 1 choose, 2 closes */
s32 gSaveLoadPanelOpen = 0;
s32 D_802C8DD8_ovl_1CBAF0[2] = { 0, 0 };
s32 gSaveLoadRiderAtPlace[4] = { 0, 2, 3, 1 };
s32 gSaveLoadMessageX;
s32 gSaveLoadMessageY;
s32 gSaveLoadMessageFrames;
s32 gSaveLoadMessage;
u32 gSaveLoadBlinkColor;
u32 gSaveLoadArrowRed;
u32 gSaveLoadArrowGreen;
u16 gSaveLoadPerspNorm;
s32 gSaveLoadPanelX;
s32 gSaveLoadPanelY;
s32 gSaveLoadPanelWidth;
s32 gSaveLoadPanelHeight;
extern Gfx segment1_dl_6F488[];
extern Gfx segment1_dl_6F550[];
extern Gfx segment1_dl_6F628[];
extern Mtx gIdentityMtxSeg;
extern Mtx gMenuPoolSeg;
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80[];
extern s32 gDrawBufferIndex;
extern s32 gFrameBuffers[];
extern u8 save_load_8061B10[];
extern Gfx save_load_dl_FAB0[];
extern Gfx save_load_dl_FB30[];
extern Gfx save_load_dl_FB88[];
extern Gfx save_load_dl_FBE0[];
extern Gfx save_load_dl_FC08[];
extern Gfx save_load_dl_FC48[];
extern Gfx save_load_dl_FC68[];
extern Gfx save_load_dl_FCA8[];
extern Gfx save_load_dl_FCC8[];
extern Gfx save_load_dl_FD08[];
extern Gfx save_load_dl_FDD0[];
extern Gfx save_load_dl_FDE0[];
extern Gfx save_load_dl_FDF0[];
extern Gfx save_load_dl_FE00[];

/* Blinks the frames and the arrow, and turns the chosen rider. */
void SaveLoad_Update(void) {
    s32 i;
    f32 eyeX;
    f32 eyeZ;
    f32 scale[4][4];
    f32 view[4][4];
    f32 model[4][4];
    s32 pad;
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    if (gSaveLoadBlinkDirection == 0) {
        gSaveLoadBlinkColor = (f32) gSaveLoadBlinkTimer * 255.0f / 4;
    } else {
        gSaveLoadBlinkColor = (4 - (f32) gSaveLoadBlinkTimer) * 255.0f / 4;
    }
    gSaveLoadBlinkTimer += 1;
    if (gSaveLoadBlinkTimer >= 4) {
        gSaveLoadBlinkTimer = 0;
        gSaveLoadBlinkDirection ^= 1;
    }
    switch (gSaveLoadArrowStep) {
    case 0:
        gSaveLoadArrowRed = gSaveLoadArrowTimer * 255.0f / 2.0f;
        gSaveLoadArrowGreen = 0;
        break;
    case 1:
        gSaveLoadArrowRed = 255;
        gSaveLoadArrowGreen = gSaveLoadArrowTimer * 255.0f / 2.0f;
        break;
    case 2:
        gSaveLoadArrowRed = 255;
        gSaveLoadArrowGreen = (2 - gSaveLoadArrowTimer) * 255.0f / 2.0f;
        break;
    case 3:
        gSaveLoadArrowRed = (2 - gSaveLoadArrowTimer) * 255.0f / 2.0f;
        gSaveLoadArrowGreen = 0;
        break;
    }
    gSaveLoadArrowTimer += 1;
    if (gSaveLoadArrowTimer >= 2) {
        gSaveLoadArrowTimer = 0;
        gSaveLoadArrowStep += 1;
        if (gSaveLoadArrowStep == 4) {
            gSaveLoadArrowStep = 0;
        }
    }
    if ((gStateStep == SAVE_LOAD_RIDER) || (gStateStep == SAVE_LOAD_CONFIRM_CRAFT) || (gStateStep == SAVE_LOAD_COPYING_CRAFT) || (gStateStep == SAVE_LOAD_PLAYER)) {
        Mtx_Perspective(&gMenuPool->unkA40, &gSaveLoadPerspNorm, 33.0f, 1.0f, 16.0f, 1024.0f, 0.0f, 0.0f);
        Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.07f);
        for (i = 0; i < 4; i++) {
            if (i == gSaveLoadRiderCursor) {
                eyeX = gSinTable[(gSaveLoadTurnAngle % 4096 + 0x400) & 0xFFF] * 500.0f;
                eyeZ = gSinTable[(gSaveLoadTurnAngle % 4096) & 0xFFF] * 500.0f;
            } else {
                eyeX = gSinTable[0x600] * 500.0f;
                eyeZ = gSinTable[0x200] * 500.0f;
            }
            Mtx_LookAt(viewFixed, view, eyeX, 500.0f, eyeZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
            Mtx_ToFloat(scaleFixed, scale);
            Mtx_Multiply(view, scale, model);
            Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
        }
        gSaveLoadTurnAngle += 0x18;
        if (gSaveLoadTurnAngle >= 0x1000) {
            gSaveLoadTurnAngle -= 0x1000;
        }
    }
}

/* Draws the screen and handles its input. An error of the Controller Pak is shown first; buttons count
 * again when its message is gone. */
Gfx *SaveLoad_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x40) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gfx = SaveLoad_DrawScreen(gfx);
    if (gSaveLoadPakError != 0) {
        SaveLoad_ShowError(gSaveLoadPakError);
        gSaveLoadPakError = 0;
    }
    gfx = SaveLoad_DrawMessage(gfx);
    if (gGameState == 0x40) {
        if (gSaveLoadErrorStep == 0) {
            SaveLoad_HandleInput();
        } else {
        SaveLoad_UpdateMessage();
        }
    } else if (gFadeTransitionDone == 1) {
        Mode_StartOptions();
    }
    return gfx;
}

/* Runs the present step and plays the sound it returns: 1 chosen, 2 back, 3 and 4 moved, 5 executed. */
void SaveLoad_HandleInput(void) {
    s32 pad;
    s32 sound;

    switch (gStateStep) {
    case SAVE_LOAD_ACTION:
        sound = SaveLoad_ChooseAction();
        break;
    case SAVE_LOAD_COPY_TARGET:
    case SAVE_LOAD_ERASE_TARGET:
        sound = SaveLoad_ChooseTarget();
        break;
    case SAVE_LOAD_DATA:
        sound = SaveLoad_ChooseData();
        break;
    case SAVE_LOAD_RIDER:
        sound = SaveLoad_ChooseRider();
        break;
    case SAVE_LOAD_PLAYER:
        sound = SaveLoad_ChoosePlayer();
        break;
    case SAVE_LOAD_CONFIRM_ERASE:
        sound = SaveLoad_ConfirmErase();
        break;
    case SAVE_LOAD_CONFIRM_RECORDS:
        sound = SaveLoad_ConfirmCopyRecords();
        break;
    case SAVE_LOAD_CONFIRM_CRAFT:
        sound = SaveLoad_ConfirmCopyCraft();
        break;
    case SAVE_LOAD_COPYING_CRAFT:
        sound = SaveLoad_CopyCraft();
        break;
    case SAVE_LOAD_COPYING_RECORDS:
        sound = SaveLoad_CopyRecords();
        break;
    case SAVE_LOAD_ERASING:
        sound = SaveLoad_Erase();
        break;
    }
    if (sound == 1) {
        Audio_PlayEvent(0x11, 0);
        return;
    }
    if (sound == 2) {
        Audio_PlayEvent(0x16, 0);
        return;
    }
    if (sound == 3) {
        Audio_PlayEvent(0x10, 0);
        return;
    }
    if (sound == 4) {
        Audio_PlayEvent(0x10, 0);
        return;
    }
    if (sound == 5) {
        Audio_PlayEvent(0x37, 0);
    }
}

/* COPY, ERASE or END. */
s32 SaveLoad_ChooseAction(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        if (gSaveLoadAction == 0) {
            gStateStep = SAVE_LOAD_COPY_TARGET;
            gSaveLoadTarget = 0;
            sound = 1;
        } else if (gSaveLoadAction == 1) {
            gStateStep = SAVE_LOAD_ERASE_TARGET;
            gSaveLoadTarget = 0;
            sound = 1;
        } else {
            SaveLoad_Leave();
            sound = 1;
        }
    } else if (gInput->pressed & B_BUTTON) {
        sound = 2;
        SaveLoad_Leave();
    } else if (gInput->pressed & L_JPAD) {
        sound = 3;
        gSaveLoadAction -= 1;
        if (gSaveLoadAction < 0) {
            gSaveLoadAction = 2;
        }
    } else if (gInput->pressed & R_JPAD) {
        sound = 4;
        gSaveLoadAction += 1;
        if (gSaveLoadAction >= 3) {
            gSaveLoadAction = 0;
        }
    }
    return sound;
}

/* Game Pak or Controller Pak: the one to copy to, or the one to erase. Checks that the Controller Pak has
 * the file, or room for it if it is the one to copy to. */
s32 SaveLoad_ChooseTarget(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        sound = 1;
        if (gStateStep == SAVE_LOAD_COPY_TARGET) {
            if (gSaveLoadTarget == 0) {
                gSaveLoadPakError = Save_PakFind();
            } else {
                gSaveLoadPakError = Save_PakFind();
                if (gSaveLoadPakError == 4) {
                    gSaveLoadPakError = Save_PakCheckSpace();
                }
            }
            if (gSaveLoadPakError == 0) {
                gStateStep = SAVE_LOAD_DATA;
                gSaveLoadData = 0;
            }
        } else {
            if (gSaveLoadTarget == 1) {
                gSaveLoadPakError = Save_PakFind();
            }
            if (gSaveLoadPakError == 0) {
                gStateStep = SAVE_LOAD_CONFIRM_ERASE;
                gSaveLoadConfirm = 1;
                Audio_PlaySaveMenuVoice(3);
            }
        }
    } else if (gInput->pressed & B_BUTTON) {
        sound = 2;
        gStateStep = SAVE_LOAD_ACTION;
        gSaveLoadTarget = 0;
    } else if (gInput->pressed & L_JPAD) {
        sound = 3;
        gSaveLoadTarget -= 1;
        if (gSaveLoadTarget < 0) {
            gSaveLoadTarget = 1;
        }
    } else if (gInput->pressed & R_JPAD) {
        sound = 4;
        gSaveLoadTarget += 1;
        if (gSaveLoadTarget >= 2) {
            gSaveLoadTarget = 0;
        }
    }
    return sound;
}

/* WATERCRAFT or TIMES & SCORES. Copying times and scores to the Game Pak first shows that both sets will be
 * unified. */
s32 SaveLoad_ChooseData(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        sound = 1;
        if (gSaveLoadData == 0) {
            gStateStep = SAVE_LOAD_RIDER;
            gSaveLoadRiderCursor = 0;
            gSaveLoadTurnAngle = 0x200;
        } else {
            gStateStep = SAVE_LOAD_CONFIRM_RECORDS;
            gSaveLoadConfirm = 1;
            if (gSaveLoadTarget == 0) {
                SaveLoad_ShowProgress(2);
            }
            Audio_PlaySaveMenuVoice(3);
            sound = 1;
        }
    } else if (gInput->pressed & B_BUTTON) {
        sound = 2;
        gStateStep = SAVE_LOAD_COPY_TARGET;
    } else if (gInput->pressed & L_JPAD) {
        sound = 3;
        gSaveLoadData -= 1;
        if (gSaveLoadData < 0) {
            gSaveLoadData = 1;
        }
    } else if (gInput->pressed & R_JPAD) {
        sound = 4;
        gSaveLoadData += 1;
        if (gSaveLoadData >= 2) {
            gSaveLoadData = 0;
        }
    }
    return sound;
}

/* Chooses the rider whose settings are copied. */
s32 SaveLoad_ChooseRider(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        sound = 1;
        if (gSaveLoadTarget == 0) {
            gStateStep = SAVE_LOAD_PLAYER;
            gSaveLoadForPlayer2 = 0;
            gSaveLoadPanelVisible = 0;
            gSaveLoadPanelTimer = 0;
            gSaveLoadPanelStep = 0;
        } else {
            gStateStep = SAVE_LOAD_CONFIRM_CRAFT;
            gSaveLoadConfirm = 1;
            Audio_PlaySaveMenuVoice(3);
            sound = 1;
        }
    } else if (gInput->pressed & B_BUTTON) {
        sound = 2;
        gStateStep = SAVE_LOAD_DATA;
    } else if (gInput->pressed & L_JPAD) {
        gSaveLoadTurnAngle = 0x200;
        sound = 3;
        gSaveLoadRiderCursor -= 1;
        if (gSaveLoadRiderCursor < 0) {
            gSaveLoadRiderCursor = 3;
        }
    } else if (gInput->pressed & R_JPAD) {
        gSaveLoadTurnAngle = 0x200;
        sound = 4;
        gSaveLoadRiderCursor += 1;
        if (gSaveLoadRiderCursor >= 4) {
            gSaveLoadRiderCursor = 0;
        }
    }
    return sound;
}

/* Copying to the Game Pak only: opens a panel with FOR 1P and FOR 2P, the player who gets the settings. */
s32 SaveLoad_ChoosePlayer(void) {
    s32 sound;
    f32 remaining;
    f32 done;

    sound = 0;
    switch (gSaveLoadPanelStep) {                /* irregular */
    case 0:
        gSaveLoadPanelVisible = 1;
        gSaveLoadPanelTimer += 1;
        remaining = (f32) (5 - gSaveLoadPanelTimer) / 5.0f;
        done = (f32) gSaveLoadPanelTimer / 5.0f;
        gSaveLoadPanelX = (s32) (129.0f * remaining) + 0x1F;
        gSaveLoadPanelY = (s32) (20.0f * remaining) + 0x89;
        gSaveLoadPanelWidth = (s32) (258.0f * done);
        gSaveLoadPanelHeight = (s32) (40.0f * done);
        if (gSaveLoadPanelTimer >= 5) {
            gSaveLoadPanelStep = 1;
            gSaveLoadPanelOpen = 1;
        }
        break;
    case 1:
        if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
            gStateStep = SAVE_LOAD_CONFIRM_CRAFT;
            gSaveLoadConfirm = 1;
            sound = 1;
            Audio_PlaySaveMenuVoice(3);
        } else if (gInput->pressed & B_BUTTON) {
            gSaveLoadPanelStep = 2;
            gSaveLoadPanelTimer = 0;
            sound = 2;
            gSaveLoadPanelOpen = 0;
        } else if (gInput->pressed & L_JPAD) {
            sound = 3;
            gSaveLoadForPlayer2 ^= 1;
        } else if (gInput->pressed & R_JPAD) {
            sound = 4;
            gSaveLoadForPlayer2 ^= 1;
        }
        break;
    case 2:
        gSaveLoadPanelVisible = 1;
        gSaveLoadPanelTimer += 1;
        done = (f32) (5 - gSaveLoadPanelTimer) / 5.0f;
        remaining = (f32) gSaveLoadPanelTimer / 5.0f;
        gSaveLoadPanelX = (s32) (129.0f * remaining) + 0x1F;
        gSaveLoadPanelY = (s32) (20.0f * remaining) + 0x89;
        gSaveLoadPanelWidth = (s32) (258.0f * done);
        gSaveLoadPanelHeight = (s32) (40.0f * done);
        if (gSaveLoadPanelTimer >= 5) {
            gSaveLoadPanelStep = 0;
            gStateStep = SAVE_LOAD_RIDER;
        }
        break;
    }
    return sound;
}

/* EXECUTE or CANCEL before erasing. */
s32 SaveLoad_ConfirmErase(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        sound = 1;
        if (gSaveLoadConfirm == 0) {
            sound = 5;
            gStateStep = SAVE_LOAD_ERASING;
            SaveLoad_ShowProgress(4);
        } else {
            gStateStep = SAVE_LOAD_ERASE_TARGET;
        }
    } else if (gInput->pressed & B_BUTTON) {
        sound = 2;
        gStateStep = SAVE_LOAD_ERASE_TARGET;
    } else if (gInput->pressed & L_JPAD) {
        sound = 3;
        gSaveLoadConfirm -= 1;
        if (gSaveLoadConfirm < 0) {
            gSaveLoadConfirm = 1;
        }
    } else if (gInput->pressed & R_JPAD) {
        sound = 4;
        gSaveLoadConfirm += 1;
        if (gSaveLoadConfirm >= 2) {
            gSaveLoadConfirm = 0;
        }
    }
    return sound;
}

/* EXECUTE or CANCEL before copying the times and scores. */
s32 SaveLoad_ConfirmCopyRecords(void) {
    s32 sound;

    sound = 0;
    gSaveLoadWorkReady = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        gSaveLoadProgressStep = 0;
        sound = 1;
        if (gSaveLoadConfirm == 0) {
            sound = 5;
            gStateStep = SAVE_LOAD_COPYING_RECORDS;
            SaveLoad_ShowProgress(3);
        } else {
            gStateStep = SAVE_LOAD_COPY_TARGET;
        }
    } else if (gInput->pressed & B_BUTTON) {
        gStateStep = SAVE_LOAD_DATA;
        sound = 2;
        gSaveLoadProgressStep = 0;
    } else if (gInput->pressed & L_JPAD) {
        sound = 3;
        gSaveLoadConfirm -= 1;
        if (gSaveLoadConfirm < 0) {
            gSaveLoadConfirm = 1;
        }
    } else if (gInput->pressed & R_JPAD) {
        sound = 4;
        gSaveLoadConfirm += 1;
        if (gSaveLoadConfirm >= 2) {
            gSaveLoadConfirm = 0;
        }
    }
    return sound;
}

/* EXECUTE or CANCEL before copying the settings of a rider. */
s32 SaveLoad_ConfirmCopyCraft(void) {
    s32 sound;

    sound = 0;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        sound = 1;
        if (gSaveLoadConfirm == 0) {
            sound = 5;
            gStateStep = SAVE_LOAD_COPYING_CRAFT;
            SaveLoad_ShowProgress(3);
        } else {
            gStateStep = SAVE_LOAD_RIDER;
            gSaveLoadPanelVisible = 0;
            gSaveLoadPanelOpen = 0;
            gSaveLoadPanelStep = 0;
        }
    } else if (gInput->pressed & B_BUTTON) {
        gStateStep = SAVE_LOAD_RIDER;
        gSaveLoadPanelVisible = 0;
        gSaveLoadPanelOpen = 0;
        sound = 2;
        gSaveLoadPanelStep = 0;
    } else if (gInput->pressed & L_JPAD) {
        sound = 3;
        gSaveLoadConfirm -= 1;
        if (gSaveLoadConfirm < 0) {
            gSaveLoadConfirm = 1;
        }
    } else if (gInput->pressed & R_JPAD) {
        sound = 4;
        gSaveLoadConfirm += 1;
        if (gSaveLoadConfirm >= 2) {
            gSaveLoadConfirm = 0;
        }
    }
    return sound;
}

/* Copies the settings of a rider once the message is on the screen. For player 2 the number of the rider is
 * raised by 0x80. */
s32 SaveLoad_CopyCraft(void) {
    s32 copied;
    s32 data;

    copied = 0;
    if (gSaveLoadWorkReady == 0) {
        return 0;
    }
    gSaveLoadWorkReady = 0;
    gSaveLoadProgressStep = 0;
    if (gSaveLoadTarget == 0) {
        data = gSaveLoadRiderFileIds[gSaveLoadRiderAtPlace[gSaveLoadRiderCursor]];
        if (gSaveLoadForPlayer2 != 0) {
            data += 0x80;
        }
        gSaveLoadPakError = Save_PakLoad(data);
        if (gSaveLoadPakError == 0) {
            gStateStep = SAVE_LOAD_ACTION;
            D_802C8D7C_ovl_1CBAF0 = 3;
            copied = 1;
        } else {
            gStateStep = SAVE_LOAD_RIDER;
        }
        gSaveLoadPanelVisible = 0;
        gSaveLoadPanelOpen = 0;
        gSaveLoadPanelStep = 0;
    } else {
        gSaveLoadPakError = Save_PakStore(gSaveLoadRiderFileIds[gSaveLoadRiderAtPlace[gSaveLoadRiderCursor]]);
        if (gSaveLoadPakError == 0) {
            gStateStep = SAVE_LOAD_ACTION;
            D_802C8D7C_ovl_1CBAF0 = 3;
            copied = 1;
        } else {
            gStateStep = SAVE_LOAD_RIDER;
        }
    }
    if (copied != 0) {
        Audio_PlaySaveMenuVoice(1);
    }
    return 0;
}

/* Copies the times and scores once the message is on the screen. */
s32 SaveLoad_CopyRecords(void) {
    s32 copied;

    copied = 0;
    if (gSaveLoadWorkReady == 0) {
        return 0;
    }
    gSaveLoadWorkReady = 0;
    gSaveLoadProgressStep = 0;
    if (gSaveLoadTarget == 0) {
        gSaveLoadPakError = Save_PakLoad(5);
    } else {
        gSaveLoadPakError = Save_PakStore(5);
    }
    if (gSaveLoadPakError == 0) {
        gStateStep = SAVE_LOAD_COPY_TARGET;
        copied = 1;
    } else {
        gStateStep = SAVE_LOAD_DATA;
    }
    if (copied != 0) {
        Audio_PlaySaveMenuVoice(1);
    }
    return 0;
}

/* Erases the save data or the file on the Controller Pak once the message is on the screen. After erasing
 * the save data the sound settings are set anew from it. */
s32 SaveLoad_Erase(void) {
    s32 erased;
    s8 soundBits;

    erased = 0;
    if (gSaveLoadWorkReady == 0) {
        return 0;
    }
    gSaveLoadWorkReady = 0;
    gSaveLoadProgressStep = 0;
    if (gSaveLoadTarget == 0) {
        Save_ResetAll();
        erased = 1;
        soundBits = gSaveFlags & 0xC0;
        gStateStep = SAVE_LOAD_ACTION;
        if (soundBits & 0x40) {
            *gAudioSettings = 1;
            Audio_SetSoundModeSilently(3);
        } else if (soundBits & 0x80) {
            *gAudioSettings = 2;
            Audio_SetSoundModeSilently(1);
        } else {
            *gAudioSettings = 0;
            Audio_SetSoundModeSilently(0);
        }
        if (gSaveFlags & 0x20) {
            gMusicOn = 0;
            Audio_DisableMusic();
        } else {
            gMusicOn = 1;
            Audio_EnableMusic();
        }
    } else {
        gSaveLoadPakError = Save_PakDelete();
        if (gSaveLoadPakError == 0) {
            erased = 1;
        }
        gStateStep = SAVE_LOAD_ACTION;
    }
    if (erased != 0) {
        Audio_PlaySaveMenuVoice(2);
    }
    return 0;
}

/* Times an error message: it opens, stands for about 100 frames and goes away. */
void SaveLoad_UpdateMessage(void) {

    switch (gSaveLoadErrorStep) {                /* irregular */
    case 1:
        if (gSaveLoadMessageFrames >= 5) {
            gSaveLoadErrorStep = 2;
            gSaveLoadMessageFrames = 0;
        }
        break;
    case 2:
        gSaveLoadMessageFrames += 1;
        if (gSaveLoadMessageFrames >= 0xA) {
            gSaveLoadErrorStep = 3;
            gSaveLoadMessageFrames = 0;
        }
        break;
    case 3:
        gSaveLoadMessageTimer += 1;
        if (gSaveLoadMessageTimer >= 0x5B) {
            gSaveLoadErrorStep = 0;
            gSaveLoadMessageFrames = 0;
            gSaveLoadMessageTimer = 0;
        }
        break;
    }
}

/* Draws all rows that belong to the present step, the arrow at the chosen pak, the FOR 1P and FOR 2P panel,
 * and the message while data is copied or erased. */
Gfx *SaveLoad_DrawScreen(Gfx *gfx) {
    s32 i;
    s32 confirmY;
    s32 headingShift;
    Gfx *pkt;
    s32 halfHeight;
    s32 x;
    s32 style1P;
    s32 style2P;
    s32 leftStyle;
    s32 rightStyle;
    s8 showData;
    s8 showRiders;
    s8 confirmHigher;
    s8 showPaks;
    s8 confirmActive;
    struct ActionText *item;

    showData = 0;
    showRiders = 0;
    confirmHigher = 0;
    showPaks = 0;
    if (gStateStep != SAVE_LOAD_ACTION) {
        showPaks = 1;
    }
    confirmActive = 0;
    switch (gStateStep) {
    case SAVE_LOAD_ACTION:
    case SAVE_LOAD_COPY_TARGET:
    case SAVE_LOAD_ERASE_TARGET:
        break;
    case SAVE_LOAD_DATA:
        showData = 1;
        break;
    case SAVE_LOAD_RIDER:
    case SAVE_LOAD_PLAYER:
        showData = 1;
        showRiders = 1;
        break;
    case SAVE_LOAD_CONFIRM_RECORDS:
    case SAVE_LOAD_COPYING_RECORDS:
        showData = 1;
        confirmActive = 1;
        break;
    case SAVE_LOAD_CONFIRM_CRAFT:
    case SAVE_LOAD_COPYING_CRAFT:
        showData = 1;
        showRiders = 1;
        confirmActive = 1;
        break;
    case SAVE_LOAD_CONFIRM_ERASE:
    case SAVE_LOAD_ERASING:
        confirmActive = 1;
        break;
    }
    gSPMatrix(gfx++, &gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, &gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < 3; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, i * 0x59 + 0x1C, 0x30, 0x56, 0x10);
    }
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x44, 0x108, 0x28);
    if (showData) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x38, 0x70, 0x64, 0x10);
        gfx = Gfx_DrawPanel(gfx, 0, 0xA4, 0x70, 0x64, 0x10);
    }
    if (showRiders) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x84, 0x108, 0x32);
    }
    if (confirmHigher) {
        confirmY = 0x9A;
    } else {
        confirmY = 0xBA;
    }
    gfx = Gfx_DrawPanel(gfx, 0, 0x38, confirmY, 0x64, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, 0xA4, confirmY, 0x64, 0x10);
    if (showRiders) {
        gSPDisplayList(gfx++, save_load_dl_FD08);
    }
    if (confirmHigher) {
        pkt = gfx++;
        pkt->words.w0 = _SHIFTL(G_DL, 24, 8);
        pkt->words.w1 = (u32) save_load_dl_FD08;
    }
    if (showRiders) {
        gfx = Gfx_ClearDepthBuffer(gfx);
        gDPPipeSync(gfx++);
        gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, gFrameBuffers[gDrawBufferIndex] + 0x80000000);
        gImmp1(gfx++, G_RDPHALF_1, gSaveLoadPerspNorm);
        gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(gfx++, segment1_dl_6F488);
        gSPDisplayList(gfx++, save_load_dl_FDD0);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[0], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, 0, 0, 0, &gMenuPool->unkA80[8]);
        gSPDisplayList(gfx++, save_load_dl_FDE0);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[1], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, 2, 0, 0, &gMenuPool->unkA80[11]);
        gSPDisplayList(gfx++, save_load_dl_FDF0);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[2], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, 3, 0, 0, &gMenuPool->unkA80[14]);
        gSPDisplayList(gfx++, save_load_dl_FE00);
        gSPMatrix(gfx++, &gMenuPoolSeg_A80[3], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, 1, 0, 0, &gMenuPool->unkA80[17]);
    }
    gSPDisplayList(gfx++, save_load_dl_FAB0);
    gSPDisplayList(gfx++, save_load_dl_FB30);
    gSPDisplayList(gfx++, save_load_dl_FB88);
    if (showPaks) {
        gSPDisplayList(gfx++, save_load_dl_FBE0);
        if (gSaveLoadAction == 0) {
            if (gSaveLoadTarget == 0) {
                gSPDisplayList(gfx++, save_load_dl_FC08);
            } else {
                gSPDisplayList(gfx++, save_load_dl_FC68);
            }
            gDPSetPrimColor(gfx++, 0, 0, gSaveLoadBlinkColor, 0xFF, gSaveLoadBlinkColor, 0xFF);
            gSPDisplayList(gfx++, save_load_dl_FC48);
            gSPDisplayList(gfx++, save_load_dl_FCA8);
        } else {
            if (gStateStep != SAVE_LOAD_ACTION) {
                if (gSaveLoadTarget == 0) {
                    gDPSetPrimColor(gfx++, 0, 0, gSaveLoadBlinkColor, 0xFF, gSaveLoadBlinkColor, 0xFF);
                } else {
                    gDPSetPrimColor(gfx++, 0, 0, 0x80, 0x80, 0x80, 0xFF);
                }
            }
            gSPDisplayList(gfx++, save_load_dl_FC08);
            gSPDisplayList(gfx++, save_load_dl_FC48);
            if (gStateStep != SAVE_LOAD_ACTION) {
                if (gSaveLoadTarget == 1 && gStateStep != SAVE_LOAD_ACTION) {
                    gDPSetPrimColor(gfx++, 0, 0, gSaveLoadBlinkColor, 0xFF, gSaveLoadBlinkColor, 0xFF);
                } else {
                    gDPSetPrimColor(gfx++, 0, 0, 0x40, 0x40, 0x40, 0xFF);
                }
            }
            gSPDisplayList(gfx++, save_load_dl_FC68);
            gSPDisplayList(gfx++, save_load_dl_FCA8);
        }
    }
    if (gStateStep != SAVE_LOAD_ACTION) {
        gSPDisplayList(gfx++, save_load_dl_FCC8);
        gDPSetPrimColor(gfx++, 0, 0, gSaveLoadArrowRed, gSaveLoadArrowGreen, 0, 0xFF);
        if (gSaveLoadTarget == 0) {
            x = 0x18;
        } else {
            x = 0xF8;
        }
        gTexRect_(gfx++, (x + 8) << 2, 0x48 << 2, (x + 0x28) << 2, 0x68 << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    if (showRiders) {
        gDPSetPrimColor(gfx++, 0, 0, gSaveLoadBlinkColor, 0xFF, gSaveLoadBlinkColor, 0xFF);
        gDPLoadTextureTile(gfx++, save_load_8061B10, G_IM_FMT_IA, G_IM_SIZ_8b, 63, 40, 0, 0, 62, 39, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, (gSaveLoadRiderCursor * 0x41 + 0x1F) << 2, 0x89 << 2, (gSaveLoadRiderCursor * 0x41 + 0x5E) << 2, 0xB1 << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_SAVE_AND_LOAD, 0x42, 0x16, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_ENTER, 0x57, 0xCE, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_GO_BACK, 0xA9, 0xCE, 0);
    x = gSaveLoadActionTexts[gSaveLoadAction].text;
    headingShift = gSaveLoadHeadingShift[gSaveLoadAction];
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, x, headingShift + 0x8B, 0x52, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_GAME_PAK, 0x43, 0x5F, 0);
    gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_CONTROLLER_PAK, 0xA1, 0x5F, 0);
    for (i = 0, item = gSaveLoadActionTexts; i < 3; i++, item++) {
        if (i == gSaveLoadAction) {
            leftStyle = 6;
        } else {
            leftStyle = 0;
        }
        gfx = Font_SetStyle(gfx, leftStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, item->text, i * 0x59 + item->x + 0x35, 0x33, 0);
    }
    if (showData) {
        if (gSaveLoadData == 0) {
            leftStyle = 6;
            rightStyle = 0;
        } else {
            leftStyle = 0;
            rightStyle = 6;
        }
        gfx = Font_SetStyle(gfx, leftStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_WATERCRAFT, 0x44, 0x73, 0);
        gfx = Font_SetStyle(gfx, rightStyle, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_TIMES_AND_SCORES, 0xAA, 0x73, 0);
    }
    if (confirmActive) {
        if (gSaveLoadConfirm == 0) {
            leftStyle = 6;
            rightStyle = 0;
        } else {
            leftStyle = 0;
            rightStyle = 6;
        }
    } else {
        rightStyle = 7;
        leftStyle = 7;
    }
    gfx = Font_SetStyle(gfx, leftStyle, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_EXECUTE, 0x4C, confirmY + 3, 0);
    gfx = Font_SetStyle(gfx, rightStyle, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_CANCEL, 0xBB, confirmY + 3, 0);
    if (gSaveLoadPanelVisible != 0) {
        gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
        gfx = Rect_Fill(gfx, (u32) gSaveLoadPanelX, (u32) gSaveLoadPanelY, gSaveLoadPanelX + gSaveLoadPanelWidth, gSaveLoadPanelY + gSaveLoadPanelHeight);
    }
    if (gSaveLoadPanelOpen != 0) {
        gSPDisplayList(gfx++, segment1_dl_6F628);
        gfx = Gfx_DrawPanel(gfx, 0, 0x38, 0x93, 0x64, 0x10);
        gfx = Gfx_DrawPanel(gfx, 0, 0xA4, 0x93, 0x64, 0x10);
        if (gSaveLoadForPlayer2 == 0) {
            style1P = 6;
            style2P = 0;
        } else {
            style1P = 0;
            style2P = 6;
        }
        gfx = Font_SetStyle(gfx, style1P, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_FOR_1P, 0x54, 0x96, 0);
        gfx = Font_SetStyle(gfx, style2P, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_FOR_2P, 0xC0, 0x96, 0);
    }
    switch (gSaveLoadProgressStep) {
    case 1:
        gSaveLoadMessageFrames += 1;
        halfHeight = gSaveLoadMessageFrames * 0x14 / 5;
        if (gSaveLoadMessageFrames >= 5) {
            gSaveLoadMessageX = 0x1C;
            gSaveLoadMessageY = 0x44;
            gSaveLoadProgressStep = 5;
            gSaveLoadMessageFrames = 0;
        } else {
            gSaveLoadMessageY = 0x58 - halfHeight;
        }
        gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
        gfx = Rect_Fill(gfx, (u32) gSaveLoadMessageX, (u32) gSaveLoadMessageY,gSaveLoadMessageX + 0x108, halfHeight * 2 + gSaveLoadMessageY);
        break;
    case 5:
    case 6:
        gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
        gfx = Rect_Fill(gfx, (u32) gSaveLoadMessageX, (u32) gSaveLoadMessageY,gSaveLoadMessageX + 0x108, gSaveLoadMessageY + 0x28);
        gfx = SaveLoad_DrawMessageText(gfx, 1);
        if (gSaveLoadProgressStep == 5) {
            gSaveLoadMessageFrames += 1;
            if (gSaveLoadMessageFrames >= 2) {
                gSaveLoadProgressStep = 6;
            }
        } else {
            gSaveLoadWorkReady = 1;
        }
        break;
    }
    return gfx;
}

/* Starts the message for an error of the Controller Pak: 1 no pak, 6 it cannot be read, 3 not enough pages,
 * 4 no Wave Race data, 2 and 5 copying or erasing failed. */
void SaveLoad_ShowError(s32 error) {
    s32 known;

    gSaveLoadProgressStep = 0;
    gSaveLoadErrorStep = 1;
    gSaveLoadMessageX = 0x1C;
    gSaveLoadMessageY = 0x44;
    gSaveLoadMessageFrames = 0;
    known = 0;
    switch (error) {
    case 1:
        known = 1;
        gSaveLoadMessage = 4;
        break;
    case 6:
        known = 1;
        gSaveLoadMessage = 6;
        break;
    case 3:
        known = 1;
        gSaveLoadMessage = 0;
        break;
    case 4:
        known = 1;
        gSaveLoadMessage = 2;
        break;
    case 2:
    case 5:
        known = 1;
        if (gSaveLoadAction == 0) {
            gSaveLoadMessage = 1;
        } else {
            gSaveLoadMessage = 3;
        }
        break;
    }
    if (known != 0) {
        Audio_PlaySaveMenuVoice(0);
    }
}


/* Starts a message that stays while the work is done: 2 UNIFY GAME PAK AND CONTROLLER PAK DATA, 3 COPYING,
 * 4 ERASING. */
void SaveLoad_ShowProgress(s32 kind) {
    gSaveLoadWorkReady = 0;
    gSaveLoadProgressStep = 1;
    gSaveLoadMessageX = 0x1C;
    gSaveLoadMessageY = 0x44;
    gSaveLoadMessageFrames = 0;
    switch (kind) {                                 /* irregular */
    case 2:
        gSaveLoadMessage = 5;
        return;
    case 3:
        gSaveLoadMessage = 7;
        return;
    case 4:
        gSaveLoadMessage = 8;
        return;
    }
}

/* Draws the box of an error message while it opens and stands. */
Gfx *SaveLoad_DrawMessage(Gfx *gfx) {
    s32 halfHeight;

    switch (gSaveLoadErrorStep) {
    case 1:
        gSaveLoadMessageFrames += 1;
        halfHeight = (gSaveLoadMessageFrames * 0x14) / 5;
        if (gSaveLoadMessageFrames >= 5) {
            gSaveLoadMessageX = 0x1C;
            gSaveLoadMessageY = 0x44;
        }
        gSaveLoadMessageY = 0x58 - halfHeight;
        gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
        gfx = Rect_Fill(gfx, (u32) gSaveLoadMessageX, (u32) gSaveLoadMessageY, gSaveLoadMessageX + 0x108, gSaveLoadMessageY + halfHeight * 2);
        break;
    case 2:
    case 3:
    case 5:
        gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
        gfx = Rect_Fill(gfx, (u32) gSaveLoadMessageX, (u32) gSaveLoadMessageY, gSaveLoadMessageX + 0x108, gSaveLoadMessageY + 0x28);
        gfx = SaveLoad_DrawMessageText(gfx, 0);
        break;
    }
    return gfx;
}

/* Draws the text of the present message. Errors blink. */
Gfx *SaveLoad_DrawMessageText(Gfx *gfx, s32 steady) {
    s32 i;

    if (steady == 0) {
        gfx = Font_SetStyle(gfx, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    } else {
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    switch (gSaveLoadMessage) {
    case 0:
        for (i = 0; i < 2; i++) {
            gDPLoadTextureTile(gfx++, &save_load_message_0[i * 0xF00], G_IM_FMT_IA, G_IM_SIZ_8b, 256, 15, 0, 0, 255, 14, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gTexRect_(gfx++, 32 << 2, (i * 15 + 0x49) << 2, 288 << 2, (i * 15 + 0x58) << 2, 0, 0, 0, 0x400, 0x400);
        }
        break;
    case 1:
        gfx = Menu_DrawTextImage(gfx, TEXT_TIP, TIP_TEXT_UNABLE_TO_COPY, 0x48, 0x50, 2);
        break;
    case 3:
        gfx = Menu_DrawTextImage(gfx, TEXT_TIP, TIP_TEXT_UNABLE_TO_ERASE, 0x44, 0x50, 2);
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            gDPLoadTextureTile(gfx++, &save_load_message_2[i * 0xB40], G_IM_FMT_IA, G_IM_SIZ_8b, 192, 15, 0, 0, 191, 14, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gTexRect_(gfx++, 67 << 2, (i * 15 + 0x49) << 2, 259 << 2, (i * 15 + 0x58) << 2, 0, 0, 0, 0x400, 0x400);
        }
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            gDPLoadTextureTile(gfx++, &save_load_message_4[i * 0xE10], G_IM_FMT_IA, G_IM_SIZ_8b, 240, 15, 0, 0, 239, 14, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gTexRect_(gfx++, 46 << 2, (i * 15 + 0x49) << 2, 286 << 2, (i * 15 + 0x58) << 2, 0, 0, 0, 0x400, 0x400);
        }
        break;
    case 5:
        for (i = 0; i < 2; i++) {
            gDPLoadTextureTile(gfx++, &save_load_message_5[i * 0xF00], G_IM_FMT_IA, G_IM_SIZ_8b, 256, 15, 0, 0, 255, 14, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gTexRect_(gfx++, 33 << 2, (i * 15 + 0x49) << 2, 289 << 2, (i * 15 + 0x58) << 2, 0, 0, 0, 0x400, 0x400);
        }
        break;
    case 6:
        for (i = 0; i < 2; i++) {
            gDPLoadTextureTile(gfx++, &save_load_message_6[i * 0xD20], G_IM_FMT_IA, G_IM_SIZ_8b, 224, 15, 0, 0, 223, 14, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gTexRect_(gfx++, 53 << 2, (i * 15 + 0x49) << 2, 277 << 2, (i * 15 + 0x58) << 2, 0, 0, 0, 0x400, 0x400);
        }
        break;
    case 7:
        gfx = Menu_DrawTextImage(gfx, TEXT_TIP, TIP_TEXT_COPYING, 0x77, 0x50, 2);
        break;
    case 8:
        gfx = Menu_DrawTextImage(gfx, TEXT_TIP, TIP_TEXT_ERASING, 0x78, 0x50, 2);
        break;
    }
    return gfx;
}


/* Fades out; the options follow. */
void SaveLoad_Leave(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 0x41;
    gScreen = 0xB;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(1, 4, 0);
}
