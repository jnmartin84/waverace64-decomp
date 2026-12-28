/* The WATERCRAFT SELECT screen (game states 10 and 11). One or two players choose a rider with watercraft,
 * then NORMAL or CUSTOM settings, and for CUSTOM the handling, engine and grip from 0 to 11. */
#include "common.h"
#include "menu.h"

struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vtx unk1280[4]; };

#define gScisTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX(xh, 0), 12, 12) | _SHIFTL(MAX(yh, 0), 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(MAX(xl, 0), 12, 12) | _SHIFTL(MAX(yl, 0), 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL((s) - MIN(((xl) * (dsdx)) >> 7, 0), 16, 16) | _SHIFTL((t) - MIN(((yl) * (dtdy)) >> 7, 0), 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))

#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2

struct GameSettings { /* 0x00 */ s32 mode; /* 0x04 */ s16 players; /* 0x06 */ s16 riders; /* 0x08 */ s32 waveLevel; /* 0x0C */ s32 missesAllowed; /* 0x10 */ s32 laps; /* 0x14 */ s32 handicap; };
struct Craft { /* 0x0000 */ char pad0[0xB68]; /* 0x0B68 */ s32 riderId; /* 0x0B6C */ s32 handling; /* 0x0B70 */ s32 engine; /* 0x0B74 */ s32 grip; /* 0x0B78 */ char padB78[0xBA0]; };

struct RiderProfile { /* 0x0 */ s8 name[0xB]; /* 0xB */ s8 settings[3]; };
struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern struct InputRecord gInput[];
extern s16 gDolphinUnlocked;
extern s16 gRideDolphin;
extern s32 gUseCustomWatercraft;
extern s16 gFadeTransition[]; /* struct S_B55E0_0 of ovl_A95D0/B55E0, 0x24 bytes */
extern s32 gPlayers;
extern Gfx watercraft_select_dl_E358[];
extern Gfx watercraft_select_dl_E3C8[];
extern u8 craft_select_80B6E98[];
extern Gfx watercraft_select_dl_E248[];
extern Gfx watercraft_select_dl_E2B8[];
extern Gfx watercraft_select_dl_E468[];
extern Gfx watercraft_select_dl_E478[];
extern Gfx watercraft_select_dl_E488[];
extern Gfx watercraft_select_dl_E498[];
extern Gfx segment1_dl_6F628[];
extern Gfx segment1_dl_6F488[];
extern Mtx gMenuPoolSeg_A40;
extern Mtx gMenuPoolSeg_A80;
extern Mtx gMenuPoolSeg_AC0;
extern Mtx gMenuPoolSeg_B00;
extern Mtx gMenuPoolSeg_B40;
extern u8 craft_select_80B6590[];
Gfx *CraftSelect_DrawSettings(Gfx *gfx, s32 player);
extern s16 gAlternateSuit[];
extern s32 gWatercraftCursors[];
extern struct RiderProfile gRiderProfiles[][4];
extern s32 gPreviousGameState;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
extern s32 gFrameBufferMode;
extern s32 gNextFrameRetraces;
extern struct GameSettings gGameSettings;
extern s32 gWatercraftSetupChoice[];
extern struct RiderProfile gDefaultRiderProfiles[];
extern s32 gPlayer1Craft;
extern s32 gPlayer2Craft;
extern struct Craft gCrafts[];
extern u8 craft_select_panel[];
extern s32 gRacerRiders[];
extern s32 gDefaultCraftSettings[][4][3];
extern s32 gCourseID;
extern u8 craft_select_background[];
void CraftSelect_Init(void);
extern struct S_801CE5F8 *gMenuPool;
extern f32 gSinTable[];
Gfx *CraftSelect_DrawOnePlayer(Gfx *gfx);
Gfx *CraftSelect_DrawTwoPlayers(Gfx *gfx);
void CraftSelect_HandleInput(void);
extern s32 gViewIndex;
extern Gfx segment1_dl_6FAF0[];
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F808[];
extern u8 watercraft_select_dl_E500[];
extern u8 watercraft_select_dl_E4A8[];
extern s16 gFadeTransitionDone;

s32 gCraftSelectSettingPressed[2] = { 0, 0 };
s32 gCraftSelectRepeatTimer[2] = { 0, 0 };
s32 gCraftSelectInputReady = 0;
s32 D_802C8BC4_ovl_1B9440[3] = { 0, 0, 0 };
s16 gCraftSelectFrameX[4] = { 0x14, 0x57, 0x9A, 0xDD };  /* place of the four frames on the screen */
s32 gCraftSelectRiderAtPlace[2] = { 0, 2 };         /* goes on in gCraftSelectRiderAtPlaceRest */
const s32 gCraftSelectRiderAtPlaceRest[2] = { 3, 1 };
u16 gCraftSelectPerspNorm;
s32 D_802C8C54_ovl_1B9440;
s32 gCraftSelectStep[2];
s32 gCraftSelectTurnAngle[2];
s16 gCraftSelectBlinkTimer;
s16 gCraftSelectBlinkDirection;
s32 D_802C8C6C_ovl_1B9440;
s16 gCraftSelectColorsTaken[4];                     /* bit 0 first colours, bit 1 second */
extern u8 craft_select_mark[];
extern u8 craft_select_80BBFA8[];

