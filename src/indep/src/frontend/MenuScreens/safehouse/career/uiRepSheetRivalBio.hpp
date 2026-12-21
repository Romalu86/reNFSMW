#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
class uiRepSheetRivalBio : public MenuScreen
{
public:
    uiRepSheetRivalBio(ScreenConstructorData*);~uiRepSheetRivalBio() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void RefreshHeader();
private:
    void Setup();bool bIsInGame;FEImage *pRivalImg,*pTagImg,*pBGImg;
    uiRepSheetRivalStreamer RivalStreamer;
};

inline uiRepSheetRivalBio::~uiRepSheetRivalBio()
{

}
