#pragma once
#include "../Physics/PhysicsTypes.h"
#include "EAXSoundTypes.h"
#include "../../libs/support/utility/UListable.h"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../generated/attribsys/classes/engineaudio.h"
#include "../generated/attribsys/classes/engine.h"
#include "../generated/attribsys/classes/transmission.h"
#include "../physics/PhysicsInfo.hpp"
#include <cmath>

enum MovementMode;
enum PlayerZones;
struct HSIMABLE__;

// Native PC object: original named members plus the two observed PC-only
// members. Their descriptive names and alignment syntax are journaled.
class EAX_CarState : public UTL::Collections::Listable<EAX_CarState, 20>
{
public:
    static EAX_CarState* Find(unsigned int worldID);
    EAX_CarState(const Attrib::Collection* attributes, Sound::Context context, unsigned int worldID, HSIMABLE__* simable);
    ~EAX_CarState();
    float GetMaxEngineTorque();
    float GetMaxRPM();
    float GetIdleRPM();
    float GetRedlineRPM();
    float CalculateUndersteerFactor();
    float CalculateOversteerFactor();
    bool IsLocalPlayerCar();
    bVector3* GetPosition();
    Sound::SirenState GetSirenState();
    float GetHeath();
    Gear GetGear();
    bool IsShifting();
    bool GetNitroFlag();
    bool GetNosEmptyFlag();
    float GetThrottle();
    float GetBrake();
    float GetEBrake();
    Attrib::Gen::pvehicle* GetAttributes();
    Sound::Context GetContext();
    bool IsSimUpdating();
    float GetZero60Time();
    void SetVisualRPM(float rpm);
    float GetVelocityMagnitude();
    float GetVelocityMagnitudeMPH();
    float GetWheelTractionUsage(int wheel);
    bool IsWheelTouchingGround(int wheel);
    float GetWheelZForce(int wheel);
    bVector2 GetWheelSlip(int wheel);
    float GetWheelLoad(int wheel);
    int GetWheelsOnGround();
    float GetMaxTurboTorque();
    bool IsCopCar();
    void SetNosEmptyFlag(bool empty);
    float GetNosPercentageLeft();
    const bVector3* GetVelocity();
    const bVector2* GetVelocity2D();
    float GetYaw();
    SimSurface GetPrevWheelTerrain(int wheel);
    bool DidTireJustBlow(int wheel);
    bool DidTireJustPucture(int wheel);
    EAX_CarState* GetDriver();
    float GetTheoreticalTopSpeed();
    float GetShiftDownRPM(Gear gear);
    bool IsAICar();
    const bVector3* GetLeftVector();
    const bVector3* GetForwardVector();
    const bVector2* GetPosition2D();
    float GetForwardSpeed();
    SimSurface GetWheelTerrain(int wheel);
    eTireDamage TireState(int wheel);
    Attrib::Gen::engineaudio* GetEngineInfo();
    void SetNISCarID(int id);
    int GetNISCarID();
    bool IsEngineBlown();
    int GetTopGear();
    const bVector3* GetUpVector();

    float mMaxTorque;
    float mMaxRPM;
    float mMinRPM;
    float mRedline;
    __declspec(align(16)) bMatrix4 mMatrix;
    __declspec(align(16)) bVector3 mVel0;
    int mRacePos;
    __declspec(align(16)) bVector3 mVel1;
    float mBrake;
    __declspec(align(16)) bVector3 mAccel;
    float mEBrake;
    float mFWSpeed;
    bool mIsShocked;
    float mHealth;
    bool mNosEmptyFlag;
    MovementMode mMovementMode;
    PlayerZones mPlayerZone;
    Sound::Wheel mWheel[4];
    unsigned short mSteering;
    unsigned short mAngle;
    Sound::Engine mEngine;
    Sound::Driveline mDriveline;
    Sound::SirenState mSirenState;
    bool mHotPursuit;
    int mTopGear;
    Attrib::Gen::pvehicle mAttributes;
    Attrib::Gen::engineaudio mEngineInfo;
    Sound::Context mContext;
    bool mSimUpdating;
    bool mAssetsLoaded;
    const unsigned int mWorldID;
    HSIMABLE__* mSimableHandle;
    unsigned int mTrailerID;
    float mOversteer;
    float mUndersteer;
    float mSlipAngle;
    float mVisualRPM;
    float mTimeSinceSeen;
    int mNISCarID;
    float mDesiredSpeed;
    Sound::ControlSource mControlSource;
};

