#include "../../interfaces/simactivities/ICopMgr.h"
#include "../../Gameplay/GManager.h"
#include "../../Generated/attribsys/classes/pursuitsupport.h"
// Original raw AirSupport fields (FDR0 006F83C0); no implementation credit.
enum AirSupportStrategy;
struct AirSupport { AirSupportStrategy HeliStrategy; unsigned int Chance; float Duration; };
// Original raw16-byte record, FDR0 006F83FC.
enum HeavySupportStrategy { E_BRAKE=1,COORDINATED_E_BRAKE=2,RAM=3,HEAVY_ROADBLOCK=4 };
enum LeaderSupportStrategy { CROSS_FOLLOW=5,CROSS_BRAKE=6,CROSS_PLUS_V_BLOCK=7 };
struct HeavySupport {
    HeavySupportStrategy HeavyStrategy;
    unsigned int Chance;
    float Duration;
    unsigned int ChanceBigSUV;
};
struct LeaderSupport {
    LeaderSupportStrategy LeaderStrategy;
    unsigned int Chance;
    float Duration;
    unsigned int PriorityChance;
    float PriorityTime;
};

extern "C" float rsqrt(float);
#include "../AIPursuit.h"
#include "../AITarget.h"
#include "../../generated/attribsys/classes/pursuitlevels.h"
#include "../../../libs/support/utility/FastMem.h"
#include "../../Sim/SimTypes.h"
#include "../../Sim/Simulation.h"
#include "../../Math/SimRandom.h"

// Original shared VehicleClass cell, initialized by PVehicle.cpp (PC 00887430).
namespace VehicleClass { extern const UCrc32 CHOPPER; }

struct _type_PursuitFormationTargetOffsetList;
class PursuitFormation {
  public:
    
    
    struct TargetOffset {
        TargetOffset(const UMath::Vector3& targetOffset, const UMath::Vector3& inPositionOffset, int minTargets, UCrc32 ipg);

        ~TargetOffset() ;

        UMath::Vector3 mOffset;           
        UMath::Vector3 mInPositionOffset; 
        int mMinTargets;                  
        UCrc32 mInPositionGoal;           
    };

    
    
    struct TargetOffsetList : public UTL::Std::vector<PursuitFormation::TargetOffset, _type_PursuitFormationTargetOffsetList> {
        TargetOffsetList() ;

        ~TargetOffsetList() ;

      private:
        static void* operator new(std::size_t);
        static void operator delete(void*, std::size_t);
    };

    static void* operator new(std::size_t);
    static void operator delete(void*, std::size_t);

    PursuitFormation();

    virtual ~PursuitFormation();

    virtual void Update(float dT, IPursuit *pursuit) ;

    virtual float GetFinisherTolerance() ;

    virtual float GetFinisherTime() ;

    virtual float GetTimeToFinisher() ;

    void Reset();

    void SetMaxCops(unsigned int m) ;

    unsigned int GetMaxCops() ;

    void SetMinFinisherCops(unsigned int m) ;

    unsigned int GetMinFinisherCops() ;

    void SetHasFinisher(bool f) ;

    bool GetHasFinisher() ;

    void AddTargetOffset(const UMath::Vector3 &targetOffset, int minTargets, UCrc32 ipg, const UMath::Vector3 &inPositionOffset);

    TargetOffsetList &GetTargetOffsets() ;

  protected:
    unsigned int mMaxCops;           
    unsigned int mMinFinisherCops;   
    bool mHasFinisher;               
    TargetOffsetList mTargetOffsets; 
};


void AIPursuit::LockInPursuitAttribs()
{
    Attrib::Gen::pursuitlevels* ps = GetPursuitLevelAttrib();
    if (ps) {
        mNumCopsRequiredToEvade = ps->FullEngagementCopCount();
        mNumCopsToTriggerBackupTime = ps->NumCopsToTriggerBackup();
        mCoolDownTimeRequired = ps->evadetimeout();
        mNumFullyEngagedCopsEvaded = 0;
    }
}


unsigned int AIPursuit::CalcTotalCostToState() const
{
    unsigned int total = mCopsDestroyed * 5000;
    total += mNumHeliSpawns * 2000;
    total += mNumRoadblocksDeployed * 500;
    total += mNumCopsDamaged * 250;
    total += mNumTrafficCarsHit * 500;
    total += mNumSpikeStripsDeployed * 250;
    total += mNumHeliSpikeStripsDeployed * 225;
    total += mNumCopCarsDeployed * 250;
    total += mNumSupportVehiclesDeployed * 450;
    total += mPropertyDamageValue;
    return total;
}


FormationType AIPursuit::GetFormationType() const
{
    return mActiveFormation;
}


void AIPursuit::EndCurrentFormation()
{
    mActiveFormationTime = 0.0f;
    mBreakerTimer = -1.0f;
}


bool AIPursuit::IsPlayerPursuit() const
{
    return GetTarget() && GetTarget()->GetSimable() && GetTarget()->GetSimable()->GetPlayer();
}


bool AIPursuit::ShouldEnd() const
{
    if (!mTarget->IsValid() || mEvadeLevel >= 1.0f || mPursuitStatus == PS_EVADED)
        return true;
    if ((mIsPerpBusted || mIsPursuitBailed) && GetNumCops() == 0)
        return true;
    return false;
}


void AIPursuit::AddRoadBlock(IRoadBlock* roadblock)
{
    mRoadBlock = roadblock;
    Attach(roadblock);
    mNumRBCopsAdded = 0;
    if (mActiveFormation != FOLLOW && !IsFinisherActive())
        EndCurrentFormation();
}


AITarget* AIPursuit::GetTarget() const
{
    return mTarget;
}


bool AIPursuit::IsFinisherActive() const
{
    return mBreakerTimer >= 0.0f;
}


float AIPursuit::TimeToFinisherAttempt() const
{
    return mFormation->GetTimeToFinisher() - mInFormationTimer;
}


float AIPursuit::TimeUntilBusted() const
{
    if (mBustedTimer > 0.03f) {
        float rv = mBustedTimer * 0.2f;
        if (1.0f < rv)
            rv = 1.0f;
        return (1.0f - mPursuitMeter) * rv + mPursuitMeter;
    }
    if (mEvadeLevel >= 0.05f)
        return -1.0f;
    return mPursuitMeter;
}


void AIPursuit::OnDebugDraw()
{

}


void AIPursuit::EndPursuitEnteringSafehouse()
{
    mPursuitStatus = PS_EVADED;
    mEvadeLevel = 1.0f;
    mEnterSafehouseOnDestruct = true;
}


bool AIPursuit::IsTarget(AITarget* aitarget) const
{
    return mTarget->IsTarget(aitarget);
}


void AIPursuit::ClearGroundSupportRequest()
{
    mGroundSupportRequest.Reset();
}


void AIPursuit::SpikesHit(IVehicleAI* ivai)
{
    if (ivai && mNumRBCopsAdded == 0) {
        for (int i = 0; i < 3; ++i) {
            IRoadBlock* roadblock = GetRoadBlock();
            if (roadblock) {
                IVehicle* vehicle = 0;
                float distance;
                roadblock->GetMinDistanceToTarget(0.0f, distance, &vehicle);
                if (vehicle && roadblock->RemoveVehicle(vehicle)) {
                    AddVehicle(vehicle);
                    ++mNumRBCopsAdded;
                }
            }
        }
    }
}

// The formation implementations share the pursuit activity and its target lists.
class BoxInFormation : public PursuitFormation {
public:
    BoxInFormation(int num_targets, IPursuit* pursuit);
    virtual void Update(float dT, IPursuit* pursuit);
    virtual float GetFinisherTime();
private:
    void getPosition(int index, float scale, UMath::Vector3& position);
    float tightness;
    float finishertime;
};
class RollingBlockFormation : public PursuitFormation {
public:
    RollingBlockFormation(int num_targets, IPursuit* pursuit);
    virtual void Update(float dT, IPursuit* pursuit);
    virtual float GetFinisherTime();
private:
    void getPosition(int index, float scale, UMath::Vector3& position);
    static const int num_positions = 5;
    float tightness;
    float finishertime;
};
class PitFormation : public PursuitFormation {
public:
    PitFormation(int num_targets);
    virtual float GetTimeToFinisher();
    virtual float GetFinisherTolerance();
};


