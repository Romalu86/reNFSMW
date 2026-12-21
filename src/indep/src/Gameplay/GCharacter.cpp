#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IVehicle.h"
#include "GManager.h"
#include "GCharacter.h"
#include "../interfaces/simables/IVehicle.h"
#include "../../bware/inc/bware.hpp"


GCharacter::~GCharacter()
{
    delete mAttachments;
}


bool GCharacter::SpawnPending() const
{
    return mState == 2 || mState == 3;
}


bool GCharacter::IsSpawned() const
{
    return mState == 4 || mState == 5;
}


IVehicle* GCharacter::GetSpawnedVehicle() const
{
    return mVehicle;
}


unsigned int GCharacter::GetName() const
{
    const char* name = RacerName();
    return name && bStrLen(name) ? bStringHash(name) : 0;
}


void GCharacter::UnspawnWhenOffscreen()
{
    switch (mState)
    {
    case 2:
    case 3:
        Unspawn();
        break;
    case 4:
    case 5:
        if (mVehicle->GetOffscreenTime() > 0.0f) Unspawn();
        mState = 5;
        break;
    }
}


void GCharacter::OnAttached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if (vehicle) mVehicle=vehicle;
}


void GCharacter::ReleaseVehicle()
{
    if (mVehicle)
    {
        ISimable* simable=0;
        if (IsFlagClear(1)) mVehicle->PcQueryInterface(&simable);
        Detach(mVehicle);
        if (simable) simable->Kill();
    }
}


void GCharacter::Unspawn()
{
    if (IsFlagSet(2))
    {
        GManager::Get().DetachCharacter(this);
        ClearFlag(2);
    }
    ReleaseVehicle();
    mState=1;
}

#include "GMarker.h"
#include "../interfaces/simables/IAI.h"
#include "../world/WRoadNetwork.h"

GCharacter::GCharacter(const unsigned int& triggerKey)
    : GRuntimeInstance(triggerKey, kGameplayObjType_Character),
      UTL::COM::Object(1), IAttachable(this),
      mSpawnPos(UMath::Vector3::kZero), mState(1), mFlags(0),
      spawnWord(0), mSpawnDir(UMath::Vector3::kZero), mSpawnSpeed(0.0f),
      mTargetPos(UMath::Vector3::kZero), mVehicle(0),
      mTargetDir(UMath::Vector3::kZero)
{
    mAttachments = new Sim::Attachments(this);
}

void GCharacter::Spawn(const UMath::Vector3& pos, const UMath::Vector3& dir,
                       GMarker* targetPoint, float initialSpeed)
{
    Unspawn();
    mSpawnPos = pos;
    mSpawnDir = dir;
    mSpawnSpeed = static_cast<float>(static_cast<float>(initialSpeed) * 0.4470300078392029f);
    mTargetPos = targetPoint->GetPosition();
    mTargetDir = targetPoint->GetDirection();
    spawnWord = 0;
    AttemptSpawn();
    GManager::Get().AttachCharacter(this);
    SetFlag(2);
}

void GCharacter::OnDetached(IAttachable* pOther)
{
    if (pOther->PcQueryInterface<IVehicle>())
    {
        ISimable* currentSimable = mVehicle->PcQueryInterface<ISimable>();
        IVehicleAI* aI = currentSimable->PcQueryInterface<IVehicleAI>();
        if (aI)
        {
            WRoadNav* driveTo = aI->GetDriveToNav();
            if (driveTo)
                driveTo->CancelPathFinding();
        }
        if (IsFlagSet(1))
        {
            mVehicle->Deactivate();
            GManager::Get().ReleaseStockCar(0, currentSimable);
            ClearFlag(1);
        }
        mVehicle = 0;
        Unspawn();
    }
}

#include "../interfaces/simables/IRigidBody.h"

