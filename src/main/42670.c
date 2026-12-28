#include "common.h"

struct Craft {
    char pad0[0x44];
    f32 posX;
    f32 posY;
    f32 posZ;
};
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
    s32 unk60;
    s32 maxSteerAngle;
    s32 steerSine;
    s32 nearTarget;
};
s32 Ai_AimAtTarget(s32 near);
extern f32 gAiTargetDistance;
extern struct AiRider *gAiRider;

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
    char pad88[0x34];
    s32 isHidden;
    char padC0[0x44];
};
extern struct Buoy *gAiRoute;
struct AiLine {
    f32 fromX;
    f32 fromZ;
    f32 toX;
    f32 toZ;
    f32 dirX;
    f32 dirZ;
    f32 length;
};
/* .bss, 0x801C4000-0x801C40FF: eight lines on the course, each from (unk0, unk4) to (unk8, unkC).
   gAiTargetDistance is gAiTargetLine.unk18 (undefined_syms.txt). */
struct AiLine gAiAimLine;
struct AiLine gAiLegLine;
struct AiLine gAiTargetLine;
struct AiLine gAiAfterLine;
struct AiLine gAiAfterLeftLine;
struct AiLine gAiAfterRightLine;
struct AiLine gAiNextLegLine;
struct AiLine gAiNextLine;
extern struct Craft *gAiCraft;
void Ai_UpdateLines(void);
void Ai_UpdateAim(void);
void Ai_MeasureLine(struct AiLine *line);
void Math_NormalizeXZ(f32 *x, f32 *z);
void Ai_MeasureCorner(void);
f32 Ai_GetLineDistance(f32 x, f32 z, f32 aX, f32 aZ, f32 bX, f32 bZ);

