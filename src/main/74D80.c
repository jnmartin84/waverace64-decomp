#include "common.h"
#include "audio.h"
#include "audio_ids.h"

extern struct AudPool gSndNoteArea;
extern struct AudMultiPool gSndBankCache;
extern u8 gBankLoadStatus[0x40];
extern struct AudNote *gNotes;
extern struct AudNotePool gSndSpareNotes;
extern struct AudBankInfo *gSndBanks;
extern struct AudParams gSndRates;
extern s32 gMaxSimultaneousNotes;
extern s8 gSoundMode;
extern u32 gAudioErrorFlags;
extern struct AudNoteSub gSndSilentNoteView;
extern struct AudNoteSub gSndPlainNoteView;
extern s16 *gWaveSamples[6];                          /* the waves for the instrument numbers from 0x80 */
extern u8 gSndWavePeriods[];
extern u16 gSndHeadphoneDelays[];
extern f32 gSndHeadphonePanCurve[];
extern f32 gStereoPanVolume[];
extern f32 gDefaultPanVolume[];

/* The audio messages: their print call is compiled out, but the strings stay in .data. */
#define AUDIO_PRINTF

void SndVoice_SetView(struct AudNote *note, f32 velocity, u8 pan, u8 echoLevel);
void SndVoice_SetPitch(struct AudNote *note, f32 pitch);
struct AudSound *SndVoice_ChooseSound(struct AudInstrument *instrument, s32 semitone);
struct AudInstrument *SndVoice_LookupInstrument(s32 bankId, s32 instId);
struct AudDrum *SndVoice_LookupDrum(s32 bankId, s32 drumId);
void SndVoice_Start(struct AudNote *note);
void SndVoice_Silence(struct AudNote *note);
void SndVoice_UpdateAll(void);
void SndVoice_EndForLayer(struct AudLayer *layer, s32 target);
void SndVoice_FadeForLayer(struct AudLayer *layer);
void SndVoice_ReleaseForOwner(struct AudLayer *layer);
s32 SndVoice_MakeWave(struct AudNote *note, struct AudLayer *layer, s32 waveId);
void SndVoice_StartWave(struct AudNote *note, struct AudLayer *layer);
void SndVoice_ClearList(struct AudListItem *list);
void SndVoice_ClearLists(struct AudNotePool *pool);
void SndVoice_FillIdleList(void);
void SndVoice_ReturnAll(struct AudNotePool *pool);
void SndVoice_Reserve(struct AudNotePool *pool, s32 count);
void SndVoice_Prepend(struct AudListItem *list, struct AudListItem *item);
void SndVoice_Unlink(struct AudListItem *item);
struct AudNote *SndVoice_FindWeaker(struct AudListItem *list, s32 limit);
void SndVoice_StartForLayer(struct AudNote *note, struct AudLayer *layer);
void SndVoice_ReleaseForLayer(struct AudNote *note, struct AudLayer *wantedLayer);
void SndVoice_HandOver(struct AudNote *note, struct AudLayer *wantedLayer);
struct AudNote *SndVoice_AllotIdle(struct AudNotePool *pool, struct AudLayer *layer);
struct AudNote *SndVoice_AllotFading(struct AudNotePool *pool, struct AudLayer *layer);
struct AudNote *SndVoice_AllotActive(struct AudNotePool *pool, struct AudLayer *layer);
struct AudNote *SndVoice_Allot(struct AudLayer *layer);
void SndVoice_SetupAll(void);

/* sets a note's left and right volume from its volume and pan, by the sound mode (0 stereo, 1 headphones,
 * 3 mono), and its reverb. Pan 0 is left, 0x7F right */
