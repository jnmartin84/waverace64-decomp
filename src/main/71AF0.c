#include "common.h"
#include "audio.h"
#include "audio_ids.h"

extern u8 gAudioHeap[];
extern struct AudReverb gSndEchoes[4];
extern u16 gVolume;
extern s8 gSndEchoCount;
extern struct AudNoteSub *gSndNoteViews;
extern f32 gSndLeftCurves[3][0x400];
extern f32 gSndRightCurves[3][0x400];
extern struct AudPool gSndRoundArea;
extern struct AudPool gSndFixedArea;
extern struct AudPool gSndNoteArea;
extern struct AudPool gSndCacheArea;
extern struct AudPool gSndLastingArea;
extern struct AudPool gSndPassingArea;
extern struct AudMultiPool gSndSequenceCache;
extern struct AudMultiPool gSndBankCache;
extern struct AudMultiPool gSndSpareCache;
extern struct AudSplit4 gSndRoundSplit;
extern struct AudSplit2 gSndCacheSplit;
extern struct AudSplit4 gSndLastingSplit;
extern struct AudSplit4 gSndPassingSplit;
extern u8 gBankLoadStatus[0x40];
extern u8 gSeqLoadStatus[0x100];
extern volatile u8 gAudioResetStatus;
extern u8 gSndRestartPreset;
extern s32 gSndRestartFadeFrames;
extern struct AudNote *gNotes;
extern struct AudSeqPlayer gSequencePlayers[4];
extern struct AudNotePool gSndSpareNotes;
extern u32 gSndSampleBlockCount;
extern struct AudParams gSndRates;
extern s32 gMaxAudioCmds;
extern s32 gMaxSimultaneousNotes;
extern u16 gSndTempoScale;
extern u64 *gAudioCmdBuffers[2];
extern f32 gAudioFrameMsec;
extern s32 gRefreshRate;
extern s16 *gAiBuffers[3];
extern struct AudPreset gSndPresets[];
extern s16 gSndTicksPerBeat;
extern s32 gAudioHeapSize;

/* The audio messages: their print call is compiled out, but the strings stay in .data. */
#define AUDIO_PRINTF

f64 SndMem_RootStep(f64 x, s32 n, f64 a);
f64 SndMem_NthRoot(f64 a, s32 k);
void SndMem_FillVolumeCurves(s32 unused, s32 samplesPerUpdate);
void SndMem_ForgetLoads(void);
void SndMem_DropBank(s32 bankId);
void SndMem_DropSequence(s32 seqId);
void *SndMem_TakeCleared(struct AudPool *pool, u32 size);
void SndMem_SetArea(struct AudPool *pool, void *memory, u32 size);
void SndMem_EmptyLastingCache(struct AudPersistentPool *cache);
void SndMem_EmptyPassingCache(struct AudTemporaryPool *cache);
void SndMem_EmptyArea(struct AudPool *pool);
void SndMem_SplitWhole(s32 fixedSize);
void SndMem_SplitRound(struct AudSplit4 *split);
void SndMem_SplitCaches(struct AudSplit2 *split);
void SndMem_SplitLasting(struct AudSplit4 *split);
void SndMem_SplitPassing(struct AudSplit4 *split);
void *SndMem_TakeForCache(struct AudMultiPool *cache, s32 count, u32 size, s32 cacheMode, s32 id);
void *SndMem_FindCached(struct AudMultiPool *cache, s32 cacheMode, s32 id);
void SndMem_FillFilter(f32 coefA, f32 coefB, u16 *filter);
void SndMem_RefreshEchoes(void);
s32 SndMem_RunRestart(void);
void SndMem_Rebuild(void);

/* one step of Newton's method for the n-th root of a: a better guess than x. Works for n from 9 to 24 */
f64 SndMem_RootStep(f64 x, s32 n, f64 a) {
    f64 x2;
    f64 x4;
    f64 x8;
    s32 exponent;
    f64 power;
    f64 fx;

    x2 = x * x;
    x4 = x2 * x2;
    x8 = x4 * x4;
    exponent = n - 9;
    power = x8;
    if (exponent & 1) {
        power *= x;
    }
    if (exponent & 2) {
        power *= x2;
    }
    if (exponent & 4) {
        power *= x4;
    }
    if (exponent & 8) {
        power *= x8;
    }
    fx = power * x - a;
    power = n * power;
    return x - fx / power;
}

