#include "../../interfaces/simactivities/INIS.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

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

// Declaration names: PS2 type record 0x0120E690.
class ENISFreeze : public Event
{
public:
    // Original nested type record 0x0120E684.
    struct StaticData : public Event::StaticData
    {
        int fFreezeAnimation;
    };
    ENISFreeze(int pFreezeAnimation);
    virtual ~ENISFreeze();
    virtual const char* GetEventName() const;
private:
    int fFreezeAnimation;
};

// PC 0x00622E10; PS2 procedure 0x0120E9E4.
#pragma optimize("w", on)
ENISFreeze::~ENISFreeze()
{
}
#pragma optimize("", on)

// PC 0x00622E20; PS2 procedure 0x0120EA5C.
const char* ENISFreeze::GetEventName() const
{
    return "ENISFreeze";
}

// PC 0x00622E30; PS2 procedure 0x0120EBE8.
void ENISFreeze_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062DFF0; PS2 procedure 0x0120EAD4.
void ENISFreeze_MakeEvent_Callback(const void* staticData)
{
    const ENISFreeze::StaticData* data = static_cast<const ENISFreeze::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISFreeze))) ENISFreeze(data->fFreezeAnimation);
}

// PC 0x0062E040; PS2 procedure 0x0120EB4C.
int ENISFreeze_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(ENISFreeze))) ENISFreeze(static_cast<int>(lua_tonumber(L, 1)));
    }
    return 0;
}

// Complete original PC operation 0x62df40; typed C++ control/data/lifetime.
ENISFreeze::ENISFreeze(int pFreezeAnimation)
    : Event(16), fFreezeAnimation(pFreezeAnimation)
{
    if (INIS* nis=INIS::Get())
    {
        if (fFreezeAnimation!=0) nis->Pause();
        else nis->UnPause();
    }
}
