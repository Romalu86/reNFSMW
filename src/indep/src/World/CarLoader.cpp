#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/GraphicsValues.hpp"
#include "../Identifiers/MediaLimits.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "CarLoader.hpp"
#include "CarInfo.hpp"
#include "TrackStreamer.hpp"
#include "../ecstasy/eStreamingPack.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/Texture.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../misc/bFile.hpp"
#include "../misc/QueuedFile.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>

enum CarLoadState { CARLOADSTATE_QUEUED, CARLOADSTATE_LOADING, CARLOADSTATE_LOADED };
#pragma bss_seg(push, ".bss$W34")
SlotPool* LoadedTexturePackSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W35")
SlotPool* LoadedSolidPackSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W36")
SlotPool* LoadedSkinLayerSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W37")
SlotPool* LoadedRideInfoSlotPool;
#pragma bss_seg(pop)
int CarLoaderMemoryPoolNumber = -1;
int CarLoaderServiceLoadingDepth;
int UsePrecompositeVinyls;

class LoadedTexturePack : public bTNode<LoadedTexturePack>
{
public:
    const char* Filename;
    unsigned short NumInstances;
    char LoadState, Pad0;
    int MaxHeaderSize;
    eStreamingPack* pStreamingPack;
    LoadedTexturePack(const char* filename,int max_header_size);
    ~LoadedTexturePack();
    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
};
class LoadedSolidPack : public bTNode<LoadedSolidPack>
{
public:
    const char* Filename;
    eStreamingPack* pStreamingPack;
    ResourceFile* pResourceFile;
    unsigned short NumInstances;
    unsigned char LoadState;
    LoadedSolidPack(const char* filename);
    ~LoadedSolidPack();
    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
};
class LoadedSkinLayer : public bTNode<LoadedSkinLayer>
{
public:
    unsigned int NameHash;
    unsigned short NumInstances;
    char LoadState,pad0;
    LoadedSkinLayer(unsigned int name_hash);
    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
};
class LoadedSkin : public bTNode<LoadedSkin>
{
public:
    RideInfo* pRideInfo;
    char LoadStatePerm,LoadStateTemp,DoneComposite;
    int IsPlayerSkin,InFrontEnd;
    LoadedTexturePack* pLoadedTexturesPack;
    LoadedTexturePack* pLoadedVinylsPack;
    int NumLoadedSkinLayersPerm;
    LoadedSkinLayer* LoadedSkinLayersPerm[87];
    int NumLoadedSkinLayersTemp;
    LoadedSkinLayer* LoadedSkinLayersTemp[87];
    LoadedSkin(RideInfo* ride_info,int in_front_end,int is_player_skin);
    int IsLoaded();
    int GetTextureHashes(unsigned int* texture_hashes,int max_texture_hashes,int loadPerm);
};
class LoadedWheel : public bTNode<LoadedWheel>
{
public:
    CarLoadState LoadState,LoadStateSkinPerm,LoadStateSkinTemp;
    unsigned int PartNameHash,TextureBaseNameHash;
    CarPart* pCarPart;
    unsigned int ModelNameHashes[1][5];
    unsigned int SkinNameHashesPerm[4],SkinNameHashesTemp[4];
    LoadedSkinLayer* LoadedSkinLayersPerm[4];
    LoadedSkinLayer* LoadedSkinLayersTemp[4];
private:
    CARPART_LOD mMinLodLevel,mMaxLodLevel;
public:
    LoadedWheel(RideInfo* ride_info,bool frontEnd);

    CARPART_LOD GetMinLodLevel() const { return mMinLodLevel; }
    CARPART_LOD GetMaxLodLevel() const { return mMaxLodLevel; }
};
class LoadedCar : public bTNode<LoadedCar>
{
public:
    CarType Type;
    RideInfo* pRideInfo;
    int InFrontEnd,IsTwoPlayer;
    CarLoadState LoadState;
    LoadedSolidPack* pLoadedSolidPack;
    LoadedCar(RideInfo* ride_info,int in_front_end,int is_two_player);
    int ShouldWeStream();
    int GetModelHashes(unsigned int* model_hashes,int max_model_hashes);
};
class LoadedRideInfo : public bTNode<LoadedRideInfo>
{
public:
    int NumInstances;
    CarLoadState LoadState;
    int HighPriority,PrintedLoading,IsPlayerCar;
    RideInfo TheRideInfo;
    CarTypeInfo* pCarTypeInfo;
    char Name[24];
    LoadedCar* pLoadedCar;
    LoadedWheel* pLoadedWheel;
    LoadedSkin* pLoadedSkin;
    LoadedCar TheLoadedCar;
    LoadedWheel TheLoadedWheel;
    LoadedSkin TheLoadedSkin;
    int ID;
    static int sNextID;
    LoadedRideInfo(RideInfo* ride_info,int in_front_end,int is_two_player,int is_player_car);
    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
};
int LoadedRideInfo::sNextID = 1;
struct _DefragmentParams
{
    int NumCopyStorage;
    int CopyStorageSize[8];
    void* CopyStorageMem[8];
    int LargestAllocationSize;
    char LargestAllocationName[64];
    void* pAllocation;
    void* pNewAllocation;
    char AllocationName[64];
};
#pragma bss_seg(push, ".bss$7A1")
_DefragmentParams DefragmentParams;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A0")
CarLoader TheCarLoader;
#pragma bss_seg(pop)
extern eStreamPackLoader StreamingTexturePackLoader;
extern eStreamPackLoader StreamingSolidPackLoader;
extern float GetDebugRealTime();
unsigned int CarInfo_GetResourceCost(CarType type,bool is_player,bool split_screen);
extern int RealLoopCounter;

CarLoader::CarLoader()
{
    LoadingInProgress=0; LoadingMode=MODE_FRONT_END; InFrontEndFlag=0; TwoPlayerFlag=0;
    StartLoadingTime=0.0f; NumLoadedRideInfos=0; NumAllocatedRideInfos=0;
    MayNeedDefragmentation=0; pCallback=0; MemoryPoolMem=0; MemoryPoolSize=0;
    NumSpongeAllocations=0; NumLoadingSkinLayers=0;
}

CarLoader::~CarLoader() {}

LoadedTexturePack::LoadedTexturePack(const char* filename,int max_header_size)
{
    Filename=bAllocateSharedString(filename);
    NumInstances=0; LoadState=0; Pad0=0;
    MaxHeaderSize=max_header_size; pStreamingPack=0;
    if(bFileSize(Filename)==0) LoadState=CARLOADSTATE_LOADED;
}

LoadedTexturePack::~LoadedTexturePack() { bFreeSharedString(Filename); }

LoadedSolidPack::LoadedSolidPack(const char* filename)
{
    Filename=bAllocateSharedString(filename);
    pStreamingPack=0; pResourceFile=0; NumInstances=0; LoadState=0;
}

LoadedSolidPack::~LoadedSolidPack() { bFreeSharedString(Filename); }

LoadedSkinLayer::LoadedSkinLayer(unsigned int name_hash)
{
    NameHash=name_hash; NumInstances=0; LoadState=0; pad0=0;
}

__declspec(noinline) LoadedSkin::LoadedSkin(RideInfo* ride_info,int in_front_end,int is_player_skin)
{
    pRideInfo=ride_info; IsPlayerSkin=is_player_skin; InFrontEnd=in_front_end;
    LoadStatePerm=0; LoadStateTemp=0; DoneComposite=0;
    pLoadedTexturesPack=0; pLoadedVinylsPack=0; NumLoadedSkinLayersPerm=0;
    std::memset(LoadedSkinLayersPerm,0,sizeof(LoadedSkinLayersPerm));
    NumLoadedSkinLayersTemp=0;
    std::memset(LoadedSkinLayersTemp,0,sizeof(LoadedSkinLayersTemp));
}

__declspec(noinline) LoadedCar::LoadedCar(RideInfo* ride_info,int in_front_end,int is_two_player)
{
    pRideInfo=ride_info; LoadState=CARLOADSTATE_QUEUED; Type=ride_info->Type;
    InFrontEnd=in_front_end; IsTwoPlayer=is_two_player; pLoadedSolidPack=0;
}

LoadedWheel::LoadedWheel(RideInfo* ride_info,bool in_fe)
{
    LoadState=CARLOADSTATE_QUEUED; LoadStateSkinPerm=CARLOADSTATE_QUEUED;
    LoadStateSkinTemp=CARLOADSTATE_QUEUED; PartNameHash=0; TextureBaseNameHash=0; pCarPart=0;
    mMinLodLevel=in_fe ? ride_info->GetMinFELodLevel() : ride_info->GetMinLodLevel();
    mMaxLodLevel=in_fe ? ride_info->GetMaxFELodLevel() : ride_info->GetMaxLodLevel();
    std::memset(ModelNameHashes,0,sizeof(ModelNameHashes));
    std::memset(SkinNameHashesPerm,0,sizeof(SkinNameHashesPerm));
    std::memset(SkinNameHashesTemp,0,sizeof(SkinNameHashesTemp));
    std::memset(LoadedSkinLayersPerm,0,sizeof(LoadedSkinLayersPerm));
    std::memset(LoadedSkinLayersTemp,0,sizeof(LoadedSkinLayersTemp));
    CarPart* part=ride_info->GetInstalledPart(66);
    if(!part) { LoadState=LoadStateSkinPerm=LoadStateSkinTemp=CARLOADSTATE_LOADED; return; }
    pCarPart=part; PartNameHash=part->GetPartNameHash();
    TextureBaseNameHash=part->GetTextureNameHash();
    if(part->GetCarTypeNameHash()!=bStringHash("WHEELS"))
    { LoadState=LoadStateSkinPerm=LoadStateSkinTemp=CARLOADSTATE_LOADED; return; }
    for(int lod=static_cast<int>(mMinLodLevel);lod<=static_cast<int>(mMaxLodLevel);++lod)
        ModelNameHashes[0][lod]=part->GetModelNameHash(0,lod);
    if(TextureBaseNameHash) SkinNameHashesPerm[0]=bStringHash("_WHEEL",TextureBaseNameHash);
}

