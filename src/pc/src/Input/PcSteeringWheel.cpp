#include "PcSteeringWheel.hpp"
#include "PcInputForceBackend.hpp"

// PC006278F0..00627968: Object interface storage is constructed before the
// ISteeringWheel registration; the first polymorphic base is the native primary.
PcSteeringWheel::PcSteeringWheel(int index)
    : UTL::COM::Object(0), ISteeringWheel(this), pcPort(index),
      initiallyDisabledState(false), initiallyEnabledState(true)
{}

// The original virtual contract takes float*. The PC override does not read or
// write it; its only observable effect is the backend availability call.
void PcSteeringWheel::ReadInput(float*)
{
    pcInputForceBackend->HasDevice(pcPort);
}

bool PcSteeringWheel::IsConnected()
{
    if (!pcInputForceBackend) return false;
    return pcInputForceBackend->HasDevice(pcPort) ? true : false;
}

// PC00628E30..00628E67. IsConnected remains a virtual call; the two backend
// reads use the receiver captured after that call, as in the original.
ISteeringWheel::SteeringType PcSteeringWheel::GetSteeringType()
{
    if (IsConnected())
    {
        const int port = pcPort;
        if (!pcInputForceBackend->controller.wheelForceDisabled[port] && !pcInputForceBackend->GetPortProperty(port, 2))
            return kWheelSpeedSensitive;
    }
    return kGamePad;
}

void PcSteeringWheel::ResetForceEffects()
{
    pcInputForceBackend->StopEffectGroupZero(pcPort);
    pcInputForceBackend->StopEffectGroupThree(pcPort);
    pcInputForceBackend->StopEffectTypeTwo(pcPort);
    pcInputForceBackend->ResumeDeferredEffects(pcPort);
    pcInputForceBackend->RestoreInterruptedEffects(pcPort);
    pcInputForceBackend->SetSpringForce(pcPort, 0, 7764, 7764);
}

#include "../../../indep/src/interfaces/simentities/IPlayer.h"
#include "../../../indep/src/interfaces/simactivities/IGameState.h"
#include "../../../indep/src/interfaces/simables/ISimable.h"
#include "../../../indep/src/interfaces/simables/IVehicle.h"
#include "../../../indep/src/interfaces/simables/ISuspension.h"
#include "../../../indep/src/frontend/Database/FEDatabase.hpp"
#include "../../../indep/src/Sim/Simulation.h"
#include "../../../indep/src/Sim/SimSurface.h"
#include "../../../indep/src/Gameplay/GRaceStatus.h"
#include "../../../indep/src/misc/Timer.hpp"
#include "../../../indep/bware/inc/bMath.hpp"
#include <cmath>

namespace
{
const float wheelSpeedMultiplier=0.0500000007450580596923828125f;
const float wheelSpringMultiplier=3529.41162109375f;
const float wheelSurfaceMultiplier=35.294116973876953125f;
float ReadWheelSpeedMagnitude(IVehicle* vehicle)
{
    const long double value=static_cast<long double>(vehicle->GetSpeed())*wheelSpeedMultiplier;
    return static_cast<float>(value<0 ? -value:value);
}
float ReadWheelSpringMagnitude(float speed) { return static_cast<float>(static_cast<long double>(speed)*wheelSpringMultiplier); }
float ReadWheelDamperMagnitude(float speed) { return static_cast<float>((1.0L-speed)*wheelSpringMultiplier); }
float ReadWheelSurfaceMagnitude(int intensity,float speed)
{ return static_cast<float>(static_cast<long double>(intensity)*speed*wheelSurfaceMultiplier); }
}

namespace
{
// Native920E38/920E40. Only the two-port wheel update owns their accesses.
float wheelImpulseTime[2];
float wheelPreviousForceFactor[2];
}

