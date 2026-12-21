#include "ExtrapolatedCar.hpp"
#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

float VU0_Atan2(float opposite,float adjacent);

struct HSIMABLE__;

class ExtrapolatedCar::Mutex : public RealSystem::Mutex {};
class ExtrapolatedCar::CopMap :
    public UTL::Std::map<HSIMABLE__*,ExtrapolatedCar*,_type_map>
{
public:
    static void operator delete(void* memory,std::size_t size)
    {
        if (memory)
            gFastMem.Free(memory,static_cast<unsigned int>(size),0);
    }
};

ExtrapolatedCar::~ExtrapolatedCar()
{
    mMutex->Destroy();
    if (mMutex)
        gFastMem.Free(mMutex,sizeof(Mutex),0);
    if (mCops)
    {
        for (CopMap::iterator current=mCops->begin();current!=mCops->end();++current)
            delete current->second;
        mCops->clear();
        delete mCops;
    }
}

void ExtrapolatedCar::ExtractExtrapolatedPosition(UMath::Vector3& result) const
{
    mMutex->Lock();
    result=mBlended.mPosition;
    mMutex->Unlock();
}

void ExtrapolatedCar::ExtractExtrapolatedDirection(UMath::Vector3& result) const
{
    mMutex->Lock();
    VU0_ExtractZAxis3FromQuat(mBlended.mRotation,result);
    mMutex->Unlock();
}

#include <new>

ExtrapolatedCar::State::State()
    : mPosition(),mSteering(0),mLinearVelocity(),mGas(0),
      mLinearAcceleration(),mBrake(0),mRotation(),
      mAngularVelocity(),mAngularAcceleration(),
      mHandBrake(0),mBlendRate(-1),mBlend(1),mTime(0),
      mInFlight(false),mNOS(false),mGear(1)
{
    mRotation.w=1.0f;
    mAngularVelocity.w=1.0f;
    mAngularAcceleration.w=1.0f;
}

#pragma inline_depth(0)
ExtrapolatedCar::ExtrapolatedCar(unsigned int cartype)
    : mCarType(cartype),mCops(0),mLast(mStateArray),
      mLastPriorityUpdateTime(0),mLastPhysicsMode(static_cast<PhysicsMode>(1)),
      mHead(0),mTail(0),mMutex(0),mCollisionTime(0),mUpdateTime(0),
      mActive(true),mRepositionCount(0),mHasHeadset(false),mPaused(false),mUseDriverAI(false)
{
    static_assert(sizeof(State)==116 && sizeof(Mutex)==28,"Native complete members");
    void* memory=gFastMem.Alloc(sizeof(Mutex),0);
    mMutex=memory?::new (memory) Mutex:0;
    mMutex->Create();
}
#pragma inline_depth()


#include "OnlineManager.hpp"
#include "../online/smartbitstream.hpp"
#include "../../libs/support/utility/UVectorMath.h"
#include <cmath>

