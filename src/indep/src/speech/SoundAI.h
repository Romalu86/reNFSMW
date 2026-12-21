#pragma once
#include "../eaxsound/EAXSoundTypes.h"
#include "../../libs/support/utility/UStandard.h"
#include "EAXCharacter.h"
#include "../Sim/SimActivity.h"
#include "../misc/Hermes.h"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../generated/attribsys/classes/speechtune.h"
#include "../generated/attribsys/classes/pursuitlevels.h"
#include "../interfaces/simables/IAI.h"
class EAXDispatch; class EAXAirSupport; class IPursuit; class IRoadBlock; class IVehicle;
class MPerpBusted; class MMiscSound; class MRestartRace; class MUnspawnCop; class MGamePlayMoment;
class SlotPool;
namespace Speech {
class copMap; class copList; class voiceIDs; class Observer;
struct PursuitFlow; struct StrategyFlow; struct RoadblockFlow; class MusicFlow;
enum SpeechObservations;
}
// PC constructor/factory prove the600-byte target object and the original
// embedded tagged containers. The modern target ABI is asserted below.
class SoundAI : public Sim::Activity, public Sim::Collision::IListener, public UTL::Collections::Singleton<SoundAI> {
  public:
    enum CarCustomFlags {
        VINYLS = 1,
        PAINT = 2,
        RACING_NUMS = 4,
        DECALS = 8,
    };
    
    
    struct CarCustomizations {
        Csis::Type_car_color color; 
        unsigned int flags;         
    };
    
    
    struct HeatCutoffs {
        float value;                      
        Csis::Type_heat_level heat_level; 
    };
    
    
    struct CarHeading {
        unsigned int direction; 
        RoadNames roadID;       
    };
    
    enum MachineState {
        kPursuitFlow = 1,
        kStrategyFlow = 2,
        kBackupFlow = 3,
        kOutcomeFlow = 4,
        kRoadblockFlow = 5,
        kSwarmingFlow = 6,
        kTransition = -1,
        kWaiting = 333,
        kLost = 666,
        kTerminal = 999,
        kCullCheck = 0,
    };
    
    enum BailoutType {
        kOutrunBail = 0,
        kForcedBail = 1,
    };
    
    enum PursuitState {
        kActive = 0,
        kSearching = 1,
        kInactive = 2,
        kOtherTarget = 3,
    };
    
    enum VehicleImpactType {
        kCopREperp = 0,
        kPerpRECop = 1,
        kCopTBPerp = 2,
        kPerpTBCop = 3,
        kCopHOPerp = 4,
        kPerpHOCop = 5,
        kCopSSPerp = 6,
        kPerpSSCop = 7,
        kUnknown = 8,
    };
    
    enum QuadrantState {
        kInitial = 0,
        kForming = 1,
        kFiction1 = 2,
        kFiction2 = 3,
        kExpired = 4,
        kReset = 5,
    };
    enum SoundAIFlags {
        RB_ENABLED = 1 << 0,
        HELIRB_ENABLED = 1 << 1,
        SPIKES_ENABLED = 1 << 2,
        LOWSPEEDTIMER = 1 << 3,
        PATH_WAITING = 1 << 4,
        COPS_ARE_AHEAD = 1 << 5,
        HELI_INTRO_REQ = 1 << 6,
        BUSTED = 1 << 7,
        DISP911_ACTIVE = 1 << 8,
        SETUP_RESTARTED = 1 << 9,
        COPS_IMMUNE = 1 << 10,
        RACERS_PROXIMAL = 1 << 11,
        // Actual PC bit; original member spelling is unavailable.
        PURSUIT_EXPIRY_REPORTED = 1 << 12,

    };

    typedef Activity Base;


    SoundAI();
    ~SoundAI() ;
    static Sim::IActivity *Construct(Sim::Param params);

    void OnVehicleAdded(IVehicle *ivehicle);
    void OnVehicleRemoved(IVehicle *ivehicle);

    void EnableObservations() ;

    

    

