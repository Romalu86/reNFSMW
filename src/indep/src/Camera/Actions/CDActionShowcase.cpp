#include "../../camera/CameraAI.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/IBody.h"
#include "../../Gameplay/GRaceStatus.h"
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
class CDActionShowcase : public CameraAI::Action, public IAttachable
{
public:
    static CameraAI::Action* Construct(CameraAI::Director*);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float) ;
    void Update(float) ;
    void Reset() ;
    CDActionShowcase(CameraAI::Director*,IPlayer*);
    ~CDActionShowcase() ;
    bool Attach(UTL::COM::IUnknown*) ;
    bool Detach(UTL::COM::IUnknown*) ;
    bool IsAttached(const UTL::COM::IUnknown*) const ;
    void OnAttached(IAttachable*) ;
    void OnDetached(IAttachable*) ;
    const IAttachable::List* GetAttachments() const ;
    void AquireCar();
    void OnCarDetached();
private:
    CameraMover* mMover;
    CameraAnchor* mAnchor; WorldConn::Reference mTarget;
    IPlayer* mPlayer; Sim::Attachments* mAttachments; IVehicle* mVehicle;
    EVIEW_ID mViewID;
};

// PC 00473940 | PS2 GetName__C16CDActionShowcase
const Attrib::StringKey& CDActionShowcase::GetName() const
{ static Attrib::StringKey name("CDActionShowcase"); return name; }

// PC 004739C0 | PS2 GetNext__C16CDActionShowcase
Attrib::StringKey CDActionShowcase::GetNext() const
{ return Attrib::StringKey(); }

// PC 004739E0 | PS2 GetMover__16CDActionShowcase
CameraMover* CDActionShowcase::GetMover()
{ return mMover; }

// PC 004739F0 | PS2 SetSpecial__16CDActionShowcasef
void CDActionShowcase::SetSpecial(float value )
{ }

// PC 0046A820 | PS2 Reset__16CDActionShowcase
void CDActionShowcase::Reset()
{ }

// PC 0046A800 | PS2 Attach__16CDActionShowcasePQ33UTL3COM8IUnknown
bool CDActionShowcase::Attach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Attach(pOther); }

// PC 0046A810 | PS2 Detach__16CDActionShowcasePQ33UTL3COM8IUnknown
bool CDActionShowcase::Detach(UTL::COM::IUnknown* pOther)
{ return mAttachments->Detach(pOther); }

// PC 00473A00 | PS2 IsAttached__C16CDActionShowcasePCQ33UTL3COM8IUnknown
bool CDActionShowcase::IsAttached(const UTL::COM::IUnknown* pOther) const
{ return mAttachments->IsAttached(pOther); }

// PC 00473A10 | PS2 OnAttached__16CDActionShowcaseP11IAttachable
void CDActionShowcase::OnAttached(IAttachable*)
{ }

// PC 00473A20 | PS2 GetAttachments__C16CDActionShowcase
const IAttachable::List* CDActionShowcase::GetAttachments() const
{ return &mAttachments->GetList(); }

// PC 00473A40 | PS2 OnDetached__16CDActionShowcaseP11IAttachable
void CDActionShowcase::OnDetached(IAttachable* pOther)
{
    if (UTL::COM::Comparator(mPlayer)(pOther)) mPlayer=0;
    if (UTL::COM::Comparator(mVehicle)(pOther)) OnCarDetached();
}

// PC 0046A830 | PS2 OnCarDetached__16CDActionShowcase
void CDActionShowcase::OnCarDetached()
{
    if (mTarget.IsValid()) mTarget.Set(0);
    if (mAnchor) mAnchor->SetWorldID(0);
    mVehicle=0;
}

static bool IsRightSide();

CDActionShowcase::CDActionShowcase(CameraAI::Director* director,IPlayer* player)
    : IAttachable(this),mTarget(0),mPlayer(player),mVehicle(0),mViewID(director->GetViewID())
{
    mAttachments=new Sim::Attachments(this);
    mAttachments->Attach(mPlayer);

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
    mMover=new ("ShowcaseCameraMover", 0) ShowcaseCameraMover(director->GetViewID(),mAnchor,IsRightSide());
    mMover->ResetState();

}

#pragma optimize("y", off)
#pragma inline_depth(0)
void CDActionShowcase::AquireCar()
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

}
#pragma inline_depth()
#pragma optimize("", on)



void CDActionShowcase::Update(float elapsed)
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

CDActionShowcase::~CDActionShowcase()
{
    if(mPlayer) Detach(mPlayer);
    if(mVehicle) Detach(mVehicle);
    delete mMover;
    delete mAnchor;
    delete mAttachments;
}

CameraAI::Action* CDActionShowcase::Construct(CameraAI::Director* director)
{
    const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
    for (IPlayer* const* playerIter=players.begin();
         playerIter!=players.end(); ++playerIter) {
        IPlayer* player=*playerIter;
        if(player->GetRenderPort()!=director->GetViewID()) continue;
        if(!player->GetSettings()) return 0;
        ISimable* simable=player->GetSimable();
        if(!simable || !simable->GetWorldID()) return 0;
        return new CDActionShowcase(director,player);
    }
    return 0;
}

CameraAI::Action::Prototype _CDActionShowcase(UCrc32("CDActionShowcase"),&CDActionShowcase::Construct);

static bool IsRightSide()
{
    int playerRanking=0,otherRanking=0;
    UMath::Vector3 playerDirection = {},playerPosition = {},otherPosition = {};
    GRaceStatus& race=GRaceStatus::Get();
    for(int index=0;index<race.GetRacerCount();++index) {
        GRacerInfo& racer=race.GetRacerInfo(index);
        ISimable* simable=racer.GetSimable();
        UMath::Matrix4 transform;
        UMath::Vector3 velocity;
        simable->GetTransform(transform);
        simable->GetLinearVelocity(velocity);
        const bool player=simable->IsPlayer();
        const float speedSquared=(velocity.x*velocity.x+velocity.z*velocity.z)+velocity.y*velocity.y;
        if(player) {
            playerRanking=racer.GetRanking();
            if(speedSquared>0.1f) PcNormalizeUMathVector3Threshold(velocity,playerDirection);
            else { const UMath::Vector3 value = {transform.v0.x,transform.v0.y,transform.v0.z}; playerDirection = value; }
            { const UMath::Vector3 value = {transform.v3.x,transform.v3.y,transform.v3.z}; playerPosition = value; }
        } else {
            otherRanking=racer.GetRanking();
            if(speedSquared>0.1f) {
                UMath::Vector3 direction;
                PcNormalizeUMathVector3Threshold(velocity,direction);
            }
            { const UMath::Vector3 value = {transform.v3.x,transform.v3.y,transform.v3.z}; otherPosition = value; }
        }
    }
    if(!playerRanking || !otherRanking) return false;
    UMath::Vector3 delta={otherPosition.x-playerPosition.x,0.0f,otherPosition.z-playerPosition.z};
    if(delta.z*delta.z+delta.x*delta.x>36.0f) return false;
    PcNormalizeUMathVector3Threshold(delta,delta);
    const UMath::Vector3 side={playerDirection.z-playerDirection.y*0.0f,
        playerDirection.x*0.0f-playerDirection.z*0.0f,playerDirection.y*0.0f-playerDirection.x};
    const float dot=(side.z*delta.z+side.x*delta.x)+side.y*delta.y;
    return playerRanking==1?dot>0.0f:playerRanking==2 && dot<0.0f;
}
