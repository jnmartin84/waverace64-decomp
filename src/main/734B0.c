#include "common.h"
#include "audio.h"
#include "audio_ids.h"

extern u8 gAudioHeap[];
extern u64 gAudioGlobalsStart;
extern struct AudPool gSndFixedArea;
extern struct AudPool gSndNoteArea;
extern struct AudMultiPool gSndSequenceCache;
extern struct AudMultiPool gSndBankCache;
extern u8 gBankLoadStatus[0x40];
extern u8 gSeqLoadStatus[0x100];
extern volatile u8 gAudioResetStatus;
extern u8 gSndRestartPreset;
extern struct AudSeqPlayer gSequencePlayers[4];
extern OSMesgQueue gSndFrameCopyQueue;
extern OSMesg gSndFrameCopyMessages[0x40];
extern struct AudIoMesg gSndFrameCopyRequests[0x40];
extern OSMesgQueue gSndCopyQueue;
extern OSMesg gSndCopyMessage;
extern struct AudIoMesg gSndCopyRequest;
extern struct AudDma gSndSampleBlocks[];
extern u32 gSndSampleBlockCount;
extern u32 gSndSampleBlocksShort;
extern s32 D_800452F8;                              /* set to 0 and never read */
extern u8 gSndIdleBlocksShort[0x100];
extern u8 gSndIdleBlocksLong[0x100];
extern u8 gSndIdleShortRead;
extern u8 gSndIdleLongRead;
extern u8 gSndIdleShortWrite;
extern u8 gSndIdleLongWrite;
extern ALSeqFile *gSndSequenceFile;
extern ALSeqFile *gSndBankFile;
extern ALSeqFile *gSndSampleFile;
extern u8 *gSndBankLists;
extern u16 gSequenceCount;
extern struct AudBankInfo *gSndBanks;
extern struct AudParams gSndRates;
extern s32 gSndSampleBlockSize;
extern s32 gMaxSimultaneousNotes;
extern s8 gSoundMode;
extern volatile s32 gAudioFrameCount;
extern s32 gSndFrameCopies;
extern s32 gAudioTaskIndex;
extern s32 gSndOutputIndex;
extern struct AudTask *gAudioTask;
extern struct AudTask gAudioTasks[2];
extern f32 gAudioFrameMsec;
extern s32 gRefreshRate;
extern s16 *gAiBuffers[3];
extern s16 gAiBufferLengths[3];
extern u64 gAudioGlobalsEnd;
extern s32 gAudioHeapSize;
extern s32 gSndFixedAreaSize;
extern volatile s32 gSndStarted;
extern u8 audio_banks_ROM_START[];                               /* the banks in the cartridge: envelopes, instruments, drums */
extern u8 audio_samples_ROM_START[];                               /* the samples */
extern u8 audio_sequences_ROM_START[];                               /* the 33 sequences */
extern u8 audio_sequence_banks_ROM_START[];                               /* which banks each sequence needs */

/* The audio messages: their print call is compiled out, but the strings stay in .data. */
#define AUDIO_PRINTF

void SndLoad_Copy(u32 devAddr, void *dramAddr, u32 size);
void SndLoad_StartCopy(u32 devAddr, void *dramAddr, u32 size, OSMesgQueue *queue, struct AudIoMesg *ioMesg);
void SndLoad_StartNextPart(u8 **devAddr, u8 **dramAddr, s32 *remaining, OSMesgQueue *queue,
                    struct AudIoMesg *ioMesg);
void SndLoad_AgeSampleBlocks(void);
void *SndLoad_FetchSamples(u32 devAddr, u32 size, s32 isStart, u8 *dmaIndex);
void SndLoad_SetupSampleBlocks(s32 unused);
void SndLoad_RelocateSound(struct AudSound *sound, u8 *bankBase, u8 *sampleBase);
void SndLoad_RelocateBank(struct AudBank *bank, u8 *sampleBase, u32 numInstruments, u32 numDrums);
struct AudBank *SndLoad_ReadBank(s32 bankId, s32 cacheMode);
struct AudBank *SndLoad_StartBank(s32 bankId, s32 cacheMode, struct AudSeqPlayer *player);
void *SndLoad_ReadSequence(s32 seqId, s32 cacheMode);
void *SndLoad_StartSequence(s32 seqId, s32 cacheMode, struct AudSeqPlayer *player);
u8 SndLoad_FindAbsentBank(u32 seqId, s32 *loadedCount, s32 *missingCount);
struct AudBank *SndLoad_ReadBanks(s32 seqId, u8 *lastBankId);
void SndLoad_Prepare(u32 seqId, u8 loadChoice);
void SndLoad_PlaySequence(u32 playerIndex, u32 seqId, s32 async);
void SndLoad_PlaySequenceNow(u32 playerIndex, u32 seqId, s32 async);
void SndLoad_Setup(void);

