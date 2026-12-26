#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#pragma section(".rdata", read)
#line 1
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../online/LobbyCore.hpp"
#include "../../../../online/LobbyLogin.hpp"
#include "../../../../online/ConnectionCore.hpp"
#include "../../../../world/OnlineManager.hpp"
#include "../../../../misc/BuildRegion.hpp"
#include "../../../../feng/FEScript.h"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include "../../../../feng/FEPackage.h"
#include "../../../../feng/FEngStandard.h"
#include "../online/uiOnlineLogin.hpp"
#include <new>
#include <cstring>
void ExitOnlineMode(const char* currentPackageName);
#pragma bss_seg(".bss$202")
OnlineLoginScreenManager* OnlineLoginScreenManager::pInstance;
#pragma bss_seg(MW_ZERO_SECTION)

void OnlineLoginScreenManager::CommitSuicide()
{ delete pInstance;pInstance=0; }

const char* gOL_NET_SELECT="UI_OLNetSelect.fng";

const char* gOL_LOGIN="UI_OLISPConnect.fng";

const char* gOL_AUTH_DNAS="UI_OLAuthDNAS.fng";

const char* gOL_EA_LOGIN="OLEALogin.fng";

const char* gOL_EA_TERMS="UI_OL_WebOffer2.fng";

const char* gOL_SELECT_PERSONA="OL_SelectPersona.fng";

const char* gOL_CREATE_USER_A="OL_Create_Account.fng";

const char* gOL_CREATE_USER_B="UI_OLX_Info_Sharing.fng";

const char* gOL_CREATE_ACCOUNT_COUNTRY="OL_Create_Account_Country.fng";

const char* gOL_PARENT_EMAIL="UI_OLAgeVerif.fng";

#pragma data_seg(push, ".data$513")
const char* gOL_USE_EXISTING="OL_UseExisting.fng";
#pragma data_seg(pop)

#pragma data_seg(push, ".data$514")
const char* g_ONLINE_MAIN_MENU="OL_MAIN.fng";
#pragma data_seg(pop)

#pragma data_seg(push, ".data$515")
const char* g_MAIN_MENU="MainMenu.fng";
#pragma data_seg(pop)

OnlineLoginScreenManager* OnlineLoginScreenManager::Instance() { return pInstance; }

OnlineLoginScreenManager::ScreenNode* OnlineLoginScreenManager::FindScreen(const char* pkg)
{
    for (ScreenNode* n=ScreenList.GetHead();n!=ScreenList.EndOfList();n=n->GetNext())
        if (bStrICmp(n->Package,pkg)==0) return n;
    return 0;
}

bool OnlineLoginScreenManager::IsFrontdoor(const char* name) { return bStrICmp(name,Frontdoor)==0; }

bool OnlineLoginScreenManager::IsBackdoor(const char* name) { return bStrICmp(name,Backdoor)==0; }

void OnlineLoginScreenManager::SetDefaultFlags()
{
    EALoginOutcome=OUTCOME_UNSET;
    EATermsAnswered=false; EATermsAccepted=false; NeedToAcceptEATerms=false;
    NeedToChoosePersona=false; HasChosenPersona=false; hasShownParentEmail=false;
    m_boDoContextLogin=false; NeedToChooseNetworkConfig=false; NeedToDNASAuthenticate=false;
}

void OnlineLoginScreenManager::Start(const char* from_pkg ,const char* first_screen)
{
    CurrentScreen=FindScreen(first_screen);
    cFEng::Get()->QueuePackageSwitch(CurrentScreen->Package,0,0,false);
}

void OnlineLoginScreenManager::ExitToScreen(const char* exit_to)
{
    cFEng::Get()->QueuePackageSwitch(exit_to,0,0,false);
    CommitSuicide();
}

void OnlineLoginScreenManager::ChangeToNextScreen()
{
    const char* new_pkg=(this->*CurrentScreen->ForwardFunction)();
    if (new_pkg) {
        CurrentScreen=FindScreen(new_pkg);
        cFEng::Get()->QueuePackageSwitch(new_pkg,0,0,false);
        if (IsBackdoor(new_pkg)) CommitSuicide();
    }
}

const char* OnlineLoginScreenManager::CalcNextScreenFromEALogin() { if (EALoginOutcome==WANTS_NEW_ACCOUNT) NeedToAcceptEATerms=true; return gOL_LOGIN; }

const char* OnlineLoginScreenManager::CalcNextScreenFromEATerms() { if (TOSFromCreateAccount) { TOSFromCreateAccount=false; return gOL_CREATE_USER_B; } return gOL_LOGIN; }

const char* OnlineLoginScreenManager::CalcNextScreenFromSelectPersona() { return gOL_LOGIN; }

const char* OnlineLoginScreenManager::CalcNextScreenFromCreateUserA() { if (!NeedToAcceptEATerms && EATermsAccepted) return gOL_CREATE_USER_B; TOSFromCreateAccount=true; return gOL_EA_TERMS; }

const char* OnlineLoginScreenManager::CalcNextScreenFromCreateUserB() { return gOL_LOGIN; }

const char* OnlineLoginScreenManager::CalcNextScreenFromUseExisting() { return gOL_LOGIN; }

const char* OnlineLoginScreenManager::CalcPrevScreenFromEALogin() { return g_MAIN_MENU; }

const char* OnlineLoginScreenManager::CalcPrevScreenFromEATerms() { return gOL_EA_LOGIN; }

const char* OnlineLoginScreenManager::CalcPrevScreenFromSelectPersona() { return gOL_EA_LOGIN; }

const char* OnlineLoginScreenManager::CalcPrevScreenFromCreateUserA() { return gOL_EA_LOGIN; }

const char* OnlineLoginScreenManager::CalcPrevScreenFromCreateUserB() { return gOL_CREATE_USER_A; }

const char* OnlineLoginScreenManager::CalcPrevScreenFromUseExisting() { return gOL_EA_LOGIN; }

#include "../../Common/feWidget.hpp"
class OL_CU_EnterBirthday : public FEDateWidget {
public:
    OL_CU_EnterBirthday(bool enabled);
    void Act(const char* parent_pkg,unsigned int data) ;
    void Draw() ;
    int GetMaxYear() ;
};

int OL_CU_EnterBirthday::GetMaxYear() { return 2000; }

void OL_CU_EnterBirthday::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_BIRTHDAY);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->birthDay==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEDateWidget::Draw();
}

void OL_CU_EnterBirthday::Act(const char* parent_pkg,unsigned int data)
{
    if (data==FE_KEY_BUTTON_PRESSED) {
        SetPackageName(parent_pkg);
        cFEng::Get()->QueuePackagePush("UI_DateEntry.fng",reinterpret_cast<int>(this),0,false);
    } else if (data==FE_KEY_CONFIRM_TEXT_ENTRY) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        GetDate(&settings->birthDay,&settings->birthMonth,&settings->birthYear);
    }
}

#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../../online/LobbyAccount.hpp"
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};


extern "C" __declspec(selectany) __declspec(allocate(".rdata")) char gCOUNTRY_CODES[241][3]={
    "CA",
    "CL",
    "FR",
    "FI",
    "GR",
    "DE",
    "KR",
    "ES",
    "GB",
    "US",
    "  ",
    "AF",
    "AL",
    "DZ",
    "AS",
    "AD",
    "AO",
    "AI",
    "AQ",
    "AG",
    "AR",
    "AM",
    "AW",
    "AU",
    "AT",
    "AZ",
    "BS",
    "BH",
    "BD",
    "BB",
    "BY",
    "BE",
    "BZ",
    "BJ",
    "BM",
    "BT",
    "BO",
    "BA",
    "BW",
    "BV",
    "BR",
    "IO",
    "VG",
    "BN",
    "BG",
    "BF",
    "BI",
    "KH",
    "CM",
    "CA",
    "CV",
    "KY",
    "CF",
    "TD",
    "CL",
    "CN",
    "CX",
    "CC",
    "CO",
    "KM",
    "CD",
    "CG",
    "CK",
    "CR",
    "HR",
    "CY",
    "CZ",
    "DK",
    "DJ",
    "DM",
    "DO",
    "TL",
    "EC",
    "EG",
    "SV",
    "GQ",
    "ER",
    "EE",
    "ET",
    "FO",
    "FK",
    "FJ",
    "FI",
    "FR",
    "GF",
    "PF",
    "TF",
    "GA",
    "GM",
    "GE",
    "DE",
    "GH",
    "GI",
    "GR",
    "GL",
    "GD",
    "GP",
    "GU",
    "GT",
    "GN",
    "GW",
    "GY",
    "HT",
    "HM",
    "HN",
    "HU",
    "IS",
    "IN",
    "ID",
    "IE",
    "IL",
    "IT",
    "CI",
    "JM",
    "JP",
    "JO",
    "KZ",
    "KE",
    "KI",
    "KR",
    "KW",
    "KG",
    "LA",
    "LV",
    "LB",
    "LS",
    "LR",
    "LI",
    "LT",
    "LU",
    "MK",
    "MG",
    "MW",
    "MY",
    "MV",
    "ML",
    "MT",
    "MH",
    "MQ",
    "MR",
    "MU",
    "YT",
    "MX",
    "FM",
    "MD",
    "MC",
    "MN",
    "MS",
    "MA",
    "MZ",
    "MM",
    "NA",
    "NR",
    "NP",
    "NL",
    "AN",
    "NC",
    "NZ",
    "NI",
    "NE",
    "NG",
    "NU",
    "NF",
    "MP",
    "NO",
    "OM",
    "PK",
    "PW",
    "PS",
    "PA",
    "PG",
    "PY",
    "PE",
    "PH",
    "PN",
    "PL",
    "PT",
    "PR",
    "QA",
    "RE",
    "RO",
    "RU",
    "RW",
    "WS",
    "SM",
    "ST",
    "SA",
    "SN",
    "CS",
    "SC",
    "SL",
    "SG",
    "SK",
    "SI",
    "SB",
    "SO",
    "ZA",
    "GS",
    "ES",
    "LK",
    "SH",
    "KN",
    "LC",
    "PM",
    "VC",
    "SR",
    "SJ",
    "SZ",
    "SE",
    "CH",
    "TW",
    "TJ",
    "TZ",
    "TH",
    "TG",
    "TK",
    "TO",
    "TT",
    "TN",
    "TR",
    "TM",
    "TC",
    "TV",
    "UG",
    "UA",
    "AE",
    "GB",
    "UM",
    "US",
    "UY",
    "VI",
    "UZ",
    "VU",
    "VA",
    "VE",
    "VN",
    "WF",
    "EH",
    "YE",
    "ZM",
    "ZW"
};