void SndVoice_SetView(struct AudNote *note, f32 velocity, u8 pan, u8 echoLevel) {
    struct AudNoteSub *sub = &note->noteSub;
    f32 volLeft;
    f32 volRight;
    s32 panStep;
    u8 leftBoost;
    u8 rightBoost;

    pan &= 0x7F;
    if (note->noteSub.stereo && gSoundMode == SOUND_MODE_HEADPHONES) {
        panStep = pan >> 3;
        if (panStep > 0xF) {
            panStep = 0xF;
        }
        sub->rightDelay = gSndHeadphoneDelays[panStep];
        sub->leftDelay = gSndHeadphoneDelays[15 - panStep];
        sub->rightBoost = 0;
        sub->leftBoost = 0;
        sub->headset = 1;
        volLeft = gSndHeadphonePanCurve[pan];
        volRight = gSndHeadphonePanCurve[127 - pan];
    } else if (sub->stereo && gSoundMode == SOUND_MODE_STEREO) {
        rightBoost = leftBoost = 0;
        sub->rightDelay = 0;
        sub->leftDelay = 0;
        sub->headset = 0;
        volLeft = gStereoPanVolume[pan];
        volRight = gStereoPanVolume[127 - pan];
        if (pan < 0x20) {
            leftBoost = 1;
        } else if (pan > 0x60) {
            rightBoost = 1;
        }
        sub->rightBoost = rightBoost;
        sub->leftBoost = leftBoost;
    } else if (gSoundMode == SOUND_MODE_MONO) {
        volLeft = 0.707f;
        volRight = 0.707f;
    } else {
        volLeft = gDefaultPanVolume[pan];
        volRight = gDefaultPanVolume[127 - pan];
    }
    if (velocity < 0.0f) {
        AUDIO_PRINTF("Audio: setvol: volume minus %f\n", velocity);
        velocity = 0.0f;
    }
    if (velocity > 32767.0f) {
        AUDIO_PRINTF("Audio: setvol: volume overflow %f\n", velocity);
        velocity = 32767.0f;
    }
    sub->leftVolume = ((s32) (velocity * volLeft) & 0xFFFF) >> 5;
    sub->rightVolume = ((s32) (velocity * volRight) & 0xFFFF) >> 5;
    if (sub->echoLevel != echoLevel) {
        sub->echoLevel = echoLevel;
        sub->envInit = 1;
        return;
    }
    if (sub->needsInit) {
        sub->envInit = 1;
    } else {
        sub->envInit = 0;
    }
}

/* sets the pitch; at twice the sample's rate and more the synthesis works in two parts */
void SndVoice_SetPitch(struct AudNote *note, f32 pitch) {
    f32 rate = 0.0f;
    struct AudNoteSub *sub = &note->noteSub;

    if (pitch < 0.0f) {
        AUDIO_PRINTF("Audio: setpitch: pitch minus %f\n", pitch);
        pitch = 0.0f;
    }
    if (pitch < 2.0f) {
        sub->twoParts = 0;
        if (1.99996f < pitch) {
            rate = 1.99996f;
        } else {
            rate = pitch;
        }
    } else {
        sub->twoParts = 1;
        if (3.99992f < pitch) {
            rate = 1.99996f;
        } else {
            rate = pitch * 0.5f;
        }
    }
    note->noteSub.pitchStep = (s32) (rate * 32768.0f);
}

/* picks an instrument's sound for low, normal or high notes */
struct AudSound *SndVoice_ChooseSound(struct AudInstrument *instrument, s32 semitone) {
    struct AudSound *sound;

    if (semitone < instrument->middleLowest) {
        sound = &instrument->lowSound;
    } else if (semitone <= instrument->middleHighest) {
        sound = &instrument->middleSound;
    } else {
        sound = &instrument->highSound;
    }
    return sound;
}

/* finds an instrument in a loaded bank; NULL and an error code when it is not there */
struct AudInstrument *SndVoice_LookupInstrument(s32 bankId, s32 instId) {
    struct AudInstrument *instrument;