void ExtrapolatedCar::State::Export(SmartBitStream& data,ePosDataPriorityMask priority_mask,unsigned char repositioncount)
{
    mPriority=static_cast<unsigned char>(priority_mask);
    data.AddFloat(mTime);
    data.AddQuantizedInt(repositioncount,TheOnlineManager.QuantInt2Bit);
    data.AddBool(mInFlight);
    if(priority_mask&PDP_MASK_CRITICAL) {
        if(!mInFlight || (priority_mask&PDP_MASK_INFLIGHT))
            data.AddQuantizedFloat(mAngularAcceleration.y,TheOnlineManager.AccelerationQuantizer);
        struct Quantized { static float acceleration(float value) {
            FloatQuantizer& quantizer=TheOnlineManager.AccelerationQuantizer;
            if(!(value<quantizer.GetMaxValue())) value=quantizer.GetMaxValue();
            if(quantizer.GetMinValue()>value) value=quantizer.GetMinValue();
            return value;
        } };
        data.AddQuantizedFloat(Quantized::acceleration(mLinearAcceleration.x),TheOnlineManager.AccelerationQuantizer);
        data.AddQuantizedFloat(Quantized::acceleration(mLinearAcceleration.y),TheOnlineManager.AccelerationQuantizer);
        data.AddQuantizedFloat(Quantized::acceleration(mLinearAcceleration.z),TheOnlineManager.AccelerationQuantizer);
    }
    if(priority_mask&PDP_MASK_NORMAL) {
        if(mInFlight || (priority_mask&PDP_MASK_INFLIGHT)) {
            data.AddQuantizedFloat(mAngularVelocity.x,TheOnlineManager.AVelocityQuantizer);
            data.AddQuantizedFloat(mAngularVelocity.z,TheOnlineManager.AVelocityQuantizer);
        }
        data.AddQuantizedFloat(mAngularVelocity.y,TheOnlineManager.AVelocityQuantizer);
        data.AddQuantizedFloat(mLinearVelocity.x,TheOnlineManager.VelocityQuantizer);
        data.AddQuantizedFloat(mLinearVelocity.y,TheOnlineManager.VelocityQuantizer);
        data.AddQuantizedFloat(mLinearVelocity.z,TheOnlineManager.VelocityQuantizer);
    }
    if(priority_mask&PDP_MASK_LOW) {
        if(!mInFlight && !(priority_mask&PDP_MASK_INFLIGHT)) {
            UMath::Matrix4 matrix;
            VU0_quattom4(mRotation,matrix);
            data.AddQuantizedFloat(VU0_Atan2(matrix.v2.z,-matrix.v2.x),TheOnlineManager.AngleQuantizer);
        } else {
            data.AddQuantizedFloat(mRotation.x,TheOnlineManager.MatrixQuantizer);
            data.AddQuantizedFloat(mRotation.y,TheOnlineManager.MatrixQuantizer);
            data.AddQuantizedFloat(mRotation.z,TheOnlineManager.MatrixQuantizer);
            data.AddQuantizedFloat(mRotation.w,TheOnlineManager.MatrixQuantizer);
        }
        data.AddQuantizedFloat(mPosition.x,TheOnlineManager.PositionQuantizerX);
        data.AddQuantizedFloat(mPosition.y,TheOnlineManager.PositionQuantizerY);
        data.AddQuantizedFloat(mPosition.z,TheOnlineManager.PositionQuantizerZ);
    }
    if(priority_mask&PDP_MASK_AESTHETIC) {
        data.AddQuantizedFloat(mSteering,TheOnlineManager.MatrixQuantizer);
        data.AddQuantizedFloat(mHandBrake,TheOnlineManager.ControlQuantizer);
        data.AddQuantizedFloat(mGas,TheOnlineManager.ControlQuantizer);
        data.AddQuantizedFloat(mBrake,TheOnlineManager.ControlQuantizer);
        data.AddQuantizedInt(mGear,TheOnlineManager.QuantInt3Bit);
        data.AddBool(mNOS);
    }
}