void PursuitFormation::Update(float dT , IPursuit* pursuit )
{

}


float PursuitFormation::GetFinisherTolerance()
{
    return 1.0f;
}


float PursuitFormation::GetFinisherTime()
{
    return 2.0f;
}


float PursuitFormation::GetTimeToFinisher()
{
    return 4.0f;
}


float BoxInFormation::GetFinisherTime()
{
    return finishertime;
}


float RollingBlockFormation::GetFinisherTime()
{
    return finishertime;
}


float PitFormation::GetTimeToFinisher()
{
    return 1.2f;
}


float PitFormation::GetFinisherTolerance()
{
    return 0.5f;
}


void BoxInFormation::Update(float dT , IPursuit* pursuit)
{
    float finisher = pursuit->TimeToFinisherAttempt() / GetTimeToFinisher();
    float ftight = (tightness + 1.0f) * 0.2f;
    float scale = finisher * ftight + (1.0f - ftight);
    for (int i = 0; i < 4; ++i) {
        UMath::Vector3 position;
        getPosition(i, scale, position);
        mTargetOffsets[i].mOffset = position;
    }
}


void RollingBlockFormation::Update(float dT , IPursuit* pursuit)
{
    float finisher = pursuit->TimeToFinisherAttempt() / GetTimeToFinisher();
    float ftight = tightness * 0.4f;
    float scale = finisher * ftight + (1.0f - ftight);
    for (int i = 0; i < num_positions; ++i) {
        UMath::Vector3 position;
        getPosition(i, scale, position);
        mTargetOffsets[i].mOffset = position;
    }
}


void PursuitFormation::SetMaxCops(unsigned int m)
{
    mMaxCops = m;
}


void PursuitFormation::SetMinFinisherCops(unsigned int m)
{
    mMinFinisherCops = m;
}


void PursuitFormation::SetHasFinisher(bool f)
{
    mHasFinisher = f;
}


bool PursuitFormation::GetHasFinisher()
{
    return mHasFinisher;
}


unsigned int PursuitFormation::GetMinFinisherCops()
{
    return mMinFinisherCops;
}


PursuitFormation::TargetOffsetList& PursuitFormation::GetTargetOffsets()
{
    return mTargetOffsets;
}


void* PursuitFormation::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}


void PursuitFormation::operator delete(void* memory, std::size_t size)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}


void GroundSupportRequest::Update(float dT)
{
    if (mSupportRequestStatus != NOT_ACTIVE) {
        mSupportTimer -= dT;
        if (mSupportTimer < 0.0f)
            Reset();
    }
}


void AIPursuit::BailPursuit()
{
    mIsPursuitBailed = true;
    ICopMgr::Get()->PursuitIsEvaded(this);
}


void AIPursuit::NotifyCopDamaged(IVehicle* ivehicle)
{
    if (mPcStatsEnabled)
    {
        ++mNumCopsDamaged;
        if (mRoadBlock && mRoadBlock->IsComprisedOf(
            ivehicle->GetSimable()->GetOwnerHandle()))
            mRoadBlock->IncNumCopsDamaged();
        GManager::Get().IncValue("cops_damaged");
    }
}


#pragma inline_depth(1)
bool AIPursuit::SkidHitEnabled() const
{
    Attrib::Gen::pursuitsupport* ps = GetPursuitSupportAttrib();
    for (int i = 0; i < static_cast<int>(ps->Num_AirSupportOptions()); ++i)
        if (ps->AirSupportOptions(static_cast<unsigned int>(i)).HeliStrategy == static_cast<AirSupportStrategy>(2))
            return true;
    return false;
}
#pragma inline_depth()


void AIPursuit::UpdateJerk(float dt)
{
    if (!mTarget->IsValid()) return;
    float jerklerp = dt * 0.1f;
    const UMath::Vector3& targetPosition = mTarget->GetPosition();
    mJerkLagPosition.x += (targetPosition.x - mJerkLagPosition.x) * jerklerp;
    mJerkLagPosition.y += (targetPosition.y - mJerkLagPosition.y) * jerklerp;
    mJerkLagPosition.z += (targetPosition.z - mJerkLagPosition.z) * jerklerp;
    float dx = targetPosition.x - mJerkLagPosition.x;
    float dy = targetPosition.y - mJerkLagPosition.y;
    float dz = targetPosition.z - mJerkLagPosition.z;
    float result = rsqrt((dz * dz + dx * dx) + dy * dy);
    mJerkLagDistance += (result - mJerkLagDistance) * jerklerp;
    mJerkLagSpeed += ((mTarget->GetSpeed() - mJerkLagSpeed) * jerklerp) * 0.5f;
    float jerkfactor = mJerkLagDistance > 0.01f ? (mJerkLagSpeed / mJerkLagDistance) * 10.0f : 0.0f;
    if (mIsAJerk)
    {
        if (jerkfactor <= 1.75f) mIsAJerk = false;
    }
    else if (jerkfactor >= 3.0f) mIsAJerk = true;
}

void AIPursuit::TrackVehicleCounts()
{
    int copCarCount = 0;
    int chopperCount = 0;
    for (IVehicle** vehicleIter = mIVehicleList.begin(); vehicleIter != mIVehicleList.end(); ++vehicleIter) {
        IVehicle* ivehicle = *vehicleIter;
        if (ivehicle->GetVehicleClass().GetValue() == VehicleClass::CHOPPER.GetValue()) ++chopperCount;
        else ++copCarCount;
    }
    if (GManager::Exists() && mPcStatsEnabled) {
        GManager::Get().TrackValue("cops_in_pursuit", static_cast<float>(copCarCount));
        GManager::Get().TrackValue("helis_in_pursuit", static_cast<float>(chopperCount));
    }
}

bool AIPursuit::ContingentHasActiveCops() const
{
    for (ContingentVector::const_iterator j = mCopContingent.begin(); j != mCopContingent.end(); ++j)
        if (j->mCount != 0) return true;
    return false;
}

bool AIPursuit::IsHeliInPursuit() const
{
    for (IVehicle* const* iter = mIVehicleList.begin(); iter != mIVehicleList.end(); ++iter) {
        IVehicle* ivehicle = *iter;
        if (ivehicle->GetVehicleClass().GetValue() == VehicleClass::CHOPPER.GetValue()) return true;
    }
    return false;
}

bool AIPursuit::IsAttemptingRoadBlock() const
{
    return mRoadBlock != 0;
}


// Original CPP-local type, FDR0 007C27B8; native qsort stride12.
struct CopAndAngle {
    CopAndAngle(IPursuitAI*,float,float);
    IPursuitAI* cop;
    float angle;
    float distance;
};

// PC 0040AB70. Equal and unordered angles both produce -1.
int CopAndAngleSortPredicate(const void* l,const void* r)
{
    return static_cast<const CopAndAngle*>(l)->angle>
           static_cast<const CopAndAngle*>(r)->angle ? 1 : -1;
}

// Original lifecycle; Reset releases the complete current target buffer.
PursuitFormation::PursuitFormation()
    : mMaxCops(0), mMinFinisherCops(1), mHasFinisher(false)
{
    Reset();
}
PursuitFormation::~PursuitFormation()
{
    Reset();
}

Attrib::Gen::pursuitlevels* AIPursuit::GetPursuitLevelAttrib() const
{
    Attrib::Gen::pursuitlevels* result=0;
    if(GetTarget())
    {
        ISimable* simable=GetTarget()->GetSimable();
        if(simable)
        {
            IPerpetrator* perp;
            if(simable->PcQueryInterface(&perp)) result=perp->GetPursuitLevelAttrib();
        }
    }
    return result;
}

Attrib::Gen::pursuitsupport* AIPursuit::GetPursuitSupportAttrib() const
{
    Attrib::Gen::pursuitsupport* result=0;
    if(GetTarget())
    {
        ISimable* simable=GetTarget()->GetSimable();
        if(simable)
        {
            IPerpetrator* perp;
            if(simable->PcQueryInterface(&perp)) result=perp->GetPursuitSupportAttrib();
        }
    }
    return result;
}

bool AIPursuit::IsSupportVehicle(IVehicle* vehicle)
{
    IPursuitAI* pursuit=vehicle->PcQueryInterface<IPursuitAI>();
    if(!pursuit) return false;
    const UCrc32& goal=pursuit->GetSupportGoal();
    const UCrc32 empty(static_cast<const char*>(0));
    return goal.GetValue()!=empty.GetValue();
}

