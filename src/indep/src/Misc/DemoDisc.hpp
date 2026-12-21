#pragma once
#include "Timer.hpp"

enum DemoDiscEndReason {
    DEMO_DISC_ENDREASON_NONE=-1,
    DEMO_DISC_ENDREASON_ATTRACT_INTERRUPTED=0,
    DEMO_DISC_ENDREASON_ATTRACT_COMPLETE=1,
    DEMO_DISC_ENDREASON_PLAYABLE_INACTIVITY_TIMEOUT=2,
    DEMO_DISC_ENDREASON_PLAYABLE_GAMEPLAY_TIMEOUT=3,
    DEMO_DISC_ENDREASON_PLAYABLE_COMPLETE=4,
    DEMO_DISC_ENDREASON_PLAYABLE_QUIT=5
};

// Original declaration/type. PC offsets through MasterVolumeScale+1E are
// independently witnessed. Unused trailing member ABI/lifecycle remain partial;
// no allocation, complete sizeof, or PS2 boolean packing is claimed.
class DemoDiscManager
{
public:
    DemoDiscManager();
    void Init(int argc,char** argv);
    void EndDemo();
    void AddExitJoyHandler();
    bool IsActive();
    bool IsStandAlone();
    bool CanExitDemo();
    void RegisterActivity();
    bool IsAttractMode();
    void SwitchOutOfAttractMode();
    bool HasAnyKeyBeenPressed();
    void SetAnyKeyPressed();
    void SetEndReason(DemoDiscEndReason end_reason);
    DemoDiscEndReason GetEndReason();
    bool HasPlayTimeExpired();
    bool HasInactivityTimeExpired();
    void StartPlayTimer();
    void SuspendPlayTimer();
    void ResumePlayTimer();
    bool IsPlayTimerSuspended();
    void InvalidateTimeouts();
    int GetNumDemoLoops();
    void IncrementNumDemoLoops();
    unsigned short GetMasterVolumeScale();
    int GetDemoCarType();
    int GetLanguage();
private:
    Timer StartPlayTime,LastActivityTime,SuspendedPlayTime;
    DemoDiscEndReason nDemoDiscEndReason;
    int NumDemoLoops;
    unsigned short Language,Aspect,PlayMode,InactiveTimeout,TotalTimeout,MasterVolumeScale;
    bool bCalledSCEADemoStart,bAnyKeyPressed;
};
extern DemoDiscManager TheDemoDiscManager;
