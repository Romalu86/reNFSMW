#pragma once
#include "../EAXSndUtil.h"
enum eSFX_NITROUS;
namespace Csis { class FX_PURGE; }
namespace Csis { class FX_NITROUS; }
class SFXCTL_3DCarPos;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_Nitrous : public CARSFX
{
public:
    CARSFX_Nitrous();
    virtual ~CARSFX_Nitrous();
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
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Stop();
public:
    // Original named declaration subset; complete derived ABI remains open.
    int Play(int type, int volume, int azimuth);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayPurge();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    Csis::FX_NITROUS* m_NitrousControl;
    Csis::FX_PURGE* m_NitrousPurge;
    eSFX_NITROUS eNitrousState;
    int m_NitrousPlayHandle;
    int CurVol;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    SFXCTL_Shifting* m_pShiftCtl;
    cInterpLine m_NitrousPitchBoost;
};


inline SndBase::TypeInfo* CARSFX_Nitrous::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(CARSFX_Nitrous) == 0x60, "PC CARSFX_Nitrous size");
static_assert(__alignof(CARSFX_Nitrous) == 4, "PC CARSFX_Nitrous alignment");
static_assert(offsetof(CARSFX_Nitrous, m_NitrousControl) == 0x28, "PC CARSFX_Nitrous m_NitrousControl offset");
static_assert(offsetof(CARSFX_Nitrous, m_NitrousPurge) == 0x2c, "PC CARSFX_Nitrous m_NitrousPurge offset");
static_assert(offsetof(CARSFX_Nitrous, eNitrousState) == 0x30, "PC CARSFX_Nitrous eNitrousState offset");
static_assert(offsetof(CARSFX_Nitrous, m_NitrousPlayHandle) == 0x34, "PC CARSFX_Nitrous m_NitrousPlayHandle offset");
static_assert(offsetof(CARSFX_Nitrous, CurVol) == 0x38, "PC CARSFX_Nitrous CurVol offset");
static_assert(offsetof(CARSFX_Nitrous, m_p3DCarPosCtl) == 0x3c, "PC CARSFX_Nitrous m_p3DCarPosCtl offset");
static_assert(offsetof(CARSFX_Nitrous, m_pShiftCtl) == 0x40, "PC CARSFX_Nitrous m_pShiftCtl offset");
static_assert(offsetof(CARSFX_Nitrous, m_NitrousPitchBoost) == 0x44, "PC CARSFX_Nitrous m_NitrousPitchBoost offset");

static_assert(sizeof(cInterpLine) == 0x1c, "PC interpolation member size");
