#include "common.h"

/* 0x80045800-0x800467FF, right below the main image: what a graphics task needs besides its output buffer
   (Gfx_FillTask, main/1050). */
u64 gGfxYieldBuffer[0xC00 / sizeof(u64)];           /* the state of a task that made room for an audio task */
u64 gGfxDramStack[0x400 / sizeof(u64)];             /* the matrix stack of the microcode */
