#pragma once
#include "../SND_GEN/ENGINES_AEMS2.h"
#include "../eaxcar.hpp"
namespace Csis { class CAR_Sputter; }
namespace Csis { class CAR_SputOutput; }
class SFXCTL_3DCarPos;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_SparkChatter : public CARSFX
{
public:
    CARSFX_SparkChatter();
    virtual ~CARSFX_SparkChatter();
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    struct SparkChatOutputInstance {
        SparkChatOutputInstance();
        CARSFX_SparkChatter* m_pThis;
        Csis::ClassConstructorClient CreateClient;
        Csis::MemberDataClient UpdateClient;
        Csis::ClassDestructorClient DestroyClient;
    };
    static void SparkChatCreateCallBack(Csis::Class*,Csis::Parameter*,void*);
    static void SparkChatUpdateCallBack(Csis::Parameter*,void*);
    static void SparkChatDestroyCallBack(Csis::Class*,void*);
    void ReceiveSparkChatterInputs(Csis::CAR_SputOutputStruct*);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original/native storage, including previously registered PC-only fields.
    SFXCTL_Shifting* m_pShiftingCTL;
    Csis::CAR_Sputter* m_pSparkChatterControl;
    Csis::CAR_SputOutput* m_pSparkChatterOutput;
    Attrib::Gen::engineaudio* m_pSweetnersData;
    SparkChatOutputInstance SparkChatOutputClients;
    int BlipVol;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
};


inline CARSFX_SparkChatter::SparkChatOutputInstance::SparkChatOutputInstance()
{
    m_pThis=0;
}


inline SndBase::TypeInfo* CARSFX_SparkChatter::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(CARSFX_SparkChatter) == 0x74, "PC CARSFX_SparkChatter size");
static_assert(__alignof(CARSFX_SparkChatter) == 4, "PC CARSFX_SparkChatter alignment");
static_assert(offsetof(CARSFX_SparkChatter, m_pShiftingCTL) == 0x28, "PC CARSFX_SparkChatter m_pShiftingCTL offset");
static_assert(offsetof(CARSFX_SparkChatter, m_pSparkChatterControl) == 0x2c, "PC CARSFX_SparkChatter m_pSparkChatterControl offset");
static_assert(offsetof(CARSFX_SparkChatter, m_pSparkChatterOutput) == 0x30, "PC CARSFX_SparkChatter m_pSparkChatterOutput offset");
static_assert(offsetof(CARSFX_SparkChatter, m_pSweetnersData) == 0x34, "PC CARSFX_SparkChatter m_pSweetnersData offset");
static_assert(offsetof(CARSFX_SparkChatter, SparkChatOutputClients) == 0x38, "PC CARSFX_SparkChatter SparkChatOutputClients offset");
static_assert(offsetof(CARSFX_SparkChatter, BlipVol) == 0x6c, "PC CARSFX_SparkChatter BlipVol offset");
static_assert(offsetof(CARSFX_SparkChatter, m_p3DCarPosCtl) == 0x70, "PC CARSFX_SparkChatter m_p3DCarPosCtl offset");

static_assert(sizeof(CARSFX_SparkChatter::SparkChatOutputInstance) == 0x34, "PC value member CARSFX_SparkChatter::SparkChatOutputInstance size");

static_assert(sizeof(Csis::ClassConstructorClient) == 0x10, "PC value member Csis::ClassConstructorClient size");

static_assert(sizeof(Csis::MemberDataClient) == 0x10, "PC value member Csis::MemberDataClient size");

static_assert(sizeof(Csis::ClassDestructorClient) == 0x10, "PC value member Csis::ClassDestructorClient size");
