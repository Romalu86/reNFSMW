#include "../Identifiers/InterfaceLimits.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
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
FEPackageManager::FEPackageManager() {}

FEPackageData* FEPackageManager::Add(FEPackageData* screen)
{
    ScreenList.bList::AddTail(screen);
    return screen;
}


void FEPackageManager::Init()
{
    if (!mInstance)
        mInstance = ::new (__FILE__, __LINE__) FEPackageManager;
}


void FEPackageManager::Loader(bChunk* chunk, bool hotchunk_flag )
{
    FEPackageData* pkg = ::new ("FEPackageData", 0) FEPackageData(chunk);
    Get()->Add(pkg);
}


FEPackageManager* FEPackageManager::Get()
{ return mInstance; }


MenuScreen* FEPackageManager::FindScreen(const char* pkg_name)
{
    FEPackageData* packageData=FindFEPackageData(pkg_name);
    return packageData ? packageData->GetScreen() : 0;
}


MenuScreen* FEngFindScreen(const char* package_name)
{ return FEPackageManager::Get()->FindScreen(package_name); }

void HackClearCache(FEPackage* package);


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


FEPackageData* FEPackageManager::FindFEPackageData(bChunk* chunk)
{
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
        if (packageData->GetChunk()==chunk) return packageData;
    return 0;
}


FEPackageData* FEPackageManager::FindFEPackageData(const char* pkg_name)
{
    unsigned int hash=FEHashUpper(GetBasePkgName(pkg_name));
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
    {
        unsigned int nameHash;
        bChunk* package = packageData->GetChunk();
        if (package->GetID()==FE_CHUNK_TAG_PACKAGE_DATA)
        {
            FEChunk* chunk = static_cast<FEChunk*>(packageData->DataChunk);
            if (chunk->GetID()==FE_CHUNK_TAG_FRONT_END && chunk->GetFirstChunk()->GetID()==FE_CHUNK_TAG_PACKAGE_HEADER)
            {
                char* header=chunk->GetFirstChunk()->GetData();
                if (*reinterpret_cast<unsigned int*>(header)>=FE_PACKAGE_MIN_VERSION)
                    nameHash = FEHashUpper(header+FE_PACKAGE_NAME_OFFSET);
                else nameHash=0;
            }
            else nameHash=0;
        }
        else if (package->GetID()==FE_CHUNK_TAG_PACKAGE_DATA_END)
            nameHash=*reinterpret_cast<unsigned int*>(package->GetData());
        else nameHash=0;
        if (nameHash==hash)
        {
            bNode* listNode=packageData;
            listNode->Remove();
            bNode* next=ScreenList.HeadNode.Next;
            ScreenList.HeadNode.Next=listNode;
            next->Prev=listNode;
            listNode->Prev=&ScreenList.HeadNode;
            listNode->Next=next;
            return packageData;
        }
    }
    return 0;
}


FEPackageData* FEPackageManager::FindFEPackageData(FEPackage* pkg)
{
    FEPackageData* packageData=reinterpret_cast<FEPackageData*>(static_cast<std::uintptr_t>(pkg->GetUserParam()));
    if (packageData)
    {
        bNode* listNode=packageData;
        listNode->Remove();
        bNode* next=ScreenList.HeadNode.Next;
        ScreenList.HeadNode.Next=listNode;
        next->Prev=listNode;
        listNode->Next=next;
        listNode->Prev=&ScreenList.HeadNode;
    }
    return packageData;
}


FEPackage* FEPackageManager::FindPackage(const char* pkg_name)
{ FEPackageData* packageData=FindFEPackageData(pkg_name); return packageData ? packageData->GetPackage() : 0; }


void* FEPackageManager::GetPackageData(const char* pkg_name)
{ FEPackageData* packageData=FindFEPackageData(pkg_name); return packageData ? packageData->GetDataChunk() : 0; }


void FEPackageManager::SetPermanent(const char* pkg_name,int flag)
{ FEPackageData* packageData=FindFEPackageData(pkg_name); if (packageData) packageData->SetPermanent(flag); }


bool FEPackageManager::GetVisibility(const char* pkg_name)
{ FEPackageData* packageData=FindFEPackageData(pkg_name); return packageData ? packageData->GetVisibility() : false; }


void FEPackageManager::SetVisibility(const char* pkg_name,bool visible)
{ FEPackageData* packageData=FindFEPackageData(pkg_name); if (packageData) packageData->SetVisibility(visible); }


bool FEPackageManager::SetPackageDataArg(const char* pPackageName,int pArg)
{ FEPackageData* packageData=Get()->FindFEPackageData(pPackageName); if (packageData) { packageData->SetArgument(pArg); return true; } return false; }


