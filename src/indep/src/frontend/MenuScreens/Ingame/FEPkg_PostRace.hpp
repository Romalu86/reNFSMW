#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
#include "../../../Gameplay/GRaceStatus.h"
#include "../../../Gameplay/GMilestone.h"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../misc/Timer.hpp"
char* GetLocalizedString(unsigned int);
class IPursuit; class IPerpetrator;
class RaceStat : public FEStatWidget
{ public: RaceStat(FEString*,FEString*); ~RaceStat() ; };
class InfoStat : public RaceStat
{
public: InfoStat(FEString*,FEString*,unsigned int,unsigned int); ~InfoStat() ; void Draw() ;
protected: unsigned int TitleHash,InfoHash;
};
class GenericStat : public RaceStat
{
public: GenericStat(FEString*,FEString*,float,unsigned int,unsigned int,const char*); ~GenericStat() ; void Draw() ;
protected: float fData; unsigned int TitleHash,UnitsHash; const char* DataFormat;
};
class TimerStat : public RaceStat
{
public: TimerStat(FEString*,FEString*,float,unsigned int); ~TimerStat() ; void Draw() ;
protected: Timer Time; unsigned int TitleHash;
};
class ResultStat : public RaceStat
{
public: ResultStat(FEString*,FEString*,FEString*,GRacerInfo*); ~ResultStat() ;
protected: FEString* Position; GRacerInfo* RacerInfo;
};
class GenericResult : public ResultStat
{
public: GenericResult(FEString*,FEString*,FEString*,unsigned int,float,const char*,GRacerInfo*); ~GenericResult() ; void Draw() ;
protected: unsigned int UnitsHash; float fData; const char* Format;
};
class RaceResultStat : public ResultStat
{ public: RaceResultStat(FEString*,FEString*,FEString*,GRacerInfo*); ~RaceResultStat() ; void Draw() ; };
class LapStat : public ResultStat
{
public: LapStat(FEString*,FEString*,FEString*,int,float,int); ~LapStat() ; void Draw() ;
protected: int LapNum; Timer Time; int PosNum;
};
class SpeedStat : public ResultStat
{
public: SpeedStat(FEString*,FEString*,FEString*,int,float,int); ~SpeedStat() ; void Draw() ;
protected: int LapNum; float Speed; int PosNum;
};
class StatsPanel
{
public:
    StatsPanel(); virtual ~StatsPanel(); void Reset(); void Draw(unsigned int);
    void SetParentPkg(const char*); void SetRacerName(const char*); void AddStat(RaceStat*);
    void AddInfoStat(unsigned int,unsigned int); void AddGenericStat(float,unsigned int,unsigned int,const char*);
    void AddTimerStat(float,unsigned int); FEString* GetCurrentString(const char*); int GetNumStats();
protected:
    bTList<FEWidget> TheStats; int iWidgetToAdd; const char *RacerName,*ParentPkg;
};
class PursuitData
{
public:
    void PopulateData(IPursuit*,IPerpetrator*,int); void ClearData(); bool AddMilestone(GMilestone*);
    const GMilestone* GetMilestone(int) const; int GetNumMilestones();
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
    if (!RacerInfo->IsFinishedRacing() && !GRaceStatus::IsSpeedTrapRace()) FEngSetLanguageHash(GetDataObject(),0x0FC1BF40u);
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
    if (RacerInfo->GetIsEngineBlown()) FEngSetLanguageHash(GetDataObject(),0x01E66364u);
    else if (RacerInfo->GetIsTotalled()) FEngSetLanguageHash(GetDataObject(),0xB7B75185u);
    else if (RacerInfo->GetIsKnockedOut()) FEngSetLanguageHash(GetDataObject(),0x5D82DBA2u);
    else if (!RacerInfo->IsFinishedRacing()) FEngSetLanguageHash(GetDataObject(),0x0FC1BF40u);
    else { char sztemp[32]; Timer t(RacerInfo->GetRaceTime()); t.PrintToString(sztemp,0); FEPrintf(GetDataObject(),"%s",sztemp); }
    FEPrintf(Position,"%d",RacerInfo->GetRanking());
}

inline void LapStat::Draw()
{
    FEPrintf(GetTitleObject(),"%d",LapNum);
    if (static_cast<float>(PosNum)==-1.0f)
    { FEngSetLanguageHash(Position,0x5D82DBA2u); FEngSetLanguageHash(GetDataObject(),0x5D82DBA2u); }
    else if (Time.GetSeconds()==0.0f)
    { FEngSetLanguageHash(Position,0x0FC1BF40u); FEngSetLanguageHash(GetDataObject(),0x0FC1BF40u); }
    else { FEPrintf(Position,"%d",PosNum); char sztemp[32]; Time.PrintToString(sztemp,0); FEPrintf(GetDataObject(),"%s",sztemp); }
}

