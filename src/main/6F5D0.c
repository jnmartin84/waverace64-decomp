#include "common.h"
#include "audio.h"
#include "audio_ids.h"

struct AudLoop {
    /* 0x00 */ u32 start;
    /* 0x04 */ u32 end;
    /* 0x08 */ u32 count;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ s16 state[16];
};                                                  /* size = 0x30 */
struct AudBook {
    /* 0x0 */ s32 order;
    /* 0x4 */ s32 npredictors;
    /* 0x8 */ s16 book[1];
};

/* the K0 address of a buffer as the RSP wants it */
#define AUD_PHYSICAL(p) ((u8 *) (p) - 0x80000000)
#define aSetVolume32(pkt, f, v, tr)                                     \
{                                                                       \
    Acmd *_a = (Acmd *) pkt;                                            \
                                                                        \
    _a->words.w0 = (_SHIFTL(A_SETVOL, 24, 8) | _SHIFTL(f, 16, 16) |     \
                    _SHIFTL(v, 0, 16));                                 \
    _a->words.w1 = (unsigned int) (tr);                                 \
}

extern struct AudReverb gSndEchoes[4];
extern s16 gVolume;
extern s8 gUseReverb;
extern s8 gSndEchoCount;
extern struct AudNoteSub *gSndNoteViews;
extern f32 gSndLeftCurves[3][0x400];
extern f32 gSndRightCurves[3][0x400];
extern f32 *gSndLeftCurve;
extern f32 *gSndRightCurve;
extern u8 gBankLoadStatus[0x40];
extern struct AudNote *gNotes;
extern struct AudParams gSndRates;
extern s32 gMaxSimultaneousNotes;
extern u32 gAudioErrorFlags;
extern s16 gSndReplacementBooks[];

/* The audio messages: their print call is compiled out, but the strings stay in .data. */
#define AUDIO_PRINTF

void SndMix_NextEchoBlock(s32 blockLength, s32 updateIndex, s32 reverbIndex);
Acmd *SndMix_ReadEcho(Acmd *cmd, u16 dmem, u16 startPos, s32 length, s32 reverbIndex);
Acmd *SndMix_WriteEcho(Acmd *cmd, u16 dmem, u16 startPos, s32 length, s32 reverbIndex);
void SndMix_CopyNoteViews(s32 updateIndex);
Acmd *SndMix_BuildFrame(Acmd *cmdBuf, s32 *commandTotal, s16 *aiBuf, s32 bufLen);
Acmd *SndMix_FetchEcho(Acmd *cmd, s32 bufLen, s16 reverbIndex, s16 updateIndex);
Acmd *SndMix_StoreEcho(Acmd *cmd, s16 reverbIndex, s16 updateIndex);
Acmd *SndMix_BuildUpdate(s16 *aiBuf, s32 bufLen, Acmd *cmd, s32 updateIndex);
Acmd *SndMix_RenderNote(struct AudNote *note, struct AudNoteSub *sub, struct AudSynState *synState,
                    s16 *aiBuf, s32 bufLen, Acmd *cmd);
Acmd *SndMix_FetchWave(Acmd *cmd, struct AudNoteSub *sub, struct AudSynState *synState, s32 samplesToLoad);
Acmd *SndMix_MatchPitch(Acmd *cmd, struct AudSynState *synState, s32 count, u16 pitch, u16 inputAddress, u32 flags);
Acmd *SndMix_RampVolume(Acmd *cmd, struct AudNoteSub *sub, struct AudSynState *synState, s32 bufLen,
                    u16 inputAddress, s32 delayedEar, u32 firstFlags);
Acmd *SndMix_DelayOneEar(Acmd *cmd, struct AudNoteSub *sub, struct AudSynState *synState, s32 bufLen,
                    s32 flags, s32 delayedEar);

/* plans which part of a reverb's ring buffer this update uses (two parts where it wraps round); a reverb
 * that runs at a lower rate first gets the samples saved two frames ago, thinned out */
