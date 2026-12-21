#include "../Behaviors/DamageVehicle.h"
class DamageHeli : public DamageVehicle {
public:
    static Behavior* Construct(const BehaviorParams&);
    void OnTaskSimulate(float) ;
    void Reset() ;
protected:
    DamageHeli(const BehaviorParams&,const DamageParams&);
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

// Native0068CD60..0068CD75.
void DamageHeli::StartAutoDestruct()
{
    if(mAutoDestruct==0)mAutoDestruct=1;
}

// Native0068CD80 is the complete original empty method.
void DamageHeli::DoAutoDestruct() {}

void bBreak();

// Native006BAEA0..006BAF36; the actual constructor does not read dp.
Behavior* DamageHeli::Construct(const BehaviorParams& params)
{
    const Sim::Param* p = &params.fparams;
    const UCrc32 type = DamageParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    const DamageParams dp=*static_cast<const DamageParams*>(p->GetData());
    return new DamageHeli(params,dp);
}

// Original global01493A50; native CRT00888320..00888351.
Behavior::Prototype __DamageHeli(UCrc32("DamageHeli"),&DamageHeli::Construct);
