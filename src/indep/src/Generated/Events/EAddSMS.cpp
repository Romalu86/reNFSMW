extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../Gameplay/GManager.h"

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

class EAddSMS : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fNumber;
    };
    EAddSMS(int pNumber);
    virtual ~EAddSMS();
    virtual const char* GetEventName() const;
private:
    int fNumber;
};

#pragma optimize("w", on)
EAddSMS::~EAddSMS()
{
    if(GManager::Exists()) GManager::Get().AddSMS(fNumber);
}
#pragma optimize("", on)

EAddSMS::EAddSMS(int pNumber)
    : Event(16),
      fNumber(pNumber)
{
}

const char* EAddSMS::GetEventName() const
{
    return "EAddSMS";
}

void EAddSMS_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EAddSMS_MakeEvent_Callback(const void* staticData)
{
    const EAddSMS::StaticData* data = static_cast<const EAddSMS::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAddSMS) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAddSMS(data->fNumber);
}

int EAddSMS_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EAddSMS(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}
