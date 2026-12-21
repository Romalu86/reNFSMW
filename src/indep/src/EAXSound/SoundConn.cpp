#include <new>
#include "SoundConn.h"
#include "../Generated/AttribSys/genericaccessor.h"
#include "EAXSound.hpp"
#include "SimStates/EAX_HeliState.hpp"
#include <cmath>
#include <cstdlib>

// PC 009120D8: observed static storage and original initial bytes 00.
bool gPcHeliUpdateUnavailable = false;
class EAX_HeliState;
class HeliSoundConn : public Sim::Connection, public UTL::Collections::Listable<HeliSoundConn,20> {
public:
    static Sim::Connection* Construct(const Sim::ConnectionData&);
    HeliSoundConn(const Sim::ConnectionData&);
    ~HeliSoundConn() ;
    virtual void OnReceive(Sim::Packet*);
    void OnClose() ;
    Sim::ConnStatus OnStatusCheck() ;
    EAX_HeliState* GetState();
    WUID GetWorldID() const;
    void UpdateState(float);
private:
    EAX_HeliState* mState;
    WorldConn::Reference mTarget;
};


void SoundConn::InitServices()
{

}


void SoundConn::RestoreServices()
{

}


Sim::ConnStatus CarSoundConn::OnStatusCheck()
{
    if (mConnected && mState && mState->mAssetsLoaded) return Sim::CONNSTATUS_READY;
    return Sim::CONNSTATUS_CONNECTING;
}


void HeliSoundConn::OnReceive(Sim::Packet* packet )
{

}


void HeliSoundConn::OnClose()
{
    delete this;
}


Sim::ConnStatus HeliSoundConn::OnStatusCheck()
{
    return Sim::CONNSTATUS_READY;
}


void SoundConn::UpdateServices(float delta_time)
{
    for (CarSoundConn* const* item=CarSoundConn::GetList().begin(); item!=CarSoundConn::GetList().end(); ++item)
        (*item)->UpdateState(delta_time);
    for (HeliSoundConn* const* item=HeliSoundConn::GetList().begin(); item!=HeliSoundConn::GetList().end(); ++item)
        (*item)->UpdateState(delta_time);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void HeliSoundConn::UpdateState(float dT)
{
    if (!g_pEAXSound || !mTarget.GetMatrix()) {
        if (!gPcHeliUpdateUnavailable) gPcHeliUpdateUnavailable = true;
        return;
    }
    SoundConn::Pkt_Heli_Service data;
    if (!Service(&data)) {
        mState->mSimUpdating = false;
        return;
    }
    gPcHeliUpdateUnavailable = false;
    mState->mSimUpdating = true;
    PcCopyMatrix4(&mState->mMatrix, mTarget.GetMatrix());
    const float nativePreviousY = mState->mVel0.y;
    const float nativePreviousZ = mState->mVel0.z;
    mState->mVel1.x = mState->mVel0.x;
    mState->mVel1.y = nativePreviousY;
    mState->mVel1.z = nativePreviousZ;
    const bVector3* nativeVelocity = mTarget.GetVelocity();
    const float nativeVelocityY = nativeVelocity->y;
    const float nativeVelocityZ = nativeVelocity->z;
    mState->mVel0.x = nativeVelocity->x;
    mState->mVel0.y = nativeVelocityY;
    mState->mVel0.z = nativeVelocityZ;
    mState->mAccel.x = mState->mVel0.x - mState->mVel1.x;
    mState->mAccel.y = mState->mVel0.y - mState->mVel1.y;
    mState->mAccel.z = mState->mVel0.z - mState->mVel1.z;
    const float nativeInverseDT = 1.0f / dT;
    mState->mAccel.x = static_cast<float>(nativeInverseDT * mState->mAccel.x);
    mState->mAccel.y = static_cast<float>(nativeInverseDT * mState->mAccel.y);
    mState->mAccel.z = static_cast<float>(nativeInverseDT * mState->mAccel.z);
    nativeVelocity = mTarget.GetVelocity();
    const float nativeZ = nativeVelocity->z;
    const float nativeY = nativeVelocity->y;
    const float nativeX = nativeVelocity->x;
    mState->mFWSpeed = static_cast<float>(std::sqrt((nativeX * nativeX + nativeY * nativeY) + nativeZ * nativeZ));
}

#include "States/Managers/STATEMGR_Base.hpp"
extern int IsSoundEnabled;

CarSoundConn::~CarSoundConn()
{
    mTarget.Set(0);
    if (g_pEAXSound) g_pEAXSound->DestroyEAXCar(mState);
    EAX_CarState* state=mState;
    if (state) {
        delete state;
        mState = 0;
    }
}

HeliSoundConn::~HeliSoundConn()
{
    mTarget.Set(0);
    if (g_pEAXSound && IsSoundEnabled) {
        CSTATE_Base* state = EAXSound::m_pStateMgr[eMM_HELICOPTER]->GetStateObj(mState);
        if (state) state->Detach();
    }
    if (mState) {
        delete mState;
        mState = 0;
    }
}

#include "../../bware/inc/bware.hpp"

HeliSoundConn::HeliSoundConn(const Sim::ConnectionData& data)
    : Sim::Connection(data), UTL::Collections::Listable<HeliSoundConn, 20>(),
      mState(0), mTarget(0)
{
    SoundConn::Pkt_Heli_Open* oc = static_cast<SoundConn::Pkt_Heli_Open*>(data.pkt);
    Attrib::Instance att(oc->m_VehicleSpec, 0, 0);
    mTarget.Set(oc->mWorldID);
    Attrib::StringKey* currentModel = &att->MODEL(0);
    bStringHash(currentModel->mString ? currentModel->mString : "");
    void* stateMemory=::operator new(sizeof(EAX_HeliState), "EAX_HeliState", 0);
    if (stateMemory) {
        try {
            mState=::new (stateMemory) EAX_HeliState(att.GetConstCollection(), oc->mWorldID);
        } catch (...) {
            ::operator delete(stateMemory, "EAX_HeliState", 0);
            throw;
        }
    }
    if (IsSoundEnabled)
    {
        CSTATE_Base* currentState = EAXSound::m_pStateMgr[eMM_HELICOPTER]->GetFreeState(mState);
        if (currentState) currentState->Attach(mState);
    }
    mState->mSimUpdating = false;
}

#include "../world/CarInfo.hpp"
#include "../Main/Event.h"
#include "../../tools/attribsys/runtime/attribhash.h"
#include <new>

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(CarSoundConn)==0x28, "PC car sound connection");
static_assert(sizeof(HeliSoundConn)==0x28, "PC helicopter sound connection");
#endif