LoadedRideInfo::LoadedRideInfo(RideInfo* ride_info,int in_front_end,int is_two_player,int is_player_car)
    : TheRideInfo(*ride_info), TheLoadedCar(&TheRideInfo,in_front_end,is_two_player),
      TheLoadedWheel(&TheRideInfo,in_front_end!=0), TheLoadedSkin(&TheRideInfo,in_front_end,is_player_car)
{
    NumInstances=0; LoadState=CARLOADSTATE_QUEUED; PrintedLoading=0; HighPriority=0;
    pCarTypeInfo=&CarTypeInfoArray[static_cast<int>(ride_info->Type)];
    ID=sNextID++;
    pLoadedWheel=&TheLoadedWheel; pLoadedSkin=&TheLoadedSkin; pLoadedCar=&TheLoadedCar;
    bSPrintf(Name,"%s(%d)",pCarTypeInfo->CarTypeName,ID);
}

void InitCarLoader()
{
    LoadedTexturePackSlotPool=bNewSlotPool(24,60,"CarLoadedTexturePackSlotPool",0);
    LoadedSolidPackSlotPool=bNewSlotPool(24,60,"CarLoadedSolidPackSlotPool",0);
    LoadedSkinLayerSlotPool=bNewSlotPool(16,1500,"CarLoadedSkinLayerSlotPool",0);
    LoadedRideInfoSlotPool=bNewSlotPool(1748,40,"CarLoadedRideInfoSlotPool",0);
}

void CloseCarLoader()
{
    bDeleteSlotPool(LoadedTexturePackSlotPool);
    LoadedTexturePackSlotPool=0;
    bDeleteSlotPool(LoadedSolidPackSlotPool);
    LoadedSolidPackSlotPool=0;
    bDeleteSlotPool(LoadedSkinLayerSlotPool);
    LoadedSkinLayerSlotPool=0;
    bDeleteSlotPool(LoadedRideInfoSlotPool);
    LoadedRideInfoSlotPool=0;
    TheCarLoader.SetMemoryPoolSize(0);
}

void LoadedTexturePack::operator delete(void* ptr) { bFree(LoadedTexturePackSlotPool,ptr); }

void* LoadedTexturePack::operator new(unsigned int size) { return bOMalloc(LoadedTexturePackSlotPool); }

void LoadedSolidPack::operator delete(void* ptr) { bFree(LoadedSolidPackSlotPool,ptr); }

void* LoadedSolidPack::operator new(unsigned int size) { return bOMalloc(LoadedSolidPackSlotPool); }

void LoadedSkinLayer::operator delete(void* ptr) { bFree(LoadedSkinLayerSlotPool,ptr); }

void* LoadedSkinLayer::operator new(unsigned int size) { return bOMalloc(LoadedSkinLayerSlotPool); }

void LoadedRideInfo::operator delete(void* ptr) { bFree(LoadedRideInfoSlotPool,ptr); }

void* LoadedRideInfo::operator new(unsigned int size) { return bOMalloc(LoadedRideInfoSlotPool); }

int LoadedSkin::IsLoaded()
{
    return LoadStatePerm==CARLOADSTATE_LOADED &&
        LoadStateTemp==CARLOADSTATE_LOADED && DoneComposite!=0;
}

void CarLoader::SetLoadingMode(eLoadingMode mode,int two_player_flag)
{
    LoadingMode=mode; InFrontEndFlag=(mode==MODE_FRONT_END); TwoPlayerFlag=two_player_flag;
}

int CarLoader::IsAddressInMemoryPool(void* address)
{
    return MemoryPoolMem && static_cast<unsigned int>(reinterpret_cast<unsigned long>(address))>=
        static_cast<unsigned int>(reinterpret_cast<unsigned long>(MemoryPoolMem)) &&
        static_cast<unsigned int>(reinterpret_cast<unsigned long>(address))<
        static_cast<unsigned int>(reinterpret_cast<unsigned long>(MemoryPoolMem))+MemoryPoolSize;
}

int CarLoader::IsInMemoryPool(LoadedTexturePack* loaded_texture_pack)
{
    return !loaded_texture_pack->pStreamingPack ||
           (MemoryPoolMem && loaded_texture_pack->pStreamingPack->IsHeaderInMemoryPool(MemoryPoolMem, MemoryPoolSize));
}

int CarLoader::GetMemoryEntries(LoadedTexturePack* loaded_texture_pack,void** memory_entries,int num_memory_entries)
{
    if(loaded_texture_pack->pStreamingPack) num_memory_entries=loaded_texture_pack->pStreamingPack->GetHeaderMemoryEntries(memory_entries,num_memory_entries);
    return num_memory_entries;
}

int CarLoader::IsInMemoryPool(LoadedSolidPack* loaded_solid_pack)
{
    if(loaded_solid_pack->pStreamingPack && MemoryPoolMem &&
       loaded_solid_pack->pStreamingPack->IsHeaderInMemoryPool(MemoryPoolMem,MemoryPoolSize)) return 1;
    return loaded_solid_pack->pResourceFile && IsAddressInMemoryPool(loaded_solid_pack->pResourceFile->pFirstChunk);
}

int CarLoader::GetMemoryEntries(LoadedSolidPack* loaded_solid_pack,void** memory_entries,int num_memory_entries)
{
    if(loaded_solid_pack->pStreamingPack) num_memory_entries=loaded_solid_pack->pStreamingPack->GetHeaderMemoryEntries(memory_entries,num_memory_entries);
    if(loaded_solid_pack->pResourceFile) memory_entries[num_memory_entries++]=loaded_solid_pack->pResourceFile->pFirstChunk;
    return num_memory_entries;
}

void CarLoader::UnallocateSolidPack(LoadedSolidPack* loaded_solid_pack) { --loaded_solid_pack->NumInstances; }

void CarLoader::LoadedSolidPackCallback(LoadedSolidPack* loaded_solid_pack)
{
    loaded_solid_pack->LoadState=CARLOADSTATE_LOADED; LoadingInProgress=0; ServiceLoading();
}

void CarLoader::UnallocateTexturePack(LoadedTexturePack* loaded_texture_pack) { --loaded_texture_pack->NumInstances; }

void CarLoader::LoadedTexturePackCallback(LoadedTexturePack* loaded_texture_pack)
{
    loaded_texture_pack->LoadState=CARLOADSTATE_LOADED; LoadingInProgress=0; ServiceLoading();
}

void CarLoader::LoadedCarCallback(LoadedCar* loaded_car)
{
    loaded_car->LoadState=CARLOADSTATE_LOADED; LoadingInProgress=0; ServiceLoading();
}

void CarLoader::UnallocateSkinLayers(LoadedSkinLayer** loaded_skin_layer_table,int num_loaded_skin_layers)
{
    for(int n=0;n<num_loaded_skin_layers;++n)
    {
        LoadedSkinLayer* layer=loaded_skin_layer_table[n];
        if(layer) --layer->NumInstances;
    }
}

int CarLoader::LoadSkinLayers(unsigned int* name_hash_table,int max_name_hashes ,LoadedSkinLayer** loaded_skin_layer_table,int num_loaded_skin_layers)
{
    int number=0;
    for (int n=0;n<num_loaded_skin_layers;++n)
    {
        LoadedSkinLayer* layer=loaded_skin_layer_table[n];
        if (layer && layer->LoadState==CARLOADSTATE_QUEUED)
        {
            layer->LoadState=CARLOADSTATE_LOADING;
            name_hash_table[number++]=layer->NameHash;
        }
    }
    return number;
}

void CarLoader::LoadedSkinLayers(LoadedSkinLayer** loaded_skin_layer_table,int num_loaded_skin_layers)
{
    for(int n=0;n<num_loaded_skin_layers;++n)
        if(loaded_skin_layer_table[n] && loaded_skin_layer_table[n]->LoadState==CARLOADSTATE_LOADING)
            loaded_skin_layer_table[n]->LoadState=CARLOADSTATE_LOADED;
}

int CarLoader::IsSkinLayerInMemoryPool(LoadedSkinLayer* loaded_skin_layer)
{
    if(loaded_skin_layer->LoadState!=CARLOADSTATE_LOADED) return 0;
    eStreamingEntry* entry=StreamingTexturePackLoader.GetStreamingEntry(loaded_skin_layer->NameHash);
    if(!entry || !entry->ChunkData) return 1;
    return IsAddressInMemoryPool(entry->ChunkData);
}

