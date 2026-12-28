#include "common.h"
#include "audio.h"
#include "audio_ids.h"

extern struct AudChannel gSndNoChannel;
extern struct AudParams gSndRates;
extern f32 gSndBendPitches[256];                         /* frequency factors; 1.0 lies at 128 */
extern s16 *gWaveSamples[6];                          /* the waves for the instrument numbers from 0x80 */

/* The audio messages: their print call is compiled out, but the strings stay in .data. */
#define AUDIO_PRINTF

void SndMod_ApplyChannel(struct AudChannel *channel, s32 recalcVolume);
void SndMod_ApplyPlayer(struct AudSeqPlayer *player);
f32 SndMod_StepSlide(struct AudPortamento *portamento);
s16 SndMod_ReadVibratoCurve(struct AudVibrato *vibrato);
f32 SndMod_StepVibrato(struct AudVibrato *vibrato);
void SndMod_UpdatePitch(struct AudNote *note);
void SndMod_StartVibrato(struct AudNote *note);
void SndMod_StartEnvelope(struct AudAdsrState *adsr, struct AudEnvelope *envelope, s16 *unused);
f32 SndMod_StepEnvelope(struct AudAdsrState *adsr);

/* passes a channel's volume, pan and pitch on to the notes of its layers, as far as they changed */
void SndMod_ApplyChannel(struct AudChannel *channel, s32 recalcVolume) {
    f32 volume;
    s32 i;

    if (channel->changes.bits.volume || recalcVolume) {
        volume = channel->baseVolume * channel->volumeScale * channel->seqPlayer->resultVolume;
        if (channel->seqPlayer->muted && (channel->muteFlags & 0x20)) {
            volume = channel->seqPlayer->mutedVolume * volume;
        }
        channel->channelLoudness = volume;
    }
    if (channel->changes.bits.pan) {
        channel->weightedPan = channel->panSetting * channel->channelPanShare;
    }
    for (i = 0; i < 4; i++) {
        struct AudLayer *layer = channel->layers[i];

        if (layer != NULL && layer->enabled && layer->note != NULL) {
            if (layer->freshKey) {
                layer->keyPitch = layer->pitchScale * channel->frequencyScale;
                layer->noteVelocity = layer->loudness * channel->channelLoudness;
                layer->panForNote = (channel->weightedPan + layer->pan * (0x80 - channel->channelPanShare)) >> 7;
                layer->freshKey = 0;
            } else {
                if (channel->changes.bits.pitchScale) {
                    layer->keyPitch = layer->pitchScale * channel->frequencyScale;
                }
                if (channel->changes.bits.volume || recalcVolume) {
                    layer->noteVelocity = layer->loudness * channel->channelLoudness;
                }
                if (channel->changes.bits.pan) {
                    layer->panForNote = (channel->weightedPan + layer->pan * (0x80 - channel->channelPanShare)) >> 7;
                }
            }
        }
    }
    channel->changes.all = 0;
}

/* once an update: moves a player's fade on, and works out the sound of its channels */
void SndMod_ApplyPlayer(struct AudSeqPlayer *player) {
    s32 i;

    if (player->fadeFramesLeft != 0) {
        player->fadeVolume += player->fadeStep;
        player->recalcVolume = 1;
        if (player->fadeVolume > 1.0f) {
            player->fadeVolume = 1.0f;
        }
        if (player->fadeVolume < 0.0f) {
            player->fadeVolume = 0.0f;
        }
        player->fadeFramesLeft--;
        if (player->fadeFramesLeft == 0 && player->state == 2) {
            SndScore_StopPlayer(player);
            return;
        }
    }
    if (player->recalcVolume) {
        player->resultVolume = player->fadeVolume * player->volumeFactor;
    }
    for (i = 0; i < 16; i++) {
        if (((u32) player->channels[i] != (u32) &gSndNoChannel) == 1 && player->channels[i]->enabled == 1) {
            SndMod_ApplyChannel(player->channels[i], player->recalcVolume);
        }
    }
    player->recalcVolume = 0;
}

