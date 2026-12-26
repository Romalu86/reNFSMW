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

class EDeliverMessage : public Event
{
public:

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

#pragma optimize("w", on)
EDeliverMessage::~EDeliverMessage()
{
    fMessage->Send(fPort);
}
#pragma optimize("", on)

const char* EDeliverMessage::GetEventName() const
{
    return "EDeliverMessage";
}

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

void EDeliverMessage_MakeEvent_Callback(const void* staticData)
{
    const EDeliverMessage::StaticData* data = static_cast<const EDeliverMessage::StaticData*>(staticData);
    new (gCreationPoint) EDeliverMessage(data->fMessage, data->fPort);
}
