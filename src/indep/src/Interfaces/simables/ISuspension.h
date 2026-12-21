#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UCrc.h"
#include "../../../libs/support/utility/UMath.h"
struct InputControls;
class SimSurface;
class ISuspension : public UTL::COM::IUnknown {
  public:
    static void* _IHandle();
  protected:
    ISuspension(UTL::COM::Object* object);
    virtual ~ISuspension();
  private:
    ISuspension(const ISuspension&);
    ISuspension& operator=(const ISuspension&);
  public:

    virtual float GetWheelTraction(unsigned int index) const = 0;
    virtual unsigned int GetNumWheels() const = 0;
    virtual const UMath::Vector3 &GetWheelPos(unsigned int wheelIndex) const = 0;
    virtual const UMath::Vector3 &GetWheelLocalPos(unsigned int wheelIndex) const = 0;
    virtual UMath::Vector3 GetWheelCenterPos(unsigned int wheelIndex) const = 0;
    virtual float GetWheelLoad(unsigned int i) const = 0;
    virtual void ApplyVehicleEntryForces(bool enteringVehicle, const UMath::Vector3 &pos, bool calledfromEvent) = 0;
    virtual float GetWheelRoadHeight(unsigned int i) const = 0;
    virtual bool IsWheelOnGround(unsigned int i) const = 0;
    virtual float GetCompression(unsigned int i) const = 0;
    virtual float GuessCompression(unsigned int wheelIndex, float downforce) const = 0;
    virtual float GetWheelSlip(unsigned int idx) const = 0;
    virtual float GetToleratedSlip(unsigned int idx) const = 0;
    virtual float GetWheelSkid(unsigned int idx) const = 0;
    virtual float GetWheelSlipAngle(unsigned int idx) const = 0;
    virtual const UMath::Vector4 &GetWheelRoadNormal(unsigned int i) const = 0;
    virtual const class SimSurface &GetWheelRoadSurface(unsigned int i) const = 0;
    virtual const UMath::Vector3 &GetWheelVelocity(unsigned int i) const = 0;
    virtual int GetNumWheelsOnGround() const = 0;
    virtual float GetWheelAngularVelocity(int index) const = 0;
    virtual void SetWheelAngularVelocity(int wheel, float w) = 0;
    virtual float GetWheelSteer(unsigned int wheel) const = 0;
    virtual float CalculateUndersteerFactor() const = 0;
    virtual float CalculateOversteerFactor() const = 0;
    virtual float GetRideHeight(unsigned int wheelIndex) const = 0;
    virtual float GetWheelRadius(unsigned int index) const = 0;
    virtual float GetMaxSteering() const = 0;
    virtual void MatchSpeed(float speed) = 0;
    virtual float GetRenderMotion() const = 0;
};


inline void* ISuspension::_IHandle() { return reinterpret_cast<void*>(&ISuspension::_IHandle); }

// Native Chassis construction006B1A5E..006B1A75 and destruction0069D0DC.
inline ISuspension::ISuspension(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline ISuspension::~ISuspension() {}
