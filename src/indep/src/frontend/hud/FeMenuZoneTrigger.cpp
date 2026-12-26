#include "../../Identifiers/Events.hpp"
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../eaxsound/EAXSound.hpp"
#include "../database/FEDatabase.hpp"
#include "../FEManager.hpp"
#include "../menuscreens/safehouse/Customize/FECustomize.hpp"
#include "../../Generated/Messages/MEnterSafeHouse.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../Gameplay/GActivity.h"
#include "../../Main/Event.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeMenuZoneTrigger.hpp"

bool MenuZoneTrigger::ShouldSeeMenuZoneCluster()
{ return GRaceStatus::Get().GetPlayMode()==0; }

bool MenuZoneTrigger::IsType(const char* t)
{ return bStrCmp(mZoneType,t)==0; }

class ERequestEventInfoDialog : public Event
{
public:
    struct StaticData : public Event::StaticData { int fJoyPort; GRuntimeInstance* fRaceActivity; };
    ERequestEventInfoDialog(int pJoyPort, GRuntimeInstance* pRaceActivity);
    virtual ~ERequestEventInfoDialog();
    virtual const char* GetEventName() const;
private:
    int fJoyPort;
    GRuntimeInstance* fRaceActivity;
};

bool MenuZoneTrigger::IsPlayerInsideTrigger()
{
    return FEngIsScriptSet(mEventIcon, FE_KEY_BLINK_INT);
}

void MenuZoneTrigger::RequestEventInfoDialog(int port)
{
    if (mpRaceActivity)
    {
        GRaceParameters* parms = GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(mpRaceActivity));
        if (parms && parms->GetIsBossRace())
            new ERaceSheetOn(3);
        else
            new ERequestEventInfoDialog(port, mpRaceActivity);
    }
}

void MenuZoneTrigger::RequestZoneInfoDialog(int port )
{
    if (bStrCmp(mZoneType, "safehouse") == 0 || bStrCmp(mZoneType, "carlot") == 0 || bStrCmp(mZoneType, "customshop") == 0)
        MEnterSafeHouse(mZoneType).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL_INT));
}

void MenuZoneTrigger::RequestDoAction()
{
    if (bStrCmp(mZoneType, "safehouse") == 0)
        new EQuitToFE(GARAGETYPE_CAREER_SAFEHOUSE, "MainMenu_Sub.fng");
    else if (bStrCmp(mZoneType, "carlot") == 0)
        new EQuitToFE(GARAGETYPE_CAR_LOT, "Car_Select.fng");
    else if (bStrCmp(mZoneType, "customshop") == 0)
    {
        FEPlayerCarDB* stable = FEDatabase->GetPlayerCarStable(0);
        FECarRecord* record = stable->GetCarRecordByHandle(FEDatabase->GetCareerSettings()->GetCurrentCar());
        if (record->Customization != FE_RECORD_INVALID_HANDLE)
        {
            BeginCarCustomize(CEP_GAMEPLAY, record);
            new EQuitToFE(GARAGETYPE_CUSTOMIZATION_SHOP, "CustomizeMain.fng");
        }
    }
}

MenuZoneTrigger::MenuZoneTrigger(UTL::COM::Object* pOuter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,HUD_FEATURE_MENU_ZONE_TRIGGER),IMenuZoneTrigger(pOuter),mZoneType(0),
      mpRaceActivity(0),mbShowingForAutoSave(false),mbInsideTrigger(false),
      pcAutoSaveTimestamp()
{
    pcMechanicGroup=RegisterGroup(FEHashUpper("Engage_Mechanic"));
    mEventIcon=RegisterImage(FEHashUpper("EventIcon"));
    pcAutoSaveGroup=RegisterGroup(FE_KEY_AUTO_SAVE_GROUP);
}

