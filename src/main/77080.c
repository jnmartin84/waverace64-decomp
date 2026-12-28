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
    /* 0x0D4 */ char sequenceCopyQueue[0x30];                      /* message queue and its buffer */
    /* 0x104 */ char bankCopyQueue[0x1C];                     /* message queue and its buffer */
    /* 0x120 */ char bankCopyRequest[0x14];                     /* transfer request */
    /* 0x134 */ s32 bankCopyTo;
    /* 0x138 */ s32 bankCopyFrom;
    /* 0x13C */ s32 bankCopyLeft;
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
/* the bank pool; only the fields this file uses */
struct AudPoolEntry {
    /* 0x0 */ u8 *ptr;
    /* 0x4 */ u32 size;
    /* 0x8 */ s32 id;
};                                                  /* size = 0xC */
struct AudMultiPool {
    /* 0x000 */ char pad0[0x194];
    /* 0x194 */ u32 nextSide;
    /* 0x198 */ u8 *poolStart;
    /* 0x19C */ u8 *poolCur;
    /* 0x1A0 */ u32 poolSize;
    /* 0x1A4 */ s32 poolNumEntries;
    /* 0x1A8 */ struct AudPoolEntry entries[2];
};
#define NO_CHANNEL(p) ((u32)(p) != (u32)&gSndNoChannel)

extern struct AudMultiPool gSndBankCache;
extern u8 gBankLoadStatus[];
extern u8 gSeqLoadStatus[];
extern struct AudSeqPlayer gSequencePlayers[4];
extern struct AudChannel gSequenceChannels[48];
extern struct AudLayer gSequenceLayers[64];
extern struct AudChannel gSndNoChannel;
extern struct AudListItem gSndSpareLayers;
extern s32 gAudioErrorFlags;
extern u8 gSndShortNoteLoudness[];
extern u8 gSndShortNoteGates[];
/* a step of an envelope: its delay and the volume it ends at; the types agree with main/A7030 */
struct AudEnvelope {
    /* 0x0 */ s16 delay;
    /* 0x2 */ s16 arg;
};                                                  /* size = 0x4 */
extern struct AudEnvelope gDefaultEnvelope[3];

struct AudFileSlot {
    /* 0x0 */ s32 prevLen;
    /* 0x4 */ s32 offset;
};                                                  /* size = 0x8 */
struct AudBankInfo {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 numInstruments;
    /* 0x2 */ u8 numDrums;
    /* 0x4 */ s32 instruments;
    /* 0x8 */ s32 drums;
};                                                  /* size = 0xC */
extern struct AudFileSlot *gSndSampleFile;
extern u8 *gSndBankLists;
extern struct AudBankInfo *gSndBanks;
extern s16 gSndTempoScale;
extern f32 gSndBendPitches[];
extern f32 gNoteFrequencies[];

/* The audio messages: their print call is compiled out, but the strings stay in .data. */
#define AUDIO_PRINTF

void SndScore_Append(struct AudListItem *list, struct AudListItem *item);
void *SndScore_TakeLast(struct AudListItem *list);
void SndScore_RunPlayer(struct AudSeqPlayer *player);

/* gives a channel its default settings; its eight script variables become -1, which means nothing sent */
void SndScore_ClearChannel(struct AudChannel *channel) {
    s32 i;

    channel->enabled = 0;
    channel->finished = 0;
    channel->stopScript = 0;
    channel->muted = 0;
    channel->hasInstrument = 0;
    channel->stereo = 0;
    channel->transposition = 0;
    channel->longCommands = 0;
    channel->bookChoice = 0;
    channel->changes.all = 0xFF;
    channel->scriptState.depth = 0;
    channel->panSetting = 0x40;
    channel->channelPanShare = 0x80;
    channel->lastNote = NULL;
    channel->reverbIndex = 0;
    channel->echoLevel = 0;
    channel->notePriority = 3;
    channel->delay = 0;
    channel->adsr.envelope = gDefaultEnvelope;
    channel->adsr.releaseRate = 0x20;
    channel->adsr.sustain = 0;
    channel->vibratoSpeedLast = 0x800;
    channel->vibratoSpeedFirst = 0x800;
    channel->vibratoDepthLast = 0;
    channel->vibratoDepthFirst = 0;
    channel->vibratoSpeedTime = 0;
    channel->vibratoDepthTime = 0;
    channel->vibratoDelay = 0;
    channel->baseVolume = 1.0f;
    channel->volumeScale = 1.0f;
    channel->frequencyScale = 1.0f;
    for (i = 0; i < 8; i++) {
        channel->scriptPorts[i] = -1;
    }
    channel->unk0_01 = 0;
    SndVoice_ClearLists(&channel->notes4);
}

/* gives a channel a fresh layer in one of its four places; -1 when none is free */
s32 SndScore_OpenLayer(struct AudChannel *channel, s32 layerIndex) {
    struct AudLayer *layer;
    s32 pad;

    if (channel->layers[layerIndex] == NULL) {
        layer = SndScore_TakeLast(&gSndSpareLayers);
        channel->layers[layerIndex] = layer;
        if (layer == NULL) {
            AUDIO_PRINTF("Audio:Track:Warning: No Free Notetrack\n");
            channel->layers[layerIndex] = NULL;
            return -1;
        }
    } else {
        SndVoice_FadeForLayer(channel->layers[layerIndex]);
    }
    layer = channel->layers[layerIndex];
    layer->channel = channel;
    layer->adsr = channel->adsr;
    layer->adsr.releaseRate = 0;
    layer->enabled = 1;
    layer->muted = 0;
    layer->legato = 0;
    layer->finished = 0;
    layer->keepOwnPan = 0;
    layer->portamento.mode = 0;
    layer->scriptState.depth = 0;
    layer->status = 0;
    layer->gateTime = 0x80;
    layer->pan = 0x40;
    layer->transposition = 0;
    layer->delay = 0;
    layer->gateDelay = 0;
    layer->fullDelay = 0;
    layer->note = NULL;
    layer->instrument = NULL;
    layer->pitchScale = 1.0f;
    layer->loudness = 0.0f;
    layer->instrumentIndex = 0xFF;
    return 0;
}

/* stops a layer and lets its note decay */
void SndScore_StopLayer(struct AudLayer *layer) {
    if (layer != NULL) {
        SndVoice_FadeForLayer(layer);
        layer->enabled = 0;
        layer->finished = 1;
    }
}

/* stops one of a channel's layers and gives it back */
void SndScore_CloseLayer(struct AudChannel *channel, s32 layerIndex) {
    struct AudLayer *layer = channel->layers[layerIndex];

    if (layer != NULL) {
        SndScore_Append(&gSndSpareLayers, &layer->listItem);
        SndScore_StopLayer(layer);
        channel->layers[layerIndex] = NULL;
    }
}

