#pragma once
#include "../../Common/feWidget.hpp"
#include "../../common/FEIconScrollerMenu.hpp"
class OMAudio : public IconOption {
public: OMAudio(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMAudio() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMVideo : public IconOption {
public: OMVideo(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMVideo() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMGameplay : public IconOption {
public: OMGameplay(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMGameplay() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMPlayer : public IconOption {
public: OMPlayer(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMPlayer() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMController : public IconOption {
public: OMController(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMController() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMEATrax : public IconOption {
public: OMEATrax(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMEATrax() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMOnline : public IconOption {
public: OMOnline(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMOnline() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMTrailers : public IconOption {
public: OMTrailers(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMTrailers() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class OMCredits : public IconOption {
public: OMCredits(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~OMCredits() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class AOMasterVol : public FESliderWidget {
public: AOMasterVol(bool enabled); ~AOMasterVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class AOSFXMasterVol : public FESliderWidget {
public: AOSFXMasterVol(bool enabled); ~AOSFXMasterVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class AOCarVol : public FESliderWidget {
public: AOCarVol(bool enabled); ~AOCarVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class AOEngineVol : public FESliderWidget {
public: AOEngineVol(bool enabled); ~AOEngineVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class AOSpeechVol : public FESliderWidget {
public: AOSpeechVol(bool enabled); ~AOSpeechVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class AOFEMusicVol : public FESliderWidget {
public: AOFEMusicVol(bool enabled); ~AOFEMusicVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class AOIGMusicVol : public FESliderWidget {
public: AOIGMusicVol(bool enabled); ~AOIGMusicVol() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class VOScreenPosHoriz : public FESliderWidget {
public: VOScreenPosHoriz(bool enabled); ~VOScreenPosHoriz() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class VOScreenPosVert : public FESliderWidget {
public: VOScreenPosVert(bool enabled); ~VOScreenPosVert() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class VOScreenScale : public FESliderWidget {
public: VOScreenScale(bool enabled); ~VOScreenScale() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ; void SetInitialValues() ;
};
class VOTimeOfDay : public FESliderWidget {
public: VOTimeOfDay(bool enabled); ~VOTimeOfDay() ;
    void Act(const char* packageName,unsigned int message) ; void Draw() ; void SetInitialValues() ;
};
class AOInteractiveMusicMode : public FEToggleWidget {
public: AOInteractiveMusicMode(bool enabled); ~AOInteractiveMusicMode() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class AOEATraxMusicMode : public FEToggleWidget {
public: AOEATraxMusicMode(bool enabled); ~AOEATraxMusicMode() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class AOAudioMode : public FEToggleWidget {
public: AOAudioMode(bool enabled); ~AOAudioMode() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class VOWideScreen : public FEToggleWidget {
public: VOWideScreen(bool enabled); ~VOWideScreen() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GODamage : public FEToggleWidget {
public: GODamage(bool enabled); ~GODamage() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GOAutoSave : public FEToggleWidget {
public: GOAutoSave(bool enabled); ~GOAutoSave() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GOJumpCams : public FEToggleWidget {
public: GOJumpCams(bool enabled); ~GOJumpCams() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GORearview : public FEToggleWidget {
public: GORearview(bool enabled); ~GORearview() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GOSpeedoUnits : public FEToggleWidget {
public: GOSpeedoUnits(bool enabled); ~GOSpeedoUnits() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GORacingMiniMap : public FEToggleWidget {
public: GORacingMiniMap(bool enabled); ~GORacingMiniMap() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class GOExploringMiniMap : public FEToggleWidget {
public: GOExploringMiniMap(bool enabled); ~GOExploringMiniMap() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POTransmission : public FEToggleWidget {
public: POTransmission(bool enabled); ~POTransmission() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POTransPrompt : public FEToggleWidget {
public: POTransPrompt(bool enabled); ~POTransPrompt() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POHandling : public FEToggleWidget {
public: POHandling(bool enabled); ~POHandling() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class PODriveCam : public FEToggleWidget {
public: PODriveCam(bool enabled); ~PODriveCam() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POGauges : public FEToggleWidget {
public: POGauges(bool enabled); ~POGauges() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POPosition : public FEToggleWidget {
public: POPosition(bool enabled); ~POPosition() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POLapInfo : public FEToggleWidget {
public: POLapInfo(bool enabled); ~POLapInfo() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POScore : public FEToggleWidget {
public: POScore(bool enabled); ~POScore() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POSplitTime : public FEToggleWidget {
public: POSplitTime(bool enabled); ~POSplitTime() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class POLeaderBoard : public FEToggleWidget {
public: POLeaderBoard(bool enabled); ~POLeaderBoard() ;
    void Act(const char* parent_pkg,unsigned int data) ; void Draw() ;
};
class COVibration : public FEToggleWidget {
public: COVibration(int player_num,bool enabled); ~COVibration() ;
    void Act(const char* packageName,unsigned int message) ; void Draw() ;
};
class CODriveWithAnalog : public FEToggleWidget {
public: CODriveWithAnalog(bool enabled); ~CODriveWithAnalog() ;
    void Act(const char* packageName,unsigned int message) ; void Draw() ;
};
class COConfig : public FEToggleWidget {
public: COConfig(bool enabled); ~COConfig() ;
    void Act(const char* packageName,unsigned int message) ; void Draw() ;
};

inline OMAudio::OMAudio(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMAudio::~OMAudio()
{}

inline OMVideo::OMVideo(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMVideo::~OMVideo()
{}

inline OMGameplay::OMGameplay(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMGameplay::~OMGameplay()
{}

inline OMPlayer::OMPlayer(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMPlayer::~OMPlayer()
{}

inline OMController::OMController(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMController::~OMController()
{}

inline OMEATrax::OMEATrax(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMEATrax::~OMEATrax()
{}

inline OMOnline::OMOnline(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMOnline::~OMOnline()
{}

inline OMCredits::OMCredits(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash)
: IconOption(tex_hash,name_hash,desc_hash) {}

inline OMCredits::~OMCredits()
{}

inline AOSFXMasterVol::AOSFXMasterVol(bool enabled)
: FESliderWidget(enabled) {}

inline AOSFXMasterVol::~AOSFXMasterVol()
{}

inline AOCarVol::AOCarVol(bool enabled)
: FESliderWidget(enabled) {}

inline AOCarVol::~AOCarVol()
{}

inline AOSpeechVol::AOSpeechVol(bool enabled)
: FESliderWidget(enabled) {}

inline AOSpeechVol::~AOSpeechVol()
{}

inline AOFEMusicVol::AOFEMusicVol(bool enabled)
: FESliderWidget(enabled) {}

inline AOFEMusicVol::~AOFEMusicVol()
{}

inline AOIGMusicVol::AOIGMusicVol(bool enabled)
: FESliderWidget(enabled) {}

inline AOIGMusicVol::~AOIGMusicVol()
{}

inline AOInteractiveMusicMode::AOInteractiveMusicMode(bool enabled)
: FEToggleWidget(enabled) {}

inline AOInteractiveMusicMode::~AOInteractiveMusicMode()
{}

inline AOEATraxMusicMode::AOEATraxMusicMode(bool enabled)
: FEToggleWidget(enabled) {}

inline AOEATraxMusicMode::~AOEATraxMusicMode()
{}

inline GODamage::GODamage(bool enabled)
: FEToggleWidget(enabled) {}

inline GODamage::~GODamage()
{}

inline GOJumpCams::GOJumpCams(bool enabled)
: FEToggleWidget(enabled) {}

inline GOJumpCams::~GOJumpCams()
{}

inline GORearview::GORearview(bool enabled)
: FEToggleWidget(enabled) {}

inline GORearview::~GORearview()
{}

inline AOAudioMode::AOAudioMode(bool enabled)
: FEToggleWidget(enabled) {}

inline AOAudioMode::~AOAudioMode()
{}

inline GOSpeedoUnits::GOSpeedoUnits(bool enabled)
: FEToggleWidget(enabled) {}

inline GOSpeedoUnits::~GOSpeedoUnits()
{}

inline GORacingMiniMap::GORacingMiniMap(bool enabled)
: FEToggleWidget(enabled) {}

inline GORacingMiniMap::~GORacingMiniMap()
{}

inline GOExploringMiniMap::GOExploringMiniMap(bool enabled)
: FEToggleWidget(enabled) {}

inline GOExploringMiniMap::~GOExploringMiniMap()
{}

inline GOAutoSave::GOAutoSave(bool enabled)
: FEToggleWidget(enabled) {}

inline GOAutoSave::~GOAutoSave()
{}

inline POGauges::POGauges(bool enabled)
: FEToggleWidget(enabled) {}

inline POGauges::~POGauges()
{}

inline POPosition::POPosition(bool enabled)
: FEToggleWidget(enabled) {}

inline POPosition::~POPosition()
{}

inline POScore::POScore(bool enabled)
: FEToggleWidget(enabled) {}

inline POScore::~POScore()
{}

inline POLeaderBoard::POLeaderBoard(bool enabled)
: FEToggleWidget(enabled) {}

inline POLeaderBoard::~POLeaderBoard()
{}

inline POTransmission::POTransmission(bool enabled)
: FEToggleWidget(enabled) {}

inline POTransmission::~POTransmission()
{}

inline POSplitTime::POSplitTime(bool enabled)
: FEToggleWidget(enabled) {}

inline POSplitTime::~POSplitTime()
{}

inline PODriveCam::PODriveCam(bool enabled)
: FEToggleWidget(enabled) {}

inline PODriveCam::~PODriveCam()
{}

class OOBadConnectionWarning : public FEToggleWidget {
public:
    OOBadConnectionWarning(bVector2& top_left,bVector2& max_title_size,bVector2& max_data_size,bVector2& data_offset,bool enabled);
    void Act(const char* parent_pkg,unsigned int data) ;void Draw() ;
};

inline OOBadConnectionWarning::OOBadConnectionWarning(bVector2& top_left,bVector2& max_title_size,bVector2& max_data_size,bVector2& data_offset,bool enabled):FEToggleWidget(enabled) {}
