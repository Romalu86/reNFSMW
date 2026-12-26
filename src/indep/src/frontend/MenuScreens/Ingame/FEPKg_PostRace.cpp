#include "../../../Identifiers/Events.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "FEPkg_PostRace.hpp"
#include "../../database/OnlineDB.hpp"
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
#include "../../../interfaces/simables/IAI.h"
#include "../../../../bware/inc/bware.hpp"
#pragma optimize("y", off)
#pragma inline_depth(0)
RaceStat::RaceStat(FEString* title, FEString* data) : FEStatWidget(true)
{
    SetTitleObject(title); SetDataObject(data);
}
#pragma inline_depth()
#pragma optimize("", on)

StatsPanel::StatsPanel()
{
    iWidgetToAdd=1; RacerName=""; ParentPkg="";
}

void StatsPanel::Reset()
{
    TheStats.DeleteAllElements(); iWidgetToAdd=1;
}

void StatsPanel::Draw(unsigned int numPlayers)
{
    if (numPlayers>1 && RacerName && bStrCmp(RacerName,"")!=0)
    {
        if (!FEngIsScriptSet(ParentPkg,FE_KEY_RESULTS_PARENT,FE_KEY_APPEAR)) FEngSetScript(ParentPkg,FE_KEY_RESULTS_PARENT,FE_KEY_APPEAR,true);
        FEngSetButtonTexture(FEngFindImage(ParentPkg,FE_KEY_LEFT_SHOULDER_BUTTON_INT),FE_KEY_LEFT_SHOULDER_BUTTON_INT);
        FEngSetButtonTexture(FEngFindImage(ParentPkg,FE_KEY_RIGHT_SHOULDER_BUTTON_INT),FE_KEY_RIGHT_SHOULDER_BUTTON_INT);
        FEPrintf(ParentPkg,FE_KEY_PLAYER_TEXT,"%s",RacerName);
    }
    else if (!FEngIsScriptSet(ParentPkg,FE_KEY_RESULTS_PARENT,FE_KEY_HIDE)) FEngSetScript(ParentPkg,FE_KEY_RESULTS_PARENT,FE_KEY_HIDE,true);
    for (FEWidget* widgey=TheStats.GetHead();widgey!=TheStats.EndOfList();widgey=widgey->GetNext()) widgey->Draw();
}

void StatsPanel::AddStat(RaceStat* stat)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),FE_KEY_INIT,true);
    TheStats.AddTail(stat); ++iWidgetToAdd;
}

void StatsPanel::AddInfoStat(unsigned int title, unsigned int info)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),FE_KEY_INIT,true);
    InfoStat* stat=new ("InfoStat",0) InfoStat(GetCurrentString("COLUMN1_DATA"),GetCurrentString("COLUMN3_DATA"),title,info);
    TheStats.AddTail(stat);
    ++iWidgetToAdd;
}

void StatsPanel::AddGenericStat(float stat_data, unsigned int title_hash, unsigned int units_hash, const char* format)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),FE_KEY_INIT,true);
    GenericStat* stat=new ("GenericStat",0) GenericStat(GetCurrentString("COLUMN1_DATA"),GetCurrentString("COLUMN3_DATA"),stat_data,title_hash,units_hash,format);
    TheStats.AddTail(stat);
    ++iWidgetToAdd;
}

void StatsPanel::AddTimerStat(float seconds, unsigned int title_hash)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),FE_KEY_INIT,true);
    TimerStat* stat=new ("TimerStat",0) TimerStat(GetCurrentString("COLUMN1_DATA"),GetCurrentString("COLUMN3_DATA"),seconds,title_hash);
    TheStats.AddTail(stat);
    ++iWidgetToAdd;
}

bool PursuitData::AddMilestone(GMilestone* milestone)
{
    if (mNumMilestonesThisPursuit>=32) return false;
    mMilestonesCompleted[mNumMilestonesThisPursuit]=milestone; ++mNumMilestonesThisPursuit; return true;
}

const GMilestone* PursuitData::GetMilestone(int index) const
{
    return index<32?mMilestonesCompleted[index]:0;
}

void PursuitData::ClearData()
{
    mPursuitIsActive=false; mPursuitLength=0.0f; mNumCopsDamaged=0; mNumCopsDestroyed=0;
    mNumSpikeStripsDodged=0; mNumRoadblocksDodged=0; mCostToStateAchieved=0; mRepAchievedNormal=0; mRepAchievedCopDestruction=0;
    mNumMilestonesThisPursuit=0; for (int i=0;i<32;++i) mMilestonesCompleted[i]=0;
}

#include <cmath>
#include "../../../interfaces/simables/ISimable.h"

void PostRaceResultsScreen::SetupStat_StageVariance()
{
    GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
}

eMenuSoundTriggers PostRaceResultsScreen::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    switch (msg)
    {
    case FE_SOUND_COMMON_LEFT:
    case FE_SOUND_COMMON_RIGHT:
        if (mNumberOfRacers <= 1 || mPostRaceScreenMode == POSTRACESCREENMODE_RESULTS)
            return static_cast<eMenuSoundTriggers>(-1);
        break;
    case FE_SOUND_ACCEPT:
        break;
    default:
        return maybe;
    }
    if (FEngIsScriptSet(GetPackageName(), FE_KEY_RESULTS_PANEL, FE_KEY_HIDE_INT))
        return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}

void PostRaceResultsScreen::SetupStat_TimeBehind()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(mIndexOfWinner>=0 && mIndexOfWinner!=mIndexOfCurrentRacer)
    {
        GRacerInfo& winner=GRaceStatus::Get().GetRacerInfo(mIndexOfWinner);
        float currentTime=racer.GetRaceTime();
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(std::fabs(winner.GetRaceTime()-currentTime),FE_TEXT_TIME_BEHIND);
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_TEXT_TIME_BEHIND,FE_TEXT_STAT_UNAVAILABLE_INT);
}

void PostRaceResultsScreen::SetupStat_LapVariance()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(racer.GetLapsCompleted()>=2)
    {
        float best=GRaceStatus::Get().GetBestLapTime(mIndexOfCurrentRacer);
        float worst=GRaceStatus::Get().GetWorstLapTime(mIndexOfCurrentRacer);
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(worst-best,FE_KEY_LAP_VARIANCE);
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_KEY_LAP_VARIANCE,FE_TEXT_STAT_UNAVAILABLE_INT);
}

void PostRaceResultsScreen::SetupStat_TrafficCollisions()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f) RacerStats[mIndexOfCurrentRacer].AddGenericStat(static_cast<float>(racer.GetTrafficCarsHit()),FE_KEY_TRAFFIC_COLLISIONS,0,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_KEY_TRAFFIC_COLLISIONS,FE_TEXT_STAT_UNAVAILABLE_INT);
}

void PostRaceResultsScreen::SetupStat_AccumulatedSpeed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    float speed=racer.GetPointTotal();unsigned int units=FE_KEY_HUD_KMH_NATIVE;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) { speed*=0.2777799963951111f; speed*=2.236989974975586f;units=FE_KEY_HUD_MPH_NATIVE; }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f) RacerStats[mIndexOfCurrentRacer].AddGenericStat(speed,FE_TEXT_ACCUMULATED_SPEED,units,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_TEXT_ACCUMULATED_SPEED,FE_TEXT_STAT_UNAVAILABLE_INT);
}

void PostRaceResultsScreen::SetupStat_SpeedVariance()
{
    GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    float best=GRaceStatus::Get().GetBestSpeedTrapSpeed(mIndexOfCurrentRacer);
    float worst=GRaceStatus::Get().GetWorstSpeedTrapSpeed(mIndexOfCurrentRacer);
    if(best>0.0f && worst>0.0f)
    {
        float variance=worst-best;unsigned int units=FE_KEY_HUD_KMH_NATIVE;
        if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) { variance*=0.2777799963951111f; variance*=2.236989974975586f;units=FE_KEY_HUD_MPH_NATIVE; }
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(variance,FE_TEXT_SPEED_VARIANCE,units,"%$0.0f");
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_TEXT_SPEED_VARIANCE,FE_TEXT_STAT_UNAVAILABLE_INT);
}

