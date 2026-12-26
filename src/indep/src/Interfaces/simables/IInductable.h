#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../physics/PhysicsInfo.hpp"
class IInductable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual Physics::Info::eInductionType InductionType() const=0;
    virtual float InductionSpool() const=0;
    virtual float GetInductionPSI() const=0;
    virtual float GetMaxInductionPSI() const=0;
protected:
    IInductable(UTL::COM::Object* object);
    virtual ~IInductable();
private:
    IInductable(const IInductable& inductable);
    IInductable& operator=(const IInductable& other);
};

inline void* IInductable::_IHandle() { return reinterpret_cast<void*>(&IInductable::_IHandle); }

inline IInductable::IInductable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IInductable::~IInductable() {}
