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

// Declaration names: PS2 type record 0x0122E73C.
class ESimulate : public Event
{
public:
    // Original nested type record 0x0122E730.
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

// PC 00625370; independently original named external dependency.
#pragma optimize("w", on)
ESimulate::~ESimulate()
{
    Sim::Update();
}
#pragma optimize("", on)

// PC 0x00625350; PS2 procedure 0x0122E76C.
ESimulate::ESimulate(UTL::COM::IUnknown* pSim)
    : Event(16),
      fSim(pSim)
{
}

// PC 0x006253C0; PS2 procedure 0x0122E904.
const char* ESimulate::GetEventName() const
{
    return "ESimulate";
}


// PC 0x006317B0; PS2 procedure 0x0122E97C.
void ESimulate_MakeEvent_Callback(const void* staticData)
{
    const ESimulate::StaticData* data = static_cast<const ESimulate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESimulate) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESimulate(data->fSim);
}