class OL_CU_AccountName : public FEInputWidget {
public:
    OL_CU_AccountName(char* init_string,int edit_mode,bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_EnterPassword : public FEInputWidget {
public:
    OL_CU_EnterPassword(char* init_string,int edit_mode,bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_ConfirmPassword : public FEInputWidget {
public:
    OL_CU_ConfirmPassword(char* init_string,int edit_mode,bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_EnterEmail : public FEInputWidget {
public:
    OL_CU_EnterEmail(char* init_string,int edit_mode,bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_Country : public FEInputWidget {
public:
    OL_CU_Country(bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_Gender : public FEToggleWidget {
public:
    OL_CU_Gender(bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_ShareInfo : public FEToggleWidget {
public:
    OL_CU_ShareInfo(bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OL_CU_InformEA : public FEToggleWidget {
public:
    OL_CU_InformEA(bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class UIOLParentalEmail : public FEInputWidget {
public:
    UIOLParentalEmail(const char* init_string,int edit_mode,bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OLUEForgotAccountName : public FEButtonWidget {
public:
    OLUEForgotAccountName(bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OLUEForgotPassword : public FEButtonWidget {
public:
    OLUEForgotPassword(bool enabled);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
};

class OLUEAAccountName : public FEInputWidget {
public:
    OLUEAAccountName(const char* init_string,unsigned int edit_mode,bool enabled);
    void Draw() ;
};

class OLUEAAccountPassword : public FEInputWidget {
public:
    OLUEAAccountPassword(const char* init_string,unsigned int edit_mode,bool enabled);
    void Draw() ;
};

class OL_CU_EnterEmailForRequest : public FEInputWidget {
public:
    OL_CU_EnterEmailForRequest(char* init_string,int edit_mode,bool enabled);
    void Draw() ;
private:
    char* pEmailData;
};

class OLSPPersonaThing : public FEInputWidget {
    friend class UISelectPersona;
public:
    OLSPPersonaThing(bool hasPersona,bool enabled,const char* init_string,unsigned int edit_mode);
    void Draw() ;
    void Act(const char* parent_pkg,unsigned int data) ;
private:
    bool bHasPersona;
};

void OL_CU_AccountName::Act(const char* parent_pkg,unsigned int data)
{
    FEInputWidget::Act(parent_pkg,data);
    if (data==FE_KEY_CONFIRM_TEXT_ENTRY) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName,GetInputText(),64);
}

void OL_CU_EnterPassword::Act(const char* parent_pkg,unsigned int data)
{
    if (data==FE_KEY_CONFIRM_TEXT_ENTRY) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->Password,GetInputText(),32);
    FEInputWidget::Act(parent_pkg,data);
}

void OL_CU_ConfirmPassword::Act(const char* parent_pkg,unsigned int data)
{
    if (data==FE_KEY_CONFIRM_TEXT_ENTRY) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->ConfirmPassword,GetInputText(),32);
    FEInputWidget::Act(parent_pkg,data);
}

void OL_CU_EnterEmail::Act(const char* parent_pkg,unsigned int data)
{
    FEInputWidget::Act(parent_pkg,data);
    if (data==FE_KEY_CONFIRM_TEXT_ENTRY) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->Email,GetInputText(),64);
}

void UIOLParentalEmail::Act(const char* parent_pkg,unsigned int data)
{
    FEInputWidget::Act(parent_pkg,data);
    if (data==FE_KEY_CONFIRM_TEXT_ENTRY) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail,GetInputText(),64);
}

void OL_CU_AccountName::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_EA_ACCOUNT_NAME);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName[0]==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),"%s",OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName);
}

void OL_CU_EnterPassword::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_ACCOUNT_PASSWORD);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->Password[0]==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),"*******");
}

void OL_CU_ConfirmPassword::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_CONFIRM_ACCOUNT_PASSWORD);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->ConfirmPassword[0]==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),"*******");
}

void UIOLParentalEmail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_GUARDIAN_EMAIL_ADDRESS);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail[0]==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),"%s",OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail);
}

void OL_CU_EnterEmail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_EMAIL_ADDRESS);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->Email[0]==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else if (bStrLen(OnlineLoginScreenManager::GetCreateAccountSettings()->Email)>18) {
        char tempbuf1[64];
        bStrNCpy(tempbuf1,OnlineLoginScreenManager::GetCreateAccountSettings()->Email,18);
        tempbuf1[18]=0;
        FEPrintf(GetDataObject(),"%s...",tempbuf1);
    } else FEPrintf(GetDataObject(),"%s",OnlineLoginScreenManager::GetCreateAccountSettings()->Email);
}

void OL_CU_Gender::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        settings->IsFemale=!settings->IsFemale;
    }
    bMovedLastUpdate=true;
    BlinkArrows(data); Draw();
}

void OL_CU_ShareInfo::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        settings->ShareInfo=!settings->ShareInfo;
    }
    bMovedLastUpdate=true;
    BlinkArrows(data); Draw();
}

void OL_CU_InformEA::Act(const char* parent_pkg,unsigned int data)
{
    if (data==FE_MSG_PAD_LEFT || data==FE_MSG_PAD_RIGHT) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        settings->InformEA=!settings->InformEA;
    }
    cFEng::Get()->SendGameNotification(FE_MSG_FEMSG_REFRESH_WIDGETS,parent_pkg,FE_MSG_ALL_PLAYERS_UINT);
    BlinkArrows(data); Draw();
}

void OL_CU_Gender::Draw()
{

    unsigned int hash=OnlineLoginScreenManager::GetCreateAccountSettings()->IsFemale?FE_KEY_FEMALE:FE_KEY_MALE;
    FEngAssignStringLanguage(GetDataObject(),hash);
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_GENDER);
}

void OL_CU_ShareInfo::Draw()
{
    Position();
    unsigned int hash=OnlineLoginScreenManager::GetCreateAccountSettings()->ShareInfo?FE_KEY_COMMON_YES:FE_KEY_COMMON_NO;
    FEngAssignStringLanguage(GetDataObject(),hash);
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_PARTNER_SHARING_OPT_IN);
}

void OL_CU_InformEA::Draw()
{
    Position();
    unsigned int hash=OnlineLoginScreenManager::GetCreateAccountSettings()->InformEA?FE_KEY_COMMON_YES:FE_KEY_COMMON_NO;
    FEngAssignStringLanguage(GetDataObject(),hash);
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_EA_MARKETING_OPT_IN);
}

void OL_CU_Country::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==FE_KEY_BUTTON_PRESSED)
        cFEng::Get()->QueuePackagePush("OL_Create_Account_Country.fng",reinterpret_cast<int>(this),0,false);
    else if (data==FE_KEY_CONFIRM_TEXT_ENTRY) OnlineLoginScreenManager::Instance()->EATermsAccepted=false;
}

void OL_CU_Country::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_KEY_COUNTRY);
    int countryIdx=OnlineLoginScreenManager::GetCreateAccountSettings()->CountryIndex;
    FEString* loginData=GetDataObject();
    if (countryIdx==-1) FEngAssignStringLanguage(loginData,FE_KEY_REQUIRED);
    else FEngAssignStringLanguage(loginData,FEngHashString("ON_CNTRY_%s",gCOUNTRY_CODES[countryIdx]));
}

void OLUEForgotAccountName::Draw() { FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_FORGOT_EA_ACCOUNT_NAME); }

void OLUEForgotPassword::Draw() { FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_FORGOT_PASSWORD); }

void OLUEForgotAccountName::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueuePackagePush("OL_ForgotAccountName.fng",0,0,false);
}

void OLUEForgotPassword::Act(const char* parent_pkg,unsigned int data)
{
    if (data!=FE_KEY_BUTTON_PRESSED) return;
    const char* name=FEDatabase->GetOnlineSettings()->GetLobbyAccountName();
    if (name[0]==0) {
        DialogInterface::ShowOneButton(parent_pkg,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_ACCOUNT_REQUIRED_FOR_RECOVERY));
        return;
    }
    LobbyAccount::Instance().RequestLostPassword(name,0,0);
    DialogInterface::ShowOneButton(parent_pkg,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PASSWORD_RECOVERY_SENT));
}

void OLUEAAccountName::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_ONLINE_LOGIN_EA_ACCOUNT_NAME);
    if (bStrLen(FEDatabase->GetOnlineSettings()->GetLobbyAccountName())==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),FEDatabase->GetOnlineSettings()->GetLobbyAccountName());
}

void OLUEAAccountPassword::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_KEY_PASSWORD);
    if (bStrLen(FEDatabase->GetOnlineSettings()->GetLobbyPassword())==0)
        FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),"*******");
}

void OL_CU_EnterEmailForRequest::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),FE_TEXT_EMAIL_ADDRESS);
    if (pEmailData && pEmailData[0]==0) FEngAssignStringLanguage(GetDataObject(),FE_KEY_REQUIRED);
    else FEPrintf(GetDataObject(),"%s",pEmailData);
}

void OLSPPersonaThing::Draw() { FEPrintf(GetTitleObject(),"                                "); FEPrintf(GetDataObject(),GetInputText()); }

void OLSPPersonaThing::Act(const char* parent_pkg,unsigned int data)
{
    if (!bHasPersona) FEInputWidget::Act(parent_pkg,data);
    else if (data==FE_KEY_BUTTON_PRESSED) cFEng::Get()->SendGameNotification(FE_MSG_PAD_ACCEPT,parent_pkg,FE_MSG_ALL_PLAYERS_UINT);
}

OL_CU_AccountName::OL_CU_AccountName(char* init_string,int edit_mode,bool enabled) : FEInputWidget(16,init_string,edit_mode,enabled)
{  }

OL_CU_EnterPassword::OL_CU_EnterPassword(char* init_string,int edit_mode,bool enabled) : FEInputWidget(16,init_string,edit_mode,enabled)
{  }

OL_CU_ConfirmPassword::OL_CU_ConfirmPassword(char* init_string,int edit_mode,bool enabled) : FEInputWidget(16,init_string,edit_mode,enabled)
{  }

OL_CU_EnterEmail::OL_CU_EnterEmail(char* init_string,int edit_mode,bool enabled) : FEInputWidget(50,init_string,edit_mode,enabled)
{  }

OL_CU_Country::OL_CU_Country(bool enabled) : FEInputWidget(2,"",0,enabled)
{  }

OL_CU_Gender::OL_CU_Gender(bool enabled) : FEToggleWidget(enabled)
{  }

OL_CU_ShareInfo::OL_CU_ShareInfo(bool enabled) : FEToggleWidget(enabled)
{ SetBackingOffset(-145.0f,-65.0f); }

OL_CU_InformEA::OL_CU_InformEA(bool enabled) : FEToggleWidget(enabled)
{ SetBackingOffset(-145.0f,-65.0f); }

UIOLParentalEmail::UIOLParentalEmail(const char* init_string,int edit_mode,bool enabled) : FEInputWidget(50,init_string,edit_mode,enabled)
{  }

OLUEForgotAccountName::OLUEForgotAccountName(bool enabled) : FEButtonWidget(enabled)
{  }

OLUEForgotPassword::OLUEForgotPassword(bool enabled) : FEButtonWidget(enabled)
{  }

OLUEAAccountName::OLUEAAccountName(const char* init_string,unsigned int edit_mode,bool enabled) : FEInputWidget(16,init_string,edit_mode,enabled)
{ SetInputText(init_string?init_string:""); }

OLUEAAccountPassword::OLUEAAccountPassword(const char* init_string,unsigned int edit_mode,bool enabled) : FEInputWidget(16,init_string,edit_mode,enabled)
{ SetInputText(init_string?init_string:""); }

OL_CU_EnterEmailForRequest::OL_CU_EnterEmailForRequest(char* init_string,int edit_mode,bool enabled) : FEInputWidget(50,init_string,edit_mode,enabled),pEmailData(init_string)
{  }

OLSPPersonaThing::OLSPPersonaThing(bool hasPersona,bool enabled,const char* init_string,unsigned int edit_mode) : FEInputWidget(12,init_string,edit_mode,enabled),bHasPersona(hasPersona)
{ SetBackingOffsetX(-125.0f); SetInputText(init_string?init_string:GetLocalizedString(FE_KEY_OL_CREATE_NEW_PERSONA)); }

OL_CU_EnterBirthday::OL_CU_EnterBirthday(bool enabled) : FEDateWidget(enabled)
{
    CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
    if (settings->birthDay==0) SetDate(1,1,1980);
    else SetDate(settings->birthDay,settings->birthMonth,settings->birthYear);
 }

#include "../../common/feUIWidgetMenu.hpp"
class UIUseExisting : public UIWidgetMenu {
public:
    UIUseExisting(ScreenConstructorData* sd); ~UIUseExisting() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    void ContinueLoggingin(); bool boAccountInfoFilled();
private:
    void Setup() ;
    unsigned int accountNameWidgetID,accountPasswordWidgetID;
    char TrialExistingAccountName[20],TrialExistingPassword[20];
    FEWidget* AccountNameWidget; FEWidget* PasswordWidget;
    bool m_boTryLogin;
};
class UIOLAgeVerf : public UIWidgetMenu {
public:
    UIOLAgeVerf(ScreenConstructorData* sd); ~UIOLAgeVerf() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    void Setup() ;
};
class UICreateUserPart1 : public UIWidgetMenu {
public:
    UICreateUserPart1(ScreenConstructorData* sd); ~UICreateUserPart1() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    using UIWidgetMenu::Setup;
    void Setup(CreateAccountSettings* pInfo); bool VerifyInformation(CreateAccountSettings* pInfo);
    unsigned int m_uAccountNameWidgetId,m_uEmailWidgetId;
};