/* stops a channel with its layers */
void SndScore_StopChannel(struct AudChannel *channel) {
    s32 i;

    for (i = 0; i < 4; i++) {
        SndScore_CloseLayer(channel, i);
    }
    SndVoice_ReturnAll(&channel->notes4);
    channel->enabled = 0;
    channel->finished = 1;
}

/* finds a channel that belongs to no player, or gSndNoChannel */
struct AudChannel *SndScore_FindIdleChannel(void) {
    s32 i;

    for (i = 0; i < 48; i++) {
        if (gSequenceChannels[i].seqPlayer == NULL) {
            return &gSequenceChannels[i];
        }
    }
    return &gSndNoChannel;
}

/* gives a player a fresh channel for each bit of the mask */
void SndScore_OpenChannels(struct AudSeqPlayer *player, u16 channelBits) {
    struct AudChannel *channel;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (channelBits & 1) {
            channel = player->channels[i];
            if ((NO_CHANNEL(channel) == 1) && (channel->seqPlayer == player)) {
                SndScore_StopChannel(channel);
                channel->seqPlayer = NULL;
            }
            channel = SndScore_FindIdleChannel();
            if (NO_CHANNEL(channel) == 0) {
                AUDIO_PRINTF("SUBTRACK DIM\n");
                gAudioErrorFlags = i + 0x10000;
                player->channels[i] = channel;
            } else {
                SndScore_ClearChannel(channel);
                player->channels[i] = channel;
                channel->seqPlayer = player;
                channel->bankId = player->firstBank;
                channel->muteFlags = player->muteFlags;
                channel->noteSource = player->noteSource;
            }
        }
        channelBits = channelBits >> 1;
    }
}

/* takes the channels of the mask away from a player */
void SndScore_CloseChannels(struct AudSeqPlayer *player, u16 channelBits) {
    struct AudChannel *channel;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (channelBits & 1) {
            channel = player->channels[i];
            if (NO_CHANNEL(channel) == 1) {
                if (channel->seqPlayer == player) {
                    SndScore_StopChannel(channel);
                    channel->seqPlayer = NULL;
                } else {
                    AUDIO_PRINTF("Audio:Track: Warning SUBTRACK PARENT CHANGED\n");
                }
                player->channels[i] = &gSndNoChannel;
            }
        }
        channelBits = channelBits >> 1;
    }
}

/* starts one of a player's channels at a place of its sequence */
void SndScore_StartChannel(struct AudSeqPlayer *player, u8 channelIndex, void *script) {
    struct AudChannel *channel = player->channels[channelIndex];
    s32 i;

    if (NO_CHANNEL(channel) == 0) {
        struct AudSeqPlayer *player0 = &gSequencePlayers[0];
        struct AudSeqPlayer *player1 = &gSequencePlayers[1];

        if (player == player0) {
            AUDIO_PRINTF("GROUP 0:");
        } else if (player == player1) {
            AUDIO_PRINTF("GROUP 1:");
        }
        AUDIO_PRINTF("SEQID %d,BANKID %d\n", player->seqId, player->firstBank);
        AUDIO_PRINTF("ERR:SUBTRACK %d NOT ALLOCATED\n", channelIndex);
        return;
    }
    channel->enabled = 1;
    channel->finished = 0;
    channel->scriptState.depth = 0;
    channel->scriptState.pc = script;
    channel->delay = 0;
    for (i = 0; i < 4; i++) {
        if (channel->layers[i] != NULL) {
            SndScore_CloseLayer(channel, i);
        }
    }
}

/* stops a player; its sequence and bank may now be pushed out of memory */
void SndScore_StopPlayer(struct AudSeqPlayer *player) {
    SndScore_CloseChannels(player, 0xFFFF);
    SndVoice_ReturnAll(&player->notes4);
    player->finished = 1;
    player->enabled = 0;
    if (gSeqLoadStatus[player->seqId] >= LOAD_STATUS_IN_USE) {
        gSeqLoadStatus[player->seqId] = LOAD_STATUS_STOPPED;
    }
    if (gBankLoadStatus[player->firstBank] >= LOAD_STATUS_IN_USE) {
        gBankLoadStatus[player->firstBank] = LOAD_STATUS_STOPPING;
    }
    if (player->firstBank == gSndBankCache.entries[0].id) {
        gSndBankCache.nextSide = 1;
    } else if (player->firstBank == gSndBankCache.entries[1].id) {
        gSndBankCache.nextSide = 0;
    }
}

/* puts an item at the end of a list, unless it is in one already */
void SndScore_Append(struct AudListItem *list, struct AudListItem *item) {
    if (item->prev != NULL) {
        AUDIO_PRINTF("Error:Same List Add\n");
    } else {
        list->prev->next = item;
        item->prev = list->prev;
        item->next = list;
        list->prev = item;
        list->u.count++;
        item->pool = list->pool;
    }
}

/* takes the last item out of a list and returns what it stands for */
void *SndScore_TakeLast(struct AudListItem *list) {
    struct AudListItem *item = list->prev;

    if (item == list) {
        return NULL;
    }
    item->prev->next = list;
    list->prev = item->prev;
    item->prev = NULL;
    list->u.count--;
    return item->u.ptr;
}

/* puts all layers into the list of free ones */
void SndScore_FillSpareLayers(void) {
    s32 i;

    gSndSpareLayers.prev = &gSndSpareLayers;
    gSndSpareLayers.next = &gSndSpareLayers;
    gSndSpareLayers.u.count = 0;
    gSndSpareLayers.pool = NULL;
    for (i = 0; i < 64; i++) {
        gSequenceLayers[i].listItem.u.ptr = &gSequenceLayers[i];
        gSequenceLayers[i].listItem.prev = NULL;
        SndScore_Append(&gSndSpareLayers, &gSequenceLayers[i].listItem);
    }
}

/* reads a byte of a script */
u8 SndScore_ReadByte(struct AudScript *state) {
    u8 value = *(state->pc++);

    return value;
}

/* reads two bytes of a script */
s16 SndScore_ReadWord(struct AudScript *state) {
    s16 value = *(state->pc++) << 8;

    value = *(state->pc++) | value;
    return value;
}

/* reads a number of one byte, or of two if the first has its top bit set */
u16 SndScore_ReadLength(struct AudScript *state) {
    u16 value = *(state->pc++);

    if (value & 0x80) {
        value = (value << 8) & 0x7F00;
        value = *(state->pc++) | value;
    }
    return value;
}

