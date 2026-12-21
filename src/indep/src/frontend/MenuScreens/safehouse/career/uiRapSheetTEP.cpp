#include "../../../FEPackageManager.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../feng/FEPackage.h"
#include "../../../../feng/FEButtonMap.h"
#include "../../../../feng/FEGroup.h"
#include "../../../../misc/Timer.hpp"
unsigned int PursuitCarDisplayHash(unsigned int);
#include "uiRapSheetTEP.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);

uiRapSheetTEP::uiRapSheetTEP(ScreenConstructorData* sd) : UIWidgetMenu(sd),button_pressed(0),num_pursuits(0)
{
    focusedButtonHash_=0;
    Setup();
}

void uiRapSheetTEP::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case 0x0C407210u:button_pressed=pobj->NameHash;break;
    case 0x08B84A5Cu:button_pressed=FEngGetCurrentButton(GetPackageName())->NameHash;break;
    case 0x35F8620Bu: {
        if (!num_pursuits) break;
        unsigned char button=FEngGetLastButton(GetPackageName());if (!button) button=1;
        FEngSetCurrentButton(GetPackageName(),FEngHashString("BUTTON_%d",button));break;
    }
    case 0x406415E3u:if (num_pursuits) cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);break;
    case 0x72619778u:
        if (pobj && pobj->NameHash==0xCDA0A66Bu) FEngSetCurrentButton(GetPackageName(),FEngHashString("BUTTON_%d",num_pursuits));
        break;
    case 0x911C0A4Bu:
        if (pobj && pobj->NameHash==FEngHashString("BUTTON_%d",num_pursuits)) FEngSetCurrentButton(GetPackageName(),0xCDA0A66Bu);
        break;
    case 0x7EABCA56u:
        if (focusedButtonHash_!=pobj->NameHash) FEngSetCurrentButton(GetPackageName(),pobj->NameHash);
        else cFEng::Get()->QueuePackageMessage(0x0C407210u,GetPackageName(),pobj);
        break;
    case 0xABC08912u:focusedButtonHash_=pobj->NameHash;break;
    case 0xE1FDE1D1u: {
        unsigned int index=button_pressed-0xCDA0A66Bu;
        if (index<=4) { cFEng::Get()->QueuePackageSwitch("RapSheetPD.fng",static_cast<int>(index),0,false);FEngSetLastButton(GetPackageName(),static_cast<unsigned char>(index+1)); }
        else { cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);FEngSetLastButton(GetPackageName(),1); }
        break;
    }
    }
}


void uiRapSheetTEP::Setup()
{
    UserProfile* profile=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),0x1232703A,GetLocalizedString(0xE21D083Cu),profile->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),static_cast<int>(0xE3DA78E7u),GetLocalizedString(0x6031106Eu),profile->GetProfileName());
    FEPrintf(GetPackageName(),static_cast<int>(0xE3DA78E8u),GetLocalizedString(0x364E4525u),profile->PlayersCarStable.GetTotalBounty());
    for (int index=0;index<5;++index)
    {
        const unsigned int number=index+1;
        const TopEvadedPursuitDetail& pursuit=profile->GetHighScores()->GetTopEvadedPursuitScores(static_cast<unsigned short>(index));
        if (pursuit.Length)
        {
            Timer timer(pursuit.Length);
            char duration[64];
            timer.PrintToString(duration,0);
            FEPrintf(GetPackageName(),FEngHashString("CAR_USED_%d",number),GetLocalizedString(0x69EAB50Fu),GetLocalizedString(PursuitCarDisplayHash(pursuit.CarNameHash)));
            FEPrintf(GetPackageName(),FEngHashString("BOUNTY_%d",number),GetLocalizedString(0x060C058Au),pursuit.Bounty);
            FEPrintf(GetPackageName(),FEngHashString("PURSUIT_ID_%d",number),GetLocalizedString(0x41474FB1u),pursuit.PursuitName);
            FEPrintf(GetPackageName(),FEngHashString("PURSUIT_LENGTH_%d",number),GetLocalizedString(0x36175146u),duration);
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
                if (match) match->Flags|=0x04000000u;
            }
            FEPrintf(GetPackageName(),FEngHashString("CAR_USED_%d",number),GetLocalizedString(0xE3274304u));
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
            FEObject* object=package->FindObjectByHash(hash);
            if (!object) return;
            object->Flags|=0x02400001u;
            if (object->Type==FE_Group)
            {
                FEGroup* group=static_cast<FEGroup*>(object);
                FEObject* child=group->GetFirstChild();
                const int count=static_cast<int>(group->GetNumChildren());
                for (int index=0;index<count;++index)
                {
                    FEngSetInvisible(child);
                    child=static_cast<FEObject*>(child->GetNext());
                }
            }
        } };
        Panel::Hide(*this,0xEB5E7757u);
        Panel::Hide(*this,0x73DCB662u);
    }
}
