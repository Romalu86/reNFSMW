#include "../../bware/inc/bware.hpp"
#include "SpeechCache.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include <cstring>
#include <cstdint>
#include <new>
#include "../misc/QueuedFile.hpp"


Speech::ScheduledSpeechEvent::ScheduledSpeechEvent() : iid(0), fh(0), ID(kSPCH1_EventID_MaxEventID), actor(0), entry_time(WorldTimer), playback_time(WorldTimer), finish_time(0), assoc_samples_count(0), assoc_samples_prep(0), curndx(0), priority(0), frameindex(Speech::Manager::m_frameindex), flags(0)
{
    ++Speech::Manager::m_frameindex;
    for (unsigned int i = 0; i < 7; ++i) assoc_samples[i] = 0;
}


void Speech::ScheduledSpeechEvent::SetData(void* data, unsigned int size)
{
    std::memcpy(this + 1, data, size);
}


bool Speech::ScheduledSpeechEvent::sort_nested_priority(const ScheduledSpeechEvent* lhs, const ScheduledSpeechEvent* rhs)
{
    if (lhs->priority == rhs->priority) {
        if (!(lhs->entry_time != rhs->entry_time))
            return lhs->frameindex < rhs->frameindex;
        return lhs->entry_time < rhs->entry_time;
    }
    return lhs->priority > rhs->priority;
}


void* Speech::ScheduledSpeechEvent::GetData(unsigned int* datasize)
{
    void* data = this + 1;
    if (datasize != 0) *datasize = sizeof(*this);
    return data;
}


unsigned char Speech::ScheduledSpeechEvent::ReserveSample()
{
    return curndx++;
}


void Speech::ScheduledSpeechEvent::AddSample(SpeechSampleData* sample, unsigned char specific_index)
{
    sample->Lock();
    if (specific_index != 0xFF) assoc_samples[specific_index] = sample;
    else assoc_samples[curndx++] = sample;
}


SlotPool* Speech::Cache::GetEventPool()
{
    return mEventPool;
}


#pragma inline_depth(0)
void Speech::ScheduledSpeechEvent::operator delete(void* memory)
{
    gSpeechCache.GetEventPool()->Free(memory);
}
#pragma inline_depth()


#pragma inline_depth(0)
void Speech::ScheduledSpeechEvent::operator delete(void* memory, std::size_t extra )
{
    gSpeechCache.GetEventPool()->Free(memory);
}
#pragma inline_depth()


void Speech::Cache::DebugPrints()
{

}

Speech::Cache gSpeechCache;
int SpeechMemoryPool = 3;
#pragma bss_seg(push, ".bss$SC1")
bool SPEECH_CACHE_STATS;
#pragma bss_seg(pop)
extern int IsSpeechEnabled;
extern void* NullPointer;
#pragma bss_seg(push, ".bss$SC2")
static int flushcount_lru;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC3")
static int flushcount_inactive_spkrs;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC4")
static int flushcount_all;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC5")
static int flushcount_uncached;
#pragma bss_seg(pop)
// R20 provisional name; native global 00992298 is initially zero.
#pragma bss_seg(push, ".bss$SC6")
int gSpeechCacheTraceUncached;
#pragma bss_seg(pop)


// PC 004BAA30 remains a single shared call from the cache eviction paths.
__declspec(noinline) void Speech::SpeechSampleData::Destruct(SpeechSampleData* data)
{
    data->~SpeechSampleData();
    gSpeechCache.Free(data);
}


Speech::SpeechSampleData* Speech::SpeechSampleData::Construct(SPCHType_SampleRequestData* data, unsigned int key, bool is_cached)
{
    const unsigned int bytes = (is_cached ? static_cast<unsigned int>(data->numBytes) : 0u) + 64u;
    void* memory = gSpeechCache.Alloc(static_cast<int>(bytes), key);
    if (!memory) return 0;
    return new (memory) SpeechSampleData(data, is_cached);
}


Speech::Cache::Cache()
    : mSpeakers(0), mCache(0), mCacheSize(0), mInitialMemFree(0), mIndex(0)
{

}


