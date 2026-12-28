#ifndef ASSETS_H
#define ASSETS_H

/* The kind of a piece in the lists of main/4F850: where it goes and what is done after it was unpacked.
   All but ASSET_COURSE_DATA are compressed. */
typedef enum AssetKind {
    /*  0 */ ASSET_END,
    /*  1 */ ASSET_SEGMENT8 = 1,
    /*  3 */ ASSET_SEGMENT8_TWICE = 3,              /* a second copy goes 0x2000 bytes further */
    /*  4 */ ASSET_RIDER,                           /* segment 8, display lists moved to their place */
    /*  5 */ ASSET_COURSE_MODEL,                    /* segment 13 */
    /*  6 */ ASSET_COURSE_DATA,                     /* gCourseDataAddr */
    /*  7 */ ASSET_ANIMAL,                          /* segment 8, display lists and nodes moved to their place */
    /*  8 */ ASSET_COURSE_MODEL_2,                  /* segment 14, right after ASSET_COURSE_MODEL */
    /*  9 */ ASSET_9,                               /* 0x8029A200; what it holds is not known */
    /* 10 */ ASSET_MENU_MODEL                       /* segment 8, the model of a course for the menus */
} AssetKind;

/* First argument of Asset_ChooseRiders: how many rider models are loaded, and which of them in full detail. */
typedef enum RiderLayout {
    /* 0 */ RIDERS_ONE_PLAYER,                      /* four, the first in full detail */
    /* 1 */ RIDERS_TWO_FULL,
    /* 2 */ RIDERS_FOUR_FULL,
    /* 3 */ RIDERS_EIGHT_FULL,                      /* the second four are the other suits */
    /* 4 */ RIDERS_TWO_PLAYERS                      /* two in full and the same two in low detail */
} RiderLayout;

#endif
