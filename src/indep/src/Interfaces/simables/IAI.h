#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UCrc.h"
#include "../../AI/AIAvoidable.h"
#include "IVehicle.h"
class ISimable; class IVehicle; class WRoadNav; class AITarget;
class IPursuit; class IRoadBlock;
namespace Attrib { namespace Gen { class aivehicle; } }
enum eLaneSelection { SELECT_CENTER_LANE = 0, SELECT_CURRENT_LANE = 1, SELECT_VALID_LANE = 2 };
// Exact original virtual declarations; PC vtable layout remains an explicit gate.
class IVehicleAI : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
  protected:
    IVehicleAI(UTL::COM::Object* object);
    virtual ~IVehicleAI();
  private:
    IVehicleAI(const IVehicleAI&);
    IVehicleAI& operator=(const IVehicleAI&);
  public:

    virtual ISimable *GetSimable() const = 0;
    virtual IVehicle *GetVehicle() const = 0;
    virtual const struct AISplinePath *GetSplinePath() = 0;
    virtual void SetReverseOverride(float time) = 0;
    virtual bool GetReverseOverride() = 0;
    virtual unsigned int GetDriveFlags() const = 0;
    virtual void ClearDriveFlags() = 0;
    virtual void DoReverse() = 0;
    virtual void DoSteering() = 0;
    virtual void DoGasBrake() = 0;
    virtual void DoDriving(unsigned int flags) = 0;
    virtual void DoNOS() = 0;
    virtual float GetDriveSpeed() = 0;
    virtual void SetDriveSpeed(float driveSpeed) = 0;
    virtual void SetDriveTarget(const UMath::Vector3 &dest) = 0;
    virtual float GetLookAhead() = 0;
    virtual const UMath::Vector3 &GetDriveTarget() = 0;
    virtual WRoadNav *GetDriveToNav() = 0;
    virtual bool GetDrivableToDriveToNav() const = 0;
    virtual void ResetDriveToNav(eLaneSelection lane_selection) = 0;
    virtual bool ResetVehicleToRoadNav(WRoadNav *other_nav) = 0;
    virtual bool ResetVehicleToRoadNav(short segInd, char laneInd, float timeStep) = 0;
    virtual bool ResetVehicleToRoadPos(const UMath::Vector3 &position, const UMath::Vector3 &forwardVector) = 0;
    virtual float GetPathDistanceRemaining() = 0;
    virtual class AITarget *GetTarget() const = 0;
    virtual bool GetDrivableToTargetPos() const = 0;
    virtual const AvoidableList &GetAvoidableList() = 0;
    virtual void SetAvoidableRadius(float radius) = 0;
    virtual float GetTopSpeed() const = 0;
    virtual float GetAcceleration(float at) const = 0;
    virtual bool GetWorldAvoidanceInfo(float dT, UMath::Vector3 &leftCollNormal, UMath::Vector3 &rightCollNormal) const = 0;
    virtual WRoadNav *GetCollNav(const UMath::Vector3 &forwardVector, float predictTime) = 0;
    virtual float GetLastSpawnTime() = 0;
    virtual void SetSpawned() = 0;
    virtual void UnSpawn() = 0;
    virtual bool CanRespawn(bool respawnAvailable) = 0;
    virtual const Attrib::Gen::aivehicle &GetAttributes() const = 0;
    virtual void EnableSimplePhysics() = 0;
    virtual void DisableSimplePhysics() = 0;
    virtual IPursuit *GetPursuit() = 0;
    virtual IRoadBlock *GetRoadBlock() = 0;
    virtual const UMath::Vector3 &GetSeekAheadPosition() = 0;
    virtual const UMath::Vector3 &GetFarFuturePosition() = 0;
    virtual const UMath::Vector3 &GetFarFutureDirection() = 0;
    virtual WRoadNav *GetCurrentRoad() = 0;
    virtual WRoadNav *GetFutureRoad() = 0;
    virtual bool IsCurrentGoal(const UCrc32 &name) = 0;
    virtual UCrc32 &GetGoalName() = 0;
    virtual bool IsCurrentAction(const UCrc32 &name) = 0;
    virtual UCrc32 GetActionName() = 0;
    virtual float GetSkill() const = 0;
    virtual float GetShortcutSkill() const = 0;
    virtual float GetPercentRaceComplete() const = 0;
};