void PostRaceResultsScreen::SetupStat_SpeedBehind()
{
    static const float milesPerHourPerMeterPerSecond=2.236989974975586f;
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(mIndexOfWinner>=0)
    {
        GRacerInfo& winner=GRaceStatus::Get().GetRacerInfo(mIndexOfWinner);
        float difference=std::fabs(winner.GetPointTotal()-racer.GetPointTotal());unsigned int units=FE_KEY_HUD_KMH_NATIVE;
        if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) { difference=difference*0.2777799963951111f*static_cast<const volatile float&>(static_cast<const volatile float&>(milesPerHourPerMeterPerSecond));units=FE_KEY_HUD_MPH_NATIVE; }
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(difference,FE_TEXT_SPEED_BEHIND,units,"%$0.0f");
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_TEXT_SPEED_BEHIND,FE_TEXT_STAT_UNAVAILABLE_INT);
}

void PostRaceResultsScreen::SetupRacerStats(int index,GRacerInfo* racer_info)
{
    FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE_INT,FE_TEXT_STATISTICS_UPPER);
    switch(static_cast<int>(mRaceType))
    {
    case 0:case 2:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_STAGES);break;
    case 1:case 3:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_LAPS);break;
    case 4:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_TOLLBOOTHS);break;
    case 5:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_SPEEDTRAPS);break;
    }
    RacerStats[index].SetRacerName(racer_info->GetName());
    switch(static_cast<int>(mRaceType))
    {
    case 0:
        SetupStat_TopSpeed();SetupStat_AverageSpeed();
        if(FEDatabase->GetGameMode()&(64|8)) SetupStat_NosUsed();
        else { SetupStat_TimeBehind();SetupStat_TrafficCollisions(); }
        SetupStat_StageVariance();break;
    case 1:case 3:
        SetupStat_TopSpeed();SetupStat_AverageSpeed();
        if(FEDatabase->GetGameMode()&(64|8)) SetupStat_NosUsed();
        else { SetupStat_TimeBehind();SetupStat_LapVariance();SetupStat_TrafficCollisions(); }
        break;
    case 2:
        SetupStat_ZeroToSixty();SetupStat_QuarterMile();SetupStat_PerfectShifts();
        if(FEDatabase->GetGameMode()&(64|8)) SetupStat_NosUsed();
        else { SetupStat_TimeBehind();SetupStat_TrafficCollisions(); }
        break;
    case 4:SetupStat_TopSpeed();SetupStat_AverageSpeed();SetupStat_StageVariance();SetupStat_TrafficCollisions();break;
    case 5:SetupStat_AccumulatedSpeed();SetupStat_SpeedVariance();SetupStat_SpeedBehind();break;
    }
}

PostRaceResultsScreen::PostRaceResultsScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    msgHandle=0;resultUpdatePending_=false;
    mNumberOfRacers=GRaceStatus::Get().GetRacerCount();mIndexOfWinner=-1;mIndexOfCurrentRacer=-1;
    mNumberOfLaps=GRaceStatus::Get().GetRaceParameters()->GetNumLaps();mNumberOfStats=0;
    mRaceType=GRaceStatus::Get().GetRaceType();mPostRaceScreenMode=POSTRACESCREENMODE_RESULTS;
    mPlayerRacerInfo=0;mMaxSlotsLeftSide=11;m_raceResultsUploaded=false;raceButtonHash_=FE_KEY_RESULTS_RACE_BUTTON;
    bEnableEAMessenger=false;
    if(static_cast<int>(mRaceType)==4) mPostRaceScreenMode=POSTRACESCREENMODE_LAPSTATS;
    for(int i=0;i<mNumberOfRacers;++i)
    {
        GRacerInfo* racerInfo=&GRaceStatus::Get().GetRacerInfo(i);
        if(racerInfo->GetSimable() && mIndexOfCurrentRacer==-1 && racerInfo->GetSimable()->IsPlayer()) { mPlayerRacerInfo=racerInfo;mIndexOfCurrentRacer=i;break; }
    }
    for(int i=0;i<16;++i) RacerStats[i].SetParentPkg(GetPackageName());
    RaceResults.SetParentPkg(GetPackageName());Setup();
    if(FEDatabase->GetGameMode()&(8|64))
    {
        cFEng::Get()->QueuePackageMessage(FE_KEY_ONLINE_LAYOUT,GetPackageName(),0);
        FEngSetScript(GetPackageName(),FE_KEY_RESULTS_CONTROLS_INT,FE_KEY_SHOW_INT,false);
        FEngSetScript(GetPackageName(),FE_KEY_ONLINE_TIMER,FE_KEY_PULSE_INT,false);
    }
}

void PostRaceResultsScreen::Setup()
{
    for(int i=0;i<mNumberOfRacers;++i)
    {
        GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(i);
        if(racer.IsFinishedRacing() && racer.GetRanking()==1) { mIndexOfWinner=i;break; }
    }
    for(int i=1;i<=mMaxSlotsLeftSide;++i)
    {
        FEngSetScript(GetPackageName(),FEngHashString("LINE%d_GROUP",i),FE_KEY_HIDE_INT,true);
        if(mPostRaceScreenMode==POSTRACESCREENMODE_STATS || (mPostRaceScreenMode==POSTRACESCREENMODE_LAPSTATS && static_cast<int>(mRaceType)==4)) FEngSetInvisible(FEngFindObject(GetPackageName(),FEngHashString("COLUMN2_DATA%d",i)));
        else FEngSetVisible(FEngFindObject(GetPackageName(),FEngHashString("COLUMN2_DATA%d",i)));
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS_INT));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS_INT));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS_INT));
    switch(mPostRaceScreenMode)
    {
    case POSTRACESCREENMODE_RESULTS:RaceResults.Reset();SetupResults();RaceResults.Draw(mNumberOfRacers);break;
    case POSTRACESCREENMODE_STATS:RacerStats[mIndexOfCurrentRacer].Reset();SetupRacerStats(mIndexOfCurrentRacer,&GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer));RacerStats[mIndexOfCurrentRacer].Draw(mNumberOfRacers);break;
    case POSTRACESCREENMODE_LAPSTATS:RacerStats[mIndexOfCurrentRacer].Reset();SetupLapStats(mIndexOfCurrentRacer,&GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer));RacerStats[mIndexOfCurrentRacer].Draw(mNumberOfRacers);break;
    default:break;
    }
    if(!(FEDatabase->GetGameMode()&(8|64)) && !FEngIsScriptSet(GetPackageName(),FE_KEY_RESULTS_ONLINE,FE_KEY_APPEAR_INT)) FEngSetScript(GetPackageName(),FE_KEY_RESULTS_ONLINE,FE_KEY_APPEAR_INT,true);
}

void PostRaceResultsScreen::ResultUpdateCB(const LobbyGamesN::_GameResultUpdateT* results ,void* context)
{
    static_cast<PostRaceResultsScreen*>(context)->Setup();
}

#include "../../../Gameplay/GManager.h"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MEnterSafeHouse.h"
char* GetTranslatedString(int label_hash);
#include "../../../Generated/Events/EShowResults.hpp"

PursuitData PostRacePursuitScreen::mPursuitData;

PostRaceMilestonesScreen::PostRaceMilestonesScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    mBountyEarned=0.0f;mCopDestructionBountyShown=false;mCurrMilestoneScriptHash=0;mCurrMilestoneIndex=-1;
    mpDataBigIcon=FEngFindImage(GetPackageName(),FE_KEY_BIG_RESULTS_ICON);
}

PostRaceMilestonesScreen::~PostRaceMilestonesScreen()
{

}

