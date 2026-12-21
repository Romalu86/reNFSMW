#pragma once
#include "../../../bware/inc/bMath.hpp"
class EAX_HeliState;
class SFXCTL_3DHeliPos;
#include "../sfxctl/SFXCTL.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_Helicopter : public SFXCTL
{
public:
    SFXCTL_Helicopter();
    virtual ~SFXCTL_Helicopter();
    void Detach() ;
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void SetupSFX(CSTATE_Base* state) ;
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
    // Complete native field sequence, independently audited in R23.
    EAX_HeliState* m_pHeliState;
    SFXCTL_3DHeliPos* m_p3DHeliPosCtl;
    __declspec(align(16)) bVector3 vHeliPos;
    bVector3 vHeliFwd;
    bVector3 vHeliVel;
    float m_fspeed;
    float m_fdist;
    int m_Rotation;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t) ;
};

class SFXCTL_3DHeliPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DHeliPos();
    __declspec(noinline) virtual ~SFXCTL_3DHeliPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};


inline SndBase::TypeInfo* SFXCTL_Helicopter::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_3DHeliPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_3DHeliPos) == 0x5c, "PC SFXCTL_3DHeliPos size");
static_assert(__alignof(SFXCTL_3DHeliPos) == 4, "PC SFXCTL_3DHeliPos alignment");

static_assert(sizeof(SFXCTL_Helicopter) == 0x70, "PC SFXCTL_Helicopter size");
static_assert(__alignof(SFXCTL_Helicopter) == 16, "PC SFXCTL_Helicopter alignment");
static_assert(offsetof(SFXCTL_Helicopter, m_pHeliState) == 0x28, "PC SFXCTL_Helicopter m_pHeliState offset");
static_assert(offsetof(SFXCTL_Helicopter, m_p3DHeliPosCtl) == 0x2c, "PC SFXCTL_Helicopter m_p3DHeliPosCtl offset");
static_assert(offsetof(SFXCTL_Helicopter, vHeliPos) == 0x30, "PC SFXCTL_Helicopter vHeliPos offset");
static_assert(offsetof(SFXCTL_Helicopter, vHeliFwd) == 0x40, "PC SFXCTL_Helicopter vHeliFwd offset");
static_assert(offsetof(SFXCTL_Helicopter, vHeliVel) == 0x50, "PC SFXCTL_Helicopter vHeliVel offset");
static_assert(offsetof(SFXCTL_Helicopter, m_fspeed) == 0x60, "PC SFXCTL_Helicopter m_fspeed offset");
static_assert(offsetof(SFXCTL_Helicopter, m_fdist) == 0x64, "PC SFXCTL_Helicopter m_fdist offset");
static_assert(offsetof(SFXCTL_Helicopter, m_Rotation) == 0x68, "PC SFXCTL_Helicopter m_Rotation offset");


inline SFXCTL_3DHeliPos::SFXCTL_3DHeliPos()
{

}


inline SFXCTL_3DHeliPos::~SFXCTL_3DHeliPos()
{

}