/* the k-th root of a number, to seven places */
f64 SndMem_NthRoot(f64 a, s32 k) {
    f64 root;
    f64 next;
    f64 diff;
    s32 i;

    root = 1.5;
    if (a == 0.0) {
        root = 1.0;
    } else {
        for (i = 0; i < 64; i++) {
            next = SndMem_RootStep(root, k, a);
            diff = next - root;
            if (diff < 0) {
                diff = -diff;
            }
            if (diff < 1e-07) {
                root = next;
                break;
            }
            root = next;
        }
    }
    return root;
}

/* builds the tables from which the synthesis takes the volume's factor for each eight samples: one pair for
 * each of the three possible lengths of an update. unused is not read */
void SndMem_FillVolumeCurves(s32 unused, s32 samplesPerUpdate) {
    s32 i;
    s32 step;
    s32 volume;
    s32 k;

    k = samplesPerUpdate / 8;
    for (i = 0, step = 0; i < 0x400; step += 32, i++) {
        volume = step;
        if (step == 0) {
            volume = 1;
        }
        gSndLeftCurves[0][i] = SndMem_NthRoot(volume, k - 1);
        gSndRightCurves[0][i] = SndMem_NthRoot(1.0 / volume, k - 1) * 65536.0;
        gSndLeftCurves[1][i] = SndMem_NthRoot(volume, k);
        gSndRightCurves[1][i] = SndMem_NthRoot(1.0 / volume, k) * 65536.0;
        gSndLeftCurves[2][i] = SndMem_NthRoot(volume, k + 1);
        gSndRightCurves[2][i] = SndMem_NthRoot(1.0 / volume, k + 1) * 65536.0;
    }
}

/* marks every bank and sequence as not loaded */
void SndMem_ForgetLoads(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        gBankLoadStatus[i] = LOAD_STATUS_NOT_LOADED;
    }
    for (i = 0; i < 0x100; i++) {
        gSeqLoadStatus[i] = LOAD_STATUS_NOT_LOADED;
    }
}

/* a bank's memory is about to be used again: stops the notes that play from it */
void SndMem_DropBank(s32 bankId) {
    s32 i;
    struct AudNote *note;

    for (i = 0; i < gMaxSimultaneousNotes; i++) {
        note = &gNotes[i];
        if (note->noteSub.bankId == bankId) {
            AUDIO_PRINTF("Warning:Kill Note  %x \n", i);
            if (note->playback.priority >= 2) {
                AUDIO_PRINTF("Kill Voice %d (ID %d) %d\n", i, note->noteSub.bankId, note->playback.priority);
                note->playback.parentLayer->enabled = 0;
                note->playback.parentLayer->finished = 1;
            }
            SndVoice_Silence(note);
            SndVoice_Unlink(&note->listItem);
            SndScore_Append(&gSndSpareNotes.disabled, &note->listItem);
        }
    }
}

/* a sequence's memory is about to be used again: stops the players that run it */
void SndMem_DropSequence(s32 seqId) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gSequencePlayers[i].enabled && gSequencePlayers[i].seqId == seqId) {
            AUDIO_PRINTF("Warning: Running Sequence's data disappear!\n");
            SndScore_StopPlayer(&gSequencePlayers[i]);
        }
    }
}

/* takes cleared memory from a pool, rounded up to 16 bytes; NULL when it does not fit */
void *SndMem_TakeCleared(struct AudPool *pool, u32 size) {
    u8 *start;
    u8 *pos;
    u32 alignedSize;

    alignedSize = (size + 0xF) & ~0xF;
    start = pool->cur;
    if (start + alignedSize <= pool->start + pool->size) {
        pool->cur += alignedSize;
        for (pos = start; pos < pool->cur; pos++) {
            *pos = 0;
        }
    } else {
        AUDIO_PRINTF("Heap OverFlow : Not Allocate %d!\n", alignedSize);
        return NULL;
    }
    return start;
}

/* sets up a pool over a piece of memory */
void SndMem_SetArea(struct AudPool *pool, void *memory, u32 size) {
    pool->cur = pool->start = (u8 *) (((u32) memory + 0xF) & ~0xF);
    pool->size = size;
    pool->usedEntries = 0;
}

