#include "../../Identifiers/Menus.hpp"
#include "common/FEMenuScreen.hpp"
#include "loading/FEBootFlowManager.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
int FEngMapJoyParamToJoyport(int feng_param);char* GetLocalizedString(unsigned int string_label);
class ControllerUnplugged : public MenuScreen
{
public:
    ControllerUnplugged(ScreenConstructorData* sd);~ControllerUnplugged() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private: void Setup();int port;
};

ControllerUnplugged::ControllerUnplugged(ScreenConstructorData* sd):MenuScreen(sd),port(sd->Arg)
{ FEPrintf(GetPackageName(),FE_KEY_MAIN_BODY,GetLocalizedString(FE_TEXT_CONTROLLER_REMOVED),port+1); }

ControllerUnplugged::~ControllerUnplugged() {}

#pragma inline_depth(0)
void ControllerUnplugged::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if(msg!=FE_MSG_PAD_START_RELEASED)return;
    if(port==-1)BootFlowManager::Get()->JumpToHead();
    else cFEng::Get()->PopErrorPackage(FEngMapJoyParamToJoyport(param1));
}
#pragma inline_depth()