/* runs a layer's script to its next note or rest, and starts that note */
void SndScore_RunLayer(struct AudLayer *layer) {
    struct AudSeqPlayer *player;
    struct AudChannel *channel;
    struct AudScript *state;
    struct AudPortamento *slide;
    struct AudSound *sound;
    struct AudInstrument *instrument;
    struct AudDrum *drum;
    s32 value;
    u32 instId;
    u16 delay;
    u8 cmd;
    s32 soundKept;
    f32 tuning;
    f32 freq;
    f32 freqCmd;
    s32 velocity;
    f32 freqTarget;

    soundKept = 1;
    if (!layer->enabled) {
        return;
    }
    if (layer->delay > 1) {
        layer->delay--;
        if (!layer->muted && (layer->delay <= layer->gateDelay)) {
            SndVoice_FadeForLayer(layer);
            layer->muted = 1;
        }
        return;
    }
    if (!layer->legato) {
        SndVoice_FadeForLayer(layer);
    }
    if (((layer->portamento.mode & ~0x80) == 1) || ((layer->portamento.mode & ~0x80) == 2)) {
        layer->portamento.mode = 0;
    }
    channel = layer->channel;
    player = channel->seqPlayer;
    layer->freshKey = 1;
    for (;;) {
        state = &layer->scriptState;
        cmd = SndScore_ReadByte(state);
        if (channel == NULL) {
        }
        if (cmd <= 0xC0) {
            break;
        }
        switch (cmd) {
            case 0xFF: /* return, or the end */
                if (state->depth == 0) {
                    SndScore_StopLayer(layer);
                    return;
                }
                state->pc = state->stack[--state->depth];
                break;
            case 0xFC: /* call */
                if (state->depth >= 4) {
                    AUDIO_PRINTF("Macro Level Over Error!\n");
                }
                delay = SndScore_ReadWord(state);
                state->stack[state->depth++] = state->pc;
                state->pc = player->sequenceStart + delay;
                break;
            case 0xF8: /* start of a loop */
                if (state->depth >= 4) {
                    AUDIO_PRINTF("Macro Level Over Error!\n");
                }
                state->loopsLeft[state->depth] = SndScore_ReadByte(state);
                state->stack[state->depth++] = state->pc;
                break;
            case 0xF7: /* end of a loop */
                state->loopsLeft[state->depth - 1]--;
                if (state->loopsLeft[state->depth - 1] != 0) {
                    state->pc = state->stack[state->depth - 1];
                } else {
                    state->depth--;
                }
                break;
            case 0xFB: /* jump */
                delay = SndScore_ReadWord(state);
                state->pc = player->sequenceStart + delay;
                break;
            case 0xF4: /* jump by a distance */
                state->pc += (s8) SndScore_ReadByte(state);
                break;
            case 0xC1: /* velocity */
            case 0xCA: /* pan */
                value = *(state->pc++);
                if (cmd == 0xC1) {
                    layer->loudness = (f32) (value * value);
                } else {
                    layer->pan = value;
                }
                break;
            case 0xC9: /* gate time */
            case 0xC2: /* transposition */
                value = *(state->pc++);
                if (cmd == 0xC9) {
                    layer->gateTime = value;
                } else {
                    layer->transposition = value;
                }
                break;
            case 0xC4: /* notes run into each other */
            case 0xC5: /* notes are separate */
                if (cmd == 0xC4) {
                    layer->legato = 1;
                } else {
                    layer->legato = 0;
                }
                SndVoice_FadeForLayer(layer);
                break;
            case 0xC3: /* delay of the notes that do not give one */
                delay = SndScore_ReadLength(state);
                layer->shortNoteDefaultDelay = delay;
                break;
            case 0xC6: /* instrument */
                cmd = SndScore_ReadByte(state);
                if (cmd >= 0x7F) {
                    if (cmd == 0x7F) {
                        layer->instrumentIndex = 0;
                    } else {
                        layer->instrumentIndex = cmd;
                        layer->instrument = NULL;
                    }
                    if (cmd == 0xFF) {
                        layer->adsr.releaseRate = 0;
                    }
                    break;
                }
                if ((layer->instrumentIndex = SndScore_LookupInstrument(channel, cmd, &layer->instrument, &layer->adsr)) == 0) {
                    AUDIO_PRINTF("WARNING: NPRG: cannot change %d\n", cmd);
                    layer->instrumentIndex = 0xFF;
                }
                break;
            case 0xC7: /* slide of the pitch */
                layer->portamento.mode = SndScore_ReadByte(state);
                cmd = SndScore_ReadByte(state) + channel->transposition + layer->transposition + player->transposition;
                if (cmd >= 0x80) {
                    cmd = 0;
                }
                layer->slideKey = cmd;
                if (layer->portamento.mode & 0x80) {
                    layer->portamentoTime = *(state->pc++);
                    break;
                }
                delay = SndScore_ReadLength(state);
                layer->portamentoTime = delay;
                break;
            case 0xC8: /* no slide */
                layer->portamento.mode = 0;
                break;
            case 0xCB: /* envelope and release rate */
                delay = SndScore_ReadWord(state);
                layer->adsr.envelope = player->sequenceStart + delay;
                layer->adsr.releaseRate = SndScore_ReadByte(state);
                break;
            case 0xCC: /* drums do not change the pan */
                layer->keepOwnPan = 1;
                break;
            default:
                switch (cmd & 0xF0) {
                    case 0xD0: /* velocity from the player's table */
                        delay = player->shortLoudnessList[cmd & 0xF];
                        layer->loudness = (f32) (delay * delay);
                        break;
                    case 0xE0: /* gate time from the player's table */
                        layer->gateTime = player->shortGateList[cmd & 0xF];
                        break;
                    default:
                        AUDIO_PRINTF("Audio:Track:NOTE:UNDEFINED NOTE COM. %x\n", cmd);
                        break;
                }
                break;
        }
    }
    state = &layer->scriptState;
    if (cmd == 0xC0) {
        layer->delay = SndScore_ReadLength(state);
        layer->muted = 1;
    } else {
        layer->muted = 0;
        if (channel->longCommands == 1) {
            switch (cmd & 0xC0) {
                case 0x00:
                    delay = SndScore_ReadLength(state);
                    velocity = *(state->pc++);
                    layer->gateTime = *(state->pc++);
                    layer->lastDelay = delay;
                    break;
                case 0x40:
                    delay = SndScore_ReadLength(state);
                    velocity = *(state->pc++);
                    layer->gateTime = 0;
                    layer->lastDelay = delay;
                    break;
                case 0x80:
                    delay = layer->lastDelay;
                    velocity = *(state->pc++);
                    layer->gateTime = *(state->pc++);
                    break;
            }
            if ((velocity >= 0x80) || (velocity < 0)) {
                AUDIO_PRINTF("Audio: Note:Velocity Error %d\n", velocity);
                velocity = 0x7F;
            }
            layer->loudness = (f32) velocity * (f32) velocity;
            cmd -= (cmd & 0xC0);
        } else {
            switch (cmd & 0xC0) {
                case 0x00:
                    delay = SndScore_ReadLength(state);
                    layer->lastDelay = delay;
                    break;
                case 0x40:
                    delay = layer->shortNoteDefaultDelay;
                    break;
                case 0x80:
                    delay = layer->lastDelay;
                    break;
            }
            cmd -= (cmd & 0xC0);
        }
        layer->delay = delay;
        layer->gateDelay = (layer->gateTime * delay) >> 8;
        if ((player->muted && (channel->muteFlags & 0x40)) || channel->muted) {
            layer->muted = 1;
        } else {
            instId = layer->instrumentIndex;
            if (instId == 0xFF) {
                if (!channel->hasInstrument) {
                    AUDIO_PRINTF("Error: Subtrack no prg.\n");
                    return;
                }
                instId = channel->instrumentIndex;
            }
            if (instId == 0) {
                cmd += channel->transposition + layer->transposition;
                drum = SndVoice_LookupDrum(channel->bankId, cmd);
                if (drum == NULL) {
                    layer->muted = 1;
                    layer->fullDelay = layer->delay;
                    return;
                }
                layer->adsr.envelope = drum->envelope;
                layer->adsr.releaseRate = drum->releaseRate;
                if (!layer->keepOwnPan) {
                    layer->pan = drum->pan;
                }
                layer->sound = &drum->sound;
                layer->pitchScale = layer->sound->tuning;
            } else {
                cmd += player->transposition + channel->transposition + layer->transposition;
                if (cmd >= 0x80) {
                    layer->muted = 1;
                } else {
                    if (layer->instrumentIndex == 0xFF) {
                        instrument = channel->instrument;
                    } else {
                        instrument = layer->instrument;
                    }
                    if (layer->portamento.mode != 0) {
                        if (layer->slideKey < cmd) {
                            velocity = cmd;
                        } else {
                            velocity = layer->slideKey;
                        }
                        if (instrument != NULL) {
                            sound = SndVoice_ChooseSound(instrument, velocity);
                            soundKept = (sound == layer->sound);
                            layer->sound = sound;
                            tuning = sound->tuning;
                        } else {
                            layer->sound = NULL;
                            tuning = 1.0f;
                        }
                        freqCmd = gNoteFrequencies[cmd] * tuning;
                        freqTarget = gNoteFrequencies[layer->slideKey] * tuning;
                        slide = &layer->portamento;
                        switch (layer->portamento.mode & ~0x80) {
                            case 1:
                            case 3:
                            case 5:
                                freq = freqTarget;
                                break;
                            case 2:
                            case 4:
                            default:
                                freq = freqCmd;
                                break;
                        }
                        slide->extent = freqCmd / freq - 1.0f;
                        if (layer->portamento.mode & 0x80) {
                            slide->speed = 32512.0f * (f32) (s32) player->tempo
                                          / ((f32) layer->delay * (f32) gSndTempoScale * (f32) (s32) layer->portamentoTime);
                        } else {
                            slide->speed = 127.0f / (f32) (s32) layer->portamentoTime;
                        }
                        slide->cur = 0.0f;
                        layer->pitchScale = freq;
                        if ((layer->portamento.mode & ~0x80) == 5) {
                            layer->slideKey = cmd;
                        }
                    } else if (instrument != NULL) {
                        sound = SndVoice_ChooseSound(instrument, cmd);
                        soundKept = (sound == layer->sound);
                        layer->sound = sound;
                        layer->pitchScale = gNoteFrequencies[cmd] * sound->tuning;
                    } else {
                        layer->sound = NULL;
                        layer->pitchScale = gNoteFrequencies[cmd];
                    }
                }
            }
            layer->fullDelay = layer->delay;
        }
    }
    if (layer->muted == 1) {
        if ((layer->note != NULL) || layer->legato) {
            SndVoice_FadeForLayer(layer);
        }
        return;
    }
    cmd = 0;
    if (!layer->legato) {
        cmd = 1;
    } else if ((layer->note == NULL) || (layer->status == 0)) {
        cmd = 1;
    } else if (soundKept == 0) {
        SndVoice_FadeForLayer(layer);
        cmd = 1;
    } else if (layer->note->parentLayer != layer) {
        AUDIO_PRINTF("Error: Your assignchannel is stolen.\n");
        cmd = 1;
    } else if (layer->sound == NULL) {
        SndVoice_StartWave(layer->note, layer);
    }
    if (cmd) {
        layer->note = SndVoice_Allot(layer);
    }
    if ((layer->note != NULL) && (layer->note->parentLayer == layer)) {
        SndMod_StartVibrato(layer->note);
    }
}