/* Builds the matrices of the four riders; the chosen ones turn. */
void CraftSelect_Update(void) {
    s32 i;
    s32 j;
    s32 chosen;
    f32 eyeX;
    f32 eyeZ;
    f32 scale[4][4];
    f32 view[4][4];
    f32 model[4][4];
    s32 pad;
    f32 scaleFixed[4][4];
    f32 viewFixed[4][4];

    if ((gStateChanged != 0) && (gGameState == 0xA)) {
        CraftSelect_Init();
    }
    Mtx_Perspective(&gMenuPool->unkA40, &gCraftSelectPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.07f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < gGameSettings.players; j++) {
            chosen = 0;
            if (i == gWatercraftCursors[j]) {
                chosen = 1;
            }
            if (chosen != 0) {
                eyeX = gSinTable[(gCraftSelectTurnAngle[j] % 4096 + 0x400) & 0xFFF] * 500.0f;
                eyeZ = gSinTable[(gCraftSelectTurnAngle[j] % 4096) & 0xFFF] * 500.0f;
            } else {
                eyeX = gSinTable[0x600] * 500.0f;
                eyeZ = gSinTable[0x200] * 500.0f;
            }
            if (chosen != 0) {
                break;
            }
        }
        Mtx_LookAt(viewFixed, view, eyeX, 500.0f, eyeZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        Mtx_ToFloat(scaleFixed, scale);
        Mtx_Multiply(view, scale, model);
        Mtx_ToFixed(model, &gMenuPool->unkA80[i]);
    }
    for (i = 0; i < gGameSettings.players; i++) {
        gCraftSelectTurnAngle[i] += 0x30;
        if (gCraftSelectTurnAngle[i] >= 0x1000) {
            gCraftSelectTurnAngle[i] -= 0x1000;
        }
    }
}

/* Starts the screen: both players choose, in their own colours. */
void CraftSelect_Init(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        gCraftSelectStep[i] = CRAFT_SELECT_CRAFT;
        gCraftSelectTurnAngle[i] = 0;
        gAlternateSuit[i] = i;
    }
    for (i = 0; i < 4; i++) { gCraftSelectColorsTaken[i] = 0; }
    gCraftSelectBlinkTimer = 0;
    gCraftSelectBlinkDirection = 0;
}

/* Draws the screen and handles its input. After the fade-out saves the settings and starts the next screen. */
Gfx *CraftSelect_Draw(Gfx *gfx) {
    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0xA) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    gSPDisplayList(gfx++, segment1_dl_6FAF0);
    gfx = CraftSelect_DrawBackground(gfx);
    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F808);
    if (gGameSettings.players == 1) {
        gfx = Game_DrawScene(gfx);
    } else {
        if (gCraftSelectStep[0] == CRAFT_SELECT_CRAFT) {
            gViewIndex = 0;
            gfx = Game_DrawView(gfx);
        }
        if (gCraftSelectStep[1] == CRAFT_SELECT_CRAFT) {
            gViewIndex = 1;
            gfx = Game_DrawView(gfx);
        }
        gViewIndex = 0;
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    if (gGameSettings.players == 1) {
        gfx = CraftSelect_DrawOnePlayer(gfx);
        gSPDisplayList(gfx++, watercraft_select_dl_E500);
    } else {
        gfx = CraftSelect_DrawTwoPlayers(gfx);
        if (gCraftSelectStep[0] == CRAFT_SELECT_CRAFT) {
            gSPDisplayList(gfx++, watercraft_select_dl_E4A8);
        }
        if (gCraftSelectStep[1] == CRAFT_SELECT_CRAFT) {
            gSPDisplayList(gfx++, watercraft_select_dl_E500);
        }
    }
    if (gGameState == 0xA) {
        CraftSelect_HandleInput();
        if (gFadeTransitionDone == 1) {
            gCraftSelectInputReady = 1;
        }
    } else if (gFadeTransitionDone == 1) {
        Save_WriteRiders();
        switch (gNextGameState) {
            case 2:
                Mode_StartTitle();
                break;
            case 30:
                Mode_StartCourseIntro();
                break;
            case 20:
                Mode_StartCourseSelect();
                break;
        }
    }
    return gfx;
}

/* warnings 1 */

/* Handles the buttons of each player for the player's present step. While the craft is chosen, holding up
 * takes the colours of the other player. A C button sets the present setting back to its default. A
 * direction that is held changes a setting every four frames. */
