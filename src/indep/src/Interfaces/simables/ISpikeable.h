#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../Physics/PhysicsTypes.h"
class ISpikeable : public UTL::COM::IUnknown, public UTL::Collections::Listable<ISpikeable,20> {
public:
    static void* _IHandle();
    virtual eTireDamage GetTireDamage(unsigned int) const=0;
    virtual unsigned int GetNumBlowouts() const=0;
    virtual void Puncture(unsigned int)=0;
protected:
    ISpikeable(UTL::COM::Object*);
    virtual ~ISpikeable();
private:
    ISpikeable(const ISpikeable&);
    ISpikeable& operator=(const ISpikeable&);
};


inline void* ISpikeable::_IHandle() { return reinterpret_cast<void*>(&ISpikeable::_IHandle); }

inline ISpikeable::ISpikeable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle())
{
}

// Native006B8A53..006B8A78: Listable removal precedes IUnknown removal.
inline ISpikeable::~ISpikeable() {}