/* finds an instrument with its envelope; returns its number plus 1, or 0 */
u8 SndScore_LookupInstrument(struct AudChannel *channel, u8 instId, struct AudInstrument **instrumentResult, struct AudAdsrSettings *adsr) {
    struct AudInstrument *instrument = SndVoice_LookupInstrument(channel->bankId, instId);

    if (instrument == NULL) {
        *instrumentResult = NULL;
        return 0;
    }
    adsr->envelope = instrument->envelope;
    adsr->releaseRate = instrument->releaseRate;
    *instrumentResult = instrument;
    instId++;
    return instId;
}

/* sets a channel's instrument: 0x80 and up are synthetic waves, 0x7F is the drums */
void SndScore_ChooseInstrument(struct AudChannel *channel, u8 instId) {
    if (instId >= 0x80) {
        channel->instrumentIndex = instId;
        channel->instrument = NULL;
    } else if (instId == 0x7F) {
        channel->instrumentIndex = 0;
        channel->instrument = (struct AudInstrument *) 1;
    } else {
        if ((channel->instrumentIndex = SndScore_LookupInstrument(channel, instId, &channel->instrument, &channel->adsr)) == 0) {
            channel->hasInstrument = 0;
            return;
        }
    }
    channel->hasInstrument = 1;
}

/* sets a channel's volume from 0 to 0x7F */
void SndScore_SetChannelVolume(struct AudChannel *channel, u8 volume) {
    channel->baseVolume = (s32) volume / 127.0f;
}

