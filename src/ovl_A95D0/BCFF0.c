#include "common.h"
#include "course.h"

/* The display over the picture during a race. Positions are in pixels of the 320 by 240 picture. */

extern s32 gCourseID;
extern s32 gPlayers;
extern s32 gScreen;
extern s32 gStartPhase;
void func_801FAEA8(void);
void func_801FAEB0(s32 arg0);
struct Craft {
    /* 0x0000 */ char pad0[0x44];
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ char pad50[0x1C];
    /* 0x006C */ f32 forwardX;
    /* 0x0070 */ char pad70[4];
    /* 0x0074 */ f32 forwardZ;
    /* 0x0078 */ char pad78[0xAE0];
    /* 0x0B58 */ u16 padPressed;
    /* 0x0B5A */ char padB5A[0xE];
    /* 0x0B68 */ s32 riderId;
    /* 0x0B6C */ s32 handling;
    /* 0x0B70 */ s32 engine;
    /* 0x0B74 */ s32 grip;
    /* 0x0B78 */ char padB78[0x18];
    /* 0x0B90 */ f32 frameSpeed;
    /* 0x0B94 */ char padB94[4];
    /* 0x0B98 */ f32 thrust;
    /* 0x0B9C */ char padB9C[0x20];
    /* 0x0BBC */ f32 maxThrust;
    /* 0x0BC0 */ f32 standstillThrust;
    /* 0x0BC4 */ char padBC4[0x90];
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ char padC58[0x968];
    /* 0x15C0 */ s32 riderOff;
    /* 0x15C4 */ char pad15C4[0x10C];
    /* 0x16D0 */ s32 agroundFrames;
    /* 0x16D4 */ char pad16D4[0x44];
}; /* size = 0x1718 */
extern struct Craft gCrafts[];
extern s16 gAlternateSuit[];
extern s32 gRiders;
extern s32 gPlayer1Craft;
extern s32 gGameMode;
extern s32 gLapCount;
extern s32 gMaxMisses;
extern s32 gNoLapLimit;
/* the points for a stunt that rise and leave, gScorePopups */
struct ScorePopup {
    /* 0x00 */ s32 kind;                    /* 0 free, 1 TIME, 2 STUNT, 3 RING */
    /* 0x04 */ s32 points;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 offsetX;
    /* 0x10 */ s32 offsetY;
    /* 0x14 */ s32 speedY;
    /* 0x18 */ s32 baseY;
}; /* size = 0x1C */
extern f32 gSinTable[];
struct RaceRider {
    /* 0x000 */ s32 lapCount;
    /* 0x004 */ s32 racePosition;
    /* 0x008 */ char pad8[4];
    /* 0x00C */ s32 nextBuoy;
    /* 0x010 */ char pad10[0x18];
    /* 0x028 */ s32 buoyResult;
    /* 0x02C */ char pad2C[0x100];
    /* 0x12C */ s32 power;
    /* 0x130 */ char pad130[4];
    /* 0x134 */ s32 totalMisses;
    /* 0x138 */ s32 shownPower;
    /* 0x13C */ s32 outOfMisses;
    /* 0x140 */ char pad140[0x2C];
    /* 0x16C */ s32 clockFrame;
    /* 0x170 */ char pad170[8];
    /* 0x178 */ s32 lapTime[9];
    /* 0x19C */ s32 raceTime;
    /* 0x1A0 */ char pad1A0[0x124];
    /* 0x2C4 */ s32 timeLeft;
    /* 0x2C8 */ s32 engineLevel;
    /* 0x2CC */ s32 engineLevelTarget;
    /* 0x2D0 */ s32 arrowAngle;
    /* 0x2D4 */ s32 arrowAngleTarget;
    /* 0x2D8 */ s32 arrowWantedFrames;
    /* 0x2DC */ s32 arrowFade;
    /* 0x2E0 */ s32 arrowHoldTimer;
    /* 0x2E4 */ s32 courseOut;
    /* 0x2E8 */ s32 courseOutTimer;
    /* 0x2EC */ s32 retired;
    /* 0x2F0 */ s32 missedGate;
    /* 0x2F4 */ s32 finished;
    /* 0x2F8 */ s32 splitDiff;
    /* 0x2FC */ s32 splitDiffKind;
    /* 0x300 */ s32 splitDiffTimer;
    /* 0x304 */ char pad304[4];
    /* 0x308 */ s32 lapMessagePending;
    /* 0x30C */ char pad30C[4];
    /* 0x310 */ s32 nearestBuoy;
    /* 0x314 */ s32 powerGained;
    /* 0x318 */ char pad318[4];
    /* 0x31C */ s32 inTunnel;
    /* 0x320 */ s32 progressLap;
    /* 0x324 */ char pad324[4];
    /* 0x328 */ s32 wrongWayFrames;
    /* 0x32C */ char pad32C[0x10];
    /* 0x33C */ s32 splitRival;
    /* 0x340 */ char pad340[0x38];
}; /* size = 0x378 */
extern struct RaceRider gRaceRiders[];
extern s32 gScratchPool;
extern s32 gPlayer2Craft;
extern s32 gRaceClockStopped;
extern s16 gCurrentPauseMenuOption;
extern u16 gBuoyMissesOn;
extern Vp segment1_viewport_0;
extern s32 gPlayerDone;
extern s16 gRaceLoser;
void Hud_UpdateColors(void);
void Hud_DrawGuideArrow(Gfx **gfxPtr);
void Hud_DrawStartLights(Gfx **gfxPtr);
void Popup_DrawMissAndPower(Gfx **gfxPtr);
void Hud_DrawCourseOut(Gfx **gfxPtr);
void Hud_DrawPanel(Gfx **gfxPtr);
void Hud_DrawRiderPlates(Gfx **gfxPtr);
void Hud_DrawRivalMarkers(Gfx **gfxPtr);
void Hud_DrawLapMessage(Gfx **gfxPtr);
void Popup_DrawScores(Gfx **gfxPtr);
void Hud_DrawVsResult(Gfx **gfxPtr);
extern s32 gRaceInfo[];
extern s32 gPlaceNeeded;
extern s16 gReverseCourses;
struct Camera {
    /* 0x000 */ s32 mode;
    /* 0x004 */ char pad4[0x48];
    /* 0x04C */ f32 eyeX;
    /* 0x050 */ f32 eyeY;
    /* 0x054 */ f32 eyeZ;
    /* 0x058 */ char pad58[0xC];
    /* 0x064 */ f32 forwardX;
    /* 0x068 */ char pad68[4];
    /* 0x06C */ f32 forwardZ;
    /* 0x070 */ char pad70[0xC];
    /* 0x07C */ f32 atX;
    /* 0x080 */ f32 atY;
    /* 0x084 */ f32 atZ;
    /* 0x088 */ char pad88[0x5C];
    /* 0x0E4 */ u16 perspNorm;
    /* 0x0E6 */ char padE6[0xA];
    /* 0x0F0 */ f32 levelForwardX;
    /* 0x0F4 */ f32 levelForwardZ;
    /* 0x0F8 */ char padF8[0x14];
}; /* size = 0x10C */
extern struct Camera gCameras[];
/* where a rider behind the player is marked, gRivalMarkers; unkC is only cleared */
struct RivalMarker {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 angle;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 active;
}; /* size = 0x14 */
struct S_B66E0_Mtx {
    /* 0x00 */ s16 i[4][4];
    /* 0x20 */ s16 f[4][4];
}; /* size = 0x40 */
extern s32 gCameraIndexP1;
extern s32 gCameraIndexP2;
extern s32 gScratchMtxCount;
extern Gfx segment1_dl_146B0[];
extern Gfx segment1_dl_14618[];
extern Gfx segment1_dl_10528[];
extern Vp segment1_viewport_1;
extern Vp segment1_viewport_2;
extern Vp segment1_viewport_3;
extern u8 gScratchPoolSeg[];
extern Mtx gGfxPoolSegProjectionMtx;
extern Mtx gGfxPoolSegViewMtx;
extern u32 banner_win[];                             /* "WIN" */
extern u32 banner_lose[];                             /* "LOSE" */
extern u32 banner_draw[];                             /* "DRAW" */
/* one of the words MISS!, POWER DOWN! and POWER UP! or MAX POWER, gSlidePopups */
struct SlidePopup {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 stepX;
    /* 0x0C */ f32 stepY;
    /* 0x10 */ f32 scale;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 kind;                    /* 0 free, 1 miss, 2 power gained, 3 power lost */
}; /* size = 0x1C */
struct S_D_80198368 {
    /* 0x0000 */ char pad0[0xB1C0];
    /* 0xB1C0 */ Vtx powerUpVertices[4];
    /* 0xB200 */ Vtx powerDownVertices[4];
    /* 0xB240 */ Vtx missVertices[4];
    /* 0xB280 */ Vtx maxPowerVertices[4];
    /* 0xB2C0 */ char padB2C0[0x30];
}; /* size = 0xB2F0 */
extern struct S_D_80198368 gScratchPools[2];
/* where the plate of a rider is and where it belongs, gRiderPlates */
struct RiderPlate {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 targetX;
    /* 0x0C */ s32 targetY;
    /* 0x10 */ s32 hopStep;                 /* 0 to 7, index into gHudPlateHop */
}; /* size = 0x14 */
extern s32 gRaceSettled;
extern u16 light_green_off[];                             /* green light, off */
extern u16 light_green_on[];                             /* green light, on */
extern u16 light_red_off[];                             /* red light, off */
extern u16 light_red_on[];                             /* red light, on */
extern Gfx segment1_dl_14658[];
extern Gfx segment1_dl_106C0[];
extern Gfx segment1_dl_10730[];
extern Gfx segment1_dl_10998[];
extern Gfx segment1_dl_109F8[];
extern Vp segment1_viewport_4;
extern Vp segment1_viewport_5;
extern Vp segment1_viewport_6;
extern u8 gScratchPoolSeg_4040[];
extern Gfx segment1_dl_14760[];
extern Gfx segment1_dl_14790[];
extern u8 font_1_0[];
extern u8 hud_plate_player[];                              /* plate of the player */
extern u8 hud_plate_rider[];                              /* plate of another rider */
extern u8 hud_plate_rider_chequered[];                              /* chequered plate of another rider */
extern u8 hud_plate_player_chequered[];                              /* chequered plate of the player */
extern Gfx segment1_dl_147C8[];
extern Gfx segment1_dl_149F8[];
extern u8 marker_pointer[];                              /* pointer of a rival marker */
struct Buoy {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 leftX;
    /* 0x10 */ f32 leftY;
    /* 0x14 */ f32 leftZ;
    /* 0x18 */ f32 rightX;
    /* 0x1C */ f32 rightY;
    /* 0x20 */ f32 rightZ;
    /* 0x24 */ char pad24[0x4C];
    /* 0x70 */ f32 dirX;
    /* 0x74 */ f32 dirZ;
    /* 0x78 */ char pad78[0x20];
    /* 0x98 */ s32 type;
    /* 0x9C */ s32 isGate;
    /* 0xA0 */ s32 next;
    /* 0xA4 */ char padA4[0x60];
}; /* size = 0x104 */
extern struct Buoy gBuoys[];
struct CourseObj {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ char padC[0x40];
    /* 0x4C */ s32 type;
    /* 0x50 */ char pad50[0x74];
}; /* size = 0xC4 */
extern struct CourseObj gCourseObjects[];
extern s32 gCourseObjectCount;
extern s32 gStuntScore;
extern s32 gStuntTimePoints;
extern s32 gStuntRingPoints;
extern s32 gStuntTrickPoints;
extern s32 gPendingTrickPoints;
extern u8 stunt_time[];                              /* "TIME" */
extern u8 stunt_stunt[];                              /* "STUNT" */
extern u8 stunt_ring[];                              /* "RING" */
extern u8 stunt_digit_popup_0[];
extern Gfx segment1_dl_14820[];                             /* draws MISS! */
extern Gfx segment1_dl_14870[];                             /* draws POWER UP! */
extern Gfx segment1_dl_148C0[];                             /* draws POWER DOWN! */
extern Gfx segment1_dl_14910[];                             /* draws MAX POWER */
extern s32 gBestLapToBeat;
extern u32 font_3_0[];
extern u32 font_3_10[];
extern u32 font_3_11[];
extern u8 font_1_21[];
extern u8 font_1_36[];
extern u8 font_1_37[];
extern u8 font_1_38[];
extern u8 font_1_39[];
extern u8 font_2_0[];
extern u8 font_2_37[];
extern u8 font_2_38[];
extern u8 font_2_39[];
extern u8 font_2_45[];
extern s32 gUnpausedFrames;
extern s32 gFramesSinceFinish;
extern s32 gShownBestTime;
extern s32 gShownBestLap;
extern Gfx segment1_dl_14708[];
extern u32 hud_miss[];                             /* "MISS" */
extern u32 hud_buoy[];                             /* buoy */
extern u32 hud_buoy_missed[];                             /* crossed-out buoy */
extern u32 hud_power[];                             /* "POWER" */
extern u32 hud_power_arrow_0[];                             /* power arrows: 5 of 4 brightnesses */
extern u32 hud_lap[];                             /* "LAP" */
extern u32 hud_time[];                             /* "TIME" */
extern u32 hud_rank[];                             /* "RANK" */
extern u32 hud_speed[];                             /* "SPEED" */
extern u32 hud_kmh[];                             /* "km/h" */
extern u8 hud_1033C60[];
extern u32 font_5_0[];
extern u8 hud_plate_best_time[];                              /* plate "BEST TIME" */
extern u32 stunt_score[];                             /* "SCORE" */
extern u32 stunt_digit_small_0[];
extern u32 stunt_digit_large_0[];
extern u8 stunt_802A5E0_0[];
extern u32 stunt_802C3E8_0[];

/* .data, 0x80227740-0x802279CF */
s32 gHudDebugPrint = 0;                                 /* not 0: Popup_DrawScores prints gPendingTrickPoints. Nothing sets it */
/* Colours, red, green and blue. A counter goes from 0 to 3 and an entry is blended into the next one, so
 * the last entry repeats the first. */
