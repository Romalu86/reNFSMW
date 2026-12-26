#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../eaxsound/EAXSound.hpp"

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

#pragma optimize("w", on)
ECommitAudioAssets::~ECommitAudioAssets()
{
    if(g_pEAXSound) g_pEAXSound->CommitAssets();
}
#pragma optimize("", on)

ECommitAudioAssets::ECommitAudioAssets()
    : Event(16)
{
}

const char* ECommitAudioAssets::GetEventName() const
{
    return "ECommitAudioAssets";
}

void ECommitAudioAssets_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECommitAudioAssets) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECommitAudioAssets();
}
