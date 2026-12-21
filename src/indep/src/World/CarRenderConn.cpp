#include <float.h>
#include "CarRenderInfo.hpp"
#include "../Render/RenderConn.h"

int GetCarPartIDFromCrc(UCrc32 crc);

void RenderConn::Pkt_Car_Service::HidePart(const UCrc32& partname)
{
    int id=GetCarPartIDFromCrc(partname);
    if(id>0 && id<76) mPartState.Set(static_cast<unsigned int>(id));
}

#include "CarRenderConn.h"
#include "../ecstasy/eMath.hpp"
#include "../../libs/support/utility/UMath.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../interfaces/simactivities/INIS.h"
#include "../World/WWorldPos.h"
#include "../Sim/SimSurface.h"
#include "Skids.hpp"
#include "../../libs/support/utility/FastMem.h"

// Original CPP-local type FDR30@0182F2D0. PC vector alignment differs from PS2.
struct TireState : public bTNode<TireState> {
    struct Effect {
        bool mNeedsLazyInit;
        unsigned int mEmitterKey;
        EmitterGroup* mGroup;
        float mMinVel,mMaxVel;
        int mZeroParticleFrameCount; // Native+14; explicitly provisional R20 name.
        Effect() : mNeedsLazyInit(false),mEmitterKey(0),mGroup(0),mMinVel(0.0f),mMaxVel(0.0f),mZeroParticleFrameCount(0) {}
        ~Effect() { if (mGroup) mGroup->UnSubscribe(); }
        void ResetGroup() {
            mGroup=0; mEmitterKey=0; mMinVel=0.0f; mMaxVel=0.0f;
            mZeroParticleFrameCount=0; mNeedsLazyInit=true;
        }
        void LazyInit();
        void Set(const TireEffectRecord& record);
        void Update(float,const bVector3*,const bMatrix4*,float,const bVector4&);
        EmitterGroup* GetEmitterGroup();
    };
    __declspec(align(16)) bVector4 mPrevTirePos;
    WWorldPos mWPos;
    SkidMaker mSkidMaker;
    bVector4 mTirePos,mGroundPos;
    float mRoll;
    bool mRaining,mFlat;
    SimSurface mSurface;
    Effect mSlipFX,mSkidFX,mDriveFX;
    TireState();
    ~TireState();
    static void* operator new(std::size_t size) { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* mem,std::size_t size) {
        if (mem) gFastMem.Free(mem,static_cast<unsigned int>(size),0);
    }
    void UpdateWorld(const WCollider* wc,bool rain,bool flat);
    void KillSkids();
    void DoFX(float,float,float,const bVector3*,const bMatrix4*,float);
    void DoSkids(float,const bVector3*,const bMatrix4*,const bMatrix4*,float);
private:
    void SetSurface(const SimSurface& surface);
};
// Original own symbol0182F2AC; native constructor74549E..7454B4 links
// this actual list at009B3520. The bTList constructor initializes its sentinel.
#pragma bss_seg(push, ".bss$W44")
bTList<TireState> gTireStateList;
#pragma bss_seg(pop)

// PC00738C60; callback keeps the original named inline reset boundary.
void NotifyTireStateEffectOfEmitterDelete(void* tire_state_effect,EmitterGroup* grp )
{
    static_cast<TireState::Effect*>(tire_state_effect)->ResetGroup();
}
// PC007451D0; all early returns and temporary Attrib cleanup retained.
void TireState::Effect::LazyInit()
{
    if (mGroup) { mGroup->mFlags|=0x80000u; mGroup->UnSubscribe(); }
    mGroup=0;
    if (mEmitterKey==0 || mEmitterKey==0xEEC2271Au) return;
    Attrib::Gen::emittergroup atr(mEmitterKey,0,0);
    if (!atr.mCollection) return;
    mGroup=gEmitterSystem.CreateEmitterGroup(atr.GetConstCollection(),0x40000000u);
    if (mGroup) {
        mGroup->Enable();
        mGroup->SubscribeToDeletion(this,NotifyTireStateEffectOfEmitterDelete);
    }
    mNeedsLazyInit=false;
    mZeroParticleFrameCount=0;
}
// PC00738EA4..00738ED8; full original Set body in SetSurface.
void TireState::Effect::Set(const TireEffectRecord& record)
{
    unsigned int collection=record.mEmitter.GetCollectionKey();
    mMinVel=record.mMinSpeed;
    mMaxVel=record.mMaxSpeed;
    if (mEmitterKey!=collection) {
        mEmitterKey=collection;
        mNeedsLazyInit=true;
        mZeroParticleFrameCount=0;
    }
}
// PC007453A0; all explicit source and automatic member construction retained.
TireState::TireState() : mWPos(0.025f),mSkidMaker()
{
    mRoll=0.0f;
    mPrevTirePos.x=0.0f; mPrevTirePos.y=0.0f; mPrevTirePos.z=0.0f; mPrevTirePos.w=0.0f;
    mTirePos.x=0.0f; mTirePos.y=0.0f; mTirePos.z=0.0f; mTirePos.w=0.0f;
    mGroundPos.x=0.0f; mGroundPos.y=0.0f; mGroundPos.z=0.0f; mGroundPos.w=0.0f;
    SetSurface(SimSurface::kNull);
    mRaining=false;
    mFlat=false;
    bNode* new_prev=gTireStateList.HeadNode.Prev;
    new_prev->Next=this;
    gTireStateList.HeadNode.Prev=this;
    Prev=new_prev;
    Next=&gTireStateList.HeadNode;
}
// PC007454D0. Effect members, SimSurface and SkidMaker clean up automatically.
TireState::~TireState()
{
    KillSkids();
    bNode* next_node=Next;
    bNode* prev_node=Prev;
    prev_node->Next=next_node;
    next_node->Prev=prev_node;
}
// PC00738D40, independently referenced jump00736B50.
void TireState::KillSkids() { mSkidMaker.MakeNoSkid(); }
// PC007451A0.
void KillSkidsOnRaceRestart()
{
    for (TireState* ts=static_cast<TireState*>(gTireStateList.HeadNode.Next);
         ts!=reinterpret_cast<TireState*>(&gTireStateList.HeadNode);ts=static_cast<TireState*>(ts->Next)) ts->KillSkids();
    DeleteAllSkids();
}
// PC00738D50; independent range selection order slip/slide/drive retained.
void TireState::SetSurface(const SimSurface& surface)
{
    unsigned int numslip=surface.Num_TireSlipEffects();
    unsigned int numslide=surface.Num_TireSlideEffects();
    unsigned int numdrive=surface.Num_TireDriveEffects();
    unsigned int slip_index=mFlat && numslip>2 ? 2 : (mRaining && numslip>1 ? 1 : 0);
    unsigned int slide_index=mFlat && numslide>2 ? 2 : (mRaining && numslide>1 ? 1 : 0);
    unsigned int drive_index=mFlat && numdrive>2 ? 2 : (mRaining && numdrive>1 ? 1 : 0);
    const TireEffectRecord& slip_record=surface.TireSlipEffects(slip_index);
    const TireEffectRecord& slide_record=surface.TireSlideEffects(slide_index);
    const TireEffectRecord& drive_record=surface.TireDriveEffects(drive_index);
    mSurface.Change(surface.GetConstCollection());
    mSlipFX.Set(slip_record);
    mDriveFX.Set(drive_record);
    mSkidFX.Set(slide_record);
}
// PC00738F50; coordinate conversion and effect-refresh predicates follow PC.
void TireState::UpdateWorld(const WCollider* wc,bool rain,bool flat)
{
    UMath::Vector3 pt;
    pt.x=-mTirePos.y;pt.y=mTirePos.z;pt.z=mTirePos.x;
    mWPos.FindClosestFace(wc,pt,true);
    if (mSurface.GetConstCollection()!=mWPos.GetSurface() || mRaining!=rain || mFlat!=flat) {
        mFlat=flat;
        mRaining=rain;
        SetSurface(SimSurface(mWPos.GetSurface()));
    }
    UMath::Vector3 ground=pt;
    float ground_height=mWPos.HeightAtPoint(ground);
    mGroundPos.y=-ground.x;
    mGroundPos.z=ground_height;
    mGroundPos.x=ground.z;
}

