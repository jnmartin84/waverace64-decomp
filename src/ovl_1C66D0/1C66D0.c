#include "common.h"
#include "course.h"
#include "fade.h"
#include "font.h"

/*
 * VIEW RECORDS: the three best times and the best lap, the best reverse time, or the three best scores of a
 * course. Game state 0x42, and 0x43 while it is left. Entered through Mode_StartViewRecords from the options, and from
 * state 0x65 after a race (ovl_A95D0/AF8C0); then it shows only times, and A, Z or Start leaves
 * (gViewRecordsAfterRace). It has two pages, the one on the screen and the one that slides in.
 */

/* RecordsPage.kind */
enum RecordsKind {
    /* 0 */ RECORDS_NONE,
    /* 1 */ RECORDS_TIMES,
    /* 2 */ RECORDS_SCORES,
    /* 3 */ RECORDS_REVERSE_TIMES
};

/* The way a page moves. It comes in from the other side. */
enum RecordsScroll {
    /* 0 */ RECORDS_SCROLL_NONE,
    /* 1 */ RECORDS_SCROLL_RIGHT,
    /* 2 */ RECORDS_SCROLL_LEFT,
    /* 3 */ RECORDS_SCROLL_UP,
    /* 4 */ RECORDS_SCROLL_DOWN
};

/* RecordsPage.course of the page with the list of the courses */
#define RECORDS_COURSE_LIST 0xA

struct RecordsPage { /* 0x0 */ s32 x; /* 0x4 */ s32 y; /* 0x8 */ s32 course; /* 0xC */ s32 kind; };
struct S_801CE5F8 { /* 0x0000 */ char pad0[0xA40]; /* 0x0A40 */ Mtx unkA40; /* 0x0A80 */ Mtx unkA80[0x20]; /* 0x1280 */ Vp unk1280[4]; };

#define gScisTexRectW_(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX(xh, 0), 12, 12) | _SHIFTL(MAX(yh, 0), 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(MAX(xl, 0), 12, 12) | _SHIFTL(MAX(yl, 0), 0, 12)); gImmp1(pkt, G_RDPHALF1_, (_SHIFTL((s) - MIN((xl * dsdx) >> 7, 0), 16, 16) | _SHIFTL((t) - MIN((yl * dtdy) >> 7, 0), 0, 16))); gImmp1(pkt, G_RDPHALF2_, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }
#define G_RDPHALF1_ 0xB3
#define G_RDPHALF2_ 0xB2
struct InputRecord { /* 0x00 */ u16 held; /* 0x02 */ u16 pressed; /* 0x04 */ u16 released; /* 0x06 */ u16 lastButtons; /* 0x08 */ s32 unk8; /* 0x0C */ s32 unkC; /* 0x10 */ s32 unk10; /* 0x14 */ s32 xRepeat; /* 0x18 */ s32 yRepeat; };
extern struct InputRecord gInput;
extern s32 gCeremonyShown;
extern Mtx gMenuPoolSeg[];
extern Mtx gIdentityMtxSeg[];
extern Gfx segment1_dl_6F550[];
extern u8 view_records_bar[];
extern s32 gCourseNameLargeTexts[];
Gfx *ViewRecords_DrawTable(Gfx *gfx, s32 page, s32 course, s32 kind, s32 x, s32 y);
extern Gfx segment1_dl_6F628[];
extern s32 gCourseNameSmallTexts[];
extern s32 gMenuCourseOrder[];
extern s32 gNextFrameRetraces;
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gNextGameState;
extern s32 gPreviousGameState;
extern s32 gScreen;
extern s32 gStateChanged;
extern s32 gStateStep;
extern s32 gStateTimer;
void ViewRecords_SetPage(struct RecordsPage *page, s32 x, s32 y, s32 course, s32 kind);
void ViewRecords_Leave(s32 nextState);
Gfx *ViewRecords_Draw(Gfx *gfx);
Gfx *ViewRecords_DrawCourseList(Gfx *gfx, s32 x);
void ViewRecords_UpdateInput(void);
extern s32 gViewIndex;
extern s16 gFadeTransitionDone;
extern s8 gSaveFlags;
extern s16 gReverseCourses;
extern struct S_801CE5F8 *gMenuPool;