void PostRaceMilestonesScreen::StartMilestoneDoneAnimations()
{
    FEngSetScript(mpDataBigIcon,FE_KEY_HIDE_INT,true);
    FEngSetScript(GetPackageName(),FE_KEY_RESULTS_TRANSITION,FE_KEY_LEAVE_INT,true);
    FEngSetScript(GetPackageName(),FE_KEY_RESULTS_ALTERNATE_TRANSITION,FE_KEY_LEAVE_INT,true);
    FEngSetScript(GetPackageName(),FE_KEY_RESULTS_POSITION,FEHashUpper("POS2"),true);
    FEngSetScript(GetPackageName(),FE_KEY_RESULTS_SECONDARY_POSITION,FEHashUpper("POS2"),true);
}

bool PostRaceMilestonesScreen::SetMilestoneAnimationScriptHash(bool isMilestone,int type)
{
    switch(type)
    {
    case static_cast<int>(FE_MILESTONE_POSITION_TWO):mCurrMilestoneScriptHash=FEHashUpper("POS2");break;
    case static_cast<int>(FE_MILESTONE_POSITION_SIX):mCurrMilestoneScriptHash=FEHashUpper("POS6");break;
    case static_cast<int>(FE_MILESTONE_POSITION_FIVE):mCurrMilestoneScriptHash=FEHashUpper("POS5");break;
    case static_cast<int>(FE_MILESTONE_POSITION_FOUR):mCurrMilestoneScriptHash=FEHashUpper("POS4");break;
    case static_cast<int>(FE_MILESTONE_POSITION_THREE):mCurrMilestoneScriptHash=FEHashUpper("POS3");break;
    case FE_MILESTONE_POSITION_ONE_INT:mCurrMilestoneScriptHash=FEHashUpper("POS1");break;
    case FE_MILESTONE_PURSUIT_TIME_INT:mCurrMilestoneScriptHash=FEHashUpper(isMilestone?"POS7":"POS0");break;
    case FE_MILESTONE_COP_TAKEDOWN:mCurrMilestoneScriptHash=FEHashUpper("POS00");break;
    case FE_MILESTONE_EVADE_TIME_INT:mCurrMilestoneScriptHash=FEHashUpper("POS8");break;
    default:mCurrMilestoneScriptHash=0;break;
    }
    return mCurrMilestoneScriptHash!=0;
}

void PostRaceMilestonesScreen::StartAnimations(bool isMilestone,int typeKey,float bountyEarned,const char* descriptionStr)
{
    mBountyEarned+=bountyEarned;
    SetMilestoneAnimationScriptHash(isMilestone,typeKey);
    FEngSetTextureHash(mpDataBigIcon,FEDatabase->GetMilestoneIconHash(typeKey,isMilestone));
    FEPrintf(GetPackageName(),FE_KEY_RESULTS_TRANSITION,"%s",descriptionStr);
    if(bountyEarned>0.0f) FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_ALTERNATE_TRANSITION));
    else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_ALTERNATE_TRANSITION));
    FEPrintf(GetPackageName(),FE_KEY_RESULTS_ALTERNATE_TRANSITION,"%s: %$0.0f",GetLocalizedString(FE_TEXT_BOUNTY),bountyEarned);
    FEPrintf(GetPackageName(),FE_KEY_RESULTS_EARNINGS,"%s: %$0.0f",GetLocalizedString(FE_TEXT_TOTAL_BOUNTY),mBountyEarned);
    FEngSetScript(mpDataBigIcon,FE_KEY_APPEAR_INT,true);
}

bool PostRaceMilestonesScreen::StartBountyAnimations(bool copDestruction)
{
    char description[64];float bountyEarned;int type;
    if(!copDestruction)
    {
        bountyEarned=static_cast<float>(PostRacePursuitScreen::GetPursuitData().mRepAchievedNormal);type=FE_MILESTONE_PURSUIT_TIME_INT;
        bSNPrintf(description,64,"%s",GetLocalizedString(FE_TEXT_PURSUIT_DURATION));
    }
    else
    {
        bountyEarned=static_cast<float>(PostRacePursuitScreen::GetPursuitData().mRepAchievedCopDestruction);type=FE_MILESTONE_COP_TAKEDOWN;
        const char* text=GetLocalizedString(FE_TEXT_IMMOBILIZED_POLICE_VEHICLES);
        bSNPrintf(description,64,"%s: %$d",text,PostRacePursuitScreen::GetPursuitData().mNumCopsDestroyed);
    }
    StartAnimations(false,type,bountyEarned,description);return true;
}

bool PostRaceMilestonesScreen::StartMilestoneAnimations()
{
    ++mCurrMilestoneIndex;
    const GMilestone* milestone=PostRacePursuitScreen::GetPursuitData().GetMilestone(mCurrMilestoneIndex);
    if(milestone)
    {
        char milestoneValueText[32],description[64];
        float goal=milestone->GetRequiredValue();unsigned int type=milestone->GetTypeKey();
        FEDatabase->SetMilestoneDescriptionString(milestoneValueText,type,milestone->GetCurrentValue(),goal,false);
        unsigned int textHash=FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d_SHORT",milestone->GetLocalizationTag());
        const char* text=GetLocalizedString(textHash);
        bSNPrintf(description,64,"%s: %s",text,milestoneValueText);
        type=milestone->GetTypeKey();float bounty=milestone->GetBounty();
        StartAnimations(true,type,bounty,description);return true;
    }
    StartMilestoneDoneAnimations();return false;
}

bool PostRaceMilestonesScreen::StartChallengeAnimations()
{
    ++mCurrMilestoneIndex;
    if(mCurrMilestoneIndex<1 && GRaceStatus::Exists())
    {
        GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
        if(race && race->GetIsPursuitRace() && !FEDatabase->IsFinalEpicChase())
        {
            char milestoneValueText[32],description[64];GManager* manager=&GManager::Get();
            float currVal=manager->GetBestValue(race->GetChallengeType());
            float goalVal=race->GetChallengeGoal();
            FEDatabase->SetMilestoneDescriptionString(milestoneValueText,race->GetChallengeType(),currVal,goalVal,false);
            unsigned int textHash=FEDatabase->GetChallengeHeaderHash(race->GetLocalizationTag());
            bSNPrintf(description,64,"%s: %s",GetTranslatedString(textHash),milestoneValueText);
            float bounty=static_cast<float>(race->GetReputation());unsigned int type=race->GetChallengeType();
            StartAnimations(true,type,bounty,description);return true;
        }
    }
    StartMilestoneDoneAnimations();return false;
}

void PostRaceMilestonesScreen::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    switch(msg)
    {
    case FE_KEY_INIT_COMPLETE_INT:StartBountyAnimations(false);return;
    case FE_MSG_START_COP_BOUNTY_ANIMATION:
        if(!mCopDestructionBountyShown)
        {
            mCopDestructionBountyShown=true;
            if(PostRacePursuitScreen::GetPursuitData().mRepAchievedCopDestruction>0) { StartBountyAnimations(true);return; }
        }
        if(GRaceStatus::Exists())
        {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            if(race && race->GetIsPursuitRace() && !FEDatabase->IsFinalEpicChase()) { StartChallengeAnimations();return; }
        }
        StartMilestoneAnimations();return;
    case FE_MSG_PAD_ACCEPT_INT:cFEng::Get()->QueuePackagePop(1);new EShowResults(FERESULTTYPE_PURSUIT,false);return;
    case FE_KEY_INPUT_NOTIFICATION_NATIVE:
        if(FEngIsScriptSet(mpDataBigIcon,FE_KEY_APPEAR_INT) && !FEngIsScriptRunning(mpDataBigIcon,FE_KEY_APPEAR_INT)) FEngSetScript(mpDataBigIcon,mCurrMilestoneScriptHash,true);
        return;
    default:return;
    }
}

