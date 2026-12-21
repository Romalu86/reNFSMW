#include "FEPkg_PostRace.hpp"
#include "../../database/OnlineDB.hpp"
#include <cstdarg>
// Original DialogInterface declarations, identical to the existing feDialogBox/EAM contract.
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
        if (!FEngIsScriptSet(ParentPkg,0x8A41F5B9u,0x5079C8F8u)) FEngSetScript(ParentPkg,0x8A41F5B9u,0x5079C8F8u,true);
        FEngSetButtonTexture(FEngFindImage(ParentPkg,0x5BC),0x5BC);
        FEngSetButtonTexture(FEngFindImage(ParentPkg,0x682),0x682);
        FEPrintf(ParentPkg,0xEB43CCB0u,"%s",RacerName);
    }
    else if (!FEngIsScriptSet(ParentPkg,0x8A41F5B9u,0x0016A259u)) FEngSetScript(ParentPkg,0x8A41F5B9u,0x0016A259u,true);
    for (FEWidget* widgey=TheStats.GetHead();widgey!=TheStats.EndOfList();widgey=widgey->GetNext()) widgey->Draw();
}

void StatsPanel::AddStat(RaceStat* stat)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),0x001744B3u,true);
    TheStats.AddTail(stat); ++iWidgetToAdd;
}

void StatsPanel::AddInfoStat(unsigned int title, unsigned int info)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),0x001744B3u,true);
    InfoStat* stat=new ("InfoStat",0) InfoStat(GetCurrentString("COLUMN1_DATA"),GetCurrentString("COLUMN3_DATA"),title,info);
    TheStats.AddTail(stat);
    ++iWidgetToAdd;
}

void StatsPanel::AddGenericStat(float stat_data, unsigned int title_hash, unsigned int units_hash, const char* format)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),0x001744B3u,true);
    GenericStat* stat=new ("GenericStat",0) GenericStat(GetCurrentString("COLUMN1_DATA"),GetCurrentString("COLUMN3_DATA"),stat_data,title_hash,units_hash,format);
    TheStats.AddTail(stat);
    ++iWidgetToAdd;
}

void StatsPanel::AddTimerStat(float seconds, unsigned int title_hash)
{
    FEngSetScript(ParentPkg,FEngHashString("LINE%d_GROUP",iWidgetToAdd),0x001744B3u,true);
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
    case 0x4A805994u:
    case 0x9AFA53A7u:
        if (mNumberOfRacers <= 1 || mPostRaceScreenMode == POSTRACESCREENMODE_RESULTS)
            return static_cast<eMenuSoundTriggers>(-1);
        break;
    case 0x7B6B89D7u:
        break;
    default:
        return maybe;
    }
    if (FEngIsScriptSet(GetPackageName(), 0x57EFB2FB, 0x0016A259))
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
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(std::fabs(winner.GetRaceTime()-currentTime),0xAB44ED8B);
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0xAB44ED8B,0x0FC1BF40);
}

void PostRaceResultsScreen::SetupStat_LapVariance()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(racer.GetLapsCompleted()>=2)
    {
        float best=GRaceStatus::Get().GetBestLapTime(mIndexOfCurrentRacer);
        float worst=GRaceStatus::Get().GetWorstLapTime(mIndexOfCurrentRacer);
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(worst-best,0x4121E8C4);
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x4121E8C4,0x0FC1BF40);
}

void PostRaceResultsScreen::SetupStat_TrafficCollisions()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f) RacerStats[mIndexOfCurrentRacer].AddGenericStat(static_cast<float>(racer.GetTrafficCarsHit()),0x094BFDFC,0,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x094BFDFC,0x0FC1BF40);
}

void PostRaceResultsScreen::SetupStat_AccumulatedSpeed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    float speed=racer.GetPointTotal();unsigned int units=0x8569A25F;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) { speed*=0.2777799963951111f; speed*=2.236989974975586f;units=0x8569AB44; }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f) RacerStats[mIndexOfCurrentRacer].AddGenericStat(speed,0xD57E02AB,units,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0xD57E02AB,0x0FC1BF40);
}

void PostRaceResultsScreen::SetupStat_SpeedVariance()
{
    GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    float best=GRaceStatus::Get().GetBestSpeedTrapSpeed(mIndexOfCurrentRacer);
    float worst=GRaceStatus::Get().GetWorstSpeedTrapSpeed(mIndexOfCurrentRacer);
    if(best>0.0f && worst>0.0f)
    {
        float variance=worst-best;unsigned int units=0x8569A25F;
        if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) { variance*=0.2777799963951111f; variance*=2.236989974975586f;units=0x8569AB44; }
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(variance,0x6EEABE8C,units,"%$0.0f");
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x6EEABE8C,0x0FC1BF40);
}

