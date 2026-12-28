#ifndef RIDER_H
#define RIDER_H

/* Numbers used by the watercraft and rider code (main/C6C0). Left and right are the rider's own; the side
   vector of a craft points to its left. */

typedef enum RiderId {
    /* 0 */ HAYAMI,
    /* 1 */ MARINER,
    /* 2 */ STEWART,                                /* the one with the ponytail */
    /* 3 */ JETER
} RiderId;

/* the 12 points that carry the hull */
typedef enum HullPoint {
    /*  0 */ HULL_STERN_RIGHT,
    /*  1 */ HULL_STERN_TOP,
    /*  2 */ HULL_STERN_LEFT,
    /*  3 */ HULL_BOW_RIGHT,
    /*  4 */ HULL_BOW_TOP,
    /*  5 */ HULL_BOW_LEFT,
    /*  6 */ HULL_FRONT_RIGHT,                      /* 12 units ahead of the centre */
    /*  7 */ HULL_FRONT_LEFT,
    /*  8 */ HULL_FRONT_TOP,
    /*  9 */ HULL_REAR_RIGHT,                       /* 12 units behind it */
    /* 10 */ HULL_REAR_LEFT,
    /* 11 */ HULL_REAR_TOP
} HullPoint;

/* index into a pose: one Frame for each rigid part. The position of a part is the joint it turns in, and
   its `at` vector points to the next joint. */
typedef enum RiderPart {
    /*  0 */ PART_LEFT_FOOT,
    /*  1 */ PART_LEFT_SHIN,
    /*  2 */ PART_LEFT_THIGH,
    /*  3 */ PART_RIGHT_FOOT,
    /*  4 */ PART_RIGHT_SHIN,
    /*  5 */ PART_RIGHT_THIGH,
    /*  6 */ PART_PELVIS,
    /*  7 */ PART_HEAD,
    /*  8 */ PART_LEFT_HAND,
    /*  9 */ PART_LEFT_FOREARM,
    /* 10 */ PART_LEFT_UPPER_ARM,
    /* 11 */ PART_RIGHT_HAND,
    /* 12 */ PART_RIGHT_FOREARM,
    /* 13 */ PART_RIGHT_UPPER_ARM,
    /* 14 */ PART_TORSO,
    /* 15 */ PART_HANDLEBARS,
    /* 16 */ PART_COLUMN,                           /* steering column */
    /* 17 */ PART_CRAFT
} RiderPart;

/* index into Craft.joints. 0 to 18 belong to the rider and are held together by the links. */
typedef enum RiderJoint {
    /*  0 */ JOINT_GAZE,                            /* 25 units in front of the head */
    /*  1 */ JOINT_HEAD,
    /*  2 */ JOINT_PELVIS,
    /*  3 */ JOINT_LEFT_SHOULDER,
    /*  4 */ JOINT_LEFT_ELBOW,
    /*  5 */ JOINT_LEFT_HAND,
    /*  6 */ JOINT_LEFT_FINGERS,
    /*  7 */ JOINT_LEFT_HIP,
    /*  8 */ JOINT_LEFT_KNEE,
    /*  9 */ JOINT_LEFT_ANKLE,
    /* 10 */ JOINT_LEFT_TOE,
    /* 11 */ JOINT_RIGHT_SHOULDER,
    /* 12 */ JOINT_RIGHT_ELBOW,
    /* 13 */ JOINT_RIGHT_HAND,
    /* 14 */ JOINT_RIGHT_FINGERS,
    /* 15 */ JOINT_RIGHT_HIP,
    /* 16 */ JOINT_RIGHT_KNEE,
    /* 17 */ JOINT_RIGHT_ANKLE,
    /* 18 */ JOINT_RIGHT_TOE,
    /* 19 */ JOINT_CRAFT,
    /* 20 */ JOINT_COLUMN,
    /* 21 */ JOINT_HANDLEBARS,
    /* 22 */ JOINT_LEFT_GRIP,
    /* 23 */ JOINT_RIGHT_GRIP,
    /* 24 */ JOINT_BOW                              /* 10 units in front of the craft's centre */
} RiderJoint;

/* Joint.mode: what a joint does before the links are pulled tight */
typedef enum JointMode {
    /* 0 */ JOINT_FIXED,                            /* sits where the pose says */
    /* 1 */ JOINT_SPRUNG,                           /* follows the pose, late in the up direction */
    /* 2 */ JOINT_AT_LEFT_GRIP,
    /* 3 */ JOINT_AT_RIGHT_GRIP,
    /* 4 */ JOINT_ON_DECK,                          /* sprung, but never below the deck */
    /* 5 */ JOINT_ABOVE_DECK                        /* the same, 3 units higher */
} JointMode;

/* index of a part's matrix in the frame's buffer */
typedef enum RiderMtx {
    /*  0 */ MTX_CRAFT,
    /*  1 */ MTX_COLUMN,
    /*  2 */ MTX_HANDLEBARS,
    /*  3 */ MTX_HEAD,
    /*  4 */ MTX_TORSO,
    /*  5 */ MTX_PELVIS,
    /*  6 */ MTX_LEFT_UPPER_ARM,
    /*  7 */ MTX_RIGHT_UPPER_ARM,
    /*  8 */ MTX_LEFT_FOREARM,
    /*  9 */ MTX_RIGHT_FOREARM,
    /* 10 */ MTX_LEFT_HAND,
    /* 11 */ MTX_RIGHT_HAND,
    /* 12 */ MTX_LEFT_THIGH,
    /* 13 */ MTX_RIGHT_THIGH,
    /* 14 */ MTX_LEFT_SHIN,
    /* 15 */ MTX_RIGHT_SHIN,
    /* 16 */ MTX_LEFT_FOOT,
    /* 17 */ MTX_RIGHT_FOOT
} RiderMtx;

