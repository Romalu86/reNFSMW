#include <cstdint>
#include "../misc/ResourceLoader.hpp"
#include "fenginterfaces/FEngInterface.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../feng/FEList.h"
#include "../feng/FEPackage.h"
#include "../feng/FEChunk.h"
#include "FEPackageData.hpp"
#include "FEPackageManager.hpp"
#include "MenuScreens/common/FEMenuScreen.hpp"

FEPackageManager* FEPackageManager::mInstance;

// Native Init00591D67..00591D75 constructs the vptr and member list only.
FEPackageManager::FEPackageManager() {}

// Original header53, native Loader00585A26..00585A40 appends the bNode base.
FEPackageData* FEPackageManager::Add(FEPackageData* screen)
{
    ScreenList.bList::AddTail(screen);
    return screen;
}

// PC 00591D50; native complete manager layout is vptr plus an eight-byte list.
void FEPackageManager::Init()
{
    if (!mInstance)
        mInstance = ::new (__FILE__, __LINE__) FEPackageManager;
}

// PC 005859E0; the native loader does not use hotchunk_flag.
void FEPackageManager::Loader(bChunk* chunk, bool hotchunk_flag )
{
    FEPackageData* pkg = ::new ("FEPackageData", 0) FEPackageData(chunk);
    Get()->Add(pkg);
}

// PC 00572070 | PS2 Get__16FEPackageManager
FEPackageManager* FEPackageManager::Get()
{ return mInstance; }

// PC 00591E70 | PS2 FindScreen__16FEPackageManagerPCc
MenuScreen* FEPackageManager::FindScreen(const char* pkg_name)
{
    FEPackageData* data=FindFEPackageData(pkg_name);
    return data ? data->GetScreen() : 0;
}

// PC 00591E90 | PS2 FEngFindScreen__FPCc
MenuScreen* FEngFindScreen(const char* package_name)
{ return FEPackageManager::Get()->FindScreen(package_name); }

void HackClearCache(FEPackage* package);

// PC 00572080 | PS2 GetBasePkgName__16FEPackageManagerPCc
const char* FEPackageManager::GetBasePkgName(const char* pkg_name)
{
    const char* base=pkg_name+bStrLen(pkg_name);
    while (base!=pkg_name)
    {
        if (*base=='\\') { ++base; break; }
        --base;
    }
    return base;
}

// PC 005857E0 | PS2 FindFEPackageData__16FEPackageManagerP6bChunk
FEPackageData* FEPackageManager::FindFEPackageData(bChunk* chunk)
{
    for (FEPackageData* data=ScreenList.GetHead();data!=ScreenList.EndOfList();data=data->GetNext())
        if (data->GetChunk()==chunk) return data;
    return 0;
}

// PC 00585820 | PS2 FindFEPackageData__16FEPackageManagerPCc
FEPackageData* FEPackageManager::FindFEPackageData(const char* pkg_name)
{
    unsigned int hash=FEHashUpper(GetBasePkgName(pkg_name));
    for (FEPackageData* data=ScreenList.GetHead();data!=ScreenList.EndOfList();data=data->GetNext())
    {
        unsigned int nameHash;
        bChunk* package = data->GetChunk();
        if (package->GetID()==0x30203u)
        {
            FEChunk* chunk = static_cast<FEChunk*>(data->DataChunk);
            if (chunk->GetID()==0xE76E4546u && chunk->GetFirstChunk()->GetID()==0x64486B50u)
            {
                char* header=chunk->GetFirstChunk()->GetData();
                if (*reinterpret_cast<unsigned int*>(header)>=0x20000u)
                    nameHash = FEHashUpper(header+0x18);
                else nameHash=0;
            }
            else nameHash=0;
        }
        else if (package->GetID()==0x30210u)
            nameHash=*reinterpret_cast<unsigned int*>(package->GetData());
        else nameHash=0;
        if (nameHash==hash)
        {
            bNode* node=data;
            node->Remove();
            bNode* next=ScreenList.HeadNode.Next;
            ScreenList.HeadNode.Next=node;
            next->Prev=node;
            node->Prev=&ScreenList.HeadNode;
            node->Next=next;
            return data;
        }
    }
    return 0;
}

