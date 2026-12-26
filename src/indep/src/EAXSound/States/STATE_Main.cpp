#include "../../Identifiers/Sound.hpp"
#include "STATE_Main.hpp"

CSTATE_Base::StateInfo CSTATE_Main::s_StateInfo = {static_cast<int>(AUDIO_STATE_KEY_MAIN), "CSTATE_Main", &CSTATE_Base::s_StateInfo, &CSTATE_Main::CreateState};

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
