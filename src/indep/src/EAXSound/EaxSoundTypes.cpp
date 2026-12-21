#include "../generated/attribsys/classes/speech.h"
#include "EAXSoundTypes.h"
#include "../../libs/support/utility/UTLSequencer.h"
#include <algorithm>

Sound::SongInfoList Songs;

namespace UTL {
template<> template<>
void Vector<Speech::SpeechEventPair, 16>::PcInsertSequenced<RepeatSequencer<const Speech::SpeechEventPair> >(
    Speech::SpeechEventPair* position, unsigned int count,
    RepeatSequencer<const Speech::SpeechEventPair>& sequencer);
template<> template<>
void Vector<Speech::HistoryPair, 16>::PcInsertSequenced<RepeatSequencer<const Speech::HistoryPair> >(
    Speech::HistoryPair* position, unsigned int count,
    RepeatSequencer<const Speech::HistoryPair>& sequencer);
}


void Speech::SpeechHashIDMap::Add(unsigned int hash, SPCHType_1_EventID id)
{
    SpeechEventPair pair;
    pair.hash = hash;
    pair.id = id;
    UTL::RepeatSequencer<const SpeechEventPair> sequencer(pair);
    SpeechEventPair* item = std::upper_bound(begin(), end(), pair);
    PcInsertSequenced(item, 1, sequencer);
}


SPCHType_1_EventID Speech::SpeechHashIDMap::GetID(unsigned int hash)
{
    const SpeechEventPair* finish = end();
    for (const SpeechEventPair* item=begin(); item!=finish; ++item) {
        if (item->hash == hash) return item->id;
    }
    return kSPCH1_EventID_MaxEventID;
}


unsigned int Speech::SpeechHashIDMap::GetHash(SPCHType_1_EventID id)
{
    SpeechEventPair pair;
    pair.hash = 0;
    pair.id = id;
    const unsigned int count = size();
    const SpeechEventPair* item = std::lower_bound(begin(), begin() + count, pair);
    if (item != begin() + count && item->id == id) return item->hash;
    return 0;
}


Speech::History* Speech::EventHistory::Find(SPCHType_1_EventID id)
{
    HistoryPair pair;
    pair.id = id;
    const unsigned int count = size();
    HistoryPair* item = std::lower_bound(begin(), begin() + count, pair);
    if (item != begin() + count && item->id == id) return &item->history;
    return 0;
}


int Speech::EventHistory::GetCount(SPCHType_1_EventID id)
{
    History* history = Find(id);
    return history ? history->count : -1;
}


Timer Speech::EventHistory::GetTime(SPCHType_1_EventID id)
{
    History* history = Find(id);
    return history ? history->time : Timer(0);
}


bool Speech::EventHistory::HasSaid(unsigned short speaker, SPCHType_1_EventID id)
{
    History* history = Find(id);
    if (!history || speaker >= 10) return false;
    return static_cast<bool>((history->speakers & (1u << speaker)));
}


unsigned short Speech::EventHistory::GetSpeakers(SPCHType_1_EventID id)
{
    History* history = Find(id);
    return history ? history->speakers : 0;
}


Speech::History* Speech::EventHistory::Touch(SPCHType_1_EventID id, unsigned short speaker)
{
    History* history = Find(id);
    if (history) history->Touch(speaker);
    return history;
}


void Speech::EventHistory::Reset()
{
    for (HistoryPair* item=begin(); item!=end(); ++item) {
        item->history.count = 0;
        item->history.time = Timer(0);
        item->history.speakers = 0;
    }
}


void Speech::EventHistory::Init()
{
    const Attrib::Class* events = Attrib::Database::Get()->GetClass(Attrib::Gen::speech::ClassKey());
    unsigned int key = events->GetFirstCollection();
    while (key) {
        HistoryPair pair;
        Attrib::Gen::speech event(key, 0, 0);
        pair.id = event.SpeechID();
        UTL::RepeatSequencer<const HistoryPair> sequencer(pair);
        HistoryPair* item = std::upper_bound(begin(), end(), pair);
        PcInsertSequenced(item, 1, sequencer);
        key = events->GetNextCollection(key);
    }
    Reset();
}


void Speech::copMap::Add(HSIMABLE__* handle, EAXCop* cop)
{
    copPair pair;
    pair.hsimable = handle;
    pair.cop = cop;
    iterator item = std::upper_bound(begin(), end(), pair);
    insert(item, pair);
}


EAXCop* Speech::copMap::Find(HSIMABLE__* handle) const
{
    copPair pair;
    pair.hsimable = handle;
    pair.cop = 0;
    const_iterator finish = end();
    const_iterator item = std::lower_bound(begin(), finish, pair);
    if (item != finish && item->hsimable == handle) return item->cop;
    return 0;
}


