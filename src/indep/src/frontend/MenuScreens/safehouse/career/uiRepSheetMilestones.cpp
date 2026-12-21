#include "uiRepSheetMilestones.hpp"
#include <new>
#include "../../../database/FEDatabase.hpp"
#include "../../../../Gameplay/GMilestone.h"
#include "../../../../Gameplay/GManager.h"
#include "../../../../Gameplay/GSpeedTrap.h"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../../../bware/inc/bware.hpp"
char* GetLocalizedString(unsigned int);
extern int iCurrentViewBin;
#pragma bss_seg(".bss$198")
MilestoneDatum* theMilestone;
#pragma bss_seg(MW_ZERO_SECTION)

#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../../Main/Event.h"
#include <cstdarg>
int FEngMapJoyParamToJoyport(int feng_param);
#include "../../../RaceStarter.hpp"
class ERaceSheetOff : public Event
{
public:
    struct StaticData : public Event::StaticData {};
    ERaceSheetOff();
    virtual ~ERaceSheetOff();
    virtual const char* GetEventName() const;
};
// Original CPP-local static interfaces and SubTitler declaration are repeated.
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig; class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};

// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../../SubTitle.hpp"
#include "../../common/FEAnyTutorialScreen.hpp"
#include "../../ingame/InGameTutorialScreen.hpp"
// Original spelling is unavailable for PC data8F3224; declaration only.
extern const char* const pursuitTutorialMovie = "pursuit_tutorial";

// PC 0052FB70. Native receiver is the ArrayScroller base at screen+2C.
void uiRepSheetMilestones::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();
    const char* currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x5A856A34u),"%d",GetCurrentDatumNum()+1);
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x2D4D22C8u),"%d",GetNumDatum());
    currentPackageName=GetPackageName();
    unsigned int amount=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    FEPrintf(currentPackageName,static_cast<int>(0xB514E2D8u),"%s %$d",GetLocalizedString(0xCE6B99B1u),amount);
    amount=FEDatabase->GetCareerSettings()->CurrentCash;
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0xF91A59F6u),"%s %$d",GetLocalizedString(0x073B79E0u),amount);
    MilestoneDatum* current=static_cast<MilestoneDatum*>(GetCurrentDatum());
    if (!current) return;
    if (current->GetType()==0) {
        GMilestone* pMilestone=current->my_milestone;
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,0xF97EC5D5u,FEDatabase->GetMilestoneIconHash(pMilestone->GetTypeKey(),true));
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0xB21D69BDu),"%$0.0f",static_cast<double>(pMilestone->GetBounty()));
        float goal=pMilestone->GetRequiredValue();
        char buf[32];
        bSNPrintf(buf,32,"%$0.0f",FEDatabase->IsMilestoneTimeFormat(static_cast<int>(pMilestone->GetTypeKey()))
            ?static_cast<double>(goal)*static_cast<double>(0.01666666753590107f)
            :static_cast<double>(goal));
        currentPackageName=GetPackageName();
        int tag=pMilestone->GetLocalizationTag();
        FEPrintf(currentPackageName,static_cast<int>(0x028049D6u),
            GetLocalizedString(FEDatabase->GetMilestoneDescHash(static_cast<unsigned int>(tag))),buf,buf);
    } else {
        GSpeedTrap* pSpeedTrap=static_cast<SpeedTrapDatum*>(current)->my_speedtrap;
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,0xF97EC5D5u,FEDatabase->GetRaceIconHash(static_cast<GRace::Type>(5)));
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0xB21D69BDu),"%$0.0f",static_cast<double>(pSpeedTrap->GetBounty()));
        float value=pSpeedTrap->GetTriggerSpeed();
        const char* distUnits;
        if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
            value=static_cast<float>(static_cast<int>(static_cast<double>(value)*static_cast<double>(3.5999999046325684f)));
            distUnits=GetLocalizedString(0x8569A25Fu);
        } else {
            value=static_cast<float>(static_cast<int>(static_cast<double>(value)*static_cast<double>(2.236989974975586f)));
            distUnits=GetLocalizedString(0x8569AB44u);
        }
        char buf[32];
        bSNPrintf(buf,32,"%$0.0f %s",static_cast<double>(value),distUnits);
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0x028049D6u),GetLocalizedString(0xB14018BDu),buf);
    }
    for (int i=0;i<GetNumSlots();++i) {
        ArrayDatum* datum=GetDatumAt(GetStartDatumNum()+i);
        unsigned int check_hash=FEngHashString("MEDAL_THUMB_%d",i+1);
        FEngSetInvisible(GetPackageName(),check_hash);
        if (datum && datum->IsLocked()) {
            FEngSetVisible(GetPackageName(),check_hash);
            FEngSetTextureHash(GetPackageName(),check_hash,0x0018ED48u);
        } else if (datum && datum->IsChecked()) {
            FEngSetVisible(GetPackageName(),check_hash);
            FEngSetTextureHash(GetPackageName(),check_hash,0x028FEADDu);
        } else {
            FEngSetInvisible(GetPackageName(),check_hash);
        }
    }
}