void PostRaceResultsScreen::SetupStat_SpeedBehind()
{
    static const float milesPerHourPerMeterPerSecond=2.236989974975586f;
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(mIndexOfWinner>=0)
    {
        GRacerInfo& winner=GRaceStatus::Get().GetRacerInfo(mIndexOfWinner);
        float difference=std::fabs(winner.GetPointTotal()-racer.GetPointTotal());unsigned int units=0x8569A25F;
        if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) { difference=difference*0.2777799963951111f*static_cast<const volatile float&>(static_cast<const volatile float&>(milesPerHourPerMeterPerSecond));units=0x8569AB44; }
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(difference,0x2E54B7ED,units,"%$0.0f");
    }
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x2E54B7ED,0x0FC1BF40);
}

void PostRaceResultsScreen::SetupRacerStats(int index,GRacerInfo* racer)
{
    FEngSetLanguageHash(GetPackageName(),0x2D691760,0x4E706980);
    switch(static_cast<int>(mRaceType))
    {
    case 0:case 2:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0x1135F776);break;
    case 1:case 3:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0x7B8F45DF);break;
    case 4:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0xAC23368C);break;
    case 5:FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0xAEF51E9D);break;
    }
    RacerStats[index].SetRacerName(racer->GetName());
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
    mPlayerRacerInfo=0;mMaxSlotsLeftSide=11;m_raceResultsUploaded=false;raceButtonHash_=0x6F2315C4;
    bEnableEAMessenger=false;
    if(static_cast<int>(mRaceType)==4) mPostRaceScreenMode=POSTRACESCREENMODE_LAPSTATS;
    for(int i=0;i<mNumberOfRacers;++i)
    {
        GRacerInfo* info=&GRaceStatus::Get().GetRacerInfo(i);
        if(info->GetSimable() && mIndexOfCurrentRacer==-1 && info->GetSimable()->IsPlayer()) { mPlayerRacerInfo=info;mIndexOfCurrentRacer=i;break; }
    }
    for(int i=0;i<16;++i) RacerStats[i].SetParentPkg(GetPackageName());
    RaceResults.SetParentPkg(GetPackageName());Setup();
    if(FEDatabase->GetGameMode()&(8|64))
    {
        cFEng::Get()->QueuePackageMessage(0x5E5B26A1,GetPackageName(),0);
        FEngSetScript(GetPackageName(),0x7D913050,0x001CA7C0,false);
        FEngSetScript(GetPackageName(),0x77CE0364,0x03826A28,false);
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
        FEngSetScript(GetPackageName(),FEngHashString("LINE%d_GROUP",i),0x0016A259,true);
        if(mPostRaceScreenMode==POSTRACESCREENMODE_STATS || (mPostRaceScreenMode==POSTRACESCREENMODE_LAPSTATS && static_cast<int>(mRaceType)==4)) FEngSetInvisible(FEngFindObject(GetPackageName(),FEngHashString("COLUMN2_DATA%d",i)));
        else FEngSetVisible(FEngFindObject(GetPackageName(),FEngHashString("COLUMN2_DATA%d",i)));
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x586AB4A6));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x44AC8987));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x30EE5E68));
    switch(mPostRaceScreenMode)
    {
    case POSTRACESCREENMODE_RESULTS:RaceResults.Reset();SetupResults();RaceResults.Draw(mNumberOfRacers);break;
    case POSTRACESCREENMODE_STATS:RacerStats[mIndexOfCurrentRacer].Reset();SetupRacerStats(mIndexOfCurrentRacer,&GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer));RacerStats[mIndexOfCurrentRacer].Draw(mNumberOfRacers);break;
    case POSTRACESCREENMODE_LAPSTATS:RacerStats[mIndexOfCurrentRacer].Reset();SetupLapStats(mIndexOfCurrentRacer,&GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer));RacerStats[mIndexOfCurrentRacer].Draw(mNumberOfRacers);break;
    default:break;
    }
    if(!(FEDatabase->GetGameMode()&(8|64)) && !FEngIsScriptSet(GetPackageName(),0x445A862B,0x5079C8F8)) FEngSetScript(GetPackageName(),0x445A862B,0x5079C8F8,true);
}

void PostRaceResultsScreen::ResultUpdateCB(const LobbyGamesN::_GameResultUpdateT* result ,void* context)
{
    static_cast<PostRaceResultsScreen*>(context)->Setup();
}

#include "../../../Gameplay/GManager.h"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MEnterSafeHouse.h"
char* GetTranslatedString(int);
#include "../../../Generated/Events/EShowResults.hpp"

PursuitData PostRacePursuitScreen::mPursuitData;

PostRaceMilestonesScreen::PostRaceMilestonesScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    mBountyEarned=0.0f;mCopDestructionBountyShown=false;mCurrMilestoneScriptHash=0;mCurrMilestoneIndex=-1;
    mpDataBigIcon=FEngFindImage(GetPackageName(),0x14564FB9);
}

PostRaceMilestonesScreen::~PostRaceMilestonesScreen()
{

}

void PostRaceMilestonesScreen::StartMilestoneDoneAnimations()
{
    FEngSetScript(mpDataBigIcon,0x0016A259,true);
    FEngSetScript(GetPackageName(),0xE526D0D2,0x033113AC,true);
    FEngSetScript(GetPackageName(),0xE1045A4F,0x033113AC,true);
    FEngSetScript(GetPackageName(),0x962B9C62,FEHashUpper("POS2"),true);
    FEngSetScript(GetPackageName(),0xEC85C7E4,FEHashUpper("POS2"),true);
}