// Whole native4AB7D0..4AB7D4 returns object+40, the named matrix's third row.
inline const bVector3* EAX_CarState::GetUpVector()
{
    return reinterpret_cast<const bVector3*>(&mMatrix.v2);
}
static_assert(sizeof(EAX_CarState) == 0x260, "PC EAX_CarState complete allocation");

extern int nengineupgradelevel;
unsigned int GenerateUpgradedEngine(EAX_CarState* car, int engineUpgradeLevel);


inline float EAX_CarState::GetMaxEngineTorque()
{
    return mMaxTorque;
}


inline float EAX_CarState::GetMaxRPM()
{
    return mMaxRPM;
}


inline float EAX_CarState::GetIdleRPM()
{
    return mMinRPM;
}


inline float EAX_CarState::GetRedlineRPM()
{
    return mRedline;
}


inline float EAX_CarState::CalculateUndersteerFactor()
{
    return mUndersteer;
}


inline float EAX_CarState::CalculateOversteerFactor()
{
    return mOversteer;
}


inline bool EAX_CarState::IsLocalPlayerCar()
{
    return static_cast<bool>(mContext == Sound::CONTEXT_PLAYER);
}


inline bVector3* EAX_CarState::GetPosition()
{
    return reinterpret_cast<bVector3*>(&mMatrix.v3);
}


inline Sound::SirenState EAX_CarState::GetSirenState()
{
    return mSirenState;
}


inline float EAX_CarState::GetHeath()
{
    return mHealth;
}


inline Gear EAX_CarState::GetGear()
{
    return mDriveline.mGear;
}


inline bool EAX_CarState::IsShifting()
{
    return static_cast<bool>(mDriveline.mGearShiftFlag);
}


inline bool EAX_CarState::GetNitroFlag()
{
    return static_cast<bool>(mEngine.mNOSFlag);
}


inline bool EAX_CarState::GetNosEmptyFlag()
{
    return mNosEmptyFlag;
}


inline float EAX_CarState::GetThrottle()
{
    return mEngine.mThrottle;
}


inline float EAX_CarState::GetBrake()
{
    return mBrake;
}


inline float EAX_CarState::GetEBrake()
{
    return mEBrake;
}


inline Attrib::Gen::pvehicle* EAX_CarState::GetAttributes()
{
    return &mAttributes;
}


inline Sound::Context EAX_CarState::GetContext()
{
    return mContext;
}


inline bool EAX_CarState::IsSimUpdating()
{
    return mSimUpdating;
}


inline float EAX_CarState::GetZero60Time()
{
    return 4.5f;
}


inline void EAX_CarState::SetVisualRPM(float rpm)
{
    mVisualRPM = rpm;
}


inline float EAX_CarState::GetVelocityMagnitude()
{
    const bVector3& v=*GetVelocity();
    const float z=v.z, y=v.y, x=v.x;
    return std::sqrt((x*x + y*y) + z*z);
}


inline float EAX_CarState::GetVelocityMagnitudeMPH()
{
    return GetVelocityMagnitude() * 2.23699f;
}


inline float EAX_CarState::GetWheelTractionUsage(int wheel)
{
    return mWheel[wheel].mPercentFsFkTransfer;
}


inline bool EAX_CarState::IsWheelTouchingGround(int wheel)
{
    return static_cast<bool>(mWheel[wheel].mWheelOnGround);
}


inline float EAX_CarState::GetWheelZForce(int wheel)
{
    return mWheel[wheel].mWheelForceZ;
}


