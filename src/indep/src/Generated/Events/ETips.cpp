extern "C" {
#include <lua.h>
}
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

// Declaration names: PS2 type record 0x01234F70.
class ETips : public Event
{
public:
    // Original nested type record 0x01234F64.
    struct StaticData : public Event::StaticData
    {
        int fPlayerIndex;
        int fTipNum;
    };
    ETips(int pPlayerIndex, int pTipNum);
    virtual ~ETips();
    virtual const char* GetEventName() const;
private:
    int fPlayerIndex;
    int fTipNum;
};

// PC 0x00625710; PS2 procedure 0x01234FA0.
#pragma optimize("w", on)
ETips::ETips(int pPlayerIndex, int pTipNum)
    : Event(16),
      fPlayerIndex(pPlayerIndex),
      fTipNum(pTipNum)
{
}
#pragma optimize("", on)

// PC 0x00625730; PS2 procedure 0x012350C0.
ETips::~ETips()
{
}

// PC 0x00625740; PS2 procedure 0x01235144.
const char* ETips::GetEventName() const
{
    return "ETips";
}

// PC 0x00625750; PS2 procedure 0x012352D0.
void ETips_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631F50; PS2 procedure 0x012351BC.
void ETips_MakeEvent_Callback(const void* staticData)
{
    const ETips::StaticData* data = static_cast<const ETips::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETips) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETips(data->fPlayerIndex, data->fTipNum);
}

// PC 0x00631F90; PS2 procedure 0x01235234.
int ETips_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (gCreationPoint) ETips(static_cast<int>(lua_tonumber(L, 1)), static_cast<int>(lua_tonumber(L, 2)));
    }
    return 0;
}
