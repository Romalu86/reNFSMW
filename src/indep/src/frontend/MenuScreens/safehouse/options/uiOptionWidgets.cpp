#include "../../../../Identifiers/Menus.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "uiOptionsMain.hpp"
#include <cmath>
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../database/FEDatabase.hpp"
#include "uiOptionWidgets.hpp"

void OMAudio::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_AUDIO; }

void OMVideo::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_VIDEO; }

void OMGameplay::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_GAMEPLAY; }

void OMPlayer::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_PLAYER; }

void OMController::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_CONTROLS; }

void OMEATrax::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_EATRAX; }

void OMOnline::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_ONLINE; }

void OMTrailers::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_TRAILERS; }

void OMCredits::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_CREDITS; }

void AOMasterVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->MasterVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOMasterVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_MASTER_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->MasterVol); DrawSlider();
}

void AOMasterVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->MasterVol); }

void AOSFXMasterVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->SoundEffectsVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOSFXMasterVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SOUND_EFFECTS_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->SoundEffectsVol); DrawSlider();
}

void AOSFXMasterVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->SoundEffectsVol); }

void AOCarVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->CarVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOCarVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->CarVol); DrawSlider();
}

void AOCarVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->CarVol); }

void AOEngineVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->EngineVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOEngineVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_ENGINE_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->EngineVol); DrawSlider();
}

void AOEngineVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->EngineVol); }

void AOSpeechVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->SpeechVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOSpeechVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SPEECH_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->SpeechVol); DrawSlider();
}

void AOSpeechVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->SpeechVol); }

void AOFEMusicVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); float menuMusicVolume=GetValue();
    if (std::fabs(-menuMusicVolume)<=0.001f) menuMusicVolume=0.0f;
    FEDatabase->GetAudioSettings()->FEMusicVol=menuMusicVolume;
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOFEMusicVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_MENU_MUSIC_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->FEMusicVol); DrawSlider();
}

void AOFEMusicVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->FEMusicVol); }

void AOIGMusicVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->IGMusicVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

void AOIGMusicVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_GAME_MUSIC_VOLUME);
    SetValue(FEDatabase->GetAudioSettings()->IGMusicVol); DrawSlider();
}

void AOIGMusicVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->IGMusicVol); }

void AOInteractiveMusicMode::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetAudioSettings()->InteractiveMusicMode=!FEDatabase->GetAudioSettings()->InteractiveMusicMode;
    }
    Update(data); Draw();
}

void AOInteractiveMusicMode::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_INTERACTIVE_MUSIC);
    unsigned int hash=FEDatabase->GetAudioSettings()->InteractiveMusicMode ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void AOEATraxMusicMode::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetAudioSettings()->EATraxMode=!FEDatabase->GetAudioSettings()->EATraxMode;
    }
    Update(data); Draw();
}

void AOEATraxMusicMode::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_EA_TRAX);
    unsigned int hash=FEDatabase->GetAudioSettings()->EATraxMode ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void VOWideScreen::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==FE_MSG_PAD_LEFT || msg==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetVideoSettings()->WideScreen = !FEDatabase->GetVideoSettings()->WideScreen;
    }
    Update(msg); Draw();
}

void VOWideScreen::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_WIDESCREEN);
    unsigned int hash=FEDatabase->GetVideoSettings()->WideScreen ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void GODamage::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==FE_MSG_PAD_LEFT || msg==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetGameplaySettings()->Damage = !FEDatabase->GetGameplaySettings()->Damage;
    }
    Update(msg); Draw();
}

void GODamage::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAR_DAMAGE);
    unsigned int hash=FEDatabase->GetGameplaySettings()->Damage ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void GOJumpCams::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==FE_MSG_PAD_LEFT || msg==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetGameplaySettings()->JumpCam = !FEDatabase->GetGameplaySettings()->JumpCam;
    }
    Update(msg); Draw();
}

void GOJumpCams::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_GAME_MOMENT_CAMERA);
    unsigned int hash=FEDatabase->GetGameplaySettings()->JumpCam ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void GORearview::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==FE_MSG_PAD_LEFT || msg==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetGameplaySettings()->RearviewOn = !FEDatabase->GetGameplaySettings()->RearviewOn;
    }
    Update(msg); Draw();
}

void GORearview::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_REARVIEW_MIRROR);
    unsigned int hash=FEDatabase->GetGameplaySettings()->RearviewOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void AOAudioMode::Act(const char* parent_pkg , unsigned int data)
{
    int mode=FEDatabase->GetAudioSettings()->AudioMode;
    if (data==FE_MSG_PAD_LEFT) { if (--mode<0) mode=1; }
    else if (data==FE_MSG_PAD_RIGHT) { if (++mode>1) mode=0; }
    FEDatabase->GetAudioSettings()->AudioMode=mode; Update(data); Draw();
}

