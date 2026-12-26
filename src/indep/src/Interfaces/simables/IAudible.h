#pragma once
#include "../../../libs/support/utility/UCOM.h"
class IAudible : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool IsAudible() const=0;
protected:
    IAudible(UTL::COM::Object* object);
    virtual ~IAudible() {}
private:
    IAudible(const IAudible& audible);
    IAudible& operator=(const IAudible& other);
};

inline void* IAudible::_IHandle() { return reinterpret_cast<void*>(&IAudible::_IHandle); }

inline IAudible::IAudible(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle())
{

}
