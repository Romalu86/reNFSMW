#include "../../Identifiers/AudioValues.hpp"
#include "../../Identifiers/RandomState.hpp"
#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include "SpeechManager.hpp"
#include <cstdarg>
#include <cstdint>
#include <cstring>

struct VOXBANKHDR {
    unsigned short type, subID;
    unsigned char parmFlags, numSamples, sampleRepeat, blockSize;
    unsigned short bankBlocks, numSubBanks;
};
struct VoxBankInfo { int bankHandle; VOXBANKHDR* voxHdr; };
struct VoxEvent {
    unsigned short ID, expiryTime, priority;
    unsigned char numSentences, numRules, numRowContexts;
    signed char frequency;
    unsigned char flags;
    signed char numParms;
};
struct VoxData {
    char majorRev, minorRev, release, prerelease;
    int csisOffset;
    unsigned char projectID, datID, bolloRev, csisResolved;
    unsigned short saveIncrement, generateID, numEvents;
    unsigned char numGlobalMatchParms, pad1;
    unsigned short eventFilterLength, eventFilterPriority;
};
struct EventDatInfo { VoxData* eventDat; unsigned int channel; };
struct VoxEventItem {
    unsigned int entryTime;
    unsigned short subTicks;
    unsigned char pending, channel;
    VoxEvent* event;
    unsigned int* memParms;
};
struct VoxPendingEvents {
    int numPending[8], lastAddedEvent[8];
    VoxEventItem events[16];
};
struct VOXINGAME { EventSpec lastEventSpec; int numEventTimes; };
struct VoxSentence {
    unsigned char expWeight, frequency, bitField, numMatchParms;
    unsigned char numContexts, pad0, pad1, pad2;
};
struct VoxPhrase {
    unsigned short bankID;
    unsigned char bankIDIndex, bankType;
    signed char numFilters;
    unsigned char pad1, pad2, pad3;
};
struct PhraseParmInfo {
    unsigned int matchValues;
    unsigned char eventParmIndex, ruleIndex, matchParmIndex, pad;
};
struct PhraseChoice {
    int bankHandle;
    short bankIndex, subBankIndex;
    unsigned short sampleIndex, pad;
};
struct PhrasePickInfo {
    int bankHandle;
    short bankIndex, subBankIndex;
    unsigned char pickStart, numPicks, pickedIndex, done;
};
struct SentencePickInfo {
    PhrasePickInfo phraseInfo[12];
    unsigned char numPhrases, pickIndex;
    unsigned char validSamples[200];
};
struct EventChoice {
    VoxEvent* event;
    VoxSentence* sentence;
    unsigned char sentenceNum, validChoice, numPhrases, pad1;
    unsigned int* memParms;
    PhraseChoice phrases[12];
};
struct SPCH_Callbacks {
    int (*request)(SPCHType_SampleRequestData*);
    int (*testRule)(EventSpec*, int, int, int);
    void (*setRule)(EventSpec*, int, int, int);
    SPCHType_EventRuleResult (*eventRule)(EventSpec*);
    int (*reparm)(int, unsigned int*);
};
struct RandHandle { unsigned short rand, handle; };

void* (*gMemAlloc)(unsigned int);
void (*gMemFree)(void*);
SPCHType_ExtVecs gExtVecs;
int gSPCH_Initialized;
VoxBankInfo* gVoxBanks;
int gUniqueBankHandle, gNumBanks, gBankCount;
int gClearCycle = 1;
int (*gSPCH_AddEvent)(int, int, ...);
SPCH_Callbacks gCallbacks;
EventDatInfo gEventDats[8];
VoxPendingEvents gVoxEvents;
VOXINGAME gVoxInGame[8];
unsigned int gGameNum;
int gDataRate, gFilterSetting[8], gPreLoadTicks;
unsigned int gLastTick;
unsigned short gLastSubTick;
static EventChoice gEventChoice[8];
unsigned int seedX[6] = {
    EA_RANDOM_INITIAL_WORD_0, EA_RANDOM_INITIAL_WORD_1, EA_RANDOM_INITIAL_WORD_2,
    EA_RANDOM_INITIAL_WORD_3, EA_RANDOM_INITIAL_WORD_4, EA_RANDOM_INITIAL_WORD_5
};
int gRandArrayIndex;
RandHandle gRandArray[32];
char spchlibauthor[] = "SPCHAUTHOR:  Tlbuild, Tuesday 05:07PM Aug 03, 2004, V3.18.00";
static int gAddEventStatus, gSPCHPlayStatus;

int iSPCH_AddEvent(unsigned int* memParms);
int iSPCH_ChooseSentence(unsigned int* parms);
int iSPCH_PlayChosen(unsigned int channel);
unsigned int SPCHEXT_gettick();
void SPCH_PlayLastEvent(unsigned int channel);

void SPCH_SetMemCallbacks(void* (*memAlloc)(unsigned int), void (*memFree)(void*))
{
    gMemAlloc = memAlloc;
    gMemFree = memFree;
}

void* iSPCH_MemAlloc(unsigned int numBytes)
{
    return gMemAlloc ? gMemAlloc(numBytes) : 0;
}

void iSPCH_MemFree(void* memPtr)
{
    if (gMemFree) gMemFree(memPtr);
}

void iSPCH_InitInGame()
{
    for (int i = 0; i < 8; ++i) {
        gVoxInGame[i].lastEventSpec.eventID = SPEECH_RUNTIME_KEY_INVALID_EVENT;
        gVoxInGame[i].numEventTimes = 0;
    }
}

int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, CompressionType type)
{
    int bytesPerSec = static_cast<int>(static_cast<unsigned int>(sampleRate) *
                                      static_cast<unsigned int>(sampleBits)) / 8;
    if (type == kSPCH_Compression_MicroTalk) bytesPerSec /= 10;
    else if (type == kSPCH_Compression_XA)
        bytesPerSec = static_cast<int>(static_cast<unsigned int>(bytesPerSec) * 2u) / 7;
    return bytesPerSec;
}

void SPCH_InitRuleCallbacks(int (*ruleTest)(EventSpec*, int, int, int),
                            void (*ruleSet)(EventSpec*, int, int, int))
{
    if (gSPCH_Initialized == SPEECH_RUNTIME_KEY_INITIALIZED) {
        gCallbacks.testRule = ruleTest;
        gCallbacks.setRule = ruleSet;
    }
}

static void iSPCH_InitCallbacks()
{
    gCallbacks.request = 0;
    gCallbacks.testRule = 0;
    gCallbacks.setRule = 0;
    gCallbacks.eventRule = 0;
    gCallbacks.reparm = 0;
}

void SPCH_InitReparmCallback(int (*reparmer)(int, unsigned int*))
{
    if (gSPCH_Initialized == SPEECH_RUNTIME_KEY_INITIALIZED) gCallbacks.reparm = reparmer;
}

void SPCH_InitEventRuleCallback(SPCHType_EventRuleResult (*eventRuleTest)(EventSpec*))
{
    if (gSPCH_Initialized == SPEECH_RUNTIME_KEY_INITIALIZED) gCallbacks.eventRule = eventRuleTest;
}

void iSPCH_InitEventDat()
{
    for (int i = 0; i < 8; ++i) {
        gEventDats[i].eventDat = 0;
        gEventDats[i].channel = 0;
    }
}

void iSPCH_InitEventQueue()
{
    for (int i = 0; i < 8; ++i) {
        gVoxEvents.numPending[i] = 0;
        gVoxEvents.lastAddedEvent[i] = -1;
    }
    for (int i = 0; i < 16; ++i) {
        VoxEventItem& event = gVoxEvents.events[i];
        event.pending = 0;
        event.subTicks = 0;
        event.entryTime = 0;
        event.event = 0;
        event.channel = SPEECH_RUNTIME_KEY_NO_CHANNEL;
        if (event.memParms) iSPCH_MemFree(event.memParms);
        event.memParms = 0;
    }
    gLastTick = 0;
    gLastSubTick = 0;
}

void iSPCH_InitBanks()
{
    gVoxBanks = 0;
    gNumBanks = 0;
    gBankCount = 0;
    gUniqueBankHandle = 0;
}

void iSPCH_DisposeBanks()
{
    gVoxBanks = 0;
    gNumBanks = 0;
    gBankCount = 0;
    gUniqueBankHandle = 0;
}

void iSPCH_InitSentenceChoice()
{
    for (int i = 0; i < 8; ++i) {
        EventChoice& choice = gEventChoice[i];
        choice.event = 0;
        choice.sentence = 0;
        choice.sentenceNum = 0;
        choice.validChoice = 0;
        choice.numPhrases = 0;
        choice.pad1 = 0;
        choice.memParms = 0;
        for (int phrase = 0; phrase < 12; ++phrase) {
            choice.phrases[phrase].bankHandle = -1;
            choice.phrases[phrase].bankIndex = -1;
            choice.phrases[phrase].subBankIndex = -1;
            choice.phrases[phrase].sampleIndex = 0;
        }
    }
}

void SPCH_SetPreLoadTicks(int ticks)
{
    gPreLoadTicks = ticks;
}

unsigned int iSPCH_EACrandom()
{
    const unsigned int previousHigh = seedX[4];
    unsigned int last = seedX[5];
    unsigned int ax = previousHigh + last;
    unsigned int c = (ax < last || ax < previousHigh) ? 1u : 0u;
    unsigned int previous = seedX[3];
    seedX[4] = ax;
    ax += previous + c;
    c = ax < previous ? 1u : 0u;
    previous = seedX[2];
    seedX[3] = ax;
    ax += previous + c;
    c = ax < previous ? 1u : 0u;
    previous = seedX[1];
    seedX[2] = ax;
    ax += previous + c;
    c = ax < previous ? 1u : 0u;
    seedX[1] = ax;
    seedX[0] += ax + c;
    ax = seedX[0];
    seedX[5] = ++last;
    if (!last && !++seedX[4] && !++seedX[3] && !++seedX[2] && !++seedX[1])
        seedX[0] = ++ax;
    return ax;
}

