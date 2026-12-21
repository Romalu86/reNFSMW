#include "../../../pc/src/Audio/SndRuntime.hpp"
#include "../misc/bFile.hpp"
#include "../Camera/ICE/ICEManager.hpp"
extern int IsSoundEnabled;
#include "../../bware/inc/bware.hpp"
#include "SND_GEN/FE_AEMS.h"
#include "EAXSound.hpp"
#include "../generated/attribsys/classes/audiosystem.h"
#include "../misc/QueuedFile.hpp"
#include "../world/TrackStreamer.hpp"
#include "AudioMemoryManager.hpp"
#include "EAXAemsManager.h"
#include "SND_GEN/MAIN_AEMS.h"
#include "SND_GEN/ENGINES_AEMS2.h"
#include "SND_GEN/ENVIRO_AEMS.h"
#include "SND_GEN/TURBO.h"
#include "SND_GEN/COP_SIREN_AEMS.h"
#include "SND_GEN/STITCH_AEMS.h"
#include "../misc/Joylog.hpp"
#include <cstdint>


bool EAXAemsManager::AreResourceLoadsPending()
{
    return m_pCurLoadSDLP != 0 || mPcPendingAsyncResolveCount != 0 || m_IsWaitingForFileCB ||
        m_nCurLoadedBankIndex < m_nEndOfList - 1;
}

#pragma bss_seg(push, ".bss$W88")
int EAXAemsManager::m_RequiredSlots[4];
#pragma bss_seg(pop)
const int EAXAemsManager::m_SlotSizes[4][2] = {{0,160000},{0,140000},{0,0},{0,0}};
int DISABLE_SLOT_LOADING = 0;
char* g_DataPaths[13] = {
    const_cast<char*>("sound\\"), const_cast<char*>("sound\\Engine\\"),
    const_cast<char*>("sound\\evt_sys\\"), const_cast<char*>("sound\\FE\\"),
    const_cast<char*>("sound\\Global\\"), const_cast<char*>("sound\\IG_Global\\"),
    const_cast<char*>("sound\\NOS\\"), const_cast<char*>("sound\\PFData\\"),
    const_cast<char*>("sound\\Skids\\"), const_cast<char*>("sound\\Speech\\"),
    const_cast<char*>("sound\\Turbo\\"), const_cast<char*>("sound\\Shifting\\"),
    const_cast<char*>("sound\\FXEdit\\")
};

// Original SND SDK declaration; the seven-argument PC call is0081B065.
extern "C" int SNDAEMS_asyncloadmodulebank(const char* moduleBankFileName,
    int moduleBankFileOffset, const char* streamFileName, int streamFileOffset,
    void* pMem, int memSize, void* (*mallocCb)(int));

