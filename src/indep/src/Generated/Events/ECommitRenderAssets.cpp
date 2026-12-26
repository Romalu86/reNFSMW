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

class ECommitRenderAssets : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ECommitRenderAssets();
    virtual ~ECommitRenderAssets();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
ECommitRenderAssets::~ECommitRenderAssets()
{
    TheCarLoader.BeginLoading(0,0);
}
#pragma optimize("", on)

ECommitRenderAssets::ECommitRenderAssets()
    : Event(16)
{
}

const char* ECommitRenderAssets::GetEventName() const
{
    return "ECommitRenderAssets";
}

void ECommitRenderAssets_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECommitRenderAssets) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECommitRenderAssets();
}
