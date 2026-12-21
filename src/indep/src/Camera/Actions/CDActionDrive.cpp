#include "../../camera/CameraAI.hpp"
#include "../../Sim/Simulation.h"
#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"
#include "../../interfaces/simables/IAI.h"
#include "../../Generated/Messages/MJumpCut.h"
#include "../ICE/ICEManager.hpp"
#include "../../frontend/Database/FEDatabase.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/ITransmission.h"
#include "../../interfaces/simables/IInput.h"
#include "../../interfaces/simables/IEngine.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IExplosion.h"
#include "../../World/VisualTreatment.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../frontend/Database/VehicleDB.hpp"
#include "../../interfaces/IBody.h"
#include "../../Sim/SimTypes.h"
#include "../../Generated/AttribSys/Classes/pvehicle.h"
#include "../../../bware/inc/bware.hpp"
extern "C" float rsqrt(float);
extern bool UseTotaledCarCamera;
void MaybeCameraShake(int,bVector3*);
namespace VehicleClass { extern const UCrc32 CAR; }

// Original FDR4 class declared in this source. Named fields are retained;
// complete historical container/base allocation ABI is not asserted.
class CDActionDrive : public CameraAI::Action, public IAttachable, public Sim::Collision::IListener, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director*);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float) ;
    void Update(float) ;
    void Reset() ;
    CDActionDrive(CameraAI::Director*,IPlayer*);
    ~CDActionDrive() ;
    bool Attach(UTL::COM::IUnknown*) ;
    bool Detach(UTL::COM::IUnknown*) ;
    bool IsAttached(const UTL::COM::IUnknown*) const ;
    void OnAttached(IAttachable*) ;
    void OnDetached(IAttachable*) ;
    const IAttachable::List* GetAttachments() const ;
    void AquireCar();
    bool GetTrafficBasis(UMath::Matrix4&,UMath::Vector3&) ;
    void OnCollision(const Sim::Collision::Info&) ;
    void OnCarDetached();
    void MessageJumpCut(const MJumpCut&);
private:
    CameraMover* mMover;
    CameraMover* mRearViewMirrorMover;
    CameraAnchor* mAnchor; WorldConn::Reference mTarget;
    IPlayer* mPlayer; Sim::Attachments* mAttachments; IVehicle* mVehicle;
    float mGameBreakerScale;
    EVIEW_ID mViewID;
    float mDampCollisionTime,mGroundCollisionTime,mObjectCollisionTime,mMaxCollisionTime;
    float mPulseTimer,mCinematicMomementTimer;
    bool mCinematicMomementTimerInc; int mGear;
    Hermes::HHANDLER mMsgJumpCut;
};

// Raw FDR4 00935930: kCinematicMomementSeconds:S14; PC 008ED454.
static float kCinematicMomementSeconds=2.0f;

// Original global0093593C; native byte00911054, zero-initialized storage.
#pragma bss_seg(push, ".bss$W01")
bool gCinematicMomementCamera;
#pragma bss_seg(pop)
// Original global00935948, native byte911055; full Update producer remains a
// separately open camera-chain method. This restores only its actual storage.
bool gGameBreakerCamera;

// PC 00481150 | PS2 GetName__C13CDActionDrive
const Attrib::StringKey& CDActionDrive::GetName() const
{ static Attrib::StringKey name("CDActionDrive"); return name; }

// PC 004811D0 | PS2 GetNext__C13CDActionDrive
Attrib::StringKey CDActionDrive::GetNext() const
{ return Attrib::StringKey(); }

// PC 004811F0 | PS2 GetMover__13CDActionDrive
CameraMover* CDActionDrive::GetMover()
{ return mMover; }

// PC 00481200 | PS2 SetSpecial__13CDActionDrivef
void CDActionDrive::SetSpecial(float val)
{ if (val>0.0f) { kCinematicMomementSeconds=val; mCinematicMomementTimerInc=true; } }

