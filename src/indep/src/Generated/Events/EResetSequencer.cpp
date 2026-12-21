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

// Declaration names: PS2 type record 0x01225F40.
class EResetSequencer : public Event
{
public:
    // Original nested type record 0x01225F34.
    struct StaticData : public Event::StaticData
    {
    };
    EResetSequencer(unsigned int pEventSeqEngine);
    virtual ~EResetSequencer();
    virtual const char* GetEventName() const;
private:
    unsigned int fEventSeqEngine;
};

// PC 0x006249A0; PS2 procedure 0x01225F70.
#pragma optimize("w", on)
EResetSequencer::EResetSequencer(unsigned int pEventSeqEngine)
    : Event(16),
      fEventSeqEngine(pEventSeqEngine)
{
}
#pragma optimize("", on)

// PC 0x006249C0; PS2 procedure 0x01226354.
const char* EResetSequencer::GetEventName() const
{
    return "EResetSequencer";
}

// PC 0x006249D0; PS2 procedure 0x012264E0.
void EResetSequencer_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630620; PS2 procedure 0x012263CC.
void EResetSequencer_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetSequencer) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetSequencer(gEventDynamicData.fEventSeqEngine);
}

// PC 0x00630650; PS2 procedure 0x01226444.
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

// R26 complete event executor; native 0063AF20..0063AFCD.
EResetSequencer::~EResetSequencer()
{
    EventSequencer::IEngine* iengine = EventSequencer::IEngine::FindInstance(reinterpret_cast<EventSequencer::HENGINE>(fEventSeqEngine));
    if (iengine)
        iengine->Reset(Sim::GetTime());
}
