#pragma once
namespace Csis { class FX_Weather; }
class SFXCTL_Tunnel;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_Rain : public CARSFX
{
public:
    CARSFX_Rain();
    virtual ~CARSFX_Rain();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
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
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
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
    virtual void QueueWeatherStream();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Play();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Stop();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    float m_fWeatherIntensity;
    float m_fPrevWeatherIntensity;
    float m_fThunderTime;
    float m_fThunderDeltaTime;
    bool m_bWeatherStreamQueued;
    int m_BlockStrmTest;
    float m_fTimeLeftToFadeOut;
    bool bFadingOut;
    Csis::FX_Weather* m_pCsisRain;
    SFXCTL_Tunnel* m_pTunnelCtl;
};


inline SndBase::TypeInfo* CARSFX_Rain::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(CARSFX_Rain) == 0x50, "PC CARSFX_Rain size");
static_assert(__alignof(CARSFX_Rain) == 4, "PC CARSFX_Rain alignment");
static_assert(offsetof(CARSFX_Rain, m_fWeatherIntensity) == 0x28, "PC CARSFX_Rain m_fWeatherIntensity offset");
static_assert(offsetof(CARSFX_Rain, m_fPrevWeatherIntensity) == 0x2c, "PC CARSFX_Rain m_fPrevWeatherIntensity offset");
static_assert(offsetof(CARSFX_Rain, m_fThunderTime) == 0x30, "PC CARSFX_Rain m_fThunderTime offset");
static_assert(offsetof(CARSFX_Rain, m_fThunderDeltaTime) == 0x34, "PC CARSFX_Rain m_fThunderDeltaTime offset");
static_assert(offsetof(CARSFX_Rain, m_bWeatherStreamQueued) == 0x38, "PC CARSFX_Rain m_bWeatherStreamQueued offset");
static_assert(offsetof(CARSFX_Rain, m_BlockStrmTest) == 0x3c, "PC CARSFX_Rain m_BlockStrmTest offset");
static_assert(offsetof(CARSFX_Rain, m_fTimeLeftToFadeOut) == 0x40, "PC CARSFX_Rain m_fTimeLeftToFadeOut offset");
static_assert(offsetof(CARSFX_Rain, bFadingOut) == 0x44, "PC CARSFX_Rain bFadingOut offset");
static_assert(offsetof(CARSFX_Rain, m_pCsisRain) == 0x48, "PC CARSFX_Rain m_pCsisRain offset");
static_assert(offsetof(CARSFX_Rain, m_pTunnelCtl) == 0x4c, "PC CARSFX_Rain m_pTunnelCtl offset");
