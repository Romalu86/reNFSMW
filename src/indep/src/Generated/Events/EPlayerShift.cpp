#include "../../interfaces/simables/ISimable.h"
#include "../../world/VehicleRenderConn.h"
#include "../../Main/Event.h"
#include "../../Physics/PhysicsTypes.h"
struct HSIMABLE__;
class EPlayerShift : public Event {
public:
    EPlayerShift(HSIMABLE__* phSimable,ShiftStatus pStatus,bool pAutomatic,GearID pFrom,GearID pTo);
    virtual ~EPlayerShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable; ShiftStatus fStatus; bool fAutomatic; GearID fFrom; GearID fTo;
};

#pragma optimize("w", on)
EPlayerShift::EPlayerShift(HSIMABLE__* phSimable,ShiftStatus pStatus,bool pAutomatic,GearID pFrom,GearID pTo)
    : Event(32),fhSimable(phSimable),fStatus(pStatus),fAutomatic(pAutomatic),fFrom(pFrom),fTo(pTo)
{
}
#pragma optimize("", on)

const char* EPlayerShift::GetEventName() const
{
    return "EPlayerShift";
}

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

struct PlayerShiftEventParameters {
    unsigned int eventID;
    HSIMABLE__* simable;
    ShiftStatus status;
    bool automatic;
    GearID from,to;
};

}

void EPlayerShift_MakeEvent_Callback(const void* staticData)
{
    const PlayerShiftEventParameters* data=static_cast<const PlayerShiftEventParameters*>(staticData);
    new EPlayerShift(data->simable,data->status,data->automatic,data->from,data->to);
}
