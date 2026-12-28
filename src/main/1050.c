#include "common.h"
#include "gamestate.h"
#include "threads.h"

extern OSMesgQueue gControllerQueue;
extern OSMesgQueue gFrameQueue;
extern OSMesgQueue gGfxDoneQueue;
extern OSMesgQueue gSchedulerQueue;
extern OSTask *gPendingGfxTask;
extern void *gFrameBuffers[4];

extern u8 D_800D22B0[];
extern u8 D_800D2380[];
extern u8 D_800D37B0[];
extern u8 D_800EE310[];
extern u8 gGfxYieldBuffer[];
extern u8 gGfxDramStack[];

s32 D_800D45D0[2] = { 0, 0 };                       /* not used */
/* two pictures of 640 by 480 for the Controller Pak screen */
s32 gHighResBufferIndex = 0;
void *gHighResFrameBuffers[2] = { (void *) 0x802D4000, (void *) 0x8036A000 };
u32 gSegment13Addr = 0x802D6800;                    /* model of the course */
u32 gSegment14Addr = 0;                             /* second part of the model, right after the first */
u32 gCourseDataAddr = 0x80306800;                   /* data of the course that is not compressed */
u32 gSegment8Addr = 0x80316800;                     /* everything else a state loads; gSegment8Bases */
extern s32 gFrameBufferMode;
extern s32 gGameState;
extern s32 gPlayers;

/* .bss, 0x800EEDD0-0x801519DF */
u8 gTaskOutputBuffer[0x30010];                      /* the graphics processor's output, from the next multiple of 16 */
u8 gSegment2[0xA40];                                /* start of segment 2: display lists of main/C6C0 */
Mtx gIdentityMtx;                                   /* segment 2 + 0xA40 */
Mtx gScreenGridOrthoMtx;                                     /* this and the next: used by main/5480 only */
Mtx gScreenGridMtx;
s32 gFrameIndex;                                    /* which of the two frames is being built */
Gfx gGfxPools[2][0x31FD];                           /* the two frames of 0x18FE8 bytes; the other files have structs for them */
Gfx *gGfxPool;                                      /* the frame that is being built, segment 3 */
OSTask gGfxTasks[2];
OSTask *gGfxTask;                                   /* the task of this frame */
Gfx *gDisplayListHead;                              /* the next free command */
/* what the three buffers of gFrameBuffers do in this frame */
s32 gDrawBufferIndex;
s32 gShownBufferIndex;
s32 gSpareBufferIndex;
OSMesg gCartReadMesg;                               /* used by main/4F850 and main/52990 only */
OSMesg gFrameMesg;
OSMesg gGfxDoneMesg;
s32 gFrameCounter;                                  /* frames since the start */
/* physical addresses of the parts of memory; the ones without a name are only stored */
u32 D_80151964;
u32 D_80151968;
u32 gResidentOverlayPhys;
u32 D_80151970;
u32 D_80151974;
u32 D_80151978;
u32 D_8015197C;
u32 D_80151980;
u32 gSegment1Phys;
u32 D_80151988;
u32 gSegment1RestPhys;                              /* the part from cartridge address 0xFE320 on */
u32 D_80151990;
u32 D_80151994;
u32 D_80151998;
u32 D_8015199C;
u32 D_801519A0;
u32 D_801519A4;
u32 D_801519A8;
u32 gFrameBuffersPhys;
u32 D_801519B0;
u32 D_801519B4;
u32 D_801519B8;
u32 D_801519BC;
u32 D_801519C0;
u32 D_801519C4;
u32 D_801519C8;
u32 D_801519CC;
u32 D_801519D0;
u32 gFreeMemory;                                    /* bytes between segment 1 and 0x8029A200 */
extern void *gMenuPool;
extern s32 gPreviousGameState;
extern s32 gStateChanged;
extern Gfx segment1_dl_0000[];
extern Gfx segment1_dl_0098[];
extern u8 segment1_rest[];
extern u8 segment1_dl_82F0[];
extern u8 segment1_END[];
extern u8 gAudioHeap[];
extern u8 D_80045650[];
extern u8 ovl_A95D0_BSS_END[];
extern u8 ovl_A95D0_VRAM[];
extern u8 gDepthBuffer[];
extern u8 gFrameBuffer0[];
extern u8 gMemoryEnd[];
extern u8 segment1_ROM_START[];
extern u8 segment1_rest_ROM_START[];
extern u8 segment1_ROM_END[];

