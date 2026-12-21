#pragma once
#include "../../../indep/src/input/ISteeringWheel.h"

// Provisional original PC class identity. Native bases occupy24 bytes, followed
// by the observed port and two byte flags; native allocation is32bytes.
class PcSteeringWheel : public UTL::COM::Object, public ISteeringWheel
{
public:
    explicit PcSteeringWheel(int index);
    // Only automatic original base cleanup occurs in native634310; credit0.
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
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(PcSteeringWheel)==0x20,"Native steering wheel allocation extent");
#endif
