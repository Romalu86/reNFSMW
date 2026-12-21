#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GActivity.h"
#include "../../Gameplay/GState.h"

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

// Declaration names: PS2 type record 0x011F4F8C.
class EChangeState : public Event
{
public:
    // Original nested type record 0x011F4F80.
    struct StaticData : public Event::StaticData
    {
        unsigned int fActivityKey;
        unsigned int fStateKey;
    };
    EChangeState(unsigned int pActivityKey, unsigned int pStateKey);
    virtual ~EChangeState();
    virtual const char* GetEventName() const;
private:
    unsigned int fActivityKey;
    unsigned int fStateKey;
};

// PC 00621090; both lookups occur before either null test.
#pragma optimize("w", on)
EChangeState::~EChangeState()
{
    GRuntimeInstance* activityInstance=GManager::Get().FindInstance(fActivityKey);
    GRuntimeInstance* stateInstance=GManager::Get().FindInstance(fStateKey);
    if (activityInstance && stateInstance)
        static_cast<GActivity*>(activityInstance)->EnterState(static_cast<GState*>(stateInstance));
}
#pragma optimize("", on)

// PC 0x00621070; PS2 procedure 0x011F4FBC.
EChangeState::EChangeState(unsigned int pActivityKey, unsigned int pStateKey)
    : Event(16),
      fActivityKey(pActivityKey),
      fStateKey(pStateKey)
{
}

// PC 0x00621110; PS2 procedure 0x011F52E0.
const char* EChangeState::GetEventName() const
{
    return "EChangeState";
}


// PC 0x0062B3F0; PS2 procedure 0x011F5358.
void EChangeState_MakeEvent_Callback(const void* staticData)
{
    const EChangeState::StaticData* data = static_cast<const EChangeState::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EChangeState) + 15U) & ~15U;
    if (memory)
        ::new (memory) EChangeState(data->fActivityKey, data->fStateKey);
}
