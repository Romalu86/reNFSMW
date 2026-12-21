#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEMovies.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../../bware/inc/bware.hpp"
class FEString;

// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../SubTitle.hpp"
#include "FEMovieScreen.hpp"
#include "FEBootFlowManager.hpp"
#include "../../../eaxsound/EAXSound.hpp"
void SetSoundControlState(bool,eSNDCTLSTATE,char*);
#include "../../../Main/Event.h"
class ESndGameState : public Event
{
public:
    // Original nested type record 0x011FF0D8.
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
    {"LS_EALogo.fng","ealogo",0x58BCF5B6u,false,false},
    {"LS_EA_hidef.fng","eahd_bumper",0x58BCF5B6u,false,false},
    {"LS_PSA.fng","psa",0x58BCF5B6u,true,true},
    {"MW_LS_IntroFMV.fng","intro_movie",0x72CF9F38u,true,false},
    {"MW_LS_AttractFMV.fng","attract_movie",0x72CF9F38u,true,false},
    {"WS_LS_EALogo.fng","ealogo",0x58BCF5B6u,false,false},
    {"WS_LS_EA_hidef.fng","eahd_bumper",0x58BCF5B6u,false,false},
    {"WS_LS_PSA.fng","psa",0x58BCF5B6u,true,true},
    {"WS_LS_IntroFMV.fng","intro_movie",0x58BCF5B6u,true,false},
    {"WS_MW_LS_AttractFMV.fng","attract_movie",0x72CF9F38u,true,false},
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
void MovieScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    mSubtitler.Update(message);
    if(message==0xC3960EB9 || ((message==0x406415E3 || message==0xB5AF2461) && bByPassable))
    {
        new ESndGameState(1,false);
        SetSoundControlState(false,static_cast<eSNDCTLSTATE>(11),const_cast<char*>("MovieScreen"));
        if(IsDebugPlayMovie) { cFEng::Get()->QueuePackagePop(1);IsDebugPlayMovie=false; }
        else BootFlowManager::Get()->ChangeToNextBootFlowScreen(0xFF);
        mSubtitler.Update(0xC3960EB9);
    }
}
#pragma inline_depth()
