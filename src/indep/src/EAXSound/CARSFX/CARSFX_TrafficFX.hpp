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

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

    void Destroy();
public:

    void Detach();
public:

public:

    void InitEngine();
public:

    void InitSFX();
public:

    void ProcessUpdate();
public:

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

    virtual void StartHonkHorn();
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

    virtual void StopHonkHorn();
public:

    virtual bool IsHonking();
public:

public:

    void UpdateMixerOutputs();
public:

    void CSIS_UpdateHOnk();
public:

    void ProcessUpdate();
public:

public:

public:

public:

    void EndCarHonk();
public:

public:

public:

    void CSIS_EndHonk();
public:

    void Destroy();
public:

    void Detach();
public:

public:

public:

public:

public:

public:

    bool IsPlayerCarInRange(int nplayer);
public:

    void CSIS_BeginHonk(int ID);
public:

    void UpdateParams(float t);
public:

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

public:

    void Destroy();
public:

    void Detach();
public:

    virtual bool IsPlayerCarInRadius();
public:

    virtual eDRIVE_BY_TYPE GetWooshSample();
public:

public:

    void UpdateParams(float t);
public:

    float GetPlayerSpeedRelativeToUs();
public:

    void ProcessUpdate();
public:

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

inline CARSFX_TrafficWoosh::CARSFX_TrafficWoosh()
{
    m_DriveByWoosh=0;
    tSinceLastWoosh=-10.0f;
}