    if ((gBankLoadStatus[bankId] >= LOAD_STATUS_IN_USE) == 0) {
        AUDIO_PRINTF("Audio: voiceman: No bank error %d\n", bankId);
        gAudioErrorFlags = bankId + 0x10000000;
        return NULL;
    }
    if (instId >= gSndBanks[bankId].numInstruments) {
        AUDIO_PRINTF("Audio: voiceman: progNo. overflow %d,%d\n", instId, gSndBanks[bankId].numInstruments);
        gAudioErrorFlags = ((bankId << 8) + instId) + 0x3000000;
        return NULL;
    }
    instrument = gSndBanks[bankId].instruments[instId];
    if (instrument == NULL) {
        AUDIO_PRINTF("Audio: voiceman: progNo. undefined %d,%d\n", bankId, instId);
        gAudioErrorFlags = ((bankId << 8) + instId) + 0x1000000;
        return instrument;
    }
    if (((u32) gSndBankCache.persistent.pool.start <= (u32) instrument
         && (u32) instrument <= (u32) (gSndBankCache.persistent.pool.start + gSndBankCache.persistent.pool.size))
        || ((u32) gSndBankCache.temporary.pool.start <= (u32) instrument
            && (u32) instrument <= (u32) (gSndBankCache.temporary.pool.start + gSndBankCache.temporary.pool.size))) {
        return instrument;
    }
    AUDIO_PRINTF("Audio: voiceman: BAD Voicepointer %x,%d,%d\n", instrument, bankId, instId);
    gAudioErrorFlags = ((bankId << 8) + instId) + 0x2000000;
    return NULL;
}

/* finds a drum in a loaded bank */
struct AudDrum *SndVoice_LookupDrum(s32 bankId, s32 drumId) {
    struct AudDrum *drum;

    if (drumId >= gSndBanks[bankId].numDrums) {
        AUDIO_PRINTF("Audio: voiceman: Percussion Overflow %d,%d\n", drumId, gSndBanks[bankId].numDrums);
        gAudioErrorFlags = ((bankId << 8) + drumId) + 0x4000000;
        return NULL;
    }
    drum = gSndBanks[bankId].drums[drumId];
    if (drum == NULL) {
        AUDIO_PRINTF("Audio: voiceman: Percpointer NULL %d,%d\n", bankId, drumId);
        gAudioErrorFlags = ((bankId << 8) + drumId) + 0x5000000;
    }
    return drum;
}

/* starts the note's envelope, from its layer or else its channel, and resets its synthesis settings */
void SndVoice_Start(struct AudNote *note) {
    if (note->playback.parentLayer->adsr.releaseRate == 0) {
        SndMod_StartEnvelope(&note->playback.adsr, note->playback.parentLayer->channel->adsr.envelope, &note->playback.envelopeVolume);
    } else {
        SndMod_StartEnvelope(&note->playback.adsr, note->playback.parentLayer->adsr.envelope, &note->playback.envelopeVolume);
    }
    note->playback.adsr.state = ENVELOPE_BEGIN;
    note->noteSub = gSndPlainNoteView;
}

/* switches a note off */
void SndVoice_Silence(struct AudNote *note) {
    if (note->noteSub.needsInit == 1) {
        note->noteSub.needsInit = 0;
    } else {
        SndVoice_SetView(note, 0.0f, 0x40, 0);
    }
    note->playback.priority = 0;
    note->noteSub.enabled = 0;
    note->noteSub.finished = 0;
    note->playback.parentLayer = (struct AudLayer *) -1;
    note->playback.formerLayer = (struct AudLayer *) -1;
}

/* once an update: ends notes, hands freed ones to the layers that wait for them, and works out pitch, volume,
 * pan and reverb of those that play */
