#pragma once
#include "../EAXSndUtil.h"
namespace Csis { class FX_TURBO_01; }
#include "../../Misc/Table.hpp"
enum eSFX_TURBO;
#include "../eaxcar.hpp"
class SFXCTL_3DCarPos;
class SFXCTL_Engine;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

class CARSFX_Turbo : public CARSFX
{
public:
    CARSFX_Turbo();
    virtual ~CARSFX_Turbo();
    void Detach() ;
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

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

public:

public:

public:

    int PlaySpl(int id, int volume, int psi, int azimuth, int rotation);
public:

    void InitSFX();
public:

public:

public:

    void Destroy();
public:

public:

public:

public:

public:

    void SetupLoadData();
public:

public:

public:

public:

public:

    int PlayBlowoff(int id, int volume, int psi, int azimuth, int rotation);
public:

    bool IsBlowOffDone();
public:

    void UpdateBlowOff(float t);
public:

    void StopBlowOff();
public:

    void ResetSpool();
public:

    int UpdateSpool(float t);
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    bool bStopBlowoff;
    SFXCTL_Shifting* m_pShiftingCtl;
    SFXCTL_Engine* m_pEngineCtl;
    Csis::FX_TURBO_01* m_pTurboSplControl;
    Csis::FX_TURBO_01* m_pTurboBlowoffControl;
    cInterpLine m_BlowoffRampDown;
    Attrib::Gen::turbosfx* m_pTurboData;
    int vol_Spool;
    int BlowoffVol;
    int BlowoffID;
    float tLastBlowoffTime;
    float SpoolCharge;
    float SpoolPercent;
    float tReachedPeak;
    bool bReachedPeak;
    cPathLine m_SpoolDuck;
    eSFX_TURBO eTurboState;
    float m_fTurbo;
    Average m_fDeltaTurbo;
    float t_LastBlowOff;
    float m_MaxTurbo;
    bool m_HasTurbo;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
};

inline SndBase::TypeInfo* CARSFX_Turbo::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
