#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class WRoadNav;
class IAIHelicopter : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
protected:
    IAIHelicopter(UTL::COM::Object*);
    virtual ~IAIHelicopter();
private:
    IAIHelicopter(const IAIHelicopter&);
    IAIHelicopter& operator=(const IAIHelicopter&);
public:
    virtual float GetDesiredHeightOverDest() const = 0;
    virtual void SetDesiredHeightOverDest(float height) = 0;
    virtual void SetLookAtPosition(UMath::Vector3 la) = 0;
    virtual UMath::Vector3 GetLookAtPosition() const = 0;
    virtual void SetDestinationVelocity(const UMath::Vector3& v) = 0;
    virtual void SteerToNav(WRoadNav* road_nav, float height, float speed, bool bStopAtDest) = 0;
    virtual bool StartPathToPoint(UMath::Vector3& point) = 0;
    virtual bool StrafeToDestIsSet() const = 0;
    virtual void SetStrafeToDest(bool strafe) = 0;
    virtual bool FilterHeliAltitude(UMath::Vector3& point) = 0;
    virtual void RestrictPointToRoadNet(UMath::Vector3& seekPosition) = 0;
    virtual void SetFuelFull() = 0;
    virtual float GetFuelTimeRemaining() = 0;
    virtual void SetShadowScale(float s) = 0;
    virtual float GetShadowScale() = 0;
    virtual void SetDustStormIntensity(float d) = 0;
    virtual float GetDustStormIntensity() = 0;
};

class ISimpleChopper : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetDesiredVelocity(const UMath::Vector3&)=0;
    virtual void GetDesiredVelocity(UMath::Vector3&)=0;
    virtual void MaxDeceleration(bool)=0;
    virtual void SetDesiredFacingVector(const UMath::Vector3&)=0;
    virtual void GetDesiredFacingVector(UMath::Vector3&)=0;
protected:
    ISimpleChopper(UTL::COM::Object*);
    virtual ~ISimpleChopper();
private:
    ISimpleChopper(const ISimpleChopper&);
    ISimpleChopper& operator=(const ISimpleChopper&);
};


inline void* ISimpleChopper::_IHandle() { return reinterpret_cast<void*>(&ISimpleChopper::_IHandle); }

// Native base construction006B420E..006B422B and automatic cleanup; no authored
// operation beyond the original IUnknown registration/lifetime contract.
inline ISimpleChopper::ISimpleChopper(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}
inline ISimpleChopper::~ISimpleChopper() {}


inline void* IAIHelicopter::_IHandle() { return reinterpret_cast<void*>(&IAIHelicopter::_IHandle); }


inline IAIHelicopter::IAIHelicopter(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IAIHelicopter::~IAIHelicopter() {}
