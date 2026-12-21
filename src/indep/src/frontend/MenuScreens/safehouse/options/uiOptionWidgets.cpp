#include "../../../database/OnlineDB.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "uiOptionsMain.hpp"
#include <cmath>
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../database/FEDatabase.hpp"
#include "uiOptionWidgets.hpp"

// PC 0050F040 | PS2 React__7OMAudioPCcUiP8FEObjectUiUi
void OMAudio::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_AUDIO; }

// PC 0050F060 | PS2 React__7OMVideoPCcUiP8FEObjectUiUi
void OMVideo::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_VIDEO; }

// PC 0050F080 | PS2 React__10OMGameplayPCcUiP8FEObjectUiUi
void OMGameplay::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_GAMEPLAY; }

// PC 0050F0A0 | PS2 React__8OMPlayerPCcUiP8FEObjectUiUi
void OMPlayer::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_PLAYER; }

// PC 0050F0C0 | PS2 React__12OMControllerPCcUiP8FEObjectUiUi
void OMController::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_CONTROLS; }

// PC 0050F0E0 | PS2 React__8OMEATraxPCcUiP8FEObjectUiUi
void OMEATrax::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_EATRAX; }

// PC 0050F100 | PS2 React__8OMOnlinePCcUiP8FEObjectUiUi
void OMOnline::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_ONLINE; }

// PC 0050F120 | PS2 React__10OMTrailersPCcUiP8FEObjectUiUi
void OMTrailers::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_TRAILERS; }

// PC 0050F140 | PS2 React__9OMCreditsPCcUiP8FEObjectUiUi
void OMCredits::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{ if (data==0x0C407210u) FEDatabase->GetOptionsSettings()->CurrentCategory=OC_CREDITS; }

// PC 0050F160 | PS2 Act__11AOMasterVolPCcUi
void AOMasterVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->MasterVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051AF10 | PS2 Draw__11AOMasterVol
void AOMasterVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x26782C3Eu);
    SetValue(FEDatabase->GetAudioSettings()->MasterVol); DrawSlider();
}

// PC 0050F1C0 | PS2 SetInitialValues__11AOMasterVol
void AOMasterVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->MasterVol); }

// PC 0050F1F0 | PS2 Act__14AOSFXMasterVolPCcUi
void AOSFXMasterVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->SoundEffectsVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051AF70 | PS2 Draw__14AOSFXMasterVol
void AOSFXMasterVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xFD487543u);
    SetValue(FEDatabase->GetAudioSettings()->SoundEffectsVol); DrawSlider();
}

// PC 0050F250 | PS2 SetInitialValues__14AOSFXMasterVol
void AOSFXMasterVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->SoundEffectsVol); }

// PC 0050F320 | PS2 Act__8AOCarVolPCcUi
void AOCarVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->CarVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051B0F0 | PS2 Draw__8AOCarVol
void AOCarVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x218E4B08u);
    SetValue(FEDatabase->GetAudioSettings()->CarVol); DrawSlider();
}

// PC 0050F380 | PS2 SetInitialValues__8AOCarVol
void AOCarVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->CarVol); }

// PC 0050F3B0 | PS2 Act__11AOEngineVolPCcUi
void AOEngineVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->EngineVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051B150 | PS2 Draw__11AOEngineVol
void AOEngineVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xA2B1F888u);
    SetValue(FEDatabase->GetAudioSettings()->EngineVol); DrawSlider();
}

// PC 0050F410 | PS2 SetInitialValues__11AOEngineVol
void AOEngineVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->EngineVol); }

// PC 0050F440 | PS2 Act__11AOSpeechVolPCcUi
void AOSpeechVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->SpeechVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051B1B0 | PS2 Draw__11AOSpeechVol
void AOSpeechVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x9E5FB82Au);
    SetValue(FEDatabase->GetAudioSettings()->SpeechVol); DrawSlider();
}

// PC 0050F4A0 | PS2 SetInitialValues__11AOSpeechVol
void AOSpeechVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->SpeechVol); }