/* empties a persistent cache */
void SndMem_EmptyLastingCache(struct AudPersistentPool *cache) {
    cache->pool.usedEntries = 0;
    cache->numEntries = 0;
    cache->pool.cur = cache->pool.start;
}

/* empties a temporary cache: one entry grows from the start of its memory, the other from the end */
void SndMem_EmptyPassingCache(struct AudTemporaryPool *cache) {
    cache->pool.usedEntries = 0;
    cache->pool.cur = cache->pool.start;
    cache->nextSide = 0;
    cache->entries[0].ptr = cache->pool.start;
    cache->entries[1].ptr = cache->pool.start + cache->pool.size;
    cache->entries[0].id = -1;
    cache->entries[1].id = -1;
}

/* gives all of a pool's memory back (no caller) */
void SndMem_EmptyArea(struct AudPool *pool) {
    pool->usedEntries = 0;
    pool->cur = pool->start;
}

/* divides the heap: the first part stays for good, the rest is set up again by every reset */
void SndMem_SplitWhole(s32 fixedSize) {
    SndMem_SetArea(&gSndFixedArea, gAudioHeap, fixedSize);
    SndMem_SetArea(&gSndRoundArea, gAudioHeap + fixedSize, gAudioHeapSize - fixedSize);
}

/* divides the session's part: notes and buffers (the split's sequenceShare), sequences and banks (its cacheShare) */
void SndMem_SplitRound(struct AudSplit4 *split) {
    gSndRoundArea.cur = gSndRoundArea.start;
    SndMem_SetArea(&gSndNoteArea, SndMem_TakeCleared(&gSndRoundArea, split->sequenceShare), split->sequenceShare);
    SndMem_SetArea(&gSndCacheArea, SndMem_TakeCleared(&gSndRoundArea, split->cacheShare), split->cacheShare);
    if (gSndCacheArea.start == NULL) {
        AUDIO_PRINTF("DataHeap Not Allocate \n");
    }
}

/* divides the part for sequences and banks into persistent and temporary */
void SndMem_SplitCaches(struct AudSplit2 *split) {
    gSndCacheArea.cur = gSndCacheArea.start;
    SndMem_SetArea(&gSndLastingArea, SndMem_TakeCleared(&gSndCacheArea, split->lastingShare), split->lastingShare);
    if (gSndLastingArea.start == NULL) {
        AUDIO_PRINTF("StayHeap Not Allocate %d\n", split->lastingShare);
    }
    SndMem_SetArea(&gSndPassingArea, SndMem_TakeCleared(&gSndCacheArea, split->passingShare), split->passingShare);
    if (gSndPassingArea.start == NULL) {
        AUDIO_PRINTF("AutoHeap Not Allocate %d\n", split->passingShare);
    }
}

/* divides the persistent part between sequences, banks and a third kind that is never used */
void SndMem_SplitLasting(struct AudSplit4 *split) {
    gSndLastingArea.cur = gSndLastingArea.start;
    SndMem_SetArea(&gSndSequenceCache.persistent.pool, SndMem_TakeCleared(&gSndLastingArea, split->sequenceShare), split->sequenceShare);
    SndMem_SetArea(&gSndBankCache.persistent.pool, SndMem_TakeCleared(&gSndLastingArea, split->bankShare), split->bankShare);
    SndMem_SetArea(&gSndSpareCache.persistent.pool, SndMem_TakeCleared(&gSndLastingArea, split->spareShare), split->spareShare);
    SndMem_EmptyLastingCache(&gSndSequenceCache.persistent);
    SndMem_EmptyLastingCache(&gSndBankCache.persistent);
    SndMem_EmptyLastingCache(&gSndSpareCache.persistent);
}

