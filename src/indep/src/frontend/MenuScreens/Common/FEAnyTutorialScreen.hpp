#pragma once
#include "FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../SubTitle.hpp"
// SubTitler is originally CPP-local; its existing shared declaration is reused.
// Native owned extent is92 bytes; untouched12-byte region begins at44,
// state is at56, and the original SubTitler is the member at60.
// The two Pc-prefixed field spellings remain descriptive until PS2 field proof.
class FEAnyTutorialScreen : public MenuScreen
{
public:
    FEAnyTutorialScreen(ScreenConstructorData*);~FEAnyTutorialScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void LaunchMovie(const char*,const char*);static void DismissMovie(bool);static void SetMovieName(const char*);
    static MenuScreen* Create(ScreenConstructorData*);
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