/* POWER UP! and MAX POWER, also the lap message: top and bottom of the letters */
u8 gPopupPowerUpTopColors[5][3] = { { 255, 255, 255 }, { 255, 255, 0 }, { 0, 255, 0 }, { 255, 255, 0 }, { 255, 255, 255 } };
u8 gPopupPowerUpBottomColors[5][3] = { { 255, 255, 0 }, { 0, 255, 0 }, { 0, 0, 0 }, { 0, 255, 0 }, { 255, 255, 0 } };
/* MISS! and POWER DOWN! */
u8 gPopupMissTopColors[5][3] = { { 255, 255, 255 }, { 255, 255, 0 }, { 255, 0, 0 }, { 255, 255, 0 }, { 255, 255, 255 } };
u8 gPopupMissBottomColors[5][3] = { { 255, 128, 0 }, { 255, 0, 0 }, { 0, 0, 0 }, { 255, 0, 0 }, { 255, 128, 0 } };
/* the rectangles of the four words, copied into both frames of gScratchPools */
Vtx gPopupMissVertices[4] = {
    { { { -32, -10, 0 }, 0, { 0, 0 }, { 255, 255, 0, 255 } } },
    { { { 32, -10, 0 }, 0, { 0x1000, 0 }, { 255, 255, 0, 255 } } },
    { { { -32, 10, 0 }, 0, { 0, 0x500 }, { 255, 120, 0, 255 } } },
    { { { 32, 10, 0 }, 0, { 0x1000, 0x500 }, { 255, 120, 0, 255 } } },
};
Vtx gPopupPowerUpVertices[4] = {
    { { { -128, -20, 0 }, 0, { 0, 0 }, { 255, 255, 0, 255 } } },
    { { { 0, -20, 0 }, 0, { 0x2000, 0 }, { 255, 255, 0, 255 } } },
    { { { -128, 0, 0 }, 0, { 0, 0x500 }, { 0, 255, 0, 255 } } },
    { { { 0, 0, 0 }, 0, { 0x2000, 0x500 }, { 0, 255, 0, 255 } } },
};
Vtx gPopupPowerDownVertices[4] = {
    { { { -84, -10, 0 }, 0, { 0, 0 }, { 255, 255, 0, 255 } } },
    { { { 84, -10, 0 }, 0, { 0x2A00, 0 }, { 255, 255, 0, 255 } } },
    { { { -84, 10, 0 }, 0, { 0, 0x500 }, { 255, 120, 0, 255 } } },
    { { { 84, 10, 0 }, 0, { 0x2A00, 0x500 }, { 255, 120, 0, 255 } } },
};
Vtx gPopupMaxPowerVertices[4] = {
    { { { -144, -20, 0 }, 0, { 0, 0 }, { 255, 255, 0, 255 } } },
    { { { 0, -20, 0 }, 0, { 0x2400, 0 }, { 255, 255, 0, 255 } } },
    { { { -144, 0, 0 }, 0, { 0, 0x500 }, { 0, 255, 0, 255 } } },
    { { { 0, 0, 0 }, 0, { 0x2400, 0x500 }, { 0, 255, 0, 255 } } },
};
/* colours again, blended by Hud_UpdateColors into gHudRedR to gHudPaleGreenB */
s32 gHudRedColors[5][3] = { { 0, 0, 0 }, { 255, 0, 0 }, { 255, 255, 0 }, { 255, 0, 0 }, { 0, 0, 0 } };
s32 gHudGreenColors[5][3] = { { 0, 0, 0 }, { 0, 255, 0 }, { 255, 255, 0 }, { 0, 255, 0 }, { 0, 0, 0 } };
s32 gHudPaleRedColors[5][3] = {
    { 255, 128, 128 }, { 255, 190, 190 }, { 255, 255, 255 }, { 255, 190, 190 }, { 255, 128, 128 },
};
s32 gHudPaleGreenColors[5][3] = {
    { 128, 255, 128 }, { 190, 255, 190 }, { 255, 255, 255 }, { 190, 255, 190 }, { 128, 255, 128 },
};
/* Faces, 20 by 20 textures: one for each rider (Craft.unkB68), then four more that Hud_DrawRiderPlates and
 * Hud_DrawRivalMarkers take for a player whose gAlternateSuit is not 0 */
u8 *gHudRiderFaces[8] = {
    (u8 *) 0x01042C88, (u8 *) 0x010432D8, (u8 *) 0x01043928, (u8 *) 0x01043F78,
    (u8 *) 0x01042FB0, (u8 *) 0x01043600, (u8 *) 0x01043C50, (u8 *) 0x010442A0,
};
s32 gHudFirstInit = 1;                                 /* 1 until Hud_Init has run once */
s32 D_8022799C = 0;                                 /* nothing refers to these two */
s32 D_802279A0 = 0;
f32 gHudPlateHop[8] = { 0.0f, 0.9f, 1.0f, 0.83f, 0.66f, 0.5f, 0.33f, 0.17f }; /* height of a hop by RiderPlate.hopStep, times 4 pixels */

/* .bss, 0x80228A90-0x80228E0F */
s32 gStartCountdown;                                /* frames; the race begins at 15 */
s32 gTimeExtendTimer;                               /* frames to show "TIME EXTEND" */
s32 gNewBestLap;                                    /* only written */
s32 gHudRankChange;                                 /* 1 changed, 2 the rank grows, 3 it shrinks */
s32 gHudGreenLastLap;                               /* not 0 would show the last lap time in green; it is only cleared */
s32 gHudSlideOut;                                   /* 1 the display leaves the picture, 2 it is gone */
s32 gVsResult;                                      /* 1 the first player won, 2 the second, 3 a draw */
s32 gHudRedR;                                       /* four blended colours: from gHudRedColors, */
s32 gHudRedG;
s32 gHudRedB;
s32 gHudGreenR;                                     /* gHudGreenColors, */
s32 gHudGreenG;
s32 gHudGreenB;
s32 gHudPaleRedR;                                   /* gHudPaleRedColors */
s32 gHudPaleRedG;
s32 gHudPaleRedB;
s32 gHudPaleGreenR;                                 /* and gHudPaleGreenColors */
s32 gHudPaleGreenG;
s32 gHudPaleGreenB;
struct ScorePopup gScorePopups[4];
s32 gHudSlideRight;                                 /* pixels the upper part has moved to the right */
s32 gHudSlideLeft;                                  /* and the lower part to the left (negative) */
s8 gStartBoostUsed[4];                              /* the rider has opened the throttle near the start */
s32 gCourseOutFrames;                               /* frames until a player off the course retires */
s32 gLapMessageTimer[2];
s32 gLapMessageColorStep[2];
s32 gLapMessageColorPhase[2];
s32 D_80228B78;                                     /* these three are only cleared */
s32 D_80228B7C;
s32 D_80228B80;
struct RivalMarker gRivalMarkers[2][4];             /* by view and rider */
s32 gPopupColorPhase;
s32 gPopupColorStep;
struct SlidePopup gSlidePopups[2][3];               /* by view: miss, power lost, power gained */
s32 gHudTimeDigits[6];                              /* the digits of a time */
s32 D_80228CF0[2];                                  /* nothing refers to it: it holds the place */
s8 gHudText[16];                                    /* text or digits of a number */
s32 gStartLightsState;                              /* 0 they come down, 1 they count, 2 they leave */
s32 gStartLightsHeight;                             /* 0 when they are in place */
s32 gStartLightsHiddenHeight;
s32 gScorePopupColorStep;
s32 gScorePopupColorPhase;
s32 gHudColorStep;
s32 gHudColorPhase;
u16 gHudPerspNorm;                                  /* perspective correction of the guide arrow and the lights */
struct RiderPlate gRiderPlates[2][4];               /* by view and rider */
s32 gHudFaceOffset[4];                              /* rows the face on the plate has moved */
s32 gHudFaceTarget[4];
s32 gHudFaceSpeed[4];
s32 gHudRankGrowth;                                 /* 0 to 4 steps of 6 pixels */
s32 gHudRankGrowthTarget;
s32 gVsResultWord[2];                               /* by view: 0 none, 1 WIN, 2 LOSE, 3 DRAW */
s32 gVsResultTimer[2];                              /* frames since the word appeared */

/* gSPScisTextureRectangle for positive steps, with the half commands numbered 0xB3 and 0xB2 */
#define gB66E0ScisTexRect(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) \
{ \
    Gfx *_g = (Gfx *)(pkt); \
    _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX(xh, 0), 12, 12) | _SHIFTL(MAX(yh, 0), 0, 12)); \
    _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(MAX(xl, 0), 12, 12) | _SHIFTL(MAX(yl, 0), 0, 12)); \
    gImmp1(pkt, 0xB3, (_SHIFTL((s) - MIN(((xl) * (dsdx)) >> 7, 0), 16, 16) | _SHIFTL((t) - MIN(((yl) * (dtdy)) >> 7, 0), 0, 16))); \
    gImmp1(pkt, 0xB2, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); \
}
/* gSPTextureRectangle with the two half commands numbered 0xB3 and 0xB2, as in the ROM */
#define gB66E0TexRect(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) \
{ \
    Gfx *_g = (Gfx *)(pkt); \
    _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); \
    _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gImmp1(pkt, 0xB3, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
    gImmp1(pkt, 0xB2, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); \
}

/* Blend the four flashing colours of the display. Each entry of a table lasts two frames. The two pale colours
   stand still once gPlayerDone is set, at the end of the race. */
void Hud_UpdateColors(void) {
    s32 step;
    f32 share;
    f32 nextShare;

    share = (f32) (2 - gHudColorPhase) / (f32) 2;
    nextShare = 1.0f - share;
    gHudRedR = gHudRedColors[gHudColorStep][0] * share + gHudRedColors[gHudColorStep + 1][0] * nextShare;
    gHudRedG = gHudRedColors[gHudColorStep][1] * share + gHudRedColors[gHudColorStep + 1][1] * nextShare;
    gHudRedB = gHudRedColors[gHudColorStep][2] * share + gHudRedColors[gHudColorStep + 1][2] * nextShare;
    gHudGreenR = gHudGreenColors[gHudColorStep][0] * share + gHudGreenColors[gHudColorStep + 1][0] * nextShare;
    gHudGreenG = gHudGreenColors[gHudColorStep][1] * share + gHudGreenColors[gHudColorStep + 1][1] * nextShare;
    gHudGreenB = gHudGreenColors[gHudColorStep][2] * share + gHudGreenColors[gHudColorStep + 1][2] * nextShare;
    if (gPlayerDone != 0) {
        step = 0;
        share = 1.0f;
        nextShare = 0.0f;
    } else {
        step = gHudColorStep;
    }
    gHudPaleRedR = gHudPaleRedColors[step][0] * share + gHudPaleRedColors[step + 1][0] * nextShare;
    gHudPaleRedG = gHudPaleRedColors[step][1] * share + gHudPaleRedColors[step + 1][1] * nextShare;
    gHudPaleRedB = gHudPaleRedColors[step][2] * share + gHudPaleRedColors[step + 1][2] * nextShare;
    gHudPaleGreenR = gHudPaleGreenColors[step][0] * share + gHudPaleGreenColors[step + 1][0] * nextShare;
    gHudPaleGreenG = gHudPaleGreenColors[step][1] * share + gHudPaleGreenColors[step + 1][1] * nextShare;
    gHudPaleGreenB = gHudPaleGreenColors[step][2] * share + gHudPaleGreenColors[step + 1][2] * nextShare;
    if (gCurrentPauseMenuOption == -1) {
        gHudColorPhase++;
        if (gHudColorPhase >= 2) {
            gHudColorPhase = 0;
            gHudColorStep++;
            gHudColorStep &= 3;
        }
    }
}

/* Before a race: clear the popups and markers, set the start countdown to 60 frames and put the rider plates in
   the order of the start. There is no boost at the start on Dolphin Park and in the stunt mode. */
void Hud_Init(void) {
    s32 view;
    s32 j;
    s32 k;
    s32 unused1;
    s32 unused2;
    s8 noBoost;

    if (gHudFirstInit != 0) {
        gHudFirstInit = 0;
    }
    Hud_UpdateColors();
    gHudSlideOut = gHudSlideRight = gHudSlideLeft = 0;
    for (j = 0; j < 2; j++) {
        for (k = 0; k < 3; k++) {
            gSlidePopups[j][k].timer = 0;
            gSlidePopups[j][k].kind = 0;
            gSlidePopups[j][k].stepY = 0.0f;
            gSlidePopups[j][k].stepX = 0.0f;
            gSlidePopups[j][k].y = 0.0f;
            gSlidePopups[j][k].x = 0.0f;
        }
    }
    for (view = 0; view < 2; view++) {
        for (j = 0; j < 4; j++) {
            gScratchPools[view].missVertices[j] = gPopupMissVertices[j];
            gScratchPools[view].powerUpVertices[j] = gPopupPowerUpVertices[j];
            gScratchPools[view].powerDownVertices[j] = gPopupPowerDownVertices[j];
            gScratchPools[view].maxPowerVertices[j] = gPopupMaxPowerVertices[j];
        }
    }
    gStartLightsState = 0;
    gStartCountdown = 0x3C;
    if ((gCourseID == DOLPHIN_PARK) || (gGameMode == 0xB)) {
        noBoost = 1;
    } else {
        noBoost = 0;
    }
    for (j = 0; j < gRiders; j++) {
        gStartBoostUsed[j] = noBoost;
    }
    if (gPlayers == 1) {
        gStartLightsHiddenHeight = 0x64;
    } else {
        gStartLightsHiddenHeight = 0x32;
    }
    if ((gGameMode == 0) || (gGameMode == 0xB)) {
        gStartLightsHeight = 0;
    } else {
        gStartLightsHeight = gStartLightsHiddenHeight;
    }
    gHudColorStep = gHudColorPhase = gPopupColorStep = gPopupColorPhase = 0;
    gNewBestLap = D_80228B78 = D_80228B7C = D_80228B80 = 0;
    for (j = 0; j < 2; j++) {
        gLapMessageTimer[j] = gLapMessageColorStep[j] = gLapMessageColorPhase[j] = 0;
    }
    gHudGreenLastLap = 0;
    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            gRiderPlates[view][j].targetY = gRaceRiders[j].racePosition * 0x18;
        }
        for (j = 0; j < gRiders; j++) {
            if (gPlayers == 1) {
                if (gRaceRiders[j].racePosition > gRaceRiders[gPlayer1Craft].racePosition) {
                    gRiderPlates[view][j].targetY += 4;
                }
            } else if (view == 0) {
                if (gRaceRiders[j].racePosition > gRaceRiders[gPlayer1Craft].racePosition) {
                    gRiderPlates[view][j].targetY += 4;
                }
            } else {
                if (gRaceRiders[j].racePosition > gRaceRiders[gPlayer2Craft].racePosition) {
                    gRiderPlates[view][j].targetY += 4;
                }
            }
        }
        for (j = 0; j < gRiders; j++) {
            gRiderPlates[view][j].y = gRiderPlates[view][j].targetY;
            gRiderPlates[view][j].x = gRiderPlates[view][j].targetX = gRiderPlates[view][j].hopStep = 0;
        }
    }
    for (j = 0; j < 4; j++) {
        gHudFaceOffset[j] = gHudFaceTarget[j] = 0;
        gHudFaceSpeed[j] = 1;
    }
    for (j = 0; j < 4; j++) {
        gScorePopups[j].kind = 0;
    }
    gTimeExtendTimer = 0;
    gHudRankChange = 0;
    gHudRankGrowth = gHudRankGrowthTarget = 0;
    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            gRivalMarkers[view][j].unkC = 0;
            gRivalMarkers[view][j].active = 0;
            gRivalMarkers[view][j].angle = 0.0f;
            gRivalMarkers[view][j].y = 0.0f;
            gRivalMarkers[view][j].x = 0.0f;
        }
    }
    if ((gGameMode != 0xB) && (gCourseID == DOLPHIN_PARK)) {
        gCourseOutFrames = 0xDB;
    } else {
        gCourseOutFrames = 0x77;
    }
    gVsResult = 0;
    for (k = 0; k < 2; k++) {
        gVsResultWord[k] = 0;
    }
}

/* the matrices of the display: a perspective for the guide arrow, and two flat ones, one with 0 in the middle and
   one in pixels */
