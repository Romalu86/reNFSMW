#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../world/CarLoader.hpp"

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

// Declaration names: PS2 type record 0x011F699C.
class ECommitRenderAssets : public Event
{
public:
    // Original nested type record 0x011F6990.
    struct StaticData : public Event::StaticData
    {
    };
    ECommitRenderAssets();
    virtual ~ECommitRenderAssets();
    virtual const char* GetEventName() const;
};

// PC00621290..006212DF.
#pragma optimize("w", on)
ECommitRenderAssets::~ECommitRenderAssets()
{
    TheCarLoader.BeginLoading(0,0);
}
#pragma optimize("", on)

// PC 0x00621280; PS2 procedure 0x011F69CC.
ECommitRenderAssets::ECommitRenderAssets()
    : Event(16)
{
}

// PC 0x006212E0; PS2 procedure 0x011F6B70.
const char* ECommitRenderAssets::GetEventName() const
{
    return "ECommitRenderAssets";
}


// PC 0x0062B580; PS2 procedure 0x011F6BE8.
void ECommitRenderAssets_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECommitRenderAssets) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECommitRenderAssets();
}
