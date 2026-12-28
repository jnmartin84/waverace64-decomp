#include "common.h"

/*
 * The debug messages of this file are in the ROM although nothing refers to them. With an empty
 * macro name the call becomes a parenthesised expression: IDO emits its strings and no code.
 */
#define DEBUG_PRINTF

struct SaveData {
    /* 0x000 */ u8 magic[2]; /* T, E */
    /* 0x002 */ u16 checksum;
    /* 0x004 */ u8 unused4[4];
    /* 0x008 */ s8 roundsReached[4]; /* furthest championship round for each difficulty, then for reverse */
    /* 0x00C */ s8 progressFlags; /* gSaveFlags: championships finished, reverse, dolphin, sound options */
    /* 0x00D */ s8 unusedD[3];
    /* 0x010 */ s8 riderNames[4][10];
    /* 0x038 */ s8 riderStats[2][4][3]; /* machine settings, a set for each player */
    /* 0x050 */ s8 raceOptions[3][3]; /* waves, misses and laps for each difficulty */
    /* 0x059 */ s8 unused59[7];
    /* 0x060 */ u8 timeRecords[8][4][6]; /* three times and the best lap of each course */
    /* 0x120 */ u8 stuntRecords[9][3][5];
    /* 0x1A7 */ u8 unused1A7;
    /* 0x1A8 */ u8 recordSplits[8][2][3]; /* gRecordSplits, the first two laps */
    /* 0x1D8 */ u8 reverseRecords[8][5];
};                                                  /* size = 0x200 */
extern s8 D_801AEA20;
extern s8 D_801AEA21;
extern s8 D_801AEA22;
extern s8 D_801AEA23;
extern s8 D_801AEA24;
extern s8 gSaveFlags;
extern s32 gControllerQueue;
extern struct SaveData gSaveData;
extern struct SaveData gPakSaveData;
extern OSPfs gPakFs;

struct TimeRecord {
    s32 time;
    s32 rider;
    s32 customMachine;
    s32 difficulty;
    s8 initials[4];
};
struct StuntRecord {
    s32 score;
    s32 rider;
    s32 customMachine;
    s8 initials[4];
};





struct RiderProfile {
    s8 name[0xB];
    s8 settings[3];
};
extern struct RiderProfile gRiderProfiles[2][4];
extern s32 gConditions[3][3];
extern struct StuntRecord gStuntRecords[9][3];
extern struct TimeRecord gReverseRecords[9];

/* A buoy: position, its two ends at 0xC and 0x18, speed at 0x3C, the place it is pulled back to at 0x24. */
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
    f32 homeX;
    f32 homeZ;
    char pad2C[0x10];
    f32 velX;
    f32 velY;
    f32 velZ;
    char pad48[0x50];
    s32 type;
    s32 isGate;
    char padA0[0x24];
    s32 isSolid;
    char padC8[0x3C];
};
/* A floating object: position, speed at 0x18, the place it is pulled back to at 0x24. */
struct CourseObj {
    f32 posX;
    f32 posY;
    f32 posZ;
    char padC[0xC];
    f32 velX;
    f32 velY;
    f32 velZ;
    f32 homeX;
    f32 homeY;
    f32 homeZ;
    char pad30[0x10];
    f32 radius;
    char pad44[8];
    s32 type;
    char pad50[8];
    s32 motion;
    s32 contact;
    char pad60[0x5C];
    s32 isHit;
    char padC0[4];
};
extern f32 gCraftPushShare;
extern struct Buoy gBuoys[];
extern struct CourseObj gCourseObjects[];
extern s32 gBuoyCount;
extern s32 gCourseObjectCount;

/* One collision point: position, then the movement that the contact functions correct. */
struct S_80192690_f_F0 {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 velX;
    f32 velY;
    f32 velZ;
    f32 crossKeep;
    f32 flags;
};

struct S_80192690_f {
    char pad0[0x44];
    f32 posX;
    f32 posY;
    f32 posZ;
    char pad50[0xA0];
    struct S_80192690_f_F0 bowRight;
    struct S_80192690_f_F0 bowTop;
    struct S_80192690_f_F0 bowLeft;
    char pad150[0x60];
    struct S_80192690_f_F0 rearRight;
    struct S_80192690_f_F0 rearLeft;
    struct S_80192690_f_F0 rearTop;
    char pad210[0xA28];
    f32 buoyHit;
    f32 postHit;
    char padC40[0xC];
    f32 groundHit;
    f32 objectHit;
    char padC54[0x960];
    f32 hitNormalX;
    f32 hitNormalY;
    f32 hitNormalZ;
    char pad15C0[0x4C];
    f32 frontBallX;
    f32 frontBallY;
    f32 frontBallZ;
    char pad1618[0x3C];
    f32 rearBallX;
    f32 rearBallY;
    f32 rearBallZ;
    char pad1660[0x40];
    f32 postThrowLimit;
    char pad16A4[0x34];
    s32 objectHitKind;
    char pad16DC[0x3C];
};
extern struct TimeRecord gTimeRecords[9][3];
extern struct TimeRecord gLapRecords[9];
extern s32 gRecordSplits[9][9];
void Race_CollideBuoys(struct S_80192690_f *craft, f32 x, f32 y, f32 z, struct S_80192690_f_F0 *point0, struct S_80192690_f_F0 *point1, struct S_80192690_f_F0 *point2);

extern struct RiderProfile gDefaultRiderProfiles[4];
extern s32 gDefaultFurthestRound[4];
extern s32 gDefaultConditions[3][3];
extern s32 gFurthestRound[4];
extern s32 gFurthestRoundHard;
extern s32 gFurthestRoundExpert;
extern s32 gFurthestRoundReverse;

struct CoursePoint {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 radius;
    f32 type;
    f32 unk14;
};
extern struct CoursePoint gCoursePoints[];
void Race_CollideObjects(struct S_80192690_f *craft, f32 x, f32 y, f32 z, struct S_80192690_f_F0 *point0, struct S_80192690_f_F0 *point1, struct S_80192690_f_F0 *point2);

/* .bss, 0x801C3AD0-0x801C3B37 */
OSPfs gPakFs;

extern s32 gPadPorts;
s32 Save_EncodeChar(s32 c);
s32 Save_DecodeChar(s32 code);
void Save_PackInitials(u8 *dst, s8 *initials);
void Save_UnpackInitials(s8 *initials, u8 *src);
void Save_PackTimeRecord(struct TimeRecord *record, u8 *dst);
void Save_UnpackTimeRecord(u8 *src, struct TimeRecord *record);
void Save_PackReverseRecord(struct TimeRecord *record, u8 *dst);
void Save_UnpackReverseRecord(u8 *src, struct TimeRecord *record);
void Save_PackStuntRecord(struct StuntRecord *record, u8 *dst);
void Save_UnpackStuntRecord(u8 *src, struct StuntRecord *record);
void Save_PackSplit(s32 time, u8 *dst);
s32 Save_UnpackSplit(u8 *src);
void Save_PackProgress(void);
s32 Save_FillDefaults(struct SaveData *save);
s32 Save_UnpackAll(void);
s32 Save_PackAll(void);
void func_8007BBE8(void);
void func_8007BBF0(void);
s32 Save_ComputeSum(struct SaveData *save);
s32 Save_EepromRead(void);
s32 Save_EepromWrite(void);
s32 Save_EepromProbe(void);
s32 Save_ResetAll(void);
s32 Save_LoadAll(void);
s32 Save_WriteAll(void);
s32 Save_WriteTimeRecords(s32 course);
s32 Save_WriteStuntRecords(s32 course);
s32 Save_WriteReverseRecord(s32 course);
s32 Save_WriteRiders(void);
s32 Save_WriteProgress(void);
s32 Save_WriteRaceOptions(void);
s32 Save_ResetTimeRecords(s32 course);
s32 Save_ResetStuntRecords(s32 course);
void Save_MergePakRecords(void);
s32 Save_PakInit(void);
s32 Save_PakFind(void);
s32 Save_PakCheckSpace(void);
s32 Save_PakDelete(void);
void Race_CollideCraftBuoys(struct S_80192690_f *craft);
void Race_CollideCraftObjects(struct S_80192690_f *craft);
void Race_CollidePosts(s32 last, s32 list, struct S_80192690_f *craft, f32 x, f32 y, f32 z, struct S_80192690_f_F0 *point0, struct S_80192690_f_F0 *point1, struct S_80192690_f_F0 *point2);
void Race_CollideCraftPosts(struct S_80192690_f *craft);