void Hud_BuildMatrices(void) {
    f32 view[16];

    Mtx_Perspective(gScratchPool + 0x4080, &gHudPerspNorm, 24.0f, 1.3333334f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_LookAt(gScratchPool + 0x40C0, view, 0.0f, 512.0f, 1500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    guOrtho(gScratchPool + 0x4000, -160.0f, 160.0f, -120.0f, 120.0f, -1024.0f, 1024.0f, 1.0f);
    guOrtho(gScratchPool + 0x4040, 0.0f, 320.0f, 240.0f, 0.0f, -1024.0f, 1024.0f, 1.0f);
}

/* Turn the guide arrow towards the next buoy, for each player. The arrow is wanted if the next buoy has been out
   of the picture for 8 frames, if the player is off the course or goes the wrong way. The wrong way is
   100 degrees off or more, at 10 km/h or more, for 40 frames; a sound is then played every 20 frames. */
void Hud_UpdateGuideArrow(void) {
    s32 view;
    struct Camera *camera;
    struct Craft *craft;
    struct RaceRider *race;
    struct Buoy *node;
    struct CourseObj *object;
    s32 wanted;
    s32 found;
    s32 left;
    s32 nodeIdx;
    s32 step;
    f32 dotNode;
    f32 dot;
    f32 firstSide;
    f32 side;
    f32 dirX;
    f32 dirZ;
    f32 dx;
    f32 dz;
    f32 dist;

    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            camera = &gCameras[gCameraIndexP1];
            craft = &gCrafts[gPlayer1Craft];
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            camera = &gCameras[gCameraIndexP2];
            craft = &gCrafts[gPlayer2Craft];
            race = &gRaceRiders[gPlayer2Craft];
        }
        dirX = camera->forwardX;
        dirZ = camera->forwardZ;
        dist = sqrtf(dirX * dirX + dirZ * dirZ);
        if (dist > 0.0f) {
            dirX /= dist;
            dirZ /= dist;
        }
        if (race->missedGate != 0) {
            nodeIdx = race->nextBuoy;
        } else if ((race->nearestBuoy == race->nextBuoy) && (race->progressLap == race->lapCount)) {
            nodeIdx = race->nextBuoy;
            node = &gBuoys[nodeIdx];
            side = (craft->posX - node->posX) * node->dirX + (craft->posZ - node->posZ) * node->dirZ;
            if (side > 0.0f) {
                nodeIdx = node->next;
            }
        } else {
            nodeIdx = race->nearestBuoy;
            node = &gBuoys[nodeIdx];
            side = (craft->posX - node->posX) * node->dirX + (craft->posZ - node->posZ) * node->dirZ;
            if (side > -256.0f) {
                nodeIdx = node->next;
            }
        }
        node = &gBuoys[nodeIdx];
        dx = node->posX - camera->eyeX;
        dz = node->posZ - camera->eyeZ;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > 0.0f) {
            dx /= dist;
            dz /= dist;
        }
        if ((node->isGate == 0) && (race->arrowFade == 0)) {
            dot = node->dirX * dirX + node->dirZ * dirZ;
            side = node->dirX * dz - node->dirZ * dx;
            if (((node->type == 0) && (side > 0.0f)) || ((node->type == 1) && (side < 0.0f)) || (dot < 0.0f)) {
                wanted = 0;
            } else {
                wanted = 1;
            }
        } else {
            wanted = 0;
        }
        dot = dotNode = dirX * dx + dirZ * dz;
        side = dirX * dz - dirZ * dx;
        race->arrowAngleTarget = Math_Acos(dotNode);
        if (side > 0.0f) {
            race->arrowAngleTarget = 360 - race->arrowAngleTarget;
        }
        left = Math_AngleDistanceS32(race->arrowAngleTarget, race->arrowAngle);
        step = left / 8;
        if (step < 2) {
            step = 2;
        }
        if (step >= left) {
            race->arrowAngle = race->arrowAngleTarget;
        } else {
            race->arrowAngle += Math_AngleDirectionS32(race->arrowAngleTarget, race->arrowAngle) * step;
        }
        if ((dotNode < 0.7f) && (node->isGate == 1)) {
            dx = node->leftX - camera->eyeX;
            dz = node->leftZ - camera->eyeZ;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist > 0.0f) {
                dx /= dist;
                dz /= dist;
            }
            firstSide = dirX * dz - dirZ * dx;
            dot = dirX * dx + dirZ * dz;
            if (dot < 0.7f) {
                dx = node->rightX - camera->eyeX;
                dz = node->rightZ - camera->eyeZ;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist > 0.0f) {
                    dx /= dist;
                    dz /= dist;
                }
                side = dirX * dz - dirZ * dx;
                if ((firstSide < 0.0f) && (side > 0.0f)) {
                    dot = 1.0f;
                } else {
                    dot = dirX * dx + dirZ * dz;
                }
            }
        }
        wanted = (dot < 0.7f) && ((dist > 2048.0f) || (wanted == 0));
        if (race->inTunnel != 0) {
            wanted = 0;
        }
        if (Course_IsGuideOff(camera->eyeX, camera->eyeZ) != 0) {
            wanted = 0;
        }
        if (gGameMode == 0xB) {
            found = 0;
            for (left = 0; left < gCourseObjectCount; left++) {
                object = &gCourseObjects[left];
                if (object->type != 8) {
                    continue;
                }
                dx = object->posX - camera->eyeX;
                dz = object->posZ - camera->eyeZ;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist > 0.0f) {
                    dx /= dist;
                    dz /= dist;
                }
                if ((dirX * dx + dirZ * dz >= 0.7f) && (dist < 4096.0f)) {
                    found = 1;
                    break;
                }
            }
            if (found != 0) {
                wanted = 0;
            }
        }
        if ((race->missedGate != 0) || (race->courseOut != 0) || (race->wrongWayFrames >= 0x28)) {
            wanted = 1;
        }
        if ((gGameMode != 0xB) && (gCourseID == DOLPHIN_PARK)) {
            wanted = 0;
        }
        if ((wanted != 0) && (gReverseCourses != 0) && (gCourseID == MARINE_FORTRESS) && (race->lapCount >= 2)) {
            dx = craft->posX - -2500.0f;
            dz = craft->posZ - 2800.0f;
            if (dx * dx + dz * dz < 490000.0f) {
                wanted = 0;
            }
        }
        if (wanted != 0) {
            if (race->arrowWantedFrames < 0x7FFFFFFF) {
                race->arrowWantedFrames++;
            }
        } else {
            race->arrowWantedFrames = 0;
        }
        if ((race->arrowWantedFrames >= 8) || (race->arrowHoldTimer >= 2)) {
            if (race->arrowHoldTimer == 0) {
                race->arrowHoldTimer = 8;
            }
            if (race->arrowFade < 4) {
                race->arrowFade++;
            }
            if (race->arrowHoldTimer >= 2) {
                race->arrowHoldTimer--;
            }
        } else if (race->arrowHoldTimer == 0) {
            if (race->arrowFade > 0) {
                race->arrowFade--;
            }
        } else {
            race->arrowHoldTimer--;
        }
        dirX = craft->forwardX;
        dirZ = craft->forwardZ;
        dist = sqrtf(dirX * dirX + dirZ * dirZ);
        if (dist > 0.0f) {
            dirX /= dist;
            dirZ /= dist;
        }
        dx = node->posX - craft->posX;
        dz = node->posZ - craft->posZ;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > 0.0f) {
            dx /= dist;
            dz /= dist;
        }
        if ((Math_Acos(dirX * dx + dirZ * dz) >= 100.0f) && (craft->frameSpeed * 1.8f >= 10.0f) && (Course_IsGuideOff(craft->posX, craft->posZ) == 0) && (gCourseID != DOLPHIN_PARK)) {
            if (race->wrongWayFrames < 0x7FFFFFFF) {
                race->wrongWayFrames++;
            }
        } else {
            race->wrongWayFrames = 0;
        }
        if ((race->wrongWayFrames >= 0x28) && (race->wrongWayFrames % 20 == 0) && (gStartPhase == 3)) {
            Audio_PlayEvent(0x35, view);
        }
    }
}

void Hud_DrawGuideArrow(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 view;
    s32 alpha;
    struct RaceRider *race;
    s32 dl;

    gfx = *gfxPtr;
    gSPDisplayList(gfx++, segment1_dl_14618);
    gImmp1(gfx++, G_RDPHALF_1, gHudPerspNorm);
    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            race = &gRaceRiders[gPlayer2Craft];
        }
        alpha = race->arrowFade;
        alpha = alpha * 255;
        alpha = alpha / 4;
        if (alpha > 0) {
            if ((race->finished != 0) || (race->retired != 0)) {
                continue;
            }
            dl = (s32) segment1_dl_10528;
            if (gPlayers == 1) {
                gSPViewport(gfx++, &segment1_viewport_1);
            } else if (view == 0) {
                gSPViewport(gfx++, &segment1_viewport_2);
            } else {
                gSPViewport(gfx++, &segment1_viewport_3);
            }
            gDPPipeSync(gfx++);
            if ((race->wrongWayFrames >= 0x28) && (race->wrongWayFrames % 20 == 0)) {
                gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFDF6FB);
            } else {
                gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFE773B);
            }
            Math_MtxRotateAxis((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, race->arrowAngle, 0.0f, 1.0f, 0.0f);
            gSPMatrix(gfx++, gScratchMtxCount * 0x40 + 0x4140 + gScratchPoolSeg, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gScratchMtxCount++;
            gDPPipeSync(gfx++);
            gDPSetPrimColor(gfx++, 0, 0, 255, 150, 150, alpha);
            if (alpha < 255) {
                gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x5041C8);
            } else {
                gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x552078);
            }
            if (alpha) {}
            if (alpha) {}
            if (alpha) {}
            if (alpha) {}
            gSPDisplayList(gfx++, (Gfx *) dl);
            gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
        }
    }
    gSPViewport(gfx++, &segment1_viewport_0);
    gSPMatrix(gfx++, &gGfxPoolSegProjectionMtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, &gGfxPoolSegViewMtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
    gImmp1(gfx++, G_RDPHALF_1, gCameras[gCameraIndexP1].perspNorm);
    *gfxPtr = gfx;
}

/* The countdown: 60 frames, a light in every 15, and the race begins 15 frames before the end. A rider who
   opens the throttle less than 5 frames before or after that starts with power: 5 at the exact frame, one less
   for each frame of error. Opening it earlier in the last 15 frames gives nothing. */
void Hud_UpdateStartLights(void) {
    s32 i;
    s32 error;

    if ((gStartPhase == 1) || (gStartPhase == 2)) {
        if (gStartLightsState == 0) {
            gStartLightsHeight -= 3;
            if (gStartLightsHeight <= 0) {
                gStartLightsHeight = 0;
                gStartLightsState = 1;
            }
        } else {
            if (gStartCountdown % 15 == 0) {
                if (gStartPhase != 2) {
                    Audio_PlayEvent(0x22, gStartCountdown / 15 - 1);
                } else {
                    Audio_PlayEvent(0x23, 0);
                }
            }
            error = gStartCountdown - 15;
            if (error < 0) {
                error = -error;
            }
            if (error < 15) {
                for (i = 0; i < gRiders; i++) {
                    if ((gCrafts[i].padPressed & 0xA000) && (gStartBoostUsed[i] == 0)) {
                        if (error <= 0) {
                            gRaceRiders[i].power = 5;
                        } else if (error < 2) {
                            gRaceRiders[i].power = 4;
                        } else if (error < 3) {
                            gRaceRiders[i].power = 3;
                        } else if (error < 4) {
                            gRaceRiders[i].power = 2;
                        } else if (error < 5) {
                            gRaceRiders[i].power = 1;
                        }
                        if (error < 5) {
                            gRaceRiders[i].powerGained = 1;
                            gRaceRiders[i].buoyResult = 1;
                        }
                        gStartBoostUsed[i] = 1;
                    }
                }
            }
            gStartCountdown--;
            if (gStartCountdown == 15) {
                gStartPhase = 2;
                gRaceClockStopped = 0;
            } else if (gStartCountdown <= 0) {
                gStartPhase = 3;
                gStartLightsState = 2;
            }
        }
    } else if ((gStartLightsState == 2) && (gCurrentPauseMenuOption == -1)) {
        gStartLightsHeight += 6;
        if (gStartLightsHeight >= gStartLightsHiddenHeight) {
            gStartLightsState = 0;
        }
    }
}