void SndVoice_UpdateAll(void) {
    s32 i;
    s32 pad;
    struct AudNote *note;
    struct AudPlayback *playback;
    struct AudNoteSub *sub;
    struct AudAttrs *attrs;
    f32 velocity;
    f32 frequency;
    f32 envelopeScale;
    u8 echoLevel;
    u8 bookChoice;
    u8 pan;

    for (i = 0; i < gMaxSimultaneousNotes; i++) {
        note = &gNotes[i];
        playback = &note->playback;
        if (playback->parentLayer != (struct AudLayer *) -1) {
            if ((u32) playback->parentLayer < 0x7FFFFFFF) {
                continue;
            }
            if (!playback->parentLayer->enabled && playback->priority >= 2) {
                goto c;
            } else if (playback->parentLayer->channel->seqPlayer == NULL) {
                AUDIO_PRINTF("CAUTION:SUB IS SEPARATED FROM GROUP");
                SndScore_StopChannel(playback->parentLayer->channel);
                playback->priority = 1;
                continue;
            } else if (playback->parentLayer->channel->seqPlayer->muted) {
                if (playback->parentLayer->channel->muteFlags & 0xC0) {
                    goto c;
                }
            }
            goto d;
c:
            SndVoice_ReleaseForOwner(playback->parentLayer);
            SndVoice_Unlink(&note->listItem);
            SndVoice_Prepend(&note->listItem.pool->decaying, &note->listItem);
            playback->priority = 1;
d:;
        } else if (playback->priority >= 2) {
            continue;
        }
        if (playback->priority != 0) {
            sub = &note->noteSub;
            if (playback->priority == 1 || sub->finished) {
                if (playback->adsr.state == ENVELOPE_OFF || sub->finished) {
                    if (playback->nextLayer != (struct AudLayer *) -1) {
                        SndVoice_Silence(note);
                        if (playback->nextLayer->channel != NULL) {
                            SndVoice_StartForLayer(note, playback->nextLayer);
                            SndMod_StartVibrato(note);
                            SndVoice_Unlink(&note->listItem);
                            SndScore_Append(&note->listItem.pool->active, &note->listItem);
                            playback->nextLayer = (struct AudLayer *) -1;
                        } else {
                            AUDIO_PRINTF("Error:Wait Track disappear\n");
                            SndVoice_Silence(note);
                            SndVoice_Unlink(&note->listItem);
                            SndScore_Append(&note->listItem.pool->disabled, &note->listItem);
                            playback->nextLayer = (struct AudLayer *) -1;
                            goto skip;
                        }
                    } else {
                        SndVoice_Silence(note);
                        SndVoice_Unlink(&note->listItem);
                        SndScore_Append(&note->listItem.pool->disabled, &note->listItem);
                        goto skip;
                    }
                }
            } else if (playback->adsr.state == ENVELOPE_OFF) {
                SndVoice_Silence(note);
                SndVoice_Unlink(&note->listItem);
                SndScore_Append(&note->listItem.pool->disabled, &note->listItem);
                goto skip;
            }
            if (playback->nextLayer != (struct AudLayer *) -1) {
                AUDIO_PRINTF("Slow Release Batting\n");
            }
            envelopeScale = SndMod_StepEnvelope(&playback->adsr);
            SndMod_UpdatePitch(note);
            attrs = &playback->attributes;
            if (playback->priority == 1) {
                frequency = attrs->pitchScale;
                velocity = attrs->velocity;
                pan = attrs->pan;
                echoLevel = attrs->echoLevel;
                bookChoice = sub->bookChoice;
            } else {
                frequency = playback->parentLayer->keyPitch;
                velocity = playback->parentLayer->noteVelocity;
                pan = playback->parentLayer->panForNote;
                echoLevel = playback->parentLayer->channel->echoLevel;
                bookChoice = playback->parentLayer->channel->bookChoice & 7;
            }
            frequency *= playback->vibratoPitch * playback->slidePitch;
            frequency *= gSndRates.resampleRate;
            velocity = velocity * envelopeScale * envelopeScale;
            SndVoice_SetPitch(note, frequency);
            SndVoice_SetView(note, velocity, pan, echoLevel);
            sub->bookChoice = bookChoice;
        skip:;
        }
    }
}

/* lets a layer go of its note, which keeps its last settings and fades out. target 6: decay at the
 * envelope's release rate; 7: release at once, within one frame */
