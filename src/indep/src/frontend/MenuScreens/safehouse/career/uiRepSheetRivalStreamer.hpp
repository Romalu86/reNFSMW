#pragma once
#include "../../../../feng/FEImage.h"

class uiRepSheetRivalStreamer
{
public:
    uiRepSheetRivalStreamer(const char* name,bool in_game); virtual ~uiRepSheetRivalStreamer();
    static void MakeSpaceInPoolCallbackBridge(int param); void MakeSpaceInPoolCallback();
    void Init(unsigned int the_bin,FEImage* the_rival,FEImage* the_tag,FEImage* background); void SetPackLoaded();
    void SetRivalLoaded();void SetTagLoaded();void SetBGLoaded();
protected:
    void LoadAllTextures();void UnloadAllTextures();int CalcTexturesToLoad(unsigned int* hashes,int bin);
    static void PackLoadCallback(unsigned int screenPtr);static void RivalLoadCallback(unsigned int screenPtr);
    static void TagLoadCallback(unsigned int screenPtr);static void BGLoadCallback(unsigned int screenPtr);
    static void TexturesLoadedCallback(unsigned int bin);

    void SetTexturesLoaded();
    static uiRepSheetRivalStreamer* pInstance;
    int MemPoolNum;bool bInGame,poolSpaceReady_;const char* pkg_name;
    unsigned int Bin;int loadedBin_;bool bLoading;
    int NumLoadedTextures;unsigned int LoadedTextures[3];FEImage *Rival,*Tag,*BG;
};

inline void uiRepSheetRivalStreamer::MakeSpaceInPoolCallbackBridge(int param)
{
    reinterpret_cast<uiRepSheetRivalStreamer*>(static_cast<unsigned int>(param))->MakeSpaceInPoolCallback();
}