    void EnableAI() ;

    

    void Enable() ;

    

    
    void Release() ;

    
    bool OnTask(HSIMTASK htask, float dT) ;

    const Speech::copMap &GetActors() ;

    EAXCop *GetLeader() ;

    EAXAirSupport *GetHeli() ;

    EAXDispatch *GetDispatch() ;

    IPursuit *GetPursuit() ;

    PursuitState GetPursuitState() ;

    bool IsMusicActive();

    int GetHeat() ;

    EAXCop *GetLatestCop() ;

    const Speech::copList &GetCopsInFormation() ;

    float GetPursuitDistance() ;

    EAXCop *FindClosestCop(bool enforceLOS, bool includeHeli);
    EAXCop *FindFurthestCop(bool includeHeli);

    float GetPlayerSpeed() ;

    const UMath::Vector3 &GetPlayerPos() ;

    int NumCopsWithLOS() ;

    int NumTrafficHits() ;

    signed char NumRoadBlocks() ;

    int NumPursuits() ;

    const Attrib::Gen::pvehicle &GetPlayerSpecs() ;

    const Attrib::Gen::speechtune &GetTune() ;

    const Attrib::Gen::pursuitlevels &GetPursuitSpecs() ;

    int GetHavoc() ;

    Speech::SpeechObservations GetLastObservation() ;

    int GetFocus() ;

    void SetFocus(MachineState s) ;

    IRoadBlock *GetRoadblock();

    Speech::Observer *GetObserver() ;

    Speech::RoadblockFlow *GetRBFlow() ;

    unsigned int CalcPlayerDirection(bool force_set);

    

    

    

    

    RoadNames GetPlayerRoadID(int n) ;

    unsigned int GetPlayerDirection(int n) ;

    unsigned int GetLastKnownDirection() ;

    RoadNames GetLastKnownRoad() ;

    bool IsHeadingValid();

    float GetPursuitDuration() ;

    float GetPlayerStopTime() ;

    float GetPerpLostTime() ;

    float GetTimeLastCrashed() ;

    float GetTimeLastNailedCop();

    float GetTimeSinceLastChase() ;

    float GetTimeInView() ;

    

    void RandomBailoutDeny(EAXCop *wimp);

    bool RoadblocksEnabled() ;

    bool HeliRoadblocksEnabled() ;

    bool SpikesEnabled() ;

    bool AreCopsAhead() ;

    bool Is911Active() ;

    bool AreRacersNearby() ;

    int GetLastInfraction() ;

    int GetNumCopsInWave() ;

    unsigned int GetPlayerOffroadID() ;

    unsigned int GetPlayerCarColor() ;

    unsigned int GetPlayerCustom() ;

    unsigned char GetNumCopsInView() ;

    int GetNumActiveCopCars() ;

    void Force911State();

  protected:
    
    void OnAttached(IAttachable *pOther) ;
    void OnDetached(IAttachable *pOther) ;

    
    void OnCollision(const Sim::Collision::Info &cinfo) ;

  public:
    void AddNewCop(IVehicle *newcop);
    void AddNewHeli(IVehicle *heli);
    void RemoveCop(HSIMABLE__* seeya);

    void SyncCarsToActors();
    void SyncFormations();
    void SyncPursuit();
    void SyncPlayers();

    EAXCop *GetCop(int speaker);
    EAXCop *GetRandomCop(int type);
    EAXCop *GetRandomActiveCop(int type, bool reqLOS);
    EAXCop *GetCopInRB();

    void UpdateStateMachines();
    void DealWithDeadAir();

    void ShuffleActors();
    bool MakeLeader(EAXCop *newprim);
    void TerminatePursuit(BailoutType type);
    void ResetPursuit(bool including_music);

    Speech::BlowByRecord &GetRecentBlowby() ;

    EAXCop *SpawnCop();

    SlotPool *GetActorPool() ;

    void MakeCopsImmune() ;

    void ClearImmunity() ;

    bool IsHighIntensity();

    static const HeatCutoffs heat_cutoffs[4]; 

