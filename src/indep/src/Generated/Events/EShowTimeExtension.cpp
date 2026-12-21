#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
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

// Declaration names: PS2 type record 0x0122E220.
class EShowTimeExtension : public Event
{
public:
    // Original nested type record 0x0122E214.
    struct StaticData : public Event::StaticData
    {
        IPlayer* fPlayer;
        float fTimeToShow;
    };
    EShowTimeExtension(IPlayer* pPlayer, float pTimeToShow);
    virtual ~EShowTimeExtension();
    virtual const char* GetEventName() const;
private:
    IPlayer* fPlayer;
    float fTimeToShow;
};

// PC 0x006252D0; PS2 procedure 0x0122E250.
#pragma optimize("w", on)
EShowTimeExtension::EShowTimeExtension(IPlayer* pPlayer, float pTimeToShow)
    : Event(16),
      fPlayer(pPlayer),
      fTimeToShow(pTimeToShow)
{
}
#pragma optimize("", on)

// PC 0x006252F0; PS2 procedure 0x0122E4D8.
const char* EShowTimeExtension::GetEventName() const
{
    return "EShowTimeExtension";
}


// PC 0x006316D0; PS2 procedure 0x0122E550.
void EShowTimeExtension_MakeEvent_Callback(const void* staticData)
{
    const EShowTimeExtension::StaticData* data = static_cast<const EShowTimeExtension::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShowTimeExtension) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShowTimeExtension(data->fPlayer, data->fTimeToShow);
}

// PC 0x00631710; PS2 procedure 0x0122E5C8.
int EShowTimeExtension_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        new (gCreationPoint) EShowTimeExtension(reinterpret_cast<IPlayer*>(const_cast<char*>(lua_tostring(L, 1))), Number(lua_tonumber(L, 2)));
    }
    return 0;
}

// PC 0x00625300; PS2 procedure 0x0122E664.
void EShowTimeExtension_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EShowTimeExtension::StaticData* data = static_cast<EShowTimeExtension::StaticData*>(staticData);
    new (&data->fPlayer) CARP::TagReference(context);
}

// R26 complete event executor; native 00631660..006316C9.
EShowTimeExtension::~EShowTimeExtension()
{
    ITimeExtension* extension;
    fPlayer->GetHud()->PcQueryInterface<ITimeExtension>(&extension);
    if (extension)
        extension->RequestTimeExtensionMessage(fPlayer, fTimeToShow);
}
