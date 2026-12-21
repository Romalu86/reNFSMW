#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../Input/ActionQueue.h"
#include "../../misc/ResourceLoader.hpp"
#include "../../world/CarInfo.hpp"
#include "../../ecstasy/Ecstasy.hpp"
class CarPart;
// Original CPP-local type; native HudElement=30, package=30, interface=34.
class OnlineHUDSupport : public HudElement {
    const char* pPackageName;
    IGenericMessage* mIGenericMessage;
public:
    explicit OnlineHUDSupport(const char*);
    virtual ~OnlineHUDSupport();
    void Update(IPlayer*) ;
    void DisplayGenericMessage(const char*);
};
// Original HudResourceManager lives in this original header. Native size12:
// vptr0, state4, ResourceFile pointer8. All other members below are static.
class HudResourceManager
{
public:
    enum HudResourceLoadStates { HRM_NOT_LOADED=0,HRM_LOADING_IN_PROGRESS=1,HRM_LOADED=2,HRM_UNLOADING_IN_PROGRESS=3 };
    HudResourceManager();virtual ~HudResourceManager();
    void LoadRequiredResources(ePlayerHudType,const char*);void UnloadRequiredResources(ePlayerHudType);
    bool AreResourcesLoaded(ePlayerHudType);const char* GetHudTexPackFilename(ePlayerHudType);
    static CarPart* GetCarPart(ePlayerHudType,CAR_SLOT_ID);
    static int GetCustomHudColour(ePlayerHudType,CAR_SLOT_ID);
    static bool GetCustomHudTexPackFilename(ePlayerHudType,char*);
    static const char* GetHudFengName(ePlayerHudType);
    static void ChooseLoadableTextures(ePlayerHudType,int&,float&);
    static bool ChooseMinimapTextureName(ePlayerHudType,char*,unsigned int,char*,unsigned int);
    void LoadingCompleteCallback();void LoadedCustomHudTexturePackCallback();void LoadedCustomHudTexturesCallback();
    static void LoadingCompleteCallbackBridge(int);static void LoadingCompleteCallbackBridge(unsigned int);
    static void LoadedCustomHudTexturePackCallbackBridge(unsigned int);static void LoadedCustomHudTexturesCallbackBridge(unsigned int);
private:
    HudResourceLoadStates mHudResourcesState;ResourceFile* pHudTextures;
    static const char* mPackageName;static int mTachLinesHash;static ResourceFile* pMiniMapTexture;
    static ePlayerHudType LoadingResourcesForHudType;static int mPhase;static char mCustHudTexPackName[32];
    static int mCustIndex;static unsigned int mCustomizeHUDTexTextureResources[5];
};
extern HudResourceManager TheHudResourceManager;
// Native named fields: CurrentHudFeatures18, type20, package24, player28,
// playerNumber2C, ActionQueue30..2BB, pursuit2BC/turbo2BD, pointers2C0..32C,
// widescreen330. Native allocating constructor uses the complete0x338-byte type.
class FEngHud : public UTL::COM::Object,public IHud
{
public:
    FEngHud(ePlayerHudType,const char*,IPlayer*,int);~FEngHud() ;
    void Release() ;void Update(IPlayer*,float) ;
    void JoyDisable() ;void JoyEnable() ;void JoyHandle(IPlayer*);
    bool AreResourcesLoaded() ;bool IsHudVisible() ;OnlineHUDSupport* GetOnlineHUDSupport();
    void HideAll() ;void FadeAll(bool) ;void SetInPursuit(bool) ;bool IsInPursuit();
    void SetHasTurbo(bool) ;bool DoesHaveTurbo();bool IsSplitScreen();void RefreshMiniMapItems() ;
    static bool ShouldRearViewMirrorBeVisible(EVIEW_ID);static float ChooseMaxRpmTextureNumber(float);
    static bool bIsRestartingRace;
private:
    void SetHudFeatures(HudFeaturesType);HudFeaturesType DetermineHudFeatures(IPlayer*);void SetWideScreenMode();
    HudFeaturesType CurrentHudFeatures;ePlayerHudType mPlayerHudType;const char* pPackageName;IPlayer* pPlayer;int PlayerNumber;
    ActionQueue mActionQ;bool mInPursuit,mHasTurbo;
    HudElement *pSpeedometer,*pTachometer,*pTachometerDrag,*pShiftUpdater,*pCostToState,*pReputation,*pHeatMeter,*pTurboMeter,*pEngineTemp,*pNitrous,*pSpeedBreakerMeter,*pRaceOverMessage,*pGenericMessage,*pAutoSaveIcon,*pRaceInformation,*pLeaderBoard,*pPursuitBoard,*pMilestoneBoard,*pBustedMeter,*pTimeExtension,*pWrongWIndi,*pOnlineSupport,*p321Go,*pRadarDetector,*pMinimap,*pGetAwayMeter,*pMenuZoneTrigger,*pInfractions;
    bool mCurrentWidescreenSetting;
};
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(FEngHud)==0x338,"Native FEngHud layout");
#endif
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
    : HudElement(pkg_name,0x20ULL),mIGenericMessage(0)
{ pPackageName=pkg_name; }