  private:
    int GetVoice(int type);
    void RandomizeCallsign(Speech::voiceIDs &cs, Csis::Type_speaker_call_sign_id start, Csis::Type_speaker_call_sign_id finish);
    int GetCallsign(Csis::Type_speaker_battalion battalion);
    int GetBattalionFromRoadID(int roadID);
    int GetBattalionFromKey(unsigned int theKey);

    void ForceGlobalVoiceChange();
    unsigned char GetCustomized(IVehicle *vehicle, CarCustomizations &custrec);

    void AttemptReattachPursuit();

    void MessagePerpBusted(const MPerpBusted &message);
    void MessageAIPerpBusted(const MPerpBusted &message);
    void MessageInfraction(const MMiscSound &message);
    void MessageRestart(const MRestartRace &message);
    void MessageUnspawnCop(const MUnspawnCop &message);
    void MessageTireBlown(const MGamePlayMoment &message);

  private:
    HSIMTASK mMainUpdate;          
    HSIMTASK mProcessObservations; 

    static int mRefCount; 

    unsigned int mFlags;
    Speech::copMap mActors;
    Speech::VoiceUsage mUsage;

    EAXDispatch *mDispatch;                   
    EAXCop *mLeader;                          
    EAXAirSupport *mHeli;
    Speech::copList mCopsInFormation;

    float mDeadAir;                           
    EAXCop *mLastCopInFormation;              
    EAXCop *mLatestCop;                       
    int mPlayerHeat;                          
    float mPlayerSpeed;                       
    UMath::Vector3 mPlayerPos;                
    UMath::Vector3 mPlayerFW;                 
    UMath::Vector3 mSmoothedFWRoad;           
    IPursuit *mPursuit;                       
    IPursuit *mAIPursuit;                     
    int mFocus;                               
    float mPursuitDist;                       
    float mPursuitDuration;                   
    float mT_PerpLastSeen;                    
    short mLOSCount;                          
    int mTrafficHits911;                      
    int mCTS911;                              
    int mHavoc;                               
    int mPursuitCount;                        
    signed char mNumRoadBlocks;                      
    signed char mRacerCount;                         
    float mClosestRacerDist;
    // PC caches the elapsed interval before the current pursuit becomes active.
    // Original PC-only member spelling is unavailable.
    float mTimeBeforeCurrentPursuit;

    Attrib::Gen::pvehicle mPVehicle;          
    Attrib::Gen::speechtune mTune;            
    Attrib::Gen::pursuitlevels mPursuitLevel; 
    CarHeading mPlayerCurrent[2];             
    CarHeading mAICurrent[2];                 
    CarHeading mLastKnown;                    
    CarHeading mAILastKnown;                  
    PursuitState mPursuitState;               
    QuadrantState mQuadrantState;             
    Speech::BlowByRecord mRecentBlowby;       
    int mInfraction;                          
    int mNumCopsInWave;                       
    int mNumActiveCopCars;                    
    int mPlayerOffroadID;                     
    unsigned char mCopsInView;                        
    Speech::PursuitFlow *mPursuitFlow;        
    Speech::StrategyFlow *mStrategyFlow;      
    Speech::Observer *mObserver;              
    Speech::RoadblockFlow *mRoadblockFlow;    
    Speech::MusicFlow *mMusicFlow;            
    Timer mT_outofFormation;                  
    Timer mT_reallylowspeed;                  
    Timer mT_noLOS;                           
    Timer mT_LOS;                             
    Timer mT_lastCrashed;                     
    Timer mT_lastCopNailed;                   
    Timer mT_pursuitStart;                    
    Timer mT_sinceLastPursuit;                
    CarCustomizations *mPlayerCarCustom;      
    CarCustomizations *mAICarCustom;          
    SlotPool *mActorPool;                     
    Hermes::HHANDLER mMsgPerpBusted;          
    Hermes::HHANDLER mMsgAIPerpBusted;        
    Hermes::HHANDLER mMsgForcePursuitStart;   
    Hermes::HHANDLER mMsgRestartRace;         
    Hermes::HHANDLER mMsgInfraction;          
    Hermes::HHANDLER mMsgUnspawnCop;          
    Hermes::HHANDLER mMsgTireBlown;           
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SoundAI) == 0x258, "Native SoundAI layout");
#endif