// PC-only global spelling provisional: native 008F2260 scales animation ranges.
extern float renderModifier;
// PC00739060: explicitly empty original override, installed at native vtable008B5250.
void CarRenderConn::OnAttributeChange(const Attrib::Collection* collection ,unsigned int attribkey ) {}
// PC00739070.
void CarRenderConn::OnEvent(EventID id)
{
    switch (id) {
    case E_MISS_SHIFT: SetFlag(CF_MISSSHIFT,true); break;
    case E_UPSHIFT: mShifting=1.0f; break;
    case E_DOWNSHIFT: mShifting=-1.0f; break;
    default: break;
    }
}
// Complete inline body in PC007459F7..00745A39. Unordered distance is accepted.
bool CarRenderConn::TestVisibility(float distance)
{
    if (INIS::Get()) return true;
    if (IsViewAnchor()) return true;
    bool visible=mLastVisibleFrame>=mLastRenderFrame && mLastVisibleFrame!=0;
    if (!visible) return false;
    return !(mDistanceToView>distance);
}
// PC00745BC0. Bit tests and final three stores retain native order.
void CarRenderConn::UpdateParts(float dT ,const RenderConn::Pkt_Car_Service& data)
{
    if (mPartState.Words[0]==data.mPartState.Words[0] &&
        mPartState.Words[1]==data.mPartState.Words[1] &&
        mPartState.Words[2]==data.mPartState.Words[2]) return;
    for (unsigned int i=0;i<76;++i) {
        if (((data.mPartState.Words[i>>5]>>(i&31))&1u)!=((mPartState.Words[i>>5]>>(i&31))&1u)) {
            if ((data.mPartState.Words[i>>5]>>(i&31))&1u) HidePart(static_cast<CAR_PART_ID>(i));
            else ShowPart(static_cast<CAR_PART_ID>(i));
        }
    }
    mPartState.Words[0]=data.mPartState.Words[0];
    mPartState.Words[1]=data.mPartState.Words[1];
    mPartState.Words[2]=data.mPartState.Words[2];
}
// PC00747510: hide transition only; engine effects precede pipe effects.
void CarRenderConn::Hide(bool b)
{
    if (GetFlag(CF_HIDDEN)==b) return;
    SetFlag(CF_HIDDEN,b);
    if (!b) return;
    mAnimTime=0.0f;
    for (int i=0;i<4;++i) mTireState[i]->KillSkids();
    VehicleRenderConn::Hide();
    for (Effect* effect=static_cast<Effect*>(mEngineEffects.HeadNode.Next);
         effect!=reinterpret_cast<Effect*>(&mEngineEffects.HeadNode);effect=static_cast<Effect*>(effect->Next)) effect->Stop();
    for (Effect* effect=static_cast<Effect*>(mPipeEffects.HeadNode.Next);
         effect!=reinterpret_cast<Effect*>(&mPipeEffects.HeadNode);effect=static_cast<Effect*>(effect->Next)) effect->Stop();
}
// PC00756660; short circuit, packet construction and failure cleanup retained.
void CarRenderConn::OnFetch(float dT)
{
    bool visible=(mLastVisibleFrame>=mLastRenderFrame && mLastVisibleFrame!=0) || IsViewAnchor();
    RenderConn::Pkt_Car_Service data(visible,mDistanceToView);
    if (Service(&data)) { Hide(false); Update(data,dT); }
    else Hide(true);
}
// PC007459F0. PC conversion constant is 0.017453f, not a higher precision pi/180.
void CarRenderConn::UpdateSteering(float dT,const RenderConn::Pkt_Car_Service& data)
{
    if (!TestVisibility(renderModifier*100.0f)) {
        mSteering[1]=0.0f; mSteering[0]=0.0f; return;
    }
    float maxsteer=GetAttributes().MaxTireSteer()*0.017453f;
    float steer_delta=static_cast<float>((static_cast<float>(dT)*GetAttributes().SteerSpeed())*0.017453f);
    {
        float newangle=data.mSteering[0];
        if (static_cast<float>(newangle)-steer_delta>mSteering[0]) mSteering[0]+=steer_delta;
        else if (static_cast<float>(newangle)+steer_delta<mSteering[0]) mSteering[0]-=steer_delta;
        else mSteering[0]=newangle;
        newangle=mSteering[0];
        if (!(newangle<maxsteer)) newangle=maxsteer;
        if (-maxsteer>newangle) newangle=-maxsteer;
        mSteering[0]=newangle;
    }
    {
        float newangle=data.mSteering[1];
        if (static_cast<float>(newangle)-steer_delta>mSteering[1]) mSteering[1]+=steer_delta;
        else if (static_cast<float>(newangle)+steer_delta<mSteering[1]) mSteering[1]-=steer_delta;
        else mSteering[1]=newangle;
        newangle=mSteering[1];
        if (!(newangle<maxsteer)) newangle=maxsteer;
        if (-maxsteer>newangle) newangle=-maxsteer;
        mSteering[1]=newangle;
    }
}
// PC0075D710: explicit list cleanup, four native class deletes, then automatic
// list/attribute/base cleanup. PC has no IAttributeable::UnRegister call.
CarRenderConn::~CarRenderConn()
{
    mPipeEffects.DeleteAllElements();
    mEngineEffects.DeleteAllElements();
    for (int i=0;i<4;++i) delete mTireState[i];
}
// PC007561C0: all native effect priorities, repeated reads and early returns.
#pragma optimize("y", off)
void CarRenderConn::UpdateEffects(const RenderConn::Pkt_Car_Service& data,float dT)
{
    if (!TestVisibility(renderModifier*80.0f)) {
        for (Effect* pipe_effect=static_cast<Effect*>(mPipeEffects.HeadNode.Next);
             pipe_effect!=reinterpret_cast<Effect*>(&mPipeEffects.HeadNode);pipe_effect=static_cast<Effect*>(pipe_effect->Next)) pipe_effect->Stop();
        for (Effect* engine_effect=static_cast<Effect*>(mEngineEffects.HeadNode.Next);
             engine_effect!=reinterpret_cast<Effect*>(&mEngineEffects.HeadNode);engine_effect=static_cast<Effect*>(engine_effect->Next)) engine_effect->Stop();
        return;
    }
    unsigned int damage_key=GetAttributes().DamageEffect().GetCollectionKey();
    unsigned int death_key=GetAttributes().DeathEffect().GetCollectionKey();
    unsigned int engine_key=GetAttributes().EngineBlownEffect().GetCollectionKey();
    unsigned int missshift_key=GetAttributes().MissShiftEffect().GetCollectionKey();
    unsigned int nos_key=GetAttributes().NOSEffect().GetCollectionKey();
    for (Effect* pipe_effect=static_cast<Effect*>(mPipeEffects.HeadNode.Next);
         pipe_effect!=reinterpret_cast<Effect*>(&mPipeEffects.HeadNode);pipe_effect=static_cast<Effect*>(pipe_effect->Next)) {
        if (data.mNos) pipe_effect->Update(&mRenderMatrix,nos_key,dT,1.0f,GetVelocity());
        else if (GetFlag(CF_MISSSHIFT)) pipe_effect->Fire(&mRenderMatrix,missshift_key,1.0f,GetVelocity());
        else if (GetFlag(CF_BLOWOFF) && mShifting!=0.0f) pipe_effect->Update(&mRenderMatrix,nos_key,dT,1.0f,GetVelocity());
        else pipe_effect->Stop();
    }
    for (Effect* engine_effect=static_cast<Effect*>(mEngineEffects.HeadNode.Next);
         engine_effect!=reinterpret_cast<Effect*>(&mEngineEffects.HeadNode);engine_effect=static_cast<Effect*>(engine_effect->Next)) {
        if (death_key && data.mHealth<=0.0f) engine_effect->Update(&mRenderMatrix,death_key,dT,1.0f,GetVelocity());
        else if (damage_key && data.mHealth<=0.5f) engine_effect->Update(&mRenderMatrix,damage_key,dT,1.0f,GetVelocity());
        else if (data.mEngineBlown) engine_effect->Update(&mRenderMatrix,engine_key,dT,1.0f,GetVelocity());
        else engine_effect->Stop();
    }
    SetFlag(CF_MISSSHIFT,false);
}
#pragma optimize("", on)