void CraftSelect_HandleInput(void) {
    s32 i;
    s32 padIndex;
    s32 rider;
    s32 player;
    u32 differentCrafts;
    s32 sound;
    s32 otherColors;
    s32 buttons;
    s32 held;
    struct InputRecord *pad;

    for (i = 0; i < gGameSettings.players; i++) {
        if (i == 0) {
            padIndex = 0;
            player = gPlayer1Craft;
        } else {
            padIndex = 1;
            player = gPlayer2Craft;
        }
        pad = &gInput[padIndex];
        buttons = pad->pressed;
        if ((buttons & (A_BUTTON | Z_TRIG | START_BUTTON)) && (gCraftSelectInputReady != 0)) {
            sound = 1;
            switch (gCraftSelectStep[i]) {
            case CRAFT_SELECT_CRAFT:
                gCraftSelectStep[i] = CRAFT_SELECT_SETUP;
                if ((gRideDolphin != 0) && (buttons & Z_TRIG)) {
                    gAlternateSuit[i] = 1;
                }
                if (gAlternateSuit[i] != 0) {
                    gCraftSelectColorsTaken[gWatercraftCursors[i]] |= 2;
                } else {
                    gCraftSelectColorsTaken[gWatercraftCursors[i]] |= 1;
                }
                break;
            case CRAFT_SELECT_SETUP:
                if (gWatercraftSetupChoice[i] == 0) {
                    if (i == 0) {
                        gUseCustomWatercraft = 0;
                    }
                    if ((gGameSettings.mode == 0) || (gGameSettings.mode == 0xB)) {
                        CraftSelect_Confirm(i);
                        sound = 2;
                    } else {
                        gCraftSelectStep[i] = CRAFT_SELECT_PRESS_START;
                    }
                } else {
                    if (i == 0) {
                        gUseCustomWatercraft = 1;
                    }
                    gCraftSelectStep[i] = CRAFT_SELECT_HANDLING;
                }
                break;
            case CRAFT_SELECT_HANDLING:
                gCraftSelectStep[i] = CRAFT_SELECT_ENGINE;
                break;
            case CRAFT_SELECT_ENGINE:
                gCraftSelectStep[i] = CRAFT_SELECT_GRIP;
                break;
            case CRAFT_SELECT_GRIP:
                if ((gGameSettings.mode == 0) || (gGameSettings.mode == 0xB)) {
                    CraftSelect_Confirm(i);
                    sound = 2;
                } else {
                    gCraftSelectStep[i] = CRAFT_SELECT_PRESS_START;
                }
                break;
            case CRAFT_SELECT_PRESS_START:
                CraftSelect_Confirm(i);
                break;
            }
            if (sound != 0) {
                if (gFadeTransition[0x11] == 1) {
                    Audio_PlayEvent(0x2A, 0);
                } else if (sound == 1) {
                    Audio_PlayEvent(0x11, 0);
                } else {
                    Audio_PlayEvent(0x37, 0);
                }
            }
        } else if (buttons & B_BUTTON) {
            sound = 1;
            switch (gCraftSelectStep[i]) {
            case CRAFT_SELECT_CRAFT:
                CraftSelect_Leave(2);
                break;
            case CRAFT_SELECT_SETUP:
                gCraftSelectStep[i] = CRAFT_SELECT_CRAFT;
                if (gAlternateSuit[i] != 0) {
                    gCraftSelectColorsTaken[gWatercraftCursors[i]] &= 0xFFFD;
                } else {
                    gCraftSelectColorsTaken[gWatercraftCursors[i]] &= 0xFFFE;
                }
                break;
            case CRAFT_SELECT_PRESS_START:
                if (gWatercraftSetupChoice[i] == 0) {
                    gCraftSelectStep[i] = CRAFT_SELECT_SETUP;
                } else {
                    gCraftSelectStep[i] = CRAFT_SELECT_GRIP;
                }
                break;
            case CRAFT_SELECT_HANDLING:
                gCraftSelectStep[i] = CRAFT_SELECT_SETUP;
                break;
            case CRAFT_SELECT_ENGINE:
                gCraftSelectStep[i] = CRAFT_SELECT_HANDLING;
                break;
            case CRAFT_SELECT_GRIP:
                gCraftSelectStep[i] = CRAFT_SELECT_ENGINE;
                break;
            default:
                sound = 0;
                break;
            }
            if (sound != 0) {
                Audio_PlayEvent(0x16, 0);
            }
        } else if (buttons & (U_CBUTTONS | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS)) {
            rider = gCraftSelectRiderAtPlace[gWatercraftCursors[i]];
            switch (gCraftSelectStep[i]) {
            case CRAFT_SELECT_HANDLING:
                gRiderProfiles[i][rider].settings[0] = gDefaultRiderProfiles[rider].settings[0];
                break;
            case CRAFT_SELECT_ENGINE:
                gRiderProfiles[i][rider].settings[1] = gDefaultRiderProfiles[rider].settings[1];
                break;
            case CRAFT_SELECT_GRIP:
                gRiderProfiles[i][rider].settings[2] = gDefaultRiderProfiles[rider].settings[2];
                break;
            }
        } else {
            differentCrafts = 1;
            otherColors = 0; if ((gPlayers != 1) && (gWatercraftCursors[0] == gWatercraftCursors[1])) {
                differentCrafts = 0;
            }
            if (gCraftSelectStep[i] == CRAFT_SELECT_CRAFT) {
                if (differentCrafts != 0) {
                    if (pad->held & U_JPAD) {
                        otherColors = 1;
                        gAlternateSuit[i] = i ^ 1;
                    } else {
                        gAlternateSuit[i] = i;
                    }
                } else {
                    if (gCraftSelectColorsTaken[gWatercraftCursors[i]] == 0) {
                        gAlternateSuit[i] = i;
                    } else if (gCraftSelectColorsTaken[gWatercraftCursors[i]] & 1) {
                        gAlternateSuit[i] = 1;
                    } else {
                        gAlternateSuit[i] = 0;
                    }
                }
                if ((gDolphinUnlocked != 0) && (gGameSettings.players == 1)) {
                    if (pad->held & D_JPAD) {
                        gRideDolphin = 1;
                    } else {
                        gRideDolphin = 0;
                    }
                }
            }
            gCraftSelectSettingPressed[i] = 0;
            if (buttons & L_JPAD) {
                sound = 1;
                switch (gCraftSelectStep[i]) {
                case CRAFT_SELECT_CRAFT:
                    if (otherColors != 0) {
                        sound = 0;
                        break;
                    }
                    gWatercraftCursors[i] -= 1;
                    if (gWatercraftCursors[i] < 0) {
                        gWatercraftCursors[i] = 3;
                    }
                    gCraftSelectTurnAngle[i] = 0x200;
                    break;
                case CRAFT_SELECT_SETUP:
                    gWatercraftSetupChoice[i] -= 1;
                    if (gWatercraftSetupChoice[i] < 0) {
                        gWatercraftSetupChoice[i] = 1;
                    }
                    break;
                case CRAFT_SELECT_HANDLING:
                    gCraftSelectSettingPressed[i] = 1;
                    sound = CraftSelect_DecreaseSetting(i, 0);
                    break;
                case CRAFT_SELECT_ENGINE:
                    gCraftSelectSettingPressed[i] = 1;
                    sound = CraftSelect_DecreaseSetting(i, 1);
                    break;
                case CRAFT_SELECT_GRIP:
                    gCraftSelectSettingPressed[i] = 1;
                    sound = CraftSelect_DecreaseSetting(i, 2);
                    break;
                default:
                    sound = 0;
                    break;
                }
                if (sound != 0) {
                    Audio_PlayEvent(0x10, 0);
                }
            } else if (buttons & R_JPAD) {
                sound = 1;
                switch (gCraftSelectStep[i]) {
                case CRAFT_SELECT_CRAFT:
                    if (otherColors != 0) {
                        sound = 0;
                        break;
                    }
                    gWatercraftCursors[i] += 1;
                    if (gWatercraftCursors[i] == 4) {
                        gWatercraftCursors[i] = 0;
                    }
                    gCraftSelectTurnAngle[i] = 0x200;
                    break;
                case CRAFT_SELECT_SETUP:
                    gWatercraftSetupChoice[i] += 1;
                    if (gWatercraftSetupChoice[i] == 2) {
                        gWatercraftSetupChoice[i] = 0;
                    }
                    break;
                case CRAFT_SELECT_HANDLING:
                    gCraftSelectSettingPressed[i] = 1;
                    sound = CraftSelect_IncreaseSetting(i, 0);
                    break;
                case CRAFT_SELECT_ENGINE:
                    gCraftSelectSettingPressed[i] = 1;
                    sound = CraftSelect_IncreaseSetting(i, 1);
                    break;
                case CRAFT_SELECT_GRIP:
                    gCraftSelectSettingPressed[i] = 1;
                    sound = CraftSelect_IncreaseSetting(i, 2);
                    break;
                default:
                    sound = 0;
                    break;
                }
                if (sound != 0) {
                    Audio_PlayEvent(0x10, 0);
                }
            }
            if (gCraftSelectSettingPressed[i] != 0) { gCraftSelectRepeatTimer[i] = -3; } else if (++gCraftSelectRepeatTimer[i] >= 4) {
                held = pad->held;
                gCraftSelectRepeatTimer[i] = 0;
                if (held & L_JPAD) {
                    switch (gCraftSelectStep[i]) {
                    case CRAFT_SELECT_HANDLING:
                        sound = CraftSelect_DecreaseSetting(i, 0);
                        break;
                    case CRAFT_SELECT_ENGINE:
                        sound = CraftSelect_DecreaseSetting(i, 1);
                        break;
                    case CRAFT_SELECT_GRIP:
                        sound = CraftSelect_DecreaseSetting(i, 2);
                        break;
                    default:
                        sound = 0;
                        break;
                    }
                    if (sound != 0) {
                        Audio_PlayEvent(0x10, 0);
                    }
                } else if (held & R_JPAD) {
                    switch (gCraftSelectStep[i]) {
                    case CRAFT_SELECT_HANDLING:
                        sound = CraftSelect_IncreaseSetting(i, 0);
                        break;
                    case CRAFT_SELECT_ENGINE:
                        sound = CraftSelect_IncreaseSetting(i, 1);
                        break;
                    case CRAFT_SELECT_GRIP:
                        sound = CraftSelect_IncreaseSetting(i, 2);
                        break;
                    default:
                        sound = 0;
                        break;
                    }
                    if (sound != 0) {
                        Audio_PlayEvent(0x10, 0);
                    }
                }
            }
        }
        if (gCraftSelectStep[i] == CRAFT_SELECT_CRAFT) {
            gCrafts[player].riderId = gCraftSelectRiderAtPlace[gWatercraftCursors[i]];
            gCrafts[player].handling = gDefaultRiderProfiles[gCraftSelectRiderAtPlace[gWatercraftCursors[i]]].settings[0];
            gCrafts[player].engine = gDefaultRiderProfiles[gCraftSelectRiderAtPlace[gWatercraftCursors[i]]].settings[1];
            gCrafts[player].grip = gDefaultRiderProfiles[gCraftSelectRiderAtPlace[gWatercraftCursors[i]]].settings[2];
        }
    }
    Math_Rand();
}