void SndVoice_EndForLayer(struct AudLayer *layer, s32 target) {
    struct AudNote *note;
    struct AudAttrs *attrs;

    if (layer == (struct AudLayer *) -1 || layer->note == NULL) {
        return;
    }
    note = layer->note;
    attrs = &note->playback.attributes;
    if (note->playback.nextLayer == layer) {
        note->playback.nextLayer = (struct AudLayer *) -1;
    }
    if (note->playback.parentLayer != layer) {
        if (note->playback.parentLayer == (struct AudLayer *) -1 && note->playback.nextLayer == (struct AudLayer *) -1
            && note->playback.formerLayer == layer && target != ENVELOPE_FALL) {
            note->playback.adsr.fallStep = gSndRates.frameUpdatesInverse;
            note->playback.adsr.action |= 0x10;
        }
        return;
    }
    layer->status = 0;
    if (note->playback.adsr.state != ENVELOPE_FALL) {
        attrs->pitchScale = layer->keyPitch;
        attrs->velocity = layer->noteVelocity;
        attrs->pan = layer->panForNote;
        if (layer->channel != NULL) {
            attrs->echoLevel = layer->channel->echoLevel;
        }
        note->playback.priority = 1;
        note->playback.formerLayer = note->playback.parentLayer;
        note->playback.parentLayer = (struct AudLayer *) -1;
        if (target == ENVELOPE_LET_GO) {
            note->playback.adsr.fallStep = gSndRates.frameUpdatesInverse;
            note->playback.adsr.action |= 0x10;
        } else {
            note->playback.adsr.action |= 0x20;
            if (layer->adsr.releaseRate == 0) {
                note->playback.adsr.fallStep = layer->channel->adsr.releaseRate * gSndRates.releaseRateScale;
            } else {
                note->playback.adsr.fallStep = layer->adsr.releaseRate * gSndRates.releaseRateScale;
            }
            note->playback.adsr.sustain = (s32) layer->channel->adsr.sustain * note->playback.adsr.current * 0.00390625f;
        }
    }
    if (target == ENVELOPE_FALL) {
        SndVoice_Unlink(&note->listItem);
        SndVoice_Prepend(&note->listItem.pool->decaying, &note->listItem);
    }
}

/* ends a layer's note with its normal decay */
void SndVoice_FadeForLayer(struct AudLayer *layer) {
    SndVoice_EndForLayer(layer, ENVELOPE_FALL);
}

/* ends a layer's note quickly */
void SndVoice_ReleaseForOwner(struct AudLayer *layer) {
    SndVoice_EndForLayer(layer, ENVELOPE_LET_GO);
}

/* picks the synthetic wave for a note: by the pitch, the version with 1, 2, 4 or 8 periods in 64 samples */
s32 SndVoice_MakeWave(struct AudNote *note, struct AudLayer *layer, s32 waveId) {
    f32 freq;
    f32 ratio;
    u8 waveOctave;

    waveOctave = 0;
    if (waveId < 0x80) {
        AUDIO_PRINTF("Audio:Wavemem: Bad voiceno (%d)\n", waveId);
        waveId = 0x80;
    }
    freq = layer->pitchScale;
    if (layer->portamento.mode != 0 && 0.0f < layer->portamento.extent) {
        freq *= (layer->portamento.extent + 1.0f);
    }
    if (freq < 1.0f) {
        ratio = 1.0465f;
    } else if (freq < 2.0f) {
        waveOctave = 1;
        ratio = 0.52325f;
    } else if (freq < 4.0f) {
        waveOctave = 2;
        ratio = 0.26263f;
    } else {
        waveOctave = 3;
        ratio = 0.13081f;
    }
    layer->pitchScale *= ratio;
    note->playback.waveId = waveId;
    note->playback.waveOctave = waveOctave;
    note->noteSub.source.samples = &gWaveSamples[waveId - 0x80][waveOctave * 64];
    return waveOctave;
}

/* changes the wave of a note that plays on, and moves its position to fit the new period */
void SndVoice_StartWave(struct AudNote *note, struct AudLayer *layer) {
    s32 oldIndex;
    s32 waveOrIndex;

    waveOrIndex = layer->instrumentIndex;
    if (waveOrIndex == 0xFF) {
        waveOrIndex = layer->channel->instrumentIndex;
    }
    oldIndex = note->playback.waveOctave;
    waveOrIndex = SndVoice_MakeWave(note, layer, waveOrIndex);
    note->mixState.positionWhole = note->mixState.positionWhole * gSndWavePeriods[waveOrIndex] / gSndWavePeriods[oldIndex];
}