namespace Sound { enum SirenState; }
class IPursuitAI : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
  protected:
    IPursuitAI(UTL::COM::Object* object);
    virtual ~IPursuitAI();
  private:
    IPursuitAI(const IPursuitAI&);
    IPursuitAI& operator=(const IPursuitAI&);
  public:

    virtual void StartPatrol() = 0;
    virtual void StartRoadBlock() = 0;
    virtual void StartFlee() = 0;
    virtual void SetInPursuit(bool inPursuit) = 0;
    virtual bool GetInPursuit() = 0;
    virtual void StartPursuit(AITarget *target, ISimable *itargetSimable) = 0;
    virtual void DoInPositionGoal() = 0;
    virtual void EndPursuit() = 0;
    virtual AITarget *GetPursuitTarget() = 0;
    virtual bool StartSupportGoal() = 0;
    virtual AITarget *PursuitRequest() = 0;
    virtual void SetInFormation(bool inFormation) = 0;
    virtual bool GetInFormation() = 0;
    virtual void SetInPosition(bool inPosition) = 0;
    virtual bool GetInPosition() = 0;
    virtual void SetPursuitOffset(const UMath::Vector3 &offset) = 0;
    virtual const UMath::Vector3 &GetPursuitOffset() const = 0;
    virtual void SetInPositionGoal(const UCrc32 &ipg) = 0;
    virtual const UCrc32 &GetInPositionGoal() const = 0;
    virtual void SetInPositionOffset(const UMath::Vector3 &offset) = 0;
    virtual const UMath::Vector3 &GetInPositionOffset() const = 0;
    virtual void SetBreaker(bool breaker) = 0;
    virtual bool GetBreaker() = 0;
    virtual void SetChicken(bool chicken) = 0;
    virtual bool GetChicken() = 0;
    virtual void SetDamagedByPerp(bool damaged) = 0;
    virtual bool GetDamagedByPerp() = 0;
    virtual Sound::SirenState GetSirenState() const = 0;
    virtual float GetTimeSinceTargetSeen() const = 0;
    virtual void ZeroTimeSinceTargetSeen() = 0;
    virtual bool CanSeeTarget(AITarget *target) = 0;
    virtual const UCrc32 &GetSupportGoal() const = 0;
    virtual void SetSupportGoal(UCrc32 sg) = 0;
    virtual void SetWithinEngagementRadius() = 0;
    virtual bool WasWithinEngagementRadius() const = 0;
};

// Original names/types plus the actual PC reset operation before GetPursuitLevelAttrib.
// Native table00892770 +13C ->00433C30, with its complete body restored in R26.
enum FormationType { PIT=1, BOX_IN=2, ROLLING_BLOCK=3, FOLLOW=4, HELI_PURSUIT=5, HERD=6, STAGGER_FOLLOW=7 };
enum ePursuitStatus { PS_INITIAL_CHASE=0, PS_BACKUP_REQUESTED=1, PS_COOL_DOWN=2, PS_BUSTED=3, PS_EVADED=4 };
struct GroundSupportRequest;
namespace Attrib { namespace Gen { class pursuitlevels; } }
class IPursuit : public UTL::COM::IUnknown, public UTL::Collections::Listable<IPursuit, 8> {
  public:
    static void* _IHandle();
protected:
    IPursuit(UTL::COM::Object*);
    virtual ~IPursuit();
private:
    IPursuit(const IPursuit&);
    IPursuit& operator=(const IPursuit&);
public:

