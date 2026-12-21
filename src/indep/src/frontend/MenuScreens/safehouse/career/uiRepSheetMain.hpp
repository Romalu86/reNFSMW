#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class RepSheetIcon : public IconOption
{
public:
    RepSheetIcon(unsigned int,unsigned int,unsigned int); ~RepSheetIcon() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
    unsigned int id;
};

inline RepSheetIcon::RepSheetIcon(unsigned int tex_hash,unsigned int name_hash,unsigned int the_id) : IconOption(tex_hash,name_hash,0),id(the_id)
{

}

inline RepSheetIcon::~RepSheetIcon()
{

}

#include "uiRepSheetRivalStreamer.hpp"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../../misc/ResourceLoader.hpp"
class uiRepSheetMain : public IconScrollerMenu
{
public:
    uiRepSheetMain(ScreenConstructorData*);~uiRepSheetMain() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void Setup() ;void ScrollRival(eScrollDir);
    void PcRefreshRival();
    bool bIsInGame,bBossAvailable,bBossBeaten;FEImage *pRivalImg,*pTagImg;
    unsigned int defeatedTextureHash_;uiRepSheetRivalStreamer RivalStreamer;
};

inline uiRepSheetMain::~uiRepSheetMain()
{
    unsigned int hash=defeatedTextureHash_;eUnloadStreamingTexture(&hash,1);
    WaitForResourceLoadingComplete();
}