UIUseExisting::UIUseExisting(ScreenConstructorData* sd) : UIWidgetMenu(sd)
{
    accountNameWidgetID=0; accountPasswordWidgetID=0;
    AccountNameWidget=0; PasswordWidget=0; m_boTryLogin=false;
    std::memset(TrialExistingAccountName,0,sizeof(TrialExistingAccountName));
    std::memset(TrialExistingPassword,0,sizeof(TrialExistingPassword));
    bStrNCpy(TrialExistingAccountName,FEDatabase->GetOnlineSettings()->GetLobbyAccountName(),16);
    bStrNCpy(TrialExistingPassword,FEDatabase->GetOnlineSettings()->GetLobbyPassword(),16);
    Setup();
}

UIOLAgeVerf::UIOLAgeVerf(ScreenConstructorData* sd) : UIWidgetMenu(sd) { Setup(); }

UIUseExisting::~UIUseExisting() {}

UIOLAgeVerf::~UIOLAgeVerf() {}

void UIOLAgeVerf::Setup()
{
    const char* pParentEmail = OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail;
    AddInputOption(::new ("UIOLParentalEmail", 0) UIOLParentalEmail(pParentEmail, 4, true));
    SetInitialOption(1);
    const char* currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,FEHashUpper("info_text"),GetLocalizedString(FE_TEXT_GUARDIAN_NOTIFICATION));
}

void UIUseExisting::Setup()
{
    accountNameWidgetID = AddInputOption(::new (__FILE__, __LINE__) OLUEAAccountName(
        FEDatabase->GetOnlineSettings()->GetLobbyAccountName(), 2, true));
    accountPasswordWidgetID = AddInputOption(::new (__FILE__, __LINE__) OLUEAAccountPassword(
        FEDatabase->GetOnlineSettings()->GetLobbyPassword(), 5, true));
    AddButtonOption(::new (__FILE__, __LINE__) OLUEForgotPassword(true));
    AddButtonOption(::new ("OLUEForgotAccountName", 0) OLUEForgotAccountName(true));
    AccountNameWidget = GetWidget(accountNameWidgetID);
    const char* titleText = GetLocalizedString(FE_KEY_ENTER_ACCOUNT_NAME);
    static_cast<FEInputWidget*>(AccountNameWidget)->SetTitle(titleText);
    PasswordWidget = GetWidget(accountPasswordWidgetID);
    titleText = GetLocalizedString(FE_KEY_ENTER_PASSWORD);
    static_cast<FEInputWidget*>(PasswordWidget)->SetTitle(titleText);
    SetInitialOption(1);
}

void UICreateUserPart1::Setup(CreateAccountSettings* pInfo)
{
    m_uAccountNameWidgetId = AddInputOption(::new (__FILE__, __LINE__) OL_CU_AccountName(pInfo->AccountName, 2, true));
    AddInputOption(::new (__FILE__, __LINE__) OL_CU_EnterPassword(pInfo->Password, 5, true));
    AddInputOption(::new (__FILE__, __LINE__) OL_CU_ConfirmPassword(pInfo->ConfirmPassword, 5, true));
    m_uEmailWidgetId = AddInputOption(::new (__FILE__, __LINE__) OL_CU_EnterEmail(pInfo->Email, 4, true));
    AddDateOption(::new (__FILE__, __LINE__) OL_CU_EnterBirthday(true));
    AddInputOption(::new (__FILE__, __LINE__) OL_CU_Country(true));
    AddToggleOption(::new ("OL_CU_Gender", 0) OL_CU_Gender(true), true);
    SetInitialOption(1);
}

UICreateUserPart1::~UICreateUserPart1() {}

bool UIUseExisting::boAccountInfoFilled()
{
    if (FEDatabase->GetOnlineSettings()->GetLobbyAccountName()[0]!=0 &&
        FEDatabase->GetOnlineSettings()->GetLobbyPassword()[0]!=0) return true;
    DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_LOGIN_FIELDS_REQUIRED));
    return false;
}

void UIUseExisting::ContinueLoggingin()
{
    OnlineLoginScreenManager::Instance()->NeedToDNASAuthenticate=true;
    OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
}

#include "../../common/feScrollerina.hpp"
#include "../../../../online/WebOfferUG2.hpp"
extern const char* const gOnlineMainMenu;
class UIEATerms : public CUIWebOfferStart {
public:
    UIEATerms(ScreenConstructorData* sd); ~UIEATerms() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
};
class CountryScrollerDatum : public ScrollerDatum {
public:
    CountryScrollerDatum(char* country_name,int country_index,unsigned int language_hash); ~CountryScrollerDatum() ;
    int index;
};
class UICreateUserCountry : public MenuScreen {
public:
    UICreateUserCountry(ScreenConstructorData* sd); ~UICreateUserCountry() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    void SetupSlots(); void Populate();
    Scrollerina m_scroller; int m_listStartIndex;
};
class UISelectPersona : public UIWidgetMenu {
public:
    UISelectPersona(ScreenConstructorData* sd); ~UISelectPersona() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    void EnableDeletePersona(const bool& boEnable);
private:
    void Setup() ;
    static void CreatePersonaCB(LobbyApiMsgT* msg,void* context);
    static void DeletePersonaCB(LobbyApiMsgT* msg,void* context);
    int msgHandle; bool inDeleteMode,m_boLeavePersona;
    int m_nCreatePersonaCmdID; FEWidget* pPrevOptionWidget;
};
class UICreateUserPart2 : public UIWidgetMenu {
public:
    UICreateUserPart2(ScreenConstructorData* sd); ~UICreateUserPart2() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    bool showParentEmail;
private:
    void Setup() ; void CreateAccount();
    static void CreateAccountCB(LobbyApiMsgT* msg,void* context);
    unsigned int shareInfoID,informEAID;
    bool creatingAccount; int msgHandle;
};
enum EmailResult { EMAIL_RESULT_NOTHING=0,EMAIL_RESULT_BAD_ADDRESS=1,EMAIL_DO_REQUEST=2 };
class uiGetUserEmailAddress : public UIWidgetMenu {
public:
    uiGetUserEmailAddress(ScreenConstructorData* sd); ~uiGetUserEmailAddress() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    int msgHandle; unsigned int m_emailWidgetID; FEWidget* m_emailWidget;
    char m_UserEmailAddress[50]; bool m_exit; EmailResult m_emailResult;
};
class UIEALogin : public MenuScreen {
public:
    UIEALogin(ScreenConstructorData* sd); ~UIEALogin() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
protected:
    void PopulateAccountSlots(); void PopulateAccountOptions();
private:
    struct AccountScrollerDatum : ScrollerDatum {
        eEALoginOutcomes m_eEALoginOutcome;
        AccountScrollerDatum() : m_eEALoginOutcome(OUTCOME_UNSET) {}
    };
    void Setup();
    int msgHandle; bool bLoginComplete,m_boExitOnline;
    Scrollerina m_AccountOptionScroller;
};

CountryScrollerDatum::CountryScrollerDatum(char* country_name,int country_index,unsigned int language_hash) : ScrollerDatum(country_name,language_hash),index(country_index) {}

UIEATerms::UIEATerms(ScreenConstructorData* sd) : CUIWebOfferStart(sd) {}

UIEATerms::~UIEATerms() {}

UICreateUserCountry::~UICreateUserCountry() {}

CountryScrollerDatum::~CountryScrollerDatum() {}

UISelectPersona::~UISelectPersona() { if (msgHandle) { DialogInterface::DismissDialog(msgHandle); msgHandle=0; } }

UICreateUserPart2::~UICreateUserPart2() { if (msgHandle) { DialogInterface::DismissDialog(msgHandle); msgHandle=0; } }

uiGetUserEmailAddress::~uiGetUserEmailAddress() { if (msgHandle) { DialogInterface::DismissDialog(msgHandle); msgHandle=0; } }

UIEALogin::~UIEALogin() { if (msgHandle) { DialogInterface::DismissDialog(msgHandle); msgHandle=0; } }

UICreateUserCountry::UICreateUserCountry(ScreenConstructorData* sd) : MenuScreen(sd),m_scroller(GetPackageName(),"Scrollbar","Scrollbar",true,true,false,false)
{
    SetupSlots(); Populate(); m_scroller.Update(true); m_scroller.SetClickToSelectMode(true);
}

void UICreateUserCountry::NotificationMessage(unsigned int message, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    switch (message)
    {
    case FE_KEY_PAD_UP: m_scroller.ScrollPrev(); break;
    case FE_KEY_PAD_DOWN: m_scroller.ScrollNext(); break;
    case FE_KEY_PAD_LTRIGGER:
        for (int i = 0; i != 9; ++i) m_scroller.ScrollPrev();
        break;
    case FE_KEY_PAD_RTRIGGER:
        for (int i = 0; i != 9; ++i) m_scroller.ScrollNext();
        break;
    case FE_MSG_PAD_ACCEPT:
    {
        const int index = static_cast<CountryScrollerDatum*>(m_scroller.GetSelectedDatum())->index;
        OnlineLoginScreenManager::GetCreateAccountSettings()->CountryIndex = index;
        FEngStrCpy(FEDatabase->GetOnlineSettings()->CountryCode, gCOUNTRY_CODES[index]);
        cFEng::Get()->QueueMessage(FE_LOGIN_RETURN_TO_PARENT, GetPackage()->GetParentPackage()->GetName(),
            reinterpret_cast<FEObject*>(-1), FE_MSG_ALL_PLAYERS_UINT);
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        break;
    }
    case FE_KEY_UPDATE_MOUSE_SELECTION: m_scroller.UpdateMousePC(); break;
    case FE_KEY_EXIT_COMPLETE: cFEng::Get()->QueuePackagePop(1); break;
    }
}

void UICreateUserPart2::Setup()
{
    FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_MORE_INFORMATION);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_LEGAL,FE_TEXT_FEEDBACK_DISCLOSURE);
}

void UISelectPersona::EnableDeletePersona(const bool& boEnable)
{
    FEObject* delete_object=FEngResolvePackageObject(GetPackageName(),FE_LOGIN_DELETE_BUTTON);
    if (delete_object) FEngSetVisibility(delete_object,boEnable);
}

void UIEATerms::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch (msg) {
    case FE_KEY_PAD_BACK:
        OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        return;
    case FE_LOGIN_IDLE: break;
    default:
        CUIWebOfferStart::NotificationMessage(msg,pobj,param1,param2);
        return;
    }
    OnlineLoginScreenManager* olsm=OnlineLoginScreenManager::Instance();
    if (olsm) {
        olsm->EATermsAnswered=true;
        if (param1) olsm->ChangeToPrevScreen();
        else { olsm->EATermsAccepted=true; olsm->NeedToAcceptEATerms=false; olsm->ChangeToNextScreen(); }
    } else cFEng::Get()->QueuePackageSwitch(gOnlineMainMenu,0,0,false);
}

char* GetTranslatedString(int label_hash);
bool IsDigit(char c);
void ExitOnlineMode(const char* currentPackageName);

eEACreateUserOutcomes CreateAccountSettings::Validate()
{
    if (bStrCmp(Password,ConfirmPassword)!=0) return CREATE_USER_PASSWORDS_DONT_MATCH;
    if (birthDay<1 || birthDay>31 || birthMonth<1 || birthMonth>12) return CREATE_USER_INVALID_BIRTHDAY;
    return CREATE_USER_ALL_IS_GOOD;
}

bool IsEmailAddressValid(char* pEmailAddress)
{
    signed char atIndex=-1,dotIndex=-1;
    if (bStrLen(pEmailAddress)<7) return false;
    if (bStrLen(pEmailAddress)<=50) {
        for (int c=0;c<bStrLen(pEmailAddress);++c) {
            if (pEmailAddress[c]=='@') {
                if (atIndex!=-1) return false;
                atIndex=static_cast<signed char>(c);
                if (atIndex==0) return false;
                if (static_cast<int>(atIndex)==bStrLen(pEmailAddress)-1) return false;
            } else if (pEmailAddress[c]=='.') {
                dotIndex=static_cast<signed char>(c);
                if (dotIndex==0) return false;
                if (static_cast<int>(dotIndex)==bStrLen(pEmailAddress)-1) return false;
            }
        }
        if (dotIndex<atIndex) return false;
        if (static_cast<int>(dotIndex)==static_cast<int>(atIndex)+1) return false;
        if (atIndex==-1 || dotIndex==-1) return false;
        return true;
    }
    return false;
}