s32 gViewRecordsLevel = 0;           /* in the list: 0 chooses times, scores or end, 1 the course */
s32 gViewRecordsKind = 0;            /* 0 times, 1 scores, 2 end */
s32 gViewRecordsCourse = 0;          /* the place of the course in the order of the menus, gMenuCourseOrder */
s32 gViewRecordsScrollX = 0;
s32 gViewRecordsScrollY = 0;
s32 gViewRecordsHeadingScrollX = 0;
s32 gViewRecordsHeadingScrollY = 0;
s32 gViewRecordsScrollDirection = 0;
s32 gViewRecordsHeadingDirection = 0;
struct RecordsPage gViewRecordsPages[2] = { { 0, 0, 0xA, 0 }, { 0x140, 0, 0, 0 } };
/* the bars with the course names, which stay where they are while only the kind of record changes */
struct RecordsPage gViewRecordsHeadings[2] = { { 0, 0, 0xA, 0 }, { 0x140, 0, 0, 0 } };
Vp gViewRecordsViewport = {{{ 640, 480, 511, 0 }, { 640, 480, 511, 0 }}};
s32 gViewRecordsKindTexts[3] = { 3, 0x3E, 0x3F };
s32 gViewRecordsKindShift[3] = { 0, -6, 2 };
s32 gViewRecordsCourseShift[9] = { 0, 1, 5, -0xA, 5, 9, 1, -0xA, -4 };
s32 gViewRecordsHeadingShift[9] = { 0, 0, 0xC, -8, 0xC, 0x14, 0, 4, -8 };
s32 gViewRecordsDifficultyTexts[3] = { 3, 0x11, 0x12 };
s32 gViewRecordsAfterRace = 0;       /* 1 if a race led here */
s32 D_802C81A8_ovl_1C66D0[3] = { 6, 6, 7 };
s32 gViewRecordsHasReverse = 0;      /* 1 if the reverse courses are open (gSaveFlags, bit 3) */
u16 gViewRecordsPerspNorm;
struct TimeRecord { /* 0x00 */ s32 time; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s32 difficulty; /* 0x10 */ s8 initials[4]; };
struct StuntRecord { /* 0x00 */ s32 score; /* 0x04 */ s32 rider; /* 0x08 */ s32 customMachine; /* 0x0C */ s8 initials[4]; };
struct RecordsModelView { /* 0x0000 */ char pad0[0xA80]; /* 0x0A80 */ Mtx modelMtx[8]; /* 0x0C80 */ Mtx partMtx[8][3]; /* 0x1280 */ Vp viewports[8]; };
extern Gfx segment1_dl_6F488[];
extern Mtx gMenuPoolSeg_A40;
extern struct TimeRecord gTimeRecords[][3];
extern struct TimeRecord gLapRecords[];
extern struct TimeRecord gReverseRecords[];
extern s32 gTimeRecordRanks[];
extern s32 gNewLapRecords[];
extern struct StuntRecord gStuntRecords[][3];

/* The work before drawing: sets the first page up after a race, slides the pages by 30 pixels per frame,
 * and builds the matrices and viewports of the small watercraft beside the records. (y takes the x of the
 * page.) */
