#pragma once
#include "../../../Identifiers/MenuText.hpp"
#include "../common/FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
#include "../../../Gameplay/GRaceStatus.h"
#include "../../../Gameplay/GMilestone.h"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../misc/Timer.hpp"
char* GetLocalizedString(unsigned int string_label);
class IPursuit; class IPerpetrator;
class RaceStat : public FEStatWidget
{ public: RaceStat(FEString* title,FEString* data); ~RaceStat() ; };
class InfoStat : public RaceStat
{
public: InfoStat(FEString* title,FEString* info,unsigned int title_hash,unsigned int info_hash); ~InfoStat() ; void Draw() ;
protected: unsigned int TitleHash,InfoHash;
};
class GenericStat : public RaceStat
{
public: GenericStat(FEString* title,FEString* data,float stat_data,unsigned int title_hash,unsigned int units_hash,const char* format); ~GenericStat() ; void Draw() ;
protected: float fData; unsigned int TitleHash,UnitsHash; const char* DataFormat;
};
class TimerStat : public RaceStat
{
public: TimerStat(FEString* title,FEString* data,float seconds,unsigned int title_hash); ~TimerStat() ; void Draw() ;
protected: Timer Time; unsigned int TitleHash;
};
class ResultStat : public RaceStat
{
public: ResultStat(FEString* name_str,FEString* data,FEString* pos,GRacerInfo* racer_info); ~ResultStat() ;
protected: FEString* Position; GRacerInfo* RacerInfo;
};
class GenericResult : public ResultStat
{
public: GenericResult(FEString* name,FEString* data,FEString* pos,unsigned int units_hash,float fdata,const char* format,GRacerInfo* racer_info); ~GenericResult() ; void Draw() ;
protected: unsigned int UnitsHash; float fData; const char* Format;
};
class RaceResultStat : public ResultStat
{ public: RaceResultStat(FEString* name_str,FEString* valueText,FEString* pos,GRacerInfo* info); ~RaceResultStat() ; void Draw() ; };
class LapStat : public ResultStat
{
public: LapStat(FEString* lap,FEString* valueText,FEString* pos,int lap_num,float seconds,int pos_num); ~LapStat() ; void Draw() ;
protected: int LapNum; Timer Time; int PosNum;
};
class SpeedStat : public ResultStat
{
public: SpeedStat(FEString* lap,FEString* speedStr,FEString* pos,int lap_num,float speed,int pos_num); ~SpeedStat() ; void Draw() ;
protected: int LapNum; float Speed; int PosNum;
};
class StatsPanel
{
public:
    StatsPanel(); virtual ~StatsPanel(); void Reset(); void Draw(unsigned int numPlayers);
    void SetParentPkg(const char* package); void SetRacerName(const char* name); void AddStat(RaceStat* stat);
    void AddInfoStat(unsigned int title,unsigned int info); void AddGenericStat(float stat_data,unsigned int title_hash,unsigned int units_hash,const char* format);
    void AddTimerStat(float seconds,unsigned int title_hash); FEString* GetCurrentString(const char* name); int GetNumStats();
protected:
    bTList<FEWidget> TheStats; int iWidgetToAdd; const char *RacerName,*ParentPkg;
};
class PursuitData
{
public:
    void PopulateData(IPursuit* ipursuit,IPerpetrator* iperpetrator,int exitToSafehouse); void ClearData(); bool AddMilestone(GMilestone* milestone);
    const GMilestone* GetMilestone(int index) const; int GetNumMilestones();
    bool mPursuitIsActive; float mPursuitLength;
    int mNumCopsDamaged,mNumCopsDestroyed,mNumSpikeStripsDodged,mNumRoadblocksDodged,mCostToStateAchieved,
        mRepAchievedNormal,mRepAchievedCopDestruction,mExitToSafehouse;
private:
    static const int mMaxNumMilestones=32;
    int mNumMilestonesThisPursuit; GMilestone* mMilestonesCompleted[32];
};

__declspec(noinline) inline InfoStat::InfoStat(FEString* title, FEString* info, unsigned int title_hash, unsigned int info_hash) : RaceStat(title,info),TitleHash(title_hash),InfoHash(info_hash)
{

}

