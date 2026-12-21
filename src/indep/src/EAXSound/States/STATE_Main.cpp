#include "STATE_Main.hpp"

// PC StateInfo 0x8ef9d4; all four original fields traced.
CSTATE_Base::StateInfo CSTATE_Main::s_StateInfo = {static_cast<int>(0x0u), "CSTATE_Main", &CSTATE_Base::s_StateInfo, &CSTATE_Main::CreateState};


CSTATE_Base::StateInfo* CSTATE_Main::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* CSTATE_Main::GetStateName() const
{
    return s_StateInfo.stateName;
}


CSTATE_Main::~CSTATE_Main()
{

}



CSTATE_Base* CSTATE_Main::CreateState(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_StateInfo.stateName, false) CSTATE_Main;
    return new (s_StateInfo.stateName, true) CSTATE_Main;
}
