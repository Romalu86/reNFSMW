#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/menuscreens/safehouse/career/uiRepSheetRivalFlow.hpp"
#include "../../misc/GameFlow.hpp"
#include "../../Main/Event.h"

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

// Declaration names: PS2 type record 0x01206BF0.
class ELoadingScreenOff : public Event
{
public:
    // Original nested type record 0x01206BE4.
    struct StaticData : public Event::StaticData
    {
    };
    ELoadingScreenOff();
    virtual ~ELoadingScreenOff();
    virtual const char* GetEventName() const;
};

// PC 0x00622670; PS2 procedure 0x01207028.
const char* ELoadingScreenOff::GetEventName() const
{
    return "ELoadingScreenOff";
}


// PC 0x0062D520; PS2 procedure 0x012070A0.
void ELoadingScreenOff_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(ELoadingScreenOff))) ELoadingScreenOff();
}



const char* GetLoadingScreenPackageName();


#pragma optimize("w", on)
ELoadingScreenOff::ELoadingScreenOff() : Event(16)
{
    cFEng* feng=cFEng::Get();
    const char* package=GetLoadingScreenPackageName();
    if (feng->IsPackageInControl(package))
    {
        cFEng::Get()->QueuePackagePop(0);
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
            new (static_cast<int>(sizeof(EFadeScreenOn))) EFadeScreenOn(false);
    }
}
#pragma optimize("", on)


ELoadingScreenOff::~ELoadingScreenOff()
{
    if (uiRepSheetRivalFlow::Get() && uiRepSheetRivalFlow::Get()->GetStage()==6)
        uiRepSheetRivalFlow::Get()->Next();
}