#include "../../interfaces/simables/IVehicle.h"

void AIPursuit::AddVehicleToContingent(IVehicle* vehicle)
{
    const UCrc32 type(vehicle->GetVehicleName());
    for(ContingentVector::iterator it=mCopContingent.begin();it!=mCopContingent.end();++it) {
        if(it->mType.GetValue()==type.GetValue()) {
            ++it->mCount;
            return;
        }
    }
    mCopContingent.push_back(CopContingent(type));
}

void AIPursuit::AssignChopperGoal(IPursuitAI* pursuitChopper)
{
    if(mRoadBlock) return;
    IVehicleAI* ai=pursuitChopper->PcQueryInterface<IVehicleAI>();
    if(ai->IsCurrentGoal(UCrc32("AIGoalHeliExit"))) return;
    pursuitChopper->SetInPositionGoal(UCrc32("AIGoalHeliPursuit"));
    pursuitChopper->SetInFormation(true);
    if(!ai->IsCurrentGoal(pursuitChopper->GetInPositionGoal()))
        pursuitChopper->DoInPositionGoal();
}

Attrib::Gen::pursuitlevels* GetGlobalPursuitLevelAttrib()
{
    Attrib::Gen::pursuitlevels* result=0;
    for(IVehicle* const* it=IVehicle::GetList(VEHICLE_PLAYERS).begin();
        it!=IVehicle::GetList(VEHICLE_PLAYERS).end();++it) {
        IVehicle* vehicle=*it;
        IPerpetrator* perp;
        vehicle->PcQueryInterface<IPerpetrator>(&perp);
        if(!perp) continue;
        IVehicleAI* ai;
        vehicle->PcQueryInterface<IVehicleAI>(&ai);
        if(!ai) continue;
        const bool inPursuit=ai->GetPursuit()!=0;
        if(!result || inPursuit) {
            result=perp->GetPursuitLevelAttrib();
            if(inPursuit) return result;
        }
    }
    for(IVehicle* const* it=IVehicle::GetList(VEHICLE_RACERS).begin();
        it!=IVehicle::GetList(VEHICLE_RACERS).end();++it) {
        IVehicle* vehicle=*it;
        const DriverClass driver=vehicle->GetDriverClass();
        if(driver==DRIVER_HUMAN || driver==DRIVER_REMOTE) continue;
        IPerpetrator* perp;
        vehicle->PcQueryInterface<IPerpetrator>(&perp);
        if(!perp) continue;
        IVehicleAI* ai;
        vehicle->PcQueryInterface<IVehicleAI>(&ai);
        if(!ai) continue;
        const bool inPursuit=ai->GetPursuit()!=0;
        if(!result || inPursuit) {
            result=perp->GetPursuitLevelAttrib();
            if(inPursuit) return result;
        }
    }
    return result;
}

bool IsValidPursuitCarName(const char* name)
{
    Attrib::Gen::pursuitlevels* levels=GetGlobalPursuitLevelAttrib();
    if(!levels) return false;
    const UCrc32 type(name);
    for(unsigned int index=0;index<levels->Num_cops();++index) {
        const char* copName=levels->cops(index).CopType.GetString();
        if(type.GetValue()==UCrc32(copName).GetValue()) return true;
    }
    return false;
}

void BoxInFormation::getPosition(int index,float scale,UMath::Vector3& position)
{
    static const float pcBasePositions[4][3]={
        {0.0f, 0.0f, 14.0f},
        {-3.5f, 0.0f, 0.0f},
        {3.5f, 0.0f, 0.0f},
        {0.0f, 0.0f, -7.5f}
    };
    const float* base=pcBasePositions[index];
    position.x=scale*base[0];
    position.y=scale*base[1];
    position.z=scale*base[2];
}

void RollingBlockFormation::getPosition(int index,float scale,UMath::Vector3& position)
{
    static const float pcBasePositions[5][3]={
        {0.0f, 0.0f, 14.0f},
        {-2.5f, 0.0f, 14.0f},
        {2.5f, 0.0f, 14.0f},
        {-5.0f, 0.0f, 14.0f},
        {5.0f, 0.0f, 14.0f}
    };
    const float* base=pcBasePositions[index];
    position.x=scale*base[0];
    position.y=scale*base[1];
    position.z=scale*base[2];
}

void GroundSupportRequest::Reset()
{
    const bool bAddToContingent=!(mSupportRequestStatus==ACTIVE && mHeavySupport && static_cast<int>(mHeavySupport->HeavyStrategy)==4);
    mSupportRequestStatus=NOT_ACTIVE;
    mHeavySupport=0;
    mLeaderSupport=0;
    mSupportTimer=0.0f;
    if(bAddToContingent)
    {
        for(IVehicle** iter=mIVehicleList.begin();iter!=mIVehicleList.end();++iter)
        {
            IVehicle* iv=*iter;
            IPursuitAI* ip=iv->PcQueryInterface<IPursuitAI>();
            if(!ip) continue;
            ip->SetSupportGoal(UCrc32(static_cast<const char*>(0)));
            if(iv->IsActive())
            {
                IPursuit* pursuit=ip->PcQueryInterface<IVehicleAI>()->GetPursuit();
                if(pursuit) pursuit->AddVehicleToContingent(iv);
            }
        }
    }
    mIVehicleList.clear();
}

// Original static UCrc32, PC initializer008847C0..008847D3.
static UCrc32 heliHash1("copheli");

const char* GetRandomValidCopCar()
{
    Attrib::Gen::pursuitlevels* pursuitlevels=GetGlobalPursuitLevelAttrib();
    if(!pursuitlevels) return 0;
    unsigned int totalRequested=0;
    for(unsigned int i=0;i<pursuitlevels->Num_cops();++i)
    {
        const CopCountRecord& record=pursuitlevels->cops(i);
        if(UCrc32(record.CopType.GetString()).GetValue()!=heliHash1.GetValue())
            totalRequested+=record.Count;
    }
    int rand=Sim::GetRandom()._SimRandom_IntRange(static_cast<int>(totalRequested));
    for(unsigned int i=0;i<pursuitlevels->Num_cops();++i)
    {
        const CopCountRecord& record=pursuitlevels->cops(i);
        if(UCrc32(record.CopType.GetString()).GetValue()==heliHash1.GetValue()) continue;
        rand=static_cast<int>(static_cast<unsigned int>(rand)-record.Count);
        if(rand<0) return record.CopType.GetString();
    }
    return 0;
}


// Native00433C30..00433C3B. Same field as TimeUntilBusted0040AEC0.
void AIPursuit::PcResetBustedTimer()
{
    mBustedTimer=0.0f;
}

// Complete pursuit formation storage and contingent initialization.
PursuitFormation::TargetOffsetList::TargetOffsetList() {}
PursuitFormation::TargetOffsetList::~TargetOffsetList() {}
PursuitFormation::TargetOffset::~TargetOffset() {}
PursuitFormation::TargetOffset::TargetOffset(const UMath::Vector3& offset,const UMath::Vector3& inPositionOffset,int minimumTargets,UCrc32 goal)
    : mOffset(offset),mInPositionOffset(inPositionOffset),mMinTargets(minimumTargets),mInPositionGoal(goal) {}
void PursuitFormation::Reset()
{
    TargetOffsetList empty;
    mTargetOffsets.swap(empty);
}
AIPursuit::CopContingent::CopContingent(UCrc32 type) : mType(type),mCount(1) {}
static_assert(sizeof(PursuitFormation::TargetOffset)==32,"Native formation target stride");
static_assert(sizeof(PursuitFormation::TargetOffsetList)==16,"Native complete embedded target vector");

#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../Gameplay/GInfractionManager.h"
#include "../../frontend/MenuScreens/Ingame/FEPkg_PostRace.hpp"
#include "../../Camera/CameraAI.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../Generated/AttribSys/classes/aivehicle.h"

GroundSupportRequest::GroundSupportRequest()
    : mHeavySupport(0), mLeaderSupport(0), mSupportTimer(0.0f), mSupportRequestStatus(NOT_ACTIVE)
{
}

GroundSupportRequest::~GroundSupportRequest()
{
    Reset();
}

void* AIPursuit::operator new(std::size_t size) noexcept
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