    virtual bool IsTarget(AITarget *aitarget) const = 0;
    virtual AITarget *GetTarget() const = 0;
    virtual int GetNumCops() const = 0;
    virtual int GetNumHeliSpawns() const = 0;
    virtual int GetNumCopsFullyEngaged() const = 0;
    virtual float GetPursuitDuration() const = 0;
    virtual float GetEvadeLevel() const = 0;
    virtual float GetCoolDownTimeRemaining() const = 0;
    virtual float GetCoolDownTimeRequired() const = 0;
    virtual bool IsPerpInSight() const = 0;
    virtual bool IsPursuitBailed() const = 0;
    virtual bool IsCollapseActive() const = 0;
    virtual bool AttemptingToReAquire() const = 0;
    virtual const UMath::Vector3 &GetLastKnownLocation() const = 0;
    virtual IRoadBlock *GetRoadBlock() const = 0;
    virtual IVehicle *GetNearestCopInRoadblock(float *distance) = 0;
    virtual GroundSupportRequest *RequestGroundSupport() = 0;
    virtual void ClearGroundSupportRequest() = 0;
    virtual bool IsSupportVehicle(IVehicle *iv) = 0;
    virtual const char *CopRequest() = 0;
    virtual bool PendingRoadBlockRequest() const = 0;
    virtual bool IsFinisherActive() const = 0;
    virtual float TimeToFinisherAttempt() const = 0;
    virtual float TimeUntilBusted() const = 0;
    virtual bool PursuitMeterCanShowBusted() const = 0;
    virtual FormationType GetFormationType() const = 0;
    virtual void EndCurrentFormation() = 0;
    virtual bool ShouldEnd() const = 0;
    virtual bool IsPerpBusted() const = 0;
    virtual bool AddVehicle(IVehicle *vehicle) = 0;
    virtual bool RemoveVehicle(IVehicle *vehicle) = 0;
    virtual void AddRoadBlock(IRoadBlock *roadblock) = 0;
    virtual int RequestRoadBlock() = 0;
    virtual bool IsHeliInPursuit() const = 0;
    virtual bool IsPlayerPursuit() const = 0;
    virtual bool ContingentHasActiveCops() const = 0;
    virtual int GetNumCopsDamaged() const = 0;
    virtual int GetNumCopsDestroyed() const = 0;
    virtual void IncNumCopsDestroyed(IVehicle *ivehicle) = 0;
    virtual int GetTotalNumCopsInvolved() const = 0;
    virtual int GetNumRoadblocksDodged() const = 0;
    virtual int GetNumRoadblocksDeployed() const = 0;
    virtual int GetValueOfPropertyDamaged() const = 0;
    virtual int GetNumPropertyDamaged() const = 0;
    virtual int GetNumTrafficCarsHit() const = 0;
    virtual int GetNumSpikeStripsDodged() const = 0;
    virtual int GetNumSpikeStripsDeployed() const = 0;
    virtual int GetNumHeliSpikeStripDeployed() const = 0;
    virtual int GetNumCopCarsDeployed() const = 0;
    virtual int GetNumSupportVehiclesDeployed() const = 0;
    virtual int GetNumCopsInWave() const = 0;
    virtual int GetNumCopsRemainingInWave() const = 0;
    virtual int GetCopDestroyedBonusMultiplier() const = 0;
    virtual int GetMostRecentCopDestroyedRepPoints() const = 0;
    virtual UCrc32 GetMostRecentCopDestroyedType() const = 0;
    virtual unsigned int CalcTotalCostToState() const = 0;
    virtual void AddVehicleToContingent(IVehicle *ivehicle) = 0;
    virtual void NotifyRoadblockDodged() = 0;
    virtual void NotifyRoadblockDeployed() = 0;
    virtual void NotifyCopDamaged(IVehicle *ivehicle) = 0;
    virtual void NotifyPropertyDamaged(int cost) = 0;
    virtual void NotifyTrafficCarHit() = 0;
    virtual void NotifySpikeStripsDodged(int num) = 0;
    virtual void NotifySpikeStripDeployed() = 0;
    virtual void NotifyHeliSpikeStripDeployed(int num) = 0;
    virtual void NotifyCopCarDeployed() = 0;
    virtual void NotifySupportVehicleDeployed() = 0;
    virtual void BailPursuit() = 0;
    virtual ePursuitStatus GetPursuitStatus() const = 0;
    virtual float GetTimeToBackupSpawned() const = 0;
    virtual bool SkidHitEnabled() const = 0;
    virtual float GetBackupETA() const = 0;
    virtual bool GetIsAJerk() const = 0;
    virtual float GetMinDistanceToTarget() const = 0;
    virtual void SpikesHit(IVehicleAI *ivai) = 0;
    virtual void EndPursuitEnteringSafehouse() = 0;
    virtual bool GetEnterSafehouseOnDone() = 0;
    virtual void LockInPursuitAttribs() = 0;
    virtual void PcResetBustedTimer() = 0;
    virtual Attrib::Gen::pursuitlevels *GetPursuitLevelAttrib() const = 0;
};