/* measure every line between the craft and the buoys around it */
void Ai_UpdateLines(void) {
    f32 dx;
    f32 dz;

    gAiLegLine.fromX = gAiRoute[gAiRider->beforeBuoy].posX;
    gAiLegLine.fromZ = gAiRoute[gAiRider->beforeBuoy].posZ;
    gAiLegLine.toX = gAiRoute[gAiRider->targetBuoy].posX;
    gAiLegLine.toZ = gAiRoute[gAiRider->targetBuoy].posZ;
    Ai_MeasureLine(&gAiLegLine);
    gAiTargetLine.fromX = gAiCraft->posX;
    gAiTargetLine.fromZ = gAiCraft->posZ;
    gAiTargetLine.toX = gAiRoute[gAiRider->targetBuoy].posX;
    gAiTargetLine.toZ = gAiRoute[gAiRider->targetBuoy].posZ;
    Ai_MeasureLine(&gAiTargetLine);
    gAiAfterLine.fromX = gAiCraft->posX;
    gAiAfterLine.fromZ = gAiCraft->posZ;
    gAiAfterLine.toX = gAiRoute[gAiRider->afterBuoy].posX;
    gAiAfterLine.toZ = gAiRoute[gAiRider->afterBuoy].posZ;
    Ai_MeasureLine(&gAiAfterLine);
    gAiAfterLeftLine.fromX = gAiCraft->posX;
    gAiAfterLeftLine.fromZ = gAiCraft->posZ;
    gAiAfterLeftLine.toX = gAiRoute[gAiRider->afterBuoy].leftX - gAiRoute[gAiRider->afterBuoy].sideX * 50.0f;
    gAiAfterLeftLine.toZ = gAiRoute[gAiRider->afterBuoy].leftZ - gAiRoute[gAiRider->afterBuoy].sideZ * 50.0f;
    Ai_MeasureLine(&gAiAfterLeftLine);
    gAiAfterRightLine.fromX = gAiCraft->posX;
    gAiAfterRightLine.fromZ = gAiCraft->posZ;
    gAiAfterRightLine.toX = gAiRoute[gAiRider->afterBuoy].rightX + gAiRoute[gAiRider->afterBuoy].sideX * 50.0f;
    gAiAfterRightLine.toZ = gAiRoute[gAiRider->afterBuoy].rightZ + gAiRoute[gAiRider->afterBuoy].sideZ * 50.0f;
    Ai_MeasureLine(&gAiAfterRightLine);
    gAiNextLegLine.fromX = gAiRoute[gAiRider->targetBuoy].posX + gAiRoute[gAiRider->targetBuoy].passX * 50.0f;
    gAiNextLegLine.fromZ = gAiRoute[gAiRider->targetBuoy].posZ + gAiRoute[gAiRider->targetBuoy].passZ * 50.0f;
    gAiNextLegLine.toX = gAiRoute[gAiRider->afterBuoy].posX + gAiRoute[gAiRider->afterBuoy].passX * 50.0f;
    gAiNextLegLine.toZ = gAiRoute[gAiRider->afterBuoy].posZ + gAiRoute[gAiRider->afterBuoy].passZ * 50.0f;
    Ai_MeasureLine(&gAiNextLegLine);
    gAiNextLine.fromX = gAiCraft->posX;
    gAiNextLine.fromZ = gAiCraft->posZ;
    gAiNextLine.toX = gAiRoute[gAiRider->nextBuoy].posX;
    gAiNextLine.toZ = gAiRoute[gAiRider->nextBuoy].posZ;
    Ai_MeasureLine(&gAiNextLine);
    gAiRider->nextLineDistance = Ai_GetLineDistance(gAiCraft->posX, gAiCraft->posZ, gAiRoute[gAiRider->nextBuoy].posX, gAiRoute[gAiRider->nextBuoy].posZ, gAiRoute[gAiRider->nextBuoy].posX + gAiRoute[gAiRider->nextBuoy].sideX * 256.0f, gAiRoute[gAiRider->nextBuoy].posZ + gAiRoute[gAiRider->nextBuoy].sideZ * 256.0f);
    gAiRider->targetLineDistance = Ai_GetLineDistance(gAiCraft->posX, gAiCraft->posZ, gAiRoute[gAiRider->targetBuoy].posX, gAiRoute[gAiRider->targetBuoy].posZ, gAiRoute[gAiRider->targetBuoy].posX + gAiRoute[gAiRider->targetBuoy].sideX * 256.0f, gAiRoute[gAiRider->targetBuoy].posZ + gAiRoute[gAiRider->targetBuoy].sideZ * 256.0f);
    dx = gAiRoute[gAiRider->targetBuoy].posX - gAiRoute[gAiRider->beforeBuoy].posX;
    dz = gAiRoute[gAiRider->targetBuoy].posZ - gAiRoute[gAiRider->beforeBuoy].posZ;
    gAiRider->legLength = sqrtf(dx * dx + dz * dz);
    dx = gAiRoute[gAiRider->nextBuoy].posX - gAiCraft->posX;
    dz = gAiRoute[gAiRider->nextBuoy].posZ - gAiCraft->posZ;
    gAiRider->nextDistance = sqrtf(dx * dx + dz * dz);
    gAiRider->targetSide = Ai_GetTurnSide(gAiRoute[gAiRider->targetBuoy].posX, gAiRoute[gAiRider->targetBuoy].posZ, gAiRoute[gAiRider->targetBuoy].posX + gAiRoute[gAiRider->targetBuoy].dirX * 256.0f, gAiRoute[gAiRider->targetBuoy].posZ + gAiRoute[gAiRider->targetBuoy].dirZ * 256.0f, gAiCraft->posX, gAiCraft->posZ);
}

/* within 600 units of the target buoy, or of the line across the course at it, aim for a point nearer to it */
void Ai_UpdateAim(void) {
    if ((gAiRider->targetLineDistance < 0x258) || (gAiTargetDistance < 600.0f)) {
        gAiRider->nearTarget = 1;
    } else {
        gAiRider->nearTarget = 0;
    }
    Ai_AimAtTarget(gAiRider->nearTarget);
}

/* Choose the point to steer at: beside the target buoy, on the side where it has to be passed. `along` is counted
   along the line from the craft to the buoy, `beside` across it. At a gate (types 2 and 3) the point is 120
   units inside the post nearer to the next buoy, or the middle.
   In the two last cases for a gate the z part uses unk78 where unk7C would be right. */
