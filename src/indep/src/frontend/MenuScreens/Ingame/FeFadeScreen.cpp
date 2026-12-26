#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "../../../Identifiers/Vehicles.hpp"
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData* sd);~FadeScreen() ;
    void NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
    static bool IsFadeScreenOn();
};

FadeScreen::FadeScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{

}

FadeScreen::~FadeScreen()
{

}

void FadeScreen::NotificationMessage(unsigned int Message,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(Message==FE_MSG_FADE_SUPPRESS_CONTROLS) FEManager::Get()->SuppressControllerError(true);
    else if(Message==FE_MSG_FADE_ENABLE_CONTROLS) FEManager::Get()->SuppressControllerError(false);
}

bool FadeScreen::IsFadeScreenOn()
{
    if (FEngIsScriptSet("FadeScreen.fng",PAINT_COLOR_KEY_BLACK,FE_KEY_APPEAR_INT)) return true;
    return false;
}