EAXCop* Speech::copMap::Remove(HSIMABLE__* handle)
{
    EAXCop* result = 0;
    copPair pair;
    pair.hsimable = handle;
    pair.cop = 0;
    iterator finish = end();
    iterator item = std::lower_bound(begin(), finish, pair);
    if (item != finish && item->hsimable == handle) {
        result = item->cop;
        erase(item);
    }
    return result;
}


void Speech::copMap::ModifyHandle(HSIMABLE__* handle, HSIMABLE__* newHandle)
{
    for (iterator item=begin(); item!=end(); ++item) {
        if (item->hsimable == handle) {
            item->hsimable = newHandle;
            break;
        }
    }
    std::sort(begin(), end());
}

// Complete PC 004C0EC0..004C0FEE. The original worker name is unconfirmed.
// This concrete 8-byte element body does not assert nontrivial generic semantics.
namespace UTL {
template<> template<>
void Vector<Speech::SpeechEventPair, 16>::PcInsertSequenced<RepeatSequencer<const Speech::SpeechEventPair> >(
    Speech::SpeechEventPair* position, unsigned int count,
    RepeatSequencer<const Speech::SpeechEventPair>& sequencer)
{
    Speech::SpeechEventPair* oldBuffer = mBegin;
    unsigned int oldSize = mSize;
    unsigned int oldCapacity = mCapacity;
    unsigned int iPos = static_cast<unsigned int>(position - mBegin);
    unsigned int newSize = oldSize + count;
    if (newSize > oldCapacity)
    {
        OnGrowRequest(newSize);
        oldSize = mSize;
        oldCapacity = mCapacity;
        iPos = static_cast<unsigned int>(position - mBegin);
        newSize = oldSize + count;
        if (newSize > oldCapacity)
        {
            mBegin = AllocVectorSpace(newSize, 16);
            mCapacity = newSize;
        }
    }
    mSize = newSize;
    if (oldBuffer != mBegin)
    {
        for (unsigned int ii = 0; ii < iPos; ++ii)
        {
            Speech::SpeechEventPair* place = mBegin + ii;
            if (place)
                new (place) Speech::SpeechEventPair(oldBuffer[ii]);
        }
    }
    for (unsigned int ii = 0; ii < oldSize - iPos; ++ii)
    {
        Speech::SpeechEventPair* place = mBegin + newSize - ii - 1;
        if (place)
            new (place) Speech::SpeechEventPair(oldBuffer[oldSize - ii - 1]);
    }
    for (unsigned int ii = 0; ii < count; ++ii)
    {
        Speech::SpeechEventPair* place = mBegin + iPos + ii;
        if (place)
            new (place) Speech::SpeechEventPair(sequencer());
    }
    if (oldBuffer && oldBuffer != mBegin)
        FreeVectorSpace(oldBuffer, oldCapacity);
}

// The native history specialization copies twelve-byte records. It preserves
// the same allocation and placement sequence as the event-pair specialization.
template<> template<>
void Vector<Speech::HistoryPair, 16>::PcInsertSequenced<RepeatSequencer<const Speech::HistoryPair> >(
    Speech::HistoryPair* position, unsigned int count,
    RepeatSequencer<const Speech::HistoryPair>& sequencer)
{
    Speech::HistoryPair* oldBuffer = mBegin;
    unsigned int oldSize = mSize;
    unsigned int oldCapacity = mCapacity;
    unsigned int iPos = static_cast<unsigned int>(position - mBegin);
    unsigned int newSize = oldSize + count;
    if (newSize > oldCapacity)
    {
        OnGrowRequest(newSize);
        oldSize = mSize;
        oldCapacity = mCapacity;
        iPos = static_cast<unsigned int>(position - mBegin);
        newSize = oldSize + count;
        if (newSize > oldCapacity)
        {
            mBegin = AllocVectorSpace(newSize, 16);
            mCapacity = newSize;
        }
    }
    mSize = newSize;
    if (oldBuffer != mBegin)
    {
        for (unsigned int ii = 0; ii < iPos; ++ii)
        {
            Speech::HistoryPair* place = mBegin + ii;
            if (place)
                new (place) Speech::HistoryPair(oldBuffer[ii]);
        }
    }
    for (unsigned int ii = 0; ii < oldSize - iPos; ++ii)
    {
        Speech::HistoryPair* place = mBegin + newSize - ii - 1;
        if (place)
            new (place) Speech::HistoryPair(oldBuffer[oldSize - ii - 1]);
    }
    for (unsigned int ii = 0; ii < count; ++ii)
    {
        Speech::HistoryPair* place = mBegin + iPos + ii;
        if (place)
            new (place) Speech::HistoryPair(sequencer());
    }
    if (oldBuffer && oldBuffer != mBegin)
        FreeVectorSpace(oldBuffer, oldCapacity);
}
}
