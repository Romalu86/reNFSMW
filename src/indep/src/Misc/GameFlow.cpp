#include <cstring>
#include "../../../pc/src/LoadingEncodedIntegers.h"

// Original shared names and native DATA values. Their historical definition
// placement is uncertain; this owning group keeps each live cell unique.
#pragma section(".data$Y94", read, write)
extern __declspec(allocate(".data$Y94")) const char* const LoadingBootName="loading_boot.fng";
#pragma data_seg(push, ".data$W10")
int PrecipitationEnable=1;
#pragma data_seg(pop)

#include "../animation/AnimPlayer.hpp"
#include "../world/VisualTreatment.h"
#include "EasterEggs.hpp"
#include <cstdlib>
#include "../world/RaceParameters.hpp"
#include "../ecstasy/EmitterSystem.h"
#include "../eaxsound/EAXSound.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include "../interfaces/IFengHud.h"
#include "../Main/Scheduler.h"
#include "DemoDisc.hpp"
#include "../world/CarLoader.hpp"
#include "../World/WWorld.h"
#include "../frontend/MenuScreens/loading/FELoadingTips.hpp"
#include "../frontend/FEManager.hpp"
#include "Joylog.hpp"
#include "QueuedFile.hpp"
#include "../../bware/inc/bList.hpp"
#include "ResourceLoader.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../world/TrackInfo.hpp"
#include "../world/TrackStreamer.hpp"
#include "AttribVaultPack.h"
#include "AttribAlloc.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../tools/attribsys/runtime/attribsys.h"
#include "../Main/Event.h"
#include "bFile.hpp"
#include "GameFlow.hpp"
#include "../world/OnlineManager.hpp"
#include "../Sim/Simulation.h"

// PC 0064B680 | PS2 IsPaused__15GameFlowManager
bool GameFlowManager::IsPaused()
{
    if(TheOnlineManager.IsOnlineRace())return false;
    return Sim::GetState()==Sim::STATE_IDLE;
}
#include "../../bware/inc/bware.hpp"
#include "../world/VisibleSection.hpp"
#include "../world/Scenery.hpp"
#include "../world/TrackPath.hpp"

#pragma bss_seg(".bss$378")
GameFlowManager TheGameFlowManager;
#pragma bss_seg()

// Original source-local declarations, PS2 records012F9674/012F9680.
struct MemoryProfileEntry
{
    int Depth,Size;
    const char* Name;
};
class MemoryProfileTable
{
    int NumEntries,TotalSize;
    MemoryProfileEntry EntryTable[160];
public:
    MemoryProfileTable();
    void AddEntry(int depth,const char* name,int size);
    int GetNumEntries();
    MemoryProfileEntry* GetEntry(int index);
    int FindEntry(const char* name,int depth,int after);
    int FindEntry(const char* name,const char* subname,const char* subsubname);
    void AddSize(int size,const char* name,const char* subname,const char* subsubname);
    int GetEntrySize(int index);
    int GetCurrentHeadingSize();
    int GetTotalSize();
};

// PC 0064B070 | PS2 GetBuildVersionName__FPc
void GetBuildVersionName(char* build_version_name)
{
    bStrCpy(build_version_name,"Release");
}

// PC 0064B090 | PS2 CodeOverlayLoadingFrontend__FPFi_vi
void CodeOverlayLoadingFrontend(void (*callback)(int),int parameter)
{
    if(callback)callback(parameter);
}

// PC 0064B170 | PS2 AddEntry__18MemoryProfileTableiPCci
void MemoryProfileTable::AddEntry(int depth,const char* name,int size)
{
    const int index = NumEntries++;
    MemoryProfileEntry& entry = EntryTable[index];
    entry.Depth = depth;
    entry.Size = size;
    entry.Name = name;
    TotalSize += size;
}

// PC 0064B1A0 | PS2 FindEntry__18MemoryProfileTablePCcii
int MemoryProfileTable::FindEntry(const char* name,int depth,int start_index)
{
    for(int i=start_index+1;i<NumEntries;++i) {
        const MemoryProfileEntry& entry=EntryTable[i];
        if(entry.Depth==depth && bStrCmp(entry.Name,name)==0)
            return i;
    }
    return -1;
}

// PC 0064B200 | PS2 FindEntry__18MemoryProfileTablePCcT1T1
int MemoryProfileTable::FindEntry(const char* name0,const char* name1,const char* name2)
{
    int index=FindEntry(name0,0,-1);
    if(index>=0&&name1)
    {
        index=FindEntry(name1,1,index);
        if(index>=0&&name2)index=FindEntry(name2,2,index);
    }
    return index;
}

// PC 0064B250 | PS2 AddSize__18MemoryProfileTableiPCcT2T2
void MemoryProfileTable::AddSize(int size,const char* name0,const char* name1,const char* name2)
{
    int index=FindEntry(name0,name1,name2);
    if(index>=0)EntryTable[index].Size+=size;
}

// PC 0064B2B0 | PS2 GetEntrySize__18MemoryProfileTablei
int MemoryProfileTable::GetEntrySize(int index)
{
    int depth=EntryTable[index].Depth;
    int size=EntryTable[index].Size;
    for(int i=index+1;i!=NumEntries&&EntryTable[i].Depth>depth;++i)
        size+=EntryTable[i].Size;
    return size;
}

// PC 0064B2F0 | PS2 GetCurrentHeadingSize__18MemoryProfileTable
int MemoryProfileTable::GetCurrentHeadingSize()
{
    int size = 0;
    const int depth = EntryTable[NumEntries - 1].Depth;
    for (int i = NumEntries - 1; i >= 0; --i)
    {
        const MemoryProfileEntry& entry = EntryTable[i];
        if (entry.Depth < depth)
            break;
        size += entry.Size;
    }
    return size;
}

// PC 0064B320 | PS2 GetTotalSize__18MemoryProfileTable
int MemoryProfileTable::GetTotalSize()
{
    int size=0;
    for(int i=0;i<NumEntries;++i)
        if(EntryTable[i].Depth==0)size+=GetEntrySize(i);
    return size;
}

// PC 0064B410 | PS2 EnableBarrierSceneryGroup__FPCcb
void EnableBarrierSceneryGroup(const char* group_name,bool flip_artwork)
{
    if(!VisibleSectionManager::GetGroupInfo(group_name))return;
    unsigned int hash=bStringHash(group_name);
    TheVisibleSectionManager.EnableGroup(hash);
    EnableSceneryGroup(hash,flip_artwork);
    TheTrackPathManager.EnableBarriers(group_name);
}

// PC 0064B560 | PS2 __15GameFlowManager
GameFlowManager::GameFlowManager()
{
    pSingleFunction=0;
    SingleFunctionParam=0;
    pSingleFunctionName=0;
    pLoopingFunction=0;
    pLoopingFunctionName=0;
    WaitingForCallback=false;
    pCallbackName=0;
    CallbackPhase=0;
}

// PC 0064B580 | PS2 SetSingleFunction__15GameFlowManagerPFi_vPCci
void GameFlowManager::SetSingleFunction(void (*function)(int),const char* name,int parameter)
{
    if(pSingleFunction)pSingleFunction=0;
    if(WaitingForCallback)WaitingForCallback=false;
    pSingleFunction=function;
    pSingleFunctionName=name;
    SingleFunctionParam=parameter;
}