void AOAudioMode::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_AUDIO_MODE);
    unsigned int hash=0;
    switch (FEDatabase->GetAudioSettings()->AudioMode) { case 0: hash=FE_TEXT_MONO; break; case 1: hash=FE_TEXT_STEREO; break; }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void GOSpeedoUnits::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        if (FEDatabase->GetGameplaySettings()->SpeedoUnits==0) FEDatabase->GetGameplaySettings()->SpeedoUnits=1;
        else if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) FEDatabase->GetGameplaySettings()->SpeedoUnits=0;
    }
    Update(data); Draw();
}

void GOSpeedoUnits::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_UNITS);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetGameplaySettings()->SpeedoUnits ? FE_TEXT_METRIC : FE_TEXT_IMPERIAL);
}

void GORacingMiniMap::Act(const char* parent_pkg , unsigned int data)
{
    int mode=FEDatabase->GetGameplaySettings()->RacingMiniMapMode;
    if (data==FE_MSG_PAD_LEFT) { if (--mode<0) mode=2; }
    else if (data==FE_MSG_PAD_RIGHT) { if (++mode>2) mode=0; }
    FEDatabase->GetGameplaySettings()->RacingMiniMapMode=static_cast<unsigned char>(mode); Update(data); Draw();
}

void GORacingMiniMap::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_RACE_MAP_MODE); unsigned int hash=0;
    switch (FEDatabase->GetGameplaySettings()->RacingMiniMapMode) {
    case 0: hash=FE_TEXT_STATIC; break; case 1: hash=FE_TEXT_ROTATE; break; case 2: hash=FE_KEY_COMMON_OFF; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void GOExploringMiniMap::Act(const char* parent_pkg , unsigned int data)
{
    int mode=FEDatabase->GetGameplaySettings()->ExploringMiniMapMode;
    if (data==FE_MSG_PAD_LEFT) { if (--mode<0) mode=2; }
    else if (data==FE_MSG_PAD_RIGHT) { if (++mode>2) mode=0; }
    FEDatabase->GetGameplaySettings()->ExploringMiniMapMode=static_cast<unsigned char>(mode); Update(data); Draw();
}

void GOExploringMiniMap::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_FREE_ROAM_MAP_MODE); unsigned int hash=0;
    switch (FEDatabase->GetGameplaySettings()->ExploringMiniMapMode) {
    case 0: hash=FE_TEXT_STATIC; break; case 1: hash=FE_TEXT_ROTATE; break; case 2: hash=FE_KEY_COMMON_OFF; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void GOAutoSave::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_AUTOSAVE);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetGameplaySettings()->AutoSaveOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void VOScreenPosHoriz::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetVideoSettings()->ScreenOffsetX=GetValue();
    Update(data); Draw();
}

void VOScreenPosHoriz::SetInitialValues()
{ SetSliderValues(-15.0f,15.0f,1.0f,FEDatabase->GetVideoSettings()->ScreenOffsetX); }

void VOScreenPosHoriz::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SCREEN_X);
    SetValue(FEDatabase->GetVideoSettings()->ScreenOffsetX); DrawSlider();
}

void VOScreenPosVert::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetVideoSettings()->ScreenOffsetY=GetValue();
    Update(data); Draw();
}

void VOScreenPosVert::SetInitialValues()
{ SetSliderValues(-15.0f,15.0f,1.0f,FEDatabase->GetVideoSettings()->ScreenOffsetY); }

void VOScreenPosVert::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SCREEN_Y);
    SetValue(FEDatabase->GetVideoSettings()->ScreenOffsetY); DrawSlider();
}

void VOScreenScale::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetVideoSettings()->FEScale=GetValue();
    Update(data); Draw();
}

void VOScreenScale::SetInitialValues()
{ SetSliderValues(1.0f,1.125f,0.0125f,FEDatabase->GetVideoSettings()->FEScale); }

void VOScreenScale::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SCREEN_SIZE);
    SetValue(FEDatabase->GetVideoSettings()->FEScale); DrawSlider();
}

void VOTimeOfDay::Draw()
{ FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_TIME_DAY); DrawSlider(); }

