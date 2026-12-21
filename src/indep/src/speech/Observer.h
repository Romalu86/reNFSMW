#pragma once
#include "../eaxsound/EAXSoundTypes.h"
#include "EAXCharacter.h"
#include "SpeechFlow.h"
#include "../misc/Hermes.h"
class MGamePlayMoment; class MNotifySpeechStatus; class MMiscSound;
namespace Speech {

enum SpeechObservations { None=0, Collision_Cop_Cop=1, Collision_Cop_Traffic=2, Collision_Cop_Suspect=3, Collision_Cop_World=4, Collision_Suspect_World=5, Collision_Suspect_Suspect=6, Collision_Suspect_Traffic=7, Collision_Suspect_Structure=8, Collision_Suspect_Tree=9, Collision_Suspect_Guardrail=10, Collision_Suspect_Train=11, Collision_Suspect_Semi=12, Collision_Suspect_GasStation=13, Collision_Suspect_Spikebelt=14, Behavior_Suspect_Spunout=15, Behavior_Suspect_Airborne=16, Behavior_Suspect_Rollover=17, NUM_OBSERVATIONS=18 };
class Observer : public SpeechFlow {
  public:
    enum State {
        kTransition = -1,
        kCullCheck = 0,
    };
    enum TrackBehavior {
        UTurn = 1,
        Braking = 2,
        Outcome = 4,
        CarRam = 8,
        UTurnResult = 16,
        Lost = 32,
        Arrest = 64,
    };

    Observer(); 
    ~Observer() ;

    
    void Update() ;
    bool IsTransitionable() ;

    void Observe(int currobsrvation, int speaker, float f);

    void Process();

    
    void Reset() ;

    
    void DetachRamCop() ;
    
    EAXCop *GetRamCop() ;
    
    bool WeatherExists() ;
    
    bool PlayerInTunnel() ;

    void ReportAirborneMotion(float altitude, float duration);
    void SetMask(unsigned int mask);

    
    
    
    Speech::SpeechObservations GetLastEvent() ;

  private:
    Observer(const Observer &);
    Observer &operator=(const Observer &);

    float CalcFWVec_Road_Car();

    void AssessArrest();

    void AssessLOS();
    void AssessVehicleRollover();
    void AssessAirborne();
    void Assess180();
    void AssessOutcome();
    void AssessBraking();
    void AssessOutrun();
    void AssessOffroad();
    void GasStationAftermath();
    void AssessWeather();

    virtual void CullCheck();

    void MessageBlewPastCop(const MGamePlayMoment &message);
    void MessageGamePlayMoment(const MGamePlayMoment &message);
    void MessageEventComplete(const MNotifySpeechStatus &message);
    void MessageTunnelUpdate(const MMiscSound &message);
    
    // Original fields and two observed PC reset words, in native constructor order.
    observations mObservations;
    unsigned int mObserveMask;     
    SpeechObservations mLastEvent; 

    int mNumCopsWithLOS; 
    Timer mT_bullhorn;   
    Timer mT_unstable;   
    Timer mT_airborne;   
    Timer mT_flipped;    

    Timer mT_trackingOutcome; 

    float mDotTrack;                        
    unsigned int mOffroadHistory;           
    int mCurrOffroadID;                     
    unsigned int mTracking;                 
    Timer mT_gasstationexpl;                
    int mPrevPursuitState;                  
    bool mWeather;                          
    bool mTunnel;                           
    Csis::Type_intensity mOutcomeIntensity; 
    EAXCop *mRamCop;                        

    // PC-only reset-state storage at+64; original spelling is unconfirmed.
    unsigned int mPcResetState0;
    // PC-only reset-state storage at+68; original spelling is unconfirmed.
    unsigned int mPcResetState1;

    UMath::Vector3 mGasStationPos; 
    UMath::Vector3 mFwPlayer;      
    UMath::Vector3 mFwRoad;        

    Hermes::HHANDLER mMsgBlewPastCop; 

    Hermes::HHANDLER mMsgGamePlayMoment; 

    Hermes::HHANDLER mMsgNotifyEventCompletion; 

    Hermes::HHANDLER mMsgTunnelUpdate; 

};
}


inline bool Speech::Observer::WeatherExists()
{
    return mWeather;
}


inline bool Speech::Observer::PlayerInTunnel()
{
    return mTunnel;
}


inline Speech::SpeechObservations Speech::Observer::GetLastEvent()
{
    return mLastEvent;
}


inline EAXCop* Speech::Observer::GetRamCop()
{
    return mRamCop;
}


inline void Speech::Observer::DetachRamCop()
{
    mRamCop = 0;
}

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Speech::Observer) == 0xA0, "Native speech Observer layout");
#endif
