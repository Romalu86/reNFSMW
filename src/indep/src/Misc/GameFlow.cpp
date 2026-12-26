#include "../Identifiers/EngineLimits.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Graphics.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include <cstring>
#include "../../../pc/src/LoadingEncodedIntegers.h"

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
    void AddSize(int size,const char* name0,const char* name1,const char* subsubname);
    int GetEntrySize(int index);
    int GetCurrentHeadingSize();
    int GetTotalSize();
};

void GetBuildVersionName(char* build_version_name)
{
    bStrCpy(build_version_name,"Release");
}

void CodeOverlayLoadingFrontend(void (*callback)(int),int callback_param)
{
    if(callback)callback(callback_param);
}

void MemoryProfileTable::AddEntry(int depth,const char* name,int size)
{
    const int index = NumEntries++;
    MemoryProfileEntry& entry = EntryTable[index];
    entry.Depth = depth;
    entry.Size = size;
    entry.Name = name;
    TotalSize += size;
}

int MemoryProfileTable::FindEntry(const char* name,int depth,int start_index)
{
    for(int i=start_index+1;i<NumEntries;++i) {
        const MemoryProfileEntry& entry=EntryTable[i];
        if(entry.Depth==depth && bStrCmp(entry.Name,name)==0)
            return i;
    }
    return -1;
}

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

void MemoryProfileTable::AddSize(int size,const char* name0,const char* name1,const char* name2)
{
    int index=FindEntry(name0,name1,name2);
    if(index>=0)EntryTable[index].Size+=size;
}

int MemoryProfileTable::GetEntrySize(int index)
{
    int depth=EntryTable[index].Depth;
    int size=EntryTable[index].Size;
    for(int i=index+1;i!=NumEntries&&EntryTable[i].Depth>depth;++i)
        size+=EntryTable[i].Size;
    return size;
}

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

int MemoryProfileTable::GetTotalSize()
{
    int size=0;
    for(int i=0;i<NumEntries;++i)
        if(EntryTable[i].Depth==0)size+=GetEntrySize(i);
    return size;
}

void EnableBarrierSceneryGroup(const char* group_name,bool flip_artwork)
{
    if(!VisibleSectionManager::GetGroupInfo(group_name))return;
    unsigned int hash=bStringHash(group_name);
    TheVisibleSectionManager.EnableGroup(hash);
    EnableSceneryGroup(hash,flip_artwork);
    TheTrackPathManager.EnableBarriers(group_name);
}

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

void GameFlowManager::SetSingleFunction(void (*function)(int),const char* debug_name,int parameter)
{
    if(pSingleFunction)pSingleFunction=0;
    if(WaitingForCallback)WaitingForCallback=false;
    pSingleFunction=function;
    pSingleFunctionName=debug_name;
    SingleFunctionParam=parameter;
}

void GameFlowManager::SetWaitingForCallback(const char* debug_name,int debug_phase)
{
    if(pSingleFunction)pSingleFunction=0;
    if(WaitingForCallback)WaitingForCallback=false;
    WaitingForCallback=true;
    pCallbackName=debug_name;
    CallbackPhase=debug_phase;
}

void GameFlowManager::ClearWaitingForCallback()
{
    if(WaitingForCallback)WaitingForCallback=false;
}

void GameFlowManager::SetState(GameFlowState state)
{
    CurrentGameFlowState=state;
}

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

void GameFlowManager::UnloadFrontend()
{
    SetSingleFunction(&BeginGameFlowUnloadingFrontEnd,"UnloadingFrontEnd");
}

