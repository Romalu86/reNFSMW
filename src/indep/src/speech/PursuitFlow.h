#pragma once
#include "SpeechFlow.h"
#include "../misc/Timer.hpp"
#include "../misc/Hermes.h"
class MNotifySpeechStatus; class MReqBackup; class MReqRoadBlock; class MNotifyMusicFlow; class IRoadBlock;
namespace Speech {



struct PursuitFlow : public SpeechFlow {
    enum PursuitCause {
        k911Reported = 0,
        kCopAssaulted = 1,
        kSpotted = 2,
        kReacquired = 3,
        kScripted = 4,
        kCopAssaultedScripted = 5,
        kUnknown = 6,
        kMAX_CAUSE_OF_PURSUIT = 7,
    };
    enum State {
        kTransition = -1,
        kCullCheck = 0,
        kCloseInCheck = 1,
        kPrimaryBranch = 2,
        kSpotterBranch = 3,
        kScriptedBranch = 4,
        kWaitForSpotter = 5,
        kLostWhileSpotWait = 6,
        kPlayerStopped = 7,
        kBailout = 8,
        kChangeTarget = 9,
        kTerminal = 999,
    };

    PursuitFlow(); 
    ~PursuitFlow() ;

    
    void Update() ;
    void OnCopRemoved(EAXCop *cop) ;
    void Reset() ;
    bool IsTransitionable() ;

    void Reacquire();

    bool RequiresRestart();

    
    PursuitCause GetPursuitCause();
    
    void SetPursuitCause(PursuitCause cause);

  private:
    PursuitFlow(const PursuitFlow &);
    PursuitFlow &operator=(const PursuitFlow &);

    void CullCheck();

    void CloseInCheck();

    void PrimaryBranch();

    void SpotterBranch();

    void ScriptedBranch();

    void PlayerStopped();

    void SpotterWait();

    void LostWhileSpotterWait();

    void Bailout();

    void ChangeTarget();

    void Terminal();

    void MessageEventComplete(const MNotifySpeechStatus &message);

    PursuitCause mCauseofPursuit; 
    EAXCop *mFirstOnScene;        
    bool mReqRestart;             
    bool mAVSUnitRammedSaid;      
    short mSpeaker;               

    Hermes::HHANDLER mMsgNotifyEventCompletion; 
};

};


inline Speech::PursuitFlow::PursuitCause Speech::PursuitFlow::GetPursuitCause()
{
    return mCauseofPursuit;
}

// Original inline header line66, PS2 record016E6530; PC0071BFD0 store.
inline void Speech::PursuitFlow::SetPursuitCause(PursuitCause cause)
{
    mCauseofPursuit = cause;
}