// PC 004CFFA0..004D0217. Preserve every emitted allocation branch, including
// the branches normally excluded by the preceding PC memory-location store.
int EAXAemsManager::InitiateLoad()
{
    bStrCat(m_csTemp1, g_DataPaths[m_pCurLoadSDLP->AssetDescription.DataPath],
        m_pCurLoadSDLP->AssetDescription.FileName.GetString());
    m_pCurLoadSDLP->nSize = bFileSize(m_csTemp1);
    if (m_pCurLoadSDLP->nSize <= 0)
        return -1;
    if (m_pCurLoadSDLP->AssetDescription.eDataType != SDT_GENERIC_DATA)
        m_pCurLoadSDLP->AssetDescription.eDataType = SDT_AEMS_AUDIOMEM;
    m_pCurLoadSDLP->MemLocation = TMP_ALLOC_AUDIO;

    QueuedFileParams queued_file_params;
    queued_file_params.Priority = static_cast<int>(
        static_cast<unsigned int>(QueuedFileDefaultPriority) - 2u);
    queued_file_params.BlockSize = 0x07FFFFFF;
    queued_file_params.Compressed = false;
    queued_file_params.UncompressedSize = 0;
    switch (m_pCurLoadSDLP->MemLocation) {
    case TMP_ALLOC_MAIN: {
        const int size = m_pCurLoadSDLP->nSize;
        if (bLargestMalloc(0) < size)
            return -2;
        m_pCurLoadSDLP->pmem = bMalloc(size, 0x1040);
        AddQueuedFile(m_pCurLoadSDLP->pmem, m_csTemp1, 0, m_pCurLoadSDLP->nSize,
            &DataLoadCB, static_cast<int>(reinterpret_cast<std::uintptr_t>(m_pCurLoadSDLP)),
            &queued_file_params);
        m_IsWaitingForFileCB = true;
        break;
    }
    case TMP_ALLOC_TRACKSTREAMER:
        if (!TheTrackStreamer.GetMemoryPoolSize())
            return -3;
        m_pCurLoadSDLP->pmem = TheTrackStreamer.AllocateUserMemory(m_pCurLoadSDLP->nSize,
            m_pCurLoadSDLP->AssetDescription.FileName.GetString(), 0);
        if (!m_pCurLoadSDLP->pmem)
            return -3;
        AddQueuedFile(m_pCurLoadSDLP->pmem, m_csTemp1, 0, m_pCurLoadSDLP->nSize,
            &DataLoadCB, static_cast<int>(reinterpret_cast<std::uintptr_t>(m_pCurLoadSDLP)),
            &queued_file_params);
        m_IsWaitingForFileCB = true;
        break;
    case TMP_ALLOC_AUDIO:
        if (m_pCurLoadSDLP->AssetDescription.eDataType == SDT_GENERIC_DATA && m_pCurLoadSDLP->mBankSlot) {
            if (m_pCurLoadSDLP->nSize > m_pCurLoadSDLP->mBankSlot->MAINmemSize)
                return -4;
            AddQueuedFile(m_pCurLoadSDLP->mBankSlot->MAINmemLocation, m_csTemp1, 0,
                m_pCurLoadSDLP->nSize, &DataLoadCB,
                static_cast<int>(reinterpret_cast<std::uintptr_t>(m_pCurLoadSDLP)), &queued_file_params);
        } else {
            stSndDataLoadParams* allocation = m_pCurLoadSDLP;
            const int size = allocation->nSize;
            if (bLargestMalloc(AudioMemoryPool) < size)
                return -4;
            m_pCurLoadSDLP->pmem = gAudioMemoryManager.AllocateMemory(size,
                allocation->AssetDescription.FileName.GetString(), allocation->AssetDescription.bLoadToTop);
            AddQueuedFile(m_pCurLoadSDLP->pmem, m_csTemp1, 0, m_pCurLoadSDLP->nSize,
                &DataLoadCB, static_cast<int>(reinterpret_cast<std::uintptr_t>(m_pCurLoadSDLP)),
                &queued_file_params);
        }
        m_IsWaitingForFileCB = true;
        break;
    case TMP_ALLOC_NONE:
        m_IsWaitingForFileCB = false;
        break;
    default:
        break;
    }
    if (m_pCurLoadSDLP->AssetDescription.eDataType == SDT_AEMS_ASYNCSPU)
        m_pCurLoadSDLP->Handle = SNDAEMS_asyncloadmodulebank(m_csTemp1, 0, 0, 0,
            m_pAsyncBuff, mAsyncBuffSize, &AsyncResidentAllocCB);
    return 0;
}


void EAXAemsManager::InitSPUram()
{
    m_SPU_UpperAddress=-2;
}


void EAXAemsManager::EvtSysLoadCallback(int parameter, int error_status )
{
    gAEMSMgr.m_nCallbackEvtSys=parameter;
    SubscribeEventSys();
}


void* EAXAemsManager::GetCallbackEventSys()
{
    return m_pEvtSystems[m_nCallbackEvtSys];
}


void SubscribeEventSys()
{
    if (IsSoundEnabled!=1) return;
    void* event_system=gAEMSMgr.m_pEvtSystems[gAEMSMgr.m_nCallbackEvtSys];
    if (event_system) Csis::System::Subscribe(event_system);
}


void EAXAemsManager::ResolveCurrentDataMemory()
{
    switch (gAEMSMgr.m_pCurLoadSDLP->MemLocation) {
    case TMP_ALLOC_MAIN:
        bFree(gAEMSMgr.m_pCurLoadSDLP->pmem);
        gAEMSMgr.m_pCurLoadSDLP->pmem=0;
        break;
    case TMP_ALLOC_TRACKSTREAMER:
        TheTrackStreamer.FreeUserMemory(gAEMSMgr.m_pCurLoadSDLP->pmem);
        gAEMSMgr.m_pCurLoadSDLP->pmem=0;
        break;
    case TMP_ALLOC_AUDIO:
        if (gAEMSMgr.m_pCurLoadSDLP->plocmem || gAEMSMgr.m_pCurLoadSDLP->mBankSlot) {
            if (gAEMSMgr.m_pCurLoadSDLP->pmem) bFree(gAEMSMgr.m_pCurLoadSDLP->pmem);
            gAEMSMgr.m_pCurLoadSDLP->pmem=0;
        }
        break;
    default: break;
    }
}


