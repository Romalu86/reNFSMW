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

// Declaration names: PS2 type record 0x01222CA0.
class ERandomEventList : public Event
{
public:
    // Original nested type record 0x01222C94.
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

// PC 0x00624440; PS2 procedure 0x01222CD0.
#pragma optimize("w", on)
ERandomEventList::ERandomEventList(CARP::EventList* pEventList)
    : Event(16),
      fEventList(pEventList)
{
}
#pragma optimize("", on)

// PC 0x00624460; PS2 procedure 0x01223000.
const char* ERandomEventList::GetEventName() const
{
    return "ERandomEventList";
}


// PC 0x00630030; PS2 procedure 0x01223078.
void ERandomEventList_MakeEvent_Callback(const void* staticData)
{
    const ERandomEventList::StaticData* data = static_cast<const ERandomEventList::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERandomEventList) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERandomEventList(data->fEventList);
}

// PC 0x00630060; PS2 procedure 0x012230F0.
int ERandomEventList_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ERandomEventList(reinterpret_cast<CARP::EventList*>(const_cast<char*>(lua_tostring(L, 1))));
    }
    return 0;
}

// PC 0x00624470; PS2 procedure 0x0122318C.
void ERandomEventList_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ERandomEventList::StaticData* data = static_cast<ERandomEventList::StaticData*>(staticData);
    new (&data->fEventList) CARP::TagReference(context);
}

// Existing native call boundaries; declarations add no definition credit.
#include "../../Render/Common/RRandom.h"

// R26 complete event executor; native 0063AE80..0063AF19.
ERandomEventList::~ERandomEventList()
{
    if (fEventList && fEventList->fNumEvents > 0) {
        gEventDynamicData.Clear();
        const unsigned int range = static_cast<const volatile unsigned int&>(fEventList->fNumEvents);
        const unsigned int randtemp = RRandom::fastRandom * RRandom::randSeed;
        const unsigned int sample = (static_cast<int>(randtemp) >> 8) & 0xFFFF;
        const unsigned int index = static_cast<unsigned int>(static_cast<int>(sample * range) >> 16);
        RRandom::fastRandom = randtemp & 0xFFFFu;
        EventManager::FireOneEvent(fEventList, index, false);
    }
}