/* copies from the cartridge and waits until it is done */
void SndLoad_Copy(u32 devAddr, void *dramAddr, u32 size) {
    AUDIO_PRINTF("Romcopy %x -> %x ,size %x\n", devAddr, dramAddr, size);
    osInvalDCache(dramAddr, size);
    osPiStartDma(&gSndCopyRequest, 1, 0, devAddr, dramAddr, size, &gSndCopyQueue);
    osRecvMesg(&gSndCopyQueue, 0, 1);
    AUDIO_PRINTF("Romcopyend\n");
}

/* starts a copy from the cartridge; the queue gets a message when it is done */
void SndLoad_StartCopy(u32 devAddr, void *dramAddr, u32 size, OSMesgQueue *queue, struct AudIoMesg *ioMesg) {
    osInvalDCache(dramAddr, size);
    osPiStartDma(ioMesg, 0, 0, devAddr, dramAddr, size, queue);
}

/* starts the next piece of a long copy, 0x1000 bytes at most, and moves the addresses on */
void SndLoad_StartNextPart(u8 **devAddr, u8 **dramAddr, s32 *remaining, OSMesgQueue *queue, struct AudIoMesg *ioMesg) {
    s32 transfer;

    transfer = (*remaining >= 0x1000 ? 0x1000 : *remaining);
    *remaining -= transfer;
    osInvalDCache(*dramAddr, transfer);
    osPiStartDma(ioMesg, 0, 0, (u32) *devAddr, *dramAddr, transfer, queue);
    *devAddr += transfer;
    *dramAddr += transfer;
}

/* each frame: sample buffers that were not used for a while go back to the reuse queues. The buffers of the
 * first list are for samples that play on, those of the second for the start of a sample */
void SndLoad_AgeSampleBlocks(void) {
    u32 i;

    for (i = 0; i < gSndSampleBlocksShort; i++) {
        struct AudDma *dma = &gSndSampleBlocks[i];

        if (dma->ttl != 0) {
            dma->ttl--;
            if (dma->ttl == 0) {
                dma->idleSlot = gSndIdleShortWrite;
                gSndIdleBlocksShort[gSndIdleShortWrite++] = i;
            }
        }
    }
    for (i = gSndSampleBlocksShort; i < gSndSampleBlockCount; i++) {
        struct AudDma *dma = &gSndSampleBlocks[i];

        if (dma->ttl != 0) {
            dma->ttl--;
            if (dma->ttl == 0) {
                dma->idleSlot = gSndIdleLongWrite;
                gSndIdleBlocksLong[gSndIdleLongWrite++] = i;
            }
        }
    }
    D_800452F8 = 0;
}

/* returns the address of a piece of a sample in memory; when no buffer holds it, a copy into one is started.
 * isStart is set for the first piece of a note, and dmaIndex remembers the note's buffer */
