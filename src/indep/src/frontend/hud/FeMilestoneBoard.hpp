#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
#include "../../misc/Timer.hpp"
struct MilestoneBoard_Milestone {
    unsigned int mMilestoneIconHash, mType;
    float mGoal, mCurrVal; int mHeaderHash; bool mComplete;
    MilestoneBoard_Milestone();
};

class MilestoneBoard : public HudElement, public IMilestoneBoard {
    static const int mMaxNumMilestones;
    bool mInPursuit, mChallengeSeries;
    int mPlayerBinNumber, mNumMilestones, mMilestoneSetVisible;
    Timer mScrollTimer;
    MilestoneBoard_Milestone mMilestones[4];
    FEObject* mpDataMilestoneInfoGroup;
    FEObject* mpDataMilestoneIconGroup;
    FEString* mpDataMilestonesTotal;
    FEObject* mpDataIcons[4]; FEObject* mpDataIconBackings[4];
    FEObject* mpDataDetailsBacking; FEObject* mpDataDetailsGroup;
    FEString* mpDataMilestoneGoal;
    int GetNumIncompleteMilestones() const; int GetNumCompleteMilestones() const;
    int GetNextVisibleMilestone() const; int GetFirstIncompleteMilestone() const;
    bool GetIsMilestoneComplete(int index) const;
public:
    MilestoneBoard(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~MilestoneBoard();
    void Update(IPlayer* player) ;
    void SetInPursuit(bool inPursuit) ; void SetChallengeSeries(bool cs) ;
    void SetNumberOfMilestones(int numMilestones) ;
    void SetMilestoneIconHash(int milestoneNum,int hash) ; void SetMilestoneType(int milestoneNum,unsigned int type) ;
    void SetMilestoneGoal(int milestoneNum,float goal) ; void SetMilestoneComplete(int milestoneNum,bool complete) ;
    void SetMilestoneCurrValue(int milestoneNum,float currVal) ; void SetMilestoneHeaderHash(int milestoneNum,int hash) ;
};

inline void MilestoneBoard::SetInPursuit(bool inPursuit)
{ mInPursuit=inPursuit; }

inline void MilestoneBoard::SetChallengeSeries(bool value)
{ mChallengeSeries=value; }

inline void MilestoneBoard::SetNumberOfMilestones(int numMilestones)
{ mNumMilestones=numMilestones; }

inline void MilestoneBoard::SetMilestoneIconHash(int milestoneNum, int hash)
{ mMilestones[milestoneNum].mMilestoneIconHash=hash; }

inline void MilestoneBoard::SetMilestoneType(int milestoneNum, unsigned int type)
{ mMilestones[milestoneNum].mType=type; }

inline void MilestoneBoard::SetMilestoneGoal(int milestoneNum, float goal)
{ mMilestones[milestoneNum].mGoal=goal; }

inline void MilestoneBoard::SetMilestoneHeaderHash(int milestoneNum, int hash)
{ mMilestones[milestoneNum].mHeaderHash=hash; }

inline MilestoneBoard::~MilestoneBoard()
{}

inline MilestoneBoard_Milestone::MilestoneBoard_Milestone()
    : mMilestoneIconHash(0),mType(0),mGoal(0.0f),mCurrVal(0.0f),mHeaderHash(0),mComplete(false) {}
