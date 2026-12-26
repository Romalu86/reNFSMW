#include "../../Main/EventSequencer.h"
#include "../../Sim/Simulation.h"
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

class EResetSequencer : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EResetSequencer(unsigned int pEventSeqEngine);
    virtual ~EResetSequencer();
    virtual const char* GetEventName() const;
private:
    unsigned int fEventSeqEngine;
};

#pragma optimize("w", on)
EResetSequencer::EResetSequencer(unsigned int pEventSeqEngine)
    : Event(16),
      fEventSeqEngine(pEventSeqEngine)
{
}
#pragma optimize("", on)

const char* EResetSequencer::GetEventName() const
{
    return "EResetSequencer";
}

void EResetSequencer_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EResetSequencer_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetSequencer) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetSequencer(gEventDynamicData.fEventSeqEngine);
}

int EResetSequencer_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EResetSequencer) + 15U) & ~15U;
        if (memory)
            ::new (memory) EResetSequencer(gEventDynamicData.fEventSeqEngine);
    }
    return 0;
}

EResetSequencer::~EResetSequencer()
{
    EventSequencer::IEngine* iengine = EventSequencer::IEngine::FindInstance(reinterpret_cast<EventSequencer::HENGINE>(fEventSeqEngine));
    if (iengine)
        iengine->Reset(Sim::GetTime());
}
