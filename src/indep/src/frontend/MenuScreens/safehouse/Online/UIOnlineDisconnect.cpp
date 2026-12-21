#include "../../common/FEMenuScreen.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include "uiOnlineLogin.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../online/NetworkCore.hpp"

// PC retains no instance tail: the original PS2 reconnect/dialog booleans are
// absent from the44-byte native object and its complete native lifecycle.
class CUIOnlineDisconnect : public MenuScreen
{
public:
    CUIOnlineDisconnect(ScreenConstructorData* sd);
    ~CUIOnlineDisconnect() ;
    void NotificationMessage(unsigned int msg, FEObject* obj,
                             unsigned int param1, unsigned int param2) ;
};

// PC 00520211..00520223: complete original constructor inlined in its factory.
CUIOnlineDisconnect::CUIOnlineDisconnect(ScreenConstructorData* sd) : MenuScreen(sd)
{
}

// PC 00512630; explicit original CPP destructor, deleting wrapper excluded.
CUIOnlineDisconnect::~CUIOnlineDisconnect()
{
}

// PC 00512640. The complete native method is an explicit no-op.
void CUIOnlineDisconnect::NotificationMessage(unsigned int msg , FEObject* obj ,
                                             unsigned int param1 , unsigned int param2 )
{
}

// PC 005201E0; original debugscalar factory and complete44-byte class.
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
        FEPackage* current = list ? list->GetLastPackage() : 0;
        while (current && !current->GetControlMask()) current = current->GetPrev();
        if (current != 0 && bStrCmp(current->GetName(), currentPackageName) != 0)
            cFEng::Get()->QueueChildPackagePops(currentPackageName);
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng", 0, 0xFF, false);
    }
}
