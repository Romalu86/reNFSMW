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

// Declaration names: PS2 type record 0x011EC6D0.
class EAudioRigidBodyTest : public Event
{
public:
    // Original nested type record 0x011EC6C4.
    struct StaticData : public Event::StaticData
    {
    };
    EAudioRigidBodyTest();
    virtual ~EAudioRigidBodyTest();
    virtual const char* GetEventName() const;
};

// PC 0x00620590; PS2 procedure 0x011EC700.
#pragma optimize("w", on)
EAudioRigidBodyTest::EAudioRigidBodyTest()
    : Event(16)
{
}
#pragma optimize("", on)

// PC 0x006205A0; PS2 procedure 0x011EC808.
EAudioRigidBodyTest::~EAudioRigidBodyTest()
{
}

// PC 0x006205B0; PS2 procedure 0x011EC880.
const char* EAudioRigidBodyTest::GetEventName() const
{
    return "EAudioRigidBodyTest";
}


// PC 0x0062A840; PS2 procedure 0x011EC8F8.
void EAudioRigidBodyTest_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAudioRigidBodyTest) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAudioRigidBodyTest();
}
