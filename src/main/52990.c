#include "common.h"
#include "gamestate.h"

/* where an overlay is in the cartridge and in memory */
struct OverlayRecord {
    /* 0x00 */ u32 romStart;
    /* 0x04 */ u32 romEnd;
    /* 0x08 */ u32 textStart;
    /* 0x0C */ u32 textEnd;
    /* 0x10 */ u32 dataStart;
    /* 0x14 */ u32 dataEnd;
    /* 0x18 */ u32 bssStart;
    /* 0x1C */ u32 bssEnd;
};                                                  /* size = 0x20 */

extern s32 gGameState;
extern OSMesg gCartReadMesg;
extern OSMesgQueue gCartReadQueue;
extern OSIoMesg gCartReadIoMesg;
extern u8 ovl_A95D0_VRAM[];
extern u8 gRiderAnim0Keys[];
extern u8 ovl_A95D0_ROM_START[];
extern u8 ovl_A95D0_ROM_END[];
extern s32 gResidentOverlayPhys;
extern u8 gRiderModels[];
extern u8 ovl_A95D0_BSS_END[];

/* the linker's symbols for one overlay */
#define OVERLAY_SYMBOLS(name) \
    extern u8 name##_ROM_START[]; \
    extern u8 name##_ROM_END[]; \
    extern u8 name##_TEXT_START[]; \
    extern u8 name##_TEXT_END[]; \
    extern u8 name##_DATA_START[]; \
    extern u8 name##_BSS_START[]; \
    extern u8 name##_BSS_END[];

/* the data and the read-only data are one range, which ends where the .bss starts */
#define OVERLAY(name) { \
    (u32) name##_ROM_START, (u32) name##_ROM_END, \
    (u32) name##_TEXT_START, (u32) name##_TEXT_END, \
    (u32) name##_DATA_START, (u32) name##_BSS_START, \
    (u32) name##_BSS_START, (u32) name##_BSS_END \
}

OVERLAY_SYMBOLS(ovl_1B1FB0)
OVERLAY_SYMBOLS(ovl_1B3EC0)
OVERLAY_SYMBOLS(ovl_1B55A0)
OVERLAY_SYMBOLS(ovl_1B9440)
OVERLAY_SYMBOLS(ovl_1BC890)
OVERLAY_SYMBOLS(ovl_1BE0B0)
OVERLAY_SYMBOLS(ovl_1BFF50)
OVERLAY_SYMBOLS(ovl_1C2250)
OVERLAY_SYMBOLS(ovl_1C3780)
OVERLAY_SYMBOLS(ovl_1C3D00)
OVERLAY_SYMBOLS(ovl_1C43F0)
OVERLAY_SYMBOLS(ovl_1C49A0)
OVERLAY_SYMBOLS(ovl_1C66D0)
OVERLAY_SYMBOLS(ovl_1C9150)
OVERLAY_SYMBOLS(ovl_1CA480)
OVERLAY_SYMBOLS(ovl_1CAE40)
OVERLAY_SYMBOLS(ovl_1CBAF0)
OVERLAY_SYMBOLS(ovl_1CF180)
OVERLAY_SYMBOLS(ovl_1CFB60)

/* .data, 0x800E4ED0-0x800E512F: one record per overlay that loads at 0x802C5800 */
struct OverlayRecord gOverlayPakManager = OVERLAY(ovl_1B1FB0);
struct OverlayRecord gOverlayTitle = OVERLAY(ovl_1B3EC0);
struct OverlayRecord gOverlayWatercraftSelect = OVERLAY(ovl_1B9440);
struct OverlayRecord gOverlayRoundIntro = OVERLAY(ovl_1BC890);
struct OverlayRecord gOverlayCourseSelect = OVERLAY(ovl_1BE0B0);
struct OverlayRecord gOverlayRoundResults = OVERLAY(ovl_1BFF50);
struct OverlayRecord gOverlayVersusResults = OVERLAY(ovl_1C3D00);
struct OverlayRecord gOverlayTimeRecords = OVERLAY(ovl_1C2250);
struct OverlayRecord gOverlayStuntResults = OVERLAY(ovl_1C3780);
struct OverlayRecord gOverlayOptions = OVERLAY(ovl_1C43F0);
struct OverlayRecord gOverlayChangeNames = OVERLAY(ovl_1C49A0);
struct OverlayRecord gOverlayViewRecords = OVERLAY(ovl_1C66D0);
struct OverlayRecord gOverlayChangeConditions = OVERLAY(ovl_1C9150);
struct OverlayRecord gOverlayAudio = OVERLAY(ovl_1CA480);
struct OverlayRecord gOverlayEraseRecords = OVERLAY(ovl_1CAE40);
struct OverlayRecord gOverlaySaveLoad = OVERLAY(ovl_1CBAF0);
struct OverlayRecord gOverlayRetryMenu = OVERLAY(ovl_1CF180);
struct OverlayRecord gOverlayCeremony = OVERLAY(ovl_1CFB60);
struct OverlayRecord gOverlayRace = OVERLAY(ovl_1B55A0);