#include "../physics/PhysicsInfo.hpp"
#include "../physics/PhysicsUpgrades.hpp"
// PC0075D320. Native defaults, named member construction, partial inherited ABI.
CarRenderConn::CarRenderConn(const Sim::ConnectionData& data,CarType ct,RenderConn::Pkt_Car_Open* oc)
    : VehicleRenderConn(data,ct),IAttributeable(),
      mAttributes(static_cast<const Attrib::Collection*>(0),0,0),
      mPhysics(static_cast<const Attrib::Collection*>(0),0,0),
      mTirePhysics(static_cast<const Attrib::Collection*>(0),0,0),
      mExtraBodyAngle(UMath::Vector2::kZero),mFlatTireAngle(UMath::Vector3::kZero),
      mWheelHop(UMath::Vector3::kZero),mRoadNoise(UMath::Vector3::kZero),
      mEnginePower(0.0f),mAnimTime(0.0f),mShiftPitchAngle(0.0f),mEngineTorqueAngle(0.0f),
      mEngineVibrationAngle(0.0f),mEnginePitchAngle(0.0f),
      mLastRenderFrame(0),mLastVisibleFrame(0),mDistanceToView(0.0f),mFlashTime(0.0f),mShifting(0.0f),
      mUsage(oc->mUsage),mFlags(0)
{
    mRenderMatrix.v0.x=1.0f;mRenderMatrix.v0.y=0.0f;mRenderMatrix.v0.z=0.0f;mRenderMatrix.v0.w=0.0f;
    mRenderMatrix.v1.x=0.0f;mRenderMatrix.v1.y=1.0f;mRenderMatrix.v1.z=0.0f;mRenderMatrix.v1.w=0.0f;
    mRenderMatrix.v2.x=0.0f;mRenderMatrix.v2.y=0.0f;mRenderMatrix.v2.z=1.0f;mRenderMatrix.v2.w=0.0f;
    mRenderMatrix.v3.x=0.0f;mRenderMatrix.v3.y=0.0f;mRenderMatrix.v3.z=0.0f;mRenderMatrix.v3.w=1.0f;
    mPhysics=Attrib::Gen::pvehicle(oc->mPhysicsKey,0,0);
    mTirePhysics=Attrib::Gen::tires(mPhysics.tires(0),0,0);
    mSteering[0]=mSteering[1]=0.0f;
    for (unsigned int i=0;i<4;++i) {
        mTireState[i]=new TireState;
        GetAttributes().TireOffsets(reinterpret_cast<UMath::Vector4&>(mTirePositions[i]),i);
        mTireRadius[i]=mTirePositions[i].w>0.1f ? mTirePositions[i].w : 0.1f;
        mTirePositions[i].w=0.0f;
        mTireState[i]->mPrevTirePos.x=0.0f;mTireState[i]->mPrevTirePos.y=0.0f;
        mTireState[i]->mPrevTirePos.z=0.0f;mTireState[i]->mPrevTirePos.w=0.0f;
        mPhysicsRadius[i]=Physics::Info::WheelDiameter(mTirePhysics,i<2)*0.5f;
    }
    mMaxWheelRenderDeltaAngle=0.29670101404190063f;
    Load(oc->mWorldID,oc->mUsage,!oc->mSpoolLoad,oc->mCustomizations);
    SetFlag(CF_ISPLAYER,oc->mUsage==0);
    if (mUsage==0 || mUsage==2) {
        int engine_level=Physics::Upgrades::GetLevel(mPhysics,Physics::Upgrades::PUT_ENGINE);
        int max_engine_level=Physics::Upgrades::GetMaxLevel(mPhysics,Physics::Upgrades::PUT_ENGINE);
        if (engine_level!=0 || max_engine_level==0) SetFlag(CF_BLOWOFF,true);
    }
}
Sim::Connection::Prototype _CarRenderConn(UCrc32("CarRenderConn"),&CarRenderConn::Construct);

// PC0075E6C0. Original Sim::Connection class allocator, not a global new gate.
Sim::Connection* CarRenderConn::Construct(const Sim::ConnectionData& data)
{
    RenderConn::Pkt_Car_Open* oc=static_cast<RenderConn::Pkt_Car_Open*>(data.pkt);
    CarType ct=CarPartDB.GetCarType(oc->mModelHash);
    if (ct==-1 || ct>=84) return 0;
    return new CarRenderConn(data,ct,oc);
}

// PC00738CE0. Stores x before re-reading source for y and z, including alias cases.
void bRotateVector(bVector3* dest,const bMatrix4* m,const bVector3* v)
{
    const long double zx=static_cast<long double>(m->v2.x)*v->z;
    dest->x=static_cast<float>((zx+static_cast<long double>(m->v1.x)*v->y)+static_cast<long double>(m->v0.x)*v->x);
    const long double zy=static_cast<long double>(m->v2.y)*v->z;
    dest->y=static_cast<float>((zy+static_cast<long double>(m->v0.y)*v->x)+static_cast<long double>(m->v1.y)*v->y);
    const long double zz=static_cast<long double>(m->v2.z)*v->z;
    dest->z=static_cast<float>((zz+static_cast<long double>(m->v0.z)*v->x)+static_cast<long double>(m->v1.z)*v->y);
}


#include "../World/interfaces/IVehicleDamageBehaviour.h"
#include <cstdint>
#include <cmath>
extern float RealTimeElapsed;

// PC00738C80..00738CAC. The PC worker's original method spelling is not
// established; it is distinct from the deletion callback's ResetGroup.
static void ReleaseTireEffectGroupForIdle(TireState::Effect& effect)
{
    if(effect.mGroup) {
        effect.mGroup->mFlags|=0x80000u;
        effect.mGroup->UnSubscribe();
    }
    effect.mNeedsLazyInit=true;effect.mGroup=0;effect.mZeroParticleFrameCount=0;
}

// Whole native00745290..0074539B; own original Effect::Update0182FDD4.
void TireState::Effect::Update(float speed,const bVector3* velocity,const bMatrix4* world,float dT,const bVector4& position)
{
    const float fraction=PcClampedRangeFraction(speed,mMinVel,mMaxVel);
    if(fraction>0.0f||_isnan(fraction)) {
        if(mNeedsLazyInit)LazyInit();
        if(!mGroup||!(fraction>0.0f))return;
        __declspec(align(16)) bMatrix4 matrix;
        PcCopyMatrix4(&matrix,world);
        matrix.v3.x=position.x;matrix.v3.y=position.y;matrix.v3.z=position.z;matrix.v3.w=1.0f;
        mGroup->SetLocalWorld(&matrix);
        mGroup->SetInheritVelocity(velocity);
        mGroup->SetIntensity(fraction);
        mGroup->Update(dT);
        if(!mGroup->GetNumParticles())mZeroParticleFrameCount=static_cast<int>(static_cast<unsigned int>(mZeroParticleFrameCount)+1u);
        if(mZeroParticleFrameCount>10)ReleaseTireEffectGroupForIdle(*this);
    } else if(mGroup)ReleaseTireEffectGroupForIdle(*this);
}

// PC007457D0..0074592B; own original DoFX01832D68.
void TireState::DoFX(float slip,float skid,float speed,const bVector3* velocity,const bMatrix4* matrix,float dT)
{
    const float epsilon=1.1920928955078125e-7f;
    if(!(slip>epsilon||slip<-epsilon||skid>epsilon||skid<-epsilon||speed>epsilon||speed<-epsilon)) {
        ReleaseTireEffectGroupForIdle(mDriveFX);
        ReleaseTireEffectGroupForIdle(mSlipFX);
        ReleaseTireEffectGroupForIdle(mSkidFX);
        return;
    }
    if(mWPos.OnValidFace()) {
        { SimSurface surface(mWPos.GetSurface());SetSurface(surface); }
        mSlipFX.Update(slip,velocity,matrix,dT,mGroundPos);
        mSkidFX.Update(skid,velocity,matrix,dT,mGroundPos);
        mDriveFX.Update(speed,velocity,matrix,dT,mGroundPos);
    }
}