/* makes a list empty */
void SndVoice_ClearList(struct AudListItem *list) {
    list->prev = list;
    list->next = list;
    list->u.count = 0;
}

/* makes the four lists of a note pool empty */
void SndVoice_ClearLists(struct AudNotePool *pool) {
    SndVoice_ClearList(&pool->disabled);
    SndVoice_ClearList(&pool->decaying);
    SndVoice_ClearList(&pool->releasing);
    SndVoice_ClearList(&pool->active);
    pool->disabled.pool = pool;
    pool->decaying.pool = pool;
    pool->releasing.pool = pool;
    pool->active.pool = pool;
}

/* puts every note into the common pool */
void SndVoice_FillIdleList(void) {
    s32 i;

    SndVoice_ClearLists(&gSndSpareNotes);
    for (i = 0; i < gMaxSimultaneousNotes; i++) {
        gNotes[i].listItem.u.note = &gNotes[i];
        gNotes[i].listItem.prev = NULL;
        SndScore_Append(&gSndSpareNotes.disabled, &gNotes[i].listItem);
    }
}

/* gives all of a pool's notes back to the common pool */
void SndVoice_ReturnAll(struct AudNotePool *pool) {
    s32 i;
    struct AudListItem *source;
    struct AudListItem *cur;
    struct AudListItem *dest;

    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                source = &pool->disabled;
                dest = &gSndSpareNotes.disabled;
                break;
            case 1:
                source = &pool->decaying;
                dest = &gSndSpareNotes.decaying;
                break;
            case 2:
                source = &pool->releasing;
                dest = &gSndSpareNotes.releasing;
                break;
            case 3:
                source = &pool->active;
                dest = &gSndSpareNotes.active;
                break;
        }
        for (;;) {
            cur = source->next;
            if (cur == source) {
                break;
            }
            if (cur == NULL) {
                AUDIO_PRINTF("Audio: C-Alloc : Dealloc voice is NULL\n");
                break;
            }
            SndVoice_Unlink(cur);
            SndScore_Append(dest, cur);
        }
    }
}

/* gives a pool this many notes from the common pool, unused ones first */
void SndVoice_Reserve(struct AudNotePool *pool, s32 count) {
    s32 i;
    s32 filled;
    struct AudNote *note;
    struct AudListItem *source;
    struct AudListItem *dest;

    SndVoice_ReturnAll(pool);
    for (i = 0, filled = 0; filled < count; i++) {
        if (i == 4) {
            AUDIO_PRINTF("Alloc Error:Dim voice-Alloc %d", count - filled);
            return;
        }
        switch (i) {
            case 0:
                source = &gSndSpareNotes.disabled;
                dest = &pool->disabled;
                break;
            case 1:
                source = &gSndSpareNotes.decaying;
                dest = &pool->decaying;
                break;
            case 2:
                source = &gSndSpareNotes.releasing;
                dest = &pool->releasing;
                break;
            case 3:
                source = &gSndSpareNotes.active;
                dest = &pool->active;
                break;
        }
        while (filled < count) {
            note = SndScore_TakeLast(source);
            if (note == NULL) {
                break;
            }
            SndScore_Append(dest, &note->listItem);
            filled++;
        }
    }
}

/* puts an item at the front of a list, unless it is in one already */
void SndVoice_Prepend(struct AudListItem *list, struct AudListItem *item) {
    if (item->prev == NULL) {
        item->prev = list;
        item->next = list->next;
        list->next->prev = item;
        list->next = item;
        list->u.count++;
        item->pool = list->pool;
    } else {
        AUDIO_PRINTF("Error:Same List Add\n");
    }
}

/* takes an item out of its list */
void SndVoice_Unlink(struct AudListItem *item) {
    if (item->prev != NULL) {
        item->prev->next = item->next;
        item->next->prev = item->prev;
        item->prev = NULL;
    } else {
        AUDIO_PRINTF("Already Cut\n");
    }
}