void PcSteeringWheel::UpdateForces(IPlayer* player)
{
    if(!pcInputForceBackend->HasDevice(pcPort) || !IsConnected()) return;
    PlayerSettings* settings=player->GetSettings();
    Sim::IStateManager* stateManager=0;
    if(IGameState* state=IGameState::Get()) stateManager=state->PcQueryInterface<Sim::IStateManager>();
    if(!settings->Rumble || !stateManager || stateManager->ShouldPauseInput())
    {
        ResetForceEffects();
        return;
    }
    ISimable* simable=player->GetSimable();
    if(!simable) { ResetForceEffects();return; }
    IVehicle* vehicle;
    simable->PcQueryInterface(&vehicle);
    if(!vehicle) { ResetForceEffects();return; }
    ISuspension* suspension=vehicle->PcQueryInterface<ISuspension>();
    if(!suspension) { ResetForceEffects();return; }

    const float speedMagnitude=ReadWheelSpeedMagnitude(vehicle);
    float forceFactor=PcScalarMinimum(1.0f,speedMagnitude);
    if(GRaceStatus::IsDragRace()) pcInputForceBackend->SetSpringForce(pcPort,0,7764,7764);
    else pcInputForceBackend->SetSpringForce(pcPort,0,
        static_cast<int>(static_cast<long long>(ReadWheelSpringMagnitude(speedMagnitude))),3529);

    float firstSkid=suspension->GetWheelSkid(0);
    const float totalSkid=static_cast<float>(suspension->GetWheelSkid(1))+firstSkid;
    if(std::fabs(forceFactor)>1.0f)
        forceFactor=PcClampScalarUpperFirst(static_cast<float>(totalSkid*100.0f),-255.0f,255.0f);
    else firstSkid=0.0f;

    IVehicle* firstVehicle=IVehicle::First(VEHICLE_ALL);
    if(firstVehicle && firstVehicle->IsSpooled())
    {
        if(!pcInputForceBackend->GetPortProperty(pcPort,2))
            pcInputForceBackend->SetDirectionalConstantForce(pcPort,
                static_cast<int>(static_cast<long long>(static_cast<float>(firstSkid)*17.6470584869384765625f)),270);
    }
    else if(GRaceStatus::IsDragRace()) pcInputForceBackend->StopEffectGroupZero(pcPort);
    else if(!pcInputForceBackend->GetPortProperty(pcPort,2))
        pcInputForceBackend->SetDirectionalConstantForce(pcPort,
            static_cast<int>(static_cast<long long>(static_cast<float>(firstSkid)*35.294116973876953125f)),270);

    pcInputForceBackend->SetDamperCoefficient(pcPort,
        static_cast<int>(static_cast<long long>(ReadWheelDamperMagnitude(speedMagnitude))));
    if(!suspension->IsWheelOnGround(0) && !suspension->IsWheelOnGround(1))
    {
        if(!pcInputForceBackend->IsEffectTypePlaying(pcPort,9)) pcInputForceBackend->SuspendForceEffects(pcPort);
    }
    else if(pcInputForceBackend->IsEffectTypePlaying(pcPort,9)) pcInputForceBackend->ResumeDeferredEffects(pcPort);

    const float difference=static_cast<float>(wheelPreviousForceFactor[pcPort])-forceFactor;
    const float storedDifference=static_cast<float>(difference);
    if(std::fabs(difference)>4.0f)
    {
        const float now=static_cast<float>(WorldTimer.GetPackedTime())*0.00025000001187436282634735107421875f;
        const float elapsed=now-wheelImpulseTime[pcPort];
        if(elapsed<0.0f) wheelImpulseTime[pcPort]=0.0f;
        else if(elapsed>=0.1500000059604644775390625f)
        {
            wheelImpulseTime[pcPort]=static_cast<float>(now);
            const float impulse=static_cast<float>((static_cast<float>(storedDifference)-4.0f)*0.066666670143604278564453125f);
            pcInputForceBackend->SetSquareWaveForce(pcPort,
                static_cast<int>(static_cast<long long>(static_cast<float>(PcScalarMinimum(1.0f,impulse))*9000.0f)));
        }
    }
    const SimSurface* left=suspension->IsWheelOnGround(0) ? &suspension->GetWheelRoadSurface(0):&SimSurface::kNull;
    const SimSurface* right=suspension->IsWheelOnGround(1) ? &suspension->GetWheelRoadSurface(1):&SimSurface::kNull;
    const SurfaceEffectType type=left->WheelSurfaceEffect();
    const Attrib::Gen::simsurface::_LayoutStruct* leftLayout=static_cast<const Attrib::Gen::simsurface::_LayoutStruct*>(left->GetLayoutPointer());
    const Attrib::Gen::simsurface::_LayoutStruct* rightLayout=static_cast<const Attrib::Gen::simsurface::_LayoutStruct*>(right->GetLayoutPointer());
    const int intensity=(leftLayout->WheelEffectIntensity+rightLayout->WheelEffectIntensity)/2;
    const int frequency=(leftLayout->WheelEffectFrequency+rightLayout->WheelEffectFrequency)/2;
    const int selectedType=type==kTriangle ? 2:type==kSquare ? 1:0;
    pcInputForceBackend->SetSurfaceForce(pcPort,selectedType,
        static_cast<int>(static_cast<long long>(ReadWheelSurfaceMagnitude(intensity,speedMagnitude))),frequency);
    wheelPreviousForceFactor[pcPort]=forceFactor;
}
