#pragma once
#include "../../libs/support/utility/UCOM.h"

// Original opaque service handle; SimTypes.h declaration placement remains pending.
struct HSIMSERVICE__;
typedef HSIMSERVICE__* HSIMSERVICE;

namespace Sim {
class Packet;
class IServiceable : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual bool OnService(HSIMSERVICE service, Packet* packet) = 0;
protected:
    explicit IServiceable(UTL::COM::Object* object);
    virtual ~IServiceable() {}
private:
    IServiceable(const IServiceable&);
    IServiceable& operator=(const IServiceable&);
};
}


inline void* Sim::IServiceable::_IHandle() { return reinterpret_cast<void*>(&Sim::IServiceable::_IHandle); }


inline Sim::IServiceable::IServiceable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}
