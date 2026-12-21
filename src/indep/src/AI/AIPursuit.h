#pragma once
#include "../Sim/SimActivity.h"
#include "../interfaces/simables/IAI.h"
#include "../Debug/Debugable.h"
#include "../misc/Timer.hpp"
#include "../../libs/support/utility/UStandard.h"
class PursuitFormation;
struct CopAndAngle; struct CopCountRecord;
struct _type_AIPursuers; struct _type_AIVector3List;
struct _type_AIFormationTargetList; struct _type_AICopContingent;
namespace Attrib { namespace Gen { class pursuitsupport; } }
class AIPursuit : public Sim::Activity, public IPursuit
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
{
    // Keep the debug subobject after the last registered interface.
    struct PursuitDebug : Debugable {} mDebug;
#else
    , public Debugable {
#endif
  public:


    struct FormationTarget {
        FormationTarget(const UMath::Vector3& o, const UMath::Vector3& ipo, const UCrc32& g);

        UMath::Vector3 Offset;
        UMath::Vector3 InPositionOffset;
        UCrc32 Goal;
    };


    struct CopContingent {
        CopContingent(UCrc32 t);

        UCrc32 mType;
        unsigned int mCount;
    };

    typedef UTL::Std::vector<IPursuitAI *, _type_AIPursuers> Pursuers;
    typedef UTL::Std::vector<UMath::Vector3, _type_AIVector3List> Vector3List;
    typedef UTL::Std::vector<AIPursuit::FormationTarget, _type_AIFormationTargetList> FormationTargetList;
    typedef UTL::Std::vector<AIPursuit::CopContingent, _type_AICopContingent> ContingentVector;

    static void* operator new(std::size_t size) noexcept;
    static void operator delete(void* memory, std::size_t size) noexcept;

    AIPursuit(Sim::Param params);
    ~AIPursuit();

    static Sim::IActivity *Construct(Sim::Param params);


    bool OnTask(HSIMTASK htask, float dT);


    bool IsTarget(AITarget *aitarget) const;


    AITarget *GetTarget() const;


    int GetNumCops() const ;


    const char *CopRequest();


    bool IsFinisherActive() const;


    float TimeToFinisherAttempt() const;


    float TimeUntilBusted() const;


    enum FormationType GetFormationType() const;


    void EndCurrentFormation();


    bool ShouldEnd() const;


    bool IsPerpBusted() const ;

    virtual void OnDebugDraw();


    bool AddVehicle(IVehicle *vehicle) ;


    bool RemoveVehicle(IVehicle *vehicle) ;


    int RequestRoadBlock();


    GroundSupportRequest *RequestGroundSupport();


    bool IsSupportVehicle(IVehicle *iv);


    bool ContingentHasActiveCops() const;


    void ClearGroundSupportRequest();


    void AddRoadBlock(IRoadBlock *roadblock);


    float GetPursuitDuration() const ;


    float GetEvadeLevel() const ;


    float GetCoolDownTimeRemaining() const ;


    float GetCoolDownTimeRequired() const ;


    float GetBackupETA() const ;


    bool IsPerpInSight() const ;


    bool IsPursuitBailed() const ;


    bool IsCollapseActive() const ;


    bool AttemptingToReAquire() const ;


    const UMath::Vector3 &GetLastKnownLocation() const ;


    IRoadBlock *GetRoadBlock() const ;



    IVehicle *GetNearestCopInRoadblock(float *distance) ;


    bool IsHeliInPursuit() const;


    bool IsPlayerPursuit() const;


    int GetNumCopsDestroyed() const ;


    void IncNumCopsDestroyed(IVehicle *ivehicle);


    int GetNumCopsDamaged() const ;


    void NotifyCopDamaged(IVehicle *ivehicle);


    int GetTotalNumCopsInvolved() const ;


    int GetNumCopsFullyEngaged() const ;


    void NotifyRoadblockDodged() ;


    void NotifyRoadblockDeployed() ;


    void NotifyPropertyDamaged(int cost) ;


    void NotifyTrafficCarHit() ;


    void NotifySpikeStripsDodged(int num) ;


    void NotifySpikeStripDeployed() ;


    void NotifyHeliSpikeStripDeployed(int num) ;


    void NotifyCopCarDeployed() ;


    void NotifySupportVehicleDeployed() ;


    int GetNumRoadblocksDodged() const ;


    int GetNumRoadblocksDeployed() const ;


    int GetValueOfPropertyDamaged() const ;


    int GetNumPropertyDamaged() const ;


    int GetNumTrafficCarsHit() const ;


    int GetNumSpikeStripsDodged() const ;


    int GetNumSpikeStripsDeployed() const ;


    int GetNumHeliSpikeStripDeployed() const ;


    int GetNumCopCarsDeployed() const ;


    int GetNumSupportVehiclesDeployed() const ;


    unsigned int CalcTotalCostToState() const;


    void AddVehicleToContingent(IVehicle *ivehicle);


    void BailPursuit();


    ePursuitStatus GetPursuitStatus() const ;


    float GetTimeToBackupSpawned() const ;


    bool PendingRoadBlockRequest() const ;


    int GetNumHeliSpawns() const ;


    int GetCopDestroyedBonusMultiplier() const ;


    int GetMostRecentCopDestroyedRepPoints() const ;


    UCrc32 GetMostRecentCopDestroyedType() const ;


    bool SkidHitEnabled() const;


    int GetNumCopsInWave() const ;


    int GetNumCopsRemainingInWave() const ;


    bool PursuitMeterCanShowBusted() const ;


    bool GetIsAJerk() const ;


    float GetMinDistanceToTarget() const ;


    void SpikesHit(IVehicleAI *ivai);


    void EndPursuitEnteringSafehouse();


    Attrib::Gen::pursuitlevels *GetPursuitLevelAttrib() const;



    bool GetEnterSafehouseOnDone() ;


    void LockInPursuitAttribs();
    void PcResetBustedTimer() ;



  protected:

    void OnAttached(IAttachable *pOther);


    void OnDetached(IAttachable *pOther);

  private:
    void InitFormation(int numCops);

    void AssignCopOffset(int cop, Pursuers &assignCopList, const UMath::Vector3 &pursuitOffset, const UMath::Vector3 &inPositionOffset,
                         const UCrc32 &ipg, bool information);

    void AssignChopperGoal(IPursuitAI *pursuitChopper);

    void EvenOutOffsets(Vector3List &copRelativePositions, FormationTargetList &formationOffsets);

    void AssignClosestOffsets(Vector3List &copRelativePositions, Pursuers &assignCopList, FormationTargetList &formationOffsets, bool information);

    void UpdateFormation(float dT);

    void UpdateOutOfFormationOffsets();

    bool IsAttemptingRoadBlock() const;

    void TrackVehicleCounts();

    void RemoveUnwantedVehicles();

    void FleeCopOfType(UCrc32 type, int fleecount);

    Attrib::Gen::pursuitsupport *GetPursuitSupportAttrib() const;

    bool SetupCollapse(const Pursuers &cops, int max_inner, float inner_radius, float outer_radius);

    void AssignCopsInCircle(CopAndAngle *copangles, int num, float radius, const UMath::Vector3 &front, const UMath::Vector3 &side);

    void GetAdjustedCopCounts(CopCountRecord *counts, int &numcounts);

    void UpdateJerk(float dt);

  private:
    HSIMTASK mSimulateTask;
    HSIMTASK mBustedTimerTask;
    IVehicle::List mIVehicleList;
    AITarget *mTarget;
    IVehicle *mNearestCopInRoadblock;
    float mDistanceToNearestCopInRoadblock;
    PursuitFormation *mFormation;
    IRoadBlock *mRoadBlock;
    ContingentVector mCopContingent;
    int mCurrentPursuitLevel;
    float mBaseHeat;
    float mMaximumHeat;
    float mHeatScale;
    bool mPcStatsEnabled; // Native full object+F0; original spelling unconfirmed.
    float mInFormationTimer;
    float mBreakerTimer;
    float mTotalPursuitTime;
    bool mCollapseActive;
    int mFormationAttemptCount;
    FormationType mActiveFormation;
    float mActiveFormationTime;
    float mRoadBlockTimer;
    float mSpawnCopTimer;
    float mSpawnHeliTimer;
    bool mDoTestForHeliSearch;
    bool mForceHeliSpawnNext;
    Timer mTimeSinceSetupSpeech;
    float mBustedTimer;
    float mBustedIncrement;
    float mBustedHUDTime;
    bool mIsPerpBusted;
    bool mIsPursuitBailed;
    float mCopDestroyedBonusTimer;
    int mCopDestroyedBonusMultiplier;
    int mMostRecentCopDestroyedRepPoints;
    UCrc32 mMostRecentCopDestroyedType;
    float mEvadeLevel;
    float mCoolDownTimeRemaining;
    float mCoolDownTimeRequired;
    float mPercentOfContingentEngaged;
    int mNumCopsFullyEngaged;
    float mPursuitMeter;
    bool mIsPerpInSight;
    UMath::Vector3 mLastKnownLocation;
    float mHiddenZoneTime;
    float mTimeSinceAnyCopSawPerp;
    bool mCoolDownMeterDisplayed;
    float mPursuitMeterModeTimer;
    int mRepPointsPerMinute;
    int mTotalCopsInvolved;
    int mCopsDestroyed;
    int mRepPointsFromCopsDisabled;
    int mNumCopsRequiredToEvade;
    int mNumCopsToTriggerBackupTime;
    int mNumFullyEngagedCopsEvaded;
    int mNumHeliSpawns;
    int mNumRoadblocksDodged;
    int mNumRoadblocksDeployed;
    int mNumCopsDamaged;
    int mNumCopsNeeded;


    enum eCrossState {
        CROSS_AVAILABLE = 0,
        CROSS_SPAWNED = 1,
        CROSS_DISABLED = 2,
    };

    eCrossState mCrossState;
    int mNumTrafficCarsHit;
    int mNumSpikeStripsDodged;
    bool mFastSpawnNext;
    int mPropertyDamageValue;
    int mPropertyDamageCount;
    int mNumSpikeStripsDeployed;
    int mNumHeliSpikeStripsDeployed;
    int mNumCopCarsDeployed;
    int mNumSupportVehiclesDeployed;
    int mNumSupportVehiclesActive;
    bool mNextRoadblockRequest;
    GroundSupportRequest mGroundSupportRequest;
    float mSupportCheckTimer;
    bool mSupportPriorityCheckDone;
    ePursuitStatus mPursuitStatus;
    float mBackupCountdownTimer;
    float mMinDistanceToTarget;
    UMath::Vector3 mJerkLagPosition;
    float mJerkLagDistance;
    float mJerkLagSpeed;
    bool mIsAJerk;
    int mNumRBCopsAdded;
    bool mEnterSafehouseOnDestruct;
};

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(AIPursuit) == 652, "Pursuit allocation size");
#endif
inline bool AIPursuit::IsPerpBusted() const
{
    return mIsPerpBusted;
}