// PC 0064B5B0 | PS2 SetWaitingForCallback__15GameFlowManagerPCci
void GameFlowManager::SetWaitingForCallback(const char* debug_name,int debug_phase)
{
    if(pSingleFunction)pSingleFunction=0;
    if(WaitingForCallback)WaitingForCallback=false;
    WaitingForCallback=true;
    pCallbackName=debug_name;
    CallbackPhase=debug_phase;
}

// PC 0064B5E0 | PS2 ClearWaitingForCallback__15GameFlowManager
void GameFlowManager::ClearWaitingForCallback()
{
    if(WaitingForCallback)WaitingForCallback=false;
}

// PC 0064B5F0 | PS2 SetState__15GameFlowManager13GameFlowState
void GameFlowManager::SetState(GameFlowState state)
{
    CurrentGameFlowState=state;
}

// PC 006596A0 | PS2 Service__15GameFlowManager
void GameFlowManager::Service()
{
    while(pSingleFunction)
    {
        void (*function)(int)=pSingleFunction;
        int parameter=SingleFunctionParam;
        pSingleFunction=0;
        SingleFunctionParam=0;
        pSingleFunctionName=0;
        function(parameter);
        if(pSingleFunction==function)break;
    }
    if(pLoopingFunction)pLoopingFunction();
}

// PC 006596E0 | PS2 UnloadFrontend__15GameFlowManager
void GameFlowManager::UnloadFrontend()
{
    SetSingleFunction(&BeginGameFlowUnloadingFrontEnd,"UnloadingFrontEnd");
}

static_assert(sizeof(MemoryProfileEntry)==12,"PC memory profile entry stride12");
static_assert(sizeof(MemoryProfileTable)==1928,"PC memory profile table160 entries");

// Original Phase and methods: FDR20 record012FBE7C. Native PC state is
// independently observed at+4; its spelling/access are provisional, not padding.
class TrackLoader
{
    int Phase;
public:
    unsigned int mPcLoadingState; // PC+4; original access/spelling unconfirmed.
    TrackLoader();
    static void LoadHandler(void*);
    static void LoadHandler(int);
    static void LoadHandler(unsigned int);
    void LoadHandler();
    void BeginLoading();
    void FinishedLoading();
    void Unload();
    void InitTopologyAndSceneryGroups();
    void CloseTopologyAndSceneryGroups();
};
extern TrackLoader TheTrackLoader;
void CloseAllGarageDoors();
void BeginWorldLoad();
void GameFlowLoadingFrontEndPart3(int parameter);
void LoadAemsFrontEnd(void (*callback)(int),int parameter);

// PC 0064B460 | PS2 InitTopologyAndSceneryGroups__11TrackLoader
void TrackLoader::InitTopologyAndSceneryGroups()
{
    if(FindSceneryGroup(bStringHash("SCENERY_GROUP_DOOR")))EnableBarrierSceneryGroup("SCENERY_GROUP_DOOR",false);
    CloseAllGarageDoors();
}
// PC 0064B4D0 | PS2 CloseTopologyAndSceneryGroups__11TrackLoader
void TrackLoader::CloseTopologyAndSceneryGroups()
{
    TheTrackPathManager.DisableAllBarriers();
    TheVisibleSectionManager.DisableAllGroups();
    DisableAllSceneryGroups();
}
// PC 006595E0 | PS2 FinishedLoading__11TrackLoader
void TrackLoader::FinishedLoading()
{
    TheGameFlowManager.SetSingleFunction(&BeginWorldLoad,"BeginWorldLoad");
}
// PC 00659630 | PS2 InitTopologyAndSceneryGroups__Fv
void InitTopologyAndSceneryGroups() { TheTrackLoader.InitTopologyAndSceneryGroups(); }
// PC 00659640 | PS2 CloseTopologyAndSceneryGroups__Fv
void CloseTopologyAndSceneryGroups() { TheTrackLoader.CloseTopologyAndSceneryGroups(); }
// PC 006597B0 | PS2 GameFlowLoadingFrontEndPart2__Fi
void GameFlowLoadingFrontEndPart2(int parameter )
{
    TheGameFlowManager.SetWaitingForCallback("GameFlowLoadingFrontEndPart2",0);
    LoadAemsFrontEnd(&GameFlowLoadingFrontEndPart3,0);
}

class ELoadingScreenOff : public Event
{
public:
    // Original nested type record 0x01206BE4.
    struct StaticData : public Event::StaticData
    {
    };
    ELoadingScreenOff();
    virtual ~ELoadingScreenOff();
    virtual const char* GetEventName() const;
};

class HighAttribAlloc : public IAttribAllocator
{
public:
    void* Allocate(unsigned int bytes,const char* name) ;
    void Free(void* ptr,unsigned int bytes,const char* name) ;
};
// Original fields/methods: FDR20:012FA850. PC adds a DWORD state at+4,
// shifting the four independently named resource pointers to+8,+C,+10,+14.
class RegionLoader
{
    int Phase;
    unsigned int mPcLoadingState;
    ResourceFile* pResourceInGameA;
    ResourceFile* pResourceInGameB;
    ResourceFile* pResourceInGameSplitScreen;
    ResourceFile* pResourceRegion;
public:
    RegionLoader();
    void BeginLoading();
    void FinishedLoading();
    void LoadHandler();
    static void LoadHandler(int);
    void Unload();
    bool PcHasLoadingStageChanged(const unsigned int* request);
};
static_assert(sizeof(TrackLoader)==8,"Observed PC TrackLoader state extent");
static_assert(sizeof(RegionLoader)==24,"Observed PC RegionLoader four resource pointers");
extern RegionLoader TheRegionLoader;
extern int LeakDetectorFreeMemory,LeakDetectorLargestAlloc,LeakDetectorAllocationNumber;
#pragma bss_seg(push, ".bss$779")
static Attrib::Vault* sFrontEndVault;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$780")
static unsigned char* sFrontEndVaultData;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$781")
static bool sFrontEndVaultHigh;
#pragma bss_seg(pop)
bool AddDepFile(const char*,void*,unsigned int);
Attrib::Vault* AddVault(const char*,void*,unsigned int);
void BeginGameFlowLoadingFrontEnd();
void EndGameFlowLoadingFrontEnd();
void BeginGameFlowLoadRegion();
void DelayWaitForLoadingScreen();
// Native byte storage. Original spellings/owning definitions remain unresolved.
extern unsigned char frontendLoadingPhaseDone;


void* HighAttribAlloc::Allocate(unsigned int bytes,const char* name)
{
    if (bytes<=1024u) return gFastMem.Alloc(bytes,name);
    return bMalloc(bytes,0x40);
}


void HighAttribAlloc::Free(void* ptr,unsigned int bytes,const char* name)
{
    if (bytes<=1024u) gFastMem.Free(ptr,bytes,name);
    else bFree(ptr);
}