static void iSPCH_EACseedrandom(unsigned int seed)
{
    unsigned int ax = seed * SPEECH_RANDOM_SEED_MULTIPLIER;
    ax += SPEECH_RANDOM_INITIAL_OFFSET;
    seedX[0] = ax;
    ax -= EA_RANDOM_WORD_1_DECREMENT;
    seedX[1] = ax;
    ax += EA_RANDOM_WORD_2_INCREMENT;
    seedX[2] = ax;
    ax += EA_RANDOM_WORD_3_INCREMENT;
    seedX[3] = ax;
    ax -= EA_RANDOM_WORD_4_DECREMENT;
    seedX[4] = ax;
    ax += EA_RANDOM_WORD_5_INCREMENT;
    seedX[5] = ax;
}

static int iSPCH_FindRandInQueue(unsigned short rand, int checkBack, unsigned short randHandle)
{
    int result = -1;
    if (checkBack > 32) checkBack = 32;
    int index = gRandArrayIndex;
    int numTests = 0;
    int numChecks = 0;
    bool done = false;
    do {
        if (numChecks < checkBack) {
            if (gRandArray[index].handle == randHandle) {
                ++numChecks;
                if (gRandArray[index].rand == rand) {
                    result = numChecks - 1;
                    done = true;
                }
            }
        } else done = true;
        if (--index < 0) index += 32;
        if (++numTests > 32) done = true;
    } while (!done);
    return result;
}

static void iSPCH_AddRandToQueue(unsigned short rand, unsigned short handle)
{
    if (++gRandArrayIndex >= 32) gRandArrayIndex = 0;
    gRandArray[gRandArrayIndex].rand = rand;
    gRandArray[gRandArrayIndex].handle = handle;
}

unsigned short iSPCH_Rand(int max, int randHandle)
{
    int threshold = max / 2;
    if (threshold > 10) threshold = 10;
    unsigned short result = static_cast<unsigned short>(
        ((iSPCH_EACrandom() >> 16) * static_cast<unsigned int>(max)) >> 16);
    unsigned short bestResult = result;
    if (randHandle == -1) return result;
    int oldest = -1;
    int numTests = 0;
    bool done = false;
    do {
        int foundAt = iSPCH_FindRandInQueue(result, threshold,
                                          static_cast<unsigned short>(randHandle));
        if (foundAt == -1) {
            done = true;
            bestResult = result;
        } else if (foundAt > oldest) {
            oldest = foundAt;
            bestResult = result;
        }
        if (++numTests >= 32) done = true;
        if (!done)
            result = static_cast<unsigned short>(
                ((iSPCH_EACrandom() >> 16) * static_cast<unsigned int>(max)) >> 16);
    } while (!done);
    iSPCH_AddRandToQueue(bestResult, static_cast<unsigned short>(randHandle));
    return result;
}

void iSPCH_InitRandom(unsigned int gameSeed)
{
    for (int i = 0; i < 32; ++i) {
        gRandArray[i].rand = SPEECH_RANDOM_UNSET_VALUE;
        gRandArray[i].handle = SPEECH_RANDOM_INVALID_HANDLE;
    }
    iSPCH_EACseedrandom(gameSeed);
    gRandArrayIndex = 0;
    int warmup = 32 - static_cast<int>(gameSeed * SPEECH_RANDOM_SEED_MULTIPLIER) % 32;
    for (int i = 0; i < warmup; ++i) iSPCH_Rand(10, -1);
}

int SPCH_AddEventV(int event, int numParms, ...)
{
    unsigned int* memParms = static_cast<unsigned int*>(
        iSPCH_MemAlloc(static_cast<unsigned int>(numParms) * 4u + 4u));
    if (!memParms) return 0;
    memParms[0] = static_cast<unsigned int>(event);
    va_list parms;
    va_start(parms, numParms);
    for (int i = 1; i <= numParms; ++i) memParms[i] = va_arg(parms, unsigned int);
    va_end(parms);
    int result = iSPCH_AddEvent(memParms);
    if (!result) iSPCH_MemFree(memParms);
    return result;
}

int SPCH_Init(int (*sampleRequest)(SPCHType_SampleRequestData*),
              unsigned int gameSeed, int sampleDataRate)
{
    spchlibauthor[0] = 'S';
    if (!gMemAlloc || !gMemFree) return 0;
    gCallbacks.request = sampleRequest;
    gCallbacks.testRule = 0;
    gCallbacks.setRule = 0;
    gCallbacks.eventRule = 0;
    gCallbacks.reparm = 0;
    gGameNum = gameSeed;
    gDataRate = sampleDataRate;
    gSPCH_AddEvent = SPCH_AddEventV;
    iSPCH_InitRandom(gameSeed);
    iSPCH_InitSentenceChoice();
    SPCH_SetPreLoadTicks(0);
    for (int i = 0; i < 8; ++i) gFilterSetting[i] = 0;
    iSPCH_InitEventDat();
    iSPCH_InitInGame();
    iSPCH_InitBanks();
    iSPCH_InitEventQueue();
    gSPCH_Initialized = SPEECH_RUNTIME_KEY_INITIALIZED;
    return 1;
}

void SPCH_Deinit()
{
    if (gSPCH_Initialized == SPEECH_RUNTIME_KEY_INITIALIZED) {
        gSPCH_Initialized = 0;
        iSPCH_InitCallbacks();
        iSPCH_DisposeBanks();
        iSPCH_InitEventDat();
    }
}

SPCHType_ExtVecs* SPCH_GetExtVecs()
{
    return &gExtVecs;
}

unsigned int SPCHEXT_gettick()
{
    return gExtVecs.spchGetTick ? static_cast<unsigned int>(gExtVecs.spchGetTick()) : 0u;
}

static VoxEvent* iSPCH_SearchEventDat(VoxData* eventDat, int eventID)
{
    unsigned short* eventOffsets = reinterpret_cast<unsigned short*>(eventDat + 1);
    for (int i = 0; i < eventDat->numEvents; ++i) {
        VoxEvent* event = reinterpret_cast<VoxEvent*>(
            reinterpret_cast<unsigned char*>(eventDat) + eventOffsets[i] * 4u);
        if (event->ID == eventID) return event;
    }
    return 0;
}

int iSPCH_FindEventDatInfo(EventSpec* eventSpec, EventDatInfo** datInfo)
{
    for (int i = 0; i < 8; ++i) {
        VoxData* eventDat = gEventDats[i].eventDat;
        if (eventDat && eventDat->datID == eventSpec->eventDatID &&
            eventDat->projectID == eventSpec->projectID) {
            *datInfo = &gEventDats[i];
            return 1;
        }
    }
    return 0;
}

VoxEvent* iSPCH_FindEvent(EventSpec* eventSpec)
{
    EventDatInfo* datInfo;
    return iSPCH_FindEventDatInfo(eventSpec, &datInfo)
        ? iSPCH_SearchEventDat(datInfo->eventDat, eventSpec->eventID) : 0;
}

int iSPCH_FindEventChannel(EventSpec* eventSpec, unsigned int* channel)
{
    EventDatInfo* datInfo;
    if (!iSPCH_FindEventDatInfo(eventSpec, &datInfo)) return 0;
    *channel = datInfo->channel;
    return 1;
}

int iSPCH_GetDatID(EventSpec* eventSpec, unsigned int* datID)
{
    EventDatInfo* datInfo;
    if (!iSPCH_FindEventDatInfo(eventSpec, &datInfo)) return 0;
    *datID = datInfo->eventDat->datID;
    return 1;
}

int iSPCH_GetGlobalMatchParmsArray(EventSpec* eventSpec, unsigned char** matchParms)
{
    EventDatInfo* datInfo;
    if (!iSPCH_FindEventDatInfo(eventSpec, &datInfo)) return 0;
    VoxData* eventDat = datInfo->eventDat;
    unsigned int tableSize = (eventDat->numEvents * 2u + 3u) & ~3u;
    *matchParms = reinterpret_cast<unsigned char*>(eventDat + 1) + tableSize;
    return 1;
}

int iSPCH_GetFilterLength(EventSpec* eventSpec)
{
    EventDatInfo* datInfo;
    return iSPCH_FindEventDatInfo(eventSpec, &datInfo)
        ? datInfo->eventDat->eventFilterLength : 0;
}

void iSPCH_ClearEvent(int eventIndex)
{
    if (eventIndex < 0 || eventIndex >= 16) return;
    VoxEventItem& event = gVoxEvents.events[eventIndex];
    if (event.memParms) {
        iSPCH_MemFree(event.memParms);
        event.memParms = 0;
    }
    unsigned int channel = event.channel;
    event.pending = 0;
    if (gVoxEvents.lastAddedEvent[channel] == eventIndex)
        gVoxEvents.lastAddedEvent[channel] = -1;
    gVoxEvents.numPending[channel] = static_cast<int>(
        static_cast<unsigned int>(gVoxEvents.numPending[channel]) - 1u);
    if (gVoxEvents.numPending[channel] < 0) gVoxEvents.numPending[channel] = 0;
}

static int iSPCH_FindEventSlot(unsigned int eventPriority, unsigned int inChannel)
{
    for (int i = 0; i < 16; ++i)
        if (!gVoxEvents.events[i].pending) return i;
    unsigned int timeNow = static_cast<unsigned int>(SPCHEXT_gettick());
    for (int i = 0; i < 16; ++i) {
        VoxEventItem& event = gVoxEvents.events[i];
        unsigned int expiryTime = event.event->expiryTime;
        if (expiryTime > 0 && timeNow - event.entryTime > expiryTime) {
            iSPCH_ClearEvent(i);
            return i;
        }
    }
    for (int i = 0; i < 16; ++i) {
        VoxEventItem& event = gVoxEvents.events[i];
        if (event.event->priority <= eventPriority && event.channel == inChannel) {
            event.pending = 0;
            gVoxEvents.numPending[inChannel] = static_cast<int>(
                static_cast<unsigned int>(gVoxEvents.numPending[inChannel]) - 1u);
            return i;
        }
    }
    return -1;
}

