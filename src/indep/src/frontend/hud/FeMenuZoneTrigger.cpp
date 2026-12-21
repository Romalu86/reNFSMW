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

// PC 00569010 | PS2 ShouldSeeMenuZoneCluster__15MenuZoneTrigger
bool MenuZoneTrigger::ShouldSeeMenuZoneCluster()
{ return GRaceStatus::Get().GetPlayMode()==0; }

// PC 00569170 | PS2 IsType__15MenuZoneTriggerPCc
bool MenuZoneTrigger::IsType(const char* t)
{ return bStrCmp(mZoneType,t)==0; }

// Original complete Event declarations used by this consumer. Implementations retain their owners.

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

// PC 00569030; installed IMenuZoneTrigger entry.
bool MenuZoneTrigger::IsPlayerInsideTrigger()
{
    return FEngIsScriptSet(mEventIcon, 0x0280164F);
}

// PC 00569050; Event allocator sizes12/16 and complete original declarations.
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

// PC 00569100; exact native three-way zone comparison and message post.
void MenuZoneTrigger::RequestZoneInfoDialog(int port )
{
    if (bStrCmp(mZoneType, "safehouse") == 0 || bStrCmp(mZoneType, "carlot") == 0 || bStrCmp(mZoneType, "customshop") == 0)
        MEnterSafeHouse(mZoneType).Post(UCrc32(0x20D60DBF));
}



// PC 0058C640; the three original zone actions and gameplay customization entry.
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
        if (record->Customization != 0xFF)
        {
            BeginCarCustomize(CEP_GAMEPLAY, record);
            new EQuitToFE(GARAGETYPE_CUSTOMIZATION_SHOP, "CustomizeMain.fng");
        }
    }
}

// Full PC005A0530..005A0639, base COM registration and native resources.
MenuZoneTrigger::MenuZoneTrigger(UTL::COM::Object* pOuter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,0x400000ull),IMenuZoneTrigger(pOuter),mZoneType(0),
      mpRaceActivity(0),mbShowingForAutoSave(false),mbInsideTrigger(false),
      pcAutoSaveTimestamp()
{
    pcMechanicGroup=RegisterGroup(FEHashUpper("Engage_Mechanic"));
    mEventIcon=RegisterImage(FEHashUpper("EventIcon"));
    pcAutoSaveGroup=RegisterGroup(0xDA8141D4u);
}

// Complete real standalone PC00569190..00569365, provisional spelling.
void MenuZoneTrigger::HideDPadButtonPC()
{
    if(!FEngIsScriptSet(mEventIcon,0x033113ACu) && !FEngIsScriptSet(mEventIcon,0x0016A259u))
        FEngSetScript(mEventIcon,0x033113ACu,true);
    if(!FEngIsScriptSet(pcAutoSaveGroup,0x033113ACu) && !FEngIsScriptSet(pcAutoSaveGroup,0x0016A259u))
        FEngSetScript(pcAutoSaveGroup,0x033113ACu,true);
    FEObject* object=FEngFindObject(GetPackageName(),0x0A729B1Bu);
    if(object && !FEngIsScriptSet(object,0x033113ACu) && !FEngIsScriptSet(object,0x001744B3u))
        FEngSetScript(object,0x033113ACu,true);
    object=FEngFindObject(GetPackageName(),0x717C82AEu);
    if(object && !FEngIsScriptSet(object,0x033113ACu) && !FEngIsScriptSet(object,0x001744B3u))
        FEngSetScript(object,0x033113ACu,true);
    object=FEngFindObject(GetPackageName(),0xA206A0B4u);
    if(object && !FEngIsScriptSet(object,0x033113ACu) && !FEngIsScriptSet(object,0x001744B3u))
        FEngSetScript(object,0x033113ACu,true);
    object=FEngFindObject(GetPackageName(),0x7180B901u);
    if(object && !FEngIsScriptSet(object,0x033113ACu) && !FEngIsScriptSet(object,0x001744B3u))
        FEngSetScript(object,0x033113ACu,true);
    if(FEngIsScriptSet(pcMechanicGroup,0x5079C8F8u))
        FEngSetScript(pcMechanicGroup,0x033113ACu,true);
}

// Native PC signature differs from PS2 PulseDPadButton(enum,bool): its second
// argument is a real FEObject pointer and direction0 is an additional mode.
void MenuZoneTrigger::PulseDPadButtonPC(int direction,FEObject* icon)
{
    HideDPadButtonPC();
    if(icon && !FEngIsScriptSet(icon,0x5079C8F8u) && !FEngIsScriptSet(icon,0x0280164Fu))
        FEngSetScript(icon,0x5079C8F8u,true);
    if(direction!=0) {
        unsigned int hash=0;
        switch(direction) {
        case 1: hash=0x0A729B1Bu; break;
        case 2: hash=0x717C82AEu; break;
        case 3: hash=0x7180B901u; break;
        case 4: hash=0xA206A0B4u; break;
        default: break;
        }
        FEObject* object=FEngFindObject(GetPackageName(),hash);
        if(!object || FEngIsScriptSet(object,0x5079C8F8u)) return;
        FEngSetScript(object,0x5079C8F8u,true);
    } else {
        if(FEngIsScriptSet(pcMechanicGroup,0x5079C8F8u)) return;
        FEngSetScript(pcMechanicGroup,0x5079C8F8u,true);
    }
    g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(19));
}

// PC interface secondary vtable8A24F8 slot5; receiver is complete-object+30.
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

// PC interface secondary vtable8A24F8 slot4, complete byte range0057BDE0..BE9C.
void MenuZoneTrigger::EnterTrigger(const char* zoneType)
{
    FEImage* icon=mEventIcon;
    mbInsideTrigger=true;
    mZoneType=zoneType;
    PulseDPadButtonPC(1,icon);
    unsigned int hash=FEDatabase->GetSafehouseIconHash(zoneType);
    FEngSetTextureHash(mEventIcon,hash);
}

// PC interface slot6. All three native state writes precede the real tail call.
void MenuZoneTrigger::ExitTrigger()
{
    mbInsideTrigger=false;
    mZoneType=0;
    mpRaceActivity=0;
    HideDPadButtonPC();
}

// PC interface slot7; original explicit flag-setting method.
void MenuZoneTrigger::EnterTriggerForAutoSave()
{
    mbShowingForAutoSave=true;
}

// Full PC0057BBC0..0057BD0F. The timer compare retains extended x87 precision.
void MenuZoneTrigger::Update(IPlayer*)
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
