#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class PursuitBoard : public HudElement, public IPursuitBoard {
    bool mInPursuit, mIsHiding;
    float mTimeUntilHidden, mTimeUntilBusted, mTimeUntilBackup;
    bool mIsInView;
    float mPursuitDuration, mCooldownTimeRemaining, mCooldownTimeRequired;
    int mNumCopsFullyEngaged, mNumCopsDestroyed, mNumCopsDamaged, mTotalNumCopsInvolved;
    bool mHeliInvolved;
    int mPursuitRep;
    FEGroup* mpDataPursuitBoardGroup; FEGroup* mpDataPursuitMeterGroup;
    FEGroup* mpDataPursuitIconsGroup; FEGroup* mpDataPursuitSummaryGroup;
    FEGroup* mpDataPursuitCooldownMeterGroup; FEGroup* mpDataBackupTimerTextGroup;
    FEString* mpDataPursuitTimer; FEString* mpDataBackupTimer;
    FEString* mpDataPursuitCopsNumbers; FEString* mpDataCopsTakenOut;
    FEString* mpDataCopsDamaged; FEString* mpDataPursuitSummaryTotal;
    FEObject* mpDataBustedBar0; FEObject* mpDataBustedBar1; FEObject* mpDataBustedBar2;
    FEObject* mpDataBustedBar3; FEObject* mpDataBustedBar4; FEObject* mpDataCooldownBar;
    FEObject* mpDataBackupBacking; FEObject* mpDataHidingBacking;
    float mBustedBarOriginalWidth0, mBustedBarOriginalWidth1, mBustedBarOriginalWidth2;
    float mBustedBarOriginalWidth3, mBustedBarOriginalWidth4, mCooldownBarOriginalWidth;
public:
    PursuitBoard(UTL::COM::Object*, const char*, int);
    virtual ~PursuitBoard();
    void Update(IPlayer*) ;
    void SetInPursuit(bool) ; void SetIsHiding(bool) ;
    void SetTimeUntilHidden(float) ; void SetTimeUntilBusted(float,bool) ;
    void SetTimeUntilBackup(float) ; void SetIsInView(bool) ;
    void SetPursuitDuration(float) ; void SetCooldownTimeRemaining(float) ;
    void SetCooldownTimeRequired(float) ; void SetNumCopsInPursuit(int) ;
    void SetNumCopsDestroyed(int,UCrc32,int,int) ; void SetNumCopsDamaged(int) ;
    void SetTotalNumCopsInvolved(int) ; void SetHeliInvolvedInPursuit(bool) ;
    void SetPursuitRep(int) ;
};

// PC 0059FFD0 | PS2 _$_12PursuitBoard
inline PursuitBoard::~PursuitBoard()
{}
