/* The INITIALS ENTRY screen after a new record (game states 100 and 101). Sixteen letters stand on a ring
 * that rises out of the water; the player turns the ring and the letter in front is the one that is chosen. */
#include "common.h"
#include "menu.h"

extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void Menu_LeaveNameEntry(s32 nextState);
struct S_AF8C0_0 {
    /* 0x0000 */ char pad0[0xA40];
    /* 0x0A40 */ Mtx unkA40;
    /* 0x0A80 */ Mtx unkA80[8];
    /* 0x0C80 */ char padC80[0x600];
    /* 0x1280 */ Vp unk1280[16];
    /* 0x1380 */ Mtx unk1380[16];
};

struct PadState {
    /* 0x00 */ u16 held;
    /* 0x02 */ char pad2[6];
    /* 0x08 */ s8 stickX;
    /* 0x09 */ s8 stickY;
}; /* size = 0xA */

extern Gfx segment1_dl_6F628[];
extern Gfx segment1_dl_6F6C0[];
extern s32 gCourseID;
extern s32 gViewIndex;
extern s16 gReverseCourses;
extern s16 gChampionshipCourses[][8];
extern Mtx gIdentityMtx;
extern struct PadState gPads[4];
extern s32 gPadPorts;
extern s32 gTimeRecordRanks[];
extern s32 gNewLapRecords[];
extern s32 gRound;
extern s32 gDifficulty;
extern struct S_AF8C0_0 *gMenuPool;
extern s32 gGameSettings;
extern u16 gInput[2];
extern s16 gFadeTransitionDone;

Gfx *Menu_DrawNameEntry(Gfx *gfx);
Gfx *Menu_DrawNameEntryWheel(Gfx *gfx);
Gfx *Menu_DrawNameEntryInitials(Gfx *gfx);
void Menu_HandleNameEntryInput(void);
f32 Menu_GetNameEntryStickSpeed(void);
struct S_AF8C0_2 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s8 unk4[4];
};

extern s16 gInitialsEmpty;
extern s32 gTimeRecordRank;
extern s32 gIsNewLapRecord;
extern s8 gRaceInfo[][4];
extern s8 gLastInitials[4];
extern f32 D_802262F4; /* 360 / 16 or similar */
struct TimeRecord {
    /* 0x00 */ char pad0[0x10];
    /* 0x10 */ s8 initials[4];
}; /* size = 0x14 */
struct StuntRecord {
    /* 0x00 */ char pad0[0xC];
    /* 0x0C */ s8 initials[4];
}; /* size = 0x10 */
extern s32 gRacerRiders;
extern struct TimeRecord gTimeRecords[][3];
extern struct TimeRecord gLapRecords[];
extern struct TimeRecord gReverseRecords[];
extern struct StuntRecord gStuntRecords[][3];
extern s32 gStuntRecordRank;
extern s8 gRiderProfiles[][14];
void Menu_InitNameEntry(void);

