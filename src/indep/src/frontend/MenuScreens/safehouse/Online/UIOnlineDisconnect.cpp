#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include "uiOnlineLogin.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../online/NetworkCore.hpp"

class CUIOnlineDisconnect : public MenuScreen
{
public:
    CUIOnlineDisconnect(ScreenConstructorData* sd);
    ~CUIOnlineDisconnect() ;
    void NotificationMessage(unsigned int msg, FEObject* obj,
                             unsigned int param1, unsigned int param2) ;
};

CUIOnlineDisconnect::CUIOnlineDisconnect(ScreenConstructorData* sd) : MenuScreen(sd)
{
}

CUIOnlineDisconnect::~CUIOnlineDisconnect()
{
}

void CUIOnlineDisconnect::NotificationMessage(unsigned int msg , FEObject* obj ,
                                             unsigned int param1 , unsigned int param2 )
{
}

MenuScreen* CreateOnlineDisconnectBG(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineDisconnectBG", 0) CUIOnlineDisconnect(sd);
}

void ExitOnlineMode(const char* currentPackageName)
{
    NetworkCore::Instance().Destroy();
    delete OnlineLoginScreenManager::pInstance;
    OnlineLoginScreenManager::pInstance=0;
    if (currentPackageName != 0)
    {
        FEPackageList* list = cFEng::Get()->GetEngine()->GetPackageList();
        FEPackage* fePackage = list ? list->GetLastPackage() : 0;
        while (fePackage && !fePackage->GetControlMask()) fePackage = fePackage->GetPrev();
        if (fePackage != 0 && bStrCmp(fePackage->GetName(), currentPackageName) != 0)
            cFEng::Get()->QueueChildPackagePops(currentPackageName);
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng", 0, FE_MSG_ALL_PLAYERS, false);
    }
}
