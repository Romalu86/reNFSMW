#pragma once
#include "../SoundCollision.hpp"
#include "STATE_Base.hpp"

// Complete native state storage for the original base and all derived fields.
// Modern compiler bytes and linked runtime behavior remain unverified.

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
    // Original field/method declaration; native state storage audited in R23.
    Sound::CollisionEvent* m_pCollisionEvent;
public:
    // Original field/method declaration; native state storage audited in R23.
    void Attach(void* attachment);
public:
    // Original field/method declaration; native state storage audited in R23.
    bool Detach();
};


inline CSTATE_Base::StateInfo* CSTATE_Collision::GetStaticStateInfo()
{
    return &s_StateInfo;
}

static_assert(sizeof(CSTATE_Collision) == 0x48, "PC CSTATE_Collision size");
static_assert(__alignof(CSTATE_Collision) == 4, "PC CSTATE_Collision alignment");


inline CSTATE_Collision::CSTATE_Collision()
{
    m_pCollisionEvent=0;
}
