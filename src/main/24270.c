#include "common.h"

typedef struct PadState {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 pressed;
    /* 0x4 */ u16 released;
    /* 0x6 */ u16 lastButtons;
    /* 0x8 */ s8 stickX;
    /* 0x9 */ s8 stickY;
} PadState;                                   /* size = 0xA */

/* the pad of one player, with the stick also as -1 to 1 and its length */
typedef struct PadInput {
    /* 0x00 */ s32 held;
    /* 0x04 */ s32 pressed;
    /* 0x08 */ s32 prev;
    /* 0x0C */ s32 rawX;
    /* 0x10 */ s32 rawY;
    /* 0x14 */ f32 stickX;
    /* 0x18 */ f32 stickY;
    /* 0x1C */ f32 stickLength;
} PadInput;                                   /* size = 0x20 */

/* the save data; main/355D0 has the same definition */
struct SaveData {
    /* 0x000 */ u8 magic[2];
    /* 0x002 */ u16 checksum;
    /* 0x004 */ u8 unused4[4];
    /* 0x008 */ s8 roundsReached[4];
    /* 0x00C */ s8 progressFlags;
    /* 0x00D */ s8 unusedD[3];
    /* 0x010 */ s8 riderNames[4][10];
    /* 0x038 */ s8 riderStats[2][4][3];
    /* 0x050 */ s8 raceOptions[3][3];
    /* 0x059 */ s8 unused59[7];
    /* 0x060 */ u8 timeRecords[8][4][6];
    /* 0x120 */ u8 stuntRecords[9][3][5];
    /* 0x1A7 */ u8 unused1A7;
    /* 0x1A8 */ u8 recordSplits[8][2][3];
    /* 0x1D8 */ u8 reverseRecords[8][5];
};                                                  /* size = 0x200 */

/* .data, 0x800D4B00-0x800D4B0F */
s32 gUnpausedFrames = 0; /* frames, without those in the pause menu */
s32 gAllFrames = 0;
s32 D_800D4B08 = 1; /* 1 until the first frame; nothing else reads it */
s32 gScratchPoolIndex = 0;
extern PadState gPads[4];
extern s16 gCurrentPauseMenuOption;
/* stickX, stickY and stickLength of gPadInput: PadInput_Read matches only when they have names of their own */
extern f32 D_801AE96C;
extern f32 D_801AE970;
extern f32 D_801AE974;

/* .bss,0x80198360-0x801AEE1F */
s32 D_80198360[2]; /* no code refers to it */
Gfx gScratchPools[2][0x165E]; /* two frames of 0xB2F0 bytes; the other files have a struct for them */
Gfx *gScratchPool; /* the pool of this frame, segment 5 in display lists */
Gfx *gScratchGfx; /* next free command in it */
s32 gScratchMtxCount; /* matrices used in gScratchPool */
PadInput gPadInput;
PadInput D_801AE978[3]; /* no code refers to it */
s32 gPadRepeatButtons; /* pressed now, or held long enough to repeat */
s32 gPadHoldFrames;
s32 gPadLastHeld;
s32 gStickDirX;
s32 gStickDirY;
s32 gStickNewDirX; /* -1, 0 or 1; not 0 only when the direction is new */
s32 gStickNewDirY;
s32 gStickRepeatX; /* the same with repeats */
s32 gStickRepeatY;
s32 D_801AE9FC;
s32 D_801AEA00;
s32 gStickLastDirX;
s32 gStickLastDirY;
s32 gStickHoldFramesX;
s32 gStickHoldFramesY;
/* The save data and its second copy, used by main/355D0 only. They start 8 bytes past a multiple of 16,
   so they are in the same object as gStickHoldFramesY. */
struct SaveData gSaveData;
struct SaveData gPakSaveData;

/* The stick as -1 to 1 on each axis: 12 units around the middle count as nothing, 49 beyond them are the most. */
void PadInput_NormalizeStick(s32 rawX, s32 rawY, f32 *stickX, f32 *stickY) {
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;

    x = rawX;
    y = rawY;
    dx = x;
    dy = y;
    if (dx > 12) {
        dy = dy * 12 / dx;
        dx = 12;
    }
    if (dx < -12) {
        dy = dy * 12 / -dx;
        dx = -12;
    }
    if (dy > 12) {
        dx = dx * 12 / dy;
        dy = 12;
    }
    if (dy < -12) {
        dx = dx * 12 / -dy;
        dy = -12;
    }
    if (x >= -12 && x <= 12 && y >= -12 && y <= 12) {
        x = 0;
        y = 0;
    } else {
        x -= dx;
        y -= dy;
    }
    if (x > 49) {
        y = y * 49 / x;
        x = 49;
    }
    if (x < -49) {
        y = y * 49 / -x;
        x = -49;
    }
    if (y > 49) {
        x = x * 49 / y;
        y = 49;
    }
    if (y < -49) {
        x = x * 49 / -y;
        y = -49;
    }
    *stickX = x / 49.0f;
    *stickY = y / 49.0f;
}