/* runs a channel's script until it waits, then its layers. value is the script's one register */
void SndScore_RunChannel(struct AudChannel *channel) {
    struct AudSeqPlayer *player;
    struct AudScript *state;
    u8 cmd;
    s8 temp;
    u8 lowBits;
    u16 delay;
    u8 *data;
    s8 value;
    s32 offset;
    s32 i;

    if (!channel->enabled) {
        return;
    }
    if (channel->stopScript) {
        for (i = 0; i < 4; i++) {
            if (channel->layers[i] != NULL) {
                SndScore_RunLayer(channel->layers[i]);
            }
        }
        return;
    }
    player = channel->seqPlayer;
    if (player->muted && (channel->muteFlags & 0x80)) {
        return;
    }
    state = &channel->scriptState;
    if (channel->delay != 0) {
        channel->delay--;
    }
    if (channel->delay == 0) {
        for (;;) {
            cmd = SndScore_ReadByte(state);
            if (cmd > 0xC0) {
                switch (cmd) {
                case 0xFF: /* return, or the end */
                    if (state->depth == 0) {
                        SndScore_StopChannel(channel);
                        goto done;
                    }
                    state->pc = state->stack[--state->depth];
                    break;
                case 0xFD: /* wait */
                    channel->delay = SndScore_ReadLength(state);
                    goto done;
                case 0xFE: /* wait one tick */
                    goto done;
                case 0xEA: /* end the script, the layers go on */
                    channel->stopScript = 1;
                    goto done;
                case 0xFC: /* call */
                    if (state->depth >= 4) {
                        AUDIO_PRINTF("Audio:Track :Call Macro Level Over Error!\n");
                    }
                    delay = SndScore_ReadWord(state);
                    state->stack[state->depth++] = state->pc;
                    state->pc = player->sequenceStart + delay;
                    break;
                case 0xF8: /* start of a loop */
                    if (state->depth >= 4) {
                        AUDIO_PRINTF("Audio:Track :Loops Macro Level Over Error!\n");
                    }
                    state->loopsLeft[state->depth] = SndScore_ReadByte(state);
                    state->stack[state->depth++] = state->pc;
                    break;
                case 0xF7: /* end of a loop */
                    state->loopsLeft[state->depth - 1]--;
                    if (state->loopsLeft[state->depth - 1] != 0) {
                        state->pc = state->stack[state->depth - 1];
                    } else {
                        state->depth--;
                    }
                    break;
                case 0xF6: /* leave a loop or forget a call */
                    state->depth--;
                    break;
                case 0xF5: /* jump if not negative */
                case 0xF9: /* jump if negative */
                case 0xFA: /* jump if zero */
                case 0xFB: /* jump */
                    delay = SndScore_ReadWord(state);
                    if ((cmd == 0xFA) && (value != 0)) {
                        break;
                    }
                    if ((cmd == 0xF9) && (value >= 0)) {
                        break;
                    }
                    if ((cmd == 0xF5) && (value < 0)) {
                        break;
                    }
                    state->pc = player->sequenceStart + delay;
                    break;
                case 0xF2: /* jump by a distance if negative */
                case 0xF3: /* jump by a distance if zero */
                case 0xF4: /* jump by a distance */
                    temp = SndScore_ReadByte(state);
                    if ((cmd == 0xF3) && (value != 0)) {
                        break;
                    }
                    if ((cmd == 0xF2) && (value >= 0)) {
                        break;
                    }
                    state->pc += temp;
                    break;
                case 0xF1: /* reserve notes */
                    SndVoice_ReturnAll(&channel->notes4);
                    SndVoice_Reserve(&channel->notes4, SndScore_ReadByte(state));
                    break;
                case 0xF0: /* give reserved notes back */
                    SndVoice_ReturnAll(&channel->notes4);
                    break;
                case 0xC2: /* set the table for 0xC5, 0xE4 and 0xB0 */
                    delay = SndScore_ReadWord(state);
                    channel->jumpList = (u8 (*)[][2]) (player->sequenceStart + delay);
                    break;
                case 0xC5: /* set the table to one of its entries */
                    if (value != -1) {
                        data = (*channel->jumpList)[value];
                        delay = (data[0] << 8) + data[1];
                        channel->jumpList = (u8 (*)[][2]) (player->sequenceStart + delay);
                    }
                    break;
                case 0xEB: /* bank and instrument */
                    cmd = SndScore_ReadByte(state);
                    delay = ((u16 *) gSndBankLists)[player->seqId];
                    lowBits = gSndBankLists[delay];
                    cmd = gSndBankLists[delay + lowBits - cmd];
                    if (SndMem_FindCached(&gSndBankCache, CACHE_EITHER, cmd) != NULL) {
                        channel->bankId = cmd;
                    } else {
                        AUDIO_PRINTF("SUB:ERR:BANK %d NOT CACHED.\n", cmd);
                    }
                    /* fallthrough */
                case 0xC1: /* instrument */
                    SndScore_ChooseInstrument(channel, SndScore_ReadByte(state));
                    break;
                case 0xC3: /* notes in the short form */
                    channel->longCommands = 0;
                    break;
                case 0xC4: /* notes in the long form */
                    channel->longCommands = 1;
                    break;
                case 0xDF: /* volume */
                    SndScore_SetChannelVolume(channel, SndScore_ReadByte(state));
                    channel->changes.bits.volume = 1;
                    break;
                case 0xE0: /* second factor of the volume */
                    channel->volumeScale = (s32) SndScore_ReadByte(state) / 128.0f;
                    channel->changes.bits.volume = 1;
                    break;
                case 0xDE: /* pitch factor */
                    delay = SndScore_ReadWord(state);
                    channel->frequencyScale = (s32) delay / 32768.0f;
                    channel->changes.bits.pitchScale = 1;
                    break;
                case 0xD3: /* pitch bend */
                    cmd = SndScore_ReadByte(state) + 0x7F;
                    channel->frequencyScale = gSndBendPitches[cmd];
                    channel->changes.bits.pitchScale = 1;
                    break;
                case 0xDD: /* pan */
                    channel->panSetting = SndScore_ReadByte(state);
                    channel->changes.bits.pan = 1;
                    break;
                case 0xDC: /* weight of the channel's pan against the layers' */
                    channel->channelPanShare = SndScore_ReadByte(state);
                    channel->changes.bits.pan = 1;
                    break;
                case 0xDB: /* transposition */
                    temp = *(state->pc++);
                    channel->transposition = temp;
                    break;
                case 0xDA: /* envelope */
                    delay = SndScore_ReadWord(state);
                    channel->adsr.envelope = player->sequenceStart + delay;
                    break;
                case 0xD9: /* release rate */
                    channel->adsr.releaseRate = SndScore_ReadByte(state);
                    break;
                case 0xD8: /* vibrato extent */
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoDepthLast = cmd * 8;
                    channel->vibratoDepthFirst = 0;
                    channel->vibratoDepthTime = 0;
                    break;
                case 0xD7: /* vibrato rate */
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoSpeedFirst = channel->vibratoSpeedLast = cmd * 32;
                    channel->vibratoSpeedTime = 0;
                    break;
                case 0xE2: /* sliding vibrato extent */
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoDepthFirst = cmd * 8;
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoDepthLast = cmd * 8;
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoDepthTime = cmd * 16;
                    break;
                case 0xE1: /* sliding vibrato rate */
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoSpeedFirst = cmd * 32;
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoSpeedLast = cmd * 32;
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoSpeedTime = cmd * 16;
                    break;
                case 0xE3: /* vibrato delay */
                    cmd = SndScore_ReadByte(state);
                    channel->vibratoDelay = cmd * 16;
                    break;
                case 0xD4: /* reverb volume */
                    channel->echoLevel = SndScore_ReadByte(state);
                    break;
                case 0xC6: /* bank */
                    cmd = SndScore_ReadByte(state);
                    delay = ((u16 *) gSndBankLists)[player->seqId];
                    lowBits = gSndBankLists[delay];
                    cmd = gSndBankLists[delay + lowBits - cmd];
                    if (SndMem_FindCached(&gSndBankCache, CACHE_EITHER, cmd) != NULL) {
                        channel->bankId = cmd;
                    } else {
                        AUDIO_PRINTF("SUB:ERR:BANK %d NOT CACHED.\n", cmd);
                    }
                    break;
                case 0xC7: /* store the value plus a number in the sequence itself */
                    cmd = SndScore_ReadByte(state);
                    delay = SndScore_ReadWord(state);
                    data = player->sequenceStart + delay;
                    *data = (u8) value + cmd;
                    break;
                case 0xC8: /* subtract */
                case 0xC9: /* and */
                case 0xCC: /* set the value */
                    temp = SndScore_ReadByte(state);
                    if (cmd == 0xC8) {
                        value -= temp;
                    } else if (cmd == 0xCC) {
                        value = temp;
                    } else {
                        value &= temp;
                    }
                    break;
                case 0xCA: /* what muting does */
                    channel->muteFlags = SndScore_ReadByte(state);
                    break;
                case 0xCB: /* read a byte of the sequence at the value */
                    delay = SndScore_ReadWord(state);
                    offset = delay + value;
                    value = player->sequenceStart[offset];
                    break;
                case 0xD0: /* stereo */
                    channel->stereo = SndScore_ReadByte(state);
                    break;
                case 0xD1: /* where notes come from */
                    channel->noteSource = SndScore_ReadByte(state);
                    break;
                case 0xD2: /* sustain */
                    channel->adsr.sustain = SndScore_ReadByte(state);
                    break;
                case 0xE5: /* which reverb */
                    channel->reverbIndex = SndScore_ReadByte(state);
                    break;
                case 0xE4: /* call an entry of the table */
                    if (value != -1) {
                        if (state->depth >= 4) {
                            AUDIO_PRINTF("Audio:Track: CTBLCALL Macro Level Over Error!\n");
                        }
                        data = (*channel->jumpList)[value];
                        state->stack[state->depth++] = state->pc;
                        delay = (data[0] << 8) + data[1];
                        state->pc = player->sequenceStart + delay;
                    }
                    break;
                case 0xE6: /* which predictors */
                    channel->bookChoice = SndScore_ReadByte(state);
                    break;
                case 0xE7: /* eight settings from a place in the sequence */
                    delay = SndScore_ReadWord(state);
                    data = player->sequenceStart + delay;
                    channel->muteFlags = *data++;
                    channel->noteSource = *data++;
                    channel->notePriority = *data++;
                    channel->transposition = (s8) *data++;
                    channel->panSetting = *data++;
                    channel->channelPanShare = *data++;
                    channel->echoLevel = *data++;
                    channel->reverbIndex = *data++;
                    channel->changes.bits.pan = 1;
                    break;
                case 0xE8: /* eight settings that follow */
                    channel->muteFlags = SndScore_ReadByte(state);
                    channel->noteSource = SndScore_ReadByte(state);
                    channel->notePriority = SndScore_ReadByte(state);
                    channel->transposition = (s8) SndScore_ReadByte(state);
                    channel->panSetting = SndScore_ReadByte(state);
                    channel->channelPanShare = SndScore_ReadByte(state);
                    channel->echoLevel = SndScore_ReadByte(state);
                    channel->reverbIndex = SndScore_ReadByte(state);
                    channel->changes.bits.pan = 1;
                    break;
                case 0xEC: /* no vibrato, normal pitch */
                    channel->vibratoDepthLast = 0;
                    channel->vibratoDepthFirst = 0;
                    channel->vibratoDepthTime = 0;
                    channel->vibratoSpeedLast = 0;
                    channel->vibratoSpeedFirst = 0;
                    channel->vibratoSpeedTime = 0;
                    channel->frequencyScale = 1.0f;
                    break;
                case 0xE9: /* priority of the notes */
                    channel->notePriority = SndScore_ReadByte(state);
                    break;
                case 0xEF: /* for debugging, prints a byte */
                    SndScore_ReadWord(state);
                    cmd = SndScore_ReadByte(state);
                    AUDIO_PRINTF("[%2x] \n", cmd);
                    break;
                case 0xCD:
                case 0xCE:
                case 0xCF:
                case 0xD5:
                case 0xD6:
                case 0xED:
                case 0xEE:
                default:
                    AUDIO_PRINTF("Err :Sub %x ,address %x:Undefined SubTrack Function %x", channel, state->pc, cmd);
                    break;
                }
            } else {
                lowBits = cmd & 0xF;
                switch (cmd & 0xF0) {
                case 0x00: /* has the layer finished? */
                    if (channel->layers[lowBits] != NULL) {
                        value = channel->layers[lowBits]->finished;
                    } else {
                        value = -1;
                    }
                    break;
                case 0x70: /* set a script variable */
                    channel->scriptPorts[lowBits] = value;
                    break;
                case 0x80: /* read a script variable; the first four are emptied by it */
                    value = channel->scriptPorts[lowBits];
                    if (lowBits < 4) {
                        channel->scriptPorts[lowBits] = -1;
                    }
                    break;
                case 0x50: /* subtract a script variable */
                    value -= channel->scriptPorts[lowBits];
                    break;
                case 0x60: /* wait a few ticks */
                    channel->delay = lowBits;
                    goto done;
                case 0x90: /* start a layer */
                    delay = SndScore_ReadWord(state);
                    if (SndScore_OpenLayer(channel, lowBits) == 0) {
                        channel->layers[lowBits]->scriptState.pc = player->sequenceStart + delay;
                    }
                    break;
                case 0xA0: /* stop a layer */
                    SndScore_CloseLayer(channel, lowBits);
                    break;
                case 0xB0: /* start a layer at an entry of the table */
                    if ((value != -1) && (SndScore_OpenLayer(channel, lowBits) != -1)) {
                        data = (*channel->jumpList)[value];
                        delay = (data[0] << 8) + data[1];
                        channel->layers[lowBits]->scriptState.pc = player->sequenceStart + delay;
                    }
                    break;
                case 0x10: /* start another channel */
                    delay = SndScore_ReadWord(state);
                    SndScore_StartChannel(player, lowBits, player->sequenceStart + delay);
                    break;
                case 0x20: /* stop another channel */
                    SndScore_StopChannel(player->channels[lowBits]);
                    break;
                case 0x30: /* set another channel's script variable */
                    cmd = SndScore_ReadByte(state);
                    player->channels[lowBits]->scriptPorts[cmd] = value;
                    break;
                case 0x40: /* read another channel's script variable */
                    cmd = SndScore_ReadByte(state);
                    value = player->channels[lowBits]->scriptPorts[cmd];
                    break;
                }
            }
        }
    }
done:
    for (i = 0; i < 4; i++) {
        if (channel->layers[i] != NULL) {
            SndScore_RunLayer(channel->layers[i]);
        }
    }
}