void SndMix_NextEchoBlock(s32 blockLength, s32 updateIndex, s32 reverbIndex) {
    struct AudReverbItem *item;
    struct AudReverb *reverb;
    s32 src;
    s32 dst;
    s32 count;
    s32 excess;
    s32 pad[3];

    reverb = &gSndEchoes[reverbIndex];
    if (reverb->rateDivisor != 1) {
        if (reverb->silentFrames == 0) {
            item = &reverb->items[reverb->curFrame][updateIndex];
            osInvalDCache(item->leftToReduce, 0x280);
            for (src = 0, dst = 0; dst < item->lengthA / 2; src += reverb->rateDivisor, dst++) {
                reverb->ringBufferLeft[item->startPos + dst] = item->leftToReduce[src];
                reverb->ringBufferRight[item->startPos + dst] = item->rightToReduce[src];
            }
            for (dst = 0; dst < item->lengthB / 2; src += reverb->rateDivisor, dst++) {
                reverb->ringBufferLeft[dst] = item->leftToReduce[src];
                reverb->ringBufferRight[dst] = item->rightToReduce[src];
            }
        }
    }
    item = &reverb->items[reverb->curFrame][updateIndex];
    count = blockLength / reverb->rateDivisor;
    excess = (reverb->ringWritePos + count) - reverb->ringLength;
    if (excess < 0) {
        item->lengthA = count * 2;
        item->lengthB = 0;
        item->startPos = reverb->ringWritePos;
        reverb->ringWritePos += count;
    } else {
        item->lengthA = (count - excess) * 2;
        item->lengthB = excess * 2;
        item->startPos = reverb->ringWritePos;
        reverb->ringWritePos = excess;
    }
    item->reducedSamples = count;
    item->blockLength = blockLength;
}

/* loads a part of both sides of the ring buffer into the signal processor's memory */
Acmd *SndMix_ReadEcho(Acmd *cmd, u16 dmem, u16 startPos, s32 length, s32 reverbIndex) {
    aSetBuffer(cmd++, 0, dmem, 0, length);
    aLoadBuffer(cmd++, AUD_PHYSICAL(&gSndEchoes[reverbIndex].ringBufferLeft[startPos]));
    aSetBuffer(cmd++, 0, dmem + 0x140, 0, length);
    aLoadBuffer(cmd++, AUD_PHYSICAL(&gSndEchoes[reverbIndex].ringBufferRight[startPos]));
    return cmd;
}

/* writes a part of both sides back to the ring buffer */
Acmd *SndMix_WriteEcho(Acmd *cmd, u16 dmem, u16 startPos, s32 length, s32 reverbIndex) {
    aSetBuffer(cmd++, 0, 0, dmem, length);
    aSaveBuffer(cmd++, AUD_PHYSICAL(&gSndEchoes[reverbIndex].ringBufferLeft[startPos]));
    aSetBuffer(cmd++, 0, 0, dmem + 0x140, length);
    aSaveBuffer(cmd++, AUD_PHYSICAL(&gSndEchoes[reverbIndex].ringBufferRight[startPos]));
    return cmd;
}

/* copies the playing notes' settings to the slots of one update; the synthesis reads them from there */
void SndMix_CopyNoteViews(s32 updateIndex) {
    struct AudNoteSub *src;
    struct AudNoteSub *dst;
    s32 i;

    for (i = 0; i < gMaxSimultaneousNotes; i++) {
        src = &gNotes[i].noteSub;
        dst = &gSndNoteViews[(gMaxSimultaneousNotes * updateIndex) + i];
        if (src->enabled) {
            *dst = *src;
            src->needsInit = 0;
        } else {
            dst->enabled = 0;
        }
    }
}

