#include "EventManager.hpp"
#include "VisibleSection.hpp"
#include "bChunk.hpp"
#include "bFunk.hpp"
#include "../../bware/inc/bware.hpp"
#include <cmath>
#include <cstring>
// Original CPP-local class, FDR29 raw017916D4; no invented virtual methods.
class emEventHandler : public bTNode<emEventHandler>
{
public:
    EVENT_HANDLER_FUNC HandlerFunction;
    unsigned int StreamMask;
    int ReferenceCount;
    float TotalTime;
    static void* operator new(unsigned int) { return bOMalloc(EventHandlerSlotPool); }
    static void operator delete(void* ptr) { bFree(EventHandlerSlotPool,ptr); }
};
// Original globals FDR29 raw017916EC..01791788, independently bound by PC consumers.
#pragma bss_seg(".bss$517")
int EventManagerStats[5];
#pragma bss_seg()
emEvent* TriggerEventArray[41];
#pragma bss_seg(".bss$538")
SlotPool* EventSlotPool;
#pragma bss_seg()
#pragma bss_seg(".bss$539")
SlotPool* EventHandlerSlotPool;
#pragma bss_seg()
bTList<EventTriggerPack> EmptyEventTriggerPackList,EventTriggerPackList;
#pragma bss_seg(push, ".bss$X08")
bTList<emEventHandler> EventHandlerList;
#pragma bss_seg(pop)
bTList<emEvent> MasterEventQueue;
bTList<emEvent>* CurrentEventQueue=&MasterEventQueue;
#pragma bss_seg(".bss$540")
emEvent* CurrentlyHandlingEvent;
#pragma bss_seg()

