#include "../../../../Identifiers/Gameplay.hpp"
#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuObjects.hpp"
#include "uiCareerManager.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../Gameplay/GManager.h"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../feng/FEScript.h"
#include <new>
int FEngMapJoyParamToJoyport(int feng_param);

class CResumeCareer : public IconOption
{
public:
    CResumeCareer(unsigned int image,unsigned int name,unsigned int desc); ~CResumeCareer() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class CStartNewCareer : public IconOption
{
public:
    CStartNewCareer(unsigned int image,unsigned int name,unsigned int desc); ~CStartNewCareer() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class CLoadCareer : public IconOption
{
public:
    CLoadCareer(unsigned int image,unsigned int name,unsigned int desc); ~CLoadCareer() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};

CResumeCareer::CResumeCareer(unsigned int image, unsigned int name, unsigned int desc)
    : IconOption(image, name, desc) {}
CStartNewCareer::CStartNewCareer(unsigned int image, unsigned int name, unsigned int desc)
    : IconOption(image, name, desc) { SetReactImmediately(true); }
CLoadCareer::CLoadCareer(unsigned int image, unsigned int name, unsigned int desc)
    : IconOption(image, name, desc) { SetReactImmediately(true); }

template <class T>
static T* CreateCareerOption(unsigned int image, unsigned int name)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(image, name, 0); }
    catch (...) { ::operator delete[](memory); throw; }
}

void uiCareerManager::Setup()
{
    if (FEDatabase->GetCareerSettings()->HasCareerStarted())
    {
        if (!FEDatabase->GetCareerSettings()->IsGameOver())
            AddOption(::new ("CResumeCareer",0) CResumeCareer(FE_TEXTURE_MAIN_ICON_RESUMECAREER, FE_KEY_RESUME_CAREER,0));
        AddOption(::new ("CStartNewCareer",0) CStartNewCareer(FE_TEXTURE_MAIN_ICON_NEWCAREER, FE_KEY_START_NEW_CAREER,0));
    }
    else AddOption(::new ("CStartNewCareer",0) CStartNewCareer(FE_TEXTURE_MAIN_ICON_NEWCAREER, FE_KEY_START_CAREER,0));
    CLoadCareer* load = ::new ("CLoadCareer",0) CLoadCareer(FE_TEXTURE_GENERIC_ICON_LOAD, FE_KEY_LOAD,0);
    AddOption(load);
    if (FEDatabase->GetCareerSettings()->IsGameOver())
    {
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(), FEHashUpper("PC BACK")));
        SetInitialOption(Options.GetOptionIndex(load));
    }
    else SetInitialOption(FEngGetLastButton(GetPackageName()));
    FEngSetLanguageHash(GetPackageName(), FE_KEY_TITLE, FE_KEY_TITLE_CAREER);
    FEngSetLanguageHash(GetPackageName(), FE_KEY_TITLE_SHADOW, FE_KEY_TITLE_CAREER);
    if (FEDatabase->bProfileLoaded)
    {
        FEObject* profile = FEngResolvePackageObject(GetPackageName(), FE_KEY_CAREER_PROFILE);
        if (profile)
        {
            FEScript* script = profile->FindScript(FE_KEY_SHOW);
            if (script)
            {
                profile->SetScript(script, false);
                script->CurTime = 0;
            }
        }
        FEPrintf(GetPackageName(), static_cast<int>(FE_KEY_PLAYER_NAME), "%s", FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    RefreshHeader();
    FEDatabase->RefreshCurrentRide();
}

void CResumeCareer::React(const char* pkg_name, unsigned int message, FEObject* obj, unsigned int param1, unsigned int param2)
{
    if (message != FE_KEY_BUTTON_PRESSED) return;
    FEDatabase->SetPlayersJoystickPort(0, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
    FEDatabase->GetCareerSettings()->ResumeCareer();
    bool finished = false;
    if (!(FEDatabase->GetCareerSettings()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION))
    {
        GRaceDatabase& database = GRaceDatabase::Get();
        GRaceParameters* race = database.GetRaceFromHash(Attrib::StringHash32("1.2.3"));
        finished = database.CheckRaceScoreFlags(race->GetEventHash(), GRaceDatabase::kCompleted_ContextCareer);
    }
    if (FEDatabase->GetCareerSettings()->CurrentBin == 16 || finished) return;
    GManager::Get().useAlternateFreeRoamStartMarker = true;
    cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
}

uiCareerManager::uiCareerManager(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup();
}

void uiCareerManager::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    if(msg==FE_KEY_EXIT_COMPLETE && PrevButtonMessage==FE_KEY_PAD_BACK)
    {
        if(FEDatabase->GetCareerSettings()->IsGameOver())
            cFEng::Get()->QueuePackageSwitch(GetPackageName(),0,0,false);
        else
        {
            FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER_MANAGER);
            cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        }
    }
    else if(msg==FE_KEY_MEMORY_CARD_OPERATION_COMPLETE) FEDatabase->RefreshCurrentRide();
    else if(msg==FE_MSG_UPDATE_GARAGE_CAMERA) GarageMainScreen::GetInstance()->UpdateCurrentCameraView(false);
}

CResumeCareer::~CResumeCareer()
{

}

CStartNewCareer::~CStartNewCareer()
{

}

CLoadCareer::~CLoadCareer()
{

}

void CStartNewCareer::React(const char* pkg_name,unsigned int data,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if(data==FE_KEY_BUTTON_PRESSED)
    {
        FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(FEngMapJoyParamToJoyport(static_cast<int>(param1))));
        if(!FEDatabase->GetCareerSettings()->HasCareerStarted() && FEDatabase->bProfileLoaded)
        {
            FEDatabase->GetCareerSettings()->StartNewCareer(true);
            cFEng::Get()->QueuePackageSwitch(pkg_name,0,0,false);
        }
        else MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_CREATE_CAREER,0,0,0,0);
    }
}

void CLoadCareer::React(const char* pkg_name,unsigned int data,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if(data==FE_KEY_BUTTON_PRESSED)
    {
        FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(FEngMapJoyParamToJoyport(static_cast<int>(param1))));
        MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_LOAD_CAREER,0,0,FE_KEY_MEMORY_CARD_OPERATION_COMPLETE_INT,FE_KEY_MEMORY_CARD_OPERATION_CANCELLED);
    }
}
