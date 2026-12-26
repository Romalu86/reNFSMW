#include "../../Identifiers/Sound.hpp"
#include "../SoundCollision.hpp"
#include "STATE_Collision.hpp"

CSTATE_Base::StateInfo CSTATE_Collision::s_StateInfo = {static_cast<int>(AUDIO_STATE_KEY_COLLISION), "CSTATE_Collision", &CSTATE_Base::s_StateInfo, &CSTATE_Collision::CreateState};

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

void CSTATE_Collision::Attach(void* pAttachment)
{
    m_pCollisionEvent=static_cast<Sound::CollisionEvent*>(pAttachment);
    CSTATE_Base::Attach(pAttachment);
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