void Speech::Cache::Dump()
{
    if (mEventPool) bDeleteSlotPool(mEventPool);
    if (mCache) {
        bFree(mCache);
        bCloseMemoryPool(SpeechMemoryPool);
        mCache = 0;
        mCacheSize = 0;
    }
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData::Destruct(mIndex.mTable[index].Get());
        index = mIndex.GetNextValidIndex(index);
    }
    mIndex.Clear();
    if (mSpeakers) {
        mSpeakers->clear();
        delete mSpeakers;
    }
    mSpeakers = 0;
}


Speech::Cache::~Cache()
{
    Dump();
}


__declspec(noinline) void* Speech::Cache::Alloc(int size, unsigned int key )
{
    if (size <= bLargestMalloc(SpeechMemoryPool))
    {
        const int flags=0x1000 + (SpeechMemoryPool & 15);
        return bMalloc(size, flags);
    }
    if (SPEECH_CACHE_STATS) DebugPrintAllocations();
    return 0;
}


__declspec(noinline) void Speech::Cache::Free(void* memory)
{
    if (memory) bFree(memory);
}


unsigned long long Speech::Cache::CreateKey(int bank, int offset)
{
    unsigned long long x = static_cast<unsigned long long>(bank);
    unsigned long long y = static_cast<unsigned long long>(offset);
    x = (x | (x << 16)) & 0x0000ffff0000ffffULL;
    y = (y | (y << 16)) & 0x0000ffff0000ffffULL;
    x = (x | (x << 8)) & 0x00ff00ff00ff00ffULL;
    y = (y | (y << 8)) & 0x00ff00ff00ff00ffULL;
    x = (x | (x << 4)) & 0x0f0f0f0f0f0f0f0fULL;
    y = (y | (y << 4)) & 0x0f0f0f0f0f0f0f0fULL;
    x = (x | (x << 2)) & 0x3333333333333333ULL;
    y = (y | (y << 2)) & 0x3333333333333333ULL;
    x = (x | (x << 1)) & 0x5555555555555555ULL;
    y = (y | (y << 1)) & 0x5555555555555555ULL;
    return x | (y << 1);
}


bool Speech::Cache::IsCached(SPCHType_SampleRequestData* data, bool check_preparedness)
{
    if (!IsSpeechEnabled) return false;
    SpeechSampleData* sample = mIndex.Find(CreateKey(data->bankNum, data->sampleOffset));
    if (!sample) return false;
    return check_preparedness ? sample->ready : true;
}


Speech::SpeechSampleData* Speech::Cache::GetSample(Module* module , SPCHType_SampleRequestData* data)
{
    SpeechSampleData* sample = mIndex.Find(CreateKey(data->bankNum, data->sampleOffset));
    if (sample && sample->size == static_cast<unsigned int>(data->numBytes) && sample->ready) {
        ++sample->age;
        sample->t_req = WorldTimer;
        sample->t_play = Timer(0);
        sample->Lock();
    }
    return sample;
}


Speech::SpeechSampleData* Speech::Cache::GetUncached(Module* module, SPCHType_SampleRequestData* data)
{
    const unsigned long long key = CreateKey(data->bankNum, data->sampleOffset);
    SpeechSampleData* sample = mIndex.Find(key);
    if (!sample) {
        sample = MakeSpaceFor(data, false);
        sample->cached = false;
        sample->ready = true;
        sample->t_req = WorldTimer;
        sample->t_play = Timer(0);
        sample->Unlock();
        sample->dataoffset = module->GetBankOffset(data->bankNum) + data->sampleOffset;
        mIndex.Add(key, sample);
    }
    return sample;
}


void Speech::Cache::LoadedSampleDataCB(int parameter, int error_status )
{
    SpeechLoadCBData* callback = reinterpret_cast<SpeechLoadCBData*>(static_cast<unsigned int>(parameter));
    callback->data->ready = true;
    ++callback->data->age;
    callback->data->t_load = WorldTimer;
    delete callback;
}


