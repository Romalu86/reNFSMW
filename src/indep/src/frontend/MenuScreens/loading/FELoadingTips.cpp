static void LoadingTips_FinishLoadingTexBridge(unsigned int);
#include "FELoadingTips.hpp"
// Original global declaration; implemented in FEngFrontend.cpp (PC00573140).
unsigned int FEngHashString(const char*, ...);
#include "../../FEPackageManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../ecstasy/Texture.hpp"
#include "../../../../bware/inc/bware.hpp"
#pragma data_seg(push, ".data$521")
bool LoadingTips::mDoneShowingLoadingTips=true;
#pragma data_seg(pop)
// Independent native pointer 0091CF54; the tip table keeps its existing address.
#pragma bss_seg(push, ".bss$LT1")
void* LoadingTips::mLoadingTipsScreenPtr;
#pragma bss_seg(pop)
extern unsigned char frontendLoadingPhaseDone; // PC0091CF58, shared with GameFlow.
#pragma data_seg(push, ".data$LT")
static GameTipInfo GameTipInfoTable[28]={
    {const_cast<char*>("TIP_STRIKEOUT"),static_cast<eGameTipBins>(0x00000000u),static_cast<eGameTipFlags>(0x00000000u),0x00000400u},
    {const_cast<char*>("TIP_ENGAGE_MECHANIC"),static_cast<eGameTipBins>(0x00000000u),static_cast<eGameTipFlags>(0x00000000u),0x00000400u},
    {const_cast<char*>("TIP_WORLDMAP"),static_cast<eGameTipBins>(0x00000000u),static_cast<eGameTipFlags>(0x00000000u),0x00000400u},
    {const_cast<char*>("TIP_CUSTOMIZATION_SHOPS"),static_cast<eGameTipBins>(0x0000D800u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_CARLOTS"),static_cast<eGameTipBins>(0x00002400u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_ENGAGE_MECHANIC"),static_cast<eGameTipBins>(0x0000E000u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_SMS"),static_cast<eGameTipBins>(0x0000E200u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_UNLOCKS"),static_cast<eGameTipBins>(0x00004800u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_SPEEDBREAKER"),static_cast<eGameTipBins>(0x00001440u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_ROADBLOCKS"),static_cast<eGameTipBins>(0x00005540u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_SUVRAM"),static_cast<eGameTipBins>(0x00000A80u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_CROSS"),static_cast<eGameTipBins>(0x0000002Au),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_HELICOPTER"),static_cast<eGameTipBins>(0x00000150u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_ROLLING_ROADBLOCK"),static_cast<eGameTipBins>(0x0000A800u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_BOX_FORMATION"),static_cast<eGameTipBins>(0x00005400u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_PURSUIT_BREAKERS"),static_cast<eGameTipBins>(0x0000E490u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_HIDING_SPOTS"),static_cast<eGameTipBins>(0x0000E924u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_BUSTED"),static_cast<eGameTipBins>(0x00001210u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_WORLDMAP"),static_cast<eGameTipBins>(0x00005400u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_RIVAL_CHALLENGES"),static_cast<eGameTipBins>(0x0000C000u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_MARKER_REWARDS"),static_cast<eGameTipBins>(0x00002A00u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_BLACKLIST"),static_cast<eGameTipBins>(0x0000108Au),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_BOUNTY"),static_cast<eGameTipBins>(0x000004A0u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_CHALLENGE_SERIES"),static_cast<eGameTipBins>(0x00000096u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_RAP_SHEET"),static_cast<eGameTipBins>(0x00000328u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_SAFEHOUSE"),static_cast<eGameTipBins>(0x0000E000u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("TIP_STRIKEOUT"),static_cast<eGameTipBins>(0x00001F80u),static_cast<eGameTipFlags>(0x00000010u),0x00000200u},
    {const_cast<char*>("GAME_TIP_USE_CONTROLLER_CONFIG"),static_cast<eGameTipBins>(0xFFFFFFFFu),static_cast<eGameTipFlags>(0x0000FFFFu),0x00000200u},
};
#pragma data_seg(pop)

