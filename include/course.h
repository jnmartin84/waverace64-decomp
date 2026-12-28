#ifndef COURSE_H
#define COURSE_H

/* Values of gCourseID. The order is the one of the name graphics in the ROM. The menus
   show the courses in another order, gMenuCourseOrder. */
typedef enum Course {
    /* 0 */ DOLPHIN_PARK,
    /* 1 */ SUNNY_BEACH,
    /* 2 */ SUNSET_BAY,
    /* 3 */ MARINE_FORTRESS,
    /* 4 */ DRAKE_LAKE,
    /* 5 */ PORT_BLUE,
    /* 6 */ TWILIGHT_CITY,
    /* 7 */ SOUTHERN_ISLAND,
    /* 8 */ GLACIER_COAST,
    /* 9 */ COURSE_RIDER_SELECT
} Course;

#endif
