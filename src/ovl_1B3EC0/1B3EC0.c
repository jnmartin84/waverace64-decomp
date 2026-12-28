/* The title screen and the mode select menu on it (game states 2 to 4): Press START, then CHAMPIONSHIP,
 * TIME TRIALS, STUNT MODE, 2P VS. and OPTIONS, and the levels below the first four. Without input for 600
 * frames a demo starts. */
#include "common.h"
#include "menu.h"

struct ScrollingText { /* 0x0 */ s32 x; /* 0x4 */ s32 width; /* 0x8 */ s32 text; };
struct TitleMenuItem { /* 0x00 */ s16 nextPage; /* 0x04 */ s32 gameMode; /* 0x08 */ s32 text; /* 0x0C */ s32 textX; /* 0x10 */ s16 players; /* 0x12 */ s16 riders; /* 0x14 */ s16 level; /* 0x16 */ s16 action; };
struct TitleMenuPage { /* 0x00 */ struct TitleMenuItem *items; /* 0x04 */ s32 numItems; /* 0x08 */ s32 numSelectable; /* 0x0C */ s32 textX; /* 0x10 */ s32 textY; /* 0x14 */ s32 lockByLevel; };

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };

#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2
struct GameSettings { /* 0x00 */ s32 mode; /* 0x04 */ s16 players; /* 0x06 */ s16 riders; /* 0x08 */ s32 waveLevel; /* 0x0C */ s32 missesAllowed; /* 0x10 */ s32 laps; /* 0x14 */ s32 handicap; };
extern Gfx segment1_dl_6F628[];
extern struct GameSettings gGameSettings;
extern s16 gWarmUpCount;
extern s16 gReverseCourses;
extern s16 gChampionshipCourses[][8];
extern s32 gConditions[3][3];
extern s32 gRoundCourse;
extern s32 gRound;
extern s32 gDifficulty;
extern s32 gTotalPoints[4];
extern s32 gRoundPoints[][4];
extern s32 gRoundTimes[];
extern s32 gVersusWins[];
extern s32 gChampionshipStarted;
extern s8 gSaveFlags;
extern u8 title_copyright_line[];
extern Gfx title_dl_226F8[];
Gfx *Title_DrawMenu(Gfx *gfx);
void Title_HandleMenuInput(void);
extern s32 gNextFrameRetraces;
extern s32 gModeMenuCursor;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void Title_EnterMenuScreen(void);
void Title_Leave(s32 nextState);
extern Gfx segment1_dl_6F168[];
extern s16 gFadeTransitionDone;
Gfx *Title_DrawNoControllerMessage(Gfx *gfx);
extern s32 gPadCount;
extern u8 title_dl_22F88[];
extern s32 gFreeMemory;
extern s32 gRiderControl;
extern struct InputRecord gInput[];
extern s16 gSkipTitle;

s32 gTitleReverseUnlocked = 0;
s32 gTitleShowMemorySize = 0;                       /* nothing sets it */
s32 gTitleStartTimer = 0;
s32 gTitleMenuDepth = 0;
s32 gTitleMenuTopY = 0x4E;
s32 gTitleLevelUnlocked[4] = { 1, 0, 0, 0 };        /* [3] is the step of the title: 0 Press START, 1 menu */
s32 gTitleBlinkTimer = 0;
s32 gTitleInputDelay = 0;
s32 gTitleNoController = 0;
struct ScrollingText gTitleScrollingTexts[2] = { { 0x137, 0x188, 0x1E }, { 0x2BF, 0x1A8, 0x1F } };
s32 D_802C6C08_ovl_1B3EC0 = 0;
s16 D_802C6C0C_ovl_1B3EC0[14] = { 2, 2, 2, 1, 1, 1, 8, 8, 8, 8, 8, 8, 8, 0 };
struct TitleMenuItem gTitleModeItems[5] = { { 1, -1, 0x12, 0xE, 0, 0, 0, 3 }, { -1, 0, 0x13,
    0x17, 1, 1, 0, 0 }, { -1, 0xB, 0x3B, 0x16, 1, 1, 2, 0 }, { -1, 1, 0x14, 0x2B, 2, 2, 0, 0 }, { -1, 5,
    0x15, 0x22, 1, 1, 0, 0 } };
