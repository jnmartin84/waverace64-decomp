#include "common.h"
#include "course.h"

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define SQ(x) ((x) * (x))

struct Craft {
    /* 0x0000 */ char pad0[0x44];
    /* 0x0044 */ f32 posX;
    /* 0x0048 */ f32 posY;
    /* 0x004C */ f32 posZ;
    /* 0x0050 */ char pad50[0xC];
    /* 0x005C */ f32 moveDirX;
    /* 0x0060 */ f32 moveDirY;
    /* 0x0064 */ f32 moveDirZ;
    /* 0x0068 */ f32 speed;
    /* 0x006C */ f32 forwardX;
    /* 0x0070 */ f32 forwardY;
    /* 0x0074 */ f32 forwardZ;
    /* 0x0078 */ f32 upX;
    /* 0x007C */ f32 upY;
    /* 0x0080 */ f32 upZ;
    /* 0x0084 */ f32 sideX;
    /* 0x0088 */ f32 sideY;
    /* 0x008C */ f32 sideZ;
    /* 0x0090 */ char pad90[0xAC0];
    /* 0x0B50 */ u16 contButton;
    /* 0x0B52 */ s8 contStickX;
    /* 0x0B53 */ s8 contStickY;
    /* 0x0B54 */ char padB54[0x3C];
    /* 0x0B90 */ f32 frameSpeed;
    /* 0x0B94 */ char padB94[0x24];
    /* 0x0BB8 */ f32 maxSteerAngle;
    /* 0x0BBC */ char padBBC[0x90];
    /* 0x0C4C */ f32 groundHit;
    /* 0x0C50 */ char padC50[4];
    /* 0x0C54 */ s32 anim;
    /* 0x0C58 */ s32 animFrame;
    /* 0x0C5C */ s32 nextAnim;
    /* 0x0C60 */ char padC60[0x1C];
    /* 0x0C7C */ u16 inWater;
    /* 0x0C7E */ char padC7E[0x8FA];
    /* 0x1578 */ f32 power;
    /* 0x157C */ char pad157C[0x38];
    /* 0x15B4 */ f32 hitNormalX;
    /* 0x15B8 */ f32 hitNormalY;
    /* 0x15BC */ f32 hitNormalZ;
    /* 0x15C0 */ char pad15C0[0x1C];
    /* 0x15DC */ s16 controllable;
    /* 0x15DE */ s16 onRamp;
    /* 0x15E0 */ char pad15E0[0xF4];
    /* 0x16D4 */ s32 flips;
    /* 0x16D8 */ char pad16D8[0x1C];
    /* 0x16F4 */ s16 wantedStunt;
    /* 0x16F6 */ s16 unk16F6;
    /* 0x16F8 */ char pad16F8[0x20];
};                                                  /* size = 0x1718 */
struct AiRider {
    /* 0x000 */ s32 index;
    /* 0x004 */ s32 character;
    /* 0x008 */ s32 nextBuoy;
    /* 0x00C */ s32 nextType;
    /* 0x010 */ s32 targetBuoy;
    /* 0x014 */ s32 afterBuoy;
    /* 0x018 */ s32 beforeBuoy;
    /* 0x01C */ s32 targetType;
    /* 0x020 */ s32 afterType;
    /* 0x024 */ s32 beforeType;
    /* 0x028 */ s32 cornerAngle;
    /* 0x02C */ s32 nextLineDistance;
    /* 0x030 */ s32 targetLineDistance;
    /* 0x034 */ s32 legLength;
    /* 0x038 */ s32 nextDistance;
    /* 0x03C */ s32 targetSide;
    /* 0x040 */ s32 facingAway;
    /* 0x044 */ s32 unk44;
    /* 0x048 */ f32 waveHeight;
    /* 0x04C */ f32 waveHeightAhead;
    /* 0x050 */ s32 unk50;
    /* 0x054 */ s32 unk54;
    /* 0x058 */ s32 unk58;
    /* 0x05C */ s32 rivalRank;
    /* 0x060 */ s32 unk60;
    /* 0x064 */ f32 maxSteerAngle;
    /* 0x068 */ f32 steerSine;
    /* 0x06C */ s32 nearTarget;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ s32 onMainRoute;
    /* 0x078 */ s32 nearLitBuoy;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ s32 unk80;
    /* 0x084 */ s32 unk84;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ s32 remountState;
    /* 0x090 */ s32 stuckFrames;
    /* 0x094 */ s32 unk94;
    /* 0x098 */ s32 nearRamp;
    /* 0x09C */ s32 inRampJump;
    /* 0x0A0 */ s32 landFrames;
    /* 0x0A4 */ s32 nearPlayer;
    /* 0x0A8 */ s32 lastSteer;
    /* 0x0AC */ s32 behindFrames;
    /* 0x0B0 */ s32 catchingUp;
    /* 0x0B4 */ s32 feelsWaves;
    /* 0x0B8 */ f32 predictedDirX;
    /* 0x0BC */ f32 predictedDirY;
    /* 0x0C0 */ f32 predictedDirZ;
    /* 0x0C4 */ f32 lastMoveDirX;
    /* 0x0C8 */ f32 lastMoveDirY;
    /* 0x0CC */ f32 lastMoveDirZ;
    /* 0x0D0 */ f32 predictedLevelX;
    /* 0x0D4 */ f32 predictedLevelZ;
    /* 0x0D8 */ s32 guideFrames;
    /* 0x0DC */ s32 inGuideZone;
    /* 0x0E0 */ s32 rampState;
    /* 0x0E4 */ s32 unkE4;
};
extern s32 gStartPhase;
void Ai_SetEnginePower(void);
void Ai_AdvanceTarget(void);
extern s32 gCourseID;
extern s32 gRiders;

struct Buoy {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 leftX;
    f32 leftY;
    f32 leftZ;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    char pad24[0x4C];
    f32 dirX;
    f32 dirZ;
    f32 sideX;
    f32 sideZ;
    f32 passX;
    f32 passZ;
    char pad88[0x10];
    s32 type;
    char pad9C[0x20];
    s32 isHidden;
    char padC0[0xC];
    s32 nextOnPath[10];
    s32 prevOnPath[4];
};
struct AiLine {
    f32 fromX;
    f32 fromZ;
    f32 toX;
    f32 toZ;
    f32 dirX;
    f32 dirZ;
    f32 length;
};
struct RaceRider {
    s32 lapCount;
    s32 racePosition;
    char pad8[8];
    s32 aiNextBuoy;
    char unk14[0x2D8];
    s32 retired;
    char pad2F0[4];
    s32 finished;
    char pad2F8[0x58];
    struct Buoy *buoys;
    char unk354[0x24];
};
struct CourseObj {
    f32 posX;
    f32 posY;
    f32 posZ;
    char padC[0xB8];
};
struct EnvFrame {
    char pad0[0x2D0];
    Vtx areaCorners[4];
    char pad310[0x3320];
};
/* .bss, 0x801C3C50-0x801C3FFF */
struct Craft *gAiCraft;
struct Buoy *gAiRoute;
struct AiRider *gAiRider;
struct AiRider gAiRiders[4];                  /* one for each rider */
extern struct AiLine gAiAimLine;
extern f32 gAiTargetDistance;
extern struct AiLine gAiAfterLine;
extern struct AiLine gAiAfterLeftLine;
extern struct AiLine gAiAfterRightLine;
extern struct RaceRider gRaceRiders[4];
extern struct Craft gCrafts[4];
extern struct CourseObj gCourseObjects[];
extern struct EnvFrame gEnvFrames[];
extern s32 gFrameIndex;
extern s32 gRampCount;
extern s32 gStartCountdown;
extern s32 gDifficulty;
extern s32 gFrameOfFour;
extern s32 gScreen;
extern s32 gPlayer1Craft;
s32 Ai_IsClosingOnRider(void);

extern struct Buoy gBuoys[];
extern struct Buoy gAltBuoys[];
extern s32 gGameMode;
extern s32 gWaterLevel;
extern s16 gReverseCourses;
extern s32 gTwilightRouteMode;
void Ai_CheckGuideZonesReverse(void);
void Ai_CheckGuideZones(void);

void Ai_Steer(void);
void Ai_ChooseTwilightRoute(void);

struct S_80192420 {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
};
extern struct S_80192420 gWaterGrids;
extern s32 gPlayers;
/* .data, 0x800D9680-0x800D987F, with the variables inside Ai_LeanForWaves and Ai_UpdateStunts */
s32 gAiCatchUpDelay[3][3] = {
    { 60, 120, 180 },
    { 40, 80, 120 },
    { 20, 60, 100 },
};
/* the settings a craft starts with, by course and rider: handling, engine and grip, each from 0 to 11; read by
   main/4C750 and two overlays */
s32 gDefaultCraftSettings[9][4][3] = {
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
    { { 0, 0, 11 }, { 1, 0, 11 }, { 5, 2, 9 }, { 11, 0, 11 } },
};
extern s32 gDemoNumber;
void Ai_DoRampStunt(s32 stuntWest, s32 stuntEast);
void Ai_Update(s32 riderIdx);
void Ai_Drive(void);
void Ai_UpdateNextBuoy(void);
void Ai_WaitForStart(void);
void Ai_LeanForWaves(void);
void Ai_PressButtons(void);
void Ai_CheckFacing(void);
void Ai_SteerOffLand(void);
void Ai_SteerWhenStuck(void);
void Ai_UpdateTargetNeighbors(void);
void Ai_ForcePortBlueTarget(void);
void Ai_SelectRider(s32 riderIdx);
void Ai_UpdateAllNextBuoys(void);
s32 Ai_GetTurnSide(f32 fromX, f32 fromZ, f32 aX, f32 aZ, f32 bX, f32 bZ);
void Ai_CheckRampNear(void);
void Ai_UpdateState(void);
s32 Ai_IsInArea(f32 x, f32 z);
void func_80087304(void);
s32 Ai_GetRiderDistance(s32 riderA, s32 riderB);
void Ai_AvoidPlayer(void);
void Ai_UpdateStunts(void);

