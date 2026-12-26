extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

class ESetPlayerCollisionCache : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ESetPlayerCollisionCache(int pTriggerStimulus);
    virtual ~ESetPlayerCollisionCache();
    virtual const char* GetEventName() const;
private:
    int fTriggerStimulus;
};

#pragma optimize("w", on)
ESetPlayerCollisionCache::ESetPlayerCollisionCache(int pTriggerStimulus)
    : Event(16),
      fTriggerStimulus(pTriggerStimulus)
{
}
#pragma optimize("", on)

ESetPlayerCollisionCache::~ESetPlayerCollisionCache()
{
}

const char* ESetPlayerCollisionCache::GetEventName() const
{
    return "ESetPlayerCollisionCache";
}

void ESetPlayerCollisionCache_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ESetPlayerCollisionCache_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetPlayerCollisionCache) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetPlayerCollisionCache(gEventDynamicData.fTriggerStimulus);
}

int ESetPlayerCollisionCache_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(ESetPlayerCollisionCache) + 15U) & ~15U;
        if (memory)
            ::new (memory) ESetPlayerCollisionCache(gEventDynamicData.fTriggerStimulus);
    }
    return 0;
}
