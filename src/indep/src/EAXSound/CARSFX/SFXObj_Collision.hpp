#pragma once
#include "../../../bware/inc/bMath.hpp"
enum eVOL_COLLISION;
namespace Sound { class CollisionEvent; }
namespace Csis { class FX_Scrape; }
class cStichWrapper;
class CSTATE_Collision;
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXObj_Collision : public CARSFX
{
public:
    SFXObj_Collision();
    virtual ~SFXObj_Collision();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Detach() ;
    void InitSFX() ;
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
    void SetupSFX(CSTATE_Base* state);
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
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original/native storage, including previously registered PC-only fields.
    CSTATE_Collision* m_pCollisionState;
    Sound::CollisionEvent* m_pCollisionEvent;
    cStichWrapper* m_pCollisionStich;
    float m_fScrapeFade;
    Csis::FX_Scrape* m_pcsisScrape;
    SFXCTL_3DObjPos* m_p3DColPos;
    SFXCTL_3DObjPos* m_p3DScrapePos;
    eVOL_COLLISION VolSlot;
    eVOL_COLLISION AzimSlot;
    eVOL_COLLISION PitchSlot;
    eVOL_COLLISION ReverbSlot;
    bool FirstUpdate;
    int InitialAz;
    __declspec(align(16)) bVector3 vCollisionPos;
    __declspec(align(16)) bVector3 vScrapePos;
    __declspec(align(16)) bVector3 vVelocity;
};


inline SndBase::TypeInfo* SFXObj_Collision::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXObj_Collision) == 0x90, "PC SFXObj_Collision size");
static_assert(__alignof(SFXObj_Collision) == 16, "PC SFXObj_Collision alignment");
static_assert(offsetof(SFXObj_Collision, m_pCollisionState) == 0x28, "PC SFXObj_Collision m_pCollisionState offset");
static_assert(offsetof(SFXObj_Collision, m_pCollisionEvent) == 0x2c, "PC SFXObj_Collision m_pCollisionEvent offset");
static_assert(offsetof(SFXObj_Collision, m_pCollisionStich) == 0x30, "PC SFXObj_Collision m_pCollisionStich offset");
static_assert(offsetof(SFXObj_Collision, m_fScrapeFade) == 0x34, "PC SFXObj_Collision m_fScrapeFade offset");
static_assert(offsetof(SFXObj_Collision, m_pcsisScrape) == 0x38, "PC SFXObj_Collision m_pcsisScrape offset");
static_assert(offsetof(SFXObj_Collision, m_p3DColPos) == 0x3c, "PC SFXObj_Collision m_p3DColPos offset");
static_assert(offsetof(SFXObj_Collision, m_p3DScrapePos) == 0x40, "PC SFXObj_Collision m_p3DScrapePos offset");
static_assert(offsetof(SFXObj_Collision, VolSlot) == 0x44, "PC SFXObj_Collision VolSlot offset");
static_assert(offsetof(SFXObj_Collision, AzimSlot) == 0x48, "PC SFXObj_Collision AzimSlot offset");
static_assert(offsetof(SFXObj_Collision, PitchSlot) == 0x4c, "PC SFXObj_Collision PitchSlot offset");
static_assert(offsetof(SFXObj_Collision, ReverbSlot) == 0x50, "PC SFXObj_Collision ReverbSlot offset");
static_assert(offsetof(SFXObj_Collision, FirstUpdate) == 0x54, "PC SFXObj_Collision FirstUpdate offset");
static_assert(offsetof(SFXObj_Collision, InitialAz) == 0x58, "PC SFXObj_Collision InitialAz offset");
static_assert(offsetof(SFXObj_Collision, vCollisionPos) == 0x60, "PC SFXObj_Collision vCollisionPos offset");
static_assert(offsetof(SFXObj_Collision, vScrapePos) == 0x70, "PC SFXObj_Collision vScrapePos offset");
static_assert(offsetof(SFXObj_Collision, vVelocity) == 0x80, "PC SFXObj_Collision vVelocity offset");