inline bool AIPursuit::AddVehicle(IVehicle* vehicle)
{
    return Attach(vehicle);
}


inline bool AIPursuit::RemoveVehicle(IVehicle* vehicle)
{
    return Detach(vehicle);
}


inline float AIPursuit::GetPursuitDuration() const
{
    return mTotalPursuitTime;
}


inline float AIPursuit::GetEvadeLevel() const
{
    return mEvadeLevel;
}


inline float AIPursuit::GetCoolDownTimeRemaining() const
{
    return mCoolDownTimeRemaining;
}


inline float AIPursuit::GetCoolDownTimeRequired() const
{
    return mCoolDownTimeRequired - 7.0f;
}


inline float AIPursuit::GetBackupETA() const
{
    return mBackupCountdownTimer;
}


inline bool AIPursuit::IsPerpInSight() const
{
    return mIsPerpInSight;
}


inline bool AIPursuit::IsPursuitBailed() const
{
    return mIsPursuitBailed;
}


inline bool AIPursuit::IsCollapseActive() const
{
    return mCollapseActive;
}


inline bool AIPursuit::AttemptingToReAquire() const
{
    return !mIsPerpInSight && !mIsPerpBusted && !mIsPursuitBailed;
}


inline const UMath::Vector3& AIPursuit::GetLastKnownLocation() const
{
    return mLastKnownLocation;
}


