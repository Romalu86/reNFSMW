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

// Declaration names: PS2 type record 0x011EC964.
class EAudioSmackableTest : public Event
{
public:
    // Original nested type record 0x011EC958.
    struct StaticData : public Event::StaticData
    {
        float fTestRadius;
    };
    EAudioSmackableTest(float pTestRadius);
    virtual ~EAudioSmackableTest();
    virtual const char* GetEventName() const;
private:
    float fTestRadius;
};

// PC 0x006205C0; PS2 procedure 0x011EC994.
#pragma optimize("w", on)
EAudioSmackableTest::EAudioSmackableTest(float pTestRadius)
    : Event(16),
      fTestRadius(pTestRadius)
{
}
#pragma optimize("", on)

// PC 0x006205E0; PS2 procedure 0x011ECAA8.
EAudioSmackableTest::~EAudioSmackableTest()
{
}

// PC 0x006205F0; PS2 procedure 0x011ECB20.
const char* EAudioSmackableTest::GetEventName() const
{
    return "EAudioSmackableTest";
}


// PC 0x0062A8A0; PS2 procedure 0x011ECB98.
void EAudioSmackableTest_MakeEvent_Callback(const void* staticData)
{
    const EAudioSmackableTest::StaticData* data = static_cast<const EAudioSmackableTest::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAudioSmackableTest) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAudioSmackableTest(data->fTestRadius);
}
