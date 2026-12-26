#pragma once
#include "../Identifiers/MemoryFlags.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bware.hpp"
extern int CarLoaderMemoryPoolNumber;

class RideInfo;
class LoadedSolidPack;
class LoadedTexturePack;
class LoadedSkinLayer;
class LoadedWheel;
class LoadedSkin;
class LoadedCar;
class LoadedRideInfo;

class CarLoader
{
public:
    enum eLoadingMode { MODE_FRONT_END, MODE_LOADING_GAME, MODE_IN_GAME };
private:
    void (*pCallback)(unsigned int);
    unsigned int Param;
    eLoadingMode LoadingMode;
    int InFrontEndFlag, TwoPlayerFlag, LoadingInProgress;
    float StartLoadingTime;
    int NumLoadedRideInfos, NumAllocatedRideInfos, MayNeedDefragmentation;
    bTList<LoadedSolidPack> LoadedSolidPackList;
    bTList<LoadedTexturePack> LoadedTexturePackList;
    bTList<LoadedSkinLayer> LoadedSkinLayerList;
    bTList<LoadedWheel> LoadedWheelList;
    bTList<LoadedSkin> LoadedSkinList;
    bTList<LoadedCar> LoadedCarList;
    bTList<LoadedRideInfo> LoadedRideInfoList;
    void* MemoryPoolMem;
    int MemoryPoolSize, NumSpongeAllocations;
    void* SpongeAllocations[16];
    int NumLoadingSkinLayers;
    LoadedSkinLayer* LoadingSkinLayers[512];
public:
    CarLoader();
    ~CarLoader();
    void SetLoadingMode(eLoadingMode mode, int two_player_flag);
    void SetMemoryPoolSize(int size);

    int GetMemoryPoolSize() { return MemoryPoolSize; }
    int IsLoadingInProgress() { return LoadingInProgress; }
    bool MakeSpaceInPool(int size);

    __declspec(noinline) void* AllocateUserMemory(int size,const char* allocationName) {
        const int flags=(CarLoaderMemoryPoolNumber&B_MEMORY_POOL_MASK)|B_MEMORY_ALIGN_128;
        return bMalloc(size,flags);
    }