inline void SpeedStat::Draw()
{
    FEPrintf(GetTitleObject(),"%d",LapNum);
    if (Speed==0.0f)
    { FEngSetLanguageHash(Position,0x0FC1BF40u); FEngSetLanguageHash(GetDataObject(),0x0FC1BF40u); }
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
    PostRaceResultsScreen(ScreenConstructorData*);~PostRaceResultsScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void Setup();void SetupResults();
    void SetupStat_NosUsed();void SetupStat_TopSpeed();void SetupStat_AverageSpeed();
    void SetupStat_TimeBehind();void SetupStat_LapVariance();void SetupStat_StageVariance();
    void SetupStat_TrafficCollisions();void SetupStat_ZeroToSixty();void SetupStat_QuarterMile();
    void SetupStat_PerfectShifts();void SetupStat_AccumulatedSpeed();void SetupStat_SpeedVariance();void SetupStat_SpeedBehind();
    void SetupRacerStats(int,GRacerInfo*);void SetupLapStats(int,GRacerInfo*);
    static void ResultUpdateCB(const LobbyGamesN::_GameResultUpdateT*,void*);
    void UploadSavedRaceResults();static void SendRaceResultsCB(LobbyApiMsgT*,void*);
    StatsPanel RacerStats[16],RaceResults;
    int msgHandle;
    bool resultUpdatePending_; // R21 temporary original spelling; native byte+0x1C8.
    int mNumberOfRacers,mIndexOfWinner,mIndexOfCurrentRacer,mNumberOfLaps,mNumberOfStats;
    GRace::Type mRaceType;PostRaceScreenMode mPostRaceScreenMode;GRacerInfo* mPlayerRacerInfo;
    int mMaxSlotsLeftSide;
    unsigned int raceButtonHash_; // R21 temporary original spelling; native+0x1F0.
    int m_lastErrorKind,m_lastErrorCode;bool m_raceResultsUploaded;
};
class PostRacePursuitScreen : public ArrayScrollerMenu
{
public:
    PostRacePursuitScreen(ScreenConstructorData*);~PostRacePursuitScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static PursuitData& GetPursuitData();
private:
    void Initialize();void SetupInfractions();void SetupMilestones();void SetupPursuit();
    PostPursuitScreenMode mPostPursuitScreenMode;
    unsigned int pcCycleButtonHash; // Native PC+E4, observed hash storage.
    static PursuitData mPursuitData;
};
// Native PC size232: MenuScreen44 + ArrayScroller180 + mode/hash8.
class PostRaceMilestonesScreen : public MenuScreen
{
public:
    PostRaceMilestonesScreen(ScreenConstructorData*);~PostRaceMilestonesScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    bool StartMilestoneAnimations();bool StartChallengeAnimations();bool StartBountyAnimations(bool);
    void StartAnimations(bool,int,float,const char*);void StartMilestoneDoneAnimations();bool SetMilestoneAnimationScriptHash(bool,int);
    FEImage* mpDataBigIcon;float mBountyEarned;bool mCopDestructionBountyShown;
    int mCurrMilestoneIndex,mCurrMilestoneScriptHash;
};
class PursuitResultsDatum : public ArrayDatum
{
public:
    enum PursuitResultsDatumType { PursuitResultsDatumType_Number=0,PursuitResultsDatumType_Time=1,PursuitResultsDatumType_Milestone_Number=2,PursuitResultsDatumType_Milestone_Time=3,PursuitResultsDatumType_Check=5 };
    // Native PC check storage and parameter are 32-bit tri-state 0/1/2, not the PS2 bool.
    PursuitResultsDatum(PursuitResultsDatumType,unsigned int,float,float,int);~PursuitResultsDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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

// PC returns the stored tri-state DWORD. PS2 GetChecked returns bool.
inline int PursuitResultsDatum::GetChecked()
{
    return mChecked;
}

inline PursuitData& PostRacePursuitScreen::GetPursuitData()
{
    return mPursuitData;
}

// Original class name and three original members. PC adds the wrapper pointer
// and empty-marker pointer, independently written/read by constructor/Update.
class PursuitResultsArraySlot : public ArraySlot
{
public:
    PursuitResultsArraySlot(FEObject*,FEString*,FEString*,FEImage*,FEImage*);
    ~PursuitResultsArraySlot() ;
    void Update(ArrayDatum*,bool) ;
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
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(PursuitResultsDatum)==44,"PC pursuit datum full geometry");
static_assert(sizeof(PursuitResultsArraySlot)==40,"PC pursuit slot full geometry");
static_assert(sizeof(PostRacePursuitScreen)==232,"PC pursuit screen full geometry");
#endif

// R25 provisional PC-only ResultStat derivatives; full native size96.
class PCProgressStat : public ResultStat
{
public:
    PCProgressStat(FEString*,FEString*,FEString*,int,float,int);
    void Draw() ;
private:
    int Index; Timer Elapsed; int Rank;
};
class PCTollboothStat : public ResultStat
{
public:
    PCTollboothStat(FEString*,FEString*,FEString*,int,float,int);
    void Draw() ;
private:
    int Index; Timer Elapsed; int Rank;
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(PCProgressStat)==96,"Native progress-stat allocation96");
static_assert(sizeof(PCTollboothStat)==96,"Native tollbooth-stat allocation96");
static_assert(sizeof(GenericResult)==96,"Native GenericResult allocation96");
static_assert(sizeof(RaceResultStat)==84,"Native RaceResultStat allocation84");
#endif
