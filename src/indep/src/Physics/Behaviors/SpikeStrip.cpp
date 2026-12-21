#include "../Behavior.h"
#include "../../interfaces/simables/ISimpleBody.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ISpikeable.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simmodels/ITriggerableModel.h"
#include "../Bounds.h"
#include "../../physics/dynamics/collision.h"
// Original CPP-local class; native allocation is0x4C, with mBody at0x48.
class SpikeStrip : public Behavior {
public:
    SpikeStrip(const BehaviorParams&);
    void Reset() ;
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    static Behavior* Construct(const BehaviorParams&);
    void OnCollide(const Dynamics::Collision::Geometry&,IRigidBody*,float);
    void SetupBody();
    ISimpleBody* mBody;
};
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SpikeStrip)==0x4C,"Native SpikeStrip allocation");
#endif


void SpikeStrip::Reset() {}


void SpikeStrip::SetupBody() { mBody->ModifyFlags(0x20B,0x8001); }

void SpikeStrip::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mBody);
        ISimpleBody* const& body=mBody;
        if(mBody) body->ModifyFlags(0x20B,0x8001);
    }
}

SpikeStrip::SpikeStrip(const BehaviorParams& params) : Behavior(params,0)
{
    GetOwner()->PcQueryInterface(&mBody);
    if(mBody) SetupBody();
}

// Native006B0A50..006B0AAF. Behavior's actual allocator retains the null result.
Behavior* SpikeStrip::Construct(const BehaviorParams& params)
{
    return new SpikeStrip(params);
}

// Native006A4C80..006A4DB7, including the per-wheel swept box intersection.
void SpikeStrip::OnCollide(const Dynamics::Collision::Geometry& mygeometry,
    IRigidBody* irb,float dT)
{
    ISpikeable* spikeable=irb->PcQueryInterface<ISpikeable>();
    if(!spikeable) return;
    ISuspension* suspension=irb->PcQueryInterface<ISuspension>();
    if(!suspension) return;
    const unsigned int num_tires=suspension->GetNumWheels();
    for(unsigned int i=0;i<num_tires;++i)
    {
        if(!suspension->IsWheelOnGround(i) ||
           spikeable->GetTireDamage(i)!=TIRE_DAMAGE_NONE)
            continue;
        const UMath::Vector3& velocity=irb->GetLinearVelocity();
        const UMath::Vector3 dP={
            static_cast<float>((dT)*velocity.x),
            static_cast<float>((dT)*velocity.y),
            static_cast<float>((dT)*velocity.z)};
        UMath::Matrix4 matrix;
        irb->GetMatrix4(matrix);
        const UMath::Vector3 position=suspension->GetWheelCenterPos(i);
        const float radius=suspension->GetWheelRadius(i);
        const UMath::Vector3 dim={0.15f,radius,radius};
        Dynamics::Collision::Geometry tirebox(matrix,position,dim,
            Dynamics::Collision::Geometry::BOX,dP);
        if(Dynamics::Collision::Geometry::FindIntersection(&mygeometry,&tirebox,&tirebox))
            spikeable->Puncture(i);
    }
}

// Native006A4DC0..006A4F2E. A dormant strip reinstalls its trigger and kills
// the simulation owner; a colliding strip tests all160 native ordered bodies.
void SpikeStrip::OnTaskSimulate(float dT)
{
    if(!mBody) return;
    IModel* model=GetOwner()->GetModel();
    if(!model) return;
    const CollisionGeometry::Bounds* geometry=model->GetCollisionGeometry();
    if(!geometry || !mBody) return;
    const SimCollisionMap* cmap=mBody->GetCollisionMap();
    if(cmap && cmap->CollisionWithAny())
    {
        UMath::Matrix4 matrix;
        model->GetTransform(matrix);
        const UMath::Vector3 position={matrix.v3.x,matrix.v3.y,matrix.v3.z};
        matrix.v3=UMath::Vector4::kIdentity;
        UMath::Vector3 dim;
        geometry->GetHalfDimensions(dim);
        const Dynamics::Collision::Geometry mygeometry(matrix,position,dim,
            Dynamics::Collision::Geometry::BOX,UMath::Vector3::kZero);
        for(unsigned int i=0;i<160u;++i)
        {
            if(!cmap->CollisionWithOrderedBody(i)) continue;
            IRigidBody* irb=cmap->GetOrderedBody(i);
            if(irb) OnCollide(mygeometry,irb,dT);
        }
        return;
    }
    ITriggerableModel* trigger;
    if(model->PcQueryInterface(&trigger))
    {
        UMath::Matrix4 mat;
        GetOwner()->GetTransform(mat);
        trigger->PlaceTrigger(mat,true);
        GetOwner()->Kill();
    }
}

Behavior::Prototype __SpikeStrip(UCrc32("SpikeStrip"),&SpikeStrip::Construct);
