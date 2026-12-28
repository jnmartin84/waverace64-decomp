#include "common.h"
#include "course.h"

/*
 * Math_Rand returns an unsigned random number, so the sign test never holds and only its first
 * call is left in the code: each ABS(Math_Rand()) is two calls.
 */
#define ABS(x) ((x) < 0 ? -(x) : (x))

struct AiRider {
    s32 index;
    s32 character;
    s32 nextBuoy;
    s32 nextType;
    s32 targetBuoy;
    s32 afterBuoy;
    s32 beforeBuoy;
    s32 targetType;
    s32 afterType;
    s32 beforeType;
    s32 cornerAngle;
    s32 nextLineDistance;
    s32 targetLineDistance;
    s32 legLength;
    s32 nextDistance;
    s32 targetSide;
    s32 facingAway;
    s32 unk44;
    s32 waveHeight;
    s32 waveHeightAhead;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 rivalRank;
    f32 unk60;
    f32 maxSteerAngle;
    s32 steerSine;
    s32 nearTarget;
    s32 unk70;
    s32 onMainRoute;
    s32 nearLitBuoy;
    s32 unk7C;
    s32 unk80[3];
    s32 remountState;
    s32 stuckFrames;
    s32 unk94;
    s32 nearRamp;
    s32 inRampJump;
    s32 landFrames;
    s32 nearPlayer;
    s32 lastSteer;
    s32 behindFrames;
    s32 catchingUp;
    s32 feelsWaves;
    s32 predictedDirX;
    s32 predictedDirY;
    s32 predictedDirZ;
    s32 lastMoveDirX;
    s32 lastMoveDirY;
    s32 lastMoveDirZ;
    s32 predictedLevelX;
    s32 predictedLevelZ;
    s32 guideFrames;
    s32 inGuideZone;
    s32 rampState;
    s32 unkE4;
};
/* .bss, 0x801C4100-0x801C415F */
s32 gRiderAtStartPlace[4];
s32 gRampCount;                                     /* number of entries in gRampObjects */
s32 gRampObjects[16];                                 /* 18 at most would fit before the next file */
extern s32 gRiderPositions[4];
extern s32 gRiders;
extern s32 gPlayer1Craft;

struct Environment {
    char pad0[0xC4];
    s32 floorTileS;
    s32 floorTileT;
    char padCC[0x3C];
    f32 blend;
};
struct RaceRider {
    char pad0[0x338];
    s32 championshipRank;
    char pad33C[0x3C];
};
extern struct Environment gEnvs;
extern struct RaceRider gRaceRiders[4];
extern s32 gWaterFloorTileS;
extern s32 gWaterFloorTileT;
extern s8 gEnvBlendOn;
extern s32 gAwardSunX;
extern s32 gAwardSunY;
extern s32 gAwardSunZ;
extern s32 gDifficulty;
extern s32 gCourseID;
extern u8 gCeremonyCutscenes[][4];
void Env_InitRace(void);

struct Craft {
    char pad0[0xB64];
    s32 statsRider;
    s32 riderId;
    char padB6C[0xBAC];
};
struct CourseObj {
    char pad0[0x4C];
    s32 type;
    char pad50[0x74];
};
struct EnvFrame {
    char pad0[0x2A0];
    Vtx unusedTriangle[3];
    Vtx areaCorners[4];
    char pad310[0x3320];
};
extern struct AiRider *gAiRider;
extern struct AiRider gAiRiders[4];
extern struct Craft *gAiCraft;
extern struct Craft gCrafts[4];
extern struct CourseObj gCourseObjects[];
extern struct EnvFrame gEnvFrames[2];
extern s32 gCourseObjectCount;
void Ai_ShuffleRivals(void);
void func_80088EA0(void);
void Ai_InitRiders(void);

/* called once when the game starts; empty */
void func_80088EA0(void) {
}

/* Give the riders other than the player the rival ranks 0, 1 and 2 in random order; 0 is the strongest.
   The second loop was meant for all riders but sets the same one each time. */
void Ai_ShuffleRivals(void) {
    s32 i;
    s32 rank;
    s32 rider;

    for (i = 0; i < gRiders; i++) {
        gRiderAtStartPlace[gRiderPositions[i]] = i;
    }
    for (i = 0; i < gRiders; i++) {
        gAiRider->unk60 = 1.0f;
    }
    for (i = 0; i < gRiders; i++) {
        gAiRider = &gAiRiders[i];
        gAiRider->rivalRank = -1;
    }
    rank = 0;
    for (i = 0; i < gRiders - 1; i++) {
        rider = (ABS(Math_Rand()) >> 8) & 3;
        gAiRider = &gAiRiders[rider];
        while ((gAiRider->rivalRank != -1) || (rider == gPlayer1Craft)) {
            rider = rider % gRiders + 1;
            gAiRider = &gAiRiders[rider];
        }
        gAiRider->rivalRank = rank;
        rank++;
    }
}

