#include "uiCredits.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../FEngRender.hpp"
#include "../../../../feng/FEngine.h"
#include "../../../../feng/FEString.h"
#include "../../../../misc/BuildRegion.hpp"
enum eLanguages;
eLanguages GetCurrentLanguage();
char* GetLanguageName(eLanguages);
void PcAdvanceEndGameScreens();

uiCredits::uiCredits(ScreenConstructorData* sd)
    : MenuScreen(sd), initComplete_(false), prototypeStr_(0), pendingDelete_(0)
{
    if ((FEDatabase->GetGameMode() & 0x40000u) == 0)
    {
        FEngSetInvisible(GetPackageName(),0xEB4CF244u);
        cFEng::Get()->SendPackageNotification(0x8CB81F09u,GetPackageName(),0);
    }
    else
    {
        FEngSetInvisible(GetPackageName(),0x0BF41045u);
        cFEng::Get()->SendPackageNotification(0x3111B806u,GetPackageName(),0);
    }
}

// Existing PC end-game sequence boundary00532DD0. The variable's original
// spelling remains unproved; its binding is0091CA54.
// Native91CA54 is a single zero-filled32-bit end-game sequence index.
unsigned int pcEndGameScreenIndex;
void PcAdvanceEndGameScreens()
{
    unsigned int previous = pcEndGameScreenIndex++;
    switch (previous)
    {
        case 0: cFEng::Get()->QueuePackageSwitch("Credits.fng", 0, 0, false); break;
        case 1: cFEng::Get()->QueuePackageSwitch("RapSheetLogin_ENDGAME.fng", 0, 0, false); break;
        case 2: cFEng::Get()->QueuePackageSwitch("RapSheetLogin2_ENDGAME.fng", 0, 0, false); break;
        case 3: cFEng::Get()->QueuePackageSwitch("RapSheetMain_ENDGAME.fng", 0, 0, false); break;
        case 4: cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false); break;
    }
}

void uiCredits::NotificationMessage(unsigned int message, FEObject*, unsigned int param1, unsigned int)
{
    switch (message)
    {
    case 0x406415E3u:
        if (!(FEDatabase->GetGameMode() & 0x40000u)) break;
        // The accept and back messages enqueue the same package broadcast.
        
    case 0x911AB364u:
        for (FEPackage* package = cFEng::Get()->GetEngine()->GetPackageList()->GetFirstPackage();
             package; package = package->GetNext())
            cFEng::Get()->GetEngine()->QueueMessage(0x587C018Bu, 0, package,
                reinterpret_cast<FEObject*>(-4), 0);
        break;
    case 0x35F8620Bu:
    {
        const char* language = GetLanguageName(GetCurrentLanguage());
        const char* prefix = "";
        if (static_cast<int>(GetCurrentLanguage()) == 0)
        {
            if (BuildRegion::IsAmerica()) prefix = "NA_";
            else if (BuildRegion::IsEurope()) prefix = "UK_";
            else language = "GERMAN";
        }
        char filename[32];
        FEngSNPrintf(filename, 32, "CREDITS\\%s%s.TXT", prefix, language);
        uf_.Load(filename);
        uf_.LineWrap(45);
        prototypeStr_ = FEngFindString(GetPackageName(), FEHashUpper("CreditsArea"));
        initComplete_ = true;
        break;
    }
    case 0x29161540u: pendingDelete_ = reinterpret_cast<FEObject*>(param1); break;
    case 0xE6E946B8u:
        if (initComplete_)
        {
            short* line = uf_.Next();
            if (!line) line = uf_.First();
            if (line)
            {
                FEString* string = static_cast<FEString*>(prototypeStr_->Clone(false));
                string->Cached = 0;
                *string->GetObjData() = *prototypeStr_->GetObjData();
                string->SetString(line);
                string->SetScript(FEHashUpper((FEDatabase->GetGameMode() & 0x40000u)
                    ? "RollCredit_ENDGAME" : "RollCredit"), false);
                GetPackage()->AddObject(string);
            }
        }
        break;
    case 0xE1FDE1D1u:
        uf_.Unload();
        initComplete_ = false;
        if (FEDatabase->GetGameMode() & 0x40000u) PcAdvanceEndGameScreens();
        else cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
        break;
    case 0xC98356BAu:
        if (pendingDelete_)
        {
            GetPackage()->RemoveObject(pendingDelete_);
            cFEngRender::mInstance->RemoveCachedRender(pendingDelete_, 0);
            delete pendingDelete_;
            pendingDelete_ = 0;
        }
        break;
    }
}
