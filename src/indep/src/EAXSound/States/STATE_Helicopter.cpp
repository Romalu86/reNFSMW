#include "../SndBase.hpp"
#include "../EAXSound.hpp"
#include "../SimStates/EAX_HeliState.hpp"
#include "STATE_Helicopter.hpp"

// PC StateInfo 0x8efa04; all four original fields traced.
CSTATE_Base::StateInfo CSTATE_Helicopter::s_StateInfo = {static_cast<int>(0xb0000u), "CSTATE_Helicopter", &CSTATE_Base::s_StateInfo, &CSTATE_Helicopter::CreateState};


CSTATE_Base::StateInfo* CSTATE_Helicopter::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* CSTATE_Helicopter::GetStateName() const
{
    return s_StateInfo.stateName;
}


CSTATE_Helicopter::~CSTATE_Helicopter()
{

}


void CSTATE_Helicopter::Attach(void* pAttachment)
{
    m_pHeliState = static_cast<EAX_HeliState*>(pAttachment);
    CSTATE_Base::Attach(pAttachment);
}


bool CSTATE_Helicopter::Detach()
{
    if (!CSTATE_Base::Detach()) return false;
    m_pHeliState = 0;
    return true;
}


void CSTATE_Helicopter::UpdateParams(float t)
{
    if (!g_EAXIsPaused()) {
        const long double nextTime = static_cast<float>(t_CurTime) + t;
        t_DeltaTime = t;
        t_CurTime = static_cast<float>(nextTime);
    } else {
        t_DeltaTime = 0.0f;
    }
    if (!bIsAttached || !static_cast<EAX_HeliState*>(m_pAttachment)->IsSimUpdating()) return;
    for (SndBase* control = m_pHeadSFXCTL; control; control = control->m_pNextSFX) {
        control->UpdateParams(t);
        control->UpdateMixerOutputs();
    }
    for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX) {
        object->UpdateParams(t);
        object->UpdateMixerOutputs();
    }
}


CSTATE_Helicopter::CSTATE_Helicopter()
{
    m_pHeliState = 0;
}


CSTATE_Base* CSTATE_Helicopter::CreateState(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_StateInfo.stateName, false) CSTATE_Helicopter;
    return new (s_StateInfo.stateName, true) CSTATE_Helicopter;
}