void *SndLoad_FetchSamples(u32 devAddr, u32 size, s32 isStart, u8 *dmaIndex) {
    s32 hasDma = 0;
    struct AudDma *dma;
    u32 alignedAddr;
    u32 transfer;
    u32 i;
    u32 index;
    s32 bufferPos;

    if (isStart != 0 || *dmaIndex >= gSndSampleBlocksShort) {
        for (i = gSndSampleBlocksShort; i < gSndSampleBlockCount; i++) {
            dma = &gSndSampleBlocks[i];
            bufferPos = devAddr - dma->source;
            if (0 <= bufferPos && (u32) bufferPos <= dma->bufSize - size) {
                if (dma->ttl == 0 && gSndIdleLongRead != gSndIdleLongWrite) {
                    if (dma->idleSlot != gSndIdleLongRead) {
                        gSndIdleBlocksLong[dma->idleSlot] = gSndIdleBlocksLong[gSndIdleLongRead];
                        gSndSampleBlocks[gSndIdleBlocksLong[gSndIdleLongRead]].idleSlot = dma->idleSlot;
                    }
                    gSndIdleLongRead++;
                }
                dma->ttl = 60;
                *dmaIndex = i;
                return dma->buffer + devAddr - dma->source;
            }
        }
        if (gSndIdleLongRead != gSndIdleLongWrite && isStart != 0) {
            index = gSndIdleBlocksLong[gSndIdleLongRead];
            gSndIdleLongRead++;
            dma = gSndSampleBlocks + index;
            hasDma = 1;
        }
    } else {
        dma = gSndSampleBlocks;
        dma += *dmaIndex;
        bufferPos = devAddr - dma->source;
        if (0 <= bufferPos && (u32) bufferPos <= dma->bufSize - size) {
            if (dma->ttl == 0) {
                if (dma->idleSlot != gSndIdleShortRead) {
                    gSndIdleBlocksShort[dma->idleSlot] = gSndIdleBlocksShort[gSndIdleShortRead];
                    gSndSampleBlocks[gSndIdleBlocksShort[gSndIdleShortRead]].idleSlot = dma->idleSlot;
                }
                if (1) {
                }
                gSndIdleShortRead++;
            }
            dma->ttl = 2;
            return dma->buffer + devAddr - dma->source;
        }
    }
    if (!hasDma) {
        if (gSndIdleShortRead == gSndIdleShortWrite) {
            AUDIO_PRINTF("CAUTION:WAVE CACHE FULL %d", gSndSampleBlocksShort);
        }
        index = gSndIdleBlocksShort[gSndIdleShortRead++];
        dma = gSndSampleBlocks + index;
        hasDma = 1;
    }
    transfer = dma->bufSize;
    alignedAddr = devAddr & ~0xF;
    dma->ttl = 2;
    dma->source = alignedAddr;
    dma->unreadSize = transfer;
    osPiStartDma(&gSndFrameCopyRequests[gSndFrameCopies++], 0, 0, alignedAddr, dma->buffer, transfer, &gSndFrameCopyQueue);
    *dmaIndex = index;
    return (devAddr - alignedAddr) + dma->buffer;
}

/* allocates the buffers of both lists: three for each note and frame of a task, and one more for each note */
void SndLoad_SetupSampleBlocks(s32 unused) {
    s32 i;

    gSndSampleBlockSize = 0x2D0;
    for (i = 0; i < gMaxSimultaneousNotes * 3 * gSndRates.framesPerTask; i++) {
        gSndSampleBlocks[gSndSampleBlockCount].buffer = SndMem_TakeCleared(&gSndNoteArea, gSndSampleBlockSize);
        if (gSndSampleBlocks[gSndSampleBlockCount].buffer == NULL) {
            break;
        }
        gSndSampleBlocks[gSndSampleBlockCount].bufSize = gSndSampleBlockSize;
        gSndSampleBlocks[gSndSampleBlockCount].source = 0;
        gSndSampleBlocks[gSndSampleBlockCount].unreadSize = 0;
        gSndSampleBlocks[gSndSampleBlockCount].unkC = 0;
        gSndSampleBlocks[gSndSampleBlockCount].ttl = 0;
        gSndSampleBlockCount++;
    }
    for (i = 0; (u32) i < gSndSampleBlockCount; i++) {
        gSndIdleBlocksShort[i] = i;
        gSndSampleBlocks[i].idleSlot = i;
    }
    for (i = gSndSampleBlockCount; i < 0x100; i++) {
        gSndIdleBlocksShort[i] = 0;
    }
    gSndIdleShortRead = 0;
    gSndIdleShortWrite = gSndSampleBlockCount;
    gSndSampleBlocksShort = gSndSampleBlockCount;
    gSndSampleBlockSize = 0x400;
    for (i = 0; i < gMaxSimultaneousNotes; i++) {
        gSndSampleBlocks[gSndSampleBlockCount].buffer = SndMem_TakeCleared(&gSndNoteArea, gSndSampleBlockSize);
        if (gSndSampleBlocks[gSndSampleBlockCount].buffer == NULL) {
            break;
        }
        gSndSampleBlocks[gSndSampleBlockCount].bufSize = gSndSampleBlockSize;
        gSndSampleBlocks[gSndSampleBlockCount].source = 0;
        gSndSampleBlocks[gSndSampleBlockCount].unreadSize = 0;
        gSndSampleBlocks[gSndSampleBlockCount].unkC = 0;
        gSndSampleBlocks[gSndSampleBlockCount].ttl = 0;
        gSndSampleBlockCount++;
    }
    for (i = gSndSampleBlocksShort; (u32) i < gSndSampleBlockCount; i++) {
        gSndIdleBlocksLong[i - gSndSampleBlocksShort] = i;
        gSndSampleBlocks[i].idleSlot = i - gSndSampleBlocksShort;
    }
    for (i = gSndSampleBlockCount; i < 0x100; i++) {
        gSndIdleBlocksLong[i] = gSndSampleBlocksShort;
    }
    gSndIdleLongRead = 0;
    gSndIdleLongWrite = gSndSampleBlockCount - gSndSampleBlocksShort;
}

