#pragma once
#include "../../../libs/support/utility/UCOM.h"
class IEngineDamage : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool IsBlown() const=0;
    virtual bool Blow()=0;
    virtual void Sabotage(float)=0;
    virtual bool IsSabotaged() const=0;
    virtual void Repair()=0;
protected:
    IEngineDamage(UTL::COM::Object*);
    virtual ~IEngineDamage();
private:
    IEngineDamage(const IEngineDamage&);
    IEngineDamage& operator=(const IEngineDamage&);
};


inline void* IEngineDamage::_IHandle() { return reinterpret_cast<void*>(&IEngineDamage::_IHandle); }

inline IEngineDamage::IEngineDamage(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IEngineDamage::~IEngineDamage() {}
