#include "uiMarkerSelect.hpp"
#include "uiRepSheetRivalFlow.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../../feng/FEPackage.h"
char* GetLocalizedString(unsigned int);
void GetLocalizedString(char*,unsigned int,unsigned int);
struct MarkerSelectInfo
{
    FEMarkerManager::ePossibleMarker Marker;
    unsigned int IconHash,CategoryIconHash,NameHash,CategoryNameHash,BlurbHash,CategoryBlurbHash;
};
// Original global spelling is present in FDR33 STABS; all21 native records copied exactly.
MarkerSelectInfo MarkerSelectInfos[21]={
    {static_cast<FEMarkerManager::ePossibleMarker>(1),0x4887F351u,0xC61C8D3Au,0x140000B8u,0x946FD2EFu,0x862BFA1Bu,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(2),0x4F424E0Fu,0xC61C8D3Au,0x1ABA5B76u,0x946FD2EFu,0x8CE654D9u,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(3),0x6FEA04C8u,0xC61C8D3Au,0x972BB750u,0x946FD2EFu,0x081C7393u,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(4),0x8E284227u,0xC61C8D3Au,0x963CB08Bu,0x946FD2EFu,0xE684E82Eu,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(5),0x00190EB6u,0xC61C8D3Au,0x15A0581Bu,0x946FD2EFu,0x87CC517Eu,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(6),0x7373F1EFu,0xC61C8D3Au,0x7CA5D234u,0x946FD2EFu,0x0BAE16D7u,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(7),0xD142D3E3u,0xC61C8D3Au,0x047F128Au,0x946FD2EFu,0x54C74A2Du,0x734A54CDu},
    {static_cast<FEMarkerManager::ePossibleMarker>(8),0xAF393DBAu,0x73272ED2u,0x8D3EAD36u,0x4F7990C7u,0x44E9D2F9u,0x2D078425u},
    {static_cast<FEMarkerManager::ePossibleMarker>(9),0xF375276Eu,0x73272ED2u,0x7C9F56CAu,0x4F7990C7u,0x0BA79B6Du,0x2D078425u},
    {static_cast<FEMarkerManager::ePossibleMarker>(10),0xC51A4F62u,0x73272ED2u,0xACF029DEu,0x4F7990C7u,0x649B4FA1u,0x2D078425u},
    {static_cast<FEMarkerManager::ePossibleMarker>(11),0xC19491CCu,0x73272ED2u,0x7CA4B8DBu,0x4F7990C7u,0x0BACFD7Eu,0x2D078425u},
    {static_cast<FEMarkerManager::ePossibleMarker>(12),0x25A4375Eu,0x73272ED2u,0x8E9F2DADu,0x4F7990C7u,0xBF1F2090u,0x2D078425u},
    {static_cast<FEMarkerManager::ePossibleMarker>(14),0xD35F04C0u,0xE69D4F7Cu,0x420BAE25u,0x4D3BF011u,0xB437A788u,0xDC884F2Fu},
    {static_cast<FEMarkerManager::ePossibleMarker>(15),0xA9135927u,0xE69D4F7Cu,0x00000000u,0x4D3BF011u,0x00000000u,0xDC884F2Fu},
    {static_cast<FEMarkerManager::ePossibleMarker>(16),0x0DB89E17u,0xE69D4F7Cu,0x00000000u,0x4D3BF011u,0x00000000u,0xDC884F2Fu},
    {static_cast<FEMarkerManager::ePossibleMarker>(13),0x8BA602FCu,0xE69D4F7Cu,0x972B9E81u,0x4D3BF011u,0x081C5AC4u,0xDC884F2Fu},
    {static_cast<FEMarkerManager::ePossibleMarker>(17),0x28D4FE33u,0xBDAA5794u,0xCDF089BAu,0x9D8DCEE9u,0x7B0067DDu,0x015BCE87u},
    {static_cast<FEMarkerManager::ePossibleMarker>(18),0x67E2461Du,0xBDAA5794u,0x692B39AAu,0x9D8DCEE9u,0x163B17CDu,0x015BCE87u},
    {static_cast<FEMarkerManager::ePossibleMarker>(19),0x28D128D2u,0xBDAA5794u,0x7C9C5DDFu,0x9D8DCEE9u,0x0BA4A282u,0x015BCE87u},
    {static_cast<FEMarkerManager::ePossibleMarker>(20),0xB06C3D98u,0xBDAA5794u,0xA43FDA9Cu,0x9D8DCEE9u,0x5BEB005Fu,0x015BCE87u},
    {static_cast<FEMarkerManager::ePossibleMarker>(21),0x189F4EF0u,0xBDAA5794u,0x46148621u,0x9D8DCEE9u,0xFDBFABE4u,0x015BCE87u},
};


int FEMarkerSelection::GetButtonIndex(unsigned int hash)
{
    switch(hash) {
    case 0xCDA0A66Bu:return 0;
    case 0xCDA0A66Cu:return 1;case 0xCDA0A66Du:return 2;case 0xCDA0A66Eu:return 3;
    case 0xCDA0A66Fu:return 4;case 0xCDA0A670u:return 5;default:return 0;
    }
}


