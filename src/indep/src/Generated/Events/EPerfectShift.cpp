#include "../../interfaces/simables/ISimable.h"
#include "../../world/VehicleRenderConn.h"
#include "../../Gameplay/GRaceStatus.h"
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

// Declaration names: PS2 type record 0x0121757C.
class EPerfectShift : public Event
{
public:
    // Original nested type record 0x01217570.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EPerfectShift(HSIMABLE__* phSimable, float pBonus);
    virtual ~EPerfectShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};

// PC 0x00623B00; PS2 procedure 0x012175AC.
#pragma optimize("w", on)
EPerfectShift::EPerfectShift(HSIMABLE__* phSimable, float pBonus)
    : Event(16),
      fhSimable(phSimable),
      fBonus(pBonus)
{
}
#pragma optimize("", on)

// PC 0x00623B20; PS2 procedure 0x01217B10.
const char* EPerfectShift::GetEventName() const
{
    return "EPerfectShift";
}


// PC 0x0062F3E0; PS2 procedure 0x01217B88.
void EPerfectShift_MakeEvent_Callback(const void* staticData)
{
    const EPerfectShift::StaticData* data = static_cast<const EPerfectShift::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPerfectShift) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPerfectShift(data->fhSimable, data->fBonus);
}

// R26 complete event executor; native 0063A720..0063A7E2.
EPerfectShift::~EPerfectShift()
{
    ISimable* isimable = ISimable::FindInstance(fhSimable);
    if (isimable && isimable->IsPlayer()) {
        VehicleRenderConn* connection = VehicleRenderConn::Find(isimable->GetWorldID());
        if (connection)
            connection->HandleEvent(VehicleRenderConn::E_PERFECT_SHIFT);
        GRacerInfo* racerInfo = GRaceStatus::Get().GetRacerInfo(isimable);
        if (racerInfo)
            racerInfo->IncPerfectShifts();
    }
}