/* .data, 0x80226040-0x8022620F; the letters of gNameEntryLetterStrings open the file's .rodata */
Gfx *gNameEntryLetterModels[31] = {
    (Gfx *) 0x0808EB68, (Gfx *) 0x08090BA0, (Gfx *) 0x080912B0, (Gfx *) 0x08091818, (Gfx *) 0x08091C40,
    (Gfx *) 0x080920D8, (Gfx *) 0x080924E0, (Gfx *) 0x0808EE78, (Gfx *) 0x0808F1B0, (Gfx *) 0x08092A90,
    (Gfx *) 0x0808F3B0, (Gfx *) 0x0808F6E8, (Gfx *) 0x0808F878, (Gfx *) 0x0808FBB0, (Gfx *) 0x08092D80,
    (Gfx *) 0x08093428, (Gfx *) 0x08093928, (Gfx *) 0x080940A0, (Gfx *) 0x08094608, (Gfx *) 0x08090030,
    (Gfx *) 0x08094CD0, (Gfx *) 0x0808FE58, (Gfx *) 0x08090248, (Gfx *) 0x080905C0, (Gfx *) 0x080951A8,
    (Gfx *) 0x080908F8, (Gfx *) 0x0808F2B0, (Gfx *) 0x08095640, (Gfx *) 0x08096248, (Gfx *) 0x08095858,
    (Gfx *) 0x080969E0,
};
char *gNameEntryLetterStrings[29] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O",
    "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "-", ".", " ",
};
s8 gNameEntryLetterChars[29] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O',
    'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '-', '.', ' ',
};
s32 gNameEntryLetterOffsets[29] = {
    2, 5, 5, 4, 6, 5, 4, 3, 7, 6, 4, 6, 0, 3, 3, 5, 3, 4, 5, 4, 3, 3, 0, 3, 3, 4, 5, 8, 0,
};
s32 gNameEntrySlot = 0;
s32 gNameEntryWheelState = WHEEL_RISING;
f32 gNameEntryWheelRise = 0.0f;                     /* 0 under water to 750 */
f32 gNameEntryWheelAngle = 0.0f;
f32 gNameEntryTargetAngle = 0.0f;
f32 gNameEntryTurnSpeed = 1.0f;
s16 gNameEntryTurnedByStick = 0;
s32 gNameEntryTimer = 0;
s32 gNameEntryLength = 0;                           /* initials entered so far */
s32 gNameEntryShowInitials = 0;
Gfx *gNameEntryFrameLists[3] = { (Gfx *) 0x080973D0, (Gfx *) 0x08097428, (Gfx *) 0x08097448 };
s32 gNameEntryRecordSet = 0;                        /* 1 if a best time, best lap or best score was set */
/* .bss, 0x802287E0-0x802288EF */
s32 gNameEntryFirstSlot;
s32 gNameEntryLastSlot;
s32 gNameEntrySlotLetters[16];                      /* letter on each of the 16 places */
f32 gNameEntryPrevX[16];
f32 gNameEntryPrevY[16];
f32 gNameEntryPrevZ[16];
s8 gEnteredName[4];
u16 gNameEntryAutoTurn;                             /* 1 left, 2 right: turns by itself to END */

/* Moves the ring of letters by one frame, builds the matrix of each letter, and makes waves where a letter
 * passes the surface of the water. */
