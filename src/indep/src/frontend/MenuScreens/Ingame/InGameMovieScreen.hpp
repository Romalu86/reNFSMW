#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
extern bool inGameMoviePlaying_;
#include "../../SubTitle.hpp"
class InGameAnyMovieScreen : public MenuScreen
{
public:
    InGameAnyMovieScreen(ScreenConstructorData* sd);~InGameAnyMovieScreen() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static void LaunchMovie(const char* filename);
    static void DismissMovie();static void SetMovieName(const char* filename);static MenuScreen* Create(ScreenConstructorData* sd);
private:
    static char MovieFilename[64];SubTitler mSubtitler;
    bool allowControllerErrorBeforeMovie_;
};

inline InGameAnyMovieScreen::~InGameAnyMovieScreen()
{
    FEManager::Get()->AllowControllerError(allowControllerErrorBeforeMovie_);
    inGameMoviePlaying_=false;
}
