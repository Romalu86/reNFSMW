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

// Native constructor/factory geometry is complete for Physics, AIPhysics and
// TruckPhysics; the original scalar member order follows the PC consumers.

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
    // Original named declaration subset; complete derived ABI remains open.
    virtual float GetPhysTRQ();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MsgRevEngine(const MAIEngineRev& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MsgRevOff(const MAIEngineRev& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateNIS(float time, float delta_time);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
    float GetPhysRPM();
    bool IsCarAccelerating();
    void UpdateParams(float t) ;
public:
    // R25 complete native field order; all names occur in the original type.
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
    void AttachController(SFXCTL* control);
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
    // Original named members in the complete native PC construction/access
    // order. PC bool width and order differ from the PS2 type record.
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

// R24 native effect and original own header definition scope.
inline bool SFXCTL_Physics::IsCarAccelerating()
{
    return IsAccelerating;
}

// Exact native SFXCTL_Physics geometry; natural alignment, no artificial padding.
static_assert(sizeof(SFXCTL_Physics) == 0xd0, "PC SFXCTL_Physics size");
static_assert(__alignof(SFXCTL_Physics) == 4, "PC SFXCTL_Physics alignment");
static_assert(offsetof(SFXCTL_Physics, PhysicsRPM) == 0x2c, "PC physics RPM");
static_assert(offsetof(SFXCTL_Physics, m_fDeltaDesiredSpeed) == 0x54, "PC desired-speed average");
static_assert(offsetof(SFXCTL_Physics, m_CurGear) == 0x8c, "PC current gear");
static_assert(offsetof(SFXCTL_Physics, mMsgRevEngine) == 0x98, "PC engine-rev handler");
static_assert(offsetof(SFXCTL_Physics, NISRPM) == 0xc8, "PC NIS RPM");

// Both native registered allocations are 0x28C; the inherited manager occupies
// 0xD4..0x268 and the original fields follow without synthetic storage.
static_assert(sizeof(SFXCTL_AIPhysics) == 0x28C, "PC AI audio physics allocation");
static_assert(sizeof(SFXCTL_TruckPhysics) == 0x28C, "PC truck audio physics allocation");
static_assert(offsetof(SFXCTL_AIPhysics, AIStateManager) == 0xD4, "PC AI audio state manager");
static_assert(offsetof(SFXCTL_AIPhysics, IsDrifting) == 0x268, "PC AI drifting flag");
static_assert(offsetof(SFXCTL_AIPhysics, SteadyVelocityFactor) == 0x26C, "PC AI steady velocity");
static_assert(offsetof(SFXCTL_AIPhysics, TargetRPMOffset) == 0x270, "PC AI target RPM offset");
static_assert(offsetof(SFXCTL_AIPhysics, m_AngleDeltaRPM_LFO) == 0x274, "PC AI RPM angle");
static_assert(offsetof(SFXCTL_AIPhysics, m_DeltaRPM_LFO_Offset) == 0x278, "PC AI RPM LFO");
static_assert(offsetof(SFXCTL_AIPhysics, UpShiftSameGearCount) == 0x27C, "PC AI upshift count");
static_assert(offsetof(SFXCTL_AIPhysics, DownShiftSameGearCount) == 0x280, "PC AI downshift count");
static_assert(offsetof(SFXCTL_AIPhysics, Zero60Time) == 0x284, "PC AI zero-to-sixty time");
static_assert(offsetof(SFXCTL_AIPhysics, m_fDeltaRPM) == 0x288, "PC AI delta RPM");
