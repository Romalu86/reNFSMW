#pragma once
#include "SimObject.h"
#include "SimAttachable.h"
#include "../interfaces/simentities/IEntity.h"
#include "../../libs/support/utility/FastMem.h"
namespace Sim {

class Entity : public Object, public UTL::Collections::GarbageNode<Entity,8>,
               public IEntity, public IAttachable {
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);
    Entity();
    virtual ~Entity();
    virtual void AttachPhysics(ISimable* object);
    virtual void DetachPhysics();
    virtual const UMath::Vector3& GetPosition() const;
    virtual bool SetPosition(const UMath::Vector3& position) const;
    virtual ISimable* GetSimable() const;
    virtual void Kill();
    virtual bool Attach(UTL::COM::IUnknown* object);
    virtual bool Detach(UTL::COM::IUnknown* object);
    virtual bool IsAttached(const UTL::COM::IUnknown* pOther) const;
    virtual void OnAttached(IAttachable* pOther);
    virtual void OnDetached(IAttachable* pOther);
    virtual const IAttachable::List* GetAttachments() const;
private:
    ISimable* mSimable;
    Attachments* mAttachments;
};

}

inline ISimable* Sim::Entity::GetSimable() const
{
    return mSimable;
}

inline bool Sim::Entity::IsAttached(const UTL::COM::IUnknown* pOther) const
{
    return mAttachments->IsAttached(pOther);
}

inline const IAttachable::List* Sim::Entity::GetAttachments() const
{
    return &mAttachments->GetList();
}

inline void Sim::Entity::OnAttached(IAttachable* pOther )
{

}

inline void Sim::Entity::operator delete(void* memory, std::size_t size)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}
