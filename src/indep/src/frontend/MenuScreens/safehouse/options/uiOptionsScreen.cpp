#include "../../../../Identifiers/Gameplay.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../MemoryCard/MemoryCard.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../../Main/Event.h"
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include <new>
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "uiOptionsMain.hpp"
#include "uiOptionWidgets.hpp"
#include "../../common/feUIWidgetMenu.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../Gameplay/GRaceStatus.h"
#include "../../../../Sim/Simulation.h"
#include "../../../../misc/GameFlow.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include "../../../../../../pc/src/ecstasy/GraphicsDevice.hpp"
#include "../../../../../../pc/src/ecstasy/GraphicsEffect.hpp"
extern int IsMemcardEnabled;
extern int IsAutoSaveEnabled;
static PcOptionsVideoState* activeVideoState_=0;
#pragma bss_seg(push, ".bss$W02")
int UIOptionsScreen::PlayerToEdit;
#pragma bss_seg(pop)
bool UIOptionsScreen::mTempAppearOffline;
UIOptionsScreen::~UIOptionsScreen()
{
    ::operator delete(OriginalAudioSettings);
    ::operator delete(OriginalVideoSettings);
    ::operator delete(OriginalGameplaySettings);
    ::operator delete(OriginalPlayerSettings);
    ::operator delete(OriginalOnlineSettings);
    ::operator delete(videoState_.videoSettingValues_);
    videoState_.videoSettingValues_ = 0;
    ::operator delete(originalVideoSettingValues_);
    originalVideoSettingValues_ = 0;
    activeVideoState_->videoSettingValues_ = 0;
}

void UIOptionsScreen::SetupAudio()
{
    FEngAssignTextureHash(GetPackageName(),FE_KEY_OPTIONS_TEXTURE,FE_TEXTURE_OPTIONS_ICON_AUDIO);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_AUDIO_UPPER);
    else
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_AUDIO_LOWER);
    AddSliderOption(::new (__FILE__,__LINE__) AOSFXMasterVol(true),true);
    AddSliderOption(::new (__FILE__,__LINE__) AOCarVol(true),true);
    AddSliderOption(::new (__FILE__,__LINE__) AOSpeechVol(true),true);
    AddSliderOption(::new (__FILE__,__LINE__) AOFEMusicVol(true),true);
    AddSliderOption(::new (__FILE__,__LINE__) AOIGMusicVol(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) AOInteractiveMusicMode(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) AOEATraxMusicMode(true),true);
    if (TheGameFlowManager.IsInFrontend()) AddToggleOption(::new (__FILE__,__LINE__) AOAudioMode(true),true);
    OriginalAudioSettings = ::new ("AudioSettings", 0) AudioSettings();
    *OriginalAudioSettings = *FEDatabase->GetAudioSettings();
}

void UIOptionsScreen::SetupGameplay()
{
    FEngAssignTextureHash(GetPackageName(),FE_KEY_OPTIONS_TEXTURE,FE_KEY_GAMEPLAY_SETTINGS_ICON);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_GAMEPLAY_UPPER);
    else
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_GAMEPLAY_LOWER);
    if (ShouldShowAutoSave()) AddToggleOption(::new (__FILE__,__LINE__) GOAutoSave(true),true);
    if (Sim::GetUserMode() != Sim::USER_SPLIT_SCREEN) AddToggleOption(::new (__FILE__,__LINE__) GOJumpCams(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) GODamage(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) GORearview(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) GOSpeedoUnits(true),true);
    if (Sim::GetUserMode() != Sim::USER_SPLIT_SCREEN || !mCalledFromPauseMenu)
    {
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
            AddToggleOption(::new (__FILE__,__LINE__) GOExploringMiniMap(true),true);
        AddToggleOption(::new (__FILE__,__LINE__) GORacingMiniMap(true),true);
    }
    if (!OriginalGameplaySettings)
    {
        OriginalGameplaySettings = ::new ("GameplaySettings", 0) GameplaySettings();
        *OriginalGameplaySettings = *FEDatabase->GetGameplaySettings();
    }
}

