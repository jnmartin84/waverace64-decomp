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
/* one audio task: the RSP task and two words that stay 0 */
struct AudTask {
    /* 0x00 */ OSTask_t task;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ char pad48[8];
};                                                  /* size = 0x50 */
struct AudParams {
    /* 0x0 */ s16 framesPerTask;
    /* 0x2 */ s16 frequency;
    /* 0x4 */ s16 aiFrequency;
    /* 0x6 */ s16 frameSamples;
    /* 0x8 */ s16 longestOutput;
    /* 0xA */ s16 shortestOutput;
};
extern volatile u8 gAudioResetStatus;
extern u8 gSndRestartPreset;
extern struct AudSeqPlayer gSequencePlayers[4];
extern struct AudChannel gSndNoChannel;
extern struct AudParams gSndRates;
extern s8 gSoundMode;
extern volatile s32 gAudioFrameCount;
extern s32 gSndFrameCopies;
extern s32 gAudioTaskIndex;
extern s32 gSndOutputIndex;
extern u64 *gAudioCmdBuffers[2];
extern u64 *gSndNextCommand;
extern struct AudTask *gAudioTask;
extern struct AudTask gAudioTasks[2];
extern s16 *gAiBuffers[3];
extern s16 gAiBufferLengths[3];
extern u32 gAudioRandom;
extern u64 D_800D22B0[];                            /* rspboot text */
extern u64 D_800D2380[];                            /* its end */
extern u64 D_800D37B0[];                            /* aspMain text */
extern u64 D_800EEB10[];                            /* aspMain data */
extern u64 gTaskOutputBuffer[];                            /* its end */
/* .bss, 0x801D7E30-0x801D86AF */
OSMesgQueue gAudioTaskStartMesgQueue;
OSMesgQueue gSndCommandQueueData;
OSMesgQueue gSndPresetQueueData;
OSMesgQueue gAudioResetMesgQueue;
struct AudCommand gSndCommands[0x100];
OSMesg gAudioTaskStartMesg;
OSMesg gSndCommandMessages[4];
OSMesg gSndPresetMessage;
OSMesg gAudioResetMesg;

void SndTask_RunDriverCommand(struct AudCommand *command);
void SndTask_FadeOut(s32 playerIndex, s32 fadeTime);
void SndTask_FadeIn(s32 playerIndex, s32 fadeTime);
void SndTask_OpenQueues(void);
void SndTask_Send(s32 cmd, s32 *value);
void SndTask_SendFloat(s32 cmd, f32 value);
void SndTask_SendWord(s32 cmd, s32 value);
void SndTask_SendByte(s32 cmd, s8 byteValue);
void SndTask_Flush(void);
void SndTask_RunCommands(u32 message);

/* Commands sent so far, and those already handed to the audio thread. */
u8 gSndCommandWrite = 0;
u8 gSndCommandRead = 0;
OSMesgQueue *gAudioTaskStartQueue = &gAudioTaskStartMesgQueue;
OSMesgQueue *gSndCommandQueue = &gSndCommandQueueData;
OSMesgQueue *gSndPresetQueue = &gSndPresetQueueData;
OSMesgQueue *gAudioResetQueue = &gAudioResetMesgQueue;

/* The printing was compiled out, but its strings are still in .data: with an empty macro each call is a
 * discarded expression, and -use_readwrite_const (see the Makefile) puts string literals into .data. */
#define AUDIO_PRINTF

/* the driver's work of a frame: hands the finished samples to the sound output, does a waiting reset, runs the
 * commands sent to it, and returns the task for the signal processor that makes the next samples */
struct AudTask *SndTask_BuildNext(void) {
    u32 samplesLeft;
    s32 commandCount;
    s32 index;
    OSTask_t *task;
    s32 flags;
    s16 *aiBuffer;
    s32 pad;
    s32 presetId;
    s32 message;
    static s32 maxCommands = 0x80;                  /* D_800E8690 */


