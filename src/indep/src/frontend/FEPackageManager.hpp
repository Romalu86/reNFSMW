#pragma once
#include "FEPackageData.hpp"
class FEPackage;
class FEObject;
class bChunk;
class MenuScreen;
class FEPackageManager
{
public:
    static void Init();
    static void Destroy();
    static FEPackageManager* Get();
    FEPackage* FindPackage(const char* name);
    void CloseAllPackages(int close_permanent);
    void Tick();
    void TickErrorPC();
    void Loader(bChunk* chunk,bool hotchunk_flag);
    void UnLoader(bChunk* chunk,bool hotchunk_flag);
    void SetPermanent(const char* name,int flag);
    MenuScreen* FindScreen(const char* name);
    unsigned int GetActiveScreensChecksum();
    void SetVisibility(const char* name,bool visible);
    bool GetVisibility(const char* name);
    bool SetUseIdleList(const char* name,bool use_idle_list);
    const char* GetBasePkgName(const char* name);
    bool SetPackageDataArg(const char* name,int arg);
private:
    static FEPackageManager* mInstance;
    FEPackageManager();
    virtual ~FEPackageManager();
    bTList<FEPackageData> ScreenList;
    FEPackageData* FindFEPackageData(bChunk* chunk);
    FEPackageData* FindFEPackageData(const char* name);
    FEPackageData* FindFEPackageData(FEPackage* package);
    FEPackageData* Add(FEPackageData* screen);
    FEPackageData* Remove(FEPackageData* screen);
    void PackageWasLoaded(FEPackage* package);
    void PackageWillBeUnloaded(FEPackage* package);
    void BroadcastMessage(unsigned int message);
    void NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2);
    void NotifySoundMessage(unsigned int Message,FEObject* obj,unsigned int controller_mask,unsigned int pkg_ptr);
    void* GetPackageData(const char* name);
    friend class cFEngGameInterface;
    friend class DialogInterface;
    friend void LoadingTips_FinishLoadingTexBridge(unsigned int callbackData);
};
MenuScreen* FEngFindScreen(const char* name);
unsigned int FEngGetActiveScreensChecksum();
FEPackageRenderInfo* HACK_FEPkgMgr_GetPackageRenderInfo(FEPackage* package);
int LoaderFEngPackage(bChunk* chunk);
int UnloaderFEngPackage(bChunk* chunk);

inline FEPackageManager::~FEPackageManager()
{}
