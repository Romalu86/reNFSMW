#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../Sim/SimTypes.h"
class ISimpleBody : public UTL::COM::IUnknown,public UTL::Collections::Listable<ISimpleBody,96> {
public:
    static void* _IHandle();
    virtual void ModifyFlags(unsigned int,unsigned int)=0;
    virtual bool CanCollideWithSRB() const=0;
    virtual bool CanCollideWithRB() const=0;
    virtual bool CanHitTrigger() const=0;
    virtual const SimCollisionMap* GetCollisionMap() const=0;
    virtual SimCollisionMap* GetCollisionMap()=0;
protected:
    ISimpleBody(UTL::COM::Object*);
    virtual ~ISimpleBody();
private:
    ISimpleBody(const ISimpleBody&);
    ISimpleBody& operator=(const ISimpleBody&);
};


inline void* ISimpleBody::_IHandle() { return reinterpret_cast<void*>(&ISimpleBody::_IHandle); }

// Native006B5700: IUnknown registration, then the actual Listable member.
// The destructor006B56D0 performs only the corresponding base cleanup.
inline ISimpleBody::ISimpleBody(UTL::COM::Object* owner)
    : UTL::COM::IUnknown(owner,_IHandle()) {}
inline ISimpleBody::~ISimpleBody() {}
