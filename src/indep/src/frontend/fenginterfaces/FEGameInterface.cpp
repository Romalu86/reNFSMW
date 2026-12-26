#include "../../Identifiers/MenuFlags.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../feng/FEGameInterface.h"
#include "FEngInterfaceFEObjects.hpp"
#include "../FEPackageManager.hpp"
#include "../FEObjectCallbacks.hpp"
#include "../FEngRender.hpp"
#include "../FEJoyInput.hpp"
#include "../../feng/FEPackage.h"
#include "../../feng/FEMath.h"
#include "../../feng/FEMouse.h"
#include "../../../bware/inc/bware.hpp"

class cFEngGameInterface : public FEGameInterface
{
public:
    static cFEngGameInterface* pInstance;
    cFEngGameInterface();
    virtual ~cFEngGameInterface();
    bool LoadResources(FEPackage* pPackage,int Count,FEResourceRequest* pList) ;
    bool UnloadResources(FEPackage* pPackage,int Count,FEResourceRequest* pList) ;
    void NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
    void NotifySoundMessage(unsigned int Message,FEObject* pObject,unsigned int ControlMask,unsigned int pPackagePtr) ;
    void GenerateRenderContext(unsigned short uContext,FEObject* pObject) ;
    bool GetContextTransform(unsigned short uContext,FEMatrix4& Matrix) ;
    void RenderObject(FEObject* pObject) ;
    void GetViewTransformation(FEMatrix4* pView) ;
    void BeginPackageRendering(FEPackage* pPackage) ;
    void EndPackageRendering(FEPackage* pPackage) ;
    unsigned char* GetPackageData(const char* pPackageName,unsigned char** pBlockStart,bool& bDeleteBlock) ;
    void PackageWasLoaded(FEPackage* pPackage) ;
    bool PackageWillUnload(FEPackage* pPackage) ;
    unsigned int GetJoyPadMask(unsigned char feng_pad_index) ;
    void GetMouseInfo(FEMouseInfo& Info) ;
    bool DoesPointTouchObject(float xPos,float yPos,FEObject* pButton) ;
    void OutputWarning(const char* pString,FEng_WarningLevel WarningLevel) ;
private:
    bool RenderThisPackage;
    int iGameMode;
};

#pragma bss_seg(push, ".bss$W67")
cFEngGameInterface* cFEngGameInterface::pInstance;
#pragma bss_seg(pop)

static char* GetBaseName(char* destination, const char* filename)
{
    int position=0, first=0;
    while (filename[position])
    {
        int value=filename[position++];
        if (value=='\\' || value=='/') first=position;
    }
    int last=position;
    while (position)
    {
        if (filename[position]=='.') { last=position; break; }
        --position;
    }
    int count=0;
    for (position=first;position<last;++position) destination[count++]=filename[position];
    destination[count]=0;
    return destination;
}

cFEngGameInterface::cFEngGameInterface()
{
    RenderThisPackage=true;
    iGameMode=0;
}

cFEngGameInterface::~cFEngGameInterface()
{

}

bool cFEngGameInterface::LoadResources(FEPackage* pPackage , int count, FEResourceRequest* requests)
{
    char filename[256];
    for (int i=0;i<count;++i)
    {
        bToUpper(GetBaseName(filename,requests[i].pFilename));
        if (requests[i].Type==4)
        {
            char* memory=static_cast<char*>(bMalloc(256,0));
            bStrNCpy(memory,filename,256);
            requests[i].Handle=reinterpret_cast<unsigned int>(memory);
        }
        else requests[i].Handle=bStringHash(filename);
        requests[i].UserParam=0;
    }
    return true;
}

bool cFEngGameInterface::UnloadResources(FEPackage* pPackage , int count, FEResourceRequest* requests)
{
    for (int i=0;i<count;++i)
        if (requests[i].Type==4) bFree(reinterpret_cast<void*>(requests[i].Handle));
    return true;
}

void cFEngGameInterface::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message==FE_KEY_DISABLE_INPUTS || message==FE_KEY_ENABLE_INPUTS) return;
    FEPackageManager::Get()->NotificationMessage(message,object,param1,param2);
}

void cFEngGameInterface::NotifySoundMessage(unsigned int message, FEObject* object, unsigned int ControlMask, unsigned int pPackagePtr)
{
    FEPackageManager::Get()->NotifySoundMessage(message,object,ControlMask,pPackagePtr);
}

void cFEngGameInterface::GenerateRenderContext(unsigned short uContext, FEObject* object)
{
    cFEngRender::mInstance->GenerateRenderContext(uContext,object);
}

bool cFEngGameInterface::GetContextTransform(unsigned short uContext, FEMatrix4& matrix)
{
    matrix.Identify();
    if (uContext)
    {
        RenderContext* current=cFEngRender::mInstance->GetRenderContext(uContext);
        if (current)
        {
            matrix.m11=current->matrix.v0.x;
            matrix.m12=current->matrix.v0.y;
            matrix.m13=current->matrix.v0.z;
            matrix.m14=current->matrix.v0.w;
            matrix.m21=current->matrix.v1.x;
            matrix.m22=current->matrix.v1.y;
            matrix.m23=current->matrix.v1.z;
            matrix.m24=current->matrix.v1.w;
            matrix.m31=current->matrix.v2.x;
            matrix.m32=current->matrix.v2.y;
            matrix.m33=current->matrix.v2.z;
            matrix.m34=current->matrix.v2.w;
            matrix.m41=current->matrix.v3.x;
            matrix.m42=current->matrix.v3.y;
            matrix.m43=current->matrix.v3.z;
            matrix.m44=current->matrix.v3.w;
        }
    }
    return true;
}