/* Lowers a setting (0 handling, 1 engine, 2 grip) of the chosen rider. Returns 0 if it was at its lowest. */
s32 CraftSelect_DecreaseSetting(s32 player, s32 setting) {
    s32 changed;
    s32 rider;

    rider = gCraftSelectRiderAtPlace[gWatercraftCursors[player]];
    changed = 1;
    gRiderProfiles[player][rider].settings[setting] -= 1;
    if (gRiderProfiles[player][rider].settings[setting] < 0) {
        changed = 0;
        gRiderProfiles[player][rider].settings[setting] = 0;
    }
    return changed;
}

/* Raises a setting (0 handling, 1 engine, 2 grip) of the chosen rider. Returns 0 if it was at its highest. */
s32 CraftSelect_IncreaseSetting(s32 player, s32 setting) {
    s32 changed;
    s32 rider;

    rider = gCraftSelectRiderAtPlace[gWatercraftCursors[player]];
    changed = 1;
    gRiderProfiles[player][rider].settings[setting] += 1;
    if (gRiderProfiles[player][rider].settings[setting] == 0xC) {
        changed = 0;
        gRiderProfiles[player][rider].settings[setting] = 0xB;
    }
    return changed;
}

/* A player is ready. When all are, fills in the riders of the race (in a championship the computer gets the
 * other three with the settings of the course) and leaves. */