bool UICreateUserPart1::VerifyInformation(CreateAccountSettings* pInfo)
{
    CreateAccountSettings* current=OnlineLoginScreenManager::GetCreateAccountSettings();
    if (!current->AllDataHasBeenGathered()) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,GetTranslatedString(static_cast<int>(FE_TEXT_REQUIRED_ACCOUNT_FIELDS)));
        return false;
    }
    eEACreateUserOutcomes result=current->Validate();
    if (result==CREATE_USER_PASSWORDS_DONT_MATCH) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PASSWORD_MISMATCH));
        return false;
    }
    if (result==CREATE_USER_INVALID_BIRTHDAY) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_BIRTH_DATE_REQUIRED));
        return false;
    }
    if (bStrLen(pInfo->AccountName)<4 || bStrLen(pInfo->AccountName)>16) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,FE_TEXT_ACCOUNT_NAME_LENGTH,4,16); return false;
    }
    if (IsDigit(pInfo->AccountName[0])) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,FE_TEXT_ACCOUNT_NAME_STARTS_WITH_DIGIT); return false;
    }
    if (bStrLen(pInfo->Password)<4 || bStrLen(pInfo->Password)>16) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,FE_TEXT_PASSWORD_LENGTH,4,16); return false;
    }
    if (!IsEmailAddressValid(pInfo->Email)) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,FE_TEXT_INVALID_EMAIL); return false;
    }
    return true;
}

void UICreateUserPart2::CreateAccount()
{
    CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
    LobbyAccountT acct(settings->AccountName,settings->Password,settings->Email,settings->birthDay,settings->birthMonth,settings->birthYear,!settings->IsFemale,settings->InformEA,settings->ShareInfo,settings->ParentEmail);
    int rc=LobbyAccount::Instance().CreateAccount(acct,CreateAccountCB,this);
    if (rc<0) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_SERVER_COMMUNICATION_ERROR));
    } else {
        creatingAccount=true;
        msgHandle=DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,GetLocalizedString(FE_TEXT_ATTEMPTING_CREATE_NEW_ACCOUNT));
        OnlineLoginScreenManager::Instance()->NeedToDNASAuthenticate=true;
    }
}

void UICreateUserPart2::CreateAccountCB(LobbyApiMsgT* msg,void* context)
{
    UICreateUserPart2* menuScreen=static_cast<UICreateUserPart2*>(context);
    DialogInterface::DismissDialog(menuScreen->msgHandle); menuScreen->msgHandle=0;
    if (msg->code==0) {
        cFEng::Get()->SendGameNotification(FE_LOGIN_CONTINUE_LOGIN,menuScreen->GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
    } else if (msg->code==FE_LOGIN_DUPLICATE_ACCOUNT) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_ACCOUNT_NAME_TAKEN));
    } else if (msg->code==NET_TAG_DATABASE_ERROR) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_EA_SERVICE_UNAVAILABLE));
    } else if (msg->code==FE_LOGIN_EMAIL_ERROR) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_INVALID_EMAIL));
    } else if (msg->code==FE_LOGIN_PARENT_EMAIL_ERROR) {
        if (bStrCmp(menuScreen->GetPackageName(),gOL_PARENT_EMAIL)!=0) menuScreen->showParentEmail=true;
        return;
    } else if (msg->code==FE_LOGIN_INVALID_PASSWORD) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_PASSWORD_LENGTH),4,16);
    } else if (msg->code==NET_TAG_PASSWORD) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_SPECIFIED_PASSWORD_INVALID));
    } else if (msg->code==FE_LOGIN_INVALID_NAME) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_ACCOUNT_NAME_LENGTH),4,16);
    } else if (msg->code==FE_LOGIN_EMAIL_LENGTH) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_EMAIL_TOO_SHORT),50);
    } else if (msg->code==NET_TAG_FILTER) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_ACCOUNT_NAME_REJECTED));
    } else if (msg->code==FE_LOGIN_TOO_YOUNG) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_REGISTRATION_AGE_RESTRICTION));
    } else if (msg->code==FE_LOGIN_INVALID_POSTAL_CODE) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,"I18N: Your postal code is incorrect.");
    } else if (msg->code==NET_TAG_INVALID_STATE) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,"I18N: Your account name contains invalid characters");
    } else {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_ACCOUNT_CREATION_ERROR));
    }
}

void uiGetUserEmailAddress::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    bool highlightonexit=false;
    switch (msg) {
    case FE_MSG_FEMSG_DISCONNECT: ExitOnlineMode(GetPackageName()); break;
    case FE_KEY_BUTTON_PRESSED: case FE_MSG_PAD_ACCEPT:
        if (pobj->NameHash==FE_KEY_DONE_BUTTON) m_exit=true;
        break;
    case dialog_message_ok: m_exit=true; break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
        bStrNCpy(m_UserEmailAddress,GetCurrentInputWidget()->GetInputText(),50);
        m_emailResult=IsEmailAddressValid(m_UserEmailAddress)?EMAIL_DO_REQUEST:EMAIL_RESULT_BAD_ADDRESS;
        break;
    case FE_KEY_CANCEL_TEXT_ENTRY: RefreshWidgets(); break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackagePop(1);
        highlightonexit=true;
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (m_exit) {
            cFEng::Get()->QueuePackagePop(1);
            highlightonexit=true;
        } else if (m_emailResult==EMAIL_RESULT_BAD_ADDRESS) {
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_INVALID_EMAIL));
            m_emailResult=EMAIL_RESULT_NOTHING;
        } else if (m_emailResult==EMAIL_DO_REQUEST) {
            LobbyAccount::Instance().RequestLostUsername(m_UserEmailAddress,0,0);
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,dialog_message_ok,dialog_message_ok,GetLocalizedString(FE_TEXT_ACCOUNT_NAMES_SENT));
            RefreshWidgets(); m_emailResult=EMAIL_RESULT_NOTHING;
        }
        break;
    }
    if (highlightonexit) {
        FEPackage* package=FEPackageManager::Get()->FindPackage("OL_UseExisting.fng");
        if (package) {
            FEObject* button=package->GetCurrentButton();
            if (button && button->NameHash==FE_KEY_OPTION_NAME4) FEngApplyScript(button,FE_KEY_HIGHLIGHT,true);
        }
    }
}

bool ResendData=false,ComingBack=false,gbParentalEmailHasBeenEntered=false;

UICreateUserPart2::UICreateUserPart2(ScreenConstructorData* sd) : UIWidgetMenu(sd)
{
    showParentEmail = false;
    Setup();
    ComingBack = false;
    shareInfoID = AddToggleOption(::new (__FILE__, __LINE__) OL_CU_ShareInfo(true), true);
    informEAID = AddToggleOption(::new ("OL_CU_InformEA", 0) OL_CU_InformEA(true), true);
    creatingAccount = false;
    msgHandle = 0;
    SetInitialOption(1);
}

uiGetUserEmailAddress::uiGetUserEmailAddress(ScreenConstructorData* sd) : UIWidgetMenu(sd)
{
    msgHandle = 0;
    m_emailWidgetID = 0;
    m_exit = false;
    m_emailResult = EMAIL_RESULT_NOTHING;
    std::memset(m_UserEmailAddress, 0, sizeof(m_UserEmailAddress));
    m_emailWidgetID = AddInputOption(::new ("OL_CU_EnterEmailForRequest", 0) OL_CU_EnterEmailForRequest(m_UserEmailAddress, 4, true));
    m_emailWidget = GetWidget(m_emailWidgetID);
    const char* titleText = GetLocalizedString(FE_KEY_ENTER_EMAIL_ADDRESS);
    static_cast<FEInputWidget*>(m_emailWidget)->SetTitle(titleText);
    SetInitialOption(1);
}

MenuScreen* CreateUIOLAgeVerf(ScreenConstructorData* sd)
{
    return ::new ("UIOLAgeVerif.fng", 0) UIOLAgeVerf(sd);
}

MenuScreen* CreateUIOLUseExistingScreen(ScreenConstructorData* sd)
{
    return ::new ("UIUseExisting", 0) UIUseExisting(sd);
}

MenuScreen* CreateUIOLCreateUserScreenPart2(ScreenConstructorData* sd)
{
    return ::new ("UICreateUserPart2", 0) UICreateUserPart2(sd);
}

MenuScreen* CreateUIGetUserEmailAddress(ScreenConstructorData* sd)
{
    return ::new ("uiGetUserEmailAddress", 0) uiGetUserEmailAddress(sd);
}
void ConfigureWebOfferForTOS();
#include "../../../../../../pc/src/Input/PCMouseInput.hpp"

void UIOLAgeVerf::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT:
        cFEng::Get()->QueuePackageMessage(FE_KEY_BUTTON_HIGHLIGHT,GetPackageName(),FEngFindObject(GetPackageName(),FE_KEY_DONE_BUTTON)); return;
    case FE_KEY_BUTTON_PRESSED: case FE_MSG_PAD_ACCEPT:
        if (!pobj || pobj->NameHash!=FE_KEY_DONE_BUTTON) return;
        if (IsEmailAddressValid(OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail)) {
            gbParentalEmailHasBeenEntered=true; ResendData=true;
            FEngEnqueuePackageMessage(cFEng::Get(),FE_KEY_LEAVE_SCREEN,0,0);
        } else DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT,GetLocalizedString(FE_TEXT_INVALID_GUARDIAN_EMAIL));
        return;
    case FE_MSG_WIDGET_UPDATE:
        bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail); return;
    case FE_KEY_PAD_BACK:
        ComingBack=true;
        std::memset(OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail,0,64);
        FEngEnqueuePackageMessage(cFEng::Get(),FE_KEY_LEAVE_SCREEN,0,0); return;
    case FE_KEY_EXIT_COMPLETE: cFEng::Get()->QueuePackageSwitch(gOL_CREATE_USER_B,0,0,false); return;
    case FE_KEY_CANCEL_TEXT_ENTRY: case FE_KEY_CONFIRM_TEXT_ENTRY: RefreshWidgets(); return;
    default: return;
    }
}

void UIUseExisting::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case FE_KEY_INIT_COMPLETE:
        cFEng::Get()->FindPackage(GetPackageName())->SetControlMask(FE_MSG_ALL_PLAYERS_UINT); return;
    case FE_KEY_BUTTON_PRESSED:
        if (!pobj || pobj->NameHash!=FE_KEY_DONE_BUTTON) return;
        if (boAccountInfoFilled()) { m_boTryLogin=true; cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0); }
        return;
    case FE_MSG_PAD_ACCEPT:
        if (boAccountInfoFilled()) { m_boTryLogin=true; cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0); }
        return;
    case FE_MSG_WIDGET_UPDATE:
        if (pCurrentOption==AccountNameWidget) bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,FEDatabase->GetOnlineSettings()->GetLobbyAccountName());
        return;
    case FE_KEY_PAD_UP: FEngSetScript(GetPackageName(),FE_GAME_ROOM_MATCH_PRIMARY,FE_KEY_BLINK,true); return;
    case FE_KEY_PAD_DOWN: FEngSetScript(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY,FE_KEY_BLINK,true); return;
    case FE_KEY_PAD_BACK:
        m_boTryLogin=false;
        FEDatabase->GetOnlineSettings()->SetLobbyAccountName(OnlineLoginScreenManager::Instance()->ValidExistingAccountName);
        FEDatabase->GetOnlineSettings()->SetLobbyPassword(OnlineLoginScreenManager::Instance()->ValidExistingPassword);
        OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case FE_KEY_CANCEL_TEXT_ENTRY: RefreshWidgets(); return;
    case FE_KEY_CONFIRM_TEXT_ENTRY: {
        FEInputWidget* widget=GetCurrentInputWidget();
        if (widget==AccountNameWidget) {
            if (bStrLen(widget->GetInputText())==0) {
                FEDatabase->GetOnlineSettings()->SetLobbyAccountName("");
                widget->SetInputText(GetLocalizedString(FE_KEY_REQUIRED));
            } else FEDatabase->GetOnlineSettings()->SetLobbyAccountName(widget->GetInputText());
        } else if (widget==PasswordWidget) {
            if (bStrLen(widget->GetInputText())==0) {
                FEDatabase->GetOnlineSettings()->SetLobbyPassword("");
                widget->SetInputText(GetLocalizedString(FE_KEY_REQUIRED));
            } else FEDatabase->GetOnlineSettings()->SetLobbyPassword(widget->GetInputText());
        }
        RefreshWidgets(); return;
    }
    case FE_KEY_EXIT_COMPLETE:
        if (m_boTryLogin) {
            ContinueLoggingin();
            m_boTryLogin=false;
        }
        else if (boAccountInfoFilled()) { m_boTryLogin=true; cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0); }
        return;
    default: return;
    }
}

