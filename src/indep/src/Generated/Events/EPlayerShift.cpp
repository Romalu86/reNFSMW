#include "../../interfaces/simables/ISimable.h"
#include "../../world/VehicleRenderConn.h"
#include "../../Main/Event.h"
#include "../../Physics/PhysicsTypes.h"
struct HSIMABLE__;
class EPlayerShift : public Event {
public:
    EPlayerShift(HSIMABLE__*,ShiftStatus,bool,GearID,GearID);
    virtual ~EPlayerShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable; ShiftStatus fStatus; bool fAutomatic; GearID fFrom; GearID fTo;
};


#pragma optimize("w", on)
EPlayerShift::EPlayerShift(HSIMABLE__* simable,ShiftStatus status,bool automatic,GearID from,GearID to)
    : Event(32),fhSimable(simable),fStatus(status),fAutomatic(automatic),fFrom(from),fTo(to)
{
}
#pragma optimize("", on)


const char* EPlayerShift::GetEventName() const
{
    return "EPlayerShift";
}

// R26 complete event executor; native 0063A890..0063A937.
EPlayerShift::~EPlayerShift()
{
    ISimable* isimable = ISimable::FindInstance(fhSimable);
    if (isimable && isimable->IsPlayer()) {
        VehicleRenderConn* connection = VehicleRenderConn::Find(isimable->GetWorldID());
        if (connection && fTo != G_NEUTRAL)
        {
            if (fTo > fFrom)
                connection->HandleEvent(VehicleRenderConn::E_UPSHIFT);
            else
                connection->HandleEvent(VehicleRenderConn::E_DOWNSHIFT);
        }
    }
}

namespace {
// Exact native24-byte consumed payload; no unobserved field or allocation claim.
struct PlayerShiftEventParameters {
    unsigned int eventID;
    HSIMABLE__* simable;
    ShiftStatus status;
    bool automatic;
    GearID from,to;
};
static_assert(sizeof(PlayerShiftEventParameters)==24,"Native consumed shift event payload");
}
// Whole native62F590..62F5DB. The existing constructor owns all observed fields.
void EPlayerShift_MakeEvent_Callback(const void* staticData)
{
    const PlayerShiftEventParameters* data=static_cast<const PlayerShiftEventParameters*>(staticData);
    new EPlayerShift(data->simable,data->status,data->automatic,data->from,data->to);
}
