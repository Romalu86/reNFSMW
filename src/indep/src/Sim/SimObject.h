#pragma once
#include "SimServer.h"
#include "../interfaces/ITaskable.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
struct RaceDrivingBindings;
namespace Sim {
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)

struct ObjectInterfaces : IServiceable, ITaskable
{
    explicit ObjectInterfaces(UTL::COM::Object* owner) : IServiceable(owner), ITaskable(owner) {}
};
class Object : public UTL::COM::Object, public ObjectInterfaces
{

    struct ObjectCounter : UTL::Collections::Countable<Object> {} mInstances;
public:
    static int Count() { return ObjectCounter::Count(); }
private:
#else
class Object : public UTL::COM::Object, public IServiceable, public ITaskable,
               public UTL::Collections::Countable<Object>
{
#endif
    friend struct ::RaceDrivingBindings;
public:

    static void* operator new(std::size_t size) noexcept
    {
        return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
    }
    static void operator delete(void* memory, std::size_t size) noexcept
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
    }
protected:
    Object(unsigned int num_interfaces);
    virtual ~Object();
    virtual bool OnService(HSIMSERVICE connection, Packet* packet);
    virtual bool OnTask(HSIMTASK htask, float dT);
    HSIMTASK AddTask(const UCrc32& schedule, float rate, float start_offset, TaskMode mode);
    void ModifyTask(HSIMTASK htask, float rate);
    void RemoveTask(HSIMTASK htask);
    HSIMSERVICE OpenService(UCrc32 server, Packet* packet);
    void CloseService(HSIMSERVICE hservice);
    ConnStatus CheckService(HSIMSERVICE hservice) const;
private:
    unsigned int mTaskCount;
    unsigned int mServiceCount;
};

}

inline bool Sim::Object::OnTask(HSIMTASK htask , float dT )
{
    return false;
}

inline bool Sim::Object::OnService(HSIMSERVICE connection , Packet* packet )
{
    return false;
}