bool PostRaceMilestonesScreen::SetMilestoneAnimationScriptHash(bool isMilestone,int type)
{
    switch(type)
    {
    case static_cast<int>(0xA61CAC24u):mCurrMilestoneScriptHash=FEHashUpper("POS2");break;
    case static_cast<int>(0x850A64BCu):mCurrMilestoneScriptHash=FEHashUpper("POS6");break;
    case static_cast<int>(0xCDF36FC2u):mCurrMilestoneScriptHash=FEHashUpper("POS5");break;
    case static_cast<int>(0xEB45F99Du):mCurrMilestoneScriptHash=FEHashUpper("POS4");break;
    case static_cast<int>(0xFD989A3Au):mCurrMilestoneScriptHash=FEHashUpper("POS3");break;
    case 0x2377E50D:mCurrMilestoneScriptHash=FEHashUpper("POS1");break;
    case 0x033FA23A:mCurrMilestoneScriptHash=FEHashUpper(isMilestone?"POS7":"POS0");break;
    case 0x4FC942CA:mCurrMilestoneScriptHash=FEHashUpper("POS00");break;
    case 0x5392E4FD:mCurrMilestoneScriptHash=FEHashUpper("POS8");break;
    default:mCurrMilestoneScriptHash=0;break;
    }
    return mCurrMilestoneScriptHash!=0;
}

void PostRaceMilestonesScreen::StartAnimations(bool isMilestone,int type,float bounty,const char* description)
{
    mBountyEarned+=bounty;
    SetMilestoneAnimationScriptHash(isMilestone,type);
    FEngSetTextureHash(mpDataBigIcon,FEDatabase->GetMilestoneIconHash(type,isMilestone));
    FEPrintf(GetPackageName(),0xE526D0D2,"%s",description);
    if(bounty>0.0f) FEngSetVisible(FEngFindObject(GetPackageName(),0xE1045A4F));
    else FEngSetInvisible(FEngFindObject(GetPackageName(),0xE1045A4F));
    FEPrintf(GetPackageName(),0xE1045A4F,"%s: %$0.0f",GetLocalizedString(0x29B1B96A),bounty);
    FEPrintf(GetPackageName(),0x324F7792,"%s: %$0.0f",GetLocalizedString(0x5CCF949A),mBountyEarned);
    FEngSetScript(mpDataBigIcon,0x5079C8F8,true);
}

bool PostRaceMilestonesScreen::StartBountyAnimations(bool copDestruction)
{
    char description[64];float bounty;int type;
    if(!copDestruction)
    {
        bounty=static_cast<float>(PostRacePursuitScreen::GetPursuitData().mRepAchievedNormal);type=0x033FA23A;
        bSNPrintf(description,64,"%s",GetLocalizedString(0x4D64888D));
    }
    else
    {
        bounty=static_cast<float>(PostRacePursuitScreen::GetPursuitData().mRepAchievedCopDestruction);type=0x4FC942CA;
        const char* text=GetLocalizedString(0x23F6E732);
        bSNPrintf(description,64,"%s: %$d",text,PostRacePursuitScreen::GetPursuitData().mNumCopsDestroyed);
    }
    StartAnimations(false,type,bounty,description);return true;
}

bool PostRaceMilestonesScreen::StartMilestoneAnimations()
{
    ++mCurrMilestoneIndex;
    const GMilestone* milestone=PostRacePursuitScreen::GetPursuitData().GetMilestone(mCurrMilestoneIndex);
    if(milestone)
    {
        char value[32],description[64];
        float goal=milestone->GetRequiredValue();unsigned int type=milestone->GetTypeKey();
        FEDatabase->SetMilestoneDescriptionString(value,type,milestone->GetCurrentValue(),goal,false);
        unsigned int textHash=FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d_SHORT",milestone->GetLocalizationTag());
        const char* text=GetLocalizedString(textHash);
        bSNPrintf(description,64,"%s: %s",text,value);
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
            char value[32],description[64];GManager* manager=&GManager::Get();
            float best=manager->GetBestValue(race->GetChallengeType());
            float goal=race->GetChallengeGoal();
            FEDatabase->SetMilestoneDescriptionString(value,race->GetChallengeType(),best,goal,false);
            unsigned int textHash=FEDatabase->GetChallengeHeaderHash(race->GetLocalizationTag());
            bSNPrintf(description,64,"%s: %s",GetTranslatedString(textHash),value);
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
    case 0x35F8620B:StartBountyAnimations(false);return;
    case 0x0D3C3DE7:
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
    case 0x406415E3:cFEng::Get()->QueuePackagePop(1);new EShowResults(FERESULTTYPE_PURSUIT,false);return;
    case 0xC98356BA:
        if(FEngIsScriptSet(mpDataBigIcon,0x5079C8F8) && !FEngIsScriptRunning(mpDataBigIcon,0x5079C8F8)) FEngSetScript(mpDataBigIcon,mCurrMilestoneScriptHash,true);
        return;
    default:return;
    }
}