// PC 00551F80. Selection is captured before the base notification.
void uiRepSheetMilestones::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    int oldDatum=GetCurrentDatumNum();
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg) {
    case 0x0C407210u:
        if (!theMilestone) break;
        if (theMilestone->IsChecked()) {
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
            break;
        }
        if (!bIsInGame) {
            int port=FEngMapJoyParamToJoyport(static_cast<int>(param1));
            FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));
        }
        {
            const char* dialog=bIsInGame?"InGameDialog.fng":"";
            unsigned int confirmation=theMilestone->GetType()==0?0xA5A8409Au:0xBF1DCD38u;
            DialogInterface::ShowTwoButtons(GetPackageName(),dialog,dialog_alert,
                0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,
                first_dialog_button2,confirmation);
        }
        break;
    case 0x911AB364u:
        if (bIsInGame)
            cFEng::Get()->QueuePackageSwitch("InGameReputationOverview.fng",1,0,false);
        else
            cFEng::Get()->QueuePackageSwitch("SafeHouseReputationOverview.fng",0,0,false);
        break;
    case 0x72619778u:
    case 0x911C0A4Bu:
    case 0x9120409Eu:
    case 0xB5971BF1u:
        if (oldDatum!=GetCurrentDatumNum() && GetCurrentDatum()) RefreshTrack();
        break;
    case 0xC519BFC3u:
        if (!bIsInGame) {
            FEngSetScript(GetPackageName(),0x99344537u,0x0016A259u,true);
            FEAnyTutorialScreen::LaunchMovie(pursuitTutorialMovie,GetPackageName());
        }
        break;
    case 0xC3960EB9u:
        if (bIsInGame) FEngSetVisible("InGameBackground.fng",0x2716CDBFu);
        FEngSetScript(GetPackageName(),0x99344537u,0x001744B3u,true);
        if (theMilestone) {
            unsigned int marker;
            bool pursuit=false;
            if (theMilestone->GetType()==0) {
                marker=theMilestone->my_milestone->GetJumpMarkerKey();
                pursuit=true;
            } else {
                marker=static_cast<SpeedTrapDatum*>(theMilestone)->my_speedtrap->GetJumpMarkerKey();
            }
            if (bIsInGame) {
                new ERaceSheetOff();
                GManager::Get().WarpToMarker(marker,pursuit);
            } else {
                GManager::Get().OverrideFreeRoamStartMarker(marker);
                if (pursuit) GManager::Get().QueueFreeRoamPursuit(0.0f);
                RaceStarter::StartCareerFreeRoam();
            }
        }
        break;
    case 0xC98356BAu:
        if (TrackMapStreamer) TrackMapStreamer->UpdateAnimation();
        break;
    case 0xD05FC3A3u:
        {
            CareerSettings* career=FEDatabase->GetCareerSettings();
            if ((career->SpecialFlags&0x200u)==0) {
                if (bIsInGame) {
                    delete TrackMapStreamer;
                    TrackMapStreamer=0;
                    InGameAnyTutorialScreen::LaunchMovie(pursuitTutorialMovie,GetPackageName());
                    FEngSetInvisible("InGameBackground.fng",0x2716CDBFu);
                } else {
                    FEAnyTutorialScreen::LaunchMovie(pursuitTutorialMovie,GetPackageName());
                }
                FEngSetScript(GetPackageName(),0x99344537u,0x0016A259u,true);
                const char* currentPackageName=GetPackageName();
                FEngSetInvisible(currentPackageName,FEngHashString("TRACK_MAP"));
                career->SpecialFlags|=0x200u;
            } else {
                cFEng::Get()->SendGameNotification(0xC3960EB9u,GetPackageName(),0xFFu);
            }
        }
        break;
    }
}

