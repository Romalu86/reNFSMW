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

public:

public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

    virtual void UpdateRPM(float t);
public:

    virtual void UpdateTorque(float t);
public:

    virtual void UpdateVolume(float t);
public:

    virtual void UpdateRedlining(float t);
public:

    virtual float GetEngRPM();
public:

public:

    virtual float GetSmoothedEngRPM();
public:

public:

    virtual float GetEngTorque();
public:

public:

    virtual float GetSmoothedEngTorque();
public:

public:

    virtual void UpdateEngineLFO_FX(float t);
public:

public:

    void SetEngRPM(float rpm);
public:

    void SetEngTorque(float torque);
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

    void UpdateFilterFX();
public:

    void UpdateCompression(float t);
public:

    bool ShouldTurnOnClutch();
public:

    void UpdateClutchState();
    void UpdateParams(float t) ;
public:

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