void CraftSelect_Confirm(s32 player) {
    s32 allReady;
    s32 i;
    s32 j;
    s32 nextState;
    s8 used[4];

    allReady = 0;
    if (gGameSettings.players == 1) {
        allReady = 1;
    } else {
        gCraftSelectStep[player] = CRAFT_SELECT_READY;
        if ((gCraftSelectStep[0] == CRAFT_SELECT_READY) && (gCraftSelectStep[1] == CRAFT_SELECT_READY)) {
            allReady = 1;
        }
    }
    if (allReady != 0) {
        switch (gGameSettings.mode) {
            case 4:
                for (i = 0; i < 4; i++) {
                    used[i] = 0;
                }
                used[gWatercraftCursors[0]] = 1;
                for (i = 0; i < 4; i++) {
                    if (i != gPlayer1Craft) {
                        for (j = 0; j < 4; j++) {
                            if (used[j] == 0) {
                                used[j] = 1;
                                break;
                            }
                        }
                        if (j == 4) {
                            j--;
                        }
                        gRacerRiders[i] = gCraftSelectRiderAtPlace[j];
                        gCrafts[i].riderId = gRacerRiders[i];
                        gCrafts[i].handling = gDefaultCraftSettings[gCourseID][gRacerRiders[i]][0];
                        gCrafts[i].engine = gDefaultCraftSettings[gCourseID][gRacerRiders[i]][1];
                        gCrafts[i].grip = gDefaultCraftSettings[gCourseID][gRacerRiders[i]][2];
                    } else {
                        gRacerRiders[i] = gCraftSelectRiderAtPlace[gWatercraftCursors[0]];
                    }
                }
                nextState = 0x1E;
                break;
            case 0:
            case 11:
                gRacerRiders[0] = gCraftSelectRiderAtPlace[gWatercraftCursors[0]];
                gRacerRiders[1] = 0;
                gRacerRiders[2] = 0;
                gRacerRiders[3] = 0;
                nextState = 0x14;
                break;
            case 1:
                gRacerRiders[0] = gCraftSelectRiderAtPlace[gWatercraftCursors[0]];
                gRacerRiders[1] = gCraftSelectRiderAtPlace[gWatercraftCursors[1]];
                gRacerRiders[2] = 0;
                gRacerRiders[3] = 0;
                nextState = 0x14;
                break;
        }
        CraftSelect_Leave(nextState);
    }
}

