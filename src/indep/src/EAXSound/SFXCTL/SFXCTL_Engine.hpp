#pragma once
#include "../EAXSndUtil.h"
#include "../../misc/Hermes.h"
#include "../../Misc/Table.hpp"
class MNotifyVehicleDestroyed;
class MCountdownDone;
class SFXCTL_3DCarPos;
class SFXCTL_AccelTrans;
class SFXCTL_Shifting;
class SFXCTL_Physics;
#include "../sfxctl/SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_Engine : public SFXCTL
{
public:
    SFXCTL_Engine();
    void PcMessageCountdownDone(const MCountdownDone& message);
    void MessageVehicleDestroyed(const MNotifyVehicleDestroyed& message);
    virtual ~SFXCTL_Engine();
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
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void UpdateRPM(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void UpdateTorque(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void UpdateVolume(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void UpdateRedlining(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual float GetEngRPM();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual float GetSmoothedEngRPM();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual float GetEngTorque();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual float GetSmoothedEngTorque();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void UpdateEngineLFO_FX(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetEngRPM(float rpm);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetEngTorque(float torque);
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // R20 provisional spelling, native 0xc8; partial ABI.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // R20 provisional spelling, native 0xcc; partial ABI.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // R20 provisional spelling, native 0xd5; partial ABI.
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
    void UpdateFilterFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateCompression(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool ShouldTurnOnClutch();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateClutchState();
    void UpdateParams(float t) ;
public:
    // R25 full native member order; existing temporary fields retain their names.
    SFXCTL_Shifting* m_pShiftCtl;
    SFXCTL_AccelTrans* m_pAccelTransitionCtl;
    SFXCTL_Physics* m_pPhysicsCtl;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    __declspec(align(16)) bVector3 vCarPos;
    Average Trq;
    Average Rpm;
    Average VisRpmAvg;
    float mPcMergeWithPhysicsTime;
    bool mPcPreRace;
    int m_iEngineVol;
    bool bIsRedlining;
    bool mPcWasRedlining;
    cInterpLine RedLineSampFactor;
    cInterpLine RedLineEngFactor;
    bool bRedliningBounce;
    float RedlineingVisualOffset;
    float m_fEng_RPM;
    float m_fPrevRPM;
    float m_fSmoothedEng_RPM;
    float m_fEng_Trq;
    float m_fSmoothedEng_Trq;
    int m_Rotation;
    bool m_bIsEngineBlown;
    int m_DistanceFltr;
    bool bClutchStateOn;
    float m_VOL_LFO;
    float m_RPM_LFO;
    float m_TRQ_LFO;
    unsigned short m_aglRPM_LFO;
    unsigned short m_aglTRQ_LFO;
    unsigned short m_aglVOL_LFO;
    bool bPlayCompression;
    cPathLine m_ComppressionRPM;
    Hermes::HHANDLER mmsgMVehicleDestroyed;
    Hermes::HHANDLER mPcSecondaryEngineHandler;
};


inline float SFXCTL_Engine::GetEngRPM()
{
    return m_fEng_RPM;
}


inline float SFXCTL_Engine::GetSmoothedEngRPM()
{
    return m_fSmoothedEng_RPM;
}


inline float SFXCTL_Engine::GetEngTorque()
{
    return m_fEng_Trq;
}


inline float SFXCTL_Engine::GetSmoothedEngTorque()
{
    return m_fSmoothedEng_Trq;
}


inline void SFXCTL_Engine::SetEngRPM(float rpm)
{
    m_fPrevRPM = m_fEng_RPM;
    m_fEng_RPM = rpm;
    m_fSmoothedEng_RPM = m_fSmoothedEng_RPM * 0.95f + rpm * 0.05f;
}


inline void SFXCTL_Engine::SetEngTorque(float torque)
{
    m_fEng_Trq = torque;
    m_fSmoothedEng_Trq = m_fSmoothedEng_Trq * 0.95f + torque * 0.05f;
}


inline SndBase::TypeInfo* SFXCTL_Engine::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

// R25 complete constructor/factory geometry, without synthetic padding.
static_assert(sizeof(SFXCTL_Engine) == 0x1e0, "PC SFXCTL_Engine size");
static_assert(__alignof(SFXCTL_Engine) == 16, "PC SFXCTL_Engine alignment");
static_assert(offsetof(SFXCTL_Engine, vCarPos) == 0x40, "PC engine position");
static_assert(offsetof(SFXCTL_Engine, Trq) == 0x50, "PC engine torque average");
static_assert(offsetof(SFXCTL_Engine, Rpm) == 0x78, "PC engine RPM average");
static_assert(offsetof(SFXCTL_Engine, VisRpmAvg) == 0xa0, "PC visual RPM average");
static_assert(offsetof(SFXCTL_Engine, mPcMergeWithPhysicsTime) == 0xc8, "PC engine merge timer");
static_assert(offsetof(SFXCTL_Engine, RedLineSampFactor) == 0xd8, "PC sample factor");
static_assert(offsetof(SFXCTL_Engine, RedLineEngFactor) == 0xf4, "PC engine factor");
static_assert(offsetof(SFXCTL_Engine, m_ComppressionRPM) == 0x150, "PC compression path");
static_assert(offsetof(SFXCTL_Engine, mmsgMVehicleDestroyed) == 0x1cc, "PC destruction handler");
static_assert(offsetof(SFXCTL_Engine, mPcSecondaryEngineHandler) == 0x1d0, "PC countdown handler");
