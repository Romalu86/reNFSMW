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

// Declaration names: PS2 type record 0x01227DF4.
class EScheduleEvent : public Event
{
public:
    // Original nested type record 0x01227DE8.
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

// PC 0x00624BA0; PS2 procedure 0x01227E24.
#pragma optimize("w", on)
EScheduleEvent::EScheduleEvent(CARP::EventList* pEventList, float pTimeDelay)
    : Event(16),
      fEventList(pEventList),
      fTimeDelay(pTimeDelay)
{
}
#pragma optimize("", on)

// PC 0x00624BC0; PS2 procedure 0x01228160.
const char* EScheduleEvent::GetEventName() const
{
    return "EScheduleEvent";
}


// PC 0x006309E0; PS2 procedure 0x012281D8.
void EScheduleEvent_MakeEvent_Callback(const void* staticData)
{
    const EScheduleEvent::StaticData* data = static_cast<const EScheduleEvent::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EScheduleEvent) + 15U) & ~15U;
    if (memory)
        ::new (memory) EScheduleEvent(data->fEventList, data->fTimeDelay);
}

// PC 0x00630A20; PS2 procedure 0x01228250.
int EScheduleEvent_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        new (gCreationPoint) EScheduleEvent(reinterpret_cast<CARP::EventList*>(const_cast<char*>(lua_tostring(L, 1))), Number(lua_tonumber(L, 2)));
    }
    return 0;
}

// PC 0x00624BD0; PS2 procedure 0x012282EC.
void EScheduleEvent_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EScheduleEvent::StaticData* data = static_cast<EScheduleEvent::StaticData*>(staticData);
    new (&data->fEventList) CARP::TagReference(context);
}

// Existing native call boundaries; declarations add no definition credit.
#include <new>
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

// R26 complete event executor; native 00647FA0..00648033.
EScheduleEvent::~EScheduleEvent()
{
    EScheduleEventUpdate::StaticData* data = ::new (gFastMem.Alloc(sizeof(EScheduleEventUpdate::StaticData), 0)) EScheduleEventUpdate::StaticData;
    data->fEventID = 0xC945BC1Fu;
    data->fStaticData = data;
    data->fEventList = fEventList;
    data->fExecuteOnSimTime = Sim::GetTime() + fTimeDelay;
    data->fResetCount = 0;
    data->fTaskHandle = Scheduler::Get().fSchedule_SimRate->AddTask(static_cast<int>(0xC945BC1Fu), data, 0, true, 0, 0);
}