// PC 005481C0. CalcMapCoordsForMarker's result is intentionally ignored.
void uiRepSheetMilestones::RefreshTrack()
{
    if (!GetCurrentDatum()) return;
    unsigned int key;
    bVector2 position;
    float rotation=0.0f;
    if (TrackMapStreamer) {
        TrackMapStreamer->Init(0,TrackMap,0,0);
        TrackMapStreamer->ResetZoom(false);
    }
    if (static_cast<MilestoneDatum*>(GetCurrentDatum())->GetType()==0)
        key=static_cast<MilestoneDatum*>(GetCurrentDatum())->my_milestone->GetJumpMarkerKey();
    else
        key=static_cast<SpeedTrapDatum*>(GetCurrentDatum())->my_speedtrap->GetJumpMarkerKey();
    GManager::Get().CalcMapCoordsForMarker(key,position,rotation);
    if (TrackMapStreamer) {
        TrackMapStreamer->PanTo(position);
        bVector2 zoom(0.27f, 0.27f);
        TrackMapStreamer->ZoomTo(zoom);
    }
    FEngSetRotationZ(FEngResolvePackageObject(GetPackageName(),0xAF51DD73u),rotation);
}

// PC 00552440. State is read again after every datum update.
void uiRepSheetMilestones::Setup()
{
    ClearData();
    for (GMilestone* pMilestone=GManager::Get().GetFirstMilestone(false,iCurrentViewBin);
         pMilestone;pMilestone=GManager::Get().GetNextMilestone(pMilestone,false,iCurrentViewBin)) {
        AddMilestone(pMilestone);
        if (pMilestone->GetIsLocked())
            GetDatumAt(GetNumDatum()-1)->SetLocked(true);
        if (pMilestone->GetIsAwarded())
            GetDatumAt(GetNumDatum()-1)->SetChecked(true);
    }
    for (GSpeedTrap* pSpeedTrap=GManager::Get().GetFirstSpeedTrap(false,iCurrentViewBin);
         pSpeedTrap;pSpeedTrap=GManager::Get().GetNextSpeedTrap(pSpeedTrap,false,iCurrentViewBin)) {
        AddSpeedtrap(pSpeedTrap);
        if (pSpeedTrap->GetIsLocked())
            GetDatumAt(GetNumDatum()-1)->SetLocked(true);
        if (pSpeedTrap->GetIsCompleted())
            GetDatumAt(GetNumDatum()-1)->SetChecked(true);
    }
    SetDescLabel(0xB5117FDEu);
    SetInitialPosition(0);
    RefreshTrack();
    RefreshHeader();
}

// PC 0051F310. Allocation precedes the native header and icon queries.
void uiRepSheetMilestones::AddMilestone(GMilestone* pMilestone)
{
    MilestoneDatum* datum=::new ("MilestoneDatum",0) MilestoneDatum(
        FEDatabase->GetMilestoneIconHash(pMilestone->GetTypeKey(),true),
        FEDatabase->GetMilestoneHeaderHash(pMilestone->GetLocalizationTag()),pMilestone);
    AddDatum(datum);
}

// PC 0051F3C0; original speed-trap datum32 contains a null milestone pointer.
void uiRepSheetMilestones::AddSpeedtrap(GSpeedTrap* pSpeedTrap)
{
    AddDatum(::new ("SpeedTrapDatum", 0) SpeedTrapDatum(
        FEDatabase->GetRaceIconHash(static_cast<GRace::Type>(5)),0xF3B3D8DCu,pSpeedTrap));
}

void MilestoneDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if (msg==0x0C407210u) theMilestone=IsChecked()?0:this;
}


eMenuSoundTriggers uiRepSheetMilestones::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    eMenuSoundTriggers result=ArrayScrollerMenu::NotifySoundMessage(msg,maybe);
    if(msg==0x7B6B89D7u && bIsInGame)result=static_cast<eMenuSoundTriggers>(-1);
    return result;
}

#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>

uiRepSheetMilestones::uiRepSheetMilestones(ScreenConstructorData* sd)
    : ArrayScrollerMenu(sd,3,3,true),bIsInGame(sd->Arg!=0),TrackMapStreamer(0)
{
    theMilestone=0;
    TrackMapStreamer=::new (__FILE__,__LINE__) UITrackMapStreamer();
    for (int index=0;index<static_cast<int>(static_cast<unsigned int>(GetWidth())*static_cast<unsigned int>(GetHeight()));++index)
    {
        const char* package=GetPackageName();
        unsigned int hash=FEngHashString("EVENT_ICON_%d",index+1);
        FEImage* image=FEngLookupImage(package,hash);
        if (image) AddSlot(::new ("ImageArraySlot", 0) ImageArraySlot(image));
    }
    const char* package=GetPackageName();
    unsigned int hash=FEngHashString("TRACK_MAP");
    TrackMap=static_cast<FEMultiImage*>(FEngLookupObject(package,hash));
    FEngSetLanguageHash(GetPackageName(),0xBDE82FCCu,bIsInGame?0x578B767Bu:0x216F1B81u);
    Setup();
}
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(UITrackMapStreamer)==208,"Track map native allocation");
static_assert(sizeof(ImageArraySlot)==20,"Image slot native allocation");
#endif