/* .data, 0x800D8260-0x800D873F */
s32 gEepromPresent = 0;
s32 gPakPresent = 0;
u8 gSaveMagic[2] = { 'T', 'E' };                    /* the first two bytes of a valid save */
s32 gStuntBlockOffsets[9] = { 0, 8, 24, 40, 56, 72, 88, 104, 112 }; /* offsets of the 8 byte blocks to write */
s32 gReverseBlockOffsets[8] = { 0, 0, 0, 8, 16, 16, 24, 24 };
s32 gSplitBlockOffsets[8] = { 0, 0, 8, 8, 24, 24, 32, 32 };
s32 D_800D82D0[2] = { 0, 0 };                       /* nothing reads these */
u8 gPakFileExt[16] = { 0 };                          /* the extension of the Controller Pak file's name */
u8 gPakFileName[16] = {                               /* its name in the Controller Pak's characters, WAVERACE64 */
    0x30, 0x1A, 0x2F, 0x1E, 0x2B, 0x1A, 0x1C, 0x1E, 0x16, 0x14, 0, 0, 0, 0, 0, 0,
};
/* the records of an empty save */
struct TimeRecord gDefaultTimeRecords[8][4] = {
    {
        { 90000, 0, 0, 0, "---" },
        { 100000, 1, 1, 1, "---" },
        { 110000, 2, 0, 2, "---" },
        { 30000, 3, 1, 0, "---" },
    },
    {
        { 100000, 0, 0, 0, "---" },
        { 110000, 1, 1, 1, "---" },
        { 120000, 2, 0, 2, "---" },
        { 33000, 3, 1, 0, "---" },
    },
    {
        { 105000, 0, 0, 0, "---" },
        { 115000, 1, 1, 1, "---" },
        { 125000, 2, 0, 2, "---" },
        { 35000, 3, 1, 0, "---" },
    },
    {
        { 105000, 0, 0, 0, "---" },
        { 115000, 1, 1, 1, "---" },
        { 125000, 2, 0, 2, "---" },
        { 35000, 3, 1, 0, "---" },
    },
    {
        { 110000, 0, 0, 0, "---" },
        { 120000, 1, 1, 1, "---" },
        { 130000, 2, 0, 2, "---" },
        { 36000, 3, 1, 0, "---" },
    },
    {
        { 115000, 0, 0, 1, "---" },
        { 125000, 1, 1, 2, "---" },
        { 135000, 2, 0, 1, "---" },
        { 36000, 3, 1, 2, "---" },
    },
    {
        { 110000, 0, 0, 0, "---" },
        { 120000, 1, 1, 1, "---" },
        { 130000, 2, 0, 2, "---" },
        { 36000, 3, 1, 0, "---" },
    },
    {
        { 120000, 0, 0, 2, "---" },
        { 130000, 1, 1, 2, "---" },
        { 140000, 2, 0, 2, "---" },
        { 38000, 3, 1, 2, "---" },
    },
};
struct StuntRecord gDefaultStuntRecords[9][3] = {
    { { 5000, 0, 0, "---" }, { 3000, 1, 1, "---" }, { 1000, 2, 0, "---" } },
    { { 5000, 0, 0, "---" }, { 3000, 1, 1, "---" }, { 1000, 2, 0, "---" } },
    { { 5000, 0, 0, "---" }, { 3000, 1, 1, "---" }, { 1000, 2, 0, "---" } },
    { { 5000, 0, 0, "---" }, { 3000, 1, 1, "---" }, { 1000, 2, 0, "---" } },
    { { 6000, 0, 0, "---" }, { 4000, 1, 1, "---" }, { 2000, 2, 0, "---" } },
    { { 6000, 0, 0, "---" }, { 4000, 1, 1, "---" }, { 2000, 2, 0, "---" } },
    { { 6000, 0, 0, "---" }, { 4000, 1, 1, "---" }, { 2000, 2, 0, "---" } },
    { { 6000, 0, 0, "---" }, { 4000, 1, 1, "---" }, { 2000, 2, 0, "---" } },
    { { 6000, 0, 0, "---" }, { 4000, 1, 1, "---" }, { 2000, 2, 0, "---" } },
};
struct TimeRecord gDefaultReverseRecord = { 180000, 0, 0, 0, "---" };

/*
 * The save data: 0x200 bytes in the cartridge's EEPROM, and the same in a file on a Controller Pak.
 * gSaveData is the image of the first and gPakSaveData of the second. The functions return 0 or an error:
 * 1 no EEPROM or no Controller Pak, 2 the EEPROM cannot be read, or the Controller Pak cannot be read or written,
 * 3 the EEPROM cannot be written or the Controller Pak has no room, 4 no file, 5 the loaded data cannot be stored
 * in the EEPROM, 6 the file is damaged.
 */

/* A letter of a record's initials as 5 bits: A to Z are 1 to 26, then space, minus and full stop. */
s32 Save_EncodeChar(s32 c) {
    if ((c >= 0x41) && (c < 0x5B)) {
        return c - 0x40;
    }
    if (c == 0x20) {
        return 0x1B;
    }
    if (c == 0x2D) {
        return 0x1C;
    }
    if (c == 0x2E) {
        return 0x1D;
    }
    return 0;
}

/* the reverse of Save_EncodeChar */
s32 Save_DecodeChar(s32 code) {
    if ((code > 0) && (code < 0x1B)) {
        return code + 0x40;
    }
    if (code == 0x1B) {
        return 0x20;
    }
    if (code == 0x1C) {
        return 0x2D;
    }
    if (code == 0x1D) {
        return 0x2E;
    }
    return 0;
}

/* three letters into 15 bits */
void Save_PackInitials(u8 *dst, s8 *initials) {
    s32 code0;
    s32 code1;
    s32 code2;
    s32 packed;

    code0 = Save_EncodeChar(initials[0]);
    code1 = Save_EncodeChar(initials[1]);
    code2 = Save_EncodeChar(initials[2]);
    packed = (code0 << 10) + (code1 << 5) + code2;
    dst[0] = packed >> 8;
    dst[1] = packed & 0xFF;
}

/* the reverse of Save_PackInitials */
void Save_UnpackInitials(s8 *initials, u8 *src) {
    s32 packed = ((src[0] & 0x7F) << 8) + (src[1] & 0xFF);

    initials[0] = Save_DecodeChar((packed >> 10) & 0x1F);
    initials[1] = Save_DecodeChar((packed >> 5) & 0x1F);
    initials[2] = Save_DecodeChar(packed & 0x1F);
}

