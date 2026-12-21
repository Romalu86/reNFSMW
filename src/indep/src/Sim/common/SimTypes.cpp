#include "../SimAttachable.h"

// PC 006F25E0 | PS2 IsAttached__CQ23Sim11AttachmentsPCQ33UTL3COM8IUnknown
// The original public Comparator preserves COM identity and both-null cases.
bool Sim::Attachments::IsAttached(const UTL::COM::IUnknown* object) const
{
    for(IAttachable::List::const_iterator iter=mList.begin();iter!=mList.end();++iter)
    {
        const IAttachable* ia=*iter;
        if(UTL::COM::Comparator(ia)(object))return true;
    }
    return false;
}

// PC 006FC110 | PS2 DetachAll__Q23Sim11Attachments
void Sim::Attachments::DetachAll()
{
    while(!mList.empty())
    {
        IAttachable::List::iterator iter=mList.begin();
        Detach(*iter);
    }
}

// PC 006FC560 | PS2 _$_Q23Sim11Attachments
// The original list member destructor performs its complete native cleanup.
Sim::Attachments::~Attachments()
{
    DetachAll();
}

#include <algorithm>

#pragma optimize("s", on)
bool Sim::Attachments::Attach(UTL::COM::IUnknown* object)
{
    if(UTL::COM::Comparator(mOwner)(object)) return false;
    IAttachable* attachable=object->PcQueryInterface<IAttachable>();
    if(!attachable) return false;
    IAttachable::List::iterator iter=mList.begin();
    while(iter!=mList.end() && *iter!=attachable) ++iter;
    if(iter!=mList.end()) return false;
    mList.push_back(attachable);
    if(!attachable->IsAttached(mOwner)&&!attachable->Attach(mOwner))
    {
        IAttachable::List::iterator found=std::find(mList.begin(),mList.end(),attachable);
        mList.erase(found);
        return false;
    }
    mOwner->OnAttached(attachable);
    return true;
}
#pragma optimize("", on)


bool Sim::Attachments::Detach(UTL::COM::IUnknown* object)
{
    IAttachable* attachable=object->PcQueryInterface<IAttachable>();
    if(!attachable) return false;
    IAttachable::List::iterator found=mList.begin();
    while(found!=mList.end() && *found!=attachable) ++found;
    if(found==mList.end()) return false;
    mList.erase(found);
    if(attachable->IsAttached(mOwner)&&!attachable->Detach(mOwner))
    {
        mList.push_back(attachable);
        return false;
    }
    mOwner->OnDetached(attachable);
    return true;
}