__declspec(noinline) inline GenericStat::GenericStat(FEString* title, FEString* data, float stat_data, unsigned int title_hash, unsigned int units_hash, const char* format) : RaceStat(title,data),fData(stat_data),TitleHash(title_hash),UnitsHash(units_hash),DataFormat(format)
{

}

__declspec(noinline) inline TimerStat::TimerStat(FEString* title, FEString* data, float seconds, unsigned int title_hash) : RaceStat(title,data),Time(seconds),TitleHash(title_hash)
{

}

__declspec(noinline) inline ResultStat::ResultStat(FEString* name_str, FEString* data, FEString* pos, GRacerInfo* racer_info) : RaceStat(name_str,data),Position(pos),RacerInfo(racer_info)
{

}

#pragma inline_depth(0)
inline GenericResult::GenericResult(FEString* name, FEString* data, FEString* pos, unsigned int units_hash, float fdata, const char* format, GRacerInfo* racer_info) : ResultStat(name,data,pos,racer_info),UnitsHash(units_hash),fData(fdata),Format(format)
{

}
#pragma inline_depth()

#pragma inline_depth(0)
inline RaceResultStat::RaceResultStat(FEString* name_str, FEString* time, FEString* pos, GRacerInfo* info) : ResultStat(name_str,time,pos,info)
{

}
#pragma inline_depth()

inline LapStat::LapStat(FEString* lap, FEString* time, FEString* pos, int lap_num, float seconds, int pos_num) : ResultStat(lap,time,pos,0),LapNum(lap_num),Time(seconds),PosNum(pos_num)
{

}

#pragma inline_depth(0)
inline SpeedStat::SpeedStat(FEString* lap, FEString* speedStr, FEString* pos, int lap_num, float speed, int pos_num) : ResultStat(lap,speedStr,pos,0),LapNum(lap_num),Speed(speed),PosNum(pos_num)
{

}
#pragma inline_depth()

inline RaceStat::~RaceStat()
{

}

inline ResultStat::~ResultStat()
{

}

inline InfoStat::~InfoStat()
{

}

inline GenericStat::~GenericStat()
{

}

inline TimerStat::~TimerStat()
{

}

inline GenericResult::~GenericResult()
{

}

inline RaceResultStat::~RaceResultStat()
{

}

inline LapStat::~LapStat()
{

}

inline SpeedStat::~SpeedStat()
{

}

inline StatsPanel::~StatsPanel()
{

}

inline void InfoStat::Draw()
{
    FEngSetLanguageHash(GetTitleObject(),TitleHash); FEngSetLanguageHash(GetDataObject(),InfoHash);
}

inline void GenericStat::Draw()
{
    FEngSetLanguageHash(GetTitleObject(),TitleHash);
    char sztemp[32]; bSNPrintf(sztemp,32,DataFormat,fData);
    if (UnitsHash) FEPrintf(GetDataObject(),"%s %s",sztemp,GetLocalizedString(UnitsHash));
    else FEPrintf(GetDataObject(),"%s",sztemp);
}

inline void TimerStat::Draw()
{
    char sztemp[32]; FEngSetLanguageHash(GetTitleObject(),TitleHash);
    Time.PrintToString(sztemp,0); FEPrintf(GetDataObject(),"%s",sztemp);
}

inline void GenericResult::Draw()
{
    FEPrintf(GetTitleObject(),"%s",RacerInfo->GetName());
    if (!RacerInfo->IsFinishedRacing() && !GRaceStatus::IsSpeedTrapRace()) FEngSetLanguageHash(GetDataObject(),FE_TEXT_STAT_UNAVAILABLE);
    else
    {
        char sztemp[32]; bSNPrintf(sztemp,32,Format,fData);
        if (UnitsHash) FEPrintf(GetDataObject(),"%s %s",sztemp,GetLocalizedString(UnitsHash));
        else FEPrintf(GetDataObject(),"%s",sztemp);
    }
    FEPrintf(Position,"%d",RacerInfo->GetRanking());
}