void AIPursuit::operator delete(void* memory, std::size_t size) noexcept
{
    if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

Sim::IActivity* AIPursuit::Construct(Sim::Param params)
{
    return new AIPursuit(params);
}

Sim::IActivity::Prototype _AIPursuit(UCrc32("AIPursuit"), &AIPursuit::Construct);

AIPursuit::AIPursuit(Sim::Param)
    : Sim::Activity(1), IPursuit(this), mTarget(0), mFormation(0), mRoadBlock(0),
      mBustedTimer(0.0f), mBustedIncrement(0.0f), mBustedHUDTime(0.0f), mIsPerpBusted(false),
      mIsPursuitBailed(false), mMostRecentCopDestroyedType(0u), mEvadeLevel(0.0f),
      mCoolDownTimeRemaining(0.0f), mCoolDownTimeRequired(60.0f), mPercentOfContingentEngaged(0.0f),
      mNumCopsFullyEngaged(0), mPursuitMeter(0.0f), mIsPerpInSight(true), mHiddenZoneTime(0.0f),
      mTimeSinceAnyCopSawPerp(-5.0f), mRepPointsPerMinute(0), mTotalCopsInvolved(0),
      mCopsDestroyed(0), mNumCopsRequiredToEvade(0), mNumCopsToTriggerBackupTime(0),
      mNumFullyEngagedCopsEvaded(0), mNumHeliSpawns(0), mNumRoadblocksDodged(0),
      mNumRoadblocksDeployed(0), mNumCopsDamaged(0), mNumCopsNeeded(0), mCrossState(CROSS_AVAILABLE),
      mNumTrafficCarsHit(0), mNumSpikeStripsDodged(0), mFastSpawnNext(false),
      mPropertyDamageValue(0), mPropertyDamageCount(0), mNumSpikeStripsDeployed(0),
      mNumHeliSpikeStripsDeployed(0), mNumCopCarsDeployed(0), mNumSupportVehiclesDeployed(0),
      mNumSupportVehiclesActive(0), mNextRoadblockRequest(false), mPursuitStatus(PS_INITIAL_CHASE),
      mBackupCountdownTimer(0.0f), mEnterSafehouseOnDestruct(false)
{
    mSimulateTask = AddTask(UCrc32("AIPursuit"), 0.25f, 0.0f, Sim::TASK_FRAME_VARIABLE);
    mBustedTimerTask = AddTask(UCrc32("AIPursuit"), 1.0f, 0.0f, Sim::TASK_FRAME_VARIABLE);
    Sim::ProfileTask(mSimulateTask, "AIPursuit");
    mIVehicleList.clear();
    mIVehicleList.reserve(20);
    mRoadBlockTimer = 0.0f;
    mDistanceToNearestCopInRoadblock = 0.0f;
    mNearestCopInRoadblock = 0;
    mTarget = new AITarget(0);
    mTarget->Clear();
    mLastKnownLocation = UMath::Vector3::kZero;
    mInFormationTimer = 0.0f;
    mBreakerTimer = -1.0f;
    mTotalPursuitTime = 0.0f;
    mCollapseActive = false;
    mFormationAttemptCount = 0;
    mCopContingent.reserve(5);
    mPcStatsEnabled = false;

    GRaceStatus& status = GRaceStatus::Get();
    GRaceParameters* race = status.GetRaceParameters();
    if (race && static_cast<int>(status.GetRaceContext()) == 2) {
        if (race->PcUsesArrestSpeechCellCallRule()) {
            mMaximumHeat = 6.0f;
            mBaseHeat = 6.0f;
        } else {
            mBaseHeat = status.GetBinBaseHeat();
            mMaximumHeat = status.GetBinMaxHeat();
        }
    } else if (static_cast<int>(status.GetRaceContext()) == 0 &&
               (!race || static_cast<int>(race->GetRaceType()) != 8)) {
        mBaseHeat = 1.0f;
        mMaximumHeat = 5.0f;
    } else {
        mBaseHeat = status.GetBinBaseHeat();
        mMaximumHeat = status.GetBinMaxHeat();
        mHeatScale = status.GetBinHeatScale();
        if (race && race->GetUseWorldHeatInRace()) {
            mBaseHeat = race->GetForceHeatLevel();
            mMaximumHeat = race->GetMaxRaceHeatLevel();
            mHeatScale = 1.0f;
        } else if (race && race->GetMaxHeatLevel() < mMaximumHeat) {
            mMaximumHeat = race->GetMaxHeatLevel();
        }
    }

    mCurrentPursuitLevel = 0;
    mActiveFormationTime = 0.0f;
    mActiveFormation = STAGGER_FOLLOW;
    InitFormation(0);
    mSpawnCopTimer = 0.0f;
    mSpawnHeliTimer = 10.0f;
    mDoTestForHeliSearch = false;
    mForceHeliSpawnNext = false;
    mCopDestroyedBonusTimer = 0.0f;
    mCopDestroyedBonusMultiplier = 1;
    mMostRecentCopDestroyedRepPoints = 0;
    mMostRecentCopDestroyedType = UCrc32(static_cast<const char*>(0));
    mCoolDownMeterDisplayed = false;
    mPursuitMeterModeTimer = 0.0f;
    mSupportCheckTimer = 10.0f;
    mSupportPriorityCheckDone = false;
    mGroundSupportRequest.Reset();
    mJerkLagPosition = UMath::Vector3::kZero;
    mJerkLagSpeed = 0.0f;
    mIsAJerk = false;
    mNumRBCopsAdded = 0;
    mJerkLagDistance = 1000.0f;
    mMinDistanceToTarget = 100000.0f;
}

AIPursuit::~AIPursuit()
{
    DetachAll();
    RemoveTask(mSimulateTask);
    RemoveTask(mBustedTimerTask);
    delete mFormation;
    delete mTarget;
}

void AIPursuit::OnAttached(IAttachable* other)
{
    IVehicle* vehicle = other->PcQueryInterface<IVehicle>();
    if (vehicle) {
        if (IPerpetrator* perp = vehicle->PcQueryInterface<IPerpetrator>()) {
            mTarget->Aquire(vehicle->GetSimable());
            mJerkLagPosition = mTarget->GetPosition();
            if (IsPlayerPursuit()) {
                CameraAI::MaybeDoPursuitCam(vehicle);
                PostRacePursuitScreen::GetPursuitData().ClearData();
                GInfractionManager::Get().ClearInfractions();
                GManager::Get().NotifyPursuitStarted();
            }
            float heat = perp->GetHeat();
            if (heat < mBaseHeat) heat = mBaseHeat;
            perp->SetHeat(heat);
            perp->ClearPendingRepPoints();
        } else if (IPursuitAI* ai = vehicle->PcQueryInterface<IPursuitAI>()) {
            mIVehicleList.push_back(vehicle);
            Attrib::Gen::pursuitlevels* level = GetPursuitLevelAttrib();
            if (!level) mSpawnCopTimer = 0.0f;
            else if (mTotalCopsInvolved < 3 && mPursuitStatus != PS_COOL_DOWN)
                mSpawnCopTimer = level->TimeBetweenFirstFourSpawn();
            else {
                mSpawnCopTimer = level->TimeBetweenCopSpawn();
                if (mNumCopsNeeded > 2) {
                    if (mFastSpawnNext) mSpawnCopTimer = 0.2f;
                    mFastSpawnNext = !mFastSpawnNext;
                }
            }
            ++mTotalCopsInvolved;
            const UCrc32 cross("copcross"), suv("copsuv"), light("copsuvl"), hench("copsporthench");
            const unsigned int type = stringhash32(vehicle->GetVehicleName());
            if (type == suv.GetValue() || type == light.GetValue() ||
                type == cross.GetValue() || type == hench.GetValue()) {
                ++mNumSupportVehiclesDeployed;
                if (type == cross.GetValue()) mCrossState = CROSS_SPAWNED;
            } else if (vehicle->GetVehicleClass().GetValue() == VehicleClass::CHOPPER.GetValue()) {
                ++mNumHeliSpawns;
                mForceHeliSpawnNext = false;
            } else ++mNumCopCarsDeployed;
            GManager::Get().TrackValue("total_cops_in_pursuit", static_cast<float>(mTotalCopsInvolved));
            ISimable* simable = mTarget->GetSimable();
            IPerpetrator* target = simable ? simable->PcQueryInterface<IPerpetrator>() : 0;
            if (target && !mRepPointsPerMinute) {
                target->GetHeat();
                if (level) mRepPointsPerMinute = level->RepPointsPerMinute();
            }
            ai->StartPursuit(mTarget, 0);
            if (IsSupportVehicle(vehicle)) {
                ai->StartSupportGoal();
                ++mNumSupportVehiclesActive;
            }
            AddVehicleToContingent(vehicle);
        }
    }
    TrackVehicleCounts();
}

void AIPursuit::OnDetached(IAttachable* other)
{
    if (PcCompareCOMIdentity(other, mRoadBlock)) {
        mRoadBlock = 0;
    } else if (GetTarget()->IsValid() && PcCompareCOMIdentity(GetTarget()->GetSimable(), other)) {
        ISimable* player = IPlayer::First(PLAYER_LOCAL)->GetSimable();
        for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
            IVehicle* vehicle = *vehicleIt;
            vehicle->GetAIVehiclePtr()->GetTarget()->Aquire(player);
        }
        mTarget->Clear();
    } else if (IVehicle* vehicle = other->PcQueryInterface<IVehicle>()) {
        const bool cross = stringhash32(vehicle->GetVehicleName()) == stringhash32("copcross");
        if (vehicle->IsDestroyed()) {
            IncNumCopsDestroyed(vehicle);
            if (cross) mCrossState = CROSS_DISABLED;
        } else if (cross) mCrossState = CROSS_AVAILABLE;
        if (vehicle->PcQueryInterface<IAIHelicopter>()) {
            if (Attrib::Gen::pursuitlevels* level = GetPursuitLevelAttrib())
                mSpawnHeliTimer = level->TimeBetweenHeliActive();
        }
        for (IVehicle** iter = mIVehicleList.begin(); iter != mIVehicleList.end(); ++iter) {
            if (*iter != vehicle) continue;
            const bool support = IsSupportVehicle(vehicle);
            if (support && --mNumSupportVehiclesActive == 0) mGroundSupportRequest.Reset();
            mIVehicleList.erase(iter);
            if (IPursuitAI* ai = vehicle->PcQueryInterface<IPursuitAI>()) {
                if (ai->WasWithinEngagementRadius() && !support && mPcStatsEnabled)
                    ++mNumFullyEngagedCopsEvaded;
                ai->EndPursuit();
            }
            const unsigned int type = stringhash32(vehicle->GetVehicleName());
            for (ContingentVector::iterator entryIt=mCopContingent.begin(), entryEnd=mCopContingent.end(); entryIt!=entryEnd; ++entryIt) {
                CopContingent& entry = *entryIt;
                if (entry.mType.GetValue() == type) {
                    --entry.mCount;
                    break;
                }
            }
            break;
        }
    }
    TrackVehicleCounts();
}