int CarLoader::GetMemoryEntries(LoadedSkinLayer* loaded_skin_layer,void** memory_entries,int num_memory_entries)
{
    if(loaded_skin_layer && loaded_skin_layer->LoadState==CARLOADSTATE_LOADED)
    {
        eStreamingEntry* entry=StreamingTexturePackLoader.GetStreamingEntry(loaded_skin_layer->NameHash);
        if(entry && entry->ChunkData) memory_entries[num_memory_entries++]=entry->ChunkData;
    }
    return num_memory_entries;
}

LoadedRideInfo* CarLoader::FindLoadedRideInfo(RideInfo* ride ) { return 0; }

int CarLoader::IsLoaded(LoadedRideInfo* loaded_ride_info)
{
    return loaded_ride_info->pLoadedCar && loaded_ride_info->pLoadedCar->LoadState==CARLOADSTATE_LOADED &&
        loaded_ride_info->pLoadedWheel && loaded_ride_info->pLoadedWheel->LoadState==CARLOADSTATE_LOADED &&
        loaded_ride_info->pLoadedSkin && loaded_ride_info->pLoadedSkin->IsLoaded();
}

int CarLoader::UnallocateRideInfo(LoadedRideInfo* loaded_ride_info)
{
    if(--loaded_ride_info->NumInstances==0)
    {
        --NumAllocatedRideInfos;
        return 1;
    }
    return 0;
}

LoadedSolidPack* CarLoader::FindLoadedSolidPack(const char* filename)
{
    for(bNode* listNode=LoadedSolidPackList.HeadNode.Next;listNode!=&LoadedSolidPackList.HeadNode;listNode=listNode->Next)
    {
        LoadedSolidPack* pack=static_cast<LoadedSolidPack*>(listNode);
        if(bStrCmp(pack->Filename,filename)==0) return pack;
    }
    return 0;
}

LoadedTexturePack* CarLoader::FindLoadedTexturePack(const char* filename)
{
    for(bNode* listNode=LoadedTexturePackList.HeadNode.Next;listNode!=&LoadedTexturePackList.HeadNode;listNode=listNode->Next)
    {
        LoadedTexturePack* pack=static_cast<LoadedTexturePack*>(listNode);
        if(bStrCmp(pack->Filename,filename)==0) return pack;
    }
    return 0;
}

LoadedSkinLayer* CarLoader::FindLoadedSkinLayer(unsigned int name_hash)
{
    for(bNode* listNode=LoadedSkinLayerList.HeadNode.Next;listNode!=&LoadedSkinLayerList.HeadNode;listNode=listNode->Next)
        if(static_cast<LoadedSkinLayer*>(listNode)->NameHash==name_hash) return static_cast<LoadedSkinLayer*>(listNode);
    return 0;
}

LoadedRideInfo* CarLoader::FindLoadedRideInfo(int handle)
{
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
        if(static_cast<LoadedRideInfo*>(listNode)->ID==handle) return static_cast<LoadedRideInfo*>(listNode);
    return 0;
}

int CarLoader::IsLoaded(int handle)
{
    LoadedRideInfo* ride=FindLoadedRideInfo(handle);
    if(!ride || !ride->NumInstances) return 0;
    return IsLoaded(ride);
}

void CarLoader::LoadedSkinCallback(LoadedSkin* loaded_skin)
{
    if(loaded_skin->LoadStatePerm==CARLOADSTATE_LOADING)
    {
        loaded_skin->LoadStatePerm=CARLOADSTATE_LOADED;
        LoadedSkinLayers(loaded_skin->LoadedSkinLayersPerm,loaded_skin->NumLoadedSkinLayersPerm);
    }
    if(loaded_skin->LoadStateTemp==CARLOADSTATE_LOADING)
    {
        loaded_skin->LoadStateTemp=CARLOADSTATE_LOADED;
        LoadedSkinLayers(loaded_skin->LoadedSkinLayersTemp,loaded_skin->NumLoadedSkinLayersTemp);
    }
    LoadingInProgress=0;
    ServiceLoading();
}

void CarLoader::BeginLoading(void (*callback)(unsigned int),unsigned int parameter)
{
    if(LoadingInProgress)
    {
        if(LoadingInProgress==2) LoadingInProgress=1;
        return;
    }
    StartLoadingTime=GetDebugRealTime();
    if(callback) { pCallback=callback; Param=parameter; }
    if(!LoadingInProgress) ServiceLoading();
}

void CarLoader::CallUserCallback(int param)
{
    CarLoader* car_loader=reinterpret_cast<CarLoader*>(param);
    if(car_loader->LoadingInProgress==1)
    {
        car_loader->LoadingInProgress=0;
        car_loader->ServiceLoading();
    }
    else
    {
        car_loader->LoadingInProgress=0;
        void (*callback)(unsigned int)=car_loader->pCallback;
        car_loader->pCallback=0;
        callback(car_loader->Param);
    }
}

void CarLoader::LoadedSolidPackCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedSolidPackCallback(reinterpret_cast<LoadedSolidPack*>(param));
}

void CarLoader::LoadedSolidPackCallbackBridge(int param)
{
    TheCarLoader.LoadedSolidPackCallback(reinterpret_cast<LoadedSolidPack*>(param));
}

void CarLoader::LoadedTexturePackCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedTexturePackCallback(reinterpret_cast<LoadedTexturePack*>(param));
}

void CarLoader::LoadedCarCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedCarCallback(reinterpret_cast<LoadedCar*>(param));
}

void CarLoader::LoadedSkinCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedSkinCallback(reinterpret_cast<LoadedSkin*>(param));
}

void CarLoader::LoadedWheelModelsCallback()
{
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedWheel* wheel=static_cast<LoadedRideInfo*>(listNode)->pLoadedWheel;
        if(wheel->LoadState==CARLOADSTATE_LOADING) wheel->LoadState=CARLOADSTATE_LOADED;
    }
    LoadingInProgress=0;
    ServiceLoading();
}

void CarLoader::LoadedWheelTexturesCallback()
{
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedWheel* wheel=static_cast<LoadedRideInfo*>(listNode)->pLoadedWheel;
        if(wheel->LoadStateSkinPerm==CARLOADSTATE_LOADING)
        {
            wheel->LoadStateSkinPerm=CARLOADSTATE_LOADED;
            LoadedSkinLayers(wheel->LoadedSkinLayersPerm,4);
        }
        if(wheel->LoadStateSkinTemp==CARLOADSTATE_LOADING)
        {
            wheel->LoadStateSkinTemp=CARLOADSTATE_LOADED;
            LoadedSkinLayers(wheel->LoadedSkinLayersTemp,4);
        }
    }
    LoadingInProgress=0;
    ServiceLoading();
}

int CarLoader::GetMemoryEntries(LoadedWheel* loaded_wheel,void** memory_entries,int num_memory_entries)
{
    for(int n=0;n<4;++n) num_memory_entries=GetMemoryEntries(loaded_wheel->LoadedSkinLayersPerm[n],memory_entries,num_memory_entries);
    for(int n=0;n<4;++n) num_memory_entries=GetMemoryEntries(loaded_wheel->LoadedSkinLayersTemp[n],memory_entries,num_memory_entries);
    return StreamingSolidPackLoader.GetMemoryEntries(loaded_wheel->ModelNameHashes[0],5,memory_entries,num_memory_entries);
}

int CarLoader::IsSkinInMemoryPool(LoadedSkin* loaded_skin)
{
    if (!loaded_skin->IsLoaded()) return 0;
    if (!IsInMemoryPool(loaded_skin->pLoadedTexturesPack)) return 0;
    for(int n=0;n<loaded_skin->NumLoadedSkinLayersPerm;++n)
        if(!IsSkinLayerInMemoryPool(loaded_skin->LoadedSkinLayersPerm[n])) return 0;
    return 1;
}

int CarLoader::GetMemoryEntries(LoadedSkin* skin,void** entries,int count)
{
    count=GetMemoryEntries(skin->pLoadedTexturesPack,entries,count);
    for(int n=0;n<skin->NumLoadedSkinLayersPerm;++n) count=GetMemoryEntries(skin->LoadedSkinLayersPerm[n],entries,count);
    for(int n=0;n<skin->NumLoadedSkinLayersTemp;++n) count=GetMemoryEntries(skin->LoadedSkinLayersTemp[n],entries,count);
    return count;
}

LoadedSolidPack* CarLoader::AllocateSolidPack(const char* filename)
{
    LoadedSolidPack* pack=FindLoadedSolidPack(filename);
    if(!pack)
    {
        pack=new LoadedSolidPack(filename);
        bNode* tail=LoadedSolidPackList.HeadNode.Prev;
        tail->Next=pack; LoadedSolidPackList.HeadNode.Prev=pack;
        pack->Prev=tail; pack->Next=&LoadedSolidPackList.HeadNode;
    }
    ++pack->NumInstances;
    return pack;
}

LoadedTexturePack* CarLoader::AllocateTexturePack(const char* filename,int max_header_size)
{
    LoadedTexturePack* loaded_texture_pack=FindLoadedTexturePack(filename);
    if(!loaded_texture_pack)
    {
        loaded_texture_pack=new LoadedTexturePack(filename,max_header_size);
        loaded_texture_pack->AddBefore(&LoadedTexturePackList.HeadNode);
    }
    ++loaded_texture_pack->NumInstances;
    return loaded_texture_pack;
}