s32 Ai_AimAtTarget(s32 near) {
    f32 along;
    f32 beside;

    if (near != 0) {
        along = 120.0f;
        beside = 120.0f;
    } else {
        along = -50.0f;
        beside = 250.0f;
    }
    gAiAimLine.fromX = gAiCraft->posX;
    gAiAimLine.fromZ = gAiCraft->posZ;
    gAiAimLine.toX = gAiRoute[gAiRider->targetBuoy].posX;
    gAiAimLine.toZ = gAiRoute[gAiRider->targetBuoy].posZ;
    switch (gAiRider->targetType) {
        case 0:
            if (gAiRoute[gAiRider->targetBuoy].isHidden != 0) {
                gAiAimLine.toX += 120.0f * gAiTargetLine.dirX - 200.0f * gAiTargetLine.dirZ;
                gAiAimLine.toZ += 120.0f * gAiTargetLine.dirZ + 200.0f * gAiTargetLine.dirX;
            } else {
                gAiAimLine.toX += along * gAiTargetLine.dirX - beside * gAiTargetLine.dirZ - 0 * gAiNextLegLine.dirX;
                gAiAimLine.toZ += along * gAiTargetLine.dirZ + beside * gAiTargetLine.dirX - 0 * gAiNextLegLine.dirZ;
            }
            break;
        case 1:
            if (gAiRoute[gAiRider->targetBuoy].isHidden != 0) {
                gAiAimLine.toX += 120.0f * gAiTargetLine.dirX + 200.0f * gAiTargetLine.dirZ;
                gAiAimLine.toZ += 120.0f * gAiTargetLine.dirZ - 200.0f * gAiTargetLine.dirX;
            } else {
                gAiAimLine.toX += along * gAiTargetLine.dirX + beside * gAiTargetLine.dirZ - 0 * gAiNextLegLine.dirX;
                gAiAimLine.toZ += along * gAiTargetLine.dirZ - beside * gAiTargetLine.dirX - 0 * gAiNextLegLine.dirZ;
            }
            break;
        case 2:
        case 3:
            if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                              gAiRoute[gAiRider->targetBuoy].rightX + gAiRoute[gAiRider->targetBuoy].sideX * 120.0f,
                              gAiRoute[gAiRider->targetBuoy].rightZ + gAiRoute[gAiRider->targetBuoy].sideZ * 120.0f,
                              gAiRoute[gAiRider->afterBuoy].posX, gAiRoute[gAiRider->afterBuoy].posZ) == -1) {
                gAiAimLine.toX = gAiRoute[gAiRider->targetBuoy].rightX + gAiRoute[gAiRider->targetBuoy].sideX * 120.0f;
                gAiAimLine.toZ = gAiRoute[gAiRider->targetBuoy].rightZ + gAiRoute[gAiRider->targetBuoy].sideZ * 120.0f;
            } else if (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                     gAiRoute[gAiRider->targetBuoy].leftX - gAiRoute[gAiRider->targetBuoy].sideX * 120.0f,
                                     gAiRoute[gAiRider->targetBuoy].leftZ - gAiRoute[gAiRider->targetBuoy].sideZ * 120.0f,
                                     gAiRoute[gAiRider->afterBuoy].posX, gAiRoute[gAiRider->afterBuoy].posZ) == 1) {
                gAiAimLine.toX = gAiRoute[gAiRider->targetBuoy].leftX - gAiRoute[gAiRider->targetBuoy].sideX * 120.0f;
                gAiAimLine.toZ = gAiRoute[gAiRider->targetBuoy].leftZ - gAiRoute[gAiRider->targetBuoy].sideZ * 120.0f;
            } else if (gAiRider->nextBuoy != gAiRider->targetBuoy) {
                if ((gAiRider->beforeType == 0) &&
                    (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                   gAiRoute[gAiRider->beforeBuoy].posX - 50.0f * gAiTargetLine.dirZ,
                                   gAiRoute[gAiRider->beforeBuoy].posZ + 50.0f * gAiTargetLine.dirX,
                                   gAiRoute[gAiRider->targetBuoy].posX, gAiRoute[gAiRider->targetBuoy].posZ) == 1)) {
                    gAiAimLine.toX = gAiRoute[gAiRider->targetBuoy].rightX + gAiRoute[gAiRider->targetBuoy].sideX * 120.0f;
                    gAiAimLine.toZ = gAiRoute[gAiRider->targetBuoy].rightZ + gAiRoute[gAiRider->targetBuoy].sideX * 120.0f;
                } else if ((gAiRider->beforeType == 1) &&
                           (Ai_GetTurnSide(gAiCraft->posX, gAiCraft->posZ,
                                          gAiRoute[gAiRider->beforeBuoy].posX + 50.0f * gAiTargetLine.dirZ,
                                          gAiRoute[gAiRider->beforeBuoy].posZ - 50.0f * gAiTargetLine.dirX,
                                          gAiRoute[gAiRider->targetBuoy].posX, gAiRoute[gAiRider->targetBuoy].posZ) == -1)) {
                    gAiAimLine.toX = gAiRoute[gAiRider->targetBuoy].leftX - gAiRoute[gAiRider->targetBuoy].sideX * 120.0f;
                    gAiAimLine.toZ = gAiRoute[gAiRider->targetBuoy].leftZ - gAiRoute[gAiRider->targetBuoy].sideX * 120.0f;
                }
            }
            break;
        case 4:
            break;
    }
    Ai_MeasureLine(&gAiAimLine);
}