static inline void NotifyCreateAccountButton(const char* package, FEObject* object)
{
    cFEng::Get()->SendPackageNotification(FE_KEY_BUTTON_HIGHLIGHT,package,object);
}

void UICreateUserPart2::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case FE_KEY_SHOW_PARENT_EMAIL:
        OnlineLoginScreenManager::Instance()->NoNetworkConfig=true;
        cFEng::Get()->QueuePackageSwitch(gOL_PARENT_EMAIL,0,0,false); return;
    case FE_KEY_BUTTON_PRESSED:
        if (pobj->NameHash==FE_KEY_DONE_BUTTON)
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,text_hash_ok,text_hash_cancel,FE_LOGIN_CONFIRMED,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,FE_TEXT_CONFIRM_SEND_INFORMATION);
        return;
    case FE_LOGIN_SHOW_LOGIN: cFEng::Get()->QueuePackageSwitch(gOL_LOGIN,0,0,false); return;
    case FE_KEY_PAD_BACK: ComingBack=true; OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case FE_LOGIN_PREVIOUS_SCREEN: ComingBack=true; OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case FE_KEY_ACKNOWLEDGE_ACCOUNT_ALERT: creatingAccount=false; ComingBack=true; OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case FE_LOGIN_CONTINUE_LOGIN: {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        FEDatabase->GetOnlineSettings()->SetLobbyAccountName(settings->AccountName);
        FEDatabase->GetOnlineSettings()->SetLobbyPassword(settings->Password);
        int country=OnlineLoginScreenManager::GetCreateAccountSettings()->CountryIndex;
        if (country==9 || country==228) OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        else {
            FEDatabase->GetOnlineSettings()->ShowForeignReg=true;
            cFEng::Get()->QueuePackagePush("OL_News_and_Terms.fng",0,0,false);
        }
        return;
    }
    case FE_LOGIN_CONFIRMED: CreateAccount(); return;
    case FE_KEY_DISMISS_CONFIRMATION:
    {
        FEObject* feObject=FEngResolvePackageObject(GetPackageName(),FE_KEY_DONE_BUTTON);
        const char* package=GetPackageName();
        if (feObject) {
            NotifyCreateAccountButton(package,feObject);
            return;
        }
        cFEng::Get()->SendPackageNotification(FE_KEY_BUTTON_HIGHLIGHT,package,0);
        return;
    }
    case FE_KEY_CANCEL_TEXT_ENTRY: RefreshWidgets(); return;
    case FE_KEY_INPUT_NOTIFICATION:
        if (ResendData==true) { CreateAccount(); ResendData=false; return; }
        if (showParentEmail==true) {
            if (OnlineLoginScreenManager::Instance()->NoNetworkConfig)
                DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_SHOW_PARENT_EMAIL,FE_TEXT_INVALID_GUARDIAN_EMAIL);
            else cFEng::Get()->SendGameNotification(FE_KEY_SHOW_PARENT_EMAIL,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
            showParentEmail=false;
        }
        return;
    default: return;
    }
}

void UICreateUserPart1::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case FE_LOGIN_RETURN_TO_PARENT: case FE_MSG_DATE_FIELD_SELECTED:
        pCurrentOption->Act(GetPackageName(),FE_KEY_CONFIRM_TEXT_ENTRY); RefreshWidgets(); return;
    case FE_KEY_BUTTON_PRESSED:
        if (pobj->NameHash!=FE_KEY_DONE_BUTTON) return;
        if (!cFEng::Get()->IsPackageInControl(GetPackageName())) return;
        if (!VerifyInformation(OnlineLoginScreenManager::GetCreateAccountSettings())) return;
        ConfigureWebOfferForTOS(); gbParentalEmailHasBeenEntered=false;
        FEngEnqueuePackageMessage(cFEng::Get(), FE_KEY_LEAVE_SCREEN,0,0); return;
    case FE_MSG_WIDGET_UPDATE: {
        FEInputWidget* currWidget=GetCurrentInputWidget();
        if (currWidget==GetWidget(m_uAccountNameWidgetId))
            bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName);
        else if (currWidget==GetWidget(m_uEmailWidgetId))
            bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,OnlineLoginScreenManager::GetCreateAccountSettings()->Email);
        return;
    }
    case FE_KEY_PAD_BACK:
        if (bAllowScroll) FEngEnqueuePackageMessage(cFEng::Get(), FE_KEY_LEAVE_SCREEN,0,0);
        if (iPrevButtonMessage==FE_KEY_PAD_BACK) OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        else OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        return;
    case FE_KEY_EXIT_COMPLETE:
        if (iPrevButtonMessage==FE_KEY_PAD_BACK) OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        else OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        return;
    case FE_KEY_CANCEL_TEXT_ENTRY: case FE_KEY_CONFIRM_TEXT_ENTRY: {
        RefreshWidgets();
        float mouse_x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        float mouse_y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float center_x,center_y;
        FEngGetCenter(FEngResolvePackageObject(GetPackageName(),FE_KEY_WIDGET_CENTER),center_x,center_y);
        if (FEngTestForIntersection(mouse_x-center_x,mouse_y-center_y,pDone) && bAllowScroll) {
            if (pCurrentOption) { pCurrentOption->UnsetFocus(); pCurrentOption=0; }
            FEngSetCurrentButton(GetPackageName(),pDone->NameHash);
        }
        return;
    }
    default: return;
    }
}

void UISelectPersona::CreatePersonaCB(LobbyApiMsgT* msg,void* context)
{
    UISelectPersona* selectPersona=static_cast<UISelectPersona*>(context);
    DialogInterface::DismissDialog(selectPersona->msgHandle); selectPersona->msgHandle=0;
    if (msg->code!=0) {
        FEDatabase->GetOnlineSettings()->SetLobbyPersona("");
        if (msg->code==FE_LOGIN_DUPLICATE_ACCOUNT)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PERSONA_NAME_TAKEN));
        else if (msg->code==NET_TAG_FILTER)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PERSONA_NAME_REJECTED));
        else if (msg->code==FE_LOGIN_INVALID_PERSONA)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_INVALID_PERSONA_CHARACTERS));
        else if (msg->code==FE_LOGIN_PERSONA_LIMIT)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PERSONA_CREATION_ERROR));
        else if (msg->code==FE_LOGIN_INVALID_NAME)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PERSONA_LENGTH),3,12);
        else
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PERSONA_CREATION_ERROR));
    } else selectPersona->EnableDeletePersona(true);
    cFEng::Get()->SendGameNotification(FE_MSG_REFRESH_WIDGET_MENU,selectPersona->GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
}

void UISelectPersona::DeletePersonaCB(LobbyApiMsgT* msg,void* context)
{
    UISelectPersona* selectPersona=static_cast<UISelectPersona*>(context);
    DialogInterface::DismissDialog(selectPersona->msgHandle); selectPersona->msgHandle=0;
    if (msg->code!=0) DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PERSONA_DELETION_ERROR));
    cFEng::Get()->SendGameNotification(FE_MSG_REFRESH_WIDGET_MENU,selectPersona->GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
}

#pragma data_seg(push, ".data$512")
const char* pcOnlineRegistrationReturnPackage="OL_PC_REGISTRATION.fng";
#pragma data_seg(pop)

const char* OnlineLoginScreenManager::CalcNextScreenFromOnlineLogin()
{
    LobbyLogin& lobbyLogin=LobbyLogin::Instance();
    if (lobbyLogin.IsStarted()==true) {
        LobbyLoginContextE context=lobbyLogin.GetContext();
        if (context==LOBBYLOGIN_CONTEXT_CONNECT) return gOL_EA_LOGIN;
        if (context==LOBBYLOGIN_CONTEXT_LOGIN) {
            if (NeedToChoosePersona==true) context=LOBBYLOGIN_CONTEXT_SELPERS;
            else if (hasShownParentEmail==true) return pcOnlineRegistrationReturnPackage;
            else if (EALoginOutcome==WANTS_NEW_ACCOUNT) return gOL_CREATE_USER_A;
            else if (EALoginOutcome==WANTS_EXISTING_ACCOUNT) return gOL_USE_EXISTING;
            else return g_ONLINE_MAIN_MENU;
        } else if (context==LOBBYLOGIN_CONTEXT_TOS) {
            ConfigureWebOfferForTOS();
            return gOL_EA_TERMS;
        }
        if (context==LOBBYLOGIN_CONTEXT_SELPERS) {
            bStrNCpy(Instance()->ValidExistingAccountName,FEDatabase->GetOnlineSettings()->GetLobbyAccountName(),16);
            bStrNCpy(Instance()->ValidExistingPassword,FEDatabase->GetOnlineSettings()->GetLobbyPassword(),16);
            return gOL_SELECT_PERSONA;
        }
        return 0;
    }
    return g_ONLINE_MAIN_MENU;
}


#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
extern int NetworkUseLobbies;
void ResetLobbySubsystems();

const char* OnlineLoginScreenManager::CalcPrevScreenFromOnlineLogin()
{
    if (FEDatabase->IsLANMode())
    {
        ResetLobbySubsystems();
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_NETWORK_UNINITIALIZED);
        return "UI_PC_LAN_ServerSelect.fng";
    }
    LobbyLogin& login=LobbyLogin::Instance();
    if (login.IsStarted())
    {
        switch (login.GetContext())
        {
        case LOBBYLOGIN_CONTEXT_CONNECT:
            return gOL_EA_LOGIN;
        case LOBBYLOGIN_CONTEXT_LOGIN:
            if (EALoginOutcome==WANTS_EXISTING_ACCOUNT) return gOL_USE_EXISTING;
            return EALoginOutcome==WANTS_NEW_ACCOUNT ? gOL_CREATE_USER_A : gOL_EA_LOGIN;
        case LOBBYLOGIN_CONTEXT_TOS:
            return gOL_CREATE_USER_A;
        case LOBBYLOGIN_CONTEXT_SELPERS:
        case LOBBYLOGIN_CONTEXT_DONE:
            HasChosenPersona=false;
            return gOL_SELECT_PERSONA;
        default:
            break;
        }
    }
    return g_MAIN_MENU;
}

inline OnlineLoginScreenManager::ScreenNode::~ScreenNode() {}

void OnlineLoginScreenManager::AddScreen(const char* pkg,const char* (OnlineLoginScreenManager::*fwd)(),const char* (OnlineLoginScreenManager::*back)())
{
#if defined(_MSC_VER) && defined(_M_IX86)

#endif
    if (!FindScreen(pkg)) ScreenList.AddTail(::new (__FILE__,__LINE__) ScreenNode(pkg,fwd,back));
}

OnlineLoginScreenManager::OnlineLoginScreenManager(const char* from_pkg,const char* front_door,const char* back_door)
    : EALoginOutcome(OUTCOME_UNSET),EATermsAnswered(false),EATermsAccepted(false),NeedToAcceptEATerms(false),TOSFromCreateAccount(false),
      NeedToChoosePersona(false),HasChosenPersona(false),m_boDoContextLogin(false),hasShownParentEmail(false),
      NeedToChooseNetworkConfig(false),NeedToDNASAuthenticate(false),NoNetworkConfig(false),ScreenList(),Frontdoor(front_door),Backdoor(back_door)
{
    AddScreen(gOL_LOGIN,&OnlineLoginScreenManager::CalcNextScreenFromOnlineLogin,&OnlineLoginScreenManager::CalcPrevScreenFromOnlineLogin);
    AddScreen(gOL_EA_LOGIN,&OnlineLoginScreenManager::CalcNextScreenFromEALogin,&OnlineLoginScreenManager::CalcPrevScreenFromEALogin);
    AddScreen(gOL_EA_TERMS,&OnlineLoginScreenManager::CalcNextScreenFromEATerms,&OnlineLoginScreenManager::CalcPrevScreenFromEATerms);
    AddScreen(gOL_SELECT_PERSONA,&OnlineLoginScreenManager::CalcNextScreenFromSelectPersona,&OnlineLoginScreenManager::CalcPrevScreenFromSelectPersona);
    AddScreen(gOL_CREATE_USER_A,&OnlineLoginScreenManager::CalcNextScreenFromCreateUserA,&OnlineLoginScreenManager::CalcPrevScreenFromCreateUserA);
    AddScreen(gOL_CREATE_USER_B,&OnlineLoginScreenManager::CalcNextScreenFromCreateUserB,&OnlineLoginScreenManager::CalcPrevScreenFromCreateUserB);
    AddScreen(gOL_USE_EXISTING,&OnlineLoginScreenManager::CalcNextScreenFromUseExisting,&OnlineLoginScreenManager::CalcPrevScreenFromUseExisting);
    AddScreen(pcOnlineRegistrationReturnPackage,&OnlineLoginScreenManager::PcNextScreenFromRegistration,&OnlineLoginScreenManager::PcPrevScreenFromRegistration);
    Start(from_pkg,gOL_LOGIN);
    bStrNCpy(ValidExistingAccountName,FEDatabase->GetOnlineSettings()->GetLobbyAccountName(),16);
    bStrNCpy(ValidExistingPassword,FEDatabase->GetOnlineSettings()->GetLobbyPassword(),16);
}