inline Speech::Observer* SoundAI::GetObserver()
{
    return mObserver;
}

#include "SpeechFlow.h"
#include "../misc/Timer.hpp"
#include "../misc/Hermes.h"
class MNotifySpeechStatus; class MReqBackup; class MReqRoadBlock; class MNotifyMusicFlow; class IRoadBlock;
namespace Speech {



struct StrategyFlow : public SpeechFlow {
    enum State {
        kTransition = -1,
        kCullCheck = 0,
        kSoloCheck = 1,
        kOutrun = 2,
        kLost = 3,
        kReqBackup = 4,
        kCallToPos = 5,
        kWaiting = 333,
        kTerminal = 999,
        kOutcome = 1000,
    };
    enum StrategyFlowFlags {
        SOLO = 1,
        BUDENIED = 2,
        REQUESTABLE = 4,
    };

    StrategyFlow(); 
    ~StrategyFlow() ;

    
    void Update() ;
    bool IsTransitionable() ;
    void Reset() ;

  private:
    virtual void CullCheck();

    virtual void SoloCheck();

    virtual void Waiting();

    virtual void Terminal();

    virtual void Outcome();

    virtual void Outrun();

    virtual void Lost();

    virtual void ReqBackup();

    virtual void CallToPos();

    void MessageReqBackup(const MReqBackup &message);

    void MessageBackupDenied(const MReqBackup &message);

    void MessageEventComplete(const MNotifySpeechStatus &message);

    unsigned int mFlags; 
    float mDistance[2];  
    float mSpeed[2];     
    int mLOSCount;       
    int mFormationCount; 
    int mFormationType;  
    int mBackupType;     
    Timer mT_requested;  
    int mLastBackupType; 

    Hermes::HHANDLER mMsgReqBackup; 

    Hermes::HHANDLER mMsgBackupDenied; 

    Hermes::HHANDLER mMsgNotifyEventCompletion; 
};

};

#include "SpeechFlow.h"
#include "../misc/Timer.hpp"
#include "../misc/Hermes.h"
class MNotifySpeechStatus; class MReqBackup; class MReqRoadBlock; class MNotifyMusicFlow; class IRoadBlock;
namespace Speech {



class MusicFlow : public SpeechFlow {
  public:
    enum State {
        kTransition = -1,
        kNeutral = 0,
        kLose = 1,
        kWin = 2,
        kElude = 3,
        kWaiting = 333,
        kTerminal = 999,
    };
    enum Intensity {
        kLow = 0,
        kMedium = 35,
        kHigh = 127,
    };

    static const float kChaseDist; 

    MusicFlow(); 

    
    ~MusicFlow() ;
    void Update() ;
    bool IsTransitionable() ;
    void Reset() ;
    void ChangeStateTo(int new_state) ;

    void Reacquire();

  private:
    MusicFlow(const MusicFlow &);
    MusicFlow &operator=(const MusicFlow &);

    float UpdateIntensity(float adj);

    void Neutral();

    void Lose();

    void Win();

    void Elude();

    void Terminal();
    void UpdateWaitingTimer();
    void RequestMusicSwap();
    void UpdateMusicStateZero();
    void UpdateMusicStateTwo();


    void MessageNewPart(const MNotifyMusicFlow &message);

    void MessageInitFlow(const MNotifyMusicFlow &message);
    void MessageUserMusicEnabled(const MNotifyMusicFlow& message);

    void MessageTerminate(const MNotifyMusicFlow &message);

    void MessageDone(const MNotifyMusicFlow &message);



