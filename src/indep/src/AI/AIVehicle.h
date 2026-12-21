#pragma once
#include "AIAvoidable.h"
#include "AIGoal.h"
#include "AIMath.h"
#include "../world/WRoadNetwork.h"
#include "../Physics/VehicleBehaviors.h"
#include "../interfaces/simables/IAI.h"
#include "../Debug/Debugable.h"
class ICollisionBody; class ITransmission; class ISuspension; class IEngine; class IInput;
class WRoadNav; class AITarget;
namespace Sim { namespace Collision { struct Info; } }
typedef Sim::Collision::Info COLLISION_INFO;
// Original named storage and inheritance. The native constructor, traffic
// interface placement and current x86 CodeView establish the0x73C extent.
// VehicleDrivingBindings asserts the original control/navigation offsets.
class AIVehicle : public VehicleBehavior, public IVehicleAI, public AIAvoidable
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
{
    struct VehicleDebug : Debugable {} mDebug;
#else
    , public Debugable {
#endif
    friend struct VehicleFamilyBindings;
    friend struct VehicleDrivingBindings;
  public:


    static Behavior *Construct(const BehaviorParams &bp);

    // Behavior
    void OnTaskSimulate(float dT);

    // IVehicleAI
    ISimable *GetSimable() const;

    IVehicle *GetVehicle() const;

    virtual void Update(float dT);

    // IVehicleAI
    const AvoidableList &GetAvoidableList();

    // AIAvoidable
    bool OnUpdateAvoidable(UMath::Vector3 &pos, float &sweep);

    // IVehicleAI
    void SetAvoidableRadius(float radius);

    const AISplinePath *GetSplinePath();

    void ResetDriveToNav(eLaneSelection lane_selection);
    bool ResetVehicleToRoadNav(short segInd, char laneInd, float timeStep);
    bool ResetVehicleToRoadNav(WRoadNav *other_nav);
    bool ResetVehicleToRoadPos(const UMath::Vector3 &position, const UMath::Vector3 &forwardVector);

    WRoadNav *GetDriveToNav();

    bool GetDrivableToDriveToNav() const;

    float GetDriveSpeed();

    void SetDriveSpeed(float driveSpeed);

    void SetDriveTarget(const UMath::Vector3 &dest);

    const UMath::Vector3 &GetDriveTarget();

    float GetLookAhead();

    float GetOverSteerCorrection(float steer);
    // Temporary name for actual PC00408420; original association unproved.
    float PcGetOverSteerCorrection(float steer);

    // IsUnderSteering

    const UMath::Vector3 &GetAngularVelocity() const;

    const UMath::Vector3 &GetLinearVelocity() const;

    const UMath::Vector3 &GetPosition() const;

    const UMath::Matrix4 &GetOrientation() const;

    const UMath::Vector3 &GetForwardVector() const;

    const UMath::Vector3 &GetUpVector() const;
    const UMath::Vector3 &GetRightVector() const;

    unsigned int GetDriveFlags() const;

    void ClearDriveFlags();

    void DoReverse();

    void DoSteering();

    void DoGasBrake();

    void DoDriving(unsigned int flags);

    void DoNOS();

    float GetPathDistanceRemaining();

    void SetReverseOverride(float time);

    bool GetReverseOverride();

    void ClearReverseOverride();

    AITarget *GetTarget() const;

    // short GetDestSegment() const {}

    bool GetDrivableToTargetPos() const;

    WRoadNav *GetCollNav(const UMath::Vector3 &forwardVector, float predictTime);

    void SetSpawned();
    void UnSpawn();
    bool CanRespawn(bool respawnAvailable);

    // Overrides: IVehicleAI
    float GetLastSpawnTime();

    // Overrides: IVehicleAI
    const Attrib::Gen::aivehicle &GetAttributes() const;

    // Overrides: IVehicleAI
    float GetTopSpeed() const;

    float GetAcceleration(float at) const;

    virtual void OnCollision(const COLLISION_INFO &cinfo);
    virtual void OnDebugDraw();

    // Overrides: IVehicleAI
    IPursuit *GetPursuit();

    // Overrides: IVehicleAI
    IRoadBlock *GetRoadBlock();

    // Overrides: IVehicleAI
    bool IsCurrentGoal(const UCrc32 &name);

    UCrc32 &GetGoalName();

    const UMath::Vector3 &GetSeekAheadPosition();
    const UMath::Vector3 &GetFarFuturePosition();
    const UMath::Vector3 &GetFarFutureDirection();
    WRoadNav *GetCurrentRoad();
    WRoadNav *GetFutureRoad();

    // IVehicleAI
    bool IsCurrentAction(const UCrc32 &name);

    UCrc32 GetActionName();

    float GetSkill() const;

    float GetShortcutSkill() const;

    float GetPercentRaceComplete() const;

  protected:
    virtual bool OnClearCausality(float start_time);
    virtual void OnReverse(float dT);
    virtual void OnSteering(float dT);
    virtual void OnGasBrake(float dT);
    virtual void OnDriving(float dT);

    // Behavior
    void OnOwnerAttached(IAttachable *pOther);
    void OnOwnerDetached(IAttachable *pOther);
    bool OnTask(HSIMTASK hTask, float dT);

    int GetPriority() const;

    AIVehicle(const BehaviorParams &bp, float update_rate, float stagger, Sim::TaskMode taskmode);
    ~AIVehicle();

    // Behavior
    void Reset();

    virtual void ResetInternals();

    void SetGoal(const UCrc32 &name);

    void ClearGoal();

    AIGoal *GetGoal() const;

    void UpdateSpawnTimer(float dT);

    void UpdateRoadNavInfo();
    void UpdateReverseOverride(float dT);
    void UpdateTargeting();
    bool WorldCollision(const UMath::Vector3 &pos, const UMath::Vector3 &dest);
    bool BarriersInPath(bool reverse);

    // Overrides: IVehicleAI
    bool GetWorldAvoidanceInfo(float dT, UMath::Vector3 &leftCollNormal, UMath::Vector3 &rightCollNormal) const;

    virtual bool IsTetheredToTarget(UTL::COM::IUnknown *object);

    void UpdateSimplePhysics(float dT);
    bool IsSimplePhysicsActive();

    // IVehicleAI
    void EnableSimplePhysics();
    void DisableSimplePhysics();

    ITransmission *GetTransmission() const;

    ISuspension *GetSuspension() const;

    IEngine *GetEngine() const;

    IInput *GetInput() const;

    // Behavior
    void OnBehaviorChange(const UCrc32 &mechanic);

    WRoadNav *mDriveToNav;
    UMath::Vector3 mDirToNav;
    bool mDrivableToNav;
    float mDriveSpeed;
    UMath::Vector3 mDest;
    float mReverseOverrideTimer;
    float mReverseOverrideSteer;
    bool mReverseOverrideDirection;
    AITarget *mTarget;
    short mDestSegment;
    bool mDrivableToTargetPos;
    bool mReversingSpeed;
    bool mSteeringBehind;

  private:
    void UpdateRoads();

    HSIMTASK mThinkTask;
    float mLastSpawnTime;
    bool mCanRespawn;
    AIGoal *mCurrentGoal;
    IPursuit *mPursuit;
    IRoadBlock *mRoadBlock;
    UCrc32 mGoalName;
    float mAvoidableRadius;
    unsigned int mDriveFlags;
    ICollisionBody *mCollisionBody;
    ITransmission *mITransmission;
    ISuspension *mISuspension;
    IEngine *mIEngine;
    IInput *mIInput;
    WRoadNav *mCollNav;
    Attrib::Gen::aivehicle *mAttributes;
    AI::Math::FloatSpring mDampedAngularVel;
    AI::Math::FloatSpring mDampedAngle;
    float mRoadUpdateTimer;
    float mRoadIncrementTimer;
    float mSeekAheadTimer;
    UMath::Vector3 mSeekAheadPosition;
    UMath::Vector3 mFarFutureDirection;
    UMath::Vector3 mFarFuturePosition;
    short mLastFutureSegment;
    short mLastFutureNodeInd;
    WRoadNav mCurrentRoad;
    WRoadNav mFutureRoad;
    float mAccelData[10];
    float mTopSpeed;
};

// PC 004052F0; original own-header procedure and named storage.
inline ISimable* AIVehicle::GetSimable() const
{
    return Behavior::GetOwner();
}

// PC 00405300; original own-header procedure and named storage.
inline IVehicle* AIVehicle::GetVehicle() const
{
    return VehicleBehavior::GetVehicle();
}

// PC 00431C20; original own-header procedure and named storage.
inline const AvoidableList& AIVehicle::GetAvoidableList()
{
    return GetAvoidableNeighbors();
}

// PC 00431C30; original own-header procedure and named storage.
inline void AIVehicle::SetAvoidableRadius(float radius)
{
    mAvoidableRadius = radius;
}

// PC 00431C40; original own-header procedure and named storage.
inline const AISplinePath* AIVehicle::GetSplinePath()
{
    return 0;
}

// PC 00431C50; original own-header procedure and named storage.
inline WRoadNav* AIVehicle::GetDriveToNav()
{
    return mDriveToNav;
}

// PC 00431C70; original own-header procedure and named storage.
inline float AIVehicle::GetDriveSpeed()
{
    return mDriveSpeed;
}

// PC 00431C80; original own-header procedure and named storage.
inline void AIVehicle::SetDriveSpeed(float driveSpeed)
{
    mDriveSpeed = driveSpeed;
}

// PC 00405310; original own-header procedure and named storage.
inline void AIVehicle::SetDriveTarget(const UMath::Vector3& dest)
{
    mDest = dest;
}

// PC 00431C90; original own-header procedure and named storage.
inline const UMath::Vector3& AIVehicle::GetDriveTarget()
{
    return mDest;
}

// PC 00431CA0; original own-header procedure and named storage.
inline unsigned int AIVehicle::GetDriveFlags() const
{
    return mDriveFlags;
}

// PC 00431CB0; original own-header procedure and named storage.
inline void AIVehicle::ClearDriveFlags()
{
    mDriveFlags = 0;
}

// PC 00431CF0; original own-header procedure and named storage.
inline void AIVehicle::DoDriving(unsigned int flags)
{
    mDriveFlags = flags;
}

// PC 00431D00; original own-header procedure and named storage.
inline bool AIVehicle::GetReverseOverride()
{
    return mReverseOverrideTimer > 0.0f;
}

// PC 00431D20; original own-header procedure and named storage.
inline AITarget* AIVehicle::GetTarget() const
{
    return mTarget;
}

// PC 00431D40; original own-header procedure and named storage.
inline float AIVehicle::GetLastSpawnTime()
{
    return mLastSpawnTime;
}

// PC 00431D50; original own-header procedure and named storage.
inline const Attrib::Gen::aivehicle& AIVehicle::GetAttributes() const
{
    return *mAttributes;
}

// PC 00431D60; original own-header procedure and named storage.
inline float AIVehicle::GetTopSpeed() const
{
    return mTopSpeed;
}

// PC 00431D70; original own-header procedure and named storage.
inline IPursuit* AIVehicle::GetPursuit()
{
    return mPursuit;
}

// PC 00431D80; original own-header procedure and named storage.
inline IRoadBlock* AIVehicle::GetRoadBlock()
{
    return mRoadBlock;
}

// PC 00431D90; original own-header procedure and named storage.
inline bool AIVehicle::IsCurrentGoal(const UCrc32& name)
{
    return name.GetValue() == mGoalName.GetValue();
}

// PC 00431DB0; original own-header procedure and named storage.
inline UCrc32& AIVehicle::GetGoalName()
{
    return mGoalName;
}

// PC 00431DC0; original own-header procedure and named storage.
inline bool AIVehicle::IsCurrentAction(const UCrc32& name)
{
    return mCurrentGoal ? mCurrentGoal->IsCurrentAction(name) : false;
}

// PC 00431DF0; original own-header procedure and named storage.
inline UCrc32 AIVehicle::GetActionName()
{
    return mCurrentGoal ? mCurrentGoal->GetActionName() : UCrc32(static_cast<const char*>(0));
}

// PC 00431E70; original own-header procedure and named storage.
inline float AIVehicle::GetSkill() const
{
    return 0.0f;
}

// PC 00431E80; original own-header procedure and named storage.
inline float AIVehicle::GetShortcutSkill() const
{
    return 0.0f;
}

// PC 00431E90; original own-header procedure and named storage.
inline float AIVehicle::GetPercentRaceComplete() const
{
    return 0.0f;
}

// PC 00431EA0; original own-header procedure and named storage.
inline int AIVehicle::GetPriority() const
{
    return -10;
}

// PC 00431EB0; original own-header procedure and named storage.
inline bool AIVehicle::IsTetheredToTarget(UTL::COM::IUnknown* object )
{
    return false;
}

// PC 00405390; original own-header procedure and named storage.
inline void AIVehicle::Reset()
{
    ResetDriveToNav(SELECT_CURRENT_LANE);
}

// PC 00431CC0; original own-header procedure and named storage.
inline void AIVehicle::DoReverse()
{
    mDriveFlags |= 4u;
}

// PC 00431CD0; original own-header procedure and named storage.
inline void AIVehicle::DoSteering()
{
    mDriveFlags |= 1u;
}

// PC 00431CE0; original own-header procedure and named storage.
inline void AIVehicle::DoGasBrake()
{
    mDriveFlags |= 2u;
}


inline bool AIVehicle::GetDrivableToDriveToNav() const
{
    return mDrivableToNav;
}


inline bool AIVehicle::GetDrivableToTargetPos() const
{
    return mDrivableToTargetPos;
}

class PidError;
class AdaptivePIDControllerComplicated;
class AdaptivePIDControllerSimple;
class AIVehiclePid : public AIVehicle {
    friend struct VehicleFamilyBindings;
  public:
    typedef AIVehicle Base;

  protected:
    AIVehiclePid(const BehaviorParams &bp, float update_rate, float stagger, Sim::TaskMode taskmode);

    ~AIVehiclePid();

    // Behavior
    void Reset();

    // AIVehicle
    void OnGasBrake(float dT);
    void OnSteering(float dT);

  private:
    PidError *pBodyError;
    PidError *pHeadingError;
    PidError *pVelocityError;
    AdaptivePIDControllerComplicated *pSteeringController;
    AdaptivePIDControllerSimple *pThrottleBrakeController;
    float mThrottleBrake;
    float mPrevDesiredSpeed;
};

#include "../interfaces/simables/ICause.h"
#include "../interfaces/simables/ICheater.h"
// Original named payload; inherited AIVehicle layout remains partial.
class AIPerpVehicle : public AIVehiclePid, public IPerpetrator, public ICause, public ICheater {
    friend struct VehicleFamilyBindings;
    friend struct PerpSkillBindings;
  public:
    typedef AIVehiclePid Base;

    
    void Update(float dT);

    
    float GetHeat() const;

    
    void SetHeat(float heat);

    
    void AddCostToState(int cost);

    
    int GetCostToState() const;

    
    void SetCostToState(int cts);

    
    bool IsRacing() const;

    
    bool IsBeingPursued() const;

    
    bool IsHiddenFromCars() const ;

    
    bool IsHiddenFromHelicopters() const ;

    
    bool IsPartiallyHidden(float &HowHidden) const;

    
    void AddToPendingRepPointsFromCopDestruction(int amount);

    
    void AddToPendingRepPointsNormal(int amount);

    
    int GetPendingRepPointsNormal() const ;

    
    int GetPendingRepPointsFromCopDestruction() const ;

    
    void ClearPendingRepPoints() ;

    
    void OnBehaviorChange(const UCrc32 &mechanic);

    
    void OnCausedExplosion(IExplosion *explosion, ISimable *to);

    
    void OnCausedCollision(const Sim::Collision::Info &cinfo, ISimable *from, ISimable *to);

    
    Attrib::Gen::pursuitescalation *GetPursuitEscalationAttrib() ;

    
    Attrib::Gen::pursuitlevels *GetPursuitLevelAttrib() ;

    
    Attrib::Gen::pursuitsupport *GetPursuitSupportAttrib() ;

    bool IsOnLegalRoad() ;

    
    void SetRacerInfo(GRacerInfo *info);

    
    GRacerInfo *GetRacerInfo() const ;

    
    float GetSkill() const;

    
    float GetShortcutSkill() const ;

    
    float GetPercentRaceComplete() const;

    
    float GetLastTrafficHitTime() const;

    
    void Set911CallTime(float time);

    
    float Get911CallTime() const ;

    
    float GetCatchupCheat() const;

  protected:
    void ComputeSkill();

    
    bool OnClearCausality(float start_time);

    AIPerpVehicle(const BehaviorParams &bp);

    ~AIPerpVehicle();

  private:
    float mHeat;                                              
    int mCostToState;                                         
    int mPendingRepPointsNormal;                              
    int mPendingRepPointsFromCopDestruction;                  
    bool mHiddenFromCars;                                     
    bool mHiddenFromHelicopters;                              
    bool mWasInRaceEventLastHeatUpdate;                       
    float mHiddenZoneTimer;                                   
    float mHiddenZoneLatchTime;                               
    bool mWasInZoneLastUpdate;                                
    int mPursuitZoneCheck;                                    
    Attrib::Gen::pursuitlevels *mPursuitLevelAttrib;          
    Attrib::Gen::pursuitsupport *mPursuitSupportAttrib;       
    Attrib::Gen::pursuitescalation *mPursuitEscalationAttrib; 
    GRacerInfo *pRacerInfo;                                   
    float fBaseSkill;                                         
    float fGlueSkill;                                         
    PidError *pGlueError;                                     
    float fGlueTimer;                                         
    float fGlueOutput;                                        
    float LastTrafficHitTime;                                 
    float m911CallTimer;                                      

    static float mStagger; 
};


inline bool AIPerpVehicle::IsHiddenFromCars() const
{
    return mHiddenFromCars;
}


inline bool AIPerpVehicle::IsHiddenFromHelicopters() const
{
    return mHiddenFromHelicopters;
}


inline int AIPerpVehicle::GetPendingRepPointsNormal() const
{
    return mPendingRepPointsNormal;
}


inline int AIPerpVehicle::GetPendingRepPointsFromCopDestruction() const
{
    return mPendingRepPointsFromCopDestruction;
}


inline void AIPerpVehicle::ClearPendingRepPoints()
{
    mPendingRepPointsNormal = 0;
    mPendingRepPointsFromCopDestruction = 0;
}


inline Attrib::Gen::pursuitescalation* AIPerpVehicle::GetPursuitEscalationAttrib()
{
    return mPursuitEscalationAttrib;
}


inline Attrib::Gen::pursuitlevels* AIPerpVehicle::GetPursuitLevelAttrib()
{
    return mPursuitLevelAttrib;
}


inline Attrib::Gen::pursuitsupport* AIPerpVehicle::GetPursuitSupportAttrib()
{
    return mPursuitSupportAttrib;
}


inline GRacerInfo* AIPerpVehicle::GetRacerInfo() const
{
    return pRacerInfo;
}


inline float AIPerpVehicle::Get911CallTime() const
{
    return m911CallTimer;
}


inline float AIPerpVehicle::GetShortcutSkill() const
{
    float skill = fGlueOutput + fBaseSkill;
    return bMath::Clamp(skill,0.0f,1.0f);
}

class AIVehicleRacecar : public AIPerpVehicle, public IRacer {
    friend struct VehicleFamilyBindings;
  public:
    static Behavior *Construct(const BehaviorParams &bp);

    
    void PrepareForRace(const RacePreparationInfo &rpi);
    void PcBeginRaceDriving(DriverStyle style) ;
    void PcEndRaceDriving() ;

  protected:
    AIVehicleRacecar(const BehaviorParams &bp);

    ~AIVehicleRacecar();

    
    void Update(float dT);

  private:
    bool ShouldDoSimplePhysics() const;
};

inline void AIVehicle::UpdateSpawnTimer(float dT)
{
    mLastSpawnTime = static_cast<float>(static_cast<long double>(dT) + mLastSpawnTime);
}

inline AIGoal* AIVehicle::GetGoal() const { return mCurrentGoal; }


inline void AIVehicle::ClearReverseOverride()
{
    mReverseOverrideTimer=0.0f; mSteeringBehind=false; mReversingSpeed=false;
}


inline void AIVehicle::ClearGoal()
{
    if (mCurrentGoal) { delete mCurrentGoal; mCurrentGoal=0; }
    mGoalName=UCrc32::kNull;
}
