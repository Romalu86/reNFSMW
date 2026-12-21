#pragma once
#include "bList.hpp"
#include "bSlotPool.hpp"
#include "bMath.hpp"
// Original volume types are declared in this proved original consumer.

// Original type00C4D6A8; PC Create reads the four named leading floats.
struct vSphere
{
    float PositionX,PositionY,PositionZ,Radius;
    unsigned short ParentIndex;
    short ChildrenIndicies[7];
};
// Original FDR29 records017916B0/017916BC. PC fields and node stride are48 bytes.
struct vAABB
{
    float PositionX,PositionY,PositionZ;
    short ParentIndex,NumChildren;
    float ExtentX,ExtentY,ExtentZ;
    short ChildrenIndicies[10];
    void Empty();
    void Create(bVector3*,bVector3*);
    void Create(vSphere*);
    float GetVolume();
    int Contains(float,float,float);
    int Encloses(vAABB*);
    int Intersects(vAABB*);
};
class vAABBTree
{
public:
    vAABB* NodeArray;
    short NumLeafNodes,NumParentNodes,TotalNodes,Depth;
    int pad1;
    void SwapEndian();
    vAABB* QueryLeaf(float,float,float);
private:
    vAABB* QueryLeafHelper(vAABB*,float,float,float);
};

class bChunk;
class Car;
// Exact original EVENT_ID spelling/values FDR29 raw01791668.
enum EVENT_ID {
    TRIGGER_EVENT_CAR_ON_FERN=65539,TRIGGER_EVENT_VIEW_DRIVING_LINE=65541,
    TRIGGER_EVENT_ACTIVATE_TRAIN=65542,TRIGGER_EVENT_SOUND=65543,
    TRIGGER_EVENT_GUIDE_ARROW=65544,TRIGGER_EVENT_ACTIVATE_PLANE=65545,
    TRIGGER_EVENT_INITIATE_PURSUIT=131072,TRIGGER_EVENT_CALL_FOR_BACKUP=131073,
    TRIGGER_EVENT_CALL_FOR_ROADBLOCK=131074,TRIGGER_EVENT_STRATEGY_INITIATE=131075,
    TRIGGER_EVENT_COLLISION=131076,TRIGGER_EVENT_ANNOUNCE_ARREST=131077,
    TRIGGER_EVENT_STRATEGY_OUTCOME=131078,TRIGGER_EVENT_ROADBLOCK_UPDATE=131079,
    TRIGGER_EVENT_CANCEL_PURSUIT=131080,TRIGGER_EVENT_START_SIREN=262144,
    TRIGGER_EVENT_STOP_SIREN=262145
};
struct EventTrigger
{
    unsigned int NameHash,EventID,Parameter;
    int TrackDirectionMask;
    float PositionX,PositionY,PositionZ,Radius;
    // Own header28/30 and native trigger-query consumer.
    unsigned int GetEventID() { return EventID; }
    float GetRadius() { return Radius; }
};
struct EventTriggerPack : public bTNode<EventTriggerPack>
{
    int Version,ScenerySectionNumber,NumEventTriggers,EndianSwapped;
    vAABBTree* EventTree;
    EventTrigger* EventTriggerArray;
};
extern SlotPool* EventSlotPool;
extern SlotPool* EventHandlerSlotPool;
struct emEvent : public bTNode<emEvent>
{
    int ReferenceCount;
    unsigned int ID;
    EventTrigger* pEventTrigger;
    Car* CarPtr;
    int Parameter0,Parameter1,Parameter2;
    // Original own header158/159; actual allocation/free within native consumers.
    static void* operator new(unsigned int) { return bOMalloc(EventSlotPool); }
    static void operator delete(void* ptr) { bFree(EventSlotPool,ptr); }
};
typedef void (*EVENT_HANDLER_FUNC)(emEvent*);
int emAddHandler(EVENT_HANDLER_FUNC,unsigned int);
void emRemoveHandler(EVENT_HANDLER_FUNC);
emEvent* emAddEvent(EVENT_ID);
emEvent** emTriggerEventsInSection(bVector3*,int);
void emEventManagerInit();
void emEventManagerClose();
void emRemoveEvent(emEvent* event);
void emLockEvent(emEvent* event);
void emUnlockEvent(emEvent* event);
void emProcessAllEvents();
int LoaderEventManager(bChunk*);
int UnloaderEventManager(bChunk*);
