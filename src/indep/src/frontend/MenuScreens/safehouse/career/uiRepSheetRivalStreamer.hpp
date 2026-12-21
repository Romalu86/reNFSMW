#pragma once
#include "../../../../feng/FEImage.h"
// Complete native own size56; PS2-only separate hashfields are not transplanted.
class uiRepSheetRivalStreamer
{
public:
    uiRepSheetRivalStreamer(const char*,bool); virtual ~uiRepSheetRivalStreamer();
    static void MakeSpaceInPoolCallbackBridge(int); void MakeSpaceInPoolCallback();
    void Init(unsigned int,FEImage*,FEImage*,FEImage*); void SetPackLoaded();
    void SetRivalLoaded();void SetTagLoaded();void SetBGLoaded();
protected:
    void LoadAllTextures();void UnloadAllTextures();int CalcTexturesToLoad(unsigned int*,int);
    static void PackLoadCallback(unsigned int);static void RivalLoadCallback(unsigned int);
    static void TagLoadCallback(unsigned int);static void BGLoadCallback(unsigned int);
    static void TexturesLoadedCallback(unsigned int);
    // Native callback no longer takes the PS2 bin argument: PC keeps loadedBin_.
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
