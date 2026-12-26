#pragma once
#include "../../world/CarInfo.hpp"
#include "../../misc/mwattribusertypes.h"
enum eVOL_ROADNOISE;
namespace Csis { class FX_ROADNOISE; class FX_ROADNOISE_TRANS; }
class cStitchLoop;
class cStichWrapper;
enum FXROADNOISE_LOOP;
class SFXCTL_3DLeftWheelPos;
class SFXCTL_3DRightWheelPos;
class SFXCTL_Wheel;
#include "../SFX_base.hpp"

class CARSFX_RoadNoise : public CARSFX
{
public:
    CARSFX_RoadNoise();
    virtual ~CARSFX_RoadNoise();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Detach() ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

    void GenerateRoadNoise();
    void Play(FXROADNOISE_LOOP ID, int side);
public:

    void UpdateParams(float t);
    void ProcessUpdate();
public:

public:

public:

public:

public:

public:

public:

    void Destroy();
public:

    eVOL_ROADNOISE MapLoopToVolume(FXROADNOISE_LOOP loop);
public:

    void InitSFX();
public:

    void PlayTransition(FXROADNOISE_TRANSITION ID, int side);
public:

    SFXCTL_Wheel* m_pWheelCtl;
    SFXCTL_3DLeftWheelPos* m_pLeftWheelPos;
    SFXCTL_3DRightWheelPos* m_pRightWheelPos;
    DriverTypeEnum m_eDriverType;
    Csis::FX_ROADNOISE* m_pWetRoad[2];
    Csis::FX_ROADNOISE* m_pRoadNoiseControl[2];
    cStitchLoop* m_pStitchLoopControl[2];
    Csis::FX_ROADNOISE_TRANS* m_pTransition[2];
    cStichWrapper* m_pStitchTransition[2];
    int TransitionVol[2];
    FXROADNOISE_LOOP LoopID[2];
    int m_nRTRoadNoiseVol;
    int m_nLTRoadNoiseVol;
    int m_nRTRoadNoisePitch;
    int m_nLTRoadNoisePitch;
};

inline SndBase::TypeInfo* CARSFX_RoadNoise::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
