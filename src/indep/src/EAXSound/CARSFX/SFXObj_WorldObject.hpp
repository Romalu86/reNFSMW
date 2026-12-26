#pragma once
#include "../../../bware/inc/bMath.hpp"
namespace Csis { class ENV_STATIC; }
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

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

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

    void Destroy();
public:

    void Detach();
public:

public:

    void ProcessUpdate();
public:

    void InitSFX();
public:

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

inline SFXCTL_3DFountainPos::SFXCTL_3DFountainPos()
{

}

#pragma inline_depth(0)
inline SFXCTL_3DFountainPos::~SFXCTL_3DFountainPos()
{

}
#pragma inline_depth()