struct TitleMenuItem gTitleChampionshipItems[3] = { { 2, 4, 0x16, 0x23, 0, 0, 0, 1 }, { -1, 4, 0x17,
    0x2B, 1, 4, 1, 0 }, { -1, 4, 0x18, 0x23, 1, 4, 2, 0 } };
struct TitleMenuItem gTitleWarmUpItems[2] = { { -1, 4, 0x46, 0x1D, 1, 1, 0, 0 }, { -1, 4, 0x45,
    4, 1, 4, 0, 2 } };
struct TitleMenuItem gTitleTimeTrialItems[3] = { { -1, 0, 0x16, 0x23, 1, 1, 0, 0 }, { -1, 0, 0x17,
    0x2B, 1, 1, 1, 0 }, { -1, 0, 0x18, 0x23, 1, 1, 2, 0 } };
struct TitleMenuItem gTitleVersusItems[3] = { { -1, 1, 0x16, 0x23, 2, 2, 0, 0 }, { -1, 1, 0x17,
    0x2B, 2, 2, 1, 0 }, { -1, 1, 0x18, 0x23, 2, 2, 2, 0 } };
struct TitleMenuItem gTitleReverseItems[4] = { { 2, 4, 0x16, 0x23, 0, 0, 0, 0 }, { -1, 4, 0x17,
    0x2B, 1, 4, 1, 0 }, { -1, 4, 0x18, 0x23, 1, 4, 2, 0 }, { -1, 4, 0x59, 0x21, 1, 4, 2, 4 } };
struct TitleMenuPage gTitleMenuPages[6] = { { &gTitleModeItems, 5, 5, 0x62, 0x4E, 0 }, {
    &gTitleChampionshipItems, 3, 1, 0x62, 0x4E, 1 }, { &gTitleWarmUpItems, 2, 2, 0x62, 0x4E, 0 }, {
    &gTitleTimeTrialItems, 3, 1, 0x62, 0x4E, 1 }, { &gTitleVersusItems, 3, 1, 0x62, 0x4E, 1 }, {
    &gTitleReverseItems, 4, 4, 0x62, 0x4E, 0 } };
s32 gTitleMenuPage;                                 /* index in gTitleMenuPages */
s32 gTitleMenuCursor;
s32 gTitleCursorHistory[4];
s32 gTitlePageHistory[4];
s32 gTitleNumLevelsUnlocked;
s32 gTitleNumItems;
s32 gTitleNumSelectable;
s32 gTitleIdleTimer;

/* State 2: the small logo over the course, until a button starts the title. Can show the size of the
 * memory, but nothing in this file asks for it. */
Gfx *Title_DrawFirstScreen(Gfx *gfx) {
    char text[0x14];

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gPadCount == 0) {
            gTitleNoController = 1;
        }
        gfx = Gfx_ClearFrameBuffers(gfx);
        return gfx;
    }
    gfx = Game_DrawScene(gfx);
    gSPDisplayList(gfx++, title_dl_22F88);
    gSPDisplayList(gfx++, segment1_dl_6F168);
    if (gTitleShowMemorySize != 0) {
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        sprintf(text, "%8XH", gFreeMemory);
        gfx = Font_DrawString(gfx, 1, text, 0x1C, 0x28);
        sprintf(text, "%dKB", (s32) gFreeMemory / 1024);
        gfx = Font_DrawString(gfx, 1, text, 0x1C, 0x3C);
    }
    if (gTitleNoController != 0) {
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Title_DrawNoControllerMessage(gfx);
    }
    if (gTitleStartTimer < 0x14) {
        gTitleStartTimer += 1;
        if (gTitleStartTimer == 0x14) {
            gRiderControl = 2;
        }
    }
    if ((gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) || (gSkipTitle != 0)) {
        gSkipTitle = 0;
        Title_EnterMenuScreen();
    }
    Math_Rand();
    return gfx;
}

/* Does nothing; no C code calls it. */
void func_802C5A74_ovl_1B3EC0(void) {
}

/* State 3: draws the title with Press START or the menu, and handles its input. On the first frame the
 * levels that can be chosen are read from the settings. */