void* MoveDefragmentAllocation(void* allocation)
{
    const int allocation_size=bGetMallocSize(allocation);
    if(allocation_size>DefragmentParams.LargestAllocationSize) return allocation;
    const bool use_copy_storage=static_cast<int>(reinterpret_cast<unsigned int>(allocation)-
        reinterpret_cast<unsigned int>(DefragmentParams.pNewAllocation))<allocation_size+CAR_DEFRAGMENT_COPY_MARGIN;
    if(use_copy_storage)
    {
        int amount_copied=0;
        for(int n=0;amount_copied<allocation_size;++n)
        {
            int amount_to_copy=allocation_size-amount_copied;
            if(amount_to_copy>DefragmentParams.CopyStorageSize[n]) amount_to_copy=DefragmentParams.CopyStorageSize[n];
            ScratchPadMemCpy(DefragmentParams.CopyStorageMem[n],static_cast<char*>(allocation)+amount_copied,amount_to_copy);
            amount_copied+=amount_to_copy;
        }
        bFree(allocation); allocation=0; DefragmentParams.pAllocation=0;
    }
    void* new_allocation=bMalloc(allocation_size,(CarLoaderMemoryPoolNumber&15)|B_MEMORY_ALIGN_128);
    if(new_allocation!=DefragmentParams.pNewAllocation)
    {
        bMemoryPrintAllocationsByAddress(CarLoaderMemoryPoolNumber,0,B_MEMORY_PRINT_LAST_ALLOCATION);
        bBreak();
    }
    if(use_copy_storage)
    {
        int amount_copied=0;
        for(int n=0;amount_copied<allocation_size;++n)
        {
            int amount_to_copy=allocation_size-amount_copied;
            if(amount_to_copy>DefragmentParams.CopyStorageSize[n]) amount_to_copy=DefragmentParams.CopyStorageSize[n];
            ScratchPadMemCpy(static_cast<char*>(new_allocation)+amount_copied,DefragmentParams.CopyStorageMem[n],amount_to_copy);
            amount_copied+=amount_to_copy;
        }
    }
    else
    {
        ScratchPadMemCpy(new_allocation,allocation,allocation_size);
        bFree(allocation); DefragmentParams.pAllocation=0;
    }
    return new_allocation;
}

bool CarLoader::AllocateDefragmentStorage()
{
    int copy_storage_size=0,num_copy_storage=0;
    while(copy_storage_size<DefragmentParams.LargestAllocationSize && num_copy_storage<8)
    {
        const int amount_needed=DefragmentParams.LargestAllocationSize-copy_storage_size;
        int best_pool_num=-1,best_size=0;
        const char* pools_to_try[]={"Main Pool","Track Streaming","Audio Memory Pool","Speech Cache Memory Pool","FEngMemoryPool"};
        for(int n=0;n<5;++n)
        {
            int pool_num=bGetMemoryPoolNum(pools_to_try[n]);
            if(pool_num>=0)
            {
                int amount_free=bLargestMalloc(pool_num);
                if(amount_free>best_size) { best_size=amount_free; best_pool_num=pool_num; }
            }
        }
        if(!best_size) break;
        if(best_size>amount_needed) best_size=amount_needed;
        DefragmentParams.CopyStorageSize[num_copy_storage]=best_size;
        DefragmentParams.CopyStorageMem[num_copy_storage]=bMalloc(best_size,best_pool_num&15);
        copy_storage_size+=best_size;
        ++num_copy_storage;
    }
    DefragmentParams.NumCopyStorage=num_copy_storage;
    if(copy_storage_size==DefragmentParams.LargestAllocationSize)return true;
    return false;
}

void CarLoader::FreeDefragmentStorage()
{
    for(int n=0;n<DefragmentParams.NumCopyStorage;++n) bFree(DefragmentParams.CopyStorageMem[n]);
    DefragmentParams.NumCopyStorage=0;
}

bool CarLoader::DefragmentAllocation(void* allocation)
{
    static bool last_result_was_textures;
    for(int n=0;n<NumSpongeAllocations;++n)
        if(SpongeAllocations[n]==allocation)
        {
            SpongeAllocations[n]=MoveDefragmentAllocation(allocation);
            return true;
        }
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedSolidPack* loaded_solid_pack=static_cast<LoadedRideInfo*>(listNode)->pLoadedCar->pLoadedSolidPack;
        if(loaded_solid_pack->pResourceFile && loaded_solid_pack->pResourceFile->pFirstChunk==allocation)
        {
            loaded_solid_pack->pResourceFile->ManualUnload();
            bChunk* chunks=static_cast<bChunk*>(MoveDefragmentAllocation(allocation));
            loaded_solid_pack->pResourceFile->ManualReload(chunks);
            return true;
        }
    }
    if(last_result_was_textures && StreamingTexturePackLoader.DefragmentAllocation(allocation)) return true;
    if(StreamingSolidPackLoader.DefragmentAllocation(allocation))
    {
        last_result_was_textures=false;
        return true;
    }
    if(StreamingTexturePackLoader.DefragmentAllocation(allocation))
    {
        last_result_was_textures=true;
        return true;
    }
    return false;
}

void CarLoader::LoadSolidPack(LoadedSolidPack* loaded_solid_pack,int stream_solids)
{
    if(stream_solids)
    {
        MakeSpaceInCarMemoryPool(CAR_POOL_RECLAIM_REQUEST_BYTES,0,true);
        loaded_solid_pack->LoadState=CARLOADSTATE_LOADING; LoadingInProgress=1;
        eLoadStreamingSolidPack(loaded_solid_pack->Filename,static_cast<void (*)(unsigned int)>(LoadedSolidPackCallbackBridge),
            reinterpret_cast<unsigned int>(loaded_solid_pack),CarLoaderMemoryPoolNumber);
        loaded_solid_pack->pStreamingPack=StreamingSolidPackLoader.GetLoadedStreamingPack(loaded_solid_pack->Filename);
        if(!loaded_solid_pack->pStreamingPack) LoadedSolidPackCallbackBridge(reinterpret_cast<unsigned int>(loaded_solid_pack));
    }
    else
    {
        loaded_solid_pack->pResourceFile=CreateResourceFile(loaded_solid_pack->Filename,RESOURCE_FILE_CAR,0,0,0);
        int pool=0;
        if(MakeSpaceInCarMemoryPool(bFileSize(loaded_solid_pack->Filename),0,false)) pool=CarLoaderMemoryPoolNumber;
        loaded_solid_pack->pResourceFile->SetAllocationParams((pool&15)|B_MEMORY_ALIGN_128,loaded_solid_pack->Filename);
        loaded_solid_pack->LoadState=CARLOADSTATE_LOADING; LoadingInProgress=1;
        loaded_solid_pack->pResourceFile->BeginLoading(static_cast<void (*)(int)>(LoadedSolidPackCallbackBridge),
            reinterpret_cast<int>(loaded_solid_pack));
    }
}

int CarLoader::LoadTexturePack(LoadedTexturePack* loaded_texture_pack,int use_memory_pool)
{
    int pool=0;
    if(use_memory_pool)
    {
        pool=CarLoaderMemoryPoolNumber;
        MakeSpaceInCarMemoryPool(loaded_texture_pack->MaxHeaderSize,0,true);
    }
    LoadingInProgress=1; loaded_texture_pack->LoadState=CARLOADSTATE_LOADING;
    eLoadStreamingTexturePack(loaded_texture_pack->Filename,LoadedTexturePackCallbackBridge,
        reinterpret_cast<unsigned int>(loaded_texture_pack),pool);
    loaded_texture_pack->pStreamingPack=StreamingTexturePackLoader.GetLoadedStreamingPack(loaded_texture_pack->Filename);
    return 1;
}

int CarLoader::LoadCar(LoadedCar* loaded_car)
{
    if(static_cast<int>(CarTypeInfoArray[static_cast<int>(loaded_car->Type)].UsageType)==2)
    { loaded_car->LoadState=CARLOADSTATE_LOADED; return 0; }
    unsigned int hashes[800];
    int number=loaded_car->GetModelHashes(hashes,800);
    while(StreamingSolidPackLoader.TestLoadStreamingEntry(hashes,number,CarLoaderMemoryPoolNumber,true))
        if(!RemoveSomethingFromCarMemoryPool(true)) break;
    loaded_car->LoadState=CARLOADSTATE_LOADING; LoadingInProgress=1;
    eLoadStreamingSolid(hashes,number,LoadedCarCallbackBridge,
        reinterpret_cast<unsigned int>(loaded_car),CarLoaderMemoryPoolNumber);
    return 1;
}

int CarLoader::LoadAllWheelModels()
{
    unsigned int hashes[128]; int number=0;
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(listNode);
        if(ride->NumInstances && ride->pLoadedWheel->LoadState==CARLOADSTATE_QUEUED)
        {
            LoadedWheel* wheel=ride->pLoadedWheel;
            wheel->LoadState=CARLOADSTATE_LOADING; ride->LoadState=CARLOADSTATE_LOADING;
            for(int lod=static_cast<int>(wheel->GetMinLodLevel());lod<=static_cast<int>(wheel->GetMaxLodLevel());++lod)
                if(wheel->ModelNameHashes[0][lod]) hashes[number++]=wheel->ModelNameHashes[0][lod];
        }
    }
    if(number<=0) return 0;
    while(StreamingSolidPackLoader.TestLoadStreamingEntry(hashes,number,CarLoaderMemoryPoolNumber,true))
        if(!RemoveSomethingFromCarMemoryPool(true)) break;
    LoadingInProgress=1;
    eLoadStreamingSolid(hashes,number,LoadedWheelModelsCallbackBridge,0,CarLoaderMemoryPoolNumber);
    return 1;
}