void UIOptionsScreen::SetupPlayer()
{
    FEngAssignTextureHash(GetPackageName(),FE_KEY_OPTIONS_TEXTURE,FE_KEY_PLAYER_SETTINGS_ICON);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_PLAYER_UPPER);
    else
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_PLAYER_LOWER);
    FEngApplyScript(GetPackageName(),FE_KEY_RESULTS_PARENT,FE_KEY_APPEAR,true);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_PLAYER_TITLE,GAMEPLAY_SYMBOL_COMMON_PLAYER1 + (PlayerToEdit != 0));
    if (!GRaceStatus::IsDragRace()) AddToggleOption(::new (__FILE__,__LINE__) POTransmission(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) PODriveCam(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) POGauges(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) POPosition(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) POSplitTime(true),true);
    AddToggleOption(::new (__FILE__,__LINE__) POScore(true),true);
    if (!GRaceStatus::IsDragRace() && !GRaceStatus::IsTollboothRace())
        AddToggleOption(::new (__FILE__,__LINE__) POLeaderBoard(true),true);
    OriginalPlayerSettings = ::new ("PlayerSettings", 0) PlayerSettings();
    *OriginalPlayerSettings = *FEDatabase->GetPlayerSettings(PlayerToEdit);
}


int GetPlayerToEditForOptions()
{ return UIOptionsScreen::PlayerToEdit; }


void SetPlayerToEditForOptions(int player)
{ UIOptionsScreen::PlayerToEdit=player; }


UIOptionsScreen::UIOptionsScreen(ScreenConstructorData* data):UIWidgetMenu(data)
{
    mCalledFromPauseMenu=data->Arg!=0;
    videoState_.videoSettingValues_=0;
    NeedsColorCal=false;
    OriginalAudioSettings=0;OriginalVideoSettings=0;
    OriginalGameplaySettings=0;OriginalPlayerSettings=0;OriginalOnlineSettings=0;
    activeVideoState_=&videoState_;
    OriginalSpeakerState=false;originalVideoSettingValues_=0;
    iMaxWidgetsOnScreen=mCalledFromPauseMenu?10:9;
    if(FEDatabase->GetOptionsSettings()->CurrentCategory==OC_PLAYER && Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN) {
        cFEng::Get()->SendPackageNotification(FE_KEY_OPTIONS_CHANGED,GetPackageName(),0);
        unsigned int language=GAMEPLAY_SYMBOL_COMMON_PLAYER1+(PlayerToEdit!=0);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_PLAYER_TITLE,language);
    }
    Setup();
}


void UIOptionsScreen::Setup()
{
    ClearWidgets();NeedsColorCal=false;
    mInitialAutoSaveValue=FEDatabase->GetGameplaySettings()->AutoSaveOn;
    FEngSetInvisible(GetPackageName(),FE_KEY_OPTIONS_FIRST_PANEL);
    FEngSetInvisible(GetPackageName(),FE_KEY_OPTIONS_SECOND_PANEL);
    FEngSetInvisible(GetPackageName(),FE_KEY_OPTIONS_THIRD_PANEL);
    FEngSetInvisible(GetPackageName(),FE_GAME_ROOM_MATCH_PRIMARY);
    FEngSetInvisible(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY);
    switch(FEDatabase->GetOptionsSettings()->CurrentCategory) {
    case OC_AUDIO:SetupAudio();break;
    case OC_VIDEO:SetupVideo();break;
    case OC_GAMEPLAY:SetupGameplay();break;
    case OC_PLAYER:
        SetupPlayer();FEngSetVisible(GetPackageName(),FE_GAME_ROOM_MATCH_PRIMARY);
        FEngSetVisible(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY);break;
    case OC_ONLINE:SetupOnline();break;
    default:break;
    }
    SetInitialOption(0);
}


