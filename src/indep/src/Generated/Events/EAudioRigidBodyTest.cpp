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

class EAudioRigidBodyTest : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EAudioRigidBodyTest();
    virtual ~EAudioRigidBodyTest();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EAudioRigidBodyTest::EAudioRigidBodyTest()
    : Event(16)
{
}
#pragma optimize("", on)

EAudioRigidBodyTest::~EAudioRigidBodyTest()
{
}

const char* EAudioRigidBodyTest::GetEventName() const
{
    return "EAudioRigidBodyTest";
}

void EAudioRigidBodyTest_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAudioRigidBodyTest) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAudioRigidBodyTest();
}
