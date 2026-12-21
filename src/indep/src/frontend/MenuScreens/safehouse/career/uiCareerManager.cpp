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
int FEngMapJoyParamToJoyport(int);
// Original classes have own definition scopes in this CPP, not a new header.
class CResumeCareer : public IconOption
{
public:
    CResumeCareer(unsigned int,unsigned int,unsigned int); ~CResumeCareer() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class CStartNewCareer : public IconOption
{
public:
    CStartNewCareer(unsigned int,unsigned int,unsigned int); ~CStartNewCareer() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class CLoadCareer : public IconOption
{
public:
    CLoadCareer(unsigned int,unsigned int,unsigned int); ~CLoadCareer() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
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
            AddOption(::new ("CResumeCareer",0) CResumeCareer(0xC1C089CEu, 0xE072DB21u,0));
        AddOption(::new ("CStartNewCareer",0) CStartNewCareer(0xE7353BE7u, 0x17E18F87u,0));
    }
    else AddOption(::new ("CStartNewCareer",0) CStartNewCareer(0xE7353BE7u, 0x6005281Eu,0));
    CLoadCareer* load = ::new ("CLoadCareer",0) CLoadCareer(0x2287E063u, 0x0018ECFFu,0);
    AddOption(load);
    if (FEDatabase->GetCareerSettings()->IsGameOver())
    {
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(), FEHashUpper("PC BACK")));
        SetInitialOption(Options.GetOptionIndex(load));
    }
    else SetInitialOption(FEngGetLastButton(GetPackageName()));
    FEngSetLanguageHash(GetPackageName(), 0x03C458C1u, 0x8FFF61F2u);
    FEngSetLanguageHash(GetPackageName(), 0xB5C74226u, 0x8FFF61F2u);
    if (FEDatabase->bProfileLoaded)
    {
        FEObject* profile = FEngResolvePackageObject(GetPackageName(), 0xC87422F7u);
        if (profile)
        {
            FEScript* script = profile->FindScript(0x001CA7C0u);
            if (script)
            {
                profile->SetScript(script, false);
                script->CurTime = 0;
            }
        }
        FEPrintf(GetPackageName(), static_cast<int>(0xEB406FECu), "%s", FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    RefreshHeader();
    FEDatabase->RefreshCurrentRide();
}

void CResumeCareer::React(const char*, unsigned int message, FEObject*, unsigned int param1, unsigned int)
{
    if (message != 0x0C407210u) return;
    FEDatabase->SetPlayersJoystickPort(0, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
    FEDatabase->GetCareerSettings()->ResumeCareer();
    bool finished = false;
    if (!(FEDatabase->GetCareerSettings()->SpecialFlags & 0x4000u))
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
    if(msg==0xE1FDE1D1u && PrevButtonMessage==0x911AB364u)
    {
        if(FEDatabase->GetCareerSettings()->IsGameOver())
            cFEng::Get()->QueuePackageSwitch(GetPackageName(),0,0,false);
        else
        {
            FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER_MANAGER);
            cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        }
    }
    else if(msg==0x7E998E5Eu) FEDatabase->RefreshCurrentRide();
    else if(msg==0x1265ECE9u) GarageMainScreen::GetInstance()->UpdateCurrentCameraView(false);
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
    if(data==0x0C407210u)
    {
        FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(FEngMapJoyParamToJoyport(static_cast<int>(param1))));
        if(!FEDatabase->GetCareerSettings()->HasCareerStarted() && FEDatabase->bProfileLoaded)
        {
            FEDatabase->GetCareerSettings()->StartNewCareer(true);
            cFEng::Get()->QueuePackageSwitch(pkg_name,0,0,false);
        }
        else MemcardEnter(pkg_name,pkg_name,0x80063,0,0,0,0);
    }
}

void CLoadCareer::React(const char* pkg_name,unsigned int data,FEObject* obj ,unsigned int param1,unsigned int param2 )
{
    if(data==0x0C407210u)
    {
        FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(FEngMapJoyParamToJoyport(static_cast<int>(param1))));
        MemcardEnter(pkg_name,pkg_name,0x413,0,0,0x7E998E5E,0x8867412D);
    }
}
