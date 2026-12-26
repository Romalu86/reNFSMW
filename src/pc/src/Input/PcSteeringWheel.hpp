#pragma once
#include "../../../indep/src/input/ISteeringWheel.h"

class PcSteeringWheel : public UTL::COM::Object, public ISteeringWheel
{
public:
    explicit PcSteeringWheel(int index);

    virtual ~PcSteeringWheel() {}
    virtual void UpdateForces(IPlayer* player);
    virtual void ReadInput(float* output);
    virtual bool IsConnected();
    virtual SteeringType GetSteeringType();
    void ResetForceEffects();
private:
    int pcPort;
    bool initiallyDisabledState;
    bool initiallyEnabledState;
};