/* turns the offsets in a sound's sample into addresses, and loads the sample itself if it is marked for that */
void SndLoad_RelocateSound(struct AudSound *sound, u8 *bankBase, u8 *sampleBase) {
    struct AudSample *sample;
    void *patched;
    u8 *mem;

    if (sound->sample != NULL) {
        AUDIO_PRINTF("BASE %x %x\n", bankBase, sampleBase);
        sample = sound->sample = (patched = (void *) ((u32) sound->sample + (u32) bankBase));
        if (sample->loaded == 0) {
            sample->sampleAddr = (patched = (void *) ((u32) sample->sampleAddr + (u32) sampleBase));
            sample->loop = (patched = (void *) ((u32) sample->loop + (u32) bankBase));
            sample->book = (patched = (void *) ((u32) sample->book + (u32) bankBase));
            sample->loaded = 1;
        } else if (sample->loaded == 0x80) {
            patched = (void *) ((u32) sample->sampleAddr + (u32) sampleBase);
            mem = SndMem_TakeCleared(&gSndNoteArea, sample->sampleSize);
            if (mem == NULL) {
                sample->sampleAddr = patched;
                sample->loaded = 1;
            } else {
                AUDIO_PRINTF("LOAD %x %x %x\n", patched, mem, sample->sampleSize);
                SndLoad_Copy((u32) patched, mem, sample->sampleSize);
                sample->loaded = 0x81;
                sample->sampleAddr = mem;
            }
            sample->loop = (patched = (void *) ((u32) sample->loop + (u32) bankBase));
            sample->book = (patched = (void *) ((u32) sample->book + (u32) bankBase));
        }
    }
}

/* turns the offsets in a loaded bank into addresses, for all its drums and instruments */
void SndLoad_RelocateBank(struct AudBank *bank, u8 *sampleBase, u32 numInstruments, u32 numDrums) {
    struct AudInstrument *inst;
    struct AudInstrument **it;
    struct AudInstrument **end;
    u32 i;
    void *patched;
    struct AudDrum *drum;
    struct AudDrum **drums;

    AUDIO_PRINTF("INSTTOP    %x\n", bank->instruments);
    AUDIO_PRINTF("INSTMAP[0] %x\n", bank->instruments[0]);
    drums = bank->drums;
    if (drums != NULL && numDrums > 0) {
        bank->drums = (void *) ((u32) drums + (u32) bank);
        for (i = 0; i < numDrums; i++) {
            patched = bank->drums[i];
            if (patched == NULL) {
                continue;
            }
            drum = (patched = (void *) ((u32) patched + (u32) bank));
            bank->drums[i] = drum;
            AUDIO_PRINTF("already flags %d\n", drum->loaded);
            if (drum->loaded == 0) {
                SndLoad_RelocateSound(&drum->sound, (u8 *) bank, sampleBase);
                patched = drum->envelope;
                drum->envelope = (void *) ((u32) patched + (u32) bank);
                drum->loaded = 1;
            }
        }
    }
    if (numInstruments > 0) {
        it = bank->instruments;
        end = numInstruments + it;
        do {
            if (*it != NULL) {
                *it = (void *) ((u32) *it + (u32) bank);
                inst = *it;
                AUDIO_PRINTF("already flags %d\n", inst->loaded);
                if (inst->loaded == 0) {
                    SndLoad_RelocateSound(&inst->lowSound, (u8 *) bank, sampleBase);
                    SndLoad_RelocateSound(&inst->middleSound, (u8 *) bank, sampleBase);
                    SndLoad_RelocateSound(&inst->highSound, (u8 *) bank, sampleBase);
                    patched = inst->envelope;
                    inst->envelope = (void *) ((u32) patched + (u32) bank);
                    inst->loaded = 1;
                }
            }
            it++;
        } while (end != it);
    }
}

