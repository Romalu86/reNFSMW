#include "../../../MemoryCard/MemoryCard.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../../Main/Event.h"
#include <cstdarg>
char* GetLocalizedString(unsigned int);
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
static PcOptionsVideoState* activeOptionsVideoWords_=0;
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
    ::operator delete(videoState_.videoWords_);
    videoState_.videoWords_ = 0;
    ::operator delete(originalVideoWords_);
    originalVideoWords_ = 0;
    activeOptionsVideoWords_->videoWords_ = 0;
}

void UIOptionsScreen::SetupAudio()
{
    FEngAssignTextureHash(GetPackageName(),0x08007B4Cu,0xF37AF144u);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xB1426DFAu);
    else
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x3932C2E4u);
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
    FEngAssignTextureHash(GetPackageName(),0x08007B4Cu,0x4DF98FB2u);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x3936D9F8u);
    else
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x01CCE8C2u);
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
    FEngAssignTextureHash(GetPackageName(),0x08007B4Cu,0xD708EFEFu);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xD9DC2F12u);
    else
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xC055165Fu);
    FEngApplyScript(GetPackageName(),0x8A41F5B9u,0x5079C8F8u,true);
    FEngSetLanguageHash(GetPackageName(),0x53BF826Du,0x7B070984u + (PlayerToEdit != 0));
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

// PC 005102E0 | PS2 GetPlayerToEditForOptions__Fv
int GetPlayerToEditForOptions()
{ return UIOptionsScreen::PlayerToEdit; }

// PC 005102F0 | PS2 SetPlayerToEditForOptions__Fi
void SetPlayerToEditForOptions(int player)
{ UIOptionsScreen::PlayerToEdit=player; }


UIOptionsScreen::UIOptionsScreen(ScreenConstructorData* data):UIWidgetMenu(data)
{
    mCalledFromPauseMenu=data->Arg!=0;
    videoState_.videoWords_=0;
    NeedsColorCal=false;
    OriginalAudioSettings=0;OriginalVideoSettings=0;
    OriginalGameplaySettings=0;OriginalPlayerSettings=0;OriginalOnlineSettings=0;
    activeOptionsVideoWords_=&videoState_;
    OriginalSpeakerState=false;originalVideoWords_=0;
    iMaxWidgetsOnScreen=mCalledFromPauseMenu?10:9;
    if(FEDatabase->GetOptionsSettings()->CurrentCategory==OC_PLAYER && Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN) {
        cFEng::Get()->SendPackageNotification(0x7DB7B6D7u,GetPackageName(),0);
        unsigned int language=0x7B070984u+(PlayerToEdit!=0);
        FEngSetLanguageHash(GetPackageName(),0x53BF826Du,language);
    }
    Setup();
}