/* moves a pitch slide on and returns its present factor */
f32 SndMod_StepSlide(struct AudPortamento *portamento) {
    u32 pos;
    f32 result;

    portamento->cur += portamento->speed;
    pos = (u32) portamento->cur;
    if (pos > 127) {
        pos = 127;
    }
    result = (gSndBendPitches[pos + 128] - 1.0f) * portamento->extent + 1.0f;
    return result;
}

/* moves the vibrato on and reads its curve */
s16 SndMod_ReadVibratoCurve(struct AudVibrato *vibrato) {
    s32 index;

    vibrato->time += (s32) vibrato->rate;
    index = (vibrato->time >> 10) & 0x3F;
    return vibrato->curve[index] >> 8;
}

/* the vibrato's present factor for the pitch; its rate and extent slide to the channel's values */
f32 SndMod_StepVibrato(struct AudVibrato *vibrato) {
    s32 pitch;
    f32 extent;
    f32 result;

    if (vibrato->delay != 0) {
        vibrato->delay--;
        return 1;
    }
    if (vibrato->extentRampTime) {
        if (vibrato->extentRampTime == 1) {
            vibrato->extent = (s32) vibrato->channel->vibratoDepthLast;
        } else {
            vibrato->extent += ((s32) vibrato->channel->vibratoDepthLast - vibrato->extent) / (s32) vibrato->extentRampTime;
        }
        vibrato->extentRampTime--;
    } else if (vibrato->channel->vibratoDepthLast != (s32) vibrato->extent) {
        if ((vibrato->extentRampTime = vibrato->channel->vibratoDepthTime) == 0) {
            vibrato->extent = (s32) vibrato->channel->vibratoDepthLast;
        }
    }
    if (vibrato->rateRampTime) {
        if (vibrato->rateRampTime == 1) {
            vibrato->rate = (s32) vibrato->channel->vibratoSpeedLast;
        } else {
            vibrato->rate += ((s32) vibrato->channel->vibratoSpeedLast - vibrato->rate) / (s32) vibrato->rateRampTime;
        }
        vibrato->rateRampTime--;
    } else if (vibrato->channel->vibratoSpeedLast != (s32) vibrato->rate) {
        if ((vibrato->rateRampTime = vibrato->channel->vibratoSpeedTime) == 0) {
            vibrato->rate = (s32) vibrato->channel->vibratoSpeedLast;
        }
    }
    if (vibrato->extent == 0.0f) {
        return 1.0f;
    }
    pitch = SndMod_ReadVibratoCurve(vibrato);
    extent = vibrato->extent * 0.000244140625f;
    result = (gSndBendPitches[pitch + 128] - 1.0f) * extent + 1.0f;
    return result;
}

/* updates a note's pitch slide and vibrato */
void SndMod_UpdatePitch(struct AudNote *note) {
    if (note->playback.portamento.mode != 0) {
        note->playback.slidePitch = SndMod_StepSlide(&note->playback.portamento);
    }
    if (note->playback.vibrato.active && note->playback.parentLayer != (struct AudLayer *) -1) {
        note->playback.vibratoPitch = SndMod_StepVibrato(&note->playback.vibrato);
    }
}

/* starts a note's vibrato and pitch slide with the settings of its channel and layer */
void SndMod_StartVibrato(struct AudNote *note) {
    struct AudVibrato *vibrato;
    struct AudPlayback *playback = (struct AudPlayback *) &note->playback.priority;

    note->playback.vibratoPitch = 1.0f;
    note->playback.slidePitch = 1.0f;
    vibrato = &note->playback.vibrato;
    vibrato->active = 1;
    vibrato->time = 0;
    vibrato->curve = gWaveSamples[2];
    vibrato->channel = note->playback.parentLayer->channel;
    if ((vibrato->extentRampTime = vibrato->channel->vibratoDepthTime) == 0) {
        vibrato->extent = (s32) vibrato->channel->vibratoDepthLast;
    } else {
        vibrato->extent = (s32) vibrato->channel->vibratoDepthFirst;
    }
    if ((vibrato->rateRampTime = vibrato->channel->vibratoSpeedTime) == 0) {
        vibrato->rate = (s32) vibrato->channel->vibratoSpeedLast;
    } else {
        vibrato->rate = (s32) vibrato->channel->vibratoSpeedFirst;
    }
    vibrato->delay = vibrato->channel->vibratoDelay;
    playback->portamento = playback->parentLayer->portamento;
}