void func_802C5800(void);

#define ALIGN16(x) (((u32) (x) + 0xF) & ~0xF)

/* the finished buffer goes on the screen, the spare one is drawn next, the old picture becomes spare */
void Gfx_RotateFrameBuffers(void) {
    s32 shown;

    shown = gShownBufferIndex;
    gShownBufferIndex = gDrawBufferIndex;
    gDrawBufferIndex = gSpareBufferIndex;
    gSpareBufferIndex = shown;
    if (gFrameBufferMode == FRAMEBUFFER_HIGH_RES) {
        gHighResBufferIndex ^= 1;
    }
}

/* undo one Gfx_RotateFrameBuffers; no code calls it */
void Gfx_RotateFrameBuffersBack(void) {
    s32 spare;

    spare = gSpareBufferIndex;
    gSpareBufferIndex = gDrawBufferIndex;
    gDrawBufferIndex = gShownBufferIndex;
    gShownBufferIndex = spare;
}

/* start a display list: segment addresses, first settings for one or two players, and the buffer to draw in */
void Gfx_BeginFrame(void) {
    gSPSegment(gDisplayListHead++, 0, 0);
    gSPSegment(gDisplayListHead++, 1, gSegment1Phys);
    gSPSegment(gDisplayListHead++, 2, osVirtualToPhysical(gSegment2));
    gSPSegment(gDisplayListHead++, 3, osVirtualToPhysical(gGfxPool));
    gSPSegment(gDisplayListHead++, 7, osVirtualToPhysical(gMenuPool));
    gSPSegment(gDisplayListHead++, 8, gSegment8Addr);
    gSPSegment(gDisplayListHead++, 13, gSegment13Addr);
    gSPSegment(gDisplayListHead++, 14, gSegment14Addr);
    if (gPlayers == 2) {
        gSPDisplayList(gDisplayListHead++, segment1_dl_0098);
    } else {
        gSPDisplayList(gDisplayListHead++, segment1_dl_0000);
    }
    switch (gFrameBufferMode) {
    case FRAMEBUFFER_NORMAL:
        gDPPipeSync(gDisplayListHead++);
        gDPSetColorImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, OS_K0_TO_PHYSICAL(gFrameBuffers[gDrawBufferIndex]));
        break;
    case FRAMEBUFFER_EXTRA:
    case FRAMEBUFFER_EXTRA_COPY:
        gSPSegment(gDisplayListHead++, 4, OS_K0_TO_PHYSICAL(gFrameBuffers[3]));
        gDPPipeSync(gDisplayListHead++);
        gDPSetColorImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, OS_K0_TO_PHYSICAL(gFrameBuffers[3]));
        break;
    case FRAMEBUFFER_HIGH_RES:
        gDPPipeSync(gDisplayListHead++);
        gDPSetColorImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 640, OS_K0_TO_PHYSICAL(gHighResFrameBuffers[gHighResBufferIndex]));
        break;
    }
}

/* end the display list; the full sync makes the display processor report when it is done */
void Gfx_EndFrame(void) {
    gDPFullSync(gDisplayListHead++);
    gSPEndDisplayList(gDisplayListHead++);
}

