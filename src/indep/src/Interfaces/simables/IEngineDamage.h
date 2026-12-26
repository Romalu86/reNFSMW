#pragma once
#include "../../../libs/support/utility/UCOM.h"
class IEngineDamage : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool IsBlown() const=0;
    virtual bool Blow()=0;
    virtual void Sabotage(float timeValue)=0;
    virtual bool IsSabotaged() const=0;
    virtual void Repair()=0;
protected:
    IEngineDamage(UTL::COM::Object* object);
    virtual ~IEngineDamage();
private:
    IEngineDamage(const IEngineDamage& engineDamage);
    IEngineDamage& operator=(const IEngineDamage& other);
};

inline void* IEngineDamage::_IHandle() { return reinterpret_cast<void*>(&IEngineDamage::_IHandle); }

inline IEngineDamage::IEngineDamage(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IEngineDamage::~IEngineDamage() {}