void cFEngGameInterface::GetViewTransformation(FEMatrix4* pView)
{
    pView->Identify();
}

void cFEngGameInterface::EndPackageRendering(FEPackage* pPackage)
{
    cFEngRender::mInstance->PackageFinished(pPackage);
}

unsigned char* cFEngGameInterface::GetPackageData(const char* pPackageName, unsigned char** pBlockStart , bool& bDeleteBlock)
{
    bDeleteBlock=false;
    return static_cast<unsigned char*>(FEPackageManager::Get()->GetPackageData(pPackageName));
}

unsigned int cFEngGameInterface::GetJoyPadMask(unsigned char feng_pad_index)
{
    return cFEngJoyInput::mInstance->GetJoyPadMask(feng_pad_index);
}

void cFEngGameInterface::OutputWarning(const char* pString , FEng_WarningLevel WarningLevel )
{

}

bool cFEngGameInterface::DoesPointTouchObject(float xPos, float yPos, FEObject* pButton)
{
    return FEngTestForIntersection(xPos,yPos,pButton);
}

RenderObjectDisconnect::RenderObjectDisconnect() {}

bool cFEngGameInterface::PackageWillUnload(FEPackage* pPackage)
{
    FEngMovieStopper movieStop;
    pPackage->ForAllObjects(movieStop);
    RenderObjectDisconnect disconnect;
    disconnect.pFEngRenderer=cFEngRender::mInstance;
    disconnect.PkgRenderInfo=HACK_FEPkgMgr_GetPackageRenderInfo(pPackage);
    pPackage->ForAllObjects(disconnect);
    FEPackageManager::Get()->PackageWillBeUnloaded(pPackage);
    return true;
}

#pragma bss_seg(push, ".bss$731")
static FEColor gNormal(0xFFE6E6C8u);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$730")
static FEColor gTint(0xFFFFAF41u);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$732")
static FEColor gRapsheet(0xFFAAE646u);
#pragma bss_seg(pop)
const char* FEngPleaseRenderSinglePackage=0;
extern int g_discErrorOccured;
#include "../../../../pc/src/Input/PCMouseInput.hpp"

void cFEngGameInterface::RenderObject(FEObject* pObject)
{
    bool visible=!(pObject->Flags&1)&&RenderThisPackage;
    if(pObject->Flags&FE_APPLY_GAME_MODE_TINT)
    {
        if(iGameMode==0)pObject->GetObjData()->Col=gNormal;
        else if(iGameMode==1)pObject->GetObjData()->Col=gTint;
        else if(iGameMode==2)pObject->GetObjData()->Col=gRapsheet;
    }
    if(visible)cFEngRender::mInstance->AddToRenderList(pObject);
}

void cFEngGameInterface::BeginPackageRendering(FEPackage* pPackage)
{
    RenderThisPackage=true;
    if(g_discErrorOccured&&pPackage->GetNameHash()!=FE_KEY_DISCERROR_FNG)RenderThisPackage=false;
    if(FEngPleaseRenderSinglePackage&&FEHashUpper(FEngPleaseRenderSinglePackage)!=pPackage->GetNameHash())RenderThisPackage=false;
    if(!FEPackageManager::Get()->GetVisibility(pPackage->GetName()))RenderThisPackage=false;
    cFEngRender::mInstance->PrepForPackage(pPackage);
}

void HackClearCache(FEPackage* pkg)
{
    RenderObjectDisconnect disconnect;
    disconnect.pFEngRenderer=cFEngRender::mInstance;
    disconnect.PkgRenderInfo=HACK_FEPkgMgr_GetPackageRenderInfo(pkg);
    pkg->ForAllObjects(disconnect);
}

void cFEngGameInterface::GetMouseInfo(FEMouseInfo& Info)
{
    Info.XPos=static_cast<short>(static_cast<long long>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f));
    Info.YPos=static_cast<short>(static_cast<long long>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f));
    Info.ButtonMask=static_cast<unsigned short>((pcFrontendMouse.GetSecondaryButton()<<1)|pcFrontendMouse.GetPrimaryButton());
}

#include "FEngInterface.hpp"
#include "../database/FEDatabase.hpp"
#include "../../Gameplay/GRaceStatus.h"

void cFEngGameInterface::PackageWasLoaded(FEPackage* pPackage)
{
    pPackage->InitializePackage();
    pPackage->SetExecute(true);
    if (!pPackage->IsLibrary()) pPackage->Update(cFEng::Get()->GetEngine(),0);
    FEPackageManager::Get()->PackageWasLoaded(pPackage);
    FEngMovieStarter movie_starter(pPackage);
    pPackage->ForAllObjects(movie_starter);
    FEngHidePCObjects pcHideObjects;
    pPackage->ForAllObjects(pcHideObjects);
    FEngTransferFlagsToChildren transfer_to_children(4);
    pPackage->ForAllObjects(transfer_to_children);
    if (GRaceStatus::Exists()) iGameMode=1;
    else if (FEDatabase && FEDatabase->IsRapSheetMode()) iGameMode=2;
    else iGameMode=0;
}