void MenuZoneTrigger::HideDPadButtonPC()
{
    if(!FEngIsScriptSet(mEventIcon,FE_KEY_LEAVE) && !FEngIsScriptSet(mEventIcon,FE_KEY_HIDE))
        FEngSetScript(mEventIcon,FE_KEY_LEAVE,true);
    if(!FEngIsScriptSet(pcAutoSaveGroup,FE_KEY_LEAVE) && !FEngIsScriptSet(pcAutoSaveGroup,FE_KEY_HIDE))
        FEngSetScript(pcAutoSaveGroup,FE_KEY_LEAVE,true);
    FEObject* feObject=FEngFindObject(GetPackageName(),FE_KEY_MENU_ZONE_PROMPT);
    if(feObject && !FEngIsScriptSet(feObject,FE_KEY_LEAVE) && !FEngIsScriptSet(feObject,FE_KEY_INIT))
        FEngSetScript(feObject,FE_KEY_LEAVE,true);
    feObject=FEngFindObject(GetPackageName(),FE_KEY_MENU_ZONE_ALTERNATE);
    if(feObject && !FEngIsScriptSet(feObject,FE_KEY_LEAVE) && !FEngIsScriptSet(feObject,FE_KEY_INIT))
        FEngSetScript(feObject,FE_KEY_LEAVE,true);
    feObject=FEngFindObject(GetPackageName(),FE_KEY_MENU_ZONE_EXIT);
    if(feObject && !FEngIsScriptSet(feObject,FE_KEY_LEAVE) && !FEngIsScriptSet(feObject,FE_KEY_INIT))
        FEngSetScript(feObject,FE_KEY_LEAVE,true);
    feObject=FEngFindObject(GetPackageName(),FE_KEY_MENU_ZONE_DISMISS);
    if(feObject && !FEngIsScriptSet(feObject,FE_KEY_LEAVE) && !FEngIsScriptSet(feObject,FE_KEY_INIT))
        FEngSetScript(feObject,FE_KEY_LEAVE,true);
    if(FEngIsScriptSet(pcMechanicGroup,FE_KEY_APPEAR))
        FEngSetScript(pcMechanicGroup,FE_KEY_LEAVE,true);
}

void MenuZoneTrigger::PulseDPadButtonPC(int direction,FEObject* icon)
{
    HideDPadButtonPC();
    if(icon && !FEngIsScriptSet(icon,FE_KEY_APPEAR) && !FEngIsScriptSet(icon,FE_KEY_BLINK))
        FEngSetScript(icon,FE_KEY_APPEAR,true);
    if(direction!=0) {
        unsigned int hash=0;
        switch(direction) {
        case 1: hash=FE_KEY_MENU_ZONE_PROMPT; break;
        case 2: hash=FE_KEY_MENU_ZONE_ALTERNATE; break;
        case 3: hash=FE_KEY_MENU_ZONE_DISMISS; break;
        case 4: hash=FE_KEY_MENU_ZONE_EXIT; break;
        default: break;
        }
        FEObject* feObject=FEngFindObject(GetPackageName(),hash);
        if(!feObject || FEngIsScriptSet(feObject,FE_KEY_APPEAR)) return;
        FEngSetScript(feObject,FE_KEY_APPEAR,true);
    } else {
        if(FEngIsScriptSet(pcMechanicGroup,FE_KEY_APPEAR)) return;
        FEngSetScript(pcMechanicGroup,FE_KEY_APPEAR,true);
    }
    g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(19));
}

void MenuZoneTrigger::EnterTrigger(GRuntimeInstance* pRaceActivity)
{
    FEImage* icon=mEventIcon;
    mbInsideTrigger=true;
    mpRaceActivity=pRaceActivity;
    PulseDPadButtonPC(1,icon);
    GActivity* activity=static_cast<GActivity*>(mpRaceActivity);
    GRaceParameters* race=GRaceDatabase::Get().GetRaceFromActivity(activity);
    unsigned int hash=FEDatabase->GetRaceIconHash(race->GetRaceType());
    FEngSetTextureHash(mEventIcon,hash);
}

void MenuZoneTrigger::EnterTrigger(const char* zoneType)
{
    FEImage* icon=mEventIcon;
    mbInsideTrigger=true;
    mZoneType=zoneType;
    PulseDPadButtonPC(1,icon);
    unsigned int hash=FEDatabase->GetSafehouseIconHash(zoneType);
    FEngSetTextureHash(mEventIcon,hash);
}

void MenuZoneTrigger::ExitTrigger()
{
    mbInsideTrigger=false;
    mZoneType=0;
    mpRaceActivity=0;
    HideDPadButtonPC();
}

void MenuZoneTrigger::EnterTriggerForAutoSave()
{
    mbShowingForAutoSave=true;
}

void MenuZoneTrigger::Update(IPlayer* player)
{
    if(mbShowingForAutoSave) {
        mbShowingForAutoSave=false;
        pcAutoSaveTimestamp=WorldTimer;
        PulseDPadButtonPC(4,pcAutoSaveGroup);
    } else if(pcAutoSaveTimestamp.IsSet()) {
        int ticks=static_cast<int>(static_cast<unsigned int>(WorldTimer.GetPackedTime())-
                                   static_cast<unsigned int>(pcAutoSaveTimestamp.GetPackedTime()));
        long double elapsed=static_cast<float>(ticks)*static_cast<float>(0.00025f);
        if(!(elapsed>=6.0L)) return;
        pcAutoSaveTimestamp.ResetLow();
        if(mbInsideTrigger) PulseDPadButtonPC(1,mEventIcon);
        else HideDPadButtonPC();
    }
}