// PC 0050F4D0 | PS2 Act__12AOFEMusicVolPCcUi
void AOFEMusicVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); float value=GetValue();
    if (std::fabs(-value)<=0.001f) value=0.0f;
    FEDatabase->GetAudioSettings()->FEMusicVol=value;
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051B210 | PS2 Draw__12AOFEMusicVol
void AOFEMusicVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x418E681Du);
    SetValue(FEDatabase->GetAudioSettings()->FEMusicVol); DrawSlider();
}

// PC 0050F540 | PS2 SetInitialValues__12AOFEMusicVol
void AOFEMusicVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->FEMusicVol); }

// PC 0050F570 | PS2 Act__12AOIGMusicVolPCcUi
void AOIGMusicVol::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetAudioSettings()->IGMusicVol=GetValue();
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),GetValue());
    Update(data); Draw();
}

// PC 0051B270 | PS2 Draw__12AOIGMusicVol
void AOIGMusicVol::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xDF21EAC2u);
    SetValue(FEDatabase->GetAudioSettings()->IGMusicVol); DrawSlider();
}

// PC 0050F5D0 | PS2 SetInitialValues__12AOIGMusicVol
void AOIGMusicVol::SetInitialValues()
{ SetSliderValues(0.0f,1.0f,0.1f,FEDatabase->GetAudioSettings()->IGMusicVol); }

// PC 0050F280 | PS2 Act__22AOInteractiveMusicModePCcUi
void AOInteractiveMusicMode::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        FEDatabase->GetAudioSettings()->InteractiveMusicMode=!FEDatabase->GetAudioSettings()->InteractiveMusicMode;
    }
    Update(data); Draw();
}

// PC 0051AFD0 | PS2 Draw__22AOInteractiveMusicMode
void AOInteractiveMusicMode::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xA3DBB390u);
    unsigned int hash=FEDatabase->GetAudioSettings()->InteractiveMusicMode ? 0x417B2604u : 0x70DFE5C2u;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0050F2D0 | PS2 Act__17AOEATraxMusicModePCcUi
void AOEATraxMusicMode::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        FEDatabase->GetAudioSettings()->EATraxMode=!FEDatabase->GetAudioSettings()->EATraxMode;
    }
    Update(data); Draw();
}

// PC 0051B060 | PS2 Draw__17AOEATraxMusicMode
void AOEATraxMusicMode::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xDCFB6B36u);
    unsigned int hash=FEDatabase->GetAudioSettings()->EATraxMode ? 0x417B2604u : 0x70DFE5C2u;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0050F760 | PS2 Act__12VOWideScreenPCcUi
void VOWideScreen::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==0x9120409Eu || msg==0xB5971BF1u) {
        FEDatabase->GetVideoSettings()->WideScreen = !FEDatabase->GetVideoSettings()->WideScreen;
    }
    Update(msg); Draw();
}

// PC 0051B550 | PS2 Draw__12VOWideScreen
void VOWideScreen::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xD3588630u);
    unsigned int hash=FEDatabase->GetVideoSettings()->WideScreen ? 0x417B2604u : 0x70DFE5C2u;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 00510050 | PS2 Act__8GODamagePCcUi
void GODamage::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==0x9120409Eu || msg==0xB5971BF1u) {
        FEDatabase->GetGameplaySettings()->Damage = !FEDatabase->GetGameplaySettings()->Damage;
    }
    Update(msg); Draw();
}

// PC 0051C180 | PS2 Draw__8GODamage
void GODamage::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x1582ADFFu);
    unsigned int hash=FEDatabase->GetGameplaySettings()->Damage ? 0x417B2604u : 0x70DFE5C2u;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 00510090 | PS2 Act__10GOJumpCamsPCcUi
void GOJumpCams::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==0x9120409Eu || msg==0xB5971BF1u) {
        FEDatabase->GetGameplaySettings()->JumpCam = !FEDatabase->GetGameplaySettings()->JumpCam;
    }
    Update(msg); Draw();
}

// PC 0051C2A0 | PS2 Draw__10GOJumpCams
void GOJumpCams::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xF26A5CBFu);
    unsigned int hash=FEDatabase->GetGameplaySettings()->JumpCam ? 0x417B2604u : 0x70DFE5C2u;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 005100D0 | PS2 Act__10GORearviewPCcUi
