#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData*);~FadeScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static bool IsFadeScreenOn();
};

FadeScreen::FadeScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{

}

FadeScreen::~FadeScreen()
{

}

void FadeScreen::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(msg==0x83323AEB) FEManager::Get()->SuppressControllerError(true);
    else if(msg==0xC7D61AC7) FEManager::Get()->SuppressControllerError(false);
}

bool FadeScreen::IsFadeScreenOn()
{
    if (FEngIsScriptSet("FadeScreen.fng",0x027FF2DC,0x5079C8F8)) return true;
    return false;
}
