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

class EAudioSmackableTest : public Event
{
public:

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

#pragma optimize("w", on)
EAudioSmackableTest::EAudioSmackableTest(float pTestRadius)
    : Event(16),
      fTestRadius(pTestRadius)
{
}
#pragma optimize("", on)

EAudioSmackableTest::~EAudioSmackableTest()
{
}

const char* EAudioSmackableTest::GetEventName() const
{
    return "EAudioSmackableTest";
}

void EAudioSmackableTest_MakeEvent_Callback(const void* staticData)
{
    const EAudioSmackableTest::StaticData* data = static_cast<const EAudioSmackableTest::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAudioSmackableTest) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAudioSmackableTest(data->fTestRadius);
}