PursuitResultsDatum::PursuitResultsDatum(PursuitResultsDatumType type,unsigned int name,float number,float goal,int checked) : ArrayDatum(0,0)
{
    mType=type;mName=name;mNumber=number>=0.0f?number:0.0f;mGoal=goal;mChecked=checked;
}

void PursuitResultsDatum::NotificationMessage(unsigned int msg ,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{

}

PostRacePursuitScreen::~PostRacePursuitScreen()
{
    if(mPursuitData.mExitToSafehouse)
    {
        mPursuitData.mExitToSafehouse=0;
        MEnterSafeHouse(0).Post(UCrc32(0x20D60DBFu));
    }
}

// PC 0056A440; preserve repeated virtual calls and unchanged values on absent input.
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
    unsigned int mass_units=0xC173E1BBu;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
    {
        mass_units=0xC173DE1Fu;
        nos=nos*0.45359000563621520996f;
    }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(nos,0x114E759Fu,mass_units,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x114E759Fu,0x0FC1BF40u);
}

void PostRaceResultsScreen::SetupStat_TopSpeed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int speedUnits=0x8569AB44u;
    float speed=racer.GetTopSpeed()*2.2369899749755859375f;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
    {
        speedUnits=0x8569A25Fu;
        speed=speed*1.6093100309371948242f;
    }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(speed,0x0EF34382u,speedUnits,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x0EF34382u,0x0FC1BF40u);
}

void PostRaceResultsScreen::SetupStat_AverageSpeed()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int speedUnits=0x8569AB44u;
    float speed=racer.CalcAverageSpeed();
    speed *= 2.2369899749755859375f;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
    {
        speedUnits=0x8569A25Fu;
        speed=speed*1.6093100309371948242f;
    }
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(speed,0x57F4140Au,speedUnits,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x57F4140Au,0x0FC1BF40u);
}

void PostRaceResultsScreen::SetupStat_ZeroToSixty()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int speedUnits=0xCCBC22B3u;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) speedUnits=0xB8CF16FCu;
    if(racer.GetZeroToSixtyTime()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(racer.GetZeroToSixtyTime(),speedUnits);
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(speedUnits,0x0FC1BF40u);
}

void PostRaceResultsScreen::SetupStat_QuarterMile()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    unsigned int timeUnits=0x49FD5DCBu;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) timeUnits=0x1C6F2A82u;
    if(racer.GetQuarterMileTime()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddTimerStat(racer.GetQuarterMileTime(),timeUnits);
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(timeUnits,0x0FC1BF40u);
}

void PostRaceResultsScreen::SetupStat_PerfectShifts()
{
    GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(mIndexOfCurrentRacer);
    if(GRaceStatus::Get().GetRaceTimeElapsed()>0.0f && racer.HasPostRaceStatsPC())
        RacerStats[mIndexOfCurrentRacer].AddGenericStat(static_cast<float>(racer.GetPerfectShifts()),0x680AC597u,0,"%$0.0f");
    else RacerStats[mIndexOfCurrentRacer].AddInfoStat(0x680AC597u,0x0FC1BF40u);
}

#include "../../../Gameplay/GInfractionManager.h"
#include "../../../misc/GameFlow.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../Memcard/uiMemcardInterface.hpp"
#include "../../FEManager.hpp"
#include <new>

// Original event declarations, repeated from their owning generated CPPs.



PursuitResultsArraySlot::PursuitResultsArraySlot(FEObject* obj,FEString* itemName,FEString* itemNumber,FEImage* itemChecked,FEImage* emptyMark)
    : ArraySlot(obj),pcWrapperGroup(obj),mItemName(itemName),mItemNumber(itemNumber),mItemChecked(itemChecked),pcEmptyMark(emptyMark)
{
}

