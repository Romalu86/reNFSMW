#pragma once
#include "../Debug/Debugable.h"
#include "../../libs/support/utility/UMath.h"

class ISimable;
class SmartBitStream;
enum PhysicsMode;
class IVehicle;
enum ePosDataPriority { PDP_UNSPECIFIED=-1,PDP_CRITICAL,PDP_NORMAL,PDP_LOW,PDP_AESTHETIC,NUM_POSDATA_PRIORITIES,PDP_INFLIGHT };
enum ePosDataPriorityMask { PDP_MASK_NONE=0,PDP_MASK_CRITICAL=1,PDP_MASK_NORMAL=2,PDP_MASK_LOW=4,PDP_MASK_AESTHETIC=8,PDP_MASK_INFLIGHT=32,PDP_MASK_ALL=47 };

class ExtrapolatedCar : public Debugable
{
    class State
    {
        friend class ExtrapolatedCar;
        State();
        void Import(const ISimable* simable,float simtime);
        void Export(ISimable* simable) const;
        void SetOnGround(IVehicle* vehicle);
        bool IsValidPosition();
        ISimable* SpawnVehicle(unsigned int cartype);
        void Extrapolate(float simtime);
        bool Blend(State& blended,float elapsed);
        void Export(SmartBitStream& data,ePosDataPriorityMask priority_mask,unsigned char repositionCount);
        unsigned char Import(float time,SmartBitStream& data,ePosDataPriorityMask priority_mask);
        UMath::Vector3 mPosition;
        float mSteering;
        UMath::Vector3 mLinearVelocity;
        float mGas;
        UMath::Vector3 mLinearAcceleration;
        float mBrake;
        UMath::Quaternion mRotation, mAngularVelocity, mAngularAcceleration;
        float mHandBrake, mBlendRate, mBlend, mTime;
        bool mInFlight, mNOS;
        unsigned char mGear, mPriority;
    };
    class CopMap;
    class Mutex;

    State mStateArray[32];
    State mSaved, mBlended;
    unsigned int mCarType;
    CopMap* mCops;
    UMath::Vector3 mLastPosition;
    State* mLast;
    float mLastPriorityUpdateTime;
    PhysicsMode mLastPhysicsMode;
    int mHead, mTail;
    Mutex* mMutex;
    float mCollisionTime;
    unsigned int mUpdateTime;
    bool mActive;
    unsigned char mRepositionCount;
    bool mHasHeadset, mPaused, mUseDriverAI;

public:
    explicit ExtrapolatedCar(unsigned int cartype);
    ~ExtrapolatedCar();
    void ExportSimable(ISimable* simable);
    void ImportSimable(ISimable* simable,float dT,float simTime);
    void IncreaseRepositionCount() { mRepositionCount = (mRepositionCount + 1) & 3; }
    void ExportStream(SmartBitStream& data,ePosDataPriorityMask priority_mask);
    void ImportStream(SmartBitStream& data,ePosDataPriorityMask priority_mask);
    void ExtractExtrapolatedPosition(UMath::Vector3& position) const;
    void ExtractExtrapolatedDirection(UMath::Vector3& direction) const;
    bool IsAbleToSee(ExtrapolatedCar& extrapolatedCar,ePosDataPriorityMask posDataPriorityMask);
    bool WantsDriverAI() { return mUseDriverAI; }
    bool HasHeadset() { return mHasHeadset; }
};
