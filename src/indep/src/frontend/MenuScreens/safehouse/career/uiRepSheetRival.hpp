#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include "../../../../ecstasy/Texture.hpp"
class GRaceParameters;
class uiRepSheetRival : public MenuScreen
{
public:
    uiRepSheetRival(ScreenConstructorData* sd);~uiRepSheetRival() ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    void RefreshHeader();
private:
    void Setup();void SetupRace(unsigned int index,GRaceParameters* race);
    static unsigned int PcGetDefeatedTextureHash();
    static void PcDefeatedLoaded(unsigned int parameter);
    bool bIsInGame,bMidRivalFlow,bOneOff;GRaceParameters* launch_race;
    FEImage *pRivalImg,*defeatedImage_,*defeatedBackground_,*pTagImg,*pBGImg;
    uiRepSheetRivalStreamer RivalStreamer;
};

inline uiRepSheetRival::~uiRepSheetRival()
{
    eWaitForStreamingTexturePackLoading(0);
    unsigned int hash=PcGetDefeatedTextureHash();
    eUnloadStreamingTexture(&hash,1);
}