/* A time record in 6 bytes: 3 bits rider, 21 bits time, 1 bit own machine, 15 bits initials, 8 bits
   difficulty. The records without a difficulty take 5. */
void Save_PackTimeRecord(struct TimeRecord *record, u8 *dst) {
    s32 time = record->time;
    dst[0] = ((time >> 16) & 0xFF) + ((u8)record->rider << 5);
    dst[1] = (time >> 8) & 0xFF;
    dst[2] = time & 0xFF;
    Save_PackInitials(&dst[3], record->initials);
    dst[3] ^= (u8)record->customMachine << 7;
    dst[5] = record->difficulty;
}

/* The reverse of Save_PackTimeRecord. The longest time is 9'59"999. */
void Save_UnpackTimeRecord(u8 *src, struct TimeRecord *record) {
    u32 byte0 = src[0];
    s32 byte1 = src[1];
    s32 byte2 = src[2];
    s32 time;

    time = ((byte0 & 0x1F) << 16) + (byte1 << 8) + byte2;
    if (time < 0) {
        time = 0;
    }
    if (time >= 600000) {
        time = 599999;
    }
    record->time = time;
    record->rider = (byte0 >> 5) & 7;
    Save_UnpackInitials(record->initials, &src[3]);
    record->initials[3] = 0;
    record->customMachine = (src[3] >> 7) & 1;
    record->difficulty = src[5];
}

/* the same without the difficulty */
void Save_PackReverseRecord(struct TimeRecord *record, u8 *dst) {
    s32 time = record->time;
    dst[0] = ((time >> 16) & 0xFF) + ((u8)record->rider << 5);
    dst[1] = (time >> 8) & 0xFF;
    dst[2] = time & 0xFF;
    Save_PackInitials(&dst[3], record->initials);
    dst[3] ^= (u8)record->customMachine << 7;
}

/* the reverse of Save_PackReverseRecord */
void Save_UnpackReverseRecord(u8 *src, struct TimeRecord *record) {
    u32 byte0 = src[0];
    s32 byte1 = src[1];
    s32 byte2 = src[2];
    s32 time;

    time = ((byte0 & 0x1F) << 16) + (byte1 << 8) + byte2;
    if (time < 0) {
        time = 0;
    }
    if (time >= 600000) {
        time = 599999;
    }
    record->time = time;
    record->rider = (byte0 >> 5) & 7;
    Save_UnpackInitials(record->initials, &src[3]);
    record->initials[3] = 0;
    record->customMachine = (src[3] >> 7) & 1;
}

/* the same for a score */
void Save_PackStuntRecord(struct StuntRecord *record, u8 *dst) {
    s32 score = record->score;
    dst[0] = ((score >> 16) & 0xFF) + ((u8)record->rider << 5);
    dst[1] = (score >> 8) & 0xFF;
    dst[2] = score & 0xFF;
    Save_PackInitials(&dst[3], record->initials);
    dst[3] ^= (u8)record->customMachine << 7;
}

/* The reverse of Save_PackStuntRecord. The highest score is 99999. */
void Save_UnpackStuntRecord(u8 *src, struct StuntRecord *record) {
    u32 byte0 = src[0];
    s32 byte1 = src[1];
    s32 byte2 = src[2];
    s32 score;

    score = ((byte0 & 0x1F) << 16) + (byte1 << 8) + byte2;
    if (score < 0) {
        score = 0;
    }
    if (score >= 100000) {
        score = 99999;
    }
    record->score = score;
    record->rider = (byte0 >> 5) & 7;
    Save_UnpackInitials(record->initials, &src[3]);
    record->initials[3] = 0;
    record->customMachine = (src[3] >> 7) & 1;
}

/* a time in 3 bytes; -1 for none */
void Save_PackSplit(s32 time, u8 *dst) {
    if (time < 0) {
        time = 0xFFFFFF;
    }
    dst[0] = (time >> 16);
    dst[1] = (time >> 8) & 0xFF;
    dst[2] = time;
}

/* the reverse of Save_PackSplit */
s32 Save_UnpackSplit(u8 *src) {
    s32 byte0 = src[0];
    s32 byte1 = src[1];
    s32 byte2 = src[2];
    s32 time;

    time = (byte0 << 16) + (byte1 << 8) + byte2;
    if (time == 0xFFFFFF) {
        time = -1;
    }
    return time;
}


/* What has been reached and the options. The four symbols are gSaveData.roundsReached and progressFlags. */
void Save_PackProgress(void) {
    D_801AEA24 = gSaveFlags;
    D_801AEA20 = (s8) gFurthestRound[0];
    D_801AEA21 = (s8) gFurthestRoundHard;
    D_801AEA22 = (s8) gFurthestRoundExpert;
    D_801AEA23 = (s8) gFurthestRoundReverse;
}

/* an empty save */
s32 Save_FillDefaults(struct SaveData *save) {
    s32 i;
    s32 j;
    s32 k;
    s32 pad[2];
    u8 *p;

    p = (u8 *)save;
    for (i = 0; i < 0x200; i++) {
        *p++ = 0xFF;
    }
    for (i = 0; i < 2; i++) {
        save->magic[i] = gSaveMagic[i];
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            Save_PackTimeRecord(&gDefaultTimeRecords[i][j], save->timeRecords[i][j]);
        }
        for (j = 0; j < 2; j++) {
            Save_PackSplit(gDefaultTimeRecords[i][3].time * (j + 1), save->recordSplits[i][j]);
        }
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 3; j++) {
            Save_PackStuntRecord(&gDefaultStuntRecords[i][j], save->stuntRecords[i][j]);
        }
    }
    for (i = 0; i < 8; i++) {
        Save_PackReverseRecord(&gDefaultReverseRecord, save->reverseRecords[i]);
    }
    for (i = 0; i < 4; i++) {
        Libc_strncpy(save->riderNames[i], &gDefaultRiderProfiles[i], 0xA);
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 3; j++) {
                save->riderStats[k][i][j] = gDefaultRiderProfiles[i].settings[j];
            }
        }
    }
    save->progressFlags = 0;
    for (i = 0; i < 4; i++) {
        save->roundsReached[i] = gDefaultFurthestRound[i];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            save->raceOptions[i][j] = gDefaultConditions[i][j];
        }
    }
}

/* from gSaveData to the variables of the game */
s32 Save_UnpackAll(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 course;
    s32 pad[5];

    for (i = 0; i < 8; i++) {
        course = i + 1;
        for (j = 0; j < 3; j++) {
            Save_UnpackTimeRecord(gSaveData.timeRecords[i][j], &gTimeRecords[course][j]);
        }
        Save_UnpackTimeRecord(gSaveData.timeRecords[i][j], &gLapRecords[course]);
        for (j = 0; j < 2; j++) {
            gRecordSplits[course][j] = Save_UnpackSplit(gSaveData.recordSplits[i][j]);
        }
    }
    for (i = 0; i < 9; i++) {
        course = i + 1;
        for (j = 0; j < 3; j++) {
            Save_UnpackStuntRecord(gSaveData.stuntRecords[i][j], &gStuntRecords[i][j]);
        }
    }
    for (i = 0; i < 8; i++) {
        course = i + 1;
        Save_UnpackReverseRecord(gSaveData.reverseRecords[i], &gReverseRecords[course]);
    }
    for (i = 0; i < 4; i++) {
        course = i + 1;
        Libc_strncpy(&gRiderProfiles[0][i], gSaveData.riderNames[i], 0xA);
        gRiderProfiles[0][i].name[0xA] = 0;
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 3; j++) {
                gRiderProfiles[k][i].settings[j] = gSaveData.riderStats[k][i][j];
            }
        }
    }
    gSaveFlags = gSaveData.progressFlags;
    for (i = 0; i < 4; i++) {
        course = i + 1;
        gFurthestRound[i] = gSaveData.roundsReached[i];
    }
    for (i = 0; i < 3; i++) {
        course = i + 1;
        for (j = 0; j < 3; j++) {
            gConditions[i][j] = gSaveData.raceOptions[i][j];
        }
    }
}

