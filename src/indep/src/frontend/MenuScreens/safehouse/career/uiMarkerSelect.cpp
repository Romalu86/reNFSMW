#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "uiMarkerSelect.hpp"
#include "uiRepSheetRivalFlow.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../../feng/FEPackage.h"
char* GetLocalizedString(unsigned int string_label);
void GetLocalizedString(char* buffer,unsigned int bufsize,unsigned int string_label);
struct MarkerSelectInfo
{
    FEMarkerManager::ePossibleMarker Marker;
    unsigned int IconHash,CategoryIconHash,NameHash,CategoryNameHash,BlurbHash,CategoryBlurbHash;
};

MarkerSelectInfo MarkerSelectInfos[21]={
    {static_cast<FEMarkerManager::ePossibleMarker>(1),FE_MARKER_BRAKES,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_BRAKE_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_BRAKES_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(2),FE_MARKER_ENGINE,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_ENGINE_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_ENGINE_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(3),FE_MARKER_NITROUS,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_NITROUS_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_NITROUS_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(4),FE_MARKER_SUPERCHARGER,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_SUPERCHARGER_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_SUPERCHARGER_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(5),FE_TEXTURE_MARKER_ICON_CHASSIS,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_SUSPENSION_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_SUSPENSION_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(6),FE_TEXTURE_MARKER_ICON_TIRES,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_TIRE_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_TIRES_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(7),FE_MARKER_TRANSMISSION,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_UNIQUE_TRANSMISSION_UPGRADES,FE_TEXT_UNIQUE_PERFORMANCE_UPGRADES,FE_TEXT_UNIQUE_TRANSMISSION_PASS,FE_TEXT_PERFORMANCE_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(8),FE_MARKER_BODY_KIT,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXT_UNIQUE_BODY_KIT_UPGRADES,FE_TEXT_UNIQUE_PART_UPGRADES,FE_TEXT_UNIQUE_BODY_KIT_PASS,FE_TEXT_BODY_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(9),FE_TEXTURE_MARKER_ICON_PARTS_HOODS,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXT_UNIQUE_HOOD_UPGRADES,FE_TEXT_UNIQUE_PART_UPGRADES,FE_TEXT_UNIQUE_HOOD_PASS,FE_TEXT_BODY_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(10),FE_MARKER_SPOILER,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXT_UNIQUE_SPOILER_UPGRADES,FE_TEXT_UNIQUE_PART_UPGRADES,FE_TEXT_UNIQUE_SPOILER_PASS,FE_TEXT_BODY_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(11),FE_TEXTURE_MARKER_ICON_PARTS_RIMS,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXT_UNIQUE_RIM_UPGRADES,FE_TEXT_UNIQUE_PART_UPGRADES,FE_TEXT_UNIQUE_RIMS_PASS,FE_TEXT_BODY_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(12),FE_MARKER_ROOF_SCOOP,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXT_UNIQUE_ROOF_SCOOP_UPGRADES,FE_TEXT_UNIQUE_PART_UPGRADES,FE_TEXT_UNIQUE_ROOF_SCOOP_PASS,FE_TEXT_BODY_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(14),FE_MARKER_VINYL,FE_TEXTURE_MARKER_ICON_VISUAL,FE_TEXT_UNIQUE_VINYL_UPGRADES,FE_TEXT_UNIQUE_VISUAL_UPGRADES,FE_TEXT_UNIQUE_VINYL_PASS,FE_TEXT_VISUAL_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(15),FE_MARKER_DECAL,FE_TEXTURE_MARKER_ICON_VISUAL,FE_MARKER_NO_UPGRADE_LABEL,FE_TEXT_UNIQUE_VISUAL_UPGRADES,FE_MARKER_NO_PASS_LABEL,FE_TEXT_VISUAL_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(16),FE_MARKER_PAINT,FE_TEXTURE_MARKER_ICON_VISUAL,FE_MARKER_NO_UPGRADE_LABEL,FE_TEXT_UNIQUE_VISUAL_UPGRADES,FE_MARKER_NO_PASS_LABEL,FE_TEXT_VISUAL_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(13),FE_TEXTURE_MARKER_ICON_VISUAL_HUD,FE_TEXTURE_MARKER_ICON_VISUAL,FE_TEXT_UNIQUE_CUSTOM_GAUGE_UPGRADES,FE_TEXT_UNIQUE_VISUAL_UPGRADES,FE_TEXT_UNIQUE_CUSTOM_GAUGES_PASS,FE_TEXT_VISUAL_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(17),FE_TEXTURE_MARKER_ICON_MISC_JAIL,FE_TEXTURE_MARKER_ICON_MISC,FE_TEXT_GET_OUT_JAIL_FREE,FE_TEXT_BONUS_MARKERS,FE_TEXT_GET_OUT_OF_JAIL_REWARD,FE_TEXT_BONUS_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(18),FE_MARKER_PINK_SLIP,FE_TEXTURE_MARKER_ICON_MISC,FE_TEXT_PINK_SLIP_BLACKLIST_RIVAL,FE_TEXT_BONUS_MARKERS,FE_TEXT_RIVAL_CAR_REWARD,FE_TEXT_BONUS_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(19),FE_TEXTURE_MARKER_ICON_MISC_CASH,FE_TEXTURE_MARKER_ICON_MISC,FE_TEXT_EXTRA_CASH_REWARD,FE_TEXT_BONUS_MARKERS,FE_TEXT_CASH_REWARD,FE_TEXT_BONUS_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(20),FE_MARKER_IMPOUND_STRIKE,FE_TEXTURE_MARKER_ICON_MISC,FE_TEXT_EXTRA_IMPOUND_STRIKE,FE_TEXT_BONUS_MARKERS,FE_TEXT_EXTRA_IMPOUND_STRIKE_REWARD,FE_TEXT_BONUS_MARKER_HELP},
    {static_cast<FEMarkerManager::ePossibleMarker>(21),FE_MARKER_IMPOUND_RELEASE,FE_TEXTURE_MARKER_ICON_MISC,FE_TEXT_RELEASE_CAR_IMPOUND,FE_TEXT_BONUS_MARKERS,FE_TEXT_GET_ANY_CAR_OUT_IMPOUND,FE_TEXT_BONUS_MARKER_HELP},
};

