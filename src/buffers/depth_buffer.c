#include "common.h"

/* 0x802A0000-0x802C57FF, up to the place of the small overlays. While a state loads, the compressed files are read
   to here (Asset_LoadPieces, main/4F850). The code gives the address as a number, but for one place in main/1050. */
u16 gDepthBuffer[240][320];
