#include <new>
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../frontend/FEJoyInput.hpp"
#include "../../frontend/FEManager.hpp"
#include "../../misc/GameFlow.hpp"
void PcRequestDisplayFrameSkip(int frames);
enum eSNDCTLSTATE;
void SetSoundControlState(bool,eSNDCTLSTATE,char*);
#include "../../Main/Event.h"

class ESndGameState : public Event
{
public:
    struct StaticData : public Event::StaticData { int fState; bool fTurningOn; };
    ESndGameState(int pState,bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};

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

// Declaration names: PS2 type record 0x011FF894.



// PC 0x00621EF0; PS2 procedure 0x011FFFC0.
#pragma optimize("w", on)
EFadeScreenOn::~EFadeScreenOn()
{
}
#pragma optimize("", on)

// PC 0x00621F00; PS2 procedure 0x01200038.
const char* EFadeScreenOn::GetEventName() const
{
    return "EFadeScreenOn";
}



void EFadeScreenOn_MakeEvent_Callback(const void* staticData)
{
    const EFadeScreenOn::StaticData* data=static_cast<const EFadeScreenOn::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EFadeScreenOn))) EFadeScreenOn(data->fPcFastFade);
}


EFadeScreenOn::EFadeScreenOn(bool pcFastFade)
: Event(16),fPcFastFade(pcFastFade)
{
    PcRequestDisplayFrameSkip(2);
    if(!cFEng::Get()->IsPackagePushed("FadeScreen.fng"))
        cFEng::Get()->PushNoControlPackage("FadeScreen.fng",static_cast<FE_PACKAGE_PRIORITY>(0x67));
    if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND
       && cFEngJoyInput::Get()->IsJoyEnabled(JOYSTICK_PORT_ALL))
        cFEngJoyInput::Get()->JoyDisable(JOYSTICK_PORT_ALL,true);
    FEManager::Get()->SuppressControllerError(true);
    if(!FEngIsScriptSet("FadeScreen.fng",0x027FF2DC,0x5079C8F8))
        {
            if (fPcFastFade)
                FEngSetScript("FadeScreen.fng",0x027FF2DC,0xD42290DD,true);
            else
                FEngSetScript("FadeScreen.fng",0x027FF2DC,0x5079C8F8,true);
        }
    void* memory=Event::operator new(16);
    if(memory)::new(memory) ESndGameState(11,true);
    SetSoundControlState(true,static_cast<eSNDCTLSTATE>(14),const_cast<char*>("EFadeScreenOn"));
}