void GOAutoSave::Act(const char* parent_pkg, unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        FEDatabase->GetGameplaySettings()->AutoSaveOn=!FEDatabase->GetGameplaySettings()->AutoSaveOn;
        if (FEDatabase->GetGameplaySettings()->AutoSaveOn)
            MemcardEnter(parent_pkg,parent_pkg,FE_CARD_OPERATION_ENABLE_AUTO_SAVE,0,0,0u,0u);
    }
    Update(data); Draw();
}

void POTransPrompt::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->TransmissionPromptOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

void POTransPrompt::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_PROMPT_TRANSMISSION);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->TransmissionPromptOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void POGauges::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        PlayerSettings* settings=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit);
        settings->GaugesOn=!settings->GaugesOn;
    }
    Update(data); Draw();
}

void POGauges::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_GAUGES);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->GaugesOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void POPosition::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->PositionOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

void POPosition::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_RACE_INFORMATION);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->PositionOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void POLapInfo::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LapInfoOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

void POLapInfo::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_LAP_INFO);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LapInfoOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void POScore::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->ScoreOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

void POScore::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SCORE);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->ScoreOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void POLeaderBoard::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LeaderboardOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

void POLeaderBoard::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_LEADERBOARD);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LeaderboardOn ? FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF);
}

void POTransmission::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned char& setting=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Transmission;
        int mode=setting;
        if (mode==0) mode=1;
        else if (mode==1) mode=0;
        setting=static_cast<unsigned char>(mode);
    }
    Update(data); Draw();
}

void POTransmission::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_OPTION_WIDGETS_TRANSMISSION); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Transmission) {
    case 0: hash=FE_KEY_COMMON_AUTO; break; case 1: hash=FE_KEY_COMMON_MANUAL; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void POHandling::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned char& setting=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Handling;
        int mode=setting;
        if (mode==0) mode=1;
        else if (mode==1) mode=0;
        setting=static_cast<unsigned char>(mode);
    }
    Update(data); Draw();
}

void POHandling::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_STABILITY_CONTROL); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Handling) {
    case 0: hash=FE_KEY_COMMON_ON; break; case 1: hash=FE_KEY_COMMON_OFF; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void POSplitTime::Act(const char* parent_pkg , unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        unsigned char& setting=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->SplitTimeType;
        int mode;
        if (setting) mode=0;
        else mode=4;
        setting=static_cast<unsigned char>(mode);
    }
    Update(data); Draw();
}

void POSplitTime::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_SPLIT_TIME); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->SplitTimeType) {
    case 0: hash=FE_KEY_COMMON_ON; break; case 1: hash=FE_TEXT_LAP_RECORD; break;
    case 2: hash=FE_TEXT_BEST_LAP; break; case 3: hash=FE_TEXT_LAST_LAP; break;
    case 4: hash=FE_KEY_COMMON_OFF; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void PODriveCam::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CAMERA); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->CurCam) {
    case PSC_BUMPER: hash=FE_TEXT_BUMPER; break; case PSC_HOOD: hash=FE_TEXT_HOOD; break;
    case PSC_CLOSE: hash=FE_TEXT_CLOSE; break; case PSC_FAR: hash=FE_TEXT_FAR; break;
    case PSC_SUPER_FAR: hash=FE_TEXT_SUPER_FAR; break; default: break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

void PODriveCam::Act(const char* parent_pkg , unsigned int data)
{
    int player=GetPlayerToEditForOptions();
    int camera=FEDatabase->GetPlayerSettings(player)->CurCam;
    if (data==FE_MSG_PAD_LEFT) {
        do { if (--camera<0) camera=6; }
        while (!IsPlayerCameraSelectable(GetPOVTypeFromPlayerCamera(static_cast<ePlayerSettingsCameras>(camera))));
        player=GetPlayerToEditForOptions();
    } else if (data==FE_MSG_PAD_RIGHT) {
        do { if (++camera>6) camera=0; }
        while (!IsPlayerCameraSelectable(GetPOVTypeFromPlayerCamera(static_cast<ePlayerSettingsCameras>(camera))));
        player=GetPlayerToEditForOptions();
    }
    FEDatabase->GetPlayerSettings(player)->CurCam=static_cast<ePlayerSettingsCameras>(camera);
    Update(data); Draw();
}

void OOBadConnectionWarning::Act(const char* parent_pkg,unsigned int data)
{
    if(data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
        settings->ShowBadConnectionWarning=!settings->ShowBadConnectionWarning;
    }
    Update(data);Draw();
}

void OOBadConnectionWarning::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CONNECTION_QUALITY_WARNING);
    bool show=FEDatabase->GetOnlineSettings()->ShowBadConnectionWarning;
    FEString* feString=GetDataObject();
    FEngAssignStringLanguage(feString,show?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF);
}