/* Work out what one computer rider does with the stick and the buttons in this frame.
   gStartPhase is 3 once the race has started. */
void Ai_Update(s32 riderIdx) {
    Ai_SelectRider(riderIdx);
    if (gStartPhase == 3) {
        Ai_Drive();
        return;
    }
    Ai_WaitForStart();
}

/* One frame of a computer rider in a race: read the craft, move the target buoy on (twice, because one step
   can bring the next buoy into reach), then steer, lean, accelerate and do stunts. */
void Ai_Drive(void) {
    Ai_UpdateState();
    Ai_UpdateLines();
    Ai_AdvanceTarget();
    Ai_UpdateLines();
    Ai_AdvanceTarget();
    Ai_UpdateLines();
    Ai_UpdateAim();
    Ai_Steer();
    Ai_LeanForWaves();
    Ai_PressButtons();
    Ai_SetEnginePower();
    Ai_UpdateStunts();
}

/* Keep the next buoy of the race record right: move on when the craft is past it, and go back when the
   craft is behind the buoy before it. */
void Ai_UpdateNextBuoy(void) {
    s32 buoy;

    buoy = gAiRider->nextBuoy;
    if (gAiRoute[buoy].dirX * (gAiCraft->posX - gAiRoute[buoy].posX) + gAiRoute[buoy].dirZ * (gAiCraft->posZ - gAiRoute[buoy].posZ) > 0.0f) {
        gRaceRiders[gAiRider->index].aiNextBuoy = gAiRoute[buoy].nextOnPath[gAiRider->character];
    }
    buoy = gAiRoute[gAiRider->nextBuoy].prevOnPath[gAiRider->character];
    if (gAiRoute[buoy].dirX * (gAiCraft->posX - gAiRoute[buoy].posX) + gAiRoute[buoy].dirZ * (gAiCraft->posZ - gAiRoute[buoy].posZ) < 0.0f) {
        gRaceRiders[gAiRider->index].aiNextBuoy = gAiRoute[buoy].prevOnPath[gAiRider->character];
    }
}

/* Before the start: press A and Z once the countdown gStartCountdown is down to 15, and `delay` frames later for a
   rival. The delay is 5 in the class NORMAL (gDifficulty is 0), and gets shorter with the class and with the
   strength of the rival, down to 0 for the strongest one in EXPERT. */
void Ai_WaitForStart(void) {
    s32 delay;

    gAiCraft->contStickX = 0;
    gAiCraft->contStickY = 0;
    switch (gAiRider->rivalRank) {
    case -1:
        if (gStartCountdown < 16) {
            gAiCraft->contButton |= 0xA000;
        } else {
            gAiCraft->contButton &= ~0xA000;
        }
        break;
    case 0:
        switch (gDifficulty) {
        case 0:
            delay = 5;
            break;
        case 1:
            delay = 2;
            break;
        case 2:
            delay = 0;
            break;
        }
        if (gStartCountdown <= 15 - delay) {
            gAiCraft->contButton |= 0xA000;
        } else {
            gAiCraft->contButton &= ~0xA000;
        }
        break;
    case 1:
        switch (gDifficulty) {
        case 0:
            delay = 5;
            break;
        case 1:
            delay = 3;
            break;
        case 2:
            delay = 2;
            break;
        }
        if (gStartCountdown <= 15 - delay) {
            gAiCraft->contButton |= 0xA000;
        } else {
            gAiCraft->contButton &= ~0xA000;
        }
        break;
    case 2:
        switch (gDifficulty) {
        case 0:
            delay = 5;
            break;
        case 1:
            delay = 4;
            break;
        case 2:
            delay = 4;
            break;
        }
        if (gStartCountdown <= 15 - delay) {
            gAiCraft->contButton |= 0xA000;
        } else {
            gAiCraft->contButton &= ~0xA000;
        }
        break;
    }
}

/* Push the stick up: by 70 on the water if the wave here or 512 units ahead is higher than 20 units, by 52 in the
   air with the nose up. In the time trials and the championship (gGameMode is 0 or 4) the class NORMAL does
   not do this, and EXPERT has two places of its own on Twilight City. In the title sequence and the replay
   (gScreen is 0 or 8) the stick only goes to 35, in the air with the nose up. */
void Ai_LeanForWaves(void) {
    s32 unused[8] = { 0, -70, -70, 0, 0, 70, 70, 0 }; /* the initialiser is D_800D9854 */

    gAiRider->waveHeight = Wave_GetHeight(gAiCraft->posX, gAiCraft->posZ) - gWaterLevel;
    gAiRider->waveHeightAhead = Wave_GetHeight(gAiCraft->posX + 512.0f * gAiCraft->forwardX, gAiCraft->posZ + 512.0f * gAiCraft->forwardZ) - gWaterLevel;
    if ((gScreen == 0) || (gScreen == 8)) {
        if ((gAiCraft->forwardY > 0.2f) && (gAiCraft->inWater == 0) && (gAiCraft->posY > gWaterLevel)) {
            gAiCraft->contStickY = 35;
        }
    } else if ((gGameMode != 4) && (gGameMode != 0)) {
        if (((gAiRider->waveHeight > 20.0f) || (gAiRider->waveHeightAhead > 20.0f)) && (gAiCraft->inWater == 1)) {
            gAiCraft->contStickY = 70;
        } else if ((gAiCraft->forwardY > -0.0f) && (gAiCraft->inWater == 0) && (gAiCraft->posY > gWaterLevel)) {
            gAiCraft->contStickY = 52;
        }
    } else {
        switch (gDifficulty) {
        case 0:
            break;
        case 1:
            if (((gAiRider->waveHeight > 20.0f) || (gAiRider->waveHeightAhead > 20.0f)) && (gAiCraft->inWater == 1)) {
                gAiCraft->contStickY = 70;
            } else if ((gAiCraft->forwardY > -0.0f) && (gAiCraft->inWater == 0) && (gAiCraft->posY > gWaterLevel) && (gAiRider->unk94 == 0)) {
                gAiCraft->contStickY = 52;
            }
            break;
        case 2:
            if (((gAiRider->waveHeight > 20.0f) || (gAiRider->waveHeightAhead > 20.0f)) && (gAiCraft->inWater == 1)) {
                gAiCraft->contStickY = 70;
            } else if ((gAiCraft->forwardY > -0.0f) && (gAiCraft->inWater == 0) && (gAiCraft->posY > gWaterLevel) && (gAiRider->unk94 == 0)) {
                gAiCraft->contStickY = 52;
            }
            if (gCourseID == TWILIGHT_CITY) {
                if ((gAiCraft->onRamp != 0) && (gAiCraft->posZ > -2570.0f) && (gAiCraft->posZ < -2300.0f)) {
                    gAiCraft->contStickY = -70;
                }
                if ((gAiCraft->posZ > -2300.0f) && (gAiCraft->posZ < -900.0f) && (gAiCraft->posX > -350.0f) && (gAiCraft->posX < 400.0f)) {
                    gAiCraft->contStickY = 70;
                }
            }
            break;
        }
    }
}

/* 1 if another rider is inside the area in front and this craft is more than 15 km/h faster */
s32 Ai_IsClosingOnRider(void) {
    s32 i;

    for (i = 0; i < gRiders; i++) {
        if (i == gAiRider->index) {
            continue;
        }
        if ((Ai_IsInArea(gCrafts[i].posX, gCrafts[i].posZ) == 1) && ((gCrafts[gAiRider->index].frameSpeed - gCrafts[i].frameSpeed) * 1.8f > 15.0f)) {
            return 1;
        }
    }
    return 0;
}

/* Buttons of a computer rider: 0xA000 (A and Z) accelerates, 0x4000 is B, 0x10 is R.
   Thrown off or climbing back (states 0x17 and 7), it taps the accelerator one frame in four, which makes
   the rider climb faster; not in the class NORMAL. */
void Ai_PressButtons(void) {


    gAiCraft->contButton &= ~0x10;
    if ((gScreen != 0) && (gScreen != 8) && (gAiCraft->inWater == 0) && (gAiRider->nearRamp == 0)) {
        gAiCraft->contButton ^= 0x4000;
    }

    if ((gAiCraft->anim == 0x17) || (gAiCraft->anim == 7)) {
        if ((gRaceRiders[gAiRider->index].retired == 0) && (gDifficulty != 0)) {
            if (gFrameOfFour == 0) {
                gAiCraft->contButton |= 0xA000;
            } else {
                gAiCraft->contButton &= ~0xA000;
            }
        }
        return;
    }
    if ((gAiCraft->anim == 0x18) && (gAiCraft->hitNormalX == 0.0f) && (gAiCraft->hitNormalY == 0.0f) && (gAiCraft->hitNormalZ == 0.0f)) {
        if ((gAiCraft->nextAnim != 7) && (gAiCraft->inWater == 1)) {
            gAiCraft->contButton &= ~0xA000;
        } else {
            gAiCraft->contButton |= 0xA000;
        }
        return;
    }
    if (gAiRider->remountState == 3) {
        gAiCraft->contButton ^= 0xA000;
        return;
    }
    gAiCraft->contButton |= 0xA000;
    if (Ai_IsClosingOnRider() != 0) {
        gAiCraft->contButton &= ~0xA000;
    }
    if (gAiRider->nearRamp != 0) {
        gAiCraft->contButton |= 0xA000;
    }
}