PursuitResultsDatum::PursuitResultsDatum(PursuitResultsDatumType type,unsigned int itemName,float itemNumber,float itemGoal,int itemChecked) : ArrayDatum(0,0)
{
    mType=type;mName=itemName;mNumber=itemNumber>=0.0f?itemNumber:0.0f;mGoal=itemGoal;mChecked=itemChecked;
}

void PursuitResultsDatum::NotificationMessage(unsigned int msg ,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{

}

PostRacePursuitScreen::~PostRacePursuitScreen()
{
    if(mPursuitData.mExitToSafehouse)
    {
        mPursuitData.mExitToSafehouse=0;
        MEnterSafeHouse(0).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    }
}


void PursuitData::PopulateData(IPursuit* ipursuit, IPerpetrator* iperpetrator, int exitToSafehouse)
{
    mPursuitIsActive = ipursuit != 0 && !ipursuit->IsPursuitBailed();
    if (ipursuit)
    {
        mPursuitLength = ipursuit->GetPursuitDuration();
        mNumCopsDamaged = ipursuit->GetNumCopsDamaged();
        mNumCopsDestroyed = ipursuit->GetNumCopsDestroyed();
        mNumSpikeStripsDodged = ipursuit->GetNumSpikeStripsDodged();
        mNumRoadblocksDodged = ipursuit->GetNumRoadblocksDodged();
        mCostToStateAchieved = ipursuit->CalcTotalCostToState();
    }
    if (iperpetrator)
    {
        if (iperpetrator->GetPendingRepPointsNormal() > 0)
            mRepAchievedNormal = iperpetrator->GetPendingRepPointsNormal();
        if (iperpetrator->GetPendingRepPointsFromCopDestruction() > 0)
            mRepAchievedCopDestruction = iperpetrator->GetPendingRepPointsFromCopDestruction();
    }
    if (exitToSafehouse >= 0)
        mExitToSafehouse = exitToSafehouse;
}

void PostRaceResultsScreen::SetupStat_NosUsed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    float nos=racer.GetPoundsNOSUsed();
    unsigned int mass_units=FE_TEXT_LBS;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
    {
        mass_units=FE_TEXT_KGS;
        nos=nos*0.45359000563621520996f;
    }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(nos,FE_TEXT_N2_O_USED,mass_units,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_TEXT_N2_O_USED,FE_TEXT_STAT_UNAVAILABLE);
}

void PostRaceResultsScreen::SetupStat_TopSpeed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int speedUnits=FE_KEY_HUD_MPH;
    float speed=racer.GetTopSpeed()*2.2369899749755859375f;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
    {
        speedUnits=FE_KEY_HUD_KMH;
        speed=speed*1.6093100309371948242f;
    }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(speed,FE_KEY_TOP_SPEED,speedUnits,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_KEY_TOP_SPEED,FE_TEXT_STAT_UNAVAILABLE);
}

void PostRaceResultsScreen::SetupStat_AverageSpeed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int speedUnits=FE_KEY_HUD_MPH;
    float speed=racer.CalcAverageSpeed();
    speed *= 2.2369899749755859375f;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
    {
        speedUnits=FE_KEY_HUD_KMH;
        speed=speed*1.6093100309371948242f;
    }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(speed,FE_KEY_AVERAGE_SPEED,speedUnits,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_KEY_AVERAGE_SPEED,FE_TEXT_STAT_UNAVAILABLE);
}

void PostRaceResultsScreen::SetupStat_ZeroToSixty()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int speedUnits=FE_TEXT_LABEL060_MPH;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) speedUnits=FE_TEXT_LABEL0100_KM_H;
    if(racer.GetZeroToSixtyTime()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(racer.GetZeroToSixtyTime(),speedUnits);
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(speedUnits,FE_TEXT_STAT_UNAVAILABLE);
}

void PostRaceResultsScreen::SetupStat_QuarterMile()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int timeUnits=FE_TEXT_QUARTER_MILE_TIME;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) timeUnits=FE_TEXT_LABEL400_TIME;
    if(racer.GetQuarterMileTime()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(racer.GetQuarterMileTime(),timeUnits);
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(timeUnits,FE_TEXT_STAT_UNAVAILABLE);
}

void PostRaceResultsScreen::SetupStat_PerfectShifts()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(static_cast<float>(racer.GetPerfectShifts()),FE_TEXT_PERFECT_SHIFTS,0,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(FE_TEXT_PERFECT_SHIFTS,FE_TEXT_STAT_UNAVAILABLE);
}

#include "../../../Gameplay/GInfractionManager.h"
#include "../../../misc/GameFlow.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../Memcard/uiMemcardInterface.hpp"
#include "../../FEManager.hpp"
#include <new>





PursuitResultsArraySlot::PursuitResultsArraySlot(FEObject* obj,FEString* itemName,FEString* itemNumber,FEImage* itemChecked,FEImage* emptyMark)
    : ArraySlot(obj),pcWrapperGroup(obj),mItemName(itemName),mItemNumber(itemNumber),mItemChecked(itemChecked),pcEmptyMark(emptyMark)
{
}

