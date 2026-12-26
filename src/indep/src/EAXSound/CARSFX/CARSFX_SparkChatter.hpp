#pragma once
#include "../SND_GEN/ENGINES_AEMS2.h"
#include "../eaxcar.hpp"
namespace Csis { class CAR_Sputter; }
namespace Csis { class CAR_SputOutput; }
class SFXCTL_3DCarPos;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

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

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

    void Destroy();
public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void UpdateMixerOutputs();
public:

    void SetupLoadData();
public:

    void UpdateParams(float t);
public:

    struct SparkChatOutputInstance {
        SparkChatOutputInstance();
        CARSFX_SparkChatter* m_pThis;
        Csis::ClassConstructorClient CreateClient;
        Csis::MemberDataClient UpdateClient;
        Csis::ClassDestructorClient DestroyClient;
    };
    static void SparkChatCreateCallBack(Csis::Class* pSparkChatClass,Csis::Parameter* pParameters,void* pClientData);
    static void SparkChatUpdateCallBack(Csis::Parameter* pParameters,void* pClientData);
    static void SparkChatDestroyCallBack(Csis::Class* pSparkChatClass,void* pClientData);
    void ReceiveSparkChatterInputs(Csis::CAR_SputOutputStruct* pInputs);
public:

    void InitSFX();
public:

    void ProcessUpdate();
public:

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
