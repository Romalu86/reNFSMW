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

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void GenerateRoadNoise();
    void Play(FXROADNOISE_LOOP ID, int side);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    eVOL_ROADNOISE MapLoopToVolume(FXROADNOISE_LOOP loop);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void PlayTransition(FXROADNOISE_TRANSITION ID, int side);
public:
    // Complete original/native storage, including previously registered PC-only fields.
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

static_assert(sizeof(CARSFX_RoadNoise) == 0x80, "PC CARSFX_RoadNoise size");
static_assert(__alignof(CARSFX_RoadNoise) == 4, "PC CARSFX_RoadNoise alignment");
static_assert(offsetof(CARSFX_RoadNoise, m_pWheelCtl) == 0x28, "PC CARSFX_RoadNoise m_pWheelCtl offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pLeftWheelPos) == 0x2c, "PC CARSFX_RoadNoise m_pLeftWheelPos offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pRightWheelPos) == 0x30, "PC CARSFX_RoadNoise m_pRightWheelPos offset");
static_assert(offsetof(CARSFX_RoadNoise, m_eDriverType) == 0x34, "PC CARSFX_RoadNoise m_eDriverType offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pWetRoad) == 0x38, "PC CARSFX_RoadNoise m_pWetRoad offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pRoadNoiseControl) == 0x40, "PC CARSFX_RoadNoise m_pRoadNoiseControl offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pStitchLoopControl) == 0x48, "PC CARSFX_RoadNoise m_pStitchLoopControl offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pTransition) == 0x50, "PC CARSFX_RoadNoise m_pTransition offset");
static_assert(offsetof(CARSFX_RoadNoise, m_pStitchTransition) == 0x58, "PC CARSFX_RoadNoise m_pStitchTransition offset");
static_assert(offsetof(CARSFX_RoadNoise, TransitionVol) == 0x60, "PC CARSFX_RoadNoise TransitionVol offset");
static_assert(offsetof(CARSFX_RoadNoise, LoopID) == 0x68, "PC CARSFX_RoadNoise LoopID offset");
static_assert(offsetof(CARSFX_RoadNoise, m_nRTRoadNoiseVol) == 0x70, "PC CARSFX_RoadNoise m_nRTRoadNoiseVol offset");
static_assert(offsetof(CARSFX_RoadNoise, m_nLTRoadNoiseVol) == 0x74, "PC CARSFX_RoadNoise m_nLTRoadNoiseVol offset");
static_assert(offsetof(CARSFX_RoadNoise, m_nRTRoadNoisePitch) == 0x78, "PC CARSFX_RoadNoise m_nRTRoadNoisePitch offset");
static_assert(offsetof(CARSFX_RoadNoise, m_nLTRoadNoisePitch) == 0x7c, "PC CARSFX_RoadNoise m_nLTRoadNoisePitch offset");
