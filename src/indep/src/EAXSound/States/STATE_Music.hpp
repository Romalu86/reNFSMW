#pragma once
#include "STATE_Base.hpp"

// Complete native state storage for the original base and all derived fields.
// Modern compiler bytes and linked runtime behavior remain unverified.

class CSTATE_Music : public CSTATE_Base
{
public:
    CSTATE_Music();
    virtual ~CSTATE_Music();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
};


inline CSTATE_Base::StateInfo* CSTATE_Music::GetStaticStateInfo()
{
    return &s_StateInfo;
}

static_assert(sizeof(CSTATE_Music) == 0x44, "PC CSTATE_Music size");
static_assert(__alignof(CSTATE_Music) == 4, "PC CSTATE_Music alignment");


inline CSTATE_Music::CSTATE_Music()
{

}
