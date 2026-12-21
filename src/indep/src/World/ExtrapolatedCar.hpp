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
        void Import(const ISimable*,float);
        void Export(ISimable*) const;
        void SetOnGround(IVehicle*);
        bool IsValidPosition();
        ISimable* SpawnVehicle(unsigned int);
        void Extrapolate(float time);
        bool Blend(State& destination,float elapsed);
        void Export(SmartBitStream&,ePosDataPriorityMask,unsigned char repositionCount);
        unsigned char Import(float time,SmartBitStream&,ePosDataPriorityMask);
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
    explicit ExtrapolatedCar(unsigned int);
    ~ExtrapolatedCar();
    void ExportSimable(ISimable*);
    void ImportSimable(ISimable*,float dT,float simTime);
    void IncreaseRepositionCount() { mRepositionCount = (mRepositionCount + 1) & 3; }
    void ExportStream(SmartBitStream&,ePosDataPriorityMask);
    void ImportStream(SmartBitStream&,ePosDataPriorityMask);
    void ExtractExtrapolatedPosition(UMath::Vector3&) const;
    void ExtractExtrapolatedDirection(UMath::Vector3&) const;
    bool WantsDriverAI() { return mUseDriverAI; }
    bool HasHeadset() { return mHasHeadset; }
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(ExtrapolatedCar) == 0xFA4, "Native ExtrapolatedCar fields");
#endif
