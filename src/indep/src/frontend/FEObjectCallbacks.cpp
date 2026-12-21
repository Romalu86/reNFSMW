#include <C99Format.h>
#include "fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "FEObjectCallbacks.hpp"

// PC 005254B0 | PS2 Callback__22ObjectVisibilitySetterP8FEObject
bool ObjectVisibilitySetter::Callback(FEObject* object)
{
    if (Visible) FEngSetVisible(object);
    else FEngSetInvisible(object);
    return true;
}

#include "FEngRender.hpp"
#include "../feng/FEGroup.h"
#include "../feng/FEngStandard.h"
#include "fenginterfaces/FEngInterface.hpp"
#include "movieplayer/MoviePlayer.hpp"
#include "../misc/BuildRegion.hpp"
#include "../misc/bFile.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstdio>
#include <share.h>
#include <cstring>
#include <cstdint>
enum eLanguages;
eLanguages GetCurrentLanguage(); char* GetLanguageName(eLanguages);
extern int SkipMovies;
extern char gPcFileFallbackDriveLetter;
extern unsigned int gMovieStartTick;
struct MovieNameMap { char* movieName; int movieId; };
static MovieNameMap sMovieNameMap[42]={
    {const_cast<char*>("ealogo"),0},
    {const_cast<char*>("THX_logo"),1},
    {const_cast<char*>("ealogo_en"),2},
    {const_cast<char*>("ealogo_fr"),3},
    {const_cast<char*>("ealogo_gr"),4},
    {const_cast<char*>("ealogo_sp"),5},
    {const_cast<char*>("07_god"),6},
    {const_cast<char*>("08_edd"),7},
    {const_cast<char*>("09_gbe"),8},
    {const_cast<char*>("11_pnk"),9},
    {const_cast<char*>("12_bud"),10},
    {const_cast<char*>("13_kit"),11},
    {const_cast<char*>("14_mut"),12},
    {const_cast<char*>("15_dik"),13},
    {const_cast<char*>("16_res"),14},
    {const_cast<char*>("17_met"),15},
    {const_cast<char*>("19_fin"),16},
    {const_cast<char*>("preopen"),17},
    {const_cast<char*>("psa"),18},
    {const_cast<char*>("e3_title"),19},
    {const_cast<char*>("drift"),20},
    {const_cast<char*>("eng_drag"),21},
    {const_cast<char*>("fre_drag"),22},
    {const_cast<char*>("ger_drag"),23},
    {const_cast<char*>("spa_drag"),24},
    {const_cast<char*>("dut_drag"),25},
    {const_cast<char*>("ita_drag"),26},
    {const_cast<char*>("swe_drag"),27},
    {const_cast<char*>("ssx"),28},
    {const_cast<char*>("intssx"),29},
    {const_cast<char*>("nfl"),30},
    {const_cast<char*>("intnfl"),31},
    {const_cast<char*>("nascar"),32},
    {const_cast<char*>("thx_logo"),33},
    {const_cast<char*>("logo_eng"),34},
    {const_cast<char*>("logo_fre"),35},
    {const_cast<char*>("logo_ger"),36},
    {const_cast<char*>("logo_ita"),37},
    {const_cast<char*>("logo_dut"),38},
    {const_cast<char*>("logo_spa"),39},
    {const_cast<char*>("logo_swe"),40},
    {const_cast<char*>("nfsgb"),41},
};

bool FEngHidePCObjects::Callback(FEObject* object)
{
    if (object->Flags&0x40u) {
        FEngSetInvisible(object);
        if (object->Flags&0x10000000u) object->Flags&=~0x10000000u;
        object->Flags|=0x00400000u;
    }
    return true;
}

bool FEngTransferFlagsToChildren::Callback(FEObject* object)
{
    if ((object->Flags&static_cast<unsigned int>(FlagToTransfer)) && object->Type==FE_Group) {
        FEGroup* group=static_cast<FEGroup*>(object);FEObject* child=group->GetFirstChild();
        int count=static_cast<int>(group->GetNumChildren());
        for (int i=0;i<count;++i) {
            child->Flags|=static_cast<unsigned int>(FlagToTransfer);
            Callback(child);child=static_cast<FEObject*>(child->GetNext());
        }
    }
    return true;
}

bool RenderObjectDisconnect::Callback(FEObject* object)
{
    pFEngRenderer->RemoveCachedRender(object,PkgRenderInfo);return true;
}

bool ObjectDirtySetter::Callback(FEObject* object)
{
    object->Flags|=0x00400000u;
    cFEngRender::mInstance->RemoveCachedRender(object,pRenderInfo);return true;
}

static int GetMovieNameEnum(const char* movieName)
{
    for (int i=0;i<42;++i) if (!FEngStrICmp(movieName,sMovieNameMap[i].movieName)) return sMovieNameMap[i].movieId;
    return -1;
}

static void CalculateMovieFilename(char* buffer, int bufsize, const char* basename, eLanguages cur_language)
{
    const char* pal_or_ntsc=BuildRegion::IsPal()?"_pal":"_ntsc";
    char language[64];bSPrintf(language,"_%s",GetLanguageName(cur_language));
    FEngSNPrintf(buffer,bufsize,"%sMOVIES\\%s%s%s%s","",basename,language,pal_or_ntsc,".vp6");
    std::FILE* file=_fsopen(buffer,"r",_SH_DENYNO);
    if (!file) {
        if (!gPcFileFallbackDriveLetter) return;
        char drivePath[64];drivePath[0]=gPcFileFallbackDriveLetter;drivePath[1]=':';drivePath[2]='\\';drivePath[3]=0;
        if (std::strlen(buffer)>=sizeof(drivePath)-3) return;
        std::memcpy(drivePath+3,buffer,std::strlen(buffer)+1);
        file=_fsopen(drivePath,"r",_SH_DENYNO);
        if (!file) return;
        C99Format::Print(buffer,bufsize,"%s",drivePath);
    }
    std::fclose(file);
}

bool FEngMovieStarter::Callback(FEObject* object)
{
    if (object->Type!=FE_Movie) return true;
    if (SkipMovies) cFEng::Get()->QueueGameMessagePkg(0xC3960EB9u,pPackage);
    const char* movieName=reinterpret_cast<const char*>(static_cast<std::uintptr_t>(object->Handle));
    int movieID=GetMovieNameEnum(movieName);char buffer[64];
    CalculateMovieFilename(buffer,64,movieName,GetCurrentLanguage());
    if (GetCurrentLanguage()!=static_cast<eLanguages>(0) && !bFileExists(buffer)) CalculateMovieFilename(buffer,64,movieName,static_cast<eLanguages>(0));
    if (bFileExists(buffer)) {
        MoviePlayer_StartUp();
        { MoviePlayer::Settings settings;bStrNCpy(settings.filename,buffer,256);settings.loop=true;settings.movieId=movieID;settings.type=0;gMoviePlayer->Init(settings); }
        if (gMoviePlayer) { gMovieStartTick=bGetTicker();gMoviePlayer->Play(); }
    } else cFEng::Get()->QueueGameMessagePkg(0xC3960EB9u,pPackage);
    return false;
}

bool FEngMovieStopper::Callback(FEObject* object)
{
    if (object->Type==FE_Movie) {
        if (gMoviePlayer) gMoviePlayer->Stop();
        MoviePlayer_ShutDown();return false;
    }
    return true;
}

// Complete native stack construction525A22/525679 writes the derived virtual
// pointer only. Each caller assigns the named pointer fields before traversal.
// These compiler-generated constructors provide0 new authored bodies.
ObjectDirtySetter::ObjectDirtySetter() {}