/* from the variables of the game to gSaveData */
s32 Save_PackAll(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 course;
    s32 pad;

    for (i = 0; i < 8; i++) {
        course = i + 1;
        for (j = 0; j < 3; j++) {
            Save_PackTimeRecord(&gTimeRecords[course][j], gSaveData.timeRecords[i][j]);
        }
        Save_PackTimeRecord(&gLapRecords[course], gSaveData.timeRecords[i][j]);
        for (j = 0; j < 2; j++) {
            Save_PackSplit(gRecordSplits[course][j], gSaveData.recordSplits[i][j]);
        }
    }
    for (i = 0; i < 9; i++) {
        course = i + 1;
        for (j = 0; j < 3; j++) {
            Save_PackStuntRecord(&gStuntRecords[i][j], gSaveData.stuntRecords[i][j]);
        }
    }
    for (i = 0; i < 8; i++) {
        course = i + 1;
        Save_PackReverseRecord(&gReverseRecords[course], gSaveData.reverseRecords[i]);
    }
    for (i = 0; i < 4; i++) {
        course = i + 1;
        Libc_strncpy(gSaveData.riderNames[i], &gRiderProfiles[0][i], 0xA);
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 3; j++) {
                gSaveData.riderStats[k][i][j] = gRiderProfiles[k][i].settings[j];
            }
        }
    }
    Save_PackProgress();
    for (i = 0; i < 3; i++) {
        course = i + 1;
        for (j = 0; j < 3; j++) {
            gSaveData.raceOptions[i][j] = gConditions[i][j];
        }
    }
}

/* empty; nothing in this file calls it */
void func_8007BBE8(void) {
}

/* empty; called when the checksum of the EEPROM is wrong */
void func_8007BBF0(void) {
}

/* the sum of all bytes after the checksum */
s32 Save_ComputeSum(struct SaveData *save) {
    u8 *p;
    s32 sum;
    s32 i;

    p = save->unused4;
    sum = 0;
    for (i = 0; i < 0x1FC; i++) {
        sum += *p++;
        sum &= 0xFFFF;
    }
    return sum;
}

/* Read the EEPROM. If the data are not valid, write an empty save. */
s32 Save_EepromRead(void) {
    s32 ret;
    s32 bad;
    s32 i;

    if (osEepromLongRead(&gControllerQueue, 0, &gSaveData, 0x200) != 0) {
        DEBUG_PRINTF("EEPROM read error 1 (%d)\n");
        return 2;
    }
    bad = 0;
    for (i = 0; i < 2; i++) {
        if (gSaveData.magic[i] != gSaveMagic[i]) {
            bad = 1;
            DEBUG_PRINTF("EEPROM check code error 1\n");
            break;
        }
    }
    if (bad == 0) {
        if (Save_ComputeSum(&gSaveData) != gSaveData.checksum) {
            bad = 1;
            DEBUG_PRINTF("EEPROM check sum error %d %d\n");
            func_8007BBF0();
        }
    }
    if (bad != 0) {
        ret = Save_ResetAll();
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}



/* write all of gSaveData with a new checksum */
s32 Save_EepromWrite(void) {
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x200) != 0) {
        DEBUG_PRINTF("EEPROM write error 1 (%d)\n");
        return 3;
    }
    return 0;
}


/* see whether the cartridge has an EEPROM */
s32 Save_EepromProbe(void) {
    if (osEepromProbe(&gControllerQueue) == 0) {
        DEBUG_PRINTF("no EEPROM\n");
        gEepromPresent = 0;
        return 1;
    }
    gEepromPresent = 1;
    return 0;
}


/* go back to an empty save, in the game and in the EEPROM */
s32 Save_ResetAll(void) {
    if (gEepromPresent == 0) {
        return 1;
    }
    Save_FillDefaults(&gSaveData);
    Save_UnpackAll();
    return Save_EepromWrite();
}

/* when the game starts */
s32 Save_LoadAll(void) {
    s32 ret;

    if (gEepromPresent == 0) {
        Save_FillDefaults(&gSaveData);
        Save_UnpackAll();
        return 1;
    }
    ret = Save_EepromRead();
    if (ret != 0) {
        return ret;
    }
    Save_UnpackAll();
    return 0;
}


/* nothing calls it */
s32 Save_WriteAll(void) {
    if (gEepromPresent == 0) {
        return 1;
    }
    Save_PackAll();
    return Save_EepromWrite();
}

/* The functions below write one part of the save. The EEPROM is written in blocks of 8 bytes, so each one
   writes the blocks that hold its part, and the first 16 bytes with the new checksum. */

/* the times of one course */
s32 Save_WriteTimeRecords(s32 course) {
    s32 ret;
    s32 j;
    s32 row;
    s32 i;
    s32 offset;

    if (gEepromPresent == 0) {
        return 1;
    }
    if ((course <= 0) || (course >= 9)) {
        return 0;
    }
    row = course - 1;
    for (i = 0; i < 3; i++) {
        Save_PackTimeRecord(&gTimeRecords[course][i], gSaveData.timeRecords[row][i]);
    }
    Save_PackTimeRecord(&gLapRecords[course], gSaveData.timeRecords[row][i]);
    for (i = 0; i < 2; i++) {
        Save_PackSplit(gRecordSplits[course][i], gSaveData.recordSplits[row][i]);
    }
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.timeRecords[row] - (u32)&gSaveData) / 8, gSaveData.timeRecords[row], 0x18) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gSplitBlockOffsets[row];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.recordSplits - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.recordSplits + offset, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* the scores of one course */
s32 Save_WriteStuntRecords(s32 course) {
    s32 i;
    s32 offset;

    if (gEepromPresent == 0) {
        return 1;
    }
    if (course >= 9) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        Save_PackStuntRecord(&gStuntRecords[course][i], gSaveData.stuntRecords[course][i]);
    }
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gStuntBlockOffsets[course];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.stuntRecords - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.stuntRecords + offset, 0x18) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* the time of one course in the reverse direction */
s32 Save_WriteReverseRecord(s32 course) {
    s32 ret;
    s32 offset;
    s32 row;

    if (gEepromPresent == 0) {
        return 1;
    }
    if ((course <= 0) || (course >= 9)) {
        return 0;
    }
    row = course - 1;
    Save_PackReverseRecord(&gReverseRecords[course], gSaveData.reverseRecords[course - 1]);
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gReverseBlockOffsets[row];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.reverseRecords - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.reverseRecords + offset, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* the names of the four riders and both sets of their machine settings */
s32 Save_WriteRiders(void) {
    s32 i;
    s32 j;
    s32 k;

    if (gEepromPresent == 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        Libc_strncpy(gSaveData.riderNames[i], &gRiderProfiles[0][i], 0xA);
        for (j = 0; &gRiderProfiles[0][j] < &gRiderProfiles[0][8]; j += 4) {
            struct RiderProfile *p = gRiderProfiles[0] + j;
            for (k = 0; k < 3; k++) {
                gSaveData.riderStats[0][j + i][k] = p[i].settings[k];
            }
        }
    }
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.riderNames - (u32)&gSaveData) / 8, gSaveData.riderNames, 0x40) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}



