#pragma once
#include "../SoundCollision.hpp"
#include "STATE_Base.hpp"

class CSTATE_Collision : public CSTATE_Base
{
public:
    CSTATE_Collision();
    virtual ~CSTATE_Collision();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:

    Sound::CollisionEvent* m_pCollisionEvent;
public:

    void Attach(void* pAttachment);
public:

    bool Detach();
};

inline CSTATE_Base::StateInfo* CSTATE_Collision::GetStaticStateInfo()
{
    return &s_StateInfo;
}

inline CSTATE_Collision::CSTATE_Collision()
{
    m_pCollisionEvent=0;
}
