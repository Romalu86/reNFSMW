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
    virtual void MatchSpeed(float speed)=0;
    virtual float GetNOSCapacity() const=0;
    virtual bool IsNOSEngaged() const=0;
    virtual float GetNOSFlowRate() const=0;
    virtual float GetNOSBoost() const=0;
    virtual bool HasNOS() const=0;
    virtual void ChargeNOS(float amount)=0;
    virtual float GetMaxHorsePower() const=0;
    virtual float GetMinHorsePower() const=0;
    virtual float GetHorsePower() const=0;
protected:
    IEngine(UTL::COM::Object* object);
    virtual ~IEngine();
private:
    IEngine(const IEngine& engine);
    IEngine& operator=(const IEngine& other);
};
class IRaceEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetPerfectLaunchRange(float& range)=0;
protected:
    IRaceEngine(UTL::COM::Object* object);
    virtual ~IRaceEngine();
private:
    IRaceEngine(const IRaceEngine& raceEngine);
    IRaceEngine& operator=(const IRaceEngine& other);
};
class IDragEngine : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual float GetOverRev() const=0;
    virtual float GetHeat() const=0;
protected:
    IDragEngine(UTL::COM::Object* object);
    virtual ~IDragEngine();
private:
    IDragEngine(const IDragEngine& dragEngine);
    IDragEngine& operator=(const IDragEngine& other);
};

inline void* IEngine::_IHandle() { return reinterpret_cast<void*>(&IEngine::_IHandle); }

inline void* IRaceEngine::_IHandle() { return reinterpret_cast<void*>(&IRaceEngine::_IHandle); }

inline void* IDragEngine::_IHandle() { return reinterpret_cast<void*>(&IDragEngine::_IHandle); }

inline IEngine::IEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IEngine::~IEngine() {}
inline IRaceEngine::IRaceEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IRaceEngine::~IRaceEngine() {}
inline IDragEngine::IDragEngine(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IDragEngine::~IDragEngine() {}
