#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
class uiRepSheetRivalBio : public MenuScreen
{
public:
    uiRepSheetRivalBio(ScreenConstructorData* sd);~uiRepSheetRivalBio() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    void RefreshHeader();
private:
    void Setup();bool bIsInGame;FEImage *pRivalImg,*pTagImg,*pBGImg;
    uiRepSheetRivalStreamer RivalStreamer;
};

inline uiRepSheetRivalBio::~uiRepSheetRivalBio()
{

}
