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

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_EngineBase : public CARSFX
{
public:
    CARSFX_EngineBase();
    virtual ~CARSFX_EngineBase();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void InitializeEngine();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void SetEngineParams();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void Debug();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Complete original instance storage in audited PC order.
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
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    int GetController(int index);
public:
    // Original named declaration subset; complete derived ABI remains open.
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
    void StartupGinsu();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void SetGinsuParams() = 0;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitializeEngine();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetEngineParams();
public:
    // Complete original storage, native Ginsu layout.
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
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetEngineParams();
public:
    // Complete original instance storage in audited PC order.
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
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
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
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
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

static_assert(sizeof(CARSFX_EngineBase) == 0x40, "PC CARSFX_EngineBase size");
static_assert(__alignof(CARSFX_EngineBase) == 4, "PC CARSFX_EngineBase alignment");
static_assert(offsetof(CARSFX_EngineBase, m_pcsisCarCtrl) == 0x28, "PC CARSFX_EngineBase m_pcsisCarCtrl offset");
static_assert(offsetof(CARSFX_EngineBase, SPU_or_EE) == 0x2c, "PC CARSFX_EngineBase SPU_or_EE offset");
static_assert(offsetof(CARSFX_EngineBase, m_pTranny) == 0x30, "PC CARSFX_EngineBase m_pTranny offset");
static_assert(offsetof(CARSFX_EngineBase, m_p3DCarPosCtl) == 0x34, "PC CARSFX_EngineBase m_p3DCarPosCtl offset");
static_assert(offsetof(CARSFX_EngineBase, m_pEngineCtl) == 0x38, "PC CARSFX_EngineBase m_pEngineCtl offset");
static_assert(offsetof(CARSFX_EngineBase, PitchMultipli) == 0x3c, "PC CARSFX_EngineBase PitchMultipli offset");

static_assert(sizeof(CARSFX_AEMSEngine) == 0x44, "PC CARSFX_AEMSEngine size");
static_assert(__alignof(CARSFX_AEMSEngine) == 4, "PC CARSFX_AEMSEngine alignment");
static_assert(offsetof(CARSFX_AEMSEngine, m_iAIPitchOffset) == 0x40, "PC CARSFX_AEMSEngine m_iAIPitchOffset offset");

static_assert(sizeof(CARSFX_GinsuEngine) == 0x90, "PC CARSFX_GinsuEngine size");
#if defined(_MSC_VER) && _MSC_VER == 1310
// The abstract class inherits the alignment of EngineBase and cannot
// exceed that of either concrete subclass in this hierarchy.
static_assert(__alignof(CARSFX_EngineBase) == 4 &&
              __alignof(CARSFX_SingleGinsuEng) == 4 &&
              __alignof(CARSFX_DualGinsuEng) == 4, "Ginsu engine alignment bounds");
#else
static_assert(__alignof(CARSFX_GinsuEngine) == 4, "PC CARSFX_GinsuEngine alignment");
#endif

static_assert(sizeof(CARSFX_SingleGinsuEng) == 0x90, "PC CARSFX_SingleGinsuEng size");
static_assert(__alignof(CARSFX_SingleGinsuEng) == 4, "PC CARSFX_SingleGinsuEng alignment");

static_assert(sizeof(CARSFX_DualGinsuEng) == 0x90, "PC CARSFX_DualGinsuEng size");
static_assert(__alignof(CARSFX_DualGinsuEng) == 4, "PC CARSFX_DualGinsuEng alignment");
static_assert(offsetof(CARSFX_GinsuEngine, m_pHybridEngCtl) == 0x40, "PC Ginsu m_pHybridEngCtl offset");
static_assert(offsetof(CARSFX_GinsuEngine, m_pTunnelCtl) == 0x44, "PC Ginsu m_pTunnelCtl offset");
static_assert(offsetof(CARSFX_GinsuEngine, m_pShiftingCtl) == 0x48, "PC Ginsu m_pShiftingCtl offset");
static_assert(offsetof(CARSFX_GinsuEngine, GinsuInitialized) == 0x4c, "PC Ginsu GinsuInitialized offset");
static_assert(offsetof(CARSFX_GinsuEngine, InitCnt) == 0x50, "PC Ginsu InitCnt offset");
static_assert(offsetof(CARSFX_GinsuEngine, m_GinsuData) == 0x54, "PC Ginsu m_GinsuData offset");
static_assert(offsetof(CARSFX_GinsuEngine, m_GinsuRPM) == 0x84, "PC Ginsu m_GinsuRPM offset");
static_assert(offsetof(CARSFX_GinsuEngine, m_GinsuAccelVol) == 0x88, "PC Ginsu m_GinsuAccelVol offset");
static_assert(offsetof(CARSFX_GinsuEngine, m_GinsuDecelVol) == 0x8c, "PC Ginsu m_GinsuDecelVol offset");
static_assert(sizeof(CARSFX_GinsuEngine::stGinsuData) == 0x18, "PC Ginsu member stride");
