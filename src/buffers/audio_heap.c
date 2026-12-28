#include "common.h"

/* 0x80001000-0x80037FFF, below the main image: the heap of the audio driver. gAudioHeapSize (main/A8470) has its
   size. main/71AF0 divides it into pools. */
u8 gAudioHeap[0x37000];