void FEPackageManager::PackageWasLoaded(FEPackage* pkg)
{
    FEPackageData* packageData = FindFEPackageData(pkg->GetName());
    if (packageData)
        packageData->Activate(pkg, packageData->GetArgument());
}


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


unsigned int FEngGetActiveScreensChecksum()
{ return FEPackageManager::Get()->GetActiveScreensChecksum(); }


FEPackageRenderInfo* HACK_FEPkgMgr_GetPackageRenderInfo(FEPackage* package)
{ FEPackageData* packageData=reinterpret_cast<FEPackageData*>(static_cast<std::uintptr_t>(package->GetUserParam())); return packageData ? packageData->GetRenderInfo() : 0; }


unsigned int FEPackageManager::GetActiveScreensChecksum()
{
    unsigned int checksum=0;
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
    {
        if (packageData->IsActive() && bStrICmp(packageData->GetPackage()->GetName(),"EA_TRAX.fng")!=0)
            checksum+=bStringHash(packageData->GetPackage()->GetName());
    }
    return checksum;
}


void FEPackageManager::NotifySoundMessage(unsigned int Message,FEObject* obj,unsigned int controller_mask,unsigned int pkg_ptr)
{
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
    {
        FEPackage* package=packageData->GetPackage();
        if (package && reinterpret_cast<FEPackage*>(static_cast<std::uintptr_t>(pkg_ptr))==package)
            if (MenuScreen* screen = packageData->GetScreen()) screen->BaseNotifySound(Message,obj,controller_mask,pkg_ptr);
    }
}


void FEPackageManager::NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2)
{
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
    {
        if (packageData->GetPackage() && reinterpret_cast<FEPackage*>(static_cast<std::uintptr_t>(Param2))==packageData->GetPackage())
        {
            if (packageData->GetScreen()) packageData->GetScreen()->BaseNotify(Message,pObject,Param1,Param2);
        }
    }
}


void FEPackageManager::CloseAllPackages(int close_permanent)
{
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
    {
        if (packageData->GetPermanent() && !close_permanent)
        {
            if (packageData->GetPackage()) HackClearCache(packageData->GetPackage());
        }
        else packageData->Close();
    }
}


void FEPackageManager::BroadcastMessage(unsigned int msg)
{
    FEPackageData* targets[32];
    int count=0;
    for (FEPackageData* packageData=ScreenList.GetHead();packageData!=ScreenList.EndOfList();packageData=packageData->GetNext())
    {
        FEPackage* package=packageData->GetPackage();
        if (package && count<32 && (msg!=FE_KEY_UPDATE_MOUSE_SELECTION || package->IsInputEnabled()))
            targets[count++]=packageData;
    }
    for (int i=0;i<count;++i)
    {
        FEPackage* package=targets[i]->GetPackage();
        if (package)
            targets[i]->NotificationMessage(msg,0,0,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(package)));
    }
}


void FEPackageManager::UnLoader(bChunk* chunk,bool hotchunk_flag )
{
    cFEng::Get()->ServiceFengOnly();
    FEPackageData* packageData=FindFEPackageData(chunk);
    if (packageData)
    {
        packageData->ClearHotchunk();
        packageData->Close();
        packageData->Remove();
        delete packageData;
    }
}


int LoaderFEngPackage(bChunk* chunk)
{
    if (chunk->GetID()!=FE_CHUNK_TAG_PACKAGE_DATA && chunk->GetID()!=FE_CHUNK_TAG_PACKAGE_DATA_END) return 0;
    FEPackageManager* packageManager=FEPackageManager::Get();
    packageManager->Loader(chunk,IsCurrentlyHotChunking());
    return 1;
}


int UnloaderFEngPackage(bChunk* chunk)
{
    if (chunk->GetID()!=FE_CHUNK_TAG_PACKAGE_DATA && chunk->GetID()!=FE_CHUNK_TAG_PACKAGE_DATA_END) return 0;
    FEPackageManager* packageManager=FEPackageManager::Get();
    bool hotchunk_flag=IsCurrentlyHotChunking();
    packageManager->UnLoader(chunk,hotchunk_flag);
    return 1;
}

#include "../../../pc/src/Input/PCMouseInput.hpp"


void FEPackageManager::TickErrorPC()
{
    BroadcastMessage(FE_MSG_PACKAGE_MANAGER_BROADCAST);
}

void FEPackageManager::Tick()
{
    if(pcFrontendMouse.HasActivity())BroadcastMessage(FE_KEY_UPDATE_MOUSE_SELECTION_NATIVE);
    BroadcastMessage(FE_KEY_INPUT_NOTIFICATION_NATIVE);
}