/* takes the note of the lowest priority out of a list, if that is below the limit */
struct AudNote *SndVoice_FindWeaker(struct AudListItem *list, s32 limit) {
    struct AudListItem *cur;
    struct AudListItem *best;

    cur = list->next;
    if (cur == list) {
        return NULL;
    }
    for (best = cur; cur != list; cur = cur->next) {
        if (best->u.note->playback.priority >= cur->u.note->playback.priority) {
            best = cur;
        }
    }
    if (best == NULL) {
        AUDIO_PRINTF("Audio: C-Alloc : lowerPrio is NULL\n");
        return NULL;
    }
    if (best->u.note->playback.priority >= limit) {
        return NULL;
    }
    SndVoice_Unlink(best);
    return best->u.note;
}

/* starts a note for a layer: priority, sample or synthetic wave, bank and reverb */
void SndVoice_StartForLayer(struct AudNote *note, struct AudLayer *layer) {
    s32 pad[4];
    s32 instId;
    struct AudNoteSub *sub;

    note->playback.formerLayer = (struct AudLayer *) -1;
    note->playback.parentLayer = layer;
    note->playback.priority = layer->channel->notePriority;
    layer->freshKey = 1;
    layer->status = 3;
    layer->note = note;
    layer->channel->lastNote = note;
    layer->channel->lastLayer = layer;
    layer->noteVelocity = 0.0f;
    SndVoice_Start(note);
    instId = layer->instrumentIndex;
    sub = &note->noteSub;
    if (instId == 0xFF) {
        instId = layer->channel->instrumentIndex;
    }
    sub->source.sound = layer->sound;
    if (instId >= 0x80) {
        sub->synthetic = 1;
    } else {
        sub->synthetic = 0;
    }
    if (sub->synthetic) {
        SndVoice_MakeWave(note, layer, instId);
    }
    sub->bankId = layer->channel->bankId;
    sub->stereo = layer->channel->stereo;
    sub->reverbIndex = layer->channel->reverbIndex & 3;
}

/* makes the note's layer let go of it; the new layer gets it when it has faded out */
void SndVoice_ReleaseForLayer(struct AudNote *note, struct AudLayer *wantedLayer) {
    SndVoice_ReleaseForOwner(note->playback.parentLayer);
    note->playback.nextLayer = wantedLayer;
}

/* fades out a note that no layer holds any more, for the new layer */
void SndVoice_HandOver(struct AudNote *note, struct AudLayer *wantedLayer) {
    note->playback.nextLayer = wantedLayer;
    note->playback.priority = 1;
    note->playback.adsr.fallStep = gSndRates.frameUpdatesInverse;
    note->playback.adsr.action |= 0x10;
}

/* gives the layer an unused note of the pool */
struct AudNote *SndVoice_AllotIdle(struct AudNotePool *pool, struct AudLayer *layer) {
    struct AudNote *note;

    note = SndScore_TakeLast(&pool->disabled);
    if (note != NULL) {
        SndVoice_StartForLayer(note, layer);
        SndVoice_Prepend(&pool->active, &note->listItem);
    }
    return note;
}

/* gives the layer a note that is fading out already */
struct AudNote *SndVoice_AllotFading(struct AudNotePool *pool, struct AudLayer *layer) {
    struct AudNote *note;

    note = SndScore_TakeLast(&pool->decaying);
    if (note != NULL) {
        SndVoice_HandOver(note, layer);
        SndScore_Append(&pool->releasing, &note->listItem);
    }
    return note;
}

/* takes a note of lower priority away from another layer */
struct AudNote *SndVoice_AllotActive(struct AudNotePool *pool, struct AudLayer *layer) {
    struct AudNote *note;

    note = SndVoice_FindWeaker(&pool->active, layer->channel->notePriority);
    if (note != NULL) {
        SndVoice_ReleaseForLayer(note, layer);
        SndScore_Append(&pool->releasing, &note->listItem);
    }
    return note;
}

/* finds a note for a layer. The channel's policy says where to look: 1 the layer's own last note, 2 the
 * channel's pool only, 4 the pools of channel and player, 8 the common pool, 0 all three pools */
