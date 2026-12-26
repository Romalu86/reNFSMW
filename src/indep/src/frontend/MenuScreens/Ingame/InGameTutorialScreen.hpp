#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
extern bool inGameMoviePlaying_;
#include "../../SubTitle.hpp"
class InGameAnyTutorialScreen : public MenuScreen
{
public:
    InGameAnyTutorialScreen(ScreenConstructorData* sd);~InGameAnyTutorialScreen() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static void LaunchMovie(const char* movieName,const char* returnPackage);
    static void DismissMovie();static void SetMovieName(const char* filename);static MenuScreen* Create(ScreenConstructorData* sd);
private:
    static char MovieFilename[64];SubTitler tutorialSubtitler_;
    bool allowControllerErrorBeforeMovie_;
};

inline InGameAnyTutorialScreen::~InGameAnyTutorialScreen()
{
    inGameMoviePlaying_=false;
    FEManager::Get()->AllowControllerError(allowControllerErrorBeforeMovie_);
}