/* once an update: goes on with a player's loading, and at each tick of its tempo runs the sequence's main
 * script until it waits, then the channels. value is the script's one register */
void SndScore_RunPlayer(struct AudSeqPlayer *player) {
    struct AudScript *state;
    s32 value;
    u8 cmd;
    u8 mode;
    u8 level;
    s32 volume;
    s32 i;
    u16 delay;
    u8 *data;

    if (!player->enabled) {
        return;
    }
    if (player->bankDma == 1) {
        if (osRecvMesg(player->bankCopyQueue, NULL, 0) == -1) {
            return;
        }
        if (player->bankCopyLeft == 0) {
            player->bankDma = 0;
            SndLoad_RelocateBank(gSndBanks[player->arrivingBank].instruments - 4, gSndSampleFile[player->arrivingBank].offset, gSndBanks[player->arrivingBank].numInstruments,
                          gSndBanks[player->arrivingBank].numDrums);
            gBankLoadStatus[player->arrivingBank] = LOAD_STATUS_IN_USE;
        } else {
            SndLoad_StartNextPart(&player->bankCopyFrom, &player->bankCopyTo, &player->bankCopyLeft, player->bankCopyQueue, player->bankCopyRequest);
        }
        return;
    }
    if (player->seqDma == 1) {
        if (osRecvMesg(player->sequenceCopyQueue, NULL, 0) == -1) {
            return;
        }
        player->seqDma = 0;
        gSeqLoadStatus[player->seqId] = LOAD_STATUS_IN_USE;
    }
    if (((gSeqLoadStatus[player->seqId] >= LOAD_STATUS_IN_USE) == 0) || ((gBankLoadStatus[player->firstBank] >= LOAD_STATUS_IN_USE) == 0)) {
        AUDIO_PRINTF("Disappear Sequence or Bank %d\n", player->seqId);
        SndScore_StopPlayer(player);
        return;
    }
    gSeqLoadStatus[player->seqId] = LOAD_STATUS_IN_USE;
    gBankLoadStatus[player->firstBank] = LOAD_STATUS_IN_USE;
    if (player->muted && (player->muteFlags & 0x80)) {
        return;
    }
    player->tempoSum += player->tempo;
    if (player->tempoSum < gSndTempoScale) {
        return;
    }
    player->tempoSum -= (u16) gSndTempoScale;
    if (player->delay > 1) {
        player->delay--;
    } else {
        state = &player->scriptState;
        player->recalcVolume = 1;
        for (;;) {
            cmd = SndScore_ReadByte(state);
            if (cmd == 0xFF) {
                if (state->depth == 0) {
                    SndScore_StopPlayer(player);
                    break;
                }
                state->pc = state->stack[--state->depth];
            }
            if (cmd == 0xFD) {
                player->delay = SndScore_ReadLength(state);
                break;
            }
            if (cmd == 0xFE) {
                player->delay = 1;
                break;
            }
            if (cmd >= 0xC0) {
                switch (cmd) {
                case 0xFF:
                    break;
                case 0xFC: /* call */
                    if (state->depth >= 4) {
                        AUDIO_PRINTF("Macro Level Over Error!\n");
                    }
                    delay = SndScore_ReadWord(state);
                    state->stack[state->depth++] = state->pc;
                    state->pc = player->sequenceStart + delay;
                    break;
                case 0xF8: /* start of a loop */
                    if (state->depth >= 4) {
                        AUDIO_PRINTF("Macro Level Over Error!\n");
                    }
                    state->loopsLeft[state->depth] = SndScore_ReadByte(state);
                    state->stack[state->depth++] = state->pc;
                    break;
                case 0xF7: /* end of a loop */
                    state->loopsLeft[state->depth - 1]--;
                    if (state->loopsLeft[state->depth - 1] != 0) {
                        state->pc = state->stack[state->depth - 1];
                    } else {
                        state->depth--;
                    }
                    break;
                case 0xF5: /* jump if not negative */
                case 0xF9: /* jump if negative */
                case 0xFA: /* jump if zero */
                case 0xFB: /* jump */
                    delay = SndScore_ReadWord(state);
                    if ((cmd == 0xFA) && (value != 0)) {
                        break;
                    }
                    if ((cmd == 0xF9) && (value >= 0)) {
                        break;
                    }
                    if ((cmd == 0xF5) && (value < 0)) {
                        break;
                    }
                    state->pc = player->sequenceStart + delay;
                    break;
                case 0xF2: /* jump by a distance if negative */
                case 0xF3: /* jump by a distance if zero */
                case 0xF4: /* jump by a distance */
                    level = SndScore_ReadByte(state);
                    if ((cmd == 0xF3) && (value != 0)) {
                        break;
                    }
                    if ((cmd == 0xF2) && (value >= 0)) {
                        break;
                    }
                    state->pc += (s8) level;
                    break;
                case 0xF1: /* reserve notes */
                    SndVoice_ReturnAll(&player->notes4);
                    SndVoice_Reserve(&player->notes4, SndScore_ReadByte(state));
                    break;
                case 0xF0: /* give reserved notes back */
                    SndVoice_ReturnAll(&player->notes4);
                    break;
                case 0xDF: /* transposition */
                    player->transposition = 0;
                    /* fallthrough */
                case 0xDE: /* change of the transposition */
                    player->transposition += (s8) SndScore_ReadByte(state);
                    break;
                case 0xDD: /* tempo */
                case 0xDC: /* change of the tempo */
                    level = SndScore_ReadByte(state);
                    if (cmd == 0xDD) {
                        player->tempo = level * 0x30;
                    } else {
                        player->tempo += (s8) level * 0x30;
                    }
                    if (player->tempo > gSndTempoScale) {
                        player->tempo = gSndTempoScale;
                    }
                    if ((s16) player->tempo <= 0) {
                        player->tempo = 1;
                    }
                    break;
                case 0xDA: /* kind and length of a fade */
                    cmd = SndScore_ReadByte(state);
                    delay = SndScore_ReadWord(state);
                    switch (cmd) {
                    case 0:
                    case 1:
                        if (player->state != 2) {
                            player->fadeFrames = delay;
                            player->state = cmd;
                        }
                        break;
                    case 2:
                        player->fadeFramesLeft = delay;
                        player->state = cmd;
                        player->fadeStep = (0.0f - player->fadeVolume) / (s32) player->fadeFramesLeft;
                        break;
                    }
                    break;
                case 0xDB: /* volume to fade to */
                    volume = SndScore_ReadByte(state);
                    switch (player->state) {
                    case 2:
                        break;
                    case 1:
                        player->state = 0;
                        player->fadeVolume = 0.0f;
                        /* fallthrough */
                    case 0:
                        player->fadeFramesLeft = player->fadeFrames;
                        if (player->fadeFrames != 0) {
                            player->fadeStep = ((volume / 127.0f) - player->fadeVolume) / (s32) (u16) player->fadeFramesLeft;
                        } else {
                            player->fadeVolume = volume / 127.0f;
                        }
                        break;
                    }
                    break;
                case 0xD9: /* second factor of the volume */
                    player->volumeFactor = (s8) SndScore_ReadByte(state) / 127.0f;
                    break;
                case 0xD7: /* set up channels */
                    delay = SndScore_ReadWord(state);
                    SndScore_OpenChannels(player, delay);
                    break;
                case 0xD6: /* stop channels */
                    delay = SndScore_ReadWord(state);
                    SndScore_CloseChannels(player, delay);
                    break;
                case 0xD5: /* volume while muted */
                    player->mutedVolume = (s8) SndScore_ReadByte(state) / 127.0f;
                    break;
                case 0xD4: /* mute */
                    player->muted = 1;
                    break;
                case 0xD3: /* what muting does */
                    player->muteFlags = SndScore_ReadByte(state);
                    break;
                case 0xD1: /* table of gate times */
                case 0xD2: /* table of velocities */
                    delay = SndScore_ReadWord(state);
                    data = player->sequenceStart + delay;
                    if (cmd == 0xD2) {
                        player->shortLoudnessList = data;
                    } else {
                        player->shortGateList = data;
                    }
                    break;
                case 0xD0: /* where notes come from */
                    player->noteSource = SndScore_ReadByte(state);
                    break;
                case 0xCC: /* set the value */
                    value = SndScore_ReadByte(state);
                    break;
                case 0xC9: /* and */
                    value &= SndScore_ReadByte(state);
                    break;
                case 0xC8: /* subtract */
                    value -= SndScore_ReadByte(state);
                    break;
                default:
                    AUDIO_PRINTF("Group:Undefine upper C0h command (%x)\n", cmd);
                    break;
                }
            } else {
                switch (cmd & 0xF0) {
                case 0x00: /* has the channel finished? */
                    value = player->channels[(u8) (cmd & 0xF)]->finished;
                    break;
                case 0x10:
                case 0x20:
                case 0x40:
                case 0x60:
                case 0xA0:
                    break;
                case 0x50: /* subtract the sequence's variation */
                    value -= player->seqVariation[0];
                    break;
                case 0x70: /* set the variation */
                    player->seqVariation[0] = value;
                    break;
                case 0x80: /* read the variation */
                    value = player->seqVariation[0];
                    break;
                case 0x90: /* start a channel */
                    delay = SndScore_ReadWord(state);
                    SndScore_StartChannel(player, cmd & 0xF, player->sequenceStart + delay);
                    break;
                default:
                    AUDIO_PRINTF("Group:Undefined Command\n");
                    break;
                }
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (((u32) player->channels[i] != (u32) &gSndNoChannel) == 1) {
            SndScore_RunChannel(player->channels[i]);
        }
    }
}

/* one update of the driver: all players, then all notes. unused is not read */
void SndScore_RunAll(s32 unused) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gSequencePlayers[i].enabled == 1) {
            SndScore_RunPlayer(&gSequencePlayers[i]);
            SndMod_ApplyPlayer(&gSequencePlayers[i]);
        }
    }
    SndVoice_UpdateAll();
}