/* index of a display list in a rider's model. The right limbs are the left ones, mirrored. */
typedef enum RiderModelPart {
    /*  0 */ MODEL_CRAFT,
    /*  1 */ MODEL_COLUMN,
    /*  2 */ MODEL_HANDLEBARS,
    /*  3 */ MODEL_HEAD,
    /*  4 */ MODEL_TORSO,
    /*  5 */ MODEL_PELVIS,
    /*  6 */ MODEL_UPPER_ARM,
    /*  7 */ MODEL_FOREARM,
    /*  8 */ MODEL_HAND,
    /*  9 */ MODEL_THIGH,
    /* 10 */ MODEL_SHIN,
    /* 11 */ MODEL_FOOT,
    /* 12 */ MODEL_PONYTAIL                         /* to 16 */
} RiderModelPart;

/* Craft.anim. The first 18 have key frames in the ROM (one of them, 15, uses those of 7), 18 to 21 are loaded
   frame by frame, and 22 to 25 are worked out from the movement of the craft. */
typedef enum RiderAnim {
    /*  0 */ ANIM_RIDING_KEYS,                      /* single poses that ANIM_RIDE mixes, never played */
    /*  1 */ ANIM_BOTH_ARMS_UP,
    /*  2 */ ANIM_LEFT_FIST_UP,
    /*  3 */ ANIM_HAND_AT_HIP,
    /*  4 */ ANIM_SHAKE_HEAD,
    /*  5 */ ANIM_FALL_BACKWARDS,
    /*  6 */ ANIM_RECORD_POSE,                      /* after a time trial with the best time */
    /*  7 */ ANIM_CLIMB_ON,                         /* from the water; from frame 0x39 on, from hanging */
    /*  8 */ ANIM_HANDSTAND,
    /*  9 */ ANIM_RIDE_BACKWARDS,
    /* 10 */ ANIM_IDLE,
    /* 11 */ ANIM_JUMP_WAVE_HAYAMI,                 /* 11 to 14 and 16 hold the left arm only */
    /* 12 */ ANIM_JUMP_WAVE_MARINER,
    /* 13 */ ANIM_JUMP_WAVE_STEWART,
    /* 14 */ ANIM_JUMP_WAVE_JETER,
    /* 15 */ ANIM_WAIT_FOR_START,
    /* 16 */ ANIM_RECORD_WAVE,
    /* 17 */ ANIM_STAND,                            /* on the seat; from frame 0x28 on, a somersault */
    /* 18 */ ANIM_PODIUM_1,                         /* 18 to 21, one for each place */
    /* 19 */ ANIM_PODIUM_2,
    /* 20 */ ANIM_PODIUM_3,
    /* 21 */ ANIM_PODIUM_4,
    /* 22 */ ANIM_RIDE,
    /* 23 */ ANIM_THROWN,
    /* 24 */ ANIM_HANG_ON,
    /* 25 */ ANIM_DIVE
} RiderAnim;

/* Craft.airStunt: turning in the air. The names give the way the stick is held. */
typedef enum AirStunt {
    /* 0 */ AIR_STUNT_NONE,
    /* 1 */ AIR_STUNT_ROLL_RIGHT,
    /* 2 */ AIR_STUNT_ROLL_LEFT,
    /* 3 */ AIR_STUNT_DIVE,
    /* 4 */ AIR_STUNT_BACKFLIP
} AirStunt;

/* Craft.stunt, what the scoring reads, and Craft.wantedStunt */
typedef enum Stunt {
    /*  0 */ STUNT_NONE,
    /*  1 */ STUNT_HANDSTAND,
    /*  2 */ STUNT_RIDE_BACKWARDS,
    /*  3 */ STUNT_ROLL_LEFT,
    /*  4 */ STUNT_ROLL_RIGHT,
    /*  5 */ STUNT_BACKFLIP,
    /*  6 */ STUNT_LANDED,
    /*  7 */ STUNT_LANDED_HANGING,
    /*  8 */ STUNT_THROWN,
    /*  9 */ STUNT_STAND,
    /* 10 */ STUNT_SOMERSAULT,
    /* 11 */ STUNT_DIVE
} Stunt;

/* controller buttons, by what they do on the water */
typedef enum CraftButton {
    BUTTON_SLIDE = 0x10,                            /* R: the hull holds sideways less */
    BUTTON_CROUCH = 0x4000,                         /* B */
    BUTTON_THROTTLE = 0xA000                        /* A or Z */
} CraftButton;

/* Craft.stickHeld and its relatives: the stick pushed more than 64 */
typedef enum StickDirection {
    STICK_RIGHT = 0x100,
    STICK_LEFT = 0x200,
    STICK_DOWN = 0x400,
    STICK_UP = 0x800
} StickDirection;

#endif
