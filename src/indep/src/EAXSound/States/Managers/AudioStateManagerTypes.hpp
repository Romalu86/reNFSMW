#pragma once
#include "STATEMGR_Base.hpp"
#include "STATEMGR_CarState.hpp"
#include "STATEMGR_Enviro.hpp"
#include "../../../../libs/support/utility/UStandard.h"

class CSTATEMGR_Main : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Main();
    ~CSTATEMGR_Main() ;
    void EnterWorld(eSndGameMode esgm) ;
};

class CSTATEMGR_Music : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Music();
    ~CSTATEMGR_Music() ;
    void EnterWorld(eSndGameMode esgm) ;
};

class CSTATEMGR_Collision : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Collision();
    ~CSTATEMGR_Collision() ;
    void EnterWorld(eSndGameMode esgm) ;
    void UpdateParams(float t) ;
    CSTATE_Base* GetFreeState(void* ObjectPtr) ;
};

class CSTATEMGR_Helicopter : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Helicopter();
    ~CSTATEMGR_Helicopter() ;
    void EnterWorld(eSndGameMode esgm) ;
};

class CSTATEMGR_AICar : public CSTATEMGR_CarState {
public:
    CSTATEMGR_AICar();
    ~CSTATEMGR_AICar() ;
    void UpdateParams(float t) ;
    void EnterWorld(eSndGameMode esgm) ;
    static void QueueSlots();
    static bool bUsingGinsu;
private:
    void DebugDisplayAIConnections();
};

class CSTATEMGR_TrafficCar : public CSTATEMGR_CarState {
public:
    CSTATEMGR_TrafficCar();
    ~CSTATEMGR_TrafficCar() ;
    void EnterWorld(eSndGameMode esgm) ;
    void UpdateParams(float t) ;
private:
    void DebugDisplayTrafficConnections();
};

class CSTATEMGR_Truck : public CSTATEMGR_CarState {
public:
    CSTATEMGR_Truck();
    ~CSTATEMGR_Truck() ;
    void EnterWorld(eSndGameMode esgm) ;
};

class CSTATEMGR_Enviro : public CSTATEMGR_Base {
public:
    CSTATEMGR_Enviro();
    ~CSTATEMGR_Enviro() ;
    void EnterWorld(eSndGameMode esgm) ;
    void UpdateParams(float t) ;
    void RegisterWorldObjects();
    void AddWorldObject(float x, float y, float z, WORLDOBJECT_TYPES type);
    UTL::Std::list<WorldObject*> m_WorldObjects;
};
