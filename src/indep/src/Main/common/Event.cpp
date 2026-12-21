#include "../Event.h"
#include "../../../bware/inc/bware.hpp"
#include "../../../libs/support/miscellaneous/CARP.h"
#include "../../misc/Hermes.h"
#include <cstring>

extern const unsigned int gEventKeyOrderTable[];
extern void (*gMakeEventCallbacks[])(const void*);

// Original static names: PS2 debug strings 0x03A1CE9F..0x03A1CEDA.
// Corresponding PC BSS 0x0092038C, 0x00920390, 0x00920394, 0x00920398.
#pragma bss_seg(push, ".bss$763")
static char* gMemoryBuffer;
#pragma bss_seg(pop)
// Current native consumers reuse this single original cell across owners.
char* gCreationPoint;
#pragma bss_seg(push, ".bss$764")
char* gDeletionPoint;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$765")
static unsigned int gHighWaterMem;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A20")
Event* EventManager::fgCurrentEvent;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$766")
bool EventManager::fgHaltCurrentList;
#pragma bss_seg(pop)

// PC 0x00633EC0; PS2 procedure 0x01251560.
void EventManager::Init()
{
    gMemoryBuffer = static_cast<char*>(bMalloc(0x40000, 0));
    gCreationPoint = gMemoryBuffer;
    gDeletionPoint = gMemoryBuffer;
    gHighWaterMem = 0;
}

// PC 0x00627340; PS2 procedure 0x0125165C.
void EventManager::Shutdown()
{
    bFree(gMemoryBuffer);
    gMemoryBuffer = 0;
    gCreationPoint = 0;
    gDeletionPoint = 0;
}

// PC 0x00627360; PS2 procedure 0x01251704.
void EventManager::Reset()
{
    gCreationPoint = gMemoryBuffer;
    gDeletionPoint = gMemoryBuffer;
    gHighWaterMem = 0;
}

// PC 0x00633EF0; PS2 procedure 0x012517AC.
void EventManager::RunEvents()
{
    while (gDeletionPoint < gCreationPoint)
    {
        fgCurrentEvent = reinterpret_cast<Event*>(gDeletionPoint);
        delete fgCurrentEvent;
        fgCurrentEvent = 0;
    }
    gCreationPoint = gMemoryBuffer;
    gDeletionPoint = gMemoryBuffer;
}

// PC 0x00633F40; PS2 procedure 0x01251914.
void EventManager::FireEventList(const CARP::EventList* eventList, bool verbose )
{
    const bool savedHalt = fgHaltCurrentList;
    fgHaltCurrentList = false;
    const CARP::EventStaticData* event = reinterpret_cast<const CARP::EventStaticData*>(eventList + 1);
    for (unsigned int i = 0; i < eventList->fNumEvents && !fgHaltCurrentList; ++event, ++i)
    {
        unsigned int index = 0;
        do {
            const unsigned int key = gEventKeyOrderTable[index];
            if (key == event->fEventID)
                break;
            index = 2u * index + 1u + static_cast<unsigned int>(key < event->fEventID);
        } while (index < 161u);
        void (*callback)(const void*) = index < 161u ? gMakeEventCallbacks[index] : 0;
        if (callback)
            callback(reinterpret_cast<const char*>(event) + event->fDataOffset);
    }
    fgHaltCurrentList = savedHalt;
}

// PC 0x00633FC0; PS2 procedure 0x01251BE4.
void EventManager::FireOneEvent(const CARP::EventList* eventList, unsigned int eventToFire, bool verbose )
{
    const CARP::EventStaticData* event = reinterpret_cast<const CARP::EventStaticData*>(eventList + 1);
    for (unsigned int i = 0; i < eventList->fNumEvents; ++event, ++i)
    {
        if (i == eventToFire)
        {
            unsigned int index = 0;
            do {
                const unsigned int key = gEventKeyOrderTable[index];
                if (key == event->fEventID)
                    break;
                index = 2u * index + 1u + static_cast<unsigned int>(key < event->fEventID);
            } while (index < 161u);
            void (*callback)(const void*) = index < 161u ? gMakeEventCallbacks[index] : 0;
            if (callback)
                callback(reinterpret_cast<const char*>(event) + event->fDataOffset);
            return;
        }
    }
}

// PC 0x00627380; PS2 procedure 0x01251E9C.
bool EventManager::ListHasEvent(const CARP::EventList* eventList, unsigned int eventID, const CARP::EventStaticData** foundEvent)
{
    const CARP::EventStaticData* event = reinterpret_cast<const CARP::EventStaticData*>(eventList + 1);
    for (unsigned int i = 0; i < eventList->fNumEvents; ++event, ++i)
    {
        if (eventID == event->fEventID)
        {
            if (foundEvent)
                *foundEvent = event;
            return true;
        }
    }
    return false;
}

// PC 0x006273C0; PS2 procedure 0x01252058.
void EventManager::AbortCurrentEventList()
{
    fgHaltCurrentList = true;
}

// PC 0x006273D0; PS2 procedure 0x012520C4.
bool EventManager::EventsQueued()
{
    return gDeletionPoint < gCreationPoint;
}

// PC 0x00627400; PS2 procedure 0x01252268.
void* Event::operator new(std::size_t size)
{
    return Event::operator new(size, gCreationPoint);
}

void Event::operator delete(void* mem, int eventSize)
{
    Event::operator delete(mem, static_cast<std::size_t>(eventSize));
}

template<class T> static unsigned int GetEmbeddedObjectSize(T* ptr);

// PC 0x006273E0; PS2 procedure 0x01252130.
template<> unsigned int GetEmbeddedObjectSize<const char>(const char* ptr)
{
    return static_cast<unsigned int>(bStrLen(ptr)) + 1U;
}

// PC 0x006273F0; PS2 procedure 0x0125219C.
template<> unsigned int GetEmbeddedObjectSize<Hermes::Message>(Hermes::Message* ptr)
{
    return ptr->GetSize();
}

// PC 0x00629A90; PS2 procedure 0x0127A738.
template<class T> T* EventManager::EmbedField(Event* event, T* ptr)
{
    if (!ptr)
        return 0;
    T* copy = reinterpret_cast<T*>(gCreationPoint);
    unsigned int size = GetEmbeddedObjectSize(ptr);
    std::memcpy(const_cast<void*>(static_cast<const void*>(copy)), ptr, size);
    size = (size + 15U) & ~15U;
    event->fEventSize += size;
    gCreationPoint += size;
    return copy;
}

template const char* EventManager::EmbedField<const char>(Event*, const char*);
template Hermes::Message* EventManager::EmbedField<Hermes::Message>(Event*, Hermes::Message*);
