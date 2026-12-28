#ifndef AUDIO_IDS_H
#define AUDIO_IDS_H

/* Numbers the game passes to its sound interface (main/79B70), and states of the audio driver
   below it. */

/* Audio_SetScene, Audio_FadeOutScene, gAudioScene */
typedef enum AudioScene {
    /* 0x00 */ AUDIO_SCENE_TITLE,
    /* 0x01 */ AUDIO_SCENE_MODE_SELECT,             /* argument: an AudioGameMode */
    /* 0x02 */ AUDIO_SCENE_DEMO,
    /* 0x03 */ AUDIO_SCENE_RESULT,
    /* 0x04 */ AUDIO_SCENE_RETIRE,
    /* 0x05 */ AUDIO_SCENE_GAME_OVER,
    /* 0x06 */ AUDIO_SCENE_GOAL,
    /* 0x07 */ AUDIO_SCENE_RACE,                    /* argument: the course */
    /* 0x08 */ AUDIO_SCENE_RELOAD_SFX,              /* only loads the sound effects again */
    /* 0x09 */ AUDIO_SCENE_OPTIONS,
    /* 0x0A */ AUDIO_SCENE_COURSE_SELECT,
    /* 0x0B */ AUDIO_SCENE_ENDING,
    /* 0x0C */ AUDIO_SCENE_AFTER_GAME_OVER,
    /* 0xFF */ AUDIO_SCENE_SILENCE = 0xFF           /* stops everything */
} AudioScene;

/* gAudioGameMode; the driver's messages name them */
typedef enum AudioGameMode {
    /* 0 */ AUDIO_MODE_TOUR,                        /* the championship */
    /* 1 */ AUDIO_MODE_VS,
    /* 2 */ AUDIO_MODE_TIME_ATTACK,
    /* 3 */ AUDIO_MODE_SCORE_ATTACK                 /* the stunt mode */
} AudioGameMode;

/* Audio_PlayEvent. The names say where the game sends each one; numbers that are missing were not
   identified. */
typedef enum AudioEvent {
    /* 0x01 */ AUDIO_EVENT_POWER_LOST = 0x01,
    /* 0x0A */ AUDIO_EVENT_OFF_COURSE = 0x0A,       /* argument: the count, 0x80 when too far away */
    /* 0x10 */ AUDIO_EVENT_CURSOR_MOVED = 0x10,
    /* 0x11 */ AUDIO_EVENT_CONFIRM = 0x11,
    /* 0x12 */ AUDIO_EVENT_LETTER_ERASED = 0x12,
    /* 0x16 */ AUDIO_EVENT_CANCEL = 0x16,
    /* 0x1A */ AUDIO_EVENT_LETTER_ENTERED = 0x1A,
    /* 0x1D */ AUDIO_EVENT_ZOOM_OUT = 0x1D,
    /* 0x1E */ AUDIO_EVENT_ZOOM_IN = 0x1E,
    /* 0x20 */ AUDIO_EVENT_PAUSE = 0x20,
    /* 0x21 */ AUDIO_EVENT_LAP_DONE = 0x21,         /* argument: 1 fastest lap, 2 ahead of the best time, 0x80 last lap */
    /* 0x22 */ AUDIO_EVENT_COUNTDOWN = 0x22,        /* argument: the number that is called */
    /* 0x23 */ AUDIO_EVENT_GO = 0x23,
    /* 0x25 */ AUDIO_EVENT_RING = 0x25,
    /* 0x26 */ AUDIO_EVENT_BUOY_PASSED_0 = 0x26,    /* the last digit is the buoy's type; argument 0x80: player 2 */
    /* 0x27 */ AUDIO_EVENT_BUOY_PASSED_1 = 0x27,
    /* 0x28 */ AUDIO_EVENT_BUOY_MISSED_1 = 0x28,    /* argument: misses left, plus 0x80 for player 2 */
    /* 0x29 */ AUDIO_EVENT_BUOY_MISSED_0 = 0x29,
    /* 0x2A */ AUDIO_EVENT_PANELS_MOVE = 0x2A,
    /* 0x2D */ AUDIO_EVENT_MODE_MENU_OPENS = 0x2D,
    /* 0x2E */ AUDIO_EVENT_LETTERS_LEFT = 0x2E,
    /* 0x2F */ AUDIO_EVENT_LETTERS_RIGHT = 0x2F,
    /* 0x30 */ AUDIO_EVENT_NAME_FINISHED = 0x30,
    /* 0x31 */ AUDIO_EVENT_PANEL_SLIDES = 0x31,
    /* 0x33 */ AUDIO_EVENT_STUNT_GATE = 0x33,
    /* 0x34 */ AUDIO_EVENT_DEMO_COURSE_1 = 0x34,
    /* 0x35 */ AUDIO_EVENT_WRONG_WAY = 0x35,
    /* 0x36 */ AUDIO_EVENT_MAX_POWER = 0x36,
    /* 0x37 */ AUDIO_EVENT_FINAL_CONFIRM = 0x37,
    /* 0x39 */ AUDIO_EVENT_FASTEST_LAP = 0x39
} AudioEvent;