/* builds a frame's command list: runs the sequences for each update, then makes the samples of each */
Acmd *SndMix_BuildFrame(Acmd *cmdBuf, s32 *commandTotal, s16 *aiBuf, s32 bufLen) {
    s32 i;
    s32 j;
    f32 *left;
    f32 *right;
    s32 chunk;
    Acmd *cmd;
    u32 *out;
    s32 table;

    cmd = cmdBuf;
    for (i = gSndRates.updatesPerFrame; i > 0; i--) {
        SndScore_RunAll(i - 1);
        SndMix_CopyNoteViews(gSndRates.updatesPerFrame - i);
    }
    aSegment(cmd++, 0, 0);
    out = (u32 *) aiBuf;
    for (i = gSndRates.updatesPerFrame; i > 0; i--) {
        if (i == 1) {
            left = gSndLeftCurves[table]; right = (f32 *) ((u8 *) gSndRightCurves + (table << 12)); chunk = bufLen;
        } else if (bufLen / i >= gSndRates.updateSamplesMax) {
            table = 2; chunk = gSndRates.updateSamplesMax; left = gSndLeftCurves[2]; right = gSndRightCurves[2];
        } else if (bufLen / i <= gSndRates.updateSamplesMin) {
            left = gSndLeftCurves[0]; right = gSndRightCurves[0]; chunk = gSndRates.updateSamplesMin; table = 0;
        } else {
            table = 1; left = gSndLeftCurves[1]; right = gSndRightCurves[1]; chunk = gSndRates.samplesPerUpdate;
        }
        gSndLeftCurve = left;
        gSndRightCurve = right;
        for (j = 0; j < gSndEchoCount; j++) {
            if (gSndEchoes[j].useReverb != 0) {
                SndMix_NextEchoBlock(chunk, gSndRates.updatesPerFrame - i, j);
            }
        }
        cmd = SndMix_BuildUpdate((s16 *) out, chunk, cmd, gSndRates.updatesPerFrame - i);
        bufLen -= chunk;
        out += chunk;
    }
    for (j = 0; j < gSndEchoCount; j++) {
        if (gSndEchoes[j].silentFrames != 0) {
            gSndEchoes[j].silentFrames--;
        }
        gSndEchoes[j].curFrame ^= 1;
    }
    *commandTotal = cmd - cmdBuf;
    return cmd;
}

/* mixes the reverb's old samples into the output, and turns them down by its gain for the next round */
Acmd *SndMix_FetchEcho(Acmd *cmd, s32 bufLen, s16 reverbIndex, s16 updateIndex) {
    struct AudReverbItem *item;
    s16 start;
    s16 length;

    item = &gSndEchoes[reverbIndex].items[gSndEchoes[reverbIndex].curFrame][updateIndex];
    aClearBuffer(cmd++, 0x740, 0x280);
    if (gSndEchoes[reverbIndex].rateDivisor == 1) {
        cmd = SndMix_ReadEcho(cmd, 0x740, item->startPos, item->lengthA, reverbIndex);
        if (item->lengthB != 0) {
            cmd = SndMix_ReadEcho(cmd, item->lengthA + 0x740, 0, item->lengthB, reverbIndex);
        }
        aSetBuffer(cmd++, 0, 0, 0, 0x280);
        aMix(cmd++, 0, 0x7FFF, 0x740, 0x4C0);
        aMix(cmd++, 0, 0x8000 + gSndEchoes[reverbIndex].reverbGain, 0x740, 0x740);
    } else {
        start = (item->startPos & 7) * 2;
        length = (start + item->lengthA + 0xF) & ~0xF;
        cmd = SndMix_ReadEcho(cmd, 0x20, item->startPos - (start / 2), 0x140, reverbIndex);
        if (item->lengthB != 0) {
            cmd = SndMix_ReadEcho(cmd, length + 0x20, 0, 0x140 - length, reverbIndex);
        }
        aSetBuffer(cmd++, 0, start + 0x20, 0x740, bufLen * 2);
        aResample(cmd++, gSndEchoes[reverbIndex].resampleMode, gSndEchoes[reverbIndex].resampleRate, AUD_PHYSICAL(gSndEchoes[reverbIndex].leftResampler));
        aSetBuffer(cmd++, 0, start + 0x160, 0x880, bufLen * 2);
        aResample(cmd++, gSndEchoes[reverbIndex].resampleMode, gSndEchoes[reverbIndex].resampleRate, AUD_PHYSICAL(gSndEchoes[reverbIndex].rightResampler));
        aSetBuffer(cmd++, 0, 0, 0, 0x280);
        aMix(cmd++, 0, 0x7FFF, 0x740, 0x4C0);
        aMix(cmd++, 0, 0x8000 + gSndEchoes[reverbIndex].reverbGain, 0x740, 0x740);
    }
    return cmd;
}