OnlineLoginScreenManager::~OnlineLoginScreenManager()
{

}

void OnlineLoginScreenManager::EnterFront(const char* from_pkg)
{
    const char* front_door=g_MAIN_MENU;
    const char* back_door=g_ONLINE_MAIN_MENU;
    NetworkUseLobbies=1;
    pInstance=::new ("OnlineLoginScreenManager", 0) OnlineLoginScreenManager(from_pkg,front_door,back_door);
}

const char* OnlineLoginScreenManager::PcNextScreenFromRegistration()
{
    hasShownParentEmail=false;
    return gOL_LOGIN;
}
const char* OnlineLoginScreenManager::PcPrevScreenFromRegistration()
{
    hasShownParentEmail=false;
    return gOL_EA_LOGIN;
}

#if defined(_M_IX86) || defined(__i386__)

#endif

MenuScreen* CreateUIOLEATermsScreen(ScreenConstructorData* data)
{

    return ::new ("UIEATerms",0) UIEATerms(data);
}

MenuScreen* CreateUIOLCreateUserScreenPart1(ScreenConstructorData* data)
{

    return ::new ("UICreateUserPart1",0) UICreateUserPart1(data);
}

MenuScreen* CreateUIOLCreateUserCountry(ScreenConstructorData* data)
{

    return ::new ("UICreateUserCountry",0) UICreateUserCountry(data);
}

MenuScreen* CreateUIOLSelectPersonaScreen(ScreenConstructorData* data)
{

    return ::new ("UISelectPersona",0) UISelectPersona(data);
}

MenuScreen* CreateUIOLEALoginScreen(ScreenConstructorData* data)
{

    return ::new ("UIEALogin",0) UIEALogin(data);
}

void CreateAccountSettings::Clear()
{
    std::memset(AccountName,0,sizeof(AccountName));
    std::memset(Password,0,sizeof(Password));
    std::memset(ConfirmPassword,0,sizeof(ConfirmPassword));
    std::memset(Email,0,sizeof(Email));
    std::memset(ParentEmail,0,sizeof(ParentEmail));
    CountryIndex=-1;
    birthDay=0; birthMonth=0; birthYear=0;
    IsFemale=false; InformEA=false; ShareInfo=false;
}

UICreateUserPart1::UICreateUserPart1(ScreenConstructorData* data) : UIWidgetMenu(data)
{
    m_uAccountNameWidgetId=0;
    m_uEmailWidgetId=0;
    if (!ResendData && !ComingBack)
        OnlineLoginScreenManager::GetCreateAccountSettings()->Clear();
    CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
    ComingBack=false;
    Setup(settings);
}


UISelectPersona::UISelectPersona(ScreenConstructorData* data) : UIWidgetMenu(data)
{
    msgHandle=0;
    inDeleteMode=false;
    m_boLeavePersona=false;
    bScrollWrapped=false;
    if (!LobbyLogin::Instance().GetPersonaList().iNumNames)
        LobbyLogin::Instance().RefreshPersonaList();
    Setup();
}


UIEALogin::UIEALogin(ScreenConstructorData* data)
    : MenuScreen(data),msgHandle(0),bLoginComplete(false),m_boExitOnline(false),
      m_AccountOptionScroller(GetPackageName(),"","",true,true,false,true)
{
    if (!BuildRegion::ShowESRBNotice())
    {
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),FE_LOGIN_FIRST_FIELD));
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),FE_LOGIN_SECOND_FIELD));
    }
    Setup();
    if (static_cast<int>(FEDatabase->GetOnlineSettings()->GetState())>1)
    {
        ResetLobbySubsystems();
        TheOnlineManager.Disconnect(false);
        FEDatabase->GetOnlineSettings()->SetState(static_cast<cOnlineSettings::eOnlineState>(1));
    }
    FEDatabase->GetOnlineSettings()->SetLobbyPersona("");
    OnlineLoginScreenManager* manager=OnlineLoginScreenManager::Instance();
    manager->EATermsAnswered=false;
    manager->EATermsAccepted=false;
    manager->NeedToAcceptEATerms=false;
    manager->NeedToChoosePersona=false;
    manager->HasChosenPersona=false;
    manager->hasShownParentEmail=false;
    manager->m_boDoContextLogin=false;
    manager->NeedToChooseNetworkConfig=false;
    manager->NeedToDNASAuthenticate=false;
    manager->EALoginOutcome=OUTCOME_UNSET;
}

void UIEALogin::PopulateAccountSlots()
{
    char szTemp[33];
    for (int i=0;i<3;++i)
    {

        void* memory=::operator new[](sizeof(ScrollerSlot));
        ScrollerSlot* slot=memory ? ::new(memory) ScrollerSlot : 0;
        FEngSNPrintf(szTemp,33,"option_%d",i+1);
        FEObject* feObject=FEngLookupObject(GetPackageName(),FEHashUpper(szTemp));
        FEString* str=(feObject && feObject->Type==FE_String) ? static_cast<FEString*>(feObject) : 0;
        FEngSNPrintf(szTemp,33,"mouse_option_%d",i+1);
        slot->SetBacking(FEngLookupObject(GetPackageName(),FEHashUpper(szTemp)));
        slot->AddData(str);
        m_AccountOptionScroller.AddSlot(slot);
    }
}

void UIEALogin::PopulateAccountOptions()
{
    const char* szName=FEDatabase->GetOnlineSettings()->GetLobbyAccountName();
    const char* szPassword=FEDatabase->GetOnlineSettings()->GetLobbyPassword();
    m_AccountOptionScroller.DeleteScrollerData();
    bool boAccountNameExist=szName[0]!=0 && szPassword[0]!=0;
    char szTemp[33],szOption[33];
    for (int i=0;i<3;++i)
    {
        FEngSNPrintf(szTemp,33,"option_%d",i+1);

        void* memory=::operator new[](sizeof(AccountScrollerDatum));
        AccountScrollerDatum* datum=memory ? ::new(memory) AccountScrollerDatum : 0;
        switch (i)
        {
        case 0:
            if (boAccountNameExist)
            {
                FEngSNPrintf(szOption,33,GetLocalizedString(FE_TEXT_USE),szName);
                datum->m_eEALoginOutcome=USE_FOUND_ACCOUNT;
            }
            else
            {
                strcpy(szOption,GetLocalizedString(FE_TEXT_CREATE_NEW_EA_ACCOUNT));
                datum->m_eEALoginOutcome=WANTS_NEW_ACCOUNT;
            }
            break;
        case 1:
            if (boAccountNameExist)
            {
                strcpy(szOption,GetLocalizedString(FE_TEXT_CREATE_NEW_EA_ACCOUNT));
                datum->m_eEALoginOutcome=WANTS_NEW_ACCOUNT;
            }
            else
            {
                strcpy(szOption,GetLocalizedString(FE_TEXT_USE_EXISTING_EA_ACCOUNT));
                datum->m_eEALoginOutcome=WANTS_EXISTING_ACCOUNT;
            }
            break;
        case 2:
            if (boAccountNameExist)
            {
                strcpy(szOption,GetLocalizedString(FE_TEXT_USE_EXISTING_EA_ACCOUNT));
                datum->m_eEALoginOutcome=WANTS_EXISTING_ACCOUNT;
            }
            else
            {
                szOption[0]=0;
                datum->m_eEALoginOutcome=OUTCOME_UNSET;
            }
            break;
        }
        FEPrintf(GetPackageName(),FEHashUpper(szTemp),"%s",szOption);
        datum->AddData(szOption,0);
        m_AccountOptionScroller.AddData(datum);
        if (datum->m_eEALoginOutcome==OUTCOME_UNSET)
            m_AccountOptionScroller.Disable(datum);
        else
            m_AccountOptionScroller.Enable(datum);
    }
}

void UIEALogin::Setup()
{
    FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_EA_LOGIN);
    PopulateAccountSlots();
    PopulateAccountOptions();
    m_AccountOptionScroller.SetMouseDownMsg(FE_KEY_BUTTON_PRESSED);
    m_AccountOptionScroller.SetClickToSelectMode(true);
    LobbyLogin& login=LobbyLogin::Instance();
    if (login.IsStarted() && static_cast<int>(login.GetContext())>1)
    {
        login.Finish();
        ConnectionCore::Instance().Reset();
    }
}

void UIEALogin::NotificationMessage(unsigned int message,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch (message)
    {
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if (OnlineLoginScreenManager* manager=OnlineLoginScreenManager::Instance())
            manager->EALoginOutcome=static_cast<AccountScrollerDatum*>(m_AccountOptionScroller.GetSelectedDatum())->m_eEALoginOutcome;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        return;
    case FE_MSG_FEMSG_DISCONNECT:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
        m_boExitOnline=true;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        return;
    case dialog_message_no:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
        return;
    case FE_KEY_PAD_UP: m_AccountOptionScroller.ScrollPrev(); return;
    case FE_KEY_PAD_DOWN: m_AccountOptionScroller.ScrollNext(); return;
    case FE_KEY_PAD_BACK:
    {
        const char* package=GetPackageName();
        msgHandle=DialogInterface::ShowTwoButtons(package,"",dialog_alert,
            FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_MSG_FEMSG_DISCONNECT,dialog_message_no,
            first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_DISCONNECT_ONLINE));
        return;
    }
    case FE_KEY_INPUT_NOTIFICATION: m_AccountOptionScroller.UpdateMousePC(); return;
    case FE_KEY_EXIT_COMPLETE:
        if (m_boExitOnline) ExitOnlineMode(GetPackageName());
        else OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        return;
    default: return;
    }
}

void UISelectPersona::Setup()
{
    LobbyLoginNameListT& personas=LobbyLogin::Instance().GetPersonaList();
    int emptyCount=0;
    for (int i=0;i<4;++i)
    {
        if (!bStrLen(personas.strNames[i])) {
            if (!emptyCount && !inDeleteMode) {
                unsigned int id=AddInputOption(::new (__FILE__,__LINE__) OLSPPersonaThing(false,true,0,2));
                static_cast<FEInputWidget*>(GetWidget(id))->SetTitle(GetLocalizedString(FE_KEY_OL_ENTER_PERSONA_NAME));
            }
            ++emptyCount;
        } else {
            AddInputOption(::new (__FILE__,__LINE__) OLSPPersonaThing(true,true,personas.strNames[i],2));
            break;
        }
    }
    SetInitialOption(0);
    unsigned int heading=FE_TEXT_ONLINE_PERSONA;
    if (inDeleteMode) heading=FE_KEY_OL_DELETE_PERSONA;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE,heading);
}

static void RestartPersonaObjectScript(FEObject* object,unsigned int hash)
{
    if (object)
        if (FEScript* script=object->FindScript(hash))
        {
            object->SetScript(script,false);
            script->CurTime=0;
        }
}