/* The engine power of a computer rider, unk1578, a factor for the thrust from 0.5 to 1.2. In each class there
   are three cases, by the place in the race (unk4) against the player's:
     - near the player, or behind and not catching up
     - ahead of the player: in the class NORMAL this is the lowest power
     - behind, far away and catching up: mostly the highest power; in EXPERT it is the same as ahead
   In most cases a stronger rival gets more power. A rider that has finished slows down. The power is 1 near a
   ramp, with the stick more than 56 to one side, when stuck, and always on Dolphin Park; 1.05 on a ramp; 1.2
   in the air. */
void Ai_SetEnginePower(void) {
    switch (gDifficulty) {
        case 0:
            if ((gAiRider->nearPlayer != 0) || ((gRaceRiders[0].racePosition < gRaceRiders[gAiRider->index].racePosition) && (gAiRider->catchingUp == 0))) {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 0.76f;
                        break;
                    case 1:
                        gAiCraft->power = 0.73f;
                        break;
                    case 2:
                        gAiCraft->power = 0.7f;
                        break;
                    default:
                        break;
                }
            } else if (gRaceRiders[gAiRider->index].racePosition < gRaceRiders[0].racePosition) {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 0.7f;
                        break;
                    case 1:
                        gAiCraft->power = 0.6f;
                        break;
                    case 2:
                        switch (gAiRider->character) {
                            case 0:
                                gAiCraft->power = 0.4f;
                                break;
                            case 1:
                                gAiCraft->power = 0.57f;
                                break;
                            case 2:
                                gAiCraft->power = 0.4f;
                                break;
                            case 3:
                                gAiCraft->power = 0.5f;
                                break;
                        }
                        break;
                }
            } else {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 0.9f;
                        break;
                    case 1:
                        gAiCraft->power = 0.8f;
                        break;
                    case 2:
                        gAiCraft->power = 0.7f;
                        break;
                }
            }
            break;
        case 1:
            if ((gAiRider->nearPlayer != 0) || ((gRaceRiders[0].racePosition < gRaceRiders[gAiRider->index].racePosition) && (gAiRider->catchingUp == 0))) {
                switch (gAiRider->character) {
                    case 0:
                    case 2:
                    case 3:
                        gAiCraft->power = 0.88f;
                        break;
                    case 1:
                        gAiCraft->power = 0.86f;
                        break;
                    default:
                        break;
                }
            } else if (gRaceRiders[gAiRider->index].racePosition < gRaceRiders[0].racePosition) {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 0.9f;
                        break;
                    case 1:
                        gAiCraft->power = 0.8f;
                        break;
                    case 2:
                        gAiCraft->power = 0.7f;
                        break;
                }
            } else {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 1.0f;
                        break;
                    case 1:
                        gAiCraft->power = 0.93f;
                        break;
                    case 2:
                        gAiCraft->power = 0.85f;
                        break;
                }
            }
            break;
        case 2:
            if ((gAiRider->nearPlayer != 0) || ((gRaceRiders[0].racePosition < gRaceRiders[gAiRider->index].racePosition) && (gAiRider->catchingUp == 0))) {
                gAiCraft->power = 0.95f;
            } else if (gRaceRiders[gAiRider->index].racePosition < gRaceRiders[0].racePosition) {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 1.0f;
                        break;
                    case 1:
                        gAiCraft->power = 0.95f;
                        break;
                    case 2:
                        gAiCraft->power = 0.9f;
                        break;
                }
            } else {
                switch (gAiRider->rivalRank) {
                    case -1:
                    case 0:
                        gAiCraft->power = 1.0f;
                        break;
                    case 1:
                        gAiCraft->power = 0.95f;
                        break;
                    case 2:
                        gAiCraft->power = 0.9f;
                        break;
                }
            }
            break;
        default:
            break;
    }
    if (gRaceRiders[gAiRider->index].finished != 0) {
        switch (gAiRider->character) {
            case 0:
                gAiCraft->power = 0.4f;
                break;
            case 1:
                gAiCraft->power = 0.57f;
                break;
            case 2:
                gAiCraft->power = 0.4f;
                break;
            case 3:
                gAiCraft->power = 0.5f;
                break;
        }
    }
    if ((gAiRider->nearRamp != 0) || (((gAiCraft->contStickX >= 0) ? gAiCraft->contStickX : -gAiCraft->contStickX) > 56.0)) {
        gAiCraft->power = 1.0f;
    }
    if (gAiCraft->onRamp != 0) {
        gAiCraft->power = 1.05f;
    } else if (gAiCraft->inWater == 0) {
        gAiCraft->power = 1.2f;
    }
    if (gAiRider->stuckFrames >= 16) {
        gAiCraft->power = 1.0f;
    }
    if (gCourseID == DOLPHIN_PARK) {
        gAiCraft->power = 1.0f;
    }
    if (gAiCraft->power > 1.2f) {
        gAiCraft->power = 1.2f;
    }
    if (gAiCraft->power < 0.5f) {
        gAiCraft->power = 0.5f;
    }
}

/* Each course has rectangles with a direction of their own. A rider that stays inside them for more than 40
   frames steers in that direction and not at the buoy. */