/* Copy one controller to gPadInput. Nothing calls this function or the two after it. */
void PadInput_Read(s32 player) {
    gPadInput.held = gPads[player].held;
    gPadInput.pressed = gPads[player].pressed;
    gPadInput.prev = gPads[player].lastButtons;
    gPadInput.rawX = gPads[player].stickX;
    gPadInput.rawY = gPads[player].stickY;
    PadInput_NormalizeStick(gPadInput.rawX, gPadInput.rawY, &D_801AE96C, &D_801AE970);
    D_801AE974 = sqrtf(D_801AE96C * D_801AE96C + D_801AE970 * D_801AE970);
}

/* forget what was held */
void PadInput_ResetRepeat(void) {
    D_801AE9FC = D_801AEA00 = 1;
    gPadLastHeld = gPadHoldFrames = 0;
    gStickLastDirX = gStickLastDirY = gStickHoldFramesX = gStickHoldFramesY = 0;
}

/* Buttons and stick for a menu: a press counts at once, and then after 24 updates again every 8. */
void PadInput_UpdateRepeat(PadInput *input) {
    if (input->held != 0 && gPadLastHeld == input->held) {
        gPadHoldFrames++;
        if (gPadHoldFrames > 600) {
            gPadHoldFrames = 600;
        }
    } else {
        gPadHoldFrames = 0;
    }
    if (gPadHoldFrames >= 24 && !(gPadHoldFrames % 8)) {
        gPadRepeatButtons = input->held;
    } else {
        gPadRepeatButtons = input->pressed;
    }
    gPadLastHeld = input->held;
    if (input->stickX <= -0.5f) {
        gStickDirX = -1;
    } else if (input->stickX >= 0.5f) {
        gStickDirX = 1;
    } else {
        gStickDirX = 0;
    }
    if (input->stickY <= -0.5f) {
        gStickDirY = -1;
    } else if (input->stickY >= 0.5f) {
        gStickDirY = 1;
    } else {
        gStickDirY = 0;
    }
    if (gStickDirX != gStickLastDirX) {
        gStickNewDirX = gStickDirX;
    } else {
        gStickNewDirX = 0;
    }
    if (gStickDirY != gStickLastDirY) {
        gStickNewDirY = gStickDirY;
    } else {
        gStickNewDirY = 0;
    }
    if (gStickDirX != 0 && gStickDirX == gStickLastDirX) {
        gStickHoldFramesX++;
        if (gStickHoldFramesX >= 600) {
            gStickHoldFramesX = 600;
        }
    } else {
        gStickHoldFramesX = 0;
    }
    if (gStickHoldFramesX >= 24 && !(gStickHoldFramesX % 8)) {
        gStickRepeatX = gStickDirX;
    } else {
        gStickRepeatX = gStickNewDirX;
    }
    if (gStickDirY != 0 && gStickDirY == gStickLastDirY) {
        gStickHoldFramesY++;
        if (gStickHoldFramesY >= 600) {
            gStickHoldFramesY = 600;
        }
    } else {
        gStickHoldFramesY = 0;
    }
    if (gStickHoldFramesY >= 24 && !(gStickHoldFramesY % 8)) {
        gStickRepeatY = gStickDirY;
    } else {
        gStickRepeatY = gStickNewDirY;
    }
    gStickLastDirX = gStickDirX;
    gStickLastDirY = gStickDirY;
}

/* copy a string with its end */
void Libc_strcpy(s8 *dst, s8 *src) {
    while ((*dst++ = *src++) != 0) {
    }
}

/* copy at most n characters; the rest is not filled */
void Libc_strncpy(s8 *dst, s8 *src, s32 n) {
    while (n-- > 0 && (*dst++ = *src++) != 0) {
    }
}

/* 0 if equal, else the difference of the first two characters that differ. The end is looked for only after a step,
   so for two empty strings it reads past the end. */
s32 Libc_strcmp(s8 *a, s8 *b) {
    while (*a == *b) {
        a++;
        b++;
        if (*a == 0) {
            return 0;
        }
    }
    return *a - *b;
}

/* Compare at most n characters: 0 if equal, a difference, or 1 or -1 if only one string has ended. */
s32 Libc_strncmp(s8 *a, s8 *b, s32 n) {
    s32 diff;

    while (n != 0 && *a != 0 && *b != 0) {
        diff = *a - *b;
        if (diff != 0) {
            return diff;
        }
        a++;
        b++;
        n--;
    }
    if (n == 0) {
        return 0;
    }
    if (*a != 0) {
        return 1;
    }
    if (*b != 0) {
        return -1;
    }
    return 0;
}

/* Start of a frame: count it, and take the other of the two pools of matrices, vertices and commands. */
void Race_BeginFrame(void) {
    if (D_800D4B08 != 0) {
        D_800D4B08 = 0;
    }
    if (gCurrentPauseMenuOption == -1) {
        gUnpausedFrames++;
    }
    gAllFrames++;
    gScratchPool = gScratchPools[gScratchPoolIndex];
    gScratchPoolIndex ^= 1;
    gScratchGfx = gScratchPool;
    gScratchMtxCount = 0;
}
