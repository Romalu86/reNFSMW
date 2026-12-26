#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UCrc.h"
#include "../../../libs/support/utility/UMath.h"
struct InputControls;
class SimSurface;
#include "../../Physics/PhysicsTypes.h"
class ITransmission : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
  protected:
    ITransmission(UTL::COM::Object* object);
    virtual ~ITransmission();
  private:
    ITransmission(const ITransmission& transmission);
    ITransmission& operator=(const ITransmission& other);
  public:

    virtual GearID GetGear() const = 0;
    virtual GearID GetTopGear() const = 0;
    virtual bool Shift(GearID to_gear) = 0;
    virtual bool IsGearChanging() const = 0;
    virtual bool IsReversing() const = 0;
    virtual float GetSpeedometer() const = 0;
    virtual float GetMaxSpeedometer() const = 0;
    virtual float GetDriveTorque() const = 0;

    virtual float GetShiftPoint(GearID from_gear, GearID to_gear) const = 0;
    virtual ShiftStatus GetShiftStatus() const = 0;
    virtual ShiftPotential GetShiftPotential() const = 0;
};
class ITiptronic : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool SportShift(GearID gear)=0;
protected:
    ITiptronic(UTL::COM::Object* object);
    virtual ~ITiptronic();
private:
    ITiptronic(const ITiptronic& tiptronic);
    ITiptronic& operator=(const ITiptronic& other);
};
class IDragTransmission : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetShiftBoost() const=0;
protected:
    IDragTransmission(UTL::COM::Object* object);
    virtual ~IDragTransmission();
private:
    IDragTransmission(const IDragTransmission& dragTransmission);
    IDragTransmission& operator=(const IDragTransmission& other);
};

inline void* ITiptronic::_IHandle() { return reinterpret_cast<void*>(&ITiptronic::_IHandle); }

inline void* IDragTransmission::_IHandle() { return reinterpret_cast<void*>(&IDragTransmission::_IHandle); }

inline void* ITransmission::_IHandle() { return reinterpret_cast<void*>(&ITransmission::_IHandle); }

inline ITransmission::ITransmission(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline ITransmission::~ITransmission() {}

inline ITiptronic::ITiptronic(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline ITiptronic::~ITiptronic() {}
inline IDragTransmission::IDragTransmission(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IDragTransmission::~IDragTransmission() {}
