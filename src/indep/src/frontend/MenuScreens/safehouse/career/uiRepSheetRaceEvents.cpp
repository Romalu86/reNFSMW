#include "uiRepSheetRaceEvents.hpp"
#include <new>
#include "../../../database/FEDatabase.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../Gameplay/GManager.h"
#include "../../../../Main/Event.h"
#include "../FEPkg_GarageMain.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../../misc/Timer.hpp"
char* GetLocalizedString(unsigned int);
unsigned int CalcLanguageHash(const char*,GRaceParameters*);
extern int iCurrentViewBin;
#pragma bss_seg(".bss$197")
GRaceParameters* theRace;
#pragma bss_seg(MW_ZERO_SECTION)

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
#include <cstdarg>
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

// PC 00551530. The PC version has no ToggleList branch.
void UISafehouseRaceSheet::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg) {
    case 0x0C407210u:
        if (theRace) {
            if (!bIsInGame) {
                int port=FEngMapJoyParamToJoyport(static_cast<int>(param1));
                FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));
            }
            const char* dialog=bIsInGame?"InGameDialog.fng":"";
            DialogInterface::ShowTwoButtons(GetPackageName(),dialog,dialog_alert,
                0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,
                first_dialog_button2,0x77CF03C5u);
        }
        break;
    case 0x72619778u:
    case 0x911C0A4Bu:
    case 0x9120409Eu:
    case 0xB5971BF1u:
        RefreshHeader();
        break;
    case 0x911AB364u:
        if (bIsInGame)
            cFEng::Get()->QueuePackageSwitch("InGameReputationOverview.fng",1,0,false);
        else
            cFEng::Get()->QueuePackageSwitch("SafeHouseReputationOverview.fng",0,0,false);
        break;
    case 0xC98356BAu:
        TrackMapStreamer.UpdateAnimation();
        break;
    case 0xD05FC3A3u:
        if (bIsInGame) {
            new ERaceSheetOff();
            GManager::Get().StartRaceFromInGame(theRace->GetEventHash());
        } else {
            GRaceCustom* race=GRaceDatabase::Get().AllocCustomRace(theRace);
            GRaceDatabase::Get().SetStartupRace(race,static_cast<GRace::Context>(2));
            GRaceDatabase::Get().FreeCustomRace(race);
            RaceStarter::StartRace();
        }
        break;
    }
}

