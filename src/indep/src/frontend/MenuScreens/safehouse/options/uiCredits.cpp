#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuObjects.hpp"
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
char* GetLanguageName(eLanguages language);
void PcAdvanceEndGameScreens();

uiCredits::uiCredits(ScreenConstructorData* sd)
    : MenuScreen(sd), initComplete_(false), prototypeStr_(0), pendingDelete_(0)
{
    if ((FEDatabase->GetGameMode() & FE_GAME_MODE_END_GAME) == 0)
    {
        FEngSetInvisible(GetPackageName(),FE_KEY_CREDITS_PRIMARY);
        cFEng::Get()->SendPackageNotification(FE_MSG_EMPTY_KEYBOARD_TEXT,GetPackageName(),0);
    }
    else
    {
        FEngSetInvisible(GetPackageName(),FE_KEY_CREDITS_SECONDARY);
        cFEng::Get()->SendPackageNotification(FE_KEY_CREDITS_FINISHED,GetPackageName(),0);
    }
}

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

void uiCredits::NotificationMessage(unsigned int message, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    switch (message)
    {
    case FE_MSG_PAD_ACCEPT:
        if (!(FEDatabase->GetGameMode() & FE_GAME_MODE_END_GAME)) break;

    case FE_KEY_PAD_BACK:
        for (FEPackage* package = cFEng::Get()->GetEngine()->GetPackageList()->GetFirstPackage();
             package; package = package->GetNext())
            cFEng::Get()->GetEngine()->QueueMessage(FE_KEY_LEAVE_SCREEN, 0, package,
                reinterpret_cast<FEObject*>(-4), 0);
        break;
    case FE_KEY_INIT_COMPLETE:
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
    case FE_KEY_CREDITS_DELETE: pendingDelete_ = reinterpret_cast<FEObject*>(param1); break;
    case FE_KEY_CREDITS_CLOSING:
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
                string->SetScript(FEHashUpper((FEDatabase->GetGameMode() & FE_GAME_MODE_END_GAME)
                    ? "RollCredit_ENDGAME" : "RollCredit"), false);
                GetPackage()->AddObject(string);
            }
        }
        break;
    case FE_KEY_EXIT_COMPLETE:
        uf_.Unload();
        initComplete_ = false;
        if (FEDatabase->GetGameMode() & FE_GAME_MODE_END_GAME) PcAdvanceEndGameScreens();
        else cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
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
