#ifndef MENU_H
#define MENU_H

/* The pictures that move over the race and the menus (Menu_AddBanner). */
enum BannerKind {
    BANNER_NONE,
    BANNER_FINISH,                                  /* FINISH! */
    BANNER_PLACE,                                   /* 1st to 4th; variant 1 is NEW RECORD */
    BANNER_CURSOR,                                  /* the spinning cursor beside a menu */
    BANNER_RETIRE                                   /* RETIRE; variant 1 is TIME UP */
};

/* The tables of ready-made texts (second argument of Menu_DrawTextImage). The number of a text in its
 * table is the third argument. A number without a name below was not seen on any screen. */
enum TextImageKind {
    TEXT_SMALL,                                     /* 8 rows high */
    TEXT_NORMAL,                                    /* 10 rows high */
    TEXT_TITLE,                                     /* 18 rows high */
    TEXT_TIP,                                       /* 14 rows high */
    TEXT_SETTING                                    /* 10 rows high, watercraft settings and button help */
};

enum SmallText {
    SMALL_TEXT_GAME_PAK = 0,
    SMALL_TEXT_CONTROLLER_PAK = 1,
    SMALL_TEXT_NORMAL = 3,
    SMALL_TEXT_LIGHT = 6,
    SMALL_TEXT_HEAVY = 7,
    SMALL_TEXT_DASH = 9,
    SMALL_TEXT_TOP_END = 10,
    SMALL_TEXT_TIGHT = 11,
    SMALL_TEXT_LOOSE = 12,
    SMALL_TEXT_BEST_LAP = 13,
    SMALL_TEXT_BEST_TIME = 14,
    SMALL_TEXT_HARD = 17,
    SMALL_TEXT_EXPERT = 18,
    SMALL_TEXT_TOTAL = 21,
    SMALL_TEXT_COURSE_RECORD = 22,
    SMALL_TEXT_POINTS = 24,
    SMALL_TEXT_CURRENT_TIME = 25,
    SMALL_TEXT_CURRENT_SCORE = 26,
    SMALL_TEXT_RETIRE = 27,
    SMALL_TEXT_BEST_SCORE = 30,
    SMALL_TEXT_END = 31,
    SMALL_TEXT_HANDICAP = 32,
    SMALL_TEXT_DEFAULT = 33,
    SMALL_TEXT_SPACE = 34,
    SMALL_TEXT_BACKSPACE = 35,
    SMALL_TEXT_REVERSE = 36,
    SMALL_TEXT_WATERCRAFT_SETTINGS = 37,
    SMALL_TEXT_CUSTOM = 38
};

