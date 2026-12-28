#ifndef GAMESTATE_H
#define GAMESTATE_H

/* Values of gGameState. Each picture of the game has one state while it runs, and most have the next number
   for the time in which it fades out. main/4C750 calls the update and draw functions of each state. The
   numbers come from the functions that set gGameState (overlay file A95D0/B97B0 has most of them), the
   meaning from the menu texts each state draws. */
typedef enum GameState {
    /*   0 */ STATE_BOOT,
    /*   1 */ STATE_1,                              /* nothing sets it */
    /*   2 */ STATE_TITLE,
    /*   3 */ STATE_MODE_MENU,                      /* championship, time trials, stunt mode, two players, options */
    /*   4 */ STATE_TITLE_EXIT,
    /*   5 */ STATE_PAK_MANAGER,                    /* deletes files on a Controller Pak; Start held at power on */
    /*   6 */ STATE_PAK_MANAGER_EXIT,
    /*   7 */ STATE_DEMO,                           /* a race the computer drives, after an idle title */
    /*   8 */ STATE_DEMO_EXIT,
    /*  10 */ STATE_WATERCRAFT_SELECT = 10,
    /*  11 */ STATE_WATERCRAFT_SELECT_EXIT,
    /*  20 */ STATE_COURSE_SELECT = 20,
    /*  21 */ STATE_COURSE_SELECT_EXIT,
    /*  30 */ STATE_ROUND_INTRO = 30,               /* names the course of a championship round */
    /*  31 */ STATE_ROUND_INTRO_EXIT,
    /*  40 */ STATE_RACE = 40,
    /*  41 */ STATE_RACE_LOST,                      /* gave up or missed too many buoys */
    /*  42 */ STATE_RACE_FINISHED,
    /*  43 */ STATE_RACE_QUIT,                      /* left through the pause menu */
    /*  44 */ STATE_RACE_DRAW,                      /* two players finished level */
    /*  45 */ STATE_CLASS_COMPLETED,                /* the last race of a championship is over */
    /*  50 */ STATE_TIME_RECORDS = 50,              /* the records of the course after a time trial */
    /*  51 */ STATE_TIME_RECORDS_EXIT,
    /*  52 */ STATE_ROUND_RESULTS,                  /* race result and circuit ranking */
    /*  53 */ STATE_ROUND_RESULTS_EXIT,
    /*  54 */ STATE_VERSUS_RESULTS,
    /*  55 */ STATE_VERSUS_RESULTS_EXIT,
    /*  56 */ STATE_STUNT_RESULTS,                  /* points for rings and stunts, and their total */
    /*  57 */ STATE_STUNT_RECORDS,                  /* the three best scores of the course */
    /*  60 */ STATE_OPTIONS = 60,
    /*  61 */ STATE_OPTIONS_EXIT,
    /*  62 */ STATE_CHANGE_NAMES,
    /*  63 */ STATE_CHANGE_NAMES_EXIT,
    /*  64 */ STATE_SAVE_LOAD,
    /*  65 */ STATE_SAVE_LOAD_EXIT,
    /*  66 */ STATE_VIEW_RECORDS,
    /*  67 */ STATE_VIEW_RECORDS_EXIT,
    /*  68 */ STATE_CHANGE_CONDITIONS,
    /*  69 */ STATE_CHANGE_CONDITIONS_EXIT,
    /*  70 */ STATE_ERASE_RECORDS,
    /*  71 */ STATE_ERASE_RECORDS_EXIT,
    /*  72 */ STATE_AUDIO,
    /*  73 */ STATE_AUDIO_EXIT,
    /*  80 */ STATE_RETRY_MENU = 80,                /* race again, choose again or quit */
    /*  81 */ STATE_RETRY_MENU_EXIT,
    /*  90 */ STATE_NOT_ADVANCED = 90,              /* too few points for the next round */
    /*  91 */ STATE_NOT_ADVANCED_EXIT,
    /* 100 */ STATE_INITIALS = 100,                 /* enter initials for a record */
    /* 101 */ STATE_INITIALS_EXIT,
    /* 102 */ STATE_CEREMONY,                       /* prizes and total points at the end of a championship */
    /* 103 */ STATE_CEREMONY_EXIT
} GameState;

/* Values of gScreen: which overlay is loaded and what is drawn. main/52990 has the table. */
typedef enum Screen {
    /*  0 */ SCREEN_TITLE,
    /*  1 */ SCREEN_RACE,
    /*  2 */ SCREEN_2,                              /* not used */
    /*  3 */ SCREEN_TIME_RECORDS,
    /*  4 */ SCREEN_WATERCRAFT_SELECT,
    /*  5 */ SCREEN_COURSE_SELECT,
    /*  6 */ SCREEN_INITIALS,
    /*  7 */ SCREEN_OPTIONS,
    /*  8 */ SCREEN_ROUND_INTRO,                    /* always with STATE_ROUND_INTRO */
    /*  9 */ SCREEN_ROUND_RESULTS,
    /* 10 */ SCREEN_CHANGE_NAMES,
    /* 11 */ SCREEN_SAVE_LOAD,
    /* 12 */ SCREEN_VIEW_RECORDS,
    /* 13 */ SCREEN_RETRY_MENU,
    /* 14 */ SCREEN_CHANGE_CONDITIONS,
    /* 15 */ SCREEN_NOT_ADVANCED,
    /* 16 */ SCREEN_ERASE_RECORDS,
    /* 17 */ SCREEN_BOOT,
    /* 18 */ SCREEN_VERSUS_RESULTS,
    /* 19 */ SCREEN_PAK_MANAGER,
    /* 20 */ SCREEN_AUDIO,
    /* 21 */ SCREEN_CEREMONY,
    /* 22 */ SCREEN_STUNT_RESULTS,
    /* 23 */ SCREEN_STUNT_RECORDS
} Screen;

