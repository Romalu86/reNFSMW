#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
namespace Sim { void Update(); }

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

class ESimulate : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UTL::COM::IUnknown* fSim;
    };
    ESimulate(UTL::COM::IUnknown* pSim);
    virtual ~ESimulate();
    virtual const char* GetEventName() const;
private:
    UTL::COM::IUnknown* fSim;
};

#pragma optimize("w", on)
ESimulate::~ESimulate()
{
    Sim::Update();
}
#pragma optimize("", on)

ESimulate::ESimulate(UTL::COM::IUnknown* pSim)
    : Event(16),
      fSim(pSim)
{
}

const char* ESimulate::GetEventName() const
{
    return "ESimulate";
}

void ESimulate_MakeEvent_Callback(const void* staticData)
{
    const ESimulate::StaticData* data = static_cast<const ESimulate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESimulate) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESimulate(data->fSim);
}
