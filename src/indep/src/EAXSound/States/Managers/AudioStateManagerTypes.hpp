#pragma once
#include "STATEMGR_Base.hpp"
#include "STATEMGR_CarState.hpp"
#include "STATEMGR_Enviro.hpp"
#include "../../../../libs/support/utility/UStandard.h"

// Original class declarations shared by their existing implementations and the
// actual sound-driver factory. This descriptive header placement is provisional;
// declaration relocation and native ABI completion add no function credit.

class CSTATEMGR_Main : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Main();
    ~CSTATEMGR_Main() ;
    void EnterWorld(eSndGameMode mode) ;
};

class CSTATEMGR_Music : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Music();
    ~CSTATEMGR_Music() ;
    void EnterWorld(eSndGameMode mode) ;
};

class CSTATEMGR_Collision : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Collision();
    ~CSTATEMGR_Collision() ;
    void EnterWorld(eSndGameMode mode) ;
    void UpdateParams(float t) ;
    CSTATE_Base* GetFreeState(void* object) ;
};

class CSTATEMGR_Helicopter : public CSTATEMGR_Base
{
public:
    CSTATEMGR_Helicopter();
    ~CSTATEMGR_Helicopter() ;
    void EnterWorld(eSndGameMode mode) ;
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

static_assert(sizeof(CSTATEMGR_Main) == 28, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_Music) == 28, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_Collision) == 28, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_Helicopter) == 28, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_AICar) == 36, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_TrafficCar) == 36, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_Truck) == 36, "Native sound manager allocation");
static_assert(sizeof(CSTATEMGR_Enviro) == 40, "Native sound manager allocation");