int EAXAemsManager::IsAssetInList(Attrib::StringKey filename)
{
    const int count=m_nEndOfList;
    for (int index=0; index<count; ++index)
        if (filename==g_SndAssetList[index].AssetDescription.FileName) return index;
    return -1;
}


int EAXAemsManager::IsAssetLoaded(Attrib::StringKey filename)
{
    int index=IsAssetInList(filename);
    if (index==-1 || !g_SndAssetList[index].bResolvedSync) return -1;
    return index;
}


void EAXAemsManager::RemoveBankListing(int index)
{
    g_SndAssetList[index].Clear();
    for (int next=index+1; next<48; ++next) {
        g_SndAssetList[next-1]=g_SndAssetList[next];
        g_SndAssetList[next].Clear();
    }
    --m_nCurLoadedBankIndex;
    --m_nEndOfList;
}


void EAXAemsManager::SetupNextLoad()
{
    m_pCurLoadSDLP=0;
    while (m_nCurLoadedBankIndex<m_nEndOfList-1) {
        ++m_nCurLoadedBankIndex;
        m_pCurLoadSDLP=&g_SndAssetList[m_nCurLoadedBankIndex];
        if (InitiateLoad()>=0) return;
        mWaitForResolve.DeleteRefToAsset(m_pCurLoadSDLP->AssetDescription.FileName);
        RemoveBankListing(m_nCurLoadedBankIndex);
        m_pCurLoadSDLP=0;
    }
}



void EAXAemsManager::InitializeSlots(bool do_pathfinder_slot)
{
    if (DISABLE_SLOT_LOADING) return;
    mBankSlots.DestroySlots();
    m_SPUMainAllocsEnd=m_SPU_UpperAddress;
    for (int index=0; index<4; ++index)
        RegisterSlots(static_cast<eBANK_SLOT_TYPE>(index),m_RequiredSlots[index],m_SlotSizes[index][0],m_SlotSizes[index][1],do_pathfinder_slot);
}


void EAXAemsManager::ResetBankLoadParams()
{
    m_nCurLoadedBankIndex=-1;
    m_nEndOfList=0;
    mWaitForResolve.clear();
    DestroySlots(true);
}


#pragma optimize("s", on)
#pragma inline_depth(0)
void EAXAemsManager::Init()
{
    m_NumBankLoadResolves=0;
    mNumEvtSys=g_pEAXSound->GetAttributes().Num_EvtSys();
    if (mNumEvtSys>0) m_pEvtSystems.resize(mNumEvtSys);
    for (int index=0; index<7; ++index) AddEventSystem(static_cast<eEVTSYS>(index),SNDPATH_EVTSYS);
    ResetBankLoadParams();
}
#pragma inline_depth()
#pragma optimize("", on)


int EAXAemsManager::AddEventSystem(eEVTSYS event_system, eSNDDATAPATH path)
{
    Attrib::Gen::audiosystem& attributes=g_pEAXSound->GetAttributes();
    bStrCat(m_csTemp1,g_DataPaths[path],attributes.EvtSys(event_system).GetString());
    const int size=bFileSize(m_csTemp1);
    m_pEvtSystems[event_system]=gAudioMemoryManager.AllocateMemoryChar(size,attributes.EvtSys(event_system).GetString(),false);
    AddQueuedFile(m_pEvtSystems[m_NumEvtSysLoaded],m_csTemp1,0,size,EvtSysLoadCallback,m_NumEvtSysLoaded,0);
    const int previous=m_NumEvtSysLoaded;
    m_NumEvtSysLoaded=previous+1;
    return previous;
}


void* EAXAemsManager::ResidentAllocCB(void* bank , int resident_size, int total_size )
{
    if (gAEMSMgr.m_pCurLoadSDLP->mBankSlot) {
        gAEMSMgr.m_pCurLoadSDLP->mBankSlot->pLastAlloc+=resident_size;
        return gAEMSMgr.m_pCurLoadSDLP->mBankSlot->MAINmemLocation;
    }
    return gAEMSMgr.m_pCurLoadSDLP->pmem;
}


