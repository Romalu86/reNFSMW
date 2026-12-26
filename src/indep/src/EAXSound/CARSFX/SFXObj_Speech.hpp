#pragma once
#include "../../../bware/inc/bMath.hpp"
class EAX_CarState;
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

class SFXObj_Speech : public CARSFX
{
public:
    SFXObj_Speech();
    virtual ~SFXObj_Speech();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Destroy() ;
    void ProcessUpdate()
    {
    }
protected:
    static TypeInfo s_TypeInfo;
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

public:

    void InitSFX();
public:

    void UpdateParams(float t);
public:

    SFXCTL_3DObjPos* m_pActorPos;
    __declspec(align(16)) bVector3 fPosition;
    bool bFresh;
    EAX_CarState* m_pClosestCar;
};

class SFXCTL_3DVoiceActorPos : public SFXCTL_3DObjPos
{
public:

    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

inline SndBase::TypeInfo* SFXObj_Speech::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DVoiceActorPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