// PC00745580..007457CF; own original DoSkids0183182C.
void TireState::DoSkids(float intensity,const bVector3* movement,const bMatrix4* wheel,const bMatrix4* body,float width)
{
    if(!mWPos.OnValidFace()||!(intensity>0.30000001192092896f)||!(width>0.0f)) {
        mSkidMaker.MakeNoSkid();return;
    }
    __declspec(align(16)) bMatrix4 world;
    bMulMatrix(&world,body,wheel);
    bVector3 side(-movement->y, movement->x, 0.0f, 0.0f);
    PcNormalizeVector3(&side,&side);
    bVector3 axis(0.0f, 1.0f, 0.0f, 0.0f),wheelSide;
    bRotateVector(&wheelSide,&world,&axis);
    long double alignment=std::fabs((static_cast<long double>(wheelSide.z)*side.z+static_cast<long double>(wheelSide.y)*side.y)+static_cast<long double>(wheelSide.x)*side.x);
    const float measuredAlignment=static_cast<float>(alignment);
    if(measuredAlignment<0.5f)alignment=0.5f;
    const float halfWidth=static_cast<float>(alignment*width*0.5f);
    PcNormalizeVector3Scaled(&side,&side,halfWidth);
    const float plusX=world.v3.x+side.x,plusY=world.v3.y+side.y,plusZ=world.v3.z+side.z;
    const float minusX=world.v3.x-side.x,minusY=world.v3.y-side.y,minusZ=world.v3.z-side.z;
    const UMath::Vector3 first={-plusY,plusZ,plusX};
    const UMath::Vector3 second={-minusY,minusZ,minusX};
    const float firstHeight=mWPos.HeightAtPoint(first);
    const long double secondHeight=mWPos.HeightAtPoint(second);
    bVector3 centre(world.v3.x, world.v3.y, static_cast<float>((static_cast<float>(firstHeight)+secondHeight)*0.5f), 0.0f);
    side.z=static_cast<float>(static_cast<float>(firstHeight)*0.5f-secondHeight*0.5f);
    PcNormalizeVector3Scaled(&side,&side,halfWidth);
    long double skidIntensity=static_cast<long double>(measuredAlignment)*intensity;
    float resultIntensity=static_cast<float>(skidIntensity);
    if(skidIntensity<0.30000001192092896f)resultIntensity=0.30000001192092896f;
    mSkidMaker.MakeSkid(0,&centre,&side,1,resultIntensity);
}

#pragma bss_seg(push, ".bss$X55")
int Tweak_DisableRoadNoise; // Original018382C4; native009B09B0.
#pragma bss_seg(pop)
// Native mutable16-byte record009053D0. Original global spelling is unknown;
// scalar storage preserves its four observed float words without inventing
// a RoadNoiseRecord constructor whose complete original contract is unproved.
float FlatTireRoadNoiseValues[4]={4.0f,1.0f,0.0f,10.0f};

void CarRenderConn::AddRoadNoiseValues(float speed,unsigned int tires,float frequency,float amplitude,float minimum,float maximum)
{
    if(static_cast<long double>(amplitude)*frequency*maximum<=0.0f) return;
    const float fraction=PcClampedRangeFraction(speed,minimum,maximum);
    const float actualFrequency=static_cast<float>(static_cast<long double>(fraction)*frequency);
    const float actualAmplitude=static_cast<float>(static_cast<long double>(GetAttributes().RoadNoise())*amplitude*fraction*0.01745299994945526f);
    const unsigned int front=tires&3,rear=tires&12,left=tires&9,right=tires&6;
    float pitch=0.0f;
    long double roll=0.0f;
    if(front|rear) {
        long double value=std::sin(static_cast<long double>(actualFrequency)*mAnimTime*6.2831854820251465f)*actualAmplitude*0.5f;
        pitch=static_cast<float>(value);
        if(!front) { if(value<0.0f)value=-value;pitch=static_cast<float>(value); }
        if(!rear) { if(value<0.0f)value=-value;value=-value;pitch=static_cast<float>(value); }
        roll=std::sin((static_cast<long double>(mAnimTime)+0.33000001311302185f)*actualFrequency*6.2831854820251465f)*actualAmplitude;
        if(!left && roll<0.0f) roll=-roll;
        if(!right) { if(roll<0.0f)roll=-roll;roll=-roll; }
    }
    mRoadNoise.y+=pitch;
    mRoadNoise.x=static_cast<float>(roll+mRoadNoise.x);
}

// PC007390B0..0073921D; original own AddRoadNoise family. The scalar extraction
// above expresses this full operation once and does not receive author credit.
void CarRenderConn::AddRoadNoise(float speed,unsigned int tires,const RoadNoiseRecord& noise)
{
    const float& frequency=noise.Frequency;
    const float& amplitude=noise.Amplitude;
    const float& minimum=noise.MinSpeed;
    const float& maximum=noise.MaxSpeed;
    if(static_cast<long double>(amplitude)*frequency*maximum<=0.0f) return;
    const float fraction=PcClampedRangeFraction(speed,minimum,maximum);
    const float actualFrequency=static_cast<float>(static_cast<long double>(fraction)*frequency);
    const float actualAmplitude=static_cast<float>(static_cast<float>(GetAttributes().RoadNoise())*amplitude*fraction*0.01745299994945526f);
    const unsigned int front=tires&3,rear=tires&12,left=tires&9,right=tires&6;
    float pitch=0.0f;
    long double roll=0.0f;
    if(front|rear) {
        long double value=std::sin(static_cast<long double>(actualFrequency)*mAnimTime*6.2831854820251465f)*actualAmplitude*0.5f;
        pitch=static_cast<float>(value);
        if(!front) { if(value<0.0f)value=-value;pitch=static_cast<float>(value); }
        if(!rear) { if(value<0.0f)value=-value;value=-value;pitch=static_cast<float>(value); }
        roll=std::sin((static_cast<long double>(mAnimTime)+0.33000001311302185f)*actualFrequency*6.2831854820251465f)*actualAmplitude;
        if(!left && roll<0.0f) roll=-roll;
        if(!right) { if(roll<0.0f)roll=-roll;roll=-roll; }
    }
    mRoadNoise.y+=pitch;
    mRoadNoise.x=static_cast<float>(roll+mRoadNoise.x);
}

// PC00745C70..00745F15; own PS2 UpdateRoadNoise018382E8.
void CarRenderConn::UpdateRoadNoise(float,float speed,const RenderConn::Pkt_Car_Service& data)
{
    mRoadNoise.x=mRoadNoise.y=mRoadNoise.z=0.0f;
    const float range=renderModifier*30.0f;
    if(!TestVisibility(range)||Tweak_DisableRoadNoise) return;
    float selected[4]={0.0f,0.0f,0.0f,0.0f};
    const unsigned int ground=static_cast<unsigned int>(data.mGroundState);
    for(unsigned int tire=0;tire<4;++tire) {
        if(!(ground&(1u<<tire))) continue;
        const RoadNoiseRecord& record=mTireState[tire]->mSurface.RenderNoise();
        const float product=static_cast<float>(record.Amplitude)*record.Frequency;
        if(product>static_cast<float>(selected[0])*selected[1]) {
            selected[0]=record.Frequency;selected[1]=record.Amplitude;
            selected[2]=record.MinSpeed;selected[3]=record.MaxSpeed;
        }
    }
    AddRoadNoiseValues(speed,ground,selected[0],selected[1],selected[2],selected[3]);
    AddRoadNoiseValues(speed,ground&data.mBlowOuts,FlatTireRoadNoiseValues[0],FlatTireRoadNoiseValues[1],FlatTireRoadNoiseValues[2],FlatTireRoadNoiseValues[3]);
    const float pitchSin=static_cast<float>(std::sin(static_cast<long double>(mRoadNoise.y)));
    const float rollSin=static_cast<float>(std::sin(static_cast<long double>(mRoadNoise.x)));
    float height=static_cast<float>(pitchSin)*mTirePositions[0].x;
    if(!(height>0.0f)) height=0.0f;
    mRoadNoise.z=static_cast<float>(height);
    const float rear=static_cast<float>(static_cast<float>(pitchSin)*mTirePositions[3].x);
    if(rear>height) height=rear;
    mRoadNoise.z=static_cast<float>(height);
    const float left=static_cast<float>(static_cast<float>(rollSin)*mTirePositions[0].y);
    if(left>height) height=left;
    mRoadNoise.z=static_cast<float>(height);
    const float right=static_cast<float>(static_cast<float>(rollSin)*mTirePositions[1].y);
    if(right>height) height=right;
    mRoadNoise.z=static_cast<float>(height);
}

