#include "uiQRChallengeSeries.hpp"
#include <new>
// Identical original CPP-local subtitle declaration, needed before the tutorial consumer header.
class FEString;
// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../../SubTitle.hpp"
#include "../../common/FEAnyTutorialScreen.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdarg>
int GetMikeMannBuild();char* GetLocalizedString(unsigned int);unsigned int FEngHashString(const char*,...);
int FEngMapJoyParamToJoyport(int);
extern const char* gTUTORIAL_MOVIE_TOLLBOOTH;
#include "../../../RaceStarter.hpp"
GRaceParameters* theChallengeRace=0;
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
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


void ChallengeDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if(msg==0x0C407210u) theChallengeRace=!IsLocked()?race:0;
}


void UIQRChallengeSeries::ChooseTransmission()
{
    eDialogFirstButtons first_button=first_dialog_button1;
    if (!FEDatabase->GetPlayerSettings(0)->Transmission) first_button=first_dialog_button2;
    DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_confirmation,0x317D3005u,0x8CD532A0u,0x5F5E3886u,0x1A2826E1u,0x34DC1BCFu,first_button,0x6F5401D1u);
}


bool UIQRChallengeSeries::IsRaceValidForMike(GRaceParameters* parms)
{
    if(GetMikeMannBuild()==1)
        return bStrCmp(parms->GetEventID(),"19.8.1")==0 || bStrCmp(parms->GetEventID(),"19.8.4")==0 || bStrCmp(parms->GetEventID(),"19.8.10")==0 || bStrCmp(parms->GetEventID(),"19.8.15")==0 || bStrCmp(parms->GetEventID(),"19.8.29")==0;
    if(GetMikeMannBuild()==2) return bStrICmp(parms->GetEventID(),"19.8.15")==0 || bStrICmp(parms->GetEventID(),"19.8.45")==0;
    return true;
}


void UIQRChallengeSeries::Setup()
{
    ClearData();GRaceBin* bin=GRaceDatabase::Get().GetBinNumber(19);
    for(unsigned int i=0;i<bin->GetWorldRaceCount();++i) {
        unsigned int hash=bin->GetWorldRaceHash(i);
        GRaceParameters* race=GRaceDatabase::Get().GetRaceFromHash(hash);
        if(GetMikeMannBuild()!=0) { if(IsRaceValidForMike(race)) AddRace(race); }
        else if(UnlockSystem::IsEventAvailable(race->GetEventHash())) {
            bool unlocked=UnlockSystem::IsTrackUnlocked(static_cast<eUnlockFilters>(1),race->GetEventHash(),0);
            AddRace(race);GetDatumAt(GetNumDatum()-1)->SetLocked(!unlocked);
            if(GRaceDatabase::Get().CheckRaceScoreFlags(hash,GRaceDatabase::kCompleted_ContextQuickRace)) GetDatumAt(GetNumDatum()-1)->SetChecked(true);
        }
    }
    SetDescLabel(0x0790CE49u);SetInitialPosition(0);RefreshHeader();
}


void UIQRChallengeSeries::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();if(!GetCurrentDatum()) return;
    const char* package=GetPackageName();int number=GetCurrentDatumNum()+1;FEPrintf(package,0x5A856A34u,"%d",number);
    package=GetPackageName();number=GetNumDatum();FEPrintf(package,0x2D4D22C8u,"%d",number);
    GRaceParameters* race=static_cast<ChallengeDatum*>(GetCurrentDatum())->race;
    if(race && prev_race_hash==race->GetEventHash()) return;
    prev_race_hash=race->GetEventHash();package=GetPackageName();float cash=race->GetCashValue();FEPrintf(package,0x0013C45Eu,"%.0f",static_cast<double>(cash));
    const char* distUnits=GetLocalizedString(FEDatabase->GetGameplaySettings()->SpeedoUnits==1?0x8569A26Au:0x867DCFD9u);
    package=GetPackageName();int laps=race->GetNumLaps();double length=race->GetRaceLengthMeters()*static_cast<double>(0.0010000000474974513f);
    FEPrintf(package,0x080C9DAAu,"%$0.1f %s - %d laps",length,distUnits,laps);
    FEngSetInvisible(FEngFindObject(GetPackageName(),0xBBF970CDu));
    unsigned int type=race->GetChallengeType(),hash;
    if(type==0) { hash=0x65818EE8u;cFEng::Get()->QueuePackageMessage(0xB295482Eu,GetPackageName(),0); }
    else { hash=FEDatabase->GetMilestoneIconHash(type,true);cFEng::Get()->QueuePackageMessage(0x0F7B54C7u,GetPackageName(),0); }
    FEngSetTextureHash(FEngFindImage(GetPackageName(),0xA018DE49u),hash);
    float goal=race->GetChallengeGoal();type=race->GetChallengeType();
    bool timeFormat=FEDatabase->IsMilestoneTimeFormat(static_cast<int>(type));double formattedGoal=goal;
    if(timeFormat) formattedGoal*=static_cast<double>(0.01666666753590107f);
    char buf[32];bSNPrintf(buf,32,"%$0.0f",formattedGoal);
    package=GetPackageName();int id=race->GetLocalizationTag();hash=FEDatabase->GetChallengeDescHash(id);
    const char* format=GetLocalizedString(hash);FEPrintf(package,0x7B230D64u,format,buf,buf);
    if(GetCurrentDatum()->IsLocked()) {
        cFEng::Get()->QueuePackageMessage(0xC5DD9D68u,GetPackageName(),0);
        int index=GetCurrentDatumNum()+1;int page=index/5;int mod=index%5;
        package=GetPackageName();
        if(index>60) { format=GetLocalizedString(0xCED8931Eu);FEPrintf(package,0x68215623u,format,index-1); }
        else if(mod==1||mod==2) { format=GetLocalizedString(0xCED8931Eu);FEPrintf(package,0x68215623u,format,page*5); }
        else if(mod==3||mod==4) { format=GetLocalizedString(0xCED8931Du);FEPrintf(package,0x68215623u,format,page*5+1,page*5+2); }
        else { format=GetLocalizedString(0xCED8931Du);FEPrintf(package,0x68215623u,format,page*5-2,page*5-1); }
    } else cFEng::Get()->QueuePackageMessage(0x38091FA1u,GetPackageName(),0);
    for(int i=0;i<GetNumSlots();++i) {
        ChallengeDatum* datum=static_cast<ChallengeDatum*>(GetDatumAt(GetStartDatumNum()+i));
        unsigned int check_hash=FEngHashString("CHECK_%d",i+1);
        if(datum && datum->IsLocked()) {
            FEngSetScript(GetPackageName(),check_hash,0x5079C8F8u,true);FEngSetTextureHash(FEngFindImage(GetPackageName(),check_hash),0x0018ED48u);
        } else if(datum && datum->IsChecked()) {
            FEngSetScript(GetPackageName(),check_hash,0x5079C8F8u,true);FEngSetTextureHash(FEngFindImage(GetPackageName(),check_hash),0x028FEADDu);
        } else FEngSetScript(GetPackageName(),check_hash,0x0016A259u,true);
    }
    TrackMapStreamer.Init(race,TrackMap,0,0);
}

