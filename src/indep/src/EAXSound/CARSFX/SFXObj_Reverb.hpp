#pragma once
#include "../../../../pc/src/Audio/SndRuntime.hpp"

class SFXCTL_Tunnel;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    // Original named declaration subset; complete derived ABI remains open.
    SFXCTL_Tunnel* m_pTunnelCtl;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static Snd::GlobalFxProcessor* m_pFXEditModule[2];
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    static char* m_pFXEditPatch[12];
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void* m_EchoBuffer;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX() ;
    struct ReverbStructure {
        void* Alloc;
        int Size;
        // Field-only implicit construction: native global storage is BSS,
        // with no constructor/registration effects. Do not add a Clear call.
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

static_assert(sizeof(SFXObj_Reverb) == 0x2c, "PC SFXObj_Reverb size");
static_assert(__alignof(SFXObj_Reverb) == 4, "PC SFXObj_Reverb alignment");
static_assert(offsetof(SFXObj_Reverb, m_pTunnelCtl) == 0x28, "PC SFXObj_Reverb m_pTunnelCtl offset");

// PC 004DEDE6; R24 independent native audit in evidence.
inline void SFXObj_Reverb::ReverbStructure::Clear()
{
    Alloc = 0;
    Size = 0;
}