Gfx *Title_Draw(Gfx *gfx) {
    s32 i;
    s32 y;

    if (gStateChanged != 0) {
        gStateChanged = 0;
        gTitleNumLevelsUnlocked = 1;
        if (gSaveFlags & 1) {
            gTitleNumLevelsUnlocked += 1;
            gTitleLevelUnlocked[1] = 1;
        }
        if (gSaveFlags & 2) {
            gTitleNumLevelsUnlocked += 1;
            gTitleLevelUnlocked[2] = 1;
        }
        if (gSaveFlags & 8) {
            gTitleReverseUnlocked = 1;
        }
    }
    gfx = Game_DrawScene(gfx);
    switch (gTitleLevelUnlocked[3]) {
    case 0:
        gSPDisplayList(gfx++, title_dl_226F8);
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (gTitleNoController == 0) {
            y = 0xA6;
        } else {
            y = 0x8C;
        }
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_COPYRIGHT, 0x5F, y + 0x14, 2);
        gDPLoadTextureBlock(gfx++, title_copyright_line, G_IM_FMT_IA, G_IM_SIZ_8b, 256, 6, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, 32 << 2, (y + 0x2C) << 2, 288 << 2, (y + 0x32) << 2, 0, 0, 0, 0x400, 0x400);
        if ((gTitleNoController == 0) && (gTitleInputDelay == 0x14)) {
            if ((gTitleBlinkTimer % 30) < 0x14) {
                gfx = Font_SetStyle(gfx, 7, 0xFF, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, NORMAL_TEXT_PRESS_START, 0x5E, 0xA6, 2);
            }
            gTitleBlinkTimer += 1;
            if (gTitleBlinkTimer >= 0x1E) {
                gTitleBlinkTimer = 0;
            }
        }
        gSPDisplayList(gfx++, segment1_dl_6F168);
        break;
    case 1:
        gfx = Title_DrawMenu(gfx);
        gSPDisplayList(gfx++, segment1_dl_6F168);
        for (i = 0; i < gTitleNumItems; i++) {
            gDPFillRectangle(gfx++, 89, i * 0x14 + gTitleMenuTopY - 3, 231, i * 0x14 + gTitleMenuTopY + 0xE);
        }
        break;
    }
    if (gTitleNoController != 0) {
        gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Title_DrawNoControllerMessage(gfx);
    }
    if (gTitleStartTimer < 0x14) {
        gTitleStartTimer += 1;
        if (gTitleStartTimer == 0x14) {
            gRiderControl = 2;
        }
    }
    switch (gTitleLevelUnlocked[3]) {
    case 0:
        if (gTitleInputDelay < 0x14) {
            gTitleInputDelay += 1;
        }
        if ((gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) && (gTitleInputDelay == 0x14)) {
            gTitleLevelUnlocked[3] = 1;
            gTitleIdleTimer = 0;
            Audio_PlayEvent(0x11, 0);
        } else {
            gTitleIdleTimer += 1;
            if (gTitleIdleTimer >= 0x258) {
                Title_Leave(7);
            }
        }
        break;
    case 1:
        Title_HandleMenuInput();
        break;
    }
    return gfx;
}

