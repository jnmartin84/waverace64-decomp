/* Segment addresses that are not one piece of one asset file. The names of the asset pieces are in assets/c/symbols.ld,
   which tools/assetgen.py writes from assetdefs. */

/* Places in segment 8 that hold one of several files. The tables gCourseSkyWater and gCourseSkyWater2P (main/4F850)
   say which. The sky colors are loaded twice, one behind the other. */
loaded_sky_colors = sky_colors_0;
loaded_sky_colors_2 = sky_colors_0 + 0x200;
loaded_waves = waves_0;
loaded_floor = floor_0;
loaded_splash = splash_0;
loaded_clouds = clouds_0;

/* Segment 1 is loaded in two parts. The second part starts with a list of its own. */
segment1_rest = segment1_dl_8290;
segment1_rest_ROM_START = segment1_ROM_START + (segment1_rest - segment1_dl_0000);

/* The four parts of audio_banks */
audio_samples_ROM_START = audio_banks_ROM_START + 0x1D700;
audio_sequences_ROM_START = audio_banks_ROM_START + 0x3A3380;
audio_sequence_banks_ROM_START = audio_banks_ROM_START + 0x3B9640;

/* Variables as the display lists see them, through segments 2, 3, 5, 6 and 7. Gfx_BeginFrame (main/1050) and the
   functions that set segments 5 and 6 say which variable a segment starts with. */
gSegment2Seg = 0x02000000;
gIdentityMtxSeg = gSegment2Seg + (gIdentityMtx - gSegment2);

gGfxPoolSeg = 0x03000000;
gGfxPoolSegProjectionMtx = gGfxPoolSeg + 0xE008;
gGfxPoolSegViewMtx = gGfxPoolSeg + 0xE088;

gScratchPoolSeg = 0x05000000;
gScratchPoolSeg_4040 = gScratchPoolSeg + 0x4040;

gEnvFrameSeg = 0x06000000;
gEnvFrameSegSkyRing = gEnvFrameSeg + 0xE0;
gEnvFrameSegSkyRing2 = gEnvFrameSeg + 0x150;
gEnvFrameSegSunVtx = gEnvFrameSeg + 0x310;
gEnvFrameSegFlareVtx = gEnvFrameSeg + 0x350;

gMenuPoolSeg = 0x07000000;
gMenuPoolSeg_A40 = gMenuPoolSeg + 0xA40;
gMenuPoolSeg_A80 = gMenuPoolSeg + 0xA80;
gMenuPoolSeg_AC0 = gMenuPoolSeg + 0xAC0;
gMenuPoolSeg_B00 = gMenuPoolSeg + 0xB00;
gMenuPoolSeg_B40 = gMenuPoolSeg + 0xB40;
gMenuPoolSeg_1280 = gMenuPoolSeg + 0x1280;
gMenuPoolSeg_1300 = gMenuPoolSeg + 0x1300;
gMenuPoolSeg_1340 = gMenuPoolSeg + 0x1340;
gMenuPoolSeg_1380 = gMenuPoolSeg + 0x1380;

/* Written to a variable that nothing reads (Asset_LoadForState, main/4F850, for the title). What it counts is not
   known. */
D_23930 = 0x23930;
