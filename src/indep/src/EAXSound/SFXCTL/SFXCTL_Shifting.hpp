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

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    float GetShiftingRPM();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    float GetShiftingTRQ();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    float GetShiftingVOL();
public:
    // Original named declaration subset; complete derived ABI remains open.
    Gear GetCurGear();
public:
    // Original named declaration subset; complete derived ABI remains open.
    Gear GetLastGear();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupGraph(int rpm);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsActive();
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsDownShifting();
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void BeginUpShift();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void BeginDownShift();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateGearShiftState(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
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
    // Original nontrivial member construction order, verified against native ctor.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PostShiftFX_End();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void CleanUpShiftFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateTorque(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateRPM(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PostShiftFX_Update(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PostShiftFX_Init();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsUpshifting();
public:
    // Complete original/native storage, including previously registered PC-only fields.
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
    // Complete original/native storage, including previously registered PC-only fields.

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

static_assert(sizeof(SFXCTL_Shifting) == 0x168, "PC SFXCTL_Shifting size");
static_assert(__alignof(SFXCTL_Shifting) == 4, "PC SFXCTL_Shifting alignment");
static_assert(offsetof(SFXCTL_Shifting, m_pEngineCtl) == 0x28, "PC SFXCTL_Shifting m_pEngineCtl offset");
static_assert(offsetof(SFXCTL_Shifting, m_bNeed_ShiftGearSnd) == 0x2c, "PC SFXCTL_Shifting m_bNeed_ShiftGearSnd offset");
static_assert(offsetof(SFXCTL_Shifting, m_bNeed_DisengageSnd) == 0x2d, "PC SFXCTL_Shifting m_bNeed_DisengageSnd offset");
static_assert(offsetof(SFXCTL_Shifting, m_bNeed_EngageSnd) == 0x2e, "PC SFXCTL_Shifting m_bNeed_EngageSnd offset");
static_assert(offsetof(SFXCTL_Shifting, m_bNeed_AccelSnd) == 0x2f, "PC SFXCTL_Shifting m_bNeed_AccelSnd offset");
static_assert(offsetof(SFXCTL_Shifting, m_bNeed_DeccelSnd) == 0x30, "PC SFXCTL_Shifting m_bNeed_DeccelSnd offset");
static_assert(offsetof(SFXCTL_Shifting, m_bShouldBeWhining) == 0x31, "PC SFXCTL_Shifting m_bShouldBeWhining offset");
static_assert(offsetof(SFXCTL_Shifting, m_bBrakePedalMashed) == 0x32, "PC SFXCTL_Shifting m_bBrakePedalMashed offset");
static_assert(offsetof(SFXCTL_Shifting, m_pShiftingPatternData) == 0x34, "PC SFXCTL_Shifting m_pShiftingPatternData offset");
static_assert(offsetof(SFXCTL_Shifting, eShiftState) == 0x38, "PC SFXCTL_Shifting eShiftState offset");
static_assert(offsetof(SFXCTL_Shifting, eShiftStageChanged) == 0x3c, "PC SFXCTL_Shifting eShiftStageChanged offset");
static_assert(offsetof(SFXCTL_Shifting, m_VOL_LFO_AMP) == 0x40, "PC SFXCTL_Shifting m_VOL_LFO_AMP offset");
static_assert(offsetof(SFXCTL_Shifting, m_VOL_LFO_FRQ) == 0x44, "PC SFXCTL_Shifting m_VOL_LFO_FRQ offset");
static_assert(offsetof(SFXCTL_Shifting, m_TRQ_LFO_AMP) == 0x48, "PC SFXCTL_Shifting m_TRQ_LFO_AMP offset");
static_assert(offsetof(SFXCTL_Shifting, m_TRQ_LFO_FRQ) == 0x4c, "PC SFXCTL_Shifting m_TRQ_LFO_FRQ offset");
static_assert(offsetof(SFXCTL_Shifting, m_RPM_LFO_AMP) == 0x50, "PC SFXCTL_Shifting m_RPM_LFO_AMP offset");
static_assert(offsetof(SFXCTL_Shifting, m_RPM_LFO_FRQ) == 0x54, "PC SFXCTL_Shifting m_RPM_LFO_FRQ offset");
static_assert(offsetof(SFXCTL_Shifting, m_bPendingNeedShiftSound) == 0x58, "PC SFXCTL_Shifting m_bPendingNeedShiftSound offset");
static_assert(offsetof(SFXCTL_Shifting, ShiftType) == 0x5c, "PC SFXCTL_Shifting ShiftType offset");
static_assert(offsetof(SFXCTL_Shifting, tShiftDelay) == 0x60, "PC SFXCTL_Shifting tShiftDelay offset");
static_assert(offsetof(SFXCTL_Shifting, t_Last_Shift) == 0x64, "PC SFXCTL_Shifting t_Last_Shift offset");
static_assert(offsetof(SFXCTL_Shifting, RPM_AtShift) == 0x68, "PC SFXCTL_Shifting RPM_AtShift offset");
static_assert(offsetof(SFXCTL_Shifting, m_InterpShiftTorque) == 0x6c, "PC SFXCTL_Shifting m_InterpShiftTorque offset");
static_assert(offsetof(SFXCTL_Shifting, m_InterpShiftRPM) == 0x88, "PC SFXCTL_Shifting m_InterpShiftRPM offset");
static_assert(offsetof(SFXCTL_Shifting, m_InterpShiftVol) == 0xa4, "PC SFXCTL_Shifting m_InterpShiftVol offset");
static_assert(offsetof(SFXCTL_Shifting, m_RPMGraph) == 0xc0, "PC SFXCTL_Shifting m_RPMGraph offset");
static_assert(offsetof(SFXCTL_Shifting, m_RPMPoints) == 0xc8, "PC SFXCTL_Shifting m_RPMPoints offset");
static_assert(offsetof(SFXCTL_Shifting, t_CurStage) == 0x100, "PC SFXCTL_Shifting t_CurStage offset");
static_assert(offsetof(SFXCTL_Shifting, m_CurStage) == 0x104, "PC SFXCTL_Shifting m_CurStage offset");
static_assert(offsetof(SFXCTL_Shifting, RPMOffset) == 0x106, "PC SFXCTL_Shifting RPMOffset offset");
static_assert(offsetof(SFXCTL_Shifting, m_timeBrakeLastMashed) == 0x108, "PC SFXCTL_Shifting m_timeBrakeLastMashed offset");
static_assert(offsetof(SFXCTL_Shifting, m_nPostShiftFXLevel) == 0x10c, "PC SFXCTL_Shifting m_nPostShiftFXLevel offset");
static_assert(offsetof(SFXCTL_Shifting, m_Shift_RPM_AMP_DECAY) == 0x110, "PC SFXCTL_Shifting m_Shift_RPM_AMP_DECAY offset");
static_assert(offsetof(SFXCTL_Shifting, m_Shift_VOL_AMP_DECAY) == 0x12c, "PC SFXCTL_Shifting m_Shift_VOL_AMP_DECAY offset");
static_assert(offsetof(SFXCTL_Shifting, eShift_LFO) == 0x148, "PC SFXCTL_Shifting eShift_LFO offset");
static_assert(offsetof(SFXCTL_Shifting, m_VisualRPM) == 0x14c, "PC SFXCTL_Shifting m_VisualRPM offset");

static_assert(sizeof(SFXCTL_AIShifting) == 0x168, "PC SFXCTL_AIShifting size");
static_assert(__alignof(SFXCTL_AIShifting) == 4, "PC SFXCTL_AIShifting alignment");

// AIShifting special members remain implicit; zero authored source credit.

static_assert(sizeof(Graph) == 0x8, "PC value member Graph size");

static_assert(sizeof(Timer) == 0x4, "PC value member Timer size");