unsigned char ExtrapolatedCar::State::Import(float time,SmartBitStream& data,ePosDataPriorityMask priority_mask)
{
    mPriority=static_cast<unsigned char>(priority_mask);
    mTime=time;
    int repositionCount;
    data.GetQuantizedInt(repositionCount,TheOnlineManager.QuantInt2Bit);
    mInFlight=data.GetBits(1)!=0;
    if(priority_mask&PDP_MASK_CRITICAL) {
        const float accelerationTolerance=TheOnlineManager.AccelerationQuantizer.GetMaxError()*2.0f;
        mAngularAcceleration.x=0.0f;
        mAngularAcceleration.y=0.0f;
        mAngularAcceleration.z=0.0f;
        mAngularAcceleration.w=0.0f;
        if(!mInFlight || (priority_mask&PDP_MASK_INFLIGHT)) {
            data.GetQuantizedFloat(mAngularAcceleration.y,TheOnlineManager.AccelerationQuantizer);
            if((mAngularAcceleration.y<0.0f ? -mAngularAcceleration.y : mAngularAcceleration.y)<accelerationTolerance) mAngularAcceleration.y=0.0f;
        }
        mLinearAcceleration.x=0.0f;
        mLinearAcceleration.y=0.0f;
        mLinearAcceleration.z=0.0f;
        data.GetQuantizedFloat(mLinearAcceleration.x,TheOnlineManager.AccelerationQuantizer);
        if((mLinearAcceleration.x<0.0f ? -mLinearAcceleration.x : mLinearAcceleration.x)<accelerationTolerance) mLinearAcceleration.x=0.0f;
        data.GetQuantizedFloat(mLinearAcceleration.y,TheOnlineManager.AccelerationQuantizer);
        if((mLinearAcceleration.y<0.0f ? -mLinearAcceleration.y : mLinearAcceleration.y)<accelerationTolerance) mLinearAcceleration.y=0.0f;
        data.GetQuantizedFloat(mLinearAcceleration.z,TheOnlineManager.AccelerationQuantizer);
        if((mLinearAcceleration.z<0.0f ? -mLinearAcceleration.z : mLinearAcceleration.z)<accelerationTolerance) mLinearAcceleration.z=0.0f;
    }
    if(priority_mask&PDP_MASK_NORMAL) {
        mAngularVelocity.x=0.0f;
        mAngularVelocity.y=0.0f;
        mAngularVelocity.z=0.0f;
        mAngularVelocity.w=0.0f;
        if(mInFlight || (priority_mask&PDP_MASK_INFLIGHT)) {
            data.GetQuantizedFloat(mAngularVelocity.x,TheOnlineManager.AVelocityQuantizer);
            data.GetQuantizedFloat(mAngularVelocity.z,TheOnlineManager.AVelocityQuantizer);
        }
        data.GetQuantizedFloat(mAngularVelocity.y,TheOnlineManager.AVelocityQuantizer);
        if((mAngularVelocity.y<0.0f ? -mAngularVelocity.y : mAngularVelocity.y)<TheOnlineManager.AVelocityQuantizer.GetMaxError()*2.0f) mAngularVelocity.y=0.0f;
        const float velocityTolerance=TheOnlineManager.VelocityQuantizer.GetMaxError()*2.0f;
        data.GetQuantizedFloat(mLinearVelocity.x,TheOnlineManager.VelocityQuantizer);
        if((mLinearVelocity.x<0.0f ? -mLinearVelocity.x : mLinearVelocity.x)<velocityTolerance) mLinearVelocity.x=0.0f;
        data.GetQuantizedFloat(mLinearVelocity.y,TheOnlineManager.VelocityQuantizer);
        if((mLinearVelocity.y<0.0f ? -mLinearVelocity.y : mLinearVelocity.y)<velocityTolerance) mLinearVelocity.y=0.0f;
        data.GetQuantizedFloat(mLinearVelocity.z,TheOnlineManager.VelocityQuantizer);
        if((mLinearVelocity.z<0.0f ? -mLinearVelocity.z : mLinearVelocity.z)<velocityTolerance) mLinearVelocity.z=0.0f;
    }
    if(priority_mask&PDP_MASK_LOW) {
        if(!mInFlight && !(priority_mask&PDP_MASK_INFLIGHT)) {
            float angle;
            data.GetQuantizedFloat(angle,TheOnlineManager.AngleQuantizer);
            angle-=0.25f;
            angle-=static_cast<float>(std::floor(static_cast<double>(angle+0.5f)));
            UMath::Matrix4 matrix;
            VU0_MATRIX4setyrot(matrix,angle);
            VU0_m4toquat(matrix,mRotation);
        } else {
            data.GetQuantizedFloat(mRotation.x,TheOnlineManager.MatrixQuantizer);
            data.GetQuantizedFloat(mRotation.y,TheOnlineManager.MatrixQuantizer);
            data.GetQuantizedFloat(mRotation.z,TheOnlineManager.MatrixQuantizer);
            data.GetQuantizedFloat(mRotation.w,TheOnlineManager.MatrixQuantizer);
        }
        data.GetQuantizedFloat(mPosition.x,TheOnlineManager.PositionQuantizerX);
        data.GetQuantizedFloat(mPosition.y,TheOnlineManager.PositionQuantizerY);
        data.GetQuantizedFloat(mPosition.z,TheOnlineManager.PositionQuantizerZ);
    }
    if(priority_mask&PDP_MASK_AESTHETIC) {
        data.GetQuantizedFloat(mSteering,TheOnlineManager.MatrixQuantizer);
        data.GetQuantizedFloat(mHandBrake,TheOnlineManager.ControlQuantizer);
        data.GetQuantizedFloat(mGas,TheOnlineManager.ControlQuantizer);
        data.GetQuantizedFloat(mBrake,TheOnlineManager.ControlQuantizer);
        mGear=static_cast<unsigned char>(data.GetQuantizedInt(TheOnlineManager.QuantInt3Bit));
        mNOS=data.GetBits(1)!=0;
    }
    mBlend=0;
    mBlendRate=-1;
    return static_cast<unsigned char>(repositionCount);
}

#include "../../bware/inc/bMath.hpp"