struct HeavySupport; struct LeaderSupport;
struct GroundSupportRequest {
    enum Status { NOT_ACTIVE=0, PENDING=1, ACTIVE=2 };
    GroundSupportRequest();
    ~GroundSupportRequest();
    void Reset();
    void Update(float dT);
    const HeavySupport* mHeavySupport;
    const LeaderSupport* mLeaderSupport;
    IVehicle::List mIVehicleList;
    UTL::Std::list<char*, _type_list> mVehicleGoals;
    float mSupportTimer;
    Status mSupportRequestStatus;
};

struct _type_IRoadBlockVehicles; struct _type_IRoadBlockSmackables;
#include "../simmodels/IPlaceableScenery.h"
class IRoadBlock : public UTL::COM::IUnknown, public UTL::Collections::Listable<IRoadBlock, 8> {
  public:
    static void* _IHandle();
protected:
    IRoadBlock(UTL::COM::Object*);
    virtual ~IRoadBlock();
private:
    IRoadBlock(const IRoadBlock&);
    IRoadBlock& operator=(const IRoadBlock&);
public:

    typedef UTL::Std::vector<IVehicle *, _type_IRoadBlockVehicles> Vehicles;
    typedef UTL::Std::vector<IPlaceableScenery *, _type_IRoadBlockSmackables> Smackables;

    virtual bool AddVehicle(IVehicle *vehicle) = 0;
    virtual void AddSmackable(IPlaceableScenery *smackable, bool isSpikeStrip) = 0;
    virtual bool RemoveVehicle(IVehicle *vehicle) = 0;
    virtual void ReleaseAllSmackables() = 0;
    virtual int GetNumCops() = 0;
    virtual void SetPursuit(IPursuit *pursuit) = 0;
    virtual IPursuit *GetPursuit() = 0;
    virtual void SetDodged(bool dodged) = 0;
    virtual bool GetDodged() = 0;
    virtual short GetNumCopsDamaged() = 0;
    virtual short GetNumCopsDestroyed() = 0;
    virtual void IncNumCopsDamaged() = 0;
    virtual void IncNumCopsDestroyed() = 0;
    virtual const UMath::Vector3 &GetRoadBlockCentre() = 0;
    virtual const UMath::Vector3 &GetRoadBlockDir() = 0;
    virtual void SetRoadBlockCentre(const UMath::Vector3 &centre, const UMath::Vector3 &dir) = 0;
    virtual float GetMinDistanceToTarget(float dT, float &distxz, IVehicle **minDistVehicle) = 0;
    virtual short GetNumSpikeStrips() = 0;
    virtual bool IsPerpCheating() const = 0;
    virtual const Vehicles &GetVehicles() const = 0;
    virtual const Smackables &GetSmackables() const = 0;
    virtual IVehicle *IsComprisedOf(HSIMABLE obj) = 0;
};

// Original collision listener declaration; original header placement awaits raw owner proof.
namespace Sim { namespace Collision {
struct Info;
class IListener {
public:
    virtual void OnCollision(const Info& cinfo) = 0;
};
}}

class GRacerInfo;
namespace Attrib { namespace Gen { class pursuitlevels; class pursuitsupport; class pursuitescalation; } }
class IPerpetrator : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
protected:
    IPerpetrator(UTL::COM::Object*);
    virtual ~IPerpetrator();
private:
    IPerpetrator(const IPerpetrator&);
    IPerpetrator& operator=(const IPerpetrator&);
public:


    static const int MaxiumumHeat = 10;

    virtual float GetHeat() const = 0;
    virtual void SetHeat(float heat) = 0;
    virtual Attrib::Gen::pursuitescalation *GetPursuitEscalationAttrib() = 0;
    virtual Attrib::Gen::pursuitlevels *GetPursuitLevelAttrib() = 0;
    virtual Attrib::Gen::pursuitsupport *GetPursuitSupportAttrib() = 0;
    virtual void AddCostToState(int cost) = 0;
    virtual int GetCostToState() const = 0;
    virtual void SetCostToState(int cts) = 0;
    virtual bool IsRacing() const = 0;
    virtual bool IsBeingPursued() const = 0;
    virtual bool IsHiddenFromCars() const = 0;
    virtual bool IsHiddenFromHelicopters() const = 0;
    virtual bool IsPartiallyHidden(float &HowHidden) const = 0;
    virtual void AddToPendingRepPointsFromCopDestruction(int amount) = 0;
    virtual void AddToPendingRepPointsNormal(int amount) = 0;
    virtual int GetPendingRepPointsNormal() const = 0;
    virtual int GetPendingRepPointsFromCopDestruction() const = 0;
    virtual void ClearPendingRepPoints() = 0;
    virtual void SetRacerInfo(GRacerInfo *info) = 0;
    virtual GRacerInfo *GetRacerInfo() const = 0;
    virtual float GetLastTrafficHitTime() const = 0;
    virtual void Set911CallTime(float time) = 0;
    virtual float Get911CallTime() const = 0;
};

