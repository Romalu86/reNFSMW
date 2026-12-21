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

// Original FDR4 class declared in this source. Named fields are retained;
// complete historical container/base allocation ABI is not asserted.
class CDActionTrackCop : public CameraAI::Action, public IAttachable, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director*);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float) ;
    void Update(float) ;
    void Reset() ;
    CDActionTrackCop(CameraAI::Director*,IPlayer*);
    ~CDActionTrackCop() ;
    bool Attach(UTL::COM::IUnknown*) ;
    bool Detach(UTL::COM::IUnknown*) ;
    bool IsAttached(const UTL::COM::IUnknown*) const ;
    void OnAttached(IAttachable*) ;
    void OnDetached(IAttachable*) ;
    const IAttachable::List* GetAttachments() const ;
    void AquireCar();
    bool GetTrafficBasis(UMath::Matrix4&,UMath::Vector3&) ;
    void OnCarDetached();
private:
    CameraMover* mMover;
    CameraAnchor* mAnchor; WorldConn::Reference mTarget;
    IPlayer* mPlayer; Sim::Attachments* mAttachments; IVehicle* mVehicle;
    EVIEW_ID mViewID;
};

// PC 00481570 | PS2 GetName__C16CDActionTrackCop
const Attrib::StringKey& CDActionTrackCop::GetName() const
{ static Attrib::StringKey name("CDActionTrackCop"); return name; }

// PC 004815F0 | PS2 GetNext__C16CDActionTrackCop
Attrib::StringKey CDActionTrackCop::GetNext() const
{ return Attrib::StringKey(); }

// PC 00481610 | PS2 GetMover__16CDActionTrackCop
CameraMover* CDActionTrackCop::GetMover()
{ return mMover; }

// PC 00481620 | PS2 SetSpecial__16CDActionTrackCopf
void CDActionTrackCop::SetSpecial(float value )
{ }

// PC 0046A7C0 | PS2 Reset__16CDActionTrackCop
void CDActionTrackCop::Reset()
{ }

// PC 0046A7A0 | PS2 Attach__16CDActionTrackCopPQ33UTL3COM8IUnknown
bool CDActionTrackCop::Attach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Attach(pOther); }

// PC 0046A7B0 | PS2 Detach__16CDActionTrackCopPQ33UTL3COM8IUnknown
bool CDActionTrackCop::Detach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Detach(pOther); }

// PC 00481630 | PS2 IsAttached__C16CDActionTrackCopPCQ33UTL3COM8IUnknown
bool CDActionTrackCop::IsAttached(const UTL::COM::IUnknown* pOther) const
{ return mAttachments->IsAttached(pOther); }

// PC 00481640 | PS2 OnAttached__16CDActionTrackCopP11IAttachable
void CDActionTrackCop::OnAttached(IAttachable*)
{ }

// PC 00481650 | PS2 GetAttachments__C16CDActionTrackCop
const IAttachable::List* CDActionTrackCop::GetAttachments() const
{ return &mAttachments->GetList(); }

// PC 00473560 | PS2 OnDetached__16CDActionTrackCopP11IAttachable
void CDActionTrackCop::OnDetached(IAttachable* pOther)
{
    if (UTL::COM::Comparator(mPlayer)(pOther)) mPlayer=0;
    if (UTL::COM::Comparator(mVehicle)(pOther)) OnCarDetached();
}

// PC 0046A7D0 | PS2 OnCarDetached__16CDActionTrackCop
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