bool UIOptionsScreen::OptionsDidNotChange()
{
    cFrontendDatabase* database=FEDatabase;
    OptionsSettings* options=database->GetOptionsSettings();
    switch(options->CurrentCategory) {
    case OC_AUDIO:return options->TheAudioSettings==*OriginalAudioSettings;
    case OC_VIDEO:
        for(unsigned int i=0;i<33;++i) if(originalVideoSettingValues_[i]!=videoState_.videoSettingValues_[i]) return false;
        return originalVideoResolution_==videoState_.videoResolution_;
    case OC_GAMEPLAY:return options->TheGameplaySettings==*OriginalGameplaySettings;
    case OC_PLAYER:return options->ThePlayerSettings[PlayerToEdit]==*OriginalPlayerSettings;
    case OC_ONLINE:
        if(!(*database->GetOnlineSettings()==*OriginalOnlineSettings)) return false;
        return mTempAppearOffline==FEDatabase->GetOnlineSettings()->AppearOffline;
    default:return false;
    }
}


void UIOptionsScreen::TogglePlayer(bool revert_changes)
{
    if(revert_changes) RestoreOriginals();
    PlayerToEdit=PlayerToEdit==0;
    OptionsSettings* options=FEDatabase->GetOptionsSettings();
    if(options->CurrentCategory==OC_PLAYER) {
        *OriginalPlayerSettings=options->ThePlayerSettings[PlayerToEdit];
        unsigned int language=GAMEPLAY_SYMBOL_COMMON_PLAYER1+(PlayerToEdit!=0);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_PLAYER_TITLE,language);
    }
    for(int i=0;i<Options.CountElements();++i)
        static_cast<FEWidget*>(Options.GetNode(i))->Draw();
}


bool UIOptionsScreen::ShouldShowAutoSave()
{
    return (!GRaceStatus::Exists() || GRaceStatus::Get().GetRaceContext()==GRace::kRaceContext_Career ||
            (GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsChallengeSeriesRace())) &&
        IsMemcardEnabled && IsAutoSaveEnabled && FEDatabase->bProfileLoaded && !FEDatabase->IsOnlineMode();
}

#include <cstring>

extern unsigned int pcVideoSettingsWords[33];
extern int hardwarePerformanceLevel;
extern unsigned int pcMaximumVideoSettingsWords[33];
extern bool resetGraphicsPresentation;
static void ApplySelectedGraphicsPreset()
{
    ApplyPerformanceGraphicsSettings();
    if(graphicsAdapterIdentifier.VendorId==FE_VIDEO_ATI_VENDOR && IsWindows9x())
        pcVideoSettingsWords[22]=0;
    ClampGraphicsSettings();
}

void UIOptionsScreen::ApplyVideoSettingsPC()
{
    std::memcpy(pcVideoSettingsWords,videoState_.videoSettingValues_,132);
    if(!OriginalSpeakerState) {
        if(videoState_.videoResolution_!=originalVideoResolution_) {
            hardwarePerformanceLevel=static_cast<int>(videoState_.videoResolution_);
            ApplySelectedGraphicsPreset();
        }
        pcVideoSettingsWords[27]=videoState_.videoSettingValues_[27];
    }
    SaveGraphicsSettings();
    resetGraphicsPresentation=true;
}

void UIOptionsScreen::RestoreOriginals()
{
    OptionsSettings* options=FEDatabase->GetOptionsSettings();
    switch(options->CurrentCategory) {
    case OC_AUDIO:options->TheAudioSettings=*OriginalAudioSettings;break;
    case OC_VIDEO:
        std::memcpy(videoState_.videoSettingValues_,originalVideoSettingValues_,132);
        videoState_.videoResolution_=originalVideoResolution_;
        ApplyVideoSettingsPC();
        break;
    case OC_GAMEPLAY:options->TheGameplaySettings=*OriginalGameplaySettings;break;
    case OC_PLAYER:options->ThePlayerSettings[PlayerToEdit]=*OriginalPlayerSettings;break;
    case OC_ONLINE:std::memcpy(FEDatabase->GetOnlineSettings(),OriginalOnlineSettings,256);break;
    default:break;
    }
}

