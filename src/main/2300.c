#include "common.h"
#include "threads.h"

extern OSMesgQueue gAudioRetraceQueue;
extern OSMesgQueue gSchedulerQueue;
extern OSTask *gPendingAudioTask;

/* .bss, 0x801542D0-0x801542DF */
OSMesg gAudioRetraceMesg;


/* the part of the audio code that runs once a frame in the game thread */
void Sys_UpdateAudio(void) {
    Audio_Update();
}

/* The audio thread. At each retrace it sends the task it built at the last one and builds the next, so that a
   task is ready in time. */
void Sys_AudioThread(void *arg) {
    static OSTask *sNextAudioTask = NULL;

    SndLoad_Setup();
    while (TRUE) {
        osRecvMesg(&gAudioRetraceQueue, &gAudioRetraceMesg, OS_MESG_BLOCK);
        if (sNextAudioTask != NULL) {
            gPendingAudioTask = sNextAudioTask;
            osSendMesg(&gSchedulerQueue, (OSMesg) MSG_START_AUDIO_TASK, OS_MESG_NOBLOCK);
        }
        sNextAudioTask = SndTask_BuildNext();
    }
}