/* stops a player and gives it its default settings */
void SndScore_ClearPlayer(s32 playerIndex) {
    struct AudSeqPlayer *player = &gSequencePlayers[playerIndex];

    SndScore_StopPlayer(player);
    player->muted = 0;
    player->delay = 0;
    player->state = 1;
    player->fadeFramesLeft = 0;
    player->fadeFrames = 0;
    player->tempoSum = 0;
    player->tempo = 0x1680;
    player->transposition = 0;
    player->muteFlags = 0xE0;
    player->noteSource = 0;
    player->shortLoudnessList = gSndShortNoteLoudness;
    player->shortGateList = gSndShortNoteGates;
    player->fadeVolume = 1.0f;
    player->volumeFactor = 1.0f;
    player->fadeStep = 0.0f;
    player->savedFadeVolume = 0.0f;
    player->mutedVolume = 0.5f;
}

/* resets all channels, layers and players. The first loop clears 64 layers for each channel, which has 4: it
 * writes far past the channels' own places, into memory that is cleared or set up anyway */
void SndScore_SetupPlayers(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 48; i++) {
        gSequenceChannels[i].seqPlayer = NULL;
        gSequenceChannels[i].enabled = 0;
        for (j = 0; j < 64; j++) {
            gSequenceChannels[i].layers[j] = NULL;
        }
    }
    SndScore_FillSpareLayers();
    for (i = 0; i < 64; i++) {
        gSequenceLayers[i].channel = NULL;
        gSequenceLayers[i].enabled = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            gSequencePlayers[i].channels[j] = &gSndNoChannel;
        }
        gSequencePlayers[i].seqVariation[0] = -1;
        gSequencePlayers[i].bankDma = 0;
        gSequencePlayers[i].seqDma = 0;
        SndVoice_ClearLists(&gSequencePlayers[i].notes4);
        SndScore_ClearPlayer(i);
    }
}