void UIOptionsScreen::RestoreDefaults()
{
    switch(FEDatabase->GetOptionsSettings()->CurrentCategory) {
    case OC_AUDIO:FEDatabase->GetAudioSettings()->Default();break;
    case OC_VIDEO:
        ApplyHardwareGraphicsDefaults();
        resetGraphicsPresentation=true;
        std::memcpy(videoState_.videoSettingValues_,pcVideoSettingsWords,132);
        videoState_.videoResolution_=static_cast<unsigned int>(hardwarePerformanceLevel);
        break;
    case OC_GAMEPLAY: {
        bool bOldAutoSaveVal=FEDatabase->GetGameplaySettings()->AutoSaveOn;
        FEDatabase->GetGameplaySettings()->Default();
        if(!ShouldShowAutoSave())FEDatabase->GetGameplaySettings()->AutoSaveOn=bOldAutoSaveVal;
        break;
    }
    case OC_PLAYER:FEDatabase->GetPlayerSettings(PlayerToEdit)->DefaultFromOptionsScreen();break;
    case OC_ONLINE:
        FEDatabase->GetOnlineSettings()->RestoreDefaultSettings();
        mTempAppearOffline=FEDatabase->GetOnlineSettings()->AppearOffline;
        break;
    default:break;
    }
    for(int i=0;i<Options.CountElements();++i)
        static_cast<FEWidget*>(Options.GetNode(i))->Draw();
}

void UIOptionsScreen::SetupOnline()
{
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT_INT,FE_TEXT_ONLINE_UPPER);
    else
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT_INT,FE_TEXT_ONLINE_LOWER);


    bVector2 ignored_geometry(0.0f, 0.0f);
    AddToggleOption(::new ("OOBadConnectionWarning",0) OOBadConnectionWarning(ignored_geometry,ignored_geometry,ignored_geometry,ignored_geometry,true),true);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT_INT,FE_TEXT_ONLINE_OPTIONS);
    OriginalOnlineSettings=::new ("OnlineSettings",0) cOnlineSettings();
    std::memcpy(OriginalOnlineSettings,FEDatabase->GetOnlineSettings(),256);
}



extern unsigned int supportedDisplayResolutions[6];

class VOScreenResolution : public FEToggleWidget {
public:
    VOScreenResolution(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class VOLevelOfDetail : public FESliderWidget {
public:
    VOLevelOfDetail(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

class DOCarReflectRate : public FESliderWidget {
public:
    DOCarReflectRate(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

class DOCarReflectDetail : public FEToggleWidget {
public:
    DOCarReflectDetail(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class DOCarLOD : public FEToggleWidget {
public:
    DOCarLOD(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class DOWorldLOD : public FESliderWidget {
public:
    DOWorldLOD(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

class DOFullScreenAA : public FESliderWidget {
public:
    DOFullScreenAA(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

class DOTextureFiltering : public FESliderWidget {
public:
    DOTextureFiltering(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

class DOOverBright : public FEToggleWidget {
public:
    DOOverBright(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class DOVSync : public FEToggleWidget {
public:
    DOVSync(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class DORoadReflectDetail : public FESliderWidget {
public:
    DORoadReflectDetail(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

class DORainEnable : public FEToggleWidget {
public:
    DORainEnable(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class DOVisualTreatment : public FEToggleWidget {
public:
    DOVisualTreatment(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class DOShadowDetail : public FESliderWidget {
public:
    DOShadowDetail(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

#if __SIZEOF_POINTER__ == 4 || defined(_M_IX86)















#endif


VOScreenResolution::VOScreenResolution(bool enabled) : FEToggleWidget(enabled) {}


void VOScreenResolution::Act(const char* parent_pkg , unsigned int data)
{
    unsigned int* settings=activeVideoState_->videoSettingValues_;
    int index=static_cast<int>(settings[27]);
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        int direction;
        if (data == FE_MSG_PAD_LEFT) direction = -1;
        else direction = 1;
        do {
            index=static_cast<int>(static_cast<unsigned int>(index)+static_cast<unsigned int>(direction));
            if(index<0)index=5;
            else if(index>=6)index=0;
        } while(supportedDisplayResolutions[index]==0);
        settings[27]=static_cast<unsigned int>(index);
    }
    Update(data);
    Draw();
}


void VOScreenResolution::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_RESOLUTION);
    unsigned int hash=0;
    switch(activeVideoState_->videoSettingValues_[27]) {
    case 0:hash=FE_KEY_RESOLUTION640_BY480;break;
    case 1:hash=FE_KEY_RESOLUTION800_BY600;break;
    case 2:hash=FE_KEY_RESOLUTION1024_BY768;break;
    case 3:hash=FE_KEY_RESOLUTION1280_BY960;break;
    case 4:hash=FE_KEY_RESOLUTION1280_BY1024;break;
    case 5:hash=FE_KEY_RESOLUTION1600_BY1200;break;
    default:break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}


VOLevelOfDetail::VOLevelOfDetail(bool enabled) : FESliderWidget(enabled) {}


void VOLevelOfDetail::Act(const char* parent_pkg, unsigned int data)
{
    UpdateSlider(data);
    float value=GetValue();
    PcOptionsVideoState* settings=activeVideoState_;
    unsigned int previous=settings->videoResolution_;
    settings->videoResolution_=static_cast<unsigned int>(static_cast<long long>(value));
    Update(data);
    if(previous!=activeVideoState_->videoResolution_)
        cFEng::Get()->SendGameNotification(FE_KEY_ALERT,parent_pkg,FE_MSG_ALL_PLAYERS_UINT);
}


void VOLevelOfDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_LEVEL_DETAIL);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoResolution_)));
    DrawSlider();
}


void VOLevelOfDetail::SetInitialValues()
{ SetSliderValues(1.0f,5.0f,1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoResolution_))); }


DOCarReflectRate::DOCarReflectRate(bool enabled) : FESliderWidget(enabled) {}


void DOCarReflectRate::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[2]=value;
    Update(data);
    Draw();
}


void DOCarReflectRate::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_REFLECTION_UPDATE_RATE);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[2])));
    DrawSlider();
}


void DOCarReflectRate::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[2])),1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[2]))); }


DOCarReflectDetail::DOCarReflectDetail(bool enabled) : FEToggleWidget(enabled) {}


void DOCarReflectDetail::Act(const char* parent_pkg , unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[3]=settings[3]==0;
    }
    Update(data);
    Draw();
}


void DOCarReflectDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_REFLECTION_DETAIL);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[3]?FE_TEXT_HIGH:FE_TEXT_LOW);
}


DOCarLOD::DOCarLOD(bool enabled) : FEToggleWidget(enabled) {}


void DOCarLOD::Act(const char* parent_pkg , unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[18]=settings[18]==0;
    }
    Update(data);
    Draw();
}


void DOCarLOD::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_GEOMETRY_DETAIL);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[18]?FE_TEXT_HIGH:FE_TEXT_LOW);
}


