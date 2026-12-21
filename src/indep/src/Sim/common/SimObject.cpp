#include "../SimObject.h"
#include "../Simulation.h"


void Sim::Object::ModifyTask(HSIMTASK htask, float rate)
{
    Sim::ModifyTask(htask, rate);
}


HSIMTASK Sim::Object::AddTask(const UCrc32& schedule, float rate, float start_offset, TaskMode mode)
{
    HSIMTASK task = Sim::AddTask(schedule, rate, this, start_offset, mode);
    if (task)
        ++mTaskCount;
    return task;
}


void Sim::Object::RemoveTask(HSIMTASK htask)
{
    if (htask)
    {
        --mTaskCount;
        Sim::RemoveTask(htask, this);
    }
}


Sim::ConnStatus Sim::Object::CheckService(HSIMSERVICE hservice) const
{
    if (hservice && !reinterpret_cast<Connection*>(hservice)->mClosed)
        return reinterpret_cast<Connection*>(hservice)->OnStatusCheck();
    return CONNSTATUS_INVALID;
}


void Sim::Object::CloseService(HSIMSERVICE hservice)
{
    if (hservice)
    {
        --mServiceCount;
        Connection* service=reinterpret_cast<Connection*>(hservice);
        if (service->mClosed!=true) {
            service->mClosed=true;
            service->OnClose();
        }
    }
}


Sim::Object::Object(unsigned int num_interfaces)
    : UTL::COM::Object(num_interfaces + 2),
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
      ObjectInterfaces(this),
#else
      IServiceable(this), ITaskable(this),
#endif
      mTaskCount(0), mServiceCount(0)
{
}


#pragma inline_depth(0)
#pragma inline_depth(1)
Sim::Object::~Object() {}
#pragma inline_depth()
#pragma inline_depth()


HSIMSERVICE Sim::Object::OpenService(UCrc32 server, Packet* pkt)
{
    HSIMSERVICE hservice=Sim::OpenService(server,this,pkt);
    if(hservice) ++mServiceCount;
    return hservice;
}