Attrib::Vault* InitializeSingleAttributeVault(void* buf,const char* name,unsigned char** outPermBuffer,unsigned int allocFlags)
{
    bGetTicker();
    AttribVaultPackImage* image=static_cast<AttribVaultPackImage*>(buf);
    int vaultIndex=image->GetVaultIndex(name);
    AttribVaultPackEntry& entry=image->GetEntry(vaultIndex);
    unsigned char* vlt_buffer=image->GetData(entry.mVltOffset);
    char text[64];
    bSPrintf(text,"Attributes - %s.bin",name);
    unsigned char* bin_buffer_perm=static_cast<unsigned char*>(bMalloc(entry.mBinSize,allocFlags));
    std::memcpy(bin_buffer_perm,image->GetData(entry.mBinOffset),entry.mBinSize);
    bSPrintf(text,"%s.bin",name);
    AddDepFile(text,bin_buffer_perm,entry.mBinSize);
    bSPrintf(text,"%s.vlt",name);
    Attrib::Vault* vault=AddVault(text,vlt_buffer,entry.mVltSize);
    if (outPermBuffer) *outPermBuffer=bin_buffer_perm;
    return vault;
}


void LoadFrontEndVault(bool allocHigh)
{
    if (!sFrontEndVault)
    {
        unsigned int allocFlagsPack=allocHigh?0x1000u:0x1040u;
        int buf_size;
        void* buf=bGetFile("GLOBAL\\FE_ATTRIB.BIN",&buf_size,allocFlagsPack);
        sFrontEndVaultHigh=allocHigh;
        HighAttribAlloc highAllocator;
        unsigned int allocFlagsBin=allocHigh?0x40u:0u;
        IAttribAllocator* oldAllocator=0;
        if (allocHigh) oldAllocator=AttribAlloc::OverrideAllocator(&highAllocator);
        sFrontEndVault=InitializeSingleAttributeVault(buf,"frontend",&sFrontEndVaultData,allocFlagsBin);
        if (oldAllocator) AttribAlloc::OverrideAllocator(oldAllocator);
        bFree(buf);
    }
}


void SetLeakDetector()
{
    LeakDetectorFreeMemory=bCountFreeMemory(0);
    LeakDetectorAllocationNumber=bMemoryGetAllocationNumber();
    LeakDetectorLargestAlloc=bLargestMalloc(0);
}


void GameFlowManager::LoadFrontend()
{
    SetLeakDetector();
    LoadFrontEndVault(false);
    SetSingleFunction(&BeginGameFlowLoadingFrontEnd,"LoadingFrontEnd");
}


void GameFlowClearFEngLoadingScreen() { new ELoadingScreenOff(); }


void BeginGameFlowLoadRegion() { TheRegionLoader.BeginLoading(); }


void GameFlowManager::LoadTrack()
{
    SetSingleFunction(&BeginGameFlowLoadRegion,"LoadingRegion");
}


void DelayWaitForLoadingScreen()
{
    if (LoadingTips::IsDoneShowingLoadingTips())
        TheGameFlowManager.SetSingleFunction(&EndGameFlowLoadingFrontEnd,"EndGameFlowLoadingFrontEnd");
    else
        TheGameFlowManager.SetSingleFunction(&DelayWaitForLoadingScreen,"Delay wait for Frontennd\n");
}


void GameFlowLoadingFrontEndPart3(int)
{
    TheGameFlowManager.ClearWaitingForCallback();
    frontendLoadingPhaseDone=1;
    TheGameFlowManager.SetSingleFunction(&DelayWaitForLoadingScreen,"Delay wait for Frontennd\n");
}

enum eTimeOfDay
{
    eTOD_ERROR=-1,eTOD_MIDDAY=0,eTOD_SUNSET=1,eTOD_NUM_TIMES_OF_DAY=2
};
eTimeOfDay GetCurrentTimeOfDay();
void GetTODFilename(eTimeOfDay,const char*,char*,int);
void EstablishRemoteCaffeineConnection();
void BeginGameFlowLoadTrack();
void FinishedGameLoading();
void THREAD_yield(int);
extern unsigned int replaySplitScreen;


void LoadMemoryFileCallback(int callback_param,int error_status )
{
    AddMemoryFile(reinterpret_cast<void*>(callback_param));
}


class QueuedFile;
extern int QueuedFileNumReadsInProgress;
extern bTList<QueuedFile> WaitingQueuedFileList;

__declspec(noinline) void BlockUntilMemoryFileLoaded(void* memory_file)
{
    if (!memory_file) return;
    while (QueuedFileNumReadsInProgress != 0 ||
           WaitingQueuedFileList.HeadNode.Next != &WaitingQueuedFileList.HeadNode)
    {
        THREAD_yield(8);
        CheckQueuedFileCallbacks();
        StartQueuedFileReading();
    }
}


void WaitForSimulation()
{
    const Sim::State state=Sim::GetState();
    if (state<=Sim::STATE_INITIALIZING)
        TheGameFlowManager.SetSingleFunction(&WaitForSimulation,"WaitForSimulation");
    else
        TheGameFlowManager.SetSingleFunction(&FinishedGameLoading,"FinishedGameLoading");
}


void LoadGlobalAChunks()
{
    ResourceFile* global = CreateResourceFile("GLOBAL\\GLOBALA.BUN", RESOURCE_FILE_GLOBAL, 0, 0, 0);
    global->BeginLoading(0, 0);
    extern int NumResourcesBeingLoaded;
    extern int NumDelayedResourceCallbacks;
    for (;;)
    {
        ServiceResourceLoading();
        if (!NumResourcesBeingLoaded && !NumDelayedResourceCallbacks) return;
        THREAD_yield(8);
    }
}


extern int SkipFE;
__declspec(noinline) Sim::eUserMode CalculateSimMode()
{
    if (SkipFE) return replaySplitScreen ? Sim::USER_SPLIT_SCREEN : Sim::USER_SINGLE;
    if (TheOnlineManager.IsOnlineRace()) return Sim::USER_ONLINE;
    if (FEDatabase->IsSplitScreenMode())
        return Sim::USER_SPLIT_SCREEN;
    return Sim::USER_SINGLE;
}


void RegionLoader::FinishedLoading()
{
    char baseregion_filename[64];
    char region_filename[64];
    bSPrintf(baseregion_filename,"TRACKS\\STREAM%s.BUN",TrackInfo::LoadedTrackInfo->RegionName);
    GetTODFilename(GetCurrentTimeOfDay(),baseregion_filename,region_filename,64);
    EstablishRemoteCaffeineConnection();
    TheTrackStreamer.InitRegion(region_filename,FEDatabase->IsSplitScreenMode());
    TheGameFlowManager.SetSingleFunction(&BeginGameFlowLoadTrack,"BeginGameFlowLoadTrack");
}


void RegionLoader::LoadHandler(int object)
{
    reinterpret_cast<RegionLoader*>(object)->LoadHandler();
}

extern Attrib::Vault* generalAttributeVault;
bool RemoveDepFile(const char*);
void RemoveVault(const char*);


#pragma optimize("y", off)
void UnloadFrontEndVault()
{
    HighAttribAlloc highAllocator;
    IAttribAllocator* oldAllocator=0;
    if (sFrontEndVaultHigh)
        oldAllocator=AttribAlloc::OverrideAllocator(&highAllocator);
    generalAttributeVault->Clean();
    sFrontEndVault->Deinitialize();
    Attrib::Database::Get()->CollectGarbage();
    sFrontEndVault->Release();
    sFrontEndVault=0;
    RemoveDepFile("frontend.bin");
    RemoveVault("frontend.vlt");
    bFree(sFrontEndVaultData);
    sFrontEndVaultData=0;
    if (oldAllocator)
        AttribAlloc::OverrideAllocator(oldAllocator);
    sFrontEndVaultHigh=false;
}
#pragma optimize("", on)

#include "../world/World.hpp"

