#include "common.h"
#include "threads.h"

/* func_800478F0 and func_80047A90 in the ROM listing are the dead epilogues of the endless loops
   here, padded to 32 bytes. */

s32 gRunningTask = 0;                               /* enum RunningTask */
s32 gTaskRunning = 0;
s32 gGfxTaskYielded = 0;                            /* interrupted by audio, goes on after it */
s32 gGfxTaskWaiting = 0;                            /* sent while audio was running */
s32 gRetraceCount = 1;                              /* the retraces since the start */
s32 gLastFrameRetrace = 0;                          /* gRetraceCount at the start of the last frame */
s32 gFrameRetraces = 1;                             /* retraces a frame takes at least */
s32 gNextFrameRetraces = 1;                         /* the same, from the next frame on */
/* all three are 1; nothing sets them */
s8 gStartScheduler = 1;
s8 gStartGameThread = 1;
s8 gStartAudioThread = 1;

/* OSIoMesg as libultra 2.0D has it. The header at hand is of a later version, with one more member. */
typedef struct OSIoMesg_20D {
    /* 0x00 */ OSIoMesgHdr hdr;
    /* 0x08 */ void *dramAddr;
    /* 0x0C */ u32 devAddr;
    /* 0x10 */ u32 size;
} OSIoMesg_20D;                                     /* size = 0x14 */

/* .bss, 0x801519E0-0x801542CF. The first five are the stacks. A stack grows down from its end, which is
   the start of the next variable, and the code names it so. */
u64 gBootStack[0x40];                               /* used by the entry stub (0x80046800) */
u64 gIdleThreadStack[0x40];                               /* of the thread gIdleThread */
u64 gSchedulerThreadStack[0x80];                               /* of gSchedulerThread */
u64 gGameThreadStack[0x200];                              /* of gGameThread */
u64 gAudioThreadStack[0x100];                              /* of gAudioThread */
OSThread gIdleThread;
OSThread gSchedulerThread;
OSThread gAudioThread;
OSThread gGameThread;
OSMesgQueue gPiManagerQueue;
OSMesgQueue gCartReadQueue;
OSMesgQueue gControllerQueue;
OSMesgQueue gAudioRetraceQueue;
OSMesgQueue gFrameQueue;
OSMesgQueue gGfxDoneQueue;
OSMesgQueue gSchedulerQueue;
OSMesg gPiManagerQueueBuf[0x40];
OSMesg gCartReadQueueBuf;
OSMesg gControllerQueueBuf;
OSMesg gAudioRetraceQueueBuf;
OSMesg gFrameQueueBuf;
OSMesg gGfxDoneQueueBuf;
OSMesg gSchedulerQueueBuf[0x10];
OSIoMesg_20D gCartReadIoMesg;                            /* used by main/4F850 and main/52990 only */
OSTask *gPendingGfxTask;
OSTask *gPendingAudioTask;
void *gFrameBuffers[4];                                /* the frame buffers */
extern u8 gFrameBuffer0[];
extern u8 gFrameBuffer1[];
extern u8 gFrameBuffer2[];


/* ask the running graphics task to make room for an audio task */
void Sys_YieldTask(void) {
    osSpTaskYield();
    gRunningTask = TASK_YIELDING;
    gTaskRunning = 1;
}

/* give the signal processor the audio task that waits */
void Sys_StartAudioTask(void) {
    osSpTaskLoad(gPendingAudioTask);
    osSpTaskStartGo(gPendingAudioTask);
    gRunningTask = TASK_AUDIO;
    gTaskRunning = 1;
}

/* give the signal processor the graphics task that waits; the counters of the display processor start again */
void Sys_StartGfxTask(void) {
    osDpSetStatus(DPC_CLR_TMEM_CTR | DPC_CLR_PIPE_CTR | DPC_CLR_CMD_CTR | DPC_CLR_CLOCK_CTR);
    osSpTaskLoad(gPendingGfxTask);
    osSpTaskStartGo(gPendingGfxTask);
    gRunningTask = TASK_GFX;
    gTaskRunning = 1;
}

/* The scheduler. It makes the queues, starts the audio thread and the game thread, and then shares the
   signal processor between their tasks: an audio task interrupts a graphics task, which goes on after it.
   Each retrace wakes the audio thread. The game thread wakes once in gFrameRetraces retraces, which holds
   the game at a steady rate. */
