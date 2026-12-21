#pragma once
#include "../../Main/Event.h"
struct HSIMABLE__;
typedef HSIMABLE__* HSIMABLE;

// PC event identified by its installed GetEventName literal. Its original
// PS2 name/owner association is unproved; fields and placement are journaled.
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
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(EEnableAIPhysics)==20,"PC EEnableAIPhysics geometry");
#endif
