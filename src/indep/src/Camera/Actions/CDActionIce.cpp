#include "../../Identifiers/Gameplay.hpp"
#include "../../camera/CameraAI.hpp"
#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"
#include "../ICE/ICEMover.hpp"
#include "../ICE/ICEManager.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/ITransmission.h"
#include "../../interfaces/simables/IEngine.h"
#include "../../interfaces/simables/ISuspension.h"
class ICETrack;


class CDActionIce : public CameraAI::Action, public IAttachable
{
public:
    static CameraAI::Action* Construct(CameraAI::Director* director);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float val) ;
    void Update(float dT) ;
    void Reset() ;
    CDActionIce(CameraAI::Director* director,IPlayer* player);
    ~CDActionIce() ;
    bool Attach(UTL::COM::IUnknown* pOther) ;
    bool Detach(UTL::COM::IUnknown* pOther) ;
    bool IsAttached(const UTL::COM::IUnknown* pOther) const ;
    void OnAttached(IAttachable* pOther) ;
    void OnDetached(IAttachable* pOther) ;
    const IAttachable::List* GetAttachments() const ;
    void AquireCar();
    void ReleaseCar(bool detach);
private:
    ActionQueue mActionQ;
    Attrib::StringKey mPrev;
    ICEAnchor* mAnchor; ICEMover* mMover;
    WorldConn::Reference mTarget;
    IPlayer* mPlayer; Sim::Attachments* mAttachments; IVehicle* mVehicle;
    ICETrack* mTrack; bool mDone;
    ICE::Matrix4 GetAnchorMatrix();
    void UpdateAnchor(float elapsed,const ICE::Matrix4& matrix);
};


const Attrib::StringKey& CDActionIce::GetName() const
{ static Attrib::StringKey name("CDActionIce"); return name; }


Attrib::StringKey CDActionIce::GetNext() const
{ if (mDone) return mPrev; return Attrib::StringKey(""); }


CameraMover* CDActionIce::GetMover()
{ return mMover; }


void CDActionIce::SetSpecial(float value )
{ }


void CDActionIce::Reset()
{ }


bool CDActionIce::Attach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Attach(pOther); }


bool CDActionIce::Detach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Detach(pOther); }


bool CDActionIce::IsAttached(const UTL::COM::IUnknown* pOther) const
{ return mAttachments->IsAttached(pOther); }


void CDActionIce::OnAttached(IAttachable* pOther)
{ }


const IAttachable::List* CDActionIce::GetAttachments() const
{ return &mAttachments->GetList(); }


void CDActionIce::OnDetached(IAttachable* pOther)
{
    if (UTL::COM::Comparator(mPlayer)(pOther)) mPlayer=0;
    if (UTL::COM::Comparator(mVehicle)(pOther)) ReleaseCar(false);
}


void CDActionIce::ReleaseCar(bool detach)
{
    if (mVehicle) {
        if (detach) Detach(mVehicle);
        mVehicle=0;
    }
    mTarget.Set(0);
}

bool Tweak_EnableICEAuthoring;
bool Tweak_ForceICEReplay;

CDActionIce::CDActionIce(CameraAI::Director* director,IPlayer* player)
    : IAttachable(this),mActionQ(0,WORLD_SERVICE_KEY_DEBUG_ACTION_QUEUE,"CDActionIce",false),mPrev(),mTarget(0),
      mPlayer(player),mVehicle(0),mTrack(0),mDone(false)
{
    mAttachments=new Sim::Attachments(this);
    mAttachments->Attach(mPlayer);
    if(CameraAI::Action* previous=director->GetAction()) mPrev=previous->GetName();
    mAnchor=new (__FILE__, __LINE__) ICEAnchor;
    AquireCar();
    if(mTarget.IsValid()) UpdateAnchor(0.0f,GetAnchorMatrix());
    mMover=new ("ICEMover", 0) ICEMover(director->GetViewID(),mAnchor);
}

CDActionIce::~CDActionIce()
{
    TheICEManager.SetGenericCameraToPlay("","");
    if(mPlayer) mAttachments->Detach(mPlayer);
    ReleaseCar(true);
    delete mMover;
    delete mAnchor;
    delete mAttachments;
}

CameraAI::Action* CDActionIce::Construct(CameraAI::Director* director)
{
    for (IPlayer** playerIter=IPlayer::GetList(PLAYER_LOCAL).begin();
         playerIter!=IPlayer::GetList(PLAYER_LOCAL).end(); ++playerIter) {
        IPlayer* player=*playerIter;
        if(player->GetRenderPort()!=director->GetViewID()) continue;
        if(!player->GetSettings()) return 0;
        ISimable* simable=player->GetSimable();
        if(!simable || !simable->GetWorldID()) return 0;
        if(!TheICEManager.ChooseCameraPlaybackTrack() && !Tweak_ForceICEReplay) return 0;
        return new CDActionIce(director,player);
    }
    return 0;
}