int iSPCH_AddEvent(unsigned int* parms)
{
    int result = 0;
    if (!gAddEventStatus) {
        gAddEventStatus = 1;
        if (parms) {
            EventSpec eventSpec;
            std::memcpy(&eventSpec, parms, sizeof(eventSpec));
            VoxEvent* event = iSPCH_FindEvent(&eventSpec);
            unsigned int channel;
            if (event && iSPCH_FindEventChannel(&eventSpec, &channel)) {
                int frequency = event->frequency;
                if (iSPCH_Rand(100, -1) <= frequency) {
                    int choice = iSPCH_FindEventSlot(event->priority, channel);
                    if (choice >= 0) {
                        unsigned int tick = static_cast<unsigned int>(SPCHEXT_gettick());
                        if (tick == gLastTick) ++gLastSubTick;
                        else gLastSubTick = 0;
                        gLastTick = tick;
                        VoxEventItem& item = gVoxEvents.events[choice];
                        item.entryTime = tick;
                        item.event = event;
                        item.channel = static_cast<unsigned char>(channel);
                        item.subTicks = gLastSubTick;
                        if (item.memParms) iSPCH_MemFree(item.memParms);
                        item.memParms = parms;
                        ++gVoxEvents.numPending[channel];
                        item.pending = 1;
                        gVoxEvents.lastAddedEvent[channel] = choice;
                        if (event->flags & SPEECH_EVENT_REPEAT_LAST) SPCH_PlayLastEvent(channel);
                        result = 1;
                    }
                }
            }
        }
    }
    gAddEventStatus = 0;
    return result;
}

void iSPCH_ClearSentenceChoiceChannel(unsigned int channel)
{
    EventChoice& choice = gEventChoice[channel];
    if (choice.memParms) {
        iSPCH_MemFree(choice.memParms);
        choice.memParms = 0;
    }
    choice.event = 0;
    choice.sentence = 0;
    choice.sentenceNum = 0;
    choice.validChoice = 0;
    choice.numPhrases = 0;
    choice.pad1 = 0;
    choice.memParms = 0;
    for (int i = 0; i < 12; ++i) {
        choice.phrases[i].bankHandle = -1;
        choice.phrases[i].bankIndex = -1;
        choice.phrases[i].subBankIndex = -1;
        choice.phrases[i].sampleIndex = 0;
    }
}

int iSPCH_ChooseSingleSentence(int eventIndex)
{
    unsigned int* parms = gVoxEvents.events[eventIndex].memParms;
    int result = 0;
    if (parms) {
        result = iSPCH_ChooseSentence(parms);
        if (!result && gCallbacks.reparm) {
            int attempt = 0;
            int reparmResult;
            do {
                reparmResult = gCallbacks.reparm(attempt, parms);
                if (reparmResult >= 0) result = iSPCH_ChooseSentence(parms);
                ++attempt;
            } while (!result && reparmResult > 0);
        }
        if (result < 0) result = 0;
    }
    return result;
}

void SPCH_PlayLastEvent(unsigned int channel)
{
    if (!gSPCHPlayStatus) {
        gSPCHPlayStatus = 1;
        if (channel < 8) {
            int eventIndex = gVoxEvents.lastAddedEvent[channel];
            if (eventIndex >= 0 && eventIndex < 16) {
                iSPCH_ClearSentenceChoiceChannel(channel);
                int result = iSPCH_ChooseSingleSentence(eventIndex);
                iSPCH_ClearEvent(eventIndex);
                if (result) iSPCH_PlayChosen(channel);
            }
        }
    }
    gSPCHPlayStatus = 0;
}

static unsigned char* GetSpeechBankParameterTable(VOXBANKHDR* hdr)
{
    unsigned int size = ((hdr->parmFlags & SPEECH_BANK_PARAMETER_COUNT_MASK_UINT) + 2u) * hdr->numSamples;
    return reinterpret_cast<unsigned char*>(hdr) + ((size + 15u) & ~3u);
}

static unsigned char* GetSpeechBankCycleStorage(VOXBANKHDR* hdr)
{
    unsigned char* table = GetSpeechBankParameterTable(hdr);
    return table + (hdr->parmFlags & SPEECH_BANK_PARAMETER_COUNT_MASK_UINT) * 4u;
}

static unsigned char* GetSpeechBankRepeatStorage(VOXBANKHDR* hdr)
{
    unsigned char* cycle = GetSpeechBankCycleStorage(hdr);
    int size = 0;
    if (hdr->parmFlags & SPEECH_BANK_CYCLE_BITS) size = (hdr->numSamples + 7) / 8 + 1;
    return cycle + size;
}

unsigned char* iSPCH_GetSampleParmAddr(VOXBANKHDR* hdr, int sampleIndex)
{
    if (sampleIndex >= hdr->numSamples) return 0;
    int sampleSize = (hdr->parmFlags & SPEECH_BANK_PARAMETER_COUNT_MASK) + 2;
    return reinterpret_cast<unsigned char*>(hdr) + 14 + sampleSize * sampleIndex;
}

int iSPCH_GetSampleSizeData(VOXBANKHDR* hdr, int sampleIndex,
                           unsigned int* sampleOffset, unsigned int* dataBytes)
{
    if (sampleIndex >= hdr->numSamples) return 0;
    int sampleSize = (hdr->parmFlags & SPEECH_BANK_PARAMETER_COUNT_MASK) + 2;
    unsigned char* sampleData = reinterpret_cast<unsigned char*>(hdr + 1) +
                                sampleSize * sampleIndex;
    unsigned int blockSize = (hdr->blockSize + 1u) << 8;
    unsigned int offset = ((sampleData[0] << 8) + sampleData[1]) * blockSize;
    unsigned int nextOffset;
    if (sampleIndex + 1 < hdr->numSamples) {
        sampleData += sampleSize;
        nextOffset = (sampleData[0] << 8) + sampleData[1];
    } else nextOffset = hdr->bankBlocks;
    *sampleOffset = offset;
    *dataBytes = nextOffset * blockSize - offset;
    return 1;
}

int iSPCH_FindBankIndexFromHandle(int bankHandle)
{
    for (int i = 0; i < gBankCount; ++i)
        if (gVoxBanks[i].bankHandle == bankHandle) return i;
    return -1;
}

void iSPCHBank_AddToQueue(VOXBANKHDR* hdr, int sampleIndex)
{
    unsigned char repeat = hdr->sampleRepeat;
    if (repeat > 0) {
        unsigned char* queue = GetSpeechBankRepeatStorage(hdr);
        unsigned char index = queue[0];
        if (index < repeat) queue[index + 1] = static_cast<unsigned char>(sampleIndex);
        ++index;
        if (index >= hdr->sampleRepeat) index = 0;
        queue[0] = index;
    }
}