void GORearview::Act(const char* parent_pkg , unsigned int data)
{
    const unsigned int msg=data;
    if (msg==0x9120409Eu || msg==0xB5971BF1u) {
        FEDatabase->GetGameplaySettings()->RearviewOn = !FEDatabase->GetGameplaySettings()->RearviewOn;
    }
    Update(msg); Draw();
}

// PC 0051C330 | PS2 Draw__10GORearview
void GORearview::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x85A6CE05u);
    unsigned int hash=FEDatabase->GetGameplaySettings()->RearviewOn ? 0x417B2604u : 0x70DFE5C2u;
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0050F600 | PS2 Act__11AOAudioModePCcUi
void AOAudioMode::Act(const char* parent_pkg , unsigned int data)
{
    int mode=FEDatabase->GetAudioSettings()->AudioMode;
    if (data==0x9120409Eu) { if (--mode<0) mode=1; }
    else if (data==0xB5971BF1u) { if (++mode>1) mode=0; }
    FEDatabase->GetAudioSettings()->AudioMode=mode; Update(data); Draw();
}

// PC 0051B2D0 | PS2 Draw__11AOAudioMode
void AOAudioMode::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x2881AB87u);
    unsigned int hash=0;
    switch (FEDatabase->GetAudioSettings()->AudioMode) { case 0: hash=0xC50FA35Fu; break; case 1: hash=0x55DA8BF8u; break; }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 00510110 | PS2 Act__13GOSpeedoUnitsPCcUi
void GOSpeedoUnits::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        if (FEDatabase->GetGameplaySettings()->SpeedoUnits==0) FEDatabase->GetGameplaySettings()->SpeedoUnits=1;
        else if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) FEDatabase->GetGameplaySettings()->SpeedoUnits=0;
    }
    Update(data); Draw();
}

// PC 0051C3C0 | PS2 Draw__13GOSpeedoUnits
void GOSpeedoUnits::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x01E19173u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetGameplaySettings()->SpeedoUnits ? 0xAF70E736u : 0xFBD74FC5u);
}

// PC 00510160 | PS2 Act__15GORacingMiniMapPCcUi
void GORacingMiniMap::Act(const char* parent_pkg , unsigned int data)
{
    int mode=FEDatabase->GetGameplaySettings()->RacingMiniMapMode;
    if (data==0x9120409Eu) { if (--mode<0) mode=2; }
    else if (data==0xB5971BF1u) { if (++mode>2) mode=0; }
    FEDatabase->GetGameplaySettings()->RacingMiniMapMode=static_cast<unsigned char>(mode); Update(data); Draw();
}

// PC 0051C450 | PS2 Draw__15GORacingMiniMap
void GORacingMiniMap::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x9FA5EC9Eu); unsigned int hash=0;
    switch (FEDatabase->GetGameplaySettings()->RacingMiniMapMode) {
    case 0: hash=0xF75595F2u; break; case 1: hash=0xF4B00E99u; break; case 2: hash=0x70DFE5C2u; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 005101B0 | PS2 Act__18GOExploringMiniMapPCcUi
void GOExploringMiniMap::Act(const char* parent_pkg , unsigned int data)
{
    int mode=FEDatabase->GetGameplaySettings()->ExploringMiniMapMode;
    if (data==0x9120409Eu) { if (--mode<0) mode=2; }
    else if (data==0xB5971BF1u) { if (++mode>2) mode=0; }
    FEDatabase->GetGameplaySettings()->ExploringMiniMapMode=static_cast<unsigned char>(mode); Update(data); Draw();
}

// PC 0051C4F0 | PS2 Draw__18GOExploringMiniMap
void GOExploringMiniMap::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xC6269082u); unsigned int hash=0;
    switch (FEDatabase->GetGameplaySettings()->ExploringMiniMapMode) {
    case 0: hash=0xF75595F2u; break; case 1: hash=0xF4B00E99u; break; case 2: hash=0x70DFE5C2u; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0051C210 | PS2 Draw__10GOAutoSave
void GOAutoSave::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xD1056C88u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetGameplaySettings()->AutoSaveOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0050F7A0 | PS2 Act__16VOScreenPosHorizPCcUi
void VOScreenPosHoriz::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetVideoSettings()->ScreenOffsetX=GetValue();
    Update(data); Draw();
}

