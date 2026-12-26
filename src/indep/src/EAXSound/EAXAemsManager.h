#pragma once
#include "ug/SndDataParams.hpp"
struct stSndDataLoadParams;
#include "AudioMemBase.hpp"
class SndBase;

struct _type_SndAssetQueue;

class SndAssetQueue : public UTL::Std::list<stSndAssetQueue, _type_SndAssetQueue> {
public:
    void DeleteRefToAsset(SndBase* object);
    void DeleteRefToAsset(Attrib::StringKey filename);
};
struct _type_BankSlotSystem;
struct _type_EvtSystems;
class BankSlotSystem : public UTL::Std::list<stBankSlot, _type_BankSlotSystem> {
public:
    stBankSlot* GetFreeSlot(eBANK_SLOT_TYPE type);
    void DestroySlots();
};
class EvtSystems : public UTL::Std::vector<char*, _type_EvtSystems> {};
struct _type_AsyncQueue;
class AsyncQueue : public UTL::Std::deque<stSndDataLoadParams*, _type_AsyncQueue> {};
class EAXAemsManager : public AudioMemBase {
public:
    EAXAemsManager();
    ~EAXAemsManager() ;
    void Update();
    void (*m_ExternalLoadCallback)(int);
    int m_ExternalLoadCallbackParam;
    int m_nBigFileOffset;
    char m_csTemp1[128];
    int m_NumBankLoadResolves;
    char* m_pAsyncBuff;
    eTEMPALLOCLOCATION m_AsyncBuffLocation;
    int m_nCurLoadedBankIndex;
    int m_nEndOfList;
    BankSlotSystem mBankSlots;
    int m_SPUMainAllocsEnd;
    int m_SPU_UpperAddress;
    SndAssetQueue mWaitForResolve;
    AsyncQueue mWaitList;
    EvtSystems m_pEvtSystems;
    int m_NumEvtSysLoaded;
    int mNumEvtSys;
    int mAsyncBuffSize;
    int m_nCallbackEvtSys;
    stSndDataLoadParams* m_pCurLoadSDLP;
    stSndDataLoadParams* m_pCurUNLOADSDLP;

    stSndDataLoadParams* mPcAsyncLoadParams;
    unsigned int mPcPendingAsyncResolveCount;
    bool mPcDeferAsyncLoad;
    bool m_IsWaitingForFileCB;
    static int m_RequiredSlots[4];
    static const int m_SlotSizes[4][2];
    void InitSPUram();
    void DebugPrints();
    void* GetCallbackEventSys();
    static void EvtSysLoadCallback(int parameter, int error_status);
    static void DataLoadCB(int param, int error_status);
    void ResolveCurrentDataMemory();
    int IsAssetInList(Attrib::StringKey filename);
    int IsAssetLoaded(Attrib::StringKey filename);
    void RemoveBankListing(int index);
    void SetupNextLoad();
    int InitiateLoad();
    void InitializeSlots(bool bDoPFSlot);
    void DestroySlots(bool bDoPFSlot);
    void RegisterSlots(eBANK_SLOT_TYPE type, int NumSlots, int SizePerSlotSPU, int SizePerSlotMainMem, bool bDoPFSlot);
    static void QueueSlots(eBANK_SLOT_TYPE type, int NumSlots);
    void ResetBankLoadParams();
    void Init();
    int AddEventSystem(eEVTSYS eESIndex, eSNDDATAPATH eSDP);
    void UnloadSndData(Attrib::StringKey filename);
    void UnloadSndData(int index);
    static void* ResidentAllocCB(void* bank, int resident_size, int total_size);
    static void* AsyncResidentAllocCB(int size);
    void CompleteAsyncLoad();
    void CheckForCompleteAsyncLoad();
    int AddBankListing(stAssetDescription& asset);
    bool AreResourceLoadsPending();
    void QueueFileLoad(stSndAssetQueue& queueitem, eBANK_SLOT_TYPE SlotType);
};

extern EAXAemsManager gAEMSMgr;

extern stSndDataLoadParams g_SndAssetList[48];
extern char* g_DataPaths[13];
extern int DISABLE_SLOT_LOADING;
char* GetSlotName(eBANK_SLOT_TYPE type);
void SubscribeEventSys();

inline void SndAssetQueue::DeleteRefToAsset(SndBase* object)
{
RestartLoop:
    for (iterator i=begin(); i!=end(); ++i) {
        stSndAssetQueue request(*i);
        if (request.pThis==object) {
            remove(request);
            goto RestartLoop;
        }
    }
}

inline void SndAssetQueue::DeleteRefToAsset(Attrib::StringKey filename)
{
    int count=0;
    SndBase* removed[32]={};
RestartFilename:
    for (iterator i=begin(); i!=end(); ++i) {
        stSndAssetQueue request(*i);
        if (request.Asset.FileName==filename) {
            remove(request);
            removed[count++]=request.pThis;
            goto RestartFilename;
        }
    }
    do {
RestartObject:
        for (iterator i=begin(); i!=end(); ++i) {
            stSndAssetQueue request(*i);
            if (request.pThis==removed[count-1]) {
                remove(request);
                goto RestartObject;
            }
        }
    } while (--count>0);
}

inline void EAXAemsManager::QueueSlots(eBANK_SLOT_TYPE type, int NumSlots)
{
    m_RequiredSlots[static_cast<int>(type)]+=NumSlots;
}

inline void EAXAemsManager::DestroySlots(bool do_pathfinder_slot )
{
    mBankSlots.DestroySlots();
    m_SPUMainAllocsEnd=m_SPU_UpperAddress;
    for (int index=0; index<4; ++index) m_RequiredSlots[index]=0;
}
