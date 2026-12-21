#include "../SimEntity.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../interfaces/simables/IRigidBody.h"

Sim::Entity::Entity()
    : Object(4), UTL::Collections::GarbageNode<Entity,8>(),
      IEntity(this), IAttachable(this), mSimable(0), mAttachments(new Attachments(this))
{
    IEntity::AddToList(ENTITY_ALL);
}


Sim::Entity::~Entity()
{
    DetachPhysics();
    delete mAttachments;
}


void Sim::Entity::AttachPhysics(ISimable* object)
{
    if (!object)
        DetachPhysics();
    else
        Attach(object);
}


void Sim::Entity::DetachPhysics()
{
    if (mSimable) {
        Detach(mSimable);
        mSimable = 0;
    }
}


const UMath::Vector3& Sim::Entity::GetPosition() const
{
    return mSimable ? mSimable->GetPosition() : UMath::Vector3::kZero;
}


bool Sim::Entity::SetPosition(const UMath::Vector3& position) const
{
    if (mSimable) {
        IRigidBody* rigidBody = mSimable->GetRigidBody();
        if (rigidBody) {
            rigidBody->SetPosition(position);
            return true;
        }
    }
    return false;
}


void Sim::Entity::Kill()
{
    ReleaseGC();
}

// PC 006E9CC0 | PS2 OnDetached__Q23Sim6EntityP11IAttachable
void Sim::Entity::OnDetached(IAttachable* pOther)
{
    if(UTL::COM::Comparator(pOther)(mSimable))mSimable=0;
}

// PC 006FC520 | PS2 Detach__Q23Sim6EntityPQ33UTL3COM8IUnknown
bool Sim::Entity::Detach(UTL::COM::IUnknown* object)
{
    if(UTL::COM::Comparator(object)(mSimable))mSimable=0;
    return mAttachments->Detach(object);
}

#include "../../interfaces/simables/ISimable.h"

bool Sim::Entity::Attach(UTL::COM::IUnknown* object)
{
    if(UTL::COM::Comparator(object)(mSimable)) return false;
    ISimable* simable=object->PcQueryInterface<ISimable>();
    if(simable)
    {
        if(mSimable)
        {
            Detach(mSimable);
            mSimable=0;
        }
        mSimable=simable;
    }
    return mAttachments->Attach(object);
}
