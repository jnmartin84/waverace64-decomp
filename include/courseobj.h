#ifndef COURSEOBJ_H
#define COURSEOBJ_H

/* The kinds of buoys and objects on a course. */

/* Buoy.type. The type in a course's list is another number; Course_Load translates it. */
typedef enum BuoyType {
    /* 0 */ BUOY_RED,             /* letter R: pass it on its right */
    /* 1 */ BUOY_YELLOW,          /* letter L: pass it on its left */
    /* 2 */ BUOY_GATE,            /* gate 1600 wide */
    /* 3 */ BUOY_FINISH,          /* gate of the start and finish line */
    /* 4 */ BUOY_WAYPOINT,        /* no ball, a place on the way */
    /* 5 */ BUOY_FINISH_5,        /* drawn like BUOY_FINISH; Course_Load never makes one */
    /* 6 */ BUOY_WAYPOINT_6,      /* the one that opens the gate of Marine Fortress */
    /* 7 */ BUOY_WAYPOINT_7,
    /* 8 */ BUOY_ZONE_8,          /* 800 wide; computer riders of Southern Island use it on the third lap */
    /* 9 */ BUOY_ZONE_9,          /* the same for the laps after it */
    /* 10 */ BUOY_WAYPOINT_10,
    /* 11 */ BUOY_START_1,        /* where a rider starts while gScreen is 8 */
    /* 12 */ BUOY_START_2,
    /* 13 */ BUOY_START_3,
    /* 14 */ BUOY_START_4
} BuoyType;

/* Buoy.use: who has to go there. The path of computer riders depends on their character. */
typedef enum BuoyUse {
    /* 0 */ BUOY_USE_ALL,         /* counts for the race, and all computer riders go there */
    /* 1 */ BUOY_USE_RACE,        /* counts for the race, computer riders leave it out */
    /* 2 */ BUOY_USE_STEER,       /* only a place for all computer riders to go to */
    /* 3 */ BUOY_USE_PATH         /* the same for character 0 only; 4 to 6 for the characters 1 to 3 */
} BuoyUse;

/* CourseObj.type; again not the number in the course's list */
typedef enum CourseObjType {
    /* 1 */ OBJ_RAMP = 1,
    /* 2 */ OBJ_FORTRESS_GATE,    /* Marine Fortress: rises once it is opened */
    /* 3 */ OBJ_REEDS,            /* Drake Lake */
    /* 4 */ OBJ_REEDS_EXPERT,     /* the ones that stand there on the highest difficulty only */
    /* 5 */ OBJ_FLOATING_CRATE,   /* Marine Fortress, the next two as well */
    /* 6 */ OBJ_FLOATING_PLANKS,
    /* 7 */ OBJ_LARGE_CRATE,
    /* 8 */ OBJ_RING,             /* stunt mode */
    /* 9 */ OBJ_DRUM,             /* Port Blue */
    /* 10 */ OBJ_ICE,             /* Glacier Coast: breaks when it is hit */
    /* 11 */ OBJ_SPECTATOR        /* one player only */
} CourseObjType;

/* CourseObj.drawKind */
typedef enum CourseObjDraw {
    /* 0 */ OBJ_DRAW_NONE,
    /* 1 */ OBJ_DRAW_MODEL,
    /* 2 */ OBJ_DRAW_BILLBOARD,   /* a picture turned to the camera */
    /* 3 */ OBJ_DRAW_RING
} CourseObjDraw;

/* CourseObj.motion */
typedef enum CourseObjMotion {
    /* 0 */ OBJ_STILL,
    /* 3 */ OBJ_RISES = 3,
    /* 4 */ OBJ_FLOATS,
    /* 5 */ OBJ_SPINS
} CourseObjMotion;

/* CourseObj.contact: what stands for the object when something hits it */
typedef enum CourseObjContact {
    /* 0 */ OBJ_CONTACT_NONE,
    /* 1 */ OBJ_CONTACT_BOXES,
    /* 2 */ OBJ_CONTACT_SPHERE
} CourseObjContact;

/* CoursePoint.type */
typedef enum CoursePointType {
    /* 0 */ POINT_PURPLE,         /* a ball */
    /* 1 */ POINT_PINK,           /* a ball; the edge of the course is lined with them */
    /* 2 */ POINT_MINE,           /* from the second difficulty on */
    /* 3 */ POINT_MINE_EXPERT,    /* on the highest difficulty only */
    /* 4 */ POINT_HIDDEN,         /* not drawn, on the water */
    /* 5 */ POINT_HIDDEN_FIXED    /* not drawn, at a height of its own */
} CoursePointType;

#endif
