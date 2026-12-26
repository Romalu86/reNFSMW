#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEMovies.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../../bware/inc/bware.hpp"
class FEString;

#include "../../SubTitle.hpp"
#include "FEMovieScreen.hpp"
#include "FEBootFlowManager.hpp"
#include "../../../eaxsound/EAXSound.hpp"
void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);
#include "../../../Main/Event.h"
class ESndGameState : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fState;
        bool fTurningOn;
    };
    ESndGameState(int pState, bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};
struct MovieScreenData { const char* PackageName;const char* MovieToPlay;unsigned int ObjectHash;bool Bypassable,HasSubtitles; };
MovieScreenData MovieData[10]={
    {"LS_EALogo.fng","ealogo",FE_KEY_EA_LOGO,false,false},
    {"LS_EA_hidef.fng","eahd_bumper",FE_KEY_EA_LOGO,false,false},
    {"LS_PSA.fng","psa",FE_KEY_EA_LOGO,true,true},
    {"MW_LS_IntroFMV.fng","intro_movie",FE_KEY_E3_TITLE,true,false},
    {"MW_LS_AttractFMV.fng","attract_movie",FE_KEY_E3_TITLE,true,false},
    {"WS_LS_EALogo.fng","ealogo",FE_KEY_EA_LOGO,false,false},
    {"WS_LS_EA_hidef.fng","eahd_bumper",FE_KEY_EA_LOGO,false,false},
    {"WS_LS_PSA.fng","psa",FE_KEY_EA_LOGO,true,true},
    {"WS_LS_IntroFMV.fng","intro_movie",FE_KEY_EA_LOGO,true,false},
    {"WS_MW_LS_AttractFMV.fng","attract_movie",FE_KEY_E3_TITLE,true,false},
};
bool IsDebugPlayMovie=false;

MovieScreen::MovieScreen(ScreenConstructorData* sd) : MenuScreen(sd),bByPassable(false)
{
    new ESndGameState(1,true);
    SetSoundControlState(true,static_cast<eSNDCTLSTATE>(11),const_cast<char*>("MovieScreen"));
    for(int i=0;i<10;++i)
    {
        if(bStrICmp(GetPackageName(),MovieData[i].PackageName)==0)
        {
            bByPassable=MovieData[i].Bypassable;
            FEngSetMovieName(static_cast<FEMovie*>(FEngFindObject(GetPackageName(),MovieData[i].ObjectHash)),MovieData[i].MovieToPlay);
            if(MovieData[i].HasSubtitles) mSubtitler.BeginningMovie(MovieData[i].MovieToPlay,GetPackageName());
        }
    }
}

#pragma inline_depth(0)
void MovieScreen::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    mSubtitler.Update(message);
    if(message==FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE || ((message==FE_MSG_PAD_ACCEPT_INT || message==FE_MSG_PAD_START_NATIVE) && bByPassable))
    {
        new ESndGameState(1,false);
        SetSoundControlState(false,static_cast<eSNDCTLSTATE>(11),const_cast<char*>("MovieScreen"));
        if(IsDebugPlayMovie) { cFEng::Get()->QueuePackagePop(1);IsDebugPlayMovie=false; }
        else BootFlowManager::Get()->ChangeToNextBootFlowScreen(FE_MSG_ALL_PLAYERS);
        mSubtitler.Update(FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE);
    }
}
#pragma inline_depth()