void CDActionIce::AquireCar()
{
    if(!mPlayer) return;
    ISimable* simable=mPlayer->GetSimable();
    if(!simable || !UTL::COM::Comparator(simable)(mVehicle)) ReleaseCar(true);
    if(mVehicle) return;
    simable=mPlayer->GetSimable();
    if(!simable) return;
    mTarget.Set(simable->GetWorldID());
    if(!mTarget.IsValid()) return;
    mVehicle=simable->PcQueryInterface<IVehicle>();
    if(!mVehicle) return;
    Attach(mVehicle);
    if(ITransmission* transmission=mVehicle->PcQueryInterface<ITransmission>())
        mAnchor->SetTopSpeed(transmission->GetMaxSpeedometer());
    if(ISuspension* suspension=mVehicle->PcQueryInterface<ISuspension>())
        mAnchor->SetNumWheels(suspension->GetNumWheels()!=0);
}

ICE::Matrix4 CDActionIce::GetAnchorMatrix()
{
    const bMatrix4& source=*mTarget.GetMatrix();
    ICE::Matrix4 matrix;
    PcCopyMatrix4(reinterpret_cast<bMatrix4*>(&matrix),&source);
    if(mVehicle) {
        if(ICollisionBody* collision=mVehicle->PcQueryInterface<ICollisionBody>()) {
            IRigidBody* body=mVehicle->GetSimable()->GetRigidBody();
            UMath::Vector3 center=collision->GetCenterOfGravity();
            body->ConvertLocalToWorld(center,false);
            const UMath::Vector3& position=body->GetPosition();
            center.x+=position.x;center.y+=position.y;center.z+=position.z;
            matrix.v3.x=center.z;matrix.v3.y=-center.x;matrix.v3.z=center.y;
        }
    }
    return matrix;
}

void CDActionIce::UpdateAnchor(float elapsed,const ICE::Matrix4& matrix)
{
    ICE::Vector3 velocity,acceleration;
    const bVector3& sourceVelocity=*mTarget.GetVelocity();
    velocity.x=sourceVelocity.x;velocity.y=sourceVelocity.y;velocity.z=sourceVelocity.z;
    const bVector3& sourceAcceleration=*mTarget.GetAcceleration();
    acceleration.x=sourceAcceleration.x;acceleration.y=sourceAcceleration.y;acceleration.z=sourceAcceleration.z;
    mAnchor->Update(elapsed,matrix,velocity,acceleration);
}

void CDActionIce::Update(float elapsed)
{
    ISimable* simable;
    while(!mActionQ.IsEmpty()) {
        const ActionRef action=mActionQ.GetAction();
        if(!action.IsNull() && action.ID()==CAMERAACTION_DEBUG && Tweak_EnableICEAuthoring) {
            Tweak_EnableICEAuthoring=false;
            mDone=true;
        }
        mActionQ.PopAction();
    }
    if(!mPlayer) { ReleaseCar(true);return; }
    AquireCar();
    if(!mTarget.IsValid()) return;
    const ICE::Matrix4 matrix=GetAnchorMatrix();
    mAnchor->SetSlipAngle(0.0f);
    if(mVehicle) mAnchor->SetSlipAngle(mVehicle->GetSlipAngle());
    mAnchor->SetRPM(0.0f);
    mAnchor->SetNosEngaged(false);
    mAnchor->SetNosPercentageLeft(0.0f);
    if(mVehicle) {
        if (mVehicle->PcQueryInterface(&simable)) {
            if(IEngine* engine=simable->PcQueryInterface<IEngine>()) {
                mAnchor->SetRPM(engine->GetRPM());
                mAnchor->SetNosEngaged(engine->IsNOSEngaged());
                mAnchor->SetNosPercentageLeft(engine->GetNOSCapacity());
            }
        }
    }
    float slip=0.0f;
    if(mVehicle) {
        if(ISuspension* suspension=mVehicle->PcQueryInterface<ISuspension>()) {
            for(unsigned int wheel=0;wheel<suspension->GetNumWheels();++wheel)
                if(suspension->GetWheelSlip(wheel)>0.0f) slip+=suspension->GetWheelSlip(wheel);
        }
    }
    mAnchor->SetForwardSlip(slip);
    UpdateAnchor(elapsed,matrix);
    if(TheICEManager.GetState()<=0 && Tweak_ForceICEReplay) TheICEManager.ChooseReplayCamera();
}

CameraAI::Action::Prototype _CDActionIce(UCrc32("CDActionIce"),&CDActionIce::Construct);