void UISelectPersona::NotificationMessage(unsigned int message,FEObject* object,
                                         unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(message,object,param1,param2);
    switch (message)
    {
    case FE_LOGIN_EXIT_ONLINE_MODE:
        ExitOnlineMode(GetPackageName());
        break;
    case dialog_message_cancel:
        if (msgHandle) { DialogInterface::DismissDialog(msgHandle);msgHandle=0; }
        FEDatabase->GetOnlineSettings()->SetLobbyPersona("");
        LobbyAccount::Instance().CancelPersonaCreation(m_nCreatePersonaCmdID);
        cFEng::Get()->SendGameNotification(FE_KEY_CANCEL_TEXT_ENTRY,GetPackageName(),FE_MSG_ALL_PLAYERS);
        break;
    case FE_LOGIN_RESPONSE:
    {
        const char* package=GetPackageName();
        DialogInterface::ShowTwoButtons(package,"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
            dialog_message_ok,dialog_message_no,dialog_message_no,first_dialog_button2,
            GetLocalizedString(FE_TEXT_CONFIRM_PERSONA_DELETION));
        break;
    }
    case FE_KEY_INIT_COMPLETE:
        if (OnlineLoginScreenManager::Instance()->EALoginOutcome!=USE_FOUND_ACCOUNT)
            MemcardEnter(GetPackageName(),GetPackageName(),FE_CARD_OPERATION_SAVE_ONLINE_LOGIN,0,0,0,0);
        for (int i=1;i<4;++i)
        {
            char backingObjectName[32];
            bSPrintf(backingObjectName,"option_backing_%d",i+1);
            const char* package=GetPackageName();
            RestartPersonaObjectScript(FEngResolvePackageObject(package,FEHashUpper(backingObjectName)),FE_KEY_UNHIGHLIGHT);
        }
        break;
    case dialog_message_ok:
    {
        OLSPPersonaThing* widget=static_cast<OLSPPersonaThing*>(pCurrentOption);
        if (reinterpret_cast<const unsigned char*>(&widget->bHasPersona)[0]!=1)
            break;
        const char* persona=widget->GetInputText();
        inDeleteMode=false;
        int command=LobbyAccount::Instance().DeletePersona(persona,&UISelectPersona::DeletePersonaCB,this);
        if (command<0)
        {
            const char* package=GetPackageName();
            inDeleteMode=true;
            DialogInterface::ShowOneButton(package,"",dialog_alert,text_hash_ok,
                DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_CANNOT_DELETE_PERSONA));
            break;
        }
        const char* package=GetPackageName();
        msgHandle=DialogInterface::ShowMessage(package,"",dialog_alert,
            GetLocalizedString(FE_TEXT_DELETING_PERSONA),persona);
        const bool disabled=false;
        EnableDeletePersona(disabled);
        inDeleteMode=false;
        FEngSetVisible(GetPackageName(),FE_LOGIN_DELETE_PROMPT);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_ONLINE_PERSONA);
        break;
    }
    case dialog_message_no:
        inDeleteMode=false;
        FEngSetVisible(GetPackageName(),FE_LOGIN_DELETE_PROMPT);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_TEXT_ONLINE_PERSONA);
        break;
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
    {
        OLSPPersonaThing* widget=static_cast<OLSPPersonaThing*>(pCurrentOption);
        if (!widget || !widget->bHasPersona || m_boLeavePersona || inDeleteMode)
            break;
        m_boLeavePersona=true;
        FEDatabase->GetOnlineSettings()->SetLobbyPersona(widget->GetInputText());
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        break;
    }
    case FE_MSG_PAD_BUTTON1:
    case FE_MSG_PAD_BUTTON4:
        if (LobbyLogin::Instance().GetPersonaList().iNumNames>0)
        {
            inDeleteMode=true;
            FEngSetInvisible(GetPackageName(),FE_LOGIN_DELETE_PROMPT);
            FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_KEY_OL_DELETE_PERSONA);
            const char* package=GetPackageName();
            DialogInterface::ShowTwoButtons(package,"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                FE_LOGIN_RESPONSE,dialog_message_no,dialog_message_no,first_dialog_button2,
                GetLocalizedString(FE_TEXT_DELETE_PERSONA_WARNING));
        }
        break;
    case FE_KEY_PAD_BACK:
    case FE_LOGIN_DELETE_MODE:
        if (inDeleteMode)
        {
            inDeleteMode=false;
            cFEng::Get()->SendGameNotification(FE_MSG_REFRESH_WIDGET_MENU,GetPackageName(),FE_MSG_ALL_PLAYERS);
        }
        else if (bAllowScroll)
            OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        break;
    case FE_KEY_EXIT_COMPLETE:
        if (m_boLeavePersona && bAllowScroll)
        {
            OnlineLoginScreenManager::Instance()->NeedToChoosePersona=false;
            OnlineLoginScreenManager::Instance()->HasChosenPersona=true;
            OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
            m_boLeavePersona=false;
        }
        break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
    {
        FEInputWidget* widget=static_cast<FEInputWidget*>(pCurrentOption);
        const char* persona=widget->GetInputText();
        if (!bStrLen(persona))
        {
            widget->SetInputText(GetLocalizedString(FE_KEY_OL_CREATE_NEW_PERSONA));
            widget->Draw();
            break;
        }
        const char* package=GetPackageName();
        msgHandle=DialogInterface::ShowOneButton(package,"",dialog_alert,text_hash_cancel,
            dialog_message_cancel,dialog_message_cancel,GetLocalizedString(FE_TEXT_CREATING_PERSONA),persona);
        m_nCreatePersonaCmdID=LobbyAccount::Instance().CreatePersona(persona,&UISelectPersona::CreatePersonaCB,this);
        if (m_nCreatePersonaCmdID<0)
        {
            DialogInterface::DismissDialog(msgHandle);
            const char* errorPackage=GetPackageName();
            msgHandle=0;
            DialogInterface::ShowOneButton(errorPackage,"",dialog_alert,text_hash_ok,
                DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_CANNOT_CREATE_PERSONA));
            widget->SetInputText(GetLocalizedString(FE_KEY_OL_CREATE_NEW_PERSONA));
            widget->Draw();
        }
        break;
    }
    case FE_KEY_CANCEL_TEXT_ENTRY:
    {
        FEInputWidget* widget=static_cast<FEInputWidget*>(pCurrentOption);
        widget->SetInputText(GetLocalizedString(FE_KEY_OL_CREATE_NEW_PERSONA));
        widget->Draw();
        RestartPersonaObjectScript(object,FE_KEY_HIGHLIGHT);
        break;
    }
    default: break;
    }
    if (pCurrentOption && (!pPrevOptionWidget || pPrevOptionWidget!=pCurrentOption))
    {
        pPrevOptionWidget=pCurrentOption;
        EnableDeletePersona(static_cast<OLSPPersonaThing*>(pCurrentOption)->bHasPersona);
    }
}

void OnlineLoginScreenManager::ChangeToPrevScreen()
{
    const char* new_pkg=(this->*CurrentScreen->BackwardFunction)();
    CurrentScreen=FindScreen(new_pkg);
    cFEng::Get()->QueuePackageSwitch(new_pkg,0,0,false);
    if(IsFrontdoor(new_pkg)) {
        NetworkCore::Instance().Destroy();
        CommitSuicide();
    }
}

void UICreateUserCountry::SetupSlots()
{
    m_scroller.DeleteScrollerData();
    m_scroller.UnHighlightSelected();
    for (int i = 1, remaining = 9; remaining; ++i, --remaining)
    {
        ScrollerSlot* slot = ::new ScrollerSlot;
        char name[32];
        FEngSNPrintf(name, sizeof(name), "OPTION_NAME_%d", i);
        const char* currentPackageName = GetPackageName();
        slot->AddData(FEngLookupString(currentPackageName, FEHashUpper(name)));
        FEngSNPrintf(name, sizeof(name), "OPTION_MOUSE_%d", i);
        currentPackageName = GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName, FEHashUpper(name)));
        m_scroller.AddSlot(slot);
    }
}

void UICreateUserCountry::Populate()
{
    for (int index = 0; index < 241; ++index)
    {
        CountryScrollerDatum* datum;
        if (index == 10)
        {
            datum = ::new CountryScrollerDatum("", index, 0);
            datum->Disable();
        }
        else
        {
            datum = ::new CountryScrollerDatum(
                GetLocalizedString(FEngHashString("ON_CNTRY_%s", gCOUNTRY_CODES[index])), index, 0);
        }
        m_scroller.AddData(datum);
    }
    int index = OnlineLoginScreenManager::GetCreateAccountSettings()->CountryIndex;
    if (index > 0)
        m_scroller.SetSelectedDatum(static_cast<unsigned int>(index));
    else
        m_scroller.Reset(true);
    m_scroller.HighlightSelected();
}

#include "OnlineMenuScreens.hpp"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../online/RichPresence.hpp"
#include "../../../../online/LobbyUsers.hpp"
#include <cstdint>
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif
extern "C" {
    int NetConnConnect(const void* configuration,const char* options,int data);
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
}
void ResetLobbySubsystems();
bool ShowOnlineConnectionError(unsigned int messageHash);
enum eOnlineConnectingType;
MenuScreen* CreateOnlineGameSessionSearch(ScreenConstructorData* sd,const eOnlineConnectingType& eSearchSection);
enum eLanguages;
eLanguages GetCurrentLanguage();
extern int ExitTheGameFlag;

namespace {

bool pcIspAwaitingSave,pcIspDelayedSave;
char pcIspRegistrationText[21];


const unsigned int ispAlertText[LOBBYLOGIN_NUMALERTS]={
    FE_TEXT_EA_SERVER_PROBLEM,FE_TEXT_INVALID_ACCOUNT_NAME,FE_TEXT_ACCOUNT_NAME_REJECTED,FE_TEXT_INVALID_ACCOUNT_NAME,
    FE_TEXT_FENG_DEFAULT_STRING_ERROR,FE_TEXT_ACCOUNT_ALREADY_LOGGED_IN,FE_TEXT_EA_ACCOUNT_LOCKED,FE_TEXT_ACCOUNT_CREATION_ERROR,
    FE_TEXT_ISP_LOST_RETURN_TO_MENU,FE_TEXT_EA_SERVER_PROBLEM,FE_TEXT_ISP_LOST_RETURN_TO_MENU,FE_TEXT_CHEAT_DEVICE_DETECTED,
    FE_TEXT_FENG_DEFAULT_STRING_ERROR,FE_TEXT_ACCOUNT_ALREADY_LOGGED_IN,FE_TEXT_SPECIFIED_PASSWORD_INVALID,0u
};
extern "C" __declspec(selectany) __declspec(allocate(".rdata")) const LobbyLoginAlertT ispAlerts[LOBBYLOGIN_NUMALERTS]={
    {0,0,reinterpret_cast<const char*>(FE_TEXT_EA_SERVER_PROBLEM),0},{1,0,reinterpret_cast<const char*>(FE_TEXT_INVALID_ACCOUNT_NAME),0},
    {2,0,reinterpret_cast<const char*>(FE_TEXT_ACCOUNT_NAME_REJECTED),0},{3,0,reinterpret_cast<const char*>(FE_TEXT_INVALID_ACCOUNT_NAME),0},
    {4,0,reinterpret_cast<const char*>(FE_TEXT_FENG_DEFAULT_STRING_ERROR),0},{5,0,reinterpret_cast<const char*>(FE_TEXT_ACCOUNT_ALREADY_LOGGED_IN),0},
    {6,0,reinterpret_cast<const char*>(FE_TEXT_EA_ACCOUNT_LOCKED),0},{7,0,reinterpret_cast<const char*>(FE_TEXT_ACCOUNT_CREATION_ERROR),0},
    {8,0,reinterpret_cast<const char*>(FE_TEXT_ISP_LOST_RETURN_TO_MENU),0},{9,0,reinterpret_cast<const char*>(FE_TEXT_EA_SERVER_PROBLEM),0},
    {10,0,reinterpret_cast<const char*>(FE_TEXT_ISP_LOST_RETURN_TO_MENU),0},{11,0,reinterpret_cast<const char*>(FE_TEXT_CHEAT_DEVICE_DETECTED),0},
    {12,0,reinterpret_cast<const char*>(FE_TEXT_FENG_DEFAULT_STRING_ERROR),0},{13,0,reinterpret_cast<const char*>(FE_TEXT_ACCOUNT_ALREADY_LOGGED_IN),0},
    {14,0,reinterpret_cast<const char*>(FE_TEXT_SPECIFIED_PASSWORD_INVALID),0},{0,0,0,0}
};

void IspDisconnected(LobbyCoreN::OnlineDisconnectReason reason,LobbyApiMsgT* lobbyMessage,void* context)
{
    BuddyCore::instance()->handledisconnect();
    ShowOnlineConnectionError(reason==LobbyCoreN::DISC_SERVER_DOWN?FE_TEXT_EA_SERVER_PROBLEM:0);
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_CONNECTED_TO_ISP);
}