void Menu_UpdateNameEntry(void) {
    static f32 sForce = 50.0f; /* 0x802261FC */
    static f32 sForce2 = -50.0f; /* 0x80226200, not used */
    s32 i;
    s32 crossing;
    s32 side;
    s32 ringUp;
    s32 letter;
    f32 step;
    f32 jumpHeight;
    f32 jumpAngle;
    s32 pad[2];
    Mtx mtx;
    f32 scaleFixed[4][4];
    f32 ring[4][4];
    f32 letterOffset[4][4];
    f32 place[4][4];
    f32 scale[4][4];
    f32 model[4][4];

    ringUp = 0;
    if (gStateChanged != 0 && gGameState == 0x64) {
        Menu_InitNameEntry();
    }
    switch (gNameEntryWheelState) {
    case WHEEL_RISING:
        gNameEntryWheelRise = gNameEntryTimer * 750.0f / 30.0f;
        gNameEntryTimer++;
        if (gNameEntryTimer > 30) {
            gNameEntryTimer = 0;
            gNameEntryWheelState = WHEEL_IDLE;
            gNameEntryWheelRise = 750.0f;
            gNameEntryShowInitials = 1;
        }
        break;
    case WHEEL_IDLE:
        ringUp = 1;
        break;
    case WHEEL_TURNING_LEFT:
    case WHEEL_AUTO_LEFT:
        ringUp = 1;
        if (gNameEntryWheelState == WHEEL_AUTO_LEFT) {
            step = 0.3f;
        } else {
            if (gNameEntryTurnedByStick != 0) {
                gNameEntryTurnSpeed = Menu_GetNameEntryStickSpeed();
            }
            step = 0.05f * gNameEntryTurnSpeed;
        }
        gNameEntryWheelAngle -= step;
        if (gNameEntryWheelAngle < 0.0f) {
            if (gNameEntryTargetAngle != 0.0f) {
                gNameEntryWheelAngle += 6.2831855f;
            }
        }
        if (gNameEntryWheelAngle <= gNameEntryTargetAngle) {
            gNameEntryWheelAngle = gNameEntryTargetAngle;
            if (gNameEntryWheelState == WHEEL_AUTO_LEFT && (gNameEntryAutoTurn & 1)) {
                gNameEntryWheelState = WHEEL_AUTO_NEXT;
            } else {
                gNameEntryWheelState = WHEEL_IDLE;
            }
        }
        break;
    case WHEEL_TURNING_RIGHT:
    case WHEEL_AUTO_RIGHT:
        ringUp = 1;
        if (gNameEntryWheelState == WHEEL_AUTO_RIGHT) {
            step = 0.3f;
        } else {
            if (gNameEntryTurnedByStick != 0) {
                gNameEntryTurnSpeed = Menu_GetNameEntryStickSpeed();
            }
            step = 0.05f * gNameEntryTurnSpeed;
        }
        gNameEntryWheelAngle += step;
        if (gNameEntryWheelAngle >= gNameEntryTargetAngle) {
            gNameEntryWheelAngle = gNameEntryTargetAngle;
            if (gNameEntryWheelState == WHEEL_AUTO_RIGHT && (gNameEntryAutoTurn & 2)) {
                gNameEntryWheelState = WHEEL_AUTO_NEXT;
            } else {
                gNameEntryWheelState = WHEEL_IDLE;
            }
        }
        if (gNameEntryWheelAngle >= 6.2831855f) {
            gNameEntryWheelAngle -= 6.2831855f;
        }
        break;
    case WHEEL_LETTER_JUMPS:
        ringUp = 1;
        gNameEntryTimer++;
        jumpAngle = (f32) gNameEntryTimer * (2.0 * 3.1415927f) / 16;
        if (gNameEntryTimer >= 16) {
            letter = gNameEntrySlotLetters[gNameEntrySlot];
            jumpHeight = 750.0f;
            if (letter == 30) {
                if (gGameSettings == 4) {
                    gNameEntryWheelState = WHEEL_DONE;
                } else {
                    gNameEntryWheelState = WHEEL_SINKING;
                    gNameEntryShowInitials = 0;
                    gNameEntryTimer = 0;
                }
            } else if (letter == 29) {
                gNameEntryWheelState = WHEEL_IDLE;
                if (gNameEntryLength > 0) {
                    gNameEntryLength--;
                }
                gEnteredName[gNameEntryLength] = 0;
            } else {
                gEnteredName[gNameEntryLength] = ((s8 *) gNameEntryLetterStrings[letter])[0];
                gNameEntryLength++;
                if (gNameEntryLength == 3) {
                    gNameEntryWheelState = WHEEL_AUTO_NEXT;
                    if (gNameEntrySlotLetters[gNameEntrySlot] >= 16) {
                        gNameEntryAutoTurn = 2;
                    } else {
                        gNameEntryAutoTurn = 1;
                    }
                } else {
                    gNameEntryWheelState = WHEEL_IDLE;
                }
            }
        } else if (gNameEntryTimer >= 8) {
            jumpHeight = (gNameEntryTimer - 8) * 400.0f / 8 + 350.0f;
        } else {
            jumpHeight = 750.0f - gNameEntryTimer * 400.0f / 8;
        }
        break;
    case WHEEL_PAUSE:
        gNameEntryTimer++;
        if (gNameEntryTimer > 10) {
            gNameEntryWheelState = WHEEL_SINKING;
            gNameEntryShowInitials = 0;
            gNameEntryTimer = 0;
        }
        break;
    case WHEEL_SINKING:
        gNameEntryWheelRise = (30 - gNameEntryTimer) * 750.0f / 30.0f;
        gNameEntryTimer++;
        if (gNameEntryTimer > 30) {
            gNameEntryTimer = 0;
            gNameEntryWheelState = WHEEL_DONE;
            gNameEntryWheelRise = 0;
        }
        break;
    }
    gNameEntryFirstSlot = gNameEntrySlot - 3;
    if (gNameEntryFirstSlot < 0) {
        gNameEntryFirstSlot += 16;
    }
    gNameEntryLastSlot = gNameEntrySlot + 3;
    if (gNameEntryLastSlot >= 16) {
        gNameEntryLastSlot -= 16;
    }
    for (i = 0; i < 16; i++) {
        Mtx_RotateTranslate(&mtx, ring, 0.0f, -0.2f, gNameEntryWheelAngle - i * 6.2831855f / 16, 0.0f, -540.0f, 0.0f);
        crossing = 0;
        if (gNameEntryWheelState == WHEEL_LETTER_JUMPS && i == gNameEntrySlot) {
            Mtx_RotateTranslate(&mtx, letterOffset, jumpAngle, 1.7707964f, -1.5707964f, 0.0f, jumpHeight, 0.0f);
        } else {
            Mtx_RotateTranslate(&mtx, letterOffset, 0.0f, 1.7707964f, -1.5707964f, 0.0f, gNameEntryWheelRise, 0.0f);
        }
        Mtx_Multiply(ring, letterOffset, place);
        Mtx_FromVectorsScaled(scaleFixed, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.1f);
        Mtx_ToFloat(scaleFixed, scale);
        Mtx_Multiply(place, scale, model);
        Mtx_ToFixed(model, &gMenuPool->unk1380[i]);
        if (gStateChanged == 0) {
            if (gNameEntryPrevY[i] < 0.0f && place[3][1] >= 0.0f) {
                crossing = 1;
            } else if (gNameEntryPrevY[i] >= 0.0f && place[3][1] < 0.0f) {
                crossing = 2;
            }
            if (ringUp == 0) {
                if (crossing == 1) {
                    Wave_SetHeight(place[3][0], place[3][2], sForce);
                } else if (crossing == 2) {
                    Wave_SetHeight(place[3][0], place[3][2], 0.0f - sForce);
                }
            } else if (i == gNameEntrySlot) {
                if (place[3][1] < 0.0f) {
                    Wave_SetHeight(place[3][0], place[3][2], -50);
                }
            } else {
                side = place[3][0] >= 0.0f ? 1 : 0;
                if (crossing == 1) {
                    Wave_SetHeightTimed(gNameEntryPrevX[i], gNameEntryPrevZ[i], sForce, side);
                } else if (crossing == 2) {
                    Wave_SetHeightTimed(gNameEntryPrevX[i], gNameEntryPrevZ[i], 0.0f - sForce, side);
                }
            }
        }
        gNameEntryPrevX[i] = place[3][0];
        gNameEntryPrevY[i] = place[3][1];
        gNameEntryPrevZ[i] = place[3][2];
    }
}