/* only what Save_PackProgress collects */
s32 Save_WriteProgress(void) {
    if (gEepromPresent == 0) {
        return 1;
    }
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* waves, misses and laps for each difficulty */
s32 Save_WriteRaceOptions(void) {
    s32 i;
    s32 j;

    if (gEepromPresent == 0) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            gSaveData.raceOptions[i][j] = gConditions[i][j];
        }
    }
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.raceOptions - (u32)&gSaveData) / 8, gSaveData.raceOptions, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* Give a course its first times again: the three best, the best lap and the one in the reverse direction. The block of
   the scores is written too, although it has not changed. */
s32 Save_ResetTimeRecords(s32 course) {
    s32 pad[3];
    s32 row;
    s32 i;
    s32 offset;

    row = course - 1;
    for (i = 0; i < 3; i++) {
        gTimeRecords[course][i] = gDefaultTimeRecords[row][i];
    }
    gLapRecords[course] = gDefaultTimeRecords[row][i];
    for (i = 0; i < 2; i++) {
        gRecordSplits[course][i] = gDefaultTimeRecords[row][3].time * (i + 1);
    }
    gReverseRecords[course] = gDefaultReverseRecord;
    for (i = 0; i < 3; i++) {
        Save_PackTimeRecord(&gTimeRecords[course][i], gSaveData.timeRecords[row][i]);
    }
    Save_PackTimeRecord(&gLapRecords[course], gSaveData.timeRecords[row][i]);
    for (i = 0; i < 2; i++) {
        Save_PackSplit(gRecordSplits[course][i], gSaveData.recordSplits[row][i]);
    }
    Save_PackReverseRecord(&gReverseRecords[course], gSaveData.reverseRecords[row]);
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (gEepromPresent == 0) {
        return 1;
    }
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.timeRecords[row] - (u32)&gSaveData) / 8, gSaveData.timeRecords[row], 0x18) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gStuntBlockOffsets[course];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.stuntRecords - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.stuntRecords + offset, 0x18) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gSplitBlockOffsets[row];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.recordSplits - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.recordSplits + offset, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gReverseBlockOffsets[row];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.reverseRecords - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.reverseRecords + offset, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* the same for the scores */
s32 Save_ResetStuntRecords(s32 course) {
    s32 i;
    s32 offset;

    for (i = 0; i < 3; i++) {
        gStuntRecords[course][i] = gDefaultStuntRecords[course][i];
    }
    for (i = 0; i < 3; i++) {
        Save_PackStuntRecord(&gStuntRecords[course][i], gSaveData.stuntRecords[course][i]);
    }
    Save_PackProgress();
    gSaveData.checksum = Save_ComputeSum(&gSaveData);
    if (gEepromPresent == 0) {
        return 1;
    }
    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    offset = gStuntBlockOffsets[course];
    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.stuntRecords - (u32)&gSaveData + offset) / 8, (u8 *)gSaveData.stuntRecords + offset, 0x18) != 0) {
        DEBUG_PRINTF("EEPROM write error\n");
        return 3;
    }
    return 0;
}

/* Merge the records of the Controller Pak into gSaveData and keep the best of both. A record that is in both is
   counted once: the copy gets the worst time or score. */
void Save_MergePakRecords(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 changed;
    s32 pad[3];
    struct TimeRecord own[3];
    struct TimeRecord pak[3];
    struct TimeRecord swap;
    struct StuntRecord ownStunts[3];
    struct StuntRecord pakStunts[3];
    struct StuntRecord swapStunt;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 3; j++) {
            Save_UnpackTimeRecord(gSaveData.timeRecords[i][j], &own[j]);
            Save_UnpackTimeRecord(gPakSaveData.timeRecords[i][j], &pak[j]);
            changed = 0;
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                if ((own[j].time == pak[k].time) && (own[j].rider == pak[k].rider) && (own[j].customMachine == pak[k].customMachine) && (Libc_strncmp(own[j].initials, pak[k].initials, 3) == 0)) {
                    pak[k].time = 599999;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                if (pak[k].time < own[j].time) {
                    swap = own[j];
                    own[j] = pak[k];
                    pak[k] = swap;
                    if (j == 0) {
                        changed = 1;
                    }
                }
            }
        }
        for (j = 0; j < 3; j++) {
            Save_PackTimeRecord(&own[j], gSaveData.timeRecords[i][j]);
        }
        if (changed) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 3; k++) {
                    gSaveData.recordSplits[i][j][k] = gPakSaveData.recordSplits[i][j][k];
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        Save_UnpackTimeRecord(gSaveData.timeRecords[i][3], &own[0]);
        Save_UnpackTimeRecord(gPakSaveData.timeRecords[i][3], &pak[0]);
        if (pak[0].time < own[0].time) {
            own[0] = pak[0];
        }
        Save_PackTimeRecord(&own[0], gSaveData.timeRecords[i][3]);
    }
    for (i = 0; i < 8; i++) {
        Save_UnpackReverseRecord(gSaveData.reverseRecords[i], &own[0]);
        Save_UnpackReverseRecord(gPakSaveData.reverseRecords[i], &pak[0]);
        if (pak[0].time < own[0].time) {
            own[0] = pak[0];
        }
        Save_PackReverseRecord(&own[0], gSaveData.reverseRecords[i]);
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 3; j++) {
            Save_UnpackStuntRecord(gSaveData.stuntRecords[i][j], &ownStunts[j]);
            Save_UnpackStuntRecord(gPakSaveData.stuntRecords[i][j], &pakStunts[j]);
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                if ((ownStunts[j].score == pakStunts[k].score) && (ownStunts[j].rider == pakStunts[k].rider) && (ownStunts[j].customMachine == pakStunts[k].customMachine) && (Libc_strncmp(ownStunts[j].initials, pakStunts[k].initials, 3) == 0)) {
                    pakStunts[k].score = 0;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                if (ownStunts[j].score < pakStunts[k].score) {
                    swapStunt = ownStunts[j];
                    ownStunts[j] = pakStunts[k];
                    pakStunts[k] = swapStunt;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            Save_PackStuntRecord(&ownStunts[j], gSaveData.stuntRecords[i][j]);
        }
    }
}

/* find the Controller Pak and prepare it */
s32 Save_PakInit(void) {
    s32 pad0[3];
    u8 pad1;
    u8 pakBits;
    s32 pad2[4];

    osPfsIsPlug(&gControllerQueue, &pakBits);
    DEBUG_PRINTF("PfsisPlug: %02x %d\n");
    if (((1 << gPadPorts) & pakBits) == 0) {
        DEBUG_PRINTF("no PFS in controller 1\n");
        gPakPresent = 0;
        return 1;
    }
    gPakPresent = 1;
    switch (osPfsInit(&gControllerQueue, &gPakFs, gPadPorts)) {
    case 0:
        return 0;
    case 1:
    case 11:
        DEBUG_PRINTF("PFS corrupted\n");
        DEBUG_PRINTF("no PFS in controller 1 !\n");
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    default:
        DEBUG_PRINTF("bad PFS %d\n");
        return 2;
    }
}