/* divides the temporary part in the same way */
void SndMem_SplitPassing(struct AudSplit4 *split) {
    gSndPassingArea.cur = gSndPassingArea.start;
    SndMem_SetArea(&gSndSequenceCache.temporary.pool, SndMem_TakeCleared(&gSndPassingArea, split->sequenceShare), split->sequenceShare);
    SndMem_SetArea(&gSndBankCache.temporary.pool, SndMem_TakeCleared(&gSndPassingArea, split->bankShare), split->bankShare);
    SndMem_SetArea(&gSndSpareCache.temporary.pool, SndMem_TakeCleared(&gSndPassingArea, split->spareShare), split->spareShare);
    SndMem_EmptyPassingCache(&gSndSequenceCache.temporary);
    SndMem_EmptyPassingCache(&gSndBankCache.temporary);
    SndMem_EmptyPassingCache(&gSndSpareCache.temporary);
}

/* finds room for a sequence or a bank. cacheMode 0: the temporary cache, where it takes the free or stopped one
 * of the two entries, or pushes one out; 1: the persistent cache; 2: the persistent one, else the temporary */
void *SndMem_TakeForCache(struct AudMultiPool *cache, s32 count, u32 size, s32 cacheMode, s32 id) {
    struct AudTemporaryPool *temporary;
    struct AudPool *pool;
    void *ret;
    u16 status0;
    u16 status1;
    s32 i;
    u32 none;
    u8 *table;
    u8 isBank;

    none = -1;
    if (cacheMode == CACHE_TEMPORARY) {
        temporary = &cache->temporary;
        pool = &cache->temporary.pool;
        if (cache == &gSndSequenceCache) {
            table = gSeqLoadStatus;
            isBank = 0;
        } else if (cache == &gSndBankCache) {
            isBank = 1;
            table = gBankLoadStatus;
        }
        status0 = (temporary->entries[0].id == (s8) none) ? 0 : table[temporary->entries[0].id];
        status1 = (temporary->entries[1].id == (s8) none) ? 0 : table[temporary->entries[1].id];
        if (isBank == 1) {
            AUDIO_PRINTF("Status ID0 : %d  ID1 : %d\n", status0, status1);
            if (status0 == LOAD_STATUS_STOPPING) {
                AUDIO_PRINTF("id 0 is Stopping\n");
                for (i = 0; i < gMaxSimultaneousNotes; i++) {
                    if (gNotes[i].noteSub.bankId == temporary->entries[0].id) {
                        break;
                    }
                }
                if (i == gMaxSimultaneousNotes) {
                    gBankLoadStatus[temporary->entries[0].id] = LOAD_STATUS_STOPPED;
                    status0 = LOAD_STATUS_STOPPED;
                    AUDIO_PRINTF("id 0 is Stop\n");
                }
            }
            if (status1 == LOAD_STATUS_STOPPING) {
                AUDIO_PRINTF("id 1 is Stopping\n");
                for (i = 0; i < gMaxSimultaneousNotes; i++) {
                    if (gNotes[i].noteSub.bankId == temporary->entries[1].id) {
                        break;
                    }
                }
                if (i == gMaxSimultaneousNotes) {
                    gBankLoadStatus[temporary->entries[1].id] = LOAD_STATUS_STOPPED;
                    status1 = LOAD_STATUS_STOPPED;
                    AUDIO_PRINTF("id 1 is Stop\n");
                }
            }
        }
        if (status0 == LOAD_STATUS_NOT_LOADED) {
            temporary->nextSide = 0;
        } else if (status1 == LOAD_STATUS_NOT_LOADED) {
            temporary->nextSide = 1;
        } else {
            AUDIO_PRINTF("WARNING: NO FREE AUTOSEQ AREA.\n");
            if (status0 == LOAD_STATUS_STOPPED && status1 == LOAD_STATUS_STOPPED) {
                goto out;
            }
            if (status0 == LOAD_STATUS_STOPPED) {
                temporary->nextSide = 0;
                goto out;
            }
            if (status1 == LOAD_STATUS_STOPPED) {
                temporary->nextSide = 1;
                goto out;
            }
            AUDIO_PRINTF("WARNING: NO STOP AUTO AREA.\n");
            AUDIO_PRINTF("         AND TRY FORCE TO STOP SIDE \n");
            if (isBank == 0) {
                if (status0 == LOAD_STATUS_IN_USE) {
                    AUDIO_PRINTF("Check ID0  (seq ID %d) Useing ...\n", temporary->entries[0].id);
                    for (i = 0; i < 4; i++) {
                        if (gSequencePlayers[i].enabled && gSequencePlayers[i].seqId == temporary->entries[0].id) {
                            break;
                        }
                    }
                    if (i == 4) {
                        temporary->nextSide = 0;
                        goto out;
                    }
                }
                if (status1 == LOAD_STATUS_IN_USE) {
                    AUDIO_PRINTF("Check ID1  (seq ID %d) Useing ...\n", temporary->entries[1].id);
                    for (i = 0; i < 4; i++) {
                        if (gSequencePlayers[i].enabled && gSequencePlayers[i].seqId == temporary->entries[1].id) {
                            break;
                        }
                    }
                    if (i == 4) {
                        temporary->nextSide = 1;
                        goto out;
                    }
                }
                AUDIO_PRINTF("No Free Seq area.\n");
            } else if (isBank == 1) {
                if (status0 == LOAD_STATUS_IN_USE) {
                    for (i = 0; i < gMaxSimultaneousNotes; i++) {
                        AUDIO_PRINTF("CH %d: ID %d\n", i, gNotes[i].noteSub.bankId);
                        if (gNotes[i].noteSub.bankId == temporary->entries[0].id) {
                            break;
                        }
                    }
                    if (i == gMaxSimultaneousNotes) {
                        temporary->nextSide = 0;
                        goto out;
                    }
                }
                if (status1 == LOAD_STATUS_IN_USE) {
                    for (i = 0; i < gMaxSimultaneousNotes; i++) {
                        if (gNotes[i].noteSub.bankId == temporary->entries[1].id) {
                            break;
                        }
                    }
                    if (i == gMaxSimultaneousNotes) {
                        temporary->nextSide = 1;
                        goto out;
                    }
                }
            }
            if (status0 != LOAD_STATUS_LOADING) {
                temporary->nextSide = 0;
            } else if (status1 != LOAD_STATUS_LOADING) {
                temporary->nextSide = 1;
            } else {
                AUDIO_PRINTF("TWO SIDES ARE LOADING... ALLOC CANCELED.\n");
                return NULL;
            }
        }
out:
        if (temporary->entries[temporary->nextSide].id != (s8) none) {
            table[temporary->entries[temporary->nextSide].id] = LOAD_STATUS_NOT_LOADED;
            if (isBank == 1) {
                SndMem_DropBank(temporary->entries[temporary->nextSide].id);
            }
        }
        switch (temporary->nextSide) {
            case 0:
                temporary->entries[0].ptr = pool->start;
                temporary->entries[0].id = id;
                temporary->entries[0].size = size;
                pool->cur = pool->start + size;
                if (temporary->entries[1].ptr < pool->cur) {
                    AUDIO_PRINTF("WARNING: Before Area Overlaid After.");
                    table[temporary->entries[1].id] = LOAD_STATUS_NOT_LOADED;
                    switch (isBank) {
                        case 0:
                            SndMem_DropSequence(temporary->entries[1].id);
                            break;
                        case 1:
                            SndMem_DropBank(temporary->entries[1].id);
                            break;
                    }
                    temporary->entries[1].id = (s32) none;
                    temporary->entries[1].ptr = pool->start + pool->size;
                }
                ret = temporary->entries[0].ptr;
                break;
            case 1:
                temporary->entries[1].ptr = pool->start + pool->size - size - 0x10;
                temporary->entries[1].id = id;
                temporary->entries[1].size = size;
                if (temporary->entries[1].ptr < pool->cur) {
                    AUDIO_PRINTF("WARNING: After Area Overlaid Before.");
                    table[temporary->entries[0].id] = LOAD_STATUS_NOT_LOADED;
                    switch (isBank) {
                        case 0:
                            SndMem_DropSequence(temporary->entries[0].id);
                            break;
                        case 1:
                            SndMem_DropBank(temporary->entries[0].id);
                            break;
                    }
                    temporary->entries[0].id = (s32) none;
                    pool->cur = pool->start;
                }
                ret = temporary->entries[1].ptr;
                break;
            default:
                AUDIO_PRINTF("MEMORY:SzHeapAlloc ERROR: sza->side %d\n", temporary->nextSide);
                return NULL;
        }
        temporary->nextSide ^= 1;
        return ret;
    }
    ret = SndMem_TakeCleared(&cache->persistent.pool, count * size);
    cache->persistent.entries[cache->persistent.numEntries].ptr = ret;
    if (ret == NULL) {
        switch (cacheMode) {
            case CACHE_EITHER:
                AUDIO_PRINTF("MEMORY:StayHeap OVERFLOW.");
                return SndMem_TakeForCache(cache, count, size, CACHE_TEMPORARY, id);
            case CACHE_PERSISTENT:
                AUDIO_PRINTF("MEMORY:StayHeap OVERFLOW (REQ:%d)", count * size);
                return NULL;
        }
    }
    cache->persistent.entries[cache->persistent.numEntries].id = id;
    cache->persistent.entries[cache->persistent.numEntries].size = size;
    return cache->persistent.entries[cache->persistent.numEntries++].ptr;
}

