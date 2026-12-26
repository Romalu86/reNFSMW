#include "../Identifiers/MovieFlags.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "../../bware/inc/bware.hpp"

unsigned int FEngHashString(const char* fmt, ...);
#include "fenginterfaces/FEngInterface.hpp"
#include "fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../feng/FEString.h"
#include "../misc/bFile.hpp"
enum eLanguages;
eLanguages GetCurrentLanguage();

#include "SubTitle.hpp"
#pragma bss_seg(".bss$097")
SubTitler* SubTitler::gCurrentSubtitler_;
#pragma bss_seg(MW_ZERO_SECTION)

void SubTitler::Unload()
{
    if (data_) { bFree(data_); data_ = 0; }
}

float SubTitler::GetElapsedTime()
{
    if (mSubtitlePaused) { lastTime = bGetTicker(); return timeElapsed; }
    unsigned int now = bGetTicker();
    float elapsed = bGetTickerDifference(lastTime, now) * 0.001f + timeElapsed;
    lastTime = now; timeElapsed = elapsed; return elapsed;
}

void SubTitler::Start()
{
    lastTime = bGetTicker();
}

void SubTitler::NotifyFirstFrame()
{
    if (gCurrentSubtitler_) gCurrentSubtitler_->Start();
}

SubTitler::SubTitler()
{
    next_ = 0; data_ = 0; str_ = 0; secondaryText_ = 0; back_ = 0;
    gCurrentSubtitler_ = this; timeElapsed = 0.0f; lastTime = 0; mSubtitlePaused = false;
}

SubTitler::~SubTitler()
{
    Unload(); gCurrentSubtitler_ = 0;
}

bool SubTitler::ShouldShowSubTitles(const char* movie_name )
{
    if (static_cast<int>(GetCurrentLanguage()) != 0 || tutorialMovie_) return true;
    return false;
}

void SubTitler::Load(const char* movieName, const char* packageName)
{
    Unload();
    if (!movieName) return;
    char filename[64];
    bSNPrintf(filename, 64, "SUBTITLES\\%s", movieName);
    data_ = static_cast<SubtitleInfo*>(bGetFile(filename, 0, 0));
    if (!data_) return;
    next_ = 0; timeElapsed = 0.0f; lastTime = 0;
    for (int i = 0; data_[i].startTime != SUBTITLE_END_TIME_MARKER; ++i) {}
    str_ = FEngResolvePackageString(packageName, FE_KEY_SUBTITLE_TEXT);
    secondaryText_ = FEngResolvePackageString(packageName, FE_KEY_SECONDARY_SUBTITLE);
    back_ = FEngResolvePackageObject(packageName, FE_KEY_SUBTITLE_BACKGROUND);
    FEPrintf(str_, "");
    FEngApplyScript(str_, FEngHashString("SHOWSUBS"), true);
    FEPrintf(secondaryText_, "");
    FEngApplyScript(secondaryText_, FEngHashString("SHOWSUBS"), true);
}

#include "movieplayer/MoviePlayer.hpp"
#include "../misc/Timer.hpp"
char* GetLocalizedString(unsigned int string_label);
bool DoesStringExist(unsigned int label);
void FEngSetLanguageHash(FEString* text,unsigned int hash);
unsigned char pcSubtitleTimerDebug;

void SubTitler::ClassifyTutorialMoviePC(const char* moviename)
{
    if (bStrCmp(moviename,"drag_tutorial")==0 ||
        bStrCmp(moviename,"speedtrap_tutorial")==0 ||
        bStrCmp(moviename,"tollbooth_tutorial")==0 ||
        bStrCmp(moviename,"bounty_tutorial")==0 ||
        bStrCmp(moviename,"pursuit_tutorial")==0)
        tutorialMovie_=true;
    else
        tutorialMovie_=false;
}

void SubTitler::BeginningMovie(const char* moviename,const char* packagename)
{
    ClassifyTutorialMoviePC(moviename);
    if(GetCurrentLanguage()!=static_cast<eLanguages>(0) || tutorialMovie_)
        Load(moviename,packagename);
}

void SubTitler::DisplayCurrentSubtitlePC()
{
    if(!tutorialMovie_) {
        if(data_[next_].stringHash!=FE_KEY_NULL &&
           bStrCmp("",GetLocalizedString(data_[next_].stringHash))!=0) {
            FEngSetLanguageHash(str_,data_[next_].stringHash);
            float x,y;
            FEngGetTopLeft(str_,x,y);
            PcFEngSetTopLeftY(back_,y);
        } else {
            float x,y;
            FEngGetTopLeft(back_,x,y);
            FEngSetTopLeft(back_,x,6000.0f);
            FEPrintf(str_,"");
        }
        return;
    }
    if(data_[next_].stringHash==FE_KEY_NULL) {
        FEngEnqueuePackageMessage(cFEng::Get(), FE_KEY_SUBTITLE_NOTIFICATION,0,0);
        return;
    }
    FEngApplyScript(str_,FE_KEY_HIDE,true);
    FEngApplyScript(secondaryText_,FE_KEY_HIDE,true);
    unsigned int hash=bStringHash("_A",data_[next_].stringHash);
    if(DoesStringExist(hash)) {
        FEngSetLanguageHash(str_,hash);
        FEngApplyScript(str_,FE_KEY_SUBTITLE_SCRIPT,true);
    }
    hash=bStringHash("_B",data_[next_].stringHash);
    if(DoesStringExist(hash)) {
        FEngSetLanguageHash(secondaryText_,hash);
        FEngApplyScript(secondaryText_,FE_KEY_SUBTITLE_SCRIPT,true);
    }
}

void SubTitler::Update(unsigned int msg)
{
    if(!gMoviePlayer)return;
    mSubtitlePaused=gMoviePlayer->IsMoviePaused();
    if(msg==FE_KEY_INPUT_NOTIFICATION) {
        if(!data_ || !lastTime)return;
        const float timenow=GetElapsedTime();
        if(pcSubtitleTimerDebug) {
            Timer timer(timenow);
            char timer_str[100];
            timer.PrintToString(timer_str,0);
        }
        const unsigned short stamp=static_cast<unsigned short>(
            static_cast<long long>(static_cast<float>(timenow)*10.0f));
        if(data_[next_].startTime<=stamp) {
            DisplayCurrentSubtitlePC();
            ++next_;
        }
    } else if(msg==FE_KEY_MOVIE_PLAYBACK_FINISHED) {
        Unload();
    }
}
