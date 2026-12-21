#include "STATE_Music.hpp"

// PC StateInfo 0x8ef9f4; all four original fields traced.
CSTATE_Base::StateInfo CSTATE_Music::s_StateInfo = {static_cast<int>(0x1010000u), "CSTATE_Music", &CSTATE_Base::s_StateInfo, &CSTATE_Music::CreateState};


CSTATE_Base::StateInfo* CSTATE_Music::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* CSTATE_Music::GetStateName() const
{
    return s_StateInfo.stateName;
}


CSTATE_Music::~CSTATE_Music()
{

}



CSTATE_Base* CSTATE_Music::CreateState(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_StateInfo.stateName, false) CSTATE_Music;
    return new (s_StateInfo.stateName, true) CSTATE_Music;
}