/* finds a loaded sequence or bank by its number; cacheMode as in SndMem_TakeForCache */
void *SndMem_FindCached(struct AudMultiPool *cache, s32 cacheMode, s32 id) {
    u32 i;
    struct AudTemporaryPool *temporary = &cache->temporary;
    struct AudPersistentPool *persistent;

    if (cacheMode == CACHE_TEMPORARY) {
        if (temporary->entries[0].id == id) {
            temporary->nextSide = 1;
            return temporary->entries[0].ptr;
        } else if (temporary->entries[1].id == id) {
            temporary->nextSide = 0;
            return temporary->entries[1].ptr;
        } else {
            AUDIO_PRINTF("Auto Heap Unhit for ID %d\n", id);
            return NULL;
        }
    }
    persistent = &cache->persistent;
    for (i = 0; i < persistent->numEntries; i++) {
        if (persistent->entries[i].id == id) {
            return persistent->entries[i].ptr;
        }
    }
    if (cacheMode == CACHE_EITHER) {
        return SndMem_FindCached(cache, CACHE_TEMPORARY, id);
    }
    return NULL;
}

/* builds the coefficients of a filter (no caller). The last copy overwrites the first loop's results with
 * entries of the local table that were never set */
void SndMem_FillFilter(f32 coefA, f32 coefB, u16 *filter) {
    s32 i;
    f32 tmp[16];

    tmp[0] = coefB * 262159.0f;
    tmp[8] = coefA * 262159.0f;
    tmp[1] = (coefB * coefA) * 262159.0f;
    tmp[9] = ((coefA * coefA) + coefB) * 262159.0f;
    for (i = 2; i < 8; i++) {
        filter[i] = coefB * tmp[i - 2] + coefA * tmp[i - 1];
        filter[8 + i] = coefB * tmp[6 + i] + coefA * tmp[7 + i];
    }
    for (i = 0; i < 16; i++) {
        filter[i] = tmp[i];
    }
    for (i = 0; i < 8; i++) {
        AUDIO_PRINTF("%d ", filter[i]);
    }
    AUDIO_PRINTF("\n");
    for (i = 8; i < 16; i++) {
        AUDIO_PRINTF("%d ", filter[i]);
    }
    AUDIO_PRINTF("\n");
}