inline bVector2 EAX_CarState::GetWheelSlip(int wheel)
{
    return mWheel[wheel].mWheelSlip;
}


inline float EAX_CarState::GetWheelLoad(int wheel)
{
    return mWheel[wheel].mLoad;
}


inline int EAX_CarState::GetWheelsOnGround()
{
    int count = 0;
    for (int wheel = 0; wheel < 4; ++wheel)
        if (mWheel[wheel].mWheelOnGround != 0) ++count;
    return count;
}


inline float EAX_CarState::GetMaxTurboTorque()
{
    return 0.25f;
}


inline bool EAX_CarState::IsCopCar()
{ if (mContext != Sound::CONTEXT_COP) return false; return true; }


inline void EAX_CarState::SetNosEmptyFlag(bool empty)
{
    mNosEmptyFlag = empty;
}


inline float EAX_CarState::GetNosPercentageLeft()
{
    return mEngine.mNOS;
}


inline const bVector3* EAX_CarState::GetVelocity()
{
    return &mVel0;
}


inline const bVector2* EAX_CarState::GetVelocity2D()
{
    return reinterpret_cast<const bVector2*>(&mVel0);
}


inline float EAX_CarState::GetYaw()
{
    return mSlipAngle;
}


inline SimSurface EAX_CarState::GetPrevWheelTerrain(int wheel)
{
    return mWheel[wheel].mPrevTerrainType;
}


inline bool EAX_CarState::DidTireJustBlow(int wheel)
{
    return mWheel[wheel].mBlownState == 2 && mWheel[wheel].mPrevBlownState != 2;
}


inline bool EAX_CarState::DidTireJustPucture(int wheel)
{
    return mWheel[wheel].mBlownState == 1 && mWheel[wheel].mPrevBlownState != 1;
}


inline EAX_CarState* EAX_CarState::GetDriver()
{
    return this;
}


inline float EAX_CarState::GetTheoreticalTopSpeed()
{
    return 100.0f;
}


inline float EAX_CarState::GetShiftDownRPM(Gear gear )
{
    return 3000.0f;
}


inline bool EAX_CarState::IsAICar()
{ if (mContext != Sound::CONTEXT_AIRACER) return false; return true; }


inline const bVector3* EAX_CarState::GetLeftVector()
{
    return reinterpret_cast<const bVector3*>(&mMatrix.v1);
}


inline const bVector3* EAX_CarState::GetForwardVector()
{
    return reinterpret_cast<const bVector3*>(&mMatrix.v0);
}


inline const bVector2* EAX_CarState::GetPosition2D()
{
    return reinterpret_cast<const bVector2*>(&mMatrix.v3);
}


inline float EAX_CarState::GetForwardSpeed()
{
    return mFWSpeed;
}


inline SimSurface EAX_CarState::GetWheelTerrain(int wheel)
{
    return mWheel[wheel].mTerrainType;
}


inline eTireDamage EAX_CarState::TireState(int wheel)
{
    return static_cast<eTireDamage>(mWheel[wheel].mBlownState);
}


inline Attrib::Gen::engineaudio* EAX_CarState::GetEngineInfo()
{
    return &mEngineInfo;
}


inline void EAX_CarState::SetNISCarID(int id)
{
    mNISCarID = id;
}


inline int EAX_CarState::GetNISCarID()
{
    return mNISCarID;
}


inline bool EAX_CarState::IsEngineBlown()
{
    return mEngine.mBlownFlag == 1;
}

inline EAX_CarState* EAX_CarState::Find(unsigned int worldID)
{
    for (EAX_CarState** current=GetList().begin(); current != GetList().end(); ++current) {
        EAX_CarState* car=*current;
        if (car->mWorldID==worldID) return car;
    }
    return 0;
}

