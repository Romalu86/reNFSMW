#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class RepSheetIcon : public IconOption
{
public:
    RepSheetIcon(unsigned int tex_hash,unsigned int name_hash,unsigned int the_id); ~RepSheetIcon() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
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
    uiRepSheetMain(ScreenConstructorData* sd);~uiRepSheetMain() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    void Setup() ;void ScrollRival(eScrollDir dir);
    void PcRefreshRival();
    bool bIsInGame,bBossAvailable,bBossBeaten;FEImage *pRivalImg,*pTagImg;
    unsigned int defeatedTextureHash_;uiRepSheetRivalStreamer RivalStreamer;
};

inline uiRepSheetMain::~uiRepSheetMain()
{
    unsigned int hash=defeatedTextureHash_;eUnloadStreamingTexture(&hash,1);
    WaitForResourceLoadingComplete();
}