/* writes the new reverb samples to the ring buffer, or aside for thinning out when the reverb runs slower */
Acmd *SndMix_StoreEcho(Acmd *cmd, s16 reverbIndex, s16 updateIndex) {
    struct AudReverbItem *item;
    s32 pad;

    item = &gSndEchoes[reverbIndex].items[gSndEchoes[reverbIndex].curFrame][updateIndex];
    if (1) {
    }
    if (gSndEchoes[reverbIndex].useReverb != 0) {
        if (gSndEchoes[reverbIndex].rateDivisor == 1) {
            cmd = SndMix_WriteEcho(cmd, 0x740, item->startPos, item->lengthA, reverbIndex);
            if (item->lengthB != 0) {
                cmd = SndMix_WriteEcho(cmd, item->lengthA + 0x740, 0, item->lengthB, reverbIndex);
            }
        } else {
            aSetBuffer(cmd++, 0, 0, 0x740, 0x280);
            aSaveBuffer(cmd++, AUD_PHYSICAL(gSndEchoes[reverbIndex].items[gSndEchoes[reverbIndex].curFrame][updateIndex].leftToReduce));
            gSndEchoes[reverbIndex].resampleMode = 0;
        }
    }
    return cmd;
}

/* makes the samples of one update: the notes sorted by their reverb, then those without one */
Acmd *SndMix_BuildUpdate(s16 *aiBuf, s32 bufLen, Acmd *cmd, s32 updateIndex) {
    struct AudNoteSub *sub;
    s32 pad[1];
    u8 notes[0x34];
    s32 temp;
    s32 i;
    s16 j;
    s16 count;

    count = 0;
    if (gSndEchoCount == 0) {
        for (i = 0; i < gMaxSimultaneousNotes; i++) {
            temp = updateIndex;
            if (gSndNoteViews[(gMaxSimultaneousNotes * temp) + i].enabled) {
                notes[count++] = i;
            }
        }
    } else {
        for (j = 0; j < gSndEchoCount; j++) {
            for (i = 0; i < gMaxSimultaneousNotes; i++) {
                temp = updateIndex;
                sub = &gSndNoteViews[(gMaxSimultaneousNotes * temp) + i];
                if (sub->enabled && j == sub->reverbIndex) {
                    notes[count++] = i;
                }
            }
        }
        for (i = 0; i < gMaxSimultaneousNotes; i++) {
            temp = updateIndex;
            sub = &gSndNoteViews[(gMaxSimultaneousNotes * temp) + i];
            if (sub->enabled && sub->reverbIndex >= gSndEchoCount) {
                notes[count++] = i;
            }
        }
    }
    aClearBuffer(cmd++, 0x4C0, 0x280);
    i = 0;
    for (j = 0; j < gSndEchoCount; j++) {
        gUseReverb = gSndEchoes[j].useReverb;
        if (gUseReverb != 0) {
            cmd = SndMix_FetchEcho(cmd, bufLen, j, updateIndex);
        }
        for (; i < count; i++) {
            temp = updateIndex;
            temp *= gMaxSimultaneousNotes;
            if (j == gSndNoteViews[temp + notes[i]].reverbIndex) {
                cmd = SndMix_RenderNote(&gNotes[notes[i]], &gSndNoteViews[temp + notes[i]],
                                     &gNotes[notes[i]].mixState, aiBuf, bufLen, cmd);
                continue;
            } else {
                break;
            }
        }
        if (gSndEchoes[j].useReverb != 0) {
            cmd = SndMix_StoreEcho(cmd, j, updateIndex);
        }
    }
    for (; i < count; i++) {
        temp = updateIndex;
        temp *= gMaxSimultaneousNotes;
        if ((gBankLoadStatus[gSndNoteViews[temp + notes[i]].bankId] >= LOAD_STATUS_IN_USE) == 1) {
            cmd = SndMix_RenderNote(&gNotes[notes[i]], &gSndNoteViews[temp + notes[i]],
                                 &gNotes[notes[i]].mixState, aiBuf, bufLen, cmd);
        } else {
            gAudioErrorFlags = (gSndNoteViews[temp + notes[i]].bankId + (i << 8)) + 0x10000000;
        }
    }
    temp = bufLen * 2;
    aSetBuffer(cmd++, 0, 0, 0, temp);
    aInterleave(cmd++, 0x4C0, 0x600);
    aSetBuffer(cmd++, 0, 0, 0, temp * 2);
    aSaveBuffer(cmd++, AUD_PHYSICAL(aiBuf));
    return cmd;
}