int CarLoader::LoadAllWheelTextures()
{
    unsigned int hashes[128]; int number=0;
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(listNode);
        if(ride->NumInstances)
        {
            LoadedWheel* wheel=ride->pLoadedWheel;
            if(wheel->LoadStateSkinPerm==CARLOADSTATE_QUEUED)
            {
                int added=LoadSkinLayers(hashes+number,128-number,wheel->LoadedSkinLayersPerm,4);
                wheel->LoadStateSkinPerm=added ? CARLOADSTATE_LOADING : CARLOADSTATE_LOADED;
                ride->LoadState=CARLOADSTATE_LOADING; number+=added;
            }
            if(wheel->LoadStateSkinTemp==CARLOADSTATE_QUEUED) wheel->LoadStateSkinTemp=CARLOADSTATE_LOADED;
        }
    }
    if (number>0) {
        int pool=CarLoaderMemoryPoolNumber;
        while(StreamingTexturePackLoader.TestLoadStreamingEntry(hashes,number,CarLoaderMemoryPoolNumber,true))
            if(!RemoveSomethingFromCarMemoryPool(true)) break;
        LoadingInProgress=1;
        eLoadStreamingTexture(hashes,number,LoadedWheelTexturesCallbackBridge,0,pool);
        return 1;
    }
    return 0;
}

int CarLoader::UnloadTexturePack(LoadedTexturePack* loaded_texture_pack)
{
    if(!loaded_texture_pack->NumInstances)
    {
        if(loaded_texture_pack->LoadState==CARLOADSTATE_LOADED && loaded_texture_pack->pStreamingPack)
            eUnloadStreamingTexturePack(loaded_texture_pack->Filename);
        loaded_texture_pack->Remove(); delete loaded_texture_pack;
        return 1;
    }
    return 0;
}

int CarLoader::UnloadSkinLayers(unsigned int* name_hash_table,int max_name_hashes ,LoadedSkinLayer** loaded_skin_layer_table,int num_loaded_skin_layers)
{
    int number=0;
    for(int n=0;n<num_loaded_skin_layers;++n)
    {
        LoadedSkinLayer* layer=loaded_skin_layer_table[n];
        if(layer && !layer->NumInstances)
        {
            if(layer->LoadState==CARLOADSTATE_LOADED) name_hash_table[number++]=layer->NameHash;
            layer->Remove(); delete layer;
        }
    }
    return number;
}

int CarLoader::UnloadWheel(LoadedWheel* loaded_wheel)
{
    unsigned int hashes[128];
    UnallocateSkinLayers(loaded_wheel->LoadedSkinLayersPerm,4);
    int number=UnloadSkinLayers(hashes,128,loaded_wheel->LoadedSkinLayersPerm,4);
    if(number) eUnloadStreamingTexture(hashes,number);
    if(loaded_wheel->LoadState==CARLOADSTATE_LOADED) eUnloadStreamingSolid(loaded_wheel->ModelNameHashes[0],5);
    return 1;
}

void CarLoader::LoadedAllTexturesFromPackCallback()
{
    unsigned int hashes[512];
    LoadedSkinLayers(LoadingSkinLayers,NumLoadingSkinLayers);
    UnallocateSkinLayers(LoadingSkinLayers,NumLoadingSkinLayers);
    int number=UnloadSkinLayers(hashes,512,LoadingSkinLayers,NumLoadingSkinLayers);
    if(number) eUnloadStreamingTexture(hashes,number);
    NumLoadingSkinLayers=0;
    LoadingDoneCallback();
}

int CarLoader::UnloadSkinTemporaries(LoadedSkin* loaded_skin,int force_unload)
{
    if (!((loaded_skin->LoadStateTemp!=CARLOADSTATE_LOADED || !loaded_skin->DoneComposite) && !force_unload)) {
        unsigned int hashes[87]; int result=0;
        UnallocateSkinLayers(loaded_skin->LoadedSkinLayersTemp,loaded_skin->NumLoadedSkinLayersTemp);
        int number=UnloadSkinLayers(hashes,87,loaded_skin->LoadedSkinLayersTemp,loaded_skin->NumLoadedSkinLayersTemp);
        loaded_skin->NumLoadedSkinLayersTemp=0;
        if(number) { eUnloadStreamingTexture(hashes,number); result=1; }
        if(loaded_skin->pLoadedVinylsPack)
        {
            UnallocateTexturePack(loaded_skin->pLoadedVinylsPack);
            UnloadTexturePack(loaded_skin->pLoadedVinylsPack);
            loaded_skin->pLoadedVinylsPack=0; ++result;
        }
        return result;
    }
    return 0;
}

int CarLoader::UnloadSkinPerms(LoadedSkin* loaded_skin)
{
    unsigned int hashes[87];
    UnallocateSkinLayers(loaded_skin->LoadedSkinLayersPerm,loaded_skin->NumLoadedSkinLayersPerm);
    int number=UnloadSkinLayers(hashes,87,loaded_skin->LoadedSkinLayersPerm,loaded_skin->NumLoadedSkinLayersPerm);
    if(!number) return 0;
    eUnloadStreamingTexture(hashes,number); loaded_skin->NumLoadedSkinLayersPerm=0;
    return 1;
}

int CarLoader::UnloadSkin(LoadedSkin* loaded_skin)
{
    UnloadSkinTemporaries(loaded_skin,1); UnloadSkinPerms(loaded_skin);
    UnallocateTexturePack(loaded_skin->pLoadedTexturesPack);
    UnloadTexturePack(loaded_skin->pLoadedTexturesPack); loaded_skin->pLoadedTexturesPack=0;
    return 1;
}

int GatherModelHashes(RideInfo* ride_info,unsigned int* model_hashes,int num_hashes,
                      int max_model_hashes,int first,int last)
{
    const int minLodLevel=static_cast<int>(ride_info->GetMinLodLevel());
    const int maxLodLevel=static_cast<int>(ride_info->GetMaxLodLevel());
    for(int slot=first;slot<last;++slot)
        for(CarPart* part=CarPartDB.NewGetFirstCarPart(ride_info->Type,slot,0,-1);part;
            part=CarPartDB.NewGetNextCarPart(part,ride_info->Type,slot,0,-1))
            for(int lod=minLodLevel;lod<=maxLodLevel;++lod)
            {
                const unsigned int hash=part->GetModelNameHash(0,lod);
                if(hash)
                {
                    if(num_hashes<max_model_hashes)model_hashes[num_hashes]=hash;
                    ++num_hashes;
                }
            }
    return num_hashes;
}

int LoadedCar::GetModelHashes(unsigned int* model_hashes,int max_model_hashes)
{
    std::memset(model_hashes,0,max_model_hashes*sizeof(unsigned int));
    RideInfo* ride_info=pRideInfo;
    CARPART_LOD minLodLevel=InFrontEnd?ride_info->GetMinFELodLevel():ride_info->GetMinLodLevel();
    CARPART_LOD maxLodLevel=InFrontEnd?ride_info->GetMaxFELodLevel():ride_info->GetMaxLodLevel();
    int num_hashes=0;
    for(int slot=0;slot<76;++slot)
    {
        CarPart* part=ride_info->GetPart(slot);
        CARPART_LOD first=minLodLevel,last=maxLodLevel;
        ride_info->GetSpecialLODRangeForCarSlot(slot,&first,&last,InFrontEnd!=0);
        for(int lod=static_cast<int>(first);lod<=static_cast<int>(last);++lod)
            if(part)
            {
                const unsigned int hash=part->GetModelNameHash(0,lod);
                if(hash)
                {
                    if(num_hashes<max_model_hashes)model_hashes[num_hashes]=hash;
                    ++num_hashes;
                }
            }
    }
    num_hashes=GatherModelHashes(ride_info,model_hashes,num_hashes,max_model_hashes,46,51);
    num_hashes=GatherModelHashes(ride_info,model_hashes,num_hashes,max_model_hashes,1,23);
    if(num_hashes>max_model_hashes)num_hashes=max_model_hashes;
    unsigned char bitfield[512]={};
    int new_num_hashes=0;
    for(int i=0;i<num_hashes;++i)
    {
        const unsigned int hash=model_hashes[i];
        const unsigned int bit=hash&CAR_MODEL_HASH_BIT_INDEX_MASK;
        if(bitfield[bit>>3]&(1u<<(bit&7)))
        {
            int j=0;
            while(j<new_num_hashes&&model_hashes[j]!=hash)++j;
            if(j!=new_num_hashes)continue;
        }
        else bitfield[bit>>3]|=static_cast<unsigned char>(1u<<(bit&7));
        model_hashes[new_num_hashes++]=hash;
    }
    return new_num_hashes;
}