/* lets the reverbs die away, a quarter less each frame */
void SndMem_RefreshEchoes(void) {
    s32 i;

    for (i = 0; i < gSndEchoCount; i++) {
        gSndEchoes[i].reverbGain -= gSndEchoes[i].reverbGain / 4;
    }
}

/* one frame of a reset: stops the players, lets the notes and the reverb fade, clears the output, then sets the
 * heap up again. Returns 0 while no sound may be made */
s32 SndMem_RunRestart(void) {
    s32 i;
    s32 j;

    switch (gAudioResetStatus) {
        case 5:
            for (i = 0; i < 4; i++) {
                SndScore_StopPlayer(&gSequencePlayers[i]);
            }
            gSndRestartFadeFrames = 4;
            gAudioResetStatus--;
            break;
        case 4:
            if (gSndRestartFadeFrames != 0) {
                gSndRestartFadeFrames--;
                SndMem_RefreshEchoes();
            } else {
                for (i = 0; i < gMaxSimultaneousNotes; i++) {
                    if (gNotes[i].noteSub.enabled && gNotes[i].playback.adsr.state != ENVELOPE_OFF) {
                        gNotes[i].playback.adsr.fallStep = gSndRates.frameUpdatesInverse;
                        gNotes[i].playback.adsr.action |= 0x10;
                    }
                }
                gSndRestartFadeFrames = 0x10;
                gAudioResetStatus--;
            }
            break;
        case 3:
            if (gSndRestartFadeFrames != 0) {
                gSndRestartFadeFrames--;
                SndMem_RefreshEchoes();
            } else {
                for (i = 0; i < 3; i++) {
                    for (j = 0; j < 0x500; j++) {
                        gAiBuffers[i][j] = 0;
                    }
                }
                gSndRestartFadeFrames = 4;
                gAudioResetStatus--;
            }
            break;
        case 2:
            if (gSndRestartFadeFrames != 0) {
                gSndRestartFadeFrames--;
            } else {
                gAudioResetStatus--;
            }
            break;
        case 1:
            SndMem_Rebuild();
            gAudioResetStatus = 0;
            break;
    }
    if (gAudioResetStatus < 3) {
        return 0;
    }
    return 1;
}