class TrackLoader
{
    int Phase;
public:
    unsigned int mPcLoadingState;
    TrackLoader();
    static void LoadHandler(void* object);
    static void LoadHandler(int object);
    static void LoadHandler(unsigned int object);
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

void TrackLoader::InitTopologyAndSceneryGroups()
{
    if(FindSceneryGroup(bStringHash("SCENERY_GROUP_DOOR")))EnableBarrierSceneryGroup("SCENERY_GROUP_DOOR",false);
    CloseAllGarageDoors();
}

void TrackLoader::CloseTopologyAndSceneryGroups()
{
    TheTrackPathManager.DisableAllBarriers();
    TheVisibleSectionManager.DisableAllGroups();
    DisableAllSceneryGroups();
}

void TrackLoader::FinishedLoading()
{
    TheGameFlowManager.SetSingleFunction(&BeginWorldLoad,"BeginWorldLoad");
}

void InitTopologyAndSceneryGroups() { TheTrackLoader.InitTopologyAndSceneryGroups(); }

void CloseTopologyAndSceneryGroups() { TheTrackLoader.CloseTopologyAndSceneryGroups(); }

void GameFlowLoadingFrontEndPart2(int parameter )
{
    TheGameFlowManager.SetWaitingForCallback("GameFlowLoadingFrontEndPart2",0);
    LoadAemsFrontEnd(&GameFlowLoadingFrontEndPart3,0);
}

class ELoadingScreenOff : public Event
{
public:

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
    static void LoadHandler(int object);
    void Unload();
    bool PcHasLoadingStageChanged(const unsigned int* request);
};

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
bool AddDepFile(const char* filename,void* data,unsigned int bytes);
Attrib::Vault* AddVault(const char* filename,void* data,unsigned int bytes);
void BeginGameFlowLoadingFrontEnd();
void EndGameFlowLoadingFrontEnd();
void BeginGameFlowLoadRegion();
void DelayWaitForLoadingScreen();

extern unsigned char frontendLoadingPhaseDone;

void* HighAttribAlloc::Allocate(unsigned int bytes,const char* name)
{
    if (bytes<=1024u) return gFastMem.Alloc(bytes,name);
    return bMalloc(bytes,B_MEMORY_FROM_TOP);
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
        unsigned int allocFlagsPack=allocHigh?B_MEMORY_ALIGN_64_UINT:B_MEMORY_ALIGN_64_FROM_TOP_UINT;
        int buf_size;
        void* buf=bGetFile("GLOBAL\\FE_ATTRIB.BIN",&buf_size,allocFlagsPack);
        sFrontEndVaultHigh=allocHigh;
        HighAttribAlloc highAllocator;
        unsigned int allocFlagsBin=allocHigh?B_MEMORY_FROM_TOP_UINT:0u;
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

void GameFlowLoadingFrontEndPart3(int loadResult)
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
void GetTODFilename(eTimeOfDay tod,const char* filename_in,char* filename_out,int bufsize_out);
void EstablishRemoteCaffeineConnection();
void BeginGameFlowLoadTrack();
void FinishedGameLoading();
void THREAD_yield(int duration);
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
bool RemoveDepFile(const char* filename);
void RemoveVault(const char* filename);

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

void MaybeDoMemoryProfile()
{
}

void RedoTopologyAndSceneryGroups()
{
    TheTrackLoader.CloseTopologyAndSceneryGroups();
    TheTrackLoader.InitTopologyAndSceneryGroups();
    for(Car* car=pCurrentWorld->CarList.GetHead();car!=pCurrentWorld->CarList.EndOfList();car=car->GetNext()) {
    }
}

bool PcUsesTimeOfDayFileSuffix(const char* platform);
const char* GetTimeOfDaySuffix(eTimeOfDay time);
extern int gPcMemorySpongeLargest;
extern int gPcMemorySpongeSavedSetting;

void GameFlowLoadingFrontEndPart2(int parameter);

void GetTODFilename(eTimeOfDay tod, const char* filename_in, char* filename_out, int bufsize_out )
{
    bStrCpy(filename_out, filename_in);
    if (PcUsesTimeOfDayFileSuffix("PC")) {
        const char* extension_in = bStrStr(filename_in, ".");
        char* extension_out = const_cast<char*>(bStrStr(filename_out, "."));
        bSPrintf(extension_out, "%s%s", GetTimeOfDaySuffix(tod), extension_in);
    }
}

MemoryProfileEntry* MemoryProfileTable::GetEntry(int index)
{
    return &EntryTable[index];
}

void PcCaptureMemorySpongeLimits()
{
    gPcMemorySpongeLargest = bLargestMalloc(0);
    gPcMemorySpongeSavedSetting = RealTimeFrames;
}

void PcResetMemorySpongeLimits()
{
    gPcMemorySpongeLargest = 0;
    gPcMemorySpongeSavedSetting = 0;
}

void PcLoadFrontEndGarage(void (*callback)(int), int parameter)
{
    char filename[128];
    bStrCpy(filename, FEManager::Get()->GetGarageNameFromType());
    ResourceFile* resource = CreateResourceFile(filename, RESOURCE_FILE_FRONTEND, 0, 0, 0);
    FEManager::Get()->SetGarageBackground(resource);
    resource = FEManager::Get()->GetGarageBackground();
    resource->AllocationParams = B_MEMORY_POOL7_ALIGN_128;
    resource->AllocationName = bAllocateSharedString(filename);
    FEManager::Get()->GetGarageBackground()->BeginLoading(callback, parameter);
}

void GameFlowLoadingFrontEndPart1(int parameter )
{
    TheGameFlowManager.SetWaitingForCallback("GameFlowLoadingFrontEndPart2", 0);
    PcLoadFrontEndGarage(&GameFlowLoadingFrontEndPart2, 0);
}

void PcFinishRegionInGameSetup();
void LoadLanguageResources(bool load_global,bool load_frontend,bool load_ingame,bool blocking);
void LoadPrecullerBooBooScripts();
void LoadAemsInGame(void (*callback)(int),int parameter);
void InitWorldModels();
extern int SkipFE;
extern RaceParameters TheRaceParameters;
extern void* gPcInGameMemoryFile;
extern unsigned int gPcCarPoolKilobytes;
extern unsigned int gPcSplitCarPoolKilobytes;
extern int EmergencySaveMemory;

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

bool RegionLoader::PcHasLoadingStageChanged(const unsigned int* request)
{
    const unsigned int requestedStage = request[1];
    const unsigned int currentStage = mPcLoadingState;
    return EqualEncodedRegionStages(currentStage, requestedStage) != REGION_LOADING_STAGE_INITIAL;
}

void RegionLoader::LoadHandler()
{
    for (;;) {
        mPcLoadingState=AddEncodedRegionStages(mPcLoadingState,REGION_LOADING_STAGE_IN_GAME_RESOURCES);
        TheGameFlowManager.ClearWaitingForCallback();
        const unsigned int phase=DecodeRegionStage(mPcLoadingState,mPcLoadingState);
        TheGameFlowManager.SetWaitingForCallback("RegionLoader::LoadHandler",static_cast<int>(phase));
        if (EqualEncodedRegionStages(mPcLoadingState,REGION_LOADING_STAGE_IN_GAME_RESOURCES)!=REGION_LOADING_STAGE_INITIAL) {
            LoadLanguageResources(true,false,true,false);
            pResourceInGameA=CreateResourceFile("Global\\InGameA.bun",RESOURCE_FILE_INGAME,0,0,0);
            pResourceInGameA->SetAllocationParams(B_MEMORY_ALIGN_128,"Global\\InGameA.bun");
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
        if (EqualEncodedRegionStages(mPcLoadingState,REGION_LOADING_STAGE_REGION_BUNDLE)!=REGION_LOADING_STAGE_INITIAL) {
            char basefilename[32];
            char filename[32];
            bSPrintf(basefilename,"TRACKS\\%s.BUN",TrackInfo::LoadedTrackInfo->RegionName);
            GetTODFilename(GetCurrentTimeOfDay(),basefilename,filename,32);
            ResourceFile* resource=CreateResourceFile(filename,RESOURCE_FILE_TRACK,1,0,0);
            resource->BeginLoading(static_cast<void (*)(int)>(&RegionLoader::LoadHandler),reinterpret_cast<int>(this));
            pResourceRegion=resource;
            return;
        }
        if (EqualEncodedRegionStages(mPcLoadingState,REGION_LOADING_STAGE_IN_GAME_SCRIPTS)!=REGION_LOADING_STAGE_INITIAL) {
            LoadPrecullerBooBooScripts();
            LoadAemsInGame(static_cast<void (*)(int)>(&RegionLoader::LoadHandler),reinterpret_cast<int>(this));
            return;
        }
        if (EqualEncodedRegionStages(mPcLoadingState,REGION_LOADING_STAGE_COMPLETION_CHECK)!=REGION_LOADING_STAGE_INITIAL)
            continue;
        unsigned int request[2];
        request[1]=REGION_LOADING_STAGE_COMPLETION_REQUEST;
        if (PcHasLoadingStageChanged(request)) {
            TheGameFlowManager.ClearWaitingForCallback();
            FinishedLoading();
        }
        return;
    }
}

TrackLoader::TrackLoader() : mPcLoadingState(TRACK_LOADING_STAGE_INITIAL)
{
    mPcLoadingState=EncodeTrackStage(0,0);
}

#pragma optimize("s", on)
void TrackLoader::LoadHandler()
{
    for (;;) {
        mPcLoadingState=AddEncodedTrackStages(mPcLoadingState,TRACK_LOADING_STAGE_BEGIN_LOADING_TRACK);
        TheGameFlowManager.ClearWaitingForCallback();
        const unsigned int phase=DecodeTrackStage(mPcLoadingState,mPcLoadingState);
        TheGameFlowManager.SetWaitingForCallback("TrackLoader::LoadHandler",static_cast<int>(phase));
        if (EqualEncodedTrackStages(mPcLoadingState,TRACK_LOADING_STAGE_BEGIN_LOADING_TRACK)!=TRACK_LOADING_STAGE_INITIAL) {
            TheGameFlowManager.SetState(GAMEFLOW_STATE_LOADING_TRACK);
            continue;
        }
        if (EqualEncodedTrackStages(mPcLoadingState,TRACK_LOADING_STAGE_WORLD_SETUP_PENDING)!=TRACK_LOADING_STAGE_INITIAL)
            continue;
        if (EqualEncodedTrackStages(mPcLoadingState,TRACK_LOADING_STAGE_INITIALIZE_WORLD_MODELS)!=TRACK_LOADING_STAGE_INITIAL) {
            InitWorldModels();
            TheGameFlowManager.ClearWaitingForCallback();
            FinishedLoading();
        }
        return;
    }
}
#pragma optimize("", on)

void* LoadMemoryFile(const char* filename);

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
        pool_size-=CAR_POOL_EMERGENCY_REDUCTION_KB;
    TheCarLoader.SetMemoryPoolSize(static_cast<int>(pool_size<<10));
    TheCarLoader.SetLoadingMode(CarLoader::MODE_IN_GAME,two_player);
    new ELoadingScreenOn(static_cast<LoadingScreen::LoadingScreenTypes>(1));
    mPcLoadingState=REGION_LOADING_STAGE_INITIAL;
    LoadHandler();
}

void BeginGameFlowLoadTrack()
{
    TheGameFlowManager.SetState(GAMEFLOW_STATE_LOADING_TRACK);
    TheTrackLoader.mPcLoadingState=EncodeTrackStage(0,0);
    TrackInfo::LoadedTrackInfo=TrackInfo::GetTrackInfo(TheRaceParameters.TrackNumber);
    TheTrackLoader.LoadHandler();
}

void UnloadAemsInGame();
void eUnloadAllStreamingTextures(const char* filename);
void PcFinishRegionUnload();
const char* GetLoadingScreenPackageName();
extern const char* pcLoadingScreenPackageName;
extern const char* gPcDragHudTexturePack;
extern const char* gPcRaceHudTexturePack;
extern const char* gPcSplitScreenHudTexturePack;
extern const char* gPcSplitScreenDragHudTexturePack;
extern const char* gPcDynamicTexturePack;
extern unsigned int gPcRegionUnloadGeneration;

void UnloadMemoryFile(void* memory_file)
{
    if (memory_file) {
        RemoveMemoryFile(memory_file);
        bFree(memory_file);
    }
}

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

void* LoadMemoryFile(const char* filename)
{
    const int file_size=bFileSize(filename);
    void* memory_file=bMalloc(file_size,B_MEMORY_ALIGN_64_FROM_TOP);
    AddQueuedFile(memory_file,filename,0,file_size,&LoadMemoryFileCallback,reinterpret_cast<int>(memory_file),0);
    return memory_file;
}

void MiniMainLoop();
void eFixUpTables();
void eInitFEEnvMapPlat();
void InitCarEffects();
void InitGarageCarLoaders();
bool PcUsesAlternateSlusCode();
unsigned long PcSetControlledThreadRunning(int running);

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
    resource->AllocationParams = B_MEMORY_POOL7_ALIGN_128;
    resource->AllocationName = bAllocateSharedString("FRONTEND\\FRONTB.LZC");
    bFreeSharedString(resource->Filename);
    resource->Filename=bAllocateSharedString("FRONTEND\\FRONTB.BUN");
}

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
int eLoadStreamingTexturePack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num);
void eWaitForStreamingTexturePackLoading(const char* filename);
void eLoadStreamingTexture(unsigned int* name_hash_table,int num_hashes,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num);
int eLoadStreamingSolidPack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num);
void eWaitForStreamingSolidPackLoading(const char* filename);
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

