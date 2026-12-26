#include "../../Identifiers/Events.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../Messages/MSetTrafficSpeed.h"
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

class EJointDetached : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhObject;
    };
    EJointDetached(HSIMABLE__* phObject);
    virtual ~EJointDetached();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhObject;
};

#pragma optimize("w", on)
EJointDetached::EJointDetached(HSIMABLE__* phObject)
    : Event(16),
      fhObject(phObject)
{
}
#pragma optimize("", on)

const char* EJointDetached::GetEventName() const
{
    return "EJointDetached";
}

void EJointDetached_MakeEvent_Callback(const void* staticData)
{
    const EJointDetached::StaticData* data = static_cast<const EJointDetached::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EJointDetached) + 15U) & ~15U;
    if (memory)
        ::new (memory) EJointDetached(data->fhObject);
}

EJointDetached::~EJointDetached()
{
    ISimable* simable = ISimable::FindInstance(fhObject);
    if (simable) {
        simable->ProcessStimulus(GAME_STIMULUS_KEY_JOINT_DETACHED);
        if (static_cast<int>(simable->GetSimableType()) == 1) {
            MSetTrafficSpeed ai_msg(0.0f, 0.0f, 1);
            ai_msg.SetID(simable->GetWorldID());
            ai_msg.Post(UCrc32("AIAction"));
        }
    }
}
