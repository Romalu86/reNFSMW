#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/MemoryFlags.hpp"
#include "../../Identifiers/MenuFlags.hpp"
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include <C99Format.h>
#include "../../eaxsound/EAXSound.hpp"
#include "FEPkg_Hud.hpp"
float FEngHud::ChooseMaxRpmTextureNumber(float maxRpm)
{
    if (maxRpm<7000.0f) return 7000.0f;
    if (maxRpm<8000.0f) return 8000.0f;
    if (maxRpm<9000.0f) return 9000.0f;
    return 10000.0f;
}
#include <cstdint>
#include "FeMinimap.hpp"
#include "FeMinimapStreamer.hpp"
#include "../database/FEDatabase.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../world/CarInfo.hpp"
#include "../../world/TrackStreamer.hpp"
#include "../../ecstasy/Texture.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../bware/inc/bware.hpp"
namespace GRace {
enum Type {
    kRaceType_None=-1,kRaceType_P2P=0,kRaceType_Circuit=1,kRaceType_Drag=2,
    kRaceType_Knockout=3,kRaceType_Tollbooth=4,kRaceType_SpeedTrap=5,kRaceType_Checkpoint=6,
    kRaceType_CashGrab=7,kRaceType_Challenge=8,kRaceType_JumpToSpeedTrap=9,
    kRaceType_JumpToMilestone=10,kRaceType_NumTypes=11
};
}
void eWaitUntilRenderingDone();int bFileSize(const char* filename);int bFileExists(const char* filename);
void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);
HudResourceManager TheHudResourceManager;
#pragma bss_seg(".bss$115")
int HudResourceManager::mPhase;
#pragma bss_seg()
int HudResourceManager::mCustIndex=-1;
#pragma bss_seg(".bss$117")
int HudResourceManager::mTachLinesHash;
#pragma bss_seg()
ResourceFile* HudResourceManager::pMiniMapTexture=0;
#pragma bss_seg(push, ".bss$W96")
const char* HudResourceManager::mPackageName;
#pragma bss_seg(pop)
ePlayerHudType HudResourceManager::LoadingResourcesForHudType=PHT_NONE;
char HudResourceManager::mCustHudTexPackName[32];
#pragma bss_seg(".bss$054")
unsigned int HudResourceManager::mCustomizeHUDTexTextureResources[5];
#pragma bss_seg()
#pragma data_seg(push, ".data$537")
const char* hudDragTexturePackFilename_="GLOBAL\\HUDTEXDRAG.BIN";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$538")
const char* hudRaceTexturePackFilename_="GLOBAL\\HUDTEXRACE.BIN";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$539")
const char* hudSplitTexturePackFilename_="GLOBAL\\HUDTEXSPLIT.BIN";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$540")
const char* hudDragSplitTexturePackFilename_="GLOBAL\\HUDTEXDRAGSPLIT.BIN";
#pragma data_seg(pop)
HudResourceManager::HudResourceManager()
{
    mHudResourcesState=HRM_NOT_LOADED;pHudTextures=0;
}

const char* HudResourceManager::GetHudTexPackFilename(ePlayerHudType ht)
{
    if(ht==PHT_DRAG) return hudDragTexturePackFilename_;
    if(ht==PHT_SPLIT1 || ht==PHT_SPLIT2) return hudSplitTexturePackFilename_;
    if(ht==PHT_DRAG_SPLIT1 || ht==PHT_DRAG_SPLIT2) return hudDragSplitTexturePackFilename_;
    return hudRaceTexturePackFilename_;
}

const char* HudResourceManager::GetHudFengName(ePlayerHudType ht)
{
    switch(ht)
    {
    case PHT_DRAG:return "HUD_Drag.fng";
    case PHT_SPLIT1:return "HUD_Player1.fng";
    case PHT_SPLIT2:return "HUD_Player2.fng";
    case PHT_DRAG_SPLIT1:return "HUD_Drag_Player1.fng";
    case PHT_DRAG_SPLIT2:return "HUD_Drag_Player2.fng";
    default:return "HUD_SingleRace.fng";
    }
}

#pragma optimize("s", on)
bool HudResourceManager::AreResourcesLoaded(ePlayerHudType ht)
{
    if(mHudResourcesState!=HRM_LOADED) return false;
    if(ht==PHT_SPLIT2) return LoadingResourcesForHudType==PHT_SPLIT1;
    if(ht==PHT_DRAG_SPLIT2) return LoadingResourcesForHudType==PHT_DRAG_SPLIT1;
    return LoadingResourcesForHudType==ht;
}
#pragma optimize("", on)

CarPart* HudResourceManager::GetCarPart(ePlayerHudType ht ,CAR_SLOT_ID carSlotId)
{
    GRaceStatus& raceStatus=GRaceStatus::Get();
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    FEPlayerCarDB* stable=&profile->PlayersCarStable;
    FECarRecord* car;
    if(raceStatus.GetRaceContext()==static_cast<GRace::Context>(2)) car=stable->GetCarRecordByHandle(profile->GetCareer()->CurrentCar);
    else
    {
        GRaceParameters* raceParams=raceStatus.GetRaceParameters();
        if(!raceParams || raceParams->GetIsPursuitRace()) return 0;
        car=stable->GetCarRecordByHandle(FEDatabase->GetQuickRaceSettings(GRace::kRaceType_NumTypes)->GetSelectedCar(0));
    }
    if(!car) return 0;
    FECustomizationRecord* record=stable->GetCustomizationRecordByHandle(car->Customization);
    if(!record) return 0;
    return record->GetInstalledPart(car->GetType(),carSlotId);
}

#pragma optimize("y", off)
int HudResourceManager::GetCustomHudColour(ePlayerHudType ht,CAR_SLOT_ID carSlotId)
{
    if(ht!=PHT_STANDARD) return 0;
    CarPart* part=GetCarPart(PHT_STANDARD,carSlotId);
    if(!part) return 0;
    unsigned char r=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("RED"),0));
    unsigned char g=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("GREEN"),0));
    unsigned char b=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("BLUE"),0));
    return static_cast<int>(FE_COLOR_OPAQUE_ALPHA|(static_cast<unsigned int>(r)<<16)|(static_cast<unsigned int>(g)<<8)|b);
}
#pragma optimize("", on)