// PC 005858F0 | PS2 FindFEPackageData__16FEPackageManagerP9FEPackage
FEPackageData* FEPackageManager::FindFEPackageData(FEPackage* pkg)
{
    FEPackageData* data=reinterpret_cast<FEPackageData*>(static_cast<std::uintptr_t>(pkg->GetUserParam()));
    if (data)
    {
        bNode* node=data;
        node->Remove();
        bNode* next=ScreenList.HeadNode.Next;
        ScreenList.HeadNode.Next=node;
        next->Prev=node;
        node->Next=next;
        node->Prev=&ScreenList.HeadNode;
    }
    return data;
}

// PC 00591D90 | PS2 FindPackage__16FEPackageManagerPCc
FEPackage* FEPackageManager::FindPackage(const char* pkg_name)
{ FEPackageData* data=FindFEPackageData(pkg_name); return data ? data->GetPackage() : 0; }

// PC 00591DB0 | PS2 GetPackageData__16FEPackageManagerPCc
void* FEPackageManager::GetPackageData(const char* pkg_name)
{ FEPackageData* data=FindFEPackageData(pkg_name); return data ? data->GetDataChunk() : 0; }

// PC 00591E10 | PS2 SetPermanent__16FEPackageManagerPCci
void FEPackageManager::SetPermanent(const char* pkg_name,int flag)
{ FEPackageData* data=FindFEPackageData(pkg_name); if (data) data->SetPermanent(flag); }

// PC 00591E30 | PS2 GetVisibility__16FEPackageManagerPCc
bool FEPackageManager::GetVisibility(const char* pkg_name)
{ FEPackageData* data=FindFEPackageData(pkg_name); return data ? data->GetVisibility() : false; }

// PC 00591E50 | PS2 SetVisibility__16FEPackageManagerPCcb
void FEPackageManager::SetVisibility(const char* pkg_name,bool visible)
{ FEPackageData* data=FindFEPackageData(pkg_name); if (data) data->SetVisibility(visible); }

// PC 00585920 | PS2 SetPackageDataArg__16FEPackageManagerPCci
bool FEPackageManager::SetPackageDataArg(const char* pPackageName,int pArg)
{ FEPackageData* data=Get()->FindFEPackageData(pPackageName); if (data) { data->SetArgument(pArg); return true; } return false; }

// PC 00585950 | PS2 PackageWasLoaded__16FEPackageManagerP9FEPackage
void FEPackageManager::PackageWasLoaded(FEPackage* pkg)
{
    FEPackageData* data = FindFEPackageData(pkg->GetName());
    if (data)
        data->Activate(pkg, data->GetArgument());
}

// PC 00585980 | PS2 PackageWillBeUnloaded__16FEPackageManagerP9FEPackage
void FEPackageManager::PackageWillBeUnloaded(FEPackage* pkg)
{
    FEPackageData* screen=FindFEPackageData(pkg->GetName());
    if (screen)
    {
        delete screen->pScreen;
        screen->pScreen=0;
        if (screen->pPackage) screen->pPackage->SetUserParam(0);
        screen->pPackage=0;
        if (screen->IsCompressedChunk())
        {
            bFree(screen->DataChunk);
            screen->DataChunk=0;
        }
    }
}

// PC 005856F0 | PS2 FEngGetActiveScreensChecksum__Fv
unsigned int FEngGetActiveScreensChecksum()
{ return FEPackageManager::Get()->GetActiveScreensChecksum(); }

// PC 005720B0 | PS2 HACK_FEPkgMgr_GetPackageRenderInfo__FP9FEPackage
FEPackageRenderInfo* HACK_FEPkgMgr_GetPackageRenderInfo(FEPackage* package)
{ FEPackageData* data=reinterpret_cast<FEPackageData*>(static_cast<std::uintptr_t>(package->GetUserParam())); return data ? data->GetRenderInfo() : 0; }

// PC 00585680 | PS2 GetActiveScreensChecksum__16FEPackageManager
unsigned int FEPackageManager::GetActiveScreensChecksum()
{
    unsigned int checksum=0;
    for (FEPackageData* data=ScreenList.GetHead();data!=ScreenList.EndOfList();data=data->GetNext())
    {
        if (data->IsActive() && bStrICmp(data->GetPackage()->GetName(),"EA_TRAX.fng")!=0)
            checksum+=bStringHash(data->GetPackage()->GetName());
    }
    return checksum;
}

