#pragma once
#include "STATE_Base.hpp"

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

inline CSTATE_Main::CSTATE_Main()
{

}