bool GCharacter::IsNoLongerUseful() const
{
    if (!IsSpawned()) return false;
    if (mVehicle->GetOffscreenTime() < 0.5f) return false;
    IVehicle* racerVehicle = IVehicle::First(VEHICLE_RACERS);
    for (int racerIdx = 0; racerIdx < IVehicle::Count(VEHICLE_RACERS);
         ++racerIdx, racerVehicle = racerVehicle->Next(VEHICLE_RACERS))
    {
        ISimable* racerSimable = racerVehicle->GetSimable();
        if (static_cast<int>(racerVehicle->GetDriverClass()) != 0 || !racerSimable)
            continue;
        const IRigidBody* rigidBody = racerSimable->GetRigidBody();
        if (!rigidBody)
            continue;
        UMath::Vector3 charPos = mVehicle->GetPosition();
        UMath::Vector3 humanPos = racerVehicle->GetPosition();
        UMath::Vector3 dirToChar;
        dirToChar.x = charPos.x - humanPos.x;
        dirToChar.y = charPos.y - humanPos.y;
        dirToChar.z = charPos.z - humanPos.z;
        const float m = PcNormalizeUMathVector3InPlace(dirToChar);
        if (m < 100.0f)
            return false;
        UMath::Vector3 humanForward;
        rigidBody->GetForwardVector(humanForward);
        const float result =
            ((humanForward.z) * dirToChar.z +
             (humanForward.y) * dirToChar.y) +
             (humanForward.x) * dirToChar.x;
        if (result >= 0.0f)
            return false;
    }
    return true;
}

#include "../misc/Joylog.hpp"
#include "../Physics/PVehicle.h"
#include "../world/WCollisionMgr.h"
#include "../AI/AITarget.h"
#include "../Generated/Messages/MSetTrafficSpeed.h"

extern int SkipFEDisableTraffic;
// Native configuration storage shared with QuickGame and AICopManager.
extern int SkipFEDisableCops;

bool GCharacter::AttemptSpawn()
{
    if (mState == 1)
    {
        const char* carType = CarType();
        if (!GetAttributePointer(0xFD3CF790u, 0))
            Attrib::DefaultDataArea(4);
        const bool copModel = bStrCmp(carType, "copmidsize") == 0;
        const DriverClass driverClass = copModel ? DRIVER_NONE : DRIVER_TRAFFIC;
        extern int SkipFE;
        const bool spawn_ok = !SkipFE ||
            !(copModel ? SkipFEDisableCops : SkipFEDisableTraffic);
        if (spawn_ok)
        {
            ISimable* isimable = GManager::Get().GetStockCar(carType);
            if (isimable)
                SetFlag(1);
            else
            {
                VehicleParams params(&GManager::Get(), driverClass,
                    Attrib::StringToKey(carType), mSpawnDir, mSpawnPos, 0, 0, 0);
                isimable = ISimable::CreateInstance(UCrc32("PVehicle"), params);
                if (!isimable)
                {
                    isimable = GManager::Get().PcTakeFallbackStockCar();
                    if (isimable)
                        SetFlag(1);
                }
            }
            if (isimable)
            {
                Attach(isimable);
                mVehicle->SetDriverClass(driverClass);
                mState = 2;
            }
        }
    }
    if (mState == 2)
    {
        if (!mVehicle->IsLoading() || AllowInvisibleSpawn())
            mState = 3;
    }
    if (mState == 3)
    {
        float worldHeight = 0.0f;
        if (WCollisionMgr(0, 3).GetWorldHeightAtPointRigorous(mSpawnPos, worldHeight, 0))
        {
            ISimable* isimable = mVehicle->PcQueryInterface<ISimable>();
            if (isimable)
            {
                IVehicleAI* aI = isimable->PcQueryInterface<IVehicleAI>();
                if (aI)
                {
                    aI->GetTarget()->Aquire(mTargetPos, mTargetDir);
                    WRoadNav* road_nav = aI->GetDriveToNav();
                    road_nav->DetermineVehicleHalfWidth();
                    road_nav->ResetCookieTrail();
                }
                mVehicle->Activate();
                mVehicle->SetVehicleOnGround(mSpawnPos, mSpawnDir);
                if (mSpawnSpeed > 0.0f)
                {
                    mVehicle->SetSpeed(mSpawnSpeed);
                    const float _mps_ = static_cast<float>(static_cast<long double>(mSpawnSpeed) * 2.236989974975586f);
                    MSetTrafficSpeed msg(_mps_, _mps_, 1);
                    msg.SetID(isimable->GetWorldID());
                    msg.Post(UCrc32("AIAction"));
                }
                ITrafficAI* trafficAI = isimable->PcQueryInterface<ITrafficAI>();
                if (trafficAI)
                    trafficAI->StartDriving(mSpawnSpeed);
                mState = 4;
            }
        }
    }
    return mState == 4;
}
