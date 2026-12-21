#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include "../../../../ecstasy/Texture.hpp"
class GRaceParameters;
class uiRepSheetRival : public MenuScreen
{
public:
    uiRepSheetRival(ScreenConstructorData*);~uiRepSheetRival() ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void RefreshHeader();
private:
    void Setup();void SetupRace(unsigned int,GRaceParameters*);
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