    void FreeUserMemory(void* mem) { bFree(mem); }
    int Load(RideInfo* ride_info);
    void BeginLoading(void (*callback)(unsigned int), unsigned int parameter);
    int IsLoaded(int id);
    void Unload(int handle);
    void UnloadEverything();
    int DefragmentPool();
    void ServiceTweakables();
    void EnsureHasLoaded(int handle);
private:
    LoadedSolidPack* AllocateSolidPack(const char* filename);
    LoadedTexturePack* AllocateTexturePack(const char* filename, int maxHeaderSize);
    int AllocateSkinLayers(unsigned int* hashes,int number,LoadedSkinLayer** layers,int maxLayers,const char* pack);
    LoadedRideInfo* AllocateRideInfo(RideInfo* ride_info,int is_player_car);
    void UnallocateSolidPack(LoadedSolidPack* loaded_solid_pack);
    void UnallocateTexturePack(LoadedTexturePack* loaded_texture_pack);
    void UnallocateSkinLayers(LoadedSkinLayer** loaded_skin_layer_table,int num_loaded_skin_layers);
    int UnallocateRideInfo(LoadedRideInfo* loaded_ride_info);
    void ServiceLoading();
    void LoadSolidPack(LoadedSolidPack* loaded_solid_pack,int stream_solids);
    int LoadTexturePack(LoadedTexturePack* loaded_texture_pack,int use_memory_pool);
    int LoadCar(LoadedCar* loaded_car);
    int LoadAllWheelModels();
    int LoadAllWheelTextures();
    int LoadAllTexturesFromPack(const char* filename,int loadPerm);
    int LoadSkin(LoadedSkin* loaded_skin,int load_perm_layers);
    int LoadSkinLayers(unsigned int* hashes,int maxHashes,LoadedSkinLayer** layers,int count);
    int UnloadSolidPack(LoadedSolidPack* loaded_solid_pack);
    int UnloadTexturePack(LoadedTexturePack* loaded_texture_pack);
    int UnloadCar(LoadedCar* loaded_car);
    int UnloadWheel(LoadedWheel* loaded_wheel);
    int UnloadSkinTemporaries(LoadedSkin* loaded_skin,int force_unload);
    int UnloadSkinPerms(LoadedSkin* loaded_skin);
    int UnloadSkin(LoadedSkin* loaded_skin);
    int UnloadSkinLayers(unsigned int* hashes,int maxHashes,LoadedSkinLayer** layers,int count);
    void LoadingDoneCallback();
    void LoadedTrackStreamerCallback();
    void LoadedSolidPackCallback(LoadedSolidPack* loaded_solid_pack);
    void LoadedTexturePackCallback(LoadedTexturePack* loaded_texture_pack);
    void LoadedCarCallback(LoadedCar* loaded_car);
    void LoadedWheelModelsCallback();
    void LoadedWheelTexturesCallback();
    void LoadedAllTexturesFromPackCallback();
    void LoadedSkinCallback(LoadedSkin* loaded_skin);
    void LoadedSkinLayers(LoadedSkinLayer** loaded_skin_layer_table,int num_loaded_skin_layers);
    static void LoadedTrackStreamerCallbackBridge(int parameter);
    static void LoadedSolidPackCallbackBridge(unsigned int parameter);
    static void LoadedSolidPackCallbackBridge(int parameter);
    static void LoadedTexturePackCallbackBridge(unsigned int parameter);
    static void LoadedCarCallbackBridge(unsigned int parameter);
    static void LoadedWheelModelsCallbackBridge(unsigned int parameter);
    static void LoadedWheelTexturesCallbackBridge(unsigned int parameter);
    static void LoadedAllTexturesFromPackCallbackBridge(unsigned int parameter);
    static void LoadedSkinCallbackBridge(unsigned int parameter);
    LoadedSolidPack* FindLoadedSolidPack(const char* filename);
    LoadedTexturePack* FindLoadedTexturePack(const char* filename);
    LoadedSkinLayer* FindLoadedSkinLayer(unsigned int name_hash);
    LoadedRideInfo* FindLoadedRideInfo(RideInfo* ride);
    LoadedRideInfo* FindLoadedRideInfo(int id);
    int IsLoaded(LoadedRideInfo* ride);
    int IsAddressInMemoryPool(void* address);
    int IsInMemoryPool(LoadedTexturePack* pack);
    int IsInMemoryPool(LoadedSolidPack* pack);
    int IsCarInMemoryPool(LoadedCar* loaded_car);
    int IsSkinInMemoryPool(LoadedSkin* loaded_skin);
    int IsSkinLayerInMemoryPool(LoadedSkinLayer* loaded_skin_layer);
    int GetMemoryEntries(LoadedTexturePack* pack,void** entries,int count);
    int GetMemoryEntries(LoadedSolidPack* pack,void** entries,int count);
    int GetMemoryEntries(LoadedCar* car,void** entries,int count);
    int GetMemoryEntries(LoadedSkin* skin,void** entries,int count);
    int GetMemoryEntries(LoadedSkinLayer* layer,void** entries,int count);
    int GetMemoryEntries(LoadedWheel* wheel,void** entries,int count);
    void CompositeSkin(LoadedSkin* loaded_skin);
    void PrintInventory();
    void PrintMemoryUsage(bool on_screen);
    int GetMemoryRequired(LoadedRideInfo* loaded_ride_info);
    char* GetPrintHeader();
    int RemoveSomethingFromCarMemoryPool(bool force_unload);
    void UnloadUnallocatedRideInfos(int max_left_unloaded);
    void UnloadAllSkinTemporaries();
    int MakeSpaceInCarMemoryPool(int size,int alignment,bool allowDefragmentation);
    void UnloadOverflowedResources();
    int UnloadRideInfo(LoadedRideInfo* loaded_ride_info,int leave_if_in_mempool);
    bool DefragmentAllocation(void* allocation);
    static void CallUserCallback(int parameter);
    bool AllocateDefragmentStorage();
    void FreeDefragmentStorage();
};
extern CarLoader TheCarLoader;
extern int CarLoaderMemoryPoolNumber;
void InitCarLoader();
void CloseCarLoader();
