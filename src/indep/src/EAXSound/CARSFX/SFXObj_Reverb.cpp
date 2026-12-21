extern "C" void SNDSYS_service();
#include "../AudioMemoryManager.hpp"
#include "../EAXSound.hpp"
#include "../EAXAemsManager.h"
#include "../ug/SndDataParams.hpp"
#include "../States/STATE_Base.hpp"
#include "../sfxctl/SFXCTL_Tunnel.hpp"
#include "../carsfx/SFXObj_Reverb.hpp"



// PC TypeInfo 0x8efc80; all four original fields traced.
#pragma data_seg(push, ".data$41$A")
SndBase::TypeInfo SFXObj_Reverb::s_TypeInfo = {static_cast<int>(0x20100u), const_cast<char*>("SFXObj_Reverb"), &SndBase::s_TypeInfo, &SFXObj_Reverb::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXObj_Reverb::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_Reverb::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_Reverb::GetController(int index)
{
    return index == 0 ? 6 : -1;
}


void SFXObj_Reverb::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 6: m_pTunnelCtl = static_cast<SFXCTL_Tunnel*>(control); break;
    }
}

#pragma bss_seg(push, ".bss$686")
Snd::GlobalFxProcessor* SFXObj_Reverb::m_pFXEditModule[2];
#pragma bss_seg(pop)

// Original8-byte record23403, four native slots00914A5C..00914A7C.
// No CRT stores or registrations touch this BSS array before ordinary callers.
SFXObj_Reverb::ReverbStructure SFXObj_Reverb::m_EchoAllocs[4];
static_assert(sizeof(SFXObj_Reverb::ReverbStructure)==8,"Native echo allocation record");


void SFXObj_Reverb::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    if (m_pStateBase->m_InstNum == 0) {
        m_pFXEditModule[0] = 0;
        m_pFXEditModule[1] = 0;
    }
}


SFXObj_Reverb::~SFXObj_Reverb()
{
    Destroy();
}

#pragma bss_seg(push, ".bss$685")
char* SFXObj_Reverb::m_pFXEditPatch[12];
#pragma bss_seg(pop)


SFXObj_Reverb::SFXObj_Reverb()
{
    for (int index=0; index<12; ++index) m_pFXEditPatch[index]=0;
}

char* csfxedit[12] = {
    const_cast<char*>("City_Dense.fx"),
    const_cast<char*>("Alley.fx"),
    const_cast<char*>("City_Open.fx"),
    const_cast<char*>("Garage.fx"),
    const_cast<char*>("Garage_sml.fx"),
    const_cast<char*>("Simple_Tunnel.fx"),
    const_cast<char*>("Simple_Tunnel_Sml.fx"),
    const_cast<char*>("Hills_Close.fx"),
    const_cast<char*>("Hills.fx"),
    const_cast<char*>("City_Open.fx"),
    const_cast<char*>("City_Dense.fx"),
    const_cast<char*>("Alley.fx")
};


void SFXObj_Reverb::SetupLoadData()
{
    for (int index=0; index<12; ++index)
        LoadAsset(Attrib::StringKey(csfxedit[index]),SNDPATH_FXEDIT,SDT_GENERIC_DATA,eBANK_SLOT_NONE,true);
}

#pragma bss_seg(push, ".bss$689")
void* SFXObj_Reverb::m_EchoBuffer;
#pragma bss_seg(pop)
void* SFXObj_Reverb::m_UnusedBuffer;
#pragma data_seg(push, ".data$133")
bool SFXObj_Reverb::bUnavailable = true;
#pragma data_seg(pop)


void SFXObj_Reverb::UpdateParams(float t )
{
    if (!IsEnabled() || !m_pTunnelCtl->m_IsLeadCar) return;
    eSndGameMode mode=g_pEAXSound->GetSndGameMode();
    if (mode==static_cast<eSndGameMode>(1) || mode==static_cast<eSndGameMode>(8)) return;
    int* input = GetInputBlockPtr();
    int volume = input ? (*input & 0x7fff) : 0;
    m_pTunnelCtl->m_AEMSWetVol=(m_pTunnelCtl->m_AEMSWetVol*volume)>>15;
    m_pTunnelCtl->m_GinsuWetVol=(m_pTunnelCtl->m_GinsuWetVol*volume)>>15;
}