// PC 0064B380; independently called at00663EE8 in the native main loop.
void MaybeDoMemoryProfile()
{
}

// PC 00659660; retain the native empty car-list traversal.
void RedoTopologyAndSceneryGroups()
{
    TheTrackLoader.CloseTopologyAndSceneryGroups();
    TheTrackLoader.InitTopologyAndSceneryGroups();
    for(Car* car=pCurrentWorld->CarList.GetHead();car!=pCurrentWorld->CarList.EndOfList();car=car->GetNext()) {
    }
}

// R26 native call boundaries and observed storage; provisional names are journaled.
bool PcUsesTimeOfDayFileSuffix(const char* platform);
const char* GetTimeOfDaySuffix(eTimeOfDay time);
extern int gPcMemorySpongeLargest;
extern int gPcMemorySpongeSavedSetting;
// Native008F82F4 is the existing original RealTimeFrames global.
void GameFlowLoadingFrontEndPart2(int parameter);

// Complete PC0064B3B0..0064B40F. The buffer-size argument is unused on PC.
void GetTODFilename(eTimeOfDay tod, const char* filename_in, char* filename_out, int bufsize_out )
{
    bStrCpy(filename_out, filename_in);
    if (PcUsesTimeOfDayFileSuffix("PC")) {
        const char* extension_in = bStrStr(filename_in, ".");
        char* extension_out = const_cast<char*>(bStrStr(filename_out, "."));
        bSPrintf(extension_out, "%s%s", GetTimeOfDaySuffix(tod), extension_in);
    }
}

// Complete PC0064B160..0064B16E; existing named12-byte entry geometry.
MemoryProfileEntry* MemoryProfileTable::GetEntry(int index)
{
    return &EntryTable[index];
}

// Complete PC0064B0E0..0064B0FA; provisional original function identity.
void PcCaptureMemorySpongeLimits()
{
    gPcMemorySpongeLargest = bLargestMalloc(0);
    gPcMemorySpongeSavedSetting = RealTimeFrames;
}

// Complete PC0064B100..0064B10D; provisional original function identity.
void PcResetMemorySpongeLimits()
{
    gPcMemorySpongeLargest = 0;
    gPcMemorySpongeSavedSetting = 0;
}

// Complete PC00662B80..00662BFE; actual cdecl callback+integer arguments.
void PcLoadFrontEndGarage(void (*callback)(int), int parameter)
{
    char filename[128];
    bStrCpy(filename, FEManager::Get()->GetGarageNameFromType());
    ResourceFile* resource = CreateResourceFile(filename, RESOURCE_FILE_FRONTEND, 0, 0, 0);
    FEManager::Get()->SetGarageBackground(resource);
    resource = FEManager::Get()->GetGarageBackground();
    resource->AllocationParams = 0x2007;
    resource->AllocationName = bAllocateSharedString(filename);
    FEManager::Get()->GetGarageBackground()->BeginLoading(callback, parameter);
}

// Complete PC00662C00..00662C36. The caller-supplied integer is unused.
void GameFlowLoadingFrontEndPart1(int parameter )
{
    TheGameFlowManager.SetWaitingForCallback("GameFlowLoadingFrontEndPart2", 0);
    PcLoadFrontEndGarage(&GameFlowLoadingFrontEndPart2, 0);
}

// Native PC loading operations are defined in the PC support source.
void PcFinishRegionInGameSetup();
void LoadLanguageResources(bool,bool,bool,bool);
void LoadPrecullerBooBooScripts();
void LoadAemsInGame(void (*callback)(int),int parameter);
void InitWorldModels();
extern int SkipFE;
extern RaceParameters TheRaceParameters;
extern void* gPcInGameMemoryFile;
extern unsigned int gPcCarPoolKilobytes;
extern unsigned int gPcSplitCarPoolKilobytes;
extern int EmergencySaveMemory;

// Original complete12-byte generated event declaration; dependency credit0.
class ELoadingScreenOn : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        LoadingScreen::LoadingScreenTypes fLoadingType;
    };
    ELoadingScreenOn(LoadingScreen::LoadingScreenTypes pLoadingType);
    virtual ~ELoadingScreenOn();
    virtual const char* GetEventName() const;
private:
    LoadingScreen::LoadingScreenTypes fLoadingType;
};

// Complete PC006667C0..006667E3. Only request[1] is read.
bool RegionLoader::PcHasLoadingStageChanged(const unsigned int* request)
{
    const unsigned int requestedStage = request[1];
    const unsigned int currentStage = mPcLoadingState;
    return EqualEncodedRegionStages(currentStage, requestedStage) != 0x9B35FE3Au;
}

// Complete PC00666AA0..00666CDF; the PC state machine is not the PS2 Phase loop.
void RegionLoader::LoadHandler()
{
    for (;;) {
        mPcLoadingState=AddEncodedRegionStages(mPcLoadingState,0x1974FF09u);
        TheGameFlowManager.ClearWaitingForCallback();
        const unsigned int phase=DecodeRegionStage(mPcLoadingState,mPcLoadingState);
        TheGameFlowManager.SetWaitingForCallback("RegionLoader::LoadHandler",static_cast<int>(phase));
        if (EqualEncodedRegionStages(mPcLoadingState,0x1974FF09u)!=0x9B35FE3Au) {
            LoadLanguageResources(true,false,true,false);
            pResourceInGameA=CreateResourceFile("Global\\InGameA.bun",RESOURCE_FILE_INGAME,0,0,0);
            pResourceInGameA->SetAllocationParams(0x2000,"Global\\InGameA.bun");
            pResourceInGameA->BeginLoading(0,0);
            pResourceInGameSplitScreen=0;
            if (FEDatabase->IsSplitScreenMode()) {
                ResourceFile* resource=CreateResourceFile("Global\\InGameSplitScreen.bun",RESOURCE_FILE_INGAME,0,0,0);
                resource->BeginLoading(0,0);
                pResourceInGameSplitScreen=resource;
            }
            ResourceFile* resource=CreateResourceFile("GLOBAL\\INGAMEB.LZC",RESOURCE_FILE_INGAME,9,0,0);
            resource->BeginLoading(static_cast<void (*)(int)>(&RegionLoader::LoadHandler),reinterpret_cast<int>(this));
            pResourceInGameB=resource;
            bFreeSharedString(resource->Filename);
            resource->Filename=bAllocateSharedString("GLOBAL\\INGAMEB.BUN");
            PcFinishRegionInGameSetup();
            return;
        }
        if (EqualEncodedRegionStages(mPcLoadingState,0xCDA340F8u)!=0x9B35FE3Au) {
            char basefilename[32];
            char filename[32];
            bSPrintf(basefilename,"TRACKS\\%s.BUN",TrackInfo::LoadedTrackInfo->RegionName);
            GetTODFilename(GetCurrentTimeOfDay(),basefilename,filename,32);
            ResourceFile* resource=CreateResourceFile(filename,RESOURCE_FILE_TRACK,1,0,0);
            resource->BeginLoading(static_cast<void (*)(int)>(&RegionLoader::LoadHandler),reinterpret_cast<int>(this));
            pResourceRegion=resource;
            return;
        }
        if (EqualEncodedRegionStages(mPcLoadingState,0xEFF164CBu)!=0x9B35FE3Au) {
            LoadPrecullerBooBooScripts();
            LoadAemsInGame(static_cast<void (*)(int)>(&RegionLoader::LoadHandler),reinterpret_cast<int>(this));
            return;
        }
        if (EqualEncodedRegionStages(mPcLoadingState,0x98667B3Eu)!=0x9B35FE3Au)
            continue;
        unsigned int request[2]; // Native request[0] is not initialized or consumed.
        request[1]=0x3B65DB35u;
        if (PcHasLoadingStageChanged(request)) {
            TheGameFlowManager.ClearWaitingForCallback();
            FinishedLoading();
        }
        return;
    }
}

