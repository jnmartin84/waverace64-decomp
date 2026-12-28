#include "common.h"

/*
 * The waves of the nine courses while gGameMode is 11 and gScreen is not 8. Data only. Course_Load
 * (main/2C670) reaches the lists through gWaveLineListsStunt and gWaveTrainListsStunt; main/92F40 describes the records.
 */

struct SwellSetup {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 z;
    /* 0x4 */ s16 direction;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ s16 unkC;
}; /* size = 0xE */

struct WaveTrainSetup {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 z;
    /* 0x04 */ s16 direction;
    /* 0x06 */ s16 crestDirection;
    /* 0x08 */ s16 amplitude;
    /* 0x0A */ s16 pointCount;
    /* 0x0C */ s16 crestCount;
    /* 0x0E */ s16 phaseStep;
    /* 0x10 */ s16 speed;
    /* 0x12 */ s16 period;
    /* 0x14 */ s16 phaseMin;
    /* 0x16 */ s16 phaseMax;
    /* 0x18 */ s16 leaveOut;
}; /* size = 0x1A */

struct SwellSetup gStuntSwellsDolphinPark[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsSunnyBeach[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsSunsetBay[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsMarineFortress[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsDrakeLake[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsPortBlue[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsTwilightCity[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsSouthernIsland[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};
struct SwellSetup gStuntSwellsGlacierCoast[1] = {
    { -1, -1, -1, -1, -1, -1, -1 },
};

struct WaveTrainSetup gStuntWavesDolphinPark[4] = {
    { 1700, 3400, 225, 135, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -800, 3900, 225, 135, 60, 32, 32, 64, 16, 2, 0, 1, 0 },
    { -7000, -1600, 135, 45, 60, 32, 40, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesSunnyBeach[3] = {
    { -2800, -2800, 45, 315, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { 2200, -2800, 45, 315, 60, 32, 32, 64, 16, 4, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesSunsetBay[4] = {
    { 1000, 500, 270, 180, 60, 16, 14, 64, 16, 2, 0, 1, 0 },
    { 900, -500, 270, 180, 60, 16, 14, 64, 24, 2, 0, 1, 0 },
    { 800, -1500, 270, 180, 60, 16, 14, 64, 32, 2, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesMarineFortress[5] = {
    { -3400, 3300, 30, 300, 40, 32, 32, 64, 40, 4, 0, 1, 0 },
    { -3400, -3000, 30, 300, 75, 32, 32, 64, 40, 4, 0, 1, 0 },
    { 2875, -1300, 315, 225, 60, 32, 32, 64, 40, 8, 0, 2, 0 },
    { 3400, 1000, 315, 225, 40, 32, 32, 64, 16, 4, 0, 2, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesDrakeLake[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesPortBlue[3] = {
    { -4500, -5500, 45, 315, 50, 32, 32, 64, 40, 6, 0, 2, 0 },
    { -2250, 3300, 210, 120, 40, 32, 32, 64, 40, 4, 0, 2, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesTwilightCity[3] = {
    { 1700, 7800, 225, 135, 35, 32, 32, 64, 32, 2, 0, 1, 0 },
    { -3000, 4500, 45, 315, 35, 32, 32, 64, 32, 2, 0, 1, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesSouthernIsland[5] = {
    { 5800, -3500, 315, 225, 60, 32, 32, 64, 16, 2, 0, 2, 0 },
    { -1600, -5200, 45, 315, 60, 32, 32, 64, 16, 2, 0, 1, 0 },
    { -4500, 1300, 135, 45, 60, 24, 24, 64, 16, 2, 0, 2, 0 },
    { -2900, 3100, 135, 45, 60, 16, 24, 64, 16, 2, 0, 2, 0 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
struct WaveTrainSetup gStuntWavesGlacierCoast[1] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};
