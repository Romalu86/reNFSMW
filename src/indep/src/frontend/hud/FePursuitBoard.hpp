#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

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
    PursuitBoard(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~PursuitBoard();
    void Update(IPlayer* player) ;
    void SetInPursuit(bool inPursuit) ; void SetIsHiding(bool isHiding) ;
    void SetTimeUntilHidden(float timeUntilHidden) ; void SetTimeUntilBusted(float seconds,bool busted) ;
    void SetTimeUntilBackup(float timeUntilBackup) ; void SetIsInView(bool isInView) ;
    void SetPursuitDuration(float duration) ; void SetCooldownTimeRemaining(float cooldownTimeRemaining) ;
    void SetCooldownTimeRequired(float cooldownTimeRequired) ; void SetNumCopsInPursuit(int numCops) ;
    void SetNumCopsDestroyed(int numCops,UCrc32 vehicle,int bounty,int multiplier) ; void SetNumCopsDamaged(int numCops) ;
    void SetTotalNumCopsInvolved(int numCops) ; void SetHeliInvolvedInPursuit(bool heliInvolved) ;
    void SetPursuitRep(int rep) ;
};

inline PursuitBoard::~PursuitBoard()
{}