DOWorldLOD::DOWorldLOD(bool enabled) : FESliderWidget(enabled) {}


void DOWorldLOD::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[17]=value;
    Update(data);
    Draw();
}


void DOWorldLOD::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_WORLD_LEVEL_DETAIL);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[17])));
    DrawSlider();
}


void DOWorldLOD::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[17])),1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[17]))); }


DOFullScreenAA::DOFullScreenAA(bool enabled) : FESliderWidget(enabled) {}


void DOFullScreenAA::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[22]=value;
    Update(data);
    Draw();
}


void DOFullScreenAA::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_FULL_SCREEN_ANTI_ALIASING);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[22])));
    DrawSlider();
}


void DOFullScreenAA::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[22])),1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[22]))); }


DOTextureFiltering::DOTextureFiltering(bool enabled) : FESliderWidget(enabled) {}


void DOTextureFiltering::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[26]=value;
    Update(data);
    Draw();
}


void DOTextureFiltering::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_TEXTURE_FILTERING);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[26])));
    DrawSlider();
}


void DOTextureFiltering::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[26])),1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[26]))); }


DOOverBright::DOOverBright(bool enabled) : FEToggleWidget(enabled) {}


void DOOverBright::Act(const char* parent_pkg , unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[19]=settings[19]==0;
    }
    Update(data);
    Draw();
}


void DOOverBright::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_OVER_BRIGHT);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[19]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}


DOVSync::DOVSync(bool enabled) : FEToggleWidget(enabled) {}


void DOVSync::Act(const char* parent_pkg , unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[29]=settings[29]==0;
    }
    Update(data);
    Draw();
}


void DOVSync::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_VSYNC);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[29]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}


DORoadReflectDetail::DORoadReflectDetail(bool enabled) : FESliderWidget(enabled) {}