void PursuitResultsArraySlot::Update(ArrayDatum* datum,bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if(!datum) return;
    PursuitResultsDatum* pursuitDatum=static_cast<PursuitResultsDatum*>(datum);
    FEngSetScript(mItemChecked,0x0016A259u,true);
    FEngSetScript(pcEmptyMark,0x0016A259u,true);
    FEngSetScript(pcWrapperGroup,0x001744B3u,true);
    if(mItemName)
    {
        FEngSetScript(mItemName,0x001744B3u,true);
        FEngSetLanguageHash(mItemName,pursuitDatum->GetName());
    }
    switch(static_cast<int>(pursuitDatum->GetType()))
    {
    case PursuitResultsDatum::PursuitResultsDatumType_Number:
        FEPrintf(mItemNumber,"%$d",static_cast<int>(static_cast<long long>(pursuitDatum->GetNumber())));
        FEngSetScript(mItemNumber,0x001744B3u,true);
        switch(pursuitDatum->GetChecked())
        {
        case 1:FEngSetScript(mItemChecked,0x001CA7C0u,true);break;
        case 2:FEngSetScript(mItemChecked,0x00163C76u,true);break;
        default:FEngSetScript(mItemChecked,0x0016A259u,true);break;
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Time:
        {
            char timeString[32];
            Timer timeTimer(pursuitDatum->GetNumber());
            timeTimer.PrintToString(timeString,0);
            FEPrintf(mItemNumber,"%s",timeString);
            FEngSetScript(mItemNumber,0x001744B3u,true);
            switch(pursuitDatum->GetChecked())
            {
            case 1:FEngSetScript(mItemChecked,0x001CA7C0u,true);break;
            case 2:FEngSetScript(mItemChecked,0x00163C76u,true);break;
            default:FEngSetScript(mItemChecked,0x0016A259u,true);break;
            }
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Milestone_Number:
        {
            bool unchecked=pursuitDatum->GetChecked()!=1 && pursuitDatum->GetChecked()!=2;
            float temp=pursuitDatum->GetNumber();
            float goal=pursuitDatum->GetGoal();
            char outputStr[32];
            if(unchecked)
            {
                if(temp>goal) temp=goal;
                bSPrintf(outputStr,"%$0.0f/%$0.0f",temp,goal);
            }
            else bSPrintf(outputStr,"%$0.0f",goal);
            FEPrintf(mItemNumber,"%s",outputStr);
            FEngSetScript(mItemNumber,0x001744B3u,true);
            if(pursuitDatum->GetChecked()==2) FEngSetScript(pcWrapperGroup,0x00163C76u,true);
            switch(pursuitDatum->GetChecked())
            {
            case 1:FEngSetScript(mItemChecked,0x001CA7C0u,true);break;
            case 2:FEngSetScript(mItemChecked,0x00163C76u,true);break;
            default:FEngSetScript(pcEmptyMark,0x001CA7C0u,true);break;
            }
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Milestone_Time:
    case 4:
        {
            bool unchecked=pursuitDatum->GetChecked()!=1 && pursuitDatum->GetChecked()!=2;
            unsigned int type=pursuitDatum->GetType()==static_cast<PursuitResultsDatum::PursuitResultsDatumType>(4)?0x5392E4FDu:0x033FA23Au;
            char outputStr[32];
            FEDatabase->SetMilestoneDescriptionString(outputStr,type,pursuitDatum->GetNumber(),pursuitDatum->GetGoal(),unchecked);
            FEPrintf(mItemNumber,"%s",outputStr);
            FEngSetScript(mItemNumber,0x001744B3u,true);
            if(pursuitDatum->GetChecked()==2) FEngSetScript(pcWrapperGroup,0x00163C76u,true);
            switch(pursuitDatum->GetChecked())
            {
            case 1:FEngSetScript(mItemChecked,0x001CA7C0u,true);break;
            case 2:FEngSetScript(mItemChecked,0x00163C76u,true);break;
            default:FEngSetScript(pcEmptyMark,0x001CA7C0u,true);break;
            }
        }
        return;
    case PursuitResultsDatum::PursuitResultsDatumType_Check:
        FEngSetScript(mItemNumber,0x0016A259u,true);
        switch(pursuitDatum->GetChecked())
        {
        case 1:FEngSetScript(mItemChecked,0x001CA7C0u,true);break;
        case 2:FEngSetScript(mItemChecked,0x00163C76u,true);break;
        default:FEngSetScript(pcEmptyMark,0x001CA7C0u,true);break;
        }
        return;
    default:return;
    }
}

PostRacePursuitScreen::PostRacePursuitScreen(ScreenConstructorData* sd)
    : ArrayScrollerMenu(sd,1,9,false),mPostPursuitScreenMode(POSTPURSUITSCREENMODE_PURSUIT),pcCycleButtonHash(0xC6BE1C1Fu)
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
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0xFB415E78u);
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
            FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,0x7448870Bu);
        else
        {
            FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,0x74413352u);
            if(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace()
                && !FEDatabase->IsFinalEpicChase())
                FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,0x9145A5F2u);
        }
        SetupInfractions();
        break;
    case POSTPURSUITSCREENMODE_MILESTONES:
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0x578B767Bu);
        if(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace()
            && !FEDatabase->IsFinalEpicChase())
            FEngSetLanguageHash(GetPackageName(),0x2D691760u,0x334FA7FBu);
        FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,0x7448870Bu);
        SetupMilestones();
        break;
    default:
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0xFEA872D4u);
        FEngSetLanguageHash(GetPackageName(),pcCycleButtonHash,0xAEAEB62Fu);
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
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Time,0x4D64888Du,mPursuitData.mPursuitLength,0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,0xA999F6E2u,static_cast<float>(mPursuitData.mNumCopsDamaged),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,0x23F6E732u,static_cast<float>(mPursuitData.mNumCopsDestroyed),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,0x0291C816u,static_cast<float>(mPursuitData.mNumSpikeStripsDodged),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,0x29DABA15u,static_cast<float>(mPursuitData.mNumRoadblocksDodged),0.0f,0));
    AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,0xD9BB7D2Du,static_cast<float>(mPursuitData.mCostToStateAchieved),0.0f,0));
    AddDatum(::new ("PursuitResultsDatum", 0) PursuitResultsDatum(PursuitResultsDatum::PursuitResultsDatumType_Number,0xB7DFFF96u,static_cast<float>(GInfractionManager::Get().GetNumInfractions()),0.0f,0));
}
#pragma inline_depth()
#pragma auto_inline(on)