// PC 004CC790..004CC7EF and actual sized FastMem constructor cleanup.
Sim::Connection* CarSoundConn::Construct(const Sim::ConnectionData& data)
{
    return new CarSoundConn(data);
}

// PC 004CC8B0..004CC90F and the corresponding original sized-delete map.
Sim::Connection* HeliSoundConn::Construct(const Sim::ConnectionData& data)
{
    return new HeliSoundConn(data);
}

// PC 004CAEF0..004CB038. The original narrow packet access is restored in
// its declaration; the native behavior includes the ignored car-type lookup.
CarSoundConn::CarSoundConn(const Sim::ConnectionData& data)
    : Sim::Connection(data), UTL::Collections::Listable<CarSoundConn, 20>(),
      mConnected(false), mState(0), mTarget(0)
{
    const SoundConn::Pkt_Car_Open* oc=static_cast<const SoundConn::Pkt_Car_Open*>(data.pkt);
    Attrib::Instance att(oc->m_VehicleSpec, 0, 0);
    mTarget.Set(oc->mWorldID);
    const Attrib::StringKey* model=&att->MODEL(0);
    CarPartDB.GetCarType(bStringHash(model->GetString()));

    const Sound::Context context=oc->mCarContext;
    mState=new ("EAX_CarState", 0) EAX_CarState(att.GetConstCollection(), context,
        oc->mWorldID, oc->mPcSimableHandle);
    if (!oc->mSpoolLoad) new ECommitAudioAssets;
}