void PursuitResultsArraySlot::Update(ArrayDatum* datum,bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if(!datum) return;
    PursuitResultsDatum* pursuitDatum=static_cast<PursuitResultsDatum*>(datum);
    FEngSetScript(mItemChecked,FE_KEY_HIDE,true);
    FEngSetScript(pcEmptyMark,FE_KEY_HIDE,true);
    FEngSetScript(pcWrapperGroup,FE_KEY_INIT,true);
    if(mItemName)
    {
        FEngSetScript(mItemName,FE_KEY_INIT,true);
        FEngSetLanguageHash(mItemName,pursuitDatum->GetName());
    }
    switch(static_cast<int>(pursuitDatum->GetType()))
    {
    case PursuitResultsDatum::PursuitResultsDatumType_Number:
        FEPrintf(mItemNumber,"%$d",static_cast<int>(static_cast<long long>(pursuitDatum->GetNumber())));
        FEngSetScript(mItemNumber,FE_KEY_INIT,true);
        switch(pursuitDatum->GetChecked())
        {
        case 1:FEngSetScript(mItemChecked,FE_KEY_SHOW,true);break;
        case 2:FEngSetScript(mItemChecked,FE_KEY_GREY,true);break;
        default:FEngSetScript(mItemChecked,FE_KEY_HIDE,true);break;
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Time:
        {
            char timeString[32];
            Timer timeTimer(pursuitDatum->GetNumber());
            timeTimer.PrintToString(timeString,0);
            FEPrintf(mItemNumber,"%s",timeString);
            FEngSetScript(mItemNumber,FE_KEY_INIT,true);
            switch(pursuitDatum->GetChecked())
            {
            case 1:FEngSetScript(mItemChecked,FE_KEY_SHOW,true);break;
            case 2:FEngSetScript(mItemChecked,FE_KEY_GREY,true);break;
            default:FEngSetScript(mItemChecked,FE_KEY_HIDE,true);break;
            }
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Milestone_Number:
        {
            bool unchecked=pursuitDatum->GetChecked()!=1 && pursuitDatum->GetChecked()!=2;
            float pursuitProgress=pursuitDatum->GetNumber();
            float goal=pursuitDatum->GetGoal();
            char outputStr[32];
            if(unchecked)
            {
                if(pursuitProgress>goal) pursuitProgress=goal;
                bSPrintf(outputStr,"%$0.0f/%$0.0f",pursuitProgress,goal);
            }
            else bSPrintf(outputStr,"%$0.0f",goal);
            FEPrintf(mItemNumber,"%s",outputStr);
            FEngSetScript(mItemNumber,FE_KEY_INIT,true);
            if(pursuitDatum->GetChecked()==2) FEngSetScript(pcWrapperGroup,FE_KEY_GREY,true);
            switch(pursuitDatum->GetChecked())
            {
            case 1:FEngSetScript(mItemChecked,FE_KEY_SHOW,true);break;
            case 2:FEngSetScript(mItemChecked,FE_KEY_GREY,true);break;
            default:FEngSetScript(pcEmptyMark,FE_KEY_SHOW,true);break;
            }
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Milestone_Time:
    case 4:
        {
            bool unchecked=pursuitDatum->GetChecked()!=1 && pursuitDatum->GetChecked()!=2;
            unsigned int type=pursuitDatum->GetType()==static_cast<PursuitResultsDatum::PursuitResultsDatumType>(4)?FE_MILESTONE_EVADE_TIME:FE_MILESTONE_PURSUIT_TIME;
            char outputStr[32];
            FEDatabase->SetMilestoneDescriptionString(outputStr,type,pursuitDatum->GetNumber(),pursuitDatum->GetGoal(),unchecked);
            FEPrintf(mItemNumber,"%s",outputStr);
            FEngSetScript(mItemNumber,FE_KEY_INIT,true);
            if(pursuitDatum->GetChecked()==2) FEngSetScript(pcWrapperGroup,FE_KEY_GREY,true);
            switch(pursuitDatum->GetChecked())
            {
            case 1:FEngSetScript(mItemChecked,FE_KEY_SHOW,true);break;
            case 2:FEngSetScript(mItemChecked,FE_KEY_GREY,true);break;
            default:FEngSetScript(pcEmptyMark,FE_KEY_SHOW,true);break;
            }
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Check:
        FEngSetScript(mItemNumber,FE_KEY_HIDE,true);
        switch(pursuitDatum->GetChecked())
        {
        case 1:FEngSetScript(mItemChecked,FE_KEY_SHOW,true);break;
        case 2:FEngSetScript(mItemChecked,FE_KEY_GREY,true);break;
        default:FEngSetScript(pcEmptyMark,FE_KEY_SHOW,true);break;
        }
        return;
    default:return;
    }
}

PostRacePursuitScreen::PostRacePursuitScreen(ScreenConstructorData* sd)
    : ArrayScrollerMenu(sd,1,9,false),mPostPursuitScreenMode(POSTPURSUITSCREENMODE_PURSUIT),pcCycleButtonHash(FE_KEY_INFRACTIONS)
{
    for(int i=1;i<=GetHeight();++i)
    {
        char sztemp[32];
        FEngSNPrintf(sztemp,32,"LINE%d_GROUP",i);
        FEObject* wrapperGroup=FEngFindObject(GetPackageName(),FEHashUpper(sztemp));
        FEngSNPrintf(sztemp,32,"COLUMN1_DATA%d",i);
        FEString* itemName=FEngFindString(GetPackageName(),FEHashUpper(sztemp));
        FEngSNPrintf(sztemp,32,"COLUMN2_DATA%d",i);
        FEString* itemValue=FEngFindString(GetPackageName(),FEHashUpper(sztemp));
        FEngSNPrintf(sztemp,32,"CHECK%d",i);
        FEImage* checkMark=FEngFindImage(GetPackageName(),FEHashUpper(sztemp));
        FEngSNPrintf(sztemp,32,"EMPTY%d",i);
        FEImage* emptyMark=FEngFindImage(GetPackageName(),FEHashUpper(sztemp));
        AddSlot(::new (__FILE__,__LINE__) PursuitResultsArraySlot(wrapperGroup,itemName,itemValue,checkMark,emptyMark));
    }
    Initialize();
}

void PostRacePursuitScreen::Initialize()
{
    ClearData();
    switch(mPostPursuitScreenMode)
    {
    case POSTPURSUITSCREENMODE_INFRACTIONS:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_INFRACTIONS_UPPER);
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
            FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,FE_TEXT_PURSUIT);
        else
        {
            FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,FE_TEXT_MILESTONES);
            if(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace()
                && !FEDatabase->IsFinalEpicChase())
                FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,FE_TEXT_P_KG_POST_RACE_CHALLENGE);
        }
        SetupInfractions();
        break;
    case POSTPURSUITSCREENMODE_MILESTONES:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_MILESTONES_UPPER);
        if(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace()
            && !FEDatabase->IsFinalEpicChase())
            FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_CHALLENGE_UPPER);
        FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,FE_TEXT_PURSUIT);
        SetupMilestones();
        break;
    default:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_PURSUIT_UPPER);
        FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,FE_TEXT_INFRACTIONS);
        SetupPursuit();
        break;
    }
    SetInitialPosition(0);
    ArrayScroller::RefreshHeader();
}

#pragma auto_inline(off)
#pragma inline_depth(0)
void PostRacePursuitScreen::SetupPursuit()
{
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Time,FE_TEXT_PURSUIT_DURATION_UINT,mPursuitData.mPursuitLength,0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,FE_TEXT_DAMAGED_POLICE_VEHICLES,static_cast<float>(mPursuitData.mNumCopsDamaged),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,FE_TEXT_IMMOBILIZED_POLICE_VEHICLES_UINT,static_cast<float>(mPursuitData.mNumCopsDestroyed),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,FE_TEXT_SPIKE_STRIPS_DODGED,static_cast<float>(mPursuitData.mNumSpikeStripsDodged),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,FE_TEXT_ROADBLOCKS_DODGED,static_cast<float>(mPursuitData.mNumRoadblocksDodged),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,FE_TEXT_COST_TO_STATE,static_cast<float>(mPursuitData.mCostToStateAchieved),0.0f,0));
    AddDatum(::new ("PursuitResultsDatum", 0) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,FE_TEXT_UNSERVED_INFRACTIONS,static_cast<float>(GInfractionManager::Get().GetNumInfractions()),0.0f,0));
}
#pragma inline_depth()
#pragma auto_inline(on)

void PostRacePursuitScreen::SetupInfractions()
{
    const GInfractionManager::InfractionType infractions[]={GInfractionManager::kInfraction_Racing,GInfractionManager::kInfraction_Speeding,GInfractionManager::kInfraction_Reckless,GInfractionManager::kInfraction_Assault,GInfractionManager::kInfraction_HitAndRun,GInfractionManager::kInfraction_Damage,GInfractionManager::kInfraction_Resist,GInfractionManager::kInfraction_OffRoad};
    const unsigned int names[]={FE_TEXT_SPEEDING,FE_TEXT_EXCESSIVE_SPEEDING,FE_TEXT_RECKLESS_DRIVING,FE_TEXT_RAMMING_A_POLICE_VEHICLE,FE_TEXT_HIT_RUN,FE_TEXT_DAMAGE_TO_PROPERTY,FE_TEXT_RESISTING_ARREST,FE_TEXT_DRIVING_OFF_ROADWAY};
    for(int i=0;i<8;++i)
    {
        int checked=GInfractionManager::Get().DidInfractionOccur(infractions[i])?1:0;
        AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Check,names[i],0.0f,0.0f,checked));
    }
}

