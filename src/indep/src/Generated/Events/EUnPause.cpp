#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/FEManager.hpp"
#include "../../Sim/Simulation.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GRaceDatabase.h"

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

// Declaration names: PS2 type record 0x01237658.


// PC 00625880; the PC retains the final race-type query, even though its result is unused.
#pragma optimize("w", on)
EUnPause::~EUnPause()
{
    cFEng::Get()->QueuePackagePop(0);
    FEManager::Get()->AllowControllerError(false);
    if (Sim::GetUserMode()!=static_cast<Sim::eUserMode>(1)
        && GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters())
        GRaceStatus::Get().GetRaceParameters()->GetRaceType();
}
#pragma optimize("", on)

// PC 0x00625870; PS2 procedure 0x01237688.
EUnPause::EUnPause()
    : Event(16)
{
}

// PC 0x00625900; PS2 procedure 0x01237B08.
const char* EUnPause::GetEventName() const
{
    return "EUnPause";
}


// PC 0x00632190; PS2 procedure 0x01237B80.
void EUnPause_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EUnPause) + 15U) & ~15U;
    if (memory)
        ::new (memory) EUnPause();
}