int CarLoader::UnloadSolidPack(LoadedSolidPack* loaded_solid_pack)
{
    if(!loaded_solid_pack->NumInstances)
    {
        if(loaded_solid_pack->LoadState==CARLOADSTATE_LOADED)
        {
            if(loaded_solid_pack->pResourceFile)
            {
                UnloadResourceFile(loaded_solid_pack->pResourceFile);
                loaded_solid_pack->pResourceFile=0;
            }
            else eUnloadStreamingSolidPack(loaded_solid_pack->Filename,0,0);
        }
        loaded_solid_pack->Remove();
        delete loaded_solid_pack;
        return 1;
    }
    return 0;
}

int CarLoader::UnloadCar(LoadedCar* loaded_car)
{
    unsigned int model_hashes[800];
    if(loaded_car->LoadState==CARLOADSTATE_LOADED&&
       static_cast<int>(CarTypeInfoArray[static_cast<int>(loaded_car->Type)].UsageType)!=2)
    {
        int num_hashes=loaded_car->GetModelHashes(model_hashes,800);
        eUnloadStreamingSolid(model_hashes,num_hashes);
    }
    UnallocateSolidPack(loaded_car->pLoadedSolidPack);
    UnloadSolidPack(loaded_car->pLoadedSolidPack);
    loaded_car->pLoadedSolidPack=0;
    return 1;
}

int CarLoader::AllocateSkinLayers(unsigned int* name_hash_table,int num_name_hashes,LoadedSkinLayer** loaded_skin_layer_table,
                                  int max_loaded_skin_layers,const char* filename)
{
    eStreamingPack* pack=0;
    if(filename)
    {
        pack=StreamingTexturePackLoader.GetLoadedStreamingPack(filename);
        if(!pack)return 0;
    }
    int count=0;
    for(int i=0;i<num_name_hashes;++i)
    {
        const unsigned int hash=name_hash_table[i];
        if(!hash)continue;
        if(pack&&StreamingTexturePackLoader.GetLoadedStreamingPack(hash)!=pack)continue;
        LoadedSkinLayer* layer=FindLoadedSkinLayer(hash);
        if(!layer)
        {
            layer=new LoadedSkinLayer(hash);
            LoadedSkinLayerList.AddTail(layer);
        }
        ++layer->NumInstances;
        loaded_skin_layer_table[count++]=layer;
    }
    for(int i=count;i<max_loaded_skin_layers;++i)loaded_skin_layer_table[i]=0;
    return count;
}

int CarLoader::GetMemoryEntries(LoadedCar* loaded_car,void** memory_entries,int num_memory_entries)
{
    num_memory_entries=GetMemoryEntries(loaded_car->pLoadedSolidPack,memory_entries,num_memory_entries);
    unsigned int model_hashes[800];
    int number=loaded_car->GetModelHashes(model_hashes,800);
    return StreamingSolidPackLoader.GetMemoryEntries(model_hashes,number,memory_entries,num_memory_entries);
}

int CarLoader::IsCarInMemoryPool(LoadedCar* loaded_car)
{
    if(loaded_car->LoadState!=CARLOADSTATE_LOADED || !IsInMemoryPool(loaded_car->pLoadedSolidPack))return 0;
    unsigned int model_hashes[800];
    const int num_model_hashes=loaded_car->GetModelHashes(model_hashes,800);
    for(int n=0;n<num_model_hashes;++n)
    {
        eStreamingEntry* streaming_entry=StreamingSolidPackLoader.GetStreamingEntry(model_hashes[n]);
        if(streaming_entry && streaming_entry->ChunkData && !IsAddressInMemoryPool(streaming_entry->ChunkData))
            return 0;
    }
    return 1;
}

int CarLoader::GetMemoryRequired(LoadedRideInfo* loaded_ride_info)
{
    void* allocation_table[3072];
    const int num_allocations=bMemoryGetAllocations(CarLoaderMemoryPoolNumber,allocation_table,3072);
    void* memory_entries[256];
    int num_memory_entries=GetMemoryEntries(loaded_ride_info->pLoadedCar,memory_entries,0);
    num_memory_entries=GetMemoryEntries(loaded_ride_info->pLoadedSkin,memory_entries,num_memory_entries);
    num_memory_entries=GetMemoryEntries(loaded_ride_info->pLoadedWheel,memory_entries,num_memory_entries);
    int memory_required=0;
    for(int n=0;n<num_memory_entries;++n)
    {
        void* memory_entry=memory_entries[n];
        const int memory_entry_size=bGetMallocSize(memory_entry);
        for(int i=0;i<num_allocations;++i)
            if(memory_entry==allocation_table[i])
            {
                memory_required+=memory_entry_size;
                break;
            }
    }
    return memory_required;
}

void CarLoader::EnsureHasLoaded(int handle)
{
    if(IsLoaded(handle))return;
    FindLoadedRideInfo(handle);
    while(!IsLoaded(handle)&&LoadingInProgress)ServiceResourceLoading();
}

int CarLoader::UnloadRideInfo(LoadedRideInfo* loaded_ride_info,int leave_if_in_mempool)
{
    if(loaded_ride_info->NumInstances>0)return 0;
    LoadedSkin* skin=loaded_ride_info->pLoadedSkin;
    if(skin&&skin->IsLoaded())UnloadSkinTemporaries(skin,0);
    if(leave_if_in_mempool&&IsLoaded(loaded_ride_info))return 0;
    UnloadSkin(loaded_ride_info->pLoadedSkin);
    UnloadWheel(loaded_ride_info->pLoadedWheel);
    UnloadCar(loaded_ride_info->pLoadedCar);
    loaded_ride_info->Remove();
    delete loaded_ride_info;
    --NumLoadedRideInfos;
    ++MayNeedDefragmentation;
    return 1;
}

void CarLoader::UnloadOverflowedResources()
{
    bNode* listNode=LoadedRideInfoList.HeadNode.Next;
    while(listNode!=&LoadedRideInfoList.HeadNode)
    {
        bNode* next=listNode->Next;
        UnloadRideInfo(static_cast<LoadedRideInfo*>(listNode),1);
        listNode=next;
    }
}

void CarLoader::UnloadAllSkinTemporaries()
{
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(listNode);
        LoadedSkin* skin=ride->pLoadedSkin;
        if(skin->IsLoaded())UnloadSkinTemporaries(skin,0);
        else if(!ride->NumInstances&&skin->LoadStateTemp==CARLOADSTATE_LOADED)
            UnloadSkinTemporaries(skin,1);
    }
}

void CarLoader::Unload(int handle)
{
    LoadedRideInfo* ride=FindLoadedRideInfo(handle);
    if(!ride||!ride->NumInstances)return;
    if(ride->HighPriority)
    {
        ride->Remove();
        LoadedRideInfoList.AddTail(ride);
    }
    UnallocateRideInfo(ride);
    if(!ride->NumInstances&&ride->LoadState==CARLOADSTATE_QUEUED)UnloadRideInfo(ride,0);
}

void CarLoader::UnloadEverything()
{
    LoadedRideInfo* highPriority=0;
    for(bNode* node=LoadedRideInfoList.HeadNode.Next;node!=&LoadedRideInfoList.HeadNode;node=node->Next)
    {
        LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(node);
        if(ride->NumInstances>0)UnallocateRideInfo(ride);
        if(ride->HighPriority)highPriority=ride;
    }
    if(highPriority)
    {
        highPriority->Remove();
        LoadedRideInfoList.AddTail(highPriority);
    }
    while(LoadingInProgress)ServiceResourceLoading();
    bNode* node=LoadedRideInfoList.HeadNode.Next;
    while(node!=&LoadedRideInfoList.HeadNode)
    {
        bNode* next=node->Next;
        UnloadRideInfo(static_cast<LoadedRideInfo*>(node),1);
        node=next;
    }
}

#pragma inline_depth(0)
void CarLoader::UnloadUnallocatedRideInfos(int max_left_unloaded)
{
    while(NumLoadedRideInfos-NumAllocatedRideInfos>=max_left_unloaded)
        if(!RemoveSomethingFromCarMemoryPool(false))break;
}
#pragma inline_depth()

bool CarLoader::MakeSpaceInPool(int size)
{
    while(LoadingInProgress)ServiceResourceLoading();
    return static_cast<bool>(MakeSpaceInCarMemoryPool(size,0,false));
}

void CarLoader::LoadedWheelModelsCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedWheelModelsCallback();
}

void CarLoader::LoadedWheelTexturesCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedWheelTexturesCallback();
}

void CarLoader::LoadedAllTexturesFromPackCallbackBridge(unsigned int param)
{
    TheCarLoader.LoadedAllTexturesFromPackCallback();
}

int CarLoader::LoadAllTexturesFromPack(const char* filename,int load_perm_layers)
{
    unsigned int texture_hashes[128],loading_hashes[512];
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(listNode);
        if(ride->NumInstances>0&&ride->LoadState==CARLOADSTATE_QUEUED)
        {
            int number=ride->pLoadedSkin->GetTextureHashes(texture_hashes,128,load_perm_layers);
            NumLoadingSkinLayers+=AllocateSkinLayers(texture_hashes,number,
                LoadingSkinLayers+NumLoadingSkinLayers,512-NumLoadingSkinLayers,filename);
        }
    }
    int number=LoadSkinLayers(loading_hashes,512,LoadingSkinLayers,NumLoadingSkinLayers);
    if(!number)
    {
        UnallocateSkinLayers(LoadingSkinLayers,NumLoadingSkinLayers);
        NumLoadingSkinLayers=0;
        return 0;
    }
    int pool=0;
    if(load_perm_layers||LoadingMode==MODE_IN_GAME)
    {
        pool=CarLoaderMemoryPoolNumber;
        while(StreamingTexturePackLoader.TestLoadStreamingEntry(loading_hashes,number,CarLoaderMemoryPoolNumber,true))
            if(!RemoveSomethingFromCarMemoryPool(true))break;
    }
    LoadingInProgress=1;
    eLoadStreamingTexture(loading_hashes,number,LoadedAllTexturesFromPackCallbackBridge,0,pool);
    return 1;
}