/* Audio_SetSoundMode, gSoundMode */
typedef enum SoundMode {
    /* 0 */ SOUND_MODE_STEREO,
    /* 1 */ SOUND_MODE_HEADPHONES,
    /* 3 */ SOUND_MODE_MONO = 3
} SoundMode;

/* what the game uses the four sequence players for */
typedef enum SeqPlayerId {
    /* 0 */ SEQ_PLAYER_SFX,                         /* sound effects and voices */
    /* 1 */ SEQ_PLAYER_JINGLE,
    /* 2 */ SEQ_PLAYER_MUSIC,
    /* 3 */ SEQ_PLAYER_FANFARE
} SeqPlayerId;

/* The first byte of a command to the audio thread (main/7F440). The others are the player, the channel (or
   the sequence) and the script variable. */
typedef enum AudioCmdOp {
    /* 0x01 */ AUDIO_CMD_CHANNEL_VOLUME_SCALE = 0x01,
    /* 0x02 */ AUDIO_CMD_CHANNEL_VOLUME = 0x02,
    /* 0x03 */ AUDIO_CMD_CHANNEL_PAN = 0x03,
    /* 0x04 */ AUDIO_CMD_CHANNEL_FREQ_SCALE = 0x04,
    /* 0x05 */ AUDIO_CMD_CHANNEL_REVERB = 0x05,
    /* 0x06 */ AUDIO_CMD_CHANNEL_SCRIPT_IO = 0x06,
    /* 0x08 */ AUDIO_CMD_CHANNEL_MUTE = 0x08,
    /* 0x41 */ AUDIO_CMD_PLAYER_VOLUME_SCALE = 0x41,
    /* 0x46 */ AUDIO_CMD_PLAYER_VARIATION = 0x46,
    /* 0x47 */ AUDIO_CMD_PLAYER_TEMPO = 0x47,
    /* 0x48 */ AUDIO_CMD_PLAYER_TRANSPOSITION = 0x48,
    /* 0x81 */ AUDIO_CMD_PRELOAD_SEQUENCE = 0x81,
    /* 0x82 */ AUDIO_CMD_START_SEQUENCE = 0x82,
    /* 0x83 */ AUDIO_CMD_STOP_SEQUENCE = 0x83,
    /* 0x88 */ AUDIO_CMD_START_SEQUENCE_2 = 0x88,   /* handled like 0x82; the game never sends it */
    /* 0xF0 */ AUDIO_CMD_SOUND_MODE = 0xF0,
    /* 0xF1 */ AUDIO_CMD_MUTE_ALL = 0xF1,
    /* 0xF2 */ AUDIO_CMD_UNMUTE_ALL = 0xF2
} AudioCmdOp;

/* gBankLoadStatus and gSeqLoadStatus */
typedef enum AudioLoadStatus {
    /* 0 */ LOAD_STATUS_NOT_LOADED,
    /* 1 */ LOAD_STATUS_LOADING,
    /* 2 */ LOAD_STATUS_IN_USE,
    /* 3 */ LOAD_STATUS_STOPPED,                    /* still in memory, may be pushed out */
    /* 4 */ LOAD_STATUS_STOPPING                    /* a bank whose notes may still fade out */
} AudioLoadStatus;

/* where SndMem_TakeForCache and SndMem_FindCached look */
typedef enum AudioCacheMode {
    /* 0 */ CACHE_TEMPORARY,
    /* 1 */ CACHE_PERSISTENT,
    /* 2 */ CACHE_EITHER                            /* persistent first */
} AudioCacheMode;

/* the state of a note's envelope */
typedef enum AdsrPhase {
    /* 0 */ ENVELOPE_OFF,
    /* 1 */ ENVELOPE_BEGIN,
    /* 2 */ ENVELOPE_ENTER,
    /* 3 */ ENVELOPE_NEXT_POINT,
    /* 4 */ ENVELOPE_RAMP,
    /* 5 */ ENVELOPE_STAY,
    /* 6 */ ENVELOPE_FALL,
    /* 7 */ ENVELOPE_LET_GO,
    /* 8 */ ENVELOPE_KEEP
} AdsrPhase;

#endif
