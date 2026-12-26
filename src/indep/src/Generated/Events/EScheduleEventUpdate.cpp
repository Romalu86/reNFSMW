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

class EScheduleEventUpdate : public Event
{
public:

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

const char* EScheduleEventUpdate::GetEventName() const
{
    return "EScheduleEventUpdate";
}

void EScheduleEventUpdate_MakeEvent_Callback(const void* staticData)
{
    const EScheduleEventUpdate::StaticData* data = static_cast<const EScheduleEventUpdate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EScheduleEventUpdate) + 15U) & ~15U;
    if (memory)
        ::new (memory) EScheduleEventUpdate(data->fStaticData, data->fEventList, data->fTaskHandle, data->fExecuteOnSimTime, data->fResetCount);
}

class EFireEventList : public Event
{
public:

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