// PC00746440..00746744; own PS2 UpdateBodyAnimation0183A9B8.
void CarRenderConn::UpdateBodyAnimation(float dT,const RenderConn::Pkt_Car_Service& data)
{
    const float range=renderModifier*80.0f;
    if(!TestVisibility(range)) { mExtraBodyAngle=UMath::Vector2::kZero;return; }
    const bVector3* acceleration=GetAcceleration();
    const long double sideDot=(static_cast<long double>(mRenderMatrix.v1.z)*acceleration->z+static_cast<long double>(mRenderMatrix.v1.y)*acceleration->y)+static_cast<long double>(acceleration->x)*mRenderMatrix.v1.x;
    float lateral=static_cast<float>(sideDot*0.10204081237316132f);
    const long double forwardDot=(static_cast<long double>(mRenderMatrix.v0.z)*acceleration->z+static_cast<long double>(mRenderMatrix.v0.y)*acceleration->y)+static_cast<long double>(mRenderMatrix.v0.x)*acceleration->x;
    float forward=static_cast<float>(forwardDot*0.10204081237316132f);
    const Attrib::Gen::ecar& attributes=GetAttributes();
    const CarBodyMotion& pitchMotion=forward<0.0f?attributes.BodyDive():attributes.BodySquat();
    const float pitchAngle=static_cast<float>(static_cast<float>(data.mExtraBodyPitch)*pitchMotion.DegPerG*0.01745299994945526f);
    const float pitchRate=static_cast<float>(static_cast<float>(dT)*pitchMotion.DegPerSec*0.01745299994945526f);
    const CarBodyMotion& rollMotion=attributes.BodyRoll();
    const float rollAngle=static_cast<float>(static_cast<float>(data.mExtraBodyRoll)*rollMotion.DegPerG*0.01745299994945526f);
    const float rollRate=static_cast<float>(static_cast<float>(dT)*rollMotion.DegPerSec*0.01745299994945526f);
    const float absLateral=lateral<0.0f?-lateral:lateral;
    if(absLateral<0.20000000298023224f) lateral=0.0f;
    const float absForward=forward<0.0f?-forward:forward;
    if(absForward<0.20000000298023224f) forward=0.0f;
    float targetRoll=static_cast<float>((static_cast<long double>(PcClampedRangeFraction(lateral,-rollMotion.MaxGs,rollMotion.MaxGs))-0.5f)*rollAngle*2.0f);
    const float pitchInput=static_cast<float>(static_cast<float>(forward)*-0.10204081237316132f);
    float targetPitch=static_cast<float>((static_cast<long double>(PcClampedRangeFraction(pitchInput,-pitchMotion.MaxGs,pitchMotion.MaxGs))-0.5f)*pitchAngle*2.0f);
    const bVector3* velocity=GetVelocity();
    const long double speed=std::sqrt((static_cast<long double>(velocity->x)*velocity->x+static_cast<long double>(velocity->y)*velocity->y)+static_cast<long double>(velocity->z)*velocity->z);
    if(speed<1.0f) targetRoll=targetPitch=0.0f;
    if(targetRoll>mExtraBodyAngle.x) {
        const long double next=static_cast<long double>(mExtraBodyAngle.x)+rollRate;
        mExtraBodyAngle.x=static_cast<float>(next);
        mExtraBodyAngle.x=static_cast<float>(next<targetRoll?next:targetRoll);
    } else if(targetRoll<mExtraBodyAngle.x) {
        const long double next=static_cast<long double>(mExtraBodyAngle.x)-rollRate;
        mExtraBodyAngle.x=static_cast<float>(next);
        mExtraBodyAngle.x=static_cast<float>(next>targetRoll?next:targetRoll);
    }
    if(targetPitch>mExtraBodyAngle.y) {
        const long double next=static_cast<long double>(mExtraBodyAngle.y)+pitchRate;
        mExtraBodyAngle.y=static_cast<float>(next);
        mExtraBodyAngle.y=static_cast<float>(next<targetPitch?next:targetPitch);
    } else if(targetPitch<mExtraBodyAngle.y) {
        const long double next=static_cast<long double>(mExtraBodyAngle.y)-pitchRate;
        mExtraBodyAngle.y=static_cast<float>(next);
        mExtraBodyAngle.y=static_cast<float>(next>targetPitch?next:targetPitch);
    }
}

// PC00745F20..00746437; own PS2 UpdateEngineAnimation01838A8C.
#pragma optimize("y", off)
void CarRenderConn::UpdateEngineAnimation(float dT,const RenderConn::Pkt_Car_Service& data)
{
    const volatile float radiansPerTurn = 6.2831854820251465f;
    const float range=renderModifier*30.0f;
    if(!TestVisibility(range)) {
        mEnginePower=0.0f;mEngineVibrationAngle=0.0f;mEngineTorqueAngle=0.0f;
        mShiftPitchAngle=0.0f;mShifting=0.0f;mEnginePitchAngle=0.0f;
        return;
    }
    const Attrib::Gen::ecar& attributes=GetAttributes();
    if(mShifting!=0.0f) {
        const bVector3* velocity=GetVelocity();
        const float speed=static_cast<float>(std::sqrt((static_cast<float>(velocity->x)*velocity->x+static_cast<float>(velocity->y)*velocity->y)+static_cast<float>(velocity->z)*velocity->z));
        const float shiftSpeed=static_cast<float>(static_cast<float>(attributes.ShiftSpeed())*0.01745299994945526f);
        const float shiftAngle=static_cast<float>(static_cast<float>(attributes.ShiftAngle())*0.01745299994945526f);
        const int gear=static_cast<int>(data.mGear)-2;
        if(shiftSpeed>0.0f&&shiftAngle>0.0f&&gear>=0&&speed>10.0f) {
            const bVector3* acceleration=GetAcceleration();
            const float dot=(static_cast<float>(acceleration->z)*mRenderMatrix.v0.z+static_cast<float>(acceleration->y)*mRenderMatrix.v0.y)+static_cast<float>(acceleration->x)*mRenderMatrix.v0.x;
            float normalizedAcceleration=static_cast<float>(dot*0.10204081237316132f);
            if(normalizedAcceleration<0.0f)normalizedAcceleration=-normalizedAcceleration;
            const float fraction=PcClampedRangeFraction(normalizedAcceleration,0.10000000149011612f,0.5f);
            const float shiftMagnitude=mShifting<0.0f?-mShifting:mShifting;
            const long double sine=std::sin(static_cast<long double>(shiftMagnitude)*0.5f*radiansPerTurn);
            const float gearScale=static_cast<float>(std::pow(0.949999988079071,static_cast<double>(gear)));
            const float pitch=static_cast<float>(sine*fraction*gearScale*shiftAngle);
            mShiftPitchAngle=pitch;
            if(mShifting>0.0f) {
                const float next=static_cast<float>(static_cast<float>(mShifting)-(static_cast<float>(shiftSpeed)/shiftAngle)*dT);
                mShifting=next>0.0f?next:0.0f;
            } else if(mShifting<0.0f) {
                mShiftPitchAngle=static_cast<float>(static_cast<float>(pitch)*0.25f);
                const float next=static_cast<float>(static_cast<float>(mShifting)+(static_cast<float>(shiftSpeed)/shiftAngle)*dT);
                mShifting=next<0.0f?next:0.0f;
            }
        } else { mShifting=0.0f;mShiftPitchAngle=0.0f; }
    } else mShiftPitchAngle=0.0f;
    float powerChange=static_cast<float>(data.mEnginePower)-mEnginePower;
    const float absoluteChange=powerChange<0.0f?-powerChange:powerChange;
    if(absoluteChange<0.004999999888241291f)powerChange=0.0f;
    const float powerRate=static_cast<float>(powerChange/dT);
    const float nextPower=static_cast<float>(powerChange+mEnginePower);
    mEnginePower=nextPower<1.0f?nextPower:1.0f;
    if(mEnginePower<0.0f)mEnginePower=0.0f;
    mEnginePitchAngle=data.mAnimatedCarPitch;
    if(data.mAnimatedCarRoll!=0.0f)mEngineTorqueAngle=data.mAnimatedCarRoll;
    else {
        const float maximumTorque=static_cast<float>(static_cast<float>(data.mEngineSpeed)*data.mEnginePower*attributes.EngineRevAngle()*0.01745299994945526f);
        const float torqueSpeed=static_cast<float>(static_cast<float>(attributes.EngineRevSpeed())*0.01745299994945526f);
        const float rate=static_cast<float>(static_cast<float>(powerRate)*attributes.EngineRev());
        const float target=static_cast<float>(static_cast<float>(PcClampedRangeFraction(rate,0.0f,0.20000000298023224f))*maximumTorque);
        const float step=static_cast<float>(torqueSpeed)*dT;
        if(mEngineTorqueAngle<target) {
            const float next=step+mEngineTorqueAngle;
            mEngineTorqueAngle=static_cast<float>(next);
            mEngineTorqueAngle=static_cast<float>(next<target?next:target);
        } else {
            const float next=static_cast<float>(mEngineTorqueAngle)-step;
            mEngineTorqueAngle=static_cast<float>(next);
            mEngineTorqueAngle=static_cast<float>(next>target?next:target);
        }
        mEngineTorqueAngle=mEngineTorqueAngle<maximumTorque?mEngineTorqueAngle:maximumTorque;
        if(mEngineTorqueAngle<0.0f)mEngineTorqueAngle=0.0f;
    }
    if(data.mAnimatedCarShake!=0.0f)mEngineVibrationAngle=data.mAnimatedCarShake;
    else {
        const float maximum=static_cast<float>(static_cast<float>(attributes.EngineVibrationMax())*0.01745299994945526f);
        const float minimum=static_cast<float>(static_cast<float>(attributes.EngineVibrationMin())*0.01745299994945526f);
        const float phase=static_cast<float>(static_cast<float>(mAnimTime)*attributes.EngineVibrationFreq()*6.2831854820251465f);
        const float sine=bSin(phase);
        mEngineVibrationAngle=static_cast<float>((static_cast<float>(maximum)*data.mEngineSpeed+minimum)*sine*data.mEngineSpeed);
    }
}
#pragma optimize("", on)