void Sys_SchedulerThread(void *arg) {
    OSMesg mesg;

    osCreateMesgQueue(&gCartReadQueue, &gCartReadQueueBuf, 1);
    osCreateMesgQueue(&gControllerQueue, &gControllerQueueBuf, 1);
    osCreateMesgQueue(&gAudioRetraceQueue, &gAudioRetraceQueueBuf, 1);
    osCreateMesgQueue(&gFrameQueue, &gFrameQueueBuf, 1);
    osCreateMesgQueue(&gGfxDoneQueue, &gGfxDoneQueueBuf, 1);
    osCreateMesgQueue(&gSchedulerQueue, gSchedulerQueueBuf, 0x10);
    osSetEventMesg(OS_EVENT_SI, &gControllerQueue, (OSMesg) MSG_CONTROLLER_READ);
    osSetEventMesg(OS_EVENT_SP, &gSchedulerQueue, (OSMesg) MSG_TASK_DONE);
    osSetEventMesg(OS_EVENT_DP, &gSchedulerQueue, (OSMesg) MSG_PICTURE_DONE);
    osViSetEvent(&gSchedulerQueue, (OSMesg) MSG_RETRACE, 1);
    func_800980C8();
    osCreateThread(&gAudioThread, 4, Sys_AudioThread, NULL, &gIdleThread, 0x14);
    if (gStartAudioThread != 0) {
        osStartThread(&gAudioThread);
    }
    osCreateThread(&gGameThread, 5, Sys_GameThread, NULL, gAudioThreadStack, 0xA);
    if (gStartGameThread != 0) {
        osStartThread(&gGameThread);
    }
    while (TRUE) {
        osRecvMesg(&gSchedulerQueue, &mesg, OS_MESG_BLOCK);
        if ((s32) mesg == MSG_RETRACE) {
            osSendMesg(&gAudioRetraceQueue, (OSMesg) MSG_AUDIO_RETRACE, OS_MESG_NOBLOCK);
            gRetraceCount++;
            if ((gRetraceCount - gLastFrameRetrace) >= gFrameRetraces) {
                gLastFrameRetrace = gRetraceCount;
                gFrameRetraces = gNextFrameRetraces;
                osSendMesg(&gFrameQueue, (OSMesg) MSG_FRAME, OS_MESG_NOBLOCK);
            }
        } else if ((s32) mesg == MSG_TASK_DONE) {
            switch (gRunningTask) {
            case TASK_YIELDING:
                if (osSpTaskYielded(gPendingGfxTask) != 0) {
                    gGfxTaskYielded = 1;
                }
                Sys_StartAudioTask();
                break;
            case TASK_AUDIO:
                if (gGfxTaskYielded != 0) {
                    gGfxTaskYielded = 0;
                    Sys_StartGfxTask();
                } else if (gGfxTaskWaiting != 0) {
                    gGfxTaskWaiting = 0;
                    Sys_StartGfxTask();
                } else {
                    gRunningTask = TASK_NONE;
                    gTaskRunning = 0;
                }
                break;
            case TASK_GFX:
                gRunningTask = TASK_NONE;
                gTaskRunning = 0;
                break;
            }
        } else if ((s32) mesg == MSG_START_AUDIO_TASK) {
            osWritebackDCacheAll();
            if (gTaskRunning != 0) {
                if (gRunningTask != TASK_YIELDING) {
                    Sys_YieldTask();
                }
            } else {
                Sys_StartAudioTask();
            }
        } else if ((s32) mesg == MSG_START_GFX_TASK) {
            osWritebackDCacheAll();
            if (gTaskRunning != 0) {
                gGfxTaskWaiting = 1;
            } else {
                Sys_StartGfxTask();
            }
        } else if ((s32) mesg == MSG_PICTURE_DONE) {
            osSendMesg(&gGfxDoneQueue, (OSMesg) MSG_GFX_DONE, OS_MESG_NOBLOCK);
        }
    }
}

/* The first thread. It sets up the picture, shows the boot picture, starts the cartridge manager and the
   scheduler, and then drops to the lowest priority and does nothing. */
void Sys_IdleThread(void *arg) {
    gFrameBuffers[0] = gFrameBuffer0;
    gFrameBuffers[1] = gFrameBuffer1;
    gFrameBuffers[2] = gFrameBuffer2;
    osCreateViManager(0xFE);
    if (osTvType == OS_TV_NTSC) {
        osViSetMode(&osViModeTable[OS_VI_NTSC_LAN1]);
    } else {
        osViSetMode(&osViModeTable[OS_VI_PAL_LAN1]);
    }
    osViBlack(1);
    osViSwapBuffer(gFrameBuffers[1]);
    while (osViGetCurrentFramebuffer() != gFrameBuffers[1]) {
    }
    Gfx_DrawBootPicture(gFrameBuffers[0]);
    osViSwapBuffer(gFrameBuffers[0]);
    while (osViGetCurrentFramebuffer() != gFrameBuffers[0]) {
    }
    osViBlack(0);
    osViSetSpecialFeatures(0x66);
    osCreatePiManager(0x96, &gPiManagerQueue, gPiManagerQueueBuf, 0x40);
    osCreateThread(&gSchedulerThread, 3, Sys_SchedulerThread, NULL, gGameThreadStack, 0x64);
    if (gStartScheduler != 0) {
        osStartThread(&gSchedulerThread);
    }
    osSetThreadPri(NULL, 0);
    while (TRUE) {
    }
}

/* the entry point of the C code: starts the first thread */
void Sys_Boot(void) {
    osInitialize();
    osCreateThread(&gIdleThread, 1, Sys_IdleThread, NULL, gSchedulerThreadStack, 0x64);
    osStartThread(&gIdleThread);
}