/* Starts the screen: the ring is under water, with A in front, or END if the last initials are offered
 * again. Also finds out whether a best time, best lap or best score was set, which makes the letters shine. */
void Menu_InitNameEntry(void) {
    s32 i;
    s32 backSlot;
    s32 firstRound;
    s32 course;

    gNameEntrySlot = 0;
    gNameEntryWheelState = WHEEL_RISING;
    gNameEntryWheelRise = 0.0f;
    gNameEntryWheelAngle = 0.0f;
    gNameEntryTargetAngle = 0.0f;
    gNameEntryTimer = 0;
    gNameEntryLength = 0;
    gNameEntryShowInitials = 0;
    gNameEntryAutoTurn = 0;
    for (i = 0; i < 16; i++) {
        if (i < 8) {
            gNameEntrySlotLetters[i] = i;
        } else {
            gNameEntrySlotLetters[i] = i + 0xF;
        }
    }
    if (gInitialsEmpty != 0) {
        gInitialsEmpty = 0;
        for (i = 0; i < 4; i++) { gEnteredName[i] = 0; }
    } else {
        for (i = 0; i < 4; i++) {
            gEnteredName[i] = gLastInitials[i];
        }
        for (i = 0; i < 3; i++) {
            if (gEnteredName[i] == 0) {
                break;
            }
        }
        gNameEntryLength = i;
        backSlot = (gNameEntrySlot + 8) % 16;
        gNameEntrySlotLetters[backSlot] = gNameEntrySlotLetters[(backSlot + 1) % 16] - 1;
        if (gNameEntrySlotLetters[backSlot] < 0) {
            gNameEntrySlotLetters[backSlot] += 0x1F;
        }
        gNameEntrySlot--;
        if (gNameEntrySlot < 0) {
            gNameEntrySlot = 0xF;
        }
        gNameEntryWheelAngle = gNameEntryTargetAngle = gNameEntrySlot * 6.2831855f / (f32) 16;
    }
    gNameEntryRecordSet = 0;
    switch (gGameSettings) {
    case 4:
        if (gDifficulty == 0) {
            firstRound = 1;
        } else {
            firstRound = 0;
        }
        for (i = firstRound; i < gRound + 1; i++) {
            course = gChampionshipCourses[gDifficulty][i];
            if (gTimeRecordRanks[course] == 1 || gNewLapRecords[course] != 0) {
                gNameEntryRecordSet = 1;
            }
        }
        break;
    case 0:
        if (gTimeRecordRank == 1 || gIsNewLapRecord != 0) {
            gNameEntryRecordSet = 1;
        }
        break;
    case 0xB:
        if (gStuntRecordRank == 1) {
            gNameEntryRecordSet = 1;
        }
        break;
    }
}

