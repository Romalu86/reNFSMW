#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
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

// Declaration names: PS2 type record 0x01216F4C.
class EPerfectLaunch : public Event
{
public:
    // Original nested type record 0x01216F40.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EPerfectLaunch(HSIMABLE__* phSimable, float pBonus);
    virtual ~EPerfectLaunch();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};

// PC 0x00623AD0; PS2 procedure 0x01216F7C.
#pragma optimize("w", on)
EPerfectLaunch::EPerfectLaunch(HSIMABLE__* phSimable, float pBonus)
    : Event(16),
      fhSimable(phSimable),
      fBonus(pBonus)
{
}
#pragma optimize("", on)

// PC 0x00623AF0; PS2 procedure 0x01217498.
const char* EPerfectLaunch::GetEventName() const
{
    return "EPerfectLaunch";
}


// PC 0x0062F3A0; PS2 procedure 0x01217510.
void EPerfectLaunch_MakeEvent_Callback(const void* staticData)
{
    const EPerfectLaunch::StaticData* data = static_cast<const EPerfectLaunch::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPerfectLaunch) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPerfectLaunch(data->fhSimable, data->fBonus);
}

// Existing native call boundaries; declarations add no definition credit.
char* GetTranslatedString(int hash);

// R26 complete event executor; native 0063A600..0063A718.
EPerfectLaunch::~EPerfectLaunch()
{
    ISimable* isimable = ISimable::FindInstance(fhSimable);
    if (isimable && isimable->IsPlayer()) {
        VehicleRenderConn* connection = VehicleRenderConn::Find(isimable->GetWorldID());
        if (connection)
            connection->HandleEvent(VehicleRenderConn::E_PERFECT_LAUNCH);
        IHud* hud = isimable->GetPlayer()->GetHud();
        if (hud) {
            IGenericMessage* message;
            hud->PcQueryInterface<IGenericMessage>(&message);
            if (message)
                message->RequestGenericMessage(GetTranslatedString(static_cast<int>(0xB1E2E5C2u)),
                    false, 0xA19BB14Cu, 0, 0, GenericMessage_Priority_3);
        }
    }
}