float VU0_Atan2(float opposite,float adjacent);
extern "C" float rsqrt(float);

// PC00746750..0074704C; own PS2 UpdateTires0183C728.
void CarRenderConn::UpdateTires(float dT,float carspeed,const RenderConn::Pkt_Car_Service& data)
{
    mFlatTireAngle=UMath::Vector3::kZero;
    float hopRoll=0.0f,hopPitch=0.0f,hopHeight=0.0f;
    bool hop=false;
    const bool near=TestVisibility(renderModifier*30.0f);
    if(near) {
        const float scale=GetAttributes().WheelHopScale();
        if(data.mExtraBodyPitch>0.0f&&scale>0.0f) {
            float phase=static_cast<float>(static_cast<float>(mAnimTime)+37.69911193847656f);
            long double sine=bSin(phase);
            if(sine<0.0f)sine=-sine;
            hopRoll=static_cast<float>(sine*data.mExtraBodyPitch*scale*scale*0.0026179500855505466f);
            phase=static_cast<float>(static_cast<float>(mAnimTime)*150.79644775390625f);
            sine=bSin(phase);if(sine<0.0f)sine=-sine;
            hopPitch=static_cast<float>(sine*data.mExtraBodyPitch*scale*scale*0.003490600036457181f);
            phase=static_cast<float>((static_cast<float>(mAnimTime)+0.5f)*150.79644775390625f);
            sine=bSin(phase);if(sine<0.0f)sine=-sine;
            hopHeight=static_cast<float>(sine*data.mExtraBodyPitch*scale*scale*0.005235900171101093f);
            hop=true;
        }
    }
    mWheelHop=UMath::Vector3::kZero;
    IsViewAnchor(); // The native caller makes this observation before its second visibility check.
    const bool visible=TestVisibility(80.0f);
    CarRenderInfo* info=GetRenderInfo();
    for(unsigned int tire=0;tire<4;++tire) {
        const unsigned int bit=1u<<tire;
        const bool grounded=(data.mGroundState&bit)!=0;
        const bool flat=(data.mBlowOuts&bit)!=0;
        TireState* state=mTireState[tire];
        bMatrix4* wheel=&mTireMatrices[tire];
        bMatrix4* brake=&mBrakeMatrices[tire];
        PcIdentityMatrix4(wheel);PcIdentityMatrix4(brake);
        long double delta=static_cast<long double>(data.mWheelSpeed[tire])/mTireRadius[tire]*dT;
        delta=delta<mMaxWheelRenderDeltaAngle?delta:mMaxWheelRenderDeltaAngle;
        const float minimum=-mMaxWheelRenderDeltaAngle;
        if(minimum>delta)delta=minimum;
        long double roll=delta+state->mRoll;
        state->mRoll=static_cast<float>(roll);
        if(roll>=6.2831854820251465f)state->mRoll=static_cast<float>(roll-6.2831854820251465f);
        else if(roll<-6.2831854820251465f)state->mRoll=static_cast<float>(roll+6.2831854820251465f);
        eRotateY(wheel,wheel,static_cast<unsigned short>(static_cast<int>(static_cast<float>(state->mRoll)*10430.3779296875f)));
        if(tire<2) {
            eRotateZ(wheel,wheel,static_cast<unsigned short>(static_cast<int>(static_cast<float>(mSteering[tire])*10430.3779296875f)));
            eRotateZ(brake,brake,static_cast<unsigned short>(static_cast<int>(static_cast<float>(mSteering[tire])*10430.3779296875f)));
        }
        float compression=static_cast<float>((static_cast<long double>(mTireRadius[tire])-mPhysicsRadius[tire])+data.mCompressions[tire]);
        if(near&&flat) {
            compression=static_cast<float>(static_cast<long double>(compression)-0.11999999731779099f);
            float y=mTirePositions[tire].y;if(y<0.0f)y=-y;
            float angle=static_cast<float>(static_cast<float>(VU0_Atan2(0.11999999731779099f,y))*-3.1415927410125732f);
            if(mTirePositions[tire].y<0.0f)angle=-angle;
            float x=mTirePositions[tire].x;if(x<0.0f)x=-x;
            long double pitch=static_cast<long double>(VU0_Atan2(0.11999999731779099f,x))*3.1415927410125732f;
            if(mTirePositions[tire].x<0.0f)pitch=-pitch;
            mFlatTireAngle.x=static_cast<float>(static_cast<long double>(angle)+mFlatTireAngle.x);
            mFlatTireAngle.y=static_cast<float>(pitch+mFlatTireAngle.y);
            mFlatTireAngle.z=static_cast<float>(static_cast<long double>(mFlatTireAngle.z)-0.029999999329447746f);
        }
        if(tire>=2&&grounded&&hop) {
            const float slip=data.mTireSlip[tire];
            const long double fraction=slip>0.0f?PcClampedRangeFraction(slip,1.0f,5.0f):PcClampedRangeFraction(-slip,5.0f,20.0f);
            const float previousHeight=mWheelHop.z;
            const long double pitch=static_cast<long double>(hopPitch)*fraction;
            mWheelHop.y=static_cast<float>(pitch);
            const long double height=std::sin(pitch*1.0f)*mTirePositions[0].x;
            mWheelHop.z=static_cast<float>(height>previousHeight?height:previousHeight);
            mWheelHop.x=static_cast<float>(static_cast<long double>(hopRoll)*fraction);
            const float phase=static_cast<float>(fraction*hopHeight);
            const long double sine=bSin(phase);
            compression=static_cast<float>((static_cast<long double>(mTirePositions[0].x)-mTirePositions[tire].x)*sine+compression);
        }
        brake->v3.x=mTirePositions[tire].x;brake->v3.y=mTirePositions[tire].y;
        brake->v3.z=static_cast<float>((static_cast<long double>(brake->v3.z)+mTirePositions[tire].z)+compression);
        wheel->v3.x=mTirePositions[tire].x;wheel->v3.y=mTirePositions[tire].y;
        wheel->v3.z=static_cast<float>((static_cast<long double>(wheel->v3.z)+mTirePositions[tire].z)+compression);
        if(visible)info->SetWheelWobble(tire,(data.mBlowOuts&bit)!=0);
        eMulVector(&state->mTirePos,&mRenderMatrix,&wheel->v3);
        state->UpdateWorld(GetWCollider(),(static_cast<unsigned char>((mFlags>>3)&0xFFFFFF01u))!=0,flat);
        if(grounded&&visible) {
            long double skid=static_cast<long double>(data.mTireSkid[tire])*0.05000000074505806f;
            if(skid<0.0f)skid=-skid;
            skid-=0.10000000149011612f;
            if(!(skid>0.0f))skid=0.0f;
            long double slip=static_cast<long double>(data.mTireSlip[tire])*0.20000000298023224f;
            if(slip<0.0f)slip=-slip;
            slip-=0.10000000149011612f;
            if(!(slip>0.0f))slip=0.0f;
            const float squared=static_cast<float>(slip*slip+skid*skid);
            const float intensity=rsqrt(squared);
            if(intensity>0.0f) {
                bVector4 movement;
                movement.x=state->mTirePos.x-state->mPrevTirePos.x;
                movement.y=state->mTirePos.y-state->mPrevTirePos.y;
                movement.z=state->mTirePos.z-state->mPrevTirePos.z;
                movement.w=state->mTirePos.w-state->mPrevTirePos.w;
                state->DoSkids(intensity,reinterpret_cast<const bVector3*>(&movement),wheel,&mRenderMatrix,GetAttributes().TireSkidWidth(tire));
            } else state->mSkidMaker.MakeNoSkid();
            const float slipScale=GetAttributes().SlipFX(tire>>1);
            const float skidScale=GetAttributes().SkidFX(tire>>1);
            state->DoFX(static_cast<float>(static_cast<long double>(slipScale)*data.mTireSlip[tire]),static_cast<float>(static_cast<long double>(skidScale)*data.mTireSkid[tire]),carspeed,GetVelocity(),&mRenderMatrix,dT);
        } else state->mSkidMaker.MakeNoSkid();
        state->mPrevTirePos.x=state->mTirePos.x;state->mPrevTirePos.y=state->mTirePos.y;
        state->mPrevTirePos.z=state->mTirePos.z;state->mPrevTirePos.w=state->mTirePos.w;
    }
}