void EAXAemsManager::CompleteAsyncLoad()
{
    stSndDataLoadParams* current = gAEMSMgr.mPcAsyncLoadParams;
    if (current) {
        current->bResolvedAsync = true;
        current->t_load = WorldTimer;
        return;
    }
    current = gAEMSMgr.m_pCurLoadSDLP;
    current->bResolvedAsync = true;
    current->t_load = WorldTimer;
}


void* EAXAemsManager::AsyncResidentAllocCB(int size)
{
    stSndDataLoadParams* current=gAEMSMgr.mPcAsyncLoadParams;
    if (!current) current=gAEMSMgr.m_pCurLoadSDLP;
    if (current->mBankSlot) {
        void* allocation=current->mBankSlot->pLastAlloc;
        current->mBankSlot->pLastAlloc+=size;
        return allocation;
    }
    char debug_name[64];
    bStrCat(debug_name,current->AssetDescription.FileName.GetString(),": resident allocation");
    void* allocation=gAudioMemoryManager.AllocateMemory(size,debug_name,true);
    current->resallocs.push_back(reinterpret_cast<unsigned int>(allocation));
    return allocation;
}


char* GetSlotName(eBANK_SLOT_TYPE type)
{
    switch (type) {
    case eBANK_SLOT_AI_AEMS_ENGINE: return const_cast<char*>("AI_ENG");
    case eBANK_SLOT_AI_GINA_ENGINE: return const_cast<char*>("AI_GINA");
    case eBANK_SLOT_AI_GIND_ENGINE: return const_cast<char*>("AI_GIND");
    case eBANK_SLOT_PATHFINDER: return const_cast<char*>("PATH");
    default: return const_cast<char*>("???");
    }
}


void BankSlotSystem::DestroySlots()
{
    for (iterator i=begin(); i!=end(); ++i) {
        if (i->LoadFailed==0 && i->pAssetParams)
            gAEMSMgr.UnloadSndData(i->pAssetParams->AssetDescription.FileName);
        if (i->MAINmemLocation) gAudioMemoryManager.FreeMemory(i->MAINmemLocation);
    }
    clear();
}


void EAXAemsManager::RegisterSlots(eBANK_SLOT_TYPE type, int count, int spu_size, int main_size, bool do_pathfinder_slot )
{
    stBankSlot slot;
    for (int index=0; index<count; ++index) {
        slot.Type=type;
        slot.Index=static_cast<unsigned char>(index);
        slot.MAINmemLocation=gAudioMemoryManager.AllocateMemoryChar(main_size,GetSlotName(type),false);
        slot.pLastAlloc=slot.MAINmemLocation;
        m_SPUMainAllocsEnd-=spu_size;
        slot.BANKmemLocation=m_SPUMainAllocsEnd;
        slot.MAINmemSize=main_size;
        slot.BANKMemSize=spu_size;
        slot.pAssetParams=0;
        mBankSlots.push_back(slot);
    }
}

// Original SDK declarations; no SDK implementation/body credit.
extern "C" int SNDAEMS_asyncloadmodulebankdone();
extern "C" int SNDAEMS_asyncloadmodulebankmemdone();

// PC 004C7620; R24 independent native audit in evidence.
stBankSlot* BankSlotSystem::GetFreeSlot(eBANK_SLOT_TYPE Type)
{
    for (iterator i=begin(); i!=end(); ++i)
        if (i->Type==Type && !i->pAssetParams) return &*i;
    return 0;
}

// PC 004B9280; R24 independent native audit in evidence.
void EAXAemsManager::CheckForCompleteAsyncLoad()
{
    if (m_pCurLoadSDLP->bResolvedAsync) return;
    switch (m_pCurLoadSDLP->AssetDescription.eDataType) {
    case SDT_AEMS_ASYNCSPU:
        if (SNDAEMS_asyncloadmodulebankdone()>0) CompleteAsyncLoad();
        break;
    case SDT_AEMS_ASYNCSPUMEM:
        if (SNDAEMS_asyncloadmodulebankmemdone()>0 && !m_IsWaitingForFileCB) CompleteAsyncLoad();
        break;
    default: break;
    }
}

// PC 004CA7C0; R24 independent native audit in evidence.
int EAXAemsManager::AddBankListing(stAssetDescription& asset)
{
    g_SndAssetList[m_nEndOfList].Clear();
    g_SndAssetList[m_nEndOfList].AssetDescription=asset;
    ++m_nEndOfList;
    return m_nEndOfList-1;
}

