#pragma once
#include "SimObject.h"
#include "SimAttachable.h"
#include "../interfaces/simactivities/IActivity.h"
namespace Sim {
// Original bases and sole named field; PC constructor owns IActivity+2C,
// IAttachable+38, the garbage-node flag+40 and attachments+44.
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
    virtual bool IsAttached(const UTL::COM::IUnknown* object) const;
    virtual void OnAttached(IAttachable* other);
    virtual void OnDetached(IAttachable* other);
    virtual const IAttachable::List* GetAttachments() const;
private:
    Attachments* mAttachments;
};
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Activity) == 0x48, "Native Sim::Activity layout");
#endif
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


inline void Sim::Activity::OnAttached(IAttachable* other )
{

}


inline void Sim::Activity::OnDetached(IAttachable* other )
{

}