// PC 0050F7E0 | PS2 SetInitialValues__16VOScreenPosHoriz
void VOScreenPosHoriz::SetInitialValues()
{ SetSliderValues(-15.0f,15.0f,1.0f,FEDatabase->GetVideoSettings()->ScreenOffsetX); }

// PC 0051B5E0 | PS2 Draw__16VOScreenPosHoriz
void VOScreenPosHoriz::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xA9CFE581u);
    SetValue(FEDatabase->GetVideoSettings()->ScreenOffsetX); DrawSlider();
}

// PC 0050F810 | PS2 Act__15VOScreenPosVertPCcUi
void VOScreenPosVert::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetVideoSettings()->ScreenOffsetY=GetValue();
    Update(data); Draw();
}

// PC 0050F850 | PS2 SetInitialValues__15VOScreenPosVert
void VOScreenPosVert::SetInitialValues()
{ SetSliderValues(-15.0f,15.0f,1.0f,FEDatabase->GetVideoSettings()->ScreenOffsetY); }

// PC 0051B640 | PS2 Draw__15VOScreenPosVert
void VOScreenPosVert::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x375B62F1u);
    SetValue(FEDatabase->GetVideoSettings()->ScreenOffsetY); DrawSlider();
}

// PC 0050F880 | PS2 Act__13VOScreenScalePCcUi
void VOScreenScale::Act(const char* parent_pkg , unsigned int data)
{
    UpdateSlider(data); FEDatabase->GetVideoSettings()->FEScale=GetValue();
    Update(data); Draw();
}

// PC 0050F8C0 | PS2 SetInitialValues__13VOScreenScale
void VOScreenScale::SetInitialValues()
{ SetSliderValues(1.0f,1.125f,0.0125f,FEDatabase->GetVideoSettings()->FEScale); }

// PC 0051B6A0 | PS2 Draw__13VOScreenScale
void VOScreenScale::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x39EF3A6Cu);
    SetValue(FEDatabase->GetVideoSettings()->FEScale); DrawSlider();
}

// PC 0051B700 | PS2 Draw__11VOTimeOfDay
void VOTimeOfDay::Draw()
{ FEngAssignStringLanguage(GetTitleObject(),0x999D1383u); DrawSlider(); }

// PC 00528EC0 | PS2 Act__10GOAutoSavePCcUi
void GOAutoSave::Act(const char* parent_pkg, unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        FEDatabase->GetGameplaySettings()->AutoSaveOn=!FEDatabase->GetGameplaySettings()->AutoSaveOn;
        if (FEDatabase->GetGameplaySettings()->AutoSaveOn)
            MemcardEnter(parent_pkg,parent_pkg,0xA1u,0,0,0u,0u);
    }
    Update(data); Draw();
}

// PC 0051C690 | PS2 Act__13POTransPromptPCcUi
void POTransPrompt::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->TransmissionPromptOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

// PC 0051C6E0 | PS2 Draw__13POTransPrompt
void POTransPrompt::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x50E2172Bu);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->TransmissionPromptOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0051C9E0 | PS2 Act__8POGaugesPCcUi
void POGauges::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        PlayerSettings* settings=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit);
        settings->GaugesOn=!settings->GaugesOn;
    }
    Update(data); Draw();
}

// PC 0051CA30 | PS2 Draw__8POGauges
void POGauges::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xAC148579u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->GaugesOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0051CAC0 | PS2 Act__10POPositionPCcUi
void POPosition::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->PositionOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

// PC 0051CB10 | PS2 Draw__10POPosition
void POPosition::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x82CD8F92u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->PositionOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0051CBA0 | PS2 Act__9POLapInfoPCcUi
void POLapInfo::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LapInfoOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

// PC 0051CBF0 | PS2 Draw__9POLapInfo
void POLapInfo::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x969F96A5u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LapInfoOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0051CC80 | PS2 Act__7POScorePCcUi
void POScore::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->ScoreOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

// PC 0051CCD0 | PS2 Draw__7POScore
void POScore::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xC03F9F19u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->ScoreOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0051CE90 | PS2 Act__13POLeaderBoardPCcUi
void POLeaderBoard::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        bool& enabled=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LeaderboardOn;
        enabled=!enabled;
    }
    Update(data); Draw();
}