Speech::SpeechSampleData* Speech::Cache::MakeSpaceFor(SPCHType_SampleRequestData* data, bool cached)
{
    short attempt = 0;
    const unsigned int key = Manager::GetHashIDMap().GetHash(static_cast<SPCHType_1_EventID>(data->eventSpec.eventID));
    SpeechSampleData* sample = 0;
    unsigned int highwater = static_cast<unsigned int>(static_cast<float>(mIndex.Capacity()) * 0.98f);
    if (mIndex.Size() <= highwater) sample = SpeechSampleData::Construct(data, key, cached);
    while (!sample && attempt >= 0) {
        switch (attempt) {
        case 0: FlushUncached(); break;
        case 1: FlushInactiveSpeakers(); break;
        case 2: FlushLRU(); break;
        case 3: FlushAllUnlocked(); break;
        default: attempt = -1; break;
        }
        if (attempt >= 0) {
            ++attempt;
            highwater = static_cast<unsigned int>(static_cast<float>(mIndex.Capacity()) * 0.98f);
            if (mIndex.Size() <= highwater) sample = SpeechSampleData::Construct(data, key, cached);
        }
    }
    return sample;
}


void Speech::Cache::TossSample(SpeechSampleData* data)
{
    if (SPEECH_CACHE_STATS) {
        Attrib::Gen::speech event(Manager::GetHashIDMap().GetHash(data->eventID), 0, 0);
    }
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData* sample = mIndex.mTable[index].Get();
        if (sample == data && !sample->lock) {
            SpeechSampleData::Destruct(sample);
            mIndex.RemoveIndex(index);
            if (SPEECH_CACHE_STATS) {
                Attrib::Gen::speech event(Manager::GetHashIDMap().GetHash(data->eventID), 0, 0);
            }
            break;
        }
        index = mIndex.GetNextValidIndex(index);
    }
}


void Speech::Cache::FlushLRU()
{
    bLargestMalloc(SpeechMemoryPool);
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData* sample = mIndex.mTable[index].Get();
        if (!sample->lock && sample->ready && sample->cached && sample->age < 2) {
            SpeechSampleData::Destruct(sample);
            mIndex.RemoveIndex(index);
        }
        index = mIndex.GetNextValidIndex(index);
    }
    bLargestMalloc(SpeechMemoryPool);
    ++flushcount_lru;
}


void Speech::Cache::FlushAllUnlocked()
{
    bLargestMalloc(SpeechMemoryPool);
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData* sample = mIndex.mTable[index].Get();
        if (!sample->lock && sample->ready && sample->cached) {
            SpeechSampleData::Destruct(sample);
            mIndex.RemoveIndex(index);
        }
        index = mIndex.GetNextValidIndex(index);
    }
    bLargestMalloc(SpeechMemoryPool);
    ++flushcount_all;
}


void Speech::Cache::FlushInactiveSpeakers()
{
    bLargestMalloc(SpeechMemoryPool);
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData* sample = mIndex.mTable[index].Get();
        if (!sample->lock && sample->ready && sample->cached) {
            bool inactive = true;
            for (VoiceIDs::iterator speaker=mSpeakers->begin(); speaker!=mSpeakers->end(); ++speaker) {
                if (*speaker == sample->speakerID || sample->speakerID == 0xFFFF)
                    inactive = false;
            }
            if (inactive) {
                SpeechSampleData::Destruct(sample);
                mIndex.RemoveIndex(index);
            }
        }
        index = mIndex.GetNextValidIndex(index);
    }
    bLargestMalloc(SpeechMemoryPool);
    ++flushcount_inactive_spkrs;
}


void Speech::Cache::DebugPrintAllocations()
{
    bMemoryPrintAllocations(SpeechMemoryPool, 0, 0x7FFFFFFF);
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData* sample = mIndex.mTable[index].Get();
        Attrib::Gen::speech event(Manager::GetHashIDMap().GetHash(sample->eventID), 0, 0);
        index = mIndex.GetNextValidIndex(index);
    }
}


