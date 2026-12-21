extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../World/Scenery.hpp"
extern SceneryDetailLevel ForceAllSceneryDetailLevels;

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

// Declaration names: PS2 type record 0x0120DE74.
class ENISDetail : public Event
{
public:
    // Original nested type record 0x0120DE68.
    struct StaticData : public Event::StaticData
    {
        int fSceneryDetail;
    };
    ENISDetail(int pSceneryDetail);
    virtual ~ENISDetail();
    virtual const char* GetEventName() const;
private:
    int fSceneryDetail;
};

// PC 00622D20; original global and enum identity, native switch table.
#pragma optimize("w", on)
ENISDetail::~ENISDetail()
{
    switch (fSceneryDetail) {
    case -1: ForceAllSceneryDetailLevels = SCENERY_DETAIL_NONE; break;
    default: ForceAllSceneryDetailLevels = SCENERY_DETAIL_NONE; break;
    case 0: ForceAllSceneryDetailLevels = SCENERY_DETAIL_HIGH; break;
    case 1: ForceAllSceneryDetailLevels = SCENERY_DETAIL_MEDIUM; break;
    case 2: ForceAllSceneryDetailLevels = SCENERY_DETAIL_LOW; break;
    case 3: ForceAllSceneryDetailLevels = SCENERY_DETAIL_REFLECTION; break;
    }
}
#pragma optimize("", on)

// PC 0x00622D00; PS2 procedure 0x0120DEA4.
ENISDetail::ENISDetail(int pSceneryDetail)
    : Event(16),
      fSceneryDetail(pSceneryDetail)
{
}

// PC 0x00622DA0; PS2 procedure 0x0120E0B4.
const char* ENISDetail::GetEventName() const
{
    return "ENISDetail";
}

// PC 0x00622DB0; PS2 procedure 0x0120E240.
void ENISDetail_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062DE10; PS2 procedure 0x0120E12C.
void ENISDetail_MakeEvent_Callback(const void* staticData)
{
    const ENISDetail::StaticData* data = static_cast<const ENISDetail::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISDetail) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISDetail(data->fSceneryDetail);
}

// PC 0x0062DE40; PS2 procedure 0x0120E1A4.
int ENISDetail_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ENISDetail(static_cast<int>(lua_tonumber(L, 1)));
    }
    return 0;
}
