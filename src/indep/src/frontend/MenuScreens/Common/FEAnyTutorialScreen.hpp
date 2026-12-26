#pragma once
#include "FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../SubTitle.hpp"

class FEAnyTutorialScreen : public MenuScreen
{
public:
    FEAnyTutorialScreen(ScreenConstructorData* sd);~FEAnyTutorialScreen() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static void LaunchMovie(const char* movieName,const char* returnPackage);static void DismissMovie(bool sendMessage);static void SetMovieName(const char* filename);
    static MenuScreen* Create(ScreenConstructorData* sd);
private:
    static char MovieFilename[64];
    unsigned char PcUntouchedRegion[12];
    unsigned int PcTutorialState;
    SubTitler PcTutorialSubtitles;
    SubTitler& TutorialSubtitles()
    { return PcTutorialSubtitles; }
};

inline FEAnyTutorialScreen::~FEAnyTutorialScreen()
{
    FEManager::Get()->SetEATraxSecondButton();
}