/* load the overlay that stays in memory (ovl_A95D0) and clear its variables */
void Asset_LoadResidentOverlay(void) {
    osInvalICache(ovl_A95D0_VRAM, (u32) gRiderAnim0Keys - (u32) ovl_A95D0_VRAM);
    Asset_ReadCart(ovl_A95D0_ROM_START, gResidentOverlayPhys, (((u32) ovl_A95D0_ROM_END - (u32) ovl_A95D0_ROM_START) + 0xF) & ~0xF);
    bzero(gRiderModels, (u32) ovl_A95D0_BSS_END - (u32) gRiderModels);
}

/* load the overlay of a new game state, if it has one, and clear its variables */
void Asset_LoadOverlay(void) {
    s32 pad;
    s32 found;
    u32 size;
    struct OverlayRecord *overlay;

    found = 0;
    switch (gGameState) {
    case STATE_1:
        break;
    case STATE_PAK_MANAGER:
        overlay = &gOverlayPakManager;
        found = 1;
        break;
    case STATE_TITLE:
        overlay = &gOverlayTitle;
        found = 1;
        break;
    case STATE_WATERCRAFT_SELECT:
        overlay = &gOverlayWatercraftSelect;
        found = 1;
        break;
    case STATE_ROUND_INTRO:
        overlay = &gOverlayRoundIntro;
        found = 1;
        break;
    case STATE_COURSE_SELECT:
        overlay = &gOverlayCourseSelect;
        found = 1;
        break;
    case STATE_ROUND_RESULTS:
        overlay = &gOverlayRoundResults;
        found = 1;
        break;
    case STATE_VERSUS_RESULTS:
        overlay = &gOverlayVersusResults;
        found = 1;
        break;
    case STATE_TIME_RECORDS:
        overlay = &gOverlayTimeRecords;
        found = 1;
        break;
    case STATE_STUNT_RESULTS:
        overlay = &gOverlayStuntResults;
        found = 1;
        break;
    case STATE_OPTIONS:
        overlay = &gOverlayOptions;
        found = 1;
        break;
    case STATE_CHANGE_NAMES:
        overlay = &gOverlayChangeNames;
        found = 1;
        break;
    case STATE_VIEW_RECORDS:
        overlay = &gOverlayViewRecords;
        found = 1;
        break;
    case STATE_CHANGE_CONDITIONS:
        overlay = &gOverlayChangeConditions;
        found = 1;
        break;
    case STATE_AUDIO:
        overlay = &gOverlayAudio;
        found = 1;
        break;
    case STATE_ERASE_RECORDS:
        overlay = &gOverlayEraseRecords;
        found = 1;
        break;
    case STATE_SAVE_LOAD:
        overlay = &gOverlaySaveLoad;
        found = 1;
        break;
    case STATE_RETRY_MENU:
        overlay = &gOverlayRetryMenu;
        found = 1;
        break;
    case STATE_CEREMONY:
        overlay = &gOverlayCeremony;
        found = 1;
        break;
    case STATE_DEMO:
    case STATE_RACE:
        overlay = &gOverlayRace;
        found = 1;
        break;
    }
    if (found == 1) {
        size = overlay->romEnd - overlay->romStart;
        size = (size + 1) & ~1;
        if (MQ_IS_FULL(&gCartReadQueue)) {
            osRecvMesg(&gCartReadQueue, &gCartReadMesg, OS_MESG_BLOCK);
        }
        osInvalICache((void *) overlay->textStart, overlay->textEnd - overlay->textStart);
        osInvalDCache((void *) overlay->dataStart, overlay->dataEnd - overlay->dataStart);
        osPiStartDma(&gCartReadIoMesg, OS_MESG_PRI_NORMAL, OS_READ, overlay->romStart, (void *) 0x802C5800, size, &gCartReadQueue);
        bzero((void *) overlay->bssStart, overlay->bssEnd - overlay->bssStart);
        osRecvMesg(&gCartReadQueue, &gCartReadMesg, OS_MESG_BLOCK);
    }
}