// Complete PC00666CE0..00666CFD. Phase is not written by this PC constructor.
TrackLoader::TrackLoader() : mPcLoadingState(0x6C0F87BFu)
{
    mPcLoadingState=EncodeTrackStage(0,0);
}

// Complete PC00666D00..00666DD5.
#pragma optimize("s", on)
void TrackLoader::LoadHandler()
{
    for (;;) {
        mPcLoadingState=AddEncodedTrackStages(mPcLoadingState,0x6E1DA6ACu);
        TheGameFlowManager.ClearWaitingForCallback();
        const unsigned int phase=DecodeTrackStage(mPcLoadingState,mPcLoadingState);
        TheGameFlowManager.SetWaitingForCallback("TrackLoader::LoadHandler",static_cast<int>(phase));
        if (EqualEncodedTrackStages(mPcLoadingState,0x6E1DA6ACu)!=0x6C0F87BFu) {
            TheGameFlowManager.SetState(GAMEFLOW_STATE_LOADING_TRACK);
            continue;
        }
        if (EqualEncodedTrackStages(mPcLoadingState,0xBF068911u)!=0x6C0F87BFu)
            continue;
        if (EqualEncodedTrackStages(mPcLoadingState,0x3E058902u)!=0x6C0F87BFu) {
            InitWorldModels();
            TheGameFlowManager.ClearWaitingForCallback();
            FinishedLoading();
        }
        return;
    }
}
#pragma optimize("", on)

void* LoadMemoryFile(const char* filename);

// Complete PC00666DE0..00666F4B; the observed selector here reads SkipFE.
void RegionLoader::BeginLoading()
{
    const int track=TheRaceParameters.TrackNumber;
    TheGameFlowManager.SetState(GAMEFLOW_STATE_LOADING_REGION);
    TrackInfo::LoadedTrackInfo=TrackInfo::GetTrackInfo(track);
    SetLeakDetector();
    gPcInGameMemoryFile=LoadMemoryFile("Global\\InGameMemoryFile.bin");
    WWorld::Init();
    int mode;
    if (SkipFE)
        mode=replaySplitScreen!=0;
    else if (TheOnlineManager.IsOnlineRace())
        mode=2;
    else
        mode=FEDatabase->IsSplitScreenMode()?1:0;
    const bool two_player=mode==1;
    unsigned int pool_size=gPcCarPoolKilobytes;
    if (two_player)
        pool_size=gPcSplitCarPoolKilobytes;
    if (EmergencySaveMemory)
        pool_size-=0x100u;
    TheCarLoader.SetMemoryPoolSize(static_cast<int>(pool_size<<10));
    TheCarLoader.SetLoadingMode(CarLoader::MODE_IN_GAME,two_player);
    new ELoadingScreenOn(static_cast<LoadingScreen::LoadingScreenTypes>(1));
    mPcLoadingState=0x9B35FE3Au;
    LoadHandler();
}

// Complete PC00666FA0..00666FD5. No second authored TrackLoader body is credited.
void BeginGameFlowLoadTrack()
{
    TheGameFlowManager.SetState(GAMEFLOW_STATE_LOADING_TRACK);
    TheTrackLoader.mPcLoadingState=EncodeTrackStage(0,0);
    TrackInfo::LoadedTrackInfo=TrackInfo::GetTrackInfo(TheRaceParameters.TrackNumber);
    TheTrackLoader.LoadHandler();
}

void UnloadAemsInGame();
void eUnloadAllStreamingTextures(const char* filename);
void PcFinishRegionUnload(); // Actual no-argument native006DE1F0; dependency0.
const char* GetLoadingScreenPackageName();
extern const char* pcLoadingScreenPackageName; // Existing frontend binding008F7EEC.
extern const char* gPcDragHudTexturePack;
extern const char* gPcRaceHudTexturePack;
extern const char* gPcSplitScreenHudTexturePack;
extern const char* gPcSplitScreenDragHudTexturePack;
extern const char* gPcDynamicTexturePack;
extern unsigned int gPcRegionUnloadGeneration;

// Original source-local boundary, completely inlined at00662810..00662829.
void UnloadMemoryFile(void* memory_file)
{
    if (memory_file) {
        RemoveMemoryFile(memory_file);
        bFree(memory_file);
    }
}

// Complete PC00664250..00664299 +006642A0..00664424.
void RegionLoader::Unload()
{
    TheGameFlowManager.SetState(GAMEFLOW_STATE_UNLOADING_REGION);
    TheTrackStreamer.HibernateStreamingSections();
    TheTrackStreamer.UnloadEverything();
    gEmitterSystem.KillEverything();
    WWorld::Get().Close();
    while (g_pEAXSound->AreResourceLoadsPending()) {
        g_pEAXSound->Update(0.1f);
        CheckQueuedFileCallbacks();
        StartQueuedFileReading();
    }
    UnloadAemsInGame();
    eUnloadAllStreamingTextures(gPcDragHudTexturePack);
    eUnloadAllStreamingTextures(gPcRaceHudTexturePack);
    eUnloadAllStreamingTextures(gPcSplitScreenHudTexturePack);
    eUnloadAllStreamingTextures(gPcSplitScreenDragHudTexturePack);
    eUnloadAllStreamingTextures(gPcDynamicTexturePack);
    UnloadResourceFile(pResourceRegion);
    UnloadResourceFile(pResourceInGameB);
    if (pResourceInGameSplitScreen)
        UnloadResourceFile(pResourceInGameSplitScreen);
    UnloadResourceFile(pResourceInGameA);
    pResourceRegion=0;
    pResourceInGameB=0;
    pResourceInGameSplitScreen=0;
    pResourceInGameA=0;
    TheTrackStreamer.MakeSpaceInPool(1,true);
    LoadLanguageResources(true,false,false,false);
    TrackInfo::LoadedTrackInfo=TrackInfo::GetTrackInfo(0);
    TheSlotPoolManager.CleanupExpandedSlotPools();
    bFileFlushCachedFiles();
    PcFinishRegionUnload();
    ++gPcRegionUnloadGeneration;
}

// Complete PC006627E0..006628E7; end pointers are refreshed after each HUD call.
void FinishedGameLoading()
{
    int loading=TheCarLoader.IsLoadingInProgress();
    TheGameFlowManager.SetState(GAMEFLOW_STATE_RACING);
    while (loading) {
        THREAD_yield(8);
        ServiceResourceLoading();
        loading=TheCarLoader.IsLoadingInProgress();
    }
    UnloadMemoryFile(gPcInGameMemoryFile);
    gPcInGameMemoryFile=0;
    TheCarLoader.DefragmentPool();
    Scheduler::Get().Synchronize(RealTimer);
    const char* load_screen=GetLoadingScreenPackageName();
    if (cFEng::Get()->IsPackageInControl(pcLoadingScreenPackageName) ||
        cFEng::Get()->IsPackageInControl(load_screen))
        GameFlowClearFEngLoadingScreen();
    IHud** iter=IHud::GetList().begin();
    IHud** end=IHud::GetList().end();
    TheDemoDiscManager.StartPlayTimer();
    while (iter!=end) {
        (*iter)->JoyEnable();
        ++iter;
        end=IHud::GetList().end();
    }
    PcCaptureMemorySpongeLimits();
}

