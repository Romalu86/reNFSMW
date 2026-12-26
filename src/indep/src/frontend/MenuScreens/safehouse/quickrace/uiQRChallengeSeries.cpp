#include "../../../../Identifiers/Menus.hpp"
#include "uiQRChallengeSeries.hpp"
#include <new>

class FEString;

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
int GetMikeMannBuild();char* GetLocalizedString(unsigned int string_label);unsigned int FEngHashString(const char* fmt,...);
int FEngMapJoyParamToJoyport(int feng_param);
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
    if(msg==FE_KEY_BUTTON_PRESSED) theChallengeRace=!IsLocked()?race:0;
}

void UIQRChallengeSeries::ChooseTransmission()
{
    eDialogFirstButtons first_button=first_dialog_button1;
    if (!FEDatabase->GetPlayerSettings(0)->Transmission) first_button=first_dialog_button2;
    DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_confirmation,FE_KEY_COMMON_MANUAL,FE_KEY_COMMON_AUTO,FE_KEY_TRANSMISSION_MANUAL,FE_CAR_SELECT_TRANSMISSION,dialog_message_no,first_button,FE_KEY_COMMON_TRANSMISSION);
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
    SetDescLabel(FE_KEY_CHALLENGE_DESCRIPTION);SetInitialPosition(0);RefreshHeader();
}