void UIOptionsScreen::Setup()
{
    ClearWidgets();NeedsColorCal=false;
    mInitialAutoSaveValue=FEDatabase->GetGameplaySettings()->AutoSaveOn;
    FEngSetInvisible(GetPackageName(),0xE54C30BEu);
    FEngSetInvisible(GetPackageName(),0x8E1BEA84u);
    FEngSetInvisible(GetPackageName(),0x608BB8C8u);
    FEngSetInvisible(GetPackageName(),0x444969FDu);
    FEngSetInvisible(GetPackageName(),0x444969FEu);
    switch(FEDatabase->GetOptionsSettings()->CurrentCategory) {
    case OC_AUDIO:SetupAudio();break;
    case OC_VIDEO:SetupVideo();break;
    case OC_GAMEPLAY:SetupGameplay();break;
    case OC_PLAYER:
        SetupPlayer();FEngSetVisible(GetPackageName(),0x444969FDu);
        FEngSetVisible(GetPackageName(),0x444969FEu);break;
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
        for(unsigned int i=0;i<33;++i) if(originalVideoWords_[i]!=videoState_.videoWords_[i]) return false;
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
        unsigned int language=0x7B070984u+(PlayerToEdit!=0);
        FEngSetLanguageHash(GetPackageName(),0x53BF826Du,language);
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
// Actual PC native storage and call boundaries. No new storage initializer.
extern unsigned int pcVideoSettingsWords[33];
extern int hardwarePerformanceLevel;
extern unsigned int pcMaximumVideoSettingsWords[33]; // actual shared limits block00901838
extern bool resetGraphicsPresentation;
static void ApplySelectedGraphicsPreset()
{
    ApplyPerformanceGraphicsSettings();
    if(graphicsAdapterIdentifier.VendorId==0x1002u && IsWindows9x())
        pcVideoSettingsWords[22]=0;
    ClampGraphicsSettings();
}

void UIOptionsScreen::ApplyVideoSettingsPC()
{
    std::memcpy(pcVideoSettingsWords,videoState_.videoWords_,132);
    if(!OriginalSpeakerState) {
        if(videoState_.videoResolution_!=originalVideoResolution_) {
            hardwarePerformanceLevel=static_cast<int>(videoState_.videoResolution_);
            ApplySelectedGraphicsPreset();
        }
        pcVideoSettingsWords[27]=videoState_.videoWords_[27];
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
        std::memcpy(videoState_.videoWords_,originalVideoWords_,132);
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
        std::memcpy(videoState_.videoWords_,pcVideoSettingsWords,132);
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
        FEngSetLanguageHash(GetPackageName(),0x42ADB44C,0x966C856Du);
    else
        FEngSetLanguageHash(GetPackageName(),0x42ADB44C,0xE463B5F7u);
    // The four original reference arguments are completely unread in native
    // OOBadConnectionWarning ctor51AB50; their erased source expressions are unknown.
    bVector2 ignored_geometry(0.0f, 0.0f);
    AddToggleOption(::new ("OOBadConnectionWarning",0) OOBadConnectionWarning(ignored_geometry,ignored_geometry,ignored_geometry,ignored_geometry,true),true);
    FEngSetLanguageHash(GetPackageName(),0x42ADB44C,0x22B1C2E6);
    OriginalOnlineSettings=::new ("OnlineSettings",0) cOnlineSettings();
    std::memcpy(OriginalOnlineSettings,FEDatabase->GetOnlineSettings(),256);
}

// R25: PC video controls. Native exception strings identify the class labels;
// exact historical C++ owner/spelling remains provisional in the journal.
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
static_assert(sizeof(PcOptionsVideoState)==8,"native PC options state");
static_assert(sizeof(VOScreenResolution)==92,"native PC video widget");
static_assert(sizeof(VOLevelOfDetail)==156,"native PC video widget");
static_assert(sizeof(DOCarReflectRate)==156,"native PC video widget");
static_assert(sizeof(DOCarReflectDetail)==92,"native PC video widget");
static_assert(sizeof(DOCarLOD)==92,"native PC video widget");
static_assert(sizeof(DOWorldLOD)==156,"native PC video widget");
static_assert(sizeof(DOFullScreenAA)==156,"native PC video widget");
static_assert(sizeof(DOTextureFiltering)==156,"native PC video widget");
static_assert(sizeof(DOOverBright)==92,"native PC video widget");
static_assert(sizeof(DOVSync)==92,"native PC video widget");
static_assert(sizeof(DORoadReflectDetail)==156,"native PC video widget");
static_assert(sizeof(DORainEnable)==92,"native PC video widget");
static_assert(sizeof(DOVisualTreatment)==92,"native PC video widget");
static_assert(sizeof(DOShadowDetail)==156,"native PC video widget");
#endif

// PC 0051A7D0
VOScreenResolution::VOScreenResolution(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050F970
void VOScreenResolution::Act(const char* parent_pkg , unsigned int data)
{
    unsigned int* settings=activeOptionsVideoWords_->videoWords_;
    int index=static_cast<int>(settings[27]);
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        int direction;
        if (data == 0x9120409Eu) direction = -1;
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

// PC 0051B7A0
void VOScreenResolution::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xC96D57C9u);
    unsigned int hash=0;
    switch(activeOptionsVideoWords_->videoWords_[27]) {
    case 0:hash=0xDCCBD59Eu;break;
    case 1:hash=0x6D6BB416u;break;
    case 2:hash=0xA7470774u;break;
    case 3:hash=0x4EF21B32u;break;
    case 4:hash=0x2D31055Au;break;
    case 5:hash=0x76667B12u;break;
    default:break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0051A7F0
VOLevelOfDetail::VOLevelOfDetail(bool enabled) : FESliderWidget(enabled) {}

// PC 0051B870
void VOLevelOfDetail::Act(const char* parent_pkg, unsigned int data)
{
    UpdateSlider(data);
    float value=GetValue();
    PcOptionsVideoState* settings=activeOptionsVideoWords_;
    unsigned int previous=settings->videoResolution_;
    settings->videoResolution_=static_cast<unsigned int>(static_cast<long long>(value));
    Update(data);
    if(previous!=activeOptionsVideoWords_->videoResolution_)
        cFEng::Get()->SendGameNotification(0x026DED57u,parent_pkg,0xFFu);
}

// PC 0051B8E0
void VOLevelOfDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x05A66554u);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoResolution_)));
    DrawSlider();
}

