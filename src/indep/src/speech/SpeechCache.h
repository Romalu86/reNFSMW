#pragma once
#include <algorithm>
#include "../../tools/attribsys/runtime/vechashmap64.h"
#include "../eaxsound/EAXSoundTypes.h"
#include "../eaxsound/AudioMemBase.hpp"
#include "../../libs/support/utility/UStandard.h"
#include "../../bware/inc/bSlotPool.hpp"
namespace Speech {
struct TablePolicy_FixedAudio {
    static void* Alloc(std::size_t bytes);
    static void Free(void* memory, std::size_t bytes);
    static unsigned int TableSize(unsigned int entries);
    static unsigned int GrowRequest(unsigned int entries, bool collisionoverflow);
    static unsigned int KeyIndex(unsigned long long key, unsigned int tableSize, unsigned int keyShift);
    static unsigned int WrapIndex(unsigned int index, unsigned int tableSize, unsigned int keyShift);
};
class SpchSampleMap : public VecHashMap64<SpeechSampleData, TablePolicy_FixedAudio, false, 100>, public AudioMemBase {
public:
    SpchSampleMap(unsigned int reserve);
    ~SpchSampleMap() ;
};
class Cache : public AudioMemBase {
public:
    typedef UTL::Std::list<int, _type_list> VoiceIDs;
    Cache();
    ~Cache() ;
    void Init(int memsize);
    void Dump();
    static void LoadedSampleDataCB(int parameter, int error_status);
    unsigned long long CreateKey(int bank, int offset);
    bool IsCached(SPCHType_SampleRequestData* data, bool check_preparedness);
    SpeechSampleData* GetSample(Module* module, SPCHType_SampleRequestData* data);
    SpeechSampleData* GetUncached(Module* module, SPCHType_SampleRequestData* data);
    SpeechSampleData* LoadSample(Module* module, SPCHType_SampleRequestData* data);
    SpeechSampleData* MakeSpaceFor(SPCHType_SampleRequestData* data, bool cached);
    void TossSample(SpeechSampleData* data);
    void DebugPrintAllocations();
    void AddSpeaker(int speaker);
    void RemoveSpeaker(int speaker);
    SlotPool* GetEventPool();
    void* Alloc(int size, unsigned int key);
    void Free(void* memory);
    void DebugPrints();
    void NativeValidationHook();
private:
    void FlushLRU();
    void FlushAllUnlocked();
    void FlushInactiveSpeakers();
    void FlushUncached();
    VoiceIDs* mSpeakers;
    void* mCache;
    int mCacheSize;
    int mInitialMemFree;
    SlotPool* mEventPool;
    SpchSampleMap mIndex;
};
}
extern Speech::Cache gSpeechCache;


inline Speech::SpchSampleMap::SpchSampleMap(unsigned int reserve)
    : VecHashMap64<SpeechSampleData, TablePolicy_FixedAudio, false, 100>(reserve)
{

}


inline Speech::SpchSampleMap::~SpchSampleMap()
{

}


inline void Speech::Cache::AddSpeaker(int speaker)
{
    VoiceIDs* speakers = mSpeakers;
    if (!speakers) return;
    for (VoiceIDs::const_iterator item=speakers->begin(); item!=speakers->end(); ++item) {
        if (*item == speaker) return;
    }
    speakers->push_back(speaker);
}


inline void* Speech::TablePolicy_FixedAudio::Alloc(std::size_t bytes)
{
    return gAudioMemoryManager.AllocateMemory(static_cast<int>(bytes), "SpeechSampleMap node", false);
}


inline void Speech::TablePolicy_FixedAudio::Free(void* memory, std::size_t bytes )
{
    gAudioMemoryManager.FreeMemory(memory);
}

// PC 00708B81..00708B89 and0070B2D9..0070B2E4 retain the previous capacity
// for both a full table and excessive collisions.
inline unsigned int Speech::TablePolicy_FixedAudio::GrowRequest(unsigned int entries, bool collisionoverflow )
{
    return entries;
}


inline void Speech::Cache::RemoveSpeaker(int speaker)
{
    if (!mSpeakers) return;
    VoiceIDs::iterator finish = std::remove(mSpeakers->begin(), mSpeakers->end(), speaker);
    if (finish != mSpeakers->end()) mSpeakers->erase(finish, mSpeakers->end());
}