/* Draws the screen for one player. */
Gfx *CraftSelect_DrawOnePlayer(Gfx *gfx) {
    f32 blinkFrames;
    u32 color;

    gSPDisplayList(gfx++, watercraft_select_dl_E248);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x16, 0x108, 0x1E);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x60, 0x82, 0xD);
    gfx = Gfx_DrawPanel(gfx, 0, 0x20, 0x6E, 0x3B, 0xD);
    gfx = Gfx_DrawPanel(gfx, 0, 0x5F, 0x6E, 0x3B, 0xD);
    gfx = CraftSelect_DrawPanel(gfx, 0x13, 0x68);
    if (gCraftSelectStep[0] != CRAFT_SELECT_PRESS_START) {
        gSPDisplayList(gfx++, watercraft_select_dl_E2B8);
    }
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(gfx++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    blinkFrames = 4.0f;
    if (gCraftSelectBlinkDirection == 0) {
        color = gCraftSelectBlinkTimer * 255.0f / blinkFrames;
    } else {
        color = (blinkFrames - gCraftSelectBlinkTimer) * 255.0f / blinkFrames;
    }
    gCraftSelectBlinkTimer += 1;
    if (gCraftSelectBlinkTimer >= 4) {
        gCraftSelectBlinkTimer = 0;
        gCraftSelectBlinkDirection ^= 1;
    }
    gDPSetPrimColor(gfx++, 0, 0, color, 255, color, 255);
    gDPLoadTextureTile(gfx++, craft_select_80B6590, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 36, 0, 0, 63, 35, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gTexRect_(gfx++, (gCraftSelectFrameX[gWatercraftCursors[0]] + 8) << 2, 55 << 2, (gCraftSelectFrameX[gWatercraftCursors[0]] + 0x48) << 2, 91 << 2, 0, 0, 0, 0x400, 0x400);
    gfx = CraftSelect_DrawSettings(gfx, 0);
    gImmp1(gfx++, 0xB4, gCraftSelectPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    gSPDisplayList(gfx++, watercraft_select_dl_E468);
    gSPMatrix(gfx++, &gMenuPoolSeg_A80, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 0, 0, 0, &gMenuPool->unkA80[8]);
    gSPDisplayList(gfx++, watercraft_select_dl_E478);
    gSPMatrix(gfx++, &gMenuPoolSeg_AC0, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 2, 0, 0, &gMenuPool->unkA80[11]);
    gSPDisplayList(gfx++, watercraft_select_dl_E488);
    gSPMatrix(gfx++, &gMenuPoolSeg_B00, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 3, 0, 0, &gMenuPool->unkA80[14]);
    gSPDisplayList(gfx++, watercraft_select_dl_E498);
    gSPMatrix(gfx++, &gMenuPoolSeg_B40, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 1, 0, 0, &gMenuPool->unkA80[17]);
    return gfx;
}

/* Draws the texts of one player: the three settings with their pointers, the rider's name, NORMAL and
 * CUSTOM, and PRESS START. */
Gfx *CraftSelect_DrawSettings(Gfx *gfx, s32 player) {
    s32 showSettings;
    s32 showSetup;
    s32 showName;
    s32 settingChosen;
    s32 setupChosen;
    struct RiderProfile *settings;
    s32 x;
    s32 nameX;
    s32 style;

    if (player == 0) {
        x = 0x13;
    } else {
        x = 0x99;
    }
    if ((gWatercraftSetupChoice[player] == 0) || (gCraftSelectStep[player] == CRAFT_SELECT_CRAFT)) {
        settings = &gDefaultRiderProfiles[gCraftSelectRiderAtPlace[gWatercraftCursors[player]]];
    } else {
        settings = &gRiderProfiles[player][gCraftSelectRiderAtPlace[gWatercraftCursors[player]]];
    }
    showSettings = 0;
    showSetup = 0;
    showName = 0;
    settingChosen = 0;
    setupChosen = 0;
    if (gCraftSelectStep[player] >= CRAFT_SELECT_HANDLING) {
        settingChosen = 1;
    }
    if ((gCraftSelectStep[player] > CRAFT_SELECT_CRAFT) && (gCraftSelectStep[player] != CRAFT_SELECT_READY)) {
        setupChosen = 1;
    }
    if (gGameSettings.players == 1) {
        if (gCraftSelectStep[player] != CRAFT_SELECT_PRESS_START) {
            showSettings = 1;
        }
        showSetup = 1;
        showName = 1;
        nameX = x + 0xA1;
    } else {
        if ((gCraftSelectStep[player] > CRAFT_SELECT_CRAFT) && (gCraftSelectStep[player] < CRAFT_SELECT_PRESS_START)) {
            showSettings = 1;
        }
        if (gCraftSelectStep[player] > CRAFT_SELECT_CRAFT) {
            showSetup = 1;
        }
        if (gCraftSelectStep[player] == CRAFT_SELECT_CRAFT) {
            showName = 1;
        }
        nameX = x + 0x1B;
    }
    if (showSettings != 0) {
        gDPPipeSync(gfx++);
        gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        gDPLoadTextureTile(gfx++, craft_select_mark, G_IM_FMT_RGBA, G_IM_SIZ_16b, 9, 6, 0, 0, 8, 5, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, (settings->settings[0] * 10 + x + 0xE) << 2, 147 << 2, (settings->settings[0] * 10 + x + 0x17) << 2, 153 << 2, 0, 0, 0, 0x400, 0x400);
        gTexRect_(gfx++, (settings->settings[1] * 10 + x + 0xE) << 2, 176 << 2, (settings->settings[1] * 10 + x + 0x17) << 2, 182 << 2, 0, 0, 0, 0x400, 0x400);
        gTexRect_(gfx++, (settings->settings[2] * 10 + x + 0xE) << 2, 205 << 2, (settings->settings[2] * 10 + x + 0x17) << 2, 211 << 2, 0, 0, 0, 0x400, 0x400);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (player == 0) {
        gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_WATERCRAFT_SELECT, 0x26, 0x1C, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_ENTER, 0xDE, 0x1A, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_GO_BACK, 0xDE, 0x25, 0);
    }
    if (showSettings != 0) {
        if ((gCraftSelectStep[player] != CRAFT_SELECT_HANDLING) || (settingChosen == 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_HANDLING, x + 0xD, 0x80, 0);
        }
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_LIGHT, x + 0xD, 0x8A, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_HEAVY, x + 0x62, 0x8A, 0);
        if ((gCraftSelectStep[player] != CRAFT_SELECT_ENGINE) || (settingChosen == 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_ENGINE, x + 0xD, 0x9C, 0);
        }
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_DASH, x + 0xD, 0xA7, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_TOP_END, x + 0x59, 0xA7, 0);
        if ((gCraftSelectStep[player] != CRAFT_SELECT_GRIP) || (settingChosen == 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_GRIP, x + 0xD, 0xB9, 0);
        }
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_LOOSE, x + 0xD, 0xC4, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_TIGHT, x + 0x67, 0xC4, 0);
    }
    if (showName != 0) {
        if (player == 0) {
            gfx = Font_DrawString(gfx, 1, gRiderProfiles[0][gCraftSelectRiderAtPlace[gWatercraftCursors[player]]].name, nameX, 0xCB);
        } else {
            gfx = Font_DrawString(gfx, 1, gDefaultRiderProfiles[gCraftSelectRiderAtPlace[gWatercraftCursors[player]]].name, nameX, 0xCB);
        }
    }
    if (showSetup != 0) {
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_WATERCRAFT_SETTINGS, x + 0xC, 0x62, 0);
        if ((gWatercraftSetupChoice[player] != 0) || (setupChosen == 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_NORMAL, x + 0x15, 0x70, 0);
        }
        if ((gWatercraftSetupChoice[player] != 1) || (setupChosen == 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_CUSTOM, x + 0x54, 0x70, 0);
        }
    }
    if (gCraftSelectStep[player] >= CRAFT_SELECT_PRESS_START) {
        if (gCraftSelectStep[player] == CRAFT_SELECT_PRESS_START) {
            style = 6;
        } else {
            style = 7;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gDPLoadTextureTile(gfx++, craft_select_80BBFA8, G_IM_FMT_IA, G_IM_SIZ_8b, 88, 10, 0, 0, 87, 9, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, (x + 0x1D) << 2, 162 << 2, (x + 0x75) << 2, 172 << 2, 0, 0, 0, 0x400, 0x400);
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (showSettings != 0) {
        if ((gCraftSelectStep[player] == CRAFT_SELECT_HANDLING) && (settingChosen != 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_HANDLING, x + 0xD, 0x80, 0);
        }
        if ((gCraftSelectStep[player] == CRAFT_SELECT_ENGINE) && (settingChosen != 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_ENGINE, x + 0xD, 0x9C, 0);
        }
        if ((gCraftSelectStep[player] == CRAFT_SELECT_GRIP) && (settingChosen != 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SETTING, SETTING_TEXT_GRIP, x + 0xD, 0xB9, 0);
        }
    }
    if (showSetup != 0) {
        if ((gWatercraftSetupChoice[player] == 0) && (setupChosen != 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_NORMAL, x + 0x15, 0x70, 0);
        }
        if ((gWatercraftSetupChoice[player] == 1) && (setupChosen != 0)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_CUSTOM, x + 0x54, 0x70, 0);
        }
    }
    return gfx;
}

