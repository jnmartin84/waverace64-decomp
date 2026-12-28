/* The COURSE SELECT screen of time trials, stunt mode and 2P VS. (game states 20 and 21): the list of
 * courses with the best times, a turning model of the course, then a panel with the level and, for two
 * players, HANDICAP. */
#include "common.h"
#include "menu.h"

struct PanelText { /* 0x0 */ s16 x; /* 0x4 */ s32 text; };

#define gTexRect_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); } gImmp1(pkt, G_RDPHALF1_, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)))
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2

struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
struct GameSettings { /* 0x00 */ s32 mode; /* 0x04 */ s16 players; /* 0x06 */ s16 riders; /* 0x08 */ s32 waveLevel; /* 0x0C */ s32 missesAllowed; /* 0x10 */ s32 laps; /* 0x14 */ s32 handicap; };

#define G_PERSPNORM_ 0xB4
extern u32 gCourseModelRoute[][2];
extern u32 gCourseModelRouteStunt[][2];
extern Gfx course_select_dl_6E00[];
extern s32 gFrameBuffers[];
extern s32 gDrawBufferIndex;
extern Mtx gMenuPoolSeg_A40[];
extern Vp segment1_viewport_menu_1;
extern Gfx segment1_dl_6F748[];
extern u32 gCourseModelLand[][2];
void CourseSelect_ChooseCourse(void);
void CourseSelect_AnimatePanel(void);
void CourseSelect_ChooseLevel(void);
void CourseSelect_ChooseHandicap(void);
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void CourseSelect_HandleInput(void);
void CourseSelect_Leave(s32 nextState);
void CourseSelect_Init(void);
/* the turning model of a course and three factors for it; main/23F40 describes the fields */
struct CourseModelView { /* 0x00 */ f32 scale; /* 0x04 */ f32 fov; /* 0x08 */ f32 at[3]; /* 0x14 */ f32 distance; /* 0x18 */ f32 yaw; /* 0x1C */ f32 yawSpeed; /* 0x20 */ f32 elevation; /* 0x24 */ f32 unk24; /* 0x28 */ Lights1 lights; };
struct CourseModelFactors { /* 0x0 */ f32 scale; /* 0x4 */ f32 distance; /* 0x8 */ f32 yawSpeed; };
extern struct CourseModelView gCourseModelView;
extern struct CourseModelFactors gCourseModelFactors;
extern struct CourseModelView *gCourseModelViews[9];
extern struct CourseModelFactors gModelFactorsDolphinPark, gModelFactorsSunnyBeach, gModelFactorsSunsetBay, gModelFactorsMarineFortress, gModelFactorsDrakeLake, gModelFactorsPortBlue, gModelFactorsTwilightCity, gModelFactorsSouthernIsland, gModelFactorsGlacierCoast;
extern s32 gMenuCourseOrder[];
extern s32 gCourseCursor;
struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[4]; };
extern struct S_801CE5F8 *gMenuPool;
extern struct InputRecord gInput[];
extern s32 gHandicapCursor;
extern struct GameSettings gGameSettings;
Gfx *CourseSelect_DrawScreen(Gfx *gfx);
extern s32 gViewIndex;
extern s32 gCourseID;
extern Gfx segment1_dl_6F168[];
extern s16 gFadeTransitionDone;
extern s32 gSkipCourseLists;
extern s32 D_801C3A10[48];
extern u8 course_select_level_panel[];
extern s8 gSaveFlags;
extern s32 gFurthestRound[];
extern s16 gChampionshipCourses[][8];
extern s32 gDifficulty;
extern s16 gReverseCourses;

