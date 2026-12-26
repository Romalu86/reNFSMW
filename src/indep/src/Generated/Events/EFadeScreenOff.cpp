#include "../../Identifiers/Gameplay.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../Identifiers/Vehicles.hpp"
void PcRequestDisplayFrameSkip(int frames);
#include "../../Main/Event.h"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../frontend/FEJoyInput.hpp"
#include "../../misc/GameFlow.hpp"

enum eSNDCTLSTATE;
void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);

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

class EFadeScreenOff : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fDurationScript;
    };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};

#pragma optimize("w", on)
EFadeScreenOff::~EFadeScreenOff()
{
    if (cFEng::Get()->IsPackagePushed("FadeScreen.fng")) {
        if (FEngIsScriptSet("FadeScreen.fng",PAINT_COLOR_KEY_BLACK,FADE_SCREEN_SCRIPT_SHOW_BLACK)
            && fDurationScript==FE_KEY_HIDE_INT)
            FEngSetScript("FadeScreen.fng",PAINT_COLOR_KEY_BLACK,FE_KEY_HIDE_INT,true);
        else if ((fDurationScript==FADE_SCREEN_SCRIPT_LOADING_TRANSITION || fDurationScript==FADE_SCREEN_SCRIPT_CINEMATIC_TRANSITION
                  || fDurationScript==FADE_SCREEN_SCRIPT_ALTERNATE_TRANSITION)
                 && FEngIsScriptSet("FadeScreen.fng",PAINT_COLOR_KEY_BLACK,FE_KEY_APPEAR_INT))
            FEngSetScript("FadeScreen.fng",PAINT_COLOR_KEY_BLACK,fDurationScript,true);
    }
    if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND
        && !cFEngJoyInput::Get()->IsJoyEnabled(JOYSTICK_PORT_ALL))
        cFEngJoyInput::Get()->JoyEnable(JOYSTICK_PORT_ALL,true);
    new (gCreationPoint) ESndGameState(11,false);
    SetSoundControlState(false,static_cast<eSNDCTLSTATE>(14),const_cast<char*>("EFadeScreenOff"));
}
#pragma optimize("", on)

const char* EFadeScreenOff::GetEventName() const
{
    return "EFadeScreenOff";
}

void EFadeScreenOff_MakeEvent_Callback(const void* staticData)
{
    const EFadeScreenOff::StaticData* data = static_cast<const EFadeScreenOff::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EFadeScreenOff))) EFadeScreenOff(data->fDurationScript);
}

EFadeScreenOff::EFadeScreenOff(int pDurationScript)
: Event(16),fDurationScript(pDurationScript)
{ PcRequestDisplayFrameSkip(2); }
