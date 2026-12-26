#pragma once
struct SND_Stich;
struct SND_Stich;
#include "../EAXSound.hpp"
class cStichWrapper;
class CSTATE_DriveBy;
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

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

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void Destroy();
public:

    void Detach();
public:

    void UpdateParams(float t);
public:

public:

public:

    void ProcessUpdate();
public:

    SND_Stich* m_pStitchData;
    SND_Params m_SndParams;
    cStichWrapper* m_pWooshStich;
    CSTATE_DriveBy* m_pDriveByState;
    SFXCTL_3DObjPos* m_p3DPos;
public:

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

inline SFXCTL_3DWooshPos::SFXCTL_3DWooshPos()
{

}

#pragma inline_depth(0)
inline SFXCTL_3DWooshPos::~SFXCTL_3DWooshPos()
{

}
#pragma inline_depth()