    gAudioFrameCount++;
    if ((gAudioFrameCount % gSndRates.framesPerTask) != 0) {
        return NULL;
    }
    osSendMesg(gAudioTaskStartQueue, gAudioFrameCount, 0);
    gAudioTaskIndex ^= 1;
    gSndOutputIndex++;
    gSndOutputIndex %= 3;
    index = (gSndOutputIndex + 1) % 3;
    samplesLeft = osAiGetLength() / 4;
    AUDIO_PRINTF("DAC:Lost 1 Frame.\n");
    if (gAiBufferLengths[index] != 0) {
        osAiSetNextBuffer(gAiBuffers[index], gAiBufferLengths[index] * 4);
    }
    pad = gSndFrameCopies;
    if (pad > 0x40) {
        AUDIO_PRINTF("DMA: Request queue over.( %d )\n", pad);
    }
    gSndFrameCopies = 0;
    SndLoad_AgeSampleBlocks();
    if (osRecvMesg(gSndPresetQueue, &presetId, 0) != -1) {
        gSndRestartPreset = presetId;
        gAudioResetStatus = 5;
    }
    if (gAudioResetStatus != 0) {
        if (SndMem_RunRestart() == 0) {
            if (gAudioResetStatus == 0) {
                osSendMesg(gAudioResetQueue, gSndRestartPreset, 0);
            }
            return NULL;
        }
    }
    gAudioTask = &gAudioTasks[gAudioTaskIndex];
    gSndNextCommand = gAudioCmdBuffers[gAudioTaskIndex];
    index = gSndOutputIndex;
    aiBuffer = gAiBuffers[index];
    gAiBufferLengths[index] = (((gSndRates.frameSamples - samplesLeft) + 0x40) & ~0xF) + 0x10;
    if (gAiBufferLengths[index] < gSndRates.shortestOutput) {
        gAiBufferLengths[index] = gSndRates.shortestOutput;
    }
    if (gAiBufferLengths[index] > gSndRates.longestOutput) {
        gAiBufferLengths[index] = gSndRates.longestOutput;
    }
    if (osRecvMesg(gSndCommandQueue, &message, 0) != -1) {
        SndTask_RunCommands(message);
    }
    flags = 0;
    gSndNextCommand = SndMix_BuildFrame(gSndNextCommand, &commandCount, aiBuffer, gAiBufferLengths[index]);
    gAudioRandom = (gAudioRandom + gAudioFrameCount) * gAudioFrameCount;
    gAudioRandom = gAudioRandom + gAiBuffers[index][gAudioFrameCount & 0xFF];
    index = gAudioTaskIndex;
    gAudioTask->unk40 = 0;
    gAudioTask->unk44 = 0;
    task = &gAudioTask->task;
    task->type = 2;
    task->flags = flags;
    task->ucode_boot = D_800D22B0;
    task->ucode_boot_size = (u8 *) D_800D2380 - (u8 *) D_800D22B0;
    task->ucode = D_800D37B0;
    task->ucode_data = D_800EEB10;
    task->ucode_size = 0x800;
    task->ucode_data_size = (gTaskOutputBuffer - D_800EEB10) * sizeof(u64);
    task->dram_stack = NULL;
    task->dram_stack_size = 0;
    task->output_buff = NULL;
    task->output_buff_size = NULL;
    task->data_ptr = gAudioCmdBuffers[index];
    task->data_size = commandCount * sizeof(u64);
    task->yield_data_ptr = NULL;
    task->yield_data_size = 0;
    if (maxCommands < commandCount) {
        maxCommands = commandCount;
        AUDIO_PRINTF("Audio:now-max tasklen is %d / %d\n", commandCount, maxCommands);
    }
    AUDIO_PRINTF("Audio:Warning:ABI Tasklist length over (%d)\n", commandCount);
    return gAudioTask;
}

/* runs a command for a whole player or for all of them */
void SndTask_RunDriverCommand(struct AudCommand *command) {
    s32 i;

    switch (command->cmd.b.op) {
    case AUDIO_CMD_PRELOAD_SEQUENCE:
        SndLoad_Prepare(command->cmd.b.channel, 3);
        break;
    case AUDIO_CMD_START_SEQUENCE:
    case AUDIO_CMD_START_SEQUENCE_2:
        SndLoad_PlaySequence(command->cmd.b.player, command->cmd.b.channel, command->cmd.b.slot);
        SndTask_FadeIn(command->cmd.b.player, command->value.word);
        break;
    case AUDIO_CMD_STOP_SEQUENCE:
        if (gSequencePlayers[command->cmd.b.player].enabled) {
            if (command->value.word == 0) {
                SndScore_StopPlayer(&gSequencePlayers[command->cmd.b.player]);
            } else {
                SndTask_FadeOut(command->cmd.b.player, command->value.word);
            }
        }
        break;
    case AUDIO_CMD_SOUND_MODE:
        gSoundMode = command->value.word;
        break;
    case AUDIO_CMD_MUTE_ALL:
        for (i = 0; i < 4; i++) {
            gSequencePlayers[i].muted = 1;
            gSequencePlayers[i].recalcVolume = 1;
        }
        break;
    case AUDIO_CMD_UNMUTE_ALL:
        for (i = 0; i < 4; i++) {
            gSequencePlayers[i].muted = 0;
            gSequencePlayers[i].recalcVolume = 1;
        }
        break;
    }
}

/* lets a player fade out over a number of updates; it stops at the end */
void SndTask_FadeOut(s32 playerIndex, s32 fadeTime) {
    struct AudSeqPlayer *player;

    if (fadeTime == 0) {
        fadeTime = 1;
    }
    player = &gSequencePlayers[playerIndex];
    player->state = 2;
    player->fadeFramesLeft = fadeTime;
    player->fadeStep = -(player->fadeVolume / fadeTime);
}

/* lets a player that starts fade in; 0 leaves it as it is */
void SndTask_FadeIn(s32 playerIndex, s32 fadeTime) {
    struct AudSeqPlayer *player;

    if (fadeTime != 0) {
        player = &gSequencePlayers[playerIndex];
        player->state = 1;
        player->fadeFrames = fadeTime;
        player->fadeFramesLeft = fadeTime;
        player->fadeVolume = 0.0f;
        player->fadeStep = 0.0f;
    }
}