int CarLoader::LoadSkin(LoadedSkin* loaded_skin,int load_perm_layers)
{
    unsigned int hashes[87];
    int number;
    if(load_perm_layers)
    {
        number=LoadSkinLayers(hashes,87,loaded_skin->LoadedSkinLayersPerm,loaded_skin->NumLoadedSkinLayersPerm);
        loaded_skin->LoadStatePerm=static_cast<char>(number?CARLOADSTATE_LOADING:CARLOADSTATE_LOADED);
    }
    else
    {
        number=LoadSkinLayers(hashes,87,loaded_skin->LoadedSkinLayersTemp,loaded_skin->NumLoadedSkinLayersTemp);
        loaded_skin->LoadStateTemp=static_cast<char>(number?CARLOADSTATE_LOADING:CARLOADSTATE_LOADED);
    }
    if (number>0) {
        int pool=0;
        if(load_perm_layers||LoadingMode==MODE_IN_GAME)
        {
            pool=CarLoaderMemoryPoolNumber;
            while(StreamingTexturePackLoader.TestLoadStreamingEntry(hashes,number,CarLoaderMemoryPoolNumber,true))
                if(!RemoveSomethingFromCarMemoryPool(true))break;
        }
        else if(LoadingMode==MODE_LOADING_GAME)pool=7;
        LoadingInProgress=1;
        eLoadStreamingTexture(hashes,number,LoadedSkinCallbackBridge,reinterpret_cast<unsigned int>(loaded_skin),pool);
        return 1;
    }
    return 0;
}
int CompositeSkin(RideInfo* ride);

void CarLoader::CompositeSkin(LoadedSkin* loaded_skin)
{
    if(loaded_skin->pRideInfo->IsUsingCompositeSkin())
    {
        if(LoadingMode==MODE_IN_GAME&&bCountFreeMemory(CarLoaderMemoryPoolNumber)<CAR_POOL_MIN_FREE_INGAME_BYTES)
            while(bCountFreeMemory(CarLoaderMemoryPoolNumber)<CAR_POOL_MIN_FREE_INGAME_BYTES)
                if(!RemoveSomethingFromCarMemoryPool(false))break;
        ::CompositeSkin(loaded_skin->pRideInfo);
    }
    loaded_skin->DoneComposite=1;
}

int CarLoader::Load(RideInfo* ride_info)
{
    const int player=static_cast<int>(ride_info->GetCarRenderUsage())==0;
    char filename[128];
    bSPrintf(filename,"CARS\\%s\\TEXTURES.BIN",CarTypeInfoArray[static_cast<int>(ride_info->Type)].CarTypeName);
    if(!bFileExists(filename))bBreak();
    LoadedRideInfo* loaded=AllocateRideInfo(ride_info,player);
    loaded->IsPlayerCar=player;
    loaded->HighPriority=0;
    loaded->Remove();
    LoadedRideInfoList.AddTail(loaded);
    return loaded->ID;
}

int CarLoader::MakeSpaceInCarMemoryPool(int largest_malloc_needed,int amount_free_needed,
                                      bool allocating_stream_header_chunks)
{
    if(!amount_free_needed)amount_free_needed=largest_malloc_needed;
    int amount_free=bCountFreeMemory(CarLoaderMemoryPoolNumber);
    int largest_malloc=bLargestMalloc((CarLoaderMemoryPoolNumber&15)|B_MEMORY_ALIGN_128);
    while(amount_free<amount_free_needed||largest_malloc<largest_malloc_needed)
    {
        if(!RemoveSomethingFromCarMemoryPool(true))break;
        amount_free=bCountFreeMemory(CarLoaderMemoryPoolNumber);
        largest_malloc=bLargestMalloc((CarLoaderMemoryPoolNumber&15)|B_MEMORY_ALIGN_128);
    }
    if(amount_free<amount_free_needed||largest_malloc<largest_malloc_needed)return 0;
    if(allocating_stream_header_chunks)
    {
        char* min_stream_header_chunks=0;
        for(int i=0;i<2;++i)
        {
            bTList<eStreamingPack>& list=i?StreamingSolidPackLoader.LoadedStreamingPackList:
                                           StreamingTexturePackLoader.LoadedStreamingPackList;
            for(bNode* listNode=list.HeadNode.Next;listNode!=&list.HeadNode;listNode=listNode->Next)
            {
                eStreamingPack* pack=static_cast<eStreamingPack*>(listNode);
                if(pack->HeaderChunks&&bGetMallocPool(pack->HeaderChunks)==CarLoaderMemoryPoolNumber)
                    if(!min_stream_header_chunks||
                       reinterpret_cast<unsigned int>(pack->HeaderChunks)<reinterpret_cast<unsigned int>(min_stream_header_chunks))
                        min_stream_header_chunks=reinterpret_cast<char*>(pack->HeaderChunks);
            }
        }
        void* memory=bMalloc(largest_malloc_needed,(CarLoaderMemoryPoolNumber&15)|B_MEMORY_ALIGN_128_FROM_TOP);
        bFree(memory);
    }
    return 1;
}
void eFixupReplacementTextureTables();
void RefreshAllRenderInfo(CarType type);

__declspec(noinline) int CarLoader::RemoveSomethingFromCarMemoryPool(bool force_unload)
{
    for(bNode* node=LoadedRideInfoList.HeadNode.Next;node!=&LoadedRideInfoList.HeadNode;node=node->Next)
        if(UnloadRideInfo(static_cast<LoadedRideInfo*>(node),0))return 1;
    if(!force_unload)return 0;
    if(NumSpongeAllocations)
    {
        bFree(SpongeAllocations[--NumSpongeAllocations]);
        ++MayNeedDefragmentation;
        return 1;
    }
    for(int pass=0;pass<2;++pass)
        for(bNode* node=LoadedRideInfoList.HeadNode.Next;node!=&LoadedRideInfoList.HeadNode;node=node->Next)
        {
            LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(node);
            if(ride->HighPriority&&pass!=1)continue;
            LoadedSkin* skin=ride->pLoadedSkin;
            if(skin->LoadStatePerm==CARLOADSTATE_LOADED&&UnloadSkinPerms(skin))
            {
                if(LoadingMode==MODE_FRONT_END)bBreak();
                eFixupReplacementTextureTables();
                RefreshAllRenderInfo(skin->pRideInfo->Type);
                return 1;
            }
        }
    PrintMemoryUsage(false);
    bBreak();
    return 0;
}

char* CarLoader::GetPrintHeader()
{
    static char text[64];
    GetDebugRealTime();
    bSPrintf(text,"CARLOADER: %d ",RealLoopCounter);
    return text;
}

