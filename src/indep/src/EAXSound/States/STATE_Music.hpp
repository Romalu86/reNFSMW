#pragma once
#include "STATE_Base.hpp"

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

inline CSTATE_Music::CSTATE_Music()
{

}