// PC00725700.
void emEventManagerInit()
{
    EventSlotPool=bNewSlotPool(36,60,"EventSlotPool",0);
    EventHandlerSlotPool=bNewSlotPool(24,20,"EventHandlerSlotPool",0);
}
// PC0072B130; PC retains the original named tree SwapEndian call, an independent empty native body.
int LoaderEventManager(bChunk* bchunk)
{
    if (bchunk->ID!=0x80036000u) return 0;
    EventTriggerPack* trigger_pack=0;
    bChunk* chunk=bchunk->GetFirstChunk();
    bChunk* last_chunk=bchunk->GetLastChunk();
    for (;chunk!=last_chunk;chunk=chunk->GetNext()) {
        switch (chunk->ID) {
        case 0x36001u:
            trigger_pack=reinterpret_cast<EventTriggerPack*>(chunk->GetAlignedData(16));
            if (trigger_pack->Version!=2) return 1;
            TheVisibleSectionManager.AllocateUserInfo(trigger_pack->ScenerySectionNumber)->pEventTriggerPack=trigger_pack;
            break;
        case 0x36002u:
            if (trigger_pack) {
                trigger_pack->EventTree=reinterpret_cast<vAABBTree*>(chunk->GetAlignedData(16));
                trigger_pack->EventTree->NodeArray=reinterpret_cast<vAABB*>(trigger_pack->EventTree+1);
                if (!trigger_pack->EndianSwapped) trigger_pack->EventTree->SwapEndian();
            }
            break;
        case 0x36003u:
            if (trigger_pack) trigger_pack->EventTriggerArray=reinterpret_cast<EventTrigger*>(chunk->GetAlignedData(16));
            break;
        }
    }
    trigger_pack->EndianSwapped=1;
    if (trigger_pack->NumEventTriggers && trigger_pack->EventTree && trigger_pack->EventTriggerArray)
        EventTriggerPackList.AddTail(trigger_pack);
    else EmptyEventTriggerPackList.AddTail(trigger_pack);
    return 1;
}
// PC0072B220. Original PC loop has no chunk advancement when the first record is not aheader.
int UnloaderEventManager(bChunk* bchunk)
{
    if (bchunk->ID!=0x80036000u) return 0;
    bChunk* chunk=bchunk->GetFirstChunk();
    bChunk* last_chunk=bchunk->GetLastChunk();
    while (chunk!=last_chunk) {
        if (chunk->ID==0x36001u) {
            EventTriggerPack* trigger_pack=reinterpret_cast<EventTriggerPack*>(chunk->GetAlignedData(16));
            if (trigger_pack->Version==2) trigger_pack->Remove();
            TheVisibleSectionManager.GetUserInfo(trigger_pack->ScenerySectionNumber)->pEventTriggerPack=0;
            TheVisibleSectionManager.UnallocateUserInfo(trigger_pack->ScenerySectionNumber);
            break;
        }
    }
    return 1;
}
// PC0072CC80, independently called by native client004B9BB0.
int emAddHandler(EVENT_HANDLER_FUNC function,unsigned int stream_mask)
{
    if (!function || !stream_mask) return 0;
    for (emEventHandler* handler=EventHandlerList.GetHead();handler!=EventHandlerList.EndOfList();handler=handler->GetNext())
        if (handler->HandlerFunction==function) { ++handler->ReferenceCount;return 1; }
    // Default initialization deliberately leaves TotalTime untouched, as native.
    emEventHandler* handler=new emEventHandler;
    if (!handler) return 0;
    handler->HandlerFunction=function;
    handler->StreamMask=stream_mask;
    handler->ReferenceCount=1;
    EventHandlerList.AddTail(handler);
    ++EventManagerStats[1];
    if (EventManagerStats[1]>EventManagerStats[4]) EventManagerStats[4]=EventManagerStats[1];
    return 1;
}
// PC0072E030, independently called by nativeclient004B9C30.
void emRemoveHandler(EVENT_HANDLER_FUNC function)
{
    for (emEventHandler* handler=EventHandlerList.GetHead();handler!=EventHandlerList.EndOfList();handler=handler->GetNext()) {
        if (handler->HandlerFunction==function) {
            if (--handler->ReferenceCount==0) {
                handler->Remove();
                delete handler;
                --EventManagerStats[1];
            }
            return;
        }
    }
}
// PC0072CD40, live call fromtrigger query0072CE9B.
emEvent* emAddEvent(EVENT_ID event_id)
{
    emEvent* event=new emEvent;
    if (!event) return 0;
    std::memset(event,0,sizeof(emEvent));
    event->ReferenceCount=0;
    event->ID=event_id;
    CurrentEventQueue->AddTail(event);
    ++EventManagerStats[0];
    return event;
}
// PC0072E0C0. Existing original bTList destructor selects event class pool delete.
void emProcessAllEvents()
{
    bTList<emEvent> temp_event_queue;
    bTList<emEvent> locked_event_queue;
    CurrentEventQueue=&temp_event_queue;
    emEvent* event=MasterEventQueue.GetHead();
    while (event!=MasterEventQueue.EndOfList()) {
        emEvent* next_event=event->GetNext();
        unsigned int event_id=event->ID;
        CurrentlyHandlingEvent=event;
        for (emEventHandler* handler=EventHandlerList.GetHead();handler!=EventHandlerList.EndOfList();handler=handler->GetNext()) {
            if (event_id&handler->StreamMask) {
                unsigned int start_time=bGetTicker();
                handler->HandlerFunction(event);
                handler->TotalTime+=bGetTickerDifference(start_time,bGetTicker());
            }
        }
        CurrentlyHandlingEvent=0;
        event->Remove();
        if (event->ReferenceCount==0) delete event;
        else locked_event_queue.AddTail(event);
        event=next_event;
    }
    while (!locked_event_queue.IsEmpty()) MasterEventQueue.AddTail(locked_event_queue.RemoveHead());
    while (!temp_event_queue.IsEmpty()) MasterEventQueue.AddTail(temp_event_queue.RemoveHead());
    CurrentEventQueue=&MasterEventQueue;
}
// PC0072CDC0. Distance compare uses unrounded x87 z/y/x term order; allocation null remains unchecked.
emEvent** emTriggerEventsInSection(bVector3* position,int section_number)
{
    emEvent** current_event=TriggerEventArray;
    emEvent** sentinel_event=TriggerEventArray+40;
    float x=position->x,y=position->y,z=position->z;
    VisibleSectionUserInfo* user_info=TheVisibleSectionManager.GetUserInfo(section_number);
    if (user_info && user_info->pEventTriggerPack) {
        EventTriggerPack* trigger_pack=user_info->pEventTriggerPack;
        vAABB* aabb=trigger_pack->EventTree->QueryLeaf(x,y,z);
        if (aabb) {
            EventTrigger* root_event=trigger_pack->EventTriggerArray;
            int num_hits=-aabb->NumChildren;
            for (int i=0;i<num_hits && current_event<sentinel_event;++i) {
                EventTrigger* event=root_event+aabb->ChildrenIndicies[i];
                long double dx=std::fabs(static_cast<long double>(x)-event->PositionX);
                long double dy=std::fabs(static_cast<long double>(y)-event->PositionY);
                long double dz=std::fabs(static_cast<long double>(z)-event->PositionZ);
                long double r2=event->GetRadius();
                long double dist2=(dz*dz+dy*dy)+dx*dx;
                r2*=event->GetRadius();
                if (dist2<r2) {
                    emEvent* new_event=emAddEvent(static_cast<EVENT_ID>(event->GetEventID()));
                    new_event->pEventTrigger=event;
                    *current_event++=new_event;
                }
            }
        }
    }
    if (current_event==TriggerEventArray) return 0;
    *current_event=0;
    return TriggerEventArray;
}

// R26, PC00725730: the native close leaves both pool globals unchanged.
void emEventManagerClose()
{
    if (EventSlotPool)
        bDeleteSlotPool(EventSlotPool);
    if (EventHandlerSlotPool)
        bDeleteSlotPool(EventHandlerSlotPool);
}

// R26, PC00725760/00725770: native INC/DEC wrap at 32 bits.
void emLockEvent(emEvent* event)
{
    event->ReferenceCount = static_cast<int>(
        static_cast<unsigned int>(event->ReferenceCount) + 1u);
}

void emUnlockEvent(emEvent* event)
{
    event->ReferenceCount = static_cast<int>(
        static_cast<unsigned int>(event->ReferenceCount) - 1u);
}

// R26, PC0072E080: the currently dispatched event cannot be removed here.
void emRemoveEvent(emEvent* event)
{
    if (event != CurrentlyHandlingEvent) {
        event->Remove();
        delete event;
        EventManagerStats[0] = static_cast<int>(
            static_cast<unsigned int>(EventManagerStats[0]) - 1u);
    }
}
