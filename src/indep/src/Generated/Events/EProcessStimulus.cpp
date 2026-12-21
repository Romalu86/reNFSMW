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

// Original declaration record 0x0121D048.
class EProcessStimulus : public Event
{
public:
    // Original nested type record 0x0121D03C.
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

// PC 0x00623EE0; PS2 procedure 0x0121E020.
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

// PC 0x00623F20; PS2 procedure 0x0121EB78.
const char* EProcessStimulus::GetEventName() const
{
    return "EProcessStimulus";
}

// PC 0x00623F30; PS2 procedure 0x0121F244.
void EProcessStimulus_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062FD20; PS2 procedure 0x0121EBF0.
void EProcessStimulus_MakeEvent_Callback(const void* staticData)
{
    const EProcessStimulus::StaticData* data = static_cast<const EProcessStimulus::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EProcessStimulus) + 15U) & ~15U;
    if (memory)
        ::new (memory) EProcessStimulus(data->fSystemName, data->fStimulus, data->fQueueMode, gEventDynamicData.fEventSeqEngine, gEventDynamicData.fEventSeqSystem);
}

// PC 0x0062FD80; PS2 procedure 0x0121EE18.
int EProcessStimulus_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 3)
    {
        new (static_cast<int>(sizeof(EProcessStimulus))) EProcessStimulus(UCrc32(lua_tostring(L, 1)), UCrc32(lua_tostring(L, 2)), UCrc32(lua_tostring(L, 3)), gEventDynamicData.fEventSeqEngine, gEventDynamicData.fEventSeqSystem);
    }
    return 0;
}

// R26 complete event executor; native 00646570..006466A9.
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
        case 0x102ABF91u: mode = EventSequencer::QUEUE_ALLOW; break;
        case 0x3C56741Du: mode = EventSequencer::QUEUE_FLUSH; break;
        case 0x669EC6BCu: mode = EventSequencer::QUEUE_SHALLOW; break;
        case 0x936F462Eu: mode = EventSequencer::QUEUE_ABORT; break;
        case 0xCC7F660Au: mode = EventSequencer::QUEUE_DISABLE; break;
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
