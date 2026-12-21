#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
extern bool inGameMoviePlaying_; // R21 provisional global91CF68.
#include "../../SubTitle.hpp"
class InGameAnyTutorialScreen : public MenuScreen
{
public:
    InGameAnyTutorialScreen(ScreenConstructorData*);~InGameAnyTutorialScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void LaunchMovie(const char*,const char*);
    static void DismissMovie();static void SetMovieName(const char*);static MenuScreen* Create(ScreenConstructorData*);
private:
    static char MovieFilename[64];SubTitler tutorialSubtitler_;
    bool allowControllerErrorBeforeMovie_; // R21 provisional spelling, native+4C.
};

inline InGameAnyTutorialScreen::~InGameAnyTutorialScreen()
{
    inGameMoviePlaying_=false;
    FEManager::Get()->AllowControllerError(allowControllerErrorBeforeMovie_);
}
