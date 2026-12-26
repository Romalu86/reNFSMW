#pragma once
#include "../../Main/Event.h"
#include "../../Sim/SimTypes.h"

class ECollision : public Event
{
public:
    ECollision(Sim::Collision::Info pInfo);
    ~ECollision() ;
    const char* GetEventName() const ;
private:
    Sim::Collision::Info fInfo;
};
