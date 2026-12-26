#pragma once
namespace Csis { class FX_Weather; }
class SFXCTL_Tunnel;
#include "../SFX_base.hpp"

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

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

    void Destroy();
public:

    void UpdateMixerOutputs();
public:

public:

public:

public:

public:

public:

    virtual void QueueWeatherStream();
public:

public:

public:

    void Play();
public:

    void Stop();
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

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
