#include "common.h"
#include "audio_ids.h"

/* intrusive list node; the head's u.count counts the nodes */
struct AudListItem {
    /* 0x00 */ struct AudListItem *prev;
    /* 0x04 */ struct AudListItem *next;
    /* 0x08 */ union {
        void *ptr;
        s32 count;
    } u;
    /* 0x0C */ void *pool;
};                                                  /* size = 0x10 */
struct AudNotePool {
    /* 0x00 */ struct AudListItem lists[4];
};                                                  /* size = 0x40 */
/* script position: current byte, return stack, loop counters, depth */
struct AudScript {
    /* 0x00 */ u8 *pc;
    /* 0x04 */ u8 *stack[4];
    /* 0x14 */ u8 loopsLeft[4];
    /* 0x18 */ u8 depth;
};                                                  /* size = 0x1C */
struct AudAdsrSettings {
    /* 0x00 */ u8 releaseRate;
    /* 0x01 */ u8 sustain;
    /* 0x04 */ void *envelope;
};                                                  /* size = 0x08 */
struct AudSound {
    /* 0x00 */ void *sample;
    /* 0x04 */ f32 tuning;
};                                                  /* size = 0x08 */
struct AudInstrument {
    /* 0x00 */ u8 loaded;
    /* 0x01 */ u8 middleLowest;
    /* 0x02 */ u8 middleHighest;
    /* 0x03 */ u8 releaseRate;
    /* 0x04 */ void *envelope;
};
struct AudDrum {
    /* 0x00 */ u8 releaseRate;
    /* 0x01 */ u8 pan;
    /* 0x02 */ u8 loaded;
    /* 0x04 */ struct AudSound sound;
    /* 0x0C */ void *envelope;
};
struct AudPortamento {
    /* 0x00 */ u8 mode;
    /* 0x04 */ f32 cur;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 extent;
};                                                  /* size = 0x10 */
struct AudNote {
    /* 0x00 */ char pad0[0x44];
    /* 0x44 */ struct AudLayer *parentLayer;
};
/* gSequencePlayers[4] */
struct AudSeqPlayer {
    /* 0x000 */ u8 enabled : 1;
    /* 0x000 */ u8 finished : 1;
    /* 0x000 */ u8 muted : 1;
    /* 0x000 */ u8 seqDma : 1;
    /* 0x000 */ u8 bankDma : 1;
    /* 0x000 */ u8 recalcVolume : 1;
    /* 0x001 */ u8 state;
    /* 0x002 */ u8 noteSource;
    /* 0x003 */ u8 muteFlags;
    /* 0x004 */ u8 seqId;
    /* 0x005 */ u8 firstBank;
    /* 0x006 */ u8 arrivingBank;
    /* 0x007 */ s8 seqVariation[1];
    /* 0x008 */ u16 tempo;
    /* 0x00A */ u16 tempoSum;
    /* 0x00C */ s16 transposition;
    /* 0x00E */ u16 delay;
    /* 0x010 */ u16 fadeFramesLeft;
    /* 0x012 */ u16 fadeFrames;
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
    /* 0x0D4 */ char padD4[0x6C];
};                                                  /* size = 0x140 */
/* gSequenceChannels[48], and gSndNoChannel which stands for "no channel" */
struct AudChannel {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 hasInstrument : 1;
    /* 0x00 */ u8 stereo : 1;
    /* 0x00 */ u8 longCommands : 1;
    /* 0x00 */ u8 unk0_01 : 1;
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
    /* 0x34 */ u8 (*jumpList)[][2];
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
/* gSequenceLayers[64] */
struct AudLayer {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 legato : 1;
    /* 0x00 */ u8 unk0_08 : 1;
    /* 0x00 */ u8 freshKey : 1;
    /* 0x00 */ u8 keepOwnPan : 1;
    /* 0x01 */ u8 instrumentIndex;
    /* 0x02 */ u8 status;
    /* 0x03 */ u8 gateTime;
    /* 0x04 */ u8 slideKey;
    /* 0x05 */ u8 pan;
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
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ struct AudNote *note;
    /* 0x44 */ struct AudInstrument *instrument;
    /* 0x48 */ struct AudSound *sound;
    /* 0x4C */ struct AudChannel *channel;
    /* 0x50 */ struct AudScript scriptState;
    /* 0x6C */ struct AudListItem listItem;
    /* 0x7C */ char pad7C[4];
};                                                  /* size = 0x80 */
/* one command of the ring buffer gSndCommands */
struct AudCommand {
    /* 0x0 */ union {
        struct {
            u8 op;
            u8 player;
            u8 channel;
            u8 slot;
        } b;
        s32 word;
    } cmd;
    /* 0x4 */ union {
        s32 word;
        f32 real;
        s8 byte;
    } value;
};                                                  /* size = 0x8 */
struct AudVoice {
    /* 0x0 */ u8 voice;
    /* 0x1 */ u8 priority;
    /* 0x2 */ u8 timer;
    /* 0x3 */ u8 delay;
};

struct S_79B70_0 {
    /* 0x000 */ s8 speed;                           /* 0 to 99 */
    /* 0x001 */ s8 power;                           /* the volume follows it */
    /* 0x002 */ s8 unk2;
    /* 0x003 */ s8 waterContact;                    /* 0 in the air; after landing, how hard it was */
    /* 0x004 */ s8 throttle;
    /* 0x005 */ u8 throttleTimer;                   /* 4 when the accelerator was just pressed, 0xFF when it is not */
    /* 0x006 */ s8 prevThrottle;
    /* 0x007 */ s8 prevWaterContact;
    /* 0x008 */ s8 smoothPower;
    /* 0x009 */ s8 prevTurbo;
    /* 0x00A */ s16 airFrames;
    /* 0x00C */ s16 contactTimer;
    /* 0x00E */ s8 turbo;                           /* level of the power, 0 to 5 */
    /* 0x00F */ s8 depth;
    /* 0x010 */ s8 spraySfx;
    /* 0x011 */ s8 sprayVolume;
    /* 0x012 */ s8 contactSfx;                      /* kind of a hit */
    /* 0x013 */ s8 contactForce;
    /* 0x014 */ s8 contactVariant;
    /* 0x015 */ s8 stagger;                         /* 1 or 2: the rider loses hold */
    /* 0x016 */ s8 prevContactSfx;
    /* 0x017 */ s8 prevStagger;
    /* 0x018 */ s8 splash;                          /* the rider falls into the water */
    /* 0x019 */ s8 rank;
    /* 0x01A */ s8 prevRank;
    /* 0x01B */ s8 rider;
    /* 0x01C */ s8 quickStart;                      /* boost at the start */
    /* 0x01D */ s8 boostFrames;
    /* 0x01E */ s8 unk1E;
    /* 0x01F */ s8 prevSpeed;
    /* 0x020 */ char pad20[0x7E0];
};
struct DolphinSound {
    /* 0x000 */ f32 distance;
    /* 0x004 */ s8 prevUnderWater;
    /* 0x005 */ s8 underWater;
    /* 0x006 */ s8 speed;
    /* 0x007 */ s8 pan;
    /* 0x008 */ s8 cry;
    /* 0x009 */ char pad9[0x7F7];
};
struct AudRacer {
    /* 0x0 */ s8 missedThisLap;
    /* 0x1 */ s8 missedAny;
    /* 0x2 */ s8 rank;
    /* 0x3 */ s8 lapRank;
    /* 0x4 */ s8 turbo;
    /* 0x5 */ s8 unk5[3];
};                                                  /* size = 0x8 */
struct AudReverbView {
    /* 0x000 */ char pad0[0x110];
    /* 0x110 */ u16 reverb1Gain;
    /* 0x112 */ char pad112[0x6EE];                 /* maybe part of unk110[0x378]s32 */
};                                                  /* size = 0x800 */

/* .bss, 0x801D7DC0-0x801D7E2F. gCrowdSfxBase is gAudioPlayer2.unk5 (undefined_syms.txt). */
s32 gAudioGameMode;                                 /* an AudioGameMode */
s32 gAudioCourse;                                   /* the course number */
s32 gAudioRank;                                     /* the player's rank, 0 is first; 4 after giving up */
s32 gMusicSeqId;                                    /* the sequence of the present or the next music */
s32 gAudioRaceOver;                                 /* set at the goal; stunts are not praised any more */
s32 gEndingMusicKind;                                    /* by the difficulty: 0 the third, 1 the first two, 2 another ending of those */
s32 gStartBoostDone1;
s32 gStartBoostDone2;
s32 gLastHitVariant;                                /* variant of the hit when the player last hit a rival */
u16 D_801D7DE4;                                     /* no reference; it holds the place */
u16 gSavedReverbGain;
u16 gEchoOn;                                        /* someone is in the echo */
u16 gPlayerEchoOn[2];                               /* with two players: who is */
struct AudVoice gCurrentVoice;                      /* what the announcer says now */
struct AudVoice gQueuedVoice;                       /* and says next */
struct AudRacer gAudioPlayer1;
struct AudRacer gAudioPlayer2;
s32 gHitSfxBase1C;                                  /* the sounds of three kinds of hit, by the course */
s32 gHitSfxBase40;
s32 gHitSfxBase41;
s32 gEndingFrame;                                   /* frames since the ending began */
s32 D_801D7E18;                                     /* set to 0 and never read */
s32 gQueuedMenuVoice;
f32 gRivalFreqScale;                                /* how the nearest rival's engine sounds from the player's place */
f32 gRivalVolume;
s8 gRivalPan;
s8 gRivalReverb;
void Sfx_StopEngine2(void);
extern OSMesgQueue *gSndPresetQueue;
extern OSMesgQueue *gAudioResetQueue;
void Sfx_StopHelicopter(void);
void Sfx_StopEngine1(void);
void Audio_PlayFanfare(s32 seqId, s32 fadeTime);
void Audio_PlayJingle(s32 seqId, s32 fadeTime);
void Audio_PlayEvent(s32 event, s32 arg);
extern OSMesgQueue *gAudioTaskStartQueue;
void Sfx_PlayOrcaSplash(f32 distance, s8 pan);
void Sfx_ResetRival(void);
void Sfx_ResetEngine(struct S_79B70_0 *engine);
void Sfx_StartEngine2Wrapper(s32 engine);
void Sfx_StopEngine2Wrapper(s32 unused);
void func_800C00A4(s32 arg0, s32 arg1);
void Sfx_InitDolphin(struct DolphinSound *dolphin);
void Audio_StopSfx(void);
void Audio_FadeOutSfxSlowly(void);
void Audio_PreloadSequence(s32 seqId);
void Audio_FadeOutFanfare(s32 fadeTime);
void Audio_FadeOutSfx(s32 fadeTime);
void Audio_FadeOutJingle(s32 fadeTime);
void Audio_FadeOutMusic(s32 fadeTime);
void Audio_StopAll(void);
void Audio_UnmuteAll(void);
void Audio_ChangePreset(s32 presetId);
void Sfx_StopFlock(void);
void Sfx_SetFlockDistance(f32 distance);
void Sfx_StopHelicopterAndEngines(void);
void Audio_SetSoundMode(s32 soundMode);
void Audio_SetSoundModeSilently(s32 soundMode);
void Audio_EnableMusic(void);
void Audio_DisableMusic(void);
void Audio_PlaySoundTest(s32 number);
void Audio_PlayRetireFanfare(void);
void Audio_PlayRetireJingle(void);
void Sfx_PlayRiderVoiceSlot1(s32 voice);
void Sfx_PlayRiderVoiceSlot2(s32 voice);
void Audio_PlayRaceVoice(s32 voice, s32 priority, s32 time);
void Audio_QueueRaceVoice(s32 voice, s32 delay, s32 priority, s32 time);
void Audio_PlayScoreAttackVoice(s32 voice, s32 priority, s32 time);
void Audio_QueueScoreAttackVoice(s32 voice, s32 delay, s32 priority, s32 time);
void Audio_QueueMenuVoice(s32 voice, s32 delay);
void Audio_Pause(void);
void Audio_Resume(void);
void Audio_PlayResultLeaveVoice(void);
void Audio_PlayEndingVoice(void);
extern struct AudReverbView gSndEchoes;
void Sfx_StartEngine1(struct S_79B70_0 *engine);
void Audio_PlayMusic(s32 seqId, s32 fadeTime);
void Sfx_EnterEcho(s32 side);
void Sfx_PlayBarrier(void);
void Sfx_StartHelicopter(void);
void Sfx_StartFlock(void);
void func_800C2FB4(void);
void Audio_PlayMaxPower(s32 power);
void Audio_PlayGuideVoice(s32 message);
void Audio_ResetEndingChannels(void);
extern u8 gCrowdSfxBase;
extern u32 gAudioRandom;
extern struct AudSeqPlayer gSequencePlayers[4];
extern struct AudChannel gSndNoChannel;
#define NO_CHANNEL(p) ((u32)(p) != (u32)&gSndNoChannel)
extern struct AudCommand gSndCommands[];
extern s8 gSoundMode;

void Sfx_StartEngine2(struct S_79B70_0 *engine);
void Sfx_UpdateEngine(struct S_79B70_0 *engine, s8 engineIndex);
void Audio_PlayMusicVariation(s32 seqId, s32 fadeTime, s32 variation);
void Sfx_PlayCrowd(s32 reaction);
void Sfx_SetRiderVoiceReverb(void);
void Sfx_PlayRiderVoice(s32 side, s32 voice);
s32 Audio_PlayVoice(s32 voice, s32 priority, s32 time);
void Audio_QueueVoice(s32 voice, s32 delay, s32 priority, s32 time);
void Audio_PlayPriorityVoice(s32 voice);
void Audio_PlayMenuVoice(s32 voice);

void Audio_DropMusicPitch(void);
void Sfx_PlayOnChannel(u8 channel, u8 sound, u8 volume);
void Audio_UpdateEnding(void);

s8 gEngine2IsPlayer2 = 0;                           /* the second engine: 0 the nearest rival, 1 player 2 */
s8 gAudioScene = -1;                                /* an AudioScene */
s32 gMusicEnabled = 1;
s32 gLoopSfxTimer = 0;                              /* frames until the scenery's loop stops, unless it is renewed */
s32 gAudioRaceStarted = 0;                          /* after the start; before it, the accelerator makes a boost */
s32 D_800E7CA4 = 0;                                 /* set when a rider falls in one of two ways, and never read */
s32 gFinalLapPlayed = 0;                            /* with two players the last lap is announced only once */
s32 gAudioFreePractice = 0;                         /* riding freely on course 0 */
s32 gDolphinCryTimer = 0;                           /* the dolphin cries every 16 frames until this is 0 */
s32 gPlayerHitRival = 0;                            /* the rival cries out in its next update */
s32 gAudioDemo = 0;                                 /* the race is only shown */
s32 gEngine1Off = 1;                                /* the engines are silent */
s32 gEngine2Off = 1;
s32 gAudioPaused = 0;
f32 gEngineFreqs[3] = { 0.0f, 0.0f, 0.0f };         /* smoothed pitch: player 1, player 2, rival */
s32 gFirstCornerTimer = 0;                          /* frames until the announcer tells the rank after the start */
s32 gMusicStartTimer = 0;                           /* frames until the race's music starts */
s32 gFanfareTimer = 0;                              /* frames until the fanfare at the goal */
s32 gPitchDropTimer = 0;                            /* frames for which the music's pitch still drops */
s32 gMenuVoiceTimer = 0;                            /* frames until gQueuedMenuVoice */
s32 gRankVoiceTimer = 0;                            /* frames without a word about a change of rank */
s32 gFinalLapMusicTimer = 0;                        /* frames until the music goes on in the last lap */
s32 gWrongWayTimer = 0;                             /* frames after which the count below starts again */
s32 gWrongWayCount = 0;                             /* the announcer speaks at the 4th and 12th */
s8 gCourseHitSfx1C[9] = { 0x20, 0x34, 0x34, 0x34, 0x30, 0x34, 0x24, 0x34, 0x3C };
s8 gCourseHitSfx40[9] = { 0x30, 0x2C, 0x2C, 0x34, 0x30, 0x38, 0x30, 0x2C, 0x3C };
s8 gCourseHitSfx41[9] = { 0, 0, 0, 0x34, 0, 0, 0, 0, 0 };

/* The printing was compiled out, but its strings are still in .data: with an empty macro each call is a
 * discarded expression, and -use_readwrite_const (see the Makefile) puts string literals into .data. */
#define AUDIO_PRINTF

/* once a frame, from the game's side: counts down what starts later (music, fanfares, voices), stops loops that
 * nobody renews, and sends the queued commands to the audio thread */
void Audio_Update(void) {
    struct AudChannel *channel;
    s32 value;

    if (gAudioScene == AUDIO_SCENE_ENDING) {
        Audio_UpdateEnding();
    }
    if (gPitchDropTimer != 0) {
        Audio_DropMusicPitch();
    }
    if (gFanfareTimer != 0) {
        gFanfareTimer--;
        if (gFanfareTimer == 0) {
            Audio_PlayFanfare(gMusicSeqId, 0xA);
        }
    }
    if (gMenuVoiceTimer != 0) {
        gMenuVoiceTimer--;
        if (gMenuVoiceTimer == 0) {
            AUDIO_PRINTF("Delay AnnVoice Start: %d\n", gQueuedMenuVoice);
            Audio_PlayMenuVoice(gQueuedMenuVoice);
        }
    }
    if (gAudioScene == AUDIO_SCENE_TITLE) {
        Sfx_UpdateAmbientCalls();
        channel = gSequencePlayers[SEQ_PLAYER_JINGLE].channels[11];
        if (channel != &gSndNoChannel) {
            value = channel->scriptPorts[0];
            if (value != -1) {
                AUDIO_PRINTF("Audio:Camera Change %d\n", value);
                SndTask_SendByte(0x06010B00, -1);
                if (value == 0xE) {
                    Game_SkipTitle();
                }
                if (value == 1) {
                    Cutscene_SignalMusicCue();
                }
            }
        }
    }
    if (gDolphinCryTimer != 0) {
        if (!(gDolphinCryTimer & 0xF)) {
            SndTask_SendFloat(0x01000500, 1.0f);
            Sfx_PlayOnChannel(5, 0xA, 0x7F);
        }
        gDolphinCryTimer--;
    }
    if (gAudioPaused == 0) {
        if (gRankVoiceTimer != 0) {
            gRankVoiceTimer--;
        }
        if (gMusicStartTimer != 0) {
            gMusicStartTimer--;
            if ((gMusicStartTimer == 0) && (gMusicEnabled != 0)) {
                Audio_PlayMusicVariation(gMusicSeqId, 0, 0);
            }
        }
        if (gWrongWayTimer != 0) {
            gWrongWayTimer--;
            if (gWrongWayTimer == 0) {
                gWrongWayCount = 0;
            }
        }
        if (gLoopSfxTimer != 0) {
            gLoopSfxTimer--;
            if (gLoopSfxTimer == 0) {
                AUDIO_PRINTF("Audio:Hericopter Auto Stopped.\n");
                Sfx_StopHelicopter();
            }
        }
        if (gFirstCornerTimer != 0) {
            if (gAudioPaused == 0) {
                gFirstCornerTimer--;
            }
            if ((gFirstCornerTimer == 0) && (gAudioGameMode == AUDIO_MODE_TOUR)) {
                AUDIO_PRINTF("Audio:1st corner Ranking: %d\n", gAudioPlayer1.rank);
                switch (gAudioPlayer1.rank) {
                case 0:
                    Audio_PlayRaceVoice((gAudioRandom & 1) + 0x24, 0x5A, 0x3C);
                    break;
                case 3:
                    Audio_PlayRaceVoice((gAudioRandom & 1) + 0x27, 0x5A, 0x3C);
                    break;
                default:
                    Audio_PlayRaceVoice((gAudioRandom & 1) + 0x2A, 0x5A, 0x3C);
                    break;
                }
            }
        }
        Audio_UpdateVoices();
        if ((gFinalLapMusicTimer != 0) && (gMusicEnabled != 0)) {
            gFinalLapMusicTimer--;
            if (gFinalLapMusicTimer == 0) {
                Audio_PlayMusicVariation(gMusicSeqId, 0x78, 1);
            }
        }
    } else {
        SndTask_SendWord(0xF1000000, 0);
    }
    SndTask_Flush();
}

/* plays sound 0x14 on the scenery channel, by its distance and pan (no caller, so the sound is not known) */
void func_800BF6AC(f32 distance, s8 pan) {
    s32 volume;

    if ((gAudioScene == AUDIO_SCENE_RACE) && !(distance >= 127.0f)) {
        if (distance <= 16.0f) {
            volume = 0x7F;
        } else {
            volume = 0x7F - (s32) distance;
        }
        AUDIO_PRINTF("Kyori %f -> Pow %d\n", distance, volume);
        SndTask_SendFloat(0x01000700, 1.0f);
        SndTask_SendByte(0x06000700, -1);
        SndTask_SendByte(0x06000701, volume);
        SndTask_SendByte(0x06000702, pan);
        SndTask_SendByte(0x06000700, 0x14);
    }
}


/* an orca lands in the water: louder the nearer it is */
void Sfx_PlayOrcaSplash(f32 distance, s8 pan) {
    f32 volume;

    if ((gAudioScene == AUDIO_SCENE_RACE) && !(distance >= 128.0f)) {
        if (distance <= 12.0f) {
            volume = 1.0f;
        } else {
            volume = (128.0f - distance) / 116.0f;
        }
        AUDIO_PRINTF("Audio:OrcaIn : Kyori %f -> Pow %f\n", distance, volume);
        SndTask_SendFloat(0x01000700, volume);
        SndTask_SendByte(0x06000701, 0x7F);
        SndTask_SendByte(0x06000702, pan);
        SndTask_SendByte(0x06000700, 0x15);
    }
}

/* plays one of eight calls of the scenery at a volume and pan (no caller) */
void Sfx_PlayAmbientCall(s8 volume, s8 pan) {
    s32 variant;

    variant = (gAudioRandom & 0x7000) >> 0xC;
    SndTask_SendByte(0x06000700, -1);
    SndTask_SendByte(0x06000701, volume);
    SndTask_SendByte(0x06000702, pan);
    SndTask_SendByte(0x06000703, variant);
    SndTask_SendByte(0x06000700, 0);
}

/* now and then plays a call of the scenery with a random pan */
void Sfx_UpdateAmbientCalls(void) {
    s32 volume;
    s32 pan;
    s32 variant;

    if ((gAudioRandom & 0xF) == 0) {
        volume = ((gAudioRandom & 0xF) << 2) + 0x3C;
        pan = (gAudioRandom & 0x7F0) >> 4;
        variant = (gAudioRandom & 0x7000) >> 0xC;
        SndTask_SendByte(0x06000700, -1);
        SndTask_SendByte(0x06000701, volume);
        SndTask_SendByte(0x06000702, pan);
        SndTask_SendByte(0x06000703, variant);
        SndTask_SendByte(0x06000700, 0);
    }
}

extern s32 gDifficulty;

/* after the player gives up: lowers the pitch of the music by a hundredth each frame */
void Audio_DropMusicPitch(void) {
    struct AudChannel *channel;
    s32 i;

    if (!gSequencePlayers[SEQ_PLAYER_MUSIC].enabled) {
        gPitchDropTimer = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        channel = gSequencePlayers[SEQ_PLAYER_MUSIC].channels[i];
        if (channel != &gSndNoChannel) {
            SndTask_SendFloat(((i & 0xFF) << 8) | 0x04020000, channel->frequencyScale * 0.99f);
        }
    }
    gPitchDropTimer--;
}

/* mutes one channel of a player, or lets it sound again (no caller) */
void Audio_MuteChannel(s32 playerIndex, s32 channelIndex, s32 mute) {
    SndTask_SendByte(((playerIndex & 0xFF) << 0x10) | 0x08000000 | ((channelIndex & 0xFF) << 8), mute);
}

/* fades a player to a part of its present volume, which is remembered (no caller) */
void Audio_FadeToPercent(s32 playerIndex, s32 frames, u8 percent) {
    struct AudSeqPlayer *player = &gSequencePlayers[playerIndex];
    f32 volume;

    volume = ((s32) percent / 100.0f) * player->fadeVolume;
    player->fadeFramesLeft = 0;
    player->savedFadeVolume = player->fadeVolume;
    if (frames == 0) {
        player->fadeVolume = volume;
        return;
    }
    player->fadeStep = (volume - player->fadeVolume) / frames;
    player->state = 0;
    player->fadeFramesLeft = frames;
}

/* fades a player back to the volume that Audio_FadeToPercent remembered (no caller) */
void Audio_RestoreFade(s32 playerIndex, s32 frames) {
    struct AudSeqPlayer *player = &gSequencePlayers[playerIndex];

    player->fadeFramesLeft = 0;
    if (frames == 0) {
        player->fadeVolume = player->savedFadeVolume;
        return;
    }
    player->fadeStep = (player->savedFadeVolume - player->fadeVolume) / frames;
    player->state = 0;
    player->fadeFramesLeft = frames;
}


/* puts the rival's engine in the middle, at full volume and normal pitch */
void Sfx_ResetRival(void) {
    gRivalFreqScale = 1.0f;
    gRivalVolume = 1.0f;
    gRivalPan = 0x40;
    gRivalReverb = 0x10;
}

/* works out how the rival's engine sounds from where the player is: volume and reverb by the distance, and the
 * pitch by how fast the distance changes */
void Sfx_SetRivalPosition(f32 *listenerPos, f32 *sourcePos, f32 *listenerMove, f32 *sourceMove, u8 pan) {
    f32 pad;
    f32 moveX;
    f32 moveZ;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;
    f32 dist;
    f32 approach;
    f32 volume;

    moveX = sourceMove[0] - listenerMove[0];
    moveZ = sourceMove[2] - listenerMove[2];
    dx = sourcePos[0] - listenerPos[0];
    dz = sourcePos[2] - listenerPos[2];
    dist = sqrtf((dx * dx) + (dz * dz));
    x = dx + moveX;
    z = dz + moveZ;
    approach = dist - sqrtf((x * x) + (z * z));
    if (approach > 300.0f) {
        approach = 300.0f;
    }
    if (dist <= 360.0f) {
        volume = 127.0f;
        gRivalReverb = 0x10;
    } else {
        gRivalReverb = 127.0f - (39960.0f / dist);
        dist -= 360.0f;
        if (approach > 0.0f) {
            volume = 127.0f - (dist / 18.0f);
        } else {
            volume = 127.0f - (dist / 16.0f);
        }
    }
    volume /= 127.0f;
    if (volume < 0.0f) {
        volume = 0.0f;
    }
    gRivalFreqScale = (1.0f / (1.0f - (approach / 400.0f))) + 0.1f;
    gRivalVolume = volume;
    gRivalPan = pan;
}


/* stops player 1's engine */
void Sfx_StopEngine1(void) {
    gEngine1Off = 1;
    SndTask_SendByte(0x06000004, -1);
}


/* stops the second engine, player 2's or the rival's */
void Sfx_StopEngine2(void) {
    gEngine2Off = 1;
    SndTask_SendByte(0x06000304, -1);
}


/* resets what is remembered about an engine */
void Sfx_ResetEngine(struct S_79B70_0 *engine) {
    engine->boostFrames = 0;
    engine->prevWaterContact = 1;
    engine->waterContact = 1;
    engine->smoothPower = 0;
    engine->prevTurbo = 0;
    engine->contactForce = 0;
    engine->contactSfx = 0;
    engine->sprayVolume = 0;
    engine->throttle = 0;
    engine->prevThrottle = 0;
    engine->rank = 0;
}



/* starts player 1's engine for a race */
void Sfx_StartEngine1(struct S_79B70_0 *engine) {
    gEngine1Off = 0;
    gRankVoiceTimer = 0x190;
    gAudioFreePractice = 0;
    gStartBoostDone1 = 0;
    SndTask_SendFloat(0x01000000, 1.0f);
    SndTask_SendFloat(0x01000200, 1.0f);
    SndTask_SendFloat(0x04000000, 0.1f);
    SndTask_SendByte(0x06000000, 1);
    Sfx_ResetEngine(engine);
    gEngineFreqs[0] = 0.0f;
    gAudioPlayer1.missedThisLap = 0;
    gAudioPlayer1.missedAny = 0;
    gAudioPlayer1.lapRank = -1;
}

/* starts player 1's engine for riding freely on course 0, where there is no boost at the start. On other courses
 * it starts the second engine */
void Sfx_StartEngine1FreePractice(struct S_79B70_0 *engine) {
    if (gAudioCourse != 0) {
        Sfx_StartEngine2(engine);
        return;
    }
    gEngine1Off = 0;
    gAudioFreePractice = 1;
    SndTask_SendFloat(0x01000200, 1.0f);
    Sfx_ResetEngine(engine);
    gEngineFreqs[0] = 0.0f;
    gAudioPlayer1.missedThisLap = 0;
    gAudioPlayer1.lapRank = -1;
}

f32 gEngineFreqTable[100] = {
    0.5f,  0.52f, 0.54f, 0.56f, 0.58f, 0.6f,  0.62f, 0.64f, 0.66f, 0.68f,
    0.7f,  0.71f, 0.72f, 0.73f, 0.74f, 0.75f, 0.76f, 0.77f, 0.78f, 0.79f,
    0.8f,  0.84f, 0.88f, 0.92f, 0.96f, 1.0f,  1.02f, 1.04f, 1.06f, 1.08f,
    1.1f,  1.12f, 1.14f, 1.16f, 1.18f, 1.2f,  1.22f, 1.24f, 1.26f, 1.28f,
    1.3f,  1.33f, 1.36f, 1.4f,  1.44f, 1.47f, 1.5f,  1.52f, 1.55f, 1.57f,
    1.6f,  1.64f, 1.68f, 1.71f, 1.74f, 1.77f, 1.8f,  1.83f, 1.85f, 1.88f,
    1.9f,  1.91f, 1.92f, 1.93f, 1.94f, 1.95f, 1.96f, 1.97f, 1.98f, 1.999f,
    2.02f, 2.04f, 2.06f, 2.08f, 2.1f,  2.12f, 2.14f, 2.16f, 2.18f, 2.2f,
    2.22f, 2.24f, 2.26f, 2.28f, 2.3f,  2.32f, 2.34f, 2.36f, 2.38f, 2.3f,
    2.32f, 2.34f, 2.36f, 2.38f, 2.4f,  2.42f, 2.44f, 2.46f, 2.48f, 2.5f,
};
s8 gBoostSpeedIndices[30] = {
    0,    0x14, 0x32, 0x46, 0x50, 0x46, 0x3C, 0x32, 0x28, 0x1E,
    0x1C, 0x1A, 0x18, 0x14, 0x12, 0x10, 0x0E, 0x0C, 0x0B, 0x0A,
    9,    8,    7,    6,    5,    4,    3,    2,    1,    0,
};
f32 gBoostWeights[30] = {
    0.01f, 0.01f, 0.02f, 0.03f, 0.04f, 0.06f, 0.1f,  0.12f, 0.14f, 0.16f,
    0.18f, 0.2f,  0.3f,  0.35f, 0.4f,  0.45f, 0.49f, 0.5f,  0.52f, 0.58f,
    0.65f, 0.7f,  0.75f, 0.8f,  0.85f, 0.9f,  0.96f, 0.97f, 0.98f, 1.0f,
};

/* starts the second engine, except in time attack, where the player is alone */
void Sfx_StartEngine2(struct S_79B70_0 *engine) {
    if (gAudioGameMode != AUDIO_MODE_TIME_ATTACK) {
        AUDIO_PRINTF("Engine2 Start\n");
        gEngine2Off = 0;
        gStartBoostDone2 = 0;
        SndTask_SendFloat(0x01000300, 1.0f);
        SndTask_SendFloat(0x04000300, 0.1f);
        SndTask_SendByte(0x06000300, 1);
        SndTask_SendFloat(0x01000200, 1.0f);
        Sfx_ResetEngine(engine);
        gEngineFreqs[1] = 0.0f;
        gEngineFreqs[2] = 0.0f;
        gAudioPlayer2.missedThisLap = 0;
        gAudioPlayer2.lapRank = -1;
        gAudioPlayer2.missedAny = 0;
    }
}


/* (no caller) */
void Sfx_StartEngine2Wrapper(s32 engine) {
    Sfx_StartEngine2(engine);
}


/* (no caller) */
void Sfx_StopEngine2Wrapper(s32 unused) {
    Sfx_StopEngine2();
}

/* plays a sound on a channel of the sound effects: the volume goes to script variable 5, the sound to 0 */
void Sfx_PlayOnChannel(u8 channel, u8 sound, u8 volume) {
    SndTask_SendByte(((channel & 0xFF) << 8) | 0x06000000 | 5, volume);
    SndTask_SendByte(((channel & 0xFF) << 8) | 0x06000000, sound);
}

/* the same through the script variables 6 and 1, so that both can sound at once */
void Sfx_PlayOnChannelSlot1(u8 channel, u8 sound, u8 volume) {
    SndTask_SendByte(((channel & 0xFF) << 8) | 0x06000000 | 6, volume);
    SndTask_SendByte(((channel & 0xFF) << 8) | 0x06000000 | 1, sound);
}

/* does nothing (no caller) */
void func_800C00A4(s32 arg0, s32 arg1) {

}

/* sets the volume and pitch of the second engine */
void Sfx_SetEngine2(s8 volume, f32 pitchScale) {
    SndTask_SendFloat(0x04000300, pitchScale);
    SndTask_SendFloat(0x01000300, volume / 127.0f);
}

/* all sounds of a water craft for one frame: engine, boost, landing, spray, hits, the rider's cries, and what the
 * announcer says about the rank. engineIndex: 0 player 1, 1 player 2, 2 the nearest rival */
void Sfx_UpdateEngine(struct S_79B70_0 *engine, s8 engineIndex) {
    s32 speedIndex;
    s32 volume;
    u8 channel;
    s32 waterLevel;
    s32 spraySound;
    s32 pad[2];
    f32 old;
    f32 freq;
    f32 *lastFreq;

    if (gAudioScene == AUDIO_SCENE_RETIRE) {
        if ((engine->splash != 0) && (engineIndex < 2)) {
            AUDIO_PRINTF("Retire Drop player %d\n", engineIndex);
            Sfx_PlayOnChannel((channel * engineIndex) + 2, 1, 0x7F);
            engine->splash = 0;
        }
        return;
    }
    if (gAudioScene != AUDIO_SCENE_RACE) {
        return;
    }
    if (gAudioGameMode == AUDIO_MODE_TOUR) {
        if (engineIndex == 0) {
            if (gRankVoiceTimer == 0) {
                if (engine->rank < engine->prevRank) {
                    Sfx_PlayCrowd(0xC);
                    if ((gAudioRandom & 0x30) == 0x30) {
                        Audio_QueueRaceVoice(0x49 - engine->rank, 0x14, 0x46, 0x1E);
                    } else {
                        Audio_QueueRaceVoice((gAudioRandom & 3) + 0x42, 0x14, 0x46, 0x1E);
                    }
                    gRankVoiceTimer = 0x64;
                } else if (engine->rank > engine->prevRank) {
                    Sfx_PlayCrowd(0xD);
                    if ((gAudioRandom & 0x30) == 0x30) {
                        Audio_QueueRaceVoice(engine->rank + 0x4C, 0x14, 0x3C, 0x1E);
                    } else {
                        Audio_QueueRaceVoice((gAudioRandom & 1) + 0x4B, 0x14, 0x3C, 0x1E);
                    }
                    gRankVoiceTimer = 0x64;
                }
            }
            engine->prevRank = engine->rank;
            gAudioRank = engine->rank;
        }
    } else if ((gAudioGameMode == AUDIO_MODE_VS) && (engineIndex == 0) && (gAudioPlayer1.rank != engine->rank)) {
        Sfx_PlayCrowd(0xC);
    }
    if ((gAudioGameMode == AUDIO_MODE_SCORE_ATTACK) || ((gAudioGameMode == AUDIO_MODE_TOUR) && (gAudioCourse == 0))) {
        engine->turbo = 3;
        engine->prevTurbo = 3;
    }
    if (engineIndex == 0) {
        channel = 0;
        gAudioPlayer1.rank = engine->rank;
        if (gAudioPlayer1.lapRank != gAudioPlayer1.rank) {
            gAudioPlayer1.lapRank = -1;
        }
    } else {
        channel = 3;
        if (engineIndex == 1) {
            gAudioPlayer2.rank = engine->rank;
            if (gAudioPlayer2.lapRank != gAudioPlayer2.rank) {
                gAudioPlayer2.lapRank = -1;
            }
        }
    }
    if (engine->stagger != 0) {
        engine->throttle = 0;
    }
    if (engine->speed < 0x1E) {
        engine->smoothPower = 0x46;
    }
    if (engine->smoothPower < engine->power) {
        engine->smoothPower++;
    } else if (engine->smoothPower > engine->power) {
        engine->smoothPower--;
    }
    volume = (engine->smoothPower / 3) + 0x60;
    speedIndex = engine->speed;
    if (engine->prevWaterContact != 0) {
        engine->airFrames = 0;
    } else if ((gAudioGameMode != AUDIO_MODE_TIME_ATTACK) && (engineIndex < 2)) {
        engine->airFrames++;
    }
    if (engine->waterContact != engine->prevWaterContact) {
        if (engine->waterContact != 0) {
            if (engine->waterContact > 0x64) {
                Sfx_PlayOnChannel(channel + 2, 0xB, (engine->waterContact / 2) + 0x3C);
            } else if (engine->waterContact > 0x50) {
                Sfx_PlayOnChannel(channel + 2, 0xC, (engine->waterContact / 2) + 0x4B);
            } else if ((engine->waterContact > 0x28) || ((engine->waterContact > 0xA) && (engine->prevSpeed > 0x1E))) {
                Sfx_PlayOnChannel(channel + 2, 0xD, (engine->waterContact / 2) + 0x56);
            } else if (engine->waterContact > 0xA) {
                Sfx_PlayOnChannel(channel + 2, 0xE, engine->waterContact + 0x50);
            }
            waterLevel = 0xFF;
            engine->waterContact = 1;
        } else {
            waterLevel = 0;
        }
        engine->prevWaterContact = engine->waterContact;
    } else {
        waterLevel = 0x7F - (engine->depth / 4);
    }
    SndTask_SendByte(((channel & 0xFF) << 8) | 0x06000000 | 6, waterLevel);
    if (engine->prevWaterContact == 0) {
        volume += 0x10;
        speedIndex += 0x20;
    }
    if (engine->throttle != 0) {
        if (engine->prevThrottle == 0) {
            engine->throttleTimer = 4;
            if (engineIndex < 2) {
                if ((engine->speed == 0) && (gAudioRaceStarted == 0) && (gAudioFreePractice == 0)) {
                    AUDIO_PRINTF("Uso Boost(First) Player %d \n", engineIndex);
                    Sfx_PlayOnChannel(channel + 2, 0xF, 0x7F);
                    (&gStartBoostDone1)[engineIndex] = 1;
                    engine->boostFrames = 0x1D;
                } else if (engine->speed < 0x1E) {
                    engine->boostFrames = 0x14;
                } else if (engine->speed < 0x32) {
                    engine->boostFrames = 8;
                } else {
                    engine->boostFrames = 4;
                }
            }
        } else if (engine->throttleTimer != 0) {
            engine->throttleTimer--;
        }
    } else {
        engine->throttleTimer = 0xFF;
    }
    engine->prevThrottle = engine->throttle;
    if (engine->quickStart != 0) {
        if (gAudioFreePractice == 0) {
            AUDIO_PRINTF("Eng Boost(Start) Player %d \n", engineIndex);
            Sfx_PlayOnChannel(channel + 2, 0xF, (gAudioRandom & 0x1F) + 0x60);
            engine->boostFrames = 0x1D;
        } else {
            AUDIO_PRINTF("Break Ice\n");
            Sfx_PlayOnChannel(5, 0xA, 0x7F);
        }
        engine->quickStart = 0;
    }
    if (engineIndex < 2) {
        if ((engine->prevTurbo == 0) || (engine->turbo != 0)) {
            if (engine->prevTurbo != engine->turbo) {
                Audio_PlayMaxPower(engine->turbo);
            }
        }
        engine->prevTurbo = engine->turbo;
    }
    if (engine->throttle != 0) {
        if (engine->turbo == 5) {
            freq = 0.6f;
        } else {
            freq = engine->turbo * 0.1f;
        }
    } else {
        freq = 0.0f;
    }
    if (engineIndex == 0) {
        gAudioPlayer1.turbo = engine->turbo;
    }
    if (engineIndex == 1) {
        gAudioPlayer2.turbo = engine->turbo;
    }
    if (speedIndex < 0) {
        speedIndex = 0;
    }
    if (volume < 0) {
        volume = 0;
    }
    if (speedIndex > 0x63) {
        speedIndex = 0x63;
    }
    if (volume > 0x7F) {
        volume = 0x7F;
    }
    if (engine->boostFrames != 0) {
        volume = 0x7F;
        old = gEngineFreqTable[gBoostSpeedIndices[0x1D - engine->boostFrames]];
        freq += gEngineFreqTable[speedIndex];
        freq += old * gBoostWeights[engine->boostFrames];
        engine->boostFrames--;
    } else {
        freq += gEngineFreqTable[speedIndex];
    }
    lastFreq = &gEngineFreqs[engineIndex];
    old = *lastFreq;
    freq = ((freq - old) / 2.5f) + old;
    *lastFreq = freq;
    if (freq < 0.8409f) {
        /* comma operator, not two statements: it orders the load of the constant before the reload of freq */
        SndTask_SendByte(0x06000005, -3), freq *= 1.18921f;
    } else if (freq > 1.1892f) {
        SndTask_SendByte(0x06000005, 3), freq /= 1.18921f;
    } else {
        SndTask_SendByte(0x06000005, 0);
    }
    switch (engineIndex) {
    case 0:
        old = ((f32) (s32) (gAudioRandom & 0xF) * 0.002f) + 0.97f;
        SndTask_SendFloat(0x04000000, freq * old);
        SndTask_SendFloat(0x01000000, volume / 127.0f);
        break;
    case 1:
        old = ((f32) (s32) (gAudioRandom & 0xF) * 0.002f) + 0.97f;
        SndTask_SendFloat(0x04000300, freq * old);
        SndTask_SendFloat(0x01000300, volume / 127.0f);
        break;
    case 2:
        Sfx_SetEngine2(volume, freq * gRivalFreqScale);
        SndTask_SendFloat(0x01000300, gRivalVolume * 0.8f);
        SndTask_SendFloat(0x01000500, gRivalVolume);
        SndTask_SendByte(0x03000300, gRivalPan);
        SndTask_SendByte(0x03000500, gRivalPan);
        if (gEchoOn == 0) {
            SndTask_SendByte(0x05000300, gRivalReverb);
        }
        break;
    }
    if ((engine->sprayVolume < 0x64) && (gAudioFreePractice == 1) && (engine->speed > 0x14)) {
        engine->sprayVolume = (gAudioRandom & 0xF) + 0x64;
        engine->spraySfx = 1;
    }
    if (engine->sprayVolume < 0x32) {
        engine->sprayVolume = 0;
    }
    if (engine->prevWaterContact == 0) {
        engine->sprayVolume = 0;
    }
    if (engineIndex == 2) {
        engine->sprayVolume = 0;
    }
    if (engine->sprayVolume != 0) {
        engine->sprayVolume -= 0x32;
        if (engine->sprayVolume > 0x28) {
            engine->sprayVolume = (engine->sprayVolume * 2) - 0x1E;
        } else {
            engine->sprayVolume = (engine->sprayVolume / 2) + 0x14;
        }
        SndTask_SendFloat((((channel + 2) & 0xFF) << 8) | 0x04000000, (engine->speed / 100.0f) + 0.6f);
        if ((gAudioCourse != 3) && (gAudioCourse != 6)) {
            spraySound = (gAudioRandom & 3) * 4;
        } else {
            spraySound = (gAudioRandom % 5) * 4;
        }
        Sfx_PlayOnChannelSlot1(channel + 2, engine->spraySfx + spraySound, engine->sprayVolume);
        engine->sprayVolume = 0;
    }
    if ((engine->contactTimer > 4) && (engine->contactSfx == engine->prevContactSfx)) {
        engine->contactForce = 0;
    }
    if (engine->contactSfx == 2) {
        SndTask_SendByte(0x06000700, 0x13);
        engine->contactForce = 0;
        engine->contactSfx = 0;
    }
    if (engine->contactForce != 0) {
        if (engine->contactTimer == 0) {
            if (engine->prevSpeed > 0x23) {
                engine->contactForce = (engine->contactForce / 4) + 0x60;
            } else if (engine->prevSpeed > 0xF) {
                engine->contactForce = (engine->contactForce / 4) + 0x40;
            } else {
                engine->contactForce = engine->contactForce / 2;
            }
        } else {
            if (engine->prevSpeed > 0x23) {
                engine->contactForce = (engine->contactForce / 4) + 0x30;
            } else if (engine->prevSpeed > 0xF) {
                engine->contactForce = (engine->contactForce / 4) + 0x20;
            } else {
                engine->contactForce = engine->contactForce / 4;
            }
        }
        if (engine->contactSfx == 0x1C) {
            Sfx_PlayOnChannel(channel + 2, engine->contactVariant + gHitSfxBase1C, engine->contactForce);
        } else if (engine->contactSfx == 0x40) {
            if (engine->prevWaterContact != 0) {
                Sfx_PlayOnChannel(channel + 2, engine->contactVariant + gHitSfxBase40, engine->contactForce);
            }
        } else if (engine->contactSfx == 0x41) {
            if (gHitSfxBase41 == 0) {
                goto done;
            }
            Sfx_PlayOnChannel(channel + 2, engine->contactVariant + gHitSfxBase41, engine->contactForce);
        } else {
            Sfx_PlayOnChannel(channel + 2, engine->contactSfx + engine->contactVariant, engine->contactForce);
        }
        if (engine->contactSfx == 0x14) {
            if ((engineIndex == 0) && (engine->contactForce > 0x64)) {
                gPlayerHitRival = 1;
                gLastHitVariant = engine->contactVariant;
            }
            if ((engineIndex == 2) && (gPlayerHitRival != 0)) {
                switch (gLastHitVariant) {
                case 0:
                    Sfx_PlayRiderVoiceSlot1((engine->rider * 4) + (gAudioRandom & 1));
                    break;
                case 2:
                    Sfx_PlayRiderVoiceSlot2((engine->rider * 4) + (gAudioRandom & 1));
                    break;
                case 1:
                case 3:
                default:
                    Sfx_PlayRiderVoice(0, (engine->rider * 4) + (gAudioRandom & 1));
                    break;
                }
                gPlayerHitRival = 0;
            }
        } else {
            gPlayerHitRival = 0;
        }
        engine->prevContactSfx = engine->contactSfx;
        engine->contactTimer = 8;
    done:
        engine->contactForce = 0;
    }
    if (engine->contactTimer != 0) {
        engine->contactTimer--;
    }
    if ((engine->prevStagger == 0) && (engineIndex < 2)) {
        if (engine->stagger != 0) {
            if (engine->stagger == 1) {
                Sfx_PlayRiderVoice(engineIndex, (engine->rider * 4) + (gAudioRandom & 1) + 2);
            } else {
                Sfx_PlayRiderVoice(engineIndex, (engine->rider * 4) + (gAudioRandom & 1));
            }
        }
    }
    engine->prevStagger = engine->stagger;
    if (engine->stagger == 2) {
        D_800E7CA4 = 1;
    }
    if ((engine->splash != 0) && (lastFreq < &gEngineFreqs[2])) {
        AUDIO_PRINTF("Audio:Crash player %d\n", engineIndex);
        Sfx_PlayOnChannel(channel + 2, 1, 0x7F);
        Audio_QueueRaceVoice((gAudioRandom % 3) + 0x50, 0xA, 0x50, 0x28);
        engine->splash = 0;
    }
    engine->prevSpeed = engine->speed;
}

/* player 1's craft */
void Sfx_UpdateEngine1(struct S_79B70_0 *engine) {
    if ((gEngine1Off == 0) || (gAudioScene == AUDIO_SCENE_RETIRE)) {
        Sfx_UpdateEngine(engine, 0);
    }
}

/* the second craft: player 2 or the rival nearest to the player */
void Sfx_UpdateEngine2(struct S_79B70_0 *engine) {
    if ((gEngine2Off == 0) || (gAudioScene == AUDIO_SCENE_RETIRE)) {
        switch (gEngine2IsPlayer2) {
        case 0:
            Sfx_UpdateEngine(engine, 2);
            break;
        case 1:
            Sfx_UpdateEngine(engine, 1);
            break;
        }
    }
}


/* resets what is remembered about the dolphin */
void Sfx_InitDolphin(struct DolphinSound *dolphin) {
    dolphin->prevUnderWater = 1;
    dolphin->underWater = 1;
    dolphin->speed = 0;
    dolphin->pan = 0x3F;
    dolphin->cry = 0;
    dolphin->distance = 1.0f;
}

/* the dolphin of course 0: its splashes and cries, by distance and pan */
void Sfx_UpdateDolphin(struct DolphinSound *dolphin) {
    s32 volume;

    if ((gAudioScene == AUDIO_SCENE_RACE) && (gAudioCourse == 0)) {
        if (dolphin->underWater != dolphin->prevUnderWater) {
            if (dolphin->underWater == 1) {
                AUDIO_PRINTF("Dolphin In\n");
                Sfx_PlayOnChannel(5, 9, 0x7F);
            } else {
                AUDIO_PRINTF("Dolphin Out\n");
                Sfx_PlayOnChannel(5, 8, 0x7F);
            }
            dolphin->prevUnderWater = dolphin->underWater;
        }
        if ((dolphin->cry != 0) && (gAudioGameMode == AUDIO_MODE_TOUR)) {
            AUDIO_PRINTF("Dolphin Cry\n");
            Sfx_PlayOnChannel(5, dolphin->cry, 0x7F);
            dolphin->cry = 0;
        }
        if (dolphin->distance > 4.0f) {
            volume = 508.0f / dolphin->distance;
        } else {
            volume = 0x7F;
        }
        SndTask_SendFloat(0x01000500, volume / 127.0f);
        SndTask_SendByte(0x03000500, dolphin->pan);
    }
}

/* loads and starts the sequence with the sound effects, and waits for it. The variation is 0 for the title, the
 * demos and the races of a tour, 1 for the menus, the result and the other kinds of race */
void Audio_LoadSfxSequence(s32 variation) {
    s32 pad;
    s32 message;

    gSequencePlayers[SEQ_PLAYER_SFX].seqVariation[0] = variation;
    SndTask_SendWord(0x82000000, 0);
    SndTask_Flush();
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
}

/* loads and starts sequence 2, the sounds of the ending, in place of the sound effects */
void Audio_LoadEndingSequence(void) {
    s32 message;

    SndTask_SendWord(0x82000200, 0);
    SndTask_Flush();
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
}


/* stops all sound effects */
void Audio_StopSfx(void) {
    SndTask_SendWord(0x83000000, 0);
}


/* fades all sound effects out over 180 updates (no caller) */
void Audio_FadeOutSfxSlowly(void) {
    SndTask_SendWord(0x83000000, 0xB4);
}


/* loads a sequence with its banks, to be started later */
void Audio_PreloadSequence(s32 seqId) {
    SndTask_SendWord(((seqId & 0xFF) << 8) | 0x81000000, 0);
}


/* starts a sequence on the player for jingles */
void Audio_PlayJingle(s32 seqId, s32 fadeTime) {
    SndTask_SendWord(((seqId & 0xFF) << 8) | 0x82010000 | 1, fadeTime);
    SndTask_SendFloat(0x41010000, 0.55f);
}

/* starts a sequence on the player for music; the variation is for the sequence's script */
void Audio_PlayMusicVariation(s32 seqId, s32 fadeTime, s32 variation) {
    gSequencePlayers[SEQ_PLAYER_MUSIC].seqVariation[0] = variation;
    SndTask_SendWord(((seqId & 0xFF) << 8) | 0x82020000 | 1, fadeTime);
    SndTask_SendFloat(0x41020000, 0.55f);
}


/* starts a sequence on the player for music */
void Audio_PlayMusic(s32 seqId, s32 fadeTime) {
    SndTask_SendWord(((seqId & 0xFF) << 8) | 0x82020000 | 1, fadeTime);
    SndTask_SendFloat(0x41020000, 0.55f);
}


/* starts a sequence on the player for fanfares */
void Audio_PlayFanfare(s32 seqId, s32 fadeTime) {
    SndTask_SendWord(((seqId & 0xFF) << 8) | 0x82030000 | 1, fadeTime);
    SndTask_SendFloat(0x41030000, 0.7f);
}


/* fades out the player for fanfares */
void Audio_FadeOutFanfare(s32 fadeTime) {
    SndTask_SendWord(0x83030000, fadeTime);
}


/* fades out the player for sound effects */
void Audio_FadeOutSfx(s32 fadeTime) {
    SndTask_SendWord(0x83000000, fadeTime);
}


/* fades out the player for jingles */
void Audio_FadeOutJingle(s32 fadeTime) {
    SndTask_SendWord(0x83010000, fadeTime);
}


/* fades out the player for music */
void Audio_FadeOutMusic(s32 fadeTime) {
    SndTask_SendWord(0x83020000, fadeTime);
}


/* stops all four players */
void Audio_StopAll(void) {
    s32 playerIndex;

    playerIndex = 0;
    do {
        SndTask_SendWord(((playerIndex & 0xFF) << 0x10) | 0x83000000, 0);
        playerIndex += 1;
    } while (playerIndex != 4);
}


/* ends the muting of a pause */
void Audio_UnmuteAll(void) {
    SndTask_SendWord(0xF2000000, 0);
}


/* resets the audio driver with another preset, and waits until that is done: 0 for the menus, the course plus 1
 * for a race, 10 for the ending */
void Audio_ChangePreset(s32 presetId) {
    s32 message;

    osRecvMesg(gAudioResetQueue, &message, 0);
    AUDIO_PRINTF("Error : Queue is not empty ( %x ) \n", message);
    osSendMesg(gSndPresetQueue, presetId, 0);
    osRecvMesg(gAudioResetQueue, &message, 1);
    if (message != presetId) {
        AUDIO_PRINTF("specchg error\n");
        osRecvMesg(gAudioResetQueue, &message, 1);
    }
    AUDIO_PRINTF("End SpecChange\n");
}

/* sets the pitch of all channels of the music (no caller) */
void Audio_SetMusicFreqScale(f32 pitchScale) {
    struct AudChannel *channel;
    s32 i;

    if (gSequencePlayers[SEQ_PLAYER_MUSIC].enabled) {
        for (i = 0; i < 16; i++) {
            channel = gSequencePlayers[SEQ_PLAYER_MUSIC].channels[i];
            if (channel != &gSndNoChannel) {
                channel->frequencyScale = pitchScale;
            }
        }
    }
}

/* sets the volume of all channels of the music (no caller) */
void Audio_SetMusicVolumeScale(f32 volumeScale) {
    struct AudChannel *channel;
    s32 i;

    if (gSequencePlayers[SEQ_PLAYER_MUSIC].enabled) {
        for (i = 0; i < 16; i++) {
            channel = gSequencePlayers[SEQ_PLAYER_MUSIC].channels[i];
            if (channel != &gSndNoChannel) {
                channel->volumeScale = volumeScale;
            }
        }
    }
}

/* has the music's samples decoded with other predictors, at half the volume (no caller) */
void Audio_SetMusicBookOffset(s32 bookChoice) {
    struct AudChannel *channel;
    s32 i;

    for (i = 0; i < 16; i++) {
        channel = gSequencePlayers[SEQ_PLAYER_MUSIC].channels[i];
        if (channel != &gSndNoChannel) {
            channel->bookChoice = bookChoice;
        }
        channel->volumeScale = 0.5f;
    }
}



/* a craft comes under a roof: strong reverb for its sounds. side is 0 or 1; it counts only with two players */
void Sfx_EnterEcho(s32 side) {
    if (gEchoOn == 0) {
        gSavedReverbGain = gSndEchoes.reverb1Gain;
        if (gAudioCourse == 3) {
            gSndEchoes.reverb1Gain = 0x61FF;
        } else {
            gSndEchoes.reverb1Gain = 0x5FFF;
        }
        gEchoOn = 1;
    }
    if (gAudioGameMode != AUDIO_MODE_VS) {
        SndTask_SendByte(0x05000000, 0x66);
        SndTask_SendByte(0x05000200, 0x66);
        SndTask_SendByte(0x05000300, 0x66);
        SndTask_SendByte(0x05000500, 0x66);
        return;
    }
    if (side == 0) {
        SndTask_SendByte(0x05000000, 0x66);
        SndTask_SendByte(0x05000200, 0x66);
        gPlayerEchoOn[0] = 1;
        return;
    }
    SndTask_SendByte(0x05000300, 0x66);
    SndTask_SendByte(0x05000500, 0x66);
    gPlayerEchoOn[1] = 1;
}

/* a craft comes out again */
void Sfx_LeaveEcho(s32 side) {
    if (gEchoOn != 0) {
        if (gAudioGameMode != AUDIO_MODE_VS) {
            SndTask_SendByte(0x05000000, 0x10);
            SndTask_SendByte(0x05000200, 0x10);
            SndTask_SendByte(0x05000300, 0x10);
            SndTask_SendByte(0x05000500, 0x10);
            gEchoOn = 0;
        } else {
            if (side == 0) {
                SndTask_SendByte(0x05000000, 0x10);
                SndTask_SendByte(0x05000200, 0x10);
                gPlayerEchoOn[0] = 0;
            } else {
                SndTask_SendByte(0x05000300, 0x10);
                SndTask_SendByte(0x05000500, 0x10);
                gPlayerEchoOn[1] = 0;
            }
            gEchoOn = gPlayerEchoOn[0] + gPlayerEchoOn[1];
        }
        if (gEchoOn == 0) {
            gSndEchoes.reverb1Gain = gSavedReverbGain;
        }
    }
}


/* the barrier of course 3 opens */
void Sfx_PlayBarrier(void) {
    SndTask_SendByte(0x06000700, 0x10);
    Audio_PlayEvent(AUDIO_EVENT_CURSOR_MOVED, 0);
}


/* starts the helicopter of course 5; it stops by itself when its distance is no longer set */
void Sfx_StartHelicopter(void) {
    gLoopSfxTimer = 5;
    SndTask_SendByte(0x06000700, 0x11);
}


/* stops the helicopter, or whatever loop the scenery channel plays */
void Sfx_StopHelicopter(void) {
    gLoopSfxTimer = 0;
    SndTask_SendByte(0x06000700, -1);
    SndTask_SendByte(0x06000704, -1);
}

/* each frame: volume by the distance, and quieter for a player in the echo. approach sets one of two pitches;
 * the only caller always passes 0 */
void Sfx_SetHelicopterDistance(f32 distance, f32 approach) {
    f32 volume;
    s8 pan;

    if (gLoopSfxTimer != 0) {
        if (distance >= 256.0f) {
            volume = 0.0f;
        } else if (distance <= 48.0f) {
            volume = 1.0f;
        } else {
            volume = (256.0f - distance) / 208.0f;
        }
        if (gAudioGameMode != AUDIO_MODE_VS) {
            if (gEchoOn != 0) {
                volume *= 0.3f;
            }
            SndTask_SendFloat(0x01000700, volume);
        } else {
            switch (gPlayerEchoOn[0] + (gPlayerEchoOn[1] * 2)) {
            case 1:
                pan = 0x20;
                volume *= 0.8f;
                break;
            case 2:
                pan = 0x60;
                volume *= 0.8f;
                break;
            case 3:
                volume *= 0.3f;
                /* fallthrough */
            case 0:
            default:
                pan = 0x40;
                break;
            }
            SndTask_SendByte(0x03000700, pan);
        }
        SndTask_SendFloat(0x01000700, volume);
        if (approach > 0.0f) {
            SndTask_SendFloat(0x04000700, 1.0f);
        } else {
            SndTask_SendFloat(0x04000700, 0.96f);
        }
        gLoopSfxTimer = 5;
        return;
    }
    Sfx_StopHelicopter();
}


/* the animals on the water of course 4 are startled and move off */
void Sfx_StartFlock(void) {
    if (gAudioScene == AUDIO_SCENE_RACE) {
        gLoopSfxTimer = 5;
        SndTask_SendByte(0x06000700, 0x12);
    }
}


/* stops their sound */
void Sfx_StopFlock(void) {
    Sfx_StopHelicopter();
}


/* each frame: their volume, by the distance of the nearest */
void Sfx_SetFlockDistance(f32 distance) {
    f32 volume;

    if (gLoopSfxTimer != 0) {
        if (distance >= 50.0f) {
            volume = 0.0f;
        } else if (distance <= 2.0f) {
            volume = 1.0f;
        } else {
            volume = (50.0f - distance) / 48.0f;
        }
        SndTask_SendFloat(0x01000700, volume);
        gLoopSfxTimer = 5;
        return;
    }
    Sfx_StopFlock();
}

/* a reaction of the crowd. 0 to 2 are the strengths of a cheer in the version for this kind of race */
void Sfx_PlayCrowd(s32 reaction) {
    if (gCrowdSfxBase != 0xFF) {
        switch (reaction) {
        case 0:
        case 1:
        case 2:
            SndTask_SendByte(0x06000B00, gCrowdSfxBase + reaction);
            break;
        default:
            SndTask_SendByte(0x06000B00, reaction);
            break;
        }
    }
}


/* stops all sounds that go on by themselves */
void Sfx_StopHelicopterAndEngines(void) {
    Sfx_StopHelicopter();
    Sfx_StopEngine1();
    Sfx_StopEngine2();
}

/* the game is about to leave a screen: fades out what the next one does not go on with */
void Audio_FadeOutScene(s32 nextScene) {
    AUDIO_PRINTF("AudioSyncFadeO: Now %d  -> %d\n", gAudioScene, nextScene);
    gMusicStartTimer = 0;
    gFanfareTimer = 0;
    gFinalLapMusicTimer = 0;
    if (gAudioScene == AUDIO_SCENE_RACE) {
        Sfx_StopHelicopterAndEngines();
        SndTask_SendFloat(0x01000200, 0.0f);
        SndTask_SendFloat(0x01000500, 0.0f);
        SndTask_SendFloat(0x01000700, 0.0f);
        if ((nextScene != AUDIO_SCENE_RETIRE) && (nextScene != AUDIO_SCENE_GOAL)) {
            SndTask_SendFloat(0x01000C00, 0.0f);
        }
        Sfx_LeaveEcho(0);
        if (gAudioGameMode == AUDIO_MODE_VS) {
            Sfx_LeaveEcho(1);
        }
    }
    if ((nextScene == gAudioScene) && ((nextScene == AUDIO_SCENE_MODE_SELECT) || (nextScene == AUDIO_SCENE_COURSE_SELECT))) {
        return;
    }
    gMenuVoiceTimer = 0;
    gCurrentVoice.timer = 0;
    gQueuedVoice.timer = 0;
    gQueuedVoice.delay = 0;
    switch (nextScene) {
    case AUDIO_SCENE_TITLE:
        gAudioDemo = 0;
        Audio_FadeOutJingle(0xA0);
        Audio_FadeOutMusic(0xA0);
        Audio_FadeOutFanfare(0xA0);
        break;
    case AUDIO_SCENE_OPTIONS:
        if (gAudioScene == AUDIO_SCENE_TITLE) {
            Audio_FadeOutJingle(0xA0);
        }
        if (gMusicSeqId != 0x18) {
            Audio_FadeOutMusic(0xA0);
        }
        break;
    case AUDIO_SCENE_MODE_SELECT:
        if (gAudioScene != AUDIO_SCENE_COURSE_SELECT) {
            Audio_FadeOutJingle(0xA0);
            Audio_FadeOutMusic(0xA0);
            Audio_FadeOutFanfare(0xA0);
        }
        break;
    case AUDIO_SCENE_DEMO:
        Audio_FadeOutMusic(0xA0);
        Audio_FadeOutFanfare(0xA0);
        break;
    case AUDIO_SCENE_RESULT:
        if (gAudioRank == 4) {
            Audio_FadeOutMusic(0x140);
        }
        break;
    case AUDIO_SCENE_GAME_OVER:
        Audio_FadeOutFanfare(0x46);
        Audio_FadeOutMusic(0xA);
        break;
    case AUDIO_SCENE_RACE:
        Audio_FadeOutSfx(0x8C);
        Audio_FadeOutJingle(0x8C);
        break;
    case AUDIO_SCENE_COURSE_SELECT:
        if (gAudioScene != AUDIO_SCENE_MODE_SELECT) {
            Audio_FadeOutJingle(0xA0);
            Audio_FadeOutMusic(0xA0);
            Audio_FadeOutFanfare(0xA0);
        }
        break;
    case AUDIO_SCENE_ENDING:
        Audio_FadeOutSfx(0x258);
        Audio_FadeOutJingle(0x258);
        Audio_FadeOutMusic(0x258);
        Audio_FadeOutFanfare(0x258);
        break;
    case AUDIO_SCENE_AFTER_GAME_OVER:
        if (gAudioScene == AUDIO_SCENE_GAME_OVER) {
            Audio_FadeOutSfx(0x12C);
            Audio_FadeOutJingle(0x12C);
            Audio_FadeOutMusic(0x12C);
            Audio_FadeOutFanfare(0x12C);
        }
        break;
    }
}

/* the game has come to another screen: sets up its sounds, music and voices. The argument depends on the scene:
 * the course for a race, the rank for a result, the kind of game for the mode menu */
void Audio_SetScene(s32 scene, s32 arg) {
    s32 previous;
    s32 voice;

    AUDIO_PRINTF("AudioSceneSetup: Now %d  -> %d\n", gAudioScene, scene);
    gPitchDropTimer = 0;
    gMusicStartTimer = 0;
    gFanfareTimer = 0;
    gFirstCornerTimer = 0;
    gAudioRaceStarted = 0;
    gFinalLapMusicTimer = 0;
    gFinalLapPlayed = 0;
    gAudioRaceOver = 0;
    gWrongWayTimer = 0;
    gWrongWayCount = 0;
    gQueuedVoice.timer = 0;
    gQueuedVoice.delay = 0;
    gDolphinCryTimer = 0;
    Audio_UnmuteAll();
    if ((scene == gAudioScene) && ((scene == AUDIO_SCENE_MODE_SELECT) || (scene == AUDIO_SCENE_COURSE_SELECT))) {
        return;
    }
    previous = gAudioScene;
    gAudioScene = scene;
    gEngine1Off = 1;
    gEngine2Off = 1;
    switch (scene) {
    case AUDIO_SCENE_TITLE:
        AUDIO_PRINTF("Audio: Scene : Title\n");
        Audio_StopAll();
        if (previous != AUDIO_SCENE_TITLE) {
            Audio_ChangePreset(0);
        }
        SndTask_SendByte(0x46010000, 0x12);
        Audio_LoadSfxSequence(0);
        SndTask_SendByte(0x03000000, 0x40);
        SndTask_SendByte(0x03000100, 0x40);
        SndTask_SendByte(0x03000200, 0x40);
        SndTask_SendByte(0x03000300, 0x40);
        SndTask_SendByte(0x03000400, 0x40);
        SndTask_SendByte(0x03000500, 0x40);
        Audio_PlayJingle(3, 0);
        SndTask_SendFloat(0x01000200, 0.0f);
        SndTask_SendFloat(0x01000500, 0.0f);
        gEngine2IsPlayer2 = 0;
        gCrowdSfxBase = 0xFF;
        gAudioGameMode = AUDIO_MODE_TOUR;
        gAudioCourse = 0;
        gMusicSeqId = 3;
        Sfx_ResetRival();
        break;
    case AUDIO_SCENE_OPTIONS:
        if (gMusicSeqId != 0x18) {
            Audio_PlayMusic(0x18, 0x28);
            gMusicSeqId = 0x18;
        }
        break;
    case AUDIO_SCENE_MODE_SELECT:
        AUDIO_PRINTF("Audio: Scene : M-Select (%d)\n", arg);
        if (previous != AUDIO_SCENE_COURSE_SELECT) {
            Audio_StopSfx();
            Audio_LoadSfxSequence(1);
            Audio_FadeOutFanfare(0xA0);
            Audio_PlayMusic(4, 0x50);
            SndTask_SendFloat(0x01000200, 0.0f);
            SndTask_SendFloat(0x01000500, 0.0f);
            SndTask_SendFloat(0x01000700, 0.0f);
            gCrowdSfxBase = 0xFF;
            gAudioGameMode = arg;
        }
        Audio_QueueMenuVoice(0xD, 0xA);
        break;
    case AUDIO_SCENE_COURSE_SELECT:
        AUDIO_PRINTF("Audio: Scene : C-Select (%d)\n", arg);
        if (previous != AUDIO_SCENE_MODE_SELECT) {
            Audio_StopSfx();
            Audio_LoadSfxSequence(1);
            Audio_PlayMusic(4, 0x50);
            gCrowdSfxBase = 0xFF;
        }
        Audio_QueueMenuVoice(0xC, 0xF);
        break;
    case AUDIO_SCENE_DEMO:
        AUDIO_PRINTF("Audio: Scene : Demo\n");
        Audio_StopSfx();
        Audio_LoadSfxSequence(0);
        Audio_FadeOutMusic(0);
        Audio_FadeOutFanfare(0);
        SndTask_SendByte(0x03000000, 0x40);
        SndTask_SendByte(0x03000100, 0x40);
        SndTask_SendByte(0x03000200, 0x40);
        SndTask_SendByte(0x03000300, 0x40);
        SndTask_SendByte(0x03000400, 0x40);
        SndTask_SendByte(0x03000500, 0x40);
        SndTask_SendFloat(0x02000000, 0.0f);
        SndTask_SendFloat(0x02000300, 0.0f);
        SndTask_SendFloat(0x01000200, 0.0f);
        SndTask_SendFloat(0x01000500, 0.0f);
        SndTask_SendFloat(0x01000700, 0.0f);
        gEngine2IsPlayer2 = 0;
        gCrowdSfxBase = 0xFF;
        Sfx_ResetRival();
        if (arg == 1) {
            Audio_PlayEvent(AUDIO_EVENT_DEMO_COURSE_1, 0);
            Audio_QueueMenuVoice(0x11, 0x50);
            Audio_PlayJingle(0x19, 0xA);
        } else {
            Audio_QueueMenuVoice(arg + 0x10, 0x14);
            Audio_PlayJingle(5, 0xA);
        }
        break;
    case AUDIO_SCENE_RESULT:
        AUDIO_PRINTF("Audio: Scene : Result (RANK %d)\n", arg);
        Audio_StopSfx();
        if (gAudioRank == 4) {
            Audio_PlayJingle(0x16, 0x28);
        }
        Audio_LoadSfxSequence(1);
        if (gAudioGameMode == AUDIO_MODE_TOUR) {
            if ((arg == 0) && (gAudioRank != 5)) {
                Audio_QueuePriorityVoice(gAudioRank + 0x56, 0x28);
            } else {
                Audio_QueuePriorityVoice(0x5B, 0x28);
            }
        }
        break;
    case AUDIO_SCENE_RETIRE:
        AUDIO_PRINTF("Audio: Scene : Retire\n");
        SndTask_FadeOut(SEQ_PLAYER_MUSIC, 0xF0);
        gPitchDropTimer = 0x50;
        if ((gAudioCourse == 0) && (gAudioGameMode == AUDIO_MODE_TOUR)) {
            SndTask_SendFloat(0x01000C00, 0.0f);
        }
        gAudioRank = 4;
        break;
    case AUDIO_SCENE_GAME_OVER:
        AUDIO_PRINTF("Audio: Scene : Game Over\n");
        Audio_PlayJingle(0x17, 0xA);
        Audio_QueuePriorityVoice(0x1F, 0x46);
        break;
    case AUDIO_SCENE_RACE:
        Audio_ChangePreset(arg + 1);
        gHitSfxBase1C = gCourseHitSfx1C[arg];
        gHitSfxBase40 = gCourseHitSfx40[arg];
        gHitSfxBase41 = gCourseHitSfx41[arg];
        gAudioCourse = arg;
        switch (gAudioGameMode) {
        case AUDIO_MODE_TOUR:
            AUDIO_PRINTF("Audio: Scene : Tour (%d)\n", arg);
            Audio_StopSfx();
            Audio_LoadSfxSequence(0);
            gEngine2IsPlayer2 = 0;
            gCrowdSfxBase = 8;
            SndTask_SendByte(0x03000000, 0x40);
            SndTask_SendByte(0x03000100, 0x40);
            SndTask_SendByte(0x03000200, 0x40);
            SndTask_SendByte(0x03000300, 0x40);
            SndTask_SendByte(0x03000400, 0x40);
            SndTask_SendByte(0x03000500, 0x40);
            if (gMusicEnabled != 0) {
                gMusicSeqId = arg + 6;
                Audio_PreloadSequence(gMusicSeqId);
            }
            if (arg == 0) {
                SndTask_SendFloat(0x02000300, 0.0f);
                SndTask_SendFloat(0x02000500, 100.0f / 127.0f);
                gMusicStartTimer = 8;
                gCrowdSfxBase = 0;
            } else {
                Sfx_PlayCrowd(0x10);
                Sfx_ResetRival();
                voice = (arg == 7) ? 9 : arg;
                Audio_QueuePriorityVoice(voice, 0xF);
            }
            break;
        case AUDIO_MODE_VS:
            AUDIO_PRINTF("Audio: Scene : VS (%d)\n", arg);
            Audio_StopSfx();
            Audio_LoadSfxSequence(1);
            gEngine2IsPlayer2 = 1;
            gCrowdSfxBase = 4;
            SndTask_SendByte(0x03000000, 0);
            SndTask_SendByte(0x03000100, 0);
            SndTask_SendByte(0x03000200, 0);
            SndTask_SendByte(0x03000300, 0x7F);
            SndTask_SendByte(0x03000400, 0x7F);
            SndTask_SendByte(0x03000500, 0x7F);
            SndTask_SendFloat(0x02000300, 60.0f / 127.0f);
            Sfx_PlayCrowd(2);
            if (gMusicEnabled != 0) {
                gMusicSeqId = arg + 6;
                Audio_PreloadSequence(gMusicSeqId);
            }
            break;
        case AUDIO_MODE_TIME_ATTACK:
            AUDIO_PRINTF("Audio: Scene : TimeAttack (%d)\n", arg);
            Audio_StopSfx();
            Audio_LoadSfxSequence(1);
            gEngine2IsPlayer2 = 0;
            gCrowdSfxBase = 0;
            SndTask_SendFloat(0x02000300, 0.0f);
            if (arg == 0) {
                SndTask_SendFloat(0x02000500, 100.0f / 127.0f);
                gMusicStartTimer = 8;
            } else {
                SndTask_SendFloat(0x02000500, 0.0f);
            }
            Sfx_PlayCrowd(2);
            if (gMusicEnabled != 0) {
                gMusicSeqId = arg + 6;
                Audio_PreloadSequence(gMusicSeqId);
            }
            break;
        case AUDIO_MODE_SCORE_ATTACK:
            AUDIO_PRINTF("Audio: Scene : ScoreAttack (%d)\n", arg);
            Audio_StopSfx();
            Audio_LoadSfxSequence(1);
            gEngine2IsPlayer2 = 0;
            gCrowdSfxBase = 4;
            SndTask_SendFloat(0x02000300, 0.0f);
            if (arg == 0) {
                SndTask_SendFloat(0x02000500, 100.0f / 127.0f);
            } else {
                SndTask_SendFloat(0x02000500, 0.0f);
            }
            Sfx_PlayCrowd(2);
            if (gMusicEnabled != 0) {
                gMusicSeqId = arg + 6;
                Audio_PreloadSequence(gMusicSeqId);
            }
            break;
        default:
            AUDIO_PRINTF("Audio: Scene : Mode-undefined[%d]\n", gAudioGameMode);
            break;
        }
        Audio_PreloadSequence(0x1A);
        break;
    case AUDIO_SCENE_GOAL:
        gCrowdSfxBase = 0xFF;
        gAudioRaceOver = 1;
        SndTask_SendFloat(0x02000000, 0.0f);
        SndTask_SendFloat(0x02000300, 0.0f);
        SndTask_SendFloat(0x01000200, 0.0f);
        SndTask_SendFloat(0x01000500, 0.0f);
        SndTask_SendFloat(0x01000700, 0.0f);
        SndTask_FadeOut(SEQ_PLAYER_MUSIC, 0x3C);
        switch (gAudioGameMode) {
        case AUDIO_MODE_TOUR:
            arg--;
            gMusicSeqId = arg + 0xF;
            Audio_PlayVoice(0xE, 0x7E, 0x14);
            Audio_PlayVoice(0xE, 0x7E, 0x14);
            switch (arg) {
            case 0:
                if (gAudioPlayer1.missedAny == 0) {
                    Audio_PlayVoice(0x10, 0x7F, 0x14);
                } else {
                    Audio_QueuePriorityVoice(0xF, 0x28);
                }
                gFanfareTimer = 0x1E;
                break;
            case 4:
                Audio_PlayVoice((gAudioRandom & 1) + 0x14, 0x7F, 0x14);
                gMusicSeqId = 0x1B;
                gFanfareTimer = 0x1E;
                arg = 5;
                break;
            default:
                Audio_QueuePriorityVoice(arg + 0x10, 0x28);
                gFanfareTimer = 0x14;
                break;
            }
            gCrowdSfxBase = 8;
            Sfx_PlayCrowd(0xF);
            break;
        case AUDIO_MODE_TIME_ATTACK:
        case AUDIO_MODE_SCORE_ATTACK:
            if (!(arg & 1)) {
                AUDIO_PRINTF("Audio : ATTACK or SCORE : NEW RECORD.\n");
                gMusicSeqId = 0x14;
                Audio_PlayPriorityVoice(0x16);
                if (gAudioGameMode == AUDIO_MODE_SCORE_ATTACK) {
                    gFanfareTimer = 0xF;
                } else {
                    gFanfareTimer = 2;
                }
            } else {
                AUDIO_PRINTF("Audio : ATTACK : NORMAL RECORD.\n");
                gMusicSeqId = 0x11;
                Audio_PlayPriorityVoice(0x14);
                gFanfareTimer = 0x1E;
            }
            if ((arg & 0x80) == 0x80) {
                AUDIO_PRINTF("Audio Nice! You got dolphin.\n");
                gDolphinCryTimer = 0xA0;
            }
            break;
        case AUDIO_MODE_VS:
            AUDIO_PRINTF("Audio:VSGOAL: 1P rank %d,2P rank %d\n", gAudioPlayer1.rank, gAudioPlayer2.rank);
            AUDIO_PRINTF("Audio:VSGOAL: 1P miss %d,2P miss %d\n", gAudioPlayer1.missedAny, gAudioPlayer2.missedAny);
            gMusicSeqId = 0x15;
            if (((gAudioPlayer1.rank == 0) && (gAudioPlayer1.missedAny == 0)) || ((gAudioPlayer2.rank == 0) && (gAudioPlayer2.missedAny == 0))) {
                Audio_PlayPriorityVoice(0x10);
            } else {
                Audio_PlayPriorityVoice(0xE);
            }
            gFanfareTimer = 0xA;
            break;
        }
        AUDIO_PRINTF("Audio: Scene : Goal (%d)\n", arg);
        gAudioRank = arg;
        Audio_PreloadSequence(gMusicSeqId);
        break;
    case AUDIO_SCENE_RELOAD_SFX:
        SndTask_SendByte(0x46010000, 0x12);
        Audio_LoadSfxSequence(0);
        break;
    case AUDIO_SCENE_ENDING:
        AUDIO_PRINTF("Audio: Scene : ENDING\n");
        Audio_StopAll();
        Audio_ChangePreset(0xA);
        switch (gDifficulty) {
        case 0:
        case 1:
            if (arg == 4) {
                gEndingMusicKind = 2;
            } else {
                gEndingMusicKind = 1;
            }
            break;
        case 2:
            gEndingMusicKind = 0;
            break;
        }
        Audio_LoadEndingSequence();
        D_801D7E18 = 0;
        gEndingFrame = 0;
        gAudioRank = arg - 1;
        Audio_PreloadSequence(0x1C);
        break;
    case AUDIO_SCENE_AFTER_GAME_OVER:
        if (previous == AUDIO_SCENE_GAME_OVER) {
            Audio_StopAll();
            Audio_LoadSfxSequence(0);
            Audio_PlayJingle(0x16, 0x28);
        }
        break;
    case AUDIO_SCENE_SILENCE:
        Audio_StopAll();
        break;
    default:
        AUDIO_PRINTF("Audio: Scene : Scene-undefined [%d]\n", scene);
        break;
    }
    if ((gAudioScene == AUDIO_SCENE_RACE) || (gAudioScene == AUDIO_SCENE_GOAL) || (gAudioScene == AUDIO_SCENE_ENDING) || (gAudioScene == AUDIO_SCENE_TITLE)) {
        SndTask_SendByte(0x06000C05, 0);
    } else {
        SndTask_SendByte(0x06000C05, 1);
    }
}

/* loads and starts sequence 1 in place of the sound effects (no caller) */
void func_800C2EEC(void) {
    s32 message;

    Audio_StopSfx();
    SndTask_SendWord(0x82000100, 0);
    SndTask_Flush();
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
    osRecvMesg(gAudioTaskStartQueue, &message, 1);
}

/* sets three script variables of the engine's channel (no caller) */
void func_800C2F60(s32 value1, s32 value2, s32 value0) {
    SndTask_SendByte(0x06000002, value2);
    SndTask_SendByte(0x06000001, value1);
    SndTask_SendByte(0x06000000, value0);
}


/* sends the same command as Sfx_StopEngine1, without noting that the engine is off (no caller) */
void func_800C2FB4(void) {
    SndTask_SendByte(0x06000004, -1);
}


/* sets stereo, headphones or mono, and has it announced */
void Audio_SetSoundMode(s32 soundMode) {
    SndTask_SendWord(0xF0000000, soundMode);
    Audio_PlayMenuVoice(soundMode + 0x1A);
}


/* sets stereo, headphones or mono */
void Audio_SetSoundModeSilently(s32 soundMode) {
    SndTask_SendWord(0xF0000000, soundMode);
}


/* lets races have music */
void Audio_EnableMusic(void) {
    gMusicEnabled = 1;
}


/* races have no music from now on */
void Audio_DisableMusic(void) {
    gMusicEnabled = 0;
}


/* plays a piece of music from the list in the options, or stops it for 0 */
void Audio_PlaySoundTest(s32 number) {
    if (number > 0) {
        Audio_FadeOutJingle(0x40);
        Audio_FadeOutMusic(0x40);
        Audio_PlayMusicVariation(number + 2, 0x40, 0);
    } else if (number == 0) {
        Audio_FadeOutMusic(0x100);
    }
    gMusicSeqId = number + 2;
}


/* plays sequence 0x13 when the player has given up */
void Audio_PlayRetireFanfare(void) {
    if (gAudioScene == AUDIO_SCENE_RETIRE) {
        Audio_FadeOutJingle(0);
        Audio_PlayFanfare(0x13, 0);
    }
}


/* plays sequence 0x16 for the menu after giving up */
void Audio_PlayRetireJingle(void) {
    if (gAudioScene == AUDIO_SCENE_RETIRE) {
        Audio_PlayJingle(0x16, 0x28);
    }
}

/* gives the riders' voices the reverb of the place where player 1 is */
void Sfx_SetRiderVoiceReverb(void) {
    if (gPlayerEchoOn[0] == 1) {
        SndTask_SendByte(0x05000A00, 0x66);
    } else {
        SndTask_SendByte(0x05000A00, 0x20);
    }
}

/* a rider cries out: side 0 player 1, 1 player 2 */
void Sfx_PlayRiderVoice(s32 side, s32 voice) {
    s32 slot;

    switch (side) {
    case 0:
        slot = (gAudioGameMode == AUDIO_MODE_VS) ? 1 : 0;
        Sfx_SetRiderVoiceReverb();
        SndTask_SendByte((slot & 0xFF) | 0x06000A00, voice);
        break;
    case 1:
        if (gPlayerEchoOn[1] == 1) {
            SndTask_SendByte(0x05000A00, 0x66);
        } else {
            SndTask_SendByte(0x05000A00, 0x20);
        }
        SndTask_SendByte(0x06000A02, voice);
        break;
    }
}


/* the same through script variable 1 */
void Sfx_PlayRiderVoiceSlot1(s32 voice) {
    Sfx_SetRiderVoiceReverb();
    SndTask_SendByte(0x06000A01, voice);
}


/* the same through script variable 2 */
void Sfx_PlayRiderVoiceSlot2(s32 voice) {
    Sfx_SetRiderVoiceReverb();
    SndTask_SendByte(0x06000A02, voice);
}

/* the announcer says something, unless something more important is being said: then the time that this still takes
 * is returned */
s32 Audio_PlayVoice(s32 voice, s32 priority, s32 time) {
    if ((gCurrentVoice.timer != 0) && (priority < gCurrentVoice.priority)) {
        return gCurrentVoice.timer;
    }
    AUDIO_PRINTF("Audio: Voice %d is ejected by Voice %d:(prio %d)\n", gCurrentVoice.voice, voice, priority);
    AUDIO_PRINTF("Audio: Voice Start %d (prio %d, time %d)\n", voice, priority, time);
    SndTask_SendByte(0x06000C00, voice);
    gCurrentVoice.voice = voice;
    gCurrentVoice.priority = priority;
    gCurrentVoice.timer = time;
    return 0;
}


/* the same during a race, but not on course 0; when the voice before is nearly over, this one waits for it */
void Audio_PlayRaceVoice(s32 voice, s32 priority, s32 time) {
    s32 timeLeft;

    if ((gAudioCourse != 0) && (gAudioScene == AUDIO_SCENE_RACE)) {
        timeLeft = Audio_PlayVoice(voice, priority, time);
        if ((timeLeft != 0) && (timeLeft < 5)) {
            Audio_QueueRaceVoice(voice, timeLeft, priority, time);
        }
    }
}

/* has the announcer say something after a delay, unless something more important waits already */
void Audio_QueueVoice(s32 voice, s32 delay, s32 priority, s32 time) {
    if ((gQueuedVoice.timer == 0) || (priority >= gQueuedVoice.priority)) {
        gQueuedVoice.voice = voice;
        gQueuedVoice.priority = priority;
        gQueuedVoice.delay = delay;
        gQueuedVoice.timer = time;
    }
}


/* the same during a race, but not on course 0 */
void Audio_QueueRaceVoice(s32 voice, s32 delay, s32 priority, s32 time) {
    if ((gAudioCourse != 0) && (gAudioScene == AUDIO_SCENE_RACE)) {
        Audio_QueueVoice(voice, delay, priority, time);
    }
}


/* Audio_PlayVoice in the stunt mode only */
void Audio_PlayScoreAttackVoice(s32 voice, s32 priority, s32 time) {
    s32 timeLeft;

    if (gAudioGameMode == AUDIO_MODE_SCORE_ATTACK) {
        timeLeft = Audio_PlayVoice(voice, priority, time);
        if ((timeLeft != 0) && (timeLeft < 5)) {
            Audio_QueueRaceVoice(voice, timeLeft, priority, time);
        }
    }
}


/* Audio_QueueVoice in the stunt mode only */
void Audio_QueueScoreAttackVoice(s32 voice, s32 delay, s32 priority, s32 time) {
    if (gAudioGameMode == AUDIO_MODE_SCORE_ATTACK) {
        Audio_QueueVoice(voice, delay, priority, time);
    }
}

/* counts down the voice that is heard and the one that waits */
void Audio_UpdateVoices(void) {
    if (gQueuedVoice.delay != 0) {
        gQueuedVoice.delay--;
        if (gQueuedVoice.delay == 0) {
            gQueuedVoice.timer = Audio_PlayVoice(gQueuedVoice.voice, gQueuedVoice.priority, gQueuedVoice.timer);
        }
    }
    if (gCurrentVoice.timer != 0) {
        gCurrentVoice.timer--;
    }
}

/* the announcer says something of high priority */
void Audio_PlayPriorityVoice(s32 voice) {
    Audio_PlayVoice(voice, 0x7D, 0xA);
}

/* the same after a delay */
void Audio_QueuePriorityVoice(s32 voice, s32 delay) {
    Audio_QueueVoice(voice, delay, 0x7D, 0xA);
}

/* a stunt has succeeded: the announcer praises it and the crowd cheers */
void Audio_PlayNiceAction(void) {
    s32 variant;

    if (gAudioRaceOver == 0) {
        variant = gAudioRandom & 3;
        AUDIO_PRINTF("NiceAction rand=%d\n", variant);
        Audio_PlayScoreAttackVoice(variant + 0x6C, 0x20, 0x1E);
        if (gAudioRandom & 1) {
            Sfx_PlayCrowd(1);
        } else {
            Sfx_PlayCrowd(0);
        }
    }
}

/* the same for a jump */
void Audio_PlayNiceJump(void) {
    s32 variant;

    if (gAudioRaceOver == 0) {
        variant = gAudioRandom % 3;
        AUDIO_PRINTF("NiceJump rand=%d\n", variant);
        Audio_PlayScoreAttackVoice(variant + 0x66, 0x20, 0x1E);
        if (gAudioRandom & 1) {
            Sfx_PlayCrowd(0x13);
        } else {
            Sfx_PlayCrowd(2);
        }
    }
}

s8 gCourseRingCounts[9] = { 0xB, 0xC, 9, 0xF, 0x10, 0x10, 0xE, 0xA, 0xE };

/* a ring was passed: its sound rises with the number of rings in a row, and the announcer notices 4, 8, 12 and all
 * rings of the course */
void Audio_PlayRing(s32 ringCount) {
    SndTask_SendByte(0x06000F01, ringCount);
    SndTask_SendByte(0x06000F00, 0x25);
    if (ringCount == 4) {
        Audio_QueueScoreAttackVoice(0x64, 0x14, 0x10, 0xA);
    }
    if (ringCount == 8) {
        Audio_QueueScoreAttackVoice(0x69, 0x14, 0x12, 0xA);
    }
    if (ringCount == 0xC) {
        Audio_QueueScoreAttackVoice(0x6A, 0x14, 0x14, 0x14);
    }
    if (ringCount == gCourseRingCounts[gAudioCourse]) {
        Audio_QueueScoreAttackVoice(0x6B, 0x14, 0x20, 0x1E);
    }
}


/* the power has changed: at the highest level there is a sound, and the announcer says so */
void Audio_PlayMaxPower(s32 power) {
    if ((gAudioCourse != 0) && (gAudioGameMode != AUDIO_MODE_SCORE_ATTACK)) {
        if (power == 5) {
            SndTask_SendByte(0x06000F00, 0x36);
        }
        if ((gMusicStartTimer == 0) && (power == 5)) {
            Audio_QueueRaceVoice(0x5E, 0x1E, 0x20, 0x1E);
        }
    }
}

/* the announcer says something from the second list of voices, that of the menus */
void Audio_PlayMenuVoice(s32 voice) {
    SndTask_SendByte(0x06000C01, voice);
    SndTask_SendByte(0x06000C00, 0x7F);
}


/* the same after a delay */
void Audio_QueueMenuVoice(s32 voice, s32 delay) {
    gMenuVoiceTimer = delay;
    gQueuedMenuVoice = voice;
}


/* reads out one of the eleven messages that explain the game on course 0 */
void Audio_PlayGuideVoice(s32 message) {
    Audio_PlayMenuVoice(message);
}

/* something happened in the game or a menu: plays its sound, and in a race also starts what the announcer, the crowd
 * and the music do about it. event is an AudioEvent; the meaning of arg depends on it */
void Audio_PlayEvent(s32 event, s32 arg) {
    s32 variant;
    s32 voice;
    s32 side;
    s32 missesLeft;
    s32 delay;
    s32 pad;

    if (gAudioScene != AUDIO_SCENE_RACE) {
        switch (event) {
        case AUDIO_EVENT_OFF_COURSE:
        case AUDIO_EVENT_LAP_DONE:
        case AUDIO_EVENT_BUOY_PASSED_0:
        case AUDIO_EVENT_BUOY_PASSED_1:
        case AUDIO_EVENT_BUOY_MISSED_1:
        case AUDIO_EVENT_BUOY_MISSED_0:
        case AUDIO_EVENT_WRONG_WAY:
            return;
        }
    }
    if (gAudioGameMode != AUDIO_MODE_SCORE_ATTACK) {
        if ((event == AUDIO_EVENT_BUOY_MISSED_1) || (event == AUDIO_EVENT_BUOY_MISSED_0)) {
            if ((gAudioPlayer1.turbo != 0) && !(arg & 0x80) && (arg & 0xF)) {
                event = AUDIO_EVENT_POWER_LOST;
            }
            if ((gAudioPlayer2.turbo != 0) && ((arg & 0x80) == 0x80) && (arg & 0xF)) {
                event = AUDIO_EVENT_POWER_LOST;
            }
        }
    }
    SndTask_SendByte(0x06000F00, event);
    if ((gAudioScene == AUDIO_SCENE_RACE) && (gAudioDemo == 0)) {
        if (event == AUDIO_EVENT_GO) {
            gMusicStartTimer = 0xA;
            gFirstCornerTimer = 0xB4;
            gAudioRaceStarted = 1;
            gRankVoiceTimer = 0x140;
        }
        if (event == AUDIO_EVENT_LAP_DONE) {
            gRankVoiceTimer = 0xA0;
        }
    }
    switch (event) {
    case AUDIO_EVENT_LAP_DONE:
        Sfx_PlayCrowd(0x12);
        if (gAudioGameMode == AUDIO_MODE_TIME_ATTACK) {
            if ((arg & 1) == 1) {
                AUDIO_PRINTF("Audio:TimeAttack Fastest Lap!!\n");
                voice = 0x3D;
                SndTask_SendByte(0x06000F00, 0x39);
            } else if ((arg & 2) == 2) {
                AUDIO_PRINTF("Audio:TimeAttack Faster than BestTime!!\n");
                voice = 0x2E;
            } else {
                variant = gAudioRandom & 1;
                AUDIO_PRINTF("NA_RANDOM %d,Nums %d,rand %d\n", gAudioRandom, 2, variant);
                voice = variant + 0x3E;
            }
            Audio_QueueRaceVoice(voice, 0x1E, 0x64, 0x28);
            return;
        }
        if (gAudioGameMode == AUDIO_MODE_VS) {
            if ((arg & 0x80) && (gFinalLapPlayed == 0)) {
                AUDIO_PRINTF("Audio:VS:Final Lap!!\n");
                if (gMusicEnabled != 0) {
                    Audio_PlayFanfare(0x1A, 0);
                    Audio_FadeOutMusic(0xA);
                    gFinalLapMusicTimer = 0x12;
                }
                gFinalLapPlayed = 1;
                Audio_QueueRaceVoice(0x3B, 0x10, 0x64, 0x28);
            }
            return;
        }
        if (arg & 0x80) {
            AUDIO_PRINTF("Audio:Tour:Final Lap!!\n");
            if (gMusicEnabled != 0) {
                Audio_PlayFanfare(0x1A, 0);
                Audio_FadeOutMusic(0xA);
                gFinalLapMusicTimer = 0x12;
            }
            if (gAudioPlayer1.rank == 0) {
                voice = 0x39;
            } else if (gAudioPlayer1.rank == 4) {
                voice = 0x3A;
            } else {
                voice = 0x3B;
            }
            variant = 0;
            delay = 0x10;
            if ((arg & 1) == 1) {
                AUDIO_PRINTF("Final & Fastest Lap!!\n");
                SndTask_SendByte(0x06000F00, 0x39);
            }
        } else if (arg == 1) {
            AUDIO_PRINTF("Fastest Lap!!\n");
            voice = 0x3D;
            variant = 0;
            delay = 0x1E;
            SndTask_SendByte(0x06000F00, 0x39);
        } else {
            variant = gAudioRandom & 1;
            if (gAudioPlayer1.rank == 0) {
                voice = 0x2D;
            } else if (gAudioPlayer1.rank == 3) {
                voice = 0x30;
            } else if (gAudioPlayer1.missedThisLap != 0) {
                voice = 0x33;
            } else {
                voice = 0x36;
            }
            delay = 0x1E;
        }
        Audio_QueueRaceVoice(voice + variant, delay, 0x64, 0x32);
        gAudioPlayer1.missedThisLap = 0;
        gAudioPlayer1.lapRank = gAudioPlayer1.rank;
        break;
    case AUDIO_EVENT_BUOY_PASSED_0:
    case AUDIO_EVENT_BUOY_PASSED_1:
        if (((gAudioPlayer1.turbo != 5) && !(arg & 0x80)) || ((gAudioPlayer2.turbo != 5) && ((arg & 0x80) == 0x80))) {
            variant = gAudioRandom & 3;
            Audio_PlayRaceVoice(variant + 0x61, 0xA, 0x14);
        }
        break;
    case AUDIO_EVENT_POWER_LOST:
    case AUDIO_EVENT_BUOY_MISSED_1:
    case AUDIO_EVENT_BUOY_MISSED_0:
        side = arg & 0x80;
        missesLeft = arg & 0xF;
        switch (side) {
        case 0:
            gAudioPlayer1.missedThisLap = 1;
            gAudioPlayer1.missedAny = 1;
            break;
        case 0x80:
            gAudioPlayer2.missedThisLap = 1;
            gAudioPlayer2.missedAny = 1;
            break;
        }
        switch (missesLeft) {
        case 0:
            voice = 0x22;
            break;
        case 1:
            voice = 0x19;
            break;
        case 2:
            voice = 0x1A;
            break;
        default:
            voice = (gAudioRandom & 1) + 0x1B;
            break;
        }
        AUDIO_PRINTF("Turbo Down!! voice=%d\n", voice);
        Audio_QueueRaceVoice(voice, 0x19, 0x28, 0x28);
        break;
    case AUDIO_EVENT_OFF_COURSE:
        if (gAudioCourse == 0) {
            side = 8;
        } else {
            side = 4;
        }
        if (side == (arg & 0xF)) {
            if (!(arg & 0x80)) {
                voice = (gAudioRandom & 1) + 0x1D;
            } else {
                voice = 0x20;
            }
            Audio_PlayRaceVoice(voice, 0x14, 0x28);
        }
        break;
    case AUDIO_EVENT_COUNTDOWN:
        Audio_PlayRaceVoice(arg + 0xA, 0x5A, 1);
        break;
    case AUDIO_EVENT_GO:
        Audio_PlayRaceVoice(0xA, 0x64, 0x3C);
        break;
    case AUDIO_EVENT_MODE_MENU_OPENS:
        Audio_PlayVoice(0, 0x7F, 0x14);
        break;
    case AUDIO_EVENT_STUNT_GATE:
        variant = gAudioRandom & 1;
        Audio_PlayScoreAttackVoice(variant + 0x40, 0x18, 0x14);
        break;
    case AUDIO_EVENT_WRONG_WAY:
        gWrongWayCount++;
        gWrongWayTimer = 0x64;
        if ((gWrongWayCount == 4) || (gWrongWayCount == 0xC)) {
            variant = gAudioRandom & 1;
            Audio_PlayVoice(variant + 0x17, 0x7F, 0x3C);
        }
        break;
    }
}


/* the game is paused */
void Audio_Pause(void) {
    Audio_PlayEvent(AUDIO_EVENT_PAUSE, 0);
    SndTask_SendWord(0xF1000000, 0);
    gAudioPaused = 1;
}


/* the game goes on */
void Audio_Resume(void) {
    Audio_PlayEvent(AUDIO_EVENT_PAUSE, 0);
    SndTask_SendWord(0xF2000000, 0);
    gAudioPaused = 0;
}


/* the player goes on from the result */
void Audio_PlayResultLeaveVoice(void) {
    Audio_PlayPriorityVoice(0x5C);
}

/* what is said in the menu for saving: 0 and 1 the announcer, 2 a rider, 3 a voice of the menus */
void Audio_PlaySaveMenuVoice(s32 kind) {
    switch (kind) {
    case 0:
        Audio_PlayPriorityVoice(0x18);
        break;
    case 1:
        Audio_PlayPriorityVoice(0x65);
        break;
    case 2:
        Sfx_PlayRiderVoice(0, (gAudioRandom & 3) + 8);
        break;
    case 3:
        Audio_PlayMenuVoice(0xB);
        break;
    }
}

/* the announcer says by how many seconds player 1 leads, or is behind if the number is negative */
void Audio_PlayLeadVoice(s32 seconds) {
    s32 mode;
    s32 voice;

    if ((seconds < 2) && (seconds >= -1)) {
        mode = 0;
    } else if (seconds >= 2) {
        mode = 2;
    } else {
        mode = 1;
        seconds = -seconds;
    }
    if (gAudioScene == AUDIO_SCENE_RACE) {
        switch (mode) {
        case 0:
            if (gAudioGameMode != AUDIO_MODE_VS) {
                AUDIO_PRINTF("Audio NearLap: (VS only)\n");
                return;
            }
            voice = (gAudioRandom % 3) + 0x16;
            break;
        case 1:
            if (seconds >= 0x14) {
                voice = 0x15;
                mode = 0;
            } else {
                voice = seconds;
            }
            break;
        case 2:
            if (seconds >= 0x14) {
                voice = 0x19;
                mode = 0;
            } else {
                voice = seconds;
            }
            break;
        }
        if ((gAudioGameMode == AUDIO_MODE_VS) || (voice != 0x15)) {
            if ((gCurrentVoice.timer != 0) && (gCurrentVoice.priority > 0x50)) {
                AUDIO_PRINTF("Audio: VsVoice Cancel\n");
            } else {
                AUDIO_PRINTF("Audio: VsVoice Start\n");
                SndTask_SendByte(0x06000C02, mode);
                SndTask_SendByte(0x06000C01, voice);
                SndTask_SendByte(0x06000C00, 0x7E);
                gCurrentVoice.voice = voice;
                gCurrentVoice.priority = 0x55;
                gCurrentVoice.timer = 0x32;
            }
        }
    }
}


/* sends 0 to the crowd's and the riders' channel, once the ending has faded them out */
void Audio_ResetEndingChannels(void) {
    SndTask_SendByte(0x06000B00, 0);
    SndTask_SendByte(0x06000A00, 0);
}

/* the ending's timetable: by frame, fades, the announcer and the music, for each difficulty and rank */
void Audio_UpdateEnding(void) {
    switch (gEndingMusicKind) {
    case 0:
        switch (gAudioRank) {
        case 0:
            switch (gEndingFrame) {
            case 750:
                Audio_FadeOutJingle(0x4b0);
                break;
            case 840:
                Audio_PlayPriorityVoice(0);
                break;
            case 920:
                Audio_ResetEndingChannels();
                Audio_PlayFanfare(0x1d, 0);
                break;
            case 970:
                break;
            }
            if ((gEndingFrame > 840) && (gEndingFrame < 920)) {
                SndTask_SendFloat(0x01000B00, (920.0f - gEndingFrame) / 80.0f);
                SndTask_SendFloat(0x01000A00, (920.0f - gEndingFrame) / 80.0f);
            }
            break;
        case 1:
            switch (gEndingFrame) {
            case 650:
                Audio_FadeOutJingle(0x3e8);
                break;
            case 700:
                Audio_PlayPriorityVoice(1);
                break;
            case 740:
                Audio_ResetEndingChannels();
                Audio_PlayFanfare(0x1e, 0);
                break;
            case 785:
                break;
            }
            if ((gEndingFrame > 620) && (gEndingFrame < 740)) {
                SndTask_SendFloat(0x01000B00, (750.0f - gEndingFrame) / 120.0f);
                SndTask_SendFloat(0x01000A00, (750.0f - gEndingFrame) / 120.0f);
            }
            break;
        case 2:
            switch (gEndingFrame) {
            case 600:
                Audio_FadeOutJingle(0x4b0);
                break;
            case 680:
                Audio_PlayPriorityVoice(2);
                break;
            case 720:
                Audio_ResetEndingChannels();
                Audio_PlayFanfare(0x1f, 0);
                break;
            case 740:
                break;
            }
            if ((gEndingFrame > 600) && (gEndingFrame < 720)) {
                SndTask_SendFloat(0x01000B00, (720.0f - gEndingFrame) / 120.0f);
                SndTask_SendFloat(0x01000A00, (720.0f - gEndingFrame) / 120.0f);
            }
            break;
        }
        break;
    case 1:
        switch (gAudioRank) {
        case 0:
            switch (gEndingFrame) {
            case 440:
                Audio_FadeOutJingle(0x708);
                break;
            case 490:
                Audio_PlayPriorityVoice(0);
                break;
            case 590:
                Audio_ResetEndingChannels();
                Audio_PlayFanfare(0x1d, 0);
                break;
            case 610:
                break;
            }
            if ((gEndingFrame > 400) && (gEndingFrame < 590)) {
                SndTask_SendFloat(0x01000B00, (590.0f - gEndingFrame) / 190.0f);
                SndTask_SendFloat(0x01000A00, (590.0f - gEndingFrame) / 190.0f);
            }
            break;
        case 1:
            switch (gEndingFrame) {
            case 480:
                Audio_FadeOutJingle(0x3e8);
                break;
            case 520:
                Audio_PlayPriorityVoice(1);
                break;
            case 580:
                Audio_ResetEndingChannels();
                Audio_PlayFanfare(0x1e, 0);
                break;
            case 640:
                break;
            }
            if ((gEndingFrame > 440) && (gEndingFrame < 580)) {
                SndTask_SendFloat(0x01000B00, (580.0f - gEndingFrame) / 140.0f);
                SndTask_SendFloat(0x01000A00, (580.0f - gEndingFrame) / 140.0f);
            }
            break;
        case 2:
            switch (gEndingFrame) {
            case 520:
                Audio_FadeOutJingle(0x320);
                break;
            case 550:
                Audio_PlayPriorityVoice(2);
                break;
            case 600:
                Audio_ResetEndingChannels();
                Audio_PlayFanfare(0x1f, 0);
                break;
            case 620:
                break;
            }
            if ((gEndingFrame > 480) && (gEndingFrame < 600)) {
                SndTask_SendFloat(0x01000B00, (600.0f - gEndingFrame) / 120.0f);
                SndTask_SendFloat(0x01000A00, (600.0f - gEndingFrame) / 120.0f);
            }
            break;
        }
        break;
    case 2:
        switch (gEndingFrame) {
        case 400:
            Audio_FadeOutJingle(0x320);
            break;
        case 480:
            Audio_PlayPriorityVoice(3);
            break;
        case 520:
            Audio_ResetEndingChannels();
            Audio_PlayFanfare(0x20, 0);
            break;
        case 620:
            break;
        }
        if ((gEndingFrame > 360) && (gEndingFrame < 480)) {
            SndTask_SendFloat(0x01000B00, (480.0f - gEndingFrame) / 120.0f);
            SndTask_SendFloat(0x01000A00, (480.0f - gEndingFrame) / 120.0f);
        }
        break;
    }
    if (gEndingFrame == 0x14) {
        Audio_PlayJingle(0x1C, 0x14);
    }
    gEndingFrame++;
}


/* the announcer's last words, by difficulty and rank */
void Audio_PlayEndingVoice(void) {
    switch (gEndingMusicKind) {                           /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        switch (gAudioRank) {                       /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            Audio_PlayPriorityVoice(5);
            return;
        case 1:                                     /* switch 2 */
            Audio_PlayPriorityVoice(6);
            return;
        case 2:                                     /* switch 2 */
            Audio_PlayPriorityVoice(7);
            return;
        }
        break;
    case 1:                                         /* switch 1 */
        switch (gAudioRank) {                       /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            Audio_PlayPriorityVoice(4);
            return;
        case 1:                                     /* switch 3 */
            Audio_PlayPriorityVoice(6);
            return;
        case 2:                                     /* switch 3 */
            Audio_PlayPriorityVoice(7);
            return;
        }
        break;
    default:                                        /* switch 1 */
    case 2:                                         /* switch 1 */
        Audio_PlayPriorityVoice(7);
        return;
    }
}

/* sets up the sounds of a race that is only shown */
void Audio_SetDemoScene(s32 gameMode, s32 course) {
    s32 voice;

    gAudioScene = AUDIO_SCENE_RACE;
    gAudioDemo = 1;
    gHitSfxBase1C = gCourseHitSfx1C[course];
    gHitSfxBase40 = gCourseHitSfx40[course];
    gHitSfxBase41 = gCourseHitSfx41[course];
    gAudioGameMode = gameMode;
    gAudioCourse = course;
    Audio_FadeOutJingle(0xF0);
    Audio_StopSfx();
    Audio_LoadSfxSequence(0);
    switch (gAudioGameMode) {
    case AUDIO_MODE_TOUR:
        AUDIO_PRINTF("Audio: DemoScene : Tour (%d)\n", course);
        gEngine2IsPlayer2 = 0;
        gCrowdSfxBase = 8;
        SndTask_SendByte(0x03000000, 0x40);
        SndTask_SendByte(0x03000100, 0x40);
        SndTask_SendByte(0x03000200, 0x40);
        SndTask_SendByte(0x03000300, 0x40);
        SndTask_SendByte(0x03000400, 0x40);
        SndTask_SendByte(0x03000500, 0x40);
        if (course == 0) {
            SndTask_SendFloat(0x02000300, 0.0f);
            SndTask_SendFloat(0x02000500, 100.0f / 127.0f);
            gCrowdSfxBase = 0;
        } else {
            Sfx_PlayCrowd(0x10);
            Sfx_ResetRival();
            voice = (course == 7) ? 9 : course;
            Audio_QueuePriorityVoice(voice, 0xF);
        }
        break;
    case AUDIO_MODE_VS:
        AUDIO_PRINTF("Audio: DemoScene : VS (%d)\n", course);
        gEngine2IsPlayer2 = 1;
        gCrowdSfxBase = 4;
        SndTask_SendByte(0x03000000, 0);
        SndTask_SendByte(0x03000100, 0);
        SndTask_SendByte(0x03000200, 0);
        SndTask_SendByte(0x03000300, 0x7F);
        SndTask_SendByte(0x03000400, 0x7F);
        SndTask_SendByte(0x03000500, 0x7F);
        SndTask_SendFloat(0x02000300, 60.0f / 127.0f);
        Sfx_PlayCrowd(2);
        break;
    case AUDIO_MODE_SCORE_ATTACK:
        AUDIO_PRINTF("Audio: DemoScene : ScoreAttack (%d)\n", course);
        gEngine2IsPlayer2 = 0;
        gCrowdSfxBase = 4;
        SndTask_SendFloat(0x02000300, 0.0f);
        if (course == 0) {
            SndTask_SendFloat(0x02000500, 100.0f / 127.0f);
        } else {
            SndTask_SendFloat(0x02000500, 0.0f);
        }
        Sfx_PlayCrowd(2);
        break;
    default:
        AUDIO_PRINTF("Audio: DemoScene : Mode-undefined[%d]\n", gAudioGameMode);
        break;
    }
}