// PC 004D0C00; R24 independent native audit in evidence.
void EAXAemsManager::UnloadSndData(Attrib::StringKey filename)
{
    int index=IsAssetInList(filename);
    if (index!=-1) UnloadSndData(index);
}

// PC 004CE960; R24 independent native audit in evidence.
void EAXAemsManager::QueueFileLoad(stSndAssetQueue& queueitem, eBANK_SLOT_TYPE SlotType)
{
    int BankIndex=IsAssetInList(queueitem.Asset.FileName);
    if (BankIndex==-1) {
        if (DISABLE_SLOT_LOADING) SlotType=eBANK_SLOT_NONE;
        stBankSlot* Slot=0;
        if (SlotType!=eBANK_SLOT_NONE) {
            Slot=mBankSlots.GetFreeSlot(SlotType);
            if (!Slot) {
                if (queueitem.pThis) mWaitForResolve.DeleteRefToAsset(queueitem.pThis);
                return;
            }
        }
        BankIndex=AddBankListing(queueitem.Asset);
        if (Slot) {
            Slot->pAssetParams=&g_SndAssetList[BankIndex];
            g_SndAssetList[BankIndex].mBankSlot=Slot;
        }
    }
    mWaitForResolve.push_back(queueitem);
}

// Original SDK boundary, raw FDR193/01B84368; external dependency, zero source credit.
extern "C" int SNDAEMS_removemodulebank(int mbhandle);

// PC 004D0A60; R24 independent native audit in evidence.
#pragma inline_depth(0)
void EAXAemsManager::UnloadSndData(int Index)
{
    if (Index<0 || Index>=48) return;
    while (AreResourceLoadsPending()) {
        ServiceQueuedFiles();
        g_pEAXSound->Update(0.1f);
    }
    m_pCurUNLOADSDLP=&g_SndAssetList[Index];
    if (!m_pCurUNLOADSDLP->bResolvedSync) return;
    m_pCurUNLOADSDLP->bResolvedAsync=false;
    m_pCurUNLOADSDLP->bResolvedSync=false;
    if (m_pCurUNLOADSDLP->AssetDescription.eDataType<5 && m_pCurUNLOADSDLP->Handle!=-1)
        SNDAEMS_removemodulebank(m_pCurUNLOADSDLP->Handle);
    if (m_pCurUNLOADSDLP->plocmem) {
        bFree(m_pCurUNLOADSDLP->plocmem);
        m_pCurUNLOADSDLP->plocmem=0;
    }
    if (m_pCurUNLOADSDLP->pmem) {
        bFree(m_pCurUNLOADSDLP->pmem);
        m_pCurUNLOADSDLP->pmem=0;
    }
    if (m_pCurUNLOADSDLP->mBankSlot) {
        m_pCurUNLOADSDLP->mBankSlot->pAssetParams=0;
        m_pCurUNLOADSDLP->mBankSlot->pLastAlloc=m_pCurUNLOADSDLP->mBankSlot->MAINmemLocation;
        bMemSet(m_pCurUNLOADSDLP->mBankSlot->pLastAlloc,0,m_pCurUNLOADSDLP->mBankSlot->MAINmemSize);
        m_pCurUNLOADSDLP->mBankSlot=0;
    }
    while (!m_pCurUNLOADSDLP->resallocs.empty()) {
        void* presalloc=reinterpret_cast<void*>(m_pCurUNLOADSDLP->resallocs.back());
        m_pCurUNLOADSDLP->resallocs.pop_back();
        if (presalloc) bFree(presalloc);
    }
    RemoveBankListing(Index);
    m_pCurUNLOADSDLP=0;
}
#pragma inline_depth()

// R25 declaration-only PC AEMS dependency, no SDK source credit.

// PC 0091206C: observed static storage and original initial bytes 00000000.
#pragma bss_seg(".bss$110")
int gPcAemsDebugPrintLatch;
#pragma bss_seg(MW_ZERO_SECTION)

// R25 complete PC reconstruction; see lane/evidence audit.
void EAXAemsManager::DebugPrints()
{
    if (TheICEManager.IsEditorOn()) return;
    if (gPcAemsDebugPrintLatch) gPcAemsDebugPrintLatch = 0;
    (void)SNDAEMS_asyncloadmodulebankdone();
}