class IHumanAI : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
protected:
    IHumanAI(UTL::COM::Object*);
    virtual ~IHumanAI();
private:
    IHumanAI(const IHumanAI&);
    IHumanAI& operator=(const IHumanAI&);
public:

    virtual void ChangeDragLanes(bool left) = 0;
    virtual bool IsPlayerSteering() = 0;
    virtual bool GetAiControl() = 0;
    virtual void SetAiControl(bool ai_control) = 0;
    virtual void SetWorldMoment(const UMath::Vector3 &position, float radius) = 0;
    virtual const UMath::Vector3 &GetWorldMomentPosition() = 0;
    virtual float GetWorldMomentRadius() = 0;
    virtual void ClearWorldMoment() = 0;
    virtual bool IsFacingWrongWay() const = 0;
};

// Original fields, raw FDR0 006F9458. Native PC payload is36 bytes;
// the PS2 type's48-byte size includes its platform tail alignment.
struct RacePreparationInfo
{
    UMath::Vector3 Position;
    float Speed;
    UMath::Vector3 Direction;
    float HeatLevel;
    unsigned int Flags;
};

class IRacer : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
protected:
    IRacer(UTL::COM::Object*);
    virtual ~IRacer();
private:
    IRacer(const IRacer&);
    IRacer& operator=(const IRacer&);
public:

    virtual void PrepareForRace(const RacePreparationInfo &rpi) = 0;
    // Actual PC slots08/0C in installed table8925B4; names are provisional.
    virtual void PcBeginRaceDriving(DriverStyle style) = 0;
    virtual void PcEndRaceDriving() = 0;
};

// Original IAI.h:825 declaration. PC 0x00423190 consumes a float argument
// in the StartDriving slot; this is a native signature variation from PS2.
class ITrafficAI : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void StartDriving(float) = 0;
protected:
    ITrafficAI(UTL::COM::Object*);
    virtual ~ITrafficAI();
private:
    ITrafficAI(const ITrafficAI&);
    ITrafficAI& operator=(const ITrafficAI&);
};


inline void* IVehicleAI::_IHandle() { return reinterpret_cast<void*>(&IVehicleAI::_IHandle); }


inline IVehicleAI::IVehicleAI(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IVehicleAI::~IVehicleAI() {}


inline void* IHumanAI::_IHandle() { return reinterpret_cast<void*>(&IHumanAI::_IHandle); }


inline IHumanAI::IHumanAI(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IHumanAI::~IHumanAI() {}


inline void* IPerpetrator::_IHandle() { return reinterpret_cast<void*>(&IPerpetrator::_IHandle); }


inline IPerpetrator::IPerpetrator(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IPerpetrator::~IPerpetrator() {}


inline void* IRacer::_IHandle() { return reinterpret_cast<void*>(&IRacer::_IHandle); }


inline IRacer::IRacer(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IRacer::~IRacer() {}


inline void* IPursuitAI::_IHandle() { return reinterpret_cast<void*>(&IPursuitAI::_IHandle); }


inline IPursuitAI::IPursuitAI(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IPursuitAI::~IPursuitAI() {}


inline void* ITrafficAI::_IHandle() { return reinterpret_cast<void*>(&ITrafficAI::_IHandle); }


inline ITrafficAI::ITrafficAI(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ITrafficAI::~ITrafficAI() {}


inline void* IPursuit::_IHandle() { return reinterpret_cast<void*>(&IPursuit::_IHandle); }


inline IPursuit::IPursuit(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IPursuit::~IPursuit() {}


inline void* IRoadBlock::_IHandle() { return reinterpret_cast<void*>(&IRoadBlock::_IHandle); }


inline IRoadBlock::IRoadBlock(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IRoadBlock::~IRoadBlock() {}