// PC 0046A6D0 | PS2 Reset__13CDActionDrive
void CDActionDrive::Reset()
{
    mGameBreakerScale=0.0f;
    mDampCollisionTime=0.0f;
    mGroundCollisionTime=0.0f;
    mObjectCollisionTime=0.0f;
    mPulseTimer=0.0f;
    mCinematicMomementTimer=0.0f;
    mCinematicMomementTimerInc=false;
    mGear=0;
}

// PC 0046A640 | PS2 Attach__13CDActionDrivePQ33UTL3COM8IUnknown
bool CDActionDrive::Attach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Attach(pOther); }

// PC 0046A650 | PS2 Detach__13CDActionDrivePQ33UTL3COM8IUnknown
bool CDActionDrive::Detach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Detach(pOther); }

// PC 00481230 | PS2 IsAttached__C13CDActionDrivePCQ33UTL3COM8IUnknown
bool CDActionDrive::IsAttached(const UTL::COM::IUnknown* pOther) const
{ return mAttachments->IsAttached(pOther); }

// PC 00481240 | PS2 OnAttached__13CDActionDriveP11IAttachable
void CDActionDrive::OnAttached(IAttachable*)
{ }

// PC 00481250 | PS2 GetAttachments__C13CDActionDrive
const IAttachable::List* CDActionDrive::GetAttachments() const
{ return &mAttachments->GetList(); }

// PC 00472400 | PS2 OnDetached__13CDActionDriveP11IAttachable
void CDActionDrive::OnDetached(IAttachable* pOther)
{
    if (UTL::COM::Comparator(mPlayer)(pOther)) mPlayer=0;
    if (UTL::COM::Comparator(mVehicle)(pOther)) OnCarDetached();
}

void CDActionDrive::OnCarDetached()
{
    Sim::Collision::RemoveListener(static_cast<Sim::Collision::IListener*>(this),mVehicle);
    if (mTarget.IsValid()) mTarget.Set(0);
    if (mAnchor) mAnchor->SetWorldID(0);
    mVehicle=0;
}


#pragma auto_inline(off)
CDActionDrive::CDActionDrive(CameraAI::Director* director,IPlayer* player)
    : IAttachable(this),mTarget(0),mPlayer(player),mVehicle(0),mGameBreakerScale(0.0f),
      mViewID(director->GetViewID()),mDampCollisionTime(0.0f),mGroundCollisionTime(0.0f),
      mObjectCollisionTime(0.0f),mMaxCollisionTime(2.0f),mPulseTimer(0.0f),
      mCinematicMomementTimer(0.0f),mCinematicMomementTimerInc(false),mGear(0)
{
    gCinematicMomementCamera=false;
    gGameBreakerCamera=false;
    if(director->mPrepareToEnableIce) {
        gCinematicMomementCamera=true;
        mCinematicMomementTimer=1.0f;
        kCinematicMomementSeconds=2.0f;
        mPulseTimer=0.3f;
    }
    mAttachments=new Sim::Attachments(this);
    mMsgJumpCut=Hermes::Handler::PcCreateMember(this,&CDActionDrive::MessageJumpCut,UCrc32("CameraMessagePort"),0);
    mAttachments->Attach(mPlayer);
    bool smoothExit=false;
    if(CameraAI::Action* previous=director->GetAction())
        if(CameraMover* mover=previous->GetMover())
            if(mover->GetType()==CM_ICE) smoothExit=TheICEManager.IsSmoothExit();
    mAnchor=new (__FILE__, __LINE__) CameraAnchor(0);
    if(mCinematicMomementTimer>0.0f) mAnchor->SetZoom(1.0f-mCinematicMomementTimer*0.4f);
    AquireCar();
    if(mTarget.IsValid()) {
        bMatrix4 matrix;
        PcCopyMatrix4(&matrix,mTarget.GetMatrix());
        if(mVehicle) {
            ICollisionBody* collision;
            mVehicle->PcQueryInterface(&collision);
            if(collision) {
                IRigidBody* body=mVehicle->GetSimable()->GetRigidBody();
                UMath::Vector3 center=collision->GetCenterOfGravity();
                body->ConvertLocalToWorld(center,false);
                const UMath::Vector3& position=body->GetPosition();
                center.x+=position.x; center.y+=position.y; center.z+=position.z;
                matrix.v3.x=center.z; matrix.v3.y=-center.x; matrix.v3.z=center.y;
            }
        }
        mAnchor->Update(0.0f,matrix,*mTarget.GetVelocity(),*mTarget.GetAcceleration());
    }
    mMover=new (__FILE__, __LINE__) CubicCameraMover(director->GetViewID(),mAnchor,mPlayer->GetSettings()->CurCam,smoothExit,false,false,true);
    mRearViewMirrorMover=new ("RearViewMirrorCameraMover", 0) RearViewMirrorCameraMover(3,mAnchor);
}
#pragma auto_inline(on)