/* loads a bank and waits for it */
struct AudBank *SndLoad_ReadBank(s32 bankId, s32 cacheMode) {
    s32 pad[4];
    u32 buf[4];
    u32 numInstruments;
    u32 numDrums;
    struct AudBank *bank;
    u8 *data;
    s32 size;

    size = gSndBankFile->seqArray[bankId].len + 0xF;
    size = (size + 0xF) & ~0xF;
    size -= 0x10;
    data = gSndBankFile->seqArray[bankId].offset;
    bank = SndMem_TakeForCache(&gSndBankCache, 1, size, cacheMode, bankId);
    if (bank == NULL) {
        return NULL;
    }
    SndLoad_Copy((u32) data, buf, 0x10);
    numInstruments = buf[0];
    numDrums = buf[1];
    SndLoad_Copy((u32) (data + 0x10), bank, size);
    SndLoad_RelocateBank(bank, gSndSampleFile->seqArray[bankId].offset, numInstruments, numDrums);
    gSndBanks[bankId].numInstruments = numInstruments;
    gSndBanks[bankId].numDrums = numDrums;
    gSndBanks[bankId].instruments = bank->instruments;
    gSndBanks[bankId].drums = bank->drums;
    gBankLoadStatus[bankId] = LOAD_STATUS_IN_USE;
    return bank;
}

/* starts to load a bank piece by piece; SndScore_RunPlayer goes on with it */
struct AudBank *SndLoad_StartBank(s32 bankId, s32 cacheMode, struct AudSeqPlayer *player) {
    u32 numInstruments;
    u32 numDrums;
    s32 pad1[2];
    u32 buf[4];
    s32 pad2;
    s32 size;
    struct AudBank *bank;
    u8 *data;
    OSMesgQueue *queue;
    s32 pad3;

    size = gSndBankFile->seqArray[bankId].len + 0xF;
    size = (size + 0xF) & ~0xF;
    size -= 0x10;
    data = gSndBankFile->seqArray[bankId].offset;
    bank = SndMem_TakeForCache(&gSndBankCache, 1, size, cacheMode, bankId);
    if (bank == NULL) {
        return NULL;
    }
    SndLoad_Copy((u32) data, buf, 0x10);
    numInstruments = buf[0];
    numDrums = buf[1];
    player->arrivingBank = bankId;
    gSndBanks[bankId].numInstruments = numInstruments;
    gSndBanks[bankId].numDrums = numDrums;
    gSndBanks[bankId].instruments = bank->instruments;
    gSndBanks[bankId].drums = bank->drums;
    player->bankCopyTo = (u8 *) bank;
    player->bankCopyFrom = data + 0x10;
    player->bankCopyLeft = size;
    queue = &player->bankCopyQueue;
    if (player->bankDma) {
        AUDIO_PRINTF("ERR:SLOW BANK DMA BUSY\n");
    }
    osCreateMesgQueue(queue, &player->bankCopyMessage, 1);
    player->bankDma = 1;
    SndLoad_StartNextPart(&player->bankCopyFrom, &player->bankCopyTo, &player->bankCopyLeft, queue, &player->bankCopyRequest);
    gBankLoadStatus[bankId] = LOAD_STATUS_LOADING;
    return bank;
}

/* loads a sequence and waits for it */
void *SndLoad_ReadSequence(s32 seqId, s32 cacheMode) {
    s32 length;
    void *ptr;
    u8 *data;

    length = gSndSequenceFile->seqArray[seqId].len + 0xF;
    length = (length + 0xF) & ~0xF;
    data = gSndSequenceFile->seqArray[seqId].offset;
    ptr = SndMem_TakeForCache(&gSndSequenceCache, 1, length, cacheMode, seqId);
    if (ptr == NULL) {
        return NULL;
    }
    SndLoad_Copy((u32) data, ptr, length);
    gSeqLoadStatus[seqId] = LOAD_STATUS_IN_USE;
    return ptr;
}

