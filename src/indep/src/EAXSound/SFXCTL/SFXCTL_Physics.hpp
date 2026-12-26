#pragma once
struct EngRevDataPoint;
class MAIEngineRev;
enum NIS_ENGINE_REVING_STATE {
    NIS_DISABLED=0, NIS_OFF=1, NIS_PATTERN_ON=2, NIS_MERGE_WITH_PHYSICS=3
};
#include "../../Misc/Table.hpp"
#include "../../misc/Hermes.h"
#include "../EAXAIUtils.hpp"
enum Gear;
class SFXCTL_Shifting;
#include "../sfxctl/SFXCTL.hpp"

class SFXCTL_Physics : public SFXCTL
{
public:
    SFXCTL_Physics();
    virtual ~SFXCTL_Physics();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:

    virtual float GetPhysTRQ();
public:

public:

public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

public:

public:

public:

    void InitSFX();
public:

public:

public:

public:

public:

public:

public:

public:

public:

    void MsgRevEngine(const MAIEngineRev& message);
public:

    void MsgRevOff(const MAIEngineRev& message);
public:

public:

public:

public:

public:

    void UpdateNIS(float TotalTime, float deltaTime);
public:

    void UpdateMixerOutputs();
public:

    float GetPhysRPM();
    bool IsCarAccelerating();
    void UpdateParams(float t) ;
public:

    bool m_bBlownEngineStreamQueued;
    float PhysicsRPM;
    float RedLineRPM;
    float fMinPhysRPM;
    float fMaxPhysRPM;
    float fRedLinePhysRPM;
    float PhysicsTRQ;
    float fMaxPhysTRQ;
    float m_fThrottle;
    float m_OldThrottle;
    float m_OldDesiredSpeed;
    Average m_fDeltaDesiredSpeed;
    float m_tHoldDecel;
    bool IsAccelerating;
    float t_Last_Deccel;
    float t_Last_Accel;
    Gear m_CurGear;
    Gear m_LastGear;
    bMatrix4* mRPMCurve;
    Hermes::HHANDLER mMsgRevEngine;
    Hermes::HHANDLER mMsgRevOff;
    bool PattternPlay;
    int PatternNumber;
    int CarID;
    bool bPlayerEngEnable;
    int RevFramesRemaining;
    bool NISRevingEnabled;
    NIS_ENGINE_REVING_STATE eCurNisRevingState;
    float TimeIntoRev;
    int NumDataPoints;
    EngRevDataPoint* pRevData;
    float NISRPM;
    float NISTRQ;
};

class SFXCTL_AIPhysics : public SFXCTL_Physics
{
public:
    SFXCTL_AIPhysics();
    virtual ~SFXCTL_AIPhysics();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Destroy() ;
    void UpdateMixerOutputs()  {}
    void AttachController(SFXCTL* psfxctl);
    void SetupSFX(CSTATE_Base* state);
    void InitSFX();
    float GenDeltaRPM();
    void UpdateAccel(float t);
    void UpdateTorque(float t);
    void UpdateRPM(float t);
    Gear SuggestGear();
    void UpdateGear();
    void UpdateParams(float t);
protected:
    static TypeInfo s_TypeInfo;
public:

    SFXCTL_Shifting* m_pShiftCtl;
    SndAIStateManager AIStateManager;
    bool IsDrifting;
    bool IsCornering;
    float SteadyVelocityFactor;
    float TargetRPMOffset;
    unsigned short m_AngleDeltaRPM_LFO;
    float m_DeltaRPM_LFO_Offset;
    int UpShiftSameGearCount;
    int DownShiftSameGearCount;
    float Zero60Time;
    float m_fDeltaRPM;
};

class SFXCTL_TruckPhysics : public SFXCTL_AIPhysics
{
public:

    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

inline float SFXCTL_Physics::GetPhysTRQ()
{
    return PhysicsTRQ;
}

inline SndBase::TypeInfo* SFXCTL_Physics::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_TruckPhysics::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline float SFXCTL_Physics::GetPhysRPM()
{
    return PhysicsRPM;
}

inline bool SFXCTL_Physics::IsCarAccelerating()
{
    return IsAccelerating;
}