/* sets up the message queues between the game and the audio thread */
void SndTask_OpenQueues(void) {
    gSndCommandWrite = 0;
    gSndCommandRead = 0;
    osCreateMesgQueue(gAudioTaskStartQueue, &gAudioTaskStartMesg, 1);
    osCreateMesgQueue(gSndCommandQueue, &gSndCommandMessages, 4);
    osCreateMesgQueue(gSndPresetQueue, &gSndPresetMessage, 1);
    osCreateMesgQueue(gAudioResetQueue, &gAudioResetMesg, 1);
}

/* puts a command into the ring buffer; SndTask_Flush sends it off */
void SndTask_Send(s32 cmd, s32 *value) {
    struct AudCommand *command = &gSndCommands[gSndCommandWrite & 0xFF];

    command->cmd.word = cmd;
    command->value.word = *value;
    gSndCommandWrite++;
}

/* queues a command whose value is a fraction */
void SndTask_SendFloat(s32 cmd, f32 value) {
    SndTask_Send(cmd, (s32 *) &value);
}

/* queues a command whose value is a whole number */
void SndTask_SendWord(s32 cmd, s32 value) {
    SndTask_Send(cmd, &value);
}

/* queues a command whose value is a byte */
void SndTask_SendByte(s32 cmd, s8 byteValue) {
    s32 value = byteValue << 0x18;

    SndTask_Send(cmd, &value);
}

/* tells the audio thread which commands are new */
void SndTask_Flush(void) {
    static s32 maxCommands = 0;                     /* D_800E86B0 */
    s32 message;

    if (maxCommands < (((gSndCommandWrite - gSndCommandRead) + 0x100) & 0xFF)) {
        maxCommands = ((gSndCommandWrite - gSndCommandRead) + 0x100) & 0xFF;
    }
    AUDIO_PRINTF("AudioSend: %d -> %d (%d)\n", gSndCommandRead, gSndCommandWrite, maxCommands);
    message = ((gSndCommandRead & 0xFF) << 8) | (gSndCommandWrite & 0xFF);
    osSendMesg(gSndCommandQueue, message, 0);
    gSndCommandRead = gSndCommandWrite;
}


/* runs the commands from one place of the ring buffer to another, both given in the message */
void SndTask_RunCommands(u32 message) {
    struct AudCommand *command;
    struct AudSeqPlayer *player;
    struct AudChannel *channel;
    u8 i;
    u8 end;

    i = (message >> 8) & 0xFF;
    end = message & 0xFF;
    for (;;) {
        if (i == end) {
            break;
        }
        command = &gSndCommands[i++ & 0xFF];
        if (command->cmd.b.player < 4) {
            player = &gSequencePlayers[command->cmd.b.player];
            if (command->cmd.b.op & 0x80) {
                SndTask_RunDriverCommand(command);
            } else if (command->cmd.b.op & 0x40) {
                switch (command->cmd.b.op) {
                case AUDIO_CMD_PLAYER_VOLUME_SCALE:
                    player->volumeFactor = command->value.real;
                    player->recalcVolume = 1;
                    break;
                case AUDIO_CMD_PLAYER_TEMPO:
                    player->tempo = command->value.word * 0x30;
                    break;
                case AUDIO_CMD_PLAYER_TRANSPOSITION:
                    player->transposition = command->value.byte;
                    break;
                case AUDIO_CMD_PLAYER_VARIATION:
                    player->seqVariation[command->cmd.b.slot] = command->value.byte;
                    break;
                }
            } else if (player->enabled && (command->cmd.b.channel < 0x10)) {
                channel = player->channels[command->cmd.b.channel];
                if (channel != &gSndNoChannel) {
                    switch (command->cmd.b.op) {
                    case AUDIO_CMD_CHANNEL_VOLUME_SCALE:
                        channel->volumeScale = command->value.real;
                        channel->changes.bits.volume = 1;
                        break;
                    case AUDIO_CMD_CHANNEL_VOLUME:
                        channel->baseVolume = command->value.real;
                        channel->changes.bits.volume = 1;
                        break;
                    case AUDIO_CMD_CHANNEL_PAN:
                        channel->panSetting = command->value.byte;
                        channel->changes.bits.pan = 1;
                        break;
                    case AUDIO_CMD_CHANNEL_FREQ_SCALE:
                        channel->frequencyScale = command->value.real;
                        channel->changes.bits.pitchScale = 1;
                        break;
                    case AUDIO_CMD_CHANNEL_REVERB:
                        channel->echoLevel = command->value.byte;
                        break;
                    case AUDIO_CMD_CHANNEL_SCRIPT_IO:
                        if (command->cmd.b.slot < 8) {
                            channel->scriptPorts[command->cmd.b.slot] = command->value.byte;
                        }
                        break;
                    case AUDIO_CMD_CHANNEL_MUTE:
                        channel->muted = command->value.byte;
                        break;
                    default:
                        AUDIO_PRINTF("Undefined Port Command %d\n", command->cmd.b.op);
                        break;
                    }
                }
            }
        }
        command->cmd.b.op = 0;
    }
}


/* sets up the queues */
void SndTask_Setup(void) {
    SndTask_OpenQueues();
}