// PC00747050..00747510; own PS2 UpdateRenderMatrix01842374.
void CarRenderConn::UpdateRenderMatrix(float)
{
    if(!TestVisibility(renderModifier*80.0f))return;
    __declspec(align(16)) bMatrix4 worldWheels[4],worldBrakes[4];
    for(int tire=0;tire<4;++tire) {
        eMulMatrix(&worldWheels[tire],&mTireMatrices[tire],&mRenderMatrix);
        eMulMatrix(&worldBrakes[tire],&mBrakeMatrices[tire],&mRenderMatrix);
    }
    const float roll=static_cast<float>(((((static_cast<long double>(mEngineVibrationAngle)+mEngineTorqueAngle)+mWheelHop.x)+mFlatTireAngle.x)+mExtraBodyAngle.x)+mRoadNoise.y);
    const float pitch=static_cast<float>((((((static_cast<float>(GetAttributes().ExtraPitch())*0.01745299994945526f)+mEnginePitchAngle)+mShiftPitchAngle)+mWheelHop.y)+mFlatTireAngle.y)+mExtraBodyAngle.y+mRoadNoise.y);
    const float rideHeight=static_cast<const Attrib::Gen::ecar::_LayoutStruct*>(GetAttributes().mLayoutPtr)->RideHeight;
    const float height=static_cast<float>(((static_cast<float>(rideHeight)*0.02539999969303608f+mRoadNoise.z)+mWheelHop.z)+mFlatTireAngle.z);
    __declspec(align(16)) bMatrix4 identity,rollMatrix,pitchMatrix,rotation,original,inverse;
    PcIdentityMatrix4(&identity);
    eRotateX(&rollMatrix,&identity,static_cast<unsigned short>(static_cast<int>(static_cast<float>(roll)*10430.3779296875f)));
    eRotateY(&pitchMatrix,&identity,static_cast<unsigned short>(static_cast<int>(static_cast<float>(pitch)*10430.3779296875f)));
    eMulMatrix(&rotation,&rollMatrix,&pitchMatrix);
    PcCopyMatrix4(&original,&mRenderMatrix);
    eMulMatrix(&mRenderMatrix,&rotation,&original);
    mRenderMatrix.v3.x=static_cast<float>(static_cast<long double>(height)*mRenderMatrix.v2.x+mRenderMatrix.v3.x);
    mRenderMatrix.v3.y=static_cast<float>(static_cast<long double>(height)*mRenderMatrix.v2.y+mRenderMatrix.v3.y);
    mRenderMatrix.v3.z=static_cast<float>(static_cast<long double>(height)*mRenderMatrix.v2.z+mRenderMatrix.v3.z);
    bInvertMatrix(&inverse,&mRenderMatrix);
    for(int tire=0;tire<4;++tire) {
        eMulMatrix(&mTireMatrices[tire],&worldWheels[tire],&inverse);
        eMulMatrix(&mBrakeMatrices[tire],&worldBrakes[tire],&inverse);
    }
    const long double wellValue=static_cast<long double>(GetAttributes().WheelWell())*0.02539999969303608f;
    const float well=static_cast<float>(wellValue);
    if(!(wellValue>0.0f))return;
    long double maximum=static_cast<long double>(mTireRadius[0])+mTireMatrices[0].v3.z;
    for(unsigned int tire=1;tire<4;++tire) {
        const float value=static_cast<float>(static_cast<long double>(mTireMatrices[tire].v3.z)+mTireRadius[tire]);
        if(!(maximum>value))maximum=value;
    }
    if(!(maximum>well))return;
    const long double correction=maximum-well;
    const float x=static_cast<float>(static_cast<long double>(mRenderMatrix.v2.x)*correction);
    const long double y=static_cast<long double>(mRenderMatrix.v2.y)*correction;
    const long double z=static_cast<long double>(mRenderMatrix.v2.z)*correction;
    const float w=static_cast<float>(correction*0.0f);
    mRenderMatrix.v3.x=static_cast<float>(static_cast<long double>(x)+mRenderMatrix.v3.x);
    mRenderMatrix.v3.y=static_cast<float>(y+mRenderMatrix.v3.y);
    mRenderMatrix.v3.z=static_cast<float>(z+mRenderMatrix.v3.z);
    mRenderMatrix.v3.w=static_cast<float>(static_cast<long double>(w)+mRenderMatrix.v3.w);
    for(unsigned int tire=0;tire<4;++tire) {
        mTireMatrices[tire].v3.z=static_cast<float>(static_cast<long double>(mTireMatrices[tire].v3.z)-correction);
        mBrakeMatrices[tire].v3.z=static_cast<float>(static_cast<long double>(mBrakeMatrices[tire].v3.z)-correction);
    }
}

// PC00739250..007393FC; own PS2 BuildRenderMatrix0184148C.
void CarRenderConn::BuildRenderMatrix(float dT)
{
    const bVector4 modelOffset=GetModelOffset();
    CarRenderInfo* info=GetRenderInfo();
    if(dT>0.0f) {
        UMath::Vector3 previousEuler,currentEuler;
        UMath::Matrix4ToEuler(*reinterpret_cast<const UMath::Matrix4*>(&mRenderMatrix),previousEuler);
        UMath::Matrix4ToEuler(*reinterpret_cast<const UMath::Matrix4*>(GetBodyMatrix()),currentEuler);
        bVector3 delta;
        delta.x=currentEuler.x-previousEuler.x;
        delta.y=currentEuler.y-previousEuler.y;
        delta.z=currentEuler.z-previousEuler.z;
        const float inverseTime=1.0f/dT;
        const float angularScale=6.2831854820251465f*inverseTime;
        info->mAngularVelocity.x=static_cast<float>(delta.x*angularScale);
        info->mAngularVelocity.y=static_cast<float>(delta.y*angularScale);
        info->mAngularVelocity.z=static_cast<float>(delta.z*angularScale);
        const bVector3 previousVelocity=info->mVelocity;
        const bVector3 velocity=*GetVelocity();
        delta.x=velocity.x-previousVelocity.x;
        delta.y=velocity.y-previousVelocity.y;
        delta.z=velocity.z-previousVelocity.z;
        info->mAcceleration.x=static_cast<float>(delta.x*inverseTime);
        info->mAcceleration.y=static_cast<float>(delta.y*inverseTime);
        info->mAcceleration.z=static_cast<float>(delta.z*inverseTime);
        const bVector3* latestVelocity=GetVelocity();
        info->mVelocity.x=latestVelocity->x;
        info->mVelocity.y=latestVelocity->y;
        info->mVelocity.z=latestVelocity->z;
    }
    PcCopyMatrix4(&mRenderMatrix,GetBodyMatrix());
    bVector4 worldOffset;
    eMulVector(&worldOffset,GetBodyMatrix(),&modelOffset);
    mRenderMatrix.v3.x-=worldOffset.x;
    mRenderMatrix.v3.y-=worldOffset.y;
    mRenderMatrix.v3.z-=worldOffset.z;
}

CameraAnchor* RVManchor; // Original018D4858; native009B078C.
int NumTimesRenderTestPlayerCar; // Original018463F4; native009B09B4.