void SFXObj_Reverb::ProcessUpdate()
{
    if (!IsEnabled() || !m_pTunnelCtl->m_IsLeadCar) return;
    eSndGameMode mode=g_pEAXSound->GetSndGameMode();
    if (mode==static_cast<eSndGameMode>(1) || mode==static_cast<eSndGameMode>(8)) return;
    if (m_pTunnelCtl->IsReadyForSwitch() && m_pFXEditModule[0]) {
        SNDSYS_service();
        m_pFXEditModule[0]->Reset();
        m_pFXEditModule[0]->SetCustom(m_pFXEditPatch[m_pTunnelCtl->m_ReverbType]);
    }
}


void SFXObj_Reverb::Destroy()
{
    if (m_pFXEditModule[0]) { m_pFXEditModule[0]->Release(); m_pFXEditModule[0]=0; }
    if (m_pFXEditModule[1]) { m_pFXEditModule[1]->Release(); m_pFXEditModule[1]=0; }
    for (int index=0; index<12; ++index) m_pFXEditPatch[index]=0;
    if (m_EchoBuffer) { gAudioMemoryManager.FreeMemory(m_EchoBuffer); m_EchoBuffer=0; }
}


SndBase* SFXObj_Reverb::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) SFXObj_Reverb;
    return new (s_TypeInfo.typeName, true) SFXObj_Reverb;
}

// PC 004DECC0; R24 independent native audit in evidence.
void* SFXObj_Reverb::AllocReverbBuffer(char* name , int size)
{
    if (!m_EchoBuffer || bUnavailable) return 0;
    unsigned long unalignedaddr = reinterpret_cast<unsigned long>(m_UnusedBuffer);
    if (static_cast<int>(unalignedaddr - reinterpret_cast<unsigned long>(m_EchoBuffer)
                         + static_cast<unsigned long>(size)) > 0xa000) return 0;
    int index = -1;
    for (int n = 0; n < 4 && index == -1; ++n) {
        if (!m_EchoAllocs[n].Alloc) index = n;
    }
    if (index == -1) return 0;
    unalignedaddr = (unalignedaddr + 15u) & ~15u;
    m_EchoAllocs[index].Size = size;
    m_UnusedBuffer = reinterpret_cast<void*>(unalignedaddr + static_cast<unsigned long>(size));
    m_EchoAllocs[index].Alloc = reinterpret_cast<void*>(unalignedaddr);
    return reinterpret_cast<void*>(unalignedaddr);
}

// PC 004DED50; R24 independent native audit in evidence.
bool SFXObj_Reverb::FreeReverbBuffer(void* ptr)
{
    int index = -1;
    bool OtherAllocsStillExists = false;
    bool FoundAlloc = false;
    for (int n = 0; n < 4; ++n) {
        if (m_EchoAllocs[n].Alloc == ptr) {
            index = n;
            FoundAlloc = true;
        } else if (m_EchoAllocs[n].Alloc) {
            OtherAllocsStillExists = true;
        }
    }
    if (!FoundAlloc) return false;
    if (OtherAllocsStillExists) bUnavailable = true;
    else {
        bUnavailable = false;
        m_UnusedBuffer = m_EchoBuffer;
    }
    m_EchoAllocs[index].Clear();
    return true;
}

// PC 004DEAB0; R24 independent native audit in evidence.
void SFXObj_Reverb::InitSFX()
{
    SndBase::InitSFX();
    for (int n = 0; n < 12; ++n) {
        int index = gAEMSMgr.IsAssetLoaded(Attrib::StringKey(csfxedit[n]));
        if (index < 0) {
            Disable();
            return;
        }
        m_pFXEditPatch[n] = static_cast<char*>(g_SndAssetList[index].pmem);
    }
    Enable();
    if (g_pEAXSound->GetSndGameMode() == static_cast<eSndGameMode>(1)) {
        if (m_pFXEditModule[0]) {
            m_pFXEditModule[0]->Release();
            m_pFXEditModule[0] = 0;
        }
        Snd::GlobalFxProcessor::CreateInstance(Snd::DEVICE_MAIN, 0, &m_pFXEditModule[0]);
        m_pFXEditModule[0]->SetCustom(m_pFXEditPatch[3]);
        return;
    }
    if (m_pFXEditModule[0]) {
        m_pFXEditModule[0]->Release();
        m_pFXEditModule[0] = 0;
    }
    Snd::GlobalFxProcessor::CreateInstance(Snd::DEVICE_MAIN, 0, &m_pFXEditModule[0]);
    m_pFXEditModule[0]->SetCustom(m_pFXEditPatch[8]);
    m_pTunnelCtl->SetCurrentReverbType(static_cast<eREVERBFX>(8), 0);
}
