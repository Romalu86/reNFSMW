#include "../SimActivity.h"


void Sim::Activity::DetachAll()
{
    if (mAttachments) {
        delete mAttachments;
        mAttachments = 0;
    }
}


Sim::Activity::Activity(unsigned int num_interfaces)
    : Object(num_interfaces+3),
      UTL::Collections::GarbageNode<Activity,40>(),
      IActivity(this),IAttachable(this),mAttachments(new Attachments(this))
{}


Sim::Activity::~Activity()
{ DetachAll(); }


void Sim::Activity::Release()
{ ReleaseGC(); }
