#pragma once
#include "../../common/FEMenuScreen.hpp"
class FECareerRecord;
class PostPursuitInfractionsScreen : public MenuScreen
{
public:
    PostPursuitInfractionsScreen(ScreenConstructorData*);~PostPursuitInfractionsScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static MenuScreen* Create(ScreenConstructorData*);static void TextureLoadedCallback(unsigned int);
private:
    void NotifyBustedTextureLoaded();unsigned int CalcBustedTexture();
    FECareerRecord* WorkingCareerRecord;bool bStrikeLimitReached;
    int AmountToPay,AmountPlayerHas;bool bHasMarker;unsigned int BustedTexture;bool bFirstTimeBusted;
};


inline void PostPursuitInfractionsScreen::TextureLoadedCallback(unsigned int parameter)
{ reinterpret_cast<PostPursuitInfractionsScreen*>(parameter)->NotifyBustedTextureLoaded(); }

#include "../../../../../bware/inc/bware.hpp"
static_assert(sizeof(PostPursuitInfractionsScreen)==72,"Native allocating infraction screen geometry");
inline MenuScreen* PostPursuitInfractionsScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("uiInfractions.hpp",__LINE__) PostPursuitInfractionsScreen(sd);
}