inline void RaceResultStat::Draw()
{
    FEPrintf(GetTitleObject(),"%s",RacerInfo->GetName());
    if (RacerInfo->GetIsEngineBlown()) FEngSetLanguageHash(GetDataObject(),FE_TEXT_PKG_POST_RACE_BLOWN_ENGINE);
    else if (RacerInfo->GetIsTotalled()) FEngSetLanguageHash(GetDataObject(),FE_TEXT_PKG_POST_RACE_TOTALED);
    else if (RacerInfo->GetIsKnockedOut()) FEngSetLanguageHash(GetDataObject(),FE_TEXT_KO);
    else if (!RacerInfo->IsFinishedRacing()) FEngSetLanguageHash(GetDataObject(),FE_TEXT_STAT_UNAVAILABLE);
    else { char sztemp[32]; Timer t(RacerInfo->GetRaceTime()); t.PrintToString(sztemp,0); FEPrintf(GetDataObject(),"%s",sztemp); }
    FEPrintf(Position,"%d",RacerInfo->GetRanking());
}

inline void LapStat::Draw()
{
    FEPrintf(GetTitleObject(),"%d",LapNum);
    if (static_cast<float>(PosNum)==-1.0f)
    { FEngSetLanguageHash(Position,FE_TEXT_KO); FEngSetLanguageHash(GetDataObject(),FE_TEXT_KO); }
    else if (Time.GetSeconds()==0.0f)
    { FEngSetLanguageHash(Position,FE_TEXT_STAT_UNAVAILABLE); FEngSetLanguageHash(GetDataObject(),FE_TEXT_STAT_UNAVAILABLE); }
    else { FEPrintf(Position,"%d",PosNum); char sztemp[32]; Time.PrintToString(sztemp,0); FEPrintf(GetDataObject(),"%s",sztemp); }
}

inline void SpeedStat::Draw()
{
    FEPrintf(GetTitleObject(),"%d",LapNum);
    if (Speed==0.0f)
    { FEngSetLanguageHash(Position,FE_TEXT_STAT_UNAVAILABLE); FEngSetLanguageHash(GetDataObject(),FE_TEXT_STAT_UNAVAILABLE); }
    else
    {
        float speed=Speed*(FEDatabase->GetGameplaySettings()->SpeedoUnits==1?3.6f:2.236989974975586f);
        FEPrintf(Position,"%d",PosNum); FEPrintf(GetDataObject(),"%0.0f",speed);
    }
}

inline FEString* StatsPanel::GetCurrentString(const char* name)
{
    return FEngFindString(ParentPkg,FEngHashString("%s%d",name,iWidgetToAdd));
}

#include "../common/feArrayScrollerMenu.hpp"
#include "../../../online/LobbyGames.hpp"
enum PostRaceScreenMode { POSTRACESCREENMODE_RESULTS=0,POSTRACESCREENMODE_STATS=1,POSTRACESCREENMODE_LAPSTATS=2,POSTRACESCREENMODE_NUMMODES=3 };
enum PostPursuitScreenMode { POSTPURSUITSCREENMODE_PURSUIT=0,POSTPURSUITSCREENMODE_INFRACTIONS=1,POSTPURSUITSCREENMODE_MILESTONES=2 };
class PostRaceResultsScreen : public MenuScreen
{
public:
    PostRaceResultsScreen(ScreenConstructorData* sd);~PostRaceResultsScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    void Setup();void SetupResults();
    void SetupStat_NosUsed();void SetupStat_TopSpeed();void SetupStat_AverageSpeed();
    void SetupStat_TimeBehind();void SetupStat_LapVariance();void SetupStat_StageVariance();
    void SetupStat_TrafficCollisions();void SetupStat_ZeroToSixty();void SetupStat_QuarterMile();
    void SetupStat_PerfectShifts();void SetupStat_AccumulatedSpeed();void SetupStat_SpeedVariance();void SetupStat_SpeedBehind();
    void SetupRacerStats(int index,GRacerInfo* racer_info);void SetupLapStats(int racerIndex,GRacerInfo* racer_info);
    static void ResultUpdateCB(const LobbyGamesN::_GameResultUpdateT* results,void* context);
    void UploadSavedRaceResults();static void SendRaceResultsCB(LobbyApiMsgT* msg,void* context);
    StatsPanel RacerStats[16],RaceResults;
    int msgHandle;
    bool resultUpdatePending_;
    int mNumberOfRacers,mIndexOfWinner,mIndexOfCurrentRacer,mNumberOfLaps,mNumberOfStats;
    GRace::Type mRaceType;PostRaceScreenMode mPostRaceScreenMode;GRacerInfo* mPlayerRacerInfo;
    int mMaxSlotsLeftSide;
    unsigned int raceButtonHash_;
    int m_lastErrorKind,m_lastErrorCode;bool m_raceResultsUploaded;
};
class PostRacePursuitScreen : public ArrayScrollerMenu
{
public:
    PostRacePursuitScreen(ScreenConstructorData* sd);~PostRacePursuitScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
    static PursuitData& GetPursuitData();
private:
    void Initialize();void SetupInfractions();void SetupMilestones();void SetupPursuit();
    PostPursuitScreenMode mPostPursuitScreenMode;
    unsigned int pcCycleButtonHash;
    static PursuitData mPursuitData;
};

