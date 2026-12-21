#pragma once
struct stEAX_WindParams { int nCurrentChannel; int nCrossFadeWeight; };
#include "../../../bware/inc/bMath.hpp"
namespace Csis { class FX_WIND_Weather; }
namespace Csis { class FX_WIND; }
class SFXCTL_3DRightWindPos;
class SFXCTL_3DLeftWindPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual int UpdateMasterVolume();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateCSISParams();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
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
    void SetupSFX(CSTATE_Base* state);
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
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Complete original/native storage, including previously registered PC-only fields.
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
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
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
    virtual void Play();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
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

static_assert(sizeof(SFXCTL_3DRightWindPos) == 0x5c, "PC SFXCTL_3DRightWindPos size");
static_assert(__alignof(SFXCTL_3DRightWindPos) == 4, "PC SFXCTL_3DRightWindPos alignment");

static_assert(sizeof(SFXCTL_3DLeftWindPos) == 0x5c, "PC SFXCTL_3DLeftWindPos size");
static_assert(__alignof(SFXCTL_3DLeftWindPos) == 4, "PC SFXCTL_3DLeftWindPos alignment");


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

static_assert(sizeof(CARSFX_WindWeather) == 0x38, "PC CARSFX_WindWeather size");
static_assert(__alignof(CARSFX_WindWeather) == 4, "PC CARSFX_WindWeather alignment");
static_assert(offsetof(CARSFX_WindWeather, WeatherIntensity) == 0x28, "PC CARSFX_WindWeather WeatherIntensity offset");
static_assert(offsetof(CARSFX_WindWeather, WeatherSpeedScale) == 0x2c, "PC CARSFX_WindWeather WeatherSpeedScale offset");
static_assert(offsetof(CARSFX_WindWeather, m_pcsisWind) == 0x30, "PC CARSFX_WindWeather m_pcsisWind offset");
static_assert(offsetof(CARSFX_WindWeather, refCnt) == 0x34, "PC CARSFX_WindWeather refCnt offset");

static_assert(sizeof(CARSFX_WindNoise) == 0x120, "PC CARSFX_WindNoise size");
static_assert(__alignof(CARSFX_WindNoise) == 16, "PC CARSFX_WindNoise alignment");
static_assert(offsetof(CARSFX_WindNoise, IsInitialized) == 0x28, "PC CARSFX_WindNoise IsInitialized offset");
static_assert(offsetof(CARSFX_WindNoise, m_bIsInSpacialTranslation) == 0x29, "PC CARSFX_WindNoise m_bIsInSpacialTranslation offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3FinalLeftPos) == 0x30, "PC CARSFX_WindNoise m_v3FinalLeftPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3FinalRightPos) == 0x40, "PC CARSFX_WindNoise m_v3FinalRightPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3StartLeftPos) == 0x50, "PC CARSFX_WindNoise m_v3StartLeftPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3StartRightPos) == 0x60, "PC CARSFX_WindNoise m_v3StartRightPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3CurLeftPos) == 0x70, "PC CARSFX_WindNoise m_v3CurLeftPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3CurRightPos) == 0x80, "PC CARSFX_WindNoise m_v3CurRightPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3CarBaseLeftPos) == 0x90, "PC CARSFX_WindNoise m_v3CarBaseLeftPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3CarBaseRightPos) == 0xa0, "PC CARSFX_WindNoise m_v3CarBaseRightPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3LeftDeltaTrans) == 0xb0, "PC CARSFX_WindNoise m_v3LeftDeltaTrans offset");
static_assert(offsetof(CARSFX_WindNoise, m_v3RightDeltaTrans) == 0xc0, "PC CARSFX_WindNoise m_v3RightDeltaTrans offset");
static_assert(offsetof(CARSFX_WindNoise, m_fLeftDistTravel) == 0xd0, "PC CARSFX_WindNoise m_fLeftDistTravel offset");
static_assert(offsetof(CARSFX_WindNoise, m_fRightDistTravel) == 0xd4, "PC CARSFX_WindNoise m_fRightDistTravel offset");
static_assert(offsetof(CARSFX_WindNoise, m_fmsTimeToTravelLeftDist) == 0xd8, "PC CARSFX_WindNoise m_fmsTimeToTravelLeftDist offset");
static_assert(offsetof(CARSFX_WindNoise, m_fmsTimeToTravelRightDist) == 0xdc, "PC CARSFX_WindNoise m_fmsTimeToTravelRightDist offset");
static_assert(offsetof(CARSFX_WindNoise, m_bReturnFromLeft) == 0xe0, "PC CARSFX_WindNoise m_bReturnFromLeft offset");
static_assert(offsetof(CARSFX_WindNoise, m_bReturnFromRight) == 0xe1, "PC CARSFX_WindNoise m_bReturnFromRight offset");
static_assert(offsetof(CARSFX_WindNoise, m_fTimeEffectStartLeft) == 0xe4, "PC CARSFX_WindNoise m_fTimeEffectStartLeft offset");
static_assert(offsetof(CARSFX_WindNoise, m_fTimeEffectStartRight) == 0xe8, "PC CARSFX_WindNoise m_fTimeEffectStartRight offset");
static_assert(offsetof(CARSFX_WindNoise, m_fmsTickDiff) == 0xec, "PC CARSFX_WindNoise m_fmsTickDiff offset");
static_assert(offsetof(CARSFX_WindNoise, m_nLastTickUpdate) == 0xf0, "PC CARSFX_WindNoise m_nLastTickUpdate offset");
static_assert(offsetof(CARSFX_WindNoise, m_angleTravelLeft) == 0xf4, "PC CARSFX_WindNoise m_angleTravelLeft offset");
static_assert(offsetof(CARSFX_WindNoise, m_angleTravelRight) == 0xf6, "PC CARSFX_WindNoise m_angleTravelRight offset");
static_assert(offsetof(CARSFX_WindNoise, m_fStartVelocityMag) == 0xf8, "PC CARSFX_WindNoise m_fStartVelocityMag offset");
static_assert(offsetof(CARSFX_WindNoise, m_fcurwindradius) == 0xfc, "PC CARSFX_WindNoise m_fcurwindradius offset");
static_assert(offsetof(CARSFX_WindNoise, m_nVelocityWeightedVolume) == 0x100, "PC CARSFX_WindNoise m_nVelocityWeightedVolume offset");
static_assert(offsetof(CARSFX_WindNoise, m_pCsisWind) == 0x104, "PC CARSFX_WindNoise m_pCsisWind offset");
static_assert(offsetof(CARSFX_WindNoise, m_stWindParams) == 0x108, "PC CARSFX_WindNoise m_stWindParams offset");
static_assert(offsetof(CARSFX_WindNoise, m_p3DLeftWindPos) == 0x118, "PC CARSFX_WindNoise m_p3DLeftWindPos offset");
static_assert(offsetof(CARSFX_WindNoise, m_p3DRightWindPos) == 0x11c, "PC CARSFX_WindNoise m_p3DRightWindPos offset");
