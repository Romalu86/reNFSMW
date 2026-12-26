#pragma once
#include "../../../bware/inc/bMath.hpp"
class EAX_HeliState;
class SFXCTL_3DHeliPos;
#include "../sfxctl/SFXCTL.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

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

public:

    void AttachController(SFXCTL* psfxctl);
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

    EAX_HeliState* m_pHeliState;
    SFXCTL_3DHeliPos* m_p3DHeliPosCtl;
    __declspec(align(16)) bVector3 vHeliPos;
    bVector3 vHeliFwd;
    bVector3 vHeliVel;
    float m_fspeed;
    float m_fdist;
    int m_Rotation;
public:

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

inline SFXCTL_3DHeliPos::SFXCTL_3DHeliPos()
{

}

inline SFXCTL_3DHeliPos::~SFXCTL_3DHeliPos()
{

}