class PostRaceMilestonesScreen : public MenuScreen
{
public:
    PostRaceMilestonesScreen(ScreenConstructorData* sd);~PostRaceMilestonesScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    bool StartMilestoneAnimations();bool StartChallengeAnimations();bool StartBountyAnimations(bool copDestruction);
    void StartAnimations(bool isMilestone,int typeKey,float bountyEarned,const char* descriptionStr);void StartMilestoneDoneAnimations();bool SetMilestoneAnimationScriptHash(bool isMilestone,int type);
    FEImage* mpDataBigIcon;float mBountyEarned;bool mCopDestructionBountyShown;
    int mCurrMilestoneIndex,mCurrMilestoneScriptHash;
};
class PursuitResultsDatum : public ArrayDatum
{
public:
    enum PursuitResultsDatumType { PursuitResultsDatumType_Number=0,PursuitResultsDatumType_Time=1,PursuitResultsDatumType_Milestone_Number=2,PursuitResultsDatumType_Milestone_Time=3,PursuitResultsDatumType_Check=5 };

    PursuitResultsDatum(PursuitResultsDatumType type,unsigned int itemName,float itemNumber,float itemGoal,int itemChecked);~PursuitResultsDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    PursuitResultsDatumType GetType();unsigned int GetName();float GetNumber();float GetGoal();int GetChecked();
private:
    PursuitResultsDatumType mType;unsigned int mName;float mNumber,mGoal;int mChecked;
};

inline void StatsPanel::SetParentPkg(const char* package)
{
    ParentPkg=package;
}

inline void StatsPanel::SetRacerName(const char* name)
{
    RacerName=name;
}

inline PursuitResultsDatum::~PursuitResultsDatum()
{

}

inline PursuitResultsDatum::PursuitResultsDatumType PursuitResultsDatum::GetType()
{
    return mType;
}

inline unsigned int PursuitResultsDatum::GetName()
{
    return mName;
}

inline float PursuitResultsDatum::GetNumber()
{
    return mNumber;
}

inline float PursuitResultsDatum::GetGoal()
{
    return mGoal;
}

inline int PursuitResultsDatum::GetChecked()
{
    return mChecked;
}

inline PursuitData& PostRacePursuitScreen::GetPursuitData()
{
    return mPursuitData;
}

class PursuitResultsArraySlot : public ArraySlot
{
public:
    PursuitResultsArraySlot(FEObject* obj,FEString* itemName,FEString* itemNumber,FEImage* itemChecked,FEImage* emptyMark);
    ~PursuitResultsArraySlot() ;
    void Update(ArrayDatum* datum,bool isSelected) ;
private:
    FEObject* pcWrapperGroup;
    FEString* mItemName;
    FEString* mItemNumber;
    FEImage* mItemChecked;
    FEImage* pcEmptyMark;
};
inline PursuitResultsArraySlot::~PursuitResultsArraySlot()
{
}

class PCProgressStat : public ResultStat
{
public:
    PCProgressStat(FEString* title,FEString* data,FEString* position,int index,float seconds,int rank);
    void Draw() ;
private:
    int Index; Timer Elapsed; int Rank;
};
class PCTollboothStat : public ResultStat
{
public:
    PCTollboothStat(FEString* title,FEString* data,FEString* position,int index,float seconds,int rank);
    void Draw() ;
private:
    int Index; Timer Elapsed; int Rank;
};