s32 gCourseSelectCourseChanged = 1;
s32 gCourseSelectStuntMode = 0;
s32 gCourseSelectStep = 0;                          /* 0 course, 1 panel moves, 2 level, 3 handicap */
s32 gCourseSelectPanelTimer = 0;
s32 gCourseSelectPanelVisible = 0;
s32 gCourseSelectPanelDirection = 0;                /* 1 opens, 2 closes */
s32 gCourseSelectLevelShown = 0;
s32 gCourseSelectLevelCursor = 0;                   /* 3 is REVERSE */
s32 gCourseSelectLevelHighlighted = 1;
s32 gCourseSelectHandicapActive = 0;
s32 gCourseSelectCourseOpen[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
s32 gCourseSelectLevelOpen[9][4] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0,
    0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
/* the factors for the model of each course */
struct CourseModelFactors *gCourseSelectModelFactors[9] = {
    &gModelFactorsDolphinPark, &gModelFactorsSunnyBeach, &gModelFactorsSunsetBay, &gModelFactorsMarineFortress, &gModelFactorsDrakeLake, &gModelFactorsPortBlue, &gModelFactorsTwilightCity, &gModelFactorsSouthernIsland, &gModelFactorsGlacierCoast,
};
struct PanelText gCourseSelectLevelTexts[4] = { { 0, 0x16 }, { 8, 0x17 }, { 0, 0x18 }, { -2, 0x59 } };
struct PanelText gCourseSelectOnOffTexts[2] = { { 0, 0x37 }, { 0x20, 0x38 } };
s32 gCourseSelectNameShift[9] = { 0, 2, 6, -9, 6, 0xA, 1, -9, -3 };
s32 D_802C76A0_ovl_1BE0B0;
s32 gCourseSelectFirstCourse;
s32 gCourseSelectPrevCursor;
u16 gCourseSelectPerspNorm[2];
s32 gCourseSelectPad;                               /* 0 first player, 2 both */
s32 gCourseSelectPanelX;
s32 gCourseSelectPanelY;
s32 gCourseSelectPanelWidth;
s32 gCourseSelectPanelHeight;
s32 gCourseSelectReverseOpen;
s32 gCourseSelectPanelLayout;
s32 gCourseSelectFirstLevel;
s32 gCourseSelectNumLevels;
struct TimeRecord { /* 0x00 */ s32 time; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s32 difficulty; /* 0x10 */ s8 initials[4]; };
struct StuntRecord { /* 0x00 */ s32 score; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s8 initials[4]; };
extern struct TimeRecord gTimeRecords[][3];
extern struct TimeRecord gLapRecords[];
extern struct TimeRecord gReverseRecords[];
extern struct StuntRecord gStuntRecords[][3];
extern s32 gCourseNameSmallTexts[];
extern Gfx segment1_dl_6F628[];
extern Gfx course_select_dl_6DB0[];
extern u8 course_select_lower_panel[];

/* Starts the screen, and turns the model of the course. */
void CourseSelect_Update(void) {
    if ((gStateChanged != 0) && (gGameState == 0x14)) {
        CourseSelect_Init();
    }
    if (gCourseSelectCourseChanged != 0) {
        gCourseSelectCourseChanged = 0;
        Gfx_CopyCourseModelView(&gCourseModelView, gCourseModelViews[gMenuCourseOrder[gCourseCursor]]);
        Gfx_CopyCourseModelFactors(&gCourseModelFactors, gCourseSelectModelFactors[gMenuCourseOrder[gCourseCursor]]);
    }
    Gfx_SetupCourseModelView((s32) gMenuPool + 0xA80, (s32) gMenuPool + 0x1780, (s32) gMenuPool + 0xA40, gCourseSelectPerspNorm, &gCourseModelView, &gCourseModelFactors);
}

/* Finds out which courses and levels can be chosen: those of the rounds reached in the championship. */
void CourseSelect_Init(void) {
    s32 i;
    s32 j;
    s32 anyLevel;
    s16 course;

    if (gGameSettings.mode == 0xB) {
        gCourseSelectStuntMode = 1;
    } else {
        gCourseSelectStuntMode = 0;
    }
    if (gGameSettings.players == 1) {
        gCourseSelectPad = 0;
        if (gSaveFlags & 8) {
            gCourseSelectPanelLayout = 1;
            gCourseSelectNumLevels = 4;
            gCourseSelectReverseOpen = 1;
        } else {
            gCourseSelectPanelLayout = 0;
            gCourseSelectNumLevels = 3;
            gCourseSelectReverseOpen = 0;
        }
    } else {
        gCourseSelectPad = 2;
        if (gSaveFlags & 8) {
            gCourseSelectPanelLayout = 3;
            gCourseSelectNumLevels = 4;
            gCourseSelectReverseOpen = 1;
        } else {
            gCourseSelectPanelLayout = 2;
            gCourseSelectNumLevels = 3;
            gCourseSelectReverseOpen = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < gFurthestRound[i] + 1; j++) {
            if (i == 3) {
                course = gChampionshipCourses[i - 1][j];
            } else {
                course = gChampionshipCourses[i][j];
            }
            gCourseSelectLevelOpen[course][i] = 1;
        }
    }
    if ((gGameSettings.mode == 0) || (gGameSettings.mode == 1)) {
        if (!(gSaveFlags & 1)) {
            gCourseSelectLevelOpen[1][1] = 0;
        }
        if (!(gSaveFlags & 2)) {
            gCourseSelectLevelOpen[1][2] = 0;
        }
    }
    for (i = 0; i < 9; i++) {
        anyLevel = 0;
        for (j = 0; j < 4; j++) {
            if (gCourseSelectLevelOpen[i][j] != 0) {
                anyLevel = 1;
                break;
            }
        }
        if (anyLevel != 0) {
            gCourseSelectCourseOpen[i] = 1;
        }
    }
    if ((gGameSettings.mode == 0) || (gGameSettings.mode == 1)) {
        gCourseSelectCourseOpen[0] = 0;
    }
    if (gGameSettings.players == 1) {
        if (gGameSettings.mode == 0) {
            gCourseSelectFirstCourse = 1;
        } else {
            gCourseSelectFirstCourse = 0;
        }
    } else {
        gCourseSelectFirstCourse = 1;
    }
    if (gCourseCursor < gCourseSelectFirstCourse) {
        gCourseCursor = gCourseSelectFirstCourse;
    }
}

/* Draws the screen and handles its input. After the fade-out starts the race or returns to the watercraft
 * select screen. */
Gfx *CourseSelect_Draw(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x14) {
            osViBlack(NULL);
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gCourseSelectPrevCursor = gCourseCursor;
    gViewIndex = 0;
    gfx = Env_DrawBackground(gfx);
    gfx = Gfx_FillCourseBackground(gfx, gCourseID);
    gfx = Env_DrawWater(gfx);
    gfx = CourseSelect_DrawScreen(gfx);
    gSPDisplayList(gfx++, segment1_dl_6F168);
    if (gGameState == 0x14) {
        CourseSelect_HandleInput();
    } else if (gFadeTransitionDone == 1) {
        if (gNextGameState != 0xA) {
            if (gNextGameState == 0x28) {
                gCourseID = gMenuCourseOrder[gCourseCursor];
                if (gSkipCourseLists != 0) {
                    gCourseID = D_801C3A10[0];
                }
                Game_StartRace();
            }
        } else {
            Mode_StartRiderSelect();
        }
    }
    return gfx;
}

/* Draws the list, the best times or the best score, and the panel. */
Gfx *CourseSelect_DrawScreen(Gfx *gfx) {
    s32 i;
    s32 style;
    s32 dy;
    s32 y;
    s32 height;
    struct PanelText *p;
    s32 unused[9];

    gSPDisplayList(gfx++, course_select_dl_6DB0);
    gDPFillRectangle(gfx++, 150, 53, 291, 158);
    gfx = CourseSelect_DrawCourseModel(gfx);
    if (gCourseSelectPanelVisible != 0) {
        gSPDisplayList(gfx++, course_select_dl_6DB0);
        gDPFillRectangle(gfx++, gCourseSelectPanelX + 8, gCourseSelectPanelY + 0x14, gCourseSelectPanelX + gCourseSelectPanelWidth + 7, gCourseSelectPanelY + gCourseSelectPanelHeight + 0x13);
    }
    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, 0x1C, 0x18, 0x108, 0x18);
    if (gGameSettings.mode == 0xB) {
        gfx = Gfx_DrawPanel(gfx, 0, 0xAB, 0xB9, 0x65, 0xA);
        gfx = Gfx_DrawPanel(gfx, 0, 0xAB, 0xC5, 0x65, 0x10);
    } else {
        gfx = Gfx_DrawPanel(gfx, 0, 0xAB, 0xA1, 0x65, 0xC);
        gfx = Gfx_DrawPanel(gfx, 0, 0xAB, 0xAE, 0x65, 0xC);
        gfx = Gfx_DrawPanel(gfx, 0, 0xAB, 0xBC, 0x65, 0xC);
        gfx = Gfx_DrawPanel(gfx, 0, 0xAB, 0xC9, 0x65, 0xC);
    }
    for (i = 0; i < 9; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, 0x1C, i * 0x12 + 0x35, 0x76, 0x10);
    }
    if (gCourseSelectLevelShown != 0) {
        switch (gCourseSelectPanelLayout) {
        case 0:
        case 1:
            gfx = CourseSelect_DrawLevelPanel(gfx, 0xA2, 0x49);
            break;
        case 2:
        case 3:
            gfx = CourseSelect_DrawLevelPanel(gfx, 0xA2, 0x37);
            for (i = 0; i < 2; i++) {
                if (i != 1) {
                    height = 0x11;
                } else {
                    height = 0x10;
                }
                gDPLoadTextureTile(gfx++, &course_select_lower_panel[(i * 0x7D6) << 1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 118, height, 0, 0, 117, height - 1, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gTexRect_(gfx++, 0xA2 << 2, (i * 0x11 + 0x7C) << 2, 0x118 << 2, (i * 0x11 + height + 0x7C) << 2, 0, 0, 0, 0x400, 0x400);
            }
            break;
        }
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, TEXT_TITLE, TITLE_TEXT_COURSE_SELECT, 0x40, 0x1B, 0);
    if (gGameSettings.mode == 0xB) {
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_BEST_SCORE, 0xBF, 0xBA, 0);
        gfx = Gfx_DrawFiveDigits(gfx, 2, gStuntRecords[gMenuCourseOrder[gCourseCursor]][0].score, 0xBF, 0xC8);
    } else {
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_BEST_TIME, 0xC3, 0xA3, 0);
        gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_BEST_LAP, 0xC5, 0xBE, 0);
        if ((gCourseSelectLevelCursor == 3) && (gCourseSelectLevelShown != 0)) {
            gfx = Font_DrawTime(gfx, 1, gReverseRecords[gMenuCourseOrder[gCourseCursor]].time, 0xC3, 0xB0);
            gfx = Font_DrawString(gfx, 1, "-'--@---", 0xC3, 0xCB);
        } else {
            gfx = Font_DrawTime(gfx, 1, gTimeRecords[gMenuCourseOrder[gCourseCursor]][0].time, 0xC3, 0xB0);
            gfx = Font_DrawTime(gfx, 1, gLapRecords[gMenuCourseOrder[gCourseCursor]].time, 0xC3, 0xCB);
        }
    }
    for (i = 0; i < 9; i++) {
        if (i == gCourseCursor) {
            style = 6;
        } else if (gCourseSelectCourseOpen[gMenuCourseOrder[i]] != 0) {
            style = 0;
        } else {
            style = 7;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, gCourseNameSmallTexts[gMenuCourseOrder[i]], gCourseSelectNameShift[gMenuCourseOrder[i]] + 0x30, i * 0x12 + 0x38, 0);
    }
    if (gCourseSelectLevelShown != 0) {
        dy = 0;
        if (gGameSettings.players == 1) {
            if (gCourseSelectReverseOpen != 0) {
                dy = -6;
            }
            y = 0x41;
        } else {
            if (gCourseSelectReverseOpen != 0) {
                dy = -8;
            }
            y = 0x2F;
            gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, TEXT_SMALL, SMALL_TEXT_HANDICAP, 0xC3, 0x80, 0);
            for (i = 0; i < 2; i++) {
                p = &gCourseSelectOnOffTexts[i];
                if (gCourseSelectHandicapActive != 0) {
                    if (i == gHandicapCursor) {
                        style = 6;
                    } else {
                        style = 0;
                    }
                } else {
                    style = 0;
                }
                gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, p->text, p->x + 0xC1, 0x8F - i, 0);
            }
        }
        for (i = 0, p = gCourseSelectLevelTexts; i < gCourseSelectNumLevels; i++, p++) {
            if (gCourseSelectLevelHighlighted != 0) {
                if (i == gCourseSelectLevelCursor) {
                    style = 6;
                } else if (gCourseSelectLevelOpen[gMenuCourseOrder[gCourseCursor]][i] == 0) {
                    style = 7;
                } else {
                    style = 0;
                }
            } else {
                if (gCourseSelectLevelOpen[gMenuCourseOrder[gCourseCursor]][i] == 0) {
                    style = 7;
                } else {
                    style = 0;
                }
            }
            gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, TEXT_NORMAL, p->text, p->x + 0xC2, y + dy + i * 0xF + 0x14, 0);
        }
    }
    return gfx;
}