LoadingTips::LoadingTips(ScreenConstructorData* sd) : MenuScreen(sd),DisplayTime(),CurrentTip(0),savedControllerSuppression_(false)
{
    DisplayTime.ResetHigh();
    CurrentTip=GetGameTip(static_cast<eGameTips>(sd->Arg));
    mDoneShowingLoadingTips=(CurrentTip->controlFlags_&0x400u)==0;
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
        FEngSetLanguageHash(GetPackageName(),0xC5FBC710u,hash);
        hash=FEngHashString("%s_HEADER",CurrentTip->Name);
        FEngSetLanguageHash(GetPackageName(),0x0D555245u,hash);
        const char* package=GetPackageName();
        const unsigned int texture=TipTextureHash;
        FEngSetTextureHash(FEngFindImage(package,0xC9D77CB6u),texture);
        FEngSetScript(GetPackageName(),0x3248E720u,0x5079C8F8u,true);DisplayTime=RealTimer;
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
    FEPackageData* data = FEPackageManager::mInstance->FindFEPackageData("Loading_Tips.fng");
    if (!data) return;
    LoadingTips* screen=static_cast<LoadingTips*>(data->GetScreen());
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
    if (!car || car->Handle==0xFFFFFFFFu) return false;
    FECareerRecord* record=cars->GetCareerRecordByHandle(car->CareerHandle);
    return record && static_cast<int>(record->TheImpoundData.TimesBusted)==static_cast<int>(record->TheImpoundData.MaxBusted)-1;
}

static bool PcShouldShowWorldMapTip(LoadingScreen::LoadingScreenTypes loading_type)
{
    bool free_roam=GRaceDatabase::Exists() && GRaceDatabase::Get().GetStartupRace()==0;
    if (!FEDatabase->IsCareerMode() || !free_roam || static_cast<int>(loading_type)!=1) return false;
    CareerSettings* career=FEDatabase->GetCareerSettings();
    if (!career || !career->HasDoneCareerIntro() || (static_cast<unsigned char>(career->SpecialFlags >> 19) & 1u)!=0) return false;
    career->SpecialFlags|=0x80000u;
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
    else if (static_cast<int>(loading_type)==1) bins=0x0001E000u;
    unsigned int types=1;
    if (GRaceDatabase::Exists() && !GRaceDatabase::Get().GetStartupRace()) types=0x11u;
    unsigned int controls=static_cast<int>(loading_type)==1?0x20Fu:0x100u;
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

void LoadingTips::NotificationMessage(unsigned int msg,FEObject*,unsigned int,unsigned int)
{
    switch (msg) {
    case 0x0C407210u:
    case 0x406415E3u: {
        if (!CurrentTip || !(CurrentTip->controlFlags_&0x400u)) return;
        mDoneShowingLoadingTips=true;
        FEManager::Get()->AllowControllerError(false);
        bool suppressed=savedControllerSuppression_;
        FEManager::Get()->SuppressControllerError(suppressed);
        return;
    }
    case 0xC98356BAu: {
        if (!frontendLoadingPhaseDone) return;
        std::int32_t elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(RealTimer.GetPackedTime())-
                                                     static_cast<std::uint32_t>(DisplayTime.GetPackedTime()));
        if (static_cast<float>(elapsed)*static_cast<float>(0.00025f)>5.0f &&
            (CurrentTip->controlFlags_&0x400u)!=0)
            PcShowAcceptPrompt();
        break;
    }
    }
}

// Whole native0056AF70..0056AFAF, using the existing named state bytes.
void LoadingTips::PcShowAcceptPrompt()
{
    if (acceptPromptShown_) return;
    acceptPromptShown_=true;
    cFEng::Get()->QueuePackageMessage(0x9938A38Fu,0,0);
    FEManager::Get()->AllowControllerError(true);
    savedControllerSuppression_=FEManager::Get()->bSuppressControllerError;
    FEManager::Get()->SuppressControllerError(false);
}
