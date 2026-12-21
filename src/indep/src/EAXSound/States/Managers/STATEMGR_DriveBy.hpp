#pragma once

#include "STATEMGR_Base.hpp"
class CSTATEMGR_DriveBy : public CSTATEMGR_Base
{
public:
    CSTATEMGR_DriveBy();
    ~CSTATEMGR_DriveBy() ;
    void EnterWorld(eSndGameMode mode) ;
    void UpdateParams(float t) ;
    CSTATE_Base* GetFreeState(void* object) ;
    void UpdateSmackables(float t);
    int WooshCheckFrameCntr;
    bool ShouldPerformWooshCheck();
    static int UpdateSmokeableWooshs;
};