struct AudNote *SndVoice_Allot(struct AudLayer *layer) {
    struct AudNote *note;
    u32 policy = layer->channel->noteSource;

    if (policy & 1) {
        note = layer->note;
        if (note != NULL && note->playback.formerLayer == layer && note->playback.nextLayer == (struct AudLayer *) -1) {
            SndVoice_HandOver(note, layer);
            SndVoice_Unlink(&note->listItem);
            SndScore_Append(&note->listItem.pool->releasing, &note->listItem);
            return note;
        }
    }
    if (policy & 2) {
        if (!(note = SndVoice_AllotIdle(&layer->channel->notes4, layer))
            && !(note = SndVoice_AllotFading(&layer->channel->notes4, layer))
            && !(note = SndVoice_AllotActive(&layer->channel->notes4, layer))) {
            AUDIO_PRINTF("Sub Limited Warning: Drop Voice");
            layer->status = 0;
            return NULL;
        }
        return note;
    }
    if (policy & 4) {
        if (!(note = SndVoice_AllotIdle(&layer->channel->notes4, layer))
            && !(note = SndVoice_AllotIdle(&layer->channel->seqPlayer->notes4, layer))
            && !(note = SndVoice_AllotFading(&layer->channel->notes4, layer))
            && !(note = SndVoice_AllotFading(&layer->channel->seqPlayer->notes4, layer))
            && !(note = SndVoice_AllotActive(&layer->channel->notes4, layer))
            && !(note = SndVoice_AllotActive(&layer->channel->seqPlayer->notes4, layer))) {
            AUDIO_PRINTF("Warning: Drop Voice");
            layer->status = 0;
            return NULL;
        }
        return note;
    }
    if (policy & 8) {
        if (!(note = SndVoice_AllotIdle(&gSndSpareNotes, layer))
            && !(note = SndVoice_AllotFading(&gSndSpareNotes, layer))
            && !(note = SndVoice_AllotActive(&gSndSpareNotes, layer))) {
            AUDIO_PRINTF("Warning: Drop Voice");
            layer->status = 0;
            return NULL;
        }
        return note;
    }
    if (!(note = SndVoice_AllotIdle(&layer->channel->notes4, layer))
        && !(note = SndVoice_AllotIdle(&layer->channel->seqPlayer->notes4, layer))
        && !(note = SndVoice_AllotIdle(&gSndSpareNotes, layer))
        && !(note = SndVoice_AllotFading(&layer->channel->notes4, layer))
        && !(note = SndVoice_AllotFading(&layer->channel->seqPlayer->notes4, layer))
        && !(note = SndVoice_AllotFading(&gSndSpareNotes, layer))
        && !(note = SndVoice_AllotActive(&layer->channel->notes4, layer))
        && !(note = SndVoice_AllotActive(&layer->channel->seqPlayer->notes4, layer))
        && !(note = SndVoice_AllotActive(&gSndSpareNotes, layer))) {
        AUDIO_PRINTF("Warning: Drop Voice");
        layer->status = 0;
        return NULL;
    }
    return note;
}

/* resets all notes and allocates their synthesis buffers */
void SndVoice_SetupAll(void) {
    struct AudNote *note;
    s32 i;

    for (i = 0; i < gMaxSimultaneousNotes; i++) {
        note = &gNotes[i];
        note->noteSub = gSndSilentNoteView;
        note->playback.priority = 0;
        note->playback.parentLayer = (struct AudLayer *) -1;
        note->playback.nextLayer = (struct AudLayer *) -1;
        note->playback.formerLayer = (struct AudLayer *) -1;
        note->playback.waveId = 0;
        note->playback.attributes.velocity = 0.0f;
        note->playback.envelopeVolume = 0;
        note->playback.adsr.state = ENVELOPE_OFF;
        note->playback.adsr.action = 0;
        note->playback.vibrato.active = 0;
        note->playback.portamento.cur = 0.0f;
        note->playback.portamento.speed = 0.0f;
        note->mixState.workBuffers = SndMem_TakeCleared(&gSndNoteArea, sizeof(struct AudSynBuffers));
    }
}
