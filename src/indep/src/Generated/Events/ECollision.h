#pragma once
#include "../../Main/Event.h"
#include "../../Sim/SimTypes.h"

// Shared declaration of the original generated class. This header path is
// reconstructed; the proven original implementation owner is ECollision.cpp.
class ECollision : public Event
{
public:
    ECollision(Sim::Collision::Info pInfo);
    ~ECollision() ;
    const char* GetEventName() const ;
private:
    Sim::Collision::Info fInfo;
};
