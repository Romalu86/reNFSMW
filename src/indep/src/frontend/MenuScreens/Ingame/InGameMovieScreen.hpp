#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
extern bool inGameMoviePlaying_; // R21 provisional global91CF68.
#include "../../SubTitle.hpp"
class InGameAnyMovieScreen : public MenuScreen
{
public:
    InGameAnyMovieScreen(ScreenConstructorData*);~InGameAnyMovieScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void LaunchMovie(const char*);
    static void DismissMovie();static void SetMovieName(const char*);static MenuScreen* Create(ScreenConstructorData*);
private:
    static char MovieFilename[64];SubTitler mSubtitler;
    bool allowControllerErrorBeforeMovie_; // R21 provisional spelling, native+4C.
};

inline InGameAnyMovieScreen::~InGameAnyMovieScreen()
{
    FEManager::Get()->AllowControllerError(allowControllerErrorBeforeMovie_);
    inGameMoviePlaying_=false;
}
