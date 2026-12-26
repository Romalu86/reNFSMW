#include "../../../../Identifiers/InterfaceLimits.hpp"
#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/FrontEnd.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include <cstdint>
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../../world/TrackStreamer.hpp"
void FEngSetTextureHash(FEImage* image,unsigned int texture_hash);

uiRepSheetRivalStreamer::uiRepSheetRivalStreamer(const char* name,bool in_game) : MemPoolNum(0),bInGame(in_game),pkg_name(name),Bin(FE_RIVAL_NO_BIN),loadedBin_(-1),bLoading(true)
{
    poolSpaceReady_=false;
    NumLoadedTextures=0; Rival=0; Tag=0; BG=0;
    if(bInGame)
    {
        MemPoolNum=7;TheTrackStreamer.DisableZoneSwitching();
        TheTrackStreamer.MakeSpaceInPool(FE_RIVALS_STREAMING_RESERVE_BYTES,MakeSpaceInPoolCallbackBridge,static_cast<int>(reinterpret_cast<std::uintptr_t>(this)));
    }
    else eLoadStreamingTexturePack("Global\\Rivals.bin",PackLoadCallback,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

uiRepSheetRivalStreamer::~uiRepSheetRivalStreamer()
{
    if(bInGame)
    {
        if(!poolSpaceReady_) TheTrackStreamer.WaitForCurrentLoadingToComplete();
        TheTrackStreamer.EnableZoneSwitching();TheTrackStreamer.RefreshLoading();
    }
    eWaitForStreamingTexturePackLoading("Global\\Rivals.bin");
    UnloadAllTextures();
    eUnloadStreamingTexturePack("Global\\Rivals.bin");
}

int uiRepSheetRivalStreamer::CalcTexturesToLoad(unsigned int* hashes,int bin)
{
    int index=0;
    if(Rival) hashes[index++]=FEngHashString(bInGame?"RIVAL_%02d_IG":"RIVAL_%02d",bin);
    if(Tag) hashes[index++]=FEngHashString(bInGame?"RIVAL_%02d_IG_GRAF":"RIVAL_%02d_GRAF",bin);
    if(BG) hashes[index++]=FEngHashString(bInGame?"RIVAL_%02d_IG_BG":"RIVAL_%02d_BG",bin);
    return index;
}

void uiRepSheetRivalStreamer::MakeSpaceInPoolCallback()
{
    poolSpaceReady_=true;
    eLoadStreamingTexturePack("Global\\Rivals.bin",PackLoadCallback,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

void uiRepSheetRivalStreamer::Init(unsigned int the_bin,FEImage* the_rival,FEImage* the_tag,FEImage* background)
{
    Bin=the_bin;Rival=the_rival;Tag=the_tag;BG=background;
    FEngSetInvisible(Rival);FEngSetInvisible(Tag);FEngSetInvisible(BG);
    if(!bLoading) LoadAllTextures();
}

void uiRepSheetRivalStreamer::LoadAllTextures()
{
    if(static_cast<unsigned int>(loadedBin_)!=Bin)
    {
        if(NumLoadedTextures) UnloadAllTextures();
        bLoading=true;loadedBin_=static_cast<int>(Bin);
        NumLoadedTextures=CalcTexturesToLoad(LoadedTextures,static_cast<int>(Bin));
        eLoadStreamingTexture(LoadedTextures,NumLoadedTextures,TexturesLoadedCallback,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),MemPoolNum);
    }
}

void uiRepSheetRivalStreamer::UnloadAllTextures()
{
    eUnloadStreamingTexture(LoadedTextures,NumLoadedTextures);
    NumLoadedTextures=0;loadedBin_=-1;
}

void uiRepSheetRivalStreamer::PackLoadCallback(unsigned int screenPtr)
{
    reinterpret_cast<uiRepSheetRivalStreamer*>(screenPtr)->SetPackLoaded();
}

void uiRepSheetRivalStreamer::SetPackLoaded()
{
    bLoading=false;LoadAllTextures();
}

void uiRepSheetRivalStreamer::TexturesLoadedCallback(unsigned int context)
{
    reinterpret_cast<uiRepSheetRivalStreamer*>(context)->SetTexturesLoaded();
}

void uiRepSheetRivalStreamer::SetTexturesLoaded()
{
    bLoading=false;
    if (static_cast<unsigned int>(loadedBin_)!=Bin) { LoadAllTextures();return; }
    int index=0;
    if (Rival)
    {
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_LOADED,pkg_name,0);
        GetTextureInfo(LoadedTextures[0],0,0);
        FEngAssignTextureHash(Rival,LoadedTextures[0]);index=1;FEngSetVisible(Rival);
    }
    if (Tag)
    {
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_READY,pkg_name,0);
        FEngAssignTextureHash(Tag,LoadedTextures[index]);++index;FEngSetVisible(Tag);
    }
    if (BG)
    {
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_STREAMING,pkg_name,0);
        FEngAssignTextureHash(BG,LoadedTextures[index]);FEngSetVisible(BG);
    }
}