/* 0 if the Controller Pak has the game's file; NWRJ is the game code in it */
s32 Save_PakFind(void) {
    s32 ret;
    s32 file;

    ret = Save_PakInit();
    if (ret != 0) {
        return ret;
    }
    switch (osPfsFindFile(&gPakFs, 1, 0x4E57524A, gPakFileName, gPakFileExt, &file)) {
    case 0:
        DEBUG_PRINTF("PFS find file\n");
        return 0;
    case 5:
        DEBUG_PRINTF("PFS file not exists\n");
        return 4;
    case 1:
    case 2:
    case 3:
    case 4:
    default:
        DEBUG_PRINTF("PFS find file error %d\n");
        return 2;
    }
}

/* 0 if there is room for the file */
s32 Save_PakCheckSpace(void) {
    s32 ret;
    s32 size;

    ret = Save_PakInit();
    if (ret != 0) {
        return ret;
    }
    switch (osPfsFreeBlocks(&gPakFs, &size)) {
    case 0:
        DEBUG_PRINTF("PFS free size %d\n");
        if (size >= 0x200) {
            return 0;
        }
        return 3;
    case 5:
        DEBUG_PRINTF("PFS file not exists\n");
        return 4;
    case 1:
    case 2:
    case 3:
    case 4:
    default:
        DEBUG_PRINTF("PFS check free error %d\n");
        return 2;
    }
}

/* Load from the Controller Pak: part 0 everything, 1 to 4 the name and machine settings of one rider, 5 the
   records, merged with those of the game. With 0x80 added, the settings go to the second set, without the
   name. */
s32 Save_PakLoad(s32 part) {
    s32 i;
    s32 j;
    s32 k;
    s32 ret;
    s32 statSet;
    s32 file;
    s32 pad;

    statSet = 0;
    ret = Save_PakInit();
    if (ret != 0) {
        return ret;
    }
    if (part >= 0x80) {
        part -= 0x80;
        statSet = 1;
    }
    DEBUG_PRINTF("file_no: %d\n");
    if (osPfsFindFile(&gPakFs, 1, 0x4E57524A, gPakFileName, gPakFileExt, &file) == 0) {
        switch (osPfsReadWriteFile(&gPakFs, file, 0, 0, 0x200, &gPakSaveData)) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (gPakSaveData.magic[i] != gSaveMagic[i]) {
                    DEBUG_PRINTF("PFS check code error\n");
                    return 6;
                }
            }
            if (Save_ComputeSum(&gPakSaveData) != gPakSaveData.checksum) {
                DEBUG_PRINTF("PFS check sum error %d %d\n");
                return 6;
            }
            Save_PackAll();
            switch (part) {
            case 0:
                gSaveData = gPakSaveData;
                Save_UnpackAll();
                if (Save_EepromWrite() != 0) {
                    return 5;
                }
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                i = part - 1;
                if (statSet == 0) {
                    Libc_strncpy(gSaveData.riderNames[i], gPakSaveData.riderNames[i], 0xA);
                }
                for (j = 0; j < 3; j++) {
                    gSaveData.riderStats[statSet][i][j] = gPakSaveData.riderStats[0][i][j];
                }
                Save_UnpackAll();
                if (Save_WriteRiders() != 0) {
                    return 5;
                }
                break;
            case 5:
                Save_MergePakRecords();
                Save_UnpackAll();
                Save_PackProgress();
                gSaveData.checksum = Save_ComputeSum(&gSaveData);
                if (gEepromPresent != 0) {
                    if (osEepromLongWrite(&gControllerQueue, 0, &gSaveData, 0x10) != 0) {
                        DEBUG_PRINTF("EEPROM write error\n");
                        return 3;
                    }
                    if (osEepromLongWrite(&gControllerQueue, (u32) ((u32) gSaveData.timeRecords - (u32) &gSaveData) / 8, gSaveData.timeRecords, 0x1A0) != 0) {
                        DEBUG_PRINTF("EEPROM write error\n");
                        return 5;
                    }
                } else {
                    return 5;
                }
                break;
            }
            return 0;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            DEBUG_PRINTF("PFS read error\n");
            return 2;
        }
    } else {
        DEBUG_PRINTF("PFS no data\n");
        return 4;
    }
}

/* Store on the Controller Pak: the same parts. It makes the file if there is none. The records replace those in
   the file, and only the first set of machine settings is stored. */
s32 Save_PakStore(s32 part) {
    s32 i;
    s32 j;
    s32 k;
    s32 ret;
    s32 isNew;
    s32 pad;
    s32 file;

    ret = Save_PakInit();
    if (ret != 0) {
        return ret;
    }
    if (part >= 0x80) {
        part -= 0x80;
    }
    switch (osPfsFindFile(&gPakFs, 1, 0x4E57524A, gPakFileName, gPakFileExt, &file)) {
    case 0:
        isNew = 0;
        break;
    case 5:
        DEBUG_PRINTF("PFS file not exists ... making\n");
        isNew = 1;
        switch (osPfsAllocateFile(&gPakFs, 1, 0x4E57524A, gPakFileName, gPakFileExt, 0x200, &file)) {
        case 0:
            break;
        case 8:
            DEBUG_PRINTF("PFS data full\n");
            return 3;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        default:
            DEBUG_PRINTF("PFS allocate file error %d\n");
            return 2;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    default:
        DEBUG_PRINTF("PFS write file error %d\n");
        return 2;
    }
    Save_PackAll();
    if ((part != 0) && (isNew == 0)) {
        switch (osPfsReadWriteFile(&gPakFs, file, 0, 0, 0x200, &gPakSaveData)) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            DEBUG_PRINTF("PFS read error (write)\n");
            return 2;
        }
        for (i = 0; i < 2; i++) {
            if (gPakSaveData.magic[i] != gSaveMagic[i]) {
                DEBUG_PRINTF("PFS check code error\n");
                isNew = 1;
            }
        }
        if (Save_ComputeSum(&gPakSaveData) != gPakSaveData.checksum) {
            DEBUG_PRINTF("PFS check sum error %d %d\n");
            isNew = 1;
        }
    }
    DEBUG_PRINTF("file_no: %d\n");
    if (isNew != 0) {
        Save_FillDefaults(&gPakSaveData);
    }
    switch (part) {
    case 0:
        gPakSaveData = gSaveData;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        i = part - 1;
        Libc_strncpy(gPakSaveData.riderNames[part - 1], gSaveData.riderNames[part - 1], 0xA);
        for (j = 0; j < 3; j++) {
            gPakSaveData.riderStats[0][i][j] = gSaveData.riderStats[0][i][j];
        }
        break;
    case 5:
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 6; k++) {
                    gPakSaveData.timeRecords[i][j][k] = gSaveData.timeRecords[i][j][k];
                }
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 3; k++) {
                    gPakSaveData.recordSplits[i][j][k] = gSaveData.recordSplits[i][j][k];
                }
            }
            for (k = 0; k < 5; k++) {
                gPakSaveData.reverseRecords[i][k] = gSaveData.reverseRecords[i][k];
            }
        }
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 5; k++) {
                    gPakSaveData.stuntRecords[i][j][k] = gSaveData.stuntRecords[i][j][k];
                }
            }
        }
        break;
    }
    gPakSaveData.checksum = Save_ComputeSum(&gPakSaveData);
    switch (osPfsReadWriteFile(&gPakFs, file, 1, 0, 0x200, &gPakSaveData)) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        DEBUG_PRINTF("PFS write error\n");
        return 2;
    }
}


/* delete the game's file from the Controller Pak */
s32 Save_PakDelete(void) {
    s32 ret;
    s32 err;

    ret = Save_PakInit();
    if (ret != 0) {
        return ret;
    }
    err = osPfsDeleteFile(&gPakFs, 1, 0x4E57524A, gPakFileName, gPakFileExt);
    switch (err) {                            /* irregular */
    case 0:
        return 0;
    case 5:
        DEBUG_PRINTF("PFS no delete file\n");
        return 4;
    default:
        DEBUG_PRINTF("PFS delete error %d\n");
        return 2;
    }
}