void AIPursuit::IncNumCopsDestroyed(IVehicle* vehicle)
{
    if (!mPcStatsEnabled) return;
    if (IVehicleAI* ai = vehicle->GetAIVehiclePtr()) {
        mMostRecentCopDestroyedRepPoints = ai->GetAttributes().RepPointsForDestroying(mCurrentPursuitLevel);
        mMostRecentCopDestroyedType = UCrc32(vehicle->GetVehicleName());
        if (mCopDestroyedBonusTimer > 0.0f) {
            if (mCopDestroyedBonusMultiplier < 3) ++mCopDestroyedBonusMultiplier;
        } else {
            mCopDestroyedBonusTimer = 0.0f;
            mCopDestroyedBonusMultiplier = 1;
        }
        const int points = mMostRecentCopDestroyedRepPoints * mCopDestroyedBonusMultiplier;
        if (Attrib::Gen::pursuitlevels* level = GetPursuitLevelAttrib())
            mCopDestroyedBonusTimer = level->DestroyCopBonusTime();
        if (ISimable* simable = mTarget->GetSimable()) {
            if (IPerpetrator* perp = simable->PcQueryInterface<IPerpetrator>())
                perp->AddToPendingRepPointsFromCopDestruction(points);
        }
    }
    if (mRoadBlock && mRoadBlock->IsComprisedOf(vehicle->GetSimable()->GetOwnerHandle()))
        mRoadBlock->IncNumCopsDestroyed();
    ++mCopsDestroyed;
    GManager::Get().TrackValue("cops_destroyed_in_pursuit", static_cast<float>(mCopsDestroyed));
}


#include "../../speech/SoundAI.h"
#include "../../speech/EAXCharacter.h"

bool HeliVehicleActive();

int AIPursuit::RequestRoadBlock()
{
    if (mIsPerpBusted || mIsPursuitBailed || mRoadBlock || mRoadBlockTimer >= 0.0f) return 0;
    Attrib::Gen::pursuitsupport* support = GetPursuitSupportAttrib();
    if (!support || support->MinimumSupportDelay() > mTotalPursuitTime) return 0;
    Attrib::Gen::pursuitlevels* level = GetPursuitLevelAttrib();
    if (!level) return 0;
    mRoadBlockTimer = Sim::GetRandom()._SimRandom_FloatRange(4.0f) + 8.0f;
    const int count = mNextRoadblockRequest ? 4 : 0;
    float chance;
    if (IsPerpInSight()) chance = level->roadblockprobability();
    else {
        const float radius = level->SearchModeRoadblockRadius();
        const long double distance = PcDistanceUMathVector3(mLastKnownLocation, mTarget->GetPosition());
        chance = static_cast<float>((radius - distance) * (static_cast<long double>(level->SearchModeRoadblockChance()) / radius));
    }
    mNextRoadblockRequest = Sim::GetRandom()._SimRandom_FloatRange(100.0f) < chance;
    return count;
}

GroundSupportRequest* AIPursuit::RequestGroundSupport()
{
    if (mIsPerpBusted || !mIsPerpInSight || mIsPursuitBailed) return 0;
    GroundSupportRequest& request = mGroundSupportRequest;
    if (request.mSupportRequestStatus != GroundSupportRequest::NOT_ACTIVE) return &request;
    if (mSupportCheckTimer >= 0.0f) return 0;
    mSupportCheckTimer = 10.0f;
    Attrib::Gen::pursuitsupport* support = GetPursuitSupportAttrib();
    if (support->MinimumSupportDelay() > mTotalPursuitTime) return 0;

    int roll = Sim::GetRandom()._SimRandom_IntRange(100);
    if (!mSupportPriorityCheckDone) {
        for (unsigned int i = 0; i < support->Num_LeaderSupportOptions(); ++i) {
            const LeaderSupport& leader = support->LeaderSupportOptions(i);
            if (leader.PriorityTime < mTotalPursuitTime) {
                mSupportPriorityCheckDone = true;
                if (leader.PriorityChance > static_cast<unsigned int>(roll)) {
                    request.mLeaderSupport = &leader;
                    request.mSupportTimer = leader.Duration;
                    request.mSupportRequestStatus = GroundSupportRequest::PENDING;
                    break;
                }
            }
        }
    }
    if (request.mSupportRequestStatus != GroundSupportRequest::PENDING) {
        roll = Sim::GetRandom()._SimRandom_IntRange(100);
        if (!mRoadBlock) {
            for (unsigned int i = 0; i < support->Num_HeavySupportOptions(); ++i) {
                const HeavySupport& heavy = support->HeavySupportOptions(i);
                roll -= heavy.Chance;
                if (roll < 0) {
                    request.mHeavySupport = &heavy;
                    request.mSupportTimer = heavy.Duration;
                    request.mSupportRequestStatus = GroundSupportRequest::PENDING;
                    mRoadBlockTimer = 15.0f;
                    break;
                }
            }
        }
        if (roll >= 0) {
            for (unsigned int i = 0; i < support->Num_LeaderSupportOptions(); ++i) {
                const LeaderSupport& leader = support->LeaderSupportOptions(i);
                roll -= leader.Chance;
                if (roll < 0) {
                    request.mLeaderSupport = &leader;
                    request.mSupportTimer = leader.Duration;
                    request.mSupportRequestStatus = GroundSupportRequest::PENDING;
                    break;
                }
            }
        }
    }
    if (request.mLeaderSupport && request.mSupportRequestStatus == GroundSupportRequest::PENDING &&
        mCrossState != CROSS_AVAILABLE) {
        request.mSupportRequestStatus = GroundSupportRequest::NOT_ACTIVE;
        request.mLeaderSupport = 0;
    }
    return roll < 0 ? &request : 0;
}