inline IRoadBlock* AIPursuit::GetRoadBlock() const
{
    return mRoadBlock;
}


inline IVehicle* AIPursuit::GetNearestCopInRoadblock(float* distance)
{
    if (distance)
        *distance = mDistanceToNearestCopInRoadblock;
    return mNearestCopInRoadblock;
}


inline int AIPursuit::GetNumCopsDestroyed() const
{
    return mCopsDestroyed;
}


inline int AIPursuit::GetNumCopsDamaged() const
{
    return mNumCopsDamaged;
}


inline int AIPursuit::GetTotalNumCopsInvolved() const
{
    return mTotalCopsInvolved;
}


inline int AIPursuit::GetNumCopsFullyEngaged() const
{
    return mNumCopsFullyEngaged;
}


inline void AIPursuit::NotifyRoadblockDodged()
{
    ++mNumRoadblocksDodged;
}


inline void AIPursuit::NotifyRoadblockDeployed()
{
    ++mNumRoadblocksDeployed;
}


inline void AIPursuit::NotifyPropertyDamaged(int cost)
{
    mPropertyDamageValue += cost;
    ++mPropertyDamageCount;
}


inline void AIPursuit::NotifyTrafficCarHit()
{
    ++mNumTrafficCarsHit;
}


inline void AIPursuit::NotifySpikeStripsDodged(int num)
{
    mNumSpikeStripsDodged += num;
}


