#ifndef CUTSCENE_H
#define CUTSCENE_H

/* The scripted camera, src/main/52CD0.c. */

/* Values of gCutsceneIds; 0 means that the camera of the game is in use. */
typedef enum Cutscene {
    /* 0x80 */ CUTSCENE_CHAMPIONSHIP_START = 0x80,
    /* 0x82 */ CUTSCENE_VS_START = 0x82,
    /* 0x83 */ CUTSCENE_VS_WIN,
    /* 0x84 */ CUTSCENE_VS_LOSE,
    /* 0x85 */ CUTSCENE_VS_RETIRE,
    /* 0x86 */ CUTSCENE_TITLE_JUMP_A,
    /* 0x87 */ CUTSCENE_TITLE_JUMP_B,
    /* 0x89 */ CUTSCENE_TITLE = 0x89,
    /* 0x8F */ CUTSCENE_CEREMONY_FIRST = 0x8F,
    /* 0x90 */ CUTSCENE_CEREMONY_SECOND,
    /* 0x91 */ CUTSCENE_CEREMONY_THIRD,
    /* 0x92 */ CUTSCENE_CEREMONY_FOURTH,
    /* 0x93 */ CUTSCENE_CEREMONY_EXPERT_FIRST,
    /* 0x94 */ CUTSCENE_CEREMONY_EXPERT_SECOND,
    /* 0x95 */ CUTSCENE_CEREMONY_EXPERT_THIRD
} Cutscene;

/* What a point of a camera path is relative to. */
typedef enum CutsceneBase {
    /* 0 */ BASE_WORLD,
    /* 1 */ BASE_CRAFT_YAW_LOW,     /* place and direction of the craft; the height above the water times 0.7 */
    /* 2 */ BASE_CRAFT_POSE,        /* place, direction and pitch of the craft */
    /* 3 */ BASE_CRAFT_YAW_WATER    /* place and direction of the craft; the height from the water level */
} CutsceneBase;

/* The prepared shakes of Cutscene_ShakeView. Nothing uses the first. */
typedef enum CutsceneShake {
    /* 1 */ SHAKE_YAW_ROLL = 1,
    /* 4 */ SHAKE_PITCH_ROLL = 4,
    /* 5 */ SHAKE_PITCH_LIGHT
} CutsceneShake;

#endif