static int iSPCH_SentenceUsesParm(VoxSentence* sentence, int parmIndex)
{
    int numPhrases = sentence->bitField >> 2;
    int result = 0;
    unsigned char* offsets = reinterpret_cast<unsigned char*>(sentence + 1);
    for (int i = 0; i < numPhrases; ++i) {
        VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(
            reinterpret_cast<unsigned char*>(sentence) + offsets[i] * 4u);
        if (phrase->bankIDIndex == parmIndex) return 1;
        int numParms = phrase->numFilters;
        PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
        for (int j = 0; j < numParms; ++j) {
            if (filters[j].eventParmIndex == parmIndex) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

int iSPCH_GetRuleID(VoxEvent* event, int ruleIndex)
{
    unsigned int offset = (event->numSentences * 2u + 3u) & ~3u;
    unsigned char* rules = reinterpret_cast<unsigned char*>(event + 1) + offset;
    return rules[ruleIndex * 3];
}

void iSPCH_RuleSet(EventSpec* eventSpec, VoxEvent* event, int sentenceNum, unsigned int* parms)
{
    if (!gCallbacks.setRule) return;
    unsigned int datID;
    iSPCH_GetDatID(eventSpec, &datID);
    unsigned short* sentenceOffsets = reinterpret_cast<unsigned short*>(event + 1);
    VoxSentence* sentence = reinterpret_cast<VoxSentence*>(
        reinterpret_cast<unsigned char*>(event) + sentenceOffsets[sentenceNum] * 4u);
    unsigned char* ruleData = reinterpret_cast<unsigned char*>(event + 1) +
                              ((event->numSentences * 2u + 3u) & ~3u);
    int numRules = event->numRules;
    for (int i = 0; i < numRules; ++i, ruleData += 3) {
        unsigned int type = ruleData[2];
        int parmIndex = ruleData[1];
        if ((type == 0 || type == 3) && iSPCH_SentenceUsesParm(sentence, parmIndex))
            gCallbacks.setRule(eventSpec, ruleData[0], static_cast<int>(parms[parmIndex]),
                               static_cast<int>(datID));
    }
}

static void iSPCH_ConstantRuleSet(EventSpec* eventSpec, VoxEvent* event, VoxSentence* sentence)
{
    if (!gCallbacks.setRule) return;
    EventDatInfo* datInfo;
    if (!iSPCH_FindEventDatInfo(eventSpec, &datInfo)) return;
    unsigned int channel = datInfo->channel;
    unsigned int datID = datInfo->eventDat->datID;
    int numPhrases = sentence->bitField >> 2;
    unsigned char* offsets = reinterpret_cast<unsigned char*>(sentence + 1);
    for (int i = 0; i < numPhrases; ++i) {
        VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(
            reinterpret_cast<unsigned char*>(sentence) + offsets[i] * 4u);
        PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
        int numParms = phrase->numFilters;
        for (int j = 0; j < numParms; ++j) {
            int ruleIndex = filters[j].ruleIndex;
            if (ruleIndex != 255) {
                int ruleID = iSPCH_GetRuleID(event, ruleIndex);
                PhraseChoice& choice = gEventChoice[channel].phrases[i];
                unsigned char* sampleParms = iSPCH_GetSampleParmAddr(
                    gVoxBanks[choice.bankIndex].voxHdr, choice.sampleIndex);
                if (sampleParms) {
                    unsigned int parmValue = 1u << (sampleParms[j] & 31u);
                    gCallbacks.setRule(eventSpec, ruleID, static_cast<int>(parmValue),
                                       static_cast<int>(datID));
                }
            }
        }
    }
}

static int iSPCH_MakeSampleRequests(VoxEvent* event, VoxSentence* sentence, EventSpec* eventSpec)
{
    int length = 0;
    unsigned int totalBytes = 0;
    if (!gCallbacks.request) return length;
    EventDatInfo* datInfo;
    if (!iSPCH_FindEventDatInfo(eventSpec, &datInfo)) return length;
    unsigned int channel = datInfo->channel;
    unsigned int datID = datInfo->eventDat->datID;
    int numPhrases = sentence->bitField >> 2;
    for (int i = 0; i < numPhrases; ++i) {
        PhraseChoice& choice = gEventChoice[channel].phrases[i];
        if (gVoxBanks[choice.bankIndex].bankHandle != choice.bankHandle) {
            choice.bankIndex = static_cast<short>(iSPCH_FindBankIndexFromHandle(choice.bankHandle));
            if (choice.bankIndex < 0) return length;
        }
    }
    for (int i = 0; i < numPhrases; ++i) {
        PhraseChoice& choice = gEventChoice[channel].phrases[i];
        VOXBANKHDR* bank = gVoxBanks[choice.bankIndex].voxHdr;
        int sampleIndex = choice.sampleIndex;
        int bankHandle = choice.bankHandle;
        if ((bank->parmFlags & SPEECH_BANK_CYCLE_BITS) && gClearCycle) {
            unsigned char* bits = GetSpeechBankCycleStorage(bank);
            bits[sampleIndex / 8 + 1] &= static_cast<unsigned char>(~(1u << (sampleIndex % 8)));
        }
        unsigned int sampleOffset, dataBytes;
        if (iSPCH_GetSampleSizeData(bank, sampleIndex, &sampleOffset, &dataBytes)) {
            short subBankIndex = choice.subBankIndex;
            if (subBankIndex != -1)
                sampleOffset += ((bank->blockSize + 1u) * bank->bankBlocks *
                                  static_cast<unsigned int>(subBankIndex)) << 8;
            totalBytes += dataBytes;
            SPCHType_SampleRequestData sampleRequestData;
            sampleRequestData.bankNum = bankHandle;
            sampleRequestData.sampleOffset = static_cast<int>(sampleOffset);
            sampleRequestData.numBytes = static_cast<int>(dataBytes);
            sampleRequestData.eventSpec = *eventSpec;
            sampleRequestData.channel = static_cast<int>(channel);
            sampleRequestData.subID = bank->subID;
            sampleRequestData.datID = static_cast<int>(datID);
            sampleRequestData.interruptFlag = i == 0 ? ((event->flags >> 5) & 1) : 0;
            gCallbacks.request(&sampleRequestData);
            iSPCHBank_AddToQueue(bank, sampleIndex);
        }
    }
    if (gDataRate) length = static_cast<int>(totalBytes * 100u) / gDataRate;
    return length;
}

int iSPCH_PlayChosen(unsigned int channel)
{
    int numPhrases = 0;
    if (channel < 8) {
        EventChoice& choice = gEventChoice[channel];
        if (choice.validChoice) {
            EventSpec eventSpec;
            std::memcpy(&eventSpec, choice.memParms, sizeof(eventSpec));
            iSPCH_RuleSet(&eventSpec, choice.event, choice.sentenceNum, choice.memParms);
            VoxSentence* sentence = choice.sentence;
            iSPCH_ConstantRuleSet(&eventSpec, choice.event, sentence);
            iSPCH_MakeSampleRequests(choice.event, choice.sentence, &eventSpec);
            numPhrases = choice.sentence->bitField >> 2;
            if (gVoxInGame[channel].lastEventSpec.eventID == eventSpec.eventID)
                ++gVoxInGame[channel].numEventTimes;
            else {
                gVoxInGame[channel].lastEventSpec = eventSpec;
                gVoxInGame[channel].numEventTimes = 1;
            }
        }
    }
    iSPCH_ClearSentenceChoiceChannel(channel);
    return numPhrases;
}

static unsigned char* GetSpeechEventSentenceRuleMasks(VoxEvent* event)
{
    unsigned int ruleBytes = ((event->numRules + 1u) * 3u) & ~3u;
    unsigned int sentenceBytes = (event->numSentences * 2u + 3u) & ~3u;
    return reinterpret_cast<unsigned char*>(event + 1) + sentenceBytes + ruleBytes;
}

static unsigned char* GetSpeechEventContextTable(VoxEvent* event)
{
    unsigned char* masks = GetSpeechEventSentenceRuleMasks(event);
    unsigned int bytesPerMask = (event->numRules + 7u) / 8u;
    unsigned int tableBytes = (bytesPerMask * event->numSentences * 2u + 3u) & ~3u;
    return masks + tableBytes;
}

static unsigned int* GetSpeechSentenceMatchValues(VoxSentence* sentence)
{
    unsigned int phraseBytes = ((sentence->bitField >> 2) + 3u) & ~3u;
    unsigned int contextBytes = (sentence->numContexts * 4u + 3u) & ~3u;
    return reinterpret_cast<unsigned int*>(
        reinterpret_cast<unsigned char*>(sentence + 1) + phraseBytes + contextBytes);
}

static unsigned short GetSpeechSentenceContextKey(VoxEvent* event, int sentenceIndex)
{
    unsigned char* contexts = GetSpeechEventContextTable(event);
    unsigned int contextBytes = (((event->numRowContexts >> 4) + 1u) * 3u) & ~3u;
    return reinterpret_cast<unsigned short*>(contexts + contextBytes + 4)[sentenceIndex];
}

static unsigned int GetSpeechEventContextMask(VoxEvent* event)
{
    unsigned char* contexts = GetSpeechEventContextTable(event);
    unsigned int contextBytes = (((event->numRowContexts >> 4) + 1u) * 3u) & ~3u;
    return *reinterpret_cast<unsigned int*>(contexts + contextBytes);
}

unsigned int iSPCH_DecodeWeight(unsigned char weight)
{
    static int multiple[8] = {1, 4, 16, 64, 256, 1024, 4096, 16384};
    return static_cast<unsigned int>((weight & 31) * multiple[weight >> 5]);
}

static void iSPCH_InitMatchParmIO(VoxSentence* sentence)
{
    unsigned int* values = GetSpeechSentenceMatchValues(sentence);
    for (int i = 0; i < sentence->numMatchParms; ++i) values[i] = 0;
}

short iSPCH_FindBank(unsigned short bankID, int& bankHandle)
{
    VoxBankInfo* banks = gVoxBanks;
    int count = gBankCount;
    int low = 0, high = count - 1;
    if (!banks || !count || high < 0) return -1;
    do {
        int middle = (low + high) / 2;
        unsigned short currentID = banks[middle].voxHdr->type;
        if (bankID == currentID) {
            bankHandle = banks[middle].bankHandle;
            return static_cast<short>(middle);
        }
        if (bankID > currentID) low = middle + 1;
        else high = middle - 1;
    } while (low <= high);
    return -1;
}

short iSPCH_FindSubBank(unsigned short bankID, unsigned short subID, int& bankHandle)
{
    VoxBankInfo* banks = gVoxBanks;
    int count = gBankCount;
    int low = 0, high = count - 1;
    if (!banks || !count || high < 0) return -1;
    do {
        int middle = (low + high) / 2;
        VOXBANKHDR* hdr = banks[middle].voxHdr;
        if (bankID == hdr->type && subID == hdr->subID) {
            bankHandle = banks[middle].bankHandle;
            return static_cast<short>(middle);
        }
        if (bankID > hdr->type || (bankID == hdr->type && subID > hdr->subID))
            low = middle + 1;
        else high = middle - 1;
    } while (low <= high);
    return -1;
}

int iSPCH_TestSubBankBounds(int bankIndex, unsigned int subBankIndex)
{
    if (!gVoxBanks || bankIndex < 0) return 0;
    unsigned short count = gVoxBanks[bankIndex].voxHdr->numSubBanks;
    return count != SPEECH_RUNTIME_KEY_INVALID_SUB_BANK_COUNT && count > subBankIndex;
}

int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* hdr, int sampleIndex)
{
    int repeat = hdr->sampleRepeat;
    if (repeat <= 0) return 0;
    unsigned char* queue = GetSpeechBankRepeatStorage(hdr);
    int index = *queue++;
    for (int i = 0; i < repeat; ++i) {
        if (--index < 0) index = repeat - 1;
        if (queue[index] == sampleIndex) return i + 1;
    }
    return 0;
}

static int iSPCH_AddSampleToValidPicks(SentencePickInfo* sentenceInfo, int sampleIndex)
{
    if (sentenceInfo->pickIndex >= 200) return 0;
    sentenceInfo->validSamples[sentenceInfo->pickIndex] = static_cast<unsigned char>(sampleIndex);
    ++sentenceInfo->pickIndex;
    return 1;
}

static int iSPCH_IterateChoice(VoxSentence* sentence, SentencePickInfo* sentenceInfo)
{
    int index = (sentence->bitField >> 2) - 1;
    for (;;) {
        PhrasePickInfo& phrase = sentenceInfo->phraseInfo[index];
        int end = phrase.pickStart + phrase.numPicks;
        ++phrase.pickedIndex;
        if (phrase.pickedIndex < end) return 0;
        phrase.pickedIndex = phrase.pickStart;
        if (--index < 0) return 1;
    }
}

static unsigned char* GetSpeechBankPostRepeatData(VOXBANKHDR* hdr)
{
    unsigned char* data = GetSpeechBankRepeatStorage(hdr);
    if (hdr->sampleRepeat > 0) data += hdr->sampleRepeat + 1;
    return data;
}

unsigned int iSPCH_GetRuleSettings(EventSpec* eventSpec, VoxEvent* event,
                                  unsigned int* parms, unsigned int* ignoreMask)
{
    unsigned int passed = 0, ignored = 0, datID;
    iSPCH_GetDatID(eventSpec, &datID);
    int numRules = event->numRules;
    unsigned char* rules = reinterpret_cast<unsigned char*>(event + 1) +
                           ((event->numSentences * 2u + 3u) & ~3u);
    for (int i = 0; i < numRules; ++i) {
        int parmIndex = rules[i * 3 + 1];
        int ruleID = rules[i * 3];
        if (parmIndex) {
            int parmValue = static_cast<int>(parms[parmIndex]);
            unsigned int bit = 1u << ((31 - i) & 31);
            int (*ruleTest)(EventSpec*, int, int, int) = gCallbacks.testRule;
            int result = ruleTest
                ? ruleTest(eventSpec, ruleID, parmValue, static_cast<int>(datID)) : -1;
            if (result > 0) passed |= bit;
            else if (result < 0) ignored |= bit;
        }
    }
    for (int i = 0; i < numRules; ++i) {
        int parmIndex = rules[i * 3 + 1];
        int ruleID = rules[i * 3];
        if (!parmIndex) {
            int (*ruleTest)(EventSpec*, int, int, int) = gCallbacks.testRule;
            unsigned int bit = 1u << ((31 - i) & 31);
            int result = ruleTest
                ? ruleTest(eventSpec, ruleID, 0, static_cast<int>(datID)) : -1;
            if (result > 0) passed |= bit;
            else if (result < 0) ignored |= bit;
        }
    }
    *ignoreMask = ignored;
    return passed;
}

static void iSPCH_OrderSentences(VoxEvent* event, char* sentenceOrder)
{
    unsigned int weight[100];
    int numSentences = event->numSentences;
    int totalWeight = 0;
    unsigned short* offsets = reinterpret_cast<unsigned short*>(event + 1);
    for (int i = 0; i < numSentences; ++i) {
        VoxSentence* sentence = reinterpret_cast<VoxSentence*>(
            reinterpret_cast<unsigned char*>(event) + offsets[i] * 4u);
        unsigned char expWeight = sentence->expWeight;
        weight[i] = iSPCH_DecodeWeight(expWeight);
        totalWeight = static_cast<int>(static_cast<unsigned int>(totalWeight) +
                                       iSPCH_DecodeWeight(expWeight));
    }
    int numFound = 0;
    while (totalWeight > 0) {
        int rnd = iSPCH_Rand(totalWeight, -1);
        int i = 0;
        for (; i < numSentences; ++i) {
            rnd = static_cast<int>(static_cast<unsigned int>(rnd) - weight[i]);
            if (rnd < 0) break;
        }
        sentenceOrder[numFound++] = static_cast<char>(i);
        totalWeight = static_cast<int>(static_cast<unsigned int>(totalWeight) - weight[i]);
        weight[i] = 0;
    }
    for (int i = 0; i < numSentences; ++i) {
        VoxSentence* sentence = reinterpret_cast<VoxSentence*>(
            reinterpret_cast<unsigned char*>(event) + offsets[i] * 4u);
        if (!iSPCH_DecodeWeight(sentence->expWeight))
            sentenceOrder[numFound++] = static_cast<char>(i);
    }
}

static unsigned short GetSpeechRequiredContextMask(VoxEvent* event, unsigned int* parms)
{
    unsigned int types = GetSpeechEventContextMask(event);
    unsigned int result = 0;
    unsigned int bit = 1;
    for (int shift = 0; shift < 32; shift += 2, bit <<= 1) {
        unsigned int value = *++parms;
        unsigned int type = (types >> shift) & 3u;
        if ((type == 1 && value != 0) || (type == 2 && value != SPEECH_RUNTIME_KEY_ALL_MATCH_BITS))
            result |= bit;
    }
    return static_cast<unsigned short>(result);
}

static int iSPCH_SentenceIsContextMatch(VoxEvent* event, VoxSentence* sentence,
                                       unsigned int* inParms)
{
    int numContexts = event->numRowContexts >> 4;
    if (!numContexts) return 1;
    unsigned int phraseBytes = ((sentence->bitField >> 2) + 3u) & ~3u;
    unsigned int* contexts = reinterpret_cast<unsigned int*>(
        reinterpret_cast<unsigned char*>(sentence + 1) + phraseBytes);
    unsigned char* contextData = GetSpeechEventContextTable(event);
    for (int i = 0; i < numContexts; ++i) {
        unsigned int mask = contexts[i];
        if (mask && !(inParms[contextData[i * 3 + 1]] & mask)) return 0;
    }
    return 1;
}

int iSPCH_CheckSentenceRules(VoxEvent* event, int sentenceNum,
                            unsigned int passed, unsigned int ignored)
{
    int bytesPerMask = (event->numRules + 7) / 8;
    unsigned char* masks = GetSpeechEventSentenceRuleMasks(event);
    unsigned char* requiredData = masks + bytesPerMask * sentenceNum;
    unsigned char* usedData = requiredData + bytesPerMask * event->numSentences;
    unsigned int required = 0, used = 0;
    if (bytesPerMask > 0 && bytesPerMask <= 4) {
        for (int i = 0; i < bytesPerMask; ++i) {
            int shift = 24 - i * 8;
            required += static_cast<unsigned int>(requiredData[i]) << shift;
            used += static_cast<unsigned int>(usedData[i]) << shift;
        }
    }
    used &= ~ignored;
    return (passed & used) == (required & used);
}

static void iSPCH_PostMatchParmValue(VoxSentence* sentence, VoxPhrase* phrase,
                                    unsigned char* sampleParms)
{
    unsigned int* matchParmIO = GetSpeechSentenceMatchValues(sentence);
    int numFilters = phrase->numFilters;
    PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
    for (int i = 0; i < numFilters; ++i) {
        if (filters[i].eventParmIndex == SPEECH_FILTER_KEY_WRITE_MATCH_PARAMETER && (filters[i].matchParmIndex & SPEECH_FILTER_MATCH_INDIRECT))
            matchParmIO[filters[i].matchParmIndex & SPEECH_FILTER_MATCH_INDEX_MASK] |=
                1u << (sampleParms[i] & 31u);
    }
}

static int iSPCH_MatchSample(VoxSentence* sentence, VoxPhrase* phrase,
                            unsigned int* parms, unsigned char* sampleParms)
{
    int numRules = phrase->numFilters;
    PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
    for (int i = 0; i < numRules; ++i) {
        int sampleParmValue = sampleParms[i];
        if (sampleParmValue >= 32) return 0;
        PhraseParmInfo& filter = filters[i];
        unsigned int bit = 1u << sampleParmValue;
        if (!(filter.matchValues & bit)) return 0;
        int eventParmIndex = filter.eventParmIndex;
        if (!eventParmIndex || eventParmIndex == SPEECH_FILTER_KEY_WRITE_MATCH_PARAMETER) continue;
        if (eventParmIndex == SPEECH_FILTER_KEY_READ_MATCH_PARAMETER) {
            int matchParmIndex = filter.matchParmIndex;
            if (matchParmIndex & SPEECH_FILTER_MATCH_INDIRECT) {
                unsigned int* matchParmIO = GetSpeechSentenceMatchValues(sentence);
                if (!(matchParmIO[matchParmIndex & SPEECH_FILTER_MATCH_INDEX_MASK] & bit)) return 0;
            } else {
                EventSpec eventSpec;
                std::memcpy(&eventSpec, parms, sizeof(eventSpec));
                unsigned char* globalMatchParms;
                if (!iSPCH_GetGlobalMatchParmsArray(&eventSpec, &globalMatchParms) ||
                    sampleParmValue != globalMatchParms[matchParmIndex]) return 0;
            }
        } else if (!(parms[eventParmIndex] & bit)) return 0;
    }
    return 1;
}

static int iSPCH_GetPhraseBank(VoxPhrase* phrase, unsigned int* parms, PhrasePickInfo* phrasePick)
{
    int bankType = phrase->bankType;
    unsigned short bankID = phrase->bankID;
    int parmIndex = phrase->bankIDIndex;
    int bankHandle = -1;
    phrasePick->subBankIndex = -1;
    phrasePick->bankHandle = -1;
    phrasePick->bankIndex = -1;
    switch (bankType) {
    case 0:
        phrasePick->bankIndex = iSPCH_FindBank(bankID, bankHandle);
        phrasePick->bankHandle = static_cast<short>(bankHandle);
        break;
    case 1:
        phrasePick->bankIndex = iSPCH_FindSubBank(
            bankID, static_cast<unsigned short>(parms[parmIndex]), bankHandle);
        phrasePick->bankHandle = bankHandle;
        break;
    case 2: {
        short bankIndex = iSPCH_FindBank(bankID, bankHandle);
        int handle = -1;
        if (iSPCH_TestSubBankBounds(bankIndex, parms[parmIndex])) {
            phrasePick->subBankIndex = static_cast<short>(parms[parmIndex]);
            handle = bankHandle;
        }
        phrasePick->bankIndex = bankIndex;
        phrasePick->bankHandle = handle;
        break;
    }
    default:
        return 0;
    }
    return phrasePick->bankHandle >= 0;
}

static int iSPCH_SampleExists(PhrasePickInfo* phraseInfo, VOXBANKHDR* bank, int sampleIndex)
{
    int subBankIndex = phraseInfo->subBankIndex;
    if (bank->numSubBanks <= subBankIndex) return 0;
    sampleIndex += bank->numSamples * subBankIndex;
    int byteIndex = sampleIndex / 8;
    int bitIndex = sampleIndex % 8;
    unsigned char* data = GetSpeechBankPostRepeatData(bank);
    unsigned char bit = static_cast<unsigned char>(1u << (bitIndex & 31));
    return data[byteIndex] & bit;
}

static int iSPCH_ChooseSamples(SentencePickInfo* sentenceInfo, VoxSentence* sentence,
                              PhrasePickInfo* phraseInfo, VoxPhrase* phrase, unsigned int* parms)
{
    int numPicked = 0, oldestSample = -1, oldestTime = 0;
    bool hasMatchParm = false;
    int numFilters = phrase->numFilters;
    PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
    for (int i = 0; i < numFilters; ++i) {
        if (filters[i].eventParmIndex == SPEECH_FILTER_KEY_WRITE_MATCH_PARAMETER) {
            hasMatchParm = true;
            break;
        }
    }
    VOXBANKHDR* bank = gVoxBanks[phraseInfo->bankIndex].voxHdr;
    int numSamples = bank->numSamples;
    unsigned int* bankParms = reinterpret_cast<unsigned int*>(GetSpeechBankParameterTable(bank));
    int numBankParms = bank->parmFlags & SPEECH_BANK_PARAMETER_COUNT_MASK;
    for (int i = 0; i < numBankParms; ++i) {
        int parmIndex = filters[i].eventParmIndex;
        if (parmIndex != 0 && parmIndex != SPEECH_FILTER_KEY_READ_MATCH_PARAMETER && parmIndex != SPEECH_FILTER_KEY_WRITE_MATCH_PARAMETER &&
            !(parms[parmIndex] & bankParms[i])) return 0;
    }
    int sampleSize = numBankParms + 2;
    unsigned char* sampleParms = reinterpret_cast<unsigned char*>(bank) + 14;
    for (int i = 0; i < numSamples; ++i, sampleParms += sampleSize) {
        if (!iSPCH_MatchSample(sentence, phrase, parms, sampleParms)) continue;
        int exists = 1;
        if (i > bank->numSamples) continue;
        if (phraseInfo->subBankIndex != -1)
            exists = iSPCH_SampleExists(phraseInfo, bank, i);
        if (!exists) continue;
        if (bank->parmFlags & SPEECH_BANK_CYCLE_BITS) {
            unsigned char* cycle = GetSpeechBankCycleStorage(bank);
            exists = cycle[i / 8 + 1] & static_cast<unsigned char>(1u << (i % 8));
        }
        if (!exists) continue;
        int timeInQueue = iSPCHBank_GetSampleTimeInQueue(bank, i);
        if (timeInQueue > 0) {
            if (timeInQueue > oldestTime) {
                oldestTime = timeInQueue;
                oldestSample = i;
            }
            continue;
        }
        if (iSPCH_AddSampleToValidPicks(sentenceInfo, i)) ++numPicked;
        if (hasMatchParm) iSPCH_PostMatchParmValue(sentence, phrase, sampleParms);
    }
    if (!numPicked && oldestSample != -1) {
        if (iSPCH_AddSampleToValidPicks(sentenceInfo, oldestSample)) numPicked = 1;
        if (hasMatchParm)
            iSPCH_PostMatchParmValue(sentence, phrase,
                reinterpret_cast<unsigned char*>(bank) + 14 + sampleSize * oldestSample);
    }
    return numPicked;
}

static int iSPCH_SentenceLength(VoxSentence* sentence, SentencePickInfo* sentenceInfo)
{
    int numPhrases = sentence->bitField >> 2;
    unsigned int totalBytes = 0;
    for (int i = 0; i < numPhrases; ++i) {
        PhrasePickInfo& phraseInfo = sentenceInfo->phraseInfo[i];
        VOXBANKHDR* bank = gVoxBanks[phraseInfo.bankIndex].voxHdr;
        unsigned int sampleOffset, dataBytes;
        int sampleIndex = sentenceInfo->validSamples[phraseInfo.pickedIndex];
        if (iSPCH_GetSampleSizeData(bank, sampleIndex, &sampleOffset, &dataBytes))
            totalBytes += dataBytes;
    }
    return gDataRate ? static_cast<int>(totalBytes * 100u) / gDataRate : 0;
}

static int iSPCH_TestMatchParms(SentencePickInfo* sentenceInfo, VoxSentence* sentence)
{
    unsigned int* matchParmIO = GetSpeechSentenceMatchValues(sentence);
    iSPCH_InitMatchParmIO(sentence);
    for (int i = 0; i < 12; ++i) sentenceInfo->phraseInfo[i].done = 0;
    int numPhrases = sentence->bitField >> 2;
    unsigned char* offsets = reinterpret_cast<unsigned char*>(sentence + 1);
    for (;;) {
        bool done = true;
        for (int i = 0; i < numPhrases; ++i) {
            PhrasePickInfo& phraseInfo = sentenceInfo->phraseInfo[i];
            if (phraseInfo.done) continue;
            phraseInfo.done = 1;
            VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(
                reinterpret_cast<unsigned char*>(sentence) + offsets[i] * 4u);
            int numFilters = phrase->numFilters;
            VOXBANKHDR* bank = gVoxBanks[phraseInfo.bankIndex].voxHdr;
            unsigned char* sampleParms = iSPCH_GetSampleParmAddr(
                bank, sentenceInfo->validSamples[phraseInfo.pickedIndex]);
            if (!sampleParms) return 0;
            PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
            for (int j = 0; j < numFilters; ++j) {
                int matchParmIndex = filters[j].matchParmIndex;
                if (matchParmIndex == SPEECH_RUNTIME_KEY_NO_MATCH_PARAMETER || !(matchParmIndex & SPEECH_FILTER_MATCH_INDIRECT)) continue;
                int eventParmIndex = filters[j].eventParmIndex;
                matchParmIndex &= SPEECH_FILTER_MATCH_INDEX_MASK;
                if (eventParmIndex == SPEECH_FILTER_KEY_READ_MATCH_PARAMETER) {
                    unsigned int mask = matchParmIO[matchParmIndex];
                    if (!mask) {
                        done = false;
                        phraseInfo.done = 0;
                    } else if (!(mask & (1u << (sampleParms[j] & 31u)))) return 0;
                } else if (eventParmIndex == SPEECH_FILTER_KEY_WRITE_MATCH_PARAMETER)
                    matchParmIO[matchParmIndex] = 1u << (sampleParms[j] & 31u);
            }
        }
        if (done) return 1;
    }
}

static int iSPCH_SentenceGetChoices(SentencePickInfo* sentenceInfo, VoxSentence* sentence,
                                   unsigned int* parms, int filterSetting)
{
    int numPhrases = sentence->bitField >> 2;
    if (numPhrases > 12) return 0;
    int filterType = sentence->bitField & 3;
    if ((filterType == 1 && filterSetting != 2) ||
        (filterType == 2 && filterSetting == 2) || filterType == 3) return 0;
    iSPCH_InitMatchParmIO(sentence);
    sentenceInfo->numPhrases = static_cast<unsigned char>(numPhrases);
    int remainingPasses = 200;
    while (remainingPasses > 0) {
        --remainingPasses;
        bool doneChecking = true;
        for (int i = 0; i < numPhrases; ++i) {
            unsigned char offset = reinterpret_cast<unsigned char*>(sentence + 1)[i];
            VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(
                reinterpret_cast<unsigned char*>(sentence) + offset * 4u);
            PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
            bool inputsReady = true;
            for (int j = 0; j < phrase->numFilters; ++j) {
                int index = filters[j].matchParmIndex;
                if (filters[j].eventParmIndex == SPEECH_FILTER_KEY_READ_MATCH_PARAMETER && index != SPEECH_RUNTIME_KEY_NO_MATCH_PARAMETER && (index & SPEECH_FILTER_MATCH_INDIRECT)) {
                    unsigned int* values = GetSpeechSentenceMatchValues(sentence);
                    if (values && !values[index & SPEECH_FILTER_MATCH_INDEX_MASK]) {
                        inputsReady = false;
                        doneChecking = false;
                        break;
                    }
                }
            }
            if (!inputsReady) continue;
            PhrasePickInfo& phraseInfo = sentenceInfo->phraseInfo[i];
            if (phraseInfo.done) continue;
            phraseInfo.pickStart = sentenceInfo->pickIndex;
            if (!iSPCH_GetPhraseBank(phrase, parms, &phraseInfo)) return 0;
            int count = iSPCH_ChooseSamples(sentenceInfo, sentence, &phraseInfo, phrase, parms);
            if (!count) return 0;
            phraseInfo.numPicks = static_cast<unsigned char>(count);
            phraseInfo.done = 1;
        }
        if (doneChecking) return remainingPasses != 0;
    }
    return 0;
}

static void iSPCH_RandomizeSentencePicks(VoxSentence* sentence, SentencePickInfo* sentenceInfo)
{
    int numPhrases = sentence->bitField >> 2;
    for (int i = 0; i < numPhrases; ++i) {
        PhrasePickInfo& phraseInfo = sentenceInfo->phraseInfo[i];
        unsigned char* picks = sentenceInfo->validSamples + phraseInfo.pickStart;
        for (int count = phraseInfo.numPicks; count > 1; --count) {
            int index = iSPCH_Rand(count, -1);
            unsigned char picked = picks[index];
            unsigned char last = picks[count - 1];
            picks[count - 1] = picked;
            picks[index] = last;
        }
    }
}

static int iSPCH_ChooseSentenceIteratively(VoxSentence* sentence,
                                         SentencePickInfo* sentenceInfo, int filterLength)
{
    int numPhrases = sentence->bitField >> 2;
    for (int i = 0; i < numPhrases; ++i)
        sentenceInfo->phraseInfo[i].pickedIndex = sentenceInfo->phraseInfo[i].pickStart;
    int foundSentence = 0, done = 0;
    while (!foundSentence && !done) {
        foundSentence = 1;
        if ((filterLength && iSPCH_SentenceLength(sentence, sentenceInfo) > filterLength) ||
            (sentence->numMatchParms > 0 && !iSPCH_TestMatchParms(sentenceInfo, sentence))) {
            foundSentence = 0;
            done = iSPCH_IterateChoice(sentence, sentenceInfo);
        }
    }
    return foundSentence;
}

static void iSPCH_PostGlobalMatchParms(EventSpec* eventSpec, SentencePickInfo* sentenceInfo,
                                      VoxSentence* sentence)
{
    unsigned char* globalMatchParms;
    if (!iSPCH_GetGlobalMatchParmsArray(eventSpec, &globalMatchParms)) return;
    int numPhrases = sentence->bitField >> 2;
    for (int i = 0; i < numPhrases; ++i) {
        unsigned char offset = reinterpret_cast<unsigned char*>(sentence + 1)[i];
        VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(
            reinterpret_cast<unsigned char*>(sentence) + offset * 4u);
        PhraseParmInfo* filters = reinterpret_cast<PhraseParmInfo*>(phrase + 1);
        for (int j = 0; j < phrase->numFilters; ++j) {
            if (filters[j].eventParmIndex == SPEECH_FILTER_KEY_WRITE_MATCH_PARAMETER && !(filters[j].matchParmIndex & SPEECH_FILTER_MATCH_INDIRECT)) {
                PhrasePickInfo& phraseInfo = sentenceInfo->phraseInfo[i];
                VOXBANKHDR* bank = gVoxBanks[phraseInfo.bankIndex].voxHdr;
                unsigned char* sampleParms = iSPCH_GetSampleParmAddr(
                    bank, sentenceInfo->validSamples[phraseInfo.pickedIndex]);
                if (sampleParms) globalMatchParms[filters[j].matchParmIndex] = sampleParms[j];
            }
        }
    }
}

static int iSPCH_SentenceMakeChoice(EventSpec* eventSpec, SentencePickInfo* sentenceInfo,
                                   VoxSentence* sentence, int filterSetting , int filterLength)
{
    int foundSentence;
    if (filterLength <= 0 && sentence->numMatchParms == 0) {
        int numPhrases = sentence->bitField >> 2;
        foundSentence = 1;
        for (int i = 0; i < numPhrases; ++i) {
            PhrasePickInfo& phraseInfo = sentenceInfo->phraseInfo[i];
            int count = phraseInfo.numPicks;
            if (!count) return 0;
            int choice = iSPCH_Rand(count, phraseInfo.bankIndex);
            phraseInfo.pickedIndex = static_cast<unsigned char>(phraseInfo.pickStart + choice);
        }
    } else {
        iSPCH_RandomizeSentencePicks(sentence, sentenceInfo);
        foundSentence = iSPCH_ChooseSentenceIteratively(sentence, sentenceInfo, filterLength);
    }
    iSPCH_PostGlobalMatchParms(eventSpec, sentenceInfo, sentence);
    return foundSentence;
}

static void iSPCH_SaveChosenSentence(SentencePickInfo* sentenceInfo, unsigned int inChannel,
                                    VoxEvent* event, VoxSentence* sentence,
                                    int sentenceNum, unsigned int* parms)
{
    EventChoice& choice = gEventChoice[inChannel];
    if (choice.memParms) iSPCH_MemFree(choice.memParms);
    unsigned int size = static_cast<unsigned int>(static_cast<int>(event->numParms)) * 4u + 4u;
    choice.memParms = static_cast<unsigned int*>(iSPCH_MemAlloc(size));
    if (!choice.memParms) return;
    choice.sentence = sentence;
    choice.sentenceNum = static_cast<unsigned char>(sentenceNum);
    choice.event = event;
    for (int i = 0; i <= event->numParms; ++i) choice.memParms[i] = parms[i];
    choice.validChoice = 1;
    int numPhrases = sentence->bitField >> 2;
    for (int i = 0; i < numPhrases; ++i) {
        PhrasePickInfo& source = sentenceInfo->phraseInfo[i];
        PhraseChoice& dest = choice.phrases[i];
        dest.bankIndex = source.bankIndex;
        dest.bankHandle = source.bankHandle;
        dest.subBankIndex = source.subBankIndex;
        dest.sampleIndex = sentenceInfo->validSamples[source.pickedIndex];
    }
    choice.numPhrases = static_cast<unsigned char>(numPhrases);
}

int iSPCH_ChooseSentence(unsigned int* parms)
{
    EventSpec eventSpec;
    std::memcpy(&eventSpec, parms, sizeof(eventSpec));
    int validSentence = 0, filterLength = 0;
    unsigned int ignored = 0;
    unsigned short requiredContext = 0;
    VoxEvent* event = iSPCH_FindEvent(&eventSpec);
    unsigned int channel;
    if (!event || !iSPCH_FindEventChannel(&eventSpec, &channel)) return 0;
    if (event->ID == gVoxInGame[channel].lastEventSpec.eventID) {
        int repeats = event->numRowContexts & 15;
        if (repeats > 0 && gVoxInGame[channel].numEventTimes >= repeats) return 0;
    }
    int filterSetting = gFilterSetting[channel];
    if (filterSetting == 1) {
        if (event->flags & 1) filterLength = iSPCH_GetFilterLength(&eventSpec);
        else filterSetting = 0;
    }
    unsigned int passed = iSPCH_GetRuleSettings(&eventSpec, event, parms, &ignored);
    char sentenceOrder[100];
    iSPCH_OrderSentences(event, sentenceOrder);
    int numSentences = event->numSentences;
    if (numSentences <= 0) return -1;
    bool exactContext = (event->flags & 8) != 0;
    if (exactContext) requiredContext = GetSpeechRequiredContextMask(event, parms);
    for (int index = 0; index < numSentences && !validSentence; ++index) {
        int sentenceNum = static_cast<signed char>(sentenceOrder[index]);
        if (sentenceNum < 0 || sentenceNum >= numSentences) break;
        unsigned short* offsets = reinterpret_cast<unsigned short*>(event + 1);
        VoxSentence* sentence = reinterpret_cast<VoxSentence*>(
            reinterpret_cast<unsigned char*>(event) + offsets[sentenceNum] * 4u);
        if (iSPCH_Rand(100, -1) >= sentence->frequency) continue;
        if (!iSPCH_SentenceIsContextMatch(event, sentence, parms)) continue;
        if (!iSPCH_CheckSentenceRules(event, sentenceNum, passed, ignored)) continue;
        if (exactContext && GetSpeechSentenceContextKey(event, sentenceNum) != requiredContext) continue;
        SentencePickInfo sentenceInfo;
        sentenceInfo.pickIndex = 0;
        sentenceInfo.numPhrases = 0;
        for (int i = 0; i < 12; ++i) sentenceInfo.phraseInfo[i].done = 0;
        if (iSPCH_SentenceGetChoices(&sentenceInfo, sentence, parms, filterSetting) > 0) {
            validSentence = iSPCH_SentenceMakeChoice(
                &eventSpec, &sentenceInfo, sentence, filterSetting, filterLength);
            if (validSentence)
                iSPCH_SaveChosenSentence(&sentenceInfo, channel, event, sentence, sentenceNum, parms);
        }
    }
    return validSentence;
}

struct SPCHType_FollowData {
    int numEvents;
    unsigned short* ID;
};
struct CSIS_Data {
    Csis::InterfaceId interfaceID;
    Csis::FunctionHandle handle;
    Csis::FunctionClient client;
};

int SPCH_GetBankPtrMemSize(int banks)
{
    return static_cast<int>(static_cast<unsigned int>(banks) << 3);
}

void SPCH_InitBankMem(int banks, char* memory)
{
    gNumBanks = banks;
    gVoxBanks = reinterpret_cast<VoxBankInfo*>(memory);
    if (gVoxBanks) {
        for (int i = 0; i < gNumBanks; ++i) {
            gVoxBanks[i].bankHandle = 0;
            gVoxBanks[i].voxHdr = 0;
        }
    }
}

static short iSPCH_FindInsertPosition(VOXBANKHDR* hdr)
{
    int low = 0, high = gBankCount - 1;
    if (!gBankCount) return 0;
    if (high < 0) return -1;
    unsigned short type = hdr->type;
    VoxBankInfo* banks = gVoxBanks;
    do {
        int middle = (low + high) / 2;
        VOXBANKHDR* current = banks[middle].voxHdr;
        if (type == current->type && hdr->subID == current->subID) return -1;
        if (middle == 0) {
            VOXBANKHDR* first = banks[0].voxHdr;
            if ((type == first->type && hdr->subID < first->subID) || type < first->type)
                return 0;
        }
        if ((type == current->type && hdr->subID < current->subID) || type < current->type) {
            VOXBANKHDR* previous = banks[middle - 1].voxHdr;
            if ((type == previous->type && hdr->subID > previous->subID) || type > previous->type)
                return static_cast<short>(middle);
        }
        if (type > current->type || (type == current->type && hdr->subID > current->subID)) {
            low = middle + 1;
            if (!banks[low].voxHdr) return static_cast<short>(low);
        } else high = middle - 1;
    } while (low <= high);
    return -1;
}

unsigned int iSPCH_GetStartSample(unsigned int gameNum, int numSamples, int cycleLength)
{
    int quotient = numSamples / cycleLength;
    int remainder = numSamples % cycleLength;
    if (gameNum > static_cast<unsigned int>(remainder))
        return static_cast<unsigned int>(quotient) * gameNum + static_cast<unsigned int>(remainder);
    return static_cast<unsigned int>(quotient + 1) * gameNum;
}

void iSPCH_SetCycleBits(VOXBANKHDR* bank)
{
    unsigned char* data = GetSpeechBankCycleStorage(bank);
    int cycleLength = data[0];
    if (cycleLength < 1) return;
    unsigned int group = gGameNum % static_cast<unsigned int>(cycleLength);
    int numSamples = bank->numSamples;
    unsigned int startSample = iSPCH_GetStartSample(group, numSamples, cycleLength);
    unsigned int endSample = iSPCH_GetStartSample(group + 1u, numSamples, cycleLength);
    int numValid = static_cast<int>(endSample - startSample);
    unsigned int cycleByte = (startSample >> 3) + 1u;
    unsigned int cycleBit = startSample & 7u;
    for (int i = 0; i < numValid; ++i) {
        data[cycleByte] |= static_cast<unsigned char>(1u << cycleBit);
        if (++cycleBit == 8) {
            cycleBit = 0;
            ++cycleByte;
        }
    }
}

int SPCH_AddBank(char* data)
{
    int bankHandle = -1;
    if (gVoxBanks) {
        VOXBANKHDR* bank = reinterpret_cast<VOXBANKHDR*>(data);
        int position = iSPCH_FindInsertPosition(bank);
        if (position < gNumBanks && position >= 0) {
            if (bank->parmFlags & SPEECH_BANK_CYCLE_BITS) iSPCH_SetCycleBits(bank);
            for (int i = gBankCount; i > position; --i) {
                gVoxBanks[i].bankHandle = gVoxBanks[i - 1].bankHandle;
                gVoxBanks[i].voxHdr = gVoxBanks[i - 1].voxHdr;
            }
            gVoxBanks[position].voxHdr = bank;
            bankHandle = gUniqueBankHandle;
            gVoxBanks[position].bankHandle = bankHandle;
            gUniqueBankHandle = static_cast<int>(static_cast<unsigned int>(gUniqueBankHandle) + 1u);
            ++gBankCount;
        }
    }
    return bankHandle;
}

void SPCH_GetEventDatInfo(char* data, int* projectID, int* datID)
{
    VoxData* eventDat = reinterpret_cast<VoxData*>(data);
    *projectID = eventDat->projectID;
    *datID = eventDat->datID;
}

void SPCH_ClearMatchParmSettings(unsigned long channel)
{
    for (int i = 0; i < 8; ++i) {
        VoxData* data = gEventDats[i].eventDat;
        if (!data || gEventDats[i].channel != channel) continue;
        unsigned int offset = (data->numEvents * 2u + 3u) & ~3u;
        unsigned char* parms = reinterpret_cast<unsigned char*>(data + 1) + offset;
        for (int j = 0; j < gEventDats[i].eventDat->numGlobalMatchParms; ++j)
            parms[j] = SPEECH_RUNTIME_KEY_UNSET_GLOBAL_MATCH_VALUE;
    }
}

static int iSPCH_BindData(char* inData, unsigned int channel)
{
    VoxData* data = reinterpret_cast<VoxData*>(inData);
    if (data->majorRev != 3 || data->minorRev != SPEECH_RUNTIME_KEY_BANK_MINOR_VERSION) return 0;
    int projectID, datID;
    SPCH_GetEventDatInfo(inData, &projectID, &datID);
    for (int i = 0; i < 8; ++i) {
        VoxData* present = gEventDats[i].eventDat;
        if (present && present->datID == datID && present->projectID == projectID) return 0;
    }
    int result = 0;
    for (int i = 0; i < 8; ++i) {
        if (!gEventDats[i].eventDat) {
            gEventDats[i].eventDat = data;
            gEventDats[i].channel = channel;
            result = 1;
            break;
        }
    }
    SPCH_ClearMatchParmSettings(channel);
    return result;
}

int SPCH_MakeEventSpec(int projectID, int eventDatID, int eventID)
{
    return static_cast<int>(((static_cast<unsigned int>(projectID) & SPEECH_PROJECT_ID_MASK) << 24) |
                           ((static_cast<unsigned int>(eventDatID) & SPEECH_EVENT_DATA_ID_MASK) << 16) |
                           (static_cast<unsigned int>(eventID) & SPEECH_EVENT_ID_MASK));
}

static void iSPCH_CsisCb(Csis::Parameter* parameters, void* userData)
{
    unsigned int packedSpec = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(userData));
    EventSpec eventSpec;
    std::memcpy(&eventSpec, &packedSpec, sizeof(eventSpec));
    VoxEvent* event = iSPCH_FindEvent(&eventSpec);
    if (!event) return;
    unsigned int size = static_cast<unsigned int>(static_cast<int>(event->numParms)) * 4u + 4u;
    unsigned int* parms = static_cast<unsigned int*>(iSPCH_MemAlloc(size));
    if (!parms) return;
    parms[0] = packedSpec;
    std::memcpy(parms + 1, parameters, size - 4u);
    if (!iSPCH_AddEvent(parms)) iSPCH_MemFree(parms);
}

void iSPCH_InitCsis(void* inData)
{
    VoxData* data = static_cast<VoxData*>(inData);
    if (!data || !data->csisOffset || data->csisResolved) return;
    CSIS_Data* records = reinterpret_cast<CSIS_Data*>(
        reinterpret_cast<unsigned char*>(data) + data->csisOffset);
    unsigned char* strings = reinterpret_cast<unsigned char*>(records + data->numEvents);
    unsigned short* offsets = reinterpret_cast<unsigned short*>(data + 1);
    for (int i = 0; i < data->numEvents; ++i) {
        CSIS_Data& record = records[i];
        record.interfaceID.pString = reinterpret_cast<const char*>(
            reinterpret_cast<std::uintptr_t>(record.interfaceID.pString) +
            reinterpret_cast<std::uintptr_t>(strings));
        record.handle.Set(&record.interfaceID);
        record.client.pClientFunc = iSPCH_CsisCb;
        VoxEvent* event = reinterpret_cast<VoxEvent*>(
            reinterpret_cast<unsigned char*>(data) + offsets[i] * 4u);
        unsigned int spec = static_cast<unsigned int>(
            SPCH_MakeEventSpec(data->projectID, data->datID, event->ID));
        record.client.pClientData = reinterpret_cast<void*>(static_cast<std::uintptr_t>(spec));
        Csis::Function::Subscribe(&record.handle, &record.client);
    }
    data->csisResolved = 1;
}

int SPCH_AddEventDB(char* data, unsigned int channel)
{
    if (channel >= 8) return 0;
    int result = iSPCH_BindData(data, channel);
    iSPCH_InitCsis(data);
    return result;
}

static int GetSpeechEventFollowData(VoxEvent* event, SPCHType_FollowData* follow)
{
    unsigned char flags = event->flags;
    if (!(flags & SPEECH_EVENT_HAS_FOLLOW_DATA)) return 0;
    unsigned char* data = GetSpeechEventContextTable(event);
    data += (((event->numRowContexts >> 4) + 1u) * 3u) & ~3u;
    if (flags & 8) data += (event->numSentences * 2u + 7u) & ~3u;
    follow->numEvents = data[0];
    follow->ID = reinterpret_cast<unsigned short*>(data + 2);
    return 1;
}

static int IsSpeechEventBelowFilterPriority(EventSpec* eventSpec, VoxEvent* event)
{
    EventDatInfo* datInfo;
    if (!iSPCH_FindEventDatInfo(eventSpec, &datInfo)) return 0;
    return event->priority < datInfo->eventDat->eventFilterPriority;
}

static int iSPCH_ChooseEventSearch(SPCHType_FollowData* follow, unsigned int channel)
{
    unsigned int timeNow = SPCHEXT_gettick() + static_cast<unsigned int>(gPreLoadTicks);
    int chosen = -1;
    unsigned int chosenAge = SPEECH_VOICE_AGE_UNSET;
    int chosenPriority = 0;
    unsigned short chosenSubTicks = 0;
    for (int i = 0; i < 16; ++i) {
        VoxEventItem& item = gVoxEvents.events[i];
        if (!item.pending || item.channel != channel) continue;
        VoxEvent* event = item.event;
        bool follows = true;
        if (follow) {
            follows = false;
            for (int j = 0; j < follow->numEvents; ++j) {
                if (follow->ID[j] == event->ID) {
                    follows = true;
                    break;
                }
            }
        }
        unsigned int age = timeNow - item.entryTime;
        bool expired = event->expiryTime > 0 && age > event->expiryTime;
        int filtered = 0;
        if (gFilterSetting[channel] == 1 && (event->flags & 2)) {
            EventSpec eventSpec;
            std::memcpy(&eventSpec, item.memParms, sizeof(eventSpec));
            filtered = IsSpeechEventBelowFilterPriority(&eventSpec, event);
        }
        if (expired) {
            iSPCH_ClearEvent(i);
            continue;
        }
        if (!follows || filtered) continue;
        int priority = event->priority;
        if (priority > chosenPriority ||
            (priority == chosenPriority && (age < chosenAge ||
             (age == chosenAge && item.subTicks > chosenSubTicks)))) {
            chosen = i;
            chosenSubTicks = item.subTicks;
            chosenPriority = priority;
            chosenAge = age;
        }
    }
    return chosen;
}

static void iSPCH_ClearOldEvents(int eventIndex)
{
    unsigned short subTicks = gVoxEvents.events[eventIndex].subTicks;
    unsigned int entryTime = gVoxEvents.events[eventIndex].entryTime;
    unsigned int channel = gVoxEvents.events[eventIndex].channel;
    for (int i = 0; i < 16; ++i) {
        VoxEventItem& item = gVoxEvents.events[i];
        if (i == eventIndex || !item.pending || item.channel != channel) continue;
        if ((item.entryTime < entryTime ||
             (item.entryTime == entryTime && item.subTicks < subTicks)) &&
            !(item.event->flags & 4)) iSPCH_ClearEvent(i);
    }
}

int iSPCH_OneChosen(unsigned int channel)
{
    return gEventChoice[channel].validChoice;
}

int SPCH_Choose(unsigned int channel)
{
    int result = 0;
    if (channel >= 8 || !gVoxEvents.numPending[channel]) return result;
    for (;;) {
        SPCHType_FollowData follow;
        follow.numEvents = 0;
        follow.ID = 0;
        int hasFollow = 0;
        if (gVoxInGame[channel].lastEventSpec.eventID != SPEECH_RUNTIME_KEY_INVALID_EVENT) {
            VoxEvent* previous = iSPCH_FindEvent(&gVoxInGame[channel].lastEventSpec);
            if (previous) hasFollow = GetSpeechEventFollowData(previous, &follow);
        }
        int eventIndex = iSPCH_ChooseEventSearch(hasFollow ? &follow : 0, channel);
        if (hasFollow && eventIndex < 0) eventIndex = iSPCH_ChooseEventSearch(0, channel);
        if (eventIndex < 0) return result;
        EventSpec eventSpec;
        std::memcpy(&eventSpec, gVoxEvents.events[eventIndex].memParms, sizeof(eventSpec));
        SPCHType_EventRuleResult (*eventRule)(EventSpec*) = gCallbacks.eventRule;
        if (!eventRule || eventRule(&eventSpec) == kSPCH_EventRule_OK) {
            iSPCH_ClearSentenceChoiceChannel(channel);
            result = iSPCH_ChooseSingleSentence(eventIndex);
            if (result) {
                iSPCH_ClearOldEvents(eventIndex);
                iSPCH_ClearEvent(eventIndex);
                return result;
            }
        }
        iSPCH_ClearEvent(eventIndex);
    }
}

int SPCH_Play(unsigned int channel)
{
    int result = 0;
    if (!gSPCHPlayStatus) {
        gSPCHPlayStatus = 1;
        if (iSPCH_OneChosen(channel) || SPCH_Choose(channel))
            result = iSPCH_PlayChosen(channel);
    }
    gSPCHPlayStatus = 0;
    return result;
}
