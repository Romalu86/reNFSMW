#pragma once
#include "STATE_Base.hpp"

// Complete native state storage for the original base and all derived fields.
// Modern compiler bytes and linked runtime behavior remain unverified.

class CSTATE_Main : public CSTATE_Base
{
public:
    CSTATE_Main();
    virtual ~CSTATE_Main();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
};


inline CSTATE_Base::StateInfo* CSTATE_Main::GetStaticStateInfo()
{
    return &s_StateInfo;
}

static_assert(sizeof(CSTATE_Main) == 0x44, "PC CSTATE_Main size");
static_assert(__alignof(CSTATE_Main) == 4, "PC CSTATE_Main alignment");


inline CSTATE_Main::CSTATE_Main()
{

}
