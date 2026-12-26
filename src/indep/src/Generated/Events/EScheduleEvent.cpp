#include "../../Identifiers/Events.hpp"
#include "../../Main/Scheduler.h"
#include "../../Sim/Simulation.h"
#include "../../../libs/support/utility/FastMem.h"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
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

class EScheduleEvent : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        CARP::EventList* fEventList;
        float fTimeDelay;
    };
    EScheduleEvent(CARP::EventList* pEventList, float pTimeDelay);
    virtual ~EScheduleEvent();
    virtual const char* GetEventName() const;
private:
    CARP::EventList* fEventList;
    float fTimeDelay;
};

#pragma optimize("w", on)
EScheduleEvent::EScheduleEvent(CARP::EventList* pEventList, float pTimeDelay)
    : Event(16),
      fEventList(pEventList),
      fTimeDelay(pTimeDelay)
{
}
#pragma optimize("", on)

const char* EScheduleEvent::GetEventName() const
{
    return "EScheduleEvent";
}

void EScheduleEvent_MakeEvent_Callback(const void* staticData)
{
    const EScheduleEvent::StaticData* data = static_cast<const EScheduleEvent::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EScheduleEvent) + 15U) & ~15U;
    if (memory)
        ::new (memory) EScheduleEvent(data->fEventList, data->fTimeDelay);
}

int EScheduleEvent_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        new (gCreationPoint) EScheduleEvent(reinterpret_cast<CARP::EventList*>(const_cast<char*>(lua_tostring(luaState, 1))), Number(lua_tonumber(luaState, 2)));
    }
    return 0;
}

void EScheduleEvent_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EScheduleEvent::StaticData* data = static_cast<EScheduleEvent::StaticData*>(staticData);
    new (&data->fEventList) CARP::TagReference(context);
}

#include <new>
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

EScheduleEvent::~EScheduleEvent()
{
    EScheduleEventUpdate::StaticData* data = ::new (gFastMem.Alloc(sizeof(EScheduleEventUpdate::StaticData), 0)) EScheduleEventUpdate::StaticData;
    data->fEventID = EVENT_KEY_E_SCHEDULE_EVENT_UPDATE;
    data->fStaticData = data;
    data->fEventList = fEventList;
    data->fExecuteOnSimTime = Sim::GetTime() + fTimeDelay;
    data->fResetCount = 0;
    data->fTaskHandle = Scheduler::Get().fSchedule_SimRate->AddTask(static_cast<int>(EVENT_KEY_E_SCHEDULE_EVENT_UPDATE), data, 0, true, 0, 0);
}