// PC 00547730. Native receiver is the ArrayScroller base at screen+2C.
void UISafehouseRaceSheet::RefreshHeader()
{
    const volatile float milesPerKilometer = 0.621504008769989f;
    ArrayScrollerMenu::RefreshHeader();
    const char* currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x5A856A34u),"%d",GetCurrentDatumNum()+1);
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x2D4D22C8u),"%d",GetNumDatum());
    unsigned int hash=currentEvents?0xC948EF80u:0x6475236Du;
    FEngSetLanguageHash(GetPackageName(),0x78008599u,hash);
    currentPackageName=GetPackageName();
    unsigned int amount=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    FEPrintf(currentPackageName,static_cast<int>(0xB514E2D8u),"%s %$d",GetLocalizedString(0xCE6B99B1u),amount);
    amount=FEDatabase->GetCareerSettings()->CurrentCash;
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0xF91A59F6u),"%s %$d",GetLocalizedString(0x073B79E0u),amount);
    if (!GetCurrentDatum()) return;
    GRaceParameters* race=static_cast<RaceDatum*>(GetCurrentDatum())->race;
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x0013C45Eu),"%.0f",static_cast<double>(race->GetCashValue()));
    const char* distUnits;
    float distance;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        distUnits=GetLocalizedString(0x8569A26Au);
        distance=race->GetRaceLengthMeters()*0.0010000000474974513f;
    } else {
        distUnits=GetLocalizedString(0x867DCFD9u);
        distance=race->GetRaceLengthMeters()*0.0010000000474974513f*milesPerKilometer;
    }
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x0018B36Fu),"%d",race->GetNumLaps());
    FEPrintf(GetPackageName(),static_cast<int>(0x080C9DAAu),"%$0.1f %s",static_cast<double>(distance),distUnits);
    hash=CalcLanguageHash("TRACKNAME_",race);
    FEngSetLanguageHash(GetPackageName(),0x0F2CD475u,hash);
    hash=race->GetCopsEnabled()?0x61D1C5A5u:0x73C615A3u;
    FEngSetLanguageHash(GetPackageName(),0x00009B21u,hash);
    FEngSetInvisible(GetPackageName(),0x1C8FC866u);
    FEngSetInvisible(GetPackageName(),0x7AF67920u);
    FEngSetInvisible(GetPackageName(),0xBBF970CDu);
    GRaceSaveInfo* info=GRaceDatabase::Get().GetScoreInfo(race->GetEventHash());
    if (race->GetRaceType()==static_cast<GRace::Type>(0) ||
        race->GetRaceType()==static_cast<GRace::Type>(1) ||
        race->GetRaceType()==static_cast<GRace::Type>(2) ||
        race->GetRaceType()==static_cast<GRace::Type>(3) ||
        race->GetRaceType()==static_cast<GRace::Type>(4)) {
        if (info->mHighScores.mBestTime==0.0f) {
            currentPackageName=GetPackageName();
            FEPrintf(currentPackageName,static_cast<int>(0x8FD41BB4u),GetLocalizedString(0x472AA00Au));
        } else {
            Timer t(info->mHighScores.mBestTime);
            char buf[64];
            t.PrintToString(buf,0);
            FEPrintf(GetPackageName(),static_cast<int>(0x8FD41BB4u),"%s",buf);
        }
    } else {
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0x8FD41BB4u),"%s",GetLocalizedString(0x472AA00Au));
    }
    float avg_speed,top_speed;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        distUnits=GetLocalizedString(0x8569A25Fu);
        avg_speed=static_cast<float>(info->mAverageSpeed)*3.5999999046325684f;
        top_speed=static_cast<float>(info->mTopSpeed)*3.5999999046325684f;
    } else {
        distUnits=GetLocalizedString(0x8569AB44u);
        avg_speed=static_cast<float>(info->mAverageSpeed)*2.236989974975586f;
        top_speed=static_cast<float>(info->mTopSpeed)*2.236989974975586f;
    }
    FEPrintf(GetPackageName(),static_cast<int>(0xEBD7F926u),"%$0.2f %s",static_cast<double>(avg_speed),distUnits);
    FEPrintf(GetPackageName(),static_cast<int>(0xDE9145FBu),"%$0.2f %s",static_cast<double>(top_speed),distUnits);
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x763F4B5Bu),"%$0.0f",static_cast<double>(race->GetCashValue()));
    currentPackageName=GetPackageName();
    hash=static_cast<unsigned int>(race->GetRaceType());
    hash=FEDatabase->GetRaceIconHash(static_cast<GRace::Type>(hash));
    FEngSetTextureHash(currentPackageName,0xF97EC5D5u,hash);
    for (int i=0;i<GetNumSlots();++i) {
        RaceDatum* datum=static_cast<RaceDatum*>(GetDatumAt(GetStartDatumNum()+i));
        unsigned int check_hash=FEngHashString("MEDAL_THUMB_%d",i+1);
        FEngSetInvisible(GetPackageName(),check_hash);
        if (datum && datum->IsLocked()) {
            FEngSetVisible(GetPackageName(),check_hash);
            FEngSetTextureHash(GetPackageName(),check_hash,0x0018ED48u);
        } else if (datum && datum->IsChecked()) {
            FEngSetVisible(GetPackageName(),check_hash);
            FEngSetTextureHash(GetPackageName(),check_hash,0x028FEADDu);
        }
    }
    int currentNum=GetCurrentDatumNum();
    if (displayedRaceIndex!=static_cast<std::uint32_t>(currentNum) && GetCurrentDatum()) {
        TrackMapStreamer.Init(static_cast<RaceDatum*>(GetCurrentDatum())->race,TrackMap,0,0);
        displayedRaceIndex=static_cast<std::uint32_t>(GetCurrentDatumNum());
    }
}

