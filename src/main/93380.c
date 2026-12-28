#include "common.h"

/*
 * The waves of the nine courses while gScreen is 8. Data only. Course_Load (main/2C670) reaches the
 * lists through gWaveLineListsRoundIntro and gWaveTrainListsRoundIntro; main/92F40 describes the records.
 */

struct SwellRecord {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 z;
    /* 0x4 */ s16 direction;
    /* 0x6 */ s16 length;
    /* 0x8 */ s16 amplitude;
    /* 0xA */ s16 period;
    /* 0xC */ s16 oscillates;
}; /* size = 0xE */

struct TrainRecord {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 z;
    /* 0x04 */ s16 crestDirection;
    /* 0x06 */ s16 pointDirection;
    /* 0x08 */ s16 amplitude;
    /* 0x0A */ s16 pointCount;
    /* 0x0C */ s16 crestCount;
    /* 0x0E */ s16 phaseStep;
    /* 0x10 */ s16 speed;
    /* 0x12 */ s16 period;
    /* 0x14 */ s16 phaseMin;
    /* 0x16 */ s16 phaseMax;
    /* 0x18 */ s16 skipFlags;
}; /* size = 0x1A */

struct SwellRecord gRoundIntroSwellsDolphinPark[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsSunnyBeach[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsSunsetBay[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsMarineFortress[2] = {
    { -3800, 4300, 60, 1500, 40, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsDrakeLake[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsPortBlue[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsTwilightCity[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsSouthernIsland[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellRecord gRoundIntroSwellsGlacierCoast[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};

struct TrainRecord gRoundIntroTrainsDolphinPark[4] = {
    { 1900, 5000, 135, 45, 30, 32, 32, 64, 16, 4, 0, 1, 0 },
    { 1000, 2500, 135, 45, 30, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -5300, 3600, 135, 45, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsSunnyBeach[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsSunsetBay[4] = {
    { 1000, 500, 270, 180, 60, 16, 14, 64, 16, 2, 0, 1, 0 },
    { 900, -500, 270, 180, 60, 16, 14, 64, 24, 2, 0, 1, 0 },
    { 800, -1500, 270, 180, 60, 16, 14, 64, 32, 2, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsMarineFortress[6] = {
    { -4100, -300, 315, 45, 60, 32, 16, 64, 40, 8, 0, 2, 0 },
    { 2875, -1300, 315, 225, 60, 32, 32, 64, 40, 8, 0, 2, 0 },
    { 3400, 1000, 315, 225, 40, 32, 32, 64, 16, 4, 0, 2, 0 },
    { -2100, 925, 105, 15, 60, 16, 32, 64, 16, 4, 0, 1, 0 },
    { -2885, 2685, 165, 75, 60, 16, 32, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsDrakeLake[2] = {
    { -2800, -2800, 45, 315, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsPortBlue[3] = {
    { -4500, -5500, 45, 315, 50, 32, 32, 64, 40, 6, 0, 2, 0 },
    { -2250, 3300, 210, 120, 40, 32, 32, 64, 40, 4, 0, 2, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsTwilightCity[3] = {
    { 1700, 7800, 225, 135, 35, 32, 32, 64, 32, 2, 0, 1, 0 },
    { -3000, 4500, 45, 315, 35, 32, 32, 64, 32, 2, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsSouthernIsland[3] = {
    { -4500, -2500, 135, 45, 50, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -5500, -6200, 270, 180, 60, 32, 32, 64, 32, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct TrainRecord gRoundIntroTrainsGlacierCoast[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