// PC00750B20..00750E16; own PS2 OnLoaded01844BD0.
void CarRenderConn::OnLoaded(CarRenderInfo* info)
{
    VehicleRenderConn::OnLoaded(info);
    if(!info) return;
    RideInfo* ride=info->GetRideInfo();
    if(ride) {
        CarPart* rim=ride->GetInstalledPart(66);
        if(rim) {
            unsigned int spokes=static_cast<int>(rim->GetSpokeCount());
            if(spokes==0) {
                int count=GetAttributes().WheelSpokeCount();
                if(count<0) count=-count;
                spokes=static_cast<unsigned int>(count);
            }
            if(spokes>0) mMaxWheelRenderDeltaAngle=static_cast<float>((360.0f/(static_cast<float>(spokes)*2.0L)-1.0f)*0.01745299994945526f);
        }
    }
    info->InitEmitterPositions(mTirePositions);
    if(mPipeEffects.IsEmpty()) {
        bSList<CarEmitterPosition>& positions=info->EmitterPositionList[10];
        for(CarEmitterPosition* position=positions.GetHead();position!=positions.EndOfList();position=position->GetNext()) {
            Effect* effect;
            if(position->PositionMarker) effect=new Effect(&position->PositionMarker->Matrix);
            else {
                bMatrix4 local;
                PcIdentityMatrix4(&local);
                local.v3.x=position->X;local.v3.y=position->Y;local.v3.z=position->Z;
                effect=new Effect(&local);
            }
            mPipeEffects.AddTail(effect);
        }
    }
    if(mEngineEffects.IsEmpty()) {
        bSList<CarEmitterPosition>& positions=info->EmitterPositionList[9];
        for(CarEmitterPosition* position=positions.GetHead();position!=positions.EndOfList();position=position->GetNext()) {
            Effect* effect;
            if(position->PositionMarker) effect=new Effect(&position->PositionMarker->Matrix);
            else {
                bMatrix4 local;
                PcIdentityMatrix4(&local);
                local.v3.x=position->X;local.v3.y=position->Y;local.v3.z=position->Z;
                effect=new Effect(&local);
            }
            mEngineEffects.AddTail(effect);
        }
    }
}

// PC00750E20..007511D9; own PS2 OnRender01846418.
void CarRenderConn::OnRender(eView* view,int reflection)
{
    if(!CanRender()) return;
    if(mLastRenderFrame!=eFrameCounter) mDistanceToView=999999.0f;
    mLastRenderFrame=eFrameCounter;
    CameraMover* mover=view->GetCameraMover();
    if(mover&&!mover->RenderCarPOV()) {
        CameraAnchor* anchor=mover->GetAnchor();
        if(anchor&&anchor->GetWorldID()==GetWorldID()) return;
    }
    const int viewID=view->ID;
    if(viewID==4||viewID==5) {
        CameraMover* reflectedMover=eViews[viewID-3].GetCameraMover();
        if(reflectedMover&&!reflectedMover->OutsidePOV()) {
            CameraAnchor* anchor=reflectedMover->GetAnchor();
            if(anchor&&anchor->GetWorldID()==GetWorldID()) return;
        }
    }
    if(viewID>=18&&viewID<=23) {
        CameraMover* mainMover=eViews[1].GetCameraMover();
        if(mainMover) {
            CameraAnchor* anchor=mainMover->GetAnchor();
            if(anchor&&anchor->GetWorldID()==GetWorldID()) return;
        }
    }
    if(viewID==3) {
        RVManchor=mover->GetAnchor();
        if(RVManchor&&RVManchor->GetWorldID()==GetWorldID()) return;
    }
    if(mover&&(viewID==1||viewID==2||viewID==3)) {
        const long double distance=mover->GetDistanceTo(reinterpret_cast<const bVector3*>(&mRenderMatrix.v3));
        mDistanceToView=static_cast<float>(mDistanceToView<distance?mDistanceToView:distance);
    }
    CarRenderInfo* info=GetRenderInfo();
    if(!info) return;
    const EVIEWMODE mode=eGetCurrentViewMode();
    if(reflection&&(viewID!=4||mode>=3)) return;
    __declspec(align(16)) bMatrix4 matrix;
    PcCopyMatrix4(&matrix,&mRenderMatrix);
    if(IsViewAnchor(view)&&view->GetCameraMover()->GetAnchor()->GetPOVType()==1) {
        PcCopyMatrix4(&matrix,GetBodyMatrix());
        const bVector4 modelOffset=GetModelOffset();
        bVector4 worldOffset;
        eMulVector(&worldOffset,&matrix,&modelOffset);
        matrix.v3.x-=worldOffset.x;matrix.v3.y-=worldOffset.y;matrix.v3.z-=worldOffset.z;
    }
    unsigned int flags=0;
    if(reflection) {
        flags=0x401;
        matrix.v2.x=-matrix.v2.x;matrix.v2.y=-matrix.v2.y;matrix.v2.z=-matrix.v2.z;
    }
    bVector3 position;
    position.x=matrix.v3.x;position.y=matrix.v3.y;position.z=matrix.v3.z;
    matrix.v3.x=matrix.v3.y=matrix.v3.z=0.0f;
    if(GetFlag(CF_ISPLAYER)&&NumTimesRenderTestPlayerCar) {
        for(int i=0;i<NumTimesRenderTestPlayerCar;++i) {
            const CARPART_LOD lod=info->GetMinLodLevel();
            if(info->Render(view,&position,&matrix,mTireMatrices,mBrakeMatrices,mTireMatrices,
                flags,0,reflection,static_cast<float>(lod),lod,static_cast<CARPART_LOD>(0))&&view->ID<=3)
                mLastVisibleFrame=eFrameCounter;
        }
    } else {
        const CARPART_LOD lod=info->GetMinLodLevel();
        if(info->Render(view,&position,&matrix,mTireMatrices,mBrakeMatrices,mTireMatrices,
            flags,0,reflection,1.0f,lod,lod)&&view->ID<=3) mLastVisibleFrame=eFrameCounter;
    }
}




void CarRenderConn::Update(const RenderConn::Pkt_Car_Service& data,float dT)
{
    if (!CanUpdate()) return;
    CarRenderInfo* car_render_info = GetRenderInfo();
    if (!car_render_info) return;
    car_render_info->SetDamageInfo(data.mDamageInfo);
    car_render_info->SetDeltaTime(dT);
    car_render_info->SetLights(data.mLights);
    car_render_info->SetBrokenLights(data.mBrokenLights);
    car_render_info->SetFlashing(data.mFlashing);
    car_render_info->UpdateFlashing();
    car_render_info->NOSstate = data.mNos;
    car_render_info->mSteeringR = static_cast<unsigned short>(static_cast<long long>(
        static_cast<float>(mSteering[0]) * 10430.3779296875f));
    car_render_info->mSteeringL = static_cast<unsigned short>(static_cast<long long>(
        static_cast<float>(mSteering[1]) * 10430.3779296875f));
    const bVector3& velocity = *GetVelocity();
    const float carspeed = static_cast<float>(std::sqrt(
        (static_cast<float>(velocity.x)*velocity.x
         + static_cast<float>(velocity.y)*velocity.y)
         + static_cast<float>(velocity.z)*velocity.z));
    const float animationTime = static_cast<float>(dT) + mAnimTime;
    mAnimTime = static_cast<float>(animationTime);
    if (animationTime >= 10.0f) mAnimTime = static_cast<float>(animationTime - 10.0f);
    car_render_info->SetAnimationTime(mAnimTime);
    UpdateParts(dT,data);
    BuildRenderMatrix(dT);
    SetFlag(CF_ISRAINING,CheckForRain(eGetView(EVIEW_PLAYER1,false))
        || CheckForRain(eGetView(EVIEW_PLAYER2,false)));
    UpdateSteering(dT,data);
    UpdateTires(dT,carspeed,data);
    UpdateRoadNoise(dT,carspeed,data);
    UpdateBodyAnimation(dT,data);
    UpdateEngineAnimation(dT,data);
    UpdateRenderMatrix(dT);
    UpdateEffects(data,dT);
    VehicleRenderConn::Update(dT);
}

// PC00739400..00739417; complete operation, original binding provisional.
void CarRenderConn::GetRenderMatrix(bMatrix4* matrix)
{
    PcCopyMatrix4(matrix, &mRenderMatrix);
}
