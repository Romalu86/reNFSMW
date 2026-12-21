#pragma once
#include "../../../libs/support/utility/UCOM.h"
class IVehicle;
// Original IArticulatedVehicle declaration, raw PS2 type10525 (literal record retained in evidence).
// All four native interface slots are corroborated through PVehicle/RBTractor.
class IArticulatedVehicle : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual IVehicle* GetTrailer() const = 0;
    virtual void SetHitch(bool) = 0;
    virtual bool Pose() = 0;
    virtual bool IsHitched() const = 0;
protected:
    explicit IArticulatedVehicle(UTL::COM::Object*);
    virtual ~IArticulatedVehicle();
private:
    IArticulatedVehicle(const IArticulatedVehicle&);
    IArticulatedVehicle& operator=(const IArticulatedVehicle&);
};


inline void* IArticulatedVehicle::_IHandle() { return reinterpret_cast<void*>(&IArticulatedVehicle::_IHandle); }


inline IArticulatedVehicle::IArticulatedVehicle(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IArticulatedVehicle::~IArticulatedVehicle() {}
