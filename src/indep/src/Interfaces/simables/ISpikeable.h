#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../Physics/PhysicsTypes.h"
class ISpikeable : public UTL::COM::IUnknown, public UTL::Collections::Listable<ISpikeable,20> {
public:
    static void* _IHandle();
    virtual eTireDamage GetTireDamage(unsigned int wheelId) const=0;
    virtual unsigned int GetNumBlowouts() const=0;
    virtual void Puncture(unsigned int wheelId)=0;
protected:
    ISpikeable(UTL::COM::Object* object);
    virtual ~ISpikeable();
private:
    ISpikeable(const ISpikeable& spikeable);
    ISpikeable& operator=(const ISpikeable& other);
};

inline void* ISpikeable::_IHandle() { return reinterpret_cast<void*>(&ISpikeable::_IHandle); }

inline ISpikeable::ISpikeable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle())
{
}

inline ISpikeable::~ISpikeable() {}
