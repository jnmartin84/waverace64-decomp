#ifndef RACE_H
#define RACE_H

/* values of RaceRider.retired */
typedef enum Retired {
    /* 0 */ NOT_RETIRED,
    /* 1 */ RETIRED_OUT,                /* too many misses, too long out of the course, or given up */
    /* 2 */ RETIRED_TIME_UP             /* 9'59"999 have passed, or no time is left in stunt mode */
} Retired;

/* values of RaceRider.buoyResult, for one frame */
typedef enum BuoyResult {
    /* 0 */ BUOY_NONE,
    /* 1 */ BUOY_PASSED,                /* on the correct side */
    /* 2 */ BUOY_MISSED
} BuoyResult;

/* values of RaceRider.splitDiffKind */
typedef enum SplitDiffKind {
    /*  0 */ SPLIT_DIFF_NONE,
    /*  1 */ SPLIT_DIFF_BEHIND,         /* later than the other time, drawn with a plus sign */
    /*  2 */ SPLIT_DIFF_AHEAD,          /* earlier, drawn with a minus sign */
    /* 10 */ SPLIT_DIFF_PENDING = 10    /* Race_Update looks for the rival to compare with */
} SplitDiffKind;

#endif