/* describe the display list from gGfxPool to gDisplayListHead as a task for the signal processor */
void Gfx_FillTask(OSTask *task) {
    task->t.type = M_GFXTASK;
    task->t.flags = 0;
    task->t.ucode_boot = (u64 *) D_800D22B0;
    task->t.ucode_boot_size = D_800D2380 - D_800D22B0;
    task->t.ucode = (u64 *) (D_800D37B0 - 0x1430); /* D_800D2380 through a second symbol */
    task->t.ucode_size = 0x1000;
    task->t.ucode_data = (u64 *) D_800EE310;
    task->t.ucode_data_size = 0x800;
    task->t.dram_stack = (u64 *) gGfxDramStack;
    task->t.dram_stack_size = 0x400;
    task->t.output_buff = (u64 *) ALIGN16(gTaskOutputBuffer);
    task->t.output_buff_size = (u64 *) (ALIGN16(gTaskOutputBuffer) + 0x6000);
    task->t.data_ptr = (u64 *) gGfxPool;
    task->t.data_size = (gDisplayListHead - gGfxPool) * sizeof(Gfx);
    task->t.yield_data_ptr = (u64 *) gGfxYieldBuffer;
    task->t.yield_data_size = 0xC00;
}

/* hand a graphics task to the scheduler */
void Gfx_SendTask(OSTask *task) {
    gPendingGfxTask = task;
    osSendMesg(&gSchedulerQueue, (OSMesg) MSG_START_GFX_TASK, OS_MESG_NOBLOCK);
}

/* go to the other of the two frame pools and start its display list */
void Gfx_SwapPools(void) {
    gFrameIndex ^= 1;
    gGfxTask = &gGfxTasks[gFrameIndex];
    gDisplayListHead = gGfxPool = gGfxPools[gFrameIndex];
}

/* The game thread. It works out where the parts of memory lie, loads the resident overlay and segment 1,
   draws one empty frame and then runs the main loop: read the pads, wait for the frame message, audio
   commands, Game_Update, Game_Draw, wait until the last picture is done, load what a new state needs, send
   the task and show the finished buffer. */