void CarLoader::ServiceLoading()
{
    class QueuedFilePrioritySetter
    {
        int SavedPriority;
    public:
        QueuedFilePrioritySetter(int priority) : SavedPriority(QueuedFileDefaultPriority)
        {
            QueuedFileDefaultPriority=priority;
        }
        ~QueuedFilePrioritySetter()
        {
            QueuedFileDefaultPriority=SavedPriority;
        }
    };

    int number=NumLoadedRideInfos-NumAllocatedRideInfos;
    if(number>0)
    {
        const int freeSlots=bCountFreeSlots(LoadedRideInfoSlotPool);
        if(freeSlots<20)
        {
            int amount=20-freeSlots;
            if(amount>number)amount=number;
            UnloadUnallocatedRideInfos(number-amount);
        }
    }
    ++CarLoaderServiceLoadingDepth;
    QueuedFilePrioritySetter priority(4);
    if(LoadAllWheelModels()||LoadAllWheelTextures()||
       LoadAllTexturesFromPack("CARS\\TEXTURES.BIN",1))
    {
        --CarLoaderServiceLoadingDepth;
        return;
    }
    for(bNode* listNode=LoadedRideInfoList.HeadNode.Next;
        listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Next)
    {
        LoadedRideInfo* ride=static_cast<LoadedRideInfo*>(listNode);
        if(ride->NumInstances<=0||ride->LoadState==CARLOADSTATE_LOADED)continue;
        ride->LoadState=CARLOADSTATE_LOADING;
        if(!ride->PrintedLoading)ride->PrintedLoading=1;
        LoadedCar* car=ride->pLoadedCar;
        if(car->pLoadedSolidPack->LoadState==CARLOADSTATE_QUEUED)
        {
            LoadSolidPack(car->pLoadedSolidPack,
                          CarTypeInfoArray[static_cast<int>(car->Type)].UsageType!=2);
            --CarLoaderServiceLoadingDepth;
            return;
        }
        if(car->LoadState==CARLOADSTATE_QUEUED&&LoadCar(car))
        {
            --CarLoaderServiceLoadingDepth;
            return;
        }
        LoadedSkin* skin=ride->pLoadedSkin;
        if(skin->LoadStatePerm==CARLOADSTATE_QUEUED)
        {
            if(skin->pLoadedTexturesPack->LoadState==CARLOADSTATE_QUEUED&&
               LoadTexturePack(skin->pLoadedTexturesPack,1))
            {
                --CarLoaderServiceLoadingDepth;
                return;
            }
            if(LoadSkin(skin,1))
            {
                --CarLoaderServiceLoadingDepth;
                return;
            }
        }
        if(skin->LoadStateTemp==CARLOADSTATE_QUEUED)
        {
            if(LoadingMode==MODE_FRONT_END)UnloadAllSkinTemporaries();
            if(skin->pLoadedVinylsPack&&skin->pLoadedVinylsPack->LoadState==CARLOADSTATE_QUEUED)
            {
                LoadTexturePack(skin->pLoadedVinylsPack,LoadingMode==MODE_IN_GAME);
                --CarLoaderServiceLoadingDepth;
                return;
            }
            if(LoadSkin(skin,0))
            {
                --CarLoaderServiceLoadingDepth;
                return;
            }
        }
        if(!skin->DoneComposite)CompositeSkin(skin);
        if(LoadingMode!=MODE_FRONT_END&&skin->LoadStateTemp==CARLOADSTATE_LOADED&&skin->DoneComposite)
        {
            for(int i=0;i<skin->NumLoadedSkinLayersTemp;++i)
                if(skin->LoadedSkinLayersTemp[i])--skin->LoadedSkinLayersTemp[i]->NumInstances;
            unsigned int hashes[87];
            const int count=UnloadSkinLayers(hashes,87,skin->LoadedSkinLayersTemp,skin->NumLoadedSkinLayersTemp);
            skin->NumLoadedSkinLayersTemp=0;
            if(count)eUnloadStreamingTexture(hashes,count);
            if(skin->pLoadedVinylsPack)
            {
                --skin->pLoadedVinylsPack->NumInstances;
                UnloadTexturePack(skin->pLoadedVinylsPack);
                skin->pLoadedVinylsPack=0;
            }
        }
        ride->LoadState=CARLOADSTATE_LOADED;
    }
    if(pCallback)
    {
        LoadingInProgress=2;
        SetDelayedResourceCallback(CallUserCallback,reinterpret_cast<int>(this));
    }
    --CarLoaderServiceLoadingDepth;
}

int LoadedSkin::GetTextureHashes(unsigned int* texture_hashes,int max_texture_hashes,int perm)
{
    std::memset(texture_hashes,0,static_cast<unsigned int>(max_texture_hashes)*sizeof(unsigned int));
    UsedCarTextureInfo used_texture_info;
    GetUsedCarTextureInfo(&used_texture_info,pRideInfo,InFrontEnd);
    int num_hashes=used_texture_info.NumTexturesToLoadTemp;
    const unsigned int* hashes=used_texture_info.TexturesToLoadTemp;
    if (perm)
    {
        num_hashes=used_texture_info.NumTexturesToLoadPerm;
        hashes=used_texture_info.TexturesToLoadPerm;
    }
    std::memcpy(texture_hashes,hashes,static_cast<unsigned int>(num_hashes)*sizeof(unsigned int));
    return num_hashes;
}

LoadedRideInfo* CarLoader::AllocateRideInfo(RideInfo* ride_info,int is_player_car)
{
    while(bIsSlotPoolFull(LoadedRideInfoSlotPool))
    {
        while(LoadingInProgress)ServiceResourceLoading();
        RemoveSomethingFromCarMemoryPool(true);
    }
    LoadedRideInfo* loaded=new LoadedRideInfo(ride_info,InFrontEndFlag,TwoPlayerFlag,is_player_car);
    LoadedRideInfoList.AddTail(loaded);
    ++NumLoadedRideInfos;
    CarTypeInfo* carType=loaded->pCarTypeInfo;
    loaded->pLoadedCar->pLoadedSolidPack=AllocateSolidPack(carType->GeometryFilename);
    LoadedWheel* wheel=loaded->pLoadedWheel;
    AllocateSkinLayers(wheel->SkinNameHashesPerm,4,wheel->LoadedSkinLayersPerm,4,0);
    LoadedSkin* skin=loaded->pLoadedSkin;
    char filename[72];
    bSPrintf(filename,"CARS\\%s\\TEXTURES.BIN",carType->CarTypeName);
    skin->pLoadedTexturesPack=AllocateTexturePack(filename,CAR_SKIN_TEXTURE_PACK_BYTES);
    if(ride_info->SkinType)
    {
        char vinylFilename[72];
        bSPrintf(vinylFilename,(UsePrecompositeVinyls||ride_info->SkinType==2)?
                 "CARS\\%s\\PREVINYL.BIN":"CARS\\%s\\VINYLS.BIN",carType->CarTypeName);
        if(bFileExists(vinylFilename))skin->pLoadedVinylsPack=AllocateTexturePack(vinylFilename,CAR_SKIN_VINYL_PACK_BYTES);
    }
    unsigned int hashes[128];
    int number=skin->GetTextureHashes(hashes,128,1);
    skin->NumLoadedSkinLayersPerm=number;
    AllocateSkinLayers(hashes,number,skin->LoadedSkinLayersPerm,number,0);
    number=skin->GetTextureHashes(hashes,128,0);
    skin->NumLoadedSkinLayersTemp=number;
    AllocateSkinLayers(hashes,number,skin->LoadedSkinLayersTemp,number,0);
    if(!loaded->NumInstances)++NumAllocatedRideInfos;
    ++loaded->NumInstances;
    return loaded;
}

int CarLoader::DefragmentPool()
{
    return 0;
}

void CarLoader::SetMemoryPoolSize(int size)
{
    if (MemoryPoolSize==size) return;
    if (MemoryPoolSize!=0)
    {
        for (int n=0;n<NumSpongeAllocations;++n) bFree(SpongeAllocations[n]);
        NumSpongeAllocations=0;
        while (NumLoadedRideInfos-NumAllocatedRideInfos>=0)
            if (!RemoveSomethingFromCarMemoryPool(false)) break;
        if (LoadedRideInfoList.HeadNode.Next!=&LoadedRideInfoList.HeadNode) return;
        bCloseMemoryPool(CarLoaderMemoryPoolNumber);
        bFree(MemoryPoolMem);
        MemoryPoolMem=0;
        MemoryPoolSize=0;
    }
    if (size!=0)
    {
        TheTrackStreamer.FlushHibernatingSections();
        TheTrackStreamer.MakeSpaceInPool(size,true);
        MemoryPoolMem=bMalloc(size,7);
        MemoryPoolSize=size;
        CarLoaderMemoryPoolNumber=bGetFreeMemoryPoolNum();
        bInitMemoryPool(CarLoaderMemoryPoolNumber,MemoryPoolMem,MemoryPoolSize,"Cars");
        bSetMemoryPoolDebugFill(CarLoaderMemoryPoolNumber,false);
        bSetMemoryPoolTopDirection(CarLoaderMemoryPoolNumber,true);
        NumSpongeAllocations=0;
    }
}

void CarLoader::PrintMemoryUsage(bool on_screen )
{
    static float lastTime=0.0f;
    float elapsedTime=GetDebugRealTime()-lastTime;
    if (elapsedTime<2.5f) return;
    void* allocation_table[3072];
    char allocation_usage_table[1024];
    lastTime=GetDebugRealTime();
    int num_allocations=bMemoryGetAllocations(CarLoaderMemoryPoolNumber,allocation_table,3072);
    std::memset(allocation_usage_table,0,sizeof(allocation_usage_table));
    for (bNode* listNode=LoadedRideInfoList.HeadNode.Prev;
         listNode!=&LoadedRideInfoList.HeadNode;listNode=listNode->Prev)
    {
        LoadedRideInfo* loaded_ride_info=static_cast<LoadedRideInfo*>(listNode);
        void* memory_entries[256];
        int num_memory_entries=GetMemoryEntries(loaded_ride_info->pLoadedCar,memory_entries,0);
        num_memory_entries=GetMemoryEntries(loaded_ride_info->pLoadedSkin,memory_entries,num_memory_entries);
        num_memory_entries=GetMemoryEntries(loaded_ride_info->pLoadedWheel,memory_entries,num_memory_entries);
        for (int n=0;n<num_memory_entries;++n)
        {
            void* memory_entry=memory_entries[n];
            bGetMallocSize(memory_entry);
            for (int i=0;i<num_allocations;++i)
                if (memory_entry==allocation_table[i])
                {
                    ++allocation_usage_table[i];
                    break;
                }
        }
        CarInfo_GetResourceCost(loaded_ride_info->TheRideInfo.Type,
                                loaded_ride_info->IsPlayerCar!=0,TwoPlayerFlag!=0);
    }
    for (int allocation_num=0;allocation_num<num_allocations;++allocation_num)
        for (int n=0;n<NumSpongeAllocations;++n)
            if (SpongeAllocations[n]==allocation_table[allocation_num])
                allocation_usage_table[allocation_num]=1;
}

void CarLoader::LoadingDoneCallback()
{
    LoadingInProgress=0;
    ServiceLoading();
}
