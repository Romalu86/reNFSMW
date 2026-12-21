#pragma once
#include "../../../libs/support/utility/UCOM.h"
class IEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetRPM() const=0;
    virtual float GetRedline() const=0;
    virtual float GetMaxRPM() const=0;
    virtual float GetMinRPM() const=0;
    virtual float GetPeakTorqueRPM() const=0;
    virtual void MatchSpeed(float)=0;
    virtual float GetNOSCapacity() const=0;
    virtual bool IsNOSEngaged() const=0;
    virtual float GetNOSFlowRate() const=0;
    virtual float GetNOSBoost() const=0;
    virtual bool HasNOS() const=0;
    virtual void ChargeNOS(float)=0;
    virtual float GetMaxHorsePower() const=0;
    virtual float GetMinHorsePower() const=0;
    virtual float GetHorsePower() const=0;
protected:
    IEngine(UTL::COM::Object*);
    virtual ~IEngine();
private:
    IEngine(const IEngine&);
    IEngine& operator=(const IEngine&);
};
class IRaceEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetPerfectLaunchRange(float&)=0;
protected:
    IRaceEngine(UTL::COM::Object*);
    virtual ~IRaceEngine();
private:
    IRaceEngine(const IRaceEngine&);
    IRaceEngine& operator=(const IRaceEngine&);
};
class IDragEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetOverRev() const=0;
    virtual float GetHeat() const=0;
protected:
    IDragEngine(UTL::COM::Object*);
    virtual ~IDragEngine();
private:
    IDragEngine(const IDragEngine&);
    IDragEngine& operator=(const IDragEngine&);
};


inline void* IEngine::_IHandle() { return reinterpret_cast<void*>(&IEngine::_IHandle); }


inline void* IRaceEngine::_IHandle() { return reinterpret_cast<void*>(&IRaceEngine::_IHandle); }


inline void* IDragEngine::_IHandle() { return reinterpret_cast<void*>(&IDragEngine::_IHandle); }

// Complete native interface registration/automatic unregistration in the
// EngineRacer and EngineDragster constructors and destructors.
inline IEngine::IEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IEngine::~IEngine() {}
inline IRaceEngine::IRaceEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IRaceEngine::~IRaceEngine() {}
inline IDragEngine::IDragEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IDragEngine::~IDragEngine() {}
