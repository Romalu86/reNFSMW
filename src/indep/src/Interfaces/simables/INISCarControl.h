#pragma once
#include "../../../libs/support/utility/UCOM.h"
class INISCarEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetNeutralRev(bool,float,float)=0;
    virtual void RestoreState()=0;
    virtual void SetNitro(bool)=0;
protected:
    INISCarEngine(UTL::COM::Object*);
    virtual ~INISCarEngine();
private:
    INISCarEngine(const INISCarEngine&);
    INISCarEngine& operator=(const INISCarEngine&);
};

#include "../../../libs/support/utility/UMath.h"
class INISCarControl : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetBurnout() const=0; virtual void SetBurnout(float)=0;
    virtual void SetBrakeLock(bool,bool)=0; virtual void SetConstraintAngle(float)=0;
    virtual void SetSteering(float,float)=0;
    virtual bool SetNISPosition(const UMath::Matrix4&,bool,float)=0;
    virtual void RestoreState()=0; virtual void SetAnimPitch(float,float)=0;
    virtual void SetAnimRoll(float,float)=0; virtual void SetAnimShake(float,float,float,float)=0;
    virtual float GetAnimPitch() const=0; virtual float GetAnimRoll() const=0; virtual float GetAnimShake() const=0;
protected:
    INISCarControl(UTL::COM::Object*); virtual ~INISCarControl();
private:
    INISCarControl(const INISCarControl&); INISCarControl& operator=(const INISCarControl&);
};


inline void* INISCarControl::_IHandle() { return reinterpret_cast<void*>(&INISCarControl::_IHandle); }


inline INISCarControl::INISCarControl(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline INISCarControl::~INISCarControl() {}


inline void* INISCarEngine::_IHandle() { return reinterpret_cast<void*>(&INISCarEngine::_IHandle); }


inline INISCarEngine::INISCarEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline INISCarEngine::~INISCarEngine() {}