/* three red lights and a green one; they come down turning and leave turning the other way */
void Hud_DrawStartLights(Gfx **gfxPtr) {
    s32 view;
    s32 step;
    f32 angle;
    u16 *texRed1;
    u16 *texRed2;
    u16 *texRed3;
    u16 *texGreen;
    Gfx *gfx;
    f32 viewMtx[16];

    gfx = *gfxPtr;
    step = (gStartCountdown - 1) / 15;
    if (step < 0) {
        step = 0;
    }
    if (gStartLightsState == 0) {
        step = 4;
    }
    if ((step > 0) && (step < 4)) {
        texRed1 = light_red_on;
    } else {
        texRed1 = light_red_off;
    }
    if ((step > 0) && (step < 3)) {
        texRed2 = light_red_on;
    } else {
        texRed2 = light_red_off;
    }
    if (step == 1) {
        texRed3 = light_red_on;
    } else {
        texRed3 = light_red_off;
    }
    if (step == 0) {
        texGreen = light_green_on;
    } else {
        texGreen = light_green_off;
    }
    gSPDisplayList(gfx++, segment1_dl_14658);
    Mtx_Perspective((s32) ((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount), &gHudPerspNorm, 120.0f, 1.3333334f, 16.0f, 1024.0f, 0.0f, 0.0f);
    gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gScratchMtxCount++;
    Mtx_LookAt((s32) ((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount), viewMtx, 0.0f, 0.0f, (gPlayers == 2) * 20.0f + 60.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gScratchMtxCount++;
    gImmp1(gfx++, G_RDPHALF_1, gHudPerspNorm);
    Math_MtxTranslate((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, 0.0f, gStartLightsHeight, 0.0f);
    gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    gScratchMtxCount++;
    angle = gStartLightsHeight / 100.0f * 120.0f;
    if (gStartLightsState == 2) {
        angle = -angle;
    }
    Math_MtxRotateAxis((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, angle, 0.0f, 1.0f, 0.0f);
    gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    gScratchMtxCount++;
    for (view = 0; view < gPlayers; view++) {
        if (gPlayers == 1) {
            gSPViewport(gfx++, &segment1_viewport_4);
        } else if (view == 0) {
            gSPViewport(gfx++, &segment1_viewport_5);
        } else {
            gDPPipeSync(gfx++);
            gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 122, 311, 229);
            gSPViewport(gfx++, &segment1_viewport_6);
        }
        gDPLoadTextureBlock(gfx++, texRed1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_106C0);
        gDPLoadTextureBlock(gfx++, texRed2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_10730);
        gDPLoadTextureBlock(gfx++, texRed3, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_10998);
        gDPLoadTextureBlock(gfx++, texGreen, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPDisplayList(gfx++, segment1_dl_109F8);
    }
    gSPViewport(gfx++, &segment1_viewport_0);
    if (gPlayers == 2) {
        gDPPipeSync(gfx++);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 12, 311, 229);
    }
    gSPMatrix(gfx++, &gGfxPoolSegProjectionMtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, &gGfxPoolSegViewMtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
    gImmp1(gfx++, G_RDPHALF_1, gCameras[gCameraIndexP1].perspNorm);
    *gfxPtr = gfx;
}

/* Start and move the words MISS!, POWER UP!, MAX POWER and POWER DOWN!. MISS! flies to its place in the row
   of misses and POWER DOWN! to the power arrows. The power is lost, and a player with too many misses
   retires, only when the word arrives. */
void Popup_UpdateMissAndPower(void) {
    s32 view;
    s32 j;
    struct RaceRider *race;
    struct SlidePopup *popup;
    s32 endX;
    s32 endY;
    s32 pad[2];

    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            race = &gRaceRiders[gPlayer2Craft];
        }
        if ((race->buoyResult != 0) && ((gSlidePopups[view][0].kind == 0) || (race->outOfMisses == 0))) {
            gPopupColorStep = gPopupColorPhase = 0;
            if ((race->buoyResult == 1) && ((race->powerGained != 0) || (gSlidePopups[view][1].kind == 3))) {
                if (gSlidePopups[view][1].kind == 3) {
                    gSlidePopups[view][1].kind = 0;
                    race->power = 1;
                }
                gSlidePopups[view][2].kind = 2;
                popup = &gSlidePopups[view][2];
                if (gPlayers == 1) {
                    popup->scale = 1.0f;
                } else {
                    popup->scale = 0.7f;
                }
                popup->stepX = popup->scale * 64.0f;
                popup->stepY = popup->scale * 10.0f;
                if (gPlayers == 1) {
                    popup->x = 300.0f;
                    popup->y = 206.0f;
                } else if (view == 0) {
                    popup->x = 300.0f;
                    popup->y = 105.0f;
                } else {
                    popup->x = 300.0f;
                    popup->y = 215.0f;
                }
                if (race->power < 5) {
                    popup->timer = 0xC;
                } else {
                    popup->timer = 0;
                }
            } else if ((race->buoyResult == 2) && (gMaxMisses >= race->totalMisses)) {
                gSlidePopups[view][0].kind = 1;
                if (race->power >= 5) {
                    gSlidePopups[view][2].kind = 0;
                }
                popup = &gSlidePopups[view][0];
                if (gPlayers == 1) {
                    popup->x = 160.0f;
                    popup->y = 77.0f;
                    endX = (gMaxMisses - race->totalMisses) * 14 + 0x3E;
                    endY = 0xD3;
                } else if (view == 0) {
                    popup->x = 160.0f;
                    popup->y = 36.0f;
                    endX = (gMaxMisses - race->totalMisses) * 14 + 0x1E;
                    endY = 0x6E;
                } else {
                    popup->x = 160.0f;
                    popup->y = 146.0f;
                    endX = (gMaxMisses - race->totalMisses) * 14 + 0x1E;
                    endY = 0xDC;
                }
                popup->stepX = (endX - popup->x) / 8;
                popup->stepY = (endY - popup->y) / 8;
                popup->timer = 0x10;
                if ((race->power > 0) && (gSlidePopups[view][1].kind != 3)) {
                    gSlidePopups[view][1].kind = 3;
                    popup = &gSlidePopups[view][1];
                    endX = 0xC6;
                    if (gPlayers == 1) {
                        popup->x = 160.0f;
                        popup->y = 121.0f;
                        endY = 0xD3;
                    } else if (view == 0) {
                        popup->x = 160.0f;
                        popup->y = 78.0f;
                        endY = 0x6E;
                    } else {
                        popup->x = 160.0f;
                        popup->y = 188.0f;
                        endY = 0xDC;
                    }
                    popup->stepX = (endX - popup->x) / 8;
                    popup->stepY = (endY - popup->y) / 8;
                    popup->timer = 0x10;
                    popup->scale = 1.0f;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            popup = &gSlidePopups[view][j];
            if (popup->kind != 0) {
                if (popup->kind == 1) {
                    if (popup->timer < 9) {
                        popup->x += popup->stepX;
                        popup->y += popup->stepY;
                    }
                    popup->scale = (popup->timer + 0.5f) / 8.5f;
                    if (popup->scale > 1.0f) {
                        popup->scale = 1.0f;
                    }
                    popup->timer--;
                    if (popup->timer < 0) {
                        popup->kind = 0;
                        if (race->outOfMisses != 0) {
                            Race_RetireRider(race);
                        }
                    }
                } else if (popup->kind == 3) {
                    if (popup->timer < 9) {
                        popup->x += popup->stepX;
                        popup->y += popup->stepY;
                    }
                    popup->scale = (popup->timer + 0.5f) / 8.5f;
                    if (popup->scale > 1.0f) {
                        popup->scale = 1.0f;
                    }
                    popup->timer--;
                    if (popup->timer < 0) {
                        popup->kind = 0;
                        race->power = 0;
                    }
                } else if (popup->kind == 2) {
                    if (race->power < 5) {
                        popup->timer--;
                        if (popup->timer < 0) {
                            popup->kind = 0;
                        }
                    } else {
                        if (popup->timer < 0xFF) {
                            popup->timer++;
                        }
                        if (popup->timer >= 0x14) {
                            popup->scale -= 0.08f;
                            if (popup->scale < 0.7f) {
                                popup->scale = 0.7f;
                            }
                        }
                    }
                }
            }
        }
    }
}

/* colour the corners of the four words for this frame, then draw the words that are active */
void Popup_DrawMissAndPower(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 view;
    s32 j;
    s32 topR;
    s32 topG;
    s32 topB;
    s32 bottomR;
    s32 bottomG;
    s32 bottomB;
    Vtx *vtx;
    struct RaceRider *race;
    u8 (*topColors)[3];
    u8 (*bottomColors)[3];
    struct SlidePopup *popup;
    f32 share;
    f32 nextShare;
    s32 k;

    gfx = *gfxPtr;
    share = (f32) (2 - gPopupColorPhase) / (f32) 2;
    nextShare = 1.0f - share;
    for (k = 0; k < 4; k++) {
        if (k == 0) {
            topColors = gPopupPowerUpTopColors;
            bottomColors = gPopupPowerUpBottomColors;
            vtx = (Vtx *) (gScratchPool + 0xB1C0);
        } else if (k == 1) {
            vtx = (Vtx *) (gScratchPool + 0xB280);
        } else if (k == 2) {
            topColors = gPopupMissTopColors;
            bottomColors = gPopupMissBottomColors;
            vtx = (Vtx *) (gScratchPool + 0xB200);
        } else {
            vtx = (Vtx *) (gScratchPool + 0xB240);
        }
        if ((k == 0) || (k == 2)) {
            topR = topColors[gPopupColorStep][0] * share;
            topG = topColors[gPopupColorStep][1] * share;
            topB = topColors[gPopupColorStep][2] * share;
            topR += topColors[gPopupColorStep + 1][0] * nextShare;
            topG += topColors[gPopupColorStep + 1][1] * nextShare;
            topB += topColors[gPopupColorStep + 1][2] * nextShare;
            bottomR = bottomColors[gPopupColorStep][0] * share;
            bottomG = bottomColors[gPopupColorStep][1] * share;
            bottomB = bottomColors[gPopupColorStep][2] * share;
            bottomR += bottomColors[gPopupColorStep + 1][0] * nextShare;
            bottomG += bottomColors[gPopupColorStep + 1][1] * nextShare;
            bottomB += bottomColors[gPopupColorStep + 1][2] * nextShare;
        }
        vtx->v.cn[0] = topR;
        vtx->v.cn[1] = topG;
        vtx->v.cn[2] = topB;
        vtx++;
        vtx->v.cn[0] = topR;
        vtx->v.cn[1] = topG;
        vtx->v.cn[2] = topB;
        vtx++;
        vtx->v.cn[0] = bottomR;
        vtx->v.cn[1] = bottomG;
        vtx->v.cn[2] = bottomB;
        vtx++;
        vtx->v.cn[0] = bottomR;
        vtx->v.cn[1] = bottomG;
        vtx->v.cn[2] = bottomB;
    }
    if (gCurrentPauseMenuOption == -1) {
        gPopupColorPhase++;
        if (gPopupColorPhase >= 2) {
            gPopupColorPhase = 0;
            gPopupColorStep++;
            gPopupColorStep &= 3;
        }
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, 0x2205);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetCombine(gfx++, 0x121824, 0xFF33FFFF);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x504240);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gSPMatrix(gfx++, gScratchPoolSeg_4040, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            race = &gRaceRiders[gPlayer2Craft];
        }
        for (j = 0; j < 3; j++) {
            popup = &gSlidePopups[view][j];
            if (popup->kind != 0) {
                Math_MtxTranslate((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, popup->x + gHudSlideLeft, popup->y, 0.0f);
                gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gScratchMtxCount++;
                Math_MtxScale((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, popup->scale, popup->scale, 1.0f);
                gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
                gScratchMtxCount++;
                switch (popup->kind) {
                    case 1:
                        gSPDisplayList(gfx++, segment1_dl_14820);
                        break;
                    case 2:
                        if (race->power >= 5) {
                            gSPDisplayList(gfx++, segment1_dl_14910);
                        } else {
                            gSPDisplayList(gfx++, segment1_dl_14870);
                        }
                        break;
                    case 3:
                        gSPDisplayList(gfx++, segment1_dl_148C0);
                        break;
                }
            }
        }
    }
    *gfxPtr = gfx;
}

/* Count down while a player is off the course and make them retire at 0. The count begins 20 frames late, stops
   while the rider is off the craft, and a sound is played every 20 frames. Craft.unk16D0 does not count on
   Glacier Coast. */
void Hud_UpdateCourseOut(void) {
    s32 view;
    struct Craft *craft;
    s32 raceOver;
    s32 out;
    struct RaceRider *race;
    s32 tooFar;
    s32 voice;
    f32 x;
    f32 z;

    if ((gGameMode == 1) && ((gRaceRiders[gPlayer1Craft].finished != 0) || (gRaceRiders[gPlayer1Craft].retired != 0) || (gRaceRiders[gPlayer2Craft].finished != 0) || (gRaceRiders[gPlayer2Craft].retired != 0))) {
        raceOver = 1;
    } else {
        raceOver = 0;
    }
    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            craft = &gCrafts[gPlayer1Craft];
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            craft = &gCrafts[gPlayer2Craft];
            race = &gRaceRiders[gPlayer2Craft];
        }
        if ((race->retired != 0) || (race->finished != 0)) {
            continue;
        }
        x = craft->posX;
        z = craft->posZ;
        tooFar = (gCourseID != GLACIER_COAST) && (craft->agroundFrames > 0x50);
        out = (Course_IsOutside(x, z) || tooFar) && !raceOver && gBuoyMissesOn;
        if (race->courseOut != 0) {
            if (!out) {
                race->courseOut = 0;
            } else if ((craft->anim != 0x17) && (craft->anim != 7)) {
                if (race->courseOutTimer > 0) {
                    if (race->courseOutTimer <= gCourseOutFrames) {
                        voice = tooFar ? 0x80 : 0;
                        if (race->courseOutTimer == gCourseOutFrames) {
                            Audio_PlayEvent(0xA, race->courseOutTimer / 20 + voice);
                        } else if (race->courseOutTimer % 20 == 0) {
                            Audio_PlayEvent(0xA, race->courseOutTimer / 20 + voice - 1);
                        }
                    }
                    race->courseOutTimer--;
                } else if (race->courseOutTimer == 0) {
                    Race_RetireRider(race);
                }
            }
        } else if (out) {
            race->courseOut = 1;
            race->courseOutTimer = gCourseOutFrames + 0x14;
        }
    }
}

/* "COURSE OUT" and the number that is counted down, one for every 20 frames */
void Hud_DrawCourseOut(Gfx **gfxPtr) {
    s32 view;
    s32 number;
    s32 y;
    s32 font;
    struct Craft *craft;
    struct RaceRider *race;
    s32 topR;
    s32 topG;
    s32 topB;
    s32 bottomR;
    s32 bottomG;
    s32 bottomB;
    Gfx *gfx;

    gfx = *gfxPtr;
    for (view = 0; view < gPlayers; view++) {
        /* the empty test leaves no code, but uses up one temporary register */
        if ((gCourseID != DOLPHIN_PARK) && (gPlayers != 0) && (view == 0)) {}
        if (view == 0) {
            craft = &gCrafts[gPlayer1Craft];
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            craft = &gCrafts[gPlayer2Craft];
            race = &gRaceRiders[gPlayer2Craft];
        }
        if ((race->courseOut != 0) && (race->courseOutTimer <= gCourseOutFrames) && (race->retired == 0) && (race->finished == 0)) {
            if (gPlayers == 1) {
                y = 0x5A;
            } else {
                y = (view == 0) ? 0x32 : 0xA0;
            }
            if ((race->courseOutTimer % 20 != 0) || (craft->anim == 0x17) || (craft->anim == 7)) {
                font = 2;
                topR = 0xFF;
                topG = 0xFF;
                topB = 0;
                bottomR = 0xFF;
                bottomG = 0;
                bottomB = 0;
            } else {
                font = 1;
                topR = 0x80;
                topG = 0xFF;
                topB = 0x80;
                bottomR = 0xFF;
                bottomG = 0xFF;
                bottomB = 0xFF;
            }
            gfx = Font_DrawStringStyled(gfx, 0, (s8 *) "COURSE", 0x44, y, font, topR, topG, topB, topR, topG, topB, bottomR, bottomG, bottomB, bottomR, bottomG, bottomB);
            gfx = Font_DrawStringStyled(gfx, 0, (s8 *) "OUT", 0xA4, y, font, topR, topG, topB, topR, topG, topB, bottomR, bottomG, bottomB, bottomR, bottomG, bottomB);
            number = race->courseOutTimer / 20;
            sprintf(gHudText, "%d", number);
            gfx = Font_DrawStringStyled(gfx, 0, gHudText, 0xDF - (number >= 10) * 5, y, font, topR, topG, topB, topR, topG, topB, bottomR, bottomG, bottomB, bottomR, bottomG, bottomB);
        }
    }
    *gfxPtr = gfx;
}

/* The level of each craft's engine for its sound (main/C6C0): 0 to 36 below the working range, up to 180 at the top,
   with a little random movement. It follows with a delay. Nothing on the screen uses it. */
void Hud_UpdateEngineLevel(void) {
    s32 i;
    f32 turning;
    f32 value;
    f32 low;
    f32 range;
    s32 left;
    s32 step;
    struct Craft *craft;
    struct RaceRider *race;

    for (i = 0; i < gRiders; i++) {
        craft = &gCrafts[i];
        race = &gRaceRiders[i];
        value = craft->maxThrust - craft->standstillThrust;
        low = craft->standstillThrust - value / 5.0f;
        range = value * 6.0f / 5.0f;
        turning = craft->thrust;
        value = turning;
        if (low <= turning) {
            if (range > 0.0f) {
                value = (turning - low) / range;
            }
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            race->engineLevelTarget = value * 180.0f;
            race->engineLevelTarget += Math_RandomS32(3) * 2 - 2;
            if (race->engineLevelTarget > 180) {
                race->engineLevelTarget = 180;
            }
        } else {
            race->engineLevelTarget = turning / low * 36.0f;
        }
        left = ((race->engineLevelTarget - race->engineLevel) >= 0) ? (race->engineLevelTarget - race->engineLevel) : -(race->engineLevelTarget - race->engineLevel);
        step = left / 4;
        if (step < 2) {
            step = 2;
        }
        if (race->engineLevel < race->engineLevelTarget && step > 4) {
            step = 4;
        }
        if (step >= left) {
            race->engineLevel = race->engineLevelTarget;
        } else {
            race->engineLevel += (((race->engineLevelTarget - race->engineLevel) == 0) ? 0 : ((race->engineLevelTarget - race->engineLevel) > 0) ? 1 : -1) * step;
        }
    }
}

/* Draw a time in milliseconds, up to 9:59.999. The meaning of the last two depends on the style:
     0 a lap time, small: mode is the number of the lap; red if it is no slower than gBestLapToBeat
     1 the race time, large: mode is 1 while the clock runs, and last then gives the two final digits
     2 a small time with a sign, 3 a larger one: mode is 1 for plus, 3 for no sign, anything else for minus;
       in style 3 last is the colour, 0 white, 1 pale red, 2 pale green
   Styles 2 and 3 leave out leading zeros. */
void Hud_DrawTime(Gfx **gfxPtr, s32 startX, s32 startY, s32 time, s32 style, s32 mode, s32 last) {
    Gfx *gfx;
    s32 digit;
    s32 x;
    s32 signX;
    s32 min;
    s32 sec;
    s32 ms;
    s32 firstDigit;
    struct RaceRider *race;
    s32 y;
    s32 unused0;
    s32 unused1;
    s32 unused2;

    gfx = *gfxPtr;
    if (time < 0) {
        time = 0;
    }
    if (time >= 600000) {
        time = 599999;
    }
    min = (time / 1000) / 60;
    sec = (time / 1000) % 60;
    ms = time % 1000;
    gHudTimeDigits[0] = min;
    gHudTimeDigits[1] = sec / 10;
    gHudTimeDigits[2] = sec % 10;
    gHudTimeDigits[3] = ms / 100;
    if ((style != 1) || (mode != 1)) {
        gHudTimeDigits[4] = (ms % 100) / 10;
        gHudTimeDigits[5] = ms % 10;
    } else if (time == 0) {
        gHudTimeDigits[4] = gHudTimeDigits[5] = 0;
    } else if (time == 599999) {
        gHudTimeDigits[4] = gHudTimeDigits[5] = 9;
    } else {
        gHudTimeDigits[4] = (last + 5) % 10;
        gHudTimeDigits[5] = last % 10;
    }
    x = startX;
    y = startY;
    if ((style == 2) || (style == 3)) {
        if (time < 10000) {
            firstDigit = 2;
        } else if (min == 0) {
            firstDigit = 1;
        } else {
            firstDigit = 0;
        }
    } else {
        firstDigit = 0;
    }
    if (style == 1) {
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 255);
        for (digit = 0; digit < 6; digit++) {
            gDPLoadTextureBlock(gfx++, font_3_0 + gHudTimeDigits[digit] * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, startY << 2, (x + 12) << 2, (startY + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            x += 13;
            if (digit == 0) {
                x += 6;
            } else if (digit == 2) {
                x += 7;
            }
        }
        gDPLoadTextureBlock(gfx++, font_3_10, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (startX + 12) << 2, startY << 2, (startX + 24) << 2, (startY + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        gDPLoadTextureBlock(gfx++, font_3_11, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (startX + 44) << 2, startY << 2, (startX + 56) << 2, (startY + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    } else if ((style == 0) || (style == 2)) {
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 255);
        if (style == 0) {
            race = &gRaceRiders[gPlayer1Craft];
            if (race->finished != 0) {
                digit = race->lapCount;
            } else {
                digit = race->lapCount - 1;
            }
            gDPPipeSync(gfx++);
            if ((gHudGreenLastLap != 0) && (mode == digit)) {
                gDPSetPrimColor(gfx++, 0, 0, gHudGreenR, gHudGreenG, gHudGreenB, 255);
            } else if (gBestLapToBeat >= time) {
                gDPSetPrimColor(gfx++, 0, 0, gHudRedR, gHudRedG, gHudRedB, 255);
            } else {
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 255);
            }
        } else if (mode != 3) {
            if (mode == 1) {
                gDPLoadTextureBlock(gfx++, font_1_39, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(gfx++, font_1_36, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            }
            if (firstDigit == 0) {
                signX = startX - 8;
            } else if (firstDigit == 1) {
                signX = startX + 4;
            } else {
                signX = startX + 10;
            }
            gB66E0ScisTexRect(gfx++, signX << 2, startY << 2, (signX + 8) << 2, (startY + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        for (digit = 0; digit < 6; digit++) {
            if ((firstDigit == 0) || (digit >= firstDigit)) {
                gDPLoadTextureBlock(gfx++, font_1_0 + (gHudTimeDigits[digit] << 6), G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                y = startY;
                gB66E0ScisTexRect(gfx++, x << 2, y << 2, (x + 8) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 7;
            if ((digit == 0) || (digit == 2)) {
                x += 5;
            }
        }
        if (firstDigit == 0) {
            gDPLoadTextureBlock(gfx++, font_1_37, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0ScisTexRect(gfx++, (startX + 6) << 2, y << 2, (startX + 14) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        gDPLoadTextureBlock(gfx++, font_1_38, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0ScisTexRect(gfx++, (startX + 25) << 2, y << 2, (startX + 33) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        if (style == 0) {
            gDPLoadTextureBlock(gfx++, font_1_21, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0ScisTexRect(gfx++, (startX + 60) << 2, y << 2, (startX + 68) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            gDPLoadTextureBlock(gfx++, font_1_0 + (mode << 6), G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0ScisTexRect(gfx++, (startX + 66) << 2, y << 2, (startX + 74) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
    } else if (style == 3) {
        gDPPipeSync(gfx++);
        if (last == 0) {
            gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 255);
        } else if (last == 1) {
            gDPSetPrimColor(gfx++, 0, 0, gHudPaleRedR, gHudPaleRedG, gHudPaleRedB, 255);
        } else {
            gDPSetPrimColor(gfx++, 0, 0, gHudPaleGreenR, gHudPaleGreenG, gHudPaleGreenB, 255);
        }
        if (mode != 3) {
            if (mode == 1) {
                gDPLoadTextureBlock(gfx++, font_2_45, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(gfx++, font_2_37, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            }
            if (firstDigit == 0) {
                signX = startX - 10;
            } else if (firstDigit == 1) {
                signX = startX + 5;
            } else {
                signX = startX + 16;
            }
            gB66E0TexRect(gfx++, signX << 2, y << 2, (signX + 16) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        for (digit = 0; digit < 6; digit++) {
            if ((firstDigit == 0) || (digit >= firstDigit)) {
                gDPLoadTextureBlock(gfx++, font_2_0 + gHudTimeDigits[digit] * 0xC0, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 11;
            if ((digit == 0) || (digit == 2)) {
                x += 4;
            }
        }
        if (firstDigit == 0) {
            gDPLoadTextureBlock(gfx++, font_2_38, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, (startX + 10) << 2, y << 2, (startX + 26) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        gDPLoadTextureBlock(gfx++, font_2_39, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (startX + 36) << 2, y << 2, (startX + 52) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    }
    *gfxPtr = gfx;
}

/* The fixed parts of the display, one after the other: lap times and race time, the times behind the winner at the
   end, the split time, LAP, RANK, SPEED, MISS, POWER, and in the stunt mode SCORE and the time left; in a time
   attack the best time and the best lap. */
void Hud_DrawPanel(Gfx **gfxPtr) {
    s32 i;
    s32 k;
    s32 j;
    s32 n;
    s32 m;
    s32 x;
    s32 y;
    s32 winnerTime;
    s32 height;
    s32 lineY;
    s32 firstLap;
    struct RaceRider *race;
    s32 x2;
    s32 y2;
    Gfx *gfx;
    s8 *digit;

    gfx = *gfxPtr;
    gSPDisplayList(gfx++, segment1_dl_14708);
    if (((gGameMode == 4) || (gGameMode == 0)) && (gCourseID != DOLPHIN_PARK)) {
        race = &gRaceRiders[gPlayer1Craft];
        if ((race->lapCount >= 2) || (gNoLapLimit != 0)) {
            y = race->lapCount - 1;
            lineY = 0x34;
            if (y >= 10) {
                firstLap = y - 9;
                y = 9;
            } else {
                firstLap = 0;
            }
            if ((race->finished != 0) || (gNoLapLimit != 0)) {
                y++;
            }
            for (j = 0; j < y; j++) {
                Hud_DrawTime(&gfx, gHudSlideLeft + 0x18, lineY, race->lapTime[j], 0, (firstLap + j + 1) % 10, 0);
                lineY += 10;
            }
        }
        if ((race->finished != 0) || (race->retired == 2)) {
            i = 0;
        } else {
            i = 1;
        }
        Hud_DrawTime(&gfx, gHudSlideRight + 0x18, 0x22, race->raceTime, 1, i, race->clockFrame);
    } else if (gGameMode == 1) {
        if (gRaceRiders[gPlayer1Craft].finished != 0) {
            i = 0;
        } else {
            i = 1;
        }
        Hud_DrawTime(&gfx, 0x18, 0xE, gRaceRiders[gPlayer1Craft].raceTime, 1, i, gRaceRiders[gPlayer1Craft].clockFrame);
        if (gRaceRiders[gPlayer2Craft].finished != 0) {
            i = 0;
        } else {
            i = 1;
        }
        Hud_DrawTime(&gfx, 0x18, 0x7C, gRaceRiders[gPlayer2Craft].raceTime, 1, i, gRaceRiders[gPlayer2Craft].clockFrame);
    }
    if ((gGameMode == 4) && (gCourseID != DOLPHIN_PARK) && (gFramesSinceFinish >= 40)) {
        for (k = 0; k < gRiders; k++) {
            if ((gRaceRiders[k].finished != 0) && (gRaceRiders[k].racePosition == 0)) {
                break;
            }
        }
        if (k >= gRiders) {
            k = 0;
        }
        winnerTime = gRaceRiders[k].raceTime;
        for (i = 0; i < gRiders; i++) {
            if (gFramesSinceFinish >= gRaceRiders[i].racePosition * 10 + 40) {
                x = gRiderPlates[0][i].x + 0xB0;
                y = gRiderPlates[0][i].y + 0x3F;
                if (i == gPlayer1Craft) {
                    n = 2;
                } else {
                    n = 1;
                }
                if (i == k) {
                    Hud_DrawTime(&gfx, x + gHudSlideRight, y, gRaceRiders[i].raceTime, 3, 3, n);
                } else if (gRaceRiders[i].finished != 0) {
                    Hud_DrawTime(&gfx, x + gHudSlideRight, y, gRaceRiders[i].raceTime - winnerTime, 3, 1, n);
                }
            }
        }
    }
    if (gGameMode == 1) {
        for (i = 0; i < gPlayers; i++) {
            if (i == 0) {
                y = 0x44;
                race = &gRaceRiders[gPlayer1Craft];
            } else {
                y = 0xB2;
                race = &gRaceRiders[gPlayer2Craft];
            }
            if (race->splitDiffTimer != 0) {
                if (race->splitDiff < 10000) {
                    j = -15;
                } else if (race->splitDiff < 60000) {
                    j = -10;
                } else {
                    j = 0;
                }
                Hud_DrawTime(&gfx, j + 0x80, y, race->splitDiff, 3, race->splitDiffKind, (race->splitDiffKind == 1) ? 1 : 2);
            }
        }
    }
    if ((gGameMode == 4) && (gCourseID != DOLPHIN_PARK)) {
        for (i = 0; i < gRiders; i++) {
            if (i == gPlayer1Craft) {
                continue;
            }
            k = i;
            x = gRiderPlates[0][i].x + 0xBA;
            y = gRiderPlates[0][i].y + 0x3F;
            if (gRaceRiders[k].splitDiffTimer != 0) {
                Hud_DrawTime(&gfx, x, y, gRaceRiders[k].splitDiff, 3, gRaceRiders[k].splitDiffKind, 1);
            }
        }
    }
    if ((gGameMode == 4) || (gGameMode == 0)) {
        race = &gRaceRiders[gPlayer1Craft];
        if (race->splitDiffTimer != 0) {
            if (race->splitDiff < 10000) {
                j = 2;
            } else if (race->splitDiff < 60000) {
                j = 1;
            } else {
                j = 0;
            }
            k = 0x8C;
            lineY = 0x7A;
            y = 0x78;
            if (j == 1) {
                k = 0x85;
            } else if (j == 2) {
                k = 0x7F;
            }
            if ((gGameMode == 0) && (race->splitDiffKind == 1)) {
                m = 1;
            } else {
                m = 2;
            }
            Hud_DrawTime(&gfx, k, 0x7E, race->splitDiff, 3, race->splitDiffKind, m);
            gDPPipeSync(gfx++);
            gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
            x = k - 0x28;
            y += 2;
            if (j == 1) {
                x += 0xF;
            } else if (j == 2) {
                x += 0x1A;
            }
            if (gGameMode == 4) {
                y = lineY;
                if (lineY) {
                }
                gDPLoadTextureBlock(gfx++, hud_plate_rider, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 32) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                x += 9;
                y += 2;
                gDPLoadTextureBlock(gfx++, gHudRiderFaces[gCrafts[race->splitRival].riderId], G_IM_FMT_RGBA, G_IM_SIZ_16b, 20, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x500, 0x500);
            } else {
                x -= 6;
                gDPLoadTextureBlock(gfx++, hud_plate_best_time, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, lineY << 2, (x + 32) << 2, (lineY + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                if (y) {
                }
                y += 20;
            }
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    if (((gGameMode == 4) || (gGameMode == 0)) && (gCourseID != DOLPHIN_PARK)) {
        gDPLoadTextureBlock(gfx++, hud_time, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (gHudSlideRight + 0x38) << 2, 0x15 << 2, (gHudSlideRight + 0x58) << 2, 0x21 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    }
    if ((gGameMode != 11) && (gCourseID != DOLPHIN_PARK)) {
        if (gPlayers == 1) {
            y = 0x15;
            if (gGameMode == 4) {
                x = gHudSlideRight + 0xBC;
            } else {
                x = 0x84;
            }
        } else {
            x = 0xCA;
            y = 0xD;
            x2 = 0xCA;
            y2 = 0x7B;
        }
        gDPLoadTextureBlock(gfx++, hud_lap, G_IM_FMT_RGBA, G_IM_SIZ_32b, 24, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, x << 2, y << 2, (x + 24) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        if (gPlayers == 2) {
            gB66E0TexRect(gfx++, x2 << 2, y2 << 2, (x2 + 24) << 2, (y2 + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        for (i = 0; i < gPlayers; i++) {
            if (gPlayers == 1) {
                if (gGameMode == 4) {
                    x = gHudSlideRight + 0xC0;
                } else {
                    x = 0x88;
                }
                y = 0x22;
                k = gRaceRiders[gPlayer1Craft].lapCount;
            } else if (i == 0) {
                x = 0xD0;
                y = 0x19;
                k = gRaceRiders[gPlayer1Craft].lapCount;
            } else {
                x = 0xD0;
                y = 0x87;
                k = gRaceRiders[gPlayer2Craft].lapCount;
            }
            if (gLapCount < k) {
                k = gLapCount;
            }
            if (gPlayers == 1) {
                gDPLoadTextureBlock(gfx++, font_5_0 + (k % 10) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            } else {
                gDPLoadTextureBlock(gfx++, font_3_0 + (k % 10) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
        }
    }
    if ((gGameMode == 4) && (gCourseID != DOLPHIN_PARK)) {
        gDPLoadTextureBlock(gfx++, hud_rank, G_IM_FMT_RGBA, G_IM_SIZ_32b, 36, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (gHudSlideRight + 0x84) << 2, 0x15 << 2, (gHudSlideRight + 0xA8) << 2, 0x21 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        x += 36;
        y += 13;
        gDPLoadTextureBlock(gfx++, font_5_0 + (gRaceRiders[gPlayer1Craft].racePosition + 1) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        x = gHudSlideRight + 0x88;
        y = 0x22;
        if (gHudRankChange == 0) {
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        } else {
            height = x + y;
            m = gHudRankGrowth * 3;
            n = m * 2 + 16;
            height = m * 2 + 20;
            gDPPipeSync(gfx++);
            gDPSetTextureFilter(gfx++, G_TF_BILERP);
            gB66E0TexRect(gfx++, (x + 16 - n) << 2, y << 2, (x + 16) << 2, (y + height) << 2, G_TX_RENDERTILE, 0, 0, 0x4000 / n, 0x5000 / height);
            gDPPipeSync(gfx++);
            gDPSetTextureFilter(gfx++, G_TF_POINT);
        }
        gDPPipeSync(gfx++);
        gDPSetCombineLERP(gfx++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0);
        if (gPlaceNeeded < gRaceRiders[gPlayer1Craft].racePosition) {
            gDPSetEnvColor(gfx++, gHudRedR, gHudRedG, gHudRedB, 255);
        } else {
            gDPSetEnvColor(gfx++, 255, 255, 255, 255);
        }
        gDPLoadTextureBlock(gfx++, hud_1033C60, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 10, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (gHudSlideRight + 0x9B) << 2, 0x20 << 2, (gHudSlideRight + 0xA3) << 2, 0x2A << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        if (gPlaceNeeded < 4) {
            j = gPlaceNeeded + 1;
        } else {
            j = 0x25;
        }
        gDPLoadTextureBlock(gfx++, font_2_0 + j * 0xC0, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, (gHudSlideRight + 0x9A) << 2, 0x2A << 2, (gHudSlideRight + 0xAA) << 2, 0x36 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        gDPPipeSync(gfx++);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    }
    gDPLoadTextureBlock(gfx++, hud_speed, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    if (gGameMode == 11) {
        gB66E0TexRect(gfx++, 0xEC << 2, 0x16 << 2, 0x10C << 2, 0x22 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    } else if (gPlayers == 1) {
        if (gCourseID == DOLPHIN_PARK) {
            j = 0xD9;
        } else if (gGameMode == 0) {
            j = 0x97;
        } else {
            j = 0xD9;
        }
        gB66E0TexRect(gfx++, (j + gHudSlideRight + 0x18) << 2, 0x15 << 2, (j + gHudSlideRight + 0x38) << 2, 0x21 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    } else {
        gB66E0TexRect(gfx++, 0xF2 << 2, 0xD << 2, 0x112 << 2, 0x19 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        gB66E0TexRect(gfx++, 0xF2 << 2, 0x7B << 2, 0x112 << 2, 0x87 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    }
    for (i = 0; i < gPlayers; i++) {
        if (gPlayers == 1) {
            x = gHudSlideRight + 0xE1;
            y = 0x22;
            k = gCrafts[gPlayer1Craft].frameSpeed;
        } else if (i == 0) {
            x = 0xEC;
            y = 0x19;
            k = gCrafts[gPlayer1Craft].frameSpeed;
        } else {
            x = 0xEC;
            y = 0x87;
            k = gCrafts[gPlayer2Craft].frameSpeed;
        }
        if (gCourseID == DOLPHIN_PARK) {
            x = 0xE1;
        } else if (gGameMode == 0) {
            x = 0x9F;
        }
        k = k * 1.8f;
        if (k >= 1000) {
            k = 999;
        }
        if (gGameMode == 11) {
            x = 0xE4;
            y = 0x26;
            if (k >= 100) {
                gDPLoadTextureBlock(gfx++, stunt_802C3E8_0 + (k / 100) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 14;
            if (k >= 10) {
                gDPLoadTextureBlock(gfx++, stunt_802C3E8_0 + ((k % 100) / 10) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 14;
            gDPLoadTextureBlock(gfx++, stunt_802C3E8_0 + (k % 10) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        } else if (gPlayers == 1) {
            if (k >= 100) {
                gDPLoadTextureBlock(gfx++, font_5_0 + (k / 100) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 16;
            if (k >= 10) {
                gDPLoadTextureBlock(gfx++, font_5_0 + ((k % 100) / 10) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 16;
            gDPLoadTextureBlock(gfx++, font_5_0 + (k % 10) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        } else {
            if (k >= 100) {
                gDPLoadTextureBlock(gfx++, font_3_0 + (k / 100) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 13;
            if (k >= 10) {
                gDPLoadTextureBlock(gfx++, font_3_0 + ((k % 100) / 10) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 13;
            gDPLoadTextureBlock(gfx++, font_3_0 + (k % 10) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
    }
    gDPLoadTextureBlock(gfx++, hud_kmh, G_IM_FMT_RGBA, G_IM_SIZ_32b, 24, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    if (gGameMode == 11) {
        gB66E0TexRect(gfx++, 0x10E << 2, 0x2B << 2, 0x126 << 2, 0x37 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    } else if (gPlayers == 1) {
        if (gCourseID == DOLPHIN_PARK) {
            j = 0xD9;
        } else if (gGameMode == 0) {
            j = 0x97;
        } else {
            j = 0xD9;
        }
        gB66E0TexRect(gfx++, (j + gHudSlideRight + 0x39) << 2, 0x2A << 2, (j + gHudSlideRight + 0x51) << 2, 0x36 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    } else {
        gB66E0TexRect(gfx++, 0x114 << 2, 0x1E << 2, 0x12C << 2, 0x2A << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        gB66E0TexRect(gfx++, 0x114 << 2, 0x8C << 2, 0x12C << 2, 0x98 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
    }
    if ((gGameMode != 11) && (gCourseID != DOLPHIN_PARK)) {
        if (gPlayers == 1) {
            x = gHudSlideLeft + 0x18;
            y = 0xCD;
            gDPLoadTextureBlock(gfx++, hud_miss, G_IM_FMT_RGBA, G_IM_SIZ_32b, 24, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0ScisTexRect(gfx++, x << 2, y << 2, (x + 24) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        gDPLoadTextureBlock(gfx++, hud_buoy, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        n = gMaxMisses;
        if (n >= 29) {
            n = 28;
        }
        for (i = 0; i < gPlayers; i++) {
            if (gPlayers == 1) {
                x = gHudSlideLeft + 0x38;
                y = 0xCD;
            } else {
                x = 0x18;
                if (i == 0) {
                    y = 0x68;
                } else {
                    y = 0xD6;
                }
            }
            for (j = 0; j < n; j++) {
                gB66E0ScisTexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                x += 14;
            }
        }
        gDPLoadTextureBlock(gfx++, hud_buoy_missed, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (i = 0; i < gPlayers; i++) {
            if (gPlayers == 1) {
                x = gHudSlideLeft + 0x38;
                y = 0xCD;
                k = gRaceRiders[gPlayer1Craft].totalMisses;
            } else if (i == 0) {
                x = 0x18;
                y = 0x68;
                k = gRaceRiders[gPlayer1Craft].totalMisses;
            } else {
                x = 0x18;
                y = 0xD6;
                k = gRaceRiders[gPlayer2Craft].totalMisses;
            }
            if (gSlidePopups[i][0].kind == 1) {
                k--;
            }
            m = n - k;
            if (m < 0) {
                m = 0;
            }
            x += m * 14;
            for (j = m; j < n; j++) {
                gB66E0ScisTexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                x += 14;
            }
        }
    }
    if ((gCourseID != DOLPHIN_PARK) && (gGameMode != 11)) {
        if (gPlayers == 1) {
            x = gHudSlideLeft + 0x94;
            y = 0xCD;
            gDPLoadTextureBlock(gfx++, hud_power, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0ScisTexRect(gfx++, x << 2, y << 2, (x + 32) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
        for (i = 0; i < gPlayers; i++) {
            if (gPlayers == 1) {
                x = gHudSlideLeft + 0xBC;
                y = 0xCF;
                k = gRaceRiders[gPlayer1Craft].shownPower;
            } else if (i == 0) {
                x = 0xBC;
                y = 0x6A;
                k = gRaceRiders[gPlayer1Craft].shownPower;
            } else {
                x = 0xBC;
                y = 0xD8;
                k = gRaceRiders[gPlayer2Craft].shownPower;
            }
            for (m = 0; m < 5; m++) {
                j = m + 1;
                if (k == j) {
                    j = gUnpausedFrames % 6;
                    if (j >= 4) {
                        j = 6 - j;
                    }
                } else if (m < k) {
                    j = 3;
                } else {
                    j = 0;
                }
                j += m * 4;
                gDPLoadTextureBlock(gfx++, hud_power_arrow_0 + j * 0xA0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 20, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0ScisTexRect(gfx++, x << 2, y << 2, (x + 20) << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                x += 22;
            }
        }
    }
    if (gGameMode == 11) {
        gDPLoadTextureBlock(gfx++, stunt_score, G_IM_FMT_RGBA, G_IM_SIZ_32b, 36, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, 0x2D << 2, 0x16 << 2, 0x51 << 2, 0x22 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        x = 0x1C;
        y = 0x26;
        k = gStuntScore;
        if (k >= 100000) {
            k = 99999;
        }
        for (digit = &gHudText[4]; digit > gHudText - 1; digit--) {
            *digit = k % 10;
            k /= 10;
        }
        for (i = 0; i < 5; i++) {
            gDPLoadTextureBlock(gfx++, stunt_digit_small_0 + gHudText[i] * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 12) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            x += 14;
        }
    }
    if (gGameMode == 11) {
        gDPLoadTextureBlock(gfx++, hud_time, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, 0x8D << 2, 0x16 << 2, 0xAD << 2, 0x22 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        k = gRaceRiders[gPlayer1Craft].timeLeft;
        j = k / 1000;
        n = k % 1000;
        gDPLoadTextureBlock(gfx++, font_3_0 + (n / 100) * 0xC0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, 0xAA << 2, 0x26 << 2, 0xB6 << 2, 0x36 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        gDPLoadTextureBlock(gfx++, font_3_11, G_IM_FMT_RGBA, G_IM_SIZ_32b, 12, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gB66E0TexRect(gfx++, 0xA2 << 2, 0x23 << 2, 0xAE << 2, 0x33 << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        x = 0x84;
        y = 0x26;
        if ((j >= 6) || (gRaceRiders[gPlayer1Craft].finished != 0) || (gRaceRiders[gPlayer1Craft].retired != 0)) {
            if (j >= 10) {
                gDPLoadTextureBlock(gfx++, stunt_digit_large_0 + (j / 10) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            x += 16;
            gDPLoadTextureBlock(gfx++, stunt_digit_large_0 + (j % 10) * 0x140, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 20) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        } else {
            m = n - 700;
            if (m < 0) {
                m = 0;
            }
            m = (m * 16) / 300;
            n = 32 - m * 2;
            height = 40 - m * 2;
            if ((n > 0) && (height > 0)) {
                gDPPipeSync(gfx++);
                gDPSetTextureFilter(gfx++, G_TF_BILERP);
                gDPSetCombineLERP(gfx++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0);
                gDPSetEnvColor(gfx++, gHudRedR, gHudRedG, gHudRedB, 255);
                gDPLoadTextureBlock(gfx++, stunt_802A5E0_0 + j * 0x500, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 40, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, (x + m) << 2, (y + m) << 2, (x + 32 - m) << 2, (y + 40 - m) << 2, G_TX_RENDERTILE, 0, 0, 0x8000 / n, 0xA000 / height);
            }
        }
    }
    if ((gGameMode == 0) && (gCourseID != DOLPHIN_PARK)) {
        y = 0x16;
        gfx = Font_DrawStringStyled(gfx, 1, "BEST TIME", 0xEE, y, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        y += 9;
        gfx = Font_DrawTimeStyled(gfx, 1, gShownBestTime, 0xEE, y, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (gReverseCourses == 0) {
            y += 11;
            gfx = Font_DrawStringStyled(gfx, 1, "BEST LAP", 0xEE, y, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            y += 9;
            gfx = Font_DrawTimeStyled(gfx, 1, gShownBestLap, 0xEE, y, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    *gfxPtr = gfx;
}

/* Move the plates of the riders to their places in the race. A plate that goes down swings out to the right. The
   face sinks on its plate while the rider is off the craft (Craft.unk15C0). The plate of the rider right behind
   the player hops if that rider is closer than 512, and faster below 256. At the end the rank grows and shrinks
   after a change. */
void Hud_UpdateRiderPlates(void) {
    s32 view;
    s32 j;
    struct RiderPlate *plate;
    s32 left;
    s32 size;
    s32 temp;
    f32 dx;
    f32 dz;
    f32 dist;

    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            gRiderPlates[view][j].targetY = gRaceRiders[j].racePosition * 0x18;
        }
        for (j = 0; j < gRiders; j++) {
            if (gPlayers == 1) {
                if (gRaceRiders[j].racePosition > gRaceRiders[gPlayer1Craft].racePosition) {
                    gRiderPlates[view][j].targetY += 4;
                }
            } else if (view == 0) {
                if (gRaceRiders[j].racePosition > gRaceRiders[gPlayer1Craft].racePosition) {
                    gRiderPlates[view][j].targetY += 4;
                }
            } else {
                if (gRaceRiders[j].racePosition > gRaceRiders[gPlayer2Craft].racePosition) {
                    gRiderPlates[view][j].targetY += 4;
                }
            }
        }
        for (j = 0; j < gRiders; j++) {
            plate = &gRiderPlates[view][j];
            if (plate->y != plate->targetY) {
                left = plate->targetY - plate->y;
                size = (left >= 0) ? left : -left;
                if (size < 5) {
                    plate->y = plate->targetY;
                    plate->targetX = 0;
                } else {
                    plate->y += ((left == 0) ? 0 : (left > 0) ? 1 : -1) * 4;
                    if (left < 0) {
                        plate->targetX = 0;
                    } else if (size < 0x10) {
                        plate->targetX = size / 2;
                    } else {
                        plate->targetX = 8;
                    }
                }
            } else {
                plate->targetX = 0;
            }
            if (plate->x != plate->targetX) {
                left = plate->targetX - plate->x;
                size = (left >= 0) ? left : -left;
                if (size < 3) {
                    plate->x = plate->targetX;
                } else {
                    plate->x += ((left == 0) ? 0 : (left > 0) ? 1 : -1) * 2;
                }
            }
        }
    }
    for (j = 0; j < gRiders; j++) {
        temp = gCrafts[j].riderOff;
        if (temp == 2) {
            gHudFaceTarget[j] = -0xF;
        } else if (temp == 1) {
            gHudFaceTarget[j] = -5;
        } else {
            gHudFaceSpeed[j] = 1;
            gHudFaceTarget[j] = 0;
        }
        if (gHudFaceOffset[j] != gHudFaceTarget[j]) {
            left = gHudFaceTarget[j] - gHudFaceOffset[j];
            temp = (left >= 0) ? left : -left;
            gHudFaceSpeed[j]++;
            if (left > 0) {
                gHudFaceOffset[j]++;
            } else if (gHudFaceSpeed[j] >= temp) {
                gHudFaceOffset[j] = gHudFaceTarget[j];
            } else {
                gHudFaceOffset[j] -= gHudFaceSpeed[j];
            }
            if (gHudFaceOffset[j] == gHudFaceTarget[j]) {
                gHudFaceSpeed[j] = 1;
            }
        }
    }
    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            if ((gRiderPlates[view][j].x == gRiderPlates[view][j].targetX) && (gRiderPlates[view][j].y == gRiderPlates[view][j].targetY) &&
                (gRaceSettled == 0) && (gRaceRiders[j].finished == 0) &&
                (((view == 0) && (gRaceRiders[j].progressLap == gRaceRiders[gPlayer1Craft].progressLap) && (gRaceRiders[j].racePosition == gRaceRiders[gPlayer1Craft].racePosition + 1)) ||
                 ((view == 1) && (gRaceRiders[j].progressLap == gRaceRiders[gPlayer2Craft].progressLap) && (gRaceRiders[j].racePosition == gRaceRiders[gPlayer2Craft].racePosition + 1)))) {
                if (view == 0) {
                    temp = gPlayer1Craft;
                } else {
                    temp = gPlayer2Craft;
                }
                if ((gRaceRiders[j].nearestBuoy == gRaceRiders[temp].nearestBuoy) && (gStartPhase == 3)) {
                    dx = gCrafts[temp].posX - gCrafts[j].posX;
                    dz = gCrafts[temp].posZ - gCrafts[j].posZ;
                    dist = sqrtf(dx * dx + dz * dz);
                    if (dist < 512.0f) {
                        temp = gRiderPlates[view][j].hopStep;
                        if (dist < 256.0f) {
                            temp += 2;
                        } else {
                            temp += 1;
                        }
                        gRiderPlates[view][j].hopStep = temp & 7;
                    }
                }
            }
            if (gRiderPlates[view][j].hopStep != 0) {
                gRiderPlates[view][j].hopStep++;
                if (gRiderPlates[view][j].hopStep >= 8) {
                    gRiderPlates[view][j].hopStep = 0;
                }
            }
        }
    }
    if (gHudRankChange == 1) {
        gHudRankChange = 2;
        gHudRankGrowthTarget = 4;
    }
    if (gHudRankGrowth != gHudRankGrowthTarget) {
        temp = gHudRankGrowthTarget - gHudRankGrowth;
        gHudRankGrowth += (temp == 0) ? 0 : (temp > 0) ? 1 : -1;
    }
    if (gHudRankGrowth == gHudRankGrowthTarget) {
        if (gHudRankGrowth > 0) {
            gHudRankChange = 3;
            gHudRankGrowthTarget = 0;
        } else {
            gHudRankChange = 0;
            gHudRankGrowthTarget = 0;
        }
    }
}

/* the plates at the right edge: face and place; green for the player, chequered for a rider who has finished */
void Hud_DrawRiderPlates(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 j;
    s32 player;
    s32 view;
    s32 x;
    s32 y;
    s32 leftX;
    s32 topY;
    s32 own;
    s32 offset;
    s32 digitY;
    struct RaceRider *race;
    struct RiderPlate *plate;
    u8 *tex;
    f32 hop;

    gfx = *gfxPtr;
    if (gPlayers == 1) {
        gSPDisplayList(gfx++, segment1_dl_14760);
    } else {
        gSPDisplayList(gfx++, segment1_dl_14790);
    }
    for (view = 0; view < gPlayers; view++) {
        if (gPlayers == 1) {
            leftX = gHudSlideRight + 0x106;
            topY = 0x3C;
        } else {
            leftX = 0x108;
            if (view == 0) {
                topY = 0x2B;
            } else {
                topY = 0x99;
            }
        }
        for (j = 0; j < gRiders; j++) {
            if (view == 0) {
                player = gRiders - j - 1;
            } else {
                player = j;
            }
            plate = &gRiderPlates[view][player];
            x = plate->x + leftX;
            y = plate->y + topY;
            hop = gHudPlateHop[plate->hopStep & 7] * 4.0f;
            y -= hop;
            if (((view == 0) && (player == gPlayer1Craft)) || ((view == 1) && (player == gPlayer2Craft))) {
                own = 1;
            } else {
                own = 0;
            }
            gDPPipeSync(gfx++);
            gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
            gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x553048);
            if (own) {
                race = &gRaceRiders[player];
                if (race->finished == 0) {
                    tex = hud_plate_player;
                } else {
                    tex = hud_plate_player_chequered;
                }
                gDPLoadTextureBlock(gfx++, tex, G_IM_FMT_RGBA, G_IM_SIZ_16b, 36, 24, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, (x - 7) << 2, y << 2, (x + 0x1D) << 2, (y + 0x18) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            } else {
                race = &gRaceRiders[player];
                if (race->finished == 0) {
                    tex = hud_plate_rider;
                } else {
                    tex = hud_plate_rider_chequered;
                }
                gDPLoadTextureBlock(gfx++, tex, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 0x20) << 2, (y + 0x14) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            }
            if (((player == gPlayer1Craft) && (gAlternateSuit[0] != 0)) || ((gPlayers == 2) && (player == gPlayer2Craft) && (gAlternateSuit[1] != 0))) {
                offset = 4;
            } else {
                offset = 0;
            }
            gDPLoadTextureBlock(gfx++, gHudRiderFaces[gCrafts[player].riderId + offset], G_IM_FMT_RGBA, G_IM_SIZ_16b, 20, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            if (own) {
                gB66E0TexRect(gfx++, (x + 5) << 2, (y + 2) << 2, (x + 0x19) << 2, (y + 0x16) << 2, G_TX_RENDERTILE, 0, gHudFaceOffset[player] << 5, 0x400, 0x400);
            } else {
                gB66E0TexRect(gfx++, (x + 9) << 2, (y + 2) << 2, (x + 0x19) << 2, (y + 0x12) << 2, G_TX_RENDERTILE, 0, gHudFaceOffset[player] << 5, 0x500, 0x500);
            }
            gDPPipeSync(gfx++);
            gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x504240);
            gDPSetCombine(gfx++, 0x12FE25, 0xFFFFF3F9);
            if (own) {
                gDPSetEnvColor(gfx++, gHudGreenR, gHudGreenG, gHudGreenB, 255);
                offset = x - 4;
                digitY = y + 4;
            } else {
                gDPSetEnvColor(gfx++, 255, 255, 255, 255);
                offset = x + 2;
                digitY = y + 2;
            }
            gDPLoadTextureBlock(gfx++, (race->racePosition << 6) + 0x40 + font_1_0, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, offset << 2, digitY << 2, (offset + 8) << 2, (digitY + 8) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
        }
    }
    *gfxPtr = gfx;
}

/* Find where to mark the riders placed behind the player: those closer to the camera than 1024 and not more than
   135 degrees from the line behind it. A marker beyond the edge of the picture turns and swings up. */
void Hud_UpdateRivalMarkers(void) {
    struct Camera *camera;
    s32 view;
    s32 j;
    s32 player;
    f32 dist;
    f32 eyeX;
    f32 eyeZ;
    f32 dirX;
    f32 dirZ;
    f32 dx;
    f32 dz;
    f32 dot;
    f32 depth;
    f32 side;
    f32 halfWidth;
    f32 screenX;
    f32 clampedX;
    f32 turn;
    f32 sign;
    f32 angle;
    f32 x;
    f32 y;
    s32 sinIndex;

    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            player = gPlayer1Craft;
            camera = &gCameras[gCameraIndexP1];
        } else {
            player = gPlayer2Craft;
            camera = &gCameras[gCameraIndexP2];
        }
        eyeX = camera->eyeX;
        eyeZ = camera->eyeZ;
        dirX = -camera->levelForwardX;
        dirZ = -camera->levelForwardZ;
        dx = camera->atX - eyeX;
        dz = camera->atZ - eyeZ;
        sqrtf(dx * dx + dz * dz);
        for (j = 0; j < gRiders; j++) {
            gRivalMarkers[view][j].active = 0;
            if (j == player || gRaceRiders[j].racePosition < gRaceRiders[player].racePosition) {
                continue;
            }
            dx = gCrafts[j].posX - eyeX;
            dz = gCrafts[j].posZ - eyeZ;
            side = dx * dirZ + dz * -dirX;
            side = dx * dirZ + dz * -dirX;
            side = dx * dirZ + dz * -dirX;
            side = dx * dirZ + dz * -dirX;
            dot = dx * dirX + dz * dirZ;
            depth = dot;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist > 0.f) {
                dx /= dist;
                dz /= dist;
                dot = dx * dirX + dz * dirZ;
            }
            angle = Math_Acos(dot);
            if (dist > 1024.0f || angle > 135.0f) {
                continue;
            }
            turn = depth;
            if (depth < 0.f) {
                turn = 0.f;
            }
            halfWidth = turn / 1024.0f * 1024.0f + 60.0f;
            screenX = side / halfWidth;
            clampedX = screenX;
            if (screenX > 1.0f) {
                turn = Math_Atan2(screenX - 1.0f, depth / halfWidth);
                clampedX = 1.0f;
            } else if (screenX < -1.0f) {
                turn = Math_Atan2(screenX + 1.0f, depth / halfWidth);
                clampedX = -1.0f;
            } else {
                turn = 0;
            }
            if (turn > 180.0f) {
                turn -= 360.0f;
            }
            angle = turn >= 0 ? turn : -turn;
            sign = (turn == 0) ? 0 : (turn > 0) ? 1 : -1;
            if (angle > 0.f) {
                angle *= 2.0f / 3.0f;
                if (angle > 90.0f) {
                    angle = 90.0f;
                }
                sinIndex = angle / 360.0f * 4096.0f;
                x = gSinTable[sinIndex & 0xFFF] * sign * 32.0f;
                y = -(1.0f - gSinTable[(sinIndex + 0x400) & 0xFFF]) * 24.0f;
            } else {
                x = y = 0.f;
            }
            gRivalMarkers[view][j].active = 1;
            gRivalMarkers[view][j].angle = sign * angle;
            gRivalMarkers[view][j].x = clampedX * 94.0f + x;
            gRivalMarkers[view][j].y = y;
        }
    }
}

/* a filled square, the pointer and the face of the rider, for each marker */
void Hud_DrawRivalMarkers(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 view;
    s32 j;
    s32 x;
    s32 y;
    s32 altColors;
    struct RivalMarker *marker;
    struct Craft *craft;

    gfx = *gfxPtr;
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_SHADE);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFE793C);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x5F505240);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetFillColor(gfx++, 0xFFFFFFFF);
    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            marker = &gRivalMarkers[view][j];
            if (marker->active == 0) {
                continue;
            }
            if (gPlayers == 1) {
                x = marker->x + 160.0f;
                y = marker->y + 190.0f;
            } else if (view == 0) {
                x = marker->x + 160.0f;
                y = marker->y + 96.0f;
            } else {
                x = marker->x + 160.0f;
                y = marker->y + 206.0f;
            }
            gDPFillRectangle(gfx++, x - 10, y - 10, x + 10, y + 10);
        }
    }
    gSPDisplayList(gfx++, segment1_dl_147C8);
    gDPSetEnvColor(gfx++, gHudRedR, gHudRedG, gHudRedB, 255);
    gDPLoadTextureBlock(gfx++, marker_pointer, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 24, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPMatrix(gfx++, gScratchPoolSeg_4040, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            marker = &gRivalMarkers[view][j];
            if (marker->active == 0) {
                continue;
            }
            if (gPlayers == 1) {
                x = marker->x + 160.0f;
                y = marker->y + 190.0f;
            } else if (view == 0) {
                x = marker->x + 160.0f;
                y = marker->y + 96.0f;
            } else {
                x = marker->x + 160.0f;
                y = marker->y + 206.0f;
            }
            Math_MtxTranslate((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, x, y, 0.0f);
            gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH); gScratchMtxCount++;
            Math_MtxRotateAxis((struct S_B66E0_Mtx *) (gScratchPool + 0x4140) + gScratchMtxCount, -marker->angle, 0.0f, 0.0f, 1.0f);
            gSPMatrix(gfx++, gScratchPoolSeg + (gScratchMtxCount << 6) + 0x4140, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
            gScratchMtxCount++;
            gSPDisplayList(gfx++, segment1_dl_149F8);
        }
    }
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x552048);
    for (view = 0; view < gPlayers; view++) {
        for (j = 0; j < gRiders; j++) {
            marker = &gRivalMarkers[view][j];
            if (marker->active == 0) {
                continue;
            }
            craft = &gCrafts[j];
            altColors = 0; if (gPlayers == 1) {
                x = marker->x + 160.0f;
                y = marker->y + 190.0f;
            } else if (view == 0) {
                x = marker->x + 160.0f;
                y = marker->y + 96.0f;
            } else {
                x = marker->x + 160.0f;
                y = marker->y + 206.0f;
            }
            if ((gPlayers == 2) && (((j == gPlayer1Craft) && (gAlternateSuit[0] != 0)) || ((j == gPlayer2Craft) && (gAlternateSuit[1] != 0)))) {
                altColors = 4;
            }
            gDPLoadTextureBlock(gfx++, *(&gHudRiderFaces[craft->riderId] + altColors), G_IM_FMT_RGBA, G_IM_SIZ_16b, 20, 20, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            x -= 5;
            y -= 5;
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + 10) << 2, (y + 10) << 2, G_TX_RENDERTILE, 0, 0, 0x800, 0x800);
        }
    }
    *gfxPtr = gfx;
}

/* all points of the straight line between two points, in whole numbers; no code calls it */
void Hud_ListLinePoints(s32 x0, s32 y0, s32 x1, s32 y1, s32 *countOut, s32 *xs, s32 *ys) {
    s32 dx;
    s32 dy;
    s32 stepX;
    s32 stepY;
    s32 err;
    s32 x;
    s32 y;
    s32 count;

    dx = x1 - x0;
    dy = y1 - y0;
    stepX = (dx == 0) ? 0 : (dx > 0) ? 1 : -1;
    stepY = (dy == 0) ? 0 : (dy > 0) ? 1 : -1;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    x = x0;
    y = y0;
    err = 0;
    xs[0] = x0;
    ys[0] = y0;
    count = 1;
    if (dx >= dy) {
        while (x != x1) {
            err += dy;
            x += stepX;
            if (err * 2 >= dx) {
                err -= dx;
                y += stepY;
            }
            xs[count] = x;
            ys[count] = y;
            count++;
        }
    } else {
        while (y != y1) {
            err += dx;
            y += stepY;
            if (err * 2 >= dy) {
                err -= dy;
                x += stepX;
            }
            xs[count] = x;
            ys[count] = y;
            count++;
        }
    }
    *countOut = count;
}

void func_801FAEA8(void) {
}

void func_801FAEB0(s32 arg0) {

}

/* "LAP" and its number, or "FINAL LAP", for 40 frames after a lap */
void Hud_DrawLapMessage(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 view;
    struct RaceRider *race;
    s32 x;
    s32 y;
    s32 secondX;
    s32 topR;
    s32 topG;
    s32 topB;
    s32 bottomR;
    s32 bottomG;
    s32 bottomB;
    f32 scale;
    f32 share;
    f32 nextShare;
    s32 step;
    s32 next;

    gfx = *gfxPtr;
    for (view = 0; view < gPlayers; view++) {
        if (view == 0) {
            race = &gRaceRiders[gPlayer1Craft];
        } else {
            race = &gRaceRiders[gPlayer2Craft];
        }
        if (race->lapMessagePending != 0) {
            race->lapMessagePending = 0;
            gLapMessageTimer[view] = 0x28;
            gLapMessageColorPhase[view] = 0;
            gLapMessageColorStep[view] = 0;
        }
        if (gLapMessageTimer[view] > 0) {
            gLapMessageTimer[view]--;
            share = (3 - gLapMessageColorPhase[view]) / 3.0f;
            nextShare = 1.0f - share;
            step = gLapMessageColorStep[view];
            next = step + 1;
            topR = gPopupPowerUpTopColors[step][0] * share + gPopupPowerUpTopColors[next][0] * nextShare;
            topG = gPopupPowerUpTopColors[step][1] * share + gPopupPowerUpTopColors[next][1] * nextShare;
            topB = gPopupPowerUpTopColors[step][2] * share + gPopupPowerUpTopColors[next][2] * nextShare;
            bottomR = gPopupPowerUpBottomColors[step][0] * share + gPopupPowerUpBottomColors[next][0] * nextShare;
            bottomG = gPopupPowerUpBottomColors[step][1] * share + gPopupPowerUpBottomColors[next][1] * nextShare;
            bottomB = gPopupPowerUpBottomColors[step][2] * share + gPopupPowerUpBottomColors[next][2] * nextShare;
            gLapMessageColorPhase[view]++;
            if (gLapMessageColorPhase[view] >= 3) {
                gLapMessageColorPhase[view] = 0;
                gLapMessageColorStep[view]++;
                gLapMessageColorStep[view] &= 3;
            }
            if (race->lapCount < gLapCount) {
                if (gPlayers == 1) {
                    x = 0x74;
                    y = 0x46;
                    secondX = 0x3C;
                    scale = 1.3f;
                } else {
                    x = 0x7D;
                    secondX = 0x30;
                    if (view == 0) {
                        y = 0x28;
                        scale = 1.0f;
                    } else {
                        y = 0x96;
                        scale = 1.0f;
                    }
                }
                gfx = Font_DrawStringScaled(gfx, 0, (s8 *) "LAP", x, y, 2, topR, topG, topB, topR, topG, topB, bottomR, bottomG, bottomB, bottomR, bottomG, bottomB, scale);
                sprintf((char *) gHudText, "%d", race->lapCount);
                gfx = Font_DrawString(gfx, 0, gHudText, x + secondX, y);
            } else {
                x = 0x64;
                if (gPlayers == 1) {
                    x = 0x52;
                    y = 0x46;
                    secondX = 0x62;
                    scale = 1.3f;
                } else {
                    if (view == 0) {
                        y = 0x28;
                        scale = 1.0f;
                        secondX = 0x4D;
                    } else {
                        y = 0x96;
                        scale = 1.0f;
                        secondX = 0x4D;
                    }
                }
                gfx = Font_DrawStringScaled(gfx, 0, (s8 *) "FINAL", x, y, 2, topR, topG, topB, topR, topG, topB, bottomR, bottomG, bottomB, bottomR, bottomG, bottomB, scale);
                gfx = Font_DrawString(gfx, 0, (s8 *) "LAP", x + secondX, y);
            }
        }
    }
    *gfxPtr = gfx;
}

/* Show the points for a stunt in a free popup, or in the first one: 1 TIME, 2 STUNT, 3 RING; raised puts it 32
   pixels higher. */
void Popup_AddScore(s32 kind, s32 points, s32 raised) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gScorePopups[i].kind == 0) {
            break;
        }
    }
    if (i >= 4) {
        i = 0;
    }
    gScorePopups[i].kind = kind;
    gScorePopups[i].points = points;
    gScorePopups[i].timer = gScorePopups[i].offsetX = gScorePopups[i].offsetY = 0;
    gScorePopups[i].speedY = -8;
    gScorePopups[i].baseY = (raised == 0) ? 0 : -0x20;
    gScorePopupColorStep = gScorePopupColorPhase = 0;
}

/* Move and draw the points for stunts. After 23 frames they are added to the total and to the sum of their kind,
   each up to 99999. Then "TIME EXTEND". */
void Popup_DrawScores(Gfx **gfxPtr) {
    Gfx *gfx;
    s32 i;
    s32 j;
    s32 digits;
    s32 alpha;
    s32 x;
    s32 y;
    s32 width;
    s32 value;
    s32 red;
    s32 green;
    s32 blue;
    f32 share;
    struct ScorePopup *popup;
    u8 *tex;

    gfx = *gfxPtr;
    share = (f32) (2 - gScorePopupColorPhase) / (f32) 2;
    red = gHudGreenColors[gScorePopupColorStep][0] * share;
    green = gHudGreenColors[gScorePopupColorStep][1] * share;
    blue = gHudGreenColors[gScorePopupColorStep][2] * share;
    share = 1.0f - share;
    red += gHudGreenColors[gScorePopupColorStep + 1][0] * share;
    green += gHudGreenColors[gScorePopupColorStep + 1][1] * share;
    blue += gHudGreenColors[gScorePopupColorStep + 1][2] * share;
    gScorePopupColorPhase++;
    if (gScorePopupColorPhase >= 2) {
        gScorePopupColorPhase = 0;
        gScorePopupColorStep++;
        gScorePopupColorStep &= 3;
    }
    gSPClearGeometryMode(gfx++, 0xF3001);
    gSPSetGeometryMode(gfx++, G_SHADE);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetCombine(gfx++, 0x129A25, 0xFF37FFFF);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x504240);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    for (i = 0; i < 4; i++) {
        popup = &gScorePopups[i];
        if (popup->kind != 0) {
            if (popup->timer < 4) {
                alpha = popup->timer * 255 / 4;
            } else if (popup->timer >= 0x14) {
                alpha = (0x17 - popup->timer) * 255 / 4;
            } else {
                alpha = 255;
            }
            gDPPipeSync(gfx++);
            switch (popup->kind) {
                case 1:
                    tex = stunt_time;
                    width = 0x20;
                    x = 0x90;
                    gDPSetEnvColor(gfx++, 255, 133, 255, alpha);
                    break;
                case 2:
                    tex = stunt_stunt;
                    width = 0x28;
                    x = 0x8C;
                    gDPSetEnvColor(gfx++, 100, 255, 100, alpha);
                    break;
                case 3:
                    tex = stunt_ring;
                    width = 0x20;
                    x = 0x90;
                    gDPSetEnvColor(gfx++, 255, 255, 128, alpha);
                    break;
            }
            x += popup->offsetX;
            y = popup->offsetY + popup->baseY + 0x74;
            gDPLoadTextureBlock(gfx++, tex, G_IM_FMT_IA, G_IM_SIZ_8b, width, 12, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, x << 2, y << 2, (x + width) << 2, (y + 12) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
            value = popup->points;
            for (j = 0; j < 5; j++) {
                gHudText[4 - j] = value % 10;
                value /= 10;
                if (value == 0) {
                    break;
                }
            }
            digits = j + 1;
            if (digits >= 6) {
                digits = 5;
            }
            x = (0x130 - digits * 14) / 2 + popup->offsetX + 8;
            y = popup->offsetY + popup->baseY + 0x80;
            for (j = 0; j < digits; j++) {
                gDPLoadTextureBlock(gfx++, (gHudText[5 - digits + j] << 8) + stunt_digit_popup_0, G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gB66E0TexRect(gfx++, x << 2, y << 2, (x + 16) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                x += 14;
            }
            popup->offsetY += popup->speedY;
            if (popup->speedY >= -8) {
                popup->speedY++;
            }
            if (popup->offsetY >= 0) {
                popup->speedY = -10;
                popup->offsetY = 0;
            }
            if (popup->speedY == -10) {
                popup->offsetX -= 10;
            }
            popup->timer++;
            if (popup->timer >= 0x17) {
                gStuntScore += popup->points;
                if (gStuntScore >= 100000) {
                    gStuntScore = 99999;
                }
                switch (popup->kind) {
                    case 1:
                        gStuntTimePoints += popup->points;
                        if (gStuntTimePoints >= 100000) {
                            gStuntTimePoints = 99999;
                        }
                        break;
                    case 2:
                        gStuntTrickPoints += popup->points;
                        if (gStuntTrickPoints >= 100000) {
                            gStuntTrickPoints = 99999;
                        }
                        break;
                    case 3:
                        gStuntRingPoints += popup->points;
                        if (gStuntRingPoints >= 100000) {
                            gStuntRingPoints = 99999;
                        }
                        break;
                }
                popup->kind = 0;
            }
        }
    }
    if (gTimeExtendTimer != 0) {
        gTimeExtendTimer--;
        gfx = Font_DrawStringStyled(gfx, 0, (s8 *) "TIME", 0x50, 0x3C, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        gfx = Font_DrawStringStyled(gfx, 0, (s8 *) "EXTEND", 0x99, 0x3C, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    if ((gHudDebugPrint != 0) && (gPendingTrickPoints != 0)) {
        sprintf(gHudText, "%04d", gPendingTrickPoints);
        gfx = Font_DrawStringStyled(gfx, 0, gHudText, 0xE0, 0xBC, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    *gfxPtr = gfx;
}

/* WIN, LOSE or DRAW in each half of the picture; the word grows for 5 frames. The texture is
   loaded in four strips. */
void Hud_DrawVsResult(Gfx **gfxPtr) {
    s32 pad[2];
    s32 view;
    s32 j;
    Gfx *gfx;
    s32 centerX;
    s32 centerY;
    s32 width;
    s32 unused2;
    u32 *tex;
    f32 scale;
    f32 drawnWidth;
    f32 drawnHeight;
    f32 x;
    f32 y;
    f32 unused;
    f32 stripHeight;

    gfx = *gfxPtr;
    gSPDisplayList(gfx++, segment1_dl_146B0);
    for (view = 0; view < 2; view++) {
        if (gVsResultWord[view] == 0) {
            continue;
        }
        centerX = 0xA0;
        if (view == 0) {
            centerY = 0x40;
        } else {
            centerY = 0xAE;
        }
        if (gVsResultTimer[view] < 6) {
            scale = gVsResultTimer[view] / 5.0f * 1.3f;
        } else {
            scale = 1.0f;
        }
        switch (gVsResultWord[view]) {
        case 1:
            tex = banner_win;
            width = 0x60;
            break;
        case 2:
            tex = banner_lose;
            width = 0x60;
            break;
        case 3:
        default:
            tex = banner_draw;
            width = 0x70;
            break;
        }
        drawnHeight = 32.0f * scale;
        y = centerY - drawnHeight * 0.5f;
        drawnWidth = width * scale;
        x = centerX - drawnWidth * 0.5f;
        stripHeight = drawnHeight * 0.25f;
        for (j = 0; j < 4; j++) {
            gDPLoadTextureTile(gfx++, &tex[width * 8 * j], G_IM_FMT_RGBA, G_IM_SIZ_32b, width, 8, 0, 0, width - 1, 7, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gB66E0TexRect(gfx++, (s32) (x * 4.0f), (s32) (y * 4.0f), (s32) ((x + drawnWidth) * 4.0f), (s32) ((y + stripHeight) * 4.0f), 0, 0, 0, (s32) ((width << 10) / drawnWidth), (s32) ((32 << 10) / drawnHeight));
            y += stripHeight;
        }
    }
    *gfxPtr = gfx;
}

/* push the display out of the picture at the end of a race, and choose the word for each player */
void Hud_UpdateSlideAndVsResult(void) {
    s32 view;

    if (gHudSlideOut == 1) {
        gHudSlideRight += 0x1E;
        gHudSlideLeft -= 0x1E;
        if (gHudSlideRight >= 0x140) {
            gHudSlideOut = 2;
        }
    }
    if (gGameMode == 1) {
        if (gVsResult != 0) {
            if (gVsResult == 1) {
                gVsResultWord[0] = 1;
                gVsResultWord[1] = 2;
            } else if (gVsResult == 2) {
                gVsResultWord[0] = 2;
                gVsResultWord[1] = 1;
            } else {
                gVsResultWord[0] = gVsResultWord[1] = 3;
            }
            gVsResult = 0;
            gVsResultTimer[0] = gVsResultTimer[1] = 0;
        }
        for (view = 0; view < gPlayers; view++) {
            if (gVsResultWord[view] != 0 && gVsResultTimer[view] < 0x7FFFFFFF) {
                gVsResultTimer[view]++;
            }
        }
    }
}

/* Draw the whole display in a race (mode 1). In the flight over the course (mode 8) only the clock runs. */
void Hud_Draw(Gfx **gfxPtr) {
    s32 pad1;
    s32 pad2;
    Gfx *gfx;

    gfx = *gfxPtr;
    if ((gScreen == 1) || (gScreen == 8)) {
        Hud_UpdateColors();
        Hud_BuildMatrices();
        gSPViewport(gfx++, &segment1_viewport_0);
        gDPPipeSync(gfx++);
        if (gPlayers == 1) {
            gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
        } else {
            gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 12, 311, 229);
        }
        if (gScreen == 8) {
            gRaceRiders[gPlayer1Craft].raceTime += 0x32;
            *gfxPtr = gfx;
            return;
        }
        if (((gGameMode == 4) || (gGameMode == 1)) && (gStartPhase == 3) && (gCourseID != DOLPHIN_PARK) && (gPlayerDone == 0)) {
            Hud_DrawRivalMarkers(&gfx);
        }
        if (((gStartPhase != 3) || (gStartLightsState == 2)) && (gRaceRiders[gPlayer1Craft].retired == 0) && ((gPlayers != 2) || (gRaceRiders[gPlayer2Craft].retired == 0))) {
            Hud_DrawStartLights(&gfx);
        }
        if ((gScreen == 1) && (gCurrentPauseMenuOption == -1) && (gStartPhase == 3) && ((gPlayers != 2) || (gRaceLoser == 0))) {
            Hud_DrawGuideArrow(&gfx);
        }
        if ((gGameMode != 0xB) && (gCourseID != DOLPHIN_PARK)) {
            Popup_DrawMissAndPower(&gfx);
        }
        if (gCurrentPauseMenuOption == -1) {
            Hud_DrawCourseOut(&gfx);
            Hud_DrawLapMessage(&gfx);
            if (gGameMode == 0xB) {
                Popup_DrawScores(&gfx);
            }
        }
        Hud_DrawPanel(&gfx);
        if (((gGameMode == 4) || (gGameMode == 1)) && (gCourseID != DOLPHIN_PARK)) {
            Hud_DrawRiderPlates(&gfx);
        }
        if (gGameMode == 1) {
            Hud_DrawVsResult(&gfx);
        }
        if ((gPlayers == 1) && (gHudDebugPrint != 0)) {
            func_801FAEB0((s32) &gfx);
        }
        *gfxPtr = gfx;
    }
}