// PC 0050F9E0
void VOLevelOfDetail::SetInitialValues()
{ SetSliderValues(1.0f,5.0f,1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoResolution_))); }

// PC 0051A810
DOCarReflectRate::DOCarReflectRate(bool enabled) : FESliderWidget(enabled) {}

// PC 0050FB40
void DOCarReflectRate::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[2]=value;
    Update(data);
    Draw();
}

// PC 0051BA90
void DOCarReflectRate::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xF2E2D84Au);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[2])));
    DrawSlider();
}

// PC 0050FB80
void DOCarReflectRate::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[2])),1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[2]))); }

// PC 0051A830
DOCarReflectDetail::DOCarReflectDetail(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050FAF0
void DOCarReflectDetail::Act(const char* parent_pkg , unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[3]=settings[3]==0;
    }
    Update(data);
    Draw();
}

// PC 0051BA00
void DOCarReflectDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xBDE7DACFu);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[3]?0xCE32B239u:0xF6BBC9ABu);
}

// PC 0051A850
DOCarLOD::DOCarLOD(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050FBB0
void DOCarLOD::Act(const char* parent_pkg , unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[18]=settings[18]==0;
    }
    Update(data);
    Draw();
}

// PC 0051BAF0
void DOCarLOD::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x5F560D76u);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[18]?0xCE32B239u:0xF6BBC9ABu);
}

// PC 0051A870
DOWorldLOD::DOWorldLOD(bool enabled) : FESliderWidget(enabled) {}

// PC 0050FDB0
void DOWorldLOD::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[17]=value;
    Update(data);
    Draw();
}

// PC 0051BE20
void DOWorldLOD::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xA271A8E9u);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[17])));
    DrawSlider();
}

// PC 0050FDF0
void DOWorldLOD::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[17])),1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[17]))); }

// PC 0051A890
DOFullScreenAA::DOFullScreenAA(bool enabled) : FESliderWidget(enabled) {}

// PC 0050FA10
void DOFullScreenAA::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[22]=value;
    Update(data);
    Draw();
}

// PC 0051B940
void DOFullScreenAA::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xE7A04885u);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[22])));
    DrawSlider();
}

// PC 0050FA50
void DOFullScreenAA::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[22])),1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[22]))); }

// PC 0051A8B0
DOTextureFiltering::DOTextureFiltering(bool enabled) : FESliderWidget(enabled) {}

// PC 0050FA80
void DOTextureFiltering::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[26]=value;
    Update(data);
    Draw();
}

// PC 0051B9A0
void DOTextureFiltering::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xFD068897u);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[26])));
    DrawSlider();
}

// PC 0050FAC0
void DOTextureFiltering::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[26])),1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[26]))); }