void PostRacePursuitScreen::SetupMilestones()
{
    if(!GRaceStatus::Exists()) return;
    GRaceParameters* raceParams=GRaceStatus::Get().GetRaceParameters();
    if(raceParams && raceParams->GetIsPursuitRace() && !FEDatabase->IsFinalEpicChase())
    {
        unsigned int type=raceParams->GetChallengeType();
        PursuitResultsDatum::PursuitResultsDatumType resultType=(type==FE_MILESTONE_PURSUIT_TIME || type==FE_MILESTONE_EVADE_TIME)?PursuitResultsDatum::PursuitResultsDatumType_Milestone_Time:PursuitResultsDatum::PursuitResultsDatumType_Milestone_Number;
        float currVal=GManager::Get().GetBestValue(raceParams->GetChallengeType());
        float goalVal=raceParams->GetChallengeGoal();
        if(raceParams->GetChallengeType()==FE_MILESTONE_EVADE_TIME) resultType=static_cast<PursuitResultsDatum::PursuitResultsDatumType>(4);
        int checked=currVal>=goalVal?1:0;
        AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(resultType,FEDatabase->GetChallengeHeaderHash(raceParams->GetLocalizationTag()),currVal,goalVal,checked));
        return;
    }
    unsigned int currBin=FEDatabase->GetCareerSettings()->CurrentBin;
    for(GMilestone* currMilestone=GManager::Get().GetFirstMilestone(false,currBin);currMilestone;currMilestone=GManager::Get().GetNextMilestone(currMilestone,false,currBin))
    {
        unsigned int type=currMilestone->GetTypeKey();
        PursuitResultsDatum::PursuitResultsDatumType resultType=(type==FE_MILESTONE_PURSUIT_TIME || type==FE_MILESTONE_EVADE_TIME)?PursuitResultsDatum::PursuitResultsDatumType_Milestone_Time:PursuitResultsDatum::PursuitResultsDatumType_Milestone_Number;
        if(type==FE_MILESTONE_EVADE_TIME) resultType=static_cast<PursuitResultsDatum::PursuitResultsDatumType>(4);
        int checked=currMilestone->GetIsDonePendingEscape()?1:(currMilestone->GetIsAwarded()?2:0);
        void* allocation=::operator new(sizeof(PursuitResultsDatum),__FILE__,__LINE__);
        PursuitResultsDatum* result=0;
        if(allocation)
        {
            unsigned int name=FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d_SHORT",currMilestone->GetLocalizationTag());
            float goalVal=currMilestone->GetRequiredValue();
            float currVal=currMilestone->GetCurrentValue();
            result=::new (allocation) PursuitResultsDatum(resultType,name,currVal,goalVal,checked);
        }
        AddDatum(result);
    }
}

void PostRacePursuitScreen::NotificationMessage(unsigned int msg,FEObject* pObject,unsigned int Param1,unsigned int Param2)
{
    ArrayScroller::NotificationMessage(msg,pObject,Param1,Param2);
    switch (msg)
    {
    case FE_MSG_PAD_BUTTON4:
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
            mPostPursuitScreenMode=mPostPursuitScreenMode==POSTPURSUITSCREENMODE_INFRACTIONS?POSTPURSUITSCREENMODE_PURSUIT:POSTPURSUITSCREENMODE_INFRACTIONS;
        else if(mPostPursuitScreenMode==POSTPURSUITSCREENMODE_INFRACTIONS)
            mPostPursuitScreenMode=POSTPURSUITSCREENMODE_MILESTONES;
        else mPostPursuitScreenMode=mPostPursuitScreenMode==POSTPURSUITSCREENMODE_MILESTONES?POSTPURSUITSCREENMODE_PURSUIT:POSTPURSUITSCREENMODE_INFRACTIONS;
        Initialize();
        break;
    case FE_MSG_PAD_ACCEPT:
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
        {
            if (static_cast<unsigned char>(FEDatabase->GetGameMode() >> 2) & 1)
                cFEng::Get()->QueuePackageSwitch("ChallengeSeries.fng",0,0,false);
            else
                cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,0,false);
            return;
        }
        if(GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing
            && GRaceStatus::Get().GetRacerInfo(0).IsFinishedRacing()
            && GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace())
        {
            if((static_cast<unsigned char>(FEDatabase->GetGameMode() >> 1) & 1) && MemoryCard::GetInstance()->ShouldDoAutoSave(false))
                MemcardEnter(0,0,FE_CARD_OPERATION_AUTO_SAVE_CHALLENGE,0,0,0,0);
            else new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        }
        else new EUnPause;
        break;
    }
}


PCProgressStat::PCProgressStat(FEString* title,FEString* data,FEString* position,int index,float seconds,int rank)
    : ResultStat(title,data,position,0),Index(index),Elapsed(seconds),Rank(rank)
{
}

PCTollboothStat::PCTollboothStat(FEString* title,FEString* data,FEString* position,int index,float seconds,int rank)
    : ResultStat(title,data,position,0),Index(index),Elapsed(seconds),Rank(rank)
{
}

enum eLanguages;
extern eLanguages CurrentLanguage;
void PCProgressStat::Draw()
{
    const char* percent="%";
    int language=static_cast<int>(CurrentLanguage);
    if(language==7 || language==13 || language==1 || language==2 || language==6) percent=" %";
    FEPrintf(GetTitleObject(),"%d%s",(Index+1)*20,percent);
    if(Elapsed.GetSeconds()==0.0f)
    {
        FEngSetLanguageHash(Position,FE_TEXT_STAT_UNAVAILABLE);
        FEngSetLanguageHash(GetDataObject(),FE_TEXT_STAT_UNAVAILABLE);
    }
    else
    {
        FEPrintf(Position,"%d",Rank);
        char text[32];
        Elapsed.PrintToString(text,0);
        FEPrintf(GetDataObject(),"%s",text);
    }
}

void PCTollboothStat::Draw()
{
    FEPrintf(GetTitleObject(),"%d",Index);
    if(Rank==-1)
    {
        FEngSetLanguageHash(Position,FE_TEXT_KO);
        FEngSetLanguageHash(GetDataObject(),FE_TEXT_KO);
    }
    else if(Elapsed.GetSeconds()==0.0f)
    {
        FEngSetLanguageHash(Position,FE_TEXT_STAT_UNAVAILABLE);
        FEngSetLanguageHash(GetDataObject(),FE_TEXT_STAT_UNAVAILABLE);
    }
    else
    {
        FEPrintf(Position,"%d",Rank);
        char text[32];
        Elapsed.PrintToString(text,0);
        FEPrintf(GetDataObject(),"+%s",text);
    }
}

void PostRaceResultsScreen::SetupResults()
{
    static const float milesPerHourPerMeterPerSecond=2.2369899749755859375f;
    FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS));
    FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS));
    FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS));
    if((static_cast<int>(mRaceType)>=0 && static_cast<int>(mRaceType)<=3) || static_cast<int>(mRaceType)==5)
    {
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS,FE_TEXT_POSITION);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS,FE_TEXT_NAME);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS,static_cast<int>(mRaceType)==5?FE_TEXT_SPEED:FE_TEXT_TIME);
    }
    FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_STANDINGS_UPPER);
    FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_STATISTICS);
    unsigned int speed_units=FEDatabase->GetGameplaySettings()->SpeedoUnits==1?FE_KEY_HUD_KMH:FE_KEY_HUD_MPH;
    if(static_cast<int>(mRaceType)<0 || static_cast<int>(mRaceType)>5) return;
    for(int rank=1;rank<=mNumberOfRacers;++rank)
    {
        int i=0;
        GRacerInfo* racerInfo=&GRaceStatus::Get().GetRacerInfo(0);
        while(racerInfo->GetRanking()!=rank)
        {
            racerInfo=&GRaceStatus::Get().GetRacerInfo(i);
            ++i;
        }
        if(static_cast<int>(mRaceType)==5)
        {
            float speed=racerInfo->GetPointTotal();
            if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) speed=speed*0.27777999639511108398f*static_cast<const volatile float&>(static_cast<const volatile float&>(milesPerHourPerMeterPerSecond));
            void* allocation=::operator new(sizeof(GenericResult),__FILE__,__LINE__);
            GenericResult* stat=0;
            if(allocation)
            {
                FEString* data=RaceResults.GetCurrentString("COLUMN3_DATA");
                FEString* position=RaceResults.GetCurrentString("COLUMN2_DATA");
                FEString* name=RaceResults.GetCurrentString("COLUMN1_DATA");
                stat=::new (allocation) GenericResult(name,data,position,speed_units,speed,"%$0.0f",racerInfo);
            }
            RaceResults.AddStat(stat);
        }
        else
        {
            void* allocation=::operator new(sizeof(RaceResultStat),__FILE__,__LINE__);
            RaceResultStat* stat=0;
            if(allocation)
            {
                FEString* data=RaceResults.GetCurrentString("COLUMN3_DATA");
                FEString* position=RaceResults.GetCurrentString("COLUMN2_DATA");
                FEString* name=RaceResults.GetCurrentString("COLUMN1_DATA");
                stat=::new (allocation) RaceResultStat(name,data,position,racerInfo);
            }
            RaceResults.AddStat(stat);
        }
    }
}