/* Draws the model of the course and over it a second one, which is another in stunt mode. */
Gfx *CourseSelect_DrawCourseModel(Gfx *gfx) {
    u32 *modeLists;
    u32 *courseLists;
    s32 course;

    course = gMenuCourseOrder[gCourseCursor];
    if (gCourseSelectStuntMode == 0) {
        modeLists = gCourseModelRoute[course];
    } else {
        modeLists = gCourseModelRouteStunt[course];
    }
    gSPDisplayList(gfx++, course_select_dl_6E00);
    gDPPipeSync(gfx++);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, gFrameBuffers[gDrawBufferIndex] + 0x80000000);
    gImmp1(gfx++, G_PERSPNORM_, gCourseSelectPerspNorm[0]);
    gSPMatrix(gfx++, gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gMenuPool->unkA80, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPViewport(gfx++, &segment1_viewport_menu_1);
    gSPDisplayList(gfx++, segment1_dl_6F748);
    gDPSetEnvColor(gfx++, 255, 255, 255, 255);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 150, 53, 292, 159);
    courseLists = gCourseModelLand[course];
    gSPDisplayList(gfx++, courseLists[0] +((course << 0xF) + 0x10000));
    if (1) {
        gSPClearGeometryMode(gfx++, 0x20000);
        gSPDisplayList(gfx++, modeLists[0] + ((course << 0xF) + 0x10000));
    }
    gSPSetGeometryMode(gfx++, 0x20000);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    gSPDisplayList(gfx++, courseLists[1] +((course << 0xF) + 0x10000));
    if (1) {
        { Gfx *_g = gfx++; *(s32 *) &_g->words.w0 = 0xB6000000; _g->words.w1 = 0x20000; }
        gSPDisplayList(gfx++, modeLists[1]+ ((course << 0xF) + 0x10000));
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    return gfx;
}

