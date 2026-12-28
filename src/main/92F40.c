#include "common.h"

/*
 * The waves of the nine courses, for every mode that 93380.c and 936F0.c do not cover. Data only.
 * Course_Load (main/2C670) reaches the lists through gWaveLineLists and gWaveTrainLists and copies them into
 * gWaveLines and gWaveTrains, eight records at most. A direction of -1 ends a list.
 */

/* a straight line on which the water is held at a height, or raised and lowered as a sine wave */
struct SwellRecord {
    /* 0x0 */ s16 x;                                /* first point */
    /* 0x2 */ s16 z;
    /* 0x4 */ s16 direction;                        /* in degrees */
    /* 0x6 */ s16 length;                           /* one point of the line for every 64 */
    /* 0x8 */ s16 amplitude;
    /* 0xA */ s16 period;                           /* frames */
    /* 0xC */ s16 oscillates;                       /* 0: the height stays the same */
}; /* size = 0xE */

/* waves that run through a patch of the water */
struct TrainRecord {
    /* 0x00 */ s16 x;                               /* first point */
    /* 0x02 */ s16 z;
    /* 0x04 */ s16 crestDirection;                  /* direction from crest to crest in degrees */
    /* 0x06 */ s16 pointDirection;                  /* direction along a crest in degrees */
    /* 0x08 */ s16 amplitude;
    /* 0x0A */ s16 pointCount;
    /* 0x0C */ s16 crestCount;
    /* 0x0E */ s16 phaseStep;
    /* 0x10 */ s16 speed;
    /* 0x12 */ s16 period;
    /* 0x14 */ s16 phaseMin;                        /* first and last phase with a wave */
    /* 0x16 */ s16 phaseMax;
    /* 0x18 */ s16 skipFlags;                       /* when to leave it out: bit gDifficulty, or bit 3 if gReverseCourses or gForceReverseLists is set */
}; /* size = 0x1A */

struct SwellRecord gSwellsDolphinPark[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsSunnyBeach[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsSunsetBay[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsMarineFortress[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsDrakeLake[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsPortBlue[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsTwilightCity[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsSouthernIsland[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gSwellsGlacierCoast[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};

struct TrainRecord gTrainsDolphinPark[4] = {
    { 1900, 5000, 135, 45, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { 1000, 2500, 135, 45, 60, 32, 32, 64, 16, 2, 0, 1, 0 },
    { -5300, 3600, 135, 45, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsSunnyBeach[4] = {
    { -2800, -2800, 45, 315, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { 2200, -2800, 45, 315, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -5000, 450, 90, 340, 60, 32, 36, 64, 40, 2, 0, 1, 6 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsSunsetBay[6] = {
    { 1000, 500, 270, 180, 60, 16, 14, 64, 16, 2, 0, 1, 0 },
    { 900, -500, 270, 180, 60, 16, 14, 64, 24, 2, 0, 1, 0 },
    { 800, -1500, 270, 180, 60, 16, 14, 64, 32, 2, 0, 1, 0 },
    { -3650, 2500, 180, 70, 40, 28, 32, 64, 24, 2, 0, 2, 0 },
    { -1000, 4800, 110, 20, 60, 32, 50, 64, 24, 2, 0, 1, 1 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsMarineFortress[7] = {
    { -3400, -3000, 30, 300, 75, 32, 32, 64, 40, 4, 0, 1, 0 },
    { 1475, -2000, 315, 225, 60, 32, 32, 64, 40, 8, 0, 2, 0 },
    { 2875, -1300, 315, 225, 60, 32, 32, 64, 40, 8, 0, 2, 0 },
    { 3400, 1000, 315, 225, 40, 32, 32, 64, 16, 4, 0, 2, 0 },
    { -2100, 925, 105, 15, 60, 16, 32, 64, 16, 4, 0, 1, 0 },
    { -2885, 2685, 165, 75, 60, 16, 32, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsDrakeLake[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsPortBlue[4] = {
    { -4500, -5500, 45, 315, 50, 32, 32, 64, 40, 6, 0, 2, 0 },
    { -2250, 3300, 210, 120, 40, 32, 32, 64, 40, 4, 0, 2, 0 },
    { -5500, 5500, 160, 70, 60, 32, 24, 64, 24, 2, 0, 1, 3 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsTwilightCity[3] = {
    { 5000, -1700, 225, 135, 60, 40, 32, 64, 40, 2, 0, 1, 0 },
    { 2800, 5300, 200, 110, 40, 32, 40, 96, 24, 2, 0, 2, 11 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsSouthernIsland[6] = {
    { 3000, 5000, 180, 120, 60, 24, 34, 64, 32, 2, 0, 1, 0 },
    { 400, -6000, 20, 290, 40, 28, 32, 96, 24, 2, 0, 2, 14 },
    { -2200, 3000, 210, 120, 60, 24, 45, 96, 24, 4, 0, 2, 1 },
    { -100, -4100, 315, 250, 60, 32, 50, 64, 32, 2, 0, 1, 1 },
    { -600, -4000, 315, 250, 60, 32, 40, 64, 32, 2, 0, 1, 14 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gTrainsGlacierCoast[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