/* Draws the screen for two players, each with an own half for the settings. */
Gfx *CraftSelect_DrawTwoPlayers(Gfx *gfx) {
    f32 blinkFrames;
    u32 color;
    s32 width;

    gSPDisplayList(gfx++, watercraft_select_dl_E358);
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x16, 0x108, 0x1E);
    if (gCraftSelectStep[0] != CRAFT_SELECT_CRAFT) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x60, 0x82, 0xD);
        gfx = Gfx_DrawPanel(gfx, 0, 0x20, 0x6E, 0x3B, 0xD);
        gfx = Gfx_DrawPanel(gfx, 0, 0x5F, 0x6E, 0x3B, 0xD);
    }
    if (gCraftSelectStep[1] != CRAFT_SELECT_CRAFT) {
        gfx = Gfx_DrawPanel(gfx, 0, 0xA1, 0x60, 0x82, 0xD);
        gfx = Gfx_DrawPanel(gfx, 0, 0xA5, 0x6E, 0x3B, 0xD);
        gfx = Gfx_DrawPanel(gfx, 0, 0xE4, 0x6E, 0x3B, 0xD);
    }
    if (gCraftSelectStep[0] != CRAFT_SELECT_CRAFT) {
        gfx = CraftSelect_DrawPanel(gfx, 0x13, 0x68);
    }
    if (gCraftSelectStep[1] != CRAFT_SELECT_CRAFT) {
        gfx = CraftSelect_DrawPanel(gfx, 0x99, 0x68);
    }
    if ((gCraftSelectStep[0] != CRAFT_SELECT_CRAFT) && (gCraftSelectStep[0] < CRAFT_SELECT_PRESS_START)) {
        gSPDisplayList(gfx++, watercraft_select_dl_E2B8);
    }
    if ((gCraftSelectStep[1] != CRAFT_SELECT_CRAFT) && (gCraftSelectStep[1] < CRAFT_SELECT_PRESS_START)) {
        gSPDisplayList(gfx++, watercraft_select_dl_E3C8);
    }
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(gfx++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    blinkFrames = 4.0f;
    if (gCraftSelectBlinkDirection == 0) {
        color = gCraftSelectBlinkTimer * 255.0f / blinkFrames;
    } else {
        color = (blinkFrames - gCraftSelectBlinkTimer) * 255.0f / blinkFrames;
    }
    gCraftSelectBlinkTimer += 1;
    if (gCraftSelectBlinkTimer >= 4) {
        gCraftSelectBlinkTimer = 0;
        gCraftSelectBlinkDirection ^= 1;
    }
    if (gWatercraftCursors[0] == gWatercraftCursors[1]) {
        width = 0x20;
    } else {
        width = 0x40;
    }
    gDPSetPrimColor(gfx++, 0, 0, 255, color, color, 255);
    gDPLoadTextureTile(gfx++, craft_select_80B6E98, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 36, 0, 0, 63, 35, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gTexRect_(gfx++, (gCraftSelectFrameX[gWatercraftCursors[1]] + 8) << 2, 55 << 2, (gCraftSelectFrameX[gWatercraftCursors[1]] + 0x48) << 2, 91 << 2, 0, 0, 0, 0x400, 0x400);
    gDPSetPrimColor(gfx++, 0, 0, color, 255, color, 255);
    gDPLoadTextureTile(gfx++, craft_select_80B6590, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 36, 0, 0, 63, 35, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gTexRect_(gfx++, (gCraftSelectFrameX[gWatercraftCursors[0]] + 8) << 2, 55 << 2, (gCraftSelectFrameX[gWatercraftCursors[0]] + width + 8) << 2, 91 << 2, 0, 0, 0, 0x400, 0x400);
    gfx = CraftSelect_DrawSettings(gfx, 0);
    gfx = CraftSelect_DrawSettings(gfx, 1);
    gImmp1(gfx++, 0xB4, gCraftSelectPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    gSPDisplayList(gfx++, watercraft_select_dl_E468);
    gSPMatrix(gfx++, &gMenuPoolSeg_A80, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 0, 0, 0, &gMenuPool->unkA80[8]);
    gSPDisplayList(gfx++, watercraft_select_dl_E478);
    gSPMatrix(gfx++, &gMenuPoolSeg_AC0, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 2, 0, 0, &gMenuPool->unkA80[11]);
    gSPDisplayList(gfx++, watercraft_select_dl_E488);
    gSPMatrix(gfx++, &gMenuPoolSeg_B00, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 3, 0, 0, &gMenuPool->unkA80[14]);
    gSPDisplayList(gfx++, watercraft_select_dl_E498);
    gSPMatrix(gfx++, &gMenuPoolSeg_B40, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Model_DrawWatercraft(gfx, 1, 0, 0, &gMenuPool->unkA80[17]);
    return gfx;
}

/* Copies the chosen settings to the craft and fades out; nextState is the game state that follows. */
void CraftSelect_Leave(s32 nextState) {
    s32 i;
    s32 rider;
    struct RiderProfile *settings;

    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0xB;
    gScreen = 4;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    for (i = 0; i < gGameSettings.players; i++) {
        if (gWatercraftSetupChoice[i] == 0) {
            settings = &gDefaultRiderProfiles[gCraftSelectRiderAtPlace[gWatercraftCursors[i]]];
        } else {
            settings = &gRiderProfiles[i][gCraftSelectRiderAtPlace[gWatercraftCursors[i]]];
        }
        if (i == 0) {
            rider = gPlayer1Craft;
        } else {
            rider = gPlayer2Craft;
        }
        gCrafts[rider].handling = settings->settings[0];
        gCrafts[rider].engine = settings->settings[1];
        gCrafts[rider].grip = settings->settings[2];
    }
    if ((gGameSettings.mode == 4) && (gNextGameState == 0x1E)) {
        FadeTransition_Set(5, 0, 0);
    } else {
        FadeTransition_Set(1, 4, 0);
    }
    Menu_AddBanner(BANNER_NONE, 0);
    if (gNextGameState == 0x1E) {
        Audio_FadeOutScene(2);
    }
}

/* Draws the picture with the three scales of the settings. */
Gfx *CraftSelect_DrawPanel(Gfx *gfx, s32 x, s32 y) {
    s32 i;
    s32 height;

    for (i = 0; i < 7; i++) {
        if (i != 6) {
            height = 0xF;
        } else {
            height = 2;
        }
        gDPLoadTextureTile(gfx++, &craft_select_panel[(i * 0x79E) << 1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 130, height, 0, 0, 129, height - 1, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, (x + 8) << 2, (y + i * 0xF + 0x14) << 2, (x + 0x8A) << 2, (y + i * 0xF + height + 0x14) << 2, 0, 0, 0, 0x400, 0x400);
    }
    return gfx;
}

/* Covers the screen with a pattern of 96 by 96 pixels. */
Gfx *CraftSelect_DrawBackground(Gfx *gfx) {
    s32 i;
    s32 j;
    s32 k;
    s32 height;

    for (i = 0; i < 20; i++) {
        if (i == 19) {
            height = 1;
        } else {
            height = 5;
        }
        gDPLoadTextureBlock(gfx++, &craft_select_background[(i * 0x1E0) << 1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 96, height, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                gScisTexRect_(gfx++, (k * 0x60) << 2, (i * 5 + j * 0x60) << 2, (k * 0x60 + 0x60) << 2, (i * 5 + j * 0x60 + height) << 2, 0, 0, 0, 0x400, 0x400);
            }
        }
    }
    return gfx;
}