/* Buoys and floating objects: pulled back to their place, falling, and carried by the water. */
void Race_MoveFloats(void) {
    s32 i;
    f32 depth;
    struct Buoy *buoy;
    struct CourseObj *object;

    for (i = 0; i < gBuoyCount; i++) {
        buoy = &gBuoys[i];
        if ((buoy->isGate != 0) || (buoy->isSolid == 0)) {
            continue;
        }
        buoy->velX = buoy->velX * 0.9 + 0.01 * (buoy->homeX - buoy->posX);
        buoy->velZ = buoy->velZ * 0.9 + 0.01 * (buoy->homeZ - buoy->posZ);
        buoy->velY = buoy->velY * 0.9 - 3.0;
        depth = Wave_GetHeight(buoy->posX, buoy->posZ) + 40.0f - buoy->posY;
        if (depth > 0.0f) {
            if (depth > 30.0f) {
                depth = 30.0f;
            }
            buoy->velY += 0.3 * depth;
        }
        buoy->posX += buoy->velX;
        buoy->posY += buoy->velY;
        buoy->posZ += buoy->velZ;
    }
    for (i = 0; i < gCourseObjectCount; i++) {
        object = &gCourseObjects[i];
        if (object->motion != 4) {
            continue;
        }
        object->velX = object->velX * 0.9 + 0.001 * (object->homeX - object->posX);
        object->velZ = object->velZ * 0.9 + 0.001 * (object->homeZ - object->posZ);
        object->velY = object->velY * 0.8 - 4.0;
        depth = Wave_GetHeight(object->posX, object->posZ) - object->posY;
        if (depth > 0.0f) {
            if (depth > 30.0f) {
                depth = 30.0f;
            }
            object->velY += 0.3 * depth;
        }
        object->posX += object->velX;
        object->posY += object->velY;
        object->posZ += object->velZ;
    }
}

/*
 * A ball of the craft against the buoys and the posts of the gates. A buoy is pushed away, a post stands still.
 * Only the first contact counts: it moves the craft out, gives the push to the three points that carry the ball,
 * and keeps the strongest impact and its direction in the craft.
 */
void Race_CollideBuoys(struct S_80192690_f *craft, f32 x, f32 y, f32 z, struct S_80192690_f_F0 *point0, struct S_80192690_f_F0 *point1, struct S_80192690_f_F0 *point2) {
    struct Buoy *buoy;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 pushX;
    f32 pushY;
    f32 pushZ;
    f32 d;
    f32 depth;
    f32 pad;

    for (buoy = &gBuoys[gBuoyCount - 1]; buoy >= gBuoys; buoy--) {
        if (buoy->isGate == 0) {
            if (buoy->isSolid == 0) {
                continue;
            }
            dx = x - buoy->posX;
            dz = z - buoy->posZ;
            d = dx * dx + dz * dz;
            if (d > 3844.0f) {
                continue;
            }
            dy = y - buoy->posY;
            d += dy * dy;
            if (d < 3844.0f) {
                d = sqrtf(d);
                depth = 62.0f - d;
                d = 1.0f / d;
                dx *= d;
                dy *= d;
                dz *= d;
                d = depth * gCraftPushShare;
                depth -= d;
                pushX = depth * dx;
                pushY = depth * dy;
                pushZ = depth * dz;
                buoy->posX -= pushX;
                buoy->posY -= pushY;
                buoy->posZ -= pushZ;
                buoy->velX -= pushX;
                buoy->velY -= pushY;
                buoy->velZ -= pushZ;
                pushX = d * dx;
                pushY = d * dy;
                pushZ = d * dz;
                d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
                if (d > craft->buoyHit) {
                    craft->buoyHit = d;
                    craft->hitNormalX = dx;
                    craft->hitNormalY = dy;
                    craft->hitNormalZ = dz;
                }
                point0->velX += pushX;
                point0->velY += pushY;
                point0->velZ += pushZ;
                point1->velX += pushX;
                point1->velY += pushY;
                point1->velZ += pushZ;
                point2->velX += pushX;
                point2->velY += pushY;
                point2->velZ += pushZ;
                Craft_TranslatePoints(craft, pushX, pushY, pushZ);
                return;
            }
        } else if (buoy->type == 3) {
            dx = x - buoy->leftX;
            dz = z - buoy->leftZ;
            d = dx * dx + dz * dz;
            if (d < 8464.0f) {
                dy = y - buoy->leftY;
                d += dy * dy;
                if (d < 8464.0f) {
                    d = sqrtf(d);
                    depth = 92.0f - d;
                    d = 1.0f / d;
                    dx *= d;
                    pushX = dx * depth;
                    dy *= d;
                    pushY = dy * depth;
                    dz *= d;
                    pushZ = dz * depth;
                    d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
                    if (d > craft->postHit) {
                        craft->postHit = d;
                        craft->hitNormalX = dx;
                        craft->hitNormalY = dy;
                        craft->hitNormalZ = dz;
                    }
                    point0->velX += pushX;
                    point0->velY += pushY;
                    point0->velZ += pushZ;
                    point1->velX += pushX;
                    point1->velY += pushY;
                    point1->velZ += pushZ;
                    point2->velX += pushX;
                    point2->velY += pushY;
                    point2->velZ += pushZ;
                    Craft_TranslatePoints(craft, pushX, pushY, pushZ);
                    return;
                }
            }
            dx = x - buoy->rightX;
            dz = z - buoy->rightZ;
            d = dx * dx + dz * dz;
            if (d < 8464.0f) {
                dy = y - buoy->rightY;
                d += dy * dy;
                if (d < 8464.0f) {
                    d = sqrtf(d);
                    depth = 92.0f - d;
                    d = 1.0f / d;
                    dx *= d;
                    pushX = dx * depth;
                    dy *= d;
                    pushY = dy * depth;
                    dz *= d;
                    pushZ = dz * depth;
                    d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
                    if (d > craft->postHit) {
                        craft->postHit = d;
                        craft->hitNormalX = dx;
                        craft->hitNormalY = dy;
                        craft->hitNormalZ = dz;
                    }
                    point0->velX += pushX;
                    point0->velY += pushY;
                    point0->velZ += pushZ;
                    point1->velX += pushX;
                    point1->velY += pushY;
                    point1->velZ += pushZ;
                    point2->velX += pushX;
                    point2->velY += pushY;
                    point2->velZ += pushZ;
                    Craft_TranslatePoints(craft, pushX, pushY, pushZ);
                    return;
                }
            }
        } else {
            dx = x - buoy->leftX;
            dz = z - buoy->leftZ;
            d = dx * dx + dz * dz;
            if (d < 3844.0f) {
                dy = y - buoy->leftY;
                d += dy * dy;
                if (d < 3844.0f) {
                    d = sqrtf(d);
                    depth = 62.0f - d;
                    d = 1.0f / d;
                    dx *= d;
                    pushX = dx * depth;
                    dy *= d;
                    pushY = dy * depth;
                    dz *= d;
                    pushZ = dz * depth;
                    d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
                    if (d > craft->postHit) {
                        craft->postHit = d;
                        craft->hitNormalX = dx;
                        craft->hitNormalY = dy;
                        craft->hitNormalZ = dz;
                    }
                    point0->velX += pushX;
                    point0->velY += pushY;
                    point0->velZ += pushZ;
                    point1->velX += pushX;
                    point1->velY += pushY;
                    point1->velZ += pushZ;
                    point2->velX += pushX;
                    point2->velY += pushY;
                    point2->velZ += pushZ;
                    Craft_TranslatePoints(craft, pushX, pushY, pushZ);
                    return;
                }
            }
            dx = x - buoy->rightX;
            dz = z - buoy->rightZ;
            d = dx * dx + dz * dz;
            if (d < 3844.0f) {
                dy = y - buoy->rightY;
                d += dy * dy;
                if (d < 3844.0f) {
                    d = sqrtf(d);
                    depth = 62.0f - d;
                    d = 1.0f / d;
                    dx *= d;
                    pushX = dx * depth;
                    dy *= d;
                    pushY = dy * depth;
                    dz *= d;
                    pushZ = dz * depth;
                    d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
                    if (d > craft->postHit) {
                        craft->postHit = d;
                        craft->hitNormalX = dx;
                        craft->hitNormalY = dy;
                        craft->hitNormalZ = dz;
                    }
                    point0->velX += pushX;
                    point0->velY += pushY;
                    point0->velZ += pushZ;
                    point1->velX += pushX;
                    point1->velY += pushY;
                    point1->velZ += pushZ;
                    point2->velX += pushX;
                    point2->velY += pushY;
                    point2->velZ += pushZ;
                    Craft_TranslatePoints(craft, pushX, pushY, pushZ);
                    return;
                }
            }
        }
    }
}