// PC 004C9CB0..004CA001. The native PC adds the simable argument; the PS2
// declaration has only the first three arguments.
inline EAX_CarState::EAX_CarState(const Attrib::Collection* attributes,
    Sound::Context context, unsigned int worldID, HSIMABLE__* simable)
    : mRacePos((mVel0.x=0.0f, mVel0.y=0.0f, mVel0.z=0.0f, 0)),
      mBrake(0.0f), mEBrake(0.0f), mNosEmptyFlag(false),
      mMovementMode(static_cast<MovementMode>(1)), mPlayerZone(static_cast<PlayerZones>(0)),
      mSteering(0), mAngle(0), mSirenState(Sound::SIREN_OFF), mHotPursuit(false),
      mAttributes(attributes, 0, 0),
      mEngineInfo(static_cast<const Attrib::Collection*>(0), 0, 0),
      mContext(context), mSimUpdating(true), mAssetsLoaded(false), mWorldID(worldID),
      mSimableHandle(simable), mTrailerID(0), mOversteer(0.0f), mUndersteer(0.0f),
      mSlipAngle(0.0f), mVisualRPM(0.0f), mNISCarID(-1), mDesiredSpeed(0.0f),
      mControlSource(Sound::CONTROL_AI)
{
    mVel1.x=mVel0.x; mVel1.y=mVel0.y; mVel1.z=mVel0.z;
    mMatrix.v0.x=1.0f; mMatrix.v0.y=0.0f; mMatrix.v0.z=0.0f; mMatrix.v0.w=0.0f;
    mMatrix.v1.x=0.0f; mMatrix.v1.y=1.0f; mMatrix.v1.z=0.0f; mMatrix.v1.w=0.0f;
    mMatrix.v2.x=0.0f; mMatrix.v2.y=0.0f; mMatrix.v2.z=1.0f; mMatrix.v2.w=0.0f;
    mMatrix.v3.x=0.0f; mMatrix.v3.y=0.0f; mMatrix.v3.z=0.0f; mMatrix.v3.w=1.0f;

    Attrib::Gen::pvehicle vehicle(mAttributes);
    Attrib::Gen::engine engine(vehicle.engine(0), 0, 0);
    Attrib::Gen::transmission transmission(vehicle.transmission(0), 0, 0);
    mTopGear=static_cast<int>(transmission.Num_GEAR_RATIO())-1;
    if (mContext==Sound::CONTEXT_PLAYER) {
        int currentUpgrade=mAttributes.engine_current();
        int minimumUpgrade=static_cast<int>(4u-static_cast<unsigned int>(mAttributes.engine_upgrades()));
        if (minimumUpgrade<=0) minimumUpgrade=0;
        else if (minimumUpgrade>4) minimumUpgrade=4;
        if (currentUpgrade<=0) currentUpgrade=0;
        else if (currentUpgrade>4) currentUpgrade=4;
        int combinedUpgrade=static_cast<int>(static_cast<unsigned int>(currentUpgrade)+static_cast<unsigned int>(minimumUpgrade));
        if (combinedUpgrade<=0) combinedUpgrade=0;
        else if (combinedUpgrade>4) combinedUpgrade=4;
        nengineupgradelevel=combinedUpgrade;
    }
    mEngineInfo.ChangeWithDefault(GenerateUpgradedEngine(this, nengineupgradelevel));
    float torqueRPM;
    mMaxTorque=Physics::Info::MaxTorque(engine, torqueRPM);
    mMaxRPM=engine.MAX_RPM();
    mMinRPM=engine.IDLE();
    mRedline=engine.RED_LINE();
    if (mContext==Sound::CONTEXT_TRAFFIC ||
        (mContext>Sound::CONTEXT_ONLINE && mContext<=Sound::CONTEXT_TRAILER))
        mAssetsLoaded=true;
}

// PC 004CA010..004CA081: only member and Listable destruction. The native
// EH maps also establish reverse engine/vehicle/wheel lifetime ordering.
inline EAX_CarState::~EAX_CarState() {}

// PC004B5226..004B522C, also004BC6E6..004BC6EC: the PC caches the
// transmission ratio count minus one in this original getter's result slot.
inline int EAX_CarState::GetTopGear()
{
    return mTopGear;
}
