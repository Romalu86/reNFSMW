#include "../../interfaces/simables/ISimable.h"
#include "../../world/VehicleRenderConn.h"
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

// Declaration names: PS2 type record 0x012087C8.
class EMissShift : public Event
{
public:
    // Original nested type record 0x012087BC.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EMissShift(HSIMABLE__* phSimable, float pBonus);
    virtual ~EMissShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};

// PC 0x006226F0; PS2 procedure 0x012087F8.
#pragma optimize("w", on)
EMissShift::EMissShift(HSIMABLE__* phSimable, float pBonus)
    : Event(16),
      fhSimable(phSimable),
      fBonus(pBonus)
{
}
#pragma optimize("", on)

// PC 0x00622710; PS2 procedure 0x01208BF4.
const char* EMissShift::GetEventName() const
{
    return "EMissShift";
}


// PC 0x0062D7B0; PS2 procedure 0x01208C6C.
void EMissShift_MakeEvent_Callback(const void* staticData)
{
    const EMissShift::StaticData* data = static_cast<const EMissShift::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EMissShift) + 15U) & ~15U;
    if (memory)
        ::new (memory) EMissShift(data->fhSimable, data->fBonus);
}

// R26 complete event executor; native 00638F00..00638FAC.
EMissShift::~EMissShift()
{
    ISimable* isimable = ISimable::FindInstance(fhSimable);
    if (isimable && isimable->IsPlayer()) {
        VehicleRenderConn* connection = VehicleRenderConn::Find(isimable->GetWorldID());
        if (connection)
            connection->HandleEvent(VehicleRenderConn::E_MISS_SHIFT);
    }
}
