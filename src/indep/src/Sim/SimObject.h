#pragma once
#include "SimServer.h"
#include "../interfaces/ITaskable.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
struct RaceDrivingBindings;
namespace Sim {
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
// Keep the two interface bases adjacent while constructing the owning COM
// list before either interface registers itself.
struct ObjectInterfaces : IServiceable, ITaskable
{
    explicit ObjectInterfaces(UTL::COM::Object* owner) : IServiceable(owner), ITaskable(owner) {}
};
class Object : public UTL::COM::Object, public ObjectInterfaces
{
    // GCC elides the empty base. A member retains the counter's lifetime and address.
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
    // Original SimObject.h allocation operators; native factories and their
    // exception cleanup both use the same sized FastMem allocation.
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
    virtual bool OnTask(HSIMTASK task, float dT);
    HSIMTASK AddTask(const UCrc32& schedule, float rate, float start_offset, TaskMode mode);
    void ModifyTask(HSIMTASK task, float rate);
    void RemoveTask(HSIMTASK task);
    HSIMSERVICE OpenService(UCrc32 server, Packet* packet);
    void CloseService(HSIMSERVICE service);
    ConnStatus CheckService(HSIMSERVICE service) const;
private:
    unsigned int mTaskCount;
    unsigned int mServiceCount;
};
#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(Object) == 0x2C, "Native Sim::Object layout");
#endif
}

// PC 004028E0; explicit original method definition.
inline bool Sim::Object::OnTask(HSIMTASK task , float dT )
{
    return false;
}

// PC 00406600; explicit original method definition.
inline bool Sim::Object::OnService(HSIMSERVICE connection , Packet* packet )
{
    return false;
}