// R25 SDK declarations only; the original supplied SDK implementations are external.
extern "C" int PcSndLoadModuleBankMemory(void* bank, const char* streamFileName,
    int streamFileOffset, void* (*allocate)(void*, int, int));
extern "C" int SNDAEMS_asyncloadmodulebankmem(void* bank, const char* streamFileName,
    int streamFileOffset, void* (*allocate)(int));
// PC 0091207C: observed static storage and original initial bytes 00000000.
unsigned int gPcAemsLoadCallbackStartTick = 0;


// R25 complete PC reconstruction; see lane/evidence audit.
void EAXAemsManager::DataLoadCB(int param, int error_status )
{
    const unsigned int nativeTick = bGetTicker();
    const Timer nativeLoadTime = WorldTimer;
    gPcAemsLoadCallbackStartTick = nativeTick;
    gAEMSMgr.m_pCurLoadSDLP = reinterpret_cast<stSndDataLoadParams*>(static_cast<unsigned int>(param));
    gAEMSMgr.m_pCurLoadSDLP->t_load = nativeLoadTime;
    switch (gAEMSMgr.m_pCurLoadSDLP->AssetDescription.eDataType) {
    case SDT_AEMS_AUDIOMEM:
    case SDT_AEMS_MAINMEM:
    case SDT_AEMS_SYNCSPU: {
        const int nativeHandle = PcSndLoadModuleBankMemory(gAEMSMgr.m_pCurLoadSDLP->pmem,
            0, 0, &EAXAemsManager::ResidentAllocCB);
        gAEMSMgr.m_pCurLoadSDLP->Handle = nativeHandle;
        gAEMSMgr.ResolveCurrentDataMemory();
        gAEMSMgr.m_pCurLoadSDLP->bResolvedAsync = true;
        gAEMSMgr.m_pCurLoadSDLP->bResolvedSync = true;
        break;
    }
    case SDT_AEMS_ASYNCSPUMEM: {
        const bool nativeDeferred = gAEMSMgr.mPcDeferAsyncLoad;
        gAEMSMgr.m_IsWaitingForFileCB = false;
        if (nativeDeferred) {
            const unsigned int pending = gAEMSMgr.mPcPendingAsyncResolveCount + 1u;
            gAEMSMgr.m_pCurLoadSDLP = 0;
            gAEMSMgr.mPcPendingAsyncResolveCount = pending;
        } else {
            const int nativeHandle = SNDAEMS_asyncloadmodulebankmem(gAEMSMgr.m_pCurLoadSDLP->pmem,
                0, 0, &EAXAemsManager::AsyncResidentAllocCB);
            gAEMSMgr.m_pCurLoadSDLP->Handle = nativeHandle;
        }
        break;
    }
    case SDT_GENERIC_DATA:
        gAEMSMgr.m_pCurLoadSDLP->bResolvedAsync = true;
        gAEMSMgr.m_pCurLoadSDLP->bResolvedSync = true;
        break;
    default:
        break;
    }
    gAEMSMgr.m_IsWaitingForFileCB = false;
}

// PC 00912270, constructed by 008855F0 and destroyed by 0088E210.
#pragma bss_seg(push, ".bss$682")
EAXAemsManager gAEMSMgr;
#pragma bss_seg(pop)

// PC 00885610 constructs48 records of104 bytes after gAEMSMgr; the
// registered 0088E190 exit routine destroys the same array in reverse order.
#pragma bss_seg(push, ".bss$684")
stSndDataLoadParams g_SndAssetList[48];
#pragma bss_seg(pop)

// PC 004CF990..004CFABC. Members absent from the initializer list are
// intentionally untouched, including the callback parameter and file-wait flag.
#pragma inline_depth(2)
EAXAemsManager::EAXAemsManager()
    : m_pAsyncBuff(0), m_NumEvtSysLoaded(0), mNumEvtSys(-1),
      mAsyncBuffSize(0x10000), m_nCallbackEvtSys(-1), m_pCurLoadSDLP(0),
      mPcAsyncLoadParams(0), mPcPendingAsyncResolveCount(0), mPcDeferAsyncLoad(false)
{
    m_ExternalLoadCallback = 0;
    m_pEvtSystems.ReleaseStorage();
    mWaitForResolve.clear();
    mBankSlots.clear();
    m_SPUMainAllocsEnd = 0;
    m_SPU_UpperAddress = 0;
}
#pragma inline_depth()