void ViewRecords_Update(void) {
    s32 j;
    s32 i;
    s32 firstView;
    s32 x;
    s32 y;
    s32 pageCount;
    s32 isVertical;
    s32 done;
    f32 scaled[4][4];
    f32 view[4][4];
    f32 product[4][4];
    f32 model[4][4];
    f32 viewFixed[4][4];

    if ((gStateChanged != 0) && (gGameState == 0x42)) {
        if (gSaveFlags & 8) {
            gViewRecordsHasReverse = 1;
        }
        if (gPreviousGameState == 0x65) {
            gViewRecordsAfterRace = 1;
            gViewRecordsLevel = 1;
            gViewRecordsKind = 0;
            gViewRecordsCourse = 1;
            gViewRecordsPages[0].x = 0;
            gViewRecordsPages[0].y = 0;
            gViewRecordsPages[0].course = 1;
            gViewRecordsPages[0].kind = RECORDS_TIMES;
            gViewRecordsPages[1].x = 0x140;
            gViewRecordsPages[1].y = 0;
            gViewRecordsPages[1].course = 1;
            gViewRecordsPages[1].kind = RECORDS_TIMES;
            if (gReverseCourses != 0) {
                gViewRecordsPages[0].kind = RECORDS_REVERSE_TIMES;
                gViewRecordsPages[1].kind = RECORDS_REVERSE_TIMES;
            }
            gViewRecordsHeadings[0].x = 0;
            gViewRecordsHeadings[0].y = 0;
            gViewRecordsHeadings[0].course = 1;
            gViewRecordsHeadings[0].kind = RECORDS_TIMES;
            gViewRecordsHeadings[1].x = 0x140;
            gViewRecordsHeadings[1].y = 0;
            gViewRecordsHeadings[1].course = 1;
            gViewRecordsHeadings[1].kind = RECORDS_NONE;
        }
    }
    pageCount = 1;
    if (gViewRecordsScrollDirection != 0) {
        pageCount = 2;
        if (gViewRecordsScrollDirection == RECORDS_SCROLL_RIGHT) {
            isVertical = 0;
            gViewRecordsScrollX += 0x1E;
        } else if (gViewRecordsScrollDirection == RECORDS_SCROLL_LEFT) {
            isVertical = 0;
            gViewRecordsScrollX -= 0x1E;
        } else if (gViewRecordsScrollDirection == RECORDS_SCROLL_UP) {
            isVertical = 1;
            gViewRecordsScrollY -= 0x1E;
        } else {
            isVertical = 1;
            gViewRecordsScrollY += 0x1E;
        }
        done = 0;
        if (isVertical == 0) {
            if ((gViewRecordsScrollX <= -0x140) || (gViewRecordsScrollX >= 0x140)) {
                done = 1;
            }
        } else {
            if ((gViewRecordsScrollY <= -0xF0) || (gViewRecordsScrollY >= 0xF0)) {
                done = 1;
            }
        }
        if (done != 0) {
            gViewRecordsScrollY = 0;
            gViewRecordsScrollX = 0;
            gViewRecordsScrollDirection = 0;
            gViewRecordsPages[0].course = gViewRecordsPages[1].course;
            gViewRecordsPages[0].kind = gViewRecordsPages[1].kind;
        }
        if (gViewRecordsHeadingDirection != 0) {
            gViewRecordsHeadingScrollX = gViewRecordsScrollX;
            gViewRecordsHeadingScrollY = gViewRecordsScrollY;
            gViewRecordsHeadingDirection = gViewRecordsScrollDirection;
            gViewRecordsHeadings[0].course = gViewRecordsPages[0].course;
            gViewRecordsHeadings[1].course = gViewRecordsPages[1].course;
        }
    }
    Mtx_Perspective(&gMenuPool->unkA40, &gViewRecordsPerspNorm, 33.0f, 1.0f, 16.0f, 4096.0f, 0.0f, 0.0f);
    Mtx_FromVectorsScaled(model, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.025f);
    Mtx_LookAt(viewFixed, view, 500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    Mtx_ToFloat(model, scaled);
    Mtx_Multiply(view, scaled, product);
    for (i = 0; i < pageCount; i++) {
        firstView = i * 4;
        x = gViewRecordsPages[i].x + gViewRecordsScrollX;
        y = gViewRecordsPages[i].x + gViewRecordsScrollY;
        for (j = 0; j < 3; j++) {
            Mtx_ToFixed(product, &gMenuPool->unkA80[firstView + j]);
            gMenuPool->unk1280[firstView + j] = gViewRecordsViewport;
            gMenuPool->unk1280[firstView + j].vp.vtrans[0] = (x + 0x4C) << 2;
            gMenuPool->unk1280[firstView + j].vp.vtrans[1] = (y + j * 0x12 + 0x8A) << 2;
        }
        Mtx_ToFixed(product, &gMenuPool->unkA80[firstView + j]);
        gMenuPool->unk1280[firstView + j] = gViewRecordsViewport;
        gMenuPool->unk1280[firstView + j].vp.vtrans[0] = (x + 0x4C) << 2;
        gMenuPool->unk1280[firstView + j].vp.vtrans[1] = (y + 0xCE) << 2;
    }
}

/* One frame of the screen: draws it and reads the buttons, or enters the next screen when the fade is
 * over. */
Gfx *ViewRecords_Run(Gfx *gfx) {

    if (gStateChanged != 0) {
        gStateChanged = 0;
        if (gGameState == 0x42) {
            gfx = Gfx_ClearFrameBuffers(gfx);
            return gfx;
        }
    }
    gViewIndex = 0;
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    gfx = ViewRecords_Draw(gfx);
    if (gGameState == 0x42) {
        if (gViewRecordsScrollDirection == 0) {
            ViewRecords_UpdateInput();
        }
    } else if (gFadeTransitionDone == 1) {
        switch (gNextGameState) {                       /* irregular */
        case 0x3C:
            Mode_StartOptions();
            break;
        case 0x2:
            Mode_StartTitle();
            break;
        case 0x50:
            Mode_StartAfterRaceMenu();
            break;
        }
    }
    return gfx;
}

/* The buttons. In the list: choose the kind of record, then the course; Dolphin Park has no times. In a
 * table: up and down slide to the next course, left and right to the other kinds of record, B back to the
 * list; after a race A, Z or Start leaves. */
void ViewRecords_UpdateInput(void) {
    s32 playSound;
    s32 course;

    playSound = 0;
    if (gInput.pressed & 0xB000) {
        if (gViewRecordsPages[0].course == RECORDS_COURSE_LIST) {
            switch (gViewRecordsLevel) {
            case 0:
                playSound = 1;
                if (gViewRecordsKind == 0) {
                    gViewRecordsCourse = 1;
                    gViewRecordsLevel = 1;
                } else if (gViewRecordsKind == 1) {
                    gViewRecordsCourse = 0;
                    gViewRecordsLevel = 1;
                } else {
                    ViewRecords_Leave(0x3C);
                }
                break;
            case 1:
                playSound = 1;
                gViewRecordsScrollDirection = RECORDS_SCROLL_LEFT;
                course = gMenuCourseOrder[gViewRecordsCourse];
                ViewRecords_SetPage(&gViewRecordsPages[1], 0x140, 0, course, gViewRecordsKind == 0 ? RECORDS_TIMES : RECORDS_SCORES);
                gViewRecordsHeadingDirection = RECORDS_SCROLL_LEFT;
                ViewRecords_SetPage(&gViewRecordsHeadings[1], 0x140, 0, course, 0);
                Audio_PlayEvent(0x2A, 0);
                break;
            }
        } else if (gViewRecordsAfterRace != 0) {
            playSound = 1;
            if (gCeremonyShown != 0) {
                ViewRecords_Leave(2);
            } else {
                ViewRecords_Leave(0x50);
            }
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x11, 0);
        }
    } else if ((gInput.pressed & 0x4000) && (gViewRecordsAfterRace == 0)) {
        if (gViewRecordsPages[0].course == RECORDS_COURSE_LIST) {
            switch (gViewRecordsLevel) {
            case 0:
                ViewRecords_Leave(0x3C);
                break;
            case 1:
                gViewRecordsLevel = 0;
                break;
            }
        } else {
            if (1) {}
            if ((gViewRecordsPages[0].kind == RECORDS_TIMES) || (gViewRecordsPages[0].kind == RECORDS_REVERSE_TIMES)) {
                gViewRecordsKind = 0;
            } else {
                gViewRecordsKind = 1;
            }
            gViewRecordsScrollDirection = RECORDS_SCROLL_RIGHT;
            ViewRecords_SetPage(&gViewRecordsPages[1], -0x140, 0, RECORDS_COURSE_LIST, RECORDS_NONE);
            gViewRecordsHeadingDirection = RECORDS_SCROLL_RIGHT;
            ViewRecords_SetPage(&gViewRecordsHeadings[1], -0x140, 0, RECORDS_COURSE_LIST, RECORDS_NONE);
            Audio_PlayEvent(0x2A, 0);
        }
        Audio_PlayEvent(0x16, 0);
    } else if (gInput.pressed & 0x800) {
        if (gViewRecordsPages[0].course == RECORDS_COURSE_LIST) {
            if (gViewRecordsLevel == 1) {
                playSound = 1;
                gViewRecordsCourse -= 1;
                if (gViewRecordsCourse < (gViewRecordsKind == 0 ? 1 : 0)) {
                    gViewRecordsCourse = 8;
                }
            }
        } else {
            gViewRecordsCourse -= 1;
            if (gViewRecordsPages[0].kind == RECORDS_SCORES) {
                if (gViewRecordsCourse < 0) {
                    gViewRecordsCourse = 8;
                }
            } else {
                if (gViewRecordsCourse <= 0) {
                    gViewRecordsCourse = 8;
                }
            }
            course = gMenuCourseOrder[gViewRecordsCourse];
            gViewRecordsScrollDirection = RECORDS_SCROLL_DOWN;
            ViewRecords_SetPage(&gViewRecordsPages[1], 0, -0xF0, course, gViewRecordsPages[0].kind);
            gViewRecordsHeadingDirection = RECORDS_SCROLL_DOWN;
            ViewRecords_SetPage(&gViewRecordsHeadings[1], 0, -0xF0, course, 0);
            Audio_PlayEvent(0x2A, 0);
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if (gInput.pressed & 0x400) {
        if (gViewRecordsPages[0].course == RECORDS_COURSE_LIST) {
            if (gViewRecordsLevel == 1) {
                s32 n;

                playSound = 1;
                gViewRecordsCourse += 1;
                n = gViewRecordsKind == 0 ? 1 : 0;
                if (gViewRecordsCourse > 8) {
                    gViewRecordsCourse = n;
                }
            }
        } else {
            gViewRecordsCourse += 1;
            if (gViewRecordsCourse > 8) {
                if (gViewRecordsPages[0].kind == RECORDS_SCORES) {
                    gViewRecordsCourse = 0;
                } else {
                    gViewRecordsCourse = 1;
                }
            }
            course = gMenuCourseOrder[gViewRecordsCourse];
            gViewRecordsScrollDirection = RECORDS_SCROLL_UP;
            ViewRecords_SetPage(&gViewRecordsPages[1], 0, 0xF0, course, gViewRecordsPages[0].kind);
            gViewRecordsHeadingDirection = RECORDS_SCROLL_UP;
            ViewRecords_SetPage(&gViewRecordsHeadings[1], 0, 0xF0, course, 0);
            Audio_PlayEvent(0x2A, 0);
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if ((gInput.pressed & 0x200) && (gViewRecordsAfterRace == 0)) {
        if (gViewRecordsPages[0].course != 0) {
            if (gViewRecordsPages[0].course == RECORDS_COURSE_LIST) {
                playSound = 1;
                switch (gViewRecordsLevel) {
                case 0:
                    gViewRecordsKind -= 1;
                    if (gViewRecordsKind < 0) {
                        gViewRecordsKind = 2;
                    }
                    break;
                case 1:
                    if ((gViewRecordsKind != 0) || (gViewRecordsCourse != 5)) {
                        if (gViewRecordsCourse != 4) {
                            gViewRecordsCourse -= 5;
                            if (gViewRecordsCourse < 0) {
                                gViewRecordsCourse += 0xA;
                            }
                        }
                    }
                    break;
                }
            } else if (gViewRecordsPages[0].kind == RECORDS_SCORES) {
                gViewRecordsScrollDirection = RECORDS_SCROLL_RIGHT;
                ViewRecords_SetPage(&gViewRecordsPages[1], -0x140, 0, gMenuCourseOrder[gViewRecordsCourse], gViewRecordsPages[0].kind == RECORDS_TIMES ? RECORDS_SCORES : RECORDS_TIMES);
                Audio_PlayEvent(0x2A, 0);
            } else if ((gViewRecordsPages[0].kind == RECORDS_TIMES) && (gViewRecordsHasReverse != 0)) {
                gViewRecordsScrollDirection = RECORDS_SCROLL_RIGHT;
                ViewRecords_SetPage(&gViewRecordsPages[1], -0x140, 0, gMenuCourseOrder[gViewRecordsCourse], RECORDS_REVERSE_TIMES);
                Audio_PlayEvent(0x2A, 0);
            }
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    } else if ((gInput.pressed & 0x100) && (gViewRecordsAfterRace == 0)) {
        if (gViewRecordsPages[0].course != 0) {
            if (gViewRecordsPages[0].course == RECORDS_COURSE_LIST) {
                playSound = 1;
                switch (gViewRecordsLevel) {
                case 0:
                    gViewRecordsKind += 1;
                    if (gViewRecordsKind == 3) {
                        gViewRecordsKind = 0;
                    }
                    break;
                case 1:
                    if ((gViewRecordsKind != 0) || (gViewRecordsCourse != 5)) {
                        if (gViewRecordsCourse != 4) {
                            gViewRecordsCourse += 5;
                            if (gViewRecordsCourse > 8) {
                                gViewRecordsCourse -= 0xA;
                            }
                        }
                    }
                    break;
                }
            } else if (gViewRecordsPages[0].kind == RECORDS_TIMES) {
                gViewRecordsScrollDirection = RECORDS_SCROLL_LEFT;
                ViewRecords_SetPage(&gViewRecordsPages[1], 0x140, 0, gMenuCourseOrder[gViewRecordsCourse], gViewRecordsPages[0].kind == RECORDS_TIMES ? RECORDS_SCORES : RECORDS_TIMES);
                Audio_PlayEvent(0x2A, 0);
            } else if (gViewRecordsPages[0].kind == RECORDS_REVERSE_TIMES) {
                gViewRecordsScrollDirection = RECORDS_SCROLL_LEFT;
                ViewRecords_SetPage(&gViewRecordsPages[1], 0x140, 0, gMenuCourseOrder[gViewRecordsCourse], RECORDS_TIMES);
                Audio_PlayEvent(0x2A, 0);
            }
        }
        if (playSound != 0) {
            Audio_PlayEvent(0x10, 0);
        }
    }
}

/* Draws the headings, with an arrow above and below, and the page or both pages while one slides over the
 * other. */
Gfx *ViewRecords_Draw(Gfx *gfx) {
    s32 i;
    s32 pageCount;
    s32 x;
    s32 y;

    if (gViewRecordsScrollDirection == 0) {
        pageCount = 1;
    } else {
        pageCount = 2;
    }
    gSPMatrix(gfx++, gMenuPoolSeg, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, gIdentityMtxSeg, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F550);
    for (i = 0; i < pageCount; i++) {
        x = gViewRecordsHeadings[i].x + gViewRecordsHeadingScrollX;
        y = gViewRecordsHeadings[i].y + gViewRecordsHeadingScrollY;
        switch (gViewRecordsHeadings[i].course) {
        case DOLPHIN_PARK:
        case SUNNY_BEACH:
        case SUNSET_BAY:
        case MARINE_FORTRESS:
        case DRAKE_LAKE:
        case PORT_BLUE:
        case TWILIGHT_CITY:
        case SOUTHERN_ISLAND:
        case GLACIER_COAST:
            gSPDisplayList(gfx++, segment1_dl_6F628);
            gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C, y + 0x1E, 0x108, 0x18);
            gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gfx = Menu_DrawTextImage(gfx, 2, gCourseNameLargeTexts[gViewRecordsHeadings[i].course], gViewRecordsHeadingShift[gViewRecordsHeadings[i].course] + x + 0x4C, y + 0x21, 0);
            gDPLoadTextureBlock(gfx++, view_records_bar, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
            gScisTexRectW_(gfx++, (x + 0x98) << 2, (y + 0x15) << 2, (x + 0xA0) << 2, (y + 0x1D) << 2, 0, 0, 7 << 5, 1 << 10, (-1 << 10));
            gScisTexRectW_(gfx++, (x + 0x98) << 2, (y + 0xD3) << 2, (x + 0xA0) << 2, (y + 0xDB) << 2, 0, 0, 0, 1 << 10, 1 << 10);
            break;
        case 9:
        case RECORDS_COURSE_LIST:
            break;
        }
        x = gViewRecordsPages[i].x + gViewRecordsScrollX;
        y = gViewRecordsPages[i].y + gViewRecordsScrollY;
        switch (gViewRecordsPages[i].course) {
        case RECORDS_COURSE_LIST:
            gfx = ViewRecords_DrawCourseList(gfx, x);
            break;
        case DOLPHIN_PARK:
        case SUNNY_BEACH:
        case SUNSET_BAY:
        case MARINE_FORTRESS:
        case DRAKE_LAKE:
        case PORT_BLUE:
        case TWILIGHT_CITY:
        case SOUTHERN_ISLAND:
        case GLACIER_COAST:
            gfx = ViewRecords_DrawTable(gfx, i, gViewRecordsPages[i].course, gViewRecordsPages[i].kind, x, y);
            break;
        }
    }
    return gfx;
}

/* Draws the page with the three kinds of record and the nine courses. It returns nothing, but the display
 * list pointer is still in the register the caller reads. */
Gfx *ViewRecords_DrawCourseList(Gfx *gfx, s32 x) {
    s32 i;
    s32 style;

    gSPDisplayList(gfx++, segment1_dl_6F628);
    for (i = 0; i < 9; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C + (i / 5) * 0x85, (i % 5) * 0x12 + 0x5F, 0x83, 0x10);
    }
    gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C, 0x44, 0x57, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, x + 0x75, 0x44, 0x57, 0x10);
    gfx = Gfx_DrawPanel(gfx, 0, x + 0xCE, 0x44, 0x57, 0x10);
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    gfx = Menu_DrawTextImage(gfx, 2, 7, x + 0x48, 0x1D, 0);
    for (i = 0; i < 3; i++) {
        if (i == gViewRecordsKind) {
            style = 6;
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, 1, gViewRecordsKindTexts[i], gViewRecordsKindShift[i] + x + i * 0x59 + 0x34, 0x47, 0);
    }
    for (i = 0; i != 9; i++) {
        if (gViewRecordsLevel == 0) {
            if (gViewRecordsKind == 0) {
                if (i == 0) {
                    style = 7;
                } else {
                    style = 0;
                }
            } else {
                style = 0;
            }
        } else {
            if (gViewRecordsKind == 0) {
                if (i == 0) {
                    style = 7;
                } else if (i == gViewRecordsCourse) {
                    style = 6;
                } else {
                    style = 0;
                }
            } else {
                if (i == gViewRecordsCourse) {
                    style = 6;
                } else {
                    style = 0;
                }
            }
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Menu_DrawTextImage(gfx, 1, gCourseNameSmallTexts[gMenuCourseOrder[i]], gViewRecordsCourseShift[gMenuCourseOrder[i]] + x + (i / 5) * 0x85 + 0x37, (i % 5) * 0x12 + 0x62, 0);
    }
}


/* Fills in a page or a heading. */
void ViewRecords_SetPage(struct RecordsPage *page, s32 x, s32 y, s32 course, s32 kind) {
    page->x = x;
    page->y = y;
    page->course = course;
    page->kind = kind;
}

/* Draws the table of one course: rank, watercraft with N for the normal and C for the customized one,
 * circuit, name, and time or score; under it the best lap. A record that was just made is marked. */
Gfx *ViewRecords_DrawTable(Gfx *gfx, s32 page, s32 course, s32 kind, s32 x, s32 y) {
    s32 i;
    s32 rowCount;
    s32 firstView;
    s32 isCustomized;
    s32 style;
    s32 rider;
    s32 lastColumnText;
    s32 numberX;
    struct StuntRecord *score;
    s8 buf[0x10];

    gSPDisplayList(gfx++, segment1_dl_6F628);
    gfx = Gfx_DrawPanel(gfx, 0, x + 0x26, y + 0x46, 0xF4, 0x18);
    gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C, y + 0x68, 0x108, 0x10);
    for (i = 0; i < 3; i++) {
        gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C, y + i * 0x12 + 0x7E, 0x108, 0x10);
    }
    if (kind == RECORDS_TIMES || kind == RECORDS_REVERSE_TIMES) {
        gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C, y + 0xB7, 0x108, 0xA);
        gfx = Gfx_DrawPanel(gfx, 0, x + 0x1C, y + 0xC2, 0x108, 0x10);
    }
    gfx = Rect_SetColor(gfx, 0, 0, 0, 0xFF);
    for (i = 0; i < 3; i++) {
        gfx = Rect_Fill(gfx, x + 0x3C, y + i * 0x12 + 0x80, x + 0x56, y + i * 0x12 + 0x8C);
    }
    if (kind == RECORDS_TIMES || kind == RECORDS_REVERSE_TIMES) {
        gfx = Rect_Fill(gfx, x + 0x3C, y + 0xC4, x + 0x56, y + 0xD0);
    }
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 8, 20, 311, 219);
    gImmp1(gfx++, G_RDPHALF_1, gViewRecordsPerspNorm);
    gSPMatrix(gfx++, &gMenuPoolSeg_A40, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(gfx++, segment1_dl_6F488);
    if (page == 0) {
        firstView = 0;
    } else {
        firstView = 4;
    }
    if (kind == RECORDS_REVERSE_TIMES) {
        rowCount = 1;
    } else {
        rowCount = 3;
    }
    for (i = 0; i < rowCount; i++) {
        if (kind == RECORDS_TIMES) {
            rider = gTimeRecords[course][i].rider;
        } else if (kind == RECORDS_REVERSE_TIMES) {
            rider = gReverseRecords[course].rider;
        } else {
            rider = gStuntRecords[course][i].rider;
        }
        gSPViewport(gfx++, &((struct RecordsModelView *) gMenuPoolSeg)->viewports[firstView + i]);
        gSPMatrix(gfx++, &((struct RecordsModelView *) gMenuPoolSeg)->modelMtx[firstView + i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, rider, 0, 0, ((struct RecordsModelView *) gMenuPool)->partMtx[firstView + i]);
    }
    if (kind == RECORDS_TIMES) {
        gSPViewport(gfx++, &((struct RecordsModelView *) gMenuPoolSeg)->viewports[firstView + i]);
        gSPMatrix(gfx++, &((struct RecordsModelView *) gMenuPoolSeg)->modelMtx[firstView + i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gfx = Model_DrawWatercraft(gfx, gLapRecords[course].rider, 0, 0, ((struct RecordsModelView *) gMenuPool)->partMtx[firstView + i]);
    }
    gfx = Font_SetStyle(gfx, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (kind == RECORDS_TIMES) {
        gfx = Menu_DrawTextImage(gfx, 3, 5, x + 0x3D, y + 0x4A, 2);
    } else if (kind == RECORDS_REVERSE_TIMES) {
        gfx = Menu_DrawTextImage(gfx, 3, 0x20, x + 0x33, y + 0x4A, 2);
    } else {
        gfx = Menu_DrawTextImage(gfx, 3, 4, x + 0x33, y + 0x4A, 2);
    }
    gfx = Menu_DrawTextImage(gfx, 1, 0x1F, x + 0x2B, y + 0x6B, 0);
    if (kind == RECORDS_TIMES || kind == RECORDS_REVERSE_TIMES) {
        lastColumnText = 3;
        gfx = Menu_DrawTextImage(gfx, 1, 0x11, x + 0x5F, y + 0x6B, 0);
        gfx = Menu_DrawTextImage(gfx, 1, 0x20, x + 0xA0, y + 0x6B, 0);
        gfx = Menu_DrawTextImage(gfx, 0, 0xD, x + 0x26, y + 0xB8, 0);
    } else {
        lastColumnText = 0x3E;
        gfx = Menu_DrawTextImage(gfx, 1, 0x20, x + 0x8B, y + 0x6B, 0);
    }
    gfx = Menu_DrawTextImage(gfx, 1, lastColumnText, x + 0xEE, y + 0x6B, 0);
    for (i = 0; i < 3; i++) {
        if (gViewRecordsAfterRace != 0) {
            if (i == gTimeRecordRanks[course] - 1) {
                style = 6;
            } else if (kind == RECORDS_REVERSE_TIMES) {
                if (i == 0) {
                    style = 0;
                } else {
                    style = 7;
                }
            } else {
                style = 0;
            }
        } else if (kind == RECORDS_REVERSE_TIMES) {
            if (i == 0) {
                style = 0;
            } else {
                style = 7;
            }
        } else {
            style = 0;
        }
        gfx = Font_SetStyle(gfx, style, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        if (kind == RECORDS_TIMES) {
            isCustomized = gTimeRecords[course][i].customMachine;
            gfx = Font_DrawTime(gfx, 2, gTimeRecords[course][i].time, x + 0xD7, y + i * 0x12 + 0x80);
            gfx = Font_DrawString(gfx, 2, gTimeRecords[course][i].initials, x + 0xA0, y + i * 0x12 + 0x80);
            gfx = Menu_DrawTextImage(gfx, 0, gViewRecordsDifficultyTexts[gTimeRecords[course][i].difficulty], x + 0x5F, y + i * 0x12 + 0x81, 0);
        } else if (kind == RECORDS_REVERSE_TIMES) {
            isCustomized = gReverseRecords[course].customMachine;
            if (i == 0) {
                gfx = Font_DrawTime(gfx, 2, gReverseRecords[course].time, x + 0xD7, y + i * 0x12 + 0x80);
                gfx = Font_DrawString(gfx, 2, gReverseRecords[course].initials, x + 0xA0, y + i * 0x12 + 0x80);
            } else {
                gfx = Font_DrawString(gfx, 2, "-'--@---", x + 0xD7, y + i * 0x12 + 0x80);
                gfx = Font_DrawString(gfx, 2, "---", x + 0xA0, y + i * 0x12 + 0x80);
            }
            gfx = Menu_DrawTextImage(gfx, 0, 0x24, x + 0x5F, y + i * 0x12 + 0x81, 0);
        } else {
            score = &gStuntRecords[course][i];
            isCustomized = score->customMachine;
            gfx = Gfx_DrawFiveDigits(gfx, 2, score->score, x + 0xE4, y + i * 0x12 + 0x80);
            gfx = Font_DrawString(gfx, 2, score->initials, x + 0x8B, y + i * 0x12 + 0x80);
        }
        if (kind == RECORDS_REVERSE_TIMES) {
            if (i == 0) {
                sprintf(buf, "%1d", i + 1);
            } else {
                sprintf(buf, "-", i + 1);
            }
        } else {
            sprintf(buf, "%1d", i + 1);
        }
        if (kind != RECORDS_REVERSE_TIMES) {
            if (i == 2) {
                numberX = -1;
            } else {
                numberX = 0;
            }
        } else {
            numberX = 2;
        }
        gfx = Font_DrawString(gfx, 2, buf, x + numberX + 0x25, y + i * 0x12 + 0x80);
        if (isCustomized == 0) {
            sprintf(buf, "%s", "N");
        } else {
            sprintf(buf, "%s", "C");
        }
        if (kind != RECORDS_REVERSE_TIMES || i == 0) {
            gfx = Font_DrawString(gfx, 1, buf, x + 0x4F, y + i * 0x12 + 0x80);
        }
    }
    if (kind == RECORDS_TIMES) {
        if (gViewRecordsAfterRace != 0) {
            if (gNewLapRecords[course] != 0) {
                style = 6;
            } else {
                style = 0;
            }
            gfx = Font_SetStyle(gfx, style, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        if (gLapRecords[course].customMachine == 0) {
            sprintf(buf, "%s", "N");
        } else {
            sprintf(buf, "%s", "C");
        }
        gfx = Font_DrawString(gfx, 1, buf, x + 0x4F, y + 0xC4);
        gfx = Font_DrawString(gfx, 2, gLapRecords[course].initials, x + 0xA0, y + 0xC4);
        gfx = Font_DrawTime(gfx, 2, gLapRecords[course].time, x + 0xD7, y + 0xC4);
        gfx = Menu_DrawTextImage(gfx, 0, gViewRecordsDifficultyTexts[gLapRecords[course].difficulty], x + 0x5F, y + 0xC5, 0);
    } else if (kind == RECORDS_REVERSE_TIMES) {
        gfx = Font_SetStyle(gfx, 7, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gfx = Font_DrawString(gfx, 2, "---", x + 0x9B, y + 0x12E);
        gfx = Font_DrawString(gfx, 2, "-'--@---", x + 0xD7, y + 0xC4);
        gfx = Menu_DrawTextImage(gfx, 0, 0x24, x + 0x5F, y + 0xC5, 0);
    }
    gfx = Font_SetStyle(gfx, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    if (course != 0 && gViewRecordsAfterRace == 0) {
        if (kind == RECORDS_TIMES) {
            gfx = Font_DrawString(gfx, 2, ">", x + 0x122, y + 0x4E);
            if (gViewRecordsHasReverse != 0) {
                gfx = Font_DrawString(gfx, 2, "<", x + 0x16, y + 0x4E);
            }
        } else if (kind == RECORDS_REVERSE_TIMES) {
            gfx = Font_DrawString(gfx, 2, ">", x + 0x122, y + 0x4E);
        } else {
            gfx = Font_DrawString(gfx, 2, "<", x + 0x16, y + 0x4E);
        }
    }
    return gfx;
}


/* Begins to leave the screen for a game state: starts the fade. */
void ViewRecords_Leave(s32 nextState) {
    gPreviousGameState = gGameState;
    gNextGameState = nextState;
    gGameState = 0x43;
    gScreen = 0xC;
    gStateChanged = 1;
    gStateStep = 0;
    gStateTimer = 0;
    gFrameBufferMode = 0;
    gNextFrameRetraces = 2;
    FadeTransition_Set(FADE_OUT_TO_BLACK, 4, 0);
}