int FEMarkerSelection::GetSelectedButtonIndex()
{
    FEObject* button=FEngGetCurrentButton(GetPackageName());
    return button?GetButtonIndex(button->NameHash):0;
}


static MarkerSelectInfo* GetMarkerSelectInfo(FEMarkerManager::ePossibleMarker marker)
{
    for(int i=0;i<21;++i) if(MarkerSelectInfos[i].Marker==marker) return &MarkerSelectInfos[i];
    return 0;
}


unsigned int FEMarkerSelection::GetIconHashForType(FEMarkerManager::ePossibleMarker marker)
{ return GetMarkerSelectInfo(marker)->IconHash; }


unsigned int FEMarkerSelection::GetCategoryIconHashForType(FEMarkerManager::ePossibleMarker marker)
{ return GetMarkerSelectInfo(marker)->CategoryIconHash; }


unsigned int FEMarkerSelection::GetNameHashForType(FEMarkerManager::ePossibleMarker marker)
{ return GetMarkerSelectInfo(marker)->NameHash; }


unsigned int FEMarkerSelection::GetCategoryNameHashForType(FEMarkerManager::ePossibleMarker marker)
{ return GetMarkerSelectInfo(marker)->CategoryNameHash; }


unsigned int FEMarkerSelection::GetBlurbHashForType(FEMarkerManager::ePossibleMarker marker)
{ return GetMarkerSelectInfo(marker)->BlurbHash; }


unsigned int FEMarkerSelection::GetCategoryBlurbHashForType(FEMarkerManager::ePossibleMarker marker)
{ return GetMarkerSelectInfo(marker)->CategoryBlurbHash; }


int FEMarkerSelection::GetNumSelected()
{
    int num=NumVisibleMarkers,count=0;
    for(int i=0;i<num;++i) if(TheMarkers[i].Marker!=FEMarkerManager::MARKER_NONE) count+=TheMarkers[i].Selected?1:0;
    return count;
}


#pragma inline_depth(0)
void FEMarkerSelection::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1 ,unsigned int param2 )
{
    switch(msg) {
    case 0x35F8620Bu:FEngSetCurrentButton(GetPackageName(),0xCDA0A66Bu);break;
    case 0x55D1E635u:
        if(cFEng::Get()->FindPackage(GetPackageName())->IsInputEnabled()) {
            int index=GetButtonIndex(pobj->NameHash);
            FEngSetScript(pobj,TheMarkers[index].Selected?0xC5DECC84u:0x7AB5521Au,true);
        }
        break;
    case 0xABC08912u:
        if(cFEng::Get()->FindPackage(GetPackageName())->IsInputEnabled()) {
            int index=GetButtonIndex(pobj->NameHash);
            FEngSetScript(pobj,TheMarkers[index].Selected?0x6B718FA1u:0x249DB7B7u,true);Redraw();
        }
        break;
    case 0x0C407210u:
        if(GetNumSelected()>=2) cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);
        else {
            int index=GetSelectedButtonIndex();
            if(!TheMarkers[index].Selected) {
                FEngSetScript(pobj,0x0015970Au,true);TheMarkers[index].Selected=true;
                switch(TheMarkers[index].Marker) {
                case FEMarkerManager::MARKER_PINK_SLIP:FEDatabase->GetPlayerCarStable(0)->AwardRivalCar(static_cast<unsigned int>(TheMarkers[index].Param));break;
                case FEMarkerManager::MARKER_CASH:FEDatabase->GetCareerSettings()->AwardCash(TheMarkers[index].Param);break;
                default:TheFEMarkerManager.AddMarkerToInventory(TheMarkers[index].Marker,TheMarkers[index].Param);break;
                }
                if(GetNumSelected()>=2) {
                    FEngSetLanguageHash(GetPackageName(),0xBDB541B3u,0x8098A54Cu);
                    FEngSetLanguageHash(GetPackageName(),0x7603F3D5u,0x8098A54Cu);
                }
            }
        }
        break;
    case 0xBB3E313Du:case 0xF0966D46u:Redraw();break;
    case 0xE1FDE1D1u:TheFEMarkerManager.ClearMarkersForLaterSelection();uiRepSheetRivalFlow::Get()->Next();break;
    default:break;
    }
}
#pragma inline_depth()