// PC 0051A8D0
DOOverBright::DOOverBright(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050FCA0
void DOOverBright::Act(const char* parent_pkg , unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[19]=settings[19]==0;
    }
    Update(data);
    Draw();
}

// PC 0051BCA0
void DOOverBright::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x70A7555Eu);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[19]?0x16FDEF36u:0xF6BBD534u);
}

// PC 0051A8F0
DOVSync::DOVSync(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050FCF0
void DOVSync::Act(const char* parent_pkg , unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[29]=settings[29]==0;
    }
    Update(data);
    Draw();
}

// PC 0051BD30
void DOVSync::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x6CEB9CB6u);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[29]?0x16FDEF36u:0xF6BBD534u);
}

// PC 0051A910
DORoadReflectDetail::DORoadReflectDetail(bool enabled) : FESliderWidget(enabled) {}

// PC 0050FF60
void DORoadReflectDetail::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[9]=value;
    Update(data);
    Draw();
}

// PC 0051C0C0
void DORoadReflectDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x9032DF3Fu);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[9])));
    DrawSlider();
}

// PC 0050FFA0
void DORoadReflectDetail::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[9])),1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[9]))); }

// PC 0051A930
DORainEnable::DORainEnable(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050FE70
void DORainEnable::Act(const char* parent_pkg , unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[24]=settings[24]==0;
    }
    Update(data);
    Draw();
}

// PC 0051BF10
void DORainEnable::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xD41A8B13u);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[24]?0x16FDEF36u:0xF6BBD534u);
}

// PC 0051A950
DOVisualTreatment::DOVisualTreatment(bool enabled) : FEToggleWidget(enabled) {}

// PC 0050FF10
void DOVisualTreatment::Act(const char* parent_pkg , unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[30]=settings[30]==0;
    }
    Update(data);
    Draw();
}

// PC 0051C030
void DOVisualTreatment::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x1DE776AAu);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[30]?0xCE32B239u:0xF6BBC9ABu);
}

// PC 0051A970
DOShadowDetail::DOShadowDetail(bool enabled) : FESliderWidget(enabled) {}

// PC 0050FFD0
void DOShadowDetail::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[32]=value;
    Update(data);
    Draw();
}

// PC 0051C120
void DOShadowDetail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x1052ED5Bu);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[32])));
    DrawSlider();
}

// PC 00510010
void DOShadowDetail::SetInitialValues()
{ SetSliderValues(0.0f,static_cast<float>(static_cast<int>(pcMaximumVideoSettingsWords[32])),1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[32]))); }

// PC-only concrete132-byte configuration, all storage observed by native block
// copy/equality. Constructor intentionally leaves two native DWORDs untouched.
struct PcVideoSettings {
    unsigned int words[33];
    PcVideoSettings();
    bool operator==(const PcVideoSettings& other) const;
};
static_assert(sizeof(PcVideoSettings)==132,"native PC video settings");

// PC0050EFB0
PcVideoSettings::PcVideoSettings()
{
    words[27]=0u;
    words[2]=0u;
    words[3]=0u;
    words[4]=1u;
    words[5]=0u;
    words[8]=1u;
    words[9]=0u;
    words[15]=1u;
    words[17]=0u;
    words[18]=0u;
    words[24]=1u;
    words[11]=1u;
    words[12]=0u;
    words[13]=1u;
    words[16]=0u;
    words[19]=0u;
    words[20]=0u;
    words[21]=0u;
    words[23]=1u;
    words[22]=0u;
    words[26]=0u;
    words[10]=0u;
    words[29]=0u;
    words[0]=1u;
    words[1]=132u;
    words[28]=1u;
    words[14]=1u;
    words[25]=1u;
    words[30]=0u;
    words[31]=0u;
    words[32]=0u;
}

// PC0050F020
bool PcVideoSettings::operator==(const PcVideoSettings& other) const
{ return std::memcmp(words,other.words,132)==0; }


