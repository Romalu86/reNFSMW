#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UCollections.h"
#include "../IAttachable.h"
struct HACTIVITY__;
typedef HACTIVITY__* HACTIVITY;
namespace Sim {
class Param;
class IActivity : public UTL::COM::IUnknown,
    public UTL::COM::Factory<Param, IActivity, UCrc32>,
    public UTL::Collections::Instanceable<HACTIVITY, IActivity, 40> {
public:
    static void* _IHandle();
    virtual void Release() = 0;
    virtual bool Attach(UTL::COM::IUnknown* object) = 0;
    virtual bool Detach(UTL::COM::IUnknown* object) = 0;
    virtual const IAttachable::List* GetAttachments() const = 0;
protected:
    IActivity(UTL::COM::Object* object);
    virtual ~IActivity();
private:
    IActivity(const IActivity& activity);
    IActivity& operator=(const IActivity& other);
};
}

inline void* Sim::IActivity::_IHandle() { return reinterpret_cast<void*>(&Sim::IActivity::_IHandle); }

inline Sim::IActivity::IActivity(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline Sim::IActivity::~IActivity() {}
