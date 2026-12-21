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

// Declaration names: PS2 type record 0x012299C0.
class ESetPlayerCollisionCache : public Event
{
public:
    // Original nested type record 0x012299B4.
    struct StaticData : public Event::StaticData
    {
    };
    ESetPlayerCollisionCache(int pTriggerStimulus);
    virtual ~ESetPlayerCollisionCache();
    virtual const char* GetEventName() const;
private:
    int fTriggerStimulus;
};

// PC 0x00624E70; PS2 procedure 0x012299F0.
#pragma optimize("w", on)
ESetPlayerCollisionCache::ESetPlayerCollisionCache(int pTriggerStimulus)
    : Event(16),
      fTriggerStimulus(pTriggerStimulus)
{
}
#pragma optimize("", on)

// PC 0x00624E90; PS2 procedure 0x01229B04.
ESetPlayerCollisionCache::~ESetPlayerCollisionCache()
{
}

// PC 0x00624EA0; PS2 procedure 0x01229B7C.
const char* ESetPlayerCollisionCache::GetEventName() const
{
    return "ESetPlayerCollisionCache";
}

// PC 0x00624EB0; PS2 procedure 0x01229D08.
void ESetPlayerCollisionCache_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630CF0; PS2 procedure 0x01229BF4.
void ESetPlayerCollisionCache_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetPlayerCollisionCache) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetPlayerCollisionCache(gEventDynamicData.fTriggerStimulus);
}

// PC 0x00630D20; PS2 procedure 0x01229C6C.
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