CDActionDrive::~CDActionDrive()
{
    if(mMsgJumpCut) Hermes::Handler::Destroy(mMsgJumpCut);
    if(mPlayer) Detach(mPlayer);
    if(mVehicle) Detach(mVehicle);
    delete mRearViewMirrorMover;
    delete mMover;
    delete mAnchor;
    delete mAttachments;
    Sim::Collision::RemoveListener(static_cast<Sim::Collision::IListener*>(this));
}

CameraAI::Action* CDActionDrive::Construct(CameraAI::Director* director)
{
    for (IPlayer** playerIter=IPlayer::GetList(PLAYER_LOCAL).begin();
         playerIter!=IPlayer::GetList(PLAYER_LOCAL).end(); ++playerIter) {
        IPlayer* player=*playerIter;
        if(player->GetRenderPort()!=director->GetViewID()) continue;
        if(!player->GetSettings()) return 0;
        ISimable* simable=player->GetSimable();
        if(!simable || !simable->GetWorldID()) return 0;
        return new CDActionDrive(director,player);
    }
    return 0;
}

void CDActionDrive::AquireCar()
{
    if(!mPlayer) return;
    ISimable* simable=mPlayer->GetSimable();
    if((!simable || !UTL::COM::Comparator(simable)(mVehicle)) && mVehicle) {
        Detach(mVehicle); mVehicle=0;
    }
    if(mVehicle) return;
    simable=mPlayer->GetSimable();
    if(!simable) return;
    mTarget.Set(simable->GetWorldID());
    if(!mTarget.IsValid()) return;
    mVehicle=simable->PcQueryInterface<IVehicle>();
    if(!mVehicle) return;
    Attach(mVehicle);
    Sim::Collision::AddListener(static_cast<Sim::Collision::IListener*>(this),mVehicle,"CDActionDrive");
    const char* model=mVehicle->GetVehicleAttributes().MODEL().mString;
    mAnchor->SetModel(static_cast<int>(bStringHash(model?model:"")));
    mAnchor->SetWorldID(mTarget.GetWorldID());
    const UMath::Vector3 dimensions = simable->GetRigidBody()->GetDimension();
    const bVector3 anchorDimensions(dimensions.x, dimensions.y, dimensions.z, 0.0f);
    mAnchor->SetDimension(anchorDimensions);
    ITransmission* transmission;
    if(mVehicle->PcQueryInterface(&transmission)) {
        mAnchor->SetTopSpeed(transmission->GetMaxSpeedometer());
        mGear=transmission->GetGear();
    }
}

bool CDActionDrive::GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity)
{
    if(!mVehicle) return false;
    IBody* body;
    mVehicle->PcQueryInterface<IBody>(&body);
    if(!body) return false;
    body->GetTransform(matrix);
    body->GetLinearVelocity(velocity);
    return true;
}

void CDActionDrive::MessageJumpCut(const MJumpCut& message)
{
    if(mAnchor && message.GetAnchorWorldID()==mAnchor->GetWorldID())
        static_cast<CubicCameraMover*>(mMover)->SetSnapNext();
}