void DORoadReflectDetail::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[9]=value;
    Update(data);
    Draw();
}


void DORoadReflectDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_ROAD_REFLECTION_DETAIL);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[9])));
    DrawSlider();
}


void DORoadReflectDetail::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[9])),1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[9]))); }


DORainEnable::DORainEnable(bool enabled) : FEToggleWidget(enabled) {}


void DORainEnable::Act(const char* parent_pkg , unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[24]=settings[24]==0;
    }
    Update(data);
    Draw();
}


void DORainEnable::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_RAIN_EFFECT);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[24]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}


DOVisualTreatment::DOVisualTreatment(bool enabled) : FEToggleWidget(enabled) {}


void DOVisualTreatment::Act(const char* parent_pkg , unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[30]=settings[30]==0;
    }
    Update(data);
    Draw();
}


void DOVisualTreatment::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_VISUAL_TREATMENT);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[30]?FE_TEXT_HIGH:FE_TEXT_LOW);
}


DOShadowDetail::DOShadowDetail(bool enabled) : FESliderWidget(enabled) {}


void DOShadowDetail::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[32]=value;
    Update(data);
    Draw();
}


void DOShadowDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SHADOW_DETAIL);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[32])));
    DrawSlider();
}


void DOShadowDetail::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[32])),1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[32]))); }



struct PcVideoSettings {
    unsigned int settingValues[33];
    PcVideoSettings();
    bool operator==(const PcVideoSettings& other) const;
};



PcVideoSettings::PcVideoSettings()
{
    settingValues[27]=0u;
    settingValues[2]=0u;
    settingValues[3]=0u;
    settingValues[4]=1u;
    settingValues[5]=0u;
    settingValues[8]=1u;
    settingValues[9]=0u;
    settingValues[15]=1u;
    settingValues[17]=0u;
    settingValues[18]=0u;
    settingValues[24]=1u;
    settingValues[11]=1u;
    settingValues[12]=0u;
    settingValues[13]=1u;
    settingValues[16]=0u;
    settingValues[19]=0u;
    settingValues[20]=0u;
    settingValues[21]=0u;
    settingValues[23]=1u;
    settingValues[22]=0u;
    settingValues[26]=0u;
    settingValues[10]=0u;
    settingValues[29]=0u;
    settingValues[0]=1u;
    settingValues[1]=132u;
    settingValues[28]=1u;
    settingValues[14]=1u;
    settingValues[25]=1u;
    settingValues[30]=0u;
    settingValues[31]=0u;
    settingValues[32]=0u;
}


bool PcVideoSettings::operator==(const PcVideoSettings& other) const
{ return std::memcmp(settingValues,other.settingValues,132)==0; }



