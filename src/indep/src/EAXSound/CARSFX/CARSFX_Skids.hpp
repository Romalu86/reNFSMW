#pragma once
class SFXCTL_3DLeftWheelPos;
class SFXCTL_3DRightWheelPos;
class SFXCTL_Wheel;
namespace Csis { class FX_SKID; }
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

class CARSFX_Skids : public CARSFX
{
public:
    CARSFX_Skids();
    virtual ~CARSFX_Skids();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void Destroy();
public:

    void Detach();
public:

public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

    void SetupLoadData();
public:

    void UpdateMixerOutputs();
public:

public:

    void InitSFX();
public:

    void ProcessUpdate();
public:

    Csis::FX_SKID* m_pSkidControl;
    int SkidType;
    int m_SkidAzimuth[2];
    SFXCTL_Wheel* m_pWheelCtl;
    SFXCTL_3DLeftWheelPos* m_pLeftWheelPos;
    SFXCTL_3DRightWheelPos* m_pRightWheelPos;
    bool mDataLoaded;
};

class SFXCTL_3DRightWheelPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DRightWheelPos();
    virtual ~SFXCTL_3DRightWheelPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class SFXCTL_3DLeftWheelPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DLeftWheelPos();
    virtual ~SFXCTL_3DLeftWheelPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class CARSFX_TrafficSkids : public CARSFX_Skids
{
public:
    CARSFX_TrafficSkids();
    virtual ~CARSFX_TrafficSkids();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void Detach();
public:

};

inline SndBase::TypeInfo* CARSFX_Skids::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* CARSFX_TrafficSkids::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DRightWheelPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DLeftWheelPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SFXCTL_3DLeftWheelPos::SFXCTL_3DLeftWheelPos()
{

}

#pragma inline_depth(0)
inline SFXCTL_3DLeftWheelPos::~SFXCTL_3DLeftWheelPos()
{

}
#pragma inline_depth()

inline SFXCTL_3DRightWheelPos::SFXCTL_3DRightWheelPos()
{

}

#pragma inline_depth(0)
inline SFXCTL_3DRightWheelPos::~SFXCTL_3DRightWheelPos()
{

}
#pragma inline_depth()