inline void AIPursuit::NotifySpikeStripDeployed()
{
    ++mNumSpikeStripsDeployed;
}


inline void AIPursuit::NotifyHeliSpikeStripDeployed(int num)
{
    mNumHeliSpikeStripsDeployed += num;
}


inline void AIPursuit::NotifyCopCarDeployed()
{
    ++mNumCopCarsDeployed;
}


inline void AIPursuit::NotifySupportVehicleDeployed()
{
    ++mNumSupportVehiclesDeployed;
}


inline int AIPursuit::GetNumRoadblocksDodged() const
{
    return mNumRoadblocksDodged;
}


inline int AIPursuit::GetNumRoadblocksDeployed() const
{
    return mNumRoadblocksDeployed;
}


inline int AIPursuit::GetValueOfPropertyDamaged() const
{
    return mPropertyDamageValue;
}


inline int AIPursuit::GetNumPropertyDamaged() const
{
    return mPropertyDamageCount;
}


inline int AIPursuit::GetNumTrafficCarsHit() const
{
    return mNumTrafficCarsHit;
}


inline int AIPursuit::GetNumSpikeStripsDodged() const
{
    return mNumSpikeStripsDodged;
}


inline int AIPursuit::GetNumSpikeStripsDeployed() const
{
    return mNumSpikeStripsDeployed;
}


inline int AIPursuit::GetNumHeliSpikeStripDeployed() const
{
    return mNumHeliSpikeStripsDeployed;
}


inline int AIPursuit::GetNumCopCarsDeployed() const
{
    return mNumCopCarsDeployed;
}


inline int AIPursuit::GetNumSupportVehiclesDeployed() const
{
    return mNumSupportVehiclesDeployed;
}


inline ePursuitStatus AIPursuit::GetPursuitStatus() const
{
    return mPursuitStatus;
}


inline float AIPursuit::GetTimeToBackupSpawned() const
{
    return mBackupCountdownTimer;
}


inline bool AIPursuit::PendingRoadBlockRequest() const
{
    return mNextRoadblockRequest;
}


inline int AIPursuit::GetNumHeliSpawns() const
{
    return mNumHeliSpawns;
}


inline int AIPursuit::GetCopDestroyedBonusMultiplier() const
{
    return mCopDestroyedBonusMultiplier;
}


inline int AIPursuit::GetMostRecentCopDestroyedRepPoints() const
{
    return mMostRecentCopDestroyedRepPoints;
}


inline UCrc32 AIPursuit::GetMostRecentCopDestroyedType() const
{
    return mMostRecentCopDestroyedType;
}


inline int AIPursuit::GetNumCopsInWave() const
{
    return mNumCopsRequiredToEvade;
}


inline bool AIPursuit::PursuitMeterCanShowBusted() const
{
    return !mCoolDownMeterDisplayed || mPursuitMeterModeTimer > 2.5f;
}


inline bool AIPursuit::GetIsAJerk() const
{
    return mIsAJerk;
}


inline float AIPursuit::GetMinDistanceToTarget() const
{
    return mMinDistanceToTarget;
}


inline bool AIPursuit::GetEnterSafehouseOnDone()
{
    return mEnterSafehouseOnDestruct;
}


inline int AIPursuit::GetNumCops() const
{
    return static_cast<int>(mIVehicleList.size());
}


inline int AIPursuit::GetNumCopsRemainingInWave() const
{
    int count = mNumCopsRequiredToEvade - mNumFullyEngagedCopsEvaded;
    return count < 1 ? 1 : count;
}