// PC 004B15E0..004B1A05. Matrix service, unavailable-service reset and the
// complete typed packet-to-state update all retain their original ordering.
void CarSoundConn::UpdateState(float dT)
{
    if (!g_pEAXSound || !mTarget.GetMatrix() || !mConnected || !mState || !mState->mAssetsLoaded)
        return;
    __declspec(align(16)) SoundConn::Pkt_Car_Service data(mState->mVisualRPM);
    mState->mMatrix=*mTarget.GetMatrix();
    const bool updated=Service(&data);
    if (!updated) {
        mState->mSimUpdating=updated;
        bVector3& accel=mState->mAccel;
        accel.x=0.0f; accel.y=0.0f; accel.z=0.0f;
        bVector3& previous=mState->mVel1;
        previous.x=0.0f; previous.y=0.0f; previous.z=0.0f;
        bVector3& current=mState->mVel0;
        current.x=0.0f; current.y=0.0f; current.z=0.0f;
        mState->mFWSpeed=0.0f;
        mState->mWheel[0].Reset();
        mState->mWheel[1].Reset();
        mState->mWheel[2].Reset();
        mState->mWheel[3].Reset();
        mState->mEngine.Reset();
        return;
    }
    mState->mSimUpdating=true;
    const bVector3& previousVelocity = mState->mVel0;
    const long double oldX = previousVelocity.x, oldY = previousVelocity.y;
    const float oldZ = previousVelocity.z;
    bVector3& oldValue = mState->mVel1;
    std::memcpy(&oldValue.z, &oldZ, sizeof(oldValue.z));
    oldValue.x=static_cast<float>(oldX);
    oldValue.y=static_cast<float>(oldY);
    const bVector3* velocity=mTarget.GetVelocity();
    const long double velocityX=velocity->x;
    bVector3& current=mState->mVel0;
    const long double velocityY=velocity->y;
    const float velocityZ=velocity->z;
    current.x=static_cast<float>(velocityX);
    std::memcpy(&current.z, &velocityZ, sizeof(velocityZ));
    current.y=static_cast<float>(velocityY);
    PcSubtractVector3Snapshot(&mState->mAccel, &mState->mVel0, &mState->mVel1);
    PcScaleVector3Snapshot(&mState->mAccel, &mState->mAccel, 1.0f/dT);

    mState->mEngine.mRPMPct=data.mRPMPercent;
    mState->mEngine.mNOSFlag=static_cast<int>(data.mNOSFlag);
    mState->mEngine.mNOS=data.mNOSCapacity;
    mState->mEngine.mThrottle=data.mThrottlePercent;
    mState->mEngine.mBlownFlag=data.mEngineBlown;
    mState->mBrake=data.mBrakePercent;
    mState->mEBrake=data.mEBrakePercent;
    mState->mSteering=static_cast<unsigned short>(static_cast<long long>(
        data.mSteering*10430.3779296875f));
    mState->mSirenState=data.mSirenState;
    mState->mHotPursuit=data.mHotPursuit;
    mState->mOversteer=data.mOversteer;
    mState->mUndersteer=data.mUndersteer;
    mState->mSlipAngle=-data.mSlipAngle;
    mState->mHealth=data.mHealth;
    mState->mFWSpeed=PcMagnitudeVector3(mTarget.GetVelocity());
    mState->mTrailerID=data.mTrailer;
    mState->mTimeSinceSeen=data.mTimeSinceSeen;
    mState->mDesiredSpeed=data.mDesiredSpeed;
    mState->mControlSource=data.mControlSource;

    for (int index=0; index<4; ++index) {
        const unsigned char ground = reinterpret_cast<const unsigned char*>(data.mWheelOnGround)[index];
        mState->mWheel[index].mWheelOnGround = ground != 0;
        const long double slipY=data.mWheelSlip[index].y;
        bVector2& wheelSlip=mState->mWheel[index].mWheelSlip;
        const long double slipX=data.mWheelSlip[index].x;
        wheelSlip.x=static_cast<float>(slipX);
        wheelSlip.y=static_cast<float>(slipY);
        mState->mWheel[index].mPercentFsFkTransfer=1.0f-data.mTractionPct[index];
        mState->mWheel[index].mPrevTerrainType=mState->mWheel[index].mTerrainType;
        mState->mWheel[index].mTerrainType=data.mWheelTerrain[index];
        mState->mWheel[index].mLoad=data.mWheelLoad[index];
        mState->mWheel[index].mPrevBlownState=mState->mWheel[index].mBlownState;
        mState->mWheel[index].mBlownState=data.mBlownTires[index];
        mState->mWheel[index].mWheelForceZ=data.mPcWheelVerticalForce[index];
    }
    if (mState->mDriveline.mGear!=static_cast<Gear>(data.mGear)) {
        mState->mDriveline.mGear=static_cast<Gear>(data.mGear);
        mState->mDriveline.mGearShiftFlag=1;
    } else {
        mState->mDriveline.mGearShiftFlag=0;
    }
}

// Original registration globals; CRT00885770/008857D0 establishes their
// signatures, constructor pointers and prepend order. No function credit.
Sim::Connection::Prototype _CarSoundConn(UCrc32("CarSoundConn"), CarSoundConn::Construct);
Sim::Connection::Prototype _HeliSoundConn(UCrc32("HeliSoundConn"), HeliSoundConn::Construct);
