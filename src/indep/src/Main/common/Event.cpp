#include "../../Identifiers/EngineLimits.hpp"
#include "../Event.h"
#include "../../../bware/inc/bware.hpp"
#include "../../../libs/support/miscellaneous/CARP.h"
#include "../../misc/Hermes.h"
#include <cstring>

extern const unsigned int gEventKeyOrderTable[];
extern void (*gMakeEventCallbacks[])(const void*);

#pragma bss_seg(push, ".bss$763")
static char* gMemoryBuffer;
#pragma bss_seg(pop)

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

void EventManager::Init()
{
    gMemoryBuffer = static_cast<char*>(bMalloc(EVENT_MEMORY_BUFFER_BYTES, 0));
    gCreationPoint = gMemoryBuffer;
    gDeletionPoint = gMemoryBuffer;
    gHighWaterMem = 0;
}

void EventManager::Shutdown()
{
    bFree(gMemoryBuffer);
    gMemoryBuffer = 0;
    gCreationPoint = 0;
    gDeletionPoint = 0;
}

void EventManager::Reset()
{
    gCreationPoint = gMemoryBuffer;
    gDeletionPoint = gMemoryBuffer;
    gHighWaterMem = 0;
}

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

void EventManager::AbortCurrentEventList()
{
    fgHaltCurrentList = true;
}

bool EventManager::EventsQueued()
{
    return gDeletionPoint < gCreationPoint;
}

void* Event::operator new(std::size_t size)
{
    return Event::operator new(size, gCreationPoint);
}

void Event::operator delete(void* mem, int eventSize)
{
    Event::operator delete(mem, static_cast<std::size_t>(eventSize));
}

template<class T> static unsigned int GetEmbeddedObjectSize(T* ptr);

template<> unsigned int GetEmbeddedObjectSize<const char>(const char* ptr)
{
    return static_cast<unsigned int>(bStrLen(ptr)) + 1U;
}

template<> unsigned int GetEmbeddedObjectSize<Hermes::Message>(Hermes::Message* ptr)
{
    return ptr->GetSize();
}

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