/* reset the computer riders for a race, and list the ramps of the course */
void Ai_InitRiders(void) {
    s32 i;
    s32 j;
    Vtx *vtx;
    Vtx *corners;
    Vtx *triangle;

    for (i = 0; i < 4; i++) {
        gAiCraft = &gCrafts[i];
        gAiRider = &gAiRiders[i];
        gAiRider->index = i;
        gAiRider->character = gAiCraft->riderId;
        gAiRider->onMainRoute = 1;
        gAiRider->remountState = 0;
        gAiRider->behindFrames = 0;
        gAiRider->catchingUp = 0;
        gAiRider->feelsWaves = 1;
        gAiRider->unk58 = 0;
        gAiRider->landFrames = 0;
        gAiRider->guideFrames = 0;
        gAiRider->inGuideZone = 0;
        switch (gAiCraft->statsRider) {
        case 0:
        case 1:
        case 2:
            gAiRider->maxSteerAngle = 32.0f;
            break;
        case 3:
            gAiRider->maxSteerAngle = 24.0f;
            break;
        }
    }
    Ai_ShuffleRivals();
    for (i = 0; i < 4; i++) {
        gAiRider = &gAiRiders[i];
        for (j = 0; j < 3; j++) {
            gAiRider->unk80[j] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (((ABS(Math_Rand()) >> 8) & 3) == 0) {
            gAiRider = &gAiRiders[(ABS(Math_Rand()) >> 8) & 3];
            gAiRider->unk80[i] = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        gAiRider = &gAiRiders[3];
    }
    for (j = 0; j < 2; j++) {
        triangle = gEnvFrames[j].unusedTriangle;
        corners = gEnvFrames[j].areaCorners;
        for (i = 0; i < 3; i++) {
            vtx = triangle; vtx += i;
            vtx->v.cn[0] = 255;
            vtx->v.cn[1] = 0;
            vtx->v.cn[2] = 0;
            vtx->v.cn[3] = 255;
        }
        for (i = 0; i < 4; i++) {
            vtx = corners; vtx += i;
            vtx->v.ob[1] = 0;
            vtx->v.cn[0] = 255;
            vtx->v.cn[1] = 255;
            vtx->v.cn[2] = 255;
        }
        gRampCount = 0;
        for (i = 0; i < gCourseObjectCount; i++) {
            if (gCourseObjects[i].type == 1) {
                gRampObjects[gRampCount] = i;
                gRampCount++;
            }
        }
    }
}

/* Riders, water floor and sky for a new race. Drake Lake starts in the fog. In the award scene the place of the
   sun depends on the scene (gCeremonyCutscenes). */
void Env_InitRace(void) {
    Ai_InitRiders();
    gWaterFloorTileS = gEnvs.floorTileS;
    gWaterFloorTileT = gEnvs.floorTileT;
    if (gCourseID == DRAKE_LAKE) {
        gEnvBlendOn = 1;
        gEnvs.blend = 0.0f;
    } else {
        gEnvBlendOn = 0;
    }
    switch (gCeremonyCutscenes[gDifficulty][gRaceRiders[gPlayer1Craft].championshipRank]) {
    case 143:
        gAwardSunX = 2386;
        gAwardSunY = 750;
        gAwardSunZ = 1100;
        break;
    case 144:
        gAwardSunX = 2386;
        gAwardSunY = 750;
        gAwardSunZ = 1100;
        break;
    case 145:
        gAwardSunX = 2386;
        gAwardSunY = 750;
        gAwardSunZ = 1100;
        break;
    case 146:
        gAwardSunX = 2386;
        gAwardSunY = 750;
        gAwardSunZ = 1100;
        break;
    case 147:
        gAwardSunX = 2386;
        gAwardSunY = 790;
        gAwardSunZ = 830;
        break;
    case 148:
        gAwardSunX = 2386;
        gAwardSunY = 790;
        gAwardSunZ = 830;
        break;
    case 149:
        gAwardSunX = 2386;
        gAwardSunY = 790;
        gAwardSunZ = 830;
        break;
    }
}
