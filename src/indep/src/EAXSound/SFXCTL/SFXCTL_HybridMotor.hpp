#pragma once
#include "../../Misc/Table.hpp"
class SFXCTL_Engine;
class SFXCTL_AccelTrans;
class SFXCTL_Shifting;
#include "../sfxctl/SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

struct EngineMix {
    EngineMix();
    float Aems, AccelGinsu, DecelGinsu;
    int Cutoff;
};
class SFXCTL_HybridMotor : public SFXCTL
{
public:
    SFXCTL_HybridMotor();
    virtual ~SFXCTL_HybridMotor();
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // R20 provisional field spelling; native 0x78; partial ABI.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateDeltaRPM();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateSingleMixEng(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateDualMixEng(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateVolumeRedlining();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    // R20 provisional spelling, native +BC; independently proven float history.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Complete original/native storage, including previously registered PC-only fields.
    SFXCTL_Engine* m_pEngineCtl;
    SFXCTL_Shifting* m_pShiftingCtl;
    SFXCTL_AccelTrans* m_pAccelTranCtl;
    float tSteadyDuration;
    int m_EngVolAEMS;
    int m_EngVolAccelGinsu;
    int m_EngVolDecelGinsu;
    Graph DecelCrossfadeMix;
    bVector2 CrossFadesPoints[5];
    int m_EngVolRedLine;
    int mPcDeltaRpmHistory;
    float m_GinsuLPFVal;
    bool m_bAEMSLPF;
    unsigned short SteadyFrameCnt;
    Average m_AvgDeltaRPM;
    float m_CurPhyDeltaRPMVal;
    float m_CurAudDeltaRPMVal;
    float PrevRPM;
    float m_GinsuScaledRPM;
    float mPcPreviousPhysicalDeltaRpm;
    EngineMix m_EngineMix;
    float PercentOfAccelThreshold;
    float PercentOfDecelThreshold;
};


inline EngineMix::EngineMix()
{
    Aems = 0.0f;
    AccelGinsu = 0.0f;
    DecelGinsu = 0.0f;
    Cutoff = 0;
}


inline SndBase::TypeInfo* SFXCTL_HybridMotor::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_HybridMotor) == 0xd8, "PC SFXCTL_HybridMotor size");
static_assert(__alignof(SFXCTL_HybridMotor) == 4, "PC SFXCTL_HybridMotor alignment");
static_assert(offsetof(SFXCTL_HybridMotor, m_pEngineCtl) == 0x28, "PC SFXCTL_HybridMotor m_pEngineCtl offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_pShiftingCtl) == 0x2c, "PC SFXCTL_HybridMotor m_pShiftingCtl offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_pAccelTranCtl) == 0x30, "PC SFXCTL_HybridMotor m_pAccelTranCtl offset");
static_assert(offsetof(SFXCTL_HybridMotor, tSteadyDuration) == 0x34, "PC SFXCTL_HybridMotor tSteadyDuration offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_EngVolAEMS) == 0x38, "PC SFXCTL_HybridMotor m_EngVolAEMS offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_EngVolAccelGinsu) == 0x3c, "PC SFXCTL_HybridMotor m_EngVolAccelGinsu offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_EngVolDecelGinsu) == 0x40, "PC SFXCTL_HybridMotor m_EngVolDecelGinsu offset");
static_assert(offsetof(SFXCTL_HybridMotor, DecelCrossfadeMix) == 0x44, "PC SFXCTL_HybridMotor DecelCrossfadeMix offset");
static_assert(offsetof(SFXCTL_HybridMotor, CrossFadesPoints) == 0x4c, "PC SFXCTL_HybridMotor CrossFadesPoints offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_EngVolRedLine) == 0x74, "PC SFXCTL_HybridMotor m_EngVolRedLine offset");
static_assert(offsetof(SFXCTL_HybridMotor, mPcDeltaRpmHistory) == 0x78, "PC SFXCTL_HybridMotor mPcDeltaRpmHistory offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_GinsuLPFVal) == 0x7c, "PC SFXCTL_HybridMotor m_GinsuLPFVal offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_bAEMSLPF) == 0x80, "PC SFXCTL_HybridMotor m_bAEMSLPF offset");
static_assert(offsetof(SFXCTL_HybridMotor, SteadyFrameCnt) == 0x82, "PC SFXCTL_HybridMotor SteadyFrameCnt offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_AvgDeltaRPM) == 0x84, "PC SFXCTL_HybridMotor m_AvgDeltaRPM offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_CurPhyDeltaRPMVal) == 0xac, "PC SFXCTL_HybridMotor m_CurPhyDeltaRPMVal offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_CurAudDeltaRPMVal) == 0xb0, "PC SFXCTL_HybridMotor m_CurAudDeltaRPMVal offset");
static_assert(offsetof(SFXCTL_HybridMotor, PrevRPM) == 0xb4, "PC SFXCTL_HybridMotor PrevRPM offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_GinsuScaledRPM) == 0xb8, "PC SFXCTL_HybridMotor m_GinsuScaledRPM offset");
static_assert(offsetof(SFXCTL_HybridMotor, mPcPreviousPhysicalDeltaRpm) == 0xbc, "PC SFXCTL_HybridMotor mPcPreviousPhysicalDeltaRpm offset");
static_assert(offsetof(SFXCTL_HybridMotor, m_EngineMix) == 0xc0, "PC SFXCTL_HybridMotor m_EngineMix offset");
static_assert(offsetof(SFXCTL_HybridMotor, PercentOfAccelThreshold) == 0xd0, "PC SFXCTL_HybridMotor PercentOfAccelThreshold offset");
static_assert(offsetof(SFXCTL_HybridMotor, PercentOfDecelThreshold) == 0xd4, "PC SFXCTL_HybridMotor PercentOfDecelThreshold offset");

static_assert(sizeof(EngineMix) == 0x10, "PC value member EngineMix size");