// PC 0051CEE0 | PS2 Draw__13POLeaderBoard
void POLeaderBoard::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xC93FBFB5u);
    FEngAssignStringLanguage(GetDataObject(),FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->LeaderboardOn ? 0x417B2604u : 0x70DFE5C2u);
}

// PC 0051C590 | PS2 Act__14POTransmissionPCcUi
void POTransmission::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned char& setting=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Transmission;
        int mode=setting;
        if (mode==0) mode=1;
        else if (mode==1) mode=0;
        setting=static_cast<unsigned char>(mode);
    }
    Update(data); Draw();
}

// PC 0051C5F0 | PS2 Draw__14POTransmission
void POTransmission::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xD31407E7u); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Transmission) {
    case 0: hash=0x8CD532A0u; break; case 1: hash=0x317D3005u; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0051C770 | PS2 Act__10POHandlingPCcUi
void POHandling::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned char& setting=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Handling;
        int mode=setting;
        if (mode==0) mode=1;
        else if (mode==1) mode=0;
        setting=static_cast<unsigned char>(mode);
    }
    Update(data); Draw();
}

// PC 0051C7D0 | PS2 Draw__10POHandling
void POHandling::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xDF06ED22u); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->Handling) {
    case 0: hash=0x417B2604u; break; case 1: hash=0x70DFE5C2u; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0051CD60 | PS2 Act__11POSplitTimePCcUi
void POSplitTime::Act(const char* parent_pkg , unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        unsigned char& setting=FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->SplitTimeType;
        int mode;
        if (setting) mode=0;
        else mode=4;
        setting=static_cast<unsigned char>(mode);
    }
    Update(data); Draw();
}

// PC 0051CDC0 | PS2 Draw__11POSplitTime
void POSplitTime::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x084BC378u); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->SplitTimeType) {
    case 0: hash=0x417B2604u; break; case 1: hash=0xC44D3943u; break;
    case 2: hash=0x17FAFC32u; break; case 3: hash=0x1EA459F8u; break;
    case 4: hash=0x70DFE5C2u; break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0051C910 | PS2 Draw__10PODriveCam
void PODriveCam::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xF6CCDC5Fu); unsigned int hash=0;
    switch (FEDatabase->GetPlayerSettings(UIOptionsScreen::PlayerToEdit)->CurCam) {
    case PSC_BUMPER: hash=0xC3E9AE58u; break; case PSC_HOOD: hash=0x414F19D7u; break;
    case PSC_CLOSE: hash=0x5AE3441Fu; break; case PSC_FAR: hash=0x1EA4CEC2u; break;
    case PSC_SUPER_FAR: hash=0x916039B4u; break; default: break;
    }
    FEngAssignStringLanguage(GetDataObject(),hash);
}

// PC 0051C870 | PS2 Act__10PODriveCamPCcUi
void PODriveCam::Act(const char* parent_pkg , unsigned int data)
{
    int player=GetPlayerToEditForOptions();
    int camera=FEDatabase->GetPlayerSettings(player)->CurCam;
    if (data==0x9120409Eu) {
        do { if (--camera<0) camera=6; }
        while (!IsPlayerCameraSelectable(GetPOVTypeFromPlayerCamera(static_cast<ePlayerSettingsCameras>(camera))));
        player=GetPlayerToEditForOptions();
    } else if (data==0xB5971BF1u) {
        do { if (++camera>6) camera=0; }
        while (!IsPlayerCameraSelectable(GetPOVTypeFromPlayerCamera(static_cast<ePlayerSettingsCameras>(camera))));
        player=GetPlayerToEditForOptions();
    }
    FEDatabase->GetPlayerSettings(player)->CurCam=static_cast<ePlayerSettingsCameras>(camera);
    Update(data); Draw();
}


void OOBadConnectionWarning::Act(const char*,unsigned int data)
{
    if(data==0x9120409Eu || data==0xB5971BF1u) {
        cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
        settings->ShowBadConnectionWarning=!settings->ShowBadConnectionWarning;
    }
    Update(data);Draw();
}


void OOBadConnectionWarning::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xD1009B34u);
    bool show=FEDatabase->GetOnlineSettings()->ShowBadConnectionWarning;
    FEString* data=GetDataObject();
    FEngAssignStringLanguage(data,show?0x417B2604u:0x70DFE5C2u);
}
