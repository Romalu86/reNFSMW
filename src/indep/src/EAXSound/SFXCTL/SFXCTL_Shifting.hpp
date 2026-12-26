#pragma once
#include "../../misc/Timer.hpp"
#include "../../Misc/Table.hpp"
enum FX_POST_SHIFT_LFO;
enum AEMS_SHIFTING_SAMPLES;
#include "../eaxcar.hpp"
enum SHIFT_STAGE;
enum Gear;
#include "../EAXSndUtil.h"
class SFXCTL_Engine;
#include "../sfxctl/SFXCTL.hpp"

class SFXCTL_Shifting : public SFXCTL
{
public:
    SFXCTL_Shifting();
    virtual ~SFXCTL_Shifting();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

    float GetShiftingRPM();
public:

public:

    float GetShiftingTRQ();
public:

public:

    float GetShiftingVOL();
public:

    Gear GetCurGear();
public:

    Gear GetLastGear();
public:

    void SetupGraph(int rpm);
public:

public:

    bool IsActive();
public:

    bool IsDownShifting();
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

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

    void InitSFX();
public:

    void UpdateMixerOutputs();
public:

public:

public:

public:

    void BeginUpShift();
public:

    void BeginDownShift();
public:

    void UpdateGearShiftState(float t);
public:

    void UpdateParams(float t);
public:

public:

public:

public:

public:

public:

public:

    void PostShiftFX_End();
public:

    void CleanUpShiftFX();
public:

    void UpdateTorque(float t);
public:

    void UpdateRPM(float t);
public:

    void PostShiftFX_Update(float t);
public:

    void PostShiftFX_Init();
public:

public:

    bool IsUpshifting();
public:

    SFXCTL_Engine* m_pEngineCtl;
    bool m_bNeed_ShiftGearSnd;
    bool m_bNeed_DisengageSnd;
    bool m_bNeed_EngageSnd;
    bool m_bNeed_AccelSnd;
    bool m_bNeed_DeccelSnd;
    bool m_bShouldBeWhining;
    bool m_bBrakePedalMashed;
    Attrib::Gen::shiftpattern* m_pShiftingPatternData;
    SHIFT_STAGE eShiftState;
    SHIFT_STAGE eShiftStageChanged;
    int m_VOL_LFO_AMP;
    int m_VOL_LFO_FRQ;
    int m_TRQ_LFO_AMP;
    int m_TRQ_LFO_FRQ;
    int m_RPM_LFO_AMP;
    int m_RPM_LFO_FRQ;
    bool m_bPendingNeedShiftSound;
    AEMS_SHIFTING_SAMPLES ShiftType;
    float tShiftDelay;
    float t_Last_Shift;
    float RPM_AtShift;
    cInterpLine m_InterpShiftTorque;
    cInterpLine m_InterpShiftRPM;
    cInterpLine m_InterpShiftVol;
    Graph m_RPMGraph;
    bVector2 m_RPMPoints[7];
    float t_CurStage;
    unsigned char m_CurStage;
    unsigned short RPMOffset;
    Timer m_timeBrakeLastMashed;
    int m_nPostShiftFXLevel;
    cInterpLine m_Shift_RPM_AMP_DECAY;
    cInterpLine m_Shift_VOL_AMP_DECAY;
    FX_POST_SHIFT_LFO eShift_LFO;
    cInterpLine m_VisualRPM;
};

class SFXCTL_AIShifting : public SFXCTL_Shifting
{
public:

    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void UpdateMixerOutputs()
    {
    }
protected:
    static TypeInfo s_TypeInfo;
public:

};

inline bool SFXCTL_Shifting::IsActive()
{
    return eShiftState == static_cast<SHIFT_STAGE>(3) || eShiftState != static_cast<SHIFT_STAGE>(0);
}

inline bool SFXCTL_Shifting::IsDownShifting()
{
    return eShiftState == static_cast<SHIFT_STAGE>(4) || eShiftState == static_cast<SHIFT_STAGE>(5) ||
           eShiftState == static_cast<SHIFT_STAGE>(6) || eShiftState == static_cast<SHIFT_STAGE>(7);
}

inline bool SFXCTL_Shifting::IsUpshifting()
{
    return eShiftState==static_cast<SHIFT_STAGE>(1) || eShiftState==static_cast<SHIFT_STAGE>(2) || eShiftState==static_cast<SHIFT_STAGE>(3);
}

inline SndBase::TypeInfo* SFXCTL_Shifting::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