/* Values of gGameMode (the race that is loaded) and gGameSettings.mode (what the menus chose). */
typedef enum GameMode {
    /*  0 */ MODE_TIME_TRIALS,                      /* also the menus */
    /*  1 */ MODE_VERSUS,
    /*  4 */ MODE_CHAMPIONSHIP = 4,
    /*  5 */ MODE_OPTIONS,                          /* only as a line of the mode menu */
    /* 10 */ MODE_ROUND_INTRO = 10,
    /* 11 */ MODE_STUNT
} GameMode;

/* Values of gDifficulty, and the rows of gConditions. The fourth entry of gFurthestRound is for the reverse
   courses, which run with gDifficulty at expert and gReverseCourses set. */
typedef enum Difficulty {
    /* 0 */ DIFFICULTY_NORMAL,
    /* 1 */ DIFFICULTY_HARD,
    /* 2 */ DIFFICULTY_EXPERT,
    /* 3 */ DIFFICULTY_REVERSE
} Difficulty;

/* Values of gRiderControl: who moves the riders. */
typedef enum RiderControl {
    /* 0 */ CONTROL_PAUSED,
    /* 1 */ CONTROL_WAIT,                           /* everybody waits for the start */
    /* 2 */ CONTROL_COMPUTER,                       /* demo and menus: the computer drives */
    /* 3 */ CONTROL_RACE
} RiderControl;

/* Values of gStartPhase. */
typedef enum StartPhase {
    /* 0 */ START_PENDING,
    /* 1 */ START_COUNTDOWN,
    /* 2 */ START_GO,                               /* the signal is on the screen */
    /* 3 */ START_DONE                              /* the race runs; also from the start without a countdown */
} StartPhase;

/* Values of gSceneKind: what kind of water and camera the picture needs. */
typedef enum SceneKind {
    /* 0 */ SCENE_COURSE,
    /* 1 */ SCENE_MENU,                             /* water behind a menu */
    /* 2 */ SCENE_RIDERS                            /* the riders to choose from */
} SceneKind;

/* Values of gFrameBufferMode: where the graphics processor draws. */
typedef enum FrameBufferMode {
    /* 0 */ FRAMEBUFFER_NORMAL,                     /* three buffers of 320 by 240 */
    /* 1 */ FRAMEBUFFER_EXTRA,                      /* into the fourth buffer */
    /* 2 */ FRAMEBUFFER_EXTRA_COPY,                 /* the same, after a copy of the picture on the screen */
    /* 3 */ FRAMEBUFFER_HIGH_RES                    /* two buffers of 640 by 480 */
} FrameBufferMode;

/* First number of a row of gConditions, also gWaveCondition. The other two are the misses that are allowed
   (1 to 5) and the laps (3 to 9). */
typedef enum WaveCondition {
    /* 0 */ WAVES_DEFAULT,                          /* a level of its own for each course */
    /* 1 */ WAVES_CALM,
    /* 2 */ WAVES_WILD,
    /* 3 */ WAVES_RANDOM
} WaveCondition;

/* Values of gPauseResult: what the pause menu decided. */
typedef enum PauseResult {
    /* 0 */ PAUSE_NONE,
    /* 1 */ PAUSE_PLAYER1_RETIRES,
    /* 2 */ PAUSE_PLAYER2_RETIRES,
    /* 3 */ PAUSE_RESTART,
    /* 4 */ PAUSE_QUIT,
    /* 5 */ PAUSE_WATERCRAFT_SELECT,
    /* 6 */ PAUSE_COURSE_SELECT,
    /* 7 */ PAUSE_START_RACE,                       /* ends the warm-up on Dolphin Park */
    /* 8 */ PAUSE_RESTART_CIRCUIT
} PauseResult;

/* Bits of gSaveFlags, which the game saves. */
#define UNLOCK_NORMAL_DONE  0x01
#define UNLOCK_HARD_DONE    0x02
#define UNLOCK_EXPERT_DONE  0x04
#define UNLOCK_REVERSE      0x08
#define UNLOCK_DOLPHIN      0x10
#define OPTION_MUSIC_OFF    0x20
#define OPTION_MONO         0x40
#define OPTION_HEADPHONE    0x80

/* Values of gAudioSettings.output. */
typedef enum AudioOutput {
    /* 0 */ AUDIO_STEREO,
    /* 1 */ AUDIO_MONO,
    /* 2 */ AUDIO_HEADPHONE
} AudioOutput;

#endif