#ifdef _WIN32
bool OpenOnlinePatchPage()
{
    const char* regions[]={"EN-US",0,"KO","JP","TW","EN-UK","FR","DE","IT","ES",0,"ZH","TH"};
    const unsigned int build=static_cast<unsigned int>(GetBuildRegion());
    if (build>=sizeof(regions)/sizeof(*regions) || !regions[build]) return false;
    const char* region=regions[build];
    if (build==BUILD_REGION_UK) {
        switch (static_cast<int>(GetCurrentLanguage())) {
        case 5:region="NL";break;
        case 6:region="SV";break;
        case 7:region="DA";break;
        }
    }
    char address[128];
    bSPrintf(address,"http://patches.ea.com/nfs_mostwanted/%s/home.html",region);
    return reinterpret_cast<std::intptr_t>(ShellExecuteA(0,"open",address,0,0,SW_SHOWNORMAL))>32;
}
#endif
}

class UIOnlineIspConnect : public MenuScreen {
    int stage,dialog;
    bool launched,leaving;
    int networkState;
    bool alerted,goBack;
    int countdown;
    void ProcessLogin();
    void ShowAlert(LobbyLogin& login,OnlineLoginScreenManager* manager);
    static void BuddyConnected(int status,void* context);
public:
    explicit UIOnlineIspConnect(ScreenConstructorData* data);
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};



UIOnlineIspConnect::UIOnlineIspConnect(ScreenConstructorData* data)
    :MenuScreen(data),stage(0),dialog(0),launched(!pcIspAwaitingSave),leaving(false),
     networkState(1),alerted(false),goBack(false),countdown(-1)
{
    const unsigned int title=LobbyLogin::Instance().IsStarted()?
        (FEDatabase->IsLANMode()?FE_KEY_OL_CONNECTING:FE_TEXT_CONNECTING_EA_COM):FE_TEXT_INITIALIZING_NETWORK;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,title);
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if (online->GetState()==cOnlineSettings::OLS_NETWORK_UNINITIALIZED) {
        NetworkCore::Instance().Init();
        NetConnConnect(0,0,0);
        online->SetState(cOnlineSettings::OLS_CONNECTED_TO_ISP);
    }
}

extern "C" void HLBApiPresenceDiff(HLBApiRefT* api,const char* text,const char* language);
void UIOnlineIspConnect::BuddyConnected(int status,void* context)
{
    UIOnlineIspConnect* screen=static_cast<UIOnlineIspConnect*>(context);
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if (status==2) {
        online->SetBuddyServerLoggedIn(true);
        if (BuddyCore::instance()->getApiRef()) {
            HLBApiPresenceDiff(BuddyCore::instance()->getApiRef(),"BlackBox Games","English");
            RichPresence::Instance()->Init();
        }
        screen->stage=2;
    } else if (online->IsLoggedInToBuddyServer()) {
        IspDisconnected(LobbyCoreN::DISC_DISCONNECTED,0,0);
    } else {
        DialogInterface::ShowOneButton(screen->GetPackageName(),"",dialog_alert,
            text_hash_ok,FE_MSG_FEMSG_DISCONNECT,FE_TEXT_CONNECTION_EA_MESSENGER_FAILED);
    }
}

void UIOnlineIspConnect::ShowAlert(LobbyLogin& login,OnlineLoginScreenManager* manager)
{
    LobbyLoginAlertT* alert=login.GetAlert(LOBBYLOGIN_NUMCONTEXTS);
    if (alerted || !alert) return;
    alerted=true;
    const LobbyLoginAlertE kind=login.GetAlertEnum(LOBBYLOGIN_NUMCONTEXTS);
    if (kind==LOBBYLOGIN_ALERT_DASHBOARD) {
        manager->NeedToChoosePersona=true;
        manager->ChangeToNextScreen();
        return;
    }
    if (kind==LOBBYLOGIN_ALERT_INV_REGKEY) {
        if (!manager->m_boDoContextLogin) {
            manager->m_boDoContextLogin=true;
            FEDatabase->GetOnlineSettings()->SetUppercaseTextPC(pcIspRegistrationText);
            alerted=false;
        } else if (manager->NeedToChooseNetworkConfig) {
            dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_SHOW_CDKEY,FE_TEXT_CD_KEY_AUTHENTICATION_FAILED);
        } else {
            dialog=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_KEY_SHOW_CDKEY,FE_MSG_PAD_ACCEPT,FE_MSG_PAD_ACCEPT,first_dialog_button1,FE_TEXT_ACCOUNT_REQUIRES_CD_KEY);
        }
        return;
    }
    ResetLobbySubsystems();
    unsigned int text=ispAlertText[kind];
    if (FEDatabase->IsLANMode() && (kind==LOBBYLOGIN_ALERT_SERVERDOWN ||
        kind==LOBBYLOGIN_ALERT_CONNTIMEOUT || kind==LOBBYLOGIN_ALERT_DISC)) text=FE_TEXT_LAN_SERVER_DISCONNECTED;
    FEngSetScript(GetPackageName(),FE_LOGIN_ALERT_PANEL,FE_KEY_FADEOUT,true);
    if (alert->uFlags==-1 && alert->pBody && !bStrCmp(alert->pBody,"NEED_UPDATE")) {
        dialog=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
            text_hash_ok,text_hash_cancel,FE_LOGIN_CONFIRM_ALERT,FE_MSG_LOBBY_RESET,FE_MSG_LOBBY_RESET,first_dialog_button1,FE_TEXT_PATCH_AVAILABLE);
    } else {
        unsigned int action=FE_MSG_LOBBY_RESET;
        if (kind==LOBBYLOGIN_ALERT_CONNTIMEOUT) action=FE_LOGIN_CONNECTION_TIMEOUT;
        if (kind==LOBBYLOGIN_ALERT_CHEAT_DEVICE || kind==LOBBYLOGIN_ALERT_DASHBOARD) action=FE_MSG_PAD_ACCEPT;
        if (kind==LOBBYLOGIN_ALERT_PERSONA_SET) action=FE_LOGIN_PERSONA_SET;
        dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,action,0u,text);
    }
}


void UIOnlineIspConnect::ProcessLogin()
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if (online->GetState()!=cOnlineSettings::OLS_CONNECTED_TO_ISP) return;
    LobbyLogin& login=LobbyLogin::Instance();
    LobbyCore& core=LobbyCore::Instance();
    if (!login.IsStarted()) {
        core.InitSubsystems();
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FEDatabase->IsLANMode()?FE_KEY_OL_CONNECTING:FE_TEXT_CONNECTING_EA_COM);
        core.SetDisconnectCallback(IspDisconnected,0);
        alerted=false;
        login.Start(core.GetLobbyApiRef(),ispAlerts,LOBBYLOGIN_CONTEXT_CONNECT,0,0);
    }
    OnlineLoginScreenManager* manager=OnlineLoginScreenManager::Instance();
    if (login.IsAlertSet() || alerted) {
        ShowAlert(login,manager);
        return;
    }
    if (login.GetStatus()!=LOBBYLOGIN_STATUS_IDLE) return;
    switch (login.GetContext()) {
    case LOBBYLOGIN_CONTEXT_CONNECT:
        manager->NeedToDNASAuthenticate=false;
        if (FEDatabase->IsLANMode()) manager->EALoginOutcome=USE_FOUND_ACCOUNT;
        if (manager->EALoginOutcome==OUTCOME_UNSET) break;
        login.DoContextConnect(online->GetLobbyServerAddr(),online->GetLobbyServerPort(),60000);
        return;
    case LOBBYLOGIN_CONTEXT_LOGIN:
        if ((manager->EALoginOutcome==USE_FOUND_ACCOUNT ||
            (manager->NeedToDNASAuthenticate && !manager->hasShownParentEmail)) &&
            *online->GetLobbyAccountName()) {
            login.DoContextLogin(online->GetLobbyAccountName(),online->GetLobbyPassword());
            return;
        }
        break;
    case LOBBYLOGIN_CONTEXT_TOS:
        if (!manager->EATermsAnswered) break;
        login.DoContextTOS(manager->EATermsAccepted);
        return;
    case LOBBYLOGIN_CONTEXT_SELPERS:
        if (FEDatabase->IsLANMode()) {
            online->SetLobbyPersona(online->GetLobbyAccountName());
            login.DoContextSelPers(online->GetLobbyAccountName());
            return;
        }
        if (!*online->GetLobbyPersona()) break;
        login.DoContextSelPers(online->GetLobbyPersona());
        return;
    case LOBBYLOGIN_CONTEXT_DONE: {
        TheOnlineManager.StartLobby();
        LobbyUsers::Instance().UpdateCarName();
        if (stage!=0) return;
        LobbyApiMsgT response;
        char key[256];
        login.GetLastResponse(&response);
        TagFieldGetString(TagFieldFind(response.pData,"LKEY"),key,sizeof(key),"");
        login.Finish();
        online->SetState(cOnlineSettings::OLS_LOBBY_LOGGED_IN);
        core.SetAsyncServerMessages();
        if (!FEDatabase->IsLANMode()) {
            BuddyCore* buddy=BuddyCore::instance();
            if (!buddy->getApiRef()) {
                buddy->connect(online->GetLobbyPersona(),key,BuddyConnected,this);
                stage=1;
                return;
            }
            buddy->resume();
            online->SetBuddyServerLoggedIn(true);
            RichPresence::Instance()->SetBuddyState(HLB_STAT_CHAT);
        }
        stage=2;
        return;
    }
    default:return;
    }
    manager->ChangeToNextScreen();
}


void UIOnlineIspConnect::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    OnlineLoginScreenManager* manager=OnlineLoginScreenManager::Instance();
    switch (message) {
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if (dialog) { DialogInterface::DismissDialog(dialog); dialog=0; }
        if (leaving || (manager->HasChosenPersona && !LobbyLogin::Instance().IsStarted())) return;
        leaving=true;
        manager->ChangeToPrevScreen();
        break;
    case FE_LOGIN_PERSONA_SET:
        if (!pcIspAwaitingSave) manager->ChangeToPrevScreen();
        else {
            cFEng::Get()->QueueGameMessage(FE_MSG_MEMORY_CARD_UPDATE_UINT,0,0);
            goBack=true;
        }
        break;
    case FE_MSG_MEMORY_CARD_SCREEN_RESPONSE_UINT:
        countdown=pcIspDelayedSave?30:25;
        break;
    case FE_KEY_MEMORY_CARD_OPERATION_COMPLETE:
        if (!pcIspAwaitingSave) return;
        pcIspAwaitingSave=pcIspDelayedSave=false;
        if (goBack) manager->ChangeToPrevScreen();
        else manager->ChangeToNextScreen();
        break;
    case FE_KEY_SHOW_CDKEY:
        manager->NeedToChooseNetworkConfig=true;
        manager->hasShownParentEmail=true;
        manager->ChangeToNextScreen();
        break;
    case FE_LOGIN_CONNECTION_TIMEOUT:
        leaving=true;
        ExitOnlineMode(GetPackageName());
        break;
    case FE_LOGIN_CONFIRM_ALERT:
#ifdef _WIN32
        if (OpenOnlinePatchPage()) { ExitTheGameFlag=1; return; }
#endif
        DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
            text_hash_ok,text_hash_cancel,FE_LOGIN_CONFIRM_ALERT,FE_MSG_FEMSG_DISCONNECT,FE_MSG_FEMSG_DISCONNECT,first_dialog_button2,
            GetLocalizedString(FE_TEXT_PATCH_AVAILABLE));
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        ProcessLogin();
        if (stage==2) {
            manager->ChangeToNextScreen();
            OnlineLoginScreenManager::CommitSuicide();
        }
        break;
    }
}


MenuScreen* CreateOnlineIspConnectScreen(ScreenConstructorData* data)
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    const int screen=online->SelectedConnectingScreen;
    if (screen==2 || screen==3) {
        online->SelectedConnectingScreen=0;
        return CreateOnlineGameSessionSearch(data,static_cast<eOnlineConnectingType>(screen));
    }
    if (screen!=0) return 0;
    return AllocateOnlineMenuScreen<UIOnlineIspConnect>(data);
}
