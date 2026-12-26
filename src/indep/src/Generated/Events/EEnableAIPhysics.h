#pragma once
#include "../../Main/Event.h"
struct HSIMABLE__;
typedef HSIMABLE__* HSIMABLE;

class EEnableAIPhysics : public Event
{
public:
    EEnableAIPhysics(HSIMABLE vehicle,float speed,int enabled);
    virtual ~EEnableAIPhysics();
    virtual const char* GetEventName() const;
private:
    HSIMABLE fPcVehicleHandle;
    float fPcSpeed;
    int fPcEnabled;
};
