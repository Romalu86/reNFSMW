#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/LoadingTipFlags.hpp"
#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
static void LoadingTips_FinishLoadingTexBridge(unsigned int p);
#include "FELoadingTips.hpp"

unsigned int FEngHashString(const char* fmt, ...);
#include "../../FEPackageManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../ecstasy/Texture.hpp"
#include "../../../../bware/inc/bware.hpp"
#pragma data_seg(push, ".data$521")
bool LoadingTips::mDoneShowingLoadingTips=true;
#pragma data_seg(pop)

#pragma bss_seg(push, ".bss$LT1")
void* LoadingTips::mLoadingTipsScreenPtr;
#pragma bss_seg(pop)
extern unsigned char frontendLoadingPhaseDone;
#pragma data_seg(push, ".data$LT")
static GameTipInfo GameTipInfoTable[28]={
    {const_cast<char*>("TIP_STRIKEOUT"),static_cast<eGameTipBins>(FE_TIP_BINS_NONE),static_cast<eGameTipFlags>(FE_TIP_TYPE_NONE),FE_TIP_WAIT_FOR_ACCEPT},
    {const_cast<char*>("TIP_ENGAGE_MECHANIC"),static_cast<eGameTipBins>(FE_TIP_BINS_NONE),static_cast<eGameTipFlags>(FE_TIP_TYPE_NONE),FE_TIP_WAIT_FOR_ACCEPT},
    {const_cast<char*>("TIP_WORLDMAP"),static_cast<eGameTipBins>(FE_TIP_BINS_NONE),static_cast<eGameTipFlags>(FE_TIP_TYPE_NONE),FE_TIP_WAIT_FOR_ACCEPT},
    {const_cast<char*>("TIP_CUSTOMIZATION_SHOPS"),static_cast<eGameTipBins>(FE_TIP_BINS_CUSTOMIZATION_SHOPS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_CARLOTS"),static_cast<eGameTipBins>(FE_TIP_BINS_CARLOTS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_ENGAGE_MECHANIC"),static_cast<eGameTipBins>(FE_TIP_BINS_ENGAGE_MECHANIC),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_SMS"),static_cast<eGameTipBins>(FE_TIP_BINS_SMS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_UNLOCKS"),static_cast<eGameTipBins>(FE_TIP_BINS_UNLOCKS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_SPEEDBREAKER"),static_cast<eGameTipBins>(FE_TIP_BINS_SPEEDBREAKER),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_ROADBLOCKS"),static_cast<eGameTipBins>(FE_TIP_BINS_ROADBLOCKS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_SUVRAM"),static_cast<eGameTipBins>(FE_TIP_BINS_SUVRAM),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_CROSS"),static_cast<eGameTipBins>(FE_TIP_BINS_CROSS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_HELICOPTER"),static_cast<eGameTipBins>(FE_TIP_BINS_HELICOPTER),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_ROLLING_ROADBLOCK"),static_cast<eGameTipBins>(FE_TIP_BINS_ROLLING_ROADBLOCK),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_BOX_FORMATION"),static_cast<eGameTipBins>(FE_TIP_BINS_BOX_FORMATION),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_PURSUIT_BREAKERS"),static_cast<eGameTipBins>(FE_TIP_BINS_PURSUIT_BREAKERS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_HIDING_SPOTS"),static_cast<eGameTipBins>(FE_TIP_BINS_HIDING_SPOTS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_BUSTED"),static_cast<eGameTipBins>(FE_TIP_BINS_BUSTED),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_WORLDMAP"),static_cast<eGameTipBins>(FE_TIP_BINS_WORLDMAP),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_RIVAL_CHALLENGES"),static_cast<eGameTipBins>(FE_TIP_BINS_RIVAL_CHALLENGES),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_MARKER_REWARDS"),static_cast<eGameTipBins>(FE_TIP_BINS_MARKER_REWARDS),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_BLACKLIST"),static_cast<eGameTipBins>(FE_TIP_BINS_BLACKLIST),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_BOUNTY"),static_cast<eGameTipBins>(FE_TIP_BINS_BOUNTY),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_CHALLENGE_SERIES"),static_cast<eGameTipBins>(FE_TIP_BINS_CHALLENGE_SERIES),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_RAP_SHEET"),static_cast<eGameTipBins>(FE_TIP_BINS_RAP_SHEET),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_SAFEHOUSE"),static_cast<eGameTipBins>(FE_TIP_BINS_SAFEHOUSE),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("TIP_STRIKEOUT"),static_cast<eGameTipBins>(FE_TIP_BINS_STRIKEOUT),static_cast<eGameTipFlags>(FE_TIP_TYPE_FREE_ROAM),FE_TIP_ON_GAME_ENTRY},
    {const_cast<char*>("GAME_TIP_USE_CONTROLLER_CONFIG"),static_cast<eGameTipBins>(FE_TIP_BINS_ALL),static_cast<eGameTipFlags>(FE_TIP_TYPES_ALL),FE_TIP_ON_GAME_ENTRY},
};
#pragma data_seg(pop)

