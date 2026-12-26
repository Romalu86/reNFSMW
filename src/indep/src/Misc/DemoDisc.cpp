#include "DemoDisc.hpp"
#include "GameFlow.hpp"
#include "../Input/IOModule.h"

#pragma bss_seg(push, ".bss$Y96")
bool pcLoadingStateEnabled;
#pragma bss_seg(pop)
void PcFinishLoadingScreen();

Timer pcDemoInactivityTime(0);

bool DemoDiscManager::HasInactivityTimeExpired()
{
    if (InactiveTimeout) {
        const GameFlowState state=TheGameFlowManager.GetState();
        const bool is_interactive=state==GAMEFLOW_STATE_IN_FRONTEND ||
            state==GAMEFLOW_STATE_RACING || pcLoadingStateEnabled;
        if(!is_interactive)
        {
            pcDemoInactivityTime=RealTimer;
            return false;
        }
        Timer inputTime=IOModule::GetIOModule().GetLastTimeAnyInputRecieved();
        if(inputTime.IsSet() && inputTime.GetPackedTime()>pcDemoInactivityTime.GetPackedTime())
            pcDemoInactivityTime=inputTime;
        if(!pcDemoInactivityTime.IsSet()) return false;
        const unsigned int packedDelta=static_cast<unsigned int>(RealTimer.GetPackedTime())-
            static_cast<unsigned int>(pcDemoInactivityTime.GetPackedTime());
        const long double elapsed=static_cast<float>(static_cast<int>(packedDelta))*0.00025f;
        if(!(elapsed>static_cast<float>(InactiveTimeout))) return false;
        if(pcLoadingStateEnabled)
        {
            PcFinishLoadingScreen();
            return false;
        }
        return true;
    }
    return false;
}

void DemoDiscManager::SuspendPlayTimer()
{
    SuspendedPlayTime=RealTimer;
}

void DemoDiscManager::ResumePlayTimer()
{
    if(SuspendedPlayTime.IsSet())
    {
        const unsigned int resumed=static_cast<unsigned int>(StartPlayTime.GetPackedTime())+
            static_cast<unsigned int>(RealTimer.GetPackedTime())-
            static_cast<unsigned int>(SuspendedPlayTime.GetPackedTime());
        StartPlayTime=Timer(static_cast<int>(resumed));
        SuspendedPlayTime.ResetLow();
    }
}

void DemoDiscManager::StartPlayTimer()
{
    StartPlayTime=RealTimer;
    SuspendedPlayTime.ResetLow();
}
