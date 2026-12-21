#pragma once
#include "../../misc/mwattribusertypes.h"
#include "../EAXSndUtil.h"
#include "../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
class cStichWrapper;
namespace Csis { class FX_TRAFFIC; }
namespace Csis { class ENV_STATIC; }
class SFXCTL_3DCarPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_TrafficEngine : public CARSFX
{
public:
    CARSFX_TrafficEngine();
    virtual ~CARSFX_TrafficEngine();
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
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitEngine();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    Csis::FX_TRAFFIC* m_pcsisTranfficEng;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    int refCnt;
    unsigned char EngTypeID;
};

class CARSFX_TrafficHorn : public CARSFX
{
public:
    CARSFX_TrafficHorn();
    virtual ~CARSFX_TrafficHorn();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void StartHonkHorn();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void StopHonkHorn();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual bool IsHonking();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void CSIS_UpdateHOnk();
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
    void EndCarHonk();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void CSIS_EndHonk();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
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
    bool IsPlayerCarInRange(int nplayer);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void CSIS_BeginHonk(int ID);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Complete original instance storage in audited PC order.
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    Csis::ENV_STATIC* m_HornSound;
    float HornDuration;
    float tHornBegin;
    float tSinceLastHorn;
    bool AIPlayingHonk;
    bool SND_PlayingHonk;
    bool ShouldHonk;
    float tSinceLastAttemptedToHonk;
    int refCnt;
    cInterpLine HonkFadeOut;
    bool IsEndingHonk;
    EAX_CarState* pClosestCar;
};

class CARSFX_TrafficWoosh : public CARSFX
{
public:
    CARSFX_TrafficWoosh();
    virtual ~CARSFX_TrafficWoosh();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual bool IsPlayerCarInRadius();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual eDRIVE_BY_TYPE GetWooshSample();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    float GetPlayerSpeedRelativeToUs();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    cStichWrapper* m_DriveByWoosh;
    float tSinceLastWoosh;
};

class SFXCTL_3DTrafficPos : public SFXCTL_3DCarPos
{
public:


    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class CARSFX_TruckHorn : public CARSFX_TrafficHorn
{
public:


    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index ) 
    {
        return -1;
    }
protected:
    static TypeInfo s_TypeInfo;
public:
    // Complete original instance storage in audited PC order.

};


inline SndBase::TypeInfo* CARSFX_TrafficEngine::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* CARSFX_TrafficHorn::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* CARSFX_TrafficWoosh::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* CARSFX_TruckHorn::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_3DTrafficPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

// SFXCTL_3DTrafficPos: original implicit constructor/destructor are generated by C++;
// neither receives authored source credit. Native bodies only delegate to the base.

static_assert(sizeof(SFXCTL_3DTrafficPos) == 0x5c, "PC SFXCTL_3DTrafficPos size");
static_assert(__alignof(SFXCTL_3DTrafficPos) == 4, "PC SFXCTL_3DTrafficPos alignment");

static_assert(sizeof(CARSFX_TrafficEngine) == 0x38, "PC CARSFX_TrafficEngine size");
static_assert(__alignof(CARSFX_TrafficEngine) == 4, "PC CARSFX_TrafficEngine alignment");
static_assert(offsetof(CARSFX_TrafficEngine, m_pcsisTranfficEng) == 0x28, "PC CARSFX_TrafficEngine m_pcsisTranfficEng offset");
static_assert(offsetof(CARSFX_TrafficEngine, m_p3DCarPosCtl) == 0x2c, "PC CARSFX_TrafficEngine m_p3DCarPosCtl offset");
static_assert(offsetof(CARSFX_TrafficEngine, refCnt) == 0x30, "PC CARSFX_TrafficEngine refCnt offset");
static_assert(offsetof(CARSFX_TrafficEngine, EngTypeID) == 0x34, "PC CARSFX_TrafficEngine EngTypeID offset");

static_assert(sizeof(CARSFX_TrafficWoosh) == 0x30, "PC CARSFX_TrafficWoosh size");
static_assert(__alignof(CARSFX_TrafficWoosh) == 4, "PC CARSFX_TrafficWoosh alignment");
static_assert(offsetof(CARSFX_TrafficWoosh, m_DriveByWoosh) == 0x28, "PC CARSFX_TrafficWoosh m_DriveByWoosh offset");
static_assert(offsetof(CARSFX_TrafficWoosh, tSinceLastWoosh) == 0x2c, "PC CARSFX_TrafficWoosh tSinceLastWoosh offset");

static_assert(sizeof(CARSFX_TrafficHorn) == 0x6c, "PC CARSFX_TrafficHorn size");
static_assert(__alignof(CARSFX_TrafficHorn) == 4, "PC CARSFX_TrafficHorn alignment");
static_assert(offsetof(CARSFX_TrafficHorn, m_p3DCarPosCtl) == 0x28, "PC CARSFX_TrafficHorn m_p3DCarPosCtl offset");
static_assert(offsetof(CARSFX_TrafficHorn, m_HornSound) == 0x2c, "PC CARSFX_TrafficHorn m_HornSound offset");
static_assert(offsetof(CARSFX_TrafficHorn, HornDuration) == 0x30, "PC CARSFX_TrafficHorn HornDuration offset");
static_assert(offsetof(CARSFX_TrafficHorn, tHornBegin) == 0x34, "PC CARSFX_TrafficHorn tHornBegin offset");
static_assert(offsetof(CARSFX_TrafficHorn, tSinceLastHorn) == 0x38, "PC CARSFX_TrafficHorn tSinceLastHorn offset");
static_assert(offsetof(CARSFX_TrafficHorn, AIPlayingHonk) == 0x3c, "PC CARSFX_TrafficHorn AIPlayingHonk offset");
static_assert(offsetof(CARSFX_TrafficHorn, SND_PlayingHonk) == 0x3d, "PC CARSFX_TrafficHorn SND_PlayingHonk offset");
static_assert(offsetof(CARSFX_TrafficHorn, ShouldHonk) == 0x3e, "PC CARSFX_TrafficHorn ShouldHonk offset");
static_assert(offsetof(CARSFX_TrafficHorn, tSinceLastAttemptedToHonk) == 0x40, "PC CARSFX_TrafficHorn tSinceLastAttemptedToHonk offset");
static_assert(offsetof(CARSFX_TrafficHorn, refCnt) == 0x44, "PC CARSFX_TrafficHorn refCnt offset");
static_assert(offsetof(CARSFX_TrafficHorn, HonkFadeOut) == 0x48, "PC CARSFX_TrafficHorn HonkFadeOut offset");
static_assert(offsetof(CARSFX_TrafficHorn, IsEndingHonk) == 0x64, "PC CARSFX_TrafficHorn IsEndingHonk offset");
static_assert(offsetof(CARSFX_TrafficHorn, pClosestCar) == 0x68, "PC CARSFX_TrafficHorn pClosestCar offset");

static_assert(sizeof(CARSFX_TruckHorn) == 0x6c, "PC CARSFX_TruckHorn size");
static_assert(__alignof(CARSFX_TruckHorn) == 4, "PC CARSFX_TruckHorn alignment");

// CARSFX_TruckHorn special members are original implicit compiler behavior; zero authored credit.


inline CARSFX_TrafficWoosh::CARSFX_TrafficWoosh()
{
    m_DriveByWoosh=0;
    tSinceLastWoosh=-10.0f;
}