  private:
    // R25 native order, complete nonallocating MusicFlow constructor proof.
    bool mblockevent;                         // +10
    int mPcInitialPart;                       // +14, provisional spelling
    Timer mTimer;                            // +18
    Timer mBoostTimer;                       // +1C
    Timer mPcSwapTimer;                       // +20, R25 provisional spelling
    float mElapsed;                          // +24
    float mIntensity;                        // +28
    float mAvgNumCopsInForm;                  // +2C
    float mAvgNumCopsLOS;                     // +30
    float mAvgPlayerSpeed;                    // +34
    float mAvgPursuitDist;                    // +38
    int mCurrentPart;                        // +3C
    bool mRestrained;                        // +40
    float mTopSpeed;                         // +44
    float mPcSwapElapsed;                    // +48, ctor leaves indeterminate
    bool mPcSwapRequested;                   // +4C, ctor leaves indeterminate
    bool mPcUserMusicEnabled;                // +4D, provisional spelling
    Hermes::HHANDLER mMsgNewPart;             // +50
    Hermes::HHANDLER mMsgInitFlow;            // +54
    Hermes::HHANDLER mMsgTerminate;           // +58
    Hermes::HHANDLER mMsgDone;                // +5C
    Hermes::HHANDLER mPcUserMusicHandler;     // +60, R20 provisional spelling
};

};

#include "Observer.h"


inline EAXCop* SoundAI::GetLeader()
{
    return mLeader;
}


inline EAXAirSupport* SoundAI::GetHeli()
{
    return mHeli;
}


inline IPursuit* SoundAI::GetPursuit()
{
    return mPursuit;
}


inline int SoundAI::GetHeat()
{
    return mPlayerHeat;
}


inline float SoundAI::GetPlayerSpeed()
{
    return mPlayerSpeed;
}


inline float SoundAI::GetPursuitDistance()
{
    return mPursuitDist;
}


inline float SoundAI::GetPursuitDuration()
{
    return mPursuitDuration;
}


inline signed char SoundAI::NumRoadBlocks()
{
    return mNumRoadBlocks;
}


inline int SoundAI::GetFocus()
{
    return mFocus;
}


inline unsigned int SoundAI::GetLastKnownDirection()
{
    return mLastKnown.direction;
}


inline RoadNames SoundAI::GetLastKnownRoad()
{
    return mLastKnown.roadID;
}


inline SoundAI::PursuitState SoundAI::GetPursuitState()
{
    return mPursuitState;
}


inline int SoundAI::GetLastInfraction()
{
    return mInfraction;
}


inline int SoundAI::NumTrafficHits()
{
    return mTrafficHits911;
}


inline int SoundAI::GetHavoc()
{
    return mCTS911;
}


inline const Attrib::Gen::pvehicle& SoundAI::GetPlayerSpecs()
{
    return mPVehicle;
}


inline SlotPool* SoundAI::GetActorPool()
{
    return mActorPool;
}


inline bool SoundAI::AreCopsAhead()
{
    return (mFlags & COPS_ARE_AHEAD) != 0;
}


inline bool SoundAI::SpikesEnabled()
{
    return (mFlags & SPIKES_ENABLED) != 0;
}


inline bool SoundAI::AreRacersNearby()
{
    return (mFlags & RACERS_PROXIMAL) != 0;
}


inline Speech::SpeechObservations SoundAI::GetLastObservation()
{
    if (mObserver != 0) return mObserver->GetLastEvent();
    return Speech::None;
}


inline EAXDispatch* SoundAI::GetDispatch()
{
    return mDispatch;
}


inline const UMath::Vector3& SoundAI::GetPlayerPos()
{
    return mPlayerPos;
}


inline const Speech::copMap& SoundAI::GetActors()
{
    return mActors;
}


inline int SoundAI::NumCopsWithLOS()
{
    return mLOSCount;
}


inline int SoundAI::NumPursuits()
{
    return mPursuitCount;
}


inline const Attrib::Gen::speechtune& SoundAI::GetTune()
{
    return mTune;
}


inline Speech::RoadblockFlow* SoundAI::GetRBFlow()
{
    return mRoadblockFlow;
}