void* Speech::ScheduledSpeechEvent::operator new(std::size_t base_size , std::size_t extra )
{
    if (!gSpeechCache.GetEventPool()) return NullPointer;
    if (gSpeechCache.GetEventPool()) {
        SlotPool* pool = gSpeechCache.GetEventPool();
        if (pool->NumAllocatedSlots == pool->TotalNumSlots) return NullPointer;
    }
    return gSpeechCache.GetEventPool()->Malloc(1, 0);
}


Speech::ScheduledSpeechEvent::~ScheduledSpeechEvent()
{
    for (unsigned int index=0; index<7; ++index) {
        SpeechSampleData* sample = assoc_samples[index];
        if (sample && sample->lock == true) sample->Unlock();
        assoc_samples[index] = 0;
    }
    assoc_samples_prep = 0;
    curndx = 0;
    SampleReqList& requests = Manager::GetSampleRequests();
    if (requests.size() != 0) {
        for (SampleReqList::iterator item=requests.begin(); item!=requests.end();) {
            if (item->owner == this) item = requests.erase(item);
            else ++item;
        }
    }
}


void Speech::Cache::FlushUncached()
{
    unsigned int index = mIndex.GetNextValidIndex(0xffffffffu);
    while (mIndex.ValidIndex(index)) {
        SpeechSampleData* sample = mIndex.mTable[index].Get();
        if (!sample->lock && sample->ready && !sample->cached) {
            if (gSpeechCacheTraceUncached) {
                Attrib::Gen::speech event(Manager::GetHashIDMap().GetHash(sample->eventID), 0, 0);
            }
            SpeechSampleData::Destruct(sample);
            mIndex.RemoveIndex(index);
        }
        index = mIndex.GetNextValidIndex(index);
    }
    ++flushcount_uncached;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::Cache::NativeValidationHook()
{

}


Speech::SpeechSampleData* Speech::Cache::LoadSample(Module* module, SPCHType_SampleRequestData* data)
{
    // Native signed integer -> x87 comparison against the exact float 16384.
    if (static_cast<float>(data->numBytes) > 16384.0f)
        return 0;
    SpeechSampleData* sample = MakeSpaceFor(data, true);
    if (!sample)
        return 0;
    const unsigned long long key = CreateKey(data->bankNum, data->sampleOffset);
    mIndex.Add(key, sample);
    sample->dataoffset = module->GetBankOffset(data->bankNum) + data->sampleOffset;
    // The PC explicitly calls the global array allocator for these two pointers.
    // Default placement construction adds no initialization or null branch.
    static_assert(sizeof(SpeechLoadCBData) == 8, "Native callback contains two pointers");
    SpeechLoadCBData* callback = ::new (::operator new[](sizeof(SpeechLoadCBData))) SpeechLoadCBData;
    callback->data = sample;
    callback->object = module;
    const unsigned int offset = sample->dataoffset;
    const unsigned int bytes = sample->size;
    const char* filename = module->GetFilename();
    AddQueuedFile(sample->GetData(), filename, static_cast<int>(offset),
                  static_cast<int>(bytes), LoadedSampleDataCB,
                  static_cast<int>(reinterpret_cast<std::uintptr_t>(callback)), 0);
    return sample;
}

// PC 0070F500; complete allocation and fixed speech-index initialization.
void Speech::Cache::Init(int memsize)
{
    if (!IsSpeechEnabled || mCache) return;
    mCacheSize = memsize;
    mCache = bMalloc(memsize, 0);
    SpeechMemoryPool = bGetFreeMemoryPoolNum();
    bInitMemoryPool(SpeechMemoryPool, mCache, memsize, "Speech Cache Memory Pool");
    mSpeakers = new ("Speech Cache speaker list", 0) VoiceIDs;
    mEventPool = bNewSlotPool(128, 160, "CACHE: Speech Event slotpool", SpeechMemoryPool);
    mEventPool->Flags &= ~1u;
    mInitialMemFree = bCountFreeMemory(SpeechMemoryPool);
    mIndex.Reserve(100);
}
