#include "../../Identifiers/MathValues.hpp"
#include "../../../libs/support/miscellaneous/CARP.h"
#include "../../Main/EventDynamicData.h"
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

class ERandomEventList : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        CARP::EventList* fEventList;
    };
    ERandomEventList(CARP::EventList* pEventList);
    virtual ~ERandomEventList();
    virtual const char* GetEventName() const;
private:
    CARP::EventList* fEventList;
};

#pragma optimize("w", on)
ERandomEventList::ERandomEventList(CARP::EventList* pEventList)
    : Event(16),
      fEventList(pEventList)
{
}
#pragma optimize("", on)

const char* ERandomEventList::GetEventName() const
{
    return "ERandomEventList";
}

void ERandomEventList_MakeEvent_Callback(const void* staticData)
{
    const ERandomEventList::StaticData* data = static_cast<const ERandomEventList::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERandomEventList) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERandomEventList(data->fEventList);
}

int ERandomEventList_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ERandomEventList(reinterpret_cast<CARP::EventList*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void ERandomEventList_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ERandomEventList::StaticData* data = static_cast<ERandomEventList::StaticData*>(staticData);
    new (&data->fEventList) CARP::TagReference(context);
}

#include "../../Render/Common/RRandom.h"

ERandomEventList::~ERandomEventList()
{
    if (fEventList && fEventList->fNumEvents > 0) {
        gEventDynamicData.Clear();
        const unsigned int range = static_cast<const volatile unsigned int&>(fEventList->fNumEvents);
        const unsigned int randtemp = RRandom::fastRandom * RRandom::randSeed;
        const unsigned int sample = (static_cast<int>(randtemp) >> 8) & SIM_RANDOM_SAMPLE_MASK;
        const unsigned int index = static_cast<unsigned int>(static_cast<int>(sample * range) >> 16);
        RRandom::fastRandom = randtemp & SIM_RANDOM_STATE_MASK;
        EventManager::FireOneEvent(fEventList, index, false);
    }
}