#pragma optimize("y", off)
void ExtrapolatedCar::State::Extrapolate(float simtime)
{
    if(mBlendRate<0) {
        float duration=(simtime-mTime)*1.5f;
        if(!(duration<0.2f)) duration=0.2f;
        else if(duration<0.075f) duration=0.075f;
        mBlendRate=1.0f/duration;
    }
    while(mTime!=simtime) {
        const float remaining=simtime-mTime;
        float step=remaining;
        if(!(step<0.01666666753590107f)) step=0.01666666753590107f;
        else if(step<-0.01666666753590107f) step=-0.01666666753590107f;
        mLinearVelocity.x=static_cast<float>(static_cast<float>(step)*mLinearAcceleration.x+mLinearVelocity.x);
        mLinearVelocity.y=static_cast<float>(static_cast<float>(step)*mLinearAcceleration.y+mLinearVelocity.y);
        mLinearVelocity.z=static_cast<float>(static_cast<float>(step)*mLinearAcceleration.z+mLinearVelocity.z);
        mPosition.x=static_cast<float>(static_cast<float>(step)*mLinearVelocity.x+mPosition.x);
        mPosition.y=static_cast<float>(static_cast<float>(step)*mLinearVelocity.y+mPosition.y);
        mPosition.z=static_cast<float>(static_cast<float>(step)*mLinearVelocity.z+mPosition.z);
        if(!mInFlight) {
            mAngularVelocity.x=static_cast<float>(static_cast<float>(step)*mAngularAcceleration.x+mAngularVelocity.x);
            mAngularVelocity.y=static_cast<float>(static_cast<float>(step)*mAngularAcceleration.y+mAngularVelocity.y);
            mAngularVelocity.z=static_cast<float>(static_cast<float>(step)*mAngularAcceleration.z+mAngularVelocity.z);
            mAngularVelocity.w=static_cast<float>(static_cast<float>(step)*mAngularAcceleration.w+mAngularVelocity.w);
        }
        const bQuaternion rotation={mRotation.x,mRotation.y,mRotation.z,mRotation.w};
        const bQuaternion angularVelocity={mAngularVelocity.x,mAngularVelocity.y,mAngularVelocity.z,mAngularVelocity.w};
        bQuaternion derivative;
        PcMultiplyQuaternionsReversed(&rotation,&angularVelocity,&derivative);
        const float halfStep=static_cast<float>(step)*0.5f;
        mRotation.x=static_cast<float>(halfStep*derivative.x+mRotation.x);
        mRotation.y=static_cast<float>(halfStep*derivative.y+mRotation.y);
        mRotation.z=static_cast<float>(halfStep*derivative.z+mRotation.z);
        mRotation.w=static_cast<float>(halfStep*derivative.w+mRotation.w);
        NormalizeUMathVector4InPlace(mRotation);
        UMath::Matrix4 turn;
        VU0_MATRIX4setyrot(turn,static_cast<float>(static_cast<float>(step)*mAngularVelocity.y*0.15915493667125702f));
        const UMath::Vector3 acceleration=mLinearAcceleration;
        mLinearAcceleration.x=static_cast<float>((static_cast<float>(acceleration.z)*turn.v2.x+
                                                  static_cast<float>(acceleration.y)*turn.v1.x)+
                                                  static_cast<float>(acceleration.x)*turn.v0.x);
        mLinearAcceleration.y=static_cast<float>((static_cast<float>(acceleration.z)*turn.v2.y+
                                                  static_cast<float>(acceleration.y)*turn.v1.y)+
                                                  static_cast<float>(acceleration.x)*turn.v0.y);
        mLinearAcceleration.z=static_cast<float>((static_cast<float>(acceleration.z)*turn.v2.z+
                                                  static_cast<float>(acceleration.y)*turn.v1.z)+
                                                  static_cast<float>(acceleration.x)*turn.v0.z);
        mTime+=step;
    }
}
#pragma optimize("", on)

bool ExtrapolatedCar::State::Blend(State& blended,float t)
{
    if(mBlendRate<0) mBlendRate=13.333333015441895f;
    const float blend=static_cast<float>(t)*mBlendRate+mBlend;
    mBlend=static_cast<float>(blend);
    if(blend<1.0f) {
        const float factor=static_cast<float>(1.0f-(3.0f-2.0f*blend)*blend*blend);
        blended.mPosition.x-=mPosition.x;
        blended.mPosition.y-=mPosition.y;
        blended.mPosition.z-=mPosition.z;
        blended.mPosition.x=static_cast<float>(static_cast<float>(factor)*blended.mPosition.x+mPosition.x);
        blended.mPosition.y=static_cast<float>(static_cast<float>(factor)*blended.mPosition.y+mPosition.y);
        blended.mPosition.z=static_cast<float>(static_cast<float>(factor)*blended.mPosition.z+mPosition.z);
        blended.mLinearVelocity.x-=mLinearVelocity.x;
        blended.mLinearVelocity.y-=mLinearVelocity.y;
        blended.mLinearVelocity.z-=mLinearVelocity.z;
        blended.mLinearVelocity.x=static_cast<float>(static_cast<float>(factor)*blended.mLinearVelocity.x+mLinearVelocity.x);
        blended.mLinearVelocity.y=static_cast<float>(static_cast<float>(factor)*blended.mLinearVelocity.y+mLinearVelocity.y);
        blended.mLinearVelocity.z=static_cast<float>(static_cast<float>(factor)*blended.mLinearVelocity.z+mLinearVelocity.z);
        VU0_fastqslerp(mRotation,blended.mRotation,blended.mRotation,factor);
        blended.mAngularVelocity.x-=mAngularVelocity.x;
        blended.mAngularVelocity.y-=mAngularVelocity.y;
        blended.mAngularVelocity.z-=mAngularVelocity.z;
        blended.mAngularVelocity.x=static_cast<float>(static_cast<float>(factor)*blended.mAngularVelocity.x+mAngularVelocity.x);
        blended.mAngularVelocity.y=static_cast<float>(static_cast<float>(factor)*blended.mAngularVelocity.y+mAngularVelocity.y);
        blended.mAngularVelocity.z=static_cast<float>(static_cast<float>(factor)*blended.mAngularVelocity.z+mAngularVelocity.z);
        blended.mSteering=static_cast<float>((static_cast<float>(blended.mSteering)-mSteering)*factor+mSteering);
        blended.mGas=static_cast<float>((static_cast<float>(blended.mGas)-mGas)*factor+mGas);
        blended.mBrake=static_cast<float>((static_cast<float>(blended.mBrake)-mBrake)*factor+mBrake);
        blended.mHandBrake=static_cast<float>((static_cast<float>(blended.mHandBrake)-mHandBrake)*factor+mHandBrake);
        blended.mGear=mGear;
        blended.mNOS=mNOS;
        return false;
    }
    blended=*this;
    return true;
}