void PostRacePursuitScreen::SetupInfractions()
{
    const GInfractionManager::InfractionType infractions[]={GInfractionManager::kInfraction_Racing,GInfractionManager::kInfraction_Speeding,GInfractionManager::kInfraction_Reckless,GInfractionManager::kInfraction_Assault,GInfractionManager::kInfraction_HitAndRun,GInfractionManager::kInfraction_Damage,GInfractionManager::kInfraction_Resist,GInfractionManager::kInfraction_OffRoad};
    const unsigned int names[]={0x4B0FF103u,0x8EC1A6ECu,0x370F331Du,0x8462A784u,0xDFF254BAu,0x7DBD5B34u,0x2B1DE2A9u,0xB0EF5C12u};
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
        PursuitResultsDatum::PursuitResultsDatumType resultType=(type==0x033FA23Au || type==0x5392E4FDu)?PursuitResultsDatum::PursuitResultsDatumType_Milestone_Time:PursuitResultsDatum::PursuitResultsDatumType_Milestone_Number;
        float currVal=GManager::Get().GetBestValue(raceParams->GetChallengeType());
        float goalVal=raceParams->GetChallengeGoal();
        if(raceParams->GetChallengeType()==0x5392E4FDu) resultType=static_cast<PursuitResultsDatum::PursuitResultsDatumType>(4);
        int checked=currVal>=goalVal?1:0;
        AddDatum(::new (__FILE__,__LINE__) PursuitResultsDatum(resultType,FEDatabase->GetChallengeHeaderHash(raceParams->GetLocalizationTag()),currVal,goalVal,checked));
        return;
    }
    unsigned int currBin=FEDatabase->GetCareerSettings()->CurrentBin;
    for(GMilestone* currMilestone=GManager::Get().GetFirstMilestone(false,currBin);currMilestone;currMilestone=GManager::Get().GetNextMilestone(currMilestone,false,currBin))
    {
        unsigned int type=currMilestone->GetTypeKey();
        PursuitResultsDatum::PursuitResultsDatumType resultType=(type==0x033FA23Au || type==0x5392E4FDu)?PursuitResultsDatum::PursuitResultsDatumType_Milestone_Time:PursuitResultsDatum::PursuitResultsDatumType_Milestone_Number;
        if(type==0x5392E4FDu) resultType=static_cast<PursuitResultsDatum::PursuitResultsDatumType>(4);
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
    case 0xC519BFC3u:
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
            mPostPursuitScreenMode=mPostPursuitScreenMode==POSTPURSUITSCREENMODE_INFRACTIONS?POSTPURSUITSCREENMODE_PURSUIT:POSTPURSUITSCREENMODE_INFRACTIONS;
        else if(mPostPursuitScreenMode==POSTPURSUITSCREENMODE_INFRACTIONS)
            mPostPursuitScreenMode=POSTPURSUITSCREENMODE_MILESTONES;
        else mPostPursuitScreenMode=mPostPursuitScreenMode==POSTPURSUITSCREENMODE_MILESTONES?POSTPURSUITSCREENMODE_PURSUIT:POSTPURSUITSCREENMODE_INFRACTIONS;
        Initialize();
        break;
    case 0x406415E3u:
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
                MemcardEnter(0,0,0x100B1u,0,0,0,0);
            else new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        }
        else new EUnPause;
        break;
    }
}

// PC-only authored statistic types, provisionally named in R25.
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
        FEngSetLanguageHash(Position,0x0FC1BF40u);
        FEngSetLanguageHash(GetDataObject(),0x0FC1BF40u);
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
        FEngSetLanguageHash(Position,0x5D82DBA2u);
        FEngSetLanguageHash(GetDataObject(),0x5D82DBA2u);
    }
    else if(Elapsed.GetSeconds()==0.0f)
    {
        FEngSetLanguageHash(Position,0x0FC1BF40u);
        FEngSetLanguageHash(GetDataObject(),0x0FC1BF40u);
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
    FEngSetVisible(FEngFindObject(GetPackageName(),0x586AB4A6u));
    FEngSetVisible(FEngFindObject(GetPackageName(),0x44AC8987u));
    FEngSetVisible(FEngFindObject(GetPackageName(),0x30EE5E68u));
    if((static_cast<int>(mRaceType)>=0 && static_cast<int>(mRaceType)<=3) || static_cast<int>(mRaceType)==5)
    {
        FEngSetLanguageHash(GetPackageName(),0x586AB4A6u,0x96B05F47u);
        FEngSetLanguageHash(GetPackageName(),0x44AC8987u,0xCE678AD3u);
        FEngSetLanguageHash(GetPackageName(),0x30EE5E68u,static_cast<int>(mRaceType)==5?0x7540FB04u:0xB67DA102u);
    }
    FEngSetLanguageHash(GetPackageName(),0x2D691760u,0xFF115FFFu);
    FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0xD0B8AA33u);
    unsigned int speed_units=FEDatabase->GetGameplaySettings()->SpeedoUnits==1?0x8569A25Fu:0x8569AB44u;
    if(static_cast<int>(mRaceType)<0 || static_cast<int>(mRaceType)>5) return;
    for(int rank=1;rank<=mNumberOfRacers;++rank)
    {
        int i=0;
        GRacerInfo* info=&GRaceStatus::Get().GetRacerInfo(0);
        while(info->GetRanking()!=rank)
        {
            info=&GRaceStatus::Get().GetRacerInfo(i);
            ++i;
        }
        if(static_cast<int>(mRaceType)==5)
        {
            float speed=info->GetPointTotal();
            if(FEDatabase->GetGameplaySettings()->SpeedoUnits==0) speed=speed*0.27777999639511108398f*static_cast<const volatile float&>(static_cast<const volatile float&>(milesPerHourPerMeterPerSecond));
            void* allocation=::operator new(sizeof(GenericResult),__FILE__,__LINE__);
            GenericResult* stat=0;
            if(allocation)
            {
                FEString* data=RaceResults.GetCurrentString("COLUMN3_DATA");
                FEString* position=RaceResults.GetCurrentString("COLUMN2_DATA");
                FEString* name=RaceResults.GetCurrentString("COLUMN1_DATA");
                stat=::new (allocation) GenericResult(name,data,position,speed_units,speed,"%$0.0f",info);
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
                stat=::new (allocation) RaceResultStat(name,data,position,info);
            }
            RaceResults.AddStat(stat);
        }
    }
}