/* one note: decodes the samples it needs, brings them to its pitch, and mixes them in at its volume */
Acmd *SndMix_RenderNote(struct AudNote *note, struct AudNoteSub *sub, struct AudSynState *synState, s16 *aiBuf, s32 bufLen,
                    Acmd *cmd) {
    s32 pad0[3];
    struct AudSample *sample;
    struct AudLoop *loop;
    s16 *book;
    s32 leftRight;
    u8 *data;
    s32 finished;
    s32 restart;
    s32 flags;
    u16 rate;
    s32 filled;
    s32 aligned;
    s32 samples;
    s32 remaining;
    s32 firstOffset;
    s32 skipHead;
    s32 usable;
    s32 trailing;
    u8 *address;
    s32 processed;
    s32 length;
    s32 blocks;
    s32 end;
    s32 toProcess;
    s32 decoded;
    s32 entries;
    s32 index;
    s32 offset;
    s32 pad6[4];
    s32 parts;
    s32 part;
    s32 pad7[2];
    s32 resampled;
    u16 dmem;
    s32 toLoad;
    u32 fixed;
    s32 pad8;

    book = NULL;
    if (!note->noteSub.enabled) {
        return cmd;
    }
    flags = 0;
    if (sub->needsInit == 1) {
        flags = 1;
        synState->restart = 0;
        synState->positionWhole = 0;
        synState->positionFraction = 0;
        synState->leftNow = 1;
        synState->rightNow = 1;
        synState->prevLeftDelay = 0;
        synState->prevRightDelay = 0;
    }
    rate = sub->pitchStep;
    parts = sub->twoParts + 1;
    fixed = (rate * bufLen * 2) + synState->positionFraction;
    synState->positionFraction = fixed & 0xFFFF;
    toLoad = fixed >> 16;
    if (sub->synthetic) {
        cmd = SndMix_FetchWave(cmd, sub, synState, toLoad);
        dmem = (synState->positionWhole * 2) + 0x180;
        synState->positionWhole += toLoad;
    } else {
        sample = sub->source.sound->sample;
        loop = (struct AudLoop *) sample->loop;
        end = loop->end;
        address = sample->sampleAddr;
        resampled = 0;
        for (part = 0; part < parts; part++) {
            processed = 0;
            filled = 0;
            if (parts == 1) {
                length = toLoad;
            } else if (toLoad & 1) {
                length = (toLoad & ~1) + (part * 2);
            } else {
                length = toLoad;
            }
            if (book != ((struct AudBook *) sample->book)->book) {
                book = ((struct AudBook *) sample->book)->book;
                entries = ((struct AudBook *) sample->book)->order * 16 * ((struct AudBook *) sample->book)->npredictors;
                aLoadADPCM(cmd++, entries, AUD_PHYSICAL(book + sub->bookChoice));
            }
            if (sub->bookChoice) {
                book = gSndReplacementBooks;
            }
            while (processed != length) {
                finished = 0;
                restart = 0;
                toProcess = length - processed;
                skipHead = synState->positionWhole & 0xF;
                remaining = end - synState->positionWhole;
                if (skipHead == 0 && synState->restart == 0) {
                    skipHead = 16;
                }
                usable = 16 - skipHead;
                if (toProcess < remaining) {
                    blocks = (toProcess - usable + 0xF) / 16;
                    decoded = blocks * 16;
                    trailing = usable + decoded - toProcess;
                } else {
                    decoded = remaining - usable;
                    trailing = 0;
                    if (decoded <= 0) {
                        decoded = 0;
                        usable = remaining;
                    }
                    blocks = (decoded + 0xF) / 16;
                    if (loop->count != 0) {
                        restart = 1;
                    } else {
                        finished = 1;
                    }
                }
                if (blocks != 0) {
                    index = (synState->positionWhole - skipHead + 0x10) / 16;
                    if (sample->loaded == 0x81) {
                        data = address + (index * 9);
                    } else {
                        data = SndLoad_FetchSamples((u32) (address + (index * 9)), blocks * 9, flags, &synState->sampleBlock);
                    }
                    offset = (u32) data & 0xF;
                    aSetBuffer(cmd++, 0, 0x3F0, 0, (blocks * 9) + offset);
                    aLoadBuffer(cmd++, AUD_PHYSICAL(data - offset));
                } else {
                    decoded = 0;
                    offset = 0;
                }
                if (synState->restart != 0) {
                    aSetLoop(cmd++, AUD_PHYSICAL(((struct AudLoop *) sample->loop)->state));
                    flags = 2;
                    synState->restart = 0;
                }
                samples = decoded + usable - trailing;
                if (processed == 0) {
                    aSetBuffer(cmd++, 0, offset + 0x3F0, 0x180, decoded * 2);
                    aADPCMdec(cmd++, flags, AUD_PHYSICAL(synState->workBuffers->decoderState));
                    firstOffset = skipHead * 2;
                } else {
                    aligned = (filled + 0x1F) & ~0x1F;
                    aSetBuffer(cmd++, 0, offset + 0x3F0, aligned + 0x180, decoded * 2);
                    aADPCMdec(cmd++, flags, AUD_PHYSICAL(synState->workBuffers->decoderState));
                    aDMEMMove(cmd++, aligned + 0x180 + (skipHead * 2), filled + 0x180, samples * 2);
                }
                processed += samples;
                switch (flags) {
                    case 1:
                        firstOffset = 0;
                        filled = (decoded * 2) + filled;
                        break;
                    case 2:
                        filled = (samples * 2) + filled;
                        break;
                    default:
                        if (filled != 0) {
                            filled = (samples * 2) + filled;
                        } else {
                            filled = (skipHead + samples) * 2;
                        }
                        break;
                }
                flags = 0;
                if (finished) {
                    aClearBuffer(cmd++, filled + 0x180, (length - processed) * 2);
                    sub->finished = 1;
                    note->noteSub.finished = 1;
                    note->noteSub.enabled = 0;
                    break;
                }
                if (restart) {
                    synState->restart = 1;
                    synState->positionWhole = loop->start;
                } else {
                    synState->positionWhole += toProcess;
                }
            }
            switch (parts) {
                case 1:
                    dmem = firstOffset + 0x180;
                    break;
                case 2:
                    switch (part) {
                        case 0:
                            aSetBuffer(cmd++, 0, firstOffset + 0x180, 0x20, length + 4);
                            aResample(cmd++, 1, 0xFF60, AUD_PHYSICAL(synState->workBuffers->spareResampler));
                            resampled = length + 4;
                            dmem = 0x24;
                            if (sub->finished) {
                                aClearBuffer(cmd++, resampled + 0x20, length + 0x10);
                            }
                            break;
                        case 1:
                            aSetBuffer(cmd++, 0, firstOffset + 0x180, 0x160, length + 8);
                            aResample(cmd++, 1, 0xFF60, AUD_PHYSICAL(synState->workBuffers->spareResampler));
                            aDMEMMove(cmd++, 0x164, resampled + 0x20, length + 4);
                            if (sub->finished) {}
                            break;
                    }
                    break;
            }
            if (sub->finished) {
                break;
            }
        }
    }
    flags = 0;
    if (sub->needsInit == 1) {
        flags = 1;
        sub->needsInit = 0;
    }
    cmd = SndMix_MatchPitch(cmd, synState, bufLen * 2, rate, dmem, flags);
    if (sub->leftDelay != 0 || synState->prevLeftDelay != 0) {
        leftRight = 1;
    } else if (sub->rightDelay != 0 || synState->prevRightDelay != 0) {
        leftRight = 2;
    } else {
        leftRight = 0;
    }
    cmd = SndMix_RampVolume(cmd, sub, synState, bufLen, 0, leftRight, flags);
    if (sub->headset) {
        cmd = SndMix_DelayOneEar(cmd, sub, synState, bufLen * 2, flags, leftRight);
    }
    return cmd;
}