#include "../Sim/Simulation.h"
#include "../online/NetworkCore.hpp"
#include <cstdint>

struct HSIMABLE__;
HSIMABLE__* onlineCopMessageHandles[16]={};
static const unsigned int onlineCopVehicleTypes[7]={0xA3A1D182u,0xCC985356u,0x06465EB2u,0xE9EC1DF6u,0xB2F32FE2u,0x2E149EACu,0xA4EB6688u};

void ExtrapolatedCar::ExportStream(SmartBitStream& data,ePosDataPriorityMask priority_mask)
{
    mMutex->Lock();
    mLast=&mStateArray[mHead];
    mLast->Export(data,priority_mask,mRepositionCount);
    data.AddBool(mHasHeadset);
    mSaved=*mLast;
    mUpdateTime=TheOnlineManager.GetMasterTime();
    if(mCops) {
        for(CopMap::iterator current=mCops->begin();current!=mCops->end();++current) {
            int handleIndex=0;
            while(handleIndex<15 && onlineCopMessageHandles[handleIndex]!=current->first) ++handleIndex;
            if(handleIndex!=16) {
                data.AddQuantizedInt(handleIndex,TheOnlineManager.QuantInt4Bit);
                int typeIndex=0;
                while(typeIndex<7 && onlineCopVehicleTypes[typeIndex]!=current->second->mCarType) ++typeIndex;
                data.AddQuantizedInt(typeIndex,TheOnlineManager.QuantInt3Bit);
                current->second->ExportStream(data,priority_mask);
            }
        }
    }
    mMutex->Unlock();
}

void ExtrapolatedCar::ImportStream(SmartBitStream& data,ePosDataPriorityMask mask)
{
    if(Sim::GetState()!=Sim::STATE_ACTIVE) return;
    const float time=data.GetFloat();
    if(time<=mSaved.mTime) return;
    if(mask&PDP_MASK_AESTHETIC) mLastPriorityUpdateTime=time;
    mMutex->Lock();
    if(mLast->mBlend>0) {
        int next=mHead+1;
        if(next>=32) next=0;
        if(next==mTail) { mMutex->Unlock();return; }
        mLast=&mStateArray[mHead];
        mHead=next;
    }
    const float now=Sim::GetTime();
    *mLast=mSaved;
    if(now-mLastPriorityUpdateTime<1.2f) mLast->Extrapolate(time);
    else ::new(mLast) State;
    const unsigned char repositionCount=mLast->Import(time,data,mask);
    mHasHeadset=data.GetBits(1)!=0;
    if(repositionCount!=mRepositionCount || now-mLast->mTime>1.2f) {
        mLast->Blend(mSaved,0.2f);
        mRepositionCount=repositionCount;
    }
    mSaved=*mLast;
    mUpdateTime=TheOnlineManager.GetMasterTime();
    while(data.GetByteLengthRemaining()>1) {
        if(!mCops) {
            void* memory=gFastMem.Alloc(sizeof(CopMap),0);
            try { mCops=memory?::new(memory) CopMap:0; }
            catch(...) { gFastMem.Free(memory,sizeof(CopMap),0);throw; }
        }
        const int index=data.GetQuantizedInt(TheOnlineManager.QuantInt4Bit);
        // The sender searches seven keys. Code 7 selects the last PC entry at 008B2BFC.
        const int typeIndex=data.GetQuantizedInt(TheOnlineManager.QuantInt3Bit);
        const unsigned int type=typeIndex==7 ? 0xBB9B2938u : onlineCopVehicleTypes[typeIndex];
        HSIMABLE__* key=reinterpret_cast<HSIMABLE__*>(static_cast<std::uintptr_t>(index));
        std::pair<CopMap::iterator,bool> result=mCops->insert(std::make_pair(key,static_cast<ExtrapolatedCar*>(0)));
        if(result.second) result.first->second=new ExtrapolatedCar(type);
        result.first->second->ImportStream(data,mask);
    }
    mMutex->Unlock();
}

