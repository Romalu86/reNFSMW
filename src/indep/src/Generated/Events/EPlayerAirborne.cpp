#include "../../interfaces/simables/ISimable.h"
#include "../../camera/CameraAI.hpp"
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

class EPlayerAirborne : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
    };
    EPlayerAirborne(HSIMABLE__* phSimable);
    virtual ~EPlayerAirborne();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};

#pragma optimize("w", on)
EPlayerAirborne::EPlayerAirborne(HSIMABLE__* phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EPlayerAirborne::GetEventName() const
{
    return "EPlayerAirborne";
}

void EPlayerAirborne_MakeEvent_Callback(const void* staticData)
{
    const EPlayerAirborne::StaticData* data = static_cast<const EPlayerAirborne::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPlayerAirborne) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPlayerAirborne(data->fhSimable);
}



EPlayerAirborne::~EPlayerAirborne()
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(fhSimable))
            if (simable->IsPlayer()) CameraAI::MaybeDoJumpCam(simable);
}