int FEMarkerSelection::GetButtonIndex(unsigned int hash)
{
    switch(hash) {
    case FE_KEY_MARKER_BUTTON1:return 0;
    case FE_KEY_MARKER_BUTTON2:return 1;case FE_KEY_MARKER_BUTTON3:return 2;case FE_KEY_MARKER_BUTTON4:return 3;
    case FE_KEY_MARKER_BUTTON5:return 4;case FE_KEY_MARKER_BUTTON6:return 5;default:return 0;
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
    case FE_KEY_INIT_COMPLETE:FEngSetCurrentButton(GetPackageName(),FE_KEY_MARKER_BUTTON1);break;
    case FE_MSG_BUTTON_UNHIGHLIGHT_UINT:
        if(cFEng::Get()->FindPackage(GetPackageName())->IsInputEnabled()) {
            int index=GetButtonIndex(pobj->NameHash);
            FEngSetScript(pobj,TheMarkers[index].Selected?FE_KEY_MARKER_SELECTED_IDLE:FE_KEY_UNHIGHLIGHT,true);
        }
        break;
    case FE_KEY_BUTTON_HIGHLIGHT:
        if(cFEng::Get()->FindPackage(GetPackageName())->IsInputEnabled()) {
            int index=GetButtonIndex(pobj->NameHash);
            FEngSetScript(pobj,TheMarkers[index].Selected?FE_KEY_MARKER_SELECTED_FOCUS:FE_KEY_HIGHLIGHT,true);Redraw();
        }
        break;
    case FE_KEY_BUTTON_PRESSED:
        if(GetNumSelected()>=2) cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        else {
            int index=GetSelectedButtonIndex();
            if(!TheMarkers[index].Selected) {
                FEngSetScript(pobj,FE_KEY_FLIP,true);TheMarkers[index].Selected=true;
                switch(TheMarkers[index].Marker) {
                case FEMarkerManager::MARKER_PINK_SLIP:FEDatabase->GetPlayerCarStable(0)->AwardRivalCar(static_cast<unsigned int>(TheMarkers[index].Param));break;
                case FEMarkerManager::MARKER_CASH:FEDatabase->GetCareerSettings()->AwardCash(TheMarkers[index].Param);break;
                default:TheFEMarkerManager.AddMarkerToInventory(TheMarkers[index].Marker,TheMarkers[index].Param);break;
                }
                if(GetNumSelected()>=2) {
                    FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_CONTINUE,FE_KEY_COMMON_CONTINUE);
                    FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_CONTINUE_SHADOW,FE_KEY_COMMON_CONTINUE);
                }
            }
        }
        break;
    case FE_MSG_MARKER_REFRESH:case FE_MSG_MARKER_SELECTION_CHANGED:Redraw();break;
    case FE_KEY_EXIT_COMPLETE:TheFEMarkerManager.ClearMarkersForLaterSelection();uiRepSheetRivalFlow::Get()->Next();break;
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
        unsigned int name=GetNameHashForType(marker);FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_TYPE,name);
        unsigned int blurb=GetBlurbHashForType(marker);
        if(marker==FEMarkerManager::MARKER_CASH) {
            const char* package=GetPackageName();char* format=GetLocalizedString(blurb);FEPrintf(package,FE_KEY_MARKER_DESCRIPTION,format,param);
        } else FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_DESCRIPTION,blurb);
    } else {
        unsigned int name=GetCategoryNameHashForType(marker);FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_TYPE,name);
        unsigned int blurb=GetCategoryBlurbHashForType(marker);FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_DESCRIPTION,blurb);
    }
    int count=GetNumSelected();const char* package=GetPackageName();char* format=GetLocalizedString(FE_TEXT_SELECTIONS_REMAINING);
    FEPrintf(package,FE_KEY_MARKER_COUNT,format,2-count);
    unsigned int bin=static_cast<unsigned int>(FEDatabase->GetCareerSettings()->CurrentBin)+1;
    char text[256];GetLocalizedString(text,256,FE_TEXT_CHOOSE_REWARD_MARKERS);
    count=GetNumSelected();package=GetPackageName();unsigned int hash=FEngHashString("BLACKLIST_RIVAL_%02d_AKA",bin);
    char* rival=GetLocalizedString(hash);FEPrintf(package,FE_KEY_MARKER_RIVAL_DESCRIPTION_UINT,text,2-count,rival);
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
            if (car && car->Handle!=FE_CAR_INVALID_HANDLE)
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
    unsigned int types[4]={FE_TEXTURE_MARKER_ICON_MISC,FE_TEXTURE_MARKER_ICON_VISUAL,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXTURE_MARKER_ICON_PERFORMANCE};
    for (int i=0;i<4;++i)
    {
        unsigned int type=types[i];
        for (int j=0;j<6;++j)
        {
            Selection initialSelection;
            initialSelection.Selected=false;initialSelection.Marker=FEMarkerManager::MARKER_NONE;initialSelection.Param=0;
            TheFEMarkerManager.GetMarkerForLaterSelection(j,initialSelection.Marker,initialSelection.Param);
            if (initialSelection.Marker!=FEMarkerManager::MARKER_NONE && type==GetCategoryIconHashForType(initialSelection.Marker))
                TheMarkers[NumVisibleMarkers++]=initialSelection;
        }
    }
    for (int i=0;i<3;++i)
    {
        int j=static_cast<int>(bRandom(3));
        Selection bonk=TheMarkers[i];TheMarkers[i]=TheMarkers[j];TheMarkers[j]=bonk;
    }
    pRivalImg=FEngFindImage(GetPackageName(),FE_KEY_RIVAL_IMAGE);
    pTagImg=FEngFindImage(GetPackageName(),FE_KEY_RIVAL_TAG);
    pBGImg=FEngFindImage(GetPackageName(),FE_KEY_RIVAL_BACKGROUND);
    RivalStreamer.Init(static_cast<unsigned int>(FEDatabase->GetCareerSettings()->CurrentBin)+1u,pRivalImg,pTagImg,pBGImg);
    Redraw();
    FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_CONTINUE,FE_KEY_CHOOSE_MARKERS);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_MARKER_CONTINUE_SHADOW,FE_KEY_CHOOSE_MARKERS);
    if (DoesCategoryHaveNewUnlock(static_cast<eUnlockableEntity>(1)))
        cFEng::Get()->QueuePackageMessage(FE_MSG_MARKER_ACTION,GetPackageName(),0);
    if (DoesCategoryHaveNewUnlock(static_cast<eUnlockableEntity>(2)))
        cFEng::Get()->QueuePackageMessage(FE_MSG_MARKER_CONFIRMED,GetPackageName(),0);
    if (DoesCategoryHaveNewUnlock(static_cast<eUnlockableEntity>(3)))
        cFEng::Get()->QueuePackageMessage(FE_MSG_MARKER_DISMISSED,GetPackageName(),0);
    PcNotifyNewUnlock(static_cast<eUnlockableEntity>(0),FE_KEY_CAR_UNLOCKED);
}
