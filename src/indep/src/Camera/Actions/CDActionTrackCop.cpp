#include "../../camera/CameraAI.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simables/ITransmission.h"
#include "../../Generated/AttribSys/Classes/pvehicle.h"
#include "../../../bware/inc/bware.hpp"

#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"



class CDActionTrackCop : public CameraAI::Action, public IAttachable, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director* director);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float val) ;
    void Update(float dT) ;
    void Reset() ;
    CDActionTrackCop(CameraAI::Director* director,IPlayer* player);
    ~CDActionTrackCop() ;
    bool Attach(UTL::COM::IUnknown* pOther) ;
    bool Detach(UTL::COM::IUnknown* pOther) ;
    bool IsAttached(const UTL::COM::IUnknown* pOther) const ;
    void OnAttached(IAttachable* pOther) ;
    void OnDetached(IAttachable* pOther) ;
    const IAttachable::List* GetAttachments() const ;
    void AquireCar();
    bool GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity) ;
    void OnCarDetached();
private:
    CameraMover* mMover;
    CameraAnchor* mAnchor; WorldConn::Reference mTarget;
    IPlayer* mPlayer; Sim::Attachments* mAttachments; IVehicle* mVehicle;
    EVIEW_ID mViewID;
};


const Attrib::StringKey& CDActionTrackCop::GetName() const
{ static Attrib::StringKey name("CDActionTrackCop"); return name; }


Attrib::StringKey CDActionTrackCop::GetNext() const
{ return Attrib::StringKey(); }


CameraMover* CDActionTrackCop::GetMover()
{ return mMover; }


void CDActionTrackCop::SetSpecial(float value )
{ }


void CDActionTrackCop::Reset()
{ }


bool CDActionTrackCop::Attach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Attach(pOther); }


bool CDActionTrackCop::Detach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Detach(pOther); }


bool CDActionTrackCop::IsAttached(const UTL::COM::IUnknown* pOther) const
{ return mAttachments->IsAttached(pOther); }


void CDActionTrackCop::OnAttached(IAttachable* pOther)
{ }


const IAttachable::List* CDActionTrackCop::GetAttachments() const
{ return &mAttachments->GetList(); }


void CDActionTrackCop::OnDetached(IAttachable* pOther)
{
    if (UTL::COM::Comparator(mPlayer)(pOther)) mPlayer=0;
    if (UTL::COM::Comparator(mVehicle)(pOther)) OnCarDetached();
}


void CDActionTrackCop::OnCarDetached()
{
    if (mTarget.IsValid()) mTarget.Set(0);
    if (mAnchor) mAnchor->SetWorldID(0);
    mVehicle=0;
}

CDActionTrackCop::CDActionTrackCop(CameraAI::Director* director,IPlayer* player)
    : IAttachable(this),mTarget(0),mPlayer(player),mVehicle(0),mViewID(director->GetViewID())
{
    mAttachments=new Sim::Attachments(this);
    mAttachments->Attach(mPlayer);
    bool renderCar=true;
    if(CameraAI::Action* previous=director->GetAction())
        if(CameraMover* mover=previous->GetMover()) renderCar=mover->OutsidePOV();
    mAnchor=new (__FILE__, __LINE__) CameraAnchor(0);
    AquireCar();
    if (mTarget.IsValid())
    {
        bMatrix4 mat;
        PcCopyMatrix4(&mat,mTarget.GetMatrix());
        if (mVehicle)
        {
            ICollisionBody* collision;
            mVehicle->PcQueryInterface(&collision);
            if (collision)
            {
                IRigidBody* irb = mVehicle->GetSimable()->GetRigidBody();
                UMath::Vector3 cg = collision->GetCenterOfGravity();
                irb->ConvertLocalToWorld(cg, false);
                const UMath::Vector3& position = irb->GetPosition();
                cg.x += position.x;
                cg.y += position.y;
                cg.z += position.z;
                mat.v3.x = cg.z;
                mat.v3.y = -cg.x;
                mat.v3.z = cg.y;
            }
        }
        mAnchor->Update(0.0f, mat, *mTarget.GetVelocity(), *mTarget.GetAcceleration());
    }
    mMover=new ("TrackCopCameraMover", 0) TrackCopCameraMover(director->GetViewID(),mAnchor,false);
    mMover->ResetState();
    static_cast<TrackCopCameraMover*>(mMover)->SetRenderCarPOV(renderCar);
}

