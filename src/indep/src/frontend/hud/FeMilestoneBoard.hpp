#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
#include "../../misc/Timer.hpp"
struct MilestoneBoard_Milestone {
    unsigned int mMilestoneIconHash, mType;
    float mGoal, mCurrVal; int mHeaderHash; bool mComplete;
    MilestoneBoard_Milestone();
};
// Original named members; PC layout and operations govern platform differences.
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
    bool GetIsMilestoneComplete(int) const;
public:
    MilestoneBoard(UTL::COM::Object*, const char*, int);
    virtual ~MilestoneBoard();
    void Update(IPlayer*) ;
    void SetInPursuit(bool) ; void SetChallengeSeries(bool) ;
    void SetNumberOfMilestones(int) ;
    void SetMilestoneIconHash(int,int) ; void SetMilestoneType(int,unsigned int) ;
    void SetMilestoneGoal(int,float) ; void SetMilestoneComplete(int,bool) ;
    void SetMilestoneCurrValue(int,float) ; void SetMilestoneHeaderHash(int,int) ;
};

// PC 0059F650 | PS2 SetInPursuit__14MilestoneBoardb
inline void MilestoneBoard::SetInPursuit(bool value)
{ mInPursuit=value; }

// PC 0059F660 | PS2 SetChallengeSeries__14MilestoneBoardb
inline void MilestoneBoard::SetChallengeSeries(bool value)
{ mChallengeSeries=value; }

// PC 0059F670 | PS2 SetNumberOfMilestones__14MilestoneBoardi
inline void MilestoneBoard::SetNumberOfMilestones(int value)
{ mNumMilestones=value; }

// PC 0059F680 | PS2 SetMilestoneIconHash__14MilestoneBoardii
inline void MilestoneBoard::SetMilestoneIconHash(int index, int value)
{ mMilestones[index].mMilestoneIconHash=value; }

// PC 0059F6A0 | PS2 SetMilestoneType__14MilestoneBoardiUi
inline void MilestoneBoard::SetMilestoneType(int index, unsigned int value)
{ mMilestones[index].mType=value; }

// PC 0059F6C0 | PS2 SetMilestoneGoal__14MilestoneBoardif
inline void MilestoneBoard::SetMilestoneGoal(int index, float value)
{ mMilestones[index].mGoal=value; }

// PC 0059F6E0 | PS2 SetMilestoneHeaderHash__14MilestoneBoardii
inline void MilestoneBoard::SetMilestoneHeaderHash(int index, int value)
{ mMilestones[index].mHeaderHash=value; }

// PC 0059F730 | PS2 _$_14MilestoneBoard
inline MilestoneBoard::~MilestoneBoard()
{}


inline MilestoneBoard_Milestone::MilestoneBoard_Milestone()
    : mMilestoneIconHash(0),mType(0),mGoal(0.0f),mCurrVal(0.0f),mHeaderHash(0),mComplete(false) {}
