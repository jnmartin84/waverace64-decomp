#ifndef FADE_H
#define FADE_H

/* FadeTransition.type, the first argument of FadeTransition_Set. "Out" hides the picture, "in" shows it. */
typedef enum FadeType {
    /* 0 */ FADE_NONE,
    /* 1 */ FADE_OUT_TO_BLACK,
    /* 2 */ FADE_IN_FROM_BLACK,
    /* 3 */ FADE_OUT_TO_WHITE,
    /* 4 */ FADE_WIPE_AWAY,          /* the picture that covers the screen moves off to the right */
    /* 5 */ FADE_WIPE_OVER,          /* the picture moves in from the left until it covers the screen */
    /* 6 */ FADE_WIPE_AWAY_EARLY,    /* as FADE_WIPE_AWAY, but for draw pass 0, in which nothing is drawn */
    /* 7 */ FADE_IN_FROM_WHITE
} FadeType;

/* FadeTransition.phase */
typedef enum FadePhase {
    /* 0 */ FADE_PHASE_DELAY,
    /* 1 */ FADE_PHASE_MOVE,
    /* 2 */ FADE_PHASE_HOLD
} FadePhase;

#endif
