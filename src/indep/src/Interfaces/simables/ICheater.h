#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UCollections.h"
class ICheater : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
protected:
    ICheater(UTL::COM::Object*);
    virtual ~ICheater();
private:
    ICheater(const ICheater&);
    ICheater& operator=(const ICheater&);
public:


    virtual float GetCatchupCheat() const = 0;
};


inline void* ICheater::_IHandle() { return reinterpret_cast<void*>(&ICheater::_IHandle); }


inline ICheater::ICheater(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ICheater::~ICheater() {}
