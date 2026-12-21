#include "../../Main/Scheduler.h"
#include "../../Sim/Simulation.h"
#include "../../../libs/support/utility/FastMem.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

// Declaration names: PS2 type record 0x01227DDC.
class EScheduleEventUpdate : public Event
{
public:
    // Original nested type record 0x01227DD0.
    struct StaticData : public Event::StaticData
    {
        void* fStaticData;
        CARP::EventList* fEventList;
        int fTaskHandle;
        float fExecuteOnSimTime;
        int fResetCount;
    };
    EScheduleEventUpdate(void* pStaticData, CARP::EventList* pEventList, int pTaskHandle, float pExecuteOnSimTime, int pResetCount);
    virtual ~EScheduleEventUpdate();
    virtual const char* GetEventName() const;
private:
    void* fStaticData;
    CARP::EventList* fEventList;
    int fTaskHandle;
    float fExecuteOnSimTime;
    int fResetCount;
};

// PC 0x00624C20; PS2 procedure 0x012283DC.
#pragma optimize("w", on)
EScheduleEventUpdate::EScheduleEventUpdate(void* pStaticData, CARP::EventList* pEventList, int pTaskHandle, float pExecuteOnSimTime, int pResetCount)
    : Event(32),
      fStaticData(pStaticData),
      fEventList(pEventList),
      fTaskHandle(pTaskHandle),
      fExecuteOnSimTime(pExecuteOnSimTime),
      fResetCount(pResetCount)
{
}
#pragma optimize("", on)

// PC 0x00624C60; PS2 procedure 0x01228898.
const char* EScheduleEventUpdate::GetEventName() const
{
    return "EScheduleEventUpdate";
}


// PC 0x00630A90; PS2 procedure 0x01228910.
void EScheduleEventUpdate_MakeEvent_Callback(const void* staticData)
{
    const EScheduleEventUpdate::StaticData* data = static_cast<const EScheduleEventUpdate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EScheduleEventUpdate) + 15U) & ~15U;
    if (memory)
        ::new (memory) EScheduleEventUpdate(data->fStaticData, data->fEventList, data->fTaskHandle, data->fExecuteOnSimTime, data->fResetCount);
}

// Existing native call boundaries; declarations add no definition credit.
class EFireEventList : public Event
{
public:
    // Original nested type record 0x01200110.
    struct StaticData : public Event::StaticData
    {
        CARP::EventList* fEventList;
        int fDelayed;
        int fVerbose;
    };
    EFireEventList(CARP::EventList* pEventList, int pDelayed, int pVerbose);
    virtual ~EFireEventList();
    virtual const char* GetEventName() const;
private:
    CARP::EventList* fEventList;
    int fDelayed;
    int fVerbose;
};

// R26 complete event executor; native 00643E60..00643F41.
#pragma inline_depth(0)
EScheduleEventUpdate::~EScheduleEventUpdate()
{
    if (fResetCount == 0) {
        if (Sim::GetState() == Sim::STATE_IDLE || !(Sim::GetTime() >= fExecuteOnSimTime))
            return;
        new (gCreationPoint) EFireEventList(fEventList, 0, 0);
    }
    Scheduler::Get().fSchedule_SimRate->RemoveTask(fTaskHandle);
    if (fStaticData)
        gFastMem.Free(fStaticData, sizeof(StaticData), 0);
}
#pragma inline_depth()
