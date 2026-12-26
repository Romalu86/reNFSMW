#include "../../Identifiers/Events.hpp"
#include "../../Main/EventSequencer.h"
#include "../../Sim/Simulation.h"
#include "../../../bware/inc/bware.hpp"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

class EProcessStimulus : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fSystemName;
        UCrc32 fStimulus;
        UCrc32 fQueueMode;
    };
    EProcessStimulus(UCrc32 pSystemName, UCrc32 pStimulus, UCrc32 pQueueMode, unsigned int pEventSeqEngine, unsigned int pEventSeqSystem);
    virtual ~EProcessStimulus();
    virtual const char* GetEventName() const;
private:
    UCrc32 fSystemName;
    UCrc32 fStimulus;
    UCrc32 fQueueMode;
    unsigned int fEventSeqEngine;
    unsigned int fEventSeqSystem;
};

#pragma optimize("w", on)
EProcessStimulus::EProcessStimulus(UCrc32 pSystemName, UCrc32 pStimulus, UCrc32 pQueueMode, unsigned int pEventSeqEngine, unsigned int pEventSeqSystem)
    : Event(32),
      fSystemName(pSystemName),
      fStimulus(pStimulus),
      fQueueMode(pQueueMode),
      fEventSeqEngine(pEventSeqEngine),
      fEventSeqSystem(pEventSeqSystem)
{
}
#pragma optimize("", on)

const char* EProcessStimulus::GetEventName() const
{
    return "EProcessStimulus";
}

void EProcessStimulus_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EProcessStimulus_MakeEvent_Callback(const void* staticData)
{
    const EProcessStimulus::StaticData* data = static_cast<const EProcessStimulus::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EProcessStimulus) + 15U) & ~15U;
    if (memory)
        ::new (memory) EProcessStimulus(data->fSystemName, data->fStimulus, data->fQueueMode, gEventDynamicData.fEventSeqEngine, gEventDynamicData.fEventSeqSystem);
}

int EProcessStimulus_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 3)
    {
        new (static_cast<int>(sizeof(EProcessStimulus))) EProcessStimulus(UCrc32(lua_tostring(luaState, 1)), UCrc32(lua_tostring(luaState, 2)), UCrc32(lua_tostring(luaState, 3)), gEventDynamicData.fEventSeqEngine, gEventDynamicData.fEventSeqSystem);
    }
    return 0;
}

EProcessStimulus::~EProcessStimulus()
{
    EventSequencer::IEngine* iengine = EventSequencer::IEngine::FindInstance(reinterpret_cast<EventSequencer::HENGINE>(fEventSeqEngine));
    if (iengine) {
        UCrc32 systemname = fSystemName;
        if (systemname.GetValue() == stringhash32("this"))
            systemname = UCrc32(fEventSeqSystem);
        EventSequencer::QueueMode mode = EventSequencer::QUEUE_ALLOW;
        switch (fQueueMode.GetValue()) {
        case 0:
        case EVENT_QUEUE_KEY_QUEUE_ALLOW: mode = EventSequencer::QUEUE_ALLOW; break;
        case EVENT_QUEUE_KEY_QUEUE_FLUSH: mode = EventSequencer::QUEUE_FLUSH; break;
        case EVENT_QUEUE_KEY_QUEUE_SHALLOW: mode = EventSequencer::QUEUE_SHALLOW; break;
        case EVENT_QUEUE_KEY_QUEUE_ABORT: mode = EventSequencer::QUEUE_ABORT; break;
        case EVENT_QUEUE_KEY_QUEUE_DISABLE: mode = EventSequencer::QUEUE_DISABLE; break;
        default: bBreak(); break;
        }
        const unsigned int systemKey = systemname.GetValue();
        if (systemKey != UCrc32::kNull.GetValue()) {
            EventSequencer::System* system = iengine->FindSystem(systemKey);
            if (system) {
                const unsigned int stimulus = fStimulus.GetValue();
                system->ProcessStimulus(stimulus, Sim::GetTime(), 0, mode);
            }
        } else {
            const unsigned int stimulus = fStimulus.GetValue();
            iengine->ProcessStimulus(stimulus, Sim::GetTime(), 0, mode);
        }
    }
}
