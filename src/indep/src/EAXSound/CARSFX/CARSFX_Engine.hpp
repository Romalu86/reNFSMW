#pragma once
class GinsuSynthData;
class GinsuSynthesis;
namespace Csis { class CAR_TRANNY; }
namespace Csis { class CAR; }
class SFXCTL_Tunnel;
class SFXCTL_HybridMotor;
class SFXCTL_Shifting;
class SFXCTL_3DCarPos;
class SFXCTL_Engine;
#include "../SFX_base.hpp"

class CARSFX_EngineBase : public CARSFX
{
public:
    CARSFX_EngineBase();
    virtual ~CARSFX_EngineBase();
public:

    virtual void InitializeEngine();
public:

    virtual void SetEngineParams();
public:

    virtual void Debug();
public:

    void Destroy();
public:

    void UpdateParams(float t);
public:

    void SetupSFX(CSTATE_Base* state);
public:

    void InitSFX();
public:

public:

public:

    void ProcessUpdate();
public:

public:

public:

    void Detach();
public:

public:

public:

    Csis::CAR* m_pcsisCarCtrl;
    int SPU_or_EE;
    Csis::CAR_TRANNY* m_pTranny;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    SFXCTL_Engine* m_pEngineCtl;
    float PitchMultipli;
};

class CARSFX_GinsuEngine : public CARSFX_EngineBase
{
public:
    CARSFX_GinsuEngine();
    virtual ~CARSFX_GinsuEngine();
    void Detach();
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

    void InitSFX();
public:

    int GetController(int index);
public:

    struct stGinsuData {
        GinsuSynthData* mSynthData;
        GinsuSynthesis* mSynth;
        void* mSynthBlock;
        float mMaxFrequency;
        float mMinFrequency;
        int mSNDhandle;
        stGinsuData();
    };
public:

public:

public:

public:

public:

public:

public:

    void StartupGinsu();
public:

    virtual void SetGinsuParams() = 0;
public:

    void InitializeEngine();
public:

    void SetEngineParams();
public:

    SFXCTL_HybridMotor* m_pHybridEngCtl;
    SFXCTL_Tunnel* m_pTunnelCtl;
    SFXCTL_Shifting* m_pShiftingCtl;
    bool GinsuInitialized;
    int InitCnt;
    stGinsuData m_GinsuData[2];
    float m_GinsuRPM;
    int m_GinsuAccelVol;
    int m_GinsuDecelVol;
};

class CARSFX_AEMSEngine : public CARSFX_EngineBase
{
public:
    CARSFX_AEMSEngine();
    virtual ~CARSFX_AEMSEngine();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void UpdateParams(float t) ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

    void AttachController(SFXCTL* psfxctl);
public:

    void SetupLoadData();
public:

public:

    void InitSFX();
public:

    void SetEngineParams();
public:

    int m_iAIPitchOffset;
};

class CARSFX_SingleGinsuEng : public CARSFX_GinsuEngine
{
public:
    CARSFX_SingleGinsuEng();
    virtual ~CARSFX_SingleGinsuEng();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupLoadData();
public:

    void SetGinsuParams();
};

class CARSFX_DualGinsuEng : public CARSFX_GinsuEngine
{
public:
    CARSFX_DualGinsuEng();
    virtual ~CARSFX_DualGinsuEng();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupLoadData();
public:

    void SetGinsuParams();
};

inline void CARSFX_EngineBase::Debug()
{

}

inline CARSFX_GinsuEngine::stGinsuData::stGinsuData()
{
    mSynthData=0;
    mSynth=0;
    mSynthBlock=0;
    mMaxFrequency=0.0f;
    mMinFrequency=0.0f;
    mSNDhandle=-1;
}

inline SndBase::TypeInfo* CARSFX_SingleGinsuEng::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* CARSFX_DualGinsuEng::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* CARSFX_AEMSEngine::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
