#pragma once
#include "../../common/feUIWidgetMenu.hpp"

class AudioSettings;
class VideoSettings;
class GameplaySettings;
class PlayerSettings;
class cOnlineSettings;

struct PcOptionsVideoState {
    unsigned int* videoWords_;
    unsigned int videoResolution_;
};

class UIOptionsScreen : public UIWidgetMenu {
public:
    static int PlayerToEdit;
    static bool mTempAppearOffline;
    UIOptionsScreen(ScreenConstructorData*); ~UIOptionsScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup() ; void SetupAudio(); void SetupVideo();
    void SetupGameplay(); void SetupPlayer(); void SetupOnline();
    void RestoreDefaults(); void RestoreOriginals(); bool OptionsDidNotChange();
    void ApplyVideoSettingsPC();
    void TogglePlayer(bool); bool ShouldShowAutoSave(); void UpdateOnlineVoipOptions();
    void SetupDebug(); void SetupDebugAI(); void SetupDebugPhysics();
    void SetupDebugOnline(); void SetupDebugRendering();
    bool mCalledFromPauseMenu,NeedsColorCal,mInitialAutoSaveValue;
    FEToggleWidget* speakeroption;
    FESliderWidget* volumeoption;
    AudioSettings* OriginalAudioSettings;
    VideoSettings* OriginalVideoSettings;
    GameplaySettings* OriginalGameplaySettings;
    PlayerSettings* OriginalPlayerSettings;
    cOnlineSettings* OriginalOnlineSettings;
    PcOptionsVideoState videoState_;
    unsigned int* originalVideoWords_;
    unsigned int originalVideoResolution_;
    bool OriginalSpeakerState;
};

#include "../../common/FEIconScrollerMenu.hpp"
class UIOptionsMain : public IconScrollerMenu {
public:
    UIOptionsMain(ScreenConstructorData*); ~UIOptionsMain() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup() ; void ExitOptions(const char*);
    bool mCalledFromPauseMenu;
};
int GetPlayerToEditForOptions();
void SetPlayerToEditForOptions(int player);

// PC 00545300 | PS2 _$_13UIOptionsMain
inline UIOptionsMain::~UIOptionsMain()
{}