/* Draws the background of the levels in the panel. */
Gfx *CourseSelect_DrawLevelPanel(Gfx *gfx, s32 x, s32 y) {
    s32 i;
    s32 height;

    for (i = 0; i < 5; i++) {
        if (i != 4) {
            height = 0x10;
        } else {
            height = 3;
        }
        gDPLoadTextureTile(gfx++, &course_select_level_panel[(i * 0x760) << 1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 118, height, 0, 0, 117, height - 1, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gTexRect_(gfx++, x << 2, (y + i * 0x10) << 2, (x + 0x76) << 2, (y + i * 0x10 + height) << 2, 0, 0, 0, 0x400, 0x400);
    }
    return gfx;
}


/* Runs the present step. */
void CourseSelect_HandleInput(void) {
    switch (gCourseSelectStep) {                /* irregular */
    case 0:
        CourseSelect_ChooseCourse();
        return;
    case 1:
        CourseSelect_AnimatePanel();
        return;
    case 2:
        CourseSelect_ChooseLevel();
        return;
    case 3:
        CourseSelect_ChooseHandicap();
        return;
    }
}

/* Step 0: up and down choose a course, A, Z or START opens the panel (in stunt mode it starts the ride), B
 * goes back. */
void CourseSelect_ChooseCourse(void) {
    s32 i;

    if (gInput[gCourseSelectPad].pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        gSkipCourseLists = 0;
        if (gGameSettings.mode == 0xB) {
            CourseSelect_Leave(0x28);
            Audio_PlayEvent(0x37, 0);
        } else {
            gCourseSelectStep = 1;
            gCourseSelectPanelTimer = 0;
            gCourseSelectPanelVisible = 0;
            gCourseSelectPanelDirection = 1;
            gCourseSelectLevelHighlighted = 1;
            for (i = 0; i < 4; i++) {
                if (gCourseSelectLevelOpen[gMenuCourseOrder[gCourseCursor]][i] != 0) {
                    break;
                }
            }
            gCourseSelectLevelCursor = i;
            gCourseSelectFirstLevel = gCourseSelectLevelCursor;
            Audio_PlayEvent(0x11, 0);
        }
    } else if (gInput[gCourseSelectPad].pressed & B_BUTTON) {
        CourseSelect_Leave(0xA);
        Audio_PlayEvent(0x16, 0);
    } else if (gInput[gCourseSelectPad].pressed & U_JPAD) {
        gCourseCursor -= 1;
        if (gCourseCursor < gCourseSelectFirstCourse) {
            gCourseCursor = 8;
        }
        while (1) {
            if (gCourseSelectCourseOpen[gMenuCourseOrder[gCourseCursor]] != 0) {
                break;
            }
            gCourseCursor -= 1;
            if (gCourseCursor < gCourseSelectFirstCourse) {
                gCourseCursor = 8;
            }
        }
        if (gCourseCursor != gCourseSelectPrevCursor) {
            gCourseSelectCourseChanged = 1;
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput[gCourseSelectPad].pressed & D_JPAD) {
        gCourseCursor += 1;
        if (gCourseCursor >= 9) {
            gCourseCursor = gCourseSelectFirstCourse;
        }
        while (1) {
            if (gCourseSelectCourseOpen[gMenuCourseOrder[gCourseCursor]] != 0) {
                break;
            }
            gCourseCursor += 1;
            if (gCourseCursor >= 9) {
                gCourseCursor = gCourseSelectFirstCourse;
            }
        }
        if (gCourseCursor != gCourseSelectPrevCursor) {
            gCourseSelectCourseChanged = 1;
            Audio_PlayEvent(0x10, 0);
        }
    }
    Math_Rand();
}

/* Step 1: opens or closes the panel in 6 frames. */
void CourseSelect_AnimatePanel(void) {
    f32 remaining;
    f32 done;

    switch (gCourseSelectPanelDirection) {
    case 1:
        gCourseSelectPanelVisible = 1;
        remaining = (5 - gCourseSelectPanelTimer) / 5.0f;
        done = gCourseSelectPanelTimer / 5.0f;
        gCourseSelectPanelX = (s32)(71.0f * remaining) + 0x8E;
        gCourseSelectPanelY = (s32)(53.0f * remaining) + 0x21;
        gCourseSelectPanelWidth = 142.0f * done;
        gCourseSelectPanelHeight = 106.0f * done;
        gCourseSelectPanelTimer += 1;
        if (gCourseSelectPanelTimer >= 6) {
            gCourseSelectStep = 2;
            gCourseSelectPanelTimer = 0;
            gCourseSelectLevelShown = 1;
        }
        break;
    case 2:
        remaining = (5 - gCourseSelectPanelTimer) / 5.0f;
        done = gCourseSelectPanelTimer / 5.0f;
        gCourseSelectPanelX = (s32)(71.0f * done) + 0x8E;
        gCourseSelectPanelY = (s32)(53.0f * done) + 0x21;
        gCourseSelectPanelWidth = 142.0f * remaining;
        gCourseSelectPanelHeight = 106.0f * remaining;
        gCourseSelectPanelTimer += 1;
        if (gCourseSelectPanelTimer >= 6) {
            gCourseSelectStep = 0;
            gCourseSelectPanelTimer = 0;
        }
        break;
    }
}

/* Step 2: chooses NORMAL, HARD, EXPERT or REVERSE. */
void CourseSelect_ChooseLevel(void) {
    if (gInput[gCourseSelectPad].pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        if (gCourseSelectLevelCursor == 3) {
            gDifficulty = 2;
            gReverseCourses = 1;
        } else {
            gDifficulty = gCourseSelectLevelCursor;
            gReverseCourses = 0;
        }
        if (gGameSettings.players == 1) {
            CourseSelect_Leave(0x28);
            Audio_PlayEvent(0x37, 0);
        } else {
            gCourseSelectHandicapActive = 1;
            gCourseSelectStep = 3;
            gCourseSelectPanelTimer = 0;
            Audio_PlayEvent(0x11, 0);
        }
    } else if (gInput[gCourseSelectPad].pressed & B_BUTTON) {
        gCourseSelectStep = 1;
        gCourseSelectPanelTimer = 0;
        gCourseSelectPanelDirection = 2;
        gCourseSelectLevelShown = 0;
        Audio_PlayEvent(0x16, 0);
    } else if (gInput[gCourseSelectPad].pressed & U_JPAD) {
        gCourseSelectLevelCursor -= 1;
        if (gCourseSelectLevelCursor < gCourseSelectFirstLevel) {
            gCourseSelectLevelCursor = gCourseSelectNumLevels - 1;
        }
        while (1) {
            if (gCourseSelectLevelOpen[gMenuCourseOrder[gCourseCursor]][gCourseSelectLevelCursor] != 0) {
                break;
            }
            gCourseSelectLevelCursor -= 1;
            if (gCourseSelectLevelCursor < gCourseSelectFirstLevel) {
                gCourseSelectLevelCursor = gCourseSelectNumLevels - 1;
            }
        }
        Audio_PlayEvent(0x10, 0);
    } else if (gInput[gCourseSelectPad].pressed & D_JPAD) {
        gCourseSelectLevelCursor += 1;
        if (gCourseSelectLevelCursor >= gCourseSelectNumLevels) {
            gCourseSelectLevelCursor = gCourseSelectFirstLevel;
        }
        while (1) {
            if (gCourseSelectLevelOpen[gMenuCourseOrder[gCourseCursor]][gCourseSelectLevelCursor] != 0) {
                break;
            }
            gCourseSelectLevelCursor += 1;
            if (gCourseSelectLevelCursor >= gCourseSelectNumLevels) {
                gCourseSelectLevelCursor = gCourseSelectFirstLevel;
            }
        }
        Audio_PlayEvent(0x10, 0);
    }
}

/* Step 3: two players switch HANDICAP on or off. */
void CourseSelect_ChooseHandicap(void) {

    if (gInput[gCourseSelectPad].pressed & (A_BUTTON | Z_TRIG | START_BUTTON)) {
        if (gHandicapCursor == 0) {
            gGameSettings.handicap = 1;
        } else {
            gGameSettings.handicap = 0;
        }
        CourseSelect_Leave(0x28);
        Audio_PlayEvent(0x37, 0);
    } else if (gInput[gCourseSelectPad].pressed & B_BUTTON) {
        gCourseSelectHandicapActive = 0;
        gCourseSelectStep = 2;
        gCourseSelectPanelTimer = 0;
        Audio_PlayEvent(0x16, 0);
    } else if (gInput[gCourseSelectPad].pressed & L_JPAD) {
        gHandicapCursor -= 1;
        if (gHandicapCursor < 0) {
            gHandicapCursor = 1;
        }
        Audio_PlayEvent(0x10, 0);
    } else if (gInput[gCourseSelectPad].pressed & R_JPAD) {
        gHandicapCursor += 1;
        if (gHandicapCursor >= 2) {
            gHandicapCursor = 0;
        }
        Audio_PlayEvent(0x10, 0);
    }
}


/* Fades out; nextState is the game state that follows. */
void CourseSelect_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x15;
    gScreen = 5;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(1, 4, 0);
    Menu_AddBanner(BANNER_NONE, 0);
    if (gNextGameState == 0x28) {
        Audio_FadeOutScene(7);
    }
}