void UIQRChallengeSeries::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();if(!GetCurrentDatum()) return;
    const char* package=GetPackageName();int number=GetCurrentDatumNum()+1;FEPrintf(package,FE_REP_SHEET_CURRENT_ENTRY,"%d",number);
    package=GetPackageName();number=GetNumDatum();FEPrintf(package,FE_REP_SHEET_ENTRY_TOTAL,"%d",number);
    GRaceParameters* race=static_cast<ChallengeDatum*>(GetCurrentDatum())->race;
    if(race && prev_race_hash==race->GetEventHash()) return;
    prev_race_hash=race->GetEventHash();package=GetPackageName();float cash=race->GetCashValue();FEPrintf(package,FE_KEY_CASH,"%.0f",static_cast<double>(cash));
    const char* distUnits=GetLocalizedString(FEDatabase->GetGameplaySettings()->SpeedoUnits==1?FE_KEY_HUD_KMS:FE_KEY_HUD_MILES);
    package=GetPackageName();int laps=race->GetNumLaps();double length=race->GetRaceLengthMeters()*static_cast<double>(0.0010000000474974513f);
    FEPrintf(package,FE_KEY_DISTANCE,"%$0.1f %s - %d laps",length,distUnits,laps);
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_EVENT_ID));
    unsigned int type=race->GetChallengeType(),hash;
    if(type==0) { hash=FE_KEY_CHALLENGE_DEFAULT_ICON;cFEng::Get()->QueuePackageMessage(FE_KEY_CHALLENGE_STANDARD,GetPackageName(),0); }
    else { hash=FEDatabase->GetMilestoneIconHash(type,true);cFEng::Get()->QueuePackageMessage(FE_KEY_CHALLENGE_MILESTONE,GetPackageName(),0); }
    FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_CHALLENGE_ICON),hash);
    float goal=race->GetChallengeGoal();type=race->GetChallengeType();
    bool timeFormat=FEDatabase->IsMilestoneTimeFormat(static_cast<int>(type));double formattedGoal=goal;
    if(timeFormat) formattedGoal*=static_cast<double>(0.01666666753590107f);
    char buf[32];bSNPrintf(buf,32,"%$0.0f",formattedGoal);
    package=GetPackageName();int id=race->GetLocalizationTag();hash=FEDatabase->GetChallengeDescHash(id);
    const char* format=GetLocalizedString(hash);FEPrintf(package,FE_KEY_CHALLENGE_DETAIL,format,buf,buf);
    if(GetCurrentDatum()->IsLocked()) {
        cFEng::Get()->QueuePackageMessage(FE_KEY_SHOW_LOCK,GetPackageName(),0);
        int index=GetCurrentDatumNum()+1;int page=index/5;int mod=index%5;
        package=GetPackageName();
        if(index>60) { format=GetLocalizedString(FE_TEXT_COMPLETE_PRIOR_CHALLENGE);FEPrintf(package,FE_KEY_CHALLENGE_UNLOCK,format,index-1); }
        else if(mod==1||mod==2) { format=GetLocalizedString(FE_TEXT_COMPLETE_PRIOR_CHALLENGE);FEPrintf(package,FE_KEY_CHALLENGE_UNLOCK,format,page*5); }
        else if(mod==3||mod==4) { format=GetLocalizedString(FE_TEXT_COMPLETE_EITHER_CHALLENGE);FEPrintf(package,FE_KEY_CHALLENGE_UNLOCK,format,page*5+1,page*5+2); }
        else { format=GetLocalizedString(FE_TEXT_COMPLETE_EITHER_CHALLENGE);FEPrintf(package,FE_KEY_CHALLENGE_UNLOCK,format,page*5-2,page*5-1); }
    } else cFEng::Get()->QueuePackageMessage(FE_KEY_HIDE_LOCK,GetPackageName(),0);
    for(int i=0;i<GetNumSlots();++i) {
        ChallengeDatum* datum=static_cast<ChallengeDatum*>(GetDatumAt(GetStartDatumNum()+i));
        unsigned int check_hash=FEngHashString("CHECK_%d",i+1);
        if(datum && datum->IsLocked()) {
            FEngSetScript(GetPackageName(),check_hash,FE_KEY_APPEAR,true);FEngSetTextureHash(FEngFindImage(GetPackageName(),check_hash),FE_KEY_LOCK);
        } else if(datum && datum->IsChecked()) {
            FEngSetScript(GetPackageName(),check_hash,FE_KEY_APPEAR,true);FEngSetTextureHash(FEngFindImage(GetPackageName(),check_hash),FE_KEY_CHECK);
        } else FEngSetScript(GetPackageName(),check_hash,FE_KEY_HIDE,true);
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
    case FE_KEY_INPUT_NOTIFICATION:TrackMapStreamer.UpdateAnimation();break;
    case FE_KEY_BUTTON_PRESSED:
        if(!theChallengeRace) { g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));return; }
        DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button2,FE_TEXT_CONFIRM_LAUNCH_EVENT);return;
    case FE_CAR_SELECT_TRANSMISSION:
        FEDatabase->GetPlayerSettings(0)->Transmission = 0;
        StartChallengeRace(theChallengeRace);
        return;
    case FE_KEY_TRANSMISSION_MANUAL:
        FEDatabase->GetPlayerSettings(0)->Transmission = 1;
        StartChallengeRace(theChallengeRace);
        return;
    case dialog_message_yes: {
        int joyPort=FEngMapJoyParamToJoyport(param1);FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(joyPort));
        if(FEDatabase->GetPlayerSettings(0)->TransmissionPromptOn) { ChooseTransmission();return; }
        StartChallengeRace(theChallengeRace);
        return;
    }
    case FE_KEY_PAD_BACK:cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);return;
    case FE_KEY_MOVIE_PLAYBACK_FINISHED:FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_INIT,true);return;
    case FE_MSG_PAD_BUTTON4: {
        GRaceParameters* race=static_cast<ChallengeDatum*>(GetCurrentDatum())->race;
        if(race->GetChallengeType()==0) {
            FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_HIDE,true);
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
    return msg==FE_MSG_DISMISS_DIALOG?static_cast<eMenuSoundTriggers>(5):maybe;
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
    unsigned int hash=type==0?FE_KEY_CHALLENGE_DEFAULT_ICON:FEDatabase->GetMilestoneIconHash(type,true);
    ChallengeDatum* datum = ::new ("ChallengeDatum", 0) ChallengeDatum(hash,
        FEDatabase->GetChallengeHeaderHash(race->GetLocalizationTag()), race);
    AddDatum(datum);
}