/* loads a synthetic wave of 64 samples and repeats it as often as needed */
Acmd *SndMix_FetchWave(Acmd *cmd, struct AudNoteSub *sub, struct AudSynState *synState, s32 samplesToLoad) {
    s32 left;
    s32 repeats;
    s32 i;

    aSetBuffer(cmd++, 0, 0x180, 0, 0x80);
    aLoadBuffer(cmd++, AUD_PHYSICAL(sub->source.samples));
    synState->positionWhole &= 0x3F;
    left = 0x40 - synState->positionWhole;
    if (left < samplesToLoad) {
        repeats = (samplesToLoad - left + 0x3F) / 64;
        for (i = 0; i < repeats; i++) {
            aDMEMMove(cmd++, 0x180, 0x200 + (i * 0x80), 0x80);
        }
    }
    return cmd;
}

/* brings the decoded samples to the note's pitch */
Acmd *SndMix_MatchPitch(Acmd *cmd, struct AudSynState *synState, s32 count, u16 pitch, u16 inputAddress, u32 flags) {
    aSetBuffer(cmd++, 0, inputAddress, 0, count);
    aResample(cmd++, flags, pitch, AUD_PHYSICAL(synState->workBuffers->pitchResampler));
    return cmd;
}

/* mixes the note into the left, right and reverb buffers, with the volume sliding to its new values */
Acmd *SndMix_RampVolume(Acmd *cmd, struct AudNoteSub *sub, struct AudSynState *synState, s32 bufLen, u16 inputAddress, s32 delayedEar,
                    u32 firstFlags) {
    s32 pad[5];
    u16 rightSource;
    u16 leftSource;
    u16 targetLeft;
    u16 targetRight;
    s32 flags;
    s32 leftRamp;
    s32 pad2;
    s32 rightRamp;

    leftSource = synState->leftNow;
    rightSource = synState->rightNow;
    targetLeft = sub->leftVolume << 5;
    targetRight = sub->rightVolume << 5;
    if (targetLeft == 0) {
        targetLeft++;
    }
    if (targetRight == 0) {
        targetRight++;
    }
    synState->leftNow = targetLeft;
    synState->rightNow = targetRight;
    if (sub->headset) {
        aClearBuffer(cmd++, 0x200, 0x140);
        switch (delayedEar) {
            case 1:
                aSetBuffer(cmd++, 0, inputAddress, 0x200, bufLen * 2);
                aSetBuffer(cmd++, 8, 0x600, 0x740, 0x880);
                break;
            case 2:
                aSetBuffer(cmd++, 0, inputAddress, 0x4C0, bufLen * 2);
                aSetBuffer(cmd++, 8, 0x200, 0x740, 0x880);
                break;
            default:
                aSetBuffer(cmd++, 0, inputAddress, 0x4C0, bufLen * 2);
                aSetBuffer(cmd++, 8, 0x600, 0x740, 0x880);
                break;
        }
    } else if (sub->rightBoost) {
        aClearBuffer(cmd++, 0x200, 0x280);
        aSetBuffer(cmd++, 0, inputAddress, 0x200, bufLen * 2);
        aSetBuffer(cmd++, 8, 0x600, 0x340, 0x880);
    } else if (sub->leftBoost) {
        aClearBuffer(cmd++, 0x200, 0x280);
        aSetBuffer(cmd++, 0, inputAddress, 0x4C0, bufLen * 2);
        aSetBuffer(cmd++, 8, 0x200, 0x740, 0x340);
    } else {
        aSetBuffer(cmd++, 0, inputAddress, 0x4C0, bufLen * 2);
        aSetBuffer(cmd++, 8, 0x600, 0x740, 0x880);
    }
    if (targetLeft == leftSource && targetRight == rightSource && !sub->envInit) {
        flags = 0;
    } else {
        flags = 1;
        leftRamp = gSndLeftCurve[targetLeft >> 5] * gSndRightCurve[leftSource >> 5];
        rightRamp = gSndLeftCurve[targetRight >> 5] * gSndRightCurve[rightSource >> 5];
        aSetVolume(cmd++, 6, leftSource, 0, 0);
        aSetVolume(cmd++, 4, rightSource, 0, 0);
        aSetVolume32(cmd++, 2, targetLeft, leftRamp);
        aSetVolume32(cmd++, 0, targetRight, rightRamp);
        aSetVolume(cmd++, 8, gVolume, 0, sub->echoLevel << 8);
    }
    if (gUseReverb != 0 && sub->echoLevel != 0) {
        aEnvMixer(cmd++, flags | 8, AUD_PHYSICAL(synState->workBuffers->mixerState));
        if (sub->rightBoost) {
            aSetBuffer(cmd++, 0, 0, 0, bufLen * 2);
            aMix(cmd++, 0, 0x8000, 0x200, 0x4C0);
            aMix(cmd++, 0, 0x8000, 0x340, 0x740);
        } else if (sub->leftBoost) {
            aSetBuffer(cmd++, 0, 0, 0, bufLen * 2);
            aMix(cmd++, 0, 0x8000, 0x200, 0x600);
            aMix(cmd++, 0, 0x8000, 0x340, 0x880);
        }
    } else {
        aEnvMixer(cmd++, flags, AUD_PHYSICAL(synState->workBuffers->mixerState));
        if (sub->rightBoost) {
            aSetBuffer(cmd++, 0, 0, 0, bufLen * 2);
            aMix(cmd++, 0, 0x8000, 0x200, 0x4C0);
        } else if (sub->leftBoost) {
            aSetBuffer(cmd++, 0, 0, 0, bufLen * 2);
            aMix(cmd++, 0, 0x8000, 0x200, 0x600);
        }
    }
    return cmd;
}

