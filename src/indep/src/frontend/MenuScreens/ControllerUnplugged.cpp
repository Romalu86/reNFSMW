#include "common/FEMenuScreen.hpp"
#include "loading/FEBootFlowManager.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
int FEngMapJoyParamToJoyport(int);char* GetLocalizedString(unsigned int);
class ControllerUnplugged : public MenuScreen
{
public:
    ControllerUnplugged(ScreenConstructorData*);~ControllerUnplugged() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup();int port;
};


ControllerUnplugged::ControllerUnplugged(ScreenConstructorData* sd):MenuScreen(sd),port(sd->Arg)
{ FEPrintf(GetPackageName(),0xB244CF71u,GetLocalizedString(0x54EEFEC2u),port+1); }

ControllerUnplugged::~ControllerUnplugged() {}


#pragma inline_depth(0)
void ControllerUnplugged::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if(msg!=0xEBFCDA65u)return;
    if(port==-1)BootFlowManager::Get()->JumpToHead();
    else cFEng::Get()->PopErrorPackage(FEngMapJoyParamToJoyport(param1));
}
#pragma inline_depth()
