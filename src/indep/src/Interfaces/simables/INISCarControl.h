#pragma once
#include "../../../libs/support/utility/UCOM.h"
class INISCarEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNeutralRev(bool b,float throttle,float speed)=0;
    virtual void RestoreState()=0;
    virtual void SetNitro(bool nitro)=0;
protected:
    INISCarEngine(UTL::COM::Object* object);
    virtual ~INISCarEngine();
private:
    INISCarEngine(const INISCarEngine& inisCarEngine);
    INISCarEngine& operator=(const INISCarEngine& other);
};

#include "../../../libs/support/utility/UMath.h"
class INISCarControl : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetBurnout() const=0; virtual void SetBurnout(float burnout)=0;
    virtual void SetBrakeLock(bool front,bool rear)=0; virtual void SetConstraintAngle(float constraintAngle)=0;
    virtual void SetSteering(float angle,float weight)=0;
    virtual bool SetNISPosition(const UMath::Matrix4& position,bool initial,float dT)=0;
    virtual void RestoreState()=0; virtual void SetAnimPitch(float dip,float timeValue)=0;
    virtual void SetAnimRoll(float dip,float timeValue)=0; virtual void SetAnimShake(float dip,float cycleRate,float cycleRamp,float timeValue)=0;
    virtual float GetAnimPitch() const=0; virtual float GetAnimRoll() const=0; virtual float GetAnimShake() const=0;
protected:
    INISCarControl(UTL::COM::Object* object); virtual ~INISCarControl();
private:
    INISCarControl(const INISCarControl& inisCarControl); INISCarControl& operator=(const INISCarControl& other);
};

inline void* INISCarControl::_IHandle() { return reinterpret_cast<void*>(&INISCarControl::_IHandle); }

inline INISCarControl::INISCarControl(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline INISCarControl::~INISCarControl() {}

inline void* INISCarEngine::_IHandle() { return reinterpret_cast<void*>(&INISCarEngine::_IHandle); }

inline INISCarEngine::INISCarEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline INISCarEngine::~INISCarEngine() {}