/* loads the first 0x40 bytes of a sequence and starts a copy of the rest */
void *SndLoad_StartSequence(s32 seqId, s32 cacheMode, struct AudSeqPlayer *player) {
    s32 length;
    void *ptr;
    u8 *data;
    OSMesgQueue *queue;

    length = gSndSequenceFile->seqArray[seqId].len + 0xF;
    length = (length + 0xF) & ~0xF;
    data = gSndSequenceFile->seqArray[seqId].offset;
    ptr = SndMem_TakeForCache(&gSndSequenceCache, 1, length, cacheMode, seqId);
    if (ptr == NULL) {
        return NULL;
    }
    if (length <= 0x40) {
        SndLoad_Copy((u32) data, ptr, length);
        gSeqLoadStatus[seqId] = LOAD_STATUS_IN_USE;
    } else {
        SndLoad_Copy((u32) data, ptr, 0x40);
        queue = &player->sequenceCopyQueue;
        osCreateMesgQueue(queue, &player->sequenceCopyMessage, 1);
        if (player->seqDma) {
            AUDIO_PRINTF("ERR:SLOW DMA BUSY\n");
        }
        player->seqDma = 1;
        SndLoad_StartCopy((u32) (data + 0x40), (u8 *) ptr + 0x40, length - 0x40, queue, &player->sequenceCopyRequest);
        gSeqLoadStatus[seqId] = LOAD_STATUS_LOADING;
    }
    return ptr;
}

/* counts how many of a sequence's banks are loaded and how many are not; returns the last missing one */
u8 SndLoad_FindAbsentBank(u32 seqId, s32 *loadedCount, s32 *missingCount) {
    void *temp;
    u32 bank;
    u16 offset;
    u8 i;
    u8 ret;

    *missingCount = 0;
    *loadedCount = 0;
    offset = ((u16 *) gSndBankLists)[seqId];
    for (i = gSndBankLists[offset++], ret = 0; i != 0; i--) {
        bank = gSndBankLists[offset++];
        AUDIO_PRINTF("Check %d  bank %d\n", seqId, bank);
        if ((gBankLoadStatus[bank] >= LOAD_STATUS_IN_USE) == 1) {
            temp = SndMem_FindCached(&gSndBankCache, CACHE_EITHER, bank);
        } else {
            temp = NULL;
        }
        if (temp == NULL) {
            (*missingCount)++;
            ret = bank;
        } else {
            (*loadedCount)++;
        }
    }
    return ret;
}

/* loads all banks of a sequence that are not in memory yet; gives back the last one and its number */
struct AudBank *SndLoad_ReadBanks(s32 seqId, u8 *lastBankId) {
    void *ret;
    u32 bank;
    u16 offset;
    u8 i;

    AUDIO_PRINTF("Cache Check\n");
    offset = ((u16 *) gSndBankLists)[seqId];
    i = gSndBankLists[offset++];
    if (i == 0) {
        AUDIO_PRINTF("NO BANK ERROR\n");
    }
    for (; i != 0; i--) {
        bank = gSndBankLists[offset++];
        if ((gBankLoadStatus[bank] >= LOAD_STATUS_IN_USE) == 1) {
            ret = SndMem_FindCached(&gSndBankCache, CACHE_EITHER, bank);
        } else {
            ret = NULL;
        }
        if (ret == NULL) {
            AUDIO_PRINTF("BANK %d LOADING START\n", bank);
            ret = SndLoad_ReadBank(bank, CACHE_EITHER);
            if (ret == NULL) {
                AUDIO_PRINTF("BANK %d LOAD MISS (NO MEMORY)!\n", bank);
            }
        } else {
            AUDIO_PRINTF("BANK %d ALREADY CACHED\n", bank);
        }
    }
    *lastBankId = bank;
    return ret;
}

/* loads a sequence (bit 1 of the mask) and its banks (bit 2) ahead of time. The test whether the sequence is
 * loaded looks into the banks' table by mistake */