static __forceinline void StartChallengeRace(GRaceParameters* parameters)
{
    GRaceCustom* race = GRaceDatabase::Get().AllocCustomRace(parameters);
    GRaceDatabase::Get().SetStartupRace(race, static_cast<GRace::Context>(0));
    GRaceDatabase::Get().FreeCustomRace(race);
    RaceStarter::StartRace();
}


void UIQRChallengeSeries::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch(msg) {
    case 0xC98356BAu:TrackMapStreamer.UpdateAnimation();break;
    case 0x0C407210u:
        if(!theChallengeRace) { g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));return; }
        DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,0x77CF03C5u);return;
    case 0x1A2826E1u:
        FEDatabase->GetPlayerSettings(0)->Transmission = 0;
        StartChallengeRace(theChallengeRace);
        return;
    case 0x5F5E3886u:
        FEDatabase->GetPlayerSettings(0)->Transmission = 1;
        StartChallengeRace(theChallengeRace);
        return;
    case 0xD05FC3A3u: {
        int joyPort=FEngMapJoyParamToJoyport(param1);FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(joyPort));
        if(FEDatabase->GetPlayerSettings(0)->TransmissionPromptOn) { ChooseTransmission();return; }
        StartChallengeRace(theChallengeRace);
        return;
    }
    case 0x911AB364u:cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);return;
    case 0xC3960EB9u:FEngSetScript(GetPackageName(),0x99344537u,0x001744B3u,true);return;
    case 0xC519BFC3u: {
        GRaceParameters* race=static_cast<ChallengeDatum*>(GetCurrentDatum())->race;
        if(race->GetChallengeType()==0) {
            FEngSetScript(GetPackageName(),0x99344537u,0x0016A259u,true);
            const char* package=GetPackageName();const char* movie=gTUTORIAL_MOVIE_TOLLBOOTH;FEAnyTutorialScreen::LaunchMovie(movie,package);
        }
        break;
    }
    default:break;
    }
}


eMenuSoundTriggers UIQRChallengeSeries::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    ArrayScrollerMenu::NotifySoundMessage(msg,maybe);
    return msg==0x480C9A58u?static_cast<eMenuSoundTriggers>(5):maybe;
}

#include "../../../../feng/FEMultiImage.h"

UIQRChallengeSeries::UIQRChallengeSeries(ScreenConstructorData* sd)
    : ArrayScrollerMenu(sd,4,3,true),prev_race_hash(0),TrackMapStreamer(),pMovieName(0)
{
    theChallengeRace=0;
    const char* currentPackageName;
    for (int i=0;i<GetWidth()*GetHeight();++i) {
        currentPackageName=GetPackageName();
        FEImage* img=FEngFindImage(currentPackageName,static_cast<int>(FEngHashString("EVENT_ICON_%d",i+1)));
        if (img) AddSlot(::new ("ImageArraySlot", 0) ImageArraySlot(img));
    }
    currentPackageName=GetPackageName();
    TrackMap=static_cast<FEMultiImage*>(FEngFindObject(currentPackageName,FEngHashString("TRACK_MAP")));
    Setup();
}

UIQRChallengeSeries::~UIQRChallengeSeries()
{}

void UIQRChallengeSeries::AddRace(GRaceParameters* race)
{
    unsigned int type=race->GetChallengeType();
    unsigned int hash=type==0?0x65818EE8u:FEDatabase->GetMilestoneIconHash(type,true);
    ChallengeDatum* datum = ::new ("ChallengeDatum", 0) ChallengeDatum(hash,
        FEDatabase->GetChallengeHeaderHash(race->GetLocalizationTag()), race);
    AddDatum(datum);
}
