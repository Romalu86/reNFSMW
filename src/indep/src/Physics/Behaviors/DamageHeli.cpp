#include "../../Identifiers/Attributes.hpp"
#include "../Behaviors/DamageVehicle.h"
class DamageHeli : public DamageVehicle {
public:
    static Behavior* Construct(const BehaviorParams& params);
    void OnTaskSimulate(float dT) ;
    void Reset() ;
protected:
    DamageHeli(const BehaviorParams& bp,const DamageParams& dp);
    ~DamageHeli() ;
    void DoAutoDestruct();
    void StartAutoDestruct();
private:
    int mAutoDestruct,mDestroying;
};

void DamageHeli::Reset()
{
    mAutoDestruct=0;
    mDestroying=0;
    mShockTimer=0.0f;
}

void DamageHeli::OnTaskSimulate(float dT)
{
    if(mShockTimer>0.0f && mSpecs->SHOCK_TIME()>0.0f) {
        float recover=dT/mSpecs->SHOCK_TIME();
        if(recover<mShockTimer) { mShockTimer-=recover; return; }
    }
    mShockTimer=0.0f;
}

DamageHeli::DamageHeli(const BehaviorParams& bp,const DamageParams& dp)
    : DamageVehicle(bp,dp),mAutoDestruct(0),mDestroying(0) {}

DamageHeli::~DamageHeli() {}

void DamageHeli::StartAutoDestruct()
{
    if(mAutoDestruct==0)mAutoDestruct=1;
}

void DamageHeli::DoAutoDestruct() {}

void bBreak();

Behavior* DamageHeli::Construct(const BehaviorParams& params)
{
    const Sim::Param* simulationParams = &params.fparams;
    const UCrc32 type = DamageParams::TypeName();
    if (simulationParams->GetName() != UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER))
        simulationParams = 0;
    else if (simulationParams->GetType() != type) {
        bBreak();
        simulationParams = 0;
    }
    const DamageParams dp=*static_cast<const DamageParams*>(simulationParams->GetData());
    return new DamageHeli(params,dp);
}

Behavior::Prototype __DamageHeli(UCrc32("DamageHeli"),&DamageHeli::Construct);