// Original SoundAI.h line201; full inline store0062D29F..0062D2A9.
inline void SoundAI::SetFocus(MachineState s)
{
    mFocus=s;
}


inline RoadNames SoundAI::GetPlayerRoadID(int n)
{
    return mPlayerCurrent[n].roadID;
}


inline unsigned int SoundAI::GetPlayerDirection(int n)
{
    return mPlayerCurrent[n].direction;
}


inline float SoundAI::GetPlayerStopTime()
{
    return (WorldTimer - mT_reallylowspeed).GetSeconds();
}


inline float SoundAI::GetTimeInView()
{
    return (WorldTimer - mT_LOS).GetSeconds();
}


inline float SoundAI::GetTimeLastCrashed()
{
    return (WorldTimer - mT_lastCrashed).GetSeconds();
}


inline bool SoundAI::RoadblocksEnabled()
{
    return (mFlags & RB_ENABLED) != 0;
}


inline bool SoundAI::HeliRoadblocksEnabled()
{
    return (mFlags & HELIRB_ENABLED) != 0;
}


inline bool SoundAI::Is911Active()
{
    return (mFlags & DISP911_ACTIVE) != 0;
}


inline unsigned int SoundAI::GetPlayerOffroadID()
{
    return static_cast<unsigned int>(mPlayerOffroadID);
}


inline unsigned int SoundAI::GetPlayerCarColor()
{
    return mPlayerCarCustom ? static_cast<unsigned int>(mPlayerCarCustom->color) : 0;
}


inline int SoundAI::GetNumActiveCopCars()
{
    return mNumActiveCopCars;
}


inline Speech::BlowByRecord& SoundAI::GetRecentBlowby()
{
    return mRecentBlowby;
}


inline void SoundAI::MakeCopsImmune()
{
    mFlags |= COPS_IMMUNE;
}


inline void SoundAI::ClearImmunity()
{
    mFlags &= ~COPS_IMMUNE;
}


inline float SoundAI::GetTimeLastNailedCop()
{
    Speech::copList nailed;
    nailed.reserve(mActors.size());
    for (Speech::copMap::const_iterator item=mActors.begin(); item!=mActors.end(); ++item) {
        EAXCop* cop = item->cop;
        if (cop->GetTimesRammed() > 0) nailed.push_back(cop);
    }
    if (nailed.empty()) return 65535.0f;
    float recent = nailed.front()->GetTimeLastRammed();
    for (Speech::copList::iterator item=nailed.begin(); item!=nailed.end(); ++item) {
        EAXCop* cop = *item;
        if (cop->GetTimeLastRammed() < recent) recent = cop->GetTimeLastRammed();
    }
    return recent;
}


inline float SoundAI::GetPerpLostTime()
{
    return (WorldTimer - mT_noLOS).GetSeconds();
}


inline void SoundAI::EnableAI()
{
    ModifyTask(mMainUpdate, 0.10000000149011612f);
}


inline void SoundAI::EnableObservations()
{
    ModifyTask(mProcessObservations, 0.25f);
}


inline void SoundAI::Enable()
{
    EnableAI();
    EnableObservations();
}

// R24 native effect and original own header definition scope.
inline const Speech::copList& SoundAI::GetCopsInFormation()
{
    return mCopsInFormation;
}

// PC 00411477; R24 independent native audit in evidence.
inline const Attrib::Gen::pursuitlevels& SoundAI::GetPursuitSpecs()
{
    return mPursuitLevel;
}

// Native inline caller007180AA and007180EF. PC uses the cached pursuit gap.
inline float SoundAI::GetTimeSinceLastChase()
{
    return mTimeBeforeCurrentPursuit;
}


inline bool SoundAI::IsHighIntensity()
{
    if ((this->mPlayerHeat >= static_cast<int>(this->mTune.HighIntensityMark())) ||
        (this->mPursuitDuration >= this->mTune.PursuitDurationHighIntensity())) {
        return true;
    }
    return false;
}
