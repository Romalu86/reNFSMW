#pragma once
#include "../../common/feUIWidgetMenu.hpp"

class AudioSettings;
class VideoSettings;
class GameplaySettings;
class PlayerSettings;
class cOnlineSettings;

struct PcOptionsVideoState {
    unsigned int* videoSettingValues_;
    unsigned int videoResolution_;
};

class UIOptionsScreen : public UIWidgetMenu {
public:
    static int PlayerToEdit;
    static bool mTempAppearOffline;
    UIOptionsScreen(ScreenConstructorData* sd); ~UIOptionsScreen() ;
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
private:
    void Setup() ; void SetupAudio(); void SetupVideo();
    void SetupGameplay(); void SetupPlayer(); void SetupOnline();
    void RestoreDefaults(); void RestoreOriginals(); bool OptionsDidNotChange();
    void ApplyVideoSettingsPC();
    void TogglePlayer(bool revert_changes); bool ShouldShowAutoSave(); void UpdateOnlineVoipOptions();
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
    unsigned int* originalVideoSettingValues_;
    unsigned int originalVideoResolution_;
    bool OriginalSpeakerState;
};

#include "../../common/FEIconScrollerMenu.hpp"
class UIOptionsMain : public IconScrollerMenu {
public:
    UIOptionsMain(ScreenConstructorData* sd); ~UIOptionsMain() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    void Setup() ; void ExitOptions(const char* nextPackage);
    bool mCalledFromPauseMenu;
};
int GetPlayerToEditForOptions();
void SetPlayerToEditForOptions(int player);

inline UIOptionsMain::~UIOptionsMain()
{}