void FEMarkerSelection::Redraw()
{
    for(int i=0;i<NumVisibleMarkers;++i) {
        unsigned int icon=TheMarkers[i].Selected?GetIconHashForType(TheMarkers[i].Marker):GetCategoryIconHashForType(TheMarkers[i].Marker);
        const char* package=GetPackageName();unsigned int button=FEngHashString("BUTTON_%d",i+1);
        FEngSetTextureHash(FEngFindImage(package,button),icon);
    }
    int index=GetSelectedButtonIndex();
    FEMarkerManager::ePossibleMarker marker=TheMarkers[index].Marker;int param=TheMarkers[index].Param;
    if(TheMarkers[index].Selected&&marker!=FEMarkerManager::MARKER_NONE) {
        unsigned int name=GetNameHashForType(marker);FEngSetLanguageHash(GetPackageName(),0x4960F369u,name);
        unsigned int blurb=GetBlurbHashForType(marker);
        if(marker==FEMarkerManager::MARKER_CASH) {
            const char* package=GetPackageName();char* format=GetLocalizedString(blurb);FEPrintf(package,0xEB0A8ABDu,format,param);
        } else FEngSetLanguageHash(GetPackageName(),0xEB0A8ABDu,blurb);
    } else {
        unsigned int name=GetCategoryNameHashForType(marker);FEngSetLanguageHash(GetPackageName(),0x4960F369u,name);
        unsigned int blurb=GetCategoryBlurbHashForType(marker);FEngSetLanguageHash(GetPackageName(),0xEB0A8ABDu,blurb);
    }
    int count=GetNumSelected();const char* package=GetPackageName();char* format=GetLocalizedString(0x5BB3A130u);
    FEPrintf(package,0x38DEAC6Bu,format,2-count);
    unsigned int bin=static_cast<unsigned int>(FEDatabase->GetCareerSettings()->CurrentBin)+1;
    char text[256];GetLocalizedString(text,256,0xAE5BC899u);
    count=GetNumSelected();package=GetPackageName();unsigned int hash=FEngHashString("BLACKLIST_RIVAL_%02d_AKA",bin);
    char* rival=GetLocalizedString(hash);FEPrintf(package,0xD6C0E097u,text,2-count,rival);
}

#include "../../../../../bware/inc/bware.hpp"
#include "../../../../generated/attribsys/classes/frontend.h"

void FEMarkerSelection::PcNotifyNewUnlock(eUnlockableEntity entity,unsigned int message)
{
    if (entity==static_cast<eUnlockableEntity>(0))
    {
        FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
        bool hasUnlock=false;
        for (int i=0;i<200;++i)
        {
            FECarRecord* car=stable->GetCarByIndex(i);
            if (car && car->Handle!=0xFFFFFFFFu)
            {
                Attrib::Gen::frontend attrib(car->FEKey,0,0);
                hasUnlock |= attrib.UnlockedAt()==FEDatabase->GetCareerSettings()->CurrentBin;
            }
        }
        if (hasUnlock) cFEng::Get()->QueuePackageMessage(message,GetPackageName(),0);
    }
    else if (DoesCategoryHaveNewUnlock(entity))
        cFEng::Get()->QueuePackageMessage(message,GetPackageName(),0);
}

FEMarkerSelection::FEMarkerSelection(ScreenConstructorData* sd)
    : MenuScreen(sd),NumVisibleMarkers(0),RivalStreamer(sd->PackageFilename,false)
{
    unsigned int types[4]={0xBDAA5794u,0xE69D4F7Cu,0x73272ED2u,0xC61C8D3Au};
    for (int i=0;i<4;++i)
    {
        unsigned int type=types[i];
        for (int j=0;j<6;++j)
        {
            Selection temp;
            temp.Selected=false;temp.Marker=FEMarkerManager::MARKER_NONE;temp.Param=0;
            TheFEMarkerManager.GetMarkerForLaterSelection(j,temp.Marker,temp.Param);
            if (temp.Marker!=FEMarkerManager::MARKER_NONE && type==GetCategoryIconHashForType(temp.Marker))
                TheMarkers[NumVisibleMarkers++]=temp;
        }
    }
    for (int i=0;i<3;++i)
    {
        int j=static_cast<int>(bRandom(3));
        Selection bonk=TheMarkers[i];TheMarkers[i]=TheMarkers[j];TheMarkers[j]=bonk;
    }
    pRivalImg=FEngFindImage(GetPackageName(),0xC1F62308u);
    pTagImg=FEngFindImage(GetPackageName(),0xF5A2A087u);
    pBGImg=FEngFindImage(GetPackageName(),0x2CBE1DD0u);
    RivalStreamer.Init(static_cast<unsigned int>(FEDatabase->GetCareerSettings()->CurrentBin)+1u,pRivalImg,pTagImg,pBGImg);
    Redraw();
    FEngSetLanguageHash(GetPackageName(),0xBDB541B3u,0x9A375734u);
    FEngSetLanguageHash(GetPackageName(),0x7603F3D5u,0x9A375734u);
    if (DoesCategoryHaveNewUnlock(static_cast<eUnlockableEntity>(1)))
        cFEng::Get()->QueuePackageMessage(0x9F04347Du,GetPackageName(),0);
    if (DoesCategoryHaveNewUnlock(static_cast<eUnlockableEntity>(2)))
        cFEng::Get()->QueuePackageMessage(0x5B032D25u,GetPackageName(),0);
    if (DoesCategoryHaveNewUnlock(static_cast<eUnlockableEntity>(3)))
        cFEng::Get()->QueuePackageMessage(0x96B11F47u,GetPackageName(),0);
    PcNotifyNewUnlock(static_cast<eUnlockableEntity>(0),0x7F8AAF09u);
}
