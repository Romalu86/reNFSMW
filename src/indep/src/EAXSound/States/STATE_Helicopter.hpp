class EAX_HeliState;
#pragma once
#include "STATE_Base.hpp"

// Complete native state storage for the original base and all derived fields.
// Modern compiler bytes and linked runtime behavior remain unverified.

class CSTATE_Helicopter : public CSTATE_Base
{
public:
    CSTATE_Helicopter();
    virtual ~CSTATE_Helicopter();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:
    // Original field/method declaration; native state storage audited in R23.
    EAX_HeliState* m_pHeliState;
public:
    // Original field/method declaration; native state storage audited in R23.
    void Attach(void* pAttachment);
public:
    // Original field/method declaration; native state storage audited in R23.
    bool Detach();
public:
    // Original field/method declaration; native state storage audited in R23.
    void UpdateParams(float t);
};


inline CSTATE_Base::StateInfo* CSTATE_Helicopter::GetStaticStateInfo()
{
    return &s_StateInfo;
}

static_assert(sizeof(CSTATE_Helicopter) == 0x48, "PC CSTATE_Helicopter size");
static_assert(__alignof(CSTATE_Helicopter) == 4, "PC CSTATE_Helicopter alignment");
