class EAX_HeliState;
#pragma once
#include "STATE_Base.hpp"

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

    EAX_HeliState* m_pHeliState;
public:

    void Attach(void* pAttachment);
public:

    bool Detach();
public:

    void UpdateParams(float t);
};

inline CSTATE_Base::StateInfo* CSTATE_Helicopter::GetStaticStateInfo()
{
    return &s_StateInfo;
}
