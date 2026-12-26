#include "../../../../Identifiers/FrontEndFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../FEPackageManager.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../feng/FEPackage.h"
#include "../../../../feng/FEButtonMap.h"
#include "../../../../feng/FEGroup.h"
#include "../../../../misc/Timer.hpp"
unsigned int PursuitCarDisplayHash(unsigned int key);
#include "uiRapSheetTEP.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);

uiRapSheetTEP::uiRapSheetTEP(ScreenConstructorData* sd) : UIWidgetMenu(sd),button_pressed(0),num_pursuits(0)
{
    focusedButtonHash_=0;
    Setup();
}

void uiRapSheetTEP::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case FE_KEY_BUTTON_PRESSED:button_pressed=pobj->NameHash;break;
    case FE_RAP_SHEET_UPDATE_RECORD:button_pressed=FEngGetCurrentButton(GetPackageName())->NameHash;break;
    case FE_KEY_INIT_COMPLETE: {
        if (!num_pursuits) break;
        unsigned char button=FEngGetLastButton(GetPackageName());if (!button) button=1;
        FEngSetCurrentButton(GetPackageName(),FEngHashString("BUTTON_%d",button));break;
    }
    case FE_MSG_PAD_ACCEPT:if (num_pursuits) cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);break;
    case FE_KEY_PAD_UP:
        if (pobj && pobj->NameHash==FE_KEY_MARKER_BUTTON1) FEngSetCurrentButton(GetPackageName(),FEngHashString("BUTTON_%d",num_pursuits));
        break;
    case FE_KEY_PAD_DOWN:
        if (pobj && pobj->NameHash==FEngHashString("BUTTON_%d",num_pursuits)) FEngSetCurrentButton(GetPackageName(),FE_KEY_MARKER_BUTTON1);
        break;
    case FE_KEY_HANDLE_MOUSE_OBJECT:
        if (focusedButtonHash_!=pobj->NameHash) FEngSetCurrentButton(GetPackageName(),pobj->NameHash);
        else cFEng::Get()->QueuePackageMessage(FE_KEY_BUTTON_PRESSED,GetPackageName(),pobj);
        break;
    case FE_KEY_BUTTON_HIGHLIGHT:focusedButtonHash_=pobj->NameHash;break;
    case FE_KEY_EXIT_COMPLETE: {
        unsigned int index=button_pressed-FE_KEY_MARKER_BUTTON1;
        if (index<=4) { cFEng::Get()->QueuePackageSwitch("RapSheetPD.fng",static_cast<int>(index),0,false);FEngSetLastButton(GetPackageName(),static_cast<unsigned char>(index+1)); }
        else { cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);FEngSetLastButton(GetPackageName(),1); }
        break;
    }
    }
}

void uiRapSheetTEP::Setup()
{
    UserProfile* profile=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE_INT,GetLocalizedString(FE_TEXT_CASE_FILE),profile->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),static_cast<int>(FE_RAP_SHEET_NAME),GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),profile->GetProfileName());
    FEPrintf(GetPackageName(),static_cast<int>(FE_RAP_SHEET_BOUNTY),GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY),profile->PlayersCarStable.GetTotalBounty());
    for (int index=0;index<5;++index)
    {
        const unsigned int number=index+1;
        const TopEvadedPursuitDetail& pursuit=profile->GetHighScores()->GetTopEvadedPursuitScores(static_cast<unsigned short>(index));
        if (pursuit.Length)
        {
            Timer timer(pursuit.Length);
            char duration[64];
            timer.PrintToString(duration,0);
            FEPrintf(GetPackageName(),FEngHashString("CAR_USED_%d",number),GetLocalizedString(FE_TEXT_CAR_USED),GetLocalizedString(PursuitCarDisplayHash(pursuit.CarNameHash)));
            FEPrintf(GetPackageName(),FEngHashString("BOUNTY_%d",number),GetLocalizedString(FE_TEXT_PHOTO_FINISH_BOUNTY),pursuit.Bounty);
            FEPrintf(GetPackageName(),FEngHashString("PURSUIT_ID_%d",number),GetLocalizedString(FE_TEXT_ID),pursuit.PursuitName);
            FEPrintf(GetPackageName(),FEngHashString("PURSUIT_LENGTH_%d",number),GetLocalizedString(FE_TEXT_LENGTH),duration);
            ++num_pursuits;
        }
        else
        {
            const unsigned int hash=FEngHashString("BUTTON_%d",number);
            if (FEPackage* package=FEPackageManager::Get()->FindPackage(GetPackageName()))
            {
                FEButtonMap* buttons=package->GetButtonMap();
                FEObject* match=0;
                for (unsigned int button=0;button<buttons->GetCount();++button)
                    if (buttons->GetButton(button)->NameHash==hash) match=buttons->GetButton(button);
                if (match) match->Flags|=FF_IGNORE_BUTTON;
            }
            FEPrintf(GetPackageName(),FEngHashString("CAR_USED_%d",number),GetLocalizedString(FE_TEXT_CLEAN_RECORD_UPPER));
            FEPrintf(GetPackageName(),FEngHashString("BOUNTY_%d",number),"");
            FEPrintf(GetPackageName(),FEngHashString("PURSUIT_ID_%d",number),"");
            FEPrintf(GetPackageName(),FEngHashString("PURSUIT_LENGTH_%d",number),"");
        }
    }
    if (!num_pursuits)
    {
        struct Panel { static __forceinline void Hide(uiRapSheetTEP& menu,unsigned int hash)
        {
            if (!menu.GetPackageName()) return;
            FEPackage* package=cFEng::Get()->FindPackage(menu.GetPackageName());
            if (!package) return;
            FEObject* feObject=package->FindObjectByHash(hash);
            if (!feObject) return;
            feObject->Flags|=FE_DIRTY_CODE_AND_HIDDEN;
            if (feObject->Type==FE_Group)
            {
                FEGroup* feGroup=static_cast<FEGroup*>(feObject);
                FEObject* child=feGroup->GetFirstChild();
                const int count=static_cast<int>(feGroup->GetNumChildren());
                for (int index=0;index<count;++index)
                {
                    FEngSetInvisible(child);
                    child=static_cast<FEObject*>(child->GetNext());
                }
            }
        } };
        Panel::Hide(*this,FE_RAP_SHEET_PURSUIT_PANEL_LEFT);
        Panel::Hide(*this,FE_RAP_SHEET_PURSUIT_PANEL_RIGHT);
    }
}
