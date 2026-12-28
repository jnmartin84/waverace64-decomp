#include "common.h"
#include "audio.h"

/* 0x80038100-0x800457FF, below the main image: the variables the files of the audio driver share. SndLoad_Setup
   (main/734B0) clears everything from gAudioGlobalsStart to gAudioGlobalsEnd. Nothing refers to the variables that
   have an address for a name; they keep the places of the others. */
u64 gAudioGlobalsStart;
s32 D_80038108[2];

/* main/6F5D0, the synthesis */
struct AudReverb gSndEchoes[4];
u8 D_80038530[0x10];
s16 gVolume;
s8 gUseReverb;
s8 gSndEchoCount;
struct AudNoteSub *gSndNoteViews;
f32 gSndLeftCurves[3][0x400];
f32 gSndRightCurves[3][0x400];
f32 *gSndLeftCurve;
f32 *gSndRightCurve;

/* main/71AF0, the pools of the heap */
struct AudPool gSndRoundArea;
struct AudPool gSndFixedArea;
struct AudPool gSndNoteArea;
struct AudPool D_8003E580[2];
struct AudPool gSndCacheArea;
struct AudPool gSndLastingArea;
struct AudPool gSndPassingArea;
struct AudMultiPool gSndSequenceCache;
struct AudMultiPool gSndBankCache;
struct AudMultiPool gSndSpareCache;
struct AudSplit4 gSndRoundSplit;
struct AudSplit2 gSndCacheSplit;
struct AudSplit4 gSndLastingSplit;
struct AudSplit4 gSndPassingSplit;
u8 gBankLoadStatus[0x40];
u8 gSeqLoadStatus[0x100];
volatile u8 gAudioResetStatus;
u8 gSndRestartPreset;
s32 gSndRestartFadeFrames;
u8 D_8003ECC0[0x1000];

/* notes, sequence players, channels and layers */
struct AudNote *gNotes;
struct AudSeqPlayer gSequencePlayers[4];
struct AudChannel gSequenceChannels[48];
struct AudLayer gSequenceLayers[64];
struct AudChannel gSndNoChannel;             /* what a player has in place of a channel it lacks */
struct AudListItem gSndSpareLayers;
struct AudNotePool gSndSpareNotes;

/* main/734B0, loading */
OSMesgQueue gSndFrameCopyQueue;
OSMesg gSndFrameCopyMessages[0x40];
struct AudIoMesg gSndFrameCopyRequests[0x40];
OSMesgQueue gSndCopyQueue;
OSMesg gSndCopyMessage;
struct AudIoMesg gSndCopyRequest;
struct AudDma gSndSampleBlocks[0x50];
u32 gSndSampleBlockCount;
u32 gSndSampleBlocksShort;
s32 D_800452F8;                                     /* set to 0 and never read */
u8 gSndIdleBlocksShort[0x100];
u8 gSndIdleBlocksLong[0x100];
u8 gSndIdleShortRead;
u8 gSndIdleLongRead;
u8 gSndIdleShortWrite;
u8 gSndIdleLongWrite;
ALSeqFile *gSndSequenceFile;
ALSeqFile *gSndBankFile;
ALSeqFile *gSndSampleFile;
u8 *gSndBankLists;
u16 gSequenceCount;
struct AudBankInfo *gSndBanks;
struct AudParams gSndRates;
s32 gSndSampleBlockSize;
s32 gMaxAudioCmds;
s32 gMaxSimultaneousNotes;
s16 gSndTempoScale;
s8 gSoundMode;

/* main/7F440, the audio thread */
volatile s32 gAudioFrameCount;
s32 gSndFrameCopies;
s32 gAudioTaskIndex;
s32 gSndOutputIndex;
u64 *gAudioCmdBuffers[2];
u64 *gSndNextCommand;
struct AudTask *gAudioTask;
struct AudTask gAudioTasks[2];
f32 gAudioFrameMsec;
s32 gRefreshRate;
s16 *gAiBuffers[3];
s16 gAiBufferLengths[3];
u32 gAudioRandom;
u32 gAudioErrorFlags;
u64 gAudioGlobalsEnd;

s32 D_80045640[4];
u8 D_80045650[0x1B0];                               /* main/1050 stores its address as the end of the audio memory */