enum NormalText {
    NORMAL_TEXT_COPY = 0,
    NORMAL_TEXT_ERASE = 1,
    NORMAL_TEXT_WATERCRAFT = 2,
    NORMAL_TEXT_TIME = 3,
    NORMAL_TEXT_EXECUTE = 4,
    NORMAL_TEXT_CANCEL = 5,
    NORMAL_TEXT_POINTS_NEEDED = 6,                  /* POINTS NEEDED TO ADVANCE */
    NORMAL_TEXT_YOUR_POINTS = 7,
    NORMAL_TEXT_DOLPHIN_PARK = 8,
    NORMAL_TEXT_SUNNY_BEACH = 9,
    NORMAL_TEXT_SUNSET_BAY = 10,
    NORMAL_TEXT_MARINE_FORTRESS = 11,
    NORMAL_TEXT_DRAKE_LAKE = 12,
    NORMAL_TEXT_PORT_BLUE = 13,
    NORMAL_TEXT_TWILIGHT_CITY = 14,
    NORMAL_TEXT_SOUTHERN_ISLAND = 15,
    NORMAL_TEXT_GLACIER_COAST = 16,
    NORMAL_TEXT_LEVEL = 17,
    NORMAL_TEXT_CHAMPIONSHIP = 18,
    NORMAL_TEXT_TIME_TRIALS = 19,
    NORMAL_TEXT_2P_VS = 20,
    NORMAL_TEXT_OPTIONS = 21,
    NORMAL_TEXT_NORMAL = 22,
    NORMAL_TEXT_HARD = 23,
    NORMAL_TEXT_EXPERT = 24,
    NORMAL_TEXT_CHANGE_NAMES = 25,
    NORMAL_TEXT_VIEW_RECORDS = 26,
    NORMAL_TEXT_CHANGE_CONDITIONS = 27,
    NORMAL_TEXT_AUDIO = 28,
    NORMAL_TEXT_ERASE_COURSE_RECORDS = 29,
    NORMAL_TEXT_SAVE_AND_LOAD = 30,
    NORMAL_TEXT_RANK = 31,
    NORMAL_TEXT_RIDER = 32,
    NORMAL_TEXT_WAVE_CONDITIONS = 33,
    NORMAL_TEXT_DEFAULT = 34,
    NORMAL_TEXT_CALM = 35,
    NORMAL_TEXT_WILD = 36,
    NORMAL_TEXT_RANDOM = 37,
    NORMAL_TEXT_FOR_1P = 38,
    NORMAL_TEXT_FOR_2P = 39,
    NORMAL_TEXT_NUMBER_OF_MISSES = 41,
    NORMAL_TEXT_NUMBER_OF_LAPS = 42,
    NORMAL_TEXT_RETRY = 44,
    NORMAL_TEXT_WATERCRAFT_SELECT = 45,
    NORMAL_TEXT_COURSE_SELECT = 46,
    NORMAL_TEXT_QUIT_GAME = 47,
    NORMAL_TEXT_CONTINUE = 48,
    NORMAL_TEXT_RETIRE = 49,
    NORMAL_TEXT_RESTART = 50,
    NORMAL_TEXT_AUDIO_SETTINGS = 51,
    NORMAL_TEXT_STEREO = 52,
    NORMAL_TEXT_MONO = 53,
    NORMAL_TEXT_MUSIC = 54,
    NORMAL_TEXT_ON = 55,
    NORMAL_TEXT_OFF = 56,
    NORMAL_TEXT_LISTEN_TO_MUSIC = 57,
    NORMAL_TEXT_POINTS = 58,
    NORMAL_TEXT_STUNT_MODE = 59,
    NORMAL_TEXT_RINGS = 60,
    NORMAL_TEXT_STUNTS = 61,
    NORMAL_TEXT_SCORE = 62,
    NORMAL_TEXT_END = 63,
    NORMAL_TEXT_TIMES_AND_SCORES = 64,
    NORMAL_TEXT_WARNING = 65,
    NORMAL_TEXT_RECORDS_NOT_SAVED = 68,             /* RECORDS WILL NOT BE SAVED */
    NORMAL_TEXT_START_THE_RACE = 69,
    NORMAL_TEXT_WARM_UP = 70,
    NORMAL_TEXT_ROUND_1 = 71,                       /* ROUND 2 to ROUND 8 follow */
    NORMAL_TEXT_TO_ADVANCE = 79,
    NORMAL_TEXT_1ST = 80,
    NORMAL_TEXT_2ND_OR_BETTER = 81,
    NORMAL_TEXT_3RD_OR_BETTER = 82,
    NORMAL_TEXT_4TH_OR_BETTER = 83,
    NORMAL_TEXT_DASH = 84,
    NORMAL_TEXT_HEADPHONE = 85,
    NORMAL_TEXT_PRESS_START = 86,                   /* Press START to begin. */
    NORMAL_TEXT_FINAL_ROUND = 87,
    NORMAL_TEXT_COPYRIGHT = 88,
    NORMAL_TEXT_REVERSE = 89,
    NORMAL_TEXT_DEFAULTS = 92,
    NORMAL_TEXT_WINNER = 93,
    NORMAL_TEXT_2ND_PLACE = 94,
    NORMAL_TEXT_3RD_PLACE = 95,
    NORMAL_TEXT_4TH_PLACE = 96,
    NORMAL_TEXT_NEW = 98,
    NORMAL_TEXT_CHALLENGE_NEXT_CLASS = 99,          /* CHALLENGE THE NEXT CLASS! */
    NORMAL_TEXT_RESTART_CIRCUIT = 100
};

