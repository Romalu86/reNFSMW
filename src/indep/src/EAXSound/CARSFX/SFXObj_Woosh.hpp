#pragma once
struct SND_Stich;
struct SND_Stich;
#include "../EAXSound.hpp"
class cStichWrapper;
class CSTATE_DriveBy;
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXObj_Woosh : public CARSFX
{
public:
    SFXObj_Woosh();
    virtual ~SFXObj_Woosh();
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
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    SND_Stich* m_pStitchData;
    SND_Params m_SndParams;
    cStichWrapper* m_pWooshStich;
    CSTATE_DriveBy* m_pDriveByState;
    SFXCTL_3DObjPos* m_p3DPos;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX() ;
};

class SFXCTL_3DWooshPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DWooshPos();
    virtual ~SFXCTL_3DWooshPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};


inline SndBase::TypeInfo* SFXObj_Woosh::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_3DWooshPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_3DWooshPos) == 0x5c, "PC SFXCTL_3DWooshPos size");
static_assert(__alignof(SFXCTL_3DWooshPos) == 4, "PC SFXCTL_3DWooshPos alignment");


inline SFXCTL_3DWooshPos::SFXCTL_3DWooshPos()
{

}


#pragma inline_depth(0)
inline SFXCTL_3DWooshPos::~SFXCTL_3DWooshPos()
{

}
#pragma inline_depth()

static_assert(sizeof(SFXObj_Woosh) == 0x50, "PC SFXObj_Woosh size");
static_assert(__alignof(SFXObj_Woosh) == 4, "PC SFXObj_Woosh alignment");
static_assert(offsetof(SFXObj_Woosh, m_pStitchData) == 0x28, "PC SFXObj_Woosh m_pStitchData offset");
static_assert(offsetof(SFXObj_Woosh, m_SndParams) == 0x2c, "PC SFXObj_Woosh m_SndParams offset");
static_assert(offsetof(SFXObj_Woosh, m_pWooshStich) == 0x44, "PC SFXObj_Woosh m_pWooshStich offset");
static_assert(offsetof(SFXObj_Woosh, m_pDriveByState) == 0x48, "PC SFXObj_Woosh m_pDriveByState offset");
static_assert(offsetof(SFXObj_Woosh, m_p3DPos) == 0x4c, "PC SFXObj_Woosh m_p3DPos offset");

static_assert(sizeof(SND_Params) == 0x18, "PC sound params member size");
