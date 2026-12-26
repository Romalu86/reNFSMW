#pragma once
#include "../../../libs/support/utility/UCOM.h"
class IVehicle;

class IArticulatedVehicle : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual IVehicle* GetTrailer() const = 0;
    virtual void SetHitch(bool hitch) = 0;
    virtual bool Pose() = 0;
    virtual bool IsHitched() const = 0;
protected:
    explicit IArticulatedVehicle(UTL::COM::Object* object);
    virtual ~IArticulatedVehicle();
private:
    IArticulatedVehicle(const IArticulatedVehicle& articulatedVehicle);
    IArticulatedVehicle& operator=(const IArticulatedVehicle& other);
};

inline void* IArticulatedVehicle::_IHandle() { return reinterpret_cast<void*>(&IArticulatedVehicle::_IHandle); }

inline IArticulatedVehicle::IArticulatedVehicle(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IArticulatedVehicle::~IArticulatedVehicle() {}
