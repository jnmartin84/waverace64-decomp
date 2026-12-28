#ifndef CAMERA_H
#define CAMERA_H

/* Camera.mode: what a camera does. ovl_A95D0/A95D0 plays them, ovl_A95D0/B97B0 sets them for each screen. */
typedef enum CameraMode {
    /* 1 */ CAMERA_MODE_OVERHEAD = 1,  /* stands 1000 above the origin and looks down; most menus */
    /* 2 */ CAMERA_MODE_TURNTABLE,     /* circles its target by one degree per frame */
    /* 3 */ CAMERA_MODE_RACE_START,    /* sets itself up behind the craft, then goes on to CAMERA_MODE_RACE */
    /* 4 */ CAMERA_MODE_RACE,          /* follows the craft */
    /* 5 */ CAMERA_MODE_INTRO_START,   /* picks the script of the course, then goes on to CAMERA_MODE_INTRO */
    /* 6 */ CAMERA_MODE_INTRO,         /* plays the script that shows the course */
    /* 7 */ CAMERA_MODE_FINISH,        /* plays the script of the rider's gesture, then circles the craft */
    /* 8 */ CAMERA_MODE_EXTERNAL       /* the ceremony: others write the pose, only the animals are moved here */
} CameraMode;

/* CameraState.motion: which member of the union is in use and how the pose follows from it */
typedef enum CameraMotion {
    /* 1 */ CAMERA_MOTION_FREE = 1,    /* the eye and the point it looks at each move to a goal */
    /* 2 */ CAMERA_MOTION_ORBIT,       /* the eye is at a distance and two angles from a centre, looking at it */
    /* 3 */ CAMERA_MOTION_LOOK_AROUND, /* the eye is the centre, the point looked at has distance and angles */
    /* 5 */ CAMERA_MOTION_FOLLOW = 5   /* the eye is pulled along behind a moving target */
} CameraMotion;

/* CameraStep.frames has these values besides a number of frames */
#define CAMERA_STEP_AT_ONCE 0          /* goes on to the next step in the same frame */
#define CAMERA_STEP_END (-1)           /* the script is over */
#define CAMERA_STEP_STAY (-2)          /* repeats this step for good */

#define CAMERA_VIEW_COUNT 4

#endif