void AIPursuit::GetAdjustedCopCounts(CopCountRecord* counts, int& numcounts)
{
    numcounts = 0;
    Attrib::Gen::pursuitlevels* global = GetGlobalPursuitLevelAttrib();
    if (!global) return;
    int limit = 0x7ffffffd;
    if (!IsPlayerPursuit()) limit = ICopMgr::Get()->IsPlayerPursuitActive() ? 2 : 3;
    int minimum = 0;
    int maximum;
    if (mPursuitStatus == PS_COOL_DOWN) {
        minimum = GetPursuitLevelAttrib()->NumPatrolCars();
        if (minimum > limit) minimum = limit;
        maximum = minimum;
    } else {
        maximum = mNumCopsRequiredToEvade - mNumFullyEngagedCopsEvaded;
        if (maximum < 0) maximum = 0;
        if (maximum > limit) maximum = limit;
    }
    int total = 0;
    for (unsigned int i = 0; i < global->Num_cops(); ++i) {
        const CopCountRecord& record = global->cops(i);
        if (record.CopType.GetHash32() != heliHash1.GetValue()) total += record.Count;
    }
    int remaining = total > minimum ? total : minimum;
    if (remaining > maximum) remaining = maximum;
    for (unsigned int i = 0; i < global->Num_cops(); ++i) {
        const CopCountRecord& record = global->cops(i);
        if (record.CopType.GetHash32() == heliHash1.GetValue()) counts[numcounts++] = record;
        else {
            const int requested = static_cast<int>(record.Count);
            const int scaled = static_cast<int>(static_cast<long double>(requested * remaining) / total + 0.5L);
            if (!scaled) continue;
            counts[numcounts] = record;
            counts[numcounts++].Count = scaled;
            remaining -= scaled;
            total -= requested;
        }
    }
}

const char* AIPursuit::CopRequest()
{
    if (mIsPerpBusted || mSpawnCopTimer >= 0.0f || mIsPursuitBailed) return 0;
    Attrib::Gen::pursuitlevels* level = GetPursuitLevelAttrib();
    Attrib::Gen::pursuitsupport* support = GetPursuitSupportAttrib();
    const bool allowHeli = mSpawnHeliTimer < 0.0f && support && support->MinimumSupportDelay() < mTotalPursuitTime;
    if (allowHeli && mDoTestForHeliSearch) {
        mDoTestForHeliSearch = false;
        if (!mIsPerpInSight && !HeliVehicleActive()) {
            const float chance = level->SearchModeHeliSpawnChance();
            if (Sim::GetRandom()._SimRandom_FloatRange(100.0f) <= chance) {
                mForceHeliSpawnNext = true;
                SoundAI* sound = SoundAI::Get();
                if (sound && sound->GetHeli()) sound->GetHeli()->Quadrant();
            }
        }
    }
    if (mForceHeliSpawnNext) return "copheli";
    CopCountRecord counts[8];
    int numcounts;
    GetAdjustedCopCounts(counts, numcounts);
    struct { unsigned int type; int count; int chance; } needed[8];
    int total = 0;
    for (int i = 0; i < numcounts; ++i) {
        needed[i].type = counts[i].CopType.GetHash32();
        needed[i].count = counts[i].Count;
        for (ContingentVector::const_iterator entryIt=mCopContingent.begin(), entryEnd=mCopContingent.end(); entryIt!=entryEnd; ++entryIt) {
            const CopContingent& entry = *entryIt;
            if (entry.mType.GetValue() != needed[i].type) continue;
            needed[i].count -= entry.mCount;
            if (needed[i].count < 0) needed[i].count = 0;
            break;
        }
        total += needed[i].count;
    }
    mNumCopsNeeded = total;
    if (!total) return 0;
    int weight = 0;
    for (int i = 0; i < numcounts; ++i) {
        needed[i].chance = counts[i].Chance ? counts[i].Chance : 100;
        if ((!allowHeli && needed[i].type == heliHash1.GetValue()) || !needed[i].count)
            needed[i].chance = 0;
        weight += needed[i].chance;
    }
    int value = Sim::GetRandom()._SimRandom_IntRange(weight);
    for (int i = 0; i < numcounts; ++i) {
        value -= needed[i].chance;
        if (value < 0) return counts[i].CopType.GetString();
    }
    return 0;
}

void AIPursuit::FleeCopOfType(UCrc32 type, int fleecount)
{
    int seen = 0, fleeing = 0;
    IVehicle* candidates[2] = {};
    float distances[2] = {};
    const UCrc32 flee("AIGoalFleePursuit");
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle = *vehicleIt;
        if (vehicle->GetVehicleClass().GetValue() == VehicleClass::CHOPPER.GetValue()) continue;
        IPursuitAI* pursuit = vehicle->PcQueryInterface<IPursuitAI>();
        if (pursuit && pursuit->GetSupportGoal().GetValue()) continue;
        if (vehicle->IsDestroyed()) continue;
        IVehicleAI* ai = vehicle->PcQueryInterface<IVehicleAI>();
        if (ai && ai->GetGoalName().GetValue() == flee.GetValue()) {
            ++fleeing;
            continue;
        }
        const bool visible = pursuit->GetTimeSinceTargetSeen() <= 0.0f;
        if (visible) ++seen;
        if (stringhash32(vehicle->GetVehicleName()) != type.GetValue()) continue;
        long double distance = PcDistanceUMathVector3(vehicle->GetPosition(), mTarget->GetPosition());
        if (!visible) distance += 40.0f;
        if (distance > distances[0] || !candidates[0]) {
            distances[1] = distances[0];
            candidates[1] = candidates[0];
            distances[0] = static_cast<float>(distance);
            candidates[0] = vehicle;
        } else if (distance > distances[1]) {
            distances[1] = static_cast<float>(distance);
            candidates[1] = vehicle;
        }
    }
    for (int i = 0; i != 2; ++i) {
        if (!candidates[i]) continue;
        IPursuitAI* pursuit = candidates[i]->PcQueryInterface<IPursuitAI>();
        if (!pursuit || fleecount <= fleeing + i) continue;
        if (pursuit->GetTimeSinceTargetSeen() <= 0.0f) {
            if (seen <= 2) continue;
            --seen;
        }
        pursuit->StartFlee();
    }
}

void AIPursuit::RemoveUnwantedVehicles()
{
    CopCountRecord counts[8];
    int numcounts;
    GetAdjustedCopCounts(counts, numcounts);
    int total = 0;
    for (ContingentVector::const_iterator entryIt=mCopContingent.begin(), entryEnd=mCopContingent.end(); entryIt!=entryEnd; ++entryIt) {
        const CopContingent& entry = *entryIt;
        int excess = entry.mCount;
        for (int i = 0; i < numcounts; ++i) {
            if (counts[i].CopType.GetHash32() == entry.mType.GetValue()) {
                excess -= counts[i].Count;
                break;
            }
        }
        if (excess <= 0) continue;
        const float roll = Sim::GetRandom()._SimRandom_Float();
        if (static_cast<long double>(total) / (total + excess) <= roll) {
            if (entry.mType.GetValue() != UCrc32::kNull.GetValue())
                FleeCopOfType(entry.mType, excess > 2 ? 2 : excess);
            break;
        }
        total += excess;
    }
    if (!mIsPerpInSight && mGroundSupportRequest.mSupportRequestStatus == GroundSupportRequest::ACTIVE &&
        mGroundSupportRequest.mHeavySupport) {
        for (IVehicle** it = mIVehicleList.begin(); it != mIVehicleList.end(); ++it) {
            if (IsSupportVehicle(*it)) {
                if (IPursuitAI* ai = (*it)->PcQueryInterface<IPursuitAI>()) ai->StartFlee();
            }
        }
        mGroundSupportRequest.Reset();
    }
}


#include "../../Generated/Messages/MNotifyPursuitLength.h"
#include "../../Generated/Messages/MPerpBusted.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../world/OnlineManager.hpp"
#include "../../../bware/inc/bMath.hpp"
#include <cfloat>
#include <cmath>

extern int IsSpeechEnabled;

struct CopFormationRecord {
    FormationType Formation;
    float Duration;
    float Frequency;
};
static_assert(sizeof(CopFormationRecord) == 12, "Cop formation record size");