LoadingTips::LoadingTips(ScreenConstructorData* sd) : MenuScreen(sd),DisplayTime(),CurrentTip(0),savedControllerSuppression_(false)
{
    DisplayTime.ResetHigh();
    CurrentTip=GetGameTip(static_cast<eGameTips>(sd->Arg));
    mDoneShowingLoadingTips=(CurrentTip->controlFlags_&FE_TIP_WAIT_FOR_ACCEPT)==0;
    frontendLoadingPhaseDone=0;acceptPromptShown_=false;
    StartLoadingTipImage();
}

LoadingTips::~LoadingTips()
{
    unsigned int hash=TipTextureHash;eUnloadStreamingTexture(&hash,1);
}

GameTipInfo* LoadingTips::GetGameTip(eGameTips tip)
{
    int index=static_cast<int>(tip);
    return index>0 && index<27?&GameTipInfoTable[index]:&GameTipInfoTable[16];
}

void LoadingTips::InitLoadingTipsScreen()
{
    mLoadingTipsScreenPtr=bMalloc(60,0);
}

void LoadingTips::CloseLoadingTipsScreen()
{
    bFree(mLoadingTipsScreenPtr);mLoadingTipsScreenPtr=0;
}

void LoadingTips::ShowTipInfo()
{
    if (!CurrentTip) CurrentTip=&GameTipInfoTable[16];
    if (CurrentTip) {
        unsigned int hash=FEngHashString("%s_DESC",CurrentTip->Name);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_LOADING_TIP_TEXT,hash);
        hash=FEngHashString("%s_HEADER",CurrentTip->Name);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_TEXT,hash);
        const char* package=GetPackageName();
        const unsigned int texture=TipTextureHash;
        FEngSetTextureHash(FEngFindImage(package,FE_KEY_LOADING_TIP_IMAGE),texture);
        FEngSetScript(GetPackageName(),FE_KEY_CONTROL_DIAGRAM,FE_KEY_APPEAR,true);DisplayTime=RealTimer;
    }
}

void LoadingTips::FinishLoadingTexCallback(unsigned int parameter )
{
    ShowTipInfo();
}

void LoadingTips::StartLoadingTipImage()
{
    if (CurrentTip) {
        TipTextureHash=FEngHashString(CurrentTip->Name);
        unsigned int hash=TipTextureHash;
        eLoadStreamingTexture(&hash,1,LoadingTips_FinishLoadingTexBridge,0,0);
    }
}

static void LoadingTips_FinishLoadingTexBridge(unsigned int parameter)
{
    FEPackageData* packageData = FEPackageManager::mInstance->FindFEPackageData("Loading_Tips.fng");
    if (!packageData) return;
    LoadingTips* screen=static_cast<LoadingTips*>(packageData->GetScreen());
    if (screen) screen->FinishLoadingTexCallback(parameter);
}

#include "../../database/FEDatabase.hpp"
#include "../../FEManager.hpp"
#include <cstdint>

static bool PcShouldShowStrikeoutTip(LoadingScreen::LoadingScreenTypes loading_type)
{
    bool free_roam=GRaceDatabase::Exists() && GRaceDatabase::Get().GetStartupRace()==0;
    if (!FEDatabase->IsCareerMode() || !free_roam || static_cast<int>(loading_type)!=1) return false;
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    FEPlayerCarDB* cars=&profile->PlayersCarStable;
    if (!cars || cars->GetNumAvailableCareerCars()!=1 || !profile) return false;
    CareerSettings* career=profile->GetCareer();
    if (!career) return false;
    FECarRecord* car=cars->GetCarRecordByHandle(career->CurrentCar);
    if (!car || car->Handle==FE_CAR_INVALID_HANDLE) return false;
    FECareerRecord* record=cars->GetCareerRecordByHandle(car->CareerHandle);
    return record && static_cast<int>(record->TheImpoundData.TimesBusted)==static_cast<int>(record->TheImpoundData.MaxBusted)-1;
}