// PC 004CD3A0..004CD515. The early vector release is distinct from the
// automatic member destruction that follows buffer disposal.
EAXAemsManager::~EAXAemsManager()
{
    m_pEvtSystems.ReleaseStorage();
    switch (m_AsyncBuffLocation) {
    case TMP_ALLOC_AUDIO:
        if (m_pAsyncBuff) bFree(m_pAsyncBuff);
        break;
    case TMP_ALLOC_MAIN:
        bFree(m_pAsyncBuff);
        break;
    case TMP_ALLOC_TRACKSTREAMER:
        TheTrackStreamer.FreeUserMemory(m_pAsyncBuff);
        break;
    default:
        break;
    }
    m_pAsyncBuff = 0;
    m_pCurLoadSDLP = 0;
}

extern "C" void SNDSYS_service();

// PC 004D02E0..004D0607. Completed requests may invoke code that changes
// the queue, so every removal restarts at the live head exactly as in the EXE.
#pragma inline_depth(0)
void EAXAemsManager::Update()
{
RestartResolutionQueue:
    for (SndAssetQueue::iterator current = mWaitForResolve.begin(); current != mWaitForResolve.end(); ++current) {
        stSndAssetQueue request(*current);
        if (IsAssetLoaded(request.Asset.FileName) == -1) continue;
        bool ready = true;
        for (SndAssetQueue::iterator pending = mWaitForResolve.begin(); pending != mWaitForResolve.end(); ++pending) {
            if (pending->pThis == request.pThis && !(pending->Asset.FileName == request.Asset.FileName))
                ready = false;
        }
        if (ready && request.pThis) request.pThis->InitSFX();
        mWaitForResolve.remove(request);
        goto RestartResolutionQueue;
    }

    if (m_pCurLoadSDLP) {
        CheckForCompleteAsyncLoad();
        m_pCurLoadSDLP->bResolvedSync = Joylog::AddOrGetData(
            m_pCurLoadSDLP->bResolvedAsync, 8, JOYLOG_CHANNEL_SOUND_LOADING) != 0;
        if (Joylog::IsReplaying() && m_pCurLoadSDLP->bResolvedSync && !m_pCurLoadSDLP->bResolvedAsync) {
            do {
                SNDSYS_service();
                CheckForCompleteAsyncLoad();
            } while (!m_pCurLoadSDLP->bResolvedAsync);
        }
        if (!m_pCurLoadSDLP->bResolvedSync) return;
        if (m_pCurLoadSDLP->AssetDescription.eDataType < SDT_GENERIC_DATA)
            ResolveCurrentDataMemory();
        SetupNextLoad();
        return;
    }

    SetupNextLoad();
    if (m_pCurLoadSDLP || mPcPendingAsyncResolveCount) return;
    if (m_pAsyncBuff) {
        switch (m_AsyncBuffLocation) {
        case TMP_ALLOC_AUDIO:
        case TMP_ALLOC_MAIN:
            bFree(m_pAsyncBuff);
            break;
        case TMP_ALLOC_TRACKSTREAMER:
            TheTrackStreamer.FreeUserMemory(m_pAsyncBuff);
            break;
        default:
            break;
        }
        m_pAsyncBuff = 0;
    }
    if (m_ExternalLoadCallback) {
        Csis::PcRegisterMainEffectsBindings();
        Csis::PcRegisterEngineBindings();
        Csis::PcRegisterEnvironmentBindings();
        Csis::gFX_TURBO_01Handle.Set(&Csis::FX_TURBO_01Id);
        Csis::PcRegisterFrontEndBindings();
        Csis::gSIRENHandle.Set(&Csis::SIRENId);
        Csis::gPcSIREN_BEDHandle.Set(&Csis::gPcSIREN_BEDId);
        Csis::gAEMS_StichCollisionHandle.Set(&Csis::AEMS_StichCollisionId);
        Csis::gAEMS_StichWooshHandle.Set(&Csis::AEMS_StichWooshId);
        Csis::gAEMS_StichStaticHandle.Set(&Csis::AEMS_StichStaticId);
        m_ExternalLoadCallback(m_ExternalLoadCallbackParam);
        m_ExternalLoadCallback = 0;
        m_ExternalLoadCallbackParam = 0;
        mPcDeferAsyncLoad = false;
    }
}
#pragma inline_depth()
