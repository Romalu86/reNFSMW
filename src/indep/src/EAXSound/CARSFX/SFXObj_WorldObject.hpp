#pragma once
#include "../../../bware/inc/bMath.hpp"
namespace Csis { class ENV_STATIC; }
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_3DFountainPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DFountainPos();
    virtual ~SFXCTL_3DFountainPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class SFXObj_WorldObject : public CARSFX
{
public:
    SFXObj_WorldObject();
    virtual ~SFXObj_WorldObject();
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
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Complete original instance storage in audited PC order.
    Csis::ENV_STATIC* m_pcsisSFX;
    __declspec(align(16)) bVector3 mObjPos;
    SFXCTL_3DObjPos* m_p3DObjPos;
};


inline SndBase::TypeInfo* SFXObj_WorldObject::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_3DFountainPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_3DFountainPos) == 0x5c, "PC SFXCTL_3DFountainPos size");
static_assert(__alignof(SFXCTL_3DFountainPos) == 4, "PC SFXCTL_3DFountainPos alignment");


inline SFXCTL_3DFountainPos::SFXCTL_3DFountainPos()
{

}


#pragma inline_depth(0)
inline SFXCTL_3DFountainPos::~SFXCTL_3DFountainPos()
{

}
#pragma inline_depth()

static_assert(sizeof(SFXObj_WorldObject) == 0x50, "PC SFXObj_WorldObject size");
static_assert(__alignof(SFXObj_WorldObject) == 16, "PC SFXObj_WorldObject alignment");
static_assert(offsetof(SFXObj_WorldObject, m_pcsisSFX) == 0x28, "PC SFXObj_WorldObject m_pcsisSFX offset");
static_assert(offsetof(SFXObj_WorldObject, mObjPos) == 0x30, "PC SFXObj_WorldObject mObjPos offset");
static_assert(offsetof(SFXObj_WorldObject, m_p3DObjPos) == 0x40, "PC SFXObj_WorldObject m_p3DObjPos offset");