static bool PcShouldShowWorldMapTip(LoadingScreen::LoadingScreenTypes loading_type)
{
    bool free_roam=GRaceDatabase::Exists() && GRaceDatabase::Get().GetStartupRace()==0;
    if (!FEDatabase->IsCareerMode() || !free_roam || static_cast<int>(loading_type)!=1) return false;
    CareerSettings* career=FEDatabase->GetCareerSettings();
    if (!career || !career->HasDoneCareerIntro() || (static_cast<unsigned char>(career->SpecialFlags >> 19) & 1u)!=0) return false;
    career->SpecialFlags|=CAREER_FLAG_WORLD_MAP_TIP_SHOWN;
    return true;
}

static bool PcShouldShowCareerIntroTip(LoadingScreen::LoadingScreenTypes loading_type)
{
    if (FEDatabase->IsCareerMode() && static_cast<int>(loading_type)==0 &&
           !FEDatabase->GetCareerSettings()->HasDoneCareerIntro() && FEDatabase->IsPostRivalMode()) return true;
    return false;
}

static eGameTips PcChooseEligibleLoadingTip(LoadingScreen::LoadingScreenTypes loading_type)
{
    unsigned int bins=0;
    CareerSettings* career=FEDatabase->GetCareerSettings();
    if (career->HasCareerStarted()) bins=1u<<(career->CurrentBin&31u);
    else if (static_cast<int>(loading_type)==1) bins=FE_TIP_BINS_BEFORE_CAREER;
    unsigned int types=1;
    if (GRaceDatabase::Exists() && !GRaceDatabase::Get().GetStartupRace()) types=FE_TIP_TYPES_FREE_ROAM;
    unsigned int controls=static_cast<int>(loading_type)==1?FE_TIP_CONTROLS_ENTER_GAME:FE_TIP_CONTROLS_EXIT_GAME;
    int candidates[28];int count=0;
    for (int index=0;index<28;++index)
    {
        GameTipInfo* tip=&GameTipInfoTable[index];
        if ((static_cast<unsigned int>(tip->Bin)&bins)!=0 &&
            (static_cast<unsigned int>(tip->Type)&types)!=0 &&
            (tip->controlFlags_&controls)!=0 && index!=27)
            candidates[count++]=index;
    }
    if (!count) return static_cast<eGameTips>(28);
    return static_cast<eGameTips>(candidates[bRandom(count)]);
}

eGameTips LoadingTips::WhatTipScreenShouldIUseToday(LoadingScreen::LoadingScreenTypes loading_type)
{
    if (PcShouldShowStrikeoutTip(loading_type)) return static_cast<eGameTips>(0);
    if (PcShouldShowCareerIntroTip(loading_type)) return static_cast<eGameTips>(1);
    if (PcShouldShowWorldMapTip(loading_type)) return static_cast<eGameTips>(2);
    return PcChooseEligibleLoadingTip(loading_type);
}

void LoadingTips::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch (msg) {
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT: {
        if (!CurrentTip || !(CurrentTip->controlFlags_&FE_TIP_WAIT_FOR_ACCEPT)) return;
        mDoneShowingLoadingTips=true;
        FEManager::Get()->AllowControllerError(false);
        bool suppressed=savedControllerSuppression_;
        FEManager::Get()->SuppressControllerError(suppressed);
        return;
    }
    case FE_KEY_INPUT_NOTIFICATION: {
        if (!frontendLoadingPhaseDone) return;
        std::int32_t elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(RealTimer.GetPackedTime())-
                                                     static_cast<std::uint32_t>(DisplayTime.GetPackedTime()));
        if (static_cast<float>(elapsed)*static_cast<float>(0.00025f)>5.0f &&
            (CurrentTip->controlFlags_&FE_TIP_WAIT_FOR_ACCEPT)!=0)
            PcShowAcceptPrompt();
        break;
    }
    }
}

void LoadingTips::PcShowAcceptPrompt()
{
    if (acceptPromptShown_) return;
    acceptPromptShown_=true;
    cFEng::Get()->QueuePackageMessage(FE_KEY_SHOW_ACCEPT,0,0);
    FEManager::Get()->AllowControllerError(true);
    savedControllerSuppression_=FEManager::Get()->bSuppressControllerError;
    FEManager::Get()->SuppressControllerError(false);
}