enum TitleText {
    TITLE_TEXT_SAVE_AND_LOAD = 0,
    TITLE_TEXT_WATERCRAFT_SELECT = 3,
    TITLE_TEXT_COURSE_SELECT = 4,
    TITLE_TEXT_OPTIONS = 5,
    TITLE_TEXT_CHANGE_NAMES = 6,
    TITLE_TEXT_VIEW_RECORDS = 7,
    TITLE_TEXT_CHANGE_CONDITIONS = 16,
    TITLE_TEXT_ERASE_COURSE_RECORDS = 17,
    TITLE_TEXT_2P_VS_RESULTS = 18,
    TITLE_TEXT_AUDIO = 19,
    TITLE_TEXT_RACE_RESULTS = 20,
    TITLE_TEXT_CIRCUIT_RANKING = 21,
    TITLE_TEXT_TOTAL = 28,
    TITLE_TEXT_INITIALS_ENTRY = 29,
    TITLE_TEXT_NORMAL_6_ROUNDS = 30,
    TITLE_TEXT_HARD_7_ROUNDS = 31,
    TITLE_TEXT_EXPERT_8_ROUNDS = 32,
    TITLE_TEXT_REVERSE_8_ROUNDS = 33,
    TITLE_TEXT_CHAMPIONSHIP = 34,
    TITLE_TEXT_TOTAL_POINT_RANKING = 38
};

enum TipText {
    TIP_TEXT_SCORE_RANKS = 4,                       /* SCORE RANKS - TOP 3 */
    TIP_TEXT_TIME_RANKS = 5,                        /* TIME RANKS - TOP 3 */
    TIP_TEXT_UNABLE_TO_COPY = 7,
    TIP_TEXT_UNABLE_TO_ERASE = 9,
    TIP_TEXT_COPYING = 15,
    TIP_TEXT_ERASING = 16,
    TIP_TEXT_NO_CONTROLLER = 30,                    /* A controller is not properly connected. */
    TIP_TEXT_RECONNECT = 31,                        /* Re-connect it and return the POWER to ON. */
    TIP_TEXT_REVERSE_TOP_TIMES = 32,                /* REVERSE - TOP TIMES */
    TIP_TEXT_WARM_UP_FIRST = 33                     /* the tips of the warm-up are 33 to 54 */
};

enum SettingText {
    SETTING_TEXT_HANDLING = 9,
    SETTING_TEXT_GRIP = 10,
    SETTING_TEXT_ENGINE = 11,
    SETTING_TEXT_ENTER = 12,                        /* (A) ENTER */
    SETTING_TEXT_GO_BACK = 13                       /* (B) GO BACK */
};

/* What the ring of letters does while initials are entered (gNameEntryWheelState). */
enum NameEntryWheelState {
    WHEEL_RISING,
    WHEEL_IDLE,
    WHEEL_TURNING_LEFT,
    WHEEL_TURNING_RIGHT,
    WHEEL_LETTER_JUMPS,
    WHEEL_DONE,
    WHEEL_PAUSE,
    WHEEL_SINKING,
    WHEEL_AUTO_LEFT,                                /* turns by itself to END after the third letter */
    WHEEL_AUTO_RIGHT,
    WHEEL_AUTO_NEXT
};

/* The steps of the SAVE AND LOAD screen (its gStateStep). */
enum SaveLoadStep {
    SAVE_LOAD_ACTION,
    SAVE_LOAD_COPY_TARGET,
    SAVE_LOAD_ERASE_TARGET,
    SAVE_LOAD_DATA,
    SAVE_LOAD_RIDER,
    SAVE_LOAD_CONFIRM_ERASE,
    SAVE_LOAD_CONFIRM_RECORDS,
    SAVE_LOAD_CONFIRM_CRAFT,
    SAVE_LOAD_PLAYER,
    SAVE_LOAD_ERASING,
    SAVE_LOAD_COPYING_RECORDS,
    SAVE_LOAD_COPYING_CRAFT
};

/* The steps of one player on the watercraft select screen (gCraftSelectStep). */
enum CraftSelectStep {
    CRAFT_SELECT_CRAFT,
    CRAFT_SELECT_SETUP,                             /* NORMAL or CUSTOM */
    CRAFT_SELECT_HANDLING,
    CRAFT_SELECT_ENGINE,
    CRAFT_SELECT_GRIP,
    CRAFT_SELECT_PRESS_START,
    CRAFT_SELECT_READY
};

#endif