// PC 007407C0 and 00740C90. Capture simulation state independently of
// the packet's priority mask. The network input only carries yaw on land.
#include "../Interfaces/simables/IVehicle.h"
#include "../Interfaces/simables/IRigidBody.h"
#include "../Interfaces/simables/ICollisionBody.h"
#include "../Interfaces/simables/IInput.h"
#include "../Interfaces/simables/IEngine.h"
#include "../Interfaces/simables/ITransmission.h"
#include "../Interfaces/simables/ISuspension.h"
#include "../Interfaces/simables/IAI.h"
#include "../Physics/PVehicle.h"
#include "../Physics/dynamics/inertia.h"
#include "WCollisionMgr.h"
#include "../../tools/attribsys/runtime/attribsys.h"

void ExtrapolatedCar::State::Import(const ISimable* simable,float time)
{
    IInput* input=simable->PcQueryInterface<IInput>();
    if(input) {
        const InputControls& controls=input->GetControls();
        mSteering=controls.fSteering;
        mGas=controls.fGas;
        mBrake=controls.fBrake;
        mHandBrake=controls.fHandBrake;
        IEngine* engine=simable->PcQueryInterface<IEngine>();
        mNOS=engine && engine->GetNOSCapacity()>0.0f && controls.fNOS;
    }
    ITransmission* transmission=simable->PcQueryInterface<ITransmission>();
    if(transmission) {
        const int gear=transmission->GetGear();
        mGear=static_cast<unsigned char>(gear<0 ? 0 : gear>7 ? 7 : gear);
    }
    ISuspension* suspension=simable->PcQueryInterface<ISuspension>();
    mInFlight=suspension && (!suspension->GetNumWheels() ||
        suspension->GetNumWheelsOnGround()<static_cast<int>(suspension->GetNumWheels()));

    const IRigidBody* body=simable->GetRigidBody();
    if(!body) return;
    mPosition=body->GetPosition();
    mLinearVelocity=body->GetLinearVelocity();
    mRotation=body->GetOrientation();
    const UMath::Vector3& angular=body->GetAngularVelocity();
    mAngularVelocity.x=angular.x;
    mAngularVelocity.y=angular.y;
    mAngularVelocity.z=angular.z;
    ICollisionBody* collision=simable->PcQueryInterface<ICollisionBody>();
    if(collision) {
        const float x=mLinearVelocity.x,y=mLinearVelocity.y,z=mLinearVelocity.z;
        if((static_cast<double>(x)*x+static_cast<double>(y)*y)+static_cast<double>(z)*z>1.0 &&
           !collision->HasHadCollision()) {
            const float inverseMass=body->GetOOMass();
            const UMath::Vector3& force=collision->GetForce();
            mLinearAcceleration.x=force.x*inverseMass;
            mLinearAcceleration.y=force.y*inverseMass;
            mLinearAcceleration.z=force.z*inverseMass;
        } else mLinearAcceleration=UMath::Vector3::kZero;
        Dynamics::Inertia::Tensor tensor(collision->GetInertiaTensor());
        UMath::Matrix4 inverse;
        tensor.GetInverseWorldTensor(collision->GetMatrix4(),inverse);
        UMath::Vector3 acceleration;
        PcRotateVector3ByMatrix4(collision->GetTorque(),inverse,acceleration);
        mAngularAcceleration.x=acceleration.x;
        mAngularAcceleration.y=acceleration.y;
        mAngularAcceleration.z=acceleration.z;
    }
    mBlendRate=13.333333015441895f;
    mBlend=1.0f;
    mTime=time;
}

