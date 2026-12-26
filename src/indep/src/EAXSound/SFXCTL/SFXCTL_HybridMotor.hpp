#pragma once
#include "../../Misc/Table.hpp"
class SFXCTL_Engine;
class SFXCTL_AccelTrans;
class SFXCTL_Shifting;
#include "../sfxctl/SFXCTL.hpp"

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

public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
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

public:

public:

public:

public:

public:

    void UpdateDeltaRPM();
public:

    void UpdateSingleMixEng(float t);
public:

    void UpdateDualMixEng(float t);
public:

    void UpdateVolumeRedlining();
public:

public:

    void UpdateParams(float t);
public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

    void UpdateMixerOutputs();
public:

public:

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