bool HudResourceManager::GetCustomHudTexPackFilename(ePlayerHudType ht,char* hudTexturePackName)
{
    mCustIndex=0;
    if(ht==PHT_STANDARD)
    {
        CarPart* part=GetCarPart(PHT_STANDARD,static_cast<CAR_SLOT_ID>(132));
        if(part) mCustIndex=part->GetAppliedAttributeIParam(FEngHashString("HUDINDEX"),0);
        bSPrintf(hudTexturePackName,"GLOBAL\\HUDS_Custom_%2.2d.bin",mCustIndex);
        return true;
    }
    bSPrintf(hudTexturePackName,"");return false;
}

bool HudResourceManager::ChooseMinimapTextureName(ePlayerHudType hudType,char* texture_name,unsigned int texture_name_size,char* minimap_texture_name,unsigned int minimap_texture_name_size)
{
    if(hudType==PHT_DRAG) return false;
    if(GRaceStatus::Exists())
    {
        GRaceStatus& raceStatus=GRaceStatus::Get();
        if(raceStatus.GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
        {
            unsigned char bin=FEDatabase->GetCareerSettings()->CurrentBin;
            if(bin>12) bSNPrintf(texture_name,texture_name_size,"MINI_MAP_UNLOCK_1");
            else if(bin>8) bSNPrintf(texture_name,texture_name_size,"MINI_MAP_UNLOCK_2");
            else bSNPrintf(texture_name,texture_name_size,"MINI_MAP");
        }
        else
        {
            GRaceParameters* raceParams=raceStatus.GetRaceParameters();
            if(raceParams)
            {
                if(raceParams->GetIsPursuitRace())
                {
                    if(raceParams->GetRegion()==static_cast<GRace::Region>(0)) bSNPrintf(texture_name,texture_name_size,"MINI_MAP_UNLOCK_1");
                    else if(raceParams->GetRegion()==static_cast<GRace::Region>(1)) bSNPrintf(texture_name,texture_name_size,"MINI_MAP_UNLOCK_2");
                    else bSNPrintf(texture_name,texture_name_size,"MINI_MAP");
                }
                else bSNPrintf(texture_name,texture_name_size,"MINI_MAP_%s",raceParams->GetEventID());
            }
        }
        for(int i=0;i<static_cast<int>(texture_name_size);++i) if(texture_name[i]=='.') texture_name[i]='_';
        bToUpper(texture_name);
        bSNPrintf(minimap_texture_name,minimap_texture_name_size,"TRACKS\\L2RA\\%s.BIN",texture_name);
    }
    return bFileExists(minimap_texture_name)!=0;
}

void HudResourceManager::LoadRequiredResources(ePlayerHudType ht,const char* pkg_name)
{
    mPhase=0;
    const char* hud_tex_file=GetHudTexPackFilename(ht);
    eWaitUntilRenderingDone();
    int allocation_params=B_MEMORY_ALIGN_128;
    if(ht==PHT_DRAG)
    {
        allocation_params=B_MEMORY_POOL7_ALIGN_128_FROM_TOP;
        TheTrackStreamer.MakeSpaceInPool(bFileSize(hud_tex_file),true);
    }
    pHudTextures=CreateResourceFile(hud_tex_file,RESOURCE_FILE_INGAME,0,0,0);
    pHudTextures->SetAllocationParams(allocation_params,hud_tex_file);
    pHudTextures->BeginLoading(static_cast<void(*)(int)>(&HudResourceManager::LoadingCompleteCallbackBridge),static_cast<int>(reinterpret_cast<std::uintptr_t>(this)));
    mHudResourcesState=HRM_LOADING_IN_PROGRESS;
    LoadingResourcesForHudType=ht;mPackageName=pkg_name;
}

#pragma inline_depth(0)
void HudResourceManager::LoadingCompleteCallback()
{
    ++mPhase;
    if(mPhase==1)
    {
        char minimap_texture_name[64];char texture_name[32];
        bSPrintf(minimap_texture_name,"");bSPrintf(texture_name,"");
        if(ChooseMinimapTextureName(LoadingResourcesForHudType,texture_name,32,minimap_texture_name,64))
        {
            gChoppedMiniMapManager->SetMapHeader(texture_name);
            pMiniMapTexture=LoadResourceFile(minimap_texture_name,RESOURCE_FILE_TRACK,0,0,0,0,0);
            unsigned int textures_to_load[16];textures_to_load[0]=bStringHash(texture_name);
            eLoadStreamingTexture(textures_to_load,1,static_cast<void(*)(unsigned int)>(&HudResourceManager::LoadingCompleteCallbackBridge),static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
        }
        else LoadingCompleteCallback();
    }
    else if(mPhase==2)
    {
        if(GetCustomHudTexPackFilename(LoadingResourcesForHudType,mCustHudTexPackName))
        {
            float redlineRotation;
            ChooseLoadableTextures(LoadingResourcesForHudType,mTachLinesHash,redlineRotation);
            FEngSetMultiImageRot(static_cast<FEMultiImage*>(FEngFindObject(mPackageName,FE_KEY_RPM_REDLINE)),redlineRotation);
            eLoadStreamingTexturePack(mCustHudTexPackName,LoadedCustomHudTexturePackCallbackBridge,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
        }
        else
        {
            float redlineRotation;
            ChooseLoadableTextures(LoadingResourcesForHudType,mTachLinesHash,redlineRotation);
            FEngSetMultiImageRot(static_cast<FEMultiImage*>(FEngFindObject(mPackageName,FE_KEY_RPM_REDLINE)),redlineRotation);
            FEngSetTextureHash(FEngFindImage(mPackageName,FE_KEY_TAC_LINES7500),static_cast<unsigned int>(mTachLinesHash));
            unsigned int hash=static_cast<unsigned int>(mTachLinesHash);
            eLoadStreamingTexture(&hash,1,static_cast<void(*)(unsigned int)>(&HudResourceManager::LoadingCompleteCallbackBridge),static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
        }
    }
    else if(mPhase==3)
    {
        TheHudResourceManager.mHudResourcesState=HRM_LOADED;
        cFEng::Get()->MakeLoadedPackagesDirty();
        SetSoundControlState(false,static_cast<eSNDCTLSTATE>(12),const_cast<char*>("HUDLoaded"));
    }
}
#pragma inline_depth()

void HudResourceManager::LoadedCustomHudTexturePackCallback()
{
    int hud_num=mCustIndex;
    mCustomizeHUDTexTextureResources[0]=FEngHashString("TACH_FILL_%2.2d",hud_num);
    mCustomizeHUDTexTextureResources[1]=static_cast<unsigned int>(mTachLinesHash);
    mCustomizeHUDTexTextureResources[2]=FEngHashString("TURBO_LINES_%2.2d",hud_num);
    mCustomizeHUDTexTextureResources[3]=FEngHashString("TACH_NEEDLE_%2.2d",hud_num);
    mCustomizeHUDTexTextureResources[4]=FEngHashString("TURBO_NEEDLE_%2.2d",hud_num);
    eLoadStreamingTexture(mCustomizeHUDTexTextureResources,5,LoadedCustomHudTexturesCallbackBridge,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

void HudResourceManager::LoadedCustomHudTexturesCallback()
{
    for(int mPhaseCust=0;mPhaseCust<5;++mPhaseCust)
    {
        unsigned int fengObjHash=0;CAR_SLOT_ID carSlotIdForColour=static_cast<CAR_SLOT_ID>(0);
        switch(mPhaseCust)
        {
        case 0:fengObjHash=FE_KEY_HUD_DIAL_COLOR_INT;carSlotIdForColour=static_cast<CAR_SLOT_ID>(133);break;
        case 1:fengObjHash=FE_KEY_TAC_LINES7500;carSlotIdForColour=static_cast<CAR_SLOT_ID>(135);break;
        case 2:fengObjHash=FE_KEY_TURBO_LINES_NATIVE;carSlotIdForColour=static_cast<CAR_SLOT_ID>(135);break;
        case 3:fengObjHash=FE_KEY_HUD_NEEDLE_COLOR;carSlotIdForColour=static_cast<CAR_SLOT_ID>(134);break;
        case 4:fengObjHash=FE_KEY_HUD_SECONDARY_NEEDLE_COLOR;carSlotIdForColour=static_cast<CAR_SLOT_ID>(134);break;
        }
        int custColour=GetCustomHudColour(LoadingResourcesForHudType,carSlotIdForColour);
        if(custColour) FEngSetColor(FEngFindObject(mPackageName,fengObjHash),static_cast<unsigned int>(custColour));
        FEngSetTextureHash(FEngFindImage(mPackageName,static_cast<int>(fengObjHash)),mCustomizeHUDTexTextureResources[mPhaseCust]);
    }
    int custColour=GetCustomHudColour(LoadingResourcesForHudType,static_cast<CAR_SLOT_ID>(135));
    if(custColour) FEngSetColor(FEngFindObject(mPackageName,FE_KEY_HUD_CUSTOM_COLOR),static_cast<unsigned int>(custColour));
    LoadingCompleteCallback();
}

void HudResourceManager::UnloadRequiredResources(ePlayerHudType ht )
{
    eWaitForStreamingTexturePackLoading(0);mHudResourcesState=HRM_UNLOADING_IN_PROGRESS;
    eWaitUntilRenderingDone();cFEng::Get()->MakeLoadedPackagesDirty();
    eUnloadAllStreamingTextures(hudDragTexturePackFilename_);
    eUnloadAllStreamingTextures(hudRaceTexturePackFilename_);
    eUnloadAllStreamingTextures(hudSplitTexturePackFilename_);
    eUnloadAllStreamingTextures(hudDragSplitTexturePackFilename_);
    if(pHudTextures) { UnloadResourceFile(pHudTextures);pHudTextures=0; }
    if(pMiniMapTexture) { UnloadResourceFile(pMiniMapTexture);pMiniMapTexture=0; }
    if(gChoppedMiniMapManager) gChoppedMiniMapManager->RemoveUncompressedMaps();
    if(bStrCmp(mCustHudTexPackName,"")==0)
    {
        if(mTachLinesHash)
        {
            unsigned int hash=static_cast<unsigned int>(mTachLinesHash);
            eUnloadStreamingTexture(&hash,1);mTachLinesHash=0;
        }
    }
    else
    {
        eUnloadStreamingTexture(mCustomizeHUDTexTextureResources,5);
        for(int i=0;i<5;++i) mCustomizeHUDTexTextureResources[i]=0;
        eUnloadStreamingTexturePack(mCustHudTexPackName);
        bSPrintf(mCustHudTexPackName,"");
    }
    eWaitUntilRenderingDone();pHudTextures=0;mHudResourcesState=HRM_NOT_LOADED;mPackageName=0;
}

void FEngHud::FadeAll(bool fadeIn)
{
    if(fadeIn)
    {
        cFEng::Get()->QueuePackageMessage(FE_KEY_FADE_IN,pPackageName,0);
        cFEng::Get()->QueuePackageMessage(FEHashUpper("DEACTIVATE"),pPackageName,0);
    }
    else
    {
        cFEng::Get()->QueuePackageMessage(FE_KEY_FADE_OUT,pPackageName,0);
        cFEng::Get()->QueuePackageMessage(FEHashUpper("ACTIVATE"),pPackageName,0);
    }
}

void FEngHud::SetInPursuit(bool inPursuit)
{
    if(mInPursuit!=inPursuit) mInPursuit=inPursuit;
}

bool FEngHud::IsInPursuit()
{
    return mInPursuit;
}

void FEngHud::JoyDisable()
{
    pPlayer->GetControllerPort();
    if(mActionQ.IsEnabled()) { mActionQ.Enable(false);mActionQ.Flush(); }
}

void FEngHud::JoyEnable()
{
    int port=pPlayer->GetControllerPort();
    if(!mActionQ.IsEnabled()) { mActionQ.SetPort(port);mActionQ.Enable(true);mActionQ.Flush(); }
}

bool FEngHud::AreResourcesLoaded()
{
    if (!(TheHudResourceManager.AreResourcesLoaded(mPlayerHudType))) return false;
    return true;
}

void FEngHud::SetWideScreenMode()
{
    bool widescreen=FEDatabase->GetVideoSettings()->WideScreen;
    if(mCurrentWidescreenSetting==widescreen) return;
    mCurrentWidescreenSetting=widescreen;
    if(widescreen)
    {
        cFEng::Get()->QueuePackageMessage(FE_KEY_WIDESCREEN_MODE,pPackageName,0);
        if(pMinimap) static_cast<Minimap*>(pMinimap)->AdjustForWidescreen(true);
    }
    else
    {
        cFEng::Get()->QueuePackageMessage(FE_KEY_NORMAL_MODE,pPackageName,0);
        if(pMinimap) static_cast<Minimap*>(pMinimap)->AdjustForWidescreen(false);
    }
}

void FEngHud::RefreshMiniMapItems()
{
    if(pMinimap) static_cast<Minimap*>(pMinimap)->RefreshMapItems();
}

void HideEverySingleHud()
{
    IHud::List& list=IHud::GetList();
    for(IHud** it=list.begin();it!=list.end();++it) (*it)->HideAll();
}

void FEngHud::SetHudFeatures(HudFeaturesType hud_features)
{
    HudFeaturesType changed=CurrentHudFeatures^hud_features;
    if(pSpeedometer && (changed & HUD_FEATURE_SPEEDOMETER)) pSpeedometer->Toggle(hud_features);
    if(pTachometer && (changed & HUD_FEATURE_TACHOMETER)) pTachometer->Toggle(hud_features);
    if(pTachometerDrag && (changed & HUD_FEATURE_TACHOMETER)) pTachometerDrag->Toggle(hud_features);
    if(pShiftUpdater && (changed & HUD_FEATURE_SHIFT_UPDATER)) pShiftUpdater->Toggle(hud_features);
    if(pTurboMeter && (changed & HUD_FEATURE_TURBO_METER)) pTurboMeter->Toggle(hud_features);
    if(pEngineTemp && (changed & HUD_FEATURE_ENGINE_TEMPERATURE)) pEngineTemp->Toggle(hud_features);
    if(pNitrous && (changed & HUD_FEATURE_NITROUS)) pNitrous->Toggle(hud_features);
    if(pSpeedBreakerMeter && (changed & HUD_FEATURE_SPEED_BREAKER)) pSpeedBreakerMeter->Toggle(hud_features);
    if(pHeatMeter && (changed & HUD_FEATURE_HEAT_METER)) pHeatMeter->Toggle(hud_features);
    if(pMinimap && (changed & HUD_FEATURE_MINIMAP)) pMinimap->Toggle(hud_features);
    if(pGetAwayMeter && (changed & HUD_FEATURE_GETAWAY_METER)) pGetAwayMeter->Toggle(hud_features);
    if(pMenuZoneTrigger && (changed & HUD_FEATURE_MENU_ZONE_TRIGGER)) pMenuZoneTrigger->Toggle(hud_features);
    if(pRaceInformation && (changed & HUD_FEATURE_RACE_INFORMATION)) pRaceInformation->Toggle(hud_features);
    if(pLeaderBoard && ((changed & HUD_FEATURE_LEADERBOARD) || (changed & HUD_FEATURE_LEADERBOARD_DETAILS))) pLeaderBoard->Toggle(hud_features);
    if(pPursuitBoard && (changed & HUD_FEATURE_PURSUIT_BOARD)) pPursuitBoard->Toggle(hud_features);
    if(pMilestoneBoard && (changed & HUD_FEATURE_MILESTONE_BOARD)) pMilestoneBoard->Toggle(hud_features);
    if(pBustedMeter && (changed & HUD_FEATURE_BUSTED_METER)) pBustedMeter->Toggle(hud_features);
    if(pTimeExtension && (changed & HUD_FEATURE_TIME_EXTENSION)) pTimeExtension->Toggle(hud_features);
    if(pCostToState && (changed & HUD_FEATURE_COST_AND_REPUTATION)) pCostToState->Toggle(hud_features);
    if(pReputation && (changed & HUD_FEATURE_COST_AND_REPUTATION)) pReputation->Toggle(hud_features);
    if(pWrongWIndi && (changed & HUD_FEATURE_WRONG_WAY)) pWrongWIndi->Toggle(hud_features);
    if(pRaceOverMessage && (changed & HUD_FEATURE_RACE_OVER)) pRaceOverMessage->Toggle(hud_features);
    if(pGenericMessage && (changed & HUD_FEATURE_GENERIC_MESSAGE)) pGenericMessage->Toggle(hud_features);
    if(pRadarDetector && (changed & HUD_FEATURE_RADAR_DETECTOR)) pRadarDetector->Toggle(hud_features);
    if(p321Go && (changed & HUD_FEATURE_COUNTDOWN)) p321Go->Toggle(hud_features);
    if(pInfractions && (changed & HUD_FEATURE_INFRACTIONS)) pInfractions->Toggle(hud_features);
    CurrentHudFeatures=hud_features;
}

#include "../menuscreens/common/FEMenuScreen.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../misc/GameFlow.hpp"
#include "../../world/OnlineManager.hpp"
#include "../MemoryCard/MemoryCard.hpp"
#include "../../Main/Event.h"
#include "../../Generated/Events/EShowResults.hpp"
#include "../../input/ISteeringWheel.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../Sim/Simulation.h"
#include "../../Sim/SimTypes.h"
#include "../../Camera/ICE/ICEManager.hpp"
#include "../../world/TrackInfo.hpp"
#include "../FEManager.hpp"
class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData* sd);~FadeScreen() ;
    void NotificationMessage(unsigned int Message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static bool IsFadeScreenOn();
};
class EFadeScreenOff : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fDurationScript;
    };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};
#pragma bss_seg(push, ".bss$W94")
bool FEngHud::bIsRestartingRace;
#pragma bss_seg(pop)

#pragma inline_depth(1)
void FEngHud::JoyHandle(IPlayer* player)
{
    if(!player || !player->GetSettings())
    {
        mActionQ.SetPort(-1);
        mActionQ.SetConfig(0,"FEngHud");
        return;
    }

    const bool wheelConnected=player->GetSteeringDevice()
        && player->GetSteeringDevice()->IsConnected();
    mActionQ.SetPort(player->GetControllerPort());
    mActionQ.SetConfig(player->GetSettings()->GetControllerAttribs(CA_HUD,wheelConnected),
                      "FEngHud");
    MemoryCard* card=MemoryCard::GetInstance();
    if(!mActionQ.IsEmpty() && !card->IsAutoSaving() && !card->AutoSaveRequested())
    {
        ActionRef action=mActionQ.GetAction();
        if(CurrentHudFeatures)
        {
            switch(action.ID())
            {
            case HUDACTION_PAUSEREQUEST:
                new EPause(player->GetSettingsIndex(),0,0);
                break;
            case HUDACTION_ENGAGE_EVENT:
            {
                if(TheOnlineManager.IsOnlineRace()) break;
                const unsigned int mode=FEDatabase->GetGameMode();
                if(mode&eFE_GAME_MODE_LAN) break;
                if(mode&eFE_GAME_MODE_ONLINE) break;
                IVehicleAI* vehicleAI;
                if(player->GetSimable()->PcQueryInterface(&vehicleAI))
                {
                    IPursuit* pursuit=vehicleAI->GetPursuit();
                    if(pursuit && pursuit->GetPursuitStatus()==PS_COOL_DOWN)
                    {
                        IMenuZoneTrigger* zone;
                        if(PcQueryInterface(&zone) && zone->IsPlayerInsideTrigger()
                            && zone->IsType("safehouse"))
                        {
                            pursuit->EndPursuitEnteringSafehouse();
                            break;
                        }
                    }
                }
                GRaceStatus& raceStatus=GRaceStatus::Get();
                if(raceStatus.GetPlayMode()==GRaceStatus::kPlayMode_Racing
                    && !raceStatus.GetRaceParameters()->GetIsPursuitRace())
                    new EShowResults(FERESULTTYPE_RACE,true);
                else if(mInPursuit)
                    new EShowResults(FERESULTTYPE_PURSUIT,true);
                else
                {
                    IMenuZoneTrigger* zone;
                    if(PcQueryInterface(&zone) && zone->IsPlayerInsideTrigger())
                    {
                        zone->RequestEventInfoDialog(mActionQ.GetPort());
                        zone->RequestZoneInfoDialog(mActionQ.GetPort());
                    }
                }
                break;
            }
            case HUDACTION_PAD_LEFT:
                if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
                    new EWorldMapOn();
                break;
            case HUDACTION_PAD_DOWN:
                if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming
                    && FEDatabase->GetCareerSettings()->CurrentBin<=15)
                    new ERaceSheetOn(0);
                break;
            case HUDACTION_PAD_RIGHT:
                if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
                    new EShowSMS(-1);
                break;
            default:
                break;
            }
        }
    }
    while(!mActionQ.IsEmpty())
        mActionQ.PopAction();
}
#pragma inline_depth()

extern unsigned char pcOnlineErrorPending;

#pragma optimize("s", on)
#pragma inline_depth(0)
HudFeaturesType FEngHud::DetermineHudFeatures(IPlayer* player)
{
    eView* view=&eViews[player->GetRenderPort()];
    CameraMover* mover=view ? view->GetCameraMover() : 0;
    if(!mover || mover->GetType()!=CM_DRIVE_CUBIC || mover->GetLookbackAngle()>0)
        return 0;
    if(GRaceStatus::Exists()
        && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing
        && bIsRestartingRace)
        return 0;
    if(FEManager::IsPaused() || Sim::GetState()!=Sim::STATE_ACTIVE)
        return 0;
    if(cFEng::Get()->IsPackagePushed("Pause_Main.fng")
        || cFEng::Get()->IsPackagePushed("MC_Main.fng")
        || cFEng::Get()->IsPackagePushed("PostRace_Results.fng")
        || pcOnlineErrorPending)
        return 0;
    if(!TheHudResourceManager.AreResourcesLoaded(mPlayerHudType)
        || UTL::Collections::Singleton<INIS>::Get())
        return 0;
    if(mCurrentWidescreenSetting!=FEDatabase->GetVideoSettings()->WideScreen
        || TheICEManager.IsEditorOn() || TheGameFlowManager.IsLoading())
        return 0;

    HudFeaturesType features=0;
    const bool mainWorld=TrackInfo::LoadedTrackInfo->TrackNumber==2000;
    GRaceStatus& raceStatus=GRaceStatus::Get();
    GameplaySettings* gameplay=FEDatabase->GetGameplaySettings();
    const unsigned char minimapMode=raceStatus.GetRaceParameters()
        ? gameplay->RacingMiniMapMode : gameplay->ExploringMiniMapMode;
    if(minimapMode!=2 && mainWorld)
    {
        features=HUD_FEATURE_MINIMAP;
        if(!TheOnlineManager.IsOnlineRace()) features=HUD_FEATURE_MINIMAP_WITH_HEAT;
    }
    const bool dragRace=GRaceStatus::IsDragRace();
    PlayerSettings* settings=FEDatabase->GetPlayerSettings(PlayerNumber);
    if(dragRace ? settings->PositionOn : settings->GaugesOn)
        features|=HUD_FEATURE_SPEEDOMETER;
    if(settings->GaugesOn)
    {
        features|=2;
        if(mHasTurbo) features|=HUD_FEATURE_TURBO_METER;
        if(GRaceStatus::IsDragRace()) features|=HUD_FEATURE_ENGINE_TEMPERATURE;
        features|=HUD_FEATURE_NITROUS;
        if(!TheOnlineManager.IsOnlineRace()) features|=HUD_FEATURE_SPEED_BREAKER;
    }
    bool pursuitRace=false;
    GRaceParameters* parameters=raceStatus.GetRaceParameters();
    if(parameters) pursuitRace=parameters->GetIsPursuitRace();
    if(raceStatus.GetPlayMode()==GRaceStatus::kPlayMode_Racing && !pursuitRace)
    {
        settings=FEDatabase->GetPlayerSettings(PlayerNumber);
        if(settings->LeaderboardOn) features|=8;
        if(settings->PositionOn) features|=HUD_FEATURE_RACE_INFORMATION;
    }
    else
        features|=HUD_FEATURE_PURSUIT_AND_MILESTONE_BOARDS;
    if(FEDatabase->GetPlayerSettings(PlayerNumber)->SplitTimeType!=4)
        features|=HUD_FEATURE_LEADERBOARD_DETAILS;
    if(GRaceStatus::IsTollboothRace()) features|=HUD_FEATURE_TIME_EXTENSION;
    if(player->GetSettings()->ScoreOn)
    {
        if(static_cast<int>(raceStatus.GetRaceContext())==2)
            features|=HUD_FEATURE_COST_AND_REPUTATION;
        else
        {
            parameters=raceStatus.GetRaceParameters();
            if(parameters && parameters->GetIsPursuitRace()) features|=HUD_FEATURE_COST_AND_REPUTATION;
        }
    }
    if(raceStatus.GetPlayMode()==GRaceStatus::kPlayMode_Racing) features|=HUD_FEATURE_WRONG_WAY;
    IRaceOverMessage* raceOver;
    if(PcQueryInterface(&raceOver) && raceOver->ShouldShowRaceOverMessage())
        features|=4;
    features|=HUD_FEATURE_COMMON_DRIVING;
    if(!TheOnlineManager.IsOnlineRace()) features|=HUD_FEATURE_RADAR_DETECTOR;
    return features;
}
#pragma inline_depth()
#pragma optimize("", on)

void FEngHud::Update(IPlayer* player,float dT )
{
    HudFeaturesType features=DetermineHudFeatures(player);
    if(features!=CurrentHudFeatures) SetHudFeatures(features);
    if(mActionQ.IsEnabled())
    {
        GameFlowState state=TheGameFlowManager.GetState();
        if(state!=GAMEFLOW_STATE_LOADING_REGION && state!=GAMEFLOW_STATE_LOADING_TRACK && !bIsRestartingRace && !UTL::Collections::Singleton<INIS>::Get() && FadeScreen::IsFadeScreenOn()) new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
    }
    SetWideScreenMode();
    if(features)
    {
        if(pSpeedometer && pSpeedometer->IsElementVisible()) pSpeedometer->Update(player);
        if(pTachometer && pTachometer->IsElementVisible()) pTachometer->Update(player);
        if(pTachometerDrag && pTachometerDrag->IsElementVisible()) pTachometerDrag->Update(player);
        if(pShiftUpdater && pShiftUpdater->IsElementVisible()) pShiftUpdater->Update(player);
        if(pMinimap && pMinimap->IsElementVisible()) pMinimap->Update(player);
        if(pRaceInformation && pRaceInformation->IsElementVisible()) pRaceInformation->Update(player);
        if(pLeaderBoard && pLeaderBoard->IsElementVisible()) pLeaderBoard->Update(player);
        if(pPursuitBoard && pPursuitBoard->IsElementVisible()) pPursuitBoard->Update(player);
        if(pMilestoneBoard && pMilestoneBoard->IsElementVisible()) pMilestoneBoard->Update(player);
        if(pBustedMeter && pBustedMeter->IsElementVisible()) pBustedMeter->Update(player);
        if(pTimeExtension && pTimeExtension->IsElementVisible()) pTimeExtension->Update(player);
        if(pCostToState && pCostToState->IsElementVisible()) pCostToState->Update(player);
        if(pReputation && pReputation->IsElementVisible()) pReputation->Update(player);
        if(pHeatMeter && pHeatMeter->IsElementVisible()) pHeatMeter->Update(player);
        if(pNitrous && pNitrous->IsElementVisible()) pNitrous->Update(player);
        if(pSpeedBreakerMeter && pSpeedBreakerMeter->IsElementVisible()) pSpeedBreakerMeter->Update(player);
        if(pGetAwayMeter && pGetAwayMeter->IsElementVisible()) pGetAwayMeter->Update(player);
        if(pRaceOverMessage && pRaceOverMessage->IsElementVisible()) pRaceOverMessage->Update(player);
        if(pGenericMessage && pGenericMessage->IsElementVisible()) pGenericMessage->Update(player);
        if(pTurboMeter && pTurboMeter->IsElementVisible()) pTurboMeter->Update(player);
        if(pEngineTemp && pEngineTemp->IsElementVisible()) pEngineTemp->Update(player);
        if(p321Go && p321Go->IsElementVisible()) p321Go->Update(player);
        if(pRadarDetector && pRadarDetector->IsElementVisible()) pRadarDetector->Update(player);
        if(pMenuZoneTrigger && pMenuZoneTrigger->IsElementVisible()) pMenuZoneTrigger->Update(player);
        if(pWrongWIndi && pWrongWIndi->IsElementVisible()) pWrongWIndi->Update(player);
        if(pOnlineSupport) pOnlineSupport->Update(player);
        if(pInfractions && pInfractions->IsElementVisible()) pInfractions->Update(player);
        MemoryCard* card=MemoryCard::GetInstance();
        if(card->AutoSaveRequested()) card->SetHUDLoaded();
    }
    else if(TheOnlineManager.IsOnlineRace() && p321Go) p321Go->Update(player);
    JoyHandle(player);
}

FEngHud::~FEngHud()
{
    delete pSpeedometer;pSpeedometer=0;
    delete pTachometer;pTachometer=0;
    delete pTachometerDrag;pTachometerDrag=0;
    delete pShiftUpdater;pShiftUpdater=0;
    delete pTurboMeter;pTurboMeter=0;
    delete pEngineTemp;pEngineTemp=0;
    delete pNitrous;pNitrous=0;
    delete pSpeedBreakerMeter;pSpeedBreakerMeter=0;
    delete pRaceOverMessage;pRaceOverMessage=0;
    delete pGenericMessage;pGenericMessage=0;
    delete pRaceInformation;pRaceInformation=0;
    delete pLeaderBoard;pLeaderBoard=0;
    delete pPursuitBoard;pPursuitBoard=0;
    delete pMilestoneBoard;pMilestoneBoard=0;
    delete pBustedMeter;pBustedMeter=0;
    delete pTimeExtension;pTimeExtension=0;
    delete pCostToState;pCostToState=0;
    delete pReputation;pReputation=0;
    delete pHeatMeter;pHeatMeter=0;
    delete pWrongWIndi;pWrongWIndi=0;
    delete pOnlineSupport;pOnlineSupport=0;
    delete p321Go;p321Go=0;
    if(pRadarDetector) { delete pRadarDetector;pRadarDetector=0; }
    delete pMinimap;pMinimap=0;
    delete pGetAwayMeter;pGetAwayMeter=0;
    delete pMenuZoneTrigger;pMenuZoneTrigger=0;
    delete pInfractions;pInfractions=0;
    cFEng::Get()->PopNoControlPackage(pPackageName);
    if(mPlayerHudType!=PHT_SPLIT2 && mPlayerHudType!=PHT_DRAG_SPLIT2) TheHudResourceManager.UnloadRequiredResources(mPlayerHudType);
}

#include "FeSpeedometer.hpp"
#include "FeRaceInformation.hpp"
#include "FeLeaderBoard.hpp"
#include "FeNitrousGauge.hpp"
#include "FeRaceOverMessage.hpp"
#include "FeGenericMessage.hpp"
#include "FeTurboMeter.hpp"
#include "FeWrongWIndi.hpp"
#include "FeCountdown.hpp"
#include "FeTimeExtension.hpp"
#include "FeTachometer.hpp"
#include "FeReputation.hpp"
#include "FeHeatMeter.hpp"
#include "FeCostToState.hpp"
#include "FePursuitBoard.hpp"
#include "FeMilestoneBoard.hpp"
#include "FeBustedMeter.hpp"
#include "FeMenuZoneTrigger.hpp"
#include "FeInfractions.hpp"
#include "FeRadarDetector.hpp"
#include "FeEngineTempGauge.hpp"
#include "FeTachometerDrag.hpp"
#include "FeShiftUpdater.hpp"
#include "FeSpeedBreakerMeter.hpp"
#include "FeGetawayMeter.hpp"
#include "../../feng/FEString.h"

FEngHud::FEngHud(ePlayerHudType type,const char* pkg_name,IPlayer* player,int player_number)
    : UTL::COM::Object(20), IHud(this), mPlayerHudType(type), PlayerNumber(player_number),
      mActionQ(true), mInPursuit(false), mHasTurbo(false), pSpeedometer(0),
      pTachometer(0), pTachometerDrag(0), pShiftUpdater(0), pCostToState(0),
      pReputation(0), pHeatMeter(0), pTurboMeter(0), pEngineTemp(0), pNitrous(0),
      pSpeedBreakerMeter(0), pRaceOverMessage(0), pGenericMessage(0),
      pRaceInformation(0), pLeaderBoard(0), pPursuitBoard(0), pMilestoneBoard(0),
      pBustedMeter(0), pTimeExtension(0), pWrongWIndi(0), pOnlineSupport(0),
      p321Go(0), pRadarDetector(0), pMinimap(0), pGetAwayMeter(0),
      pMenuZoneTrigger(0), pInfractions(0), mCurrentWidescreenSetting(false)
{
    pPlayer=player;
    pPackageName=pkg_name;
    if(mPlayerHudType!=PHT_SPLIT2&&mPlayerHudType!=PHT_DRAG_SPLIT2)
        TheHudResourceManager.LoadRequiredResources(mPlayerHudType,pPackageName);
    cFEng::Get()->PushNoControlPackage(pkg_name,static_cast<FE_PACKAGE_PRIORITY>(102));
    FEngSetAllObjectsInPackageVisibility(pkg_name,false);
    pSpeedometer=new (__FILE__, __LINE__) Speedometer(this,pPackageName,player_number);
    pRaceInformation=new (__FILE__, __LINE__) RaceInformation(this,pkg_name,player_number);
    pLeaderBoard=new (__FILE__, __LINE__) LeaderBoard(this,pkg_name,player_number);
    pNitrous=new (__FILE__, __LINE__) NitrousGauge(this,pkg_name,player_number);
    pRaceOverMessage=new (__FILE__, __LINE__) RaceOverMessage(this,pkg_name,player_number);
    pGenericMessage=new (__FILE__, __LINE__) GenericMessage(this,pkg_name,player_number);
    pTurboMeter=new (__FILE__, __LINE__) TurboMeter(this,pkg_name,player_number);
    pWrongWIndi=new (__FILE__, __LINE__) WrongWIndi(this,pkg_name,player_number);
    p321Go=new (__FILE__, __LINE__) Countdown(this,pkg_name,player_number);
    if(mPlayerHudType==PHT_DRAG||mPlayerHudType==PHT_DRAG_SPLIT1||mPlayerHudType==PHT_DRAG_SPLIT2)
    {
        pEngineTemp=new (__FILE__, __LINE__) EngineTempGauge(this,pkg_name,player_number);
        pTachometerDrag=new (__FILE__, __LINE__) DragTachometer(this,pPackageName,player_number);
        pShiftUpdater=new (__FILE__, __LINE__) ShiftUpdater(this,pPackageName,player_number);
    }
    else
    {
        pTimeExtension=new (__FILE__, __LINE__) TimeExtension(this,pkg_name,player_number);
        pTachometer=new (__FILE__, __LINE__) Tachometer(this,pPackageName,player_number);
        if(mPlayerHudType==PHT_STANDARD)
        {
            if(GRaceStatus::Exists()&&GRaceStatus::Get().GetRaceContext()==static_cast<GRace::Context>(2))
                pReputation=new (__FILE__, __LINE__) Reputation(this,pkg_name,player_number);
            pHeatMeter=new (__FILE__, __LINE__) HeatMeter(this,pkg_name,player_number);
            pCostToState=new (__FILE__, __LINE__) CostToState(this,pkg_name,player_number);
            pPursuitBoard=new (__FILE__, __LINE__) PursuitBoard(this,pkg_name,player_number);
            pMilestoneBoard=new (__FILE__, __LINE__) MilestoneBoard(this,pkg_name,player_number);
            pBustedMeter=new (__FILE__, __LINE__) BustedMeter(this,pkg_name,player_number);
            pMenuZoneTrigger=new (__FILE__, __LINE__) MenuZoneTrigger(this,pkg_name,player_number);
            pInfractions=new (__FILE__, __LINE__) Infractions(this,pkg_name,player_number);
            pRadarDetector=new (__FILE__, __LINE__) RadarDetector(this,pkg_name,player_number);
        }
        if(mPlayerHudType==PHT_STANDARD||mPlayerHudType==PHT_SPLIT1)
            pMinimap=new (__FILE__, __LINE__) Minimap(pkg_name,player_number);
    }
    if(mPlayerHudType==PHT_STANDARD||mPlayerHudType==PHT_DRAG)
    {
        pSpeedBreakerMeter=new (__FILE__, __LINE__) SpeedBreakerMeter(this,pkg_name,player_number);
        pGetAwayMeter=new ("Hud_GetAwayMeter", 0) GetAwayMeter(this,pkg_name,player_number);
    }
    if(TheOnlineManager.IsOnlineRace())
        pOnlineSupport=new (__FILE__, __LINE__) OnlineHUDSupport(pkg_name);
    else
    {
        FEngSetInvisible(FEngFindString(pkg_name,static_cast<int>(FE_KEY_HUD_PRIMARY_LABEL)));
        FEngSetInvisible(FEngFindString(pkg_name,static_cast<int>(FE_KEY_HUD_SECONDARY_LABEL)));
    }
    CurrentHudFeatures=0;
    SetHudFeatures(HUD_FEATURE_ALL_LOW_BITS);
    SetHudFeatures(0);
    JoyEnable();
}

#include "../../camera/CameraMover.hpp"
#include "../FEManager.hpp"


bool FEngHud::ShouldRearViewMirrorBeVisible(EVIEW_ID viewId)
{
    eView* view=&eViews[viewId];
    const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
    if (players.size())
    {
        IPlayer* player=players.front();
        if (player && player->GetHud() && !player->GetHud()->IsHudVisible())
            return false;
    }
    CameraMover* camMover=view ? view->GetCameraMover() : 0;
    if (camMover && camMover->GetType()==CM_DRIVE_CUBIC && camMover->GetLookbackAngle()>0)
        return false;
    if (FEManager::ShouldPauseSimulation(true))
        return false;
    if (!FEDatabase || !FEDatabase->GetGameplaySettings()->RearviewOn)
        return false;
    const ePlayerSettingsCameras playerCam=FEDatabase->GetPlayerSettings(static_cast<int>(viewId)-1)->CurCam;
    if (playerCam==PSC_CLOSE || playerCam==PSC_FAR || playerCam==PSC_SUPER_FAR
        || playerCam==PSC_DRIFT || playerCam==PSC_PURSUIT)
        return false;
    return cFEng::Get()->IsPackagePushed("HUD_SingleRace.fng");
}

#include <cstdio>
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../generated/attribsys/classes/engine.h"
extern int SkipFE;
extern const char* SkipFEPlayerCar;

#pragma inline_depth(0)
void HudResourceManager::ChooseLoadableTextures(ePlayerHudType hudType, int& textureHash, float& redlineRotation)
{
    unsigned int vehicleKey;
    if (SkipFE)
        vehicleKey = Attrib::StringToKey(SkipFEPlayerCar);
    else
    {
        UserProfile* profile = FEDatabase->CurrentUserProfiles[0];
        unsigned int handle;
        if (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceContext()) == 2)
            handle = profile->GetCareer()->CurrentCar;
        else
            handle = FEDatabase->GetQuickRaceSettings(GRace::kRaceType_NumTypes)->GetSelectedCar(0);
        vehicleKey = profile->PlayersCarStable.GetCarRecordByHandle(handle)->VehicleKey;
    }
    Attrib::Gen::pvehicle vehicle(vehicleKey, 0, 0);
    Attrib::Gen::engine engine(vehicle.engine(0), 0, 0);
    float maximumRpm = engine.MAX_RPM();
    float redline = engine.RED_LINE();
    bool drag = hudType == PHT_DRAG;
    int textureNumber = static_cast<int>(FEngHud::ChooseMaxRpmTextureNumber(maximumRpm));
    char textureName[32];
    if (drag) C99Format::Print(textureName, sizeof(textureName), "DRAG_RPM_%d_LINES", textureNumber);
    else C99Format::Print(textureName, sizeof(textureName), "%d_LINES_%2.2d", textureNumber, mCustIndex);
    textureHash = static_cast<int>(bStringHash(textureName));
    if (maximumRpm < 7000.0f)
    {
        if (redline >= 6500.0f) redlineRotation = drag ? 39.25f : 164.5f;
        else if (redline >= 6000.0f) redlineRotation = drag ? 32.25f : 149.5f;
        else if (redline >= 5500.0f) redlineRotation = drag ? 26.0f : 131.5f;
        else redlineRotation = drag ? 19.25f : 113.5f;
    }
    else if (maximumRpm < 8000.0f)
    {
        if (redline >= 7500.0f) redlineRotation = drag ? 40.0f : 165.0f;
        else if (redline >= 7000.0f) redlineRotation = drag ? 34.0f : 152.0f;
        else if (redline >= 6500.0f) redlineRotation = drag ? 28.25f : 138.0f;
        else if (redline >= 6000.0f) redlineRotation = drag ? 22.5f : 123.0f;
        else redlineRotation = drag ? 17.25f : 110.0f;
    }
    else if (maximumRpm < 9000.0f)
    {
        if (redline >= 8500.0f) redlineRotation = drag ? 42.0f : 166.0f;
        else if (redline >= 8000.0f) redlineRotation = drag ? 37.0f : 154.0f;
        else if (redline >= 7500.0f) redlineRotation = drag ? 32.25f : 140.5f;
        else if (redline >= 7000.0f) redlineRotation = drag ? 27.0f : 127.0f;
        else redlineRotation = drag ? 22.0f : 115.0f;
    }
    else
    {
        if (redline >= 9500.0f) redlineRotation = drag ? 41.5f : 167.0f;
        else if (redline >= 9000.0f) redlineRotation = drag ? 37.0f : 156.0f;
        else if (redline >= 8500.0f) redlineRotation = drag ? 31.5f : 145.0f;
        else if (redline >= 8000.0f) redlineRotation = drag ? 27.0f : 134.0f;
        else redlineRotation = drag ? 22.75f : 123.0f;
    }
}
#pragma inline_depth()