#pragma inline_depth(1)
void PostRaceResultsScreen::SetupLapStats(int racerIndex,GRacerInfo* racer_info)
{
    FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0x8159A0B2u);
    switch(static_cast<int>(mRaceType))
    {
    case 0:case 2:
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0x34BA50FFu);
        FEngSetVisible(FEngFindObject(GetPackageName(),0x586AB4A6u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x44AC8987u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x30EE5E68u));
        FEngSetLanguageHash(GetPackageName(),0x586AB4A6u,0xE8B7D527u);
        FEngSetLanguageHash(GetPackageName(),0x44AC8987u,0x96B05F47u);
        FEngSetLanguageHash(GetPackageName(),0x30EE5E68u,0xB67DA102u);
        break;
    case 1:case 3:
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0x9C8D7FE8u);
        FEngSetVisible(FEngFindObject(GetPackageName(),0x586AB4A6u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x44AC8987u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x30EE5E68u));
        FEngSetLanguageHash(GetPackageName(),0x586AB4A6u,0x0000BF9Cu);
        FEngSetLanguageHash(GetPackageName(),0x44AC8987u,0x96B05F47u);
        FEngSetLanguageHash(GetPackageName(),0x30EE5E68u,0xB67DA102u);
        break;
    case 5:
        if(GRaceStatus::Exists()) GRaceStatus::Get().SortCheckPointRankings();
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0xECD0E6A6u);
        FEngSetVisible(FEngFindObject(GetPackageName(),0x586AB4A6u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x44AC8987u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x30EE5E68u));
        FEngSetLanguageHash(GetPackageName(),0x586AB4A6u,0xEE1EDC76u);
        FEngSetLanguageHash(GetPackageName(),0x44AC8987u,0x96B05F47u);
        FEngSetLanguageHash(GetPackageName(),0x30EE5E68u,0x7540FB04u);
        break;
    case 4:
        FEngSetLanguageHash(GetPackageName(),0x2D691760u,0xD10A8EA2u);
        FEngSetVisible(FEngFindObject(GetPackageName(),0x586AB4A6u));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x30EE5E68u));
        FEngSetLanguageHash(GetPackageName(),0x586AB4A6u,0xA15E4505u);
        FEngSetLanguageHash(GetPackageName(),0x30EE5E68u,0xB67DA102u);
        FEngSetLanguageHash(GetPackageName(),raceButtonHash_,0xD0B8AA33u);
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

// Single native BSS byte0091CA58, shared by pause permission and HUD visibility.
unsigned char pcRaceResultsBlockFlag=0;
extern unsigned int pcRaceResultsBlockState;
#include "../../../world/OnlineManager.hpp"
#include "../../../Generated/Messages/MNotifyRaceAbandoned.h"

// Original event declaration, retained independently of its pending constructor body.

void ExitOnlineMode(const char*);
extern bool photoFinishRestartSelected_;

