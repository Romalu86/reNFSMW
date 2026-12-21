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

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    int PlaySpl(int id, int volume, int psi, int azimuth, int rotation);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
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
    void SetupLoadData();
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
    int PlayBlowoff(int id, int volume, int psi, int azimuth, int rotation);
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsBlowOffDone();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateBlowOff(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void StopBlowOff();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ResetSpool();
public:
    // Original named declaration subset; complete derived ABI remains open.
    int UpdateSpool(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original/native storage, including previously registered PC-only fields.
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

static_assert(sizeof(CARSFX_Turbo) == 0x138, "PC CARSFX_Turbo size");
static_assert(__alignof(CARSFX_Turbo) == 4, "PC CARSFX_Turbo alignment");
static_assert(offsetof(CARSFX_Turbo, bStopBlowoff) == 0x28, "PC CARSFX_Turbo bStopBlowoff offset");
static_assert(offsetof(CARSFX_Turbo, m_pShiftingCtl) == 0x2c, "PC CARSFX_Turbo m_pShiftingCtl offset");
static_assert(offsetof(CARSFX_Turbo, m_pEngineCtl) == 0x30, "PC CARSFX_Turbo m_pEngineCtl offset");
static_assert(offsetof(CARSFX_Turbo, m_pTurboSplControl) == 0x34, "PC CARSFX_Turbo m_pTurboSplControl offset");
static_assert(offsetof(CARSFX_Turbo, m_pTurboBlowoffControl) == 0x38, "PC CARSFX_Turbo m_pTurboBlowoffControl offset");
static_assert(offsetof(CARSFX_Turbo, m_BlowoffRampDown) == 0x3c, "PC CARSFX_Turbo m_BlowoffRampDown offset");
static_assert(offsetof(CARSFX_Turbo, m_pTurboData) == 0x58, "PC CARSFX_Turbo m_pTurboData offset");
static_assert(offsetof(CARSFX_Turbo, vol_Spool) == 0x5c, "PC CARSFX_Turbo vol_Spool offset");
static_assert(offsetof(CARSFX_Turbo, BlowoffVol) == 0x60, "PC CARSFX_Turbo BlowoffVol offset");
static_assert(offsetof(CARSFX_Turbo, BlowoffID) == 0x64, "PC CARSFX_Turbo BlowoffID offset");
static_assert(offsetof(CARSFX_Turbo, tLastBlowoffTime) == 0x68, "PC CARSFX_Turbo tLastBlowoffTime offset");
static_assert(offsetof(CARSFX_Turbo, SpoolCharge) == 0x6c, "PC CARSFX_Turbo SpoolCharge offset");
static_assert(offsetof(CARSFX_Turbo, SpoolPercent) == 0x70, "PC CARSFX_Turbo SpoolPercent offset");
static_assert(offsetof(CARSFX_Turbo, tReachedPeak) == 0x74, "PC CARSFX_Turbo tReachedPeak offset");
static_assert(offsetof(CARSFX_Turbo, bReachedPeak) == 0x78, "PC CARSFX_Turbo bReachedPeak offset");
static_assert(offsetof(CARSFX_Turbo, m_SpoolDuck) == 0x7c, "PC CARSFX_Turbo m_SpoolDuck offset");
static_assert(offsetof(CARSFX_Turbo, eTurboState) == 0xf8, "PC CARSFX_Turbo eTurboState offset");
static_assert(offsetof(CARSFX_Turbo, m_fTurbo) == 0xfc, "PC CARSFX_Turbo m_fTurbo offset");
static_assert(offsetof(CARSFX_Turbo, m_fDeltaTurbo) == 0x100, "PC CARSFX_Turbo m_fDeltaTurbo offset");
static_assert(offsetof(CARSFX_Turbo, t_LastBlowOff) == 0x128, "PC CARSFX_Turbo t_LastBlowOff offset");
static_assert(offsetof(CARSFX_Turbo, m_MaxTurbo) == 0x12c, "PC CARSFX_Turbo m_MaxTurbo offset");
static_assert(offsetof(CARSFX_Turbo, m_HasTurbo) == 0x130, "PC CARSFX_Turbo m_HasTurbo offset");
static_assert(offsetof(CARSFX_Turbo, m_p3DCarPosCtl) == 0x134, "PC CARSFX_Turbo m_p3DCarPosCtl offset");

static_assert(sizeof(cPathLine) == 0x7c, "PC value member cPathLine size");

static_assert(sizeof(Average) == 0x28, "PC value member Average size");
