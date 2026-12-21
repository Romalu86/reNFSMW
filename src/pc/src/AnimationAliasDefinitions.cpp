// These original named definitions use their own /Oa compiler context.
// Other translation units keep their original options and inline contexts.
#include <new>
#include "../../indep/src/EAGL4Anim/FnCycle.h"

bool EAGL4Anim::FnCycle::EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData)
    {
        FnAnim* anim=mpAnim;
        const float current=GetInRangeTime(currentTime);
        const float previous=GetInRangeTime(previousTime);
        return anim->EvalEvent(previous,current,eventHandlers,extraData);
    }

bool EAGL4Anim::FnCycle::EvalPhase(float currentTime,PhaseValue& phase)
    {
        FnAnim* anim=mpAnim;
        const float current=GetInRangeTime(currentTime);
        return anim->EvalPhase(current,phase);
    }

bool EAGL4Anim::FnCycle::EvalSQT(float currentTime,float* sqt,const BoneMask* boneMask)
    {
        FnAnim* anim=mpAnim;
        const float current=GetInRangeTime(currentTime);
        return anim->EvalSQT(current,sqt,boneMask);
    }