/* work out the direction and the length of a line from its two ends */
void Ai_MeasureLine(struct AiLine *line) {
    f32 length;
    f32 x;
    f32 z;

    x = line->toX - line->fromX;
    z = line->toZ - line->fromZ;
    line->dirX = x;
    line->dirZ = z;
    length = x * x + z * z;
    line->length = length;
    if (0.0f != length) {
        length = sqrtf(line->length);
        line->length = length;
        line->dirX /= length;
        line->dirZ /= length;
    }
}

/* scale (x, z) to length 1 */
void Math_NormalizeXZ(f32 *x, f32 *z) {
    f32 length;

    length = *x * *x + *z * *z;
    if (0.0f != length) {
        length = 1.0f / sqrtf(length);
        *x *= length;
        *z *= length;
    }
}

/* not used: how sharp the corner at the target buoy is */
void Ai_MeasureCorner(void) {
    f32 toTargetX;
    f32 toTargetZ;
    f32 legX;
    f32 legZ;
    f32 sine;
    f32 cosineSq;

    toTargetX = gAiRoute[gAiRider->targetBuoy].posX - gAiCraft->posX;
    toTargetZ = gAiRoute[gAiRider->targetBuoy].posZ - gAiCraft->posZ;
    legX = gAiRoute[gAiRider->afterBuoy].posX - gAiRoute[gAiRider->targetBuoy].posX;
    legZ = gAiRoute[gAiRider->afterBuoy].posZ - gAiRoute[gAiRider->targetBuoy].posZ;
    Math_NormalizeXZ(&toTargetX, &toTargetZ);
    Math_NormalizeXZ(&legX, &legZ);
    sine = toTargetX * legZ - legX * toTargetZ;
    if (gAiRider->targetType == 0) {
        sine *= -1.0f;
    }
    if (sine < 0.0f) {
        sine = 0.0f;
    }
    cosineSq = 1.0f - sine * sine;
    if (sine * sine > 1.0f) {
        cosineSq = 0.0f;
    }
    gAiRider->cornerAngle = Math_Acos(sqrtf(cosineSq));
}

/* distance of the point (x, z) from the straight line through a and b */
f32 Ai_GetLineDistance(f32 x, f32 z, f32 aX, f32 aZ, f32 bX, f32 bZ) {
    f32 distance;
    f32 slope;
    f32 above;
    f32 minusOne;
    f32 offset;
    f32 length;

    if (aX == bX) {
        if (x >= aX) {
            distance = x - aX;
        } else {
            distance = -(x - aX);
        }
        return distance;
    }
    slope = (bZ - aZ) / (bX - aX);
    minusOne = -1.0f;
    length = sqrtf(slope * slope + minusOne * minusOne);
    offset = aZ - slope * aX;
    above = slope * x + minusOne * z + offset;
    if (above >= 0.0f) {
        distance = above;
    } else {
        distance = -above;
    }
    return distance / length;
}
