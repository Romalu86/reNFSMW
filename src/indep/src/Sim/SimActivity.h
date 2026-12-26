#pragma once
#include "SimObject.h"
#include "SimAttachable.h"
#include "../interfaces/simactivities/IActivity.h"
namespace Sim {

class Activity : public Object,
    public UTL::Collections::GarbageNode<Activity, 40>,
    public IActivity, public IAttachable {
public:
    virtual ~Activity();
protected:
    Activity(unsigned int num_interfaces);
    void DetachAll();
    virtual void Release();
    virtual bool Attach(UTL::COM::IUnknown* object);
    virtual bool Detach(UTL::COM::IUnknown* object);
    virtual bool IsAttached(const UTL::COM::IUnknown* pOther) const;
    virtual void OnAttached(IAttachable* pOther);
    virtual void OnDetached(IAttachable* pOther);
    virtual const IAttachable::List* GetAttachments() const;
private:
    Attachments* mAttachments;
};

}

inline bool Sim::Activity::Attach(UTL::COM::IUnknown* object)
{
    return mAttachments ? mAttachments->Attach(object) : false;
}

inline bool Sim::Activity::Detach(UTL::COM::IUnknown* object)
{
    return mAttachments ? mAttachments->Detach(object) : false;
}

inline bool Sim::Activity::IsAttached(const UTL::COM::IUnknown* pOther) const
{
    return mAttachments ? mAttachments->IsAttached(pOther) : false;
}

inline const IAttachable::List* Sim::Activity::GetAttachments() const
{
    return mAttachments ? &mAttachments->GetList() : 0;
}

inline void Sim::Activity::OnAttached(IAttachable* pOther )
{

}

inline void Sim::Activity::OnDetached(IAttachable* pOther )
{

}
