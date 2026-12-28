#ifndef THREADS_H
#define THREADS_H

/* The messages between the threads (main/1050, 1C70, 2300). Only the scheduler looks at the number of a
   message; the other queues carry one kind each. */
typedef enum ThreadMessage {
    /* 0x0B */ MSG_CONTROLLER_READ = 0xB,           /* the serial interface is done */
    /* 0x15 */ MSG_START_GFX_TASK = 0x15,
    /* 0x16 */ MSG_START_AUDIO_TASK,
    /* 0x17 */ MSG_TASK_DONE,                       /* the signal processor stopped */
    /* 0x18 */ MSG_PICTURE_DONE,                    /* the display processor stopped */
    /* 0x19 */ MSG_RETRACE,
    /* 0x1F */ MSG_AUDIO_RETRACE = 0x1F,            /* one for each retrace */
    /* 0x29 */ MSG_FRAME = 0x29,                    /* one for each frame of the game */
    /* 0x33 */ MSG_GFX_DONE = 0x33
} ThreadMessage;

/* Values of gRunningTask: what the signal processor does. */
typedef enum RunningTask {
    /* 0 */ TASK_NONE,
    /* 1 */ TASK_YIELDING,                          /* a graphics task that was asked to make room */
    /* 2 */ TASK_AUDIO,
    /* 3 */ TASK_GFX
} RunningTask;

#endif
