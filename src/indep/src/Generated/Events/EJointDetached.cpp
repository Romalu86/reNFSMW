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

// Declaration names: PS2 type record 0x01204454.
class EJointDetached : public Event
{
public:
    // Original nested type record 0x01204448.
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

// PC 0x006224E0; PS2 procedure 0x01204484.
#pragma optimize("w", on)
EJointDetached::EJointDetached(HSIMABLE__* phObject)
    : Event(16),
      fhObject(phObject)
{
}
#pragma optimize("", on)

// PC 0x00622500; PS2 procedure 0x01204C10.
const char* EJointDetached::GetEventName() const
{
    return "EJointDetached";
}


// PC 0x0062D260; PS2 procedure 0x01204C88.
void EJointDetached_MakeEvent_Callback(const void* staticData)
{
    const EJointDetached::StaticData* data = static_cast<const EJointDetached::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EJointDetached) + 15U) & ~15U;
    if (memory)
        ::new (memory) EJointDetached(data->fhObject);
}

// R26 complete event executor; native 00638B50..00638C53.
EJointDetached::~EJointDetached()
{
    ISimable* object = ISimable::FindInstance(fhObject);
    if (object) {
        object->ProcessStimulus(0xE16B3A09u);
        if (static_cast<int>(object->GetSimableType()) == 1) {
            MSetTrafficSpeed ai_msg(0.0f, 0.0f, 1);
            ai_msg.SetID(object->GetWorldID());
            ai_msg.Post(UCrc32("AIAction"));
        }
    }
}
