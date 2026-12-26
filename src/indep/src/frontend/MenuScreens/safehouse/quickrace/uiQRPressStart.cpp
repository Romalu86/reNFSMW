#include "../../../../Identifiers/Menus.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../FEManager.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include <cstdint>
#pragma data_seg(push, ".data$W15")
const char* gTUTORIAL_MOVIE_TOLLBOOTH="tollbooth_tutorial";
#pragma data_seg(pop)
char* GetLocalizedString(unsigned int string_label);
int FEngMapJoyParamToJoyport(int feng_param);
int FEngMapJoyportToJoyParam(int joyport);
class uiQRPressStart : public MenuScreen
{
public:
    uiQRPressStart(ScreenConstructorData* sd);~uiQRPressStart() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();
    int iPlayerNum,param;
};

uiQRPressStart::uiQRPressStart(ScreenConstructorData* sd)
    : MenuScreen(sd),iPlayerNum(sd->Arg),param(0)
{
    Setup();
}
uiQRPressStart::~uiQRPressStart() {}
void uiQRPressStart::Setup()
{
    FEPrintf(GetPackageName(),FE_KEY_MAIN_BODY,GetLocalizedString(FE_TEXT_PLAYER_PRESS_START_BUTTON),static_cast<unsigned int>(iPlayerNum)+1u);
}
void uiQRPressStart::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if (msg==FE_MSG_PAD_START_RELEASED)
    {
        int joyPort=FEngMapJoyParamToJoyport(static_cast<int>(param1));
        if (iPlayerNum==1 && joyPort==FEDatabase->GetPlayersJoystickPort(0)) return;
        FEDatabase->SetPlayersJoystickPort(iPlayerNum,static_cast<signed char>(joyPort));
        param=static_cast<int>(param1);
        if (param&1) param=1;
        if (param&2) param=2;
        if (param&4) param=4;
        if (param&8) param=8;
        FEManager::Get()->AllowControllerError(true);
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
    }
    else if (msg==FE_KEY_EXIT_COMPLETE)
        cFEng::Get()->QueuePackageSwitch("Car_Select.fng",iPlayerNum,static_cast<unsigned int>(param),false);
    else if (msg==FE_KEY_PAD_BACK)
    {
        if (iPlayerNum==1)
            cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,static_cast<unsigned int>(FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0))),false);
        else if (FEDatabase->IsQuickRaceMode() && FEDatabase->iNumPlayers==2 && FEDatabase->RaceMode==static_cast<GRace::Type>(2))
            cFEng::Get()->QueuePackageSwitch("Track_Select.fng",0,0,false);
        else cFEng::Get()->QueuePackageSwitch("Track_Options.fng",0,0,false);
    }
}
