#pragma once
namespace Attrib { namespace Gen { class shiftpattern; class engineaudio; } }
namespace Csis { class CAR_WHINE; }
namespace Csis { class CAR_SWTN; }
namespace Csis { class FX_SHIFTING_01; }
class SFXCTL_3DCarPos;
class SFXCTL_AccelTrans;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_Shift : public CARSFX
{
public:
    CARSFX_Shift();
    virtual ~CARSFX_Shift();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void InitSFX() ;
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
    void UpdateMixerOutputs();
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
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayDisengageSnd();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayEngageSnd();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayAccelSnd();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayDecelSnd();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayShiftSnd();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayGearWhine();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayBrakesMashed();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original/native storage, including previously registered PC-only fields.
    Csis::FX_SHIFTING_01* m_ShiftGear;
    Csis::FX_SHIFTING_01* m_BrakePedal;
    Csis::CAR_SWTN* m_DeccelSnd;
    Csis::CAR_SWTN* m_AccelSnd;
    Csis::CAR_SWTN* m_Disengage;
    Csis::CAR_SWTN* m_Engage;
    Csis::CAR_WHINE* m_Whine;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    SFXCTL_Shifting* m_pShiftCtl;
    SFXCTL_AccelTrans* m_pAccelTransCtl;
    Attrib::Gen::shiftpattern* m_pShiftingPatternData;
    Attrib::Gen::engineaudio* m_pSweetnersData;
};


inline SndBase::TypeInfo* CARSFX_Shift::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(CARSFX_Shift) == 0x58, "PC CARSFX_Shift size");
static_assert(__alignof(CARSFX_Shift) == 4, "PC CARSFX_Shift alignment");
static_assert(offsetof(CARSFX_Shift, m_ShiftGear) == 0x28, "PC CARSFX_Shift m_ShiftGear offset");
static_assert(offsetof(CARSFX_Shift, m_BrakePedal) == 0x2c, "PC CARSFX_Shift m_BrakePedal offset");
static_assert(offsetof(CARSFX_Shift, m_DeccelSnd) == 0x30, "PC CARSFX_Shift m_DeccelSnd offset");
static_assert(offsetof(CARSFX_Shift, m_AccelSnd) == 0x34, "PC CARSFX_Shift m_AccelSnd offset");
static_assert(offsetof(CARSFX_Shift, m_Disengage) == 0x38, "PC CARSFX_Shift m_Disengage offset");
static_assert(offsetof(CARSFX_Shift, m_Engage) == 0x3c, "PC CARSFX_Shift m_Engage offset");
static_assert(offsetof(CARSFX_Shift, m_Whine) == 0x40, "PC CARSFX_Shift m_Whine offset");
static_assert(offsetof(CARSFX_Shift, m_p3DCarPosCtl) == 0x44, "PC CARSFX_Shift m_p3DCarPosCtl offset");
static_assert(offsetof(CARSFX_Shift, m_pShiftCtl) == 0x48, "PC CARSFX_Shift m_pShiftCtl offset");
static_assert(offsetof(CARSFX_Shift, m_pAccelTransCtl) == 0x4c, "PC CARSFX_Shift m_pAccelTransCtl offset");
static_assert(offsetof(CARSFX_Shift, m_pShiftingPatternData) == 0x50, "PC CARSFX_Shift m_pShiftingPatternData offset");
static_assert(offsetof(CARSFX_Shift, m_pSweetnersData) == 0x54, "PC CARSFX_Shift m_pSweetnersData offset");
