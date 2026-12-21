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

// PC00621220..00621270.
#pragma optimize("w", on)
ECommitAudioAssets::~ECommitAudioAssets()
{
    if(g_pEAXSound) g_pEAXSound->CommitAssets();
}
#pragma optimize("", on)

// PC 0x00621210; PS2 procedure 0x011F660C.
ECommitAudioAssets::ECommitAudioAssets()
    : Event(16)
{
}

// PC 0x00621270; PS2 procedure 0x011F67D4.
const char* ECommitAudioAssets::GetEventName() const
{
    return "ECommitAudioAssets";
}


// PC 0x0062B520; PS2 procedure 0x011F684C.
void ECommitAudioAssets_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECommitAudioAssets) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECommitAudioAssets();
}
