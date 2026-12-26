#pragma once
#include "../../../../pc/src/Audio/SndRuntime.hpp"

class SFXCTL_Tunnel;
#include "../SFX_base.hpp"

class SFXObj_Reverb : public CARSFX
{
public:
    SFXObj_Reverb();
    virtual ~SFXObj_Reverb();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

    SFXCTL_Tunnel* m_pTunnelCtl;
public:

    void AttachController(SFXCTL* psfxctl);
public:

    static Snd::GlobalFxProcessor* m_pFXEditModule[2];
public:

    void SetupSFX(CSTATE_Base* state);
public:

    void Destroy();
public:

    static char* m_pFXEditPatch[12];
public:

    void SetupLoadData();
public:

    static void* m_EchoBuffer;
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    void InitSFX() ;
    struct ReverbStructure {
        void* Alloc;
        int Size;

        void Clear();
    };
    static ReverbStructure m_EchoAllocs[4];
    static void* m_UnusedBuffer;
    static bool bUnavailable;
    static void* AllocReverbBuffer(char* name, int size);
    static bool FreeReverbBuffer(void* ptr);
};

inline SndBase::TypeInfo* SFXObj_Reverb::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline void SFXObj_Reverb::ReverbStructure::Clear()
{
    Alloc = 0;
    Size = 0;
}