// PC 00585700 | PS2 NotifySoundMessage__16FEPackageManagerUiP8FEObjectUiUi
void FEPackageManager::NotifySoundMessage(unsigned int Message,FEObject* obj,unsigned int controller_mask,unsigned int pkg_ptr)
{
    for (FEPackageData* data=ScreenList.GetHead();data!=ScreenList.EndOfList();data=data->GetNext())
    {
        FEPackage* package=data->GetPackage();
        if (package && reinterpret_cast<FEPackage*>(static_cast<std::uintptr_t>(pkg_ptr))==package)
            if (MenuScreen* screen = data->GetScreen()) screen->BaseNotifySound(Message,obj,controller_mask,pkg_ptr);
    }
}

// PC 005A8BA0 | PS2 NotificationMessage__16FEPackageManagerUiP8FEObjectUiUi
void FEPackageManager::NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2)
{
    for (FEPackageData* f=ScreenList.GetHead();f!=ScreenList.EndOfList();f=f->GetNext())
    {
        if (f->GetPackage() && reinterpret_cast<FEPackage*>(static_cast<std::uintptr_t>(Param2))==f->GetPackage())
        {
            if (f->GetScreen()) f->GetScreen()->BaseNotify(Message,pObject,Param1,Param2);
        }
    }
}

// PC 00585770 | PS2 CloseAllPackages__16FEPackageManageri
void FEPackageManager::CloseAllPackages(int close_permanent)
{
    for (FEPackageData* data=ScreenList.GetHead();data!=ScreenList.EndOfList();data=data->GetNext())
    {
        if (data->GetPermanent() && !close_permanent)
        {
            if (data->GetPackage()) HackClearCache(data->GetPackage());
        }
        else data->Close();
    }
}

// PC 005A8B00 | PS2 BroadcastMessage__16FEPackageManagerUi
void FEPackageManager::BroadcastMessage(unsigned int msg)
{
    FEPackageData* targets[32];
    int count=0;
    for (FEPackageData* data=ScreenList.GetHead();data!=ScreenList.EndOfList();data=data->GetNext())
    {
        FEPackage* package=data->GetPackage();
        if (package && count<32 && (msg!=0x9803F6E2u || package->IsInputEnabled()))
            targets[count++]=data;
    }
    for (int i=0;i<count;++i)
    {
        FEPackage* package=targets[i]->GetPackage();
        if (package)
            targets[i]->NotificationMessage(msg,0,0,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(package)));
    }
}

// PC 00585A50 | PS2 UnLoader__16FEPackageManagerP6bChunkb
void FEPackageManager::UnLoader(bChunk* chunk,bool hotchunk_flag )
{
    cFEng::Get()->ServiceFengOnly();
    FEPackageData* data=FindFEPackageData(chunk);
    if (data)
    {
        data->ClearHotchunk();
        data->Close();
        data->Remove();
        delete data;
    }
}

// PC 00585AA0 | PS2 LoaderFEngPackage__FP6bChunk
int LoaderFEngPackage(bChunk* chunk)
{
    if (chunk->GetID()!=0x30203u && chunk->GetID()!=0x30210u) return 0;
    FEPackageManager* manager=FEPackageManager::Get();
    manager->Loader(chunk,IsCurrentlyHotChunking());
    return 1;
}

// PC 00585AE0 | PS2 UnloaderFEngPackage__FP6bChunk
int UnloaderFEngPackage(bChunk* chunk)
{
    if (chunk->GetID()!=0x30203u && chunk->GetID()!=0x30210u) return 0;
    FEPackageManager* manager=FEPackageManager::Get();
    bool hotchunk_flag=IsCurrentlyHotChunking();
    manager->UnLoader(chunk,hotchunk_flag);
    return 1;
}

#include "../../../pc/src/Input/PCMouseInput.hpp"

// Complete native5A8C10, separate from ordinary Tick.
void FEPackageManager::TickErrorPC()
{
    BroadcastMessage(0xD0678849);
}

void FEPackageManager::Tick()
{
    if(pcFrontendMouse.HasActivity())BroadcastMessage(0x9803F6E2);
    BroadcastMessage(0xC98356BA);
}