void Ai_CheckGuideZones(void) {
    f32 guideX;
    f32 guideZ;

    gAiRider->inGuideZone = 0;
    switch (gCourseID) {
    case DOLPHIN_PARK:
        if ((gAiCraft->posX > 350.0f) && (gAiCraft->posX < 400.0f) && (gAiCraft->posZ > -1920.0f) && (gAiCraft->posZ < -750.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 3286.0f) && (gAiCraft->posX < 3341.0f) && (gAiCraft->posZ > 3138.0f) && (gAiCraft->posZ < 3300.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 3193.0f) && (gAiCraft->posX < 3336.0f) && (gAiCraft->posZ > 2996.0f) && (gAiCraft->posZ < 3138.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.7071f;
            guideZ = 0.7071f;
        }
        if ((gAiCraft->posX > 3059.0f) && (gAiCraft->posX < 3193.0f) && (gAiCraft->posZ > 2996.0f) && (gAiCraft->posZ < 3065.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 2952.0f) && (gAiCraft->posX < 3059.0f) && (gAiCraft->posZ > 3015.0f) && (gAiCraft->posZ < 3188.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.420461f;
            guideZ = 0.90731f;
        }
        if ((gAiCraft->posX > 2952.0f) && (gAiCraft->posX < 3063.0f) && (gAiCraft->posZ > 3188.0f) && (gAiCraft->posZ < 3366.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.32419f;
            guideZ = 0.94599f;
        }
        if ((gAiCraft->posX > 3482.0f) && (gAiCraft->posX < 3575.0f) && (gAiCraft->posZ > 4224.0f) && (gAiCraft->posZ < 4795.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.075f;
            guideZ = 0.99717647f;
        }
        if ((gAiCraft->posX > 3385.0f) && (gAiCraft->posX < 3532.0f) && (gAiCraft->posZ > 3929.0f) && (gAiCraft->posZ < 4224.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.31236f;
            guideZ = 0.9499635f;
        }
        if ((gAiCraft->posX > 3242.0f) && (gAiCraft->posX < 3435.0f) && (gAiCraft->posZ > 3722.0f) && (gAiCraft->posZ < 3929.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.6733756f;
            guideZ = 0.7393f;
        }
        if ((gAiCraft->posX > 2987.0f) && (gAiCraft->posX < 3176.0f) && (gAiCraft->posZ > 3799.0f) && (gAiCraft->posZ < 4538.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gAiCraft->posX > 2987.0f) && (gAiCraft->posX < 3265.0f) && (gAiCraft->posZ > 4538.0f) && (gAiCraft->posZ < 5081.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 3126.0f) && (gAiCraft->posX < 3242.0f) && (gAiCraft->posZ > 3722.0f) && (gAiCraft->posZ < 3799.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 214.0f) && (gAiCraft->posX < 350.0f) && (gAiCraft->posZ > 5350.0f) && (gAiCraft->posZ < 5450.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.8688642f;
            guideZ = 0.49505f;
        }
        if ((gAiCraft->posX > 96.0f) && (gAiCraft->posX < 214.0f) && (gAiCraft->posZ > 5399.0f) && (gAiCraft->posZ < 5453.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -14.0f) && (gAiCraft->posX < 96.0f) && (gAiCraft->posZ > 5352.0f) && (gAiCraft->posZ < 5453.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.90723383f;
            guideZ = -0.4206266f;
        }
        if ((gAiCraft->posX > -153.0f) && (gAiCraft->posX < -14.0f) && (gAiCraft->posZ > 5254.0f) && (gAiCraft->posZ < 5352.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.6722967f;
            guideZ = -0.74028176f;
        }
        break;
    case SUNSET_BAY:
        if ((gAiCraft->posX > -1775.0f) && (gAiCraft->posX < -1575.0f) && (gAiCraft->posZ > -4800.0f) && (gAiCraft->posZ < -4110.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gAiCraft->posX > -1875.0f) && (gAiCraft->posX < -1775.0f) && (gAiCraft->posZ > -4800.0f) && (gAiCraft->posZ < -4750.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 2200.0f) && (gAiCraft->posX < 3379.0f) && (gAiCraft->posZ > 3912.0f) && (gAiCraft->posZ < 4120.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        break;
    case MARINE_FORTRESS:
        if ((gAiCraft->posX > -4245.0f) && (gAiCraft->posX < -2945.0f) && (gAiCraft->posZ > -2600.0f) && (gAiCraft->posZ < -2240.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2995.0f) && (gAiCraft->posX < -2795.0f) && (gAiCraft->posZ > -4270.0f) && (gAiCraft->posZ < -2540.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gRaceRiders[gAiRider->index].lapCount < 2) && (gAiCraft->posX > 800.0f) && (gAiCraft->posX < 875.0f) && (gAiCraft->posZ > 385.0f) && (gAiCraft->posZ < 936.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 855.0f) && (gAiCraft->posX < 905.0f) && (gAiCraft->posZ > 1085.0f) && (gAiCraft->posZ < 1300.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.7071f;
            guideZ = -0.7071f;
        }
        if ((gAiCraft->posX > 874.0f) && (gAiCraft->posX < 925.0f) && (gAiCraft->posZ > 935.0f) && (gAiCraft->posZ < 1085.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gAiCraft->posX > 855.0f) && (gAiCraft->posX < 905.0f) && (gAiCraft->posZ > -100.0f) && (gAiCraft->posZ < 236.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.7071f;
            guideZ = 0.7071f;
        }
        if ((gAiCraft->posX > 874.0f) && (gAiCraft->posX < 925.0f) && (gAiCraft->posZ > 236.0f) && (gAiCraft->posZ < 386.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        break;
    case DRAKE_LAKE:
        if ((gAiCraft->posX > 3507.0f) && (gAiCraft->posX < 3750.0f) && (gAiCraft->posZ > -3000.0f) && (gAiCraft->posZ < -2018.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.19284838f; guideZ = -0.9812286f;
        }
        if ((gAiCraft->posX > 3578.0f) && (gAiCraft->posX < 3750.0f) && (gAiCraft->posZ > -3486.0f) && (gAiCraft->posZ < -3000.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.24394682f;
            guideZ = -0.9697886f;
        }
        break;
    case PORT_BLUE:
        if ((gAiCraft->posX > -1150.0f) && (gAiCraft->posX < -950.0f) && (gAiCraft->posZ > -4850.0f) && (gAiCraft->posZ < -4750.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.1f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -1150.0f) && (gAiCraft->posX < -1000.0f) && (gAiCraft->posZ > -4750.0f) && (gAiCraft->posZ < -4650.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.7071f;
            guideZ = 0.7071f;
        }
        if ((gAiCraft->posX > -1150.0f) && (gAiCraft->posX < -950.0f) && (gAiCraft->posZ > -4350.0f) && (gAiCraft->posZ < -4250.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.1f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -1150.0f) && (gAiCraft->posX < -1000.0f) && (gAiCraft->posZ > -4450.0f) && (gAiCraft->posZ < -4250.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.7071f;
            guideZ = -0.7071f;
        }
        if ((gAiCraft->posX > 150.0f) && (gAiCraft->posX < 500.0f) && (gAiCraft->posZ > -1450.0f) && (gAiCraft->posZ < -1300.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.9912279f;
            guideZ = -0.13216372f;
        }
        if ((gAiCraft->posX > 4100.0f) && (gAiCraft->posX < 4500.0f) && (gAiCraft->posZ > -3950.0f) && (gAiCraft->posZ < -3850.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 3400.0f) && (gAiCraft->posX < 3800.0f) && (gAiCraft->posZ > -2450.0f) && (gAiCraft->posZ < -2350.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 4100.0f) && (gAiCraft->posX < 4500.0f) && (gAiCraft->posZ > -950.0f) && (gAiCraft->posZ < -850.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2860.0f) && (gAiCraft->posX < -1850.0f) && (gAiCraft->posZ > 4000.0f) && (gAiCraft->posZ < 6050.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = 1.0f;
        }
        if ((gAiCraft->posX > -2940.0f) && (gAiCraft->posX < -2860.0f) && (gAiCraft->posZ > 6000.0f) && (gAiCraft->posZ < 6050.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        break;
    case TWILIGHT_CITY:
        if ((gAiCraft->posX > 150.0f) && (gAiCraft->posX < 250.0f) && (gAiCraft->posZ > -2570.0f) && (gAiCraft->posZ < -1246.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > -700.0f) && (gAiCraft->posX < 500.0f) && (gAiCraft->posZ > -1050.0f) && (gAiCraft->posZ < -1000.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 300.0f) && (gAiCraft->posX < 600.0f) && (gAiCraft->posZ > 600.0f) && (gAiCraft->posZ < 700.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -600.0f) && (gAiCraft->posX < -300.0f) && (gAiCraft->posZ > 600.0f) && (gAiCraft->posZ < 700.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 350.0f) && (gAiCraft->posX < 1300.0f) && (gAiCraft->posZ > 4400.0f) && (gAiCraft->posZ < 4450.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 1950.0f) && (gAiCraft->posX < 2650.0f) && (gAiCraft->posZ > 0) && (gAiCraft->posZ < 650.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.7071f;
            guideZ = -0.7071f;
        }
        if ((gAiCraft->posX > 1950.0f) && (gAiCraft->posX < 2000.0f) && (gAiCraft->posZ > -200.0f) && (gAiCraft->posZ < 0)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gAiCraft->posY < 80.0f) && (gAiCraft->posX > 1500.0f) && (gAiCraft->posX < 2100.0f) && (gAiCraft->posZ > -8500.0f) && (gAiCraft->posZ < -7500.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gAiCraft->posY < 80.0f) && (gAiCraft->posX > 850.0f) && (gAiCraft->posX < 950.0f) && (gAiCraft->posZ > -9000.0f) && (gAiCraft->posZ < -8200.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 4746.0f) && (gAiCraft->posX < 5220.0f) && (gAiCraft->posZ > -7850.0f) && (gAiCraft->posZ < -7500.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 1846.0f) && (gAiCraft->posX < 2320.0f) && (gAiCraft->posZ > -7850.0f) && (gAiCraft->posZ < -7500.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        break;
    case SOUTHERN_ISLAND:
        if ((gAiCraft->posX > -2346.0f) && (gAiCraft->posX < 1757.0f) && (gAiCraft->posZ > -1151.0f) && (gAiCraft->posZ < 469.0f)) {
            gAiRider->inGuideZone = 1; guideX = -0.93386465f; guideZ = -0.3576266f;
        }
        if ((gAiCraft->posX > -2534.0f) && (gAiCraft->posX < -2346.0f) && (gAiCraft->posZ > -1220.0f) && (gAiCraft->posZ < -1101.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.8449545f;
            guideZ = -0.5348382f;
        }
        if ((gAiCraft->posX > 450.0f) && (gAiCraft->posX < 500.0f) && (gAiCraft->posZ > -5150.0f) && (gAiCraft->posZ < -4300.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 370.0f) && (gAiCraft->posX < 500.0f) && (gAiCraft->posZ > -4300.0f) && (gAiCraft->posZ < -4200.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.624695f;
            guideZ = 0.7808688f;
        }
        if ((gAiCraft->posX > 300.0f) && (gAiCraft->posX < 500.0f) && (gAiCraft->posZ > -5450.0f) && (gAiCraft->posZ < -5150.0f)) {
            gAiRider->inGuideZone = 1; guideX = 0.0f; guideZ = -1.0f;
        }
        if ((gAiCraft->posX > -2600.0f) && (gAiCraft->posX < -2400.0f) && (gAiCraft->posZ > 1340.0f) && (gAiCraft->posZ < 1460.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2000.0f) && (gAiCraft->posX < -1800.0f) && (gAiCraft->posZ > 1340.0f) && (gAiCraft->posZ < 1460.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2200.0f) && (gAiCraft->posX < -2000.0f) && (gAiCraft->posZ > 1940.0f) && (gAiCraft->posZ < 2060.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -1600.0f) && (gAiCraft->posX < -1400.0f) && (gAiCraft->posZ > 1940.0f) && (gAiCraft->posZ < 2060.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -828.0f) && (gAiCraft->posX < -616.0f) && (gAiCraft->posZ > 3496.0f) && (gAiCraft->posZ < 3546.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -616.0f) && (gAiCraft->posX < -231.0f) && (gAiCraft->posZ > 3496.0f) && (gAiCraft->posZ < 3881.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.7071f;
            guideZ = 0.7071f;
        }
        if ((gAiCraft->posX > 1450.0f) && (gAiCraft->posX < 2350.0f) && (gAiCraft->posZ > 4800.0f) && (gAiCraft->posZ < 5100.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gRaceRiders[gAiRider->index].lapCount < 2) && (gAiCraft->posX > -500.0f) && (gAiCraft->posX < 1500.0f) && (gAiCraft->posZ > 4850.0f) && (gAiCraft->posZ < 5100.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -580.0f) && (gAiCraft->posX < -500.0f) && (gAiCraft->posZ > 4850.0f) && (gAiCraft->posZ < 4950.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = -1.0f;
        }
        if ((gAiCraft->posX > -980.0f) && (gAiCraft->posX < -480.0f) && (gAiCraft->posZ > 4500.0f) && (gAiCraft->posZ < 4850.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 2350.0f) && (gAiCraft->posX < 2400.0f) && (gAiCraft->posZ > 2000.0f) && (gAiCraft->posZ < 4950.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        break;
    }
    if (gAiRider->inGuideZone != 0) {
        gAiRider->guideFrames++;
    } else {
        gAiRider->guideFrames = 0;
    }
    if (gAiRider->guideFrames > 40) {
        gAiAimLine.dirX = guideX;
        gAiAimLine.dirZ = guideZ;
    }
}

/* the same for the courses in reverse (gReverseCourses) */
void Ai_CheckGuideZonesReverse(void) {
    f32 guideX;
    f32 guideZ;

    gAiRider->inGuideZone = 0;
    switch (gCourseID) {
    case SUNSET_BAY:
        if ((gAiCraft->posX > 1900.0f) && (gAiCraft->posX < 3425.0f) && (gAiCraft->posZ > 3620.0f) && (gAiCraft->posZ < 3822.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 3375.0f) && (gAiCraft->posX < 3425.0f) && (gAiCraft->posZ > 3822.0f) && (gAiCraft->posZ < 3913.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > -3762.0f) && (gAiCraft->posX < -3687.0f) && (gAiCraft->posZ > -2183.0f) && (gAiCraft->posZ < -2133.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2075.0f) && (gAiCraft->posX < -1875.0f) && (gAiCraft->posZ > -4800.0f) && (gAiCraft->posZ < -2800.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = -1.0f;
        }
        break;
    case MARINE_FORTRESS:
        if ((gAiCraft->posX > -2995.0f) && (gAiCraft->posX < -2795.0f) && (gAiCraft->posZ > 1200.0f) && (gAiCraft->posZ < 2820.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > -2795.0f) && (gAiCraft->posX < -2695.0f) && (gAiCraft->posZ > 2720.0f) && (gAiCraft->posZ < 2820.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -4245.0f) && (gAiCraft->posX < -2945.0f) && (gAiCraft->posZ > -2640.0f) && (gAiCraft->posZ < -2240.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        break;
    case PORT_BLUE:
        if ((gAiCraft->posX > -3950.0f) && (gAiCraft->posX < -2940.0f) && (gAiCraft->posZ > 4000.0f) && (gAiCraft->posZ < 6050.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > -2940.0f) && (gAiCraft->posX < -2860.0f) && (gAiCraft->posZ > 6000.0f) && (gAiCraft->posZ < 6050.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2400.0f) && (gAiCraft->posX < -1800.0f) && (gAiCraft->posZ > 5800.0f) && (gAiCraft->posZ < 6050.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -1100.0f) && (gAiCraft->posX < 1250.0f) && (gAiCraft->posZ > 1400.0f) && (gAiCraft->posZ < 1550.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -150.0f) && (gAiCraft->posX < 751.0f) && (gAiCraft->posZ > -1856.0f) && (gAiCraft->posZ < -1700.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        break;
    case TWILIGHT_CITY:
        if ((gAiCraft->posX > 550.0f) && (gAiCraft->posX < 600.0f) && (gAiCraft->posZ > -9000.0f) && (gAiCraft->posZ < -8200.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 1350.0f) && (gAiCraft->posX < 1400.0f) && (gAiCraft->posZ > -8400.0f) && (gAiCraft->posZ < -7500.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = -1.0f;
        }
        if ((gAiCraft->posX > 2150.0f) && (gAiCraft->posX < 2550.0f) && (gAiCraft->posZ > 1996.0f) && (gAiCraft->posZ < 2046.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        break;
    case SOUTHERN_ISLAND:
        if ((gAiCraft->posX > -2600.0f) && (gAiCraft->posX < -2400.0f) && (gAiCraft->posZ > 1340.0f) && (gAiCraft->posZ < 1460.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2000.0f) && (gAiCraft->posX < -1800.0f) && (gAiCraft->posZ > 1340.0f) && (gAiCraft->posZ < 1460.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -2200.0f) && (gAiCraft->posX < -2000.0f) && (gAiCraft->posZ > 1940.0f) && (gAiCraft->posZ < 2060.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -1600.0f) && (gAiCraft->posX < -1400.0f) && (gAiCraft->posZ > 1940.0f) && (gAiCraft->posZ < 2060.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -564.0f) && (gAiCraft->posX < -290.0f) && (gAiCraft->posZ > 3813.0f) && (gAiCraft->posZ < 4500.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 1500.0f) && (gAiCraft->posX < 2350.0f) && (gAiCraft->posZ > 4900.0f) && (gAiCraft->posZ < 5100.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gRaceRiders[gAiRider->index].lapCount < 2) && (gAiCraft->posX > -500.0f) && (gAiCraft->posX < 1500.0f) && (gAiCraft->posZ > 4900.0f) && (gAiCraft->posZ < 5100.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -580.0f) && (gAiCraft->posX < -500.0f) && (gAiCraft->posZ > 5050.0f) && (gAiCraft->posZ < 5150.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > -980.0f) && (gAiCraft->posX < -580.0f) && (gAiCraft->posZ > 4800.0f) && (gAiCraft->posZ < 5200.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 75.0f) && (gAiCraft->posX < 125.0f) && (gAiCraft->posZ > -5150.0f) && (gAiCraft->posZ < -4300.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 75.0f) && (gAiCraft->posX < 200.0f) && (gAiCraft->posZ > -4300.0f) && (gAiCraft->posZ < -4200.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.624695f;
            guideZ = 0.7808688f;
        }
        if ((gAiCraft->posX > 75.0f) && (gAiCraft->posX < 275.0f) && (gAiCraft->posZ > -5450.0f) && (gAiCraft->posZ < -5150.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = -1.0f;
        }
        if ((gAiCraft->posX > 708.0f) && (gAiCraft->posX < 971.0f) && (gAiCraft->posZ > -5542.0f) && (gAiCraft->posZ < -5329.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.7771f;
            guideZ = -0.629368f;
        }
        break;
    case GLACIER_COAST:
        if ((gAiCraft->posX > -3015.0f) && (gAiCraft->posX < -2531.0f) && (gAiCraft->posZ > 5028.0f) && (gAiCraft->posZ < 5944.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = 1.0f;
        }
        if ((gAiCraft->posX > 2826.0f) && (gAiCraft->posX < 3108.0f) && (gAiCraft->posZ > -3364.0f) && (gAiCraft->posZ < -2973.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.58496f;
            guideZ = -0.811f;
        }
        if ((gAiCraft->posX > 3044.0f) && (gAiCraft->posX < 3108.0f) && (gAiCraft->posZ > -3650.0f) && (gAiCraft->posZ < -3364.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 0.0f;
            guideZ = -1.0f;
        }
        if ((gAiCraft->posX > -12.0f) && (gAiCraft->posX < 1500.0f) && (gAiCraft->posZ > -5510.0f) && (gAiCraft->posZ < -4409.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -0.808389f;
            guideZ = 0.58864844f;
        }
        if ((gAiCraft->posX > -3477.0f) && (gAiCraft->posX < -2600.0f) && (gAiCraft->posZ > -4140.0f) && (gAiCraft->posZ < -3924.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -3636.0f) && (gAiCraft->posX < -2960.0f) && (gAiCraft->posZ > -4504.0f) && (gAiCraft->posZ < -4224.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > -3936.0f) && (gAiCraft->posX < -3636.0f) && (gAiCraft->posZ > -4504.0f) && (gAiCraft->posZ < -4254.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = -1.0f;
            guideZ = 0.0f;
        }
        if ((gAiCraft->posX > 0) && (gAiCraft->posX < 1000.0f) && (gAiCraft->posZ > 2700.0f) && (gAiCraft->posZ < 2750.0f)) {
            gAiRider->inGuideZone = 1;
            guideX = 1.0f;
            guideZ = 0.0f;
        }
        break;
    }
    if (gAiRider->inGuideZone != 0) {
        gAiRider->guideFrames++;
    } else {
        gAiRider->guideFrames = 0;
    }
    if (gAiRider->guideFrames > 40) {
        gAiAimLine.dirX = guideX;
        gAiAimLine.dirZ = guideZ;
    }
}

/* does the craft face away from the point it steers at? */
void Ai_CheckFacing(void) {
    f32 aimX;
    f32 aimZ;
    f32 dot;

    aimX = gAiAimLine.dirX;
    aimZ = gAiAimLine.dirZ;
    dot = gAiCraft->forwardX * aimX + aimZ * gAiCraft->forwardZ;
    if (dot < 0.0f) {
        gAiRider->facingAway = 1;
    } else {
        gAiRider->facingAway = 0;
    }
}

/* After 30 frames on land, out of the water, steer straight away from the slope (unk15B4 and unk15BC are the
   level part of the normal of the last contact). Not on Drake Lake, Twilight City and Glacier Coast. */
void Ai_SteerOffLand(void) {
    f32 normalX;
    f32 normalZ;

    if ((gCourseID != DRAKE_LAKE) && (gCourseID != TWILIGHT_CITY) && (gCourseID != GLACIER_COAST) && (gAiCraft->groundHit != 0.0f) && (gAiCraft->inWater == 0)) {
        gAiRider->landFrames++;
    } else {
        gAiRider->landFrames = 0;
    }
    if (gAiRider->landFrames > 30) {
        if ((gAiCraft->hitNormalX != 0.0f) || (gAiCraft->hitNormalZ != 0.0f)) {
            normalX = gAiCraft->hitNormalX;
            normalZ = gAiCraft->hitNormalZ;
            Math_NormalizeXZ(&normalX, &normalZ);
            gAiAimLine.dirX = normalX;
            gAiAimLine.dirZ = normalZ;
        }
    }
}

/* Turn the stick towards the point the rider aims at. `sine` is the part of that direction along the
   side vector of the craft; if it is positive the stick goes to the negative side. Above 0.5 the stick goes to
   the position that gives the rider's largest steering angle, below it in proportion, and with the back to the
   point it goes all the way to 70. It moves by 35 a frame at most. */
void Ai_Steer(void) {
    f32 aimX;
    f32 aimZ;
    f32 sideX;
    f32 sideZ;
    f32 sine;
    f32 fullStick;
    f32 share;
    f32 stick;
    f32 turned;

    if (gReverseCourses != 0) {
        Ai_CheckGuideZonesReverse();
    } else {
        Ai_CheckGuideZones();
    }
    Ai_SteerOffLand();
    Ai_AvoidPlayer();
    aimX = gAiAimLine.dirX;
    aimZ = gAiAimLine.dirZ;
    Ai_CheckFacing();
    sideX = gAiCraft->sideX;
    sideZ = gAiCraft->sideZ;
    Math_NormalizeXZ(&sideX, &sideZ);
    if (aimX * sideX + aimZ * sideZ < 0.15) {
        gAiRider->remountState = 0;
    }
    sine = aimX * sideX + aimZ * sideZ;
    fullStick = gAiRider->maxSteerAngle * 70.0f / gAiCraft->maxSteerAngle;
    gAiRider->steerSine = sine;
    turned = gAiRider->predictedLevelZ * aimX - aimZ * gAiRider->predictedLevelX;
    if (sine * turned < 0.0f) {
        stick = 0.0;
        gAiCraft->contStickY = 0;
    } else if (ABS(sine) > 0.5f) {
        if (sine < 0.0f) {
            stick = (s32) fullStick;
            gAiCraft->contStickY = -42;
        } else {
            stick = (s32) (-1.0f * fullStick);
            gAiCraft->contStickY = -42;
        }
    } else if (ABS(sine) > 0.05f) {
        if (sine < 0.0f) {
            share = -1.0f * sine / 0.5f;
            stick = (s32) (share * fullStick);
            gAiCraft->contStickY = share * -35.0f;
        } else {
            share = sine / 0.5f;
            stick = (s32) (-fullStick * share);
            gAiCraft->contStickY = share * -35.0f;
        }
    } else {
        stick = 0.0;
        gAiCraft->contStickY = 0;
    }
    if (gAiRider->facingAway != 0) {
        if (sine < 0.0f) {
            stick = 70.0f;
        } else {
            stick = -70.0f;
        }
    }
    if (stick > 70.0f) {
        stick = 70.0f;
    }
    if (stick < -70.0f) {
        stick = -70.0f;
    }
    if (stick - gAiCraft->contStickX > 35.0f) {
        gAiCraft->contStickX += 35;
    }
    if (stick - gAiCraft->contStickX < -35.0f) {
        gAiCraft->contStickX -= 35;
    }
    if (ABS(stick - gAiCraft->contStickX) <= 35.0f) {
        gAiCraft->contStickX = stick;
    }
    Ai_SteerWhenStuck();
    gAiRider->lastSteer = gAiCraft->contStickX;
}

/* After 50 frames under 30 km/h: full stick, if the craft is out of the water or touches something steep. */
void Ai_SteerWhenStuck(void) {
    if (gAiRider->stuckFrames >= 50) {
        if ((gAiCraft->inWater == 0) || !(gAiCraft->hitNormalX * gAiCraft->hitNormalX + gAiCraft->hitNormalZ * gAiCraft->hitNormalZ < 0.95)) {
            if (gAiRider->steerSine > 0.0f) {
                gAiCraft->contStickX = -70;
            } else {
                gAiCraft->contStickX = 70;
            }
        }
    }
}

/* look up the buoys before and after the target */
void Ai_UpdateTargetNeighbors(void) {
    gAiRider->targetType = gAiRoute[gAiRider->targetBuoy].type;
    gAiRider->afterBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
    gAiRider->afterType = gAiRoute[gAiRider->afterBuoy].type;
    gAiRider->beforeBuoy = gAiRoute[gAiRider->targetBuoy].prevOnPath[gAiRider->character];
    gAiRider->beforeType = gAiRoute[gAiRider->beforeBuoy].type;
}

/* Not used: in one part of Port Blue the target is always buoy 11. */
void Ai_ForcePortBlueTarget(void) {
    f32 x;
    f32 z;

    if (gCourseID == PORT_BLUE) {
        x = gAiCraft->posX;
        if ((-1900.0f < x) && (x < -1000.0f)) {
            z = gAiCraft->posZ;
            if ((-3950.0f < z) && (z < -3250.0f)) {
                gAiRider->targetBuoy = 0xB;
                Ai_UpdateTargetNeighbors();
            }
        }
    }
}

/* Twilight City has two routes. gTwilightRouteMode 2 lets the place where the craft is decide between them.
   A rider that has finished takes the second. */
void Ai_ChooseTwilightRoute(void) {
    if ((gCourseID == TWILIGHT_CITY) && (gReverseCourses == 0)) {
        if (gTwilightRouteMode != 2) {
            if (gTwilightRouteMode == 0) {
                gAiRoute = gAltBuoys;
            } else {
                gAiRoute = gBuoys;
            }
            return;
        }
        if ((gAiCraft->posY < 80.0f) && (gAiCraft->posX > -1000.0f) && (gAiCraft->posX < 500.0f) && (gAiCraft->posZ > -1500.0f) && (gAiCraft->posZ < -1000.0f)) {
            gAiRider->onMainRoute = 0;
        }
        if ((gAiCraft->posX > -580.0f) && (gAiCraft->posX < 580.0f) && (gAiCraft->posZ > -900.0f) && (gAiCraft->posZ < 600.0f)) {
            gAiRider->onMainRoute = 1;
        }
        if ((gAiCraft->posX > -260.0f) && (gAiCraft->posX < 260.0f) && (gAiCraft->posZ > 4340.0f) && (gAiCraft->posZ < 5400.0f)) {
            gAiRider->onMainRoute = 1;
        }
        if ((gAiCraft->posY < 80.0f) && (gAiCraft->posX > 1500.0f) && (gAiCraft->posX < 2100.0f) && (gAiCraft->posZ > -8400.0f) && (gAiCraft->posZ < -7400.0f)) {
            gAiRider->onMainRoute = 0;
        }
        if ((gAiCraft->posX > 700.0f) && (gAiCraft->posX < 1500.0f) && (gAiCraft->posZ > -8400.0f) && (gAiCraft->posZ < -7400.0f)) {
            gAiRider->onMainRoute = 1;
        }
        if (gAiRider->onMainRoute == 1) {
            gAiRoute = gBuoys;
        } else {
            gAiRoute = gAltBuoys;
        }
        if (gRaceRiders[gAiRider->index].finished != 0) {
            gAiRoute = gAltBuoys;
        }
    }
}

/* Set gAiCraft, gAiRider and gAiRoute to one rider, and look up the buoys around it. On Port Blue
   character 1 takes the second route, but not in the class EXPERT. */
void Ai_SelectRider(s32 riderIdx) {


    gAiCraft = &gCrafts[riderIdx];

    gAiRider = &gAiRiders[riderIdx];
    gAiRoute = gRaceRiders[riderIdx].buoys;
    if ((gScreen == 0x15) || (gGameMode == 1)) {
        gAiRoute = gBuoys;
    } else {
        switch (gCourseID) {
        case PORT_BLUE:
            if ((gAiRider->character == 1) && (gDifficulty != 2)) {
                gAiRoute = gAltBuoys;
            } else {
                gAiRoute = gBuoys;
            }
            break;
        case TWILIGHT_CITY:
            Ai_ChooseTwilightRoute();
            break;
        }
    }
    gAiRider->nextBuoy = gRaceRiders[riderIdx].aiNextBuoy;
    gAiRider->nextType = gAiRoute[gAiRider->nextBuoy].type;
    gAiRider->targetBuoy = gRaceRiders[riderIdx].aiNextBuoy;
    gAiRider->targetType = gAiRoute[gAiRider->targetBuoy].type;
    gAiRider->afterBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
    gAiRider->afterType = gAiRoute[gAiRider->afterBuoy].type;
    gAiRider->beforeBuoy = gAiRoute[gAiRider->targetBuoy].prevOnPath[gAiRider->character];
    gAiRider->beforeType = gAiRoute[gAiRider->beforeBuoy].type;
}

/* once a frame, before the riders move */
void Ai_UpdateAllNextBuoys(void) {
    s32 i;

    i = 0;
    if (gRiders > 0) {
        do {
            Ai_SelectRider(i);
            Ai_UpdateNextBuoy();
            Ai_SelectRider(i);
            i += 1;
        } while (i < gRiders);
    }
}

/* Make the buoy after the target the new target as soon as nothing is left to do at the old one: when the line
   from the craft to the buoy after it already passes the target on the right side.
   Buoy types: 0 is passed on its right, 1 on its left, 2 and 3 are gates between two posts, 4 is only a point
   to ride to. Types 8 and 9 are such points on Southern Island, and the lap count unk0 decides: 8 is used
   only when it is 2, 9 only from 3 on. */
void Ai_AdvanceTarget(void) {
    s32 buoy;

    switch (gAiRider->targetType) {
        case 1:
            if ((gAiRider->targetBuoy == gAiRider->nextBuoy) && (gAiRider->nextLineDistance < 300) && (gAiRoute[gAiRider->nextBuoy].isHidden == 0)) {
                gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                Ai_UpdateTargetNeighbors();
            } else {
                switch (gAiRider->afterType) {
                    case 1:
                    case 4:
                        if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->targetBuoy].posX + 80.0f * gAiAfterLine.dirZ,
                                          gAiRoute[gAiRider->targetBuoy].posZ - 80.0f * gAiAfterLine.dirX,
                                          gAiRoute[gAiRider->afterBuoy].posX, gAiRoute[gAiRider->afterBuoy].posZ) == 1) {
                            gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                            Ai_UpdateTargetNeighbors();
                        }
                        break;
                    case 0:
                        if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->targetBuoy].posX + 80.0f * gAiAfterLine.dirZ,
                                          gAiRoute[gAiRider->targetBuoy].posZ - 80.0f * gAiAfterLine.dirX,
                                          gAiRoute[gAiRider->afterBuoy].posX - 300.0f * gAiAfterLine.dirZ,
                                          gAiRoute[gAiRider->afterBuoy].posZ + 300.0f * gAiAfterLine.dirX) == 1) {
                            gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                            Ai_UpdateTargetNeighbors();
                        }
                        break;
                    case 2:
                    case 3:
                        if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->targetBuoy].posX + 80.0f * gAiAfterLeftLine.dirZ,
                                          gAiRoute[gAiRider->targetBuoy].posZ - 80.0f * gAiAfterLeftLine.dirX,
                                          gAiRoute[gAiRider->afterBuoy].leftX - 50.0f * gAiAfterLeftLine.dirZ,
                                          gAiRoute[gAiRider->afterBuoy].leftZ + 50.0f * gAiAfterLeftLine.dirX) == 1) {
                            gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                            Ai_UpdateTargetNeighbors();
                        }
                        break;
                }
            }
            break;
        case 0:
            if ((gAiRider->targetBuoy == gAiRider->nextBuoy) && (gAiRider->nextLineDistance < 300) && (gAiRoute[gAiRider->nextBuoy].isHidden == 0)) {
                gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                Ai_UpdateTargetNeighbors();
            } else {
                switch (gAiRider->afterType) {
                    case 0:
                    case 4:
                        if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->targetBuoy].posX - 80.0f * gAiAfterLine.dirZ,
                                          gAiRoute[gAiRider->targetBuoy].posZ + 80.0f * gAiAfterLine.dirX,
                                          gAiRoute[gAiRider->afterBuoy].posX, gAiRoute[gAiRider->afterBuoy].posZ) == -1) {
                            gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                            Ai_UpdateTargetNeighbors();
                        }
                        break;
                    case 1:
                        if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->targetBuoy].posX - 80.0f * gAiAfterLine.dirZ,
                                          gAiRoute[gAiRider->targetBuoy].posZ + 80.0f * gAiAfterLine.dirX,
                                          gAiRoute[gAiRider->afterBuoy].posX + 300.0f * gAiAfterLine.dirZ,
                                          gAiRoute[gAiRider->afterBuoy].posZ - 300.0f * gAiAfterLine.dirX) == -1) {
                            gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                            Ai_UpdateTargetNeighbors();
                        }
                        break;
                    case 2:
                    case 3:
                        if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->targetBuoy].posX - 80.0f * gAiAfterRightLine.dirZ,
                                          gAiRoute[gAiRider->targetBuoy].posZ + 80.0f * gAiAfterRightLine.dirX,
                                          gAiRoute[gAiRider->afterBuoy].rightX + 50.0f * gAiAfterRightLine.dirZ,
                                          gAiRoute[gAiRider->afterBuoy].rightZ - 50.0f * gAiAfterRightLine.dirX) == -1) {
                            gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                            Ai_UpdateTargetNeighbors();
                        }
                        break;
                }
            }
            break;
        case 2:
        case 3:
            if ((Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                               gAiRoute[gAiRider->afterBuoy].posX, gAiRoute[gAiRider->afterBuoy].posZ,
                               gAiRoute[gAiRider->targetBuoy].leftX - gAiRoute[gAiRider->targetBuoy].sideX * 120.0f,
                               gAiRoute[gAiRider->targetBuoy].leftZ - gAiRoute[gAiRider->targetBuoy].sideZ * 120.0f) == 1) &&
                (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                               gAiRoute[gAiRider->afterBuoy].posX, gAiRoute[gAiRider->afterBuoy].posZ,
                               gAiRoute[gAiRider->targetBuoy].rightX + gAiRoute[gAiRider->targetBuoy].sideX * 120.0f,
                               gAiRoute[gAiRider->targetBuoy].rightZ + gAiRoute[gAiRider->targetBuoy].sideZ * 120.0f) == -1)) {
                gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                Ai_UpdateTargetNeighbors();
            }
            break;
        case 4:
        case 8:
        case 9:
            if ((gAiTargetDistance < 500.0f) || ((gAiRider->targetLineDistance < 500) && (gAiTargetDistance < 1000.0f))) {
                gAiRider->targetBuoy = gAiRoute[gAiRider->targetBuoy].nextOnPath[gAiRider->character];
                Ai_UpdateTargetNeighbors();
            }
            break;
        default:
            break;
    }
    buoy = gAiRider->targetBuoy;
    if (gCourseID == SOUTHERN_ISLAND) {
        switch (gRaceRiders[gAiRider->index].lapCount) {
            case 0:
            case 1:
                while ((gAiRoute[buoy].type == 8) || (gAiRoute[buoy].type == 9)) {
                    buoy = gAiRider->targetBuoy = gAiRoute[buoy].nextOnPath[gAiRider->character];
                }
                Ai_UpdateTargetNeighbors();
                break;
            case 2:
                while (gAiRoute[buoy].type == 9) {
                    buoy = gAiRider->targetBuoy = gAiRoute[buoy].nextOnPath[gAiRider->character];
                }
                Ai_UpdateTargetNeighbors();
                break;
            case 3:
            default:
                while (gAiRoute[buoy].type == 8) {
                    buoy = gAiRider->targetBuoy = gAiRoute[buoy].nextOnPath[gAiRider->character];
                }
                Ai_UpdateTargetNeighbors();
                break;
        }
    }
}

/* Seen from (fromX, fromZ): 1 if b lies to the left of a, -1 if to the right.
   The second test for a zero distance has a mistake (z + z in place of z * z); it only matters for a point
   at the same place. */
s32 Ai_GetTurnSide(f32 fromX, f32 fromZ, f32 aX, f32 aZ, f32 bX, f32 bZ) {
    f32 toBX;
    f32 toBZ;
    f32 toAX;
    f32 toAZ;

    toAX = aX - fromX;
    toAZ = aZ - fromZ;
    if ((((toAX * toAX) + (toAZ * toAZ)) == 0.0f) || (toBX = bX - fromX, toBZ = bZ - fromZ, (((toBX * toBX) + toBZ + toBZ) == 0.0f))) {
        return -1;
    }
    if ((toAX * toBZ) < (toBX * toAZ)) {
        return 1;
    }
    return -1;
}

/* Is a ramp within 1500 units? It reads the first gRampCount objects and not the numbers in gRampObjects; that
   works because main/2C670 lists the ramps first. */
void Ai_CheckRampNear(void) {
    s32 i;
    f32 nearest;
    f32 dx;
    f32 dz;
    f32 distSq;

    nearest = 100000000.0f;
    for (i = 0; i < gRampCount; i++) {
        dx = gCourseObjects[i].posX - gAiCraft->posX;
        dz = gCourseObjects[i].posZ - gAiCraft->posZ;
        distSq = dx * dx + dz * dz;
        if (distSq < nearest) {
            nearest = distSq;
        }
    }
    if (nearest < 2250000.0f) {
        gAiRider->nearRamp = 1;
    } else {
        gAiRider->nearRamp = 0;
    }
}

/* Follow what happens to the craft: thrown off and climbing back, the direction of movement expected for the
   next frame, stuck, jumping off a ramp, near a ramp, near the player (inside the water that is simulated),
   and catching up after some time far behind the player, gAiCatchUpDelay. A rider that catches up does not
   feel the waves, except on Twilight City. */
void Ai_UpdateState(void) {
    f32 dx;
    f32 dz;

    switch (gAiCraft->anim) {
    case 23:
        gAiRider->remountState = 1;
        break;
    case 7:
        if (gAiRider->remountState == 1) {
            gAiRider->remountState = 2;
        }
        if ((gAiRider->remountState == 2) && (gAiCraft->animFrame >= 56)) {
            gAiRider->remountState = 3;
        }
        break;
    }
    gAiRider->predictedLevelX = gAiRider->predictedDirX = gAiCraft->moveDirX + (gAiCraft->moveDirX - gAiRider->lastMoveDirX);
    gAiRider->predictedDirY = gAiCraft->moveDirY + (gAiCraft->moveDirY - gAiRider->lastMoveDirY);
    gAiRider->predictedLevelZ = gAiRider->predictedDirZ = gAiCraft->moveDirZ + (gAiCraft->moveDirZ - gAiRider->lastMoveDirZ);
    Math_NormalizeXZ(&gAiRider->predictedLevelX, &gAiRider->predictedLevelZ);
    gAiRider->lastMoveDirX = gAiCraft->moveDirX;
    gAiRider->lastMoveDirY = gAiCraft->moveDirY;
    gAiRider->lastMoveDirZ = gAiCraft->moveDirZ;
    if ((gAiCraft->hitNormalX == 0.0f) && (gAiCraft->hitNormalY == 0.0f) && (gAiCraft->hitNormalZ == 0.0f)) {
    }
    if ((gAiCraft->controllable != 0) && (gAiCraft->frameSpeed * 1.8f < 30.0f)) {
        gAiRider->stuckFrames++;
    } else {
        gAiRider->stuckFrames = 0;
    }
    if (gAiCraft->onRamp != 0) {
        gAiRider->inRampJump = 1;
    }
    if (gAiCraft->inWater != 0) {
        gAiRider->inRampJump = 0;
    }
    Ai_CheckRampNear();
    dx = gAiCraft->posX - gWaterGrids.unk8;
    dz = gAiCraft->posZ - gWaterGrids.unkC;
    if (dx * dx + dz * dz > gWaterGrids.unk10) {
        gAiRider->nearPlayer = 0;
    } else {
        gAiRider->nearPlayer = 1;
    }
    if ((gRaceRiders[gPlayer1Craft].racePosition < gRaceRiders[gAiRider->index].racePosition) && (gAiRider->nearPlayer == 0)) {
        if (gAiRider->behindFrames < 1000) {
            gAiRider->behindFrames++;
        }
    } else {
        gAiRider->behindFrames = 0;
    }
    if ((gAiRider->index != 0) && (gPlayers == 1)) {
        if (gAiCatchUpDelay[gDifficulty][gAiRider->rivalRank] < gAiRider->behindFrames) {
            gAiRider->catchingUp = 1;
            gAiRider->feelsWaves = 0;
        } else {
            gAiRider->catchingUp = 0;
            gAiRider->feelsWaves = 1;
        }
    }
    if (gCourseID == TWILIGHT_CITY) {
        gAiRider->feelsWaves = 1;
    }
}

/* Is (x, z) inside the four points of areaCorners? Nothing sets their x and z, so the answer is always 0 and
   Ai_IsClosingOnRider never slows a rider down. */
s32 Ai_IsInArea(f32 x, f32 z) {
    Vtx *corners;

    corners = gEnvFrames[gFrameIndex].areaCorners;
    if ((Ai_GetTurnSide(corners[1].v.ob[0], corners[1].v.ob[2], corners[0].v.ob[0], corners[0].v.ob[2], x, z) == -1)
        && (Ai_GetTurnSide(corners[3].v.ob[0], corners[3].v.ob[2], corners[2].v.ob[0], corners[2].v.ob[2], x, z) == 1)
        && (Ai_GetTurnSide(corners[1].v.ob[0], corners[1].v.ob[2], corners[3].v.ob[0], corners[3].v.ob[2], x, z) == 1)
        && (Ai_GetTurnSide(corners[0].v.ob[0], corners[0].v.ob[2], corners[2].v.ob[0], corners[2].v.ob[2], x, z) == -1)) {
        return 1;
    }
    return 0;
}

/* Not used. It measures how far the craft will pass from the next buoy, but unk70 is 1 in every case. */
void func_80087304(void) {
    f32 distance;

    gAiRider->unk70 = 0;
    if ((gAiRider->nextType == 1) || (gAiRider->nextType == 0)) {
        if (gAiRider->nextDistance < 800) {
            distance = Ai_GetLineDistance(gAiRoute[gAiRider->nextBuoy].posX, gAiRoute[gAiRider->nextBuoy].posZ, gAiCraft->posX, gAiCraft->posZ, gAiCraft->posX + 256.0f * gAiCraft->moveDirX, gAiCraft->posZ + 256.0f * gAiCraft->moveDirZ);
            if (distance < 100.0f) {
            }
        }
    }
    gAiRider->unk70 = 1;
}

/* not used: distance between two riders on the map */
s32 Ai_GetRiderDistance(s32 riderA, s32 riderB) {
    struct Craft *a;
    struct Craft *b;
    f32 dx;
    f32 dz;

    a = &gCrafts[riderA];
    b = &gCrafts[riderB];
    dx = b->posX - a->posX;
    dz = b->posZ - a->posZ;
    return sqrtf(dx * dx + dz * dz);
}

/* If the player is exactly in the way, aim 60 units to one side. Not in the class EXPERT. */
void Ai_AvoidPlayer(void) {
    struct Craft *player;
    f32 dx;
    f32 dz;

    if (gDifficulty != 2) {
        player = &gCrafts[gPlayer1Craft];
        dx = player->posX - gAiCraft->posX;
        dz = player->posZ - gAiCraft->posZ;
        Math_NormalizeXZ(&dx, &dz);
        if (gAiAimLine.dirX * dx + gAiAimLine.dirZ * dz > 0.995) {
            if (gAiCraft->sideX * dx + gAiCraft->sideZ * dz > 0.0f) {
                gAiAimLine.toX = player->posX - 60.0f * gAiCraft->sideX;
                gAiAimLine.toZ = player->posZ - 60.0f * gAiCraft->sideZ;
            } else {
                gAiAimLine.toX = player->posX + 60.0f * gAiCraft->sideX;
                gAiAimLine.toZ = player->posZ + 60.0f * gAiCraft->sideZ;
            }
            Ai_MeasureLine(&gAiAimLine);
        }
    }
}

/* Do a stunt in a jump on Dolphin Park: stuntWest within 2000 units of (-1142, 4199), stuntEast within 2000 units
   of (1441, 3619). 0 is none, 1 a back flip, 2 and 3 a roll to one side or the other. A roll starts with the
   stick to one side low on the ramp and goes on with the stick to the other side. The stick is let go after
   two turns. unk16F4 asks the craft for a stunt directly. */
void Ai_DoRampStunt(s32 stuntWest, s32 stuntEast) {
    if (gAiRider->inRampJump != 0) {
        if (SQ(gAiCraft->posX + 1142.0f) + SQ(gAiCraft->posZ - 4199.0f) < 4000000.0f) {
            switch (stuntWest) {
            case 0:
                break;
            case 1:
                switch (gAiRider->rampState) {
                case 1:
                    gAiCraft->wantedStunt = 5;
                    gAiCraft->contStickX = 0;
                    gAiCraft->contStickY = -70;
                    break;
                case 2:
                    gAiCraft->contStickX = 0;
                    gAiCraft->contStickY = -70;
                    if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                        gAiCraft->contStickX = 0;
                        gAiCraft->contStickY = 0;
                    }
                    break;
                }
                break;
            case 2:
                if ((gAiCraft->onRamp != 0) && (gAiCraft->posY < 60.0f)) {
                    gAiCraft->contStickX = 70;
                }
                if (((gAiCraft->onRamp != 0) && (gAiCraft->posY > 60.0f)) || ((gAiRider->inRampJump != 0) && (gAiCraft->onRamp == 0) && (gAiCraft->inWater == 0))) {
                    gAiCraft->contStickX = -70;
                }
                if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                    gAiCraft->contStickX = 0;
                }
                break;
            case 3:
                if ((gAiCraft->onRamp != 0) && (gAiCraft->posY < 60.0f)) {
                    gAiCraft->contStickX = -70;
                }
                if (((gAiCraft->onRamp != 0) && (gAiCraft->posY > 60.0f)) || ((gAiRider->inRampJump != 0) && (gAiCraft->onRamp == 0) && (gAiCraft->inWater == 0))) {
                    gAiCraft->contStickX = 70;
                }
                if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                    gAiCraft->contStickX = 0;
                }
                break;
            }
        } else {
            if (SQ(gAiCraft->posX - 1441.0f) + SQ(gAiCraft->posZ - 3619.0f) < 4000000.0f) {
                switch (stuntEast) {
                case 0:
                    break;
                case 1:
                    switch (gAiRider->rampState) {
                    case 1:
                        gAiCraft->wantedStunt = 5;
                        gAiCraft->contStickX = 0;
                        gAiCraft->contStickY = -70;
                        break;
                    case 2:
                        gAiCraft->contStickX = 0;
                        gAiCraft->contStickY = -70;
                        if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                            gAiCraft->contStickX = 0;
                            gAiCraft->contStickY = 0;
                        }
                        break;
                    }
                    break;
                case 2:
                    if ((gAiCraft->onRamp != 0) && (gAiCraft->posY < 60.0f)) {
                        gAiCraft->contStickX = 70;
                    }
                    if (((gAiCraft->onRamp != 0) && (gAiCraft->posY > 60.0f)) || ((gAiRider->inRampJump != 0) && (gAiCraft->onRamp == 0) && (gAiCraft->inWater == 0))) {
                        gAiCraft->contStickX = -70;
                    }
                    if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                        gAiCraft->contStickX = 0;
                    }
                    break;
                case 3:
                    if ((gAiCraft->onRamp != 0) && (gAiCraft->posY < 60.0f)) {
                        gAiCraft->contStickX = -70;
                    }
                    if (((gAiCraft->onRamp != 0) && (gAiCraft->posY > 60.0f)) || ((gAiRider->inRampJump != 0) && (gAiCraft->onRamp == 0) && (gAiCraft->inWater == 0))) {
                        gAiCraft->contStickX = 70;
                    }
                    if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                        gAiCraft->contStickX = 0;
                    }
                    break;
                }
            }
        }
    }
}

/* Stunts of the title sequence on Dolphin Park, which has three sets (gDemoNumber), and of the stunt mode
   (gGameMode is 11) on Sunny Beach: one when the next buoy becomes 7, one when it becomes 13, and a roll on the ramps. */
void Ai_UpdateStunts(void) {
    static s32 sLastBuoy = 0; /* D_800D9874 */

    if (gAiCraft->inWater != 0) {
        gAiRider->rampState = 0;
    }
    if (gAiRider->rampState == 1) {
        gAiRider->rampState = 2;
    }
    if ((gAiCraft->onRamp != 0) && (gAiCraft->inWater == 0)) {
        gAiRider->rampState = 1;
    }
    switch (gCourseID) {
    case DOLPHIN_PARK:
        switch (gDemoNumber) {
        case 0:
            if (gAiRider->index == 0) {
                Ai_DoRampStunt(3, 0);
            } else {
                Ai_DoRampStunt(0, 2);
            }
            break;
        case 1:
            if (gAiRider->index == 0) {
                Ai_DoRampStunt(1, 0);
            } else {
                Ai_DoRampStunt(0, 3);
            }
            break;
        case 2:
            if (gAiRider->index == 0) {
                Ai_DoRampStunt(2, 0);
            } else {
                Ai_DoRampStunt(0, 1);
            }
            break;
        }
        break;
    case SUNNY_BEACH:
        if (gGameMode == 11) {
            if ((gRaceRiders[gAiRider->index].aiNextBuoy == 7) && (sLastBuoy != gRaceRiders[gAiRider->index].aiNextBuoy)) {
                gAiCraft->wantedStunt = 2;
                gAiCraft->contStickY = -70;
            }
            if ((gRaceRiders[gAiRider->index].aiNextBuoy == 13) && (sLastBuoy != gRaceRiders[gAiRider->index].aiNextBuoy)) {
                gAiCraft->wantedStunt = 1;
                gAiCraft->contStickY = 70;
            }
            if ((gAiCraft->onRamp != 0) && (gAiCraft->posY < 60.0f)) {
                gAiCraft->contStickX = -70;
            }
            if (((gAiCraft->onRamp != 0) && (gAiCraft->posY > 60.0f)) || ((gAiRider->inRampJump != 0) && (gAiCraft->onRamp == 0) && (gAiCraft->inWater == 0))) {
                gAiCraft->contStickX = 70;
            }
            if ((gAiCraft->flips == 2) && (gAiCraft->upY > 0.5)) {
                gAiCraft->contStickX = 0;
            }
        }
        break;
    }
    sLastBuoy = gRaceRiders[gAiRider->index].aiNextBuoy;
}