/* both balls of the craft */
void Race_CollideCraftBuoys(struct S_80192690_f *craft) {
    Race_CollideBuoys(craft, craft->frontBallX, craft->frontBallY, craft->frontBallZ, &craft->bowTop, &craft->bowLeft, &craft->bowRight);
    Race_CollideBuoys(craft, craft->rearBallX, craft->rearBallY, craft->rearBallZ, &craft->rearTop, &craft->rearLeft, &craft->rearRight);
}

/* The same against the round objects of the course. Those of kind 10 stand still and break if hit hard enough. */
void Race_CollideObjects(struct S_80192690_f *craft, f32 x, f32 y, f32 z, struct S_80192690_f_F0 *point0, struct S_80192690_f_F0 *point1, struct S_80192690_f_F0 *point2) {
    struct CourseObj *object;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    f32 depth;
    f32 reach;
    f32 pushX;
    f32 pushY;
    f32 pushZ;

    for (object = &gCourseObjects[gCourseObjectCount - 1]; object >= gCourseObjects; object--) {
        if (object->type == 0xA) {
            if (object->isHit != 0) {
                continue;
            }
        } else if (object->contact != 2) {
            continue;
        }
        reach = object->radius + 12.0f;
        reach *= reach;
        dx = x - object->posX;
        dz = z - object->posZ;
        d = dx * dx + dz * dz;
        if (d > reach) {
            continue;
        }
        dy = y - object->posY;
        d += dy * dy;
        if (d < reach) {
            d = sqrtf(d);
            depth = -d + (12.0f + object->radius);
            d = 1.0f / d;
            dx *= d;
            dy *= d;
            dz *= d;
            if (object->type == 0xA) {
                craft->objectHitKind = 1;
                d = depth;
            } else {
                craft->objectHitKind = 0;
                d = depth * gCraftPushShare;
                depth -= d;
                pushX = depth * dx;
                pushY = depth * dy;
                pushZ = depth * dz;
                object->posX -= pushX;
                object->posY -= pushY;
                object->posZ -= pushZ;
                object->velX -= pushX;
                object->velY -= pushY;
                object->velZ -= pushZ;
            }
            pushX = d * dx;
            pushY = d * dy;
            pushZ = d * dz;
            d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
            if (d > craft->objectHit) {
                if ((object->type == 0xA) && (d >= craft->postThrowLimit * 0.5f)) {
                    craft->objectHitKind = 2;
                    if (object->isHit == 0) {
                        object->isHit = 1;
                        Ice_Break(object->posX, object->posY, object->posZ, point0->velX, point0->velY, point0->velZ);
                    }
                }
                craft->objectHit = d;
                craft->hitNormalX = dx;
                craft->hitNormalY = dy;
                craft->hitNormalZ = dz;
            }
            point0->velX += pushX;
            point0->velY += pushY;
            point0->velZ += pushZ;
            point1->velX += pushX;
            point1->velY += pushY;
            point1->velZ += pushZ;
            point2->velX += pushX;
            point2->velY += pushY;
            point2->velZ += pushZ;
            Craft_TranslatePoints(craft, pushX, pushY, pushZ);
            return;
        }
    }
}

/* both balls of the craft */
void Race_CollideCraftObjects(struct S_80192690_f *craft) {
    Race_CollideObjects(craft, craft->frontBallX, craft->frontBallY, craft->frontBallZ, &craft->bowTop, &craft->bowLeft, &craft->bowRight);
    Race_CollideObjects(craft, craft->rearBallX, craft->rearBallY, craft->rearBallZ, &craft->rearTop, &craft->rearLeft, &craft->rearRight);
}

/* The same against the fixed points of the course gCoursePoints, each with a radius of 37 together with the ball.
   list holds the indices of those near the craft. */
void Race_CollidePosts(s32 last, s32 list, struct S_80192690_f *craft, f32 x, f32 y, f32 z, struct S_80192690_f_F0 *point0, struct S_80192690_f_F0 *point1, struct S_80192690_f_F0 *point2) {
    struct CoursePoint *post;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    f32 depth;
    f32 pushX;
    f32 pushY;
    f32 pushZ;

    for (; last >= 0; last--) {
        post = &gCoursePoints[((u8 *) list)[last]];
        dx = x - post->posX;
        dz = z - post->posZ;
        d = dx * dx + dz * dz;
        if (d > 1369.0f) {
            continue;
        }
        dy = y - post->posY;
        d += dy * dy;
        if (d < 1369.0f) {
            d = sqrtf(d);
            depth = 37.0f - d;
            d = 1.0f / d;
            dx *= d;
            pushX = dx * depth;
            dy *= d;
            pushY = dy * depth;
            dz *= d;
            pushZ = dz * depth;
            d = -dx * point0->velX - dy * point0->velY - dz * point0->velZ;
            if (d > craft->postHit) {
                craft->postHit = d;
                craft->hitNormalX = dx;
                craft->hitNormalY = dy;
                craft->hitNormalZ = dz;
            }
            point0->velX += pushX;
            point0->velY += pushY;
            point0->velZ += pushZ;
            point1->velX += pushX;
            point1->velY += pushY;
            point1->velZ += pushZ;
            point2->velX += pushX;
            point2->velY += pushY;
            point2->velZ += pushZ;
            Craft_TranslatePoints(craft, pushX, pushY, pushZ);
            return;
        }
    }
}

/* both balls of the craft; Course_GetPointCell gives the list of the points near it */
void Race_CollideCraftPosts(struct S_80192690_f *craft) {
    s32 last;
    s32 list;

    last = Course_GetPointCell(craft->posX, craft->posZ, &list) - 1;
    Race_CollidePosts(last, list, craft, craft->frontBallX, craft->frontBallY, craft->frontBallZ, &craft->bowTop, &craft->bowLeft, &craft->bowRight);
    Race_CollidePosts(last, list, craft, craft->rearBallX, craft->rearBallY, craft->rearBallZ, &craft->rearTop, &craft->rearLeft, &craft->rearRight);
}
