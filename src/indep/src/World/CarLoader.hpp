#pragma once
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
    void SetLoadingMode(eLoadingMode mode, int twoPlayer);
    void SetMemoryPoolSize(int size);
    // Original inline CarLoader.hpp line50; the native absolute read009B2C64
    // is this member of TheCarLoader(009B2C00), not a separate budget cell.
    int GetMemoryPoolSize() { return MemoryPoolSize; }
    int IsLoadingInProgress() { return LoadingInProgress; }
    bool MakeSpaceInPool(int size);
    // PC004471C0; debug name is unused in the PC body.
    __declspec(noinline) void* AllocateUserMemory(int size,const char*) {
        const int flags=(CarLoaderMemoryPoolNumber&0xF)|0x2000;
        return bMalloc(size,flags);
    }
    // PC004471E0; native bFree is called even for a null pointer.
    void FreeUserMemory(void* memory) { bFree(memory); }
    int Load(RideInfo* ride);
    void BeginLoading(void (*callback)(unsigned int), unsigned int parameter);
    int IsLoaded(int id);
    void Unload(int id);
    void UnloadEverything();
    int DefragmentPool();
    void ServiceTweakables();
    void EnsureHasLoaded(int id);
private:
    LoadedSolidPack* AllocateSolidPack(const char* filename);
    LoadedTexturePack* AllocateTexturePack(const char* filename, int maxHeaderSize);
    int AllocateSkinLayers(unsigned int* hashes,int number,LoadedSkinLayer** layers,int maxLayers,const char* pack);
    LoadedRideInfo* AllocateRideInfo(RideInfo* ride,int player);
    void UnallocateSolidPack(LoadedSolidPack* pack);
    void UnallocateTexturePack(LoadedTexturePack* pack);
    void UnallocateSkinLayers(LoadedSkinLayer** layers,int count);
    int UnallocateRideInfo(LoadedRideInfo* ride);
    void ServiceLoading();
    void LoadSolidPack(LoadedSolidPack* pack,int priority);
    int LoadTexturePack(LoadedTexturePack* pack,int priority);
    int LoadCar(LoadedCar* car);
    int LoadAllWheelModels();
    int LoadAllWheelTextures();
    int LoadAllTexturesFromPack(const char* filename,int loadPerm);
    int LoadSkin(LoadedSkin* skin,int priority);
    int LoadSkinLayers(unsigned int* hashes,int maxHashes,LoadedSkinLayer** layers,int count);
    int UnloadSolidPack(LoadedSolidPack* pack);
    int UnloadTexturePack(LoadedTexturePack* pack);
    int UnloadCar(LoadedCar* car);
    int UnloadWheel(LoadedWheel* wheel);
    int UnloadSkinTemporaries(LoadedSkin* skin,int unloadPack);
    int UnloadSkinPerms(LoadedSkin* skin);
    int UnloadSkin(LoadedSkin* skin);
    int UnloadSkinLayers(unsigned int* hashes,int maxHashes,LoadedSkinLayer** layers,int count);
    void LoadingDoneCallback();
    void LoadedTrackStreamerCallback();
    void LoadedSolidPackCallback(LoadedSolidPack* pack);
    void LoadedTexturePackCallback(LoadedTexturePack* pack);
    void LoadedCarCallback(LoadedCar* car);
    void LoadedWheelModelsCallback();
    void LoadedWheelTexturesCallback();
    void LoadedAllTexturesFromPackCallback();
    void LoadedSkinCallback(LoadedSkin* skin);
    void LoadedSkinLayers(LoadedSkinLayer** layers,int count);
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
    LoadedSkinLayer* FindLoadedSkinLayer(unsigned int hash);
    LoadedRideInfo* FindLoadedRideInfo(RideInfo* ride);
    LoadedRideInfo* FindLoadedRideInfo(int id);
    int IsLoaded(LoadedRideInfo* ride);
    int IsAddressInMemoryPool(void* address);
    int IsInMemoryPool(LoadedTexturePack* pack);
    int IsInMemoryPool(LoadedSolidPack* pack);
    int IsCarInMemoryPool(LoadedCar* car);
    int IsSkinInMemoryPool(LoadedSkin* skin);
    int IsSkinLayerInMemoryPool(LoadedSkinLayer* layer);
    int GetMemoryEntries(LoadedTexturePack* pack,void** entries,int count);
    int GetMemoryEntries(LoadedSolidPack* pack,void** entries,int count);
    int GetMemoryEntries(LoadedCar* car,void** entries,int count);
    int GetMemoryEntries(LoadedSkin* skin,void** entries,int count);
    int GetMemoryEntries(LoadedSkinLayer* layer,void** entries,int count);
    int GetMemoryEntries(LoadedWheel* wheel,void** entries,int count);
    void CompositeSkin(LoadedSkin* skin);
    void PrintInventory();
    void PrintMemoryUsage(bool print);
    int GetMemoryRequired(LoadedRideInfo* ride);
    char* GetPrintHeader();
    int RemoveSomethingFromCarMemoryPool(bool allowDefragmentation);
    void UnloadUnallocatedRideInfos(int amount);
    void UnloadAllSkinTemporaries();
    int MakeSpaceInCarMemoryPool(int size,int alignment,bool allowDefragmentation);
    void UnloadOverflowedResources();
    int UnloadRideInfo(LoadedRideInfo* ride,int unloadPack);
    bool DefragmentAllocation(void* allocation);
    static void CallUserCallback(int parameter);
    bool AllocateDefragmentStorage();
    void FreeDefragmentStorage();
};
extern CarLoader TheCarLoader;
extern int CarLoaderMemoryPoolNumber;
void InitCarLoader();
void CloseCarLoader();
static_assert(sizeof(CarLoader)==2224,"PC lists +0x28..0x58, pool +0x60, layers +0xB0");