// PC 0055A760. Full native screen444 and embedded map-streamer208.
UISafehouseRaceSheet::UISafehouseRaceSheet(ScreenConstructorData* sd)
: ArrayScrollerMenu(sd,3,3,true)
{
    bIsInGame=sd->Arg!=0;
    currentEvents=true;
    displayedRaceIndex=0;
    if (!bIsInGame) GarageMainScreen::GetInstance()->CancelCameraPush();
    theRace=0;
    const char* currentPackageName;
    unsigned int lookupHash;
    for (int i=0;i<GetWidth()*GetHeight();++i) {
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("EVENT_ICON_%d",i+1);
        FEImage* img=FEngLookupImage(currentPackageName,static_cast<int>(lookupHash));
        if (img) AddSlot(::new ("ImageArraySlot", 0) ImageArraySlot(img));
    }
    currentPackageName=GetPackageName();
    lookupHash=FEngHashString("TRACK_MAP");
    TrackMap=static_cast<FEMultiImage*>(FEngLookupObject(currentPackageName,lookupHash));
    if (bIsInGame) FEngSetLanguageHash(GetPackageName(),0xBDE82FCCu,0x2F32A021u);
    else FEngSetLanguageHash(GetPackageName(),0xBDE82FCCu,0x84E4A54Cu);
    Setup();
}

// PC 00547E30. The current-bin and all-bin paths have different database-read order.
void UISafehouseRaceSheet::Setup()
{
    ClearData();
    if (currentEvents) {
        GRaceBin* bin=GRaceDatabase::Get().GetBinNumber(iCurrentViewBin);
        for (unsigned int i=0;i<bin->GetWorldRaceCount();++i) {
            unsigned int raceHash=bin->GetWorldRaceHash(i);
            if (AddRace(GRaceDatabase::Get().GetRaceFromHash(raceHash))) {
                GetDatumAt(GetNumDatum()-1)->SetLocked(false);
                if (GRaceDatabase::Get().CheckRaceScoreFlags(raceHash,GRaceDatabase::kCompleted_ContextCareer))
                    GetDatumAt(GetNumDatum()-1)->SetChecked(true);
            }
        }
    } else {
        for (unsigned int bindex=FEDatabase->GetCareerSettings()->CurrentBin;
             bindex<=GRaceDatabase::Get().GetBinCount();++bindex) {
            GRaceBin* bin=GRaceDatabase::Get().GetBinNumber(static_cast<int>(bindex));
            if (bin) {
                for (unsigned int i=0;i<bin->GetWorldRaceCount();++i) {
                    GRaceDatabase& database=GRaceDatabase::Get();
                    unsigned int eventHash=bin->GetWorldRaceHash(i);
                    if (AddRace(database.GetRaceFromHash(eventHash)))
                        GetDatumAt(GetNumDatum()-1)->SetLocked(false);
                }
            }
        }
    }
    SetDescLabel(0x9BA78BA2u);
    if (GetCurrentDatum())
        TrackMapStreamer.Init(static_cast<RaceDatum*>(GetCurrentDatum())->race,TrackMap,0,0);
    SetInitialPosition(0);
    RefreshHeader();
}

// PC 0051F120. Native allocation precedes the second and third race-type calls.
bool UISafehouseRaceSheet::AddRace(GRaceParameters* race)
{
    GRace::Type raceType=race->GetRaceType();
    if (raceType>=static_cast<GRace::Type>(9) && raceType<=static_cast<GRace::Type>(10))
        return false;
    RaceDatum* datum=::new ("RaceDatum",0) RaceDatum(
        FEDatabase->GetRaceIconHash(race->GetRaceType()),
        FEDatabase->GetRaceNameHash(race->GetRaceType()),race);
    AddDatum(datum);
    return true;
}

void RaceDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if (msg==0x0C407210u && !IsLocked()) theRace=race;
}

UISafehouseRaceSheet::~UISafehouseRaceSheet()
{

}


eMenuSoundTriggers UISafehouseRaceSheet::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    eMenuSoundTriggers result=ArrayScrollerMenu::NotifySoundMessage(msg,maybe);
    if(msg==0x7B6B89D7u && !theRace) result=static_cast<eMenuSoundTriggers>(7);
    return result;
}