void LoadGlobalChunks()
{
    gPcBootMemoryFile=LoadMemoryFile("Global\\GlobalMemoryFile.bin");
    BlockUntilMemoryFileLoaded(gPcBootMemoryFile);
    InitLocalization();
    int buf_size;
    void* buf=bGetFile("GLOBAL\\ATTRIBUTES.BIN",&buf_size,B_MEMORY_ALIGN_64_FROM_TOP);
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
    if (!GetTextureInfo(TEXTURE_KEY_LOADING,0,0)) {
        unsigned int texture=TEXTURE_KEY_LOADING;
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
    unsigned int streaming_base=TRACK_STREAMING_DEFAULT_BASE;
    if (EmergencySaveMemory) {
        pool_size-=CAR_POOL_EMERGENCY_REDUCTION_BYTES;
        streaming_base=TRACK_STREAMING_EMERGENCY_BASE;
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

void BeginGameFlowUnloadTrack(int destination)
{
    TheTrackLoader.Unload();
    TheRegionLoader.Unload();
    switch (destination)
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

void GameFlowManager::PcReloadTrackForEvent()
{
    TheTrackLoader.Unload();
    TheRegionLoader.Unload();
    SetLeakDetector();
    TheGameFlowManager.SetSingleFunction(&BeginGameFlowLoadRegion,"LoadingRegion");
}

void GameFlowManager::UnloadTrack()
{
    TheTrackLoader.Unload();
    TheRegionLoader.Unload();
    TheGameFlowManager.LoadFrontend();
}

extern bool gPcLoadingBarPaused;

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
        new EFadeScreenOff(FE_KEY_HIDE_INT);
        FEManager::RequestUnPauseSimulation("TrackStreamerLoadingBar");
    }
}

void PcLaunchDemoMarketingScreen()
{
    cFEng* frontend=cFEng::Get();
    TheGameFlowManager.SetState(GAMEFLOW_STATE_EXIT_DEMO_DISC);
    frontend->QueuePackageSwitch("Marketing1.fng",15,0,false);
}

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

RegionLoader::RegionLoader() : mPcLoadingState(REGION_LOADING_STAGE_INITIAL)
{
    mPcLoadingState = EncodeRegionStage(0, 0);
}
#pragma section(".data$GL1", read, write)
__declspec(allocate(".data$GL1")) RegionLoader TheRegionLoader;
#pragma section(".data$GL2", read, write)
__declspec(allocate(".data$GL2")) TrackLoader TheTrackLoader;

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
