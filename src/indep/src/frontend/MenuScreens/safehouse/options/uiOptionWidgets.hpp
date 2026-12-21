#pragma once
#include "../../Common/feWidget.hpp"
#include "../../common/FEIconScrollerMenu.hpp"
class OMAudio : public IconOption {
public: OMAudio(unsigned int,unsigned int,unsigned int); ~OMAudio() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMVideo : public IconOption {
public: OMVideo(unsigned int,unsigned int,unsigned int); ~OMVideo() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMGameplay : public IconOption {
public: OMGameplay(unsigned int,unsigned int,unsigned int); ~OMGameplay() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMPlayer : public IconOption {
public: OMPlayer(unsigned int,unsigned int,unsigned int); ~OMPlayer() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMController : public IconOption {
public: OMController(unsigned int,unsigned int,unsigned int); ~OMController() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMEATrax : public IconOption {
public: OMEATrax(unsigned int,unsigned int,unsigned int); ~OMEATrax() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMOnline : public IconOption {
public: OMOnline(unsigned int,unsigned int,unsigned int); ~OMOnline() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMTrailers : public IconOption {
public: OMTrailers(unsigned int,unsigned int,unsigned int); ~OMTrailers() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class OMCredits : public IconOption {
public: OMCredits(unsigned int,unsigned int,unsigned int); ~OMCredits() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class AOMasterVol : public FESliderWidget {
public: AOMasterVol(bool); ~AOMasterVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOSFXMasterVol : public FESliderWidget {
public: AOSFXMasterVol(bool); ~AOSFXMasterVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOCarVol : public FESliderWidget {
public: AOCarVol(bool); ~AOCarVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOEngineVol : public FESliderWidget {
public: AOEngineVol(bool); ~AOEngineVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOSpeechVol : public FESliderWidget {
public: AOSpeechVol(bool); ~AOSpeechVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOFEMusicVol : public FESliderWidget {
public: AOFEMusicVol(bool); ~AOFEMusicVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOIGMusicVol : public FESliderWidget {
public: AOIGMusicVol(bool); ~AOIGMusicVol() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class VOScreenPosHoriz : public FESliderWidget {
public: VOScreenPosHoriz(bool); ~VOScreenPosHoriz() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class VOScreenPosVert : public FESliderWidget {
public: VOScreenPosVert(bool); ~VOScreenPosVert() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class VOScreenScale : public FESliderWidget {
public: VOScreenScale(bool); ~VOScreenScale() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class VOTimeOfDay : public FESliderWidget {
public: VOTimeOfDay(bool); ~VOTimeOfDay() ;
    void Act(const char*,unsigned int) ; void Draw() ; void SetInitialValues() ;
};
class AOInteractiveMusicMode : public FEToggleWidget {
public: AOInteractiveMusicMode(bool); ~AOInteractiveMusicMode() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class AOEATraxMusicMode : public FEToggleWidget {
public: AOEATraxMusicMode(bool); ~AOEATraxMusicMode() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class AOAudioMode : public FEToggleWidget {
public: AOAudioMode(bool); ~AOAudioMode() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class VOWideScreen : public FEToggleWidget {
public: VOWideScreen(bool); ~VOWideScreen() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GODamage : public FEToggleWidget {
public: GODamage(bool); ~GODamage() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GOAutoSave : public FEToggleWidget {
public: GOAutoSave(bool); ~GOAutoSave() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GOJumpCams : public FEToggleWidget {
public: GOJumpCams(bool); ~GOJumpCams() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GORearview : public FEToggleWidget {
public: GORearview(bool); ~GORearview() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GOSpeedoUnits : public FEToggleWidget {
public: GOSpeedoUnits(bool); ~GOSpeedoUnits() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GORacingMiniMap : public FEToggleWidget {
public: GORacingMiniMap(bool); ~GORacingMiniMap() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class GOExploringMiniMap : public FEToggleWidget {
public: GOExploringMiniMap(bool); ~GOExploringMiniMap() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POTransmission : public FEToggleWidget {
public: POTransmission(bool); ~POTransmission() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POTransPrompt : public FEToggleWidget {
public: POTransPrompt(bool); ~POTransPrompt() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POHandling : public FEToggleWidget {
public: POHandling(bool); ~POHandling() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class PODriveCam : public FEToggleWidget {
public: PODriveCam(bool); ~PODriveCam() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POGauges : public FEToggleWidget {
public: POGauges(bool); ~POGauges() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POPosition : public FEToggleWidget {
public: POPosition(bool); ~POPosition() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POLapInfo : public FEToggleWidget {
public: POLapInfo(bool); ~POLapInfo() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POScore : public FEToggleWidget {
public: POScore(bool); ~POScore() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POSplitTime : public FEToggleWidget {
public: POSplitTime(bool); ~POSplitTime() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class POLeaderBoard : public FEToggleWidget {
public: POLeaderBoard(bool); ~POLeaderBoard() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class COVibration : public FEToggleWidget {
public: COVibration(int,bool); ~COVibration() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class CODriveWithAnalog : public FEToggleWidget {
public: CODriveWithAnalog(bool); ~CODriveWithAnalog() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};
class COConfig : public FEToggleWidget {
public: COConfig(bool); ~COConfig() ;
    void Act(const char*,unsigned int) ; void Draw() ;
};

// PC 00528F65 | PS2 __7OMAudioUiUiUi
inline OMAudio::OMAudio(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 00528150 | PS2 _$_7OMAudio
inline OMAudio::~OMAudio()
{}

// PC 00528FAD | PS2 __7OMVideoUiUiUi
inline OMVideo::OMVideo(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 00528180 | PS2 _$_7OMVideo
inline OMVideo::~OMVideo()
{}

// PC 00528FF1 | PS2 __10OMGameplayUiUiUi
inline OMGameplay::OMGameplay(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 005281B0 | PS2 _$_10OMGameplay
inline OMGameplay::~OMGameplay()
{}

// PC 00529035 | PS2 __8OMPlayerUiUiUi
inline OMPlayer::OMPlayer(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 005281E0 | PS2 _$_8OMPlayer
inline OMPlayer::~OMPlayer()
{}

// PC 00529079 | PS2 __12OMControllerUiUiUi
inline OMController::OMController(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 00528210 | PS2 _$_12OMController
inline OMController::~OMController()
{}

// PC 00529137 | PS2 __8OMEATraxUiUiUi
inline OMEATrax::OMEATrax(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 00528240 | PS2 _$_8OMEATrax
inline OMEATrax::~OMEATrax()
{}

// PC 005290D0 | PS2 __8OMOnlineUiUiUi
inline OMOnline::OMOnline(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 00528270 | PS2 _$_8OMOnline
inline OMOnline::~OMOnline()
{}

// PC 0052917B | PS2 __9OMCreditsUiUiUi
inline OMCredits::OMCredits(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

// PC 005282A0 | PS2 _$_9OMCredits
inline OMCredits::~OMCredits()
{}

// PC 005293B3 | PS2 __14AOSFXMasterVolb
inline AOSFXMasterVol::AOSFXMasterVol(bool enabled)
: FESliderWidget(enabled) {}

// PC 005282D0 | PS2 _$_14AOSFXMasterVol
inline AOSFXMasterVol::~AOSFXMasterVol()
{}

// PC 005293F7 | PS2 __8AOCarVolb
inline AOCarVol::AOCarVol(bool enabled)
: FESliderWidget(enabled) {}

// PC 00528360 | PS2 _$_8AOCarVol
inline AOCarVol::~AOCarVol()
{}

// PC 00529437 | PS2 __11AOSpeechVolb
inline AOSpeechVol::AOSpeechVol(bool enabled)
: FESliderWidget(enabled) {}

// PC 00528390 | PS2 _$_11AOSpeechVol
inline AOSpeechVol::~AOSpeechVol()
{}

// PC 00529477 | PS2 __12AOFEMusicVolb
inline AOFEMusicVol::AOFEMusicVol(bool enabled)
: FESliderWidget(enabled) {}

// PC 005283C0 | PS2 _$_12AOFEMusicVol
inline AOFEMusicVol::~AOFEMusicVol()
{}

// PC 005294B7 | PS2 __12AOIGMusicVolb
inline AOIGMusicVol::AOIGMusicVol(bool enabled)
: FESliderWidget(enabled) {}

// PC 005283F0 | PS2 _$_12AOIGMusicVol
inline AOIGMusicVol::~AOIGMusicVol()
{}

// PC 005294F4 | PS2 __22AOInteractiveMusicModeb
inline AOInteractiveMusicMode::AOInteractiveMusicMode(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528300 | PS2 _$_22AOInteractiveMusicMode
inline AOInteractiveMusicMode::~AOInteractiveMusicMode()
{}

// PC 00529531 | PS2 __17AOEATraxMusicModeb
inline AOEATraxMusicMode::AOEATraxMusicMode(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528330 | PS2 _$_17AOEATraxMusicMode
inline AOEATraxMusicMode::~AOEATraxMusicMode()
{}

// PC 00529D43 | PS2 __8GODamageb
inline GODamage::GODamage(bool enabled)
: FEToggleWidget(enabled) {}

// PC 005286F0 | PS2 _$_8GODamage
inline GODamage::~GODamage()
{}

// PC 00529D06 | PS2 __10GOJumpCamsb
inline GOJumpCams::GOJumpCams(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528750 | PS2 _$_10GOJumpCams
inline GOJumpCams::~GOJumpCams()
{}

// PC 00529D80 | PS2 __10GORearviewb
inline GORearview::GORearview(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528780 | PS2 _$_10GORearview
inline GORearview::~GORearview()
{}

// PC 00529577 | PS2 __11AOAudioModeb
inline AOAudioMode::AOAudioMode(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528420 | PS2 _$_11AOAudioMode
inline AOAudioMode::~AOAudioMode()
{}

// PC 00529DBD | PS2 __13GOSpeedoUnitsb
inline GOSpeedoUnits::GOSpeedoUnits(bool enabled)
: FEToggleWidget(enabled) {}

// PC 005287B0 | PS2 _$_13GOSpeedoUnits
inline GOSpeedoUnits::~GOSpeedoUnits()
{}

// PC 00529E71 | PS2 __15GORacingMiniMapb
inline GORacingMiniMap::GORacingMiniMap(bool enabled)
: FEToggleWidget(enabled) {}

// PC 005287E0 | PS2 _$_15GORacingMiniMap
inline GORacingMiniMap::~GORacingMiniMap()
{}

// PC 00529E34 | PS2 __18GOExploringMiniMapb
inline GOExploringMiniMap::GOExploringMiniMap(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528810 | PS2 _$_18GOExploringMiniMap
inline GOExploringMiniMap::~GOExploringMiniMap()
{}

// PC 00529CBF | PS2 __10GOAutoSaveb
inline GOAutoSave::GOAutoSave(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528720 | PS2 _$_10GOAutoSave
inline GOAutoSave::~GOAutoSave()
{}

// PC 0052A0BE | PS2 __8POGaugesb
inline POGauges::POGauges(bool enabled)
: FEToggleWidget(enabled) {}

// PC 005288A0 | PS2 _$_8POGauges
inline POGauges::~POGauges()
{}

// PC 0052A0FB | PS2 __10POPositionb
inline POPosition::POPosition(bool enabled)
: FEToggleWidget(enabled) {}

// PC 005288D0 | PS2 _$_10POPosition
inline POPosition::~POPosition()
{}

// PC 0052A175 | PS2 __7POScoreb
inline POScore::POScore(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528900 | PS2 _$_7POScore
inline POScore::~POScore()
{}

// PC 0052A1EE | PS2 __13POLeaderBoardb
inline POLeaderBoard::POLeaderBoard(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528960 | PS2 _$_13POLeaderBoard
inline POLeaderBoard::~POLeaderBoard()
{}

// PC 0052A044 | PS2 __14POTransmissionb
inline POTransmission::POTransmission(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528840 | PS2 _$_14POTransmission
inline POTransmission::~POTransmission()
{}

// PC 0052A138 | PS2 __11POSplitTimeb
inline POSplitTime::POSplitTime(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528930 | PS2 _$_11POSplitTime
inline POSplitTime::~POSplitTime()
{}

// PC 0052A081 | PS2 __10PODriveCamb
inline PODriveCam::PODriveCam(bool enabled)
: FEToggleWidget(enabled) {}

// PC 00528870 | PS2 _$_10PODriveCam
inline PODriveCam::~PODriveCam()
{}

class OOBadConnectionWarning : public FEToggleWidget {
public:
    OOBadConnectionWarning(bVector2&,bVector2&,bVector2&,bVector2&,bool);
    void Act(const char*,unsigned int) ;void Draw() ;
};


inline OOBadConnectionWarning::OOBadConnectionWarning(bVector2&,bVector2&,bVector2&,bVector2&,bool enabled):FEToggleWidget(enabled) {}

