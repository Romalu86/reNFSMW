#include "../Behavior.h"
#include "../PhysicsObject.h"
#include "../../generated/attribsys/genericaccessor.h"

// Original globals013BAC10..013BAC7C; native initializers00887950..00887BC1.
Attrib::StringKey BEHAVIOR_MECHANIC_AI("BEHAVIOR_MECHANIC_AI");
Attrib::StringKey BEHAVIOR_MECHANIC_RIGIDBODY("BEHAVIOR_MECHANIC_RIGIDBODY");
#pragma bss_seg(push, ".bss$790")
Attrib::StringKey BEHAVIOR_MECHANIC_INPUT("BEHAVIOR_MECHANIC_INPUT");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$794")
Attrib::StringKey BEHAVIOR_MECHANIC_SUSPENSION("BEHAVIOR_MECHANIC_SUSPENSION");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$792")
Attrib::StringKey BEHAVIOR_MECHANIC_ENGINE("BEHAVIOR_MECHANIC_ENGINE");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$793")
Attrib::StringKey BEHAVIOR_MECHANIC_DAMAGE("BEHAVIOR_MECHANIC_DAMAGE");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$791")
Attrib::StringKey BEHAVIOR_MECHANIC_DRAW("BEHAVIOR_MECHANIC_DRAW");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$796")
Attrib::StringKey BEHAVIOR_MECHANIC_AUDIO("BEHAVIOR_MECHANIC_AUDIO");
#pragma bss_seg(pop)
Attrib::StringKey BEHAVIOR_MECHANIC_EFFECTS("BEHAVIOR_MECHANIC_EFFECTS");
#pragma bss_seg(push, ".bss$795")
Attrib::StringKey BEHAVIOR_MECHANIC_RESET("BEHAVIOR_MECHANIC_RESET");
#pragma bss_seg(pop)


void Behavior::Pause(bool pause)
{
    if (mPaused != pause)
    {
        mPaused = pause;
        if (pause) OnPause();
        else OnUnPause();
    }
}

// PC 006717F0. Full own constructor; inherited allocation ABI is still pending.
Behavior::Behavior(const BehaviorParams& params,unsigned int num_interfaces)
    : Sim::Object(num_interfaces+1),mPaused(false),mOwner(params.fowner),
      mIOwner(params.fowner),mMechanic(params.fMechanic),mSignature(params.fSig),
      mPriority(0),mProfile(0)
{
    const Attrib::Instance& attribs=static_cast<ISimable*>(params.fowner)->GetAttributes();
    const unsigned int behaviorOrderCount=attribs->Num_BEHAVIOR_ORDER();
    while(static_cast<unsigned int>(mPriority)<behaviorOrderCount) {
        if(attribs->BEHAVIOR_ORDER(static_cast<unsigned int>(mPriority)).GetHash32()==mMechanic.GetValue()) break;
        mPriority=static_cast<int>(static_cast<unsigned int>(mPriority)+1u);
    }
}