void PostRaceResultsScreen::NotificationMessage(unsigned int msg,FEObject* pObject,unsigned int Param1,unsigned int Param2)
{
    (void)pObject;(void)Param1;(void)Param2;
    switch(msg) {
    case 0x35F8620Bu:
        if(FEDatabase->GetGameMode()&(8|64)) {
            FEngSetScript(GetPackageName(),0x812A09D4u,0x0016A259u,true);
            FEngSetScript(GetPackageName(),0x05D85A9Fu,0x5079C8F8u,true);
            FEngSetInvisible(GetPackageName(),0xB9A5851Fu);
        }
        return;
    case 0x2C0E485Au:
        ExitOnlineMode(GetPackageName());
        return;
    case 0x406415E3u:
        if(FEngIsScriptSet(GetPackageName(),0x57EFB2FBu,0x7DE71E0Fu))return;
        if(static_cast<int>(GRaceStatus::Get().GetRaceContext())==2 &&
           GRaceStatus::Get().GetRaceParameters()->GetIsBossRace() && mPlayerRacerInfo &&
           (mPlayerRacerInfo->IsFinishedRacing() || mPlayerRacerInfo->GetIsTotalled() ||
            mPlayerRacerInfo->GetIsEngineBlown() || mPlayerRacerInfo->GetIsKnockedOut() ||
            mPlayerRacerInfo->GetIsBusted()) && mPlayerRacerInfo->GetRanking()!=1) {
            DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",static_cast<eDialogTitle>(1),
                0x417B2601u,0x1A294DADu,0x30ED2368u,0xB4623F67u,0xB4623F67u,
                static_cast<eDialogFirstButtons>(1),0x9887EB98u);
            return;
        }
        
    case 0x30ED2368u:
        if(!FEngIsScriptSet(GetPackageName(),0x47FF4E7Cu,0x001335F0u))
            FEngSetScript(GetPackageName(),0x47FF4E7Cu,0x001335F0u,true);
        return;
    case 0xB4623F67u:
        cFEng::Get()->QueuePackageMessage(0xC6341FF6u,GetPackageName(),0);
        return;
    case 0x5073EF13u:
        if(mPostRaceScreenMode!=POSTRACESCREENMODE_RESULTS) {
            if(--mIndexOfCurrentRacer<0)mIndexOfCurrentRacer=mNumberOfRacers-1;
            Setup();
        }
        return;
    case 0xD9FEEC59u:
        if(mPostRaceScreenMode!=POSTRACESCREENMODE_RESULTS) {
            if(++mIndexOfCurrentRacer>=mNumberOfRacers)mIndexOfCurrentRacer=0;
            Setup();
        }
        return;
    case 0xC519BFC3u:
        if(static_cast<int>(mRaceType)==4)
            mPostRaceScreenMode=static_cast<PostRaceScreenMode>(mPostRaceScreenMode==2?1:2);
        else {
            mPostRaceScreenMode=static_cast<PostRaceScreenMode>(static_cast<int>(mPostRaceScreenMode)+1);
            if(mPostRaceScreenMode==3)mPostRaceScreenMode=POSTRACESCREENMODE_RESULTS;
        }
        Setup();
        return;
    case 0xC98356BAu:
        if(!(FEDatabase->GetGameMode()&(8|64)))return;
        {
            OnlineRacer* racer=TheOnlineManager.GetLocalRacer();
            const float countdown=racer?racer->GetEndRaceCountdown():-1.0f;
            if(racer && countdown>=0.0f) {
                char countdownStr[32];
                Timer time(countdown);
                time.PrintToString(countdownStr,0);
                FEPrintf(GetPackageName(),0x77CE0364u,countdownStr);
            } else if(!FEngIsScriptSet(GetPackageName(),0x7D913050u,0x033113ACu))
                FEngSetScript(GetPackageName(),0x7D913050u,0x033113ACu,true);
            if(!pcRaceResultsBlockFlag && pcRaceResultsBlockState==0 &&
               TheOnlineManager.GetState()==OLS_RACE_END &&
               FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN &&
               LobbyCore::Instance().IsSuspended()) {
                LobbyCore::Instance().Resume(false);
                LobbyGames::Instance().SetResultUpdateCB(&PostRaceResultsScreen::ResultUpdateCB,this);
                if(!msgHandle)
                    msgHandle=DialogInterface::ShowMessage(GetPackageName(),"",static_cast<eDialogTitle>(2),
                                                          GetLocalizedString(0x144849C1u));
            } else if(msgHandle>0) {
                DialogInterface::DismissDialog(msgHandle);msgHandle=0;
            }
            GRaceStatus::Get().CalculateRankings();
            Setup();
        }
        return;
    case 0xC519BFC4u:
        if(!(FEDatabase->GetGameMode()&(8|64)))
            DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",static_cast<eDialogTitle>(1),
                0x417B2601u,0x1A294DADu,0xE1A57D51u,0xB4623F67u,0xB4623F67u,
                static_cast<eDialogFirstButtons>(1),0x4D3399A8u);
        return;
    case 0xE1FDE1D1u:
        if(FEDatabase->GetGameMode()&(8|64)) {
            if(TheOnlineManager.GetState()!=OLS_RACE_END)return;
            FEManager::RequestUnPauseSimulation(0);
            new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        }
        // The native reload after the event constructor is significant.
        if(FEDatabase->GetGameMode()&(8|64))return;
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
                    MNotifyRaceAbandoned message;
                    message.Post(UCrc32(0x20D60DBFu));
                }
                new EUnPause();
            } else if(playerDone)new EQuitToFE(GARAGETYPE_MAIN_FE,0);
            else new EUnPause();
        }
        return;
    case 0xE1A57D51u:
        new EUnPause();
        if(cFEng::Get()->IsPackagePushed("InGamePhotoMaster.fng"))photoFinishRestartSelected_=true;
        else new ERestartRace();
        return;
    default:
        return;
    }
}
