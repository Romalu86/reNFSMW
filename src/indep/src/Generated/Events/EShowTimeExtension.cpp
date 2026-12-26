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

class EShowTimeExtension : public Event
{
public:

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

#pragma optimize("w", on)
EShowTimeExtension::EShowTimeExtension(IPlayer* pPlayer, float pTimeToShow)
    : Event(16),
      fPlayer(pPlayer),
      fTimeToShow(pTimeToShow)
{
}
#pragma optimize("", on)

const char* EShowTimeExtension::GetEventName() const
{
    return "EShowTimeExtension";
}

void EShowTimeExtension_MakeEvent_Callback(const void* staticData)
{
    const EShowTimeExtension::StaticData* data = static_cast<const EShowTimeExtension::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShowTimeExtension) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShowTimeExtension(data->fPlayer, data->fTimeToShow);
}

int EShowTimeExtension_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        new (gCreationPoint) EShowTimeExtension(reinterpret_cast<IPlayer*>(const_cast<char*>(lua_tostring(luaState, 1))), Number(lua_tonumber(luaState, 2)));
    }
    return 0;
}

void EShowTimeExtension_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EShowTimeExtension::StaticData* data = static_cast<EShowTimeExtension::StaticData*>(staticData);
    new (&data->fPlayer) CARP::TagReference(context);
}

EShowTimeExtension::~EShowTimeExtension()
{
    ITimeExtension* extension;
    fPlayer->GetHud()->PcQueryInterface<ITimeExtension>(&extension);
    if (extension)
        extension->RequestTimeExtensionMessage(fPlayer, fTimeToShow);
}
