#include "../../common/FEMenuScreen.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../FEManager.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include <cstdint>
#pragma data_seg(push, ".data$W15")
const char* gTUTORIAL_MOVIE_TOLLBOOTH="tollbooth_tutorial";
#pragma data_seg(pop)
char* GetLocalizedString(unsigned int);
int FEngMapJoyParamToJoyport(int);
int FEngMapJoyportToJoyParam(int);
class uiQRPressStart : public MenuScreen
{
public:
    uiQRPressStart(ScreenConstructorData*);~uiQRPressStart() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
    FEPrintf(GetPackageName(),0xB244CF71u,GetLocalizedString(0x63F6A01Cu),static_cast<unsigned int>(iPlayerNum)+1u);
}
void uiQRPressStart::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if (msg==0xEBFCDA65u)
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
        cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);
    }
    else if (msg==0xE1FDE1D1u)
        cFEng::Get()->QueuePackageSwitch("Car_Select.fng",iPlayerNum,static_cast<unsigned int>(param),false);
    else if (msg==0x911AB364u)
    {
        if (iPlayerNum==1)
            cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,static_cast<unsigned int>(FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0))),false);
        else if (FEDatabase->IsQuickRaceMode() && FEDatabase->iNumPlayers==2 && FEDatabase->RaceMode==static_cast<GRace::Type>(2))
            cFEng::Get()->QueuePackageSwitch("Track_Select.fng",0,0,false);
        else cFEng::Get()->QueuePackageSwitch("Track_Options.fng",0,0,false);
    }
}
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(uiQRPressStart)==52,"uiQRPressStart native size");
#endif