/* Draws the screen and handles its input. After the fade-out the new records of a championship are saved
 * and the VIEW RECORDS screen starts. */
Gfx *Menu_DrawNameEntry(Gfx *gfx) {
    s32 i;
    s16 course;

    if (gStateChanged != 0) {
        gStateChanged = 0;
    }
    gViewIndex = 0;
    gfx = Gfx_ClearDrawBuffer(gfx);
    gfx = Env_DrawBackground(gfx);
    gfx = Menu_DrawNameEntryWheel(gfx);
    gSPMatrix(gfx++, &gIdentityMtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gfx = Gfx_DrawCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = Menu_DrawNameEntryInitials(gfx);
    if (gGameState == 0x64) {
        Menu_HandleNameEntryInput();
    } else if (gFadeTransitionDone == 1) {
        if (gGameSettings == 4) {
            for (i = 0; i < gRound + 1; i++) {
                course = gChampionshipCourses[gDifficulty][i];
                if (gTimeRecordRanks[course] != 0 || gNewLapRecords[course] != 0) {
                    if (gReverseCourses != 0) {
                        Save_WriteReverseRecord(course);
                    } else {
                        Save_WriteTimeRecords(course);
                    }
                }
            }
        }
        Mode_StartViewRecords();
    }
    return gfx;
}

/* Draws the seven letters of the ring that are nearest to the front. */
Gfx *Menu_DrawNameEntryWheel(Gfx *gfx) {
    s32 i;
    s32 visible;
    s32 wraps;

    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gSPDisplayList(gfx++, segment1_dl_6F6C0);
    if (gNameEntryRecordSet != 0) {
        Course_SetupReflection(&gfx);
    }
    if (gNameEntryFirstSlot < gNameEntryLastSlot) {
        wraps = 0;
    } else {
        wraps = 1;
    }
    for (i = 0; i < 16; i++) {
        visible = 0;
        if (wraps == 0) {
            if (i >= gNameEntryFirstSlot && i <= gNameEntryLastSlot) {
                visible = 1;
            }
        } else {
            if (i >= gNameEntryFirstSlot || i <= gNameEntryLastSlot) {
                visible = 1;
            }
        }
        if (visible != 0) {
            gSPMatrix(gfx++, &gMenuPool->unk1380[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
            gSPDisplayList(gfx++, gNameEntryLetterModels[gNameEntrySlotLetters[i]]);
            gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
        }
    }
    return gfx;
}

/* Draws the title and the three frames with the initials entered so far. The frame of the next letter
 * blinks. */
Gfx *Menu_DrawNameEntryInitials(Gfx *gfx) {
    s32 i;
    s32 style;
    s32 letter;
    s32 x;
    s8 str[2];

    if (gNameEntryShowInitials == 0) {
        return gfx;
    }
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x36, 0x20, 0xD3, 0x18);
    gfx = Gfx_DrawPanel(gfx, 0, 0x65, 0xB1, 0x75, 0x1C);
    for (i = 0; i < 3; i++) {
        if (i == gNameEntryLength) {
            style = 6;
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gSPDisplayList(gfx++, gNameEntryFrameLists[i]);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_INITIALS_ENTRY, 0x48, 0x23, 0);
    for (i = 0; i < 3; i++) {
        str[0] = gEnteredName[i];
        str[1] = 0;
        for (letter = 0; letter < 29; letter++) {
            if (str[0] == gNameEntryLetterChars[letter]) {
                break;
            }
        }
        if (letter == 29) {
            x = 0;
        } else {
            x = gNameEntryLetterOffsets[letter];
        }
        gfx = Font_DrawString(gfx, 0, str, i * 26 + x + 0x7A, 0xB4);
    }
    return gfx;
}

/* Handles the buttons and the stick: left and right turn the ring by one letter, A, Z or START takes the
 * letter in front, B removes the last one. When the ring turns, the letter at the back is replaced, so that
 * 16 places show all 31 letters. */
void Menu_HandleNameEntryInput(void) {
    s32 backSlot;
    s32 nextSlot;
    s32 choice;
    s32 letter;

    switch (gNameEntryWheelState) {
    case WHEEL_DONE:
        Menu_StoreEnteredName();
        sprintf(gRaceInfo[1], "%s", gEnteredName);
        if (gGameSettings == 4) {
            Menu_LeaveNameEntry(0x42);
        } else if (gGameSettings == 0) {
            Mode_StartCourseRecords();
        } else if (gGameSettings == 11) {
            Mode_StartStuntRecords();
        }
        break;
    case WHEEL_RISING:
    case WHEEL_PAUSE:
    case WHEEL_SINKING:
    case WHEEL_AUTO_LEFT:
    case WHEEL_AUTO_RIGHT:
        break;
    case WHEEL_AUTO_NEXT:
        if (gNameEntryAutoTurn & 1) {
            gNameEntryWheelState = WHEEL_AUTO_LEFT;
            backSlot = (gNameEntrySlot + 8) % 16;
            gNameEntrySlotLetters[backSlot] = gNameEntrySlotLetters[(backSlot + 1) % 16] - 1;
            if (gNameEntrySlotLetters[backSlot] < 0) {
                gNameEntrySlotLetters[backSlot] += 31;
            }
            gNameEntrySlot--;
            if (gNameEntrySlot < 0) {
                gNameEntrySlot = 15;
            }
            if (gNameEntrySlotLetters[gNameEntrySlot] == 30) {
                gNameEntryAutoTurn = 0;
            }
            gNameEntryTargetAngle = gNameEntrySlot * 6.2831855f / 16;
            Audio_PlayEvent(0x2E, 0);
        } else if (gNameEntryAutoTurn & 2) {
            gNameEntryWheelState = WHEEL_AUTO_RIGHT;
            backSlot = (gNameEntrySlot + 8) % 16;
            nextSlot = backSlot - 1;
            if (nextSlot < 0) {
                nextSlot += 16;
            }
            gNameEntrySlotLetters[backSlot] = gNameEntrySlotLetters[nextSlot] + 1;
            if (gNameEntrySlotLetters[backSlot] >= 31) {
                gNameEntrySlotLetters[backSlot] -= 31;
            }
            gNameEntrySlot++;
            gNameEntryTargetAngle = gNameEntrySlot * 6.2831855f / 16;
            if (gNameEntrySlot >= 16) {
                gNameEntrySlot = 0;
            }
            if (gNameEntrySlotLetters[gNameEntrySlot] == 30) {
                gNameEntryAutoTurn = 0;
            }
            Audio_PlayEvent(0x2F, 0);
        }
        break;
    default:
        if (gInput[1] & (A_BUTTON | Z_TRIG | START_BUTTON)) {
            if (gNameEntryWheelState == WHEEL_IDLE) {
                choice = 0;
                letter = gNameEntrySlotLetters[gNameEntrySlot];
                if (gNameEntryLength < 3) {
                    choice = 1;
                    if (letter == 30) {
                        choice = 2;
                    }
                } else if (letter == 30) {
                    choice = 2;
                } else if (letter == 29) {
                    choice = 1;
                }
                if (choice != 0) {
                    gNameEntryWheelState = WHEEL_LETTER_JUMPS;
                    gNameEntryTimer = 0;
                    if (choice == 1) {
                        Audio_PlayEvent(0x1A, 0);
                    } else if (choice == 2) {
                        Audio_PlayEvent(0x30, 0);
                    } else if (choice == 3) {
                        Audio_PlayEvent(0x12, 0);
                    }
                }
            }
        } else if (gInput[1] & B_BUTTON) {
            if (gNameEntryWheelState == WHEEL_IDLE) {
                if (gNameEntryLength > 0) {
                    gNameEntryLength--;
                }
                gEnteredName[gNameEntryLength] = 0;
                Audio_PlayEvent(0x12, 0);
            }
        } else if ((gPads[gPadPorts].held & L_JPAD) || gPads[gPadPorts].stickX < -12) {
            if (gNameEntryWheelState == WHEEL_IDLE) {
                if (gPads[gPadPorts].held & L_JPAD) {
                    gNameEntryTurnSpeed = 1.0f;
                    gNameEntryTurnedByStick = 0;
                } else {
                    gNameEntryTurnSpeed = Menu_GetNameEntryStickSpeed();
                    gNameEntryTurnedByStick = 1;
                }
                gNameEntryWheelState = WHEEL_TURNING_LEFT;
                backSlot = (gNameEntrySlot + 8) % 16;
                gNameEntrySlotLetters[backSlot] = gNameEntrySlotLetters[(backSlot + 1) % 16] - 1;
                if (gNameEntrySlotLetters[backSlot] < 0) {
                    gNameEntrySlotLetters[backSlot] += 31;
                }
                gNameEntrySlot--;
                if (gNameEntrySlot < 0) {
                    gNameEntrySlot = 15;
                }
                gNameEntryTargetAngle = gNameEntrySlot * 6.2831855f / 16;
                Audio_PlayEvent(0x2E, 0);
            }
        } else if ((gPads[gPadPorts].held & R_JPAD) || gPads[gPadPorts].stickX > 12) {
            if (gNameEntryWheelState == WHEEL_IDLE) {
                if (gPads[gPadPorts].held & R_JPAD) {
                    gNameEntryTurnSpeed = 1.0f;
                    gNameEntryTurnedByStick = 0;
                } else {
                    gNameEntryTurnSpeed = Menu_GetNameEntryStickSpeed();
                    gNameEntryTurnedByStick = 1;
                }
                gNameEntryWheelState = WHEEL_TURNING_RIGHT;
                backSlot = (gNameEntrySlot + 8) % 16;
                nextSlot = backSlot - 1;
                if (nextSlot < 0) {
                    nextSlot += 16;
                }
                gNameEntrySlotLetters[backSlot] = gNameEntrySlotLetters[nextSlot] + 1;
                if (gNameEntrySlotLetters[backSlot] >= 31) {
                    gNameEntrySlotLetters[backSlot] -= 31;
                }
                gNameEntrySlot++;
                gNameEntryTargetAngle = gNameEntrySlot * 6.2831855f / 16;
                if (gNameEntrySlot >= 16) {
                    gNameEntrySlot = 0;
                }
                Audio_PlayEvent(0x2F, 0);
            }
        }
        break;
    }
}


/* Fades the screen out; nextState is the game state that follows. */
void Menu_LeaveNameEntry(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x65;
    gScreen = 6;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(1, 0xE, 0x14);
}

/* Writes the initials into each record that was set. Without any letter the first three letters of the
 * rider's name are used. The zero written after each name lies one byte behind its four bytes. */
void Menu_StoreEnteredName(void) {
    s32 i;
    s32 j;
    s16 course;

    if (gEnteredName[0] == 0) {
        for (j = 0; j < 3; j++) {
            gEnteredName[j] = gRiderProfiles[gRacerRiders][j];
        }
        gEnteredName[j] = 0;
        gInitialsEmpty = 1;
    }
    if (gGameSettings == 4) {
        for (i = 0; i < gRound + 1; i++) {
            course = gChampionshipCourses[gDifficulty][i];
            if (gTimeRecordRanks[course] != 0) {
                for (j = 0; j < 4; j++) {
                    if (gReverseCourses != 0) {
                        gReverseRecords[course].initials[j] = gEnteredName[j];
                    } else {
                        gTimeRecords[course][gTimeRecordRanks[course] - 1].initials[j] = gEnteredName[j];
                    }
                }
                if (gReverseCourses != 0) {
                    gReverseRecords[course].initials[j] = 0;
                } else {
                    gTimeRecords[course][gTimeRecordRanks[course] - 1].initials[j] = 0;
                }
            }
            if (gNewLapRecords[course] != 0) {
                for (j = 0; j < 4; j++) {
                    gLapRecords[course].initials[j] = gEnteredName[j];
                }
                gLapRecords[course].initials[j] = 0;
            }
        }
    } else if (gGameSettings == 11) {
        if (gStuntRecordRank != 0) {
            for (j = 0; j < 4; j++) {
                gStuntRecords[gCourseID][gStuntRecordRank - 1].initials[j] = gEnteredName[j];
            }
            gStuntRecords[gCourseID][gStuntRecordRank - 1].initials[j] = 0;
        }
    } else {
        if (gTimeRecordRanks[gCourseID] != 0) {
            for (j = 0; j < 4; j++) {
                if (gReverseCourses != 0) {
                    gReverseRecords[gCourseID].initials[j] = gEnteredName[j];
                } else {
                    gTimeRecords[gCourseID][gTimeRecordRanks[gCourseID] - 1].initials[j] = gEnteredName[j];
                }
            }
            if (gReverseCourses != 0) {
                gReverseRecords[gCourseID].initials[j] = 0;
            } else {
                gTimeRecords[gCourseID][gTimeRecordRanks[gCourseID] - 1].initials[j] = 0;
            }
        }
        if (gNewLapRecords[gCourseID] != 0) {
            for (j = 0; j < 4; j++) {
                gLapRecords[gCourseID].initials[j] = gEnteredName[j];
            }
            gLapRecords[gCourseID].initials[j] = 0;
        }
    }
}

/* Returns how fast the ring turns for the present stick position: 0.8 to 2.0. */
f32 Menu_GetNameEntryStickSpeed(void) {
    s32 deflection;
    f32 speed;
    s32 maxDeflection = 0x46;
    s32 minDeflection = 0xC;

    deflection = gPads[gPadPorts].stickX;
    if (deflection < 0) {
        deflection = -deflection;
    }
    if (deflection > maxDeflection) {
        deflection = maxDeflection;
    } else if (deflection < minDeflection) {
        deflection = minDeflection;
    }
    deflection -= minDeflection;
    speed = 2.0f * deflection / (maxDeflection - minDeflection);
    if (speed > 2.0f) {
        speed = 2.0f;
    }
    if (speed < 0.8f) {
        speed = 0.8f;
    }
    return speed;
}
