#pragma once
#include "FEMenuScreen.hpp"
#include "../../SubTitle.hpp"

class FEAnyMovieScreen : public MenuScreen
{
public:
    FEAnyMovieScreen(ScreenConstructorData* sd);~FEAnyMovieScreen() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static void LaunchMovie(const char* filename);static void LaunchMovie(const char* return_to_pkg,const char* filename);
    static void DismissMovie();static void SetMovieName(const char* filename);static void PlaySafehouseIntroMovie();
    static MenuScreen* Create(ScreenConstructorData* sd);
private:
    friend class uiRepSheetRivalFlow;
    static char MovieFilename[64],ReturnToPackageName[64];
    SubTitler mSubtitler;bool bHidGarage;
    bool allowControllerErrorBeforeMovie_;
};