// PC005295F0; original SetupVideo owner independent of the PC-only child types.
void UIOptionsScreen::SetupVideo()
{
    FEngSetTextureHash(GetPackageName(),0x08007B4Cu,0x8A006328u);
    if (mCalledFromPauseMenu)
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xD94EA03Fu);
    else
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x48478029u);
    if(!videoState_.videoWords_) {
        void* storage=::operator new[](sizeof(PcVideoSettings));
        PcVideoSettings* settings=storage?::new (storage) PcVideoSettings:0;
        videoState_.videoWords_=settings?settings->words:0;
        std::memcpy(videoState_.videoWords_,pcVideoSettingsWords,132);
        videoState_.videoResolution_=static_cast<unsigned int>(hardwarePerformanceLevel);
    }
    if(!originalVideoWords_) {
        void* storage=::operator new[](sizeof(PcVideoSettings));
        PcVideoSettings* settings=storage?::new (storage) PcVideoSettings:0;
        originalVideoWords_=settings?settings->words:0;
        std::memcpy(originalVideoWords_,pcVideoSettingsWords,132);
        originalVideoResolution_=static_cast<unsigned int>(hardwarePerformanceLevel);
    }
    FEString* description=FEngResolvePackageString(GetPackageName(),static_cast<int>(0xCE757C8Au));
    if(!OriginalSpeakerState) {
        AddSliderOption(::new ("VOLevelOfDetail",0) VOLevelOfDetail(true),true);
        AddToggleOption(::new ("VOScreenResolution",0) VOScreenResolution(true),true);
        FEngAssignStringLanguage(description,0x1459065Cu);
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
        FEngAssignStringLanguage(description,0x9C88B5C8u);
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



// Actual native598C90 cdecl boundary. Fixed ten arguments, no varargs;
// source name and owner are provisional. Body is not claimed here.
int PcShowTimedChoiceDialog(const char* parent,const char* package,
    unsigned int first_text,unsigned int second_text,unsigned int first_message,
    unsigned int second_message,unsigned int cancel_message,int first_button,
    float seconds,unsigned int message_hash);

void UIOptionsScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case 0x4D0D83B9u:
        std::memcpy(originalVideoWords_,videoState_.videoWords_,132);
        originalVideoResolution_=videoState_.videoResolution_;
        cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
        return;
    case 0x406415E3u:
        if(FEDatabase->GetOptionsSettings()->CurrentCategory!=OC_VIDEO)return;
        if(OptionsDidNotChange()) {
            cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
            return;
        }
        ApplyVideoSettingsPC();
        PcShowTimedChoiceDialog(GetPackageName(),mCalledFromPauseMenu?"InGameDialog.fng":"Dialog.fng",
            0x70E01038u,0x417B25E4u,0x4D0D83B9u,0x85347AE1u,0x85347AE1u,1,10.0f,0x07770CE7u);
        return;
    case 0x026DED57u:
        videoState_.videoWords_[27]=0;
        if(static_cast<int>(videoState_.videoResolution_)>3)videoState_.videoWords_[27]=1;
        cFEng::Get()->SendGameNotification(0x7E998E5Eu,GetPackageName(),0xFFu);
        return;
    case 0x775DBA97u:
        RestoreOriginals();
        MemoryCard::GetInstance()->SetCardRemovedWithAutoSaveEnabled(false);
        cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
        return;
    case 0x85347AE1u:
        RestoreOriginals();
        cFEng::Get()->SendGameNotification(0x7E998E5Eu,GetPackageName(),0xFFu);
        return;
    case 0x7E998E5Eu:
        if(FEDatabase->GetOptionsSettings()->CurrentCategory==OC_GAMEPLAY) {
            ClearWidgets();SetupGameplay();SetInitialOption(0);
        } else {
            for(int i=0;i<Options.CountElements();++i)
                static_cast<FEWidget*>(Options.GetNode(i))->Draw();
        }
        return;
    case 0x911AB364u:
        if(OptionsDidNotChange()) {
            cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
            return;
        }
        DialogInterface::ShowTwoButtons(GetPackageName(),mCalledFromPauseMenu?"InGameDialog.fng":"Dialog.fng",
            dialog_alert,0x70E01038u,0x417B25E4u,0x775DBA97u,0x34DC1BCFu,0x34DC1BCFu,
            first_dialog_button2,GetLocalizedString(0xE9CB802Fu));
        return;
    case 0x9CDD83CAu:
        OriginalSpeakerState=!OriginalSpeakerState;
        Setup();
        return;
    case 0xB5AF2461u:
        new EUnPause;
        return;
    case 0xC519BFC4u:
        DialogInterface::ShowTwoButtons(GetPackageName(),mCalledFromPauseMenu?"InGameDialog.fng":"Dialog.fng",
            dialog_alert,0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,
            first_dialog_button2,GetLocalizedString(0x8AEF5AE8u));
        return;
    case 0xE1FDE1D1u:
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
    case 0xD05FC3A3u:
        if(!FEDatabase->GetGameplaySettings()->AutoSaveOn &&
            FEDatabase->GetOptionsSettings()->CurrentCategory==OC_GAMEPLAY && FEDatabase->bProfileLoaded) {
            const char* package=GetPackageName();
            MemcardEnter(package,package,0xA1u,0,0,0,0);
        }
        RestoreDefaults();
        return;
    default:return;
    }
}