#pragma inline_depth(1)
void PostRaceResultsScreen::SetupLapStats(int racerIndex,GRacerInfo* racer_info)
{
    FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_STANDINGS);
    switch(static_cast<int>(mRaceType))
    {
    case 0:case 2:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_STAGES_UPPER);
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS));
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS,FE_TEXT_STAGE);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS,FE_TEXT_POSITION);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS,FE_TEXT_TIME);
        break;
    case 1:case 3:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_LAPS_UPPER);
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS));
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS,FE_TEXT_LAP);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS,FE_TEXT_POSITION);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS,FE_TEXT_TIME);
        break;
    case 5:
        if(GRaceStatus::Exists()) GRaceStatus::Get().SortCheckPointRankings();
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_SPEEDTRAPS_UPPER);
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS));
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS,FE_TEXT_SPEEDTRAP);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_SECONDARY_STATS,FE_TEXT_POSITION);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS,FE_TEXT_SPEED);
        break;
    case 4:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TITLE,FE_TEXT_TOLLBOOTHS_UPPER);
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS));
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_PRIMARY_STATS,FE_TEXT_TOLLBOOTH);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_RESULTS_TERTIARY_STATS,FE_TEXT_TIME);
        FEngSetLanguageHash(GetPackageName(),raceButtonHash_,FE_TEXT_STATISTICS);
        break;
    default:break;
    }
    StatsPanel& panel=RacerStats[racerIndex];
    panel.SetRacerName(racer_info->GetName());
    switch(static_cast<int>(mRaceType))
    {
    case 0:case 2:
        {
            for(unsigned int checkIndex=0;checkIndex<4;++checkIndex)
            {
                void* allocation=::operator new[](sizeof(PCProgressStat));
                PCProgressStat* stat=0;
                if(allocation)
                {
                    float seconds=racer_info->mNativeProgressTimes[checkIndex];
                    int rank=racer_info->mNativeProgressPositions[checkIndex];
                    FEString* data=panel.GetCurrentString("COLUMN3_DATA");
                    FEString* name=panel.GetCurrentString("COLUMN1_DATA");
                    FEString* position=panel.GetCurrentString("COLUMN2_DATA");
                    stat=::new (allocation) PCProgressStat(name,data,position,checkIndex,seconds,rank);
                }
                panel.AddStat(stat);
            }
            float seconds=racer_info->IsFinishedRacing()?racer_info->GetRaceTime():0.0f;
            void* allocation=::operator new[](sizeof(PCProgressStat));
            PCProgressStat* stat=0;
            if(allocation)
            {
                int rank=racer_info->GetRanking();
                FEString* data=panel.GetCurrentString("COLUMN3_DATA");
                FEString* name=panel.GetCurrentString("COLUMN1_DATA");
                FEString* position=panel.GetCurrentString("COLUMN2_DATA");
                stat=::new (allocation) PCProgressStat(name,data,position,4,seconds,rank);
            }
            panel.AddStat(stat);
        }
        break;
    case 1:case 3:
        for(int lapIndex=0;lapIndex<GRaceStatus::Get().GetRaceParameters()->GetNumLaps();++lapIndex)
        {
            int lapPosition=GRaceStatus::Get().GetLapPosition(lapIndex,racerIndex,true);
            if(racer_info->GetIsKnockedOut() && lapPosition<=1) lapPosition=-1;
            void* allocation=::operator new(sizeof(LapStat),__FILE__,__LINE__);
            LapStat* stat=0;
            if(allocation)
            {
                FEString* position=panel.GetCurrentString("COLUMN2_DATA");
                FEString* data=panel.GetCurrentString("COLUMN3_DATA");
                FEString* name=panel.GetCurrentString("COLUMN1_DATA");
                float seconds=GRaceStatus::Get().GetLapTime(lapIndex,racerIndex,false);
                stat=::new (allocation) LapStat(name,data,position,lapIndex+1,seconds,lapPosition);
            }
            panel.AddStat(stat);
        }
        break;
    case 5:
        for(int trapIndex=0;trapIndex<GRaceStatus::Get().GetNumRaceSpeedTraps();++trapIndex)
        {
            void* allocation=::operator new(sizeof(SpeedStat),__FILE__,__LINE__);
            SpeedStat* stat=0;
            if(allocation)
            {
                GRaceStatus* speedStatus=&GRaceStatus::Get();
                FEString* position=panel.GetCurrentString("COLUMN2_DATA");
                FEString* data=panel.GetCurrentString("COLUMN3_DATA");
                FEString* name=panel.GetCurrentString("COLUMN1_DATA");
                int rank=GRaceStatus::Get().GetRaceSpeedTrapPosition(trapIndex,racerIndex);
                float speed=speedStatus->GetRaceSpeedTrapSpeed(trapIndex,racerIndex);
                stat=::new (allocation) SpeedStat(name,data,position,trapIndex+1,speed,rank);
            }
            panel.AddStat(stat);
        }
        break;
    case 4:
        {
            for(int boothIndex=0;boothIndex<GRaceStatus::Get().GetNumRaceTollbooths();++boothIndex)
            {
                void* allocation=::operator new[](sizeof(PCTollboothStat));
                PCTollboothStat* stat=0;
                if(allocation)
                {
                    FEString* position=panel.GetCurrentString("COLUMN2_DATA");
                    FEString* data=panel.GetCurrentString("COLUMN3_DATA");
                    FEString* name=panel.GetCurrentString("COLUMN1_DATA");
                    float seconds=GRaceStatus::Get().GetRaceTollboothTime(boothIndex,racerIndex);
                    stat=::new (allocation) PCTollboothStat(name,data,position,boothIndex+1,seconds,1);
                }
                panel.AddStat(stat);
            }
            float seconds=racer_info->IsFinishedRacing()?GRaceStatus::Get().GetRaceTimeRemaining():0.0f;
            void* allocation=::operator new[](sizeof(PCTollboothStat));
            PCTollboothStat* stat=0;
            if(allocation)
            {
                int boothCount=GRaceStatus::Get().GetNumRaceTollbooths();
                FEString* data=panel.GetCurrentString("COLUMN3_DATA");
                FEString* name=panel.GetCurrentString("COLUMN1_DATA");
                FEString* position=panel.GetCurrentString("COLUMN2_DATA");
                stat=::new (allocation) PCTollboothStat(name,data,position,boothCount+1,seconds,1);
            }
            panel.AddStat(stat);
        }
        break;
    default:break;
    }
}
#pragma inline_depth()

#include "../../../online/NetworkCore.hpp"
#include "../../../online/LobbyCore.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../camera/Camera.hpp"
extern eView eViews[];