void CDActionDrive::OnCollision(const Sim::Collision::Info& collision)
{
    const UMath::Vector3& velocity=collision.closingVel;
    const float magnitude=rsqrt((velocity.x*velocity.x+velocity.y*velocity.y)+velocity.z*velocity.z);
    float* timer=0;
    float threshold,scale;
    switch(collision.Type()) {
    case Sim::Collision::Info::GROUND:timer=&mGroundCollisionTime;threshold=3.0f;scale=0.05f;break;
    case Sim::Collision::Info::WORLD:timer=&mDampCollisionTime;threshold=5.0f;scale=0.025f;break;
    case Sim::Collision::Info::OBJECT:timer=&mObjectCollisionTime;threshold=20.0f;scale=0.01f;break;
    default:return;
    }
    if(magnitude>threshold) {
        float factor=(magnitude-threshold)*scale;
        if(factor>=1.0f) factor=1.0f;
        const float duration=factor*mMaxCollisionTime;
        if(duration>*timer) *timer=duration;
    }
}

CameraAI::Action::Prototype _CDActionDrive(UCrc32("CDActionDrive"),&CDActionDrive::Construct);

#pragma inline_depth(1)
void CDActionDrive::Update(float elapsed)
{
    ICollisionBody* collision;
    gCinematicMomementCamera=false;
    gGameBreakerCamera=false;
    mDampCollisionTime-=elapsed;
    if(mDampCollisionTime<0.0f) mDampCollisionTime=0.0f;
    mGroundCollisionTime-=elapsed;
    if(mGroundCollisionTime<0.0f) mGroundCollisionTime=0.0f;
    mObjectCollisionTime-=elapsed;
    if(mObjectCollisionTime<0.0f) mObjectCollisionTime=0.0f;
    if(!mPlayer) {
        if(mVehicle) { Detach(mVehicle);mVehicle=0; }
        return;
    }
    AquireCar();
    mAnchor->SetVehicleDestroyed(false);
    if(mVehicle && mVehicle->IsDestroyed()) mAnchor->SetVehicleDestroyed(true);
    if(mMover->OutsidePOV() && GRaceStatus::Exists()) {
        GRaceStatus& race=GRaceStatus::Get();
        if(race.GetIsTimeLimited() && race.GetRaceTimeRemaining()<=0.0f) {
            GRacerInfo* racer=race.GetRacerInfo(mPlayer->GetSimable());
            if(racer && !racer->GetIsKnockedOut()) return;
        }
    }
    if(GRaceStatus::Exists()) {
        GRacerInfo* racer=GRaceStatus::Get().GetRacerInfo(mPlayer->GetSimable());
        if(racer && racer->GetIsTotalled()) return;
    }
    mAnchor->SetCloseToRoadBlock(false);
    if(IVehicleAI* ai=mVehicle->GetAIVehiclePtr()) {
        if(IPursuit* pursuit=ai->GetPursuit()) {
            float distance=0.0f;
            if(pursuit->GetNearestCopInRoadblock(&distance) && distance>3.0f &&
               distance<mAnchor->GetVelocityMagnitude()*0.25f) {
                for (IVehicle** copIter=IVehicle::GetList(VEHICLE_AICOPS).begin(), ** copEnd=IVehicle::GetList(VEHICLE_AICOPS).end();
                     copIter!=copEnd; ++copIter) {
                    IVehicle* cop=*copIter;
                    if(!cop || !cop->IsActive() || cop->GetVehicleClass()!=VehicleClass::CAR) continue;
                    const UMath::Vector3& position=cop->GetPosition();
                    const bVector3& origin=*mAnchor->GetGeometryPosition();
                    bVector3 delta(position.z-origin.x, -position.x-origin.y, position.y-origin.z, 0.0f);
                    const float distanceToCop=PcMagnitudeVector3(&delta);
                    if(!(distanceToCop>3.0f && distanceToCop<mAnchor->GetVelocityMagnitude()*0.25f)) continue;
                    bVector3 direction;
                    PcNormalizeVector3(&direction,&delta);
                    const bVector3& forward=*mAnchor->GetForwardVector();
                    const float alignment=(direction.y*forward.y+direction.z*forward.z)+direction.x*forward.x;
                    if(!(alignment>0.7f)) continue;
                    const float clamped=PcClampScalar(alignment,0.0f,1.0f);
                    const float sideScale=std::sqrt(1.0f-static_cast<float>(clamped)*clamped);
                    const float sideX=delta.x*sideScale,sideY=delta.y*sideScale;
                    if(std::sqrt(sideX*sideX+sideY*sideY)<2.75f) {
                        mAnchor->SetCloseToRoadBlock(true);
                        UseTotaledCarCamera=true;
                        break;
                    }
                }
            }
        }
    }
    IInput* input=mVehicle?mVehicle->PcQueryInterface<IInput>():0;
    if(input) {
        mMover->SetLookBack(false);
        if(input->IsLookBackButtonPressed() && !mVehicle->IsStaging()) mMover->SetLookBack(true);
        mAnchor->SetBrakeEngaged(false);
        if(input->GetControls().fHandBrake>0.0f || input->GetControls().fBrake>0.0f)
            mAnchor->SetBrakeEngaged(true);
    }
    if(mPulseTimer>0.0f) mPulseTimer-=elapsed;
    if(mPulseTimer>0.0f && mPulseTimer<0.05f) {
        mPulseTimer=0.0f;
        if(IVisualTreatment* treatment=IVisualTreatment::Get()) treatment->TriggerPulse(0.2f);
    }
    if(mCinematicMomementTimerInc) {
        if(mCinematicMomementTimer<1.0f) mCinematicMomementTimer+=(elapsed/kCinematicMomementSeconds)*4.0f;
        else mCinematicMomementTimer=1.0f;
    }
    else {
        if(mCinematicMomementTimer>0.0f) mCinematicMomementTimer-=elapsed/kCinematicMomementSeconds;
        else mCinematicMomementTimer=0.0f;
    }
    if(mCinematicMomementTimer>0.001f) gCinematicMomementCamera=true;
    if(gCinematicMomementCamera) {
        if(Camera* camera=mMover->GetCamera()) {
            float speed=(1.0f-mCinematicMomementTimer)*0.75f+0.25f;
            if(speed>0.9f) speed=1.0f;
            camera->SetSimTimeMultiplier(speed);
        }
    }
    if(mPlayer->InGameBreaker()) {
        mGameBreakerScale+=elapsed*4.0f;
        if(mGameBreakerScale>=1.0f) mGameBreakerScale=1.0f;
    }
    else {
        mGameBreakerScale-=elapsed;
        if(!(mGameBreakerScale>0.0f)) mGameBreakerScale=0.0f;
    }
    if(mGameBreakerScale>0.001f) gGameBreakerCamera=true;
    if(PlayerSettings* settings=mPlayer->GetSettings()) {
        const POVTypes pov=GetPOVTypeFromPlayerCamera(settings->CurCam);
        input=mVehicle?mVehicle->PcQueryInterface<IInput>():0;
        if(input) {
            static int old_pov=-1;
            if(input->IsPullBackButtonPressed()) {
                old_pov=pov;
                mMover->SetPovType(6);
            }
            else {
                input->IsLookBackButtonPressed();
                if(old_pov>-1) { mMover->SetPovType(old_pov);old_pov=-1; }
                else mMover->SetPovType(pov);
            }
        }
        else mMover->SetPovType(pov);
    }
    if(!mTarget.IsValid()) return;
    if(mVehicle) mAnchor->SetDragRace(mVehicle->GetDriverStyle()==STYLE_DRAG);
    bMatrix4 matrix;
        PcCopyMatrix4(&matrix,mTarget.GetMatrix());
    mAnchor->SetSurface(SimSurface::kNull);
    mAnchor->SetTouchingGround(false);
    if(mVehicle) {
        if (mVehicle->PcQueryInterface(&collision)) {
            IRigidBody* body=mVehicle->GetSimable()->GetRigidBody();
            UMath::Vector3 center=collision->GetCenterOfGravity();
            center.x=0.0f;
            body->ConvertLocalToWorld(center,false);
            const UMath::Vector3& position=body->GetPosition();
            center.x+=position.x;center.y+=position.y;center.z+=position.z;
            matrix.v3.x=center.z;matrix.v3.y=-center.x;matrix.v3.z=center.y;
            if(ISuspension* suspension=mVehicle->PcQueryInterface<ISuspension>()) {
                const int touching=suspension->GetNumWheelsOnGround();
                if(static_cast<unsigned int>(touching)==suspension->GetNumWheels()) {
                    SimSurface surface(mVehicle->GetSimable()->GetWPos().GetSurface());
                    mAnchor->SetSurface(surface);
                }
                if(suspension->GetNumWheelsOnGround()>0) mAnchor->SetTouchingGround(true);
            }
        }
    }
    mAnchor->SetNosEngaged(false);
    mAnchor->SetOverRev(false);
    if(mVehicle) {
        if(ISimable* simable=mVehicle->PcQueryInterface<ISimable>()) {
            if(IEngine* engine=simable->PcQueryInterface<IEngine>()) {
                mAnchor->SetNosEngaged(engine->IsNOSEngaged());
                const float rpm=engine->GetRPM();
                mAnchor->SetOverRev(engine->GetRedline()-500.0f<rpm);
            }
        }
    }
    float drift=0.0f;
    if(mAnchor->IsTouchingGround() && mVehicle) {
        float angle=mVehicle->GetSlipAngle();
        if(angle<0.0f) angle=-angle;
        const float speedFraction=PcClampedRangeFraction(mVehicle->GetAbsoluteSpeed(),10.0f,20.0f);
        drift=PcClampedRangeFraction(angle*360.0f,0.0f,90.0f)*speedFraction;
    }
    mAnchor->SetDrift(drift);
    mAnchor->SetGearChanging(false);
    if(ITransmission* transmission=mVehicle->PcQueryInterface<ITransmission>()) {
        const int gear=transmission->GetGear();
        mAnchor->SetGearChanging(gear!=mGear);
        mGear=gear;
    }
    mAnchor->SetCollisionDamping(mDampCollisionTime/mMaxCollisionTime);
    mAnchor->SetGroundCollision(mGroundCollisionTime/mMaxCollisionTime);
    mAnchor->SetObjectCollision(mObjectCollisionTime/mMaxCollisionTime);
    const float zoom=mGameBreakerScale>mCinematicMomementTimer?mGameBreakerScale:mCinematicMomementTimer;
    mAnchor->SetZoom(1.0f-zoom*0.4f);
    mAnchor->Update(elapsed,matrix,*mTarget.GetVelocity(),*mTarget.GetAcceleration());
    if(mViewID!=1 && mViewID!=2) return;
    MaybeCameraShake(mViewID-1,mAnchor->GetAcceleration());
    for (IExplosion** explosionIter=IExplosion::GetList().begin(), ** explosionEnd=IExplosion::GetList().end();
         explosionIter!=explosionEnd; ++explosionIter) {
        IExplosion* explosion=*explosionIter;
        const UMath::Vector3& origin=explosion->GetOrigin();
        const bVector3& eye=*mMover->GetCamera()->GetPosition();
        bVector3 delta(origin.z-eye.x, -origin.x-eye.y, origin.y-eye.z, 0.0f);
        const float distance=std::sqrt((delta.z*delta.z+delta.y*delta.y)+delta.x*delta.x);
        if(explosion->GetMaximumRadius()+2.0f>distance && distance>0.0f) {
            bVector3 direction;
            PcNormalizeVector3(&direction,&delta);
            const float factor=-explosion->GetExpansionSpeed()/elapsed;
            bVector3 acceleration(direction.x*factor, direction.y*factor, direction.z*factor, 0.0f);
            MaybeCameraShake(mViewID-1,&acceleration);
        }
    }
}
#pragma inline_depth()
