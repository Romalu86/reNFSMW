#pragma once
#include "../../libs/support/utility/UCOM.h"
class IPlayer;
class ISteeringWheel : public UTL::COM::IUnknown
{
public:
    enum SteeringType { kGamePad=0,kWheelSpeedSensitive=1,kWheelSpeedInsensitive=2 };
    static void* _IHandle();
    virtual void UpdateForces(IPlayer*)=0;
    virtual void ReadInput(float*)=0;
    virtual bool IsConnected()=0;
    virtual SteeringType GetSteeringType()=0;
protected:
    ISteeringWheel(UTL::COM::Object*);
    virtual ~ISteeringWheel();
private:
    ISteeringWheel(const ISteeringWheel&);
    ISteeringWheel& operator=(const ISteeringWheel&);
};


inline void* ISteeringWheel::_IHandle() { return reinterpret_cast<void*>(&ISteeringWheel::_IHandle); }


inline ISteeringWheel::ISteeringWheel(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ISteeringWheel::~ISteeringWheel() {}
