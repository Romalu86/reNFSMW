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

// Original complete named receiver fields: PC vptr+0, bool+4, game mode+8.
// Inherited virtual contracts and connected renderer/joy ABI remain partial.
class cFEngGameInterface : public FEGameInterface
{
public:
    static cFEngGameInterface* pInstance;
    cFEngGameInterface();
    virtual ~cFEngGameInterface();
    bool LoadResources(FEPackage*,int,FEResourceRequest*) ;
    bool UnloadResources(FEPackage*,int,FEResourceRequest*) ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void NotifySoundMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void GenerateRenderContext(unsigned short,FEObject*) ;
    bool GetContextTransform(unsigned short,FEMatrix4&) ;
    void RenderObject(FEObject*) ;
    void GetViewTransformation(FEMatrix4*) ;
    void BeginPackageRendering(FEPackage*) ;
    void EndPackageRendering(FEPackage*) ;
    unsigned char* GetPackageData(const char*,unsigned char**,bool&) ;
    void PackageWasLoaded(FEPackage*) ;
    bool PackageWillUnload(FEPackage*) ;
    unsigned int GetJoyPadMask(unsigned char) ;
    void GetMouseInfo(FEMouseInfo&) ;
    bool DoesPointTouchObject(float,float,FEObject*) ;
    void OutputWarning(const char*,FEng_WarningLevel) ;
private:
    bool RenderThisPackage;
    int iGameMode;
};

// Original singleton; native zero-filled pointer0091CAD4.
#pragma bss_seg(push, ".bss$W67")
cFEngGameInterface* cFEngGameInterface::pInstance;
#pragma bss_seg(pop)

// PC 00516300; GetBaseName__FPcPCc.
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

// PC 005254E0; __18cFEngGameInterface.
cFEngGameInterface::cFEngGameInterface()
{
    RenderThisPackage=true;
    iGameMode=0;
}

// PC 00516440; _$_18cFEngGameInterface.
cFEngGameInterface::~cFEngGameInterface()
{

}

// PC 00516450; LoadResources__18cFEngGameInterfaceP9FEPackageiP17FEResourceRequest.
bool cFEngGameInterface::LoadResources(FEPackage* package , int count, FEResourceRequest* requests)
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

// PC 005164F0; UnloadResources__18cFEngGameInterfaceP9FEPackageiP17FEResourceRequest.
bool cFEngGameInterface::UnloadResources(FEPackage* package , int count, FEResourceRequest* requests)
{
    for (int i=0;i<count;++i)
        if (requests[i].Type==4) bFree(reinterpret_cast<void*>(requests[i].Handle));
    return true;
}

// PC 00516520; NotificationMessage__18cFEngGameInterfaceUiP8FEObjectUiUi.
void cFEngGameInterface::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message==0x05922615u || message==0x7E4D1288u) return;
    FEPackageManager::Get()->NotificationMessage(message,object,param1,param2);
}

// PC 00516560; NotifySoundMessage__18cFEngGameInterfaceUiP8FEObjectUiUi.
void cFEngGameInterface::NotifySoundMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    FEPackageManager::Get()->NotifySoundMessage(message,object,param1,param2);
}

// PC 00516590; GenerateRenderContext__18cFEngGameInterfaceUsP8FEObject.
void cFEngGameInterface::GenerateRenderContext(unsigned short context, FEObject* object)
{
    cFEngRender::mInstance->GenerateRenderContext(context,object);
}

// PC 005165A0; GetContextTransform__18cFEngGameInterfaceUsR9FEMatrix4.
bool cFEngGameInterface::GetContextTransform(unsigned short context, FEMatrix4& matrix)
{
    matrix.Identify();
    if (context)
    {
        RenderContext* current=cFEngRender::mInstance->GetRenderContext(context);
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

// PC 00516690; GetViewTransformation__18cFEngGameInterfaceP9FEMatrix4.
void cFEngGameInterface::GetViewTransformation(FEMatrix4* matrix)
{
    matrix->Identify();
}

// PC 00516710; EndPackageRendering__18cFEngGameInterfaceP9FEPackage.
void cFEngGameInterface::EndPackageRendering(FEPackage* package)
{
    cFEngRender::mInstance->PackageFinished(package);
}

// PC 00516840; GetPackageData__18cFEngGameInterfacePCcPPUcRb.
unsigned char* cFEngGameInterface::GetPackageData(const char* name, unsigned char** data , bool& allocated)
{
    allocated=false;
    return static_cast<unsigned char*>(FEPackageManager::Get()->GetPackageData(name));
}

// PC 00516860; GetJoyPadMask__18cFEngGameInterfaceUc.
unsigned int cFEngGameInterface::GetJoyPadMask(unsigned char index)
{
    return cFEngJoyInput::mInstance->GetJoyPadMask(index);
}

// PC 005168C0; OutputWarning__18cFEngGameInterfacePCc17FEng_WarningLevel.
void cFEngGameInterface::OutputWarning(const char* text , FEng_WarningLevel level )
{

}

// PC 0054EA20; DoesPointTouchObject__18cFEngGameInterfaceffP8FEObject.
bool cFEngGameInterface::DoesPointTouchObject(float x, float y, FEObject* object)
{
    return FEngTestForIntersection(x,y,object);
}

RenderObjectDisconnect::RenderObjectDisconnect() {}

// PC 00525640; PackageWillUnload__18cFEngGameInterfaceP9FEPackage.
bool cFEngGameInterface::PackageWillUnload(FEPackage* package)
{
    FEngMovieStopper movieStop;
    package->ForAllObjects(movieStop);
    RenderObjectDisconnect disconnect;
    disconnect.pFEngRenderer=cFEngRender::mInstance;
    disconnect.PkgRenderInfo=HACK_FEPkgMgr_GetPackageRenderInfo(package);
    package->ForAllObjects(disconnect);
    FEPackageManager::Get()->PackageWillBeUnloaded(package);
    return true;
}


// Original static colors; native CRT initializers 008863F0/00886400/00886410.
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
    if(pObject->Flags&0x10)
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
    if(g_discErrorOccured&&pPackage->GetNameHash()!=0x942C98B5u)RenderThisPackage=false;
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