PostRaceResultsScreen::~PostRaceResultsScreen()
{
    const int mode=FEDatabase->GetGameMode();
    if(mode&(8|64)) {
        LobbyGames::Instance().SetResultUpdateCB(0,0);
        if(NetworkCore::Instance().GetConnectionStatusPC()==0 &&
           FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN)
            LobbyCore::Instance().Suspend();
        if(msgHandle) {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
        eViews[1].pCamera->SetSimTimeMultiplier(1.0f);
    }
}


unsigned char pcOnlineErrorPending=0;
extern unsigned int pcOnlineErrorDialogHandle;
#include "../../../world/OnlineManager.hpp"
#include "../../../Generated/Messages/MNotifyRaceAbandoned.h"



void ExitOnlineMode(const char* currentPackageName);
extern bool photoFinishRestartSelected_;

void PostRaceResultsScreen::NotificationMessage(unsigned int msg,FEObject* pObject,unsigned int Param1,unsigned int Param2)
{
    (void)pObject;(void)Param1;(void)Param2;
    switch(msg) {
    case FE_KEY_INIT_COMPLETE:
        if((static_cast<unsigned char>(FEDatabase->GetGameMode() >> 6) & 1) ||
           (static_cast<unsigned char>(FEDatabase->GetGameMode() >> 3) & 1)) {
            FEngSetScript(GetPackageName(),FE_KEY_RESULTS_OFFLINE_CONTROLS,FE_KEY_HIDE,true);
            FEngSetScript(GetPackageName(),FE_KEY_RESULTS_ONLINE_CONTROLS,FE_KEY_APPEAR,true);
            FEngSetInvisible(GetPackageName(),FE_KEY_RESULTS_HIDDEN_OPTIONS);
        }
        return;
    case FE_MSG_FEMSG_DISCONNECT:
        ExitOnlineMode(GetPackageName());
        return;
    case FE_MSG_PAD_ACCEPT:
        if(FEngIsScriptSet(GetPackageName(),FE_KEY_RESULTS_PANEL_UINT,FE_KEY_ONLINE_POSITION))return;
        if(static_cast<int>(GRaceStatus::Get().GetRaceContext())==2 &&
           GRaceStatus::Get().GetRaceParameters()->GetIsBossRace() && mPlayerRacerInfo &&
           (mPlayerRacerInfo->IsFinishedRacing() || mPlayerRacerInfo->GetIsTotalled() ||
            mPlayerRacerInfo->GetIsEngineBlown() || mPlayerRacerInfo->GetIsKnockedOut() ||
            mPlayerRacerInfo->GetIsBusted()) && mPlayerRacerInfo->GetRanking()!=1) {
            DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",static_cast<eDialogTitle>(1),
                text_hash_ok,text_hash_cancel,FE_MSG_ACCEPT_POST_RACE_LOSS,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,
                static_cast<eDialogFirstButtons>(1),FE_TEXT_CONFIRM_QUIT_TO_FREE_ROAM);
            return;
        }

    case FE_MSG_ACCEPT_POST_RACE_LOSS:
        if(!FEngIsScriptSet(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_BACK))
            FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_BACK,true);
        return;
    case FE_KEY_DISMISS_CONFIRMATION:
        cFEng::Get()->QueuePackageMessage(FE_MSG_POST_RACE_ACTION,GetPackageName(),0);
        return;
    case FE_KEY_PAD_LTRIGGER:
        if(mPostRaceScreenMode!=POSTRACESCREENMODE_RESULTS) {
            if(--mIndexOfCurrentRacer<0)mIndexOfCurrentRacer=mNumberOfRacers-1;
            Setup();
        }
        return;
    case FE_KEY_PAD_RTRIGGER:
        if(mPostRaceScreenMode!=POSTRACESCREENMODE_RESULTS) {
            if(++mIndexOfCurrentRacer>=mNumberOfRacers)mIndexOfCurrentRacer=0;
            Setup();
        }
        return;
    case FE_MSG_PAD_BUTTON4: {
        int mode=static_cast<int>(mPostRaceScreenMode);
        if(static_cast<int>(mRaceType)==4)
            mPostRaceScreenMode=static_cast<PostRaceScreenMode>(mode==2?1:2);
        else {
            mPostRaceScreenMode=static_cast<PostRaceScreenMode>(++mode);
            if(mode==3)mPostRaceScreenMode=POSTRACESCREENMODE_RESULTS;
        }
        Setup();
        return;
    }
    case FE_KEY_INPUT_NOTIFICATION:
        if(!((static_cast<unsigned char>(FEDatabase->GetGameMode() >> 3) & 1) ||
             (static_cast<unsigned char>(FEDatabase->GetGameMode() >> 6) & 1)))return;
        {
            OnlineRacer* racer=TheOnlineManager.GetLocalRacer();
            const float countdown=racer?racer->GetEndRaceCountdown():-1.0f;
            if(racer && countdown>=0.0f) {
                char countdownStr[32];
                Timer time(countdown);
                time.PrintToString(countdownStr,0);
                FEPrintf(GetPackageName(),FE_KEY_ONLINE_TIMER_UINT,countdownStr);
            } else if(!FEngIsScriptSet(GetPackageName(),FE_KEY_RESULTS_CONTROLS,FE_KEY_LEAVE))
                FEngSetScript(GetPackageName(),FE_KEY_RESULTS_CONTROLS,FE_KEY_LEAVE,true);
            if(!pcOnlineErrorPending && pcOnlineErrorDialogHandle==0 &&
               TheOnlineManager.GetState()==OLS_RACE_END &&
               FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN &&
               LobbyCore::Instance().IsSuspended()) {
                LobbyCore::Instance().Resume(false);
                LobbyGames::Instance().SetResultUpdateCB(&PostRaceResultsScreen::ResultUpdateCB,this);
                if(!msgHandle)
                    msgHandle=DialogInterface::ShowMessage(GetPackageName(),"",static_cast<eDialogTitle>(2),
                                                          GetLocalizedString(FE_TEXT_CONNECTING_EA_SERVERS));
            } else if(msgHandle>0) {
                DialogInterface::DismissDialog(msgHandle);msgHandle=0;
            }
            GRaceStatus::Get().CalculateRankings();
            Setup();
        }
        return;
    case FE_MSG_PAD_BUTTON5:
        if(!((static_cast<unsigned char>(FEDatabase->GetGameMode() >> 6) & 1) ||
           (static_cast<unsigned char>(FEDatabase->GetGameMode() >> 3) & 1)))
            DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",static_cast<eDialogTitle>(1),
                text_hash_ok,text_hash_cancel,FE_MSG_ACCEPT_POST_RACE_QUIT,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,
                static_cast<eDialogFirstButtons>(1),FE_TEXT_CONFIRM_RESTART_RACE);
        return;
    case FE_KEY_EXIT_COMPLETE:
        if((static_cast<unsigned char>(FEDatabase->GetGameMode() >> 6) & 1) ||
           (static_cast<unsigned char>(FEDatabase->GetGameMode() >> 3) & 1)) {
            if(TheOnlineManager.GetState()!=OLS_RACE_END)return;
            FEManager::RequestUnPauseSimulation(0);
            new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        }

        if((static_cast<unsigned char>(FEDatabase->GetGameMode() >> 6) & 1) ||
           (static_cast<unsigned char>(FEDatabase->GetGameMode() >> 3) & 1))return;
        if(cFEng::Get()->IsPackagePushed("InGamePhotoMaster.fng")) {
            cFEng::Get()->QueuePackagePop(1);
            if(cFEng::Get()->IsPackagePushed("InGameBackground.fng"))cFEng::Get()->QueuePackagePop(1);
            return;
        }
        {
            const bool playerDone=mPlayerRacerInfo &&
                (mPlayerRacerInfo->IsFinishedRacing() || mPlayerRacerInfo->GetIsTotalled() ||
                 mPlayerRacerInfo->GetIsEngineBlown() || mPlayerRacerInfo->GetIsKnockedOut() ||
                 mPlayerRacerInfo->GetIsBusted());
            const bool ddayRace=GRaceStatus::Get().GetRaceParameters() &&
                GRaceStatus::Get().GetRaceParameters()->GetIsDDayRace();
            if(GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceContext())==2 && !ddayRace) {
                if(playerDone) {
                    GRaceStatus::Get().RaceAbandoned();
                    MNotifyRaceAbandoned().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
                }
                new EUnPause();
            } else if(playerDone)new EQuitToFE(GARAGETYPE_MAIN_FE,0);
            else new EUnPause();
        }
        return;
    case FE_MSG_ACCEPT_POST_RACE_QUIT:
        new EUnPause();
        if(cFEng::Get()->IsPackagePushed("InGamePhotoMaster.fng"))photoFinishRestartSelected_=true;
        else new ERestartRace();
        return;
    default:
        return;
    }
}
