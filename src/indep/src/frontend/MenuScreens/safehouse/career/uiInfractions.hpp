#pragma once
#include "../../common/FEMenuScreen.hpp"
class FECareerRecord;
class PostPursuitInfractionsScreen : public MenuScreen
{
public:
    PostPursuitInfractionsScreen(ScreenConstructorData* sd);~PostPursuitInfractionsScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    static MenuScreen* Create(ScreenConstructorData* sd);static void TextureLoadedCallback(unsigned int arg);
private:
    void NotifyBustedTextureLoaded();unsigned int CalcBustedTexture();
    FECareerRecord* WorkingCareerRecord;bool bStrikeLimitReached;
    int AmountToPay,AmountPlayerHas;bool bHasMarker;unsigned int BustedTexture;bool bFirstTimeBusted;
};


inline void PostPursuitInfractionsScreen::TextureLoadedCallback(unsigned int parameter)
{ reinterpret_cast<PostPursuitInfractionsScreen*>(parameter)->NotifyBustedTextureLoaded(); }

#include "../../../../../bware/inc/bware.hpp"

inline MenuScreen* PostPursuitInfractionsScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("uiInfractions.hpp",__LINE__) PostPursuitInfractionsScreen(sd);
}
