#include <new>
#include "../../Main/Event.h"
#include "../../Main/EventSequencer.h"
#include "../../sim/simulation.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"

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

class EResetSystem : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fSystemName;
    };
    EResetSystem(UCrc32 pSystemName, unsigned int pEventSeqEngine, unsigned int pEventSeqSystem);
    virtual ~EResetSystem();
    virtual const char* GetEventName() const;
private:
    UCrc32 fSystemName;
    unsigned int fEventSeqEngine;
    unsigned int fEventSeqSystem;
};

#pragma optimize("w", on)
EResetSystem::EResetSystem(UCrc32 pSystemName, unsigned int pEventSeqEngine, unsigned int pEventSeqSystem)
    : Event(32),
      fSystemName(pSystemName),
      fEventSeqEngine(pEventSeqEngine),
      fEventSeqSystem(pEventSeqSystem)
{
}
#pragma optimize("", on)

const char* EResetSystem::GetEventName() const
{
    return "EResetSystem";
}

void EResetSystem_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EResetSystem_MakeEvent_Callback(const void* staticData)
{
    const EResetSystem::StaticData* data = static_cast<const EResetSystem::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetSystem) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetSystem(data->fSystemName, gEventDynamicData.fEventSeqEngine, gEventDynamicData.fEventSeqSystem);
}

int EResetSystem_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EResetSystem))) EResetSystem(UCrc32(lua_tostring(luaState, 1)), gEventDynamicData.fEventSeqEngine, gEventDynamicData.fEventSeqSystem);
    }
    return 0;
}

EResetSystem::~EResetSystem()
{
    if (fEventSeqEngine)
        if (EventSequencer::IEngine* engine=EventSequencer::IEngine::FindInstance(reinterpret_cast<EventSequencer::HENGINE>(fEventSeqEngine)))
        {
            const unsigned int systemName=fSystemName==UCrc32("this")?fEventSeqSystem:fSystemName.GetValue();
            if (UCrc32(systemName)!=UCrc32::kNull)
                if (EventSequencer::System* system=engine->FindSystem(systemName))
                {
                    const float rate=system->GetActionRate();
                    const float time=Sim::GetTime();
                    system->Reset(time,rate,0);
                }
        }
}