/* for headphones: delays the side further from the sound by a few samples. delayedEar 1 is left, 2 right */
Acmd *SndMix_DelayOneEar(Acmd *cmd, struct AudNoteSub *sub, struct AudSynState *synState, s32 bufLen, s32 flags, s32 delayedEar) {
    u16 dest;
    u16 pitch;
    u8 previous;
    u8 shift;
    u8 unused;

    switch (delayedEar) {
        case 1:
            dest = 0x4C0;
            shift = sub->leftDelay;
            synState->prevRightDelay = 0;
            previous = synState->prevLeftDelay;
            synState->prevLeftDelay = shift;
            break;
        case 2:
            dest = 0x600;
            shift = sub->rightDelay;
            synState->prevLeftDelay = 0;
            previous = synState->prevRightDelay;
            synState->prevRightDelay = shift;
            break;
        default:
            return cmd;
    }
    if (flags != 1) {
        if (previous == 0) {
            aDMEMMove(cmd++, 0x200, 0, 8);
            aClearBuffer(cmd++, 8, 8);
            aDMEMMove(cmd++, 0x200, 0x10, 0x10);
            aSetBuffer(cmd++, 0, 0, 0, 0x20);
            aSaveBuffer(cmd++, AUD_PHYSICAL(synState->workBuffers->earResampler));
            pitch = (bufLen << 0xF) / (bufLen + shift - previous + 8);
            if (pitch) {
                AUDIO_PRINTF("pitch %x: delaybytes %d : olddelay %d\n", pitch, shift, previous);
            }
            aSetBuffer(cmd++, 0, 0x208, 0, bufLen + shift - previous);
            aResample(cmd++, 0, pitch, AUD_PHYSICAL(synState->workBuffers->earResampler));
        } else {
            if (shift == 0) {
                pitch = (bufLen << 0xF) / (bufLen - previous - 4);
            } else {
                pitch = (bufLen << 0xF) / (bufLen + shift - previous);
            }
            if (unused) {
                AUDIO_PRINTF("cont %x: delaybytes %d : olddelay %d\n", pitch, shift, previous);
            }
            aSetBuffer(cmd++, 0, 0x200, 0, bufLen + shift - previous);
            aResample(cmd++, 0, pitch, AUD_PHYSICAL(synState->workBuffers->earResampler));
        }
        if (previous != 0) {
            aSetBuffer(cmd++, 0, 0x200, 0, previous);
            aLoadBuffer(cmd++, AUD_PHYSICAL(synState->workBuffers->earTail));
            aDMEMMove(cmd++, 0, previous + 0x200, bufLen + shift - previous);
        } else {
            aDMEMMove(cmd++, 0, 0x200, bufLen + shift - previous);
        }
    } else {
        aDMEMMove(cmd++, 0x200, 0, bufLen);
        aDMEMMove(cmd++, 0, shift + 0x200, bufLen);
        aClearBuffer(cmd++, 0x200, shift);
    }
    if (shift) {
        aSetBuffer(cmd++, 0, 0, bufLen + 0x200, shift);
        aSaveBuffer(cmd++, AUD_PHYSICAL(synState->workBuffers->earTail));
    }
    aSetBuffer(cmd++, 0, 0, 0, bufLen);
    aMix(cmd++, 0, 0x7FFF, 0x200, dest);
    return cmd;
}