void UIOptionsScreen::SetupVideo()
{
    FEngSetTextureHash(GetPackageName(),FE_KEY_OPTIONS_TEXTURE,FE_TEXTURE_OPTIONS_ICON_DISPLAY);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_VIDEO_UPPER);
    else
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_VIDEO_LOWER);
    if(!videoState_.videoSettingValues_) {
        void* storage=::operator new[](sizeof(PcVideoSettings));
        PcVideoSettings* settings=storage?::new (storage) PcVideoSettings:0;
        videoState_.videoSettingValues_=settings?settings->settingValues:0;
        std::memcpy(videoState_.videoSettingValues_,pcVideoSettingsWords,132);
        videoState_.videoResolution_=static_cast<unsigned int>(hardwarePerformanceLevel);
    }
    if(!originalVideoSettingValues_) {
        void* storage=::operator new[](sizeof(PcVideoSettings));
        PcVideoSettings* settings=storage?::new (storage) PcVideoSettings:0;
        originalVideoSettingValues_=settings?settings->settingValues:0;
        std::memcpy(originalVideoSettingValues_,pcVideoSettingsWords,132);
        originalVideoResolution_=static_cast<unsigned int>(hardwarePerformanceLevel);
    }
    FEString* description=FEngResolvePackageString(GetPackageName(),static_cast<int>(FE_KEY_OPTIONS_LABEL));
    if(!OriginalSpeakerState) {
        AddSliderOption(::new ("VOLevelOfDetail",0) VOLevelOfDetail(true),true);
        AddToggleOption(::new ("VOScreenResolution",0) VOScreenResolution(true),true);
        FEngAssignStringLanguage(description,FE_TEXT_ADVANCED);
    } else {
        AddToggleOption(::new ("VOScreenResolution",0) VOScreenResolution(true),true);
        AddSliderOption(::new ("DOFullScreenAA",0) DOFullScreenAA(static_cast<int>(pcMaximumVideoSettingsWords[22])>0),true);
        AddSliderOption(::new ("DOTextureFiltering",0) DOTextureFiltering(static_cast<int>(pcMaximumVideoSettingsWords[26])>0),true);
        AddToggleOption(::new ("DOVSync",0) DOVSync(true),true);
        AddSliderOption(::new ("DOWorldLOD",0) DOWorldLOD(static_cast<int>(pcMaximumVideoSettingsWords[17])>0),true);
        AddSliderOption(::new ("DORoadReflectDetail",0) DORoadReflectDetail(static_cast<int>(pcMaximumVideoSettingsWords[9])>0),true);
        AddSliderOption(::new ("DOShadowDetail",0) DOShadowDetail(static_cast<int>(pcMaximumVideoSettingsWords[32])>0),true);
        AddToggleOption(::new ("DOCarLOD",0) DOCarLOD(static_cast<int>(pcMaximumVideoSettingsWords[18])>0),true);
        AddToggleOption(::new ("DOCarReflectDetail",0) DOCarReflectDetail(static_cast<int>(pcMaximumVideoSettingsWords[2])>0),true);
        AddSliderOption(::new ("DOCarReflectRate",0) DOCarReflectRate(static_cast<int>(pcMaximumVideoSettingsWords[3])>0),true);
        AddToggleOption(::new ("DORainEnable",0) DORainEnable(static_cast<int>(pcMaximumVideoSettingsWords[24])>0),true);
        AddToggleOption(::new ("DOOverBright",0) DOOverBright(static_cast<int>(pcMaximumVideoSettingsWords[19])>0),true);
        AddToggleOption(::new ("DOVisualTreatment",0) DOVisualTreatment(static_cast<int>(pcMaximumVideoSettingsWords[30])>0),true);
        FEngAssignStringLanguage(description,FE_TEXT_BASIC);
    }
}

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};





int PcShowTimedChoiceDialog(const char* parent,const char* package,
    unsigned int first_text,unsigned int second_text,unsigned int first_message,
    unsigned int second_message,unsigned int cancel_message,int first_button,
    float seconds,unsigned int message_hash);

void UIOptionsScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FE_KEY_OPTIONS_PREVIOUS:
        std::memcpy(originalVideoSettingValues_,videoState_.videoSettingValues_,132);
        originalVideoResolution_=videoState_.videoResolution_;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        return;
    case FE_MSG_PAD_ACCEPT:
        if(FEDatabase->GetOptionsSettings()->CurrentCategory!=OC_VIDEO)return;
        if(OptionsDidNotChange()) {
            cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
            return;
        }
        ApplyVideoSettingsPC();
        PcShowTimedChoiceDialog(GetPackageName(),mCalledFromPauseMenu?"InGameDialog.fng":"Dialog.fng",
            FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_KEY_OPTIONS_PREVIOUS,FE_KEY_PC_REVERT_CHANGES,FE_KEY_PC_REVERT_CHANGES,1,10.0f,FE_TEXT_CONFIRM_TIMED_SETTINGS);
        return;
    case FE_KEY_ALERT:
        videoState_.videoSettingValues_[27]=0;
        if(static_cast<int>(videoState_.videoResolution_)>3)videoState_.videoSettingValues_[27]=1;
        cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_COMPLETE,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
        return;
    case FE_KEY_REVERT:
        RestoreOriginals();
        MemoryCard::GetInstance()->SetCardRemovedWithAutoSaveEnabled(false);
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        return;
    case FE_KEY_PC_REVERT_CHANGES:
        RestoreOriginals();
        cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_COMPLETE,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
        return;
    case FE_KEY_MEMORY_CARD_OPERATION_COMPLETE:
        if(FEDatabase->GetOptionsSettings()->CurrentCategory==OC_GAMEPLAY) {
            ClearWidgets();SetupGameplay();SetInitialOption(0);
        } else {
            for(int i=0;i<Options.CountElements();++i)
                static_cast<FEWidget*>(Options.GetNode(i))->Draw();
        }
        return;
    case FE_KEY_PAD_BACK:
        if(OptionsDidNotChange()) {
            cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
            return;
        }
        DialogInterface::ShowTwoButtons(GetPackageName(),mCalledFromPauseMenu?"InGameDialog.fng":"Dialog.fng",
            dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_KEY_REVERT,dialog_message_no,dialog_message_no,
            first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_DISCARD_CHANGES));
        return;
    case FE_KEY_OPTIONS_NEXT:
        OriginalSpeakerState=!OriginalSpeakerState;
        Setup();
        return;
    case FE_MSG_PAD_START:
        new EUnPause;
        return;
    case FE_MSG_PAD_BUTTON5:
        DialogInterface::ShowTwoButtons(GetPackageName(),mCalledFromPauseMenu?"InGameDialog.fng":"Dialog.fng",
            dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,
            first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_RESTORE_DEFAULTS));
        return;
    case FE_KEY_EXIT_COMPLETE:
        if(FEDatabase->GetOptionsSettings()->CurrentCategory==OC_VIDEO) {
            if(!OptionsDidNotChange())ApplyVideoSettingsPC();
        } else {
            bool dirty=FEDatabase->IsOptionsDirty() || !OptionsDidNotChange();
            FEDatabase->SetOptionsDirty(dirty);
        }
        if(mCalledFromPauseMenu)cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",1,0,false);
        else cFEng::Get()->QueuePackageSwitch(FEDatabase->IsOnlineMode()?"OL_MAIN.fng":"MainMenu_Sub.fng",0,0,false);
        if(FEDatabase->GetOptionsSettings()->CurrentCategory==OC_AUDIO)
            g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),-1.0f);
        return;
    case dialog_message_yes:
        if(!FEDatabase->GetGameplaySettings()->AutoSaveOn &&
            FEDatabase->GetOptionsSettings()->CurrentCategory==OC_GAMEPLAY && FEDatabase->bProfileLoaded) {
            const char* package=GetPackageName();
            MemcardEnter(package,package,FE_CARD_OPERATION_ENABLE_AUTO_SAVE,0,0,0,0);
        }
        RestoreDefaults();
        return;
    default:return;
    }
}






class PcParticleSystemToggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};


void PcParticleSystemToggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[15]=settings[15]==0;
    }
    Update(data);
    Draw();
}


void PcParticleSystemToggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_PARTICLE_SYSTEM);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[15]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}

class PcFogToggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};


void PcFogToggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[10]=settings[10]==0;
    }
    Update(data);
    Draw();
}


void PcFogToggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_FOG);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[10]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}

class PcCarShadowSlider : public FESliderWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};


void PcCarShadowSlider::Act(const char* parent_pkg ,unsigned int data)
{
    UpdateSlider(data);
    unsigned int carShadowLevel=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeVideoState_->videoSettingValues_[4]=carShadowLevel;
    Update(data);
    Draw();
}


void PcCarShadowSlider::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_SHADOW);
    SetValue(static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[4])));
    DrawSlider();
}


void PcCarShadowSlider::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,1.0f,static_cast<float>(static_cast<int>(activeVideoState_->videoSettingValues_[4]))); }

class PcCarLightingToggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};


void PcCarLightingToggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[6]=settings[6]==0;
    }
    Update(data);
    Draw();
}


void PcCarLightingToggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_LIGHTING);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[6]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}

class PcTimeOfDayToggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};


void PcTimeOfDayToggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned int* settings=activeVideoState_->videoSettingValues_;
        settings[25]=settings[25]==0;
    }
    Update(data);
    Draw();
}


void PcTimeOfDayToggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_TIME_DAY);
    FEngAssignStringLanguage(GetDataObject(),activeVideoState_->videoSettingValues_[25]?FE_TEXT_ON:FE_TEXT_OPTIONS_SCREEN_OFF);
}
