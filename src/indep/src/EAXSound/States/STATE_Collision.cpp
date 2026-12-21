#include "../SoundCollision.hpp"
#include "STATE_Collision.hpp"

// PC StateInfo 0x8ef9c4; all four original fields traced.
CSTATE_Base::StateInfo CSTATE_Collision::s_StateInfo = {static_cast<int>(0x70000u), "CSTATE_Collision", &CSTATE_Base::s_StateInfo, &CSTATE_Collision::CreateState};


CSTATE_Base::StateInfo* CSTATE_Collision::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* CSTATE_Collision::GetStateName() const
{
    return s_StateInfo.stateName;
}



CSTATE_Collision::~CSTATE_Collision()
{
    if (m_pCollisionEvent) {
        m_pCollisionEvent->SetOwner(0);
        m_pCollisionEvent->Release();
        m_pCollisionEvent=0;
    }
}


void CSTATE_Collision::Attach(void* attachment)
{
    m_pCollisionEvent=static_cast<Sound::CollisionEvent*>(attachment);
    CSTATE_Base::Attach(attachment);
}


bool CSTATE_Collision::Detach()
{
    CSTATE_Base::Detach();
    if (m_pCollisionEvent) {
        m_pCollisionEvent->SetOwner(0);
        m_pCollisionEvent->Release();
        m_pCollisionEvent=0;
    }
    return true;
}


CSTATE_Base* CSTATE_Collision::CreateState(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_StateInfo.stateName, false) CSTATE_Collision;
    return new (s_StateInfo.stateName, true) CSTATE_Collision;
}
