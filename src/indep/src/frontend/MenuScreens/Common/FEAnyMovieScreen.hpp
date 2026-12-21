#pragma once
#include "FEMenuScreen.hpp"
#include "../../SubTitle.hpp"

// Shared native declaration; header placement is provisional.
class FEAnyMovieScreen : public MenuScreen
{
public:
    FEAnyMovieScreen(ScreenConstructorData*);~FEAnyMovieScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void LaunchMovie(const char*);static void LaunchMovie(const char*,const char*);
    static void DismissMovie();static void SetMovieName(const char*);static void PlaySafehouseIntroMovie();
    static MenuScreen* Create(ScreenConstructorData*);
private:
    friend class uiRepSheetRivalFlow;
    static char MovieFilename[64],ReturnToPackageName[64];
    SubTitler mSubtitler;bool bHidGarage;
    bool allowControllerErrorBeforeMovie_; // R21 provisional spelling, native+4D.
};
