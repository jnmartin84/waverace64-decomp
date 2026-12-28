#ifndef ANIMAL_H
#define ANIMAL_H

/* What an entry of gAnimals (main/57B40) is. Which of them a course has is set by Animal_InitCourse. */
typedef enum AnimalType {
    /*  0 */ ANIMAL_NONE,
    /*  1 */ ANIMAL_DUCK_FLYING,
    /*  2 */ ANIMAL_DUCK_RESTING,
    /*  3 */ ANIMAL_GULL_FLYING,
    /*  4 */ ANIMAL_GULL_RESTING,
    /*  5 */ ANIMAL_ORCA,
    /*  6 */ ANIMAL_DOLPHIN,
    /*  7 */ ANIMAL_FISH_A,             /* three small coloured fish */
    /*  8 */ ANIMAL_FISH_B,
    /*  9 */ ANIMAL_FISH_C,
    /* 10 */ ANIMAL_LAKE_FISH,          /* the dark fish of Drake Lake */
    /* 12 */ ANIMAL_HELICOPTER = 12,
    /* 13 */ ANIMAL_PENGUIN
} AnimalType;

/* What an animal is doing, Animal.state */
typedef enum AnimalState {
    /*  1 */ ANIMAL_STATE_TRAVEL = 1,   /* follows its path, or heads for the next buoy or place */
    /*  2 */ ANIMAL_STATE_REST,         /* stays where it is */
    /*  5 */ ANIMAL_STATE_STAY_NEAR = 5, /* keeps ahead of the first player */
    /*  7 */ ANIMAL_STATE_FLY_STRAIGHT = 7, /* keeps its heading for a number of frames */
    /*  8 */ ANIMAL_STATE_RETURN,       /* flies back to its place, or on to the next one */
    /*  9 */ ANIMAL_STATE_TAKE_OFF,
    /* 10 */ ANIMAL_STATE_FLEE,         /* swims away from the first player */
    /* 11 */ ANIMAL_STATE_CIRCLE,       /* a fish swims in a circle; the dolphin of Sunset Bay takes its path in tight turns */
    /* 12 */ ANIMAL_STATE_MIRROR,       /* does what its leader does, mirrored */
    /* 13 */ ANIMAL_STATE_TURN          /* turns to Animal.angle; nothing sets this state */
} AnimalState;

/* The vertical motion of an animal, Animal.motion; Animal_RunMotion runs it. The tables of path points
   hold these numbers as floats. */
typedef enum AnimalMotion {
    /*  0 */ ANIMAL_MOTION_FLOAT,       /* 20 below the surface */
    /*  1 */ ANIMAL_MOTION_LEAP,        /* 1 to 6, 8, 14 and 17 are jumps of a dolphin */
    /*  2 */ ANIMAL_MOTION_LEAP_NOW,
    /*  3 */ ANIMAL_MOTION_SOMERSAULT,
    /*  4 */ ANIMAL_MOTION_ROLL,
    /*  5 */ ANIMAL_MOTION_JUMP,
    /*  6 */ ANIMAL_MOTION_JUMP_BEND,
    /*  7 */ ANIMAL_MOTION_STAND,       /* upright, animation 5 */
    /*  8 */ ANIMAL_MOTION_SMALL_LEAPS, /* one every 30 frames */
    /*  9 */ ANIMAL_MOTION_FLY_HIGH,    /* at height 1000 */
    /* 10 */ ANIMAL_MOTION_FLY_LOW,     /* at height 600 */
    /* 12 */ ANIMAL_MOTION_HOLD = 12,   /* level at height 75 */
    /* 13 */ ANIMAL_MOTION_DIVE,        /* nose down to height -200 */
    /* 14 */ ANIMAL_MOTION_JUMP_STEEP,
    /* 15 */ ANIMAL_MOTION_BREACH_ROLL, /* an orca leaps out and falls back with a splash */
    /* 16 */ ANIMAL_MOTION_BREACH,
    /* 17 */ ANIMAL_MOTION_SMALL_JUMP,
    /* 18 */ ANIMAL_MOTION_SWIM,        /* about 70 below the surface, up and down a little */
    /* 19 */ ANIMAL_MOTION_SWIM_DEEP    /* about 200 below the surface */
} AnimalMotion;

#define ANIMAL_MAX 30
#define ANIMAL_NO_LEADER 0xFF           /* Animal.leader of an animal that follows no other */

#endif
