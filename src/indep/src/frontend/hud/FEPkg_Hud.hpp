#pragma once
#include "../../Identifiers/FrontEnd.hpp"
#include "FeHudElement.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../Input/ActionQueue.h"
#include "../../misc/ResourceLoader.hpp"
#include "../../world/CarInfo.hpp"
#include "../../ecstasy/Ecstasy.hpp"
class CarPart;

class OnlineHUDSupport : public HudElement {
    const char* pPackageName;
    IGenericMessage* mIGenericMessage;
public:
    explicit OnlineHUDSupport(const char* pkg_name);
    virtual ~OnlineHUDSupport();
    void Update(IPlayer* player) ;
    void DisplayGenericMessage(const char* message);
};

class HudResourceManager
{
public:
    enum HudResourceLoadStates { HRM_NOT_LOADED=0,HRM_LOADING_IN_PROGRESS=1,HRM_LOADED=2,HRM_UNLOADING_IN_PROGRESS=3 };
    HudResourceManager();virtual ~HudResourceManager();
    void LoadRequiredResources(ePlayerHudType ht,const char* pkg_name);void UnloadRequiredResources(ePlayerHudType ht);
    bool AreResourcesLoaded(ePlayerHudType ht);const char* GetHudTexPackFilename(ePlayerHudType ht);
    static CarPart* GetCarPart(ePlayerHudType ht,CAR_SLOT_ID carSlotId);
    static int GetCustomHudColour(ePlayerHudType ht,CAR_SLOT_ID carSlotId);
    static bool GetCustomHudTexPackFilename(ePlayerHudType ht,char* hudTexturePackName);
    static const char* GetHudFengName(ePlayerHudType ht);
    static void ChooseLoadableTextures(ePlayerHudType hudType,int& textureHash,float& redlineRotation);
    static bool ChooseMinimapTextureName(ePlayerHudType hudType,char* texture_name,unsigned int texture_name_size,char* minimap_texture_name,unsigned int minimap_texture_name_size);
    void LoadingCompleteCallback();void LoadedCustomHudTexturePackCallback();void LoadedCustomHudTexturesCallback();
    static void LoadingCompleteCallbackBridge(int param);static void LoadingCompleteCallbackBridge(unsigned int param);
    static void LoadedCustomHudTexturePackCallbackBridge(unsigned int param);static void LoadedCustomHudTexturesCallbackBridge(unsigned int param);
private:
    HudResourceLoadStates mHudResourcesState;ResourceFile* pHudTextures;
    static const char* mPackageName;static int mTachLinesHash;static ResourceFile* pMiniMapTexture;
    static ePlayerHudType LoadingResourcesForHudType;static int mPhase;static char mCustHudTexPackName[32];
    static int mCustIndex;static unsigned int mCustomizeHUDTexTextureResources[5];
};
extern HudResourceManager TheHudResourceManager;

class FEngHud : public UTL::COM::Object,public IHud
{
public:
    FEngHud(ePlayerHudType ht,const char* pkg_name,IPlayer* player,int player_number);~FEngHud() ;
    void Release() ;void Update(IPlayer* player,float dT) ;
    void JoyDisable() ;void JoyEnable() ;void JoyHandle(IPlayer* player);
    bool AreResourcesLoaded() ;bool IsHudVisible() ;OnlineHUDSupport* GetOnlineHUDSupport();
    void HideAll() ;void FadeAll(bool fadeIn) ;void SetInPursuit(bool inPursuit) ;bool IsInPursuit();
    void SetHasTurbo(bool hasTurbo) ;bool DoesHaveTurbo();bool IsSplitScreen();void RefreshMiniMapItems() ;
    static bool ShouldRearViewMirrorBeVisible(EVIEW_ID viewId);static float ChooseMaxRpmTextureNumber(float maxRpm);
    static bool bIsRestartingRace;
private:
    void SetHudFeatures(HudFeaturesType hud_features);HudFeaturesType DetermineHudFeatures(IPlayer* player);void SetWideScreenMode();
    HudFeaturesType CurrentHudFeatures;ePlayerHudType mPlayerHudType;const char* pPackageName;IPlayer* pPlayer;int PlayerNumber;
    ActionQueue mActionQ;bool mInPursuit,mHasTurbo;
    HudElement *pSpeedometer,*pTachometer,*pTachometerDrag,*pShiftUpdater,*pCostToState,*pReputation,*pHeatMeter,*pTurboMeter,*pEngineTemp,*pNitrous,*pSpeedBreakerMeter,*pRaceOverMessage,*pGenericMessage,*pAutoSaveIcon,*pRaceInformation,*pLeaderBoard,*pPursuitBoard,*pMilestoneBoard,*pBustedMeter,*pTimeExtension,*pWrongWIndi,*pOnlineSupport,*p321Go,*pRadarDetector,*pMinimap,*pGetAwayMeter,*pMenuZoneTrigger,*pInfractions;
    bool mCurrentWidescreenSetting;
};

void HideEverySingleHud();

inline void HudResourceManager::LoadingCompleteCallbackBridge(unsigned int param)
{
    reinterpret_cast<HudResourceManager*>(param)->LoadingCompleteCallback();
}

inline void HudResourceManager::LoadingCompleteCallbackBridge(int param)
{
    reinterpret_cast<HudResourceManager*>(param)->LoadingCompleteCallback();
}

inline void HudResourceManager::LoadedCustomHudTexturePackCallbackBridge(unsigned int param)
{
    reinterpret_cast<HudResourceManager*>(param)->LoadedCustomHudTexturePackCallback();
}

inline void HudResourceManager::LoadedCustomHudTexturesCallbackBridge(unsigned int param)
{
    reinterpret_cast<HudResourceManager*>(param)->LoadedCustomHudTexturesCallback();
}

inline void FEngHud::Release()
{
    delete this;
}

inline bool FEngHud::IsHudVisible()
{
    return CurrentHudFeatures!=0;
}

inline void FEngHud::SetHasTurbo(bool hasTurbo)
{
    mHasTurbo=hasTurbo;
}

inline void FEngHud::HideAll()
{
    SetHudFeatures(0);
}

inline HudResourceManager::~HudResourceManager()
{

}

inline OnlineHUDSupport::OnlineHUDSupport(const char* pkg_name)
    : HudElement(pkg_name,HUD_FEATURE_WRONG_WAY),mIGenericMessage(0)
{ pPackageName=pkg_name; }