/* resets an envelope. unused is not read */
void SndMod_StartEnvelope(struct AudAdsrState *adsr, struct AudEnvelope *envelope, s16 *unused) {
    adsr->action = 0;
    adsr->state = ENVELOPE_OFF;
    adsr->delay = 0;
    adsr->envelope = envelope;
    adsr->current = 0.0f;
}

/* moves an envelope on by one update and returns its level, 0 to 1. Entries of the envelope are a time and a
 * level; the times 0, -1, -2 and -3 mean end, hold, jump and restart */
f32 SndMod_StepEnvelope(struct AudAdsrState *adsr) {
    u8 action = adsr->action;
    u8 state = adsr->state;

    switch (state) {
        case ENVELOPE_OFF:
            return 0.0f;
        case ENVELOPE_BEGIN:
            if (action & 0x40) {
                adsr->state = ENVELOPE_STAY;
                break;
            }
            /* fallthrough */
        case ENVELOPE_ENTER:
            adsr->envelopePoint = 0;
            adsr->state = ENVELOPE_NEXT_POINT;
            /* fallthrough */
        case ENVELOPE_NEXT_POINT:
restart:
            adsr->delay = adsr->envelope[adsr->envelopePoint].delay;
            switch (adsr->delay) {
                case 0:
                    adsr->state = ENVELOPE_OFF;
                    break;
                case -1:
                    adsr->state = ENVELOPE_STAY;
                    break;
                case -2:
                    adsr->envelopePoint = adsr->envelope[adsr->envelopePoint].arg;
                    break;
                case -3:
                    adsr->state = ENVELOPE_BEGIN;
                    break;
                default:
                    if (adsr->delay >= 4) {
                        adsr->delay = adsr->delay * gSndRates.updatesPerFrame / 4;
                    }
                    if (adsr->delay == 0) {
                        adsr->delay = 1;
                    }
                    adsr->target = adsr->envelope[adsr->envelopePoint].arg / 32767.0f;
                    adsr->target = adsr->target * adsr->target;
                    adsr->velocity = (adsr->target - adsr->current) / adsr->delay;
                    adsr->state = ENVELOPE_RAMP;
                    adsr->envelopePoint++;
                    break;
            }
            if (adsr->state != ENVELOPE_RAMP) {
                break;
            }
            /* fallthrough */
        case ENVELOPE_RAMP:
            adsr->current += adsr->velocity;
            if (--adsr->delay <= 0) {
                adsr->state = ENVELOPE_NEXT_POINT;
            }
            break;
        case ENVELOPE_STAY:
            break;
        case ENVELOPE_FALL:
        case ENVELOPE_LET_GO:
            adsr->current -= adsr->fallStep;
            if (adsr->sustain != 0.0f && state == ENVELOPE_FALL) {
                if (adsr->current < adsr->sustain) {
                    adsr->current = adsr->sustain;
                    adsr->delay = 128;
                    adsr->state = ENVELOPE_KEEP;
                }
                break;
            }
            if (adsr->current < 0) {
                adsr->current = 0.0f;
                adsr->state = ENVELOPE_OFF;
            }
            break;
        case ENVELOPE_KEEP:
            if (--adsr->delay == 0) {
                adsr->state = ENVELOPE_LET_GO;
            }
            break;
    }
    if (action & 0x20) {
        adsr->state = ENVELOPE_FALL;
        adsr->action = action & ~0x20;
    }
    if (action & 0x10) {
        adsr->state = ENVELOPE_LET_GO;
        adsr->action = action & ~0x10;
    }
    if (adsr->current < 0.0f) {
        return 0.0f;
    }
    if (adsr->current > 1.0f) {
        AUDIO_PRINTF("Audio:Envp: overflow  %f\n", adsr->current);
        return 1.0f;
    }
    return adsr->current;
}