// Original complete memory-file boundary, inlined in both region/global loading.
void* LoadMemoryFile(const char* filename)
{
    const int file_size=bFileSize(filename);
    void* memory_file=bMalloc(file_size,0x1040);
    AddQueuedFile(memory_file,filename,0,file_size,&LoadMemoryFileCallback,reinterpret_cast<int>(memory_file),0);
    return memory_file;
}

void MiniMainLoop();
void eFixUpTables();
void eInitFEEnvMapPlat();
void InitCarEffects();
void InitGarageCarLoaders();
bool PcUsesAlternateSlusCode(); // Existing root body006CBB60, one credit there.
unsigned long PcSetControlledThreadRunning(int running);

// Complete PC00664B80..00664CB4. Public original ClearControllerError(4)
// expresses the native two DWORD zero stores over the eight bool elements.
void BeginGameFlowLoadingFrontEnd()
{
    TheGameFlowManager.SetState(GAMEFLOW_STATE_LOADING_FRONTEND);
    TheRaceParameters.InitWithDefaults();
    new ELoadingScreenOn(static_cast<LoadingScreen::LoadingScreenTypes>(0));
    FEManager::Get()->ClearControllerError(4);
    MiniMainLoop();
    TheCarLoader.SetLoadingMode(CarLoader::MODE_FRONT_END,0);
    LoadLanguageResources(true,true,false,false);
    ResourceFile* frontA = CreateResourceFile("FRONTEND\\FRONTA.BUN", RESOURCE_FILE_FRONTEND, 0, 0, 0);
    frontA->BeginLoading(0, 0);
    TheGameFlowManager.SetWaitingForCallback("GameFlowLoadingFrontEndPart1",0);
    ResourceFile* resource=CreateResourceFile("FRONTEND\\FRONTB.LZC",RESOURCE_FILE_FRONTEND,9,0,0);
    resource->BeginLoading(&GameFlowLoadingFrontEndPart1,0);
    resource->AllocationParams = 0x2007;
    resource->AllocationName = bAllocateSharedString("FRONTEND\\FRONTB.LZC");
    bFreeSharedString(resource->Filename);
    resource->Filename=bAllocateSharedString("FRONTEND\\FRONTB.BUN");
}

// Complete PC0064B6D0..0064B765; the thread control return value is unused.
void EndGameFlowLoadingFrontEnd()
{
    eFixUpTables();
    eInitFEEnvMapPlat();
    InitCarEffects();
    InitGarageCarLoaders();
    new ELoadingScreenOff();
    FEManager::Get()->StartFE();
    EAXSound* sound=g_pEAXSound;
    TheGameFlowManager.SetState(GAMEFLOW_STATE_IN_FRONTEND);
    sound->StartSND11();
    if (PcUsesAlternateSlusCode())
        PcSetControlledThreadRunning(1);
}

void SoundPause(bool pause,eSNDPAUSE_REASON reason);
enum eSNDCTLSTATE;
void SetSoundControlState(bool on,eSNDCTLSTATE state,char* reason);
void ServiceSpaceNodes();
void eDisplayFrame();
void eWaitUntilRenderingDone();
void CloseWorldModels();
void SunTrackUnloader();
void NotifySkyUnloader();
void CloseSound();
void ResetRenderEggs();
void eRemoveFEEnvMapPlat();
void CleanUpGarageCarLoaders();
void CloseCarEffects();
void UnloadAemsFrontEnd();
namespace Sim { void Shutdown(); }
namespace SoundConn { void RestoreServices(); }
namespace RenderConn { void RestoreServices(); }
namespace WorldConn { void RestoreServices(); }
extern unsigned int gPcTrackUnloadFlag;

// Existing complete PC-specific generated declaration, source credit0 here.



// Complete PC006617E0..006619A7. The actual World destructor/free boundaries
// are explicit; no allocation or complete World field layout is inferred.
void TrackLoader::Unload()
{
    TheGameFlowManager.SetState(GAMEFLOW_STATE_UNLOADING_TRACK);
    SoundPause(false,eSNDPAUSE_QUITTOFE);
    SetSoundControlState(false,static_cast<eSNDCTLSTATE>(0),const_cast<char*>("TrackLoader::Unload"));
    cFEng::Get()->QueuePackagePop(0);
    cFEng::Get()->ServiceFengOnly();
    EAXSound* sound=g_pEAXSound;
    PcResetMemorySpongeLimits();
    sound->StopSND11();
    TheAnimPlayer.KillWorldAnimScene(true,false);
    ServiceSpaceNodes();
    ServiceSpaceNodes();
    IVisualTreatment* visual=IVisualTreatment::Get();
    visual->Reset();
    visual->SetState(IVisualTreatment::FE_LOOK);
    CloseVisualTreatment();
    if (TheOnlineManager.IsOnlineRace())
        TheOnlineManager.EndOnlineRace(true);
    Sim::Shutdown();
    SoundConn::RestoreServices();
    RenderConn::RestoreServices();
    World* world=pCurrentWorld;
    if (world) {
        world->~World();
        std::free(world);
    }
    pCurrentWorld=0;
    TheCarLoader.UnloadEverything();
    FEManager::Get()->Update();
    eDisplayFrame();
    eWaitUntilRenderingDone();
    CloseWorldModels();
    SunTrackUnloader();
    NotifySkyUnloader();
    CloseTopologyAndSceneryGroups();
    CloseSound();
    WorldConn::RestoreServices();
    TheSlotPoolManager.CleanupExpandedSlotPools();
    bWaitUntilAsyncDone(0);
    const bool replay=Joylog::IsReplaying()!=0;
    unsigned int seed=bDefaultSeed;
    SkipFE=0;
    if (replay)
        seed=static_cast<unsigned int>(Joylog::GetData(32,JOYLOG_CHANNEL_RANDOM));
    Joylog::AddData(static_cast<int>(seed),32,JOYLOG_CHANNEL_RANDOM);
    bDefaultSeed=seed;
    if (!TheRaceParameters.AIDemoMode && !TheRaceParameters.ReplayDemoMode) {
        ResetRenderEggs();
        gEasterEggs.ClearNonPersistent();
    }
    gPcTrackUnloadFlag=0;
}