void ExtrapolatedCar::State::Export(ISimable* simable) const
{
    IRigidBody* body=simable->GetRigidBody();
    if(!body) return;
    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    bool airborne=true;
    if(vehicle && vehicle->GetPhysicsMode()!=PHYSICS_MODE_EMULATED) {
        ISuspension* suspension=simable->PcQueryInterface<ISuspension>();
        if(suspension && suspension->GetNumWheelsOnGround()) airborne=false;
    }
    if(mInFlight && airborne) {
        body->SetPosition(mPosition);
        body->SetOrientation(mRotation);
        body->SetLinearVelocity(mLinearVelocity);
        const UMath::Vector3 angular={mAngularVelocity.x,mAngularVelocity.y,mAngularVelocity.z};
        body->SetAngularVelocity(angular);
    } else {
        UMath::Vector3 position=mPosition, velocity=mLinearVelocity;
        if(vehicle) {
            const float dy=position.y-body->GetPosition().y;
            if(dy>-10.0f && dy<10.0f) {
                position.y=body->GetPosition().y;
                velocity.y=body->GetLinearVelocity().y;
            }
        }
        if(std::fabs(position.x-body->GetPosition().x)>TheOnlineManager.PositionQuantizerX.GetMaxError() &&
           std::fabs(position.z-body->GetPosition().z)>TheOnlineManager.PositionQuantizerZ.GetMaxError())
            body->SetPosition(position);
        body->SetLinearVelocity(velocity);
        UMath::Matrix4 matrix;
        VU0_quattom4(mRotation,matrix);
        const float heading=VU0_Atan2(matrix.v2.z,-matrix.v2.x);
        body->GetMatrix4(matrix);
        const float turn=heading-VU0_Atan2(matrix.v2.z,-matrix.v2.x);
        MATRIX4_multyrot(&matrix,turn,&matrix);
        body->SetOrientation(matrix);
        UMath::Vector3 angular;
        angular.x=body->GetAngularVelocity().x;
        angular.y=mAngularVelocity.y;
        angular.z=body->GetAngularVelocity().z;
        body->SetAngularVelocity(angular);
    }
    IInput* input=simable->PcQueryInterface<IInput>();
    if(input) {
        input->SetControlSteering(mSteering);
        input->SetControlGas(mGas);
        input->SetControlBrake(mBrake);
        input->SetControlHandBrake(mHandBrake);
        input->SetControlNOS(mNOS);
    }
    ITransmission* transmission=simable->PcQueryInterface<ITransmission>();
    if(transmission && (mGear<G_FIRST || transmission->GetGear()<G_FIRST))
        transmission->Shift(static_cast<GearID>(mGear));
}

// PC 00734B60, 00734B90, 0074D430
void ExtrapolatedCar::State::SetOnGround(IVehicle* vehicle)
{
    UMath::Vector3 forward;
    VU0_ExtractZAxis3FromQuat(mRotation,forward);
    vehicle->SetVehicleOnGround(mPosition,forward);
}

bool ExtrapolatedCar::State::IsValidPosition()
{
    WCollisionMgr manager(0,3);
    float height;
    return manager.GetWorldHeightAtPointRigorous(mPosition,height,0);
}

ISimable* ExtrapolatedCar::State::SpawnVehicle(unsigned int carType)
{
    if(!carType) carType=Attrib::StringToKey("911turbo");
    UMath::Vector3 forward;
    VU0_ExtractZAxis3FromQuat(mRotation,forward);
    const VehicleParams params(0,DRIVER_REMOTE,carType,forward,mPosition,2u,0,0);
    return ISimable::CreateInstance(UCrc32("PVehicle"),params);
}

// PC 00760700. Only a player owns the nested police stream.
void ExtrapolatedCar::ExportSimable(ISimable* simable)
{
    if(!simable) return;
    mMutex->Lock();
    mStateArray[mHead].Import(simable,Sim::GetTime());
    if(simable->IsPlayer()) {
        if(mCops) {
            CopMap::iterator current=mCops->begin();
            while(current!=mCops->end()) {
                CopMap::iterator entry=current++;
                if(ISimable::FindInstance(entry->first)) continue;
                for(int slot=0;slot<15;++slot)
                    if(onlineCopMessageHandles[slot]==entry->first) onlineCopMessageHandles[slot]=0;
                delete entry->second;
                mCops->erase(entry);
            }
        }
        const IVehicle::List& cops=IVehicle::GetList(VEHICLE_AICOPS);
        for(unsigned int i=0;i<cops.size();++i) {
            IVehicle* vehicle=cops[i];
            if(!vehicle->IsActive() || vehicle->IsAnimating() || vehicle->IsDestroyed()) continue;
            if(!mCops) {
                void* memory=gFastMem.Alloc(sizeof(CopMap),0);
                if(!memory) break;
                try { mCops=::new(memory) CopMap; }
                catch(...) { gFastMem.Free(memory,sizeof(CopMap),0);mMutex->Unlock();throw; }
            }
            ISimable* cop=vehicle->GetSimable();
            if(!cop) continue;
            HSIMABLE handle=cop->GetInstanceHandle();
            std::pair<CopMap::iterator,bool> entry=mCops->insert(
                std::make_pair(handle,static_cast<ExtrapolatedCar*>(0)));
            if(entry.second) {
                for(int slot=0;slot<15;++slot) {
                    if(!onlineCopMessageHandles[slot]) {
                        onlineCopMessageHandles[slot]=handle;
                        break;
                    }
                }
                entry.first->second=new ExtrapolatedCar(vehicle->GetVehicleKey());
            }
            entry.first->second->ExportSimable(cop);
        }
    }
    mMutex->Unlock();
}

