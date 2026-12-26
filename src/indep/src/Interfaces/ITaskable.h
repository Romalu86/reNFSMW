#pragma once
#include "../../libs/support/utility/UCOM.h"
struct HSIMTASK__; typedef HSIMTASK__* HSIMTASK;
namespace Sim {
enum TaskMode { TASK_FRAME_FIXED = 0, TASK_FRAME_VARIABLE = 1 };
class ITaskable : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual bool OnTask(HSIMTASK task, float dT) = 0;
protected:
    ITaskable(UTL::COM::Object* object);
    virtual ~ITaskable();
private:
    ITaskable(const ITaskable& taskable);
    ITaskable& operator=(const ITaskable& other);
};
}

inline void* Sim::ITaskable::_IHandle() { return reinterpret_cast<void*>(&Sim::ITaskable::_IHandle); }

inline Sim::ITaskable::ITaskable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline Sim::ITaskable::~ITaskable() {}