// Complete PC00667010..0066724A. The PC permanent-file flag has provisional
// visibility corrected independently; all original private fields stay private.
void BeginGameFlowUnloadingFrontEnd()
{
    EAXSound* sound=g_pEAXSound;
    TheGameFlowManager.SetState(GAMEFLOW_STATE_UNLOADING_FRONTEND);
    sound->StopSND11();
    eWaitUntilRenderingDone();
    FEManager::Get()->StopFE();
    eRemoveFEEnvMapPlat();
    CleanUpGarageCarLoaders();
    TheCarLoader.UnloadEverything();
    if (TheTrackStreamer.PermFileLoading) {
        new EFadeScreenOn(true);
        while (TheTrackStreamer.PermFileLoading)
            MiniMainLoop();
        if (cFEng::Get()->IsPackagePushed("FadeScreen.fng"))
            cFEng::Get()->PopNoControlPackage("FadeScreen.fng");
    }
    if (IsQueuedFileBusy()) {
        BlockWhileQueuedFileBusy();
    }
    NotifySkyUnloader();
    CloseCarEffects();
    UnloadAemsFrontEnd();
    while (ResourceFile* resource=FindResourceFile(RESOURCE_FILE_FRONTEND))
        UnloadResourceFile(resource);
    LoadLanguageResources(true,false,false,false);
    gEmitterSystem.KillEverything();
    TheSlotPoolManager.CleanupExpandedSlotPools();
    UnloadFrontEndVault();
    bWaitUntilAsyncDone(0);
    bFileFlushCachedFiles();
    TheGameFlowManager.SetSingleFunction(&BeginGameFlowLoadRegion,"LoadingRegion");
    if (PcUsesAlternateSlusCode())
        PcSetControlledThreadRunning(0);
}

void InitLocalization();
void LoadCurrentLanguage();
bool eIsWidescreen();
struct TextureInfo;
TextureInfo* GetTextureInfo(unsigned int hash,int defaultIfMissing,int allowUnloaded);
int eLoadStreamingTexturePack(const char*,void (*)(unsigned int),unsigned int,int);
void eWaitForStreamingTexturePackLoading(const char*);
void eLoadStreamingTexture(unsigned int*,int,void (*)(unsigned int),unsigned int,int);
int eLoadStreamingSolidPack(const char*,void (*)(unsigned int),unsigned int,int);
void eWaitForStreamingSolidPackLoading(const char*);
void GenerateMissingCarParts();
void InitializeSoundLoad();
extern void* gPcBootMemoryFile;
extern const char* gPcBrakeGeometryPath;
extern const char* gPcBrakeTexturePath;
extern const char* gPcCarTexturePath;
extern const char* gPcWheelTexturePath;
extern const char* gPcWheelGeometryPath;
extern const char* gPcSpoilerGeometryPath;
extern const char* gPcCarreraSpoilerPath;
extern const char* gPcHatchSpoilerPath;
extern const char* gPcPorscheSpoilerPath;
extern const char* gPcRoofGeometryPath;

// Complete PC00664780..00664B7A; native32-bit pool arithmetic wraps explicitly.
void LoadGlobalChunks()
{
    gPcBootMemoryFile=LoadMemoryFile("Global\\GlobalMemoryFile.bin");
    BlockUntilMemoryFileLoaded(gPcBootMemoryFile);
    InitLocalization();
    int buf_size;
    void* buf=bGetFile("GLOBAL\\ATTRIBUTES.BIN",&buf_size,0x1040);
    generalAttributeVault=InitializeSingleAttributeVault(buf,"db",0,0);
    bFree(buf);
    ResourceFile* resource=CreateResourceFile("GLOBAL\\GLOBALB.LZC",RESOURCE_FILE_GLOBAL,9,0,0);
    resource->BeginLoading(0,0);
    bFreeSharedString(resource->Filename);
    resource->Filename=bAllocateSharedString("GLOBAL\\GLOBALB.BUN");
    CreateResourceFile(gPcBrakeGeometryPath,RESOURCE_FILE_CAR,0,0,0)->BeginLoading(0,0);
    CreateResourceFile(gPcBrakeTexturePath,RESOURCE_FILE_CAR,0,0,0)->BeginLoading(0,0);
    WaitForResourceLoadingComplete();
    eLoadStreamingTexturePack(gPcDynamicTexturePack,0,0,0);
    eWaitForStreamingTexturePackLoading(gPcDynamicTexturePack);
    LoadCurrentLanguage();
    const char* displayPack=eIsWidescreen()?"GLOBAL\\WIDESCREEN_GLOBAL.BUN":"GLOBAL\\THINSCREEN_GLOBAL.BUN";
    CreateResourceFile(displayPack,RESOURCE_FILE_GLOBAL,0,0,0)->BeginLoading(0,0);
    if (!GetTextureInfo(0xAB0E817Du,0,0)) {
        unsigned int texture=0xAB0E817Du;
        eLoadStreamingTexture(&texture,1,0,0,0);
    }
    WaitForResourceLoadingComplete();
    IVisualTreatment* visual=IVisualTreatment::Get();
    visual->Reset();
    visual->SetState(IVisualTreatment::FE_LOOK);
    eDisplayFrame();
    eLoadStreamingTexturePack(gPcCarTexturePath,0,0,0);
    eLoadStreamingTexturePack(gPcWheelTexturePath,0,0,0);
    eLoadStreamingSolidPack(gPcWheelGeometryPath,0,0,0);
    eLoadStreamingSolidPack(gPcSpoilerGeometryPath,0,0,0);
    eLoadStreamingSolidPack(gPcCarreraSpoilerPath,0,0,0);
    eLoadStreamingSolidPack(gPcHatchSpoilerPath,0,0,0);
    eLoadStreamingSolidPack(gPcPorscheSpoilerPath,0,0,0);
    eLoadStreamingSolidPack(gPcRoofGeometryPath,0,0,0);
    eWaitForStreamingTexturePackLoading(0);
    eWaitForStreamingSolidPackLoading(0);
    WaitForResourceLoadingComplete();
    GenerateMissingCarParts();
    unsigned int pool_size=gPcCarPoolKilobytes<<10;
    unsigned int streaming_base=0x07EF4000u;
    if (EmergencySaveMemory) {
        pool_size-=0x40000u;
        streaming_base=0x07EB4000u;
    }
    TheTrackStreamer.InitMemoryPool(static_cast<int>(streaming_base+pool_size));
    CarLoaderMemoryPoolNumber=7;
    TheCarLoader.SetMemoryPoolSize(static_cast<int>(pool_size));
    InitializeSoundLoad();
    BlockWhileQueuedFileBusy();
    UnloadMemoryFile(gPcBootMemoryFile);
    gPcBootMemoryFile=0;
    const bool sunset_file=bFileExists("TRACKS/L2RA_Sunset.BUN")!=0;
    if (Joylog::IsCapturing())
        Joylog::AddData(sunset_file,8,JOYLOG_CHANNEL_CONFIG);
    else if (Joylog::IsReplaying() &&
             (Joylog::GetData(8,JOYLOG_CHANNEL_CONFIG)!=0)!=sunset_file)
        bBreak();
    LoadFrontEndVault(true);
}

// Complete PC00667250..006672CE. Values other than0/1 only unload.
void BeginGameFlowUnloadTrack(int parameter)
{
    TheTrackLoader.Unload();
    TheRegionLoader.Unload();
    switch (parameter)
    {
    case 0:
        TheGameFlowManager.LoadFrontend();
        break;
    case 1:
        SetLeakDetector();
        TheGameFlowManager.SetSingleFunction(&BeginGameFlowLoadRegion, "LoadingRegion");
        break;
    }
}

// Complete PC006672D0..00667338. Retain the pre-existing R25 provisional name.
void GameFlowManager::PcReloadTrackForEvent()
{
    TheTrackLoader.Unload();
    TheRegionLoader.Unload();
    SetLeakDetector();
    TheGameFlowManager.SetSingleFunction(&BeginGameFlowLoadRegion,"LoadingRegion");
}

// Complete PC00667340..0066735E; this PC method uses the global manager.
void GameFlowManager::UnloadTrack()
{
    TheTrackLoader.Unload();
    TheRegionLoader.Unload();
    TheGameFlowManager.LoadFrontend();
}

