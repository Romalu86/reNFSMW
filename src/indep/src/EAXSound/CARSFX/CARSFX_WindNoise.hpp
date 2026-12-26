#pragma once
struct stEAX_WindParams { int nCurrentChannel; int nCrossFadeWeight; };
#include "../../../bware/inc/bMath.hpp"
namespace Csis { class FX_WIND_Weather; }
namespace Csis { class FX_WIND; }
class SFXCTL_3DRightWindPos;
class SFXCTL_3DLeftWindPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

class SFXCTL_3DLeftWindPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DLeftWindPos();
    virtual ~SFXCTL_3DLeftWindPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class SFXCTL_3DRightWindPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DRightWindPos();
    virtual ~SFXCTL_3DRightWindPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class CARSFX_WindNoise : public CARSFX
{
public:
    CARSFX_WindNoise();
    virtual ~CARSFX_WindNoise();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

    virtual int UpdateMasterVolume();
public:

public:

    void Destroy();
public:

    void UpdateCSISParams();
public:

    void ProcessUpdate();
public:

public:

public:

public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

public:

public:

    void InitSFX();
public:

    void UpdateParams(float t);
public:

    bool IsInitialized;
    bool m_bIsInSpacialTranslation;
    __declspec(align(16)) bVector3 m_v3FinalLeftPos;
    __declspec(align(16)) bVector3 m_v3FinalRightPos;
    __declspec(align(16)) bVector3 m_v3StartLeftPos;
    __declspec(align(16)) bVector3 m_v3StartRightPos;
    __declspec(align(16)) bVector3 m_v3CurLeftPos;
    __declspec(align(16)) bVector3 m_v3CurRightPos;
    __declspec(align(16)) bVector3 m_v3CarBaseLeftPos;
    __declspec(align(16)) bVector3 m_v3CarBaseRightPos;
    __declspec(align(16)) bVector3 m_v3LeftDeltaTrans;
    __declspec(align(16)) bVector3 m_v3RightDeltaTrans;
    float m_fLeftDistTravel;
    float m_fRightDistTravel;
    float m_fmsTimeToTravelLeftDist;
    float m_fmsTimeToTravelRightDist;
    bool m_bReturnFromLeft;
    bool m_bReturnFromRight;
    float m_fTimeEffectStartLeft;
    float m_fTimeEffectStartRight;
    float m_fmsTickDiff;
    unsigned int m_nLastTickUpdate;
    unsigned short m_angleTravelLeft;
    unsigned short m_angleTravelRight;
    float m_fStartVelocityMag;
    float m_fcurwindradius;
    int m_nVelocityWeightedVolume;
    Csis::FX_WIND* m_pCsisWind;
    stEAX_WindParams m_stWindParams[2];
    SFXCTL_3DLeftWindPos* m_p3DLeftWindPos;
    SFXCTL_3DRightWindPos* m_p3DRightWindPos;
};

class CARSFX_WindWeather : public CARSFX
{
public:
    CARSFX_WindWeather();
    virtual ~CARSFX_WindWeather();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void InitSFX() ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void Destroy();
public:

public:

public:

    virtual void Play();
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    float WeatherIntensity;
    float WeatherSpeedScale;
    Csis::FX_WIND_Weather* m_pcsisWind;
    int refCnt;
};

inline SndBase::TypeInfo* CARSFX_WindNoise::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* CARSFX_WindWeather::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DRightWindPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DLeftWindPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SFXCTL_3DRightWindPos::SFXCTL_3DRightWindPos()
{

}

#pragma inline_depth(0)
inline SFXCTL_3DRightWindPos::~SFXCTL_3DRightWindPos()
{

}
#pragma inline_depth()

inline SFXCTL_3DLeftWindPos::SFXCTL_3DLeftWindPos()
{

}

#pragma inline_depth(0)
inline SFXCTL_3DLeftWindPos::~SFXCTL_3DLeftWindPos()
{

}
#pragma inline_depth()