/* sets up the heap, the notes, the buffers and the reverbs from the chosen preset */
void SndMem_Rebuild(void) {
    struct AudPreset *preset;
    struct AudReverbPreset *settings;
    s16 *mem;
    s32 i;
    s32 j;
    s32 lastingBytes;
    s32 passingBytes;
    s32 cacheMem;
    s32 notesMem;
    struct AudReverb *reverb;

    preset = &gSndPresets[gSndRestartPreset];
    AUDIO_PRINTF("Heap Reconstruct Start %x\n", gSndRestartPreset);
    gSndSampleBlockCount = 0;
    gSndRates.frequency = preset->frequency;
    gSndRates.aiFrequency = osAiSetFrequency(gSndRates.frequency);
    gSndRates.frameSamples = (gSndRates.frequency / gRefreshRate + 0xF) & ~0xF;
    gSndRates.shortestOutput = gSndRates.frameSamples - 0x10;
    gSndRates.longestOutput = gSndRates.frameSamples + 0x10;
    gSndRates.updatesPerFrame = (gSndRates.frameSamples + 0x10) / 160 + 1;
    gSndRates.samplesPerUpdate = (gSndRates.frameSamples / gSndRates.updatesPerFrame) & ~7;
    gSndRates.updateSamplesMax = gSndRates.samplesPerUpdate + 8;
    gSndRates.updateSamplesMin = gSndRates.samplesPerUpdate - 8;
    gSndRates.resampleRate = 32000.0f / (s32) gSndRates.frequency;
    gSndRates.releaseRateScale = 0.001171875f / gSndRates.updatesPerFrame;
    gSndRates.frameUpdatesInverse = 1.0f / gSndRates.updatesPerFrame;
    gMaxSimultaneousNotes = preset->noteCount;
    gVolume = preset->volume;
    gSndTempoScale = (u32) (gSndRates.updatesPerFrame * 2880000.0f / gSndTicksPerBeat / gAudioFrameMsec);
    gSndRates.framesPerTask = preset->framesPerTask;
    gSndRates.frameSamples *= gSndRates.framesPerTask;
    gSndRates.longestOutput *= gSndRates.framesPerTask;
    gSndRates.shortestOutput *= gSndRates.framesPerTask;
    gSndRates.updatesPerFrame *= gSndRates.framesPerTask;
    AUDIO_PRINTF("SFrame Sample %d %d %d\n", gSndRates.shortestOutput, gSndRates.frameSamples, gSndRates.longestOutput);
    gMaxAudioCmds = gMaxSimultaneousNotes * 0x10 * gSndRates.updatesPerFrame + preset->numReverbs * 0x20 + 0x3C8;
    lastingBytes = preset->lastingSequenceBytes + preset->lastingBankBytes;
    passingBytes = preset->passingSequenceBytes + preset->passingBankBytes;
    cacheMem = lastingBytes + passingBytes;
    notesMem = gSndRoundArea.size - cacheMem - 0x100;
    gSndRoundSplit.sequenceShare = notesMem;
    gSndRoundSplit.cacheShare = cacheMem;
    SndMem_SplitRound(&gSndRoundSplit);
    gSndCacheSplit.lastingShare = lastingBytes;
    gSndCacheSplit.passingShare = passingBytes;
    SndMem_SplitCaches(&gSndCacheSplit);
    gSndLastingSplit.sequenceShare = preset->lastingSequenceBytes;
    gSndLastingSplit.bankShare = preset->lastingBankBytes;
    gSndLastingSplit.spareShare = 0;
    SndMem_SplitLasting(&gSndLastingSplit);
    gSndPassingSplit.sequenceShare = preset->passingSequenceBytes;
    gSndPassingSplit.bankShare = preset->passingBankBytes;
    gSndPassingSplit.spareShare = 0;
    SndMem_SplitPassing(&gSndPassingSplit);
    SndMem_ForgetLoads();
    gNotes = SndMem_TakeCleared(&gSndNoteArea, gMaxSimultaneousNotes * sizeof(struct AudNote));
    SndVoice_SetupAll();
    SndVoice_FillIdleList();
    AUDIO_PRINTF("AHPBASE %x\n", gSndNoteArea.start);
    AUDIO_PRINTF("AHPCUR  %x\n", gSndNoteArea.cur);
    AUDIO_PRINTF("HeapTop %x\n", gSndNoteArea.start + gSndNoteArea.size);
    AUDIO_PRINTF("SynoutRate %d / %d \n", gSndRates.aiFrequency, gSndRates.frequency);
    gSndNoteViews = SndMem_TakeCleared(&gSndNoteArea, gSndRates.updatesPerFrame * gMaxSimultaneousNotes * sizeof(struct AudNoteSub));
    for (j = 0; j != 2; j++) {
        gAudioCmdBuffers[j] = SndMem_TakeCleared(&gSndNoteArea, gMaxAudioCmds * sizeof(u64));
    }
    for (j = 0; j < 4; j++) {
        gSndEchoes[j].useReverb = 0;
    }
    gSndEchoCount = preset->numReverbs;
    for (j = 0; j < gSndEchoCount; j++) {
        reverb = &gSndEchoes[j];
        settings = &preset->echoPresets[j];
        reverb->windowSize = settings->windowSize * 64;
        reverb->rateDivisor = settings->rateDivisor;
        reverb->reverbGain = settings->gain;
        AUDIO_PRINTF("FXSIZE %d\n", reverb->windowSize);
        AUDIO_PRINTF("FXCOMP %d\n", reverb->rateDivisor);
        AUDIO_PRINTF("FXDOWN %d\n", reverb->reverbGain);
        reverb->useReverb = 8;
        reverb->ringBufferLeft = SndMem_TakeCleared(&gSndNoteArea, reverb->windowSize * 2);
        reverb->ringBufferRight = SndMem_TakeCleared(&gSndNoteArea, reverb->windowSize * 2);
        reverb->ringWritePos = 0;
        reverb->unk10 = 0;
        reverb->curFrame = 0;
        reverb->ringLength = reverb->windowSize;
        reverb->silentFrames = 2;
        if (reverb->rateDivisor != 1) {
            reverb->resampleMode = 1;
            reverb->resampleRate = 0x8000 / reverb->rateDivisor;
            reverb->leftResampler = SndMem_TakeCleared(&gSndNoteArea, 0x20);
            reverb->rightResampler = SndMem_TakeCleared(&gSndNoteArea, 0x20);
            reverb->unk28 = SndMem_TakeCleared(&gSndNoteArea, 0x20);
            reverb->unk2C = SndMem_TakeCleared(&gSndNoteArea, 0x20);
            for (i = 0; i < gSndRates.updatesPerFrame; i++) {
                mem = SndMem_TakeCleared(&gSndNoteArea, 0x280);
                reverb->items[0][i].leftToReduce = mem;
                reverb->items[0][i].rightToReduce = mem + 0xA0;
                mem = SndMem_TakeCleared(&gSndNoteArea, 0x280);
                reverb->items[1][i].leftToReduce = mem;
                reverb->items[1][i].rightToReduce = mem + 0xA0;
            }
        }
    }
    SndLoad_SetupSampleBlocks(gMaxSimultaneousNotes);
    AUDIO_PRINTF("WaveCacheLen: %d\n", gSndSampleBlockCount);
    SndMem_FillVolumeCurves(0, gSndRates.samplesPerUpdate);
    osWritebackDCacheAll();
    AUDIO_PRINTF("SpecChange Finished\n");
}
