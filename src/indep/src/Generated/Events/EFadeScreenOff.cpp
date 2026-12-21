void PcRequestDisplayFrameSkip(int frames);
#include "../../Main/Event.h"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../frontend/FEJoyInput.hpp"
#include "../../misc/GameFlow.hpp"

enum eSNDCTLSTATE;
void SetSoundControlState(bool,eSNDCTLSTATE,char*);

// Same complete original declaration as ESndGameState.cpp; no additional body.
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

// Declaration names: PS2 type record 0x011FF114.
class EFadeScreenOff : public Event
{
public:
    // Original nested type record 0x011FF108.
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

// PC0062C810..0062C944; original explicit destructor scope011FF270.
#pragma optimize("w", on)
EFadeScreenOff::~EFadeScreenOff()
{
    if (cFEng::Get()->IsPackagePushed("FadeScreen.fng")) {
        if (FEngIsScriptSet("FadeScreen.fng",0x027FF2DC,0xD42290DD)
            && fDurationScript==0x0016A259)
            FEngSetScript("FadeScreen.fng",0x027FF2DC,0x0016A259,true);
        else if ((fDurationScript==0x014035FB || fDurationScript==0x0161A918
                  || fDurationScript==0x01767F7E)
                 && FEngIsScriptSet("FadeScreen.fng",0x027FF2DC,0x5079C8F8))
            FEngSetScript("FadeScreen.fng",0x027FF2DC,fDurationScript,true);
    }
    if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND
        && !cFEngJoyInput::Get()->IsJoyEnabled(JOYSTICK_PORT_ALL))
        cFEngJoyInput::Get()->JoyEnable(JOYSTICK_PORT_ALL,true);
    new (gCreationPoint) ESndGameState(11,false);
    SetSoundControlState(false,static_cast<eSNDCTLSTATE>(14),const_cast<char*>("EFadeScreenOff"));
}
#pragma optimize("", on)

// PC 0x00621EE0; PS2 procedure 0x011FF78C.
const char* EFadeScreenOff::GetEventName() const
{
    return "EFadeScreenOff";
}


// PC 0x0062C950; PS2 procedure 0x011FF804.
void EFadeScreenOff_MakeEvent_Callback(const void* staticData)
{
    const EFadeScreenOff::StaticData* data = static_cast<const EFadeScreenOff::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EFadeScreenOff))) EFadeScreenOff(data->fDurationScript);
}


EFadeScreenOff::EFadeScreenOff(int pDurationScript)
: Event(16),fDurationScript(pDurationScript)
{ PcRequestDisplayFrameSkip(2); }
