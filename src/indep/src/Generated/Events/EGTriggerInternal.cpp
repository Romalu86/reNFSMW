#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GTrigger.h"
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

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

class EGTriggerInternal : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fTriggerKey;
    };
    EGTriggerInternal(unsigned int phSimable, int pTriggerStimulus, unsigned int pTriggerKey);
    virtual ~EGTriggerInternal();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    int fTriggerStimulus;
    unsigned int fTriggerKey;
};

#pragma optimize("w", on)
EGTriggerInternal::~EGTriggerInternal()
{
}
#pragma optimize("", on)

const char* EGTriggerInternal::GetEventName() const
{
    return "EGTriggerInternal";
}

void EGTriggerInternal_MakeEvent_Callback(const void* staticData)
{
    const EGTriggerInternal::StaticData* data = static_cast<const EGTriggerInternal::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EGTriggerInternal))) EGTriggerInternal(gEventDynamicData.fhSimable, gEventDynamicData.fTriggerStimulus, data->fTriggerKey);
}



EGTriggerInternal::EGTriggerInternal(unsigned int phSimable, int pTriggerStimulus, unsigned int pTriggerKey)
    : Event(32), fhSimable(phSimable), fTriggerStimulus(pTriggerStimulus), fTriggerKey(pTriggerKey)
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (!simable->PcQueryInterface<ITrafficAI>())
                if (GRuntimeInstance* instance=GManager::Get().FindInstance(fTriggerKey))
                    static_cast<GTrigger*>(instance)->NotifySimableTrigger(simable,fTriggerStimulus);
}