void SndLoad_Prepare(u32 seqId, u8 loadChoice) {
    void *data;
    u8 temp;

    if (seqId >= gSequenceCount) {
        return;
    }
    gSndStarted = 0x19710515;
    if (loadChoice & 2) {
        if (SndLoad_ReadBanks(seqId, &temp) == NULL) {
            AUDIO_PRINTF("BANK LOAD MISS! FOR %d\n", seqId);
        }
    }
    if (loadChoice & 1) {
        if ((gBankLoadStatus[seqId] >= LOAD_STATUS_IN_USE) == 1) {
            data = SndMem_FindCached(&gSndSequenceCache, CACHE_EITHER, seqId);
        } else {
            data = NULL;
        }
        if (data == NULL) {
            AUDIO_PRINTF("Seq %d Loading Start\n", seqId);
            if (SndLoad_ReadSequence(seqId, CACHE_EITHER) == NULL) {
                AUDIO_PRINTF("Heap Overflow Error\n");
                gSndStarted = 0x76557364;
                return;
            }
        } else {
            AUDIO_PRINTF("SEQ  %d ALREADY CACHED\n", seqId);
        }
    }
    gSndStarted = 0x76557364;
}

/* loads a sequence and starts it on a player; the lock is set only when the loading is waited for */
void SndLoad_PlaySequence(u32 playerIndex, u32 seqId, s32 async) {
    if (!async) {
        gSndStarted = 0x19710515;
    }
    SndLoad_PlaySequenceNow(playerIndex, seqId, async);
    if (!async) {
        gSndStarted = 0x76557364;
    }
}

/* stops the player, finds or loads the banks and the sequence, and starts it. When only one bank is missing and
 * async is set, that one is loaded in the background */
void SndLoad_PlaySequenceNow(u32 playerIndex, u32 seqId, s32 async) {
    void *data;
    struct AudSeqPlayer *player;
    s32 pad[2];

    player = &gSequencePlayers[playerIndex];
    if (seqId >= gSequenceCount) {
        return;
    }
    SndScore_StopPlayer(player);
    if (async) {
        s32 missing = 0;
        s32 dummy = 0;
        s32 bank = SndLoad_FindAbsentBank(seqId, &dummy, &missing);

        if (missing == 1) {
            AUDIO_PRINTF("Ok,one bank slow load Start \n");
            if (SndLoad_StartBank(bank, CACHE_EITHER, player) == NULL) {
                return;
            }
            player->firstBank[0] = bank;
        } else {
            AUDIO_PRINTF("Sorry,too many %d bank is none.fast load Start \n", missing);
            if (SndLoad_ReadBanks(seqId, &player->firstBank[0]) == NULL) {
                return;
            }
        }
    } else if (SndLoad_ReadBanks(seqId, &player->firstBank[0]) == NULL) {
        return;
    }
    AUDIO_PRINTF("Seq %d:Default Load Id is %d\n", seqId, player->firstBank[0]);
    player->seqId = seqId;
    data = SndMem_FindCached(&gSndSequenceCache, CACHE_EITHER, seqId);
    if (data == NULL) {
        AUDIO_PRINTF("Seq Loading Start\n");
        if (player->seqDma) {
            AUDIO_PRINTF("Error:Before Sequence-SlowDma remain.\n");
            AUDIO_PRINTF("      Cancel Seq Start.\n");
            return;
        }
        if (async) {
            data = SndLoad_StartSequence(seqId, CACHE_EITHER, player);
        } else {
            data = SndLoad_ReadSequence(seqId, CACHE_EITHER);
        }
        if (data == NULL) {
            return;
        }
    } else {
        AUDIO_PRINTF("SEQ  %d ALREADY CACHED\n", seqId);
    }
    SndScore_ClearPlayer(playerIndex);
    player->scriptState.depth = 0;
    player->delay = 0;
    player->enabled = 1;
    player->sequenceStart = data;
    player->scriptState.pc = data;
}

/* starts the audio code: clears its memory, sets it up for the television's frame rate and reads the tables of
 * the sequences, banks and samples */
