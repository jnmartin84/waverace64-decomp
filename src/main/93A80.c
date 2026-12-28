#include "common.h"

/* Times and points of stunt mode. Data only. */

/* seconds granted for each part of a course, read by main/2FB10; there are nine courses */
u8 gStuntTimeLimits[12][4] = {
    { 15, 15, 15, 15 },
    { 15, 15, 15, 10 },
    { 15, 15, 10, 10 },
    { 20, 15, 15, 15 },
    { 15, 15, 15, 15 },
    { 15, 25, 10, 15 },
    { 20, 15, 15, 15 },
    { 20, 15, 20, 15 },
    { 20, 20, 20, 20 },
    { 20, 20, 20, 20 },
    { 20, 20, 20, 20 },
    { 20, 20, 20, 20 },
};

/* points for a ring, and how many more for each one after it in the right order (main/24B00) */
s32 gRingPoints = 50;
s32 gRingStreakPoints = 50;

/* points for each tenth of a second left (main/2FB10) */
s32 gTimePoints = 5;

/* Points for the tricks, chosen by Stunt_UpdateRider (main/2FB10). Handstand: at its start, and for each update after
   that; riding backwards: the same two; each update of a roll; each update of a backflip; standing on the seat: start,
   each update, and the somersault that ends it; dive: start and each update. */
s32 gTrickPoints[11] = { 250, 1, 500, 1, 30, 30, 100, 1, 400, 500, 30 };