#pragma optimize("y", off)
void CDActionTrackCop::AquireCar()
{
    if(!mPlayer) return;
    ISimable* simable=mPlayer->GetSimable();
    if((!simable || !UTL::COM::Comparator(simable)(mVehicle)) && mVehicle) {
        Detach(mVehicle);
        mVehicle=0;
    }
    if(mVehicle) return;
    simable=mPlayer->GetSimable();
    if(!simable) return;
    mTarget.Set(simable->GetWorldID());
    if(!mTarget.IsValid()) return;
    mVehicle=simable->PcQueryInterface<IVehicle>();
    if(!mVehicle) return;
    Attach(mVehicle);
    const char* model=mVehicle->GetVehicleAttributes().MODEL().mString;
    mAnchor->SetModel(static_cast<int>(bStringHash(model?model:"")));
    mAnchor->SetWorldID(mTarget.GetWorldID());
    ITransmission* transmission;
    if(mVehicle->PcQueryInterface(&transmission)) mAnchor->SetTopSpeed(transmission->GetMaxSpeedometer());
}
#pragma optimize("", on)



void CDActionTrackCop::Update(float elapsed)
{
    if(!mPlayer) {
        if(mVehicle) { Detach(mVehicle); mVehicle=0; }
        return;
    }
    AquireCar();
    if (mTarget.IsValid())
    {
        __declspec(align(16)) bMatrix4 mat;
        PcCopyMatrix4(&mat,mTarget.GetMatrix());
        if (mVehicle)
        {
            ICollisionBody* collision;
            mVehicle->PcQueryInterface(&collision);
            if (collision)
            {
                IRigidBody* irb = mVehicle->GetSimable()->GetRigidBody();
                UMath::Vector3 cg = collision->GetCenterOfGravity();
                cg.x = 0.0f;
                irb->ConvertLocalToWorld(cg, false);
                const UMath::Vector3& position = irb->GetPosition();
                cg.x += position.x;
                cg.y += position.y;
                cg.z += position.z;
                mat.v3.x = cg.z;
                mat.v3.y = -cg.x;
                mat.v3.z = cg.y;
            }
        }
        mAnchor->Update(elapsed, mat, *mTarget.GetVelocity(), *mTarget.GetAcceleration());
    }
}

CDActionTrackCop::~CDActionTrackCop()
{
    if(mPlayer) Detach(mPlayer);
    if(mVehicle) Detach(mVehicle);
    delete mMover;
    delete mAnchor;
    delete mAttachments;
}

CameraAI::Action* CDActionTrackCop::Construct(CameraAI::Director* director)
{
    const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
    for (IPlayer* const* playerIter=players.begin();
         playerIter!=players.end(); ++playerIter) {
        IPlayer* player=*playerIter;
        if(player->GetRenderPort()!=director->GetViewID()) continue;
        if(!player->GetSettings()) return 0;
        ISimable* simable=player->GetSimable();
        if(!simable || !simable->GetWorldID()) return 0;
        return new CDActionTrackCop(director,player);
    }
    return 0;
}

CameraAI::Action::Prototype _CDActionTrackCop(UCrc32("CDActionTrackCop"),&CDActionTrackCop::Construct);

bool CDActionTrackCop::GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity)
{
    if(!mVehicle) return false;
    IBody* body;
    mVehicle->PcQueryInterface<IBody>(&body);
    if(!body) return false;
    body->GetTransform(matrix);
    body->GetLinearVelocity(velocity);
    return true;
}