void SndLoad_Setup(void) {
    s32 pad[8];
    s32 buf[4];
    s32 i;
    s32 j;
    s32 size;
    u64 *ptr64;
    void *data;

    gSndStarted = 0;
    for (i = 0; i < gAudioHeapSize / 8; i++) {
        ((u64 *) gAudioHeap)[i] = 0;
    }
    ptr64 = &gAudioGlobalsStart;
    for (size = ((u32) &gAudioGlobalsEnd - (u32) &gAudioGlobalsStart) / 8; size >= 0; size--) {
        *ptr64++ = 0;
    }
    AUDIO_PRINTF("Clear Workarea %x -%x size %x \n", &gAudioGlobalsStart, &gAudioGlobalsEnd, (u32) &gAudioGlobalsEnd - (u32) &gAudioGlobalsStart);
    AUDIO_PRINTF("AudioHeap is %x\n", gAudioHeapSize);
    switch (osTvType) {
        case 0:
            gAudioFrameMsec = 20.03042f;
            gRefreshRate = 50;
            break;
        case 2:
            gAudioFrameMsec = 16.546f;
            gRefreshRate = 60;
            break;
        case 1:
        default:
            gAudioFrameMsec = 16.713f;
            gRefreshRate = 60;
            break;
    }
    SndTask_Setup();
    for (i = 0; i < 3; i++) {
        gAiBufferLengths[i] = 0xA0;
    }
    gAudioFrameCount = 0;
    gAudioTaskIndex = 0;
    gSndOutputIndex = 0;
    gSoundMode = 0;
    gAudioTask = NULL;
    gAudioTasks[0].task.t.data_size = 0;
    gAudioTasks[1].task.t.data_size = 0;
    osCreateMesgQueue(&gSndCopyQueue, &gSndCopyMessage, 1);
    osCreateMesgQueue(&gSndFrameCopyQueue, gSndFrameCopyMessages, 0x40);
    gSndFrameCopies = 0;
    gSndSampleBlockCount = 0;
    SndMem_SplitWhole(gSndFixedAreaSize);
    for (i = 0; i < 3; i++) {
        gAiBuffers[i] = SndMem_TakeCleared(&gSndFixedArea, 0xA00);
        for (j = 0; j < 0x500; j++) {
            gAiBuffers[i][j] = 0;
        }
    }
    gSndRestartPreset = 0;
    gAudioResetStatus = 1;
    SndMem_RunRestart();
    AUDIO_PRINTF("Heap reset.Synth Change %x \n", gSndRestartPreset);
    AUDIO_PRINTF("Heap %x %x %x\n", gAudioHeap, gAudioHeapSize, gSndFixedAreaSize);
    AUDIO_PRINTF("Main Heap Initialize.\n");
    gSndSequenceFile = (ALSeqFile *) buf;
    data = audio_sequences_ROM_START;
    SndLoad_Copy((u32) data, gSndSequenceFile, 0x10);
    gSequenceCount = gSndSequenceFile->seqCount;
    size = gSequenceCount * sizeof(ALSeqData) + 4;
    size = (size + 0xF) & ~0xF;
    gSndSequenceFile = SndMem_TakeCleared(&gSndFixedArea, size);
    SndLoad_Copy((u32) data, gSndSequenceFile, size);
    alSeqFileNew(gSndSequenceFile, data);
    gSndBankFile = (ALSeqFile *) buf;
    data = audio_banks_ROM_START;
    SndLoad_Copy((u32) data, gSndBankFile, 0x10);
    size = gSndBankFile->seqCount * sizeof(ALSeqData) + 4;
    size = (size + 0xF) & ~0xF;
    gSndBanks = SndMem_TakeCleared(&gSndFixedArea, gSndBankFile->seqCount * sizeof(struct AudBankInfo));
    gSndBankFile = SndMem_TakeCleared(&gSndFixedArea, size);
    SndLoad_Copy((u32) data, gSndBankFile, size);
    alSeqFileNew(gSndBankFile, data);
    gSndSampleFile = (ALSeqFile *) buf;
    data = audio_samples_ROM_START;
    SndLoad_Copy((u32) data, gSndSampleFile, 0x10);
    size = gSndSampleFile->seqCount * sizeof(ALSeqData) + 4;
    size = (size + 0xF) & ~0xF;
    gSndSampleFile = SndMem_TakeCleared(&gSndFixedArea, size);
    SndLoad_Copy((u32) data, gSndSampleFile, size);
    alSeqFileNew(gSndSampleFile, data);
    gSndBankLists = SndMem_TakeCleared(&gSndFixedArea, 0x100);
    SndLoad_Copy((u32) audio_sequence_banks_ROM_START, gSndBankLists, 0x100);
    SndScore_SetupPlayers();
    gSndStarted = 0x76557364;
    AUDIO_PRINTF("---------- Init Completed. ------------\n");
    /* the three sizes that were printed are not known */
    AUDIO_PRINTF(" Syndrv    :[%6d]\n");
    AUDIO_PRINTF(" Seqdrv    :[%6d]\n");
    AUDIO_PRINTF(" audiodata :[%6d]\n");
    AUDIO_PRINTF("---------------------------------------\n");
}