// R25 provisional receiver prefixes for otherwise unbound native video methods.
// These types express the observed widget base only. No constructor/factory,
// allocation, complete native size, original class identity or vtable owner is
// asserted. They must not be instantiated until the remaining identity is known.

class PcVideoSetting15Toggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};

// PC0050FC00
void PcVideoSetting15Toggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[15]=settings[15]==0;
    }
    Update(data);
    Draw();
}

// PC0051BB80
void PcVideoSetting15Toggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x57F813F7u);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[15]?0x16FDEF36u:0xF6BBD534u);
}

class PcVideoSetting10Toggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};

// PC0050FC50
void PcVideoSetting10Toggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[10]=settings[10]==0;
    }
    Update(data);
    Draw();
}

// PC0051BC10
void PcVideoSetting10Toggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xDBA9707Fu);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[10]?0x16FDEF36u:0xF6BBD534u);
}

class PcVideoSetting4Slider : public FESliderWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
    void SetInitialValues() ;
};

// PC0050FD40
void PcVideoSetting4Slider::Act(const char* parent_pkg ,unsigned int data)
{
    UpdateSlider(data);
    unsigned int value=static_cast<unsigned int>(static_cast<long long>(GetValue()));
    activeOptionsVideoWords_->videoWords_[4]=value;
    Update(data);
    Draw();
}

// PC0051BDC0
void PcVideoSetting4Slider::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x18EEBC5Eu);
    SetValue(static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[4])));
    DrawSlider();
}

// PC0050FD80
void PcVideoSetting4Slider::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,1.0f,static_cast<float>(static_cast<int>(activeOptionsVideoWords_->videoWords_[4]))); }

class PcVideoSetting6Toggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};

// PC0050FE20
void PcVideoSetting6Toggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[6]=settings[6]==0;
    }
    Update(data);
    Draw();
}

// PC0051BE80
void PcVideoSetting6Toggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x608B9DD6u);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[6]?0x16FDEF36u:0xF6BBD534u);
}

class PcVideoSetting25Toggle : public FEToggleWidget {
public:
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
};

// PC0050FEC0
void PcVideoSetting25Toggle::Act(const char* parent_pkg ,unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned int* settings=activeOptionsVideoWords_->videoWords_;
        settings[25]=settings[25]==0;
    }
    Update(data);
    Draw();
}

// PC0051BFA0
void PcVideoSetting25Toggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x999D1383u);
    FEngAssignStringLanguage(GetDataObject(),activeOptionsVideoWords_->videoWords_[25]?0x16FDEF36u:0xF6BBD534u);
}