// PC 0075E210. mHead is one past the last packet. Keep the oldest
// state available until its successor has finished blending.
void ExtrapolatedCar::ImportSimable(ISimable* simable,float dT,float simTime)
{
    if(!simable) return;
    if(mCollisionTime==0.0f) {
        ICollisionBody* collision=simable->PcQueryInterface<ICollisionBody>();
        if(collision && collision->HasHadCollision()) mCollisionTime=simTime+0.2f;
    }

    mMutex->Lock();
    State& oldest=mStateArray[mTail];
    if(!mPaused && mCollisionTime>0.0f &&
       (!(oldest.mPriority&PDP_MASK_LOW) || oldest.mTime<=mCollisionTime)) {
        oldest.Import(simable,mCollisionTime);
    } else {
        oldest.Extrapolate(simTime);
        mCollisionTime=0.0f;
    }
    mBlended=oldest;
    for(int index=(mTail+1)&31;index!=mHead;index=(index+1)&31) {
        State& state=mStateArray[index];
        if(state.mTime<=mCollisionTime) mTail=index;
        else {
            state.Extrapolate(simTime);
            if(state.Blend(mBlended,dT)) mTail=index;
        }
    }

    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    if(vehicle) {
        const bool current=simTime-mLastPriorityUpdateTime<1.2f;
        if(std::fabs(simTime-mSaved.mTime)*2.0f>=1.2f) {
            if(vehicle->GetPhysicsMode()!=PHYSICS_MODE_INACTIVE)
                vehicle->SetPhysicsMode(PHYSICS_MODE_INACTIVE);
            mHasHeadset=false;
            mActive=false;
        } else if(vehicle->GetPhysicsMode()!=PHYSICS_MODE_SIMULATED) mActive=true;
        else if(vehicle->IsOffWorld() || !current) mActive=false;

        bool reset=false;
        if(mUseDriverAI) {
            IHumanAI* driver=simable->PcQueryInterface<IHumanAI>();
            if(driver) driver->SetAiControl(false);
            mUseDriverAI=false;
            reset=true;
        }
        if(mActive) {
            const bool valid=vehicle->GetPhysicsMode()==PHYSICS_MODE_INACTIVE ?
                mBlended.IsValidPosition() : !vehicle->IsOffWorld();
            if(vehicle->GetPhysicsMode()!=PHYSICS_MODE_SIMULATED && valid && current) {
                vehicle->SetPhysicsMode(PHYSICS_MODE_SIMULATED);
                reset=true;
            } else if(mPaused) reset=true;
        } else if(vehicle->GetPhysicsMode()==PHYSICS_MODE_SIMULATED) {
            vehicle->SetPhysicsMode(PHYSICS_MODE_EMULATED);
            reset=false;
        }
        mLastPhysicsMode=vehicle->GetPhysicsMode();
        if(reset) mBlended.SetOnGround(vehicle);
        if(vehicle->IsActive() && !mUseDriverAI) mBlended.Export(simable);
    }

    if(mCops) {
        CopMap::iterator current=mCops->begin();
        while(current!=mCops->end()) {
            CopMap::iterator entry=current++;
            const unsigned int index=reinterpret_cast<unsigned int>(entry->first);
            if(index>=16) continue;
            ExtrapolatedCar* state=entry->second;
            ISimable* cop=ISimable::FindInstance(onlineCopMessageHandles[index]);
            if(!cop) {
                cop=state->mLast->SpawnVehicle(state->mCarType);
                if(!cop) continue;
                onlineCopMessageHandles[index]=cop->GetInstanceHandle();
            }
            state->ImportSimable(cop,dT,simTime);
            if(mSaved.mTime>state->mSaved.mTime) {
                cop->Kill();
                onlineCopMessageHandles[index]=0;
                delete state;
                mCops->erase(entry);
            }
        }
    }
    mMutex->Unlock();
}