/* Draws the items of the present menu page. Levels that are still locked are grey, the chosen item blinks. */
Gfx *Title_DrawMenu(Gfx *gfx) {
    s32 i;
    u32 dy;
    s32 x;
    char *y;
    struct TitleMenuPage *page;
    struct TitleMenuItem *item;
    struct TitleMenuItem *items;

    page = &gTitleMenuPages[gTitleMenuPage];
    items = page->items;
    gTitleNumItems = page->numItems;
    gTitleNumSelectable = page->numSelectable;
    if (page->lockByLevel != 0) {
        gTitleNumSelectable = gTitleNumLevelsUnlocked;
    }
    x = page->textX;
    gTitleMenuTopY = page->textY;
    y = (char *) gTitleMenuTopY;
    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < gTitleNumItems; i++) {
        dy = i * 0x14;
        gfx = Gfx_DrawPanel(gfx, 0, 0x5A, (s32) (dy + y - 2), 0x8C, 0xF);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    item = items;
    for (i = 0; i < gTitleNumItems; i++, item++) {
        if (i == gTitleMenuCursor) {
            continue;
        }
        dy = i * 0x14;
        if (page->lockByLevel != 0) {
            gfx = Font_SetStyle(gfx, (gTitleLevelUnlocked[i] != 0) ? 0 : 7, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, item->text, item->textX + x, (s32) (y + dy + 1), 0);
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    item = &items[gTitleMenuCursor];
    gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, item->text, item->textX + x, (s32) (y + 1 + gTitleMenuCursor * 0x14), 0);
    gfx = Menu_DrawBanners(gfx);
    return gfx;
}

/* Handles the buttons. Choosing an item opens its next page, or fills in the settings of the game and
 * leaves. B goes back a page. */
void Title_HandleMenuInput(void) {
    s32 i;
    s32 index;
    s32 noButton;
    s32 next;
    struct TitleMenuPage *page;
    struct TitleMenuItem *items;
    struct TitleMenuItem *item;

    page = gTitleMenuPages;
    page += gTitleMenuPage;
    items = page->items;
    noButton = 1;
    if (gInput->pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        noButton = 0;
        gTitleCursorHistory[gTitleMenuDepth] = index = gTitleMenuCursor;
        if (1) {}
        gTitlePageHistory[gTitleMenuDepth] = gTitleMenuPage;
        if (gTitleMenuDepth < 2) {
            gTitleMenuDepth += 1;
        }
        if (gTitleMenuPage == 0) {
            gModeMenuCursor = index;
        }
        item = index + items;
        next = item->nextPage;
        if (next == -1) {
            item = page->items;
            item += index;
            gGameSettings.mode = item->gameMode;
            gGameSettings.players = item->players;
            gGameSettings.riders = item->riders;
            gDifficulty = item->level;
            if (item->action == 4) {
                gReverseCourses = 1;
            }
            switch (gGameSettings.mode) {
            case 4:
                gGameSettings.waveLevel = 0;
                gGameSettings.handicap = 0;
                if (gDifficulty == 0) {
                    gGameSettings.missesAllowed = gConditions[0][1];
                    gGameSettings.laps = gConditions[0][2];
                } else if (gDifficulty == 1) {
                    gGameSettings.missesAllowed = gConditions[1][1];
                    gGameSettings.laps = gConditions[1][2];
                } else {
                    gGameSettings.missesAllowed = gConditions[2][1];
                    gGameSettings.laps = gConditions[2][2];
                }
                next = 0xA;
                gChampionshipStarted = 1;
                for (i = 0; i < 4; i++) {
                    gTotalPoints[i] = 0;
                }
                gRound = 0;
                if (item->action == 2) {
                    gRound = 1;
                }
                gRoundCourse = gChampionshipCourses[gDifficulty][gRound];
                for (i = 0; i < 8; i++) {
                    for (index = 0; index < 4; index++) { gRoundPoints[i][index] = 0; } gRoundTimes[i] = 0;
                }
                break;
            case 0:
                next = 0xA;
                gGameSettings.waveLevel = 0;
                gGameSettings.handicap = 0;
                break;
            case 11:
                next = 0xA;
                gGameSettings.waveLevel = 0;
                gGameSettings.missesAllowed = 1;
                gGameSettings.laps = 1;
                gGameSettings.handicap = 0;
                break;
            case 1:
                gVersusWins[0] = gVersusWins[1] = 0;
                next = 0xA;
                gGameSettings.waveLevel = 0;
                gGameSettings.handicap = 0;
                break;
            case 5:
                next = 0x3C;
                break;
            default:
                next = 2;
                break;
            }
            Audio_PlayEvent(0x37, 0);
            Title_Leave(next);
        } else {
            gTitleMenuPage = next;
            gTitleMenuCursor = 0;
            index = item->action;
            switch (index) {
            case 1:
                if (gWarmUpCount > 0) {
                    gTitleMenuCursor = 1;
                }
                break;
            case 3:
                if (gTitleReverseUnlocked != 0) {
                    gTitleMenuPage = 5;
                }
                break;
            }
            index = (s32) gTitleMenuPages + gTitleMenuPage * 0x18;
            gTitleMenuTopY = ((struct TitleMenuPage *) index)->textY;
            Audio_PlayEvent(0x11, 0);
        }
    } else if (gInput->pressed & B_BUTTON) {
        noButton = 0;
        if (gTitleMenuPage != 0) {
            if (gTitleMenuDepth > 0) {
                gTitleMenuDepth -= 1;
            }
            gTitleMenuPage = gTitlePageHistory[gTitleMenuDepth];
            if (1) {}
            gTitleMenuCursor = gTitleCursorHistory[gTitleMenuDepth];
            index = (s32) gTitleMenuPages + gTitleMenuPage * 0x18;
            gTitleMenuTopY = ((struct TitleMenuPage *) index)->textY;
            Audio_PlayEvent(0x16, 0);
        }
    } else if (gInput->pressed & U_JPAD) {
        gTitleMenuCursor -= 1;
        if (gTitleMenuCursor < 0) {
            gTitleMenuCursor = gTitleNumSelectable - 1;
        }
        gStateTimer = 0;
        Audio_PlayEvent(0x10, 0);
    } else if (gInput->pressed & D_JPAD) {
        gTitleMenuCursor += 1;
        if (gTitleMenuCursor >= gTitleNumSelectable) {
            gTitleMenuCursor = 0;
        }
        gStateTimer = 0;
        Audio_PlayEvent(0x10, 0);
    }
    if (noButton != 0) {
        if ((gInput->pressed == 0) && (gInput->held == 0)) { gTitleIdleTimer += 1; } else {
            gTitleIdleTimer = 0;
        }
        if (gTitleIdleTimer >= 0x258) {
            Title_Leave(7);
        }
    }
    Math_Rand();
}


/* Starts state 3. */
void Title_EnterMenuScreen(void) {
    gPreviousGameState = gGameState;
    gNextGameState = 0;
    gGameState = 3;
    gScreen = 0;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    gTitleMenuCursor = gModeMenuCursor;
    gTitleMenuPage = 0;
    Font_ResetPulse();
    Menu_AddBanner(BANNER_NONE, 0);
    Menu_AddBanner(BANNER_CURSOR, 0);
    Menu_AddBanner(BANNER_CURSOR, 1);
    gTitleLevelUnlocked[3] = 0;
    gTitleIdleTimer = 0;
    Audio_PlayEvent(0x2D, 0);
}

/* State 4: waits for the fade-out and starts the chosen screen. */
Gfx *Title_DrawLeaving(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
    }
    gfx = Game_DrawScene(gfx);
    gSPDisplayList(gfx++, segment1_dl_6F168);
    if (gFadeTransitionDone == 1) {
        switch (gNextGameState) {                       /* irregular */
        case 0xA:
            Mode_StartRiderSelect();
            break;
        case 0x3C:
            Mode_StartOptions();
            break;
        case 0x2:
            Mode_StartTitle();
            break;
        case 0x7:
            Mode_StartDemo();
            break;
        }
    }
    return gfx;
}


/* Fades out; nextState is the game state that follows. */
void Title_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 4;
    gScreen = 0;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 3;
    FadeTransition_Set(1, 4, 0);
    Menu_AddBanner(BANNER_NONE, 0);
    if (gNextGameState == 0xA) {
        Audio_FadeOutScene(1);
        return;
    }
    if (gNextGameState == 0x3C) {
        Audio_FadeOutScene(9);
    }
}

/* Moves two lines from right to left along the bottom: no controller is connected, connect it and switch on
 * again. */
Gfx *Title_DrawNoControllerMessage(Gfx *gfx) {
    struct ScrollingText *line;
    s32 i;
    s32 numGone;

    numGone = 0;
    for (i = 0, line = gTitleScrollingTexts; i != 2; i++, line++) {
        line->x -= 2;
        if (line->x >= (8 - line->width)) {
            gfx = Menu_DrawTextImage(gfx, TEXT_TIP, line->text, line->x, 0xC4, 6);
        } else {
            numGone += 1;
        }
    }
    if (numGone == 2) {
        gTitleScrollingTexts[0].x = 0x137;
        gTitleScrollingTexts[1].x = 0x2BF;
    }
    return gfx;
}