extern bool gPcLoadingBarPaused;

// Existing original generated12-byte event declaration; no new lifecycle credit.
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};

// Complete PC0064B770..0064B84D; the native loading probe really returns bool.
void PcHandleTrackLoadingBar()
{
    if (!gPcLoadingBarPaused) {
        if (Sim::GetState()!=Sim::STATE_ACTIVE || !TheTrackStreamer.PcCheckLoadingBar())
            return;
        gPcLoadingBarPaused=true;
        FEManager::RequestPauseSimulation("TrackStreamerLoadingBar");
        new EFadeScreenOn(true);
    } else if (!TheTrackStreamer.PcCheckLoadingBar()) {
        gPcLoadingBarPaused=false;
        new EFadeScreenOff(0x0016A259);
        FEManager::RequestUnPauseSimulation("TrackStreamerLoadingBar");
    }
}

// Complete PC0064B850..0064B871; real exit-demo frontend handoff.
void PcLaunchDemoMarketingScreen()
{
    cFEng* frontend=cFEng::Get();
    TheGameFlowManager.SetState(GAMEFLOW_STATE_EXIT_DEMO_DISC);
    frontend->QueuePackageSwitch("Marketing1.fng",15,0,false);
}

// Native loader/static data. Names without original proof remain in the journal.
#pragma bss_seg(push, ".bss$W42")
unsigned char frontendLoadingPhaseDone;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$Z21")
unsigned int replaySplitScreen;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$310")
int gPcMemorySpongeLargest;
#pragma bss_seg()
#pragma bss_seg(".bss$311")
int gPcMemorySpongeSavedSetting;
#pragma bss_seg()
void* gPcInGameMemoryFile = 0;
unsigned int gPcCarPoolKilobytes = 50000u;
unsigned int gPcSplitCarPoolKilobytes = 1u;

unsigned int gPcRegionUnloadGeneration = 1u;
#pragma bss_seg(push, ".bss$W11")
unsigned int gPcTrackUnloadFlag;
#pragma bss_seg(pop)
void* gPcBootMemoryFile = 0;
bool gPcLoadingBarPaused = false;
Attrib::Vault* generalAttributeVault = 0;
#pragma bss_seg(".bss$313")
int LeakDetectorFreeMemory;
#pragma bss_seg()
#pragma bss_seg(".bss$314")
int LeakDetectorLargestAlloc;
#pragma bss_seg()
#pragma bss_seg(".bss$315")
int LeakDetectorAllocationNumber;
#pragma bss_seg()
const char* gPcWheelGeometryPath = "CARS\\WHEELS\\GEOMETRY.BIN";
const char* gPcSpoilerGeometryPath = "CARS\\SPOILER\\GEOMETRY.BIN";
const char* gPcCarreraSpoilerPath = "CARS\\SPOILER_CARRERA\\GEOMETRY.BIN";
const char* gPcHatchSpoilerPath = "CARS\\SPOILER_HATCH\\GEOMETRY.BIN";
const char* gPcPorscheSpoilerPath = "CARS\\SPOILER_PORSCHES\\GEOMETRY.BIN";
const char* gPcRoofGeometryPath = "CARS\\ROOF\\GEOMETRY.BIN";
const char* gPcBrakeGeometryPath = "CARS\\BRAKES\\GEOMETRY.BIN";
const char* gPcBrakeTexturePath = "CARS\\BRAKES\\TEXTURES.BIN";
const char* gPcCarTexturePath = "CARS\\TEXTURES.BIN";
const char* gPcWheelTexturePath = "CARS\\WHEELS\\TEXTURES.BIN";
const char* gPcDynamicTexturePack = "GLOBAL\\DYNTEX.BIN";
const char* gPcDragHudTexturePack = "GLOBAL\\HUDTEXDRAG.BIN";
const char* gPcRaceHudTexturePack = "GLOBAL\\HUDTEXRACE.BIN";
const char* gPcSplitScreenHudTexturePack = "GLOBAL\\HUDTEXSPLIT.BIN";
const char* gPcSplitScreenDragHudTexturePack = "GLOBAL\\HUDTEXDRAGSPLIT.BIN";

// Complete native constructor; Phase and resource pointers are untouched here.
RegionLoader::RegionLoader() : mPcLoadingState(0x9B35FE3Au)
{
    mPcLoadingState = EncodeRegionStage(0, 0);
}
#pragma section(".data$GL1", read, write)
__declspec(allocate(".data$GL1")) RegionLoader TheRegionLoader;
#pragma section(".data$GL2", read, write)
__declspec(allocate(".data$GL2")) TrackLoader TheTrackLoader;

// Independently called PC boundaries are actual RET bodies. Their original
// owner/classification is unresolved and they receive no authored-function credit.
void PcFinishRegionInGameSetup()
{
}
void PcFinishRegionUnload()
{
}

GameFlowManager::~GameFlowManager() {}

#include "../World/World.hpp"
#include "../World/WorldConn.h"
#include "../Render/RenderConn.h"
#include "../EAXSound/SoundConn.h"
#include <new>

void SunTrackLoader();
void StartWorldAnimations();
void ActivateAnyRenderEggs();
namespace SimpleModelAnim { void SynchronizeAnimationTimes(); }
extern int DisableSoundUpdate;
extern int WeHaveCheckedIfJR2ServerExists;

void BeginWorldLoad()
{
    if (SkipFE && cFEng::Get()->IsPackageInControl(LoadingBootName))
        cFEng::Get()->QueuePackagePop(1);

    eFixUpTables();
    EstablishRemoteCaffeineConnection();
    TheTrackLoader.InitTopologyAndSceneryGroups();
    SunTrackLoader();
    WeHaveCheckedIfJR2ServerExists=0;
    if (!TheRaceParameters.AIDemoMode && !TheRaceParameters.ReplayDemoMode)
        ActivateAnyRenderEggs();
    if (TheOnlineManager.IsOnlineRace())
        TheOnlineManager.TrackLoaded();
    WorldConn::InitServices();
    RenderConn::InitServices();
    SoundConn::InitServices();
    g_pEAXSound->StartSND11();
    StartWorldAnimations();
    DisableSoundUpdate=0;
    const std::size_t worldAllocationSize=288;
    static_assert(sizeof(World)<=worldAllocationSize,"World fits its allocation");
    static_assert(__alignof(World)<=__alignof(double),"World allocation alignment");
    if (void* storage=std::malloc(worldAllocationSize))
    {
        try { new (storage) World; }
        catch (...) { std::free(storage); throw; }
    }

    const Sim::eUserMode mode=CalculateSimMode();
    const char* kernel;
    if (TheOnlineManager.IsOnlineRace())
        kernel="OnlineGame";
    else if (!SkipFE && !FEDatabase->IsSplitScreenMode() && FEDatabase->IsCareerMode())
        kernel="CareerGame";
    else
        kernel="QuickGame";
    Sim::Init(UCrc32(kernel),mode);
    SimpleModelAnim::SynchronizeAnimationTimes();
    OpenVisualTreatment();
    IVisualTreatment* visual=IVisualTreatment::Get();
    visual->Reset();
    visual->SetState(IVisualTreatment::HEAT_LOOK);
    TheGameFlowManager.SetSingleFunction(&WaitForSimulation,"WaitForSimulation");
}