bool AIPursuit::OnTask(HSIMTASK task, float dT)
{
    if (task == mBustedTimerTask) {
        mBustedTimer += mBustedIncrement;
        if (mBustedTimer < 0.0f) mBustedTimer = 0.0f;
        return true;
    }
    if (task != mSimulateTask || !mTarget->IsValid()) return true;
    mPcStatsEnabled = !GRaceStatus::Exists() || GRaceStatus::Get().GetPlayMode() != GRaceStatus::kPlayMode_Racing ||
        (GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace());
    UpdateJerk(dT);
    UpdateFormation(dT);

    const float previousTime = mTotalPursuitTime;
    const bool player = IsPlayerPursuit();
    Attrib::Gen::pursuitlevels* level = 0;
    ISimable* simable = mTarget->GetSimable();
    IPerpetrator* perp = simable ? simable->PcQueryInterface<IPerpetrator>() : 0;
    if (perp) {
        Attrib::Gen::pursuitlevels* previousLevel = perp->GetPursuitLevelAttrib();
        if (!mNumCopsRequiredToEvade) LockInPursuitAttribs();
        if (GetPursuitStatus() != PS_COOL_DOWN) {
            if (mPcStatsEnabled) {
                mTotalPursuitTime += dT;
                GManager::Get().TrackValue("pursuit_length", mTotalPursuitTime);
            }
            if (static_cast<int>(previousTime) != static_cast<int>(mTotalPursuitTime))
                MNotifyPursuitLength(mTarget->GetSimable()->GetOwnerHandle(), mTotalPursuitTime).Post(UCrc32(0x20D60DBFu));

            float heat = perp->GetHeat();
            if (previousLevel) {
                mCoolDownTimeRequired = previousLevel->evadetimeout();
                long double timePerLevel = previousLevel->TimePerHeatLevel();
                if (CareerSettings* career = FEDatabase->GetCareerSettings()) {
                    int bin = GRaceStatus::IsChallengeRace() ? 14 : career->CurrentBin;
                    if (bin > 14) bin = 14;
                    timePerLevel *= previousLevel->ScaleEscalationPerBucket(bin);
                }
                heat = static_cast<float>(heat + dT / timePerLevel);
            }
            perp->SetHeat(PcClampScalar(heat, mBaseHeat, mMaximumHeat));
            const int pursuitLevel = static_cast<int>(perp->GetHeat());
            if (pursuitLevel != mCurrentPursuitLevel) {
                mActiveFormationTime = 0.0f;
                mCurrentPursuitLevel = pursuitLevel;
                mSupportPriorityCheckDone = false;
                mRepPointsPerMinute = perp->GetPursuitLevelAttrib()->RepPointsPerMinute();
            }
        }
        level = perp->GetPursuitLevelAttrib();
    }

    mRoadBlockTimer -= dT;
    mActiveFormationTime -= dT;
    mSpawnCopTimer -= dT;
    mSpawnHeliTimer -= dT;
    mSupportCheckTimer -= dT;
    mCopDestroyedBonusTimer -= dT;
    mPursuitMeterModeTimer += dT;
    mGroundSupportRequest.Update(dT);

    SoundAI* sound = SoundAI::Get();
    if (sound && sound->GetFocus() == SoundAI::kPursuitFlow) mTimeSinceSetupSpeech = WorldTimer;
    const float sinceSetup = (WorldTimer - mTimeSinceSetupSpeech).GetSeconds();
    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    const bool allowFormation = (race && race->GetIsPursuitRace()) || !IsSpeechEnabled || sinceSetup > 15.0f;
    if (mActiveFormationTime <= 0.0f && level && !IsFinisherActive() && !mIsPerpBusted &&
        !mIsPursuitBailed && allowFormation) {
        const int num = static_cast<int>(level->Num_CopFormations());
        if (num > 0) {
            FormationType next = STAGGER_FOLLOW;
            float duration = level->StaggerFormationTime();
            if (mRoadBlock && !mRoadBlock->GetDodged() && !mRoadBlock->GetNumCopsDamaged() &&
                !mRoadBlock->GetNumCopsDestroyed()) {
                next = FOLLOW;
            } else if (mFormationAttemptCount & 1) {
                float weight = 0.0f;
                for (int i = 0; i < num; ++i) weight += level->CopFormations(i).Frequency;
                float roll = Sim::GetRandom()._SimRandom_FloatRange(weight);
                for (int i = 0; i < num; ++i) {
                    const CopFormationRecord& record = level->CopFormations(i);
                    roll -= record.Frequency;
                    if (roll <= 0.0f) {
                        next = record.Formation;
                        duration = record.Duration;
                        break;
                    }
                }
            }
            ++mFormationAttemptCount;
            if (next != mActiveFormation) {
                mActiveFormation = next;
                InitFormation(GetNumCops());
            }
            mActiveFormationTime = duration + Sim::GetRandom()._SimRandom_FloatRange(3.0f);
        }
    }
    RemoveUnwantedVehicles();

    mTimeSinceAnyCopSawPerp += dT;
    float nearest = FLT_MAX;
    float nearestXZ = FLT_MAX;
    const float radius = level ? level->FullEngagementRadius() : 150.0f;
    int engaged = 0;
    for (IVehicle** it = mIVehicleList.begin(); it != mIVehicleList.end(); ++it) {
        IVehicle* vehicle = *it;
        if (!vehicle->IsActive() || vehicle->IsDestroyed()) continue;
        IPursuitAI* ai = vehicle->PcQueryInterface<IPursuitAI>();
        if (ai) {
            const float elapsed = ai->GetTimeSinceTargetSeen();
            if (elapsed < mTimeSinceAnyCopSawPerp) mTimeSinceAnyCopSawPerp = elapsed;
        }
        const float dy = vehicle->GetPosition().y - mTarget->GetPosition().y;
        const float distance = PcDistanceUMathVector3(vehicle->GetPosition(), mTarget->GetPosition());
        const UMath::Vector3& position = vehicle->GetPosition();
        const long double dz = static_cast<long double>(position.z) - mTarget->GetPosition().z;
        const long double dx = static_cast<long double>(position.x) - mTarget->GetPosition().x;
        const float distanceXZ = rsqrt(static_cast<float>(dx * dx + dz * dz));
        if (std::fabs(dy) < 1.5f && distanceXZ < nearestXZ) nearestXZ = distanceXZ;
        if (distance < nearest) nearest = distance;
        if (distance < radius) {
            if (!IsSupportVehicle(vehicle)) ++engaged;
            if (ai && mPursuitStatus != PS_COOL_DOWN) ai->SetWithinEngagementRadius();
        }
    }
    mNumCopsFullyEngaged = engaged;
    int remaining = mNumCopsRequiredToEvade - mNumFullyEngagedCopsEvaded;
    if (remaining <= 0) {
        ++mNumCopsRequiredToEvade;
        ++remaining;
    }
    if (engaged > remaining) mNumCopsRequiredToEvade += engaged - remaining;
    if (mNumCopsRequiredToEvade && mPursuitStatus == PS_INITIAL_CHASE && remaining <= mNumCopsToTriggerBackupTime) {
        mPursuitStatus = PS_BACKUP_REQUESTED;
        mBackupCountdownTimer = level->BackupCallTimer();
    }
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() &&
        GRaceStatus::Get().GetRaceParameters()->PcUsesArrestSpeechCellCallRule())
        mTimeSinceAnyCopSawPerp = 0.0f;

    if (mRoadBlock) {
        if (!perp->IsHiddenFromCars()) {
            float distanceXZ;
            const float distance = mRoadBlock->GetMinDistanceToTarget(dT, distanceXZ, &mNearestCopInRoadblock);
            if (distance < nearest) {
                nearest = distance;
                if (distance < 60.0f) {
                    mIsPerpInSight = true;
                    mTimeSinceAnyCopSawPerp = 0.0f;
                }
            }
            if (distanceXZ < nearestXZ) nearestXZ = distanceXZ;
            mDistanceToNearestCopInRoadblock = distance;
        }
        if (mRoadBlock->IsPerpCheating() && !mNumRBCopsAdded && mNearestCopInRoadblock &&
            mRoadBlock->RemoveVehicle(mNearestCopInRoadblock)) {
            AddVehicle(mNearestCopInRoadblock);
            ++mNumCopsRequiredToEvade;
            ++mNumRBCopsAdded;
        }
    } else {
        mDistanceToNearestCopInRoadblock = 0.0f;
        mNearestCopInRoadblock = 0;
    }
    mMinDistanceToTarget = nearest;

    const float bustSpeed = level->BustSpeed() * 0.27777779f;
    if (mIsPerpBusted) mBustedIncrement = dT * 0.25f;
    else if (!mIsPerpInSight || mIsPursuitBailed) mBustedIncrement = dT * -0.5f;
    else {
        ISimable* target = mTarget->GetSimable();
        IRBVehicle* rb = target ? target->PcQueryInterface<IRBVehicle>() : 0;
        const bool reset = rb && rb->GetInvulnerability() == INVULNERABLE_FROM_MANUAL_RESET;
        if ((reset || mTarget->GetSpeed() < bustSpeed) && nearestXZ < (reset ? 90.0f : 15.0f)) {
            mBustedIncrement = dT * 0.25f;
            if (reset) mBustedIncrement *= 4.0f;
        } else mBustedIncrement = dT * -0.5f;
        if (INIS::Get() && INIS::Get()->IsWorldMomement()) mBustedIncrement = 0.0f;
        if (static_cast<int>(static_cast<long double>(previousTime) * 0.1f) !=
            static_cast<int>(static_cast<long double>(mTotalPursuitTime) * 0.1f))
            perp->AddToPendingRepPointsNormal(mRepPointsPerMinute);
        if (mPursuitStatus == PS_BACKUP_REQUESTED) {
            mBackupCountdownTimer -= dT;
            if (mBackupCountdownTimer < 0.0f) {
                mPursuitStatus = PS_INITIAL_CHASE;
                LockInPursuitAttribs();
            }
        }
    }

    if (!TheOnlineManager.IsOnlineRace() && !mIsPerpBusted && !mIsPursuitBailed && mBustedTimer > 5.0f) {
        mIsPerpBusted = true;
        mPursuitStatus = PS_BUSTED;
        if (player) {
            for (IVehicle** it = mIVehicleList.begin(); it != mIVehicleList.end(); ++it) {
                IVehicle* vehicle = *it;
                if (!vehicle->IsActive() || vehicle->IsDestroyed()) continue;
                if (IPursuitAI* ai = vehicle->PcQueryInterface<IPursuitAI>()) {
                    vehicle->GlareOff(static_cast<VehicleFX::ID>(0x7000));
                    ai->SetInPositionGoal(UCrc32("AIGoalStopShort"));
                    ai->DoInPositionGoal();
                }
            }
            MPerpBusted(mTarget->GetSimable()->GetOwnerHandle()).Send(UCrc32(0x20D60DBFu));
        } else {
            BailPursuit();
            if (GRaceStatus::Exists()) {
                if (GRacerInfo* racer = GRaceStatus::Get().GetRacerInfo(mTarget->GetSimable())) {
                    racer->Busted();
                    racer->ForceStop();
                    MPerpBusted(mTarget->GetSimable()->GetOwnerHandle()).Send(UCrc32("AIRacerBusted"));
                }
            }
        }
    } else if (mIsPerpBusted && player) {
        const bool shown = mBustedHUDTime > 3.0f;
        mBustedHUDTime += dT;
        if (!shown && mBustedHUDTime > 3.0f)
            MPerpBusted(mTarget->GetSimable()->GetOwnerHandle()).Send(UCrc32(0xFEA34C0Au));
    }

    if (mIsPursuitBailed) {
        for (IVehicle** it = mIVehicleList.begin(); it != mIVehicleList.end(); ++it) {
            IVehicle* vehicle = *it;
            if (vehicle->IsActive() && !vehicle->IsDestroyed()) {
                if (IPursuitAI* ai = vehicle->PcQueryInterface<IPursuitAI>()) ai->StartFlee();
            }
        }
    }
    mIsPerpInSight = mTimeSinceAnyCopSawPerp < 7.0f;
    if (perp) {
        if ((perp->IsHiddenFromCars() || perp->IsHiddenFromHelicopters()) && !mIsPerpInSight) {
            const float multiplier = level ? level->HiddenZoneTimeMultiplier() : 3.0f;
            mHiddenZoneTime = static_cast<float>(static_cast<long double>(multiplier) * dT + mHiddenZoneTime);
        }
        if (mIsPerpInSight) {
            mHiddenZoneTime = 0.0f;
            mLastKnownLocation = mTarget->GetPosition();
        }
    }
    const float elapsed = mHiddenZoneTime + mTimeSinceAnyCopSawPerp;
    if (mTimeSinceAnyCopSawPerp > 7.0f) {
        mPursuitMeter = -1.0f;
        mEvadeLevel = elapsed / mCoolDownTimeRequired;
        if (!mCoolDownMeterDisplayed) {
            mEvadeLevel = 0.0f;
            if (mPursuitMeterModeTimer > 2.5f) {
                mPursuitMeterModeTimer = 0.0f;
                mCoolDownMeterDisplayed = true;
                mPursuitStatus = PS_COOL_DOWN;
                if (mSpawnCopTimer >= level->TimeBetweenCopSpawn()) mSpawnCopTimer = level->TimeBetweenCopSpawn();
                mBackupCountdownTimer = 0.0f;
                mDoTestForHeliSearch = true;
                if (IsPlayerPursuit()) GInfractionManager::Get().ReportResistingArrest();
            }
        } else if (mEvadeLevel < 0.05f) mEvadeLevel = 0.05f;
        else if (mEvadeLevel >= 1.0f) {
            mEvadeLevel = 1.0f;
            mPursuitStatus = PS_EVADED;
            if (IsPlayerPursuit() && ICopMgr::Get()) ICopMgr::Get()->LockoutCops(true);
        }
    } else {
        if (mTimeSinceAnyCopSawPerp > 0.29f) {
            mPursuitMeter = PcClampScalar(-0.5f - mTimeSinceAnyCopSawPerp * (1.0f / 14.0f), -1.0f, -0.5f);
        } else if (level) {
            const float bustedDistance = level->MeterDeadZoneBustedDistance();
            const float evadeDistance = level->MeterDeadZoneEvadeDist();
            const float front = level->frontLOSdistance();
            mPursuitMeter = 0.0f;
            if (nearest > evadeDistance) {
                const long double t = (static_cast<long double>(nearest) - evadeDistance) /
                                      (static_cast<long double>(front) - evadeDistance);
                mPursuitMeter = PcClampScalar(static_cast<float>(-0.1 - t * 0.4f), -0.5f, -0.1f);
            } else if (nearest < bustedDistance) {
                ISimable* target = mTarget->GetSimable();
                if (!target || target->GetRigidBody()->GetSpeedXZ() <= 31.29190826f) {
                    const long double limit = 27.77777863f;
                    const float speed = PcClampScalar(static_cast<float>((limit - mTarget->GetSpeed()) /
                                                       (limit - bustSpeed)), 0.0f, 1.0f) * 0.7f;
                    const long double deadZone = bustedDistance;
                    const float distance = PcClampScalar(static_cast<float>((deadZone - nearest) /
                                                         (deadZone - 15.0f)), 0.0f, 1.0f);
                    mPursuitMeter = static_cast<float>((static_cast<long double>(distance) * 0.3f + speed) * 0.4f + 0.1f);
                }
            }
        }
        if (mCoolDownMeterDisplayed) {
            mEvadeLevel *= 0.93f;
            if (mEvadeLevel < 0.05f) mEvadeLevel = 0.05f;
            if (mPursuitMeterModeTimer > 2.5f) {
                mPursuitMeterModeTimer = 0.0f;
                mCoolDownMeterDisplayed = false;
                mPursuitStatus = PS_INITIAL_CHASE;
                mDoTestForHeliSearch = false;
            }
        } else mEvadeLevel = 0.0f;
    }
    mCoolDownTimeRemaining = mCoolDownTimeRequired - elapsed;
    if (mCoolDownTimeRemaining < 0.0f) mCoolDownTimeRemaining = 0.0f;
    if (GetCoolDownTimeRequired() < mCoolDownTimeRemaining)
        mCoolDownTimeRemaining = GetCoolDownTimeRequired();
    if (mIsPerpBusted || mIsPursuitBailed) mEvadeLevel = 0.0f;
    return true;
}

#include "PursuitFormation.inl"