void Sys_GameThread(void *arg) {
    u32 *dst;
    f32 identity[4][4];
    u32 *src;
    u32 segment1Size;
    u32 segment1RestSize;

    D_80151964 = osVirtualToPhysical(Gfx_RotateFrameBuffers);
    gResidentOverlayPhys = D_80151968 = osVirtualToPhysical(Camera_CmdLowerSubject);
    D_80151970 = gResidentOverlayPhys + (ovl_A95D0_BSS_END - ovl_A95D0_VRAM);
    D_80151974 = osVirtualToPhysical(gDepthBuffer);
    D_80151978 = osVirtualToPhysical(func_802C5800);
    D_8015197C = osVirtualToPhysical(gFrameBuffer0);
    D_80151980 = osVirtualToPhysical(gMemoryEnd);
    D_801519A4 = osVirtualToPhysical(gAudioHeap);
    D_801519A8 = osVirtualToPhysical(D_80045650);
    segment1Size = ALIGN16((u32) segment1_rest - (u32) segment1_dl_0000);
    gSegment1Phys = ALIGN16(D_80151970);
    gSegment1RestPhys = D_80151988 = segment1Size + gSegment1Phys;
    D_80151990 = ALIGN16((u32) segment1_END - (u32) (segment1_dl_82F0 - 0x60)) + gSegment1RestPhys;
    D_801519CC = osVirtualToPhysical((void *) 0x802C5800);
    D_801519D0 = D_801519CC + 0x11000;
    D_801519BC = osVirtualToPhysical((void *) 0x802D6800);
    D_801519C0 = D_801519BC + 0x40000;
    D_801519C4 = osVirtualToPhysical((void *) 0x802D6800) + 0x30000;
    D_801519C8 = D_801519C4 + 0x10000;
    D_801519B4 = osVirtualToPhysical((void *) 0x80316800);
    D_801519B8 = D_801519B4 + 0x79000;
    D_80151994 = osVirtualToPhysical(gSegment2);
    D_80151998 = osVirtualToPhysical(&gFrameIndex);
    D_8015199C = osVirtualToPhysical(gGfxPools);
    D_801519A0 = osVirtualToPhysical(&gGfxPool);
    gFrameBuffersPhys = D_8015197C;
    D_801519B0 = D_80151980;
    gFreeMemory = osVirtualToPhysical((void *) 0x8029A200) - D_80151970 - segment1Size - ALIGN16((u32) segment1_END - (u32) (segment1_dl_82F0 - 0x60));
    Asset_LoadResidentOverlay();
    Asset_ReadCart(segment1_ROM_START, gSegment1Phys, ALIGN16((u32) (segment1_ROM_END - 0x678E0) - (u32) segment1_ROM_START));
    segment1RestSize = ALIGN16((u32) segment1_ROM_END - (u32) segment1_rest_ROM_START);
    Asset_ReadCart(segment1_rest_ROM_START, gSegment1RestPhys, segment1RestSize);
    gFrameIndex = 0;
    gShownBufferIndex = 2;
    gDrawBufferIndex = 0;
    gSpareBufferIndex = 1;
    Math_InitSinTable();
    Mtx_FromVectors(&gIdentityMtx, identity, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Math_Srand(osGetTime());
    osSetTime(0);
    osViSwapBuffer(gFrameBuffers[gDrawBufferIndex]);
    Input_Init();
    Gfx_SwapPools();
    Gfx_RotateFrameBuffers();
    Gfx_BeginFrame();
    Gfx_EndFrame();
    Gfx_FillTask(gGfxTask);
    Gfx_SendTask(gGfxTask);
    Game_Init();
    for (gFrameCounter = 0;; gFrameCounter++) {
        osContStartReadData(&gControllerQueue);
        osRecvMesg(&gFrameQueue, &gFrameMesg, OS_MESG_BLOCK);
        Sys_UpdateAudio();
        Gfx_SwapPools();
        Game_Update();
        Gfx_RotateFrameBuffers();
        Gfx_BeginFrame();
        gDisplayListHead = Game_Draw(gDisplayListHead);
        Gfx_EndFrame();
        osRecvMesg(&gGfxDoneQueue, &gGfxDoneMesg, OS_MESG_BLOCK);
        while (osDpGetStatus() & (DPC_STATUS_CMD_BUSY | DPC_STATUS_PIPE_BUSY | DPC_STATUS_TMEM_BUSY | DPC_STATUS_DMA_BUSY)) {
        }
        /* the high resolution pictures lay over the second part of segment 1 */
        if ((gPreviousGameState == STATE_PAK_MANAGER_EXIT) && (gStateChanged != 0)) {
            Asset_ReadCart(segment1_rest_ROM_START, gSegment1RestPhys, segment1RestSize);
        }
        if (gStateChanged != 0) {
            Asset_LoadForState();
        }
        if (gStateChanged != 0) {
            Asset_LoadOverlay();
        }
        Asset_RunRequests();
        Gfx_FillTask(gGfxTask);
        if (gFrameBufferMode == FRAMEBUFFER_EXTRA_COPY) {
            src = (u32 *) ((u8 *) gFrameBuffers[gShownBufferIndex] + 0x257FC);
            dst = (u32 *) ((u8 *) gFrameBuffers[3] + 0x257FC);
            while (dst >= (u32 *) gFrameBuffers[3]) {
                *dst-- = *src--;
            }
        }
        Gfx_SendTask(gGfxTask);
        if (gFrameBufferMode == FRAMEBUFFER_HIGH_RES) {
            if ((gGameState == STATE_PAK_MANAGER) && (gStateChanged != 0)) {
                if (osTvType == OS_TV_NTSC) {
                    osViSetMode(&osViModeTable[OS_VI_NTSC_HPF1]);
                } else {
                    osViSetMode(&osViModeTable[OS_VI_PAL_HPF1]);
                }
                osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_ON);
            }
            osViSwapBuffer(gHighResFrameBuffers[gHighResBufferIndex]);
        } else {
            if ((gPreviousGameState == STATE_PAK_MANAGER_EXIT) && (gStateChanged != 0)) {
                if (osTvType == OS_TV_NTSC) {
                    osViSetMode(&osViModeTable[OS_VI_NTSC_LAN1]);
                } else {
                    osViSetMode(&osViModeTable[OS_VI_PAL_LAN1]);
                }
                osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_ON | OS_VI_DIVOT_OFF | OS_VI_DITHER_FILTER_ON);
            }
            osViSwapBuffer(gFrameBuffers[gShownBufferIndex]);
        }
    }
}
