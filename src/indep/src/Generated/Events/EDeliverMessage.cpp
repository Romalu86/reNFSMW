#include "../../Main/Event.h"
#include "../../misc/Hermes.h"
#include "../../../libs/support/utility/UCrc.h"
#include <new>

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

// Declaration names: PS2 type record 0x011F837C.
class EDeliverMessage : public Event
{
public:
    // Original nested type record 0x011F8370.
    struct StaticData : public Event::StaticData
    {
        Hermes::Message* fMessage;
        UCrc32 fPort;
    };
    EDeliverMessage(Hermes::Message* pMessage, UCrc32 pPort);
    virtual ~EDeliverMessage();
    virtual const char* GetEventName() const;
private:
    Hermes::Message* fMessage;
    UCrc32 fPort;
};

// PC00621490..006214DF. Original Send inline stores the port then calls Deliver.
#pragma optimize("w", on)
EDeliverMessage::~EDeliverMessage()
{
    fMessage->Send(fPort);
}
#pragma optimize("", on)

// PC 0x006214E0; PS2 procedure 0x011F86AC.
const char* EDeliverMessage::GetEventName() const
{
    return "EDeliverMessage";
}

// A04 additional original constructor
// PC 0x0062BA50; PS2 procedure 0x011F83AC.
EDeliverMessage::EDeliverMessage(Hermes::Message* pMessage, UCrc32 pPort)
    : Event(16)
{
    if (pMessage) {
        Hermes::Message* copy = reinterpret_cast<Hermes::Message*>(gCreationPoint);
        unsigned int size = pMessage->GetSize();
        std::memcpy(copy, pMessage, size);
        size = (size + 15U) & ~15U;
        SetSize(GetSize() + size);
        gCreationPoint += size;
        pMessage = copy;
    }
    fMessage = pMessage;
    fPort = pPort;
}

// PC 0x0062BB00; PS2 procedure 0x011F8724.
void EDeliverMessage_MakeEvent_Callback(const void* staticData)
{
    const EDeliverMessage::StaticData* data = static_cast<const EDeliverMessage::StaticData*>(staticData);
    new (gCreationPoint) EDeliverMessage(data->fMessage, data->fPort);
}
