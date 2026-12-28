#ifndef AUDIO_H
#define AUDIO_H

/* The structs of the audio driver. main/77080, 79B70 and 7F440 have their own forms of some of them: the code
   there reads the same members with other types. */

struct AudPool {
    /* 0x0 */ u8 *start;
    /* 0x4 */ u8 *cur;
    /* 0x8 */ u32 size;
    /* 0xC */ s32 usedEntries;
};                                                  /* size = 0x10 */
struct AudPoolEntry {
    /* 0x0 */ u8 *ptr;
    /* 0x4 */ u32 size;
    /* 0x8 */ s32 id;
};                                                  /* size = 0xC */
struct AudPersistentPool {
    /* 0x000 */ u32 numEntries;
    /* 0x004 */ struct AudPool pool;
    /* 0x014 */ struct AudPoolEntry entries[32];
};                                                  /* size = 0x194 */
struct AudTemporaryPool {
    /* 0x00 */ u32 nextSide;
    /* 0x04 */ struct AudPool pool;
    /* 0x14 */ struct AudPoolEntry entries[2];
};                                                  /* size = 0x2C */
struct AudMultiPool {
    /* 0x000 */ struct AudPersistentPool persistent;
    /* 0x194 */ struct AudTemporaryPool temporary;
    /* 0x1C0 */ s32 pad1C0[4];
};                                                  /* size = 0x1D0 */
struct AudSplit4 {
    /* 0x0 */ u32 sequenceShare;
    /* 0x4 */ u32 bankShare;
    /* 0x8 */ u32 spareShare;
    /* 0xC */ u32 cacheShare;
};                                                  /* size = 0x10 */
struct AudSplit2 {
    /* 0x0 */ u32 lastingShare;
    /* 0x4 */ u32 passingShare;
};                                                  /* size = 0x8 */
struct AudIoMesg {
    /* 0x00 */ OSIoMesgHdr hdr;
    /* 0x08 */ void *dramAddr;
    /* 0x0C */ u32 devAddr;
    /* 0x10 */ u32 size;
};                                                  /* size = 0x14 */
struct AudListItem {
    /* 0x0 */ struct AudListItem *prev;
    /* 0x4 */ struct AudListItem *next;
    /* 0x8 */ union {
        struct AudNote *note;
        s32 count;
    } u;
    /* 0xC */ struct AudNotePool *pool;
};                                                  /* size = 0x10 */
struct AudNotePool {
    /* 0x00 */ struct AudListItem disabled;
    /* 0x10 */ struct AudListItem decaying;
    /* 0x20 */ struct AudListItem releasing;
    /* 0x30 */ struct AudListItem active;
};                                                  /* size = 0x40 */
struct AudEnvelope {
    /* 0x0 */ s16 delay;
    /* 0x2 */ s16 arg;
};                                                  /* size = 0x4 */
struct AudAdsrState {
    /* 0x00 */ u8 action;
    /* 0x01 */ u8 state;
    /* 0x02 */ s16 envelopePoint;
    /* 0x04 */ s16 delay;
    /* 0x08 */ f32 sustain;
    /* 0x0C */ f32 velocity;
    /* 0x10 */ f32 fallStep;
    /* 0x14 */ f32 current;
    /* 0x18 */ f32 target;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ struct AudEnvelope *envelope;
};                                                  /* size = 0x24 */
struct AudPortamento {
    /* 0x0 */ u8 mode;
    /* 0x4 */ f32 cur;
    /* 0x8 */ f32 speed;
    /* 0xC */ f32 extent;
};                                                  /* size = 0x10 */
struct AudVibrato {
    /* 0x00 */ struct AudChannel *channel;
    /* 0x04 */ u32 time;
    /* 0x08 */ s16 *curve;
    /* 0x0C */ f32 extent;
    /* 0x10 */ f32 rate;
    /* 0x14 */ u8 active;
    /* 0x16 */ u16 rateRampTime;
    /* 0x18 */ u16 extentRampTime;
    /* 0x1A */ u16 delay;
};                                                  /* size = 0x1C */
struct AudAttrs {
    /* 0x0 */ u8 echoLevel;
    /* 0x1 */ u8 pan;
    /* 0x4 */ f32 pitchScale;
    /* 0x8 */ f32 velocity;
};                                                  /* size = 0xC */
struct AudPlayback {
    /* 0x00 */ u8 priority;
    /* 0x01 */ u8 waveId;
    /* 0x02 */ u8 waveOctave;
    /* 0x04 */ s16 envelopeVolume;
    /* 0x08 */ f32 slidePitch;
    /* 0x0C */ f32 vibratoPitch;
    /* 0x10 */ struct AudLayer *formerLayer;
    /* 0x14 */ struct AudLayer *parentLayer;
    /* 0x18 */ struct AudLayer *nextLayer;
    /* 0x1C */ struct AudAttrs attributes;
    /* 0x28 */ struct AudAdsrState adsr;
    /* 0x4C */ struct AudPortamento portamento;
    /* 0x5C */ struct AudVibrato vibrato;
    /* 0x78 */ s32 pad78[2];
};                                                  /* size = 0x80 */
struct AudNoteSub {
    /* 0x0 */ volatile u8 enabled : 1;
    /* 0x0 */ u8 needsInit : 1;
    /* 0x0 */ u8 finished : 1;
    /* 0x0 */ u8 envInit : 1;
    /* 0x0 */ u8 rightBoost : 1;
    /* 0x0 */ u8 leftBoost : 1;
    /* 0x0 */ u8 stereo : 1;
    /* 0x0 */ u8 headset : 1;
    /* 0x1 */ u8 reverbIndex : 3;
    /* 0x1 */ u8 bookChoice : 3;
    /* 0x1 */ u8 synthetic : 1;
    /* 0x1 */ u8 twoParts : 1;
    /* 0x2 */ u8 bankId;
    /* 0x3 */ u8 leftDelay;
    /* 0x4 */ u8 rightDelay;
    /* 0x5 */ u8 echoLevel;
    /* 0x6 */ u16 leftVolume;
    /* 0x8 */ u16 rightVolume;
    /* 0xA */ u16 pitchStep;
    /* 0xC */ union {
        s16 *samples;
        struct AudSound *sound;
    } source;
};                                                  /* size = 0x10 */
struct AudSynBuffers {
    /* 0x00 */ s16 decoderState[16];
    /* 0x20 */ s16 pitchResampler[16];
    /* 0x40 */ s16 mixerState[40];
    /* 0x90 */ s16 earResampler[16];
    /* 0xB0 */ s16 earTail[32];
    /* 0xF0 */ s16 spareResampler[16];
};                                                  /* size = 0x110 */
struct AudSynState {
    /* 0x00 */ u8 restart;
    /* 0x01 */ u8 sampleBlock;
    /* 0x02 */ u8 prevLeftDelay;
    /* 0x03 */ u8 prevRightDelay;
    /* 0x04 */ u16 positionFraction;
    /* 0x08 */ s32 positionWhole;
    /* 0x0C */ struct AudSynBuffers *workBuffers;
    /* 0x10 */ s16 leftNow;
    /* 0x12 */ s16 rightNow;
    /* 0x14 */ char pad14[0xC];
};                                                  /* size = 0x20 */
struct AudNote {
    /* 0x00 */ struct AudListItem listItem;
    /* 0x10 */ struct AudSynState mixState;
    /* 0x30 */ struct AudPlayback playback;
    /* 0xB0 */ struct AudNoteSub noteSub;
};                                                  /* size = 0xC0 */
struct AudScript {
    /* 0x00 */ u8 *pc;
    /* 0x04 */ u8 *stack[4];
    /* 0x14 */ u8 loopsLeft[4];
    /* 0x18 */ u8 depth;
};                                                  /* size = 0x1C */
struct AudAdsrSettings {
    /* 0x0 */ u8 releaseRate;
    /* 0x1 */ u8 sustain;
    /* 0x4 */ struct AudEnvelope *envelope;
};                                                  /* size = 0x8 */
struct AudSeqPlayer {
    /* 0x000 */ u8 enabled : 1;
    /* 0x000 */ u8 finished : 1;
    /* 0x000 */ u8 muted : 1;
    /* 0x000 */ u8 seqDma : 1;
    /* 0x000 */ u8 bankDma : 1;
    /* 0x000 */ u8 recalcVolume : 1;
    /* 0x000 */ u8 unk0_6 : 2;
    /* 0x001 */ u8 state;
    /* 0x002 */ u8 noteSource;
    /* 0x003 */ u8 muteFlags;
    /* 0x004 */ u8 seqId;
    /* 0x005 */ u8 firstBank[1];
    /* 0x006 */ u8 arrivingBank;
    /* 0x007 */ u8 seqVariation;
    /* 0x008 */ u8 unk8;
    /* 0x00A */ u16 tempoSum;
    /* 0x00C */ u16 transposition;
    /* 0x00E */ u16 delay;
    /* 0x010 */ u16 fadeFramesLeft;
    /* 0x014 */ u8 *sequenceStart;
    /* 0x018 */ f32 fadeVolume;
    /* 0x01C */ f32 fadeStep;
    /* 0x020 */ f32 savedFadeVolume;
    /* 0x024 */ f32 mutedVolume;
    /* 0x028 */ f32 volumeFactor;
    /* 0x02C */ f32 resultVolume;
    /* 0x030 */ struct AudChannel *channels[16];
    /* 0x070 */ struct AudScript scriptState;
    /* 0x08C */ u8 *shortLoudnessList;
    /* 0x090 */ u8 *shortGateList;
    /* 0x094 */ struct AudNotePool notes4;
    /* 0x0D4 */ OSMesgQueue sequenceCopyQueue;
    /* 0x0EC */ OSMesg sequenceCopyMessage;
    /* 0x0F0 */ struct AudIoMesg sequenceCopyRequest;
    /* 0x104 */ OSMesgQueue bankCopyQueue;
    /* 0x11C */ OSMesg bankCopyMessage;
    /* 0x120 */ struct AudIoMesg bankCopyRequest;
    /* 0x134 */ u8 *bankCopyTo;
    /* 0x138 */ u8 *bankCopyFrom;
    /* 0x13C */ s32 bankCopyLeft;
};                                                  /* size = 0x140 */
struct AudChannel {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 hasInstrument : 1;
    /* 0x00 */ u8 stereo : 1;
    /* 0x00 */ u8 longCommands : 1;
    /* 0x00 */ u8 unk0_7 : 1;
    /* 0x01 */ union {
        struct {
            u8 pitchScale : 1;
            u8 volume : 1;
            u8 pan : 1;
        } bits;
        u8 all;
    } changes;
    /* 0x02 */ u8 noteSource;
    /* 0x03 */ u8 muteFlags;
    /* 0x04 */ u8 echoLevel;
    /* 0x05 */ u8 notePriority;
    /* 0x06 */ u8 bankId;
    /* 0x07 */ u8 reverbIndex;
    /* 0x08 */ u8 bookChoice;
    /* 0x09 */ u8 panSetting;
    /* 0x0A */ u8 channelPanShare;
    /* 0x0C */ u16 vibratoSpeedFirst;
    /* 0x0E */ u16 vibratoDepthFirst;
    /* 0x10 */ u16 vibratoSpeedLast;
    /* 0x12 */ u16 vibratoDepthLast;
    /* 0x14 */ u16 vibratoSpeedTime;
    /* 0x16 */ u16 vibratoDepthTime;
    /* 0x18 */ u16 vibratoDelay;
    /* 0x1A */ u16 delay;
    /* 0x1C */ s16 instrumentIndex;
    /* 0x1E */ s16 transposition;
    /* 0x20 */ f32 volumeScale;
    /* 0x24 */ f32 baseVolume;
    /* 0x28 */ s32 weightedPan;
    /* 0x2C */ f32 channelLoudness;
    /* 0x30 */ f32 frequencyScale;
    /* 0x34 */ u8 *jumpList;
    /* 0x38 */ struct AudNote *lastNote;
    /* 0x3C */ struct AudLayer *lastLayer;
    /* 0x40 */ struct AudInstrument *instrument;
    /* 0x44 */ struct AudSeqPlayer *seqPlayer;
    /* 0x48 */ struct AudLayer *layers[4];
    /* 0x58 */ s8 scriptPorts[8];
    /* 0x60 */ struct AudScript scriptState;
    /* 0x7C */ struct AudAdsrSettings adsr;
    /* 0x84 */ struct AudNotePool notes4;
};                                                  /* size = 0xC4 */
struct AudLayer {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 legato : 1;
    /* 0x00 */ u8 unk0_4 : 1;
    /* 0x00 */ u8 freshKey : 1;
    /* 0x00 */ u8 unk0_6 : 2;
    /* 0x01 */ u8 instrumentIndex;
    /* 0x02 */ u8 status;
    /* 0x03 */ u8 gateTime;
    /* 0x04 */ u8 slideKey;
    /* 0x05 */ u8 pan;
    /* 0x06 */ u8 panForNote;
    /* 0x08 */ struct AudPortamento portamento;
    /* 0x18 */ struct AudAdsrSettings adsr;
    /* 0x20 */ u16 portamentoTime;
    /* 0x22 */ s16 transposition;
    /* 0x24 */ f32 pitchScale;
    /* 0x28 */ f32 loudness;
    /* 0x2C */ f32 noteVelocity;
    /* 0x30 */ f32 keyPitch;
    /* 0x34 */ s16 shortNoteDefaultDelay;
    /* 0x36 */ s16 lastDelay;
    /* 0x38 */ s16 delay;
    /* 0x3A */ s16 gateDelay;
    /* 0x3C */ s16 fullDelay;
    /* 0x40 */ struct AudNote *note;
    /* 0x44 */ struct AudInstrument *instrument;
    /* 0x48 */ struct AudSound *sound;
    /* 0x4C */ struct AudChannel *channel;
    /* 0x50 */ struct AudScript scriptState;
    /* 0x6C */ s32 pad6C[5];
};                                                  /* size = 0x80 */
struct AudSample {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 loaded;
    /* 0x4 */ u8 *sampleAddr;
    /* 0x8 */ u8 *loop;
    /* 0xC */ u8 *book;
    /* 0x10 */ u32 sampleSize;
};                                                  /* size = 0x14 */
struct AudSound {
    /* 0x0 */ struct AudSample *sample;
    /* 0x4 */ f32 tuning;
};                                                  /* size = 0x8 */
struct AudInstrument {
    /* 0x00 */ u8 loaded;
    /* 0x01 */ u8 middleLowest;
    /* 0x02 */ u8 middleHighest;
    /* 0x03 */ u8 releaseRate;
    /* 0x04 */ struct AudEnvelope *envelope;
    /* 0x08 */ struct AudSound lowSound;
    /* 0x10 */ struct AudSound middleSound;
    /* 0x18 */ struct AudSound highSound;
};                                                  /* size = 0x20 */
struct AudDrum {
    /* 0x0 */ u8 releaseRate;
    /* 0x1 */ u8 pan;
    /* 0x2 */ u8 loaded;
    /* 0x4 */ struct AudSound sound;
    /* 0xC */ struct AudEnvelope *envelope;
};                                                  /* size = 0x10 */
struct AudBank {
    /* 0x0 */ struct AudDrum **drums;
    /* 0x4 */ struct AudInstrument *instruments[1];
};
struct AudBankInfo {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 numInstruments;
    /* 0x2 */ u8 numDrums;
    /* 0x4 */ struct AudInstrument **instruments;
    /* 0x8 */ struct AudDrum **drums;
};                                                  /* size = 0xC */
struct AudDma {
    /* 0x0 */ u8 *buffer;
    /* 0x4 */ u32 source;
    /* 0x8 */ u16 unreadSize;
    /* 0xA */ u16 bufSize;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 idleSlot;
    /* 0xE */ u8 ttl;
};                                                  /* size = 0x10 */
struct AudParams {
    /* 0x00 */ s16 framesPerTask;
    /* 0x02 */ u16 frequency;
    /* 0x04 */ u16 aiFrequency;
    /* 0x06 */ s16 frameSamples;
    /* 0x08 */ s16 longestOutput;
    /* 0x0A */ s16 shortestOutput;
    /* 0x0C */ s16 updatesPerFrame;
    /* 0x0E */ s16 samplesPerUpdate;
    /* 0x10 */ s16 updateSamplesMax;
    /* 0x12 */ s16 updateSamplesMin;
    /* 0x14 */ f32 resampleRate;
    /* 0x18 */ f32 frameUpdatesInverse;
    /* 0x1C */ f32 releaseRateScale;
};                                                  /* size = 0x20 */
struct AudReverbPreset {
    /* 0x0 */ u8 rateDivisor;
    /* 0x1 */ u8 windowSize;
    /* 0x2 */ u16 gain;
};                                                  /* size = 0x4 */
struct AudPreset {
    /* 0x00 */ u32 frequency;
    /* 0x04 */ u8 framesPerTask;
    /* 0x05 */ u8 noteCount;
    /* 0x06 */ u8 numReverbs;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ struct AudReverbPreset *echoPresets;
    /* 0x0C */ u16 volume;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u32 lastingSequenceBytes;
    /* 0x14 */ u32 lastingBankBytes;
    /* 0x18 */ u32 passingSequenceBytes;
    /* 0x1C */ u32 passingBankBytes;
};                                                  /* size = 0x20 */
struct AudReverbItem {
    /* 0x00 */ s16 reducedSamples;
    /* 0x02 */ s16 blockLength;
    /* 0x04 */ s16 *leftToReduce;
    /* 0x08 */ s16 *rightToReduce;
    /* 0x0C */ s32 startPos;
    /* 0x10 */ s16 lengthA;
    /* 0x12 */ s16 lengthB;
};                                                  /* size = 0x14 */
struct AudReverb {
    /* 0x000 */ u8 resampleMode;
    /* 0x001 */ u8 useReverb;
    /* 0x002 */ u8 silentFrames;
    /* 0x003 */ u8 curFrame;
    /* 0x004 */ u8 rateDivisor;
    /* 0x006 */ u16 windowSize;
    /* 0x008 */ u16 reverbGain;
    /* 0x00A */ u16 resampleRate;
    /* 0x00C */ s32 ringWritePos;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 ringLength;
    /* 0x018 */ s16 *ringBufferLeft;
    /* 0x01C */ s16 *ringBufferRight;
    /* 0x020 */ s16 *leftResampler;
    /* 0x024 */ s16 *rightResampler;
    /* 0x028 */ s16 *unk28;
    /* 0x02C */ s16 *unk2C;
    /* 0x030 */ struct AudReverbItem items[2][5];
    /* 0x0F8 */ char padF8[0x10];
};                                                  /* size = 0x108 */
struct AudTask {
    /* 0x00 */ OSTask task;
    /* 0x40 */ s32 pad40[4];
};                                                  /* size = 0x50 */
struct AudFileEntry {
    /* 0x0 */ u8 *offset;
    /* 0x4 */ s32 len;
};                                                  /* size = 0x8 */
struct AudFile {
    /* 0x0 */ s16 revision;
    /* 0x2 */ s16 seqCount;
    /* 0x4 */ struct AudFileEntry entries[1];
};

#endif
