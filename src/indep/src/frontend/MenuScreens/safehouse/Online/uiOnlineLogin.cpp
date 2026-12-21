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
void ExitOnlineMode(const char*);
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

bool OnlineLoginScreenManager::IsFrontdoor(const char* pkg) { return bStrICmp(pkg,Frontdoor)==0; }

bool OnlineLoginScreenManager::IsBackdoor(const char* pkg) { return bStrICmp(pkg,Backdoor)==0; }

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

void OnlineLoginScreenManager::ExitToScreen(const char* pkg)
{
    cFEng::Get()->QueuePackageSwitch(pkg,0,0,false);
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
    OL_CU_EnterBirthday(bool);
    void Act(const char*,unsigned int) ;
    void Draw() ;
    int GetMaxYear() ;
};

int OL_CU_EnterBirthday::GetMaxYear() { return 2000; }

void OL_CU_EnterBirthday::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x1492D7BEu);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->birthDay==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEDateWidget::Draw();
}

void OL_CU_EnterBirthday::Act(const char* parent_pkg,unsigned int data)
{
    if (data==0x0C407210u) {
        SetPackageName(parent_pkg);
        cFEng::Get()->QueuePackagePush("UI_DateEntry.fng",reinterpret_cast<int>(this),0,false);
    } else if (data==0xDA5B8712u) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        GetDate(&settings->birthDay,&settings->birthMonth,&settings->birthYear);
    }
}

#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../../online/LobbyAccount.hpp"
#include <cstdarg>
char* GetLocalizedString(unsigned int);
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
    OL_CU_AccountName(char*,int,bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_EnterPassword : public FEInputWidget {
public:
    OL_CU_EnterPassword(char*,int,bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_ConfirmPassword : public FEInputWidget {
public:
    OL_CU_ConfirmPassword(char*,int,bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_EnterEmail : public FEInputWidget {
public:
    OL_CU_EnterEmail(char*,int,bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_Country : public FEInputWidget {
public:
    OL_CU_Country(bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_Gender : public FEToggleWidget {
public:
    OL_CU_Gender(bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_ShareInfo : public FEToggleWidget {
public:
    OL_CU_ShareInfo(bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OL_CU_InformEA : public FEToggleWidget {
public:
    OL_CU_InformEA(bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class UIOLParentalEmail : public FEInputWidget {
public:
    UIOLParentalEmail(const char*,int,bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OLUEForgotAccountName : public FEButtonWidget {
public:
    OLUEForgotAccountName(bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OLUEForgotPassword : public FEButtonWidget {
public:
    OLUEForgotPassword(bool);
    void Draw() ;
    void Act(const char*,unsigned int) ;
};

class OLUEAAccountName : public FEInputWidget {
public:
    OLUEAAccountName(const char*,unsigned int,bool);
    void Draw() ;
};

class OLUEAAccountPassword : public FEInputWidget {
public:
    OLUEAAccountPassword(const char*,unsigned int,bool);
    void Draw() ;
};

class OL_CU_EnterEmailForRequest : public FEInputWidget {
public:
    OL_CU_EnterEmailForRequest(char*,int,bool);
    void Draw() ;
private:
    char* pEmailData;
};

class OLSPPersonaThing : public FEInputWidget {
    friend class UISelectPersona;
public:
    OLSPPersonaThing(bool,bool,const char*,unsigned int);
    void Draw() ;
    void Act(const char*,unsigned int) ;
private:
    bool bHasPersona;
};

void OL_CU_AccountName::Act(const char* parent_pkg,unsigned int data)
{
    FEInputWidget::Act(parent_pkg,data);
    if (data==0xDA5B8712u) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName,GetInputText(),64);
}

void OL_CU_EnterPassword::Act(const char* parent_pkg,unsigned int data)
{
    if (data==0xDA5B8712u) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->Password,GetInputText(),32);
    FEInputWidget::Act(parent_pkg,data);
}

void OL_CU_ConfirmPassword::Act(const char* parent_pkg,unsigned int data)
{
    if (data==0xDA5B8712u) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->ConfirmPassword,GetInputText(),32);
    FEInputWidget::Act(parent_pkg,data);
}

void OL_CU_EnterEmail::Act(const char* parent_pkg,unsigned int data)
{
    FEInputWidget::Act(parent_pkg,data);
    if (data==0xDA5B8712u) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->Email,GetInputText(),64);
}

void UIOLParentalEmail::Act(const char* parent_pkg,unsigned int data)
{
    FEInputWidget::Act(parent_pkg,data);
    if (data==0xDA5B8712u) bStrNCpy(OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail,GetInputText(),64);
}

void OL_CU_AccountName::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x65929D97u);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName[0]==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),"%s",OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName);
}

void OL_CU_EnterPassword::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x0903E809u);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->Password[0]==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),"*******");
}

void OL_CU_ConfirmPassword::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x99659496u);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->ConfirmPassword[0]==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),"*******");
}

void UIOLParentalEmail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x0020747Cu);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail[0]==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),"%s",OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail);
}

void OL_CU_EnterEmail::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x05B2B70Fu);
    if (OnlineLoginScreenManager::GetCreateAccountSettings()->Email[0]==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else if (bStrLen(OnlineLoginScreenManager::GetCreateAccountSettings()->Email)>18) {
        char tempbuf1[64];
        bStrNCpy(tempbuf1,OnlineLoginScreenManager::GetCreateAccountSettings()->Email,18);
        tempbuf1[18]=0;
        FEPrintf(GetDataObject(),"%s...",tempbuf1);
    } else FEPrintf(GetDataObject(),"%s",OnlineLoginScreenManager::GetCreateAccountSettings()->Email);
}

void OL_CU_Gender::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        settings->IsFemale=!settings->IsFemale;
    }
    bMovedLastUpdate=true;
    BlinkArrows(data); Draw();
}

void OL_CU_ShareInfo::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        settings->ShareInfo=!settings->ShareInfo;
    }
    bMovedLastUpdate=true;
    BlinkArrows(data); Draw();
}

void OL_CU_InformEA::Act(const char* parent_pkg,unsigned int data)
{
    if (data==0x9120409Eu || data==0xB5971BF1u) {
        CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
        settings->InformEA=!settings->InformEA;
    }
    cFEng::Get()->SendGameNotification(0x92B703B5u,parent_pkg,0xFFu);
    BlinkArrows(data); Draw();
}

void OL_CU_Gender::Draw()
{
    
    unsigned int hash=OnlineLoginScreenManager::GetCreateAccountSettings()->IsFemale?0x5B5AD1C9u:0x00193F3Eu;
    FEngAssignStringLanguage(GetDataObject(),hash);
    FEngAssignStringLanguage(GetTitleObject(),0xCB6B7CFFu);
}

void OL_CU_ShareInfo::Draw()
{
    Position();
    unsigned int hash=OnlineLoginScreenManager::GetCreateAccountSettings()->ShareInfo?0x70E01038u:0x417B25E4u;
    FEngAssignStringLanguage(GetDataObject(),hash);
    FEngAssignStringLanguage(GetTitleObject(),0xDA3CDDBBu);
}

void OL_CU_InformEA::Draw()
{
    Position();
    unsigned int hash=OnlineLoginScreenManager::GetCreateAccountSettings()->InformEA?0x70E01038u:0x417B25E4u;
    FEngAssignStringLanguage(GetDataObject(),hash);
    FEngAssignStringLanguage(GetTitleObject(),0x9B985275u);
}

void OL_CU_Country::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==0x0C407210u)
        cFEng::Get()->QueuePackagePush("OL_Create_Account_Country.fng",reinterpret_cast<int>(this),0,false);
    else if (data==0xDA5B8712u) OnlineLoginScreenManager::Instance()->EATermsAccepted=false;
}

void OL_CU_Country::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xF7B1F3F3u);
    int countryIdx=OnlineLoginScreenManager::GetCreateAccountSettings()->CountryIndex;
    FEString* loginData=GetDataObject();
    if (countryIdx==-1) FEngAssignStringLanguage(loginData,0xBB298A80u);
    else FEngAssignStringLanguage(loginData,FEngHashString("ON_CNTRY_%s",gCOUNTRY_CODES[countryIdx]));
}

void OLUEForgotAccountName::Draw() { FEngAssignStringLanguage(GetTitleObject(),0x03CD7C4Cu); }

void OLUEForgotPassword::Draw() { FEngAssignStringLanguage(GetTitleObject(),0xADBC52F2u); }

void OLUEForgotAccountName::Act(const char* parent_pkg ,unsigned int data)
{
    if (data==0x0C407210u) cFEng::Get()->QueuePackagePush("OL_ForgotAccountName.fng",0,0,false);
}

void OLUEForgotPassword::Act(const char* parent_pkg,unsigned int data)
{
    if (data!=0x0C407210u) return;
    const char* name=FEDatabase->GetOnlineSettings()->GetLobbyAccountName();
    if (name[0]==0) {
        DialogInterface::ShowOneButton(parent_pkg,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x5DAFD047u));
        return;
    }
    LobbyAccount::Instance().RequestLostPassword(name,0,0);
    DialogInterface::ShowOneButton(parent_pkg,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x8AA2AA13u));
}

void OLUEAAccountName::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x6B6538A1u);
    if (bStrLen(FEDatabase->GetOnlineSettings()->GetLobbyAccountName())==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),FEDatabase->GetOnlineSettings()->GetLobbyAccountName());
}

void OLUEAAccountPassword::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0xB34AB032u);
    if (bStrLen(FEDatabase->GetOnlineSettings()->GetLobbyPassword())==0)
        FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),"*******");
}

void OL_CU_EnterEmailForRequest::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(),0x05B2B70Fu);
    if (pEmailData && pEmailData[0]==0) FEngAssignStringLanguage(GetDataObject(),0xBB298A80u);
    else FEPrintf(GetDataObject(),"%s",pEmailData);
}

void OLSPPersonaThing::Draw() { FEPrintf(GetTitleObject(),"                                "); FEPrintf(GetDataObject(),GetInputText()); }

void OLSPPersonaThing::Act(const char* parent_pkg,unsigned int data)
{
    if (!bHasPersona) FEInputWidget::Act(parent_pkg,data);
    else if (data==0x0C407210u) cFEng::Get()->SendGameNotification(0x406415E3u,parent_pkg,0xFFu);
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
{ SetBackingOffsetX(-125.0f); SetInputText(init_string?init_string:GetLocalizedString(0x9700A5ADu)); }

OL_CU_EnterBirthday::OL_CU_EnterBirthday(bool enabled) : FEDateWidget(enabled)
{ 
    CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
    if (settings->birthDay==0) SetDate(1,1,1980);
    else SetDate(settings->birthDay,settings->birthMonth,settings->birthYear);
 }

#include "../../common/feUIWidgetMenu.hpp"
class UIUseExisting : public UIWidgetMenu {
public:
    UIUseExisting(ScreenConstructorData*); ~UIUseExisting() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
    UIOLAgeVerf(ScreenConstructorData*); ~UIOLAgeVerf() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup() ;
};
class UICreateUserPart1 : public UIWidgetMenu {
public:
    UICreateUserPart1(ScreenConstructorData*); ~UICreateUserPart1() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    using UIWidgetMenu::Setup;
    void Setup(CreateAccountSettings*); bool VerifyInformation(CreateAccountSettings*);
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
    FEPrintf(currentPackageName,FEHashUpper("info_text"),GetLocalizedString(0x371B340Fu));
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
    const char* titleText = GetLocalizedString(0xB32F2B49u);
    static_cast<FEInputWidget*>(AccountNameWidget)->SetTitle(titleText);
    PasswordWidget = GetWidget(accountPasswordWidgetID);
    titleText = GetLocalizedString(0x332C0B6Fu);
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
    DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x9DA1F76Du));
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
    UIEATerms(ScreenConstructorData*); ~UIEATerms() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class CountryScrollerDatum : public ScrollerDatum {
public:
    CountryScrollerDatum(char*,int,unsigned int); ~CountryScrollerDatum() ;
    int index;
};
class UICreateUserCountry : public MenuScreen {
public:
    UICreateUserCountry(ScreenConstructorData*); ~UICreateUserCountry() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void SetupSlots(); void Populate();
    Scrollerina m_scroller; int m_listStartIndex;
};
class UISelectPersona : public UIWidgetMenu {
public:
    UISelectPersona(ScreenConstructorData*); ~UISelectPersona() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void EnableDeletePersona(const bool&);
private:
    void Setup() ;
    static void CreatePersonaCB(LobbyApiMsgT*,void*);
    static void DeletePersonaCB(LobbyApiMsgT*,void*);
    int msgHandle; bool inDeleteMode,m_boLeavePersona;
    int m_nCreatePersonaCmdID; FEWidget* pPrevOptionWidget;
};
class UICreateUserPart2 : public UIWidgetMenu {
public:
    UICreateUserPart2(ScreenConstructorData*); ~UICreateUserPart2() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    bool showParentEmail;
private:
    void Setup() ; void CreateAccount();
    static void CreateAccountCB(LobbyApiMsgT*,void*);
    unsigned int shareInfoID,informEAID;
    bool creatingAccount; int msgHandle;
};
enum EmailResult { EMAIL_RESULT_NOTHING=0,EMAIL_RESULT_BAD_ADDRESS=1,EMAIL_DO_REQUEST=2 };
class uiGetUserEmailAddress : public UIWidgetMenu {
public:
    uiGetUserEmailAddress(ScreenConstructorData*); ~uiGetUserEmailAddress() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    int msgHandle; unsigned int m_emailWidgetID; FEWidget* m_emailWidget;
    char m_UserEmailAddress[50]; bool m_exit; EmailResult m_emailResult;
};
class UIEALogin : public MenuScreen {
public:
    UIEALogin(ScreenConstructorData*); ~UIEALogin() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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

void UICreateUserCountry::NotificationMessage(unsigned int message, FEObject*, unsigned int, unsigned int)
{
    switch (message)
    {
    case 0x72619778u: m_scroller.ScrollPrev(); break;
    case 0x911C0A4Bu: m_scroller.ScrollNext(); break;
    case 0x5073EF13u:
        for (int i = 0; i != 9; ++i) m_scroller.ScrollPrev();
        break;
    case 0xD9FEEC59u:
        for (int i = 0; i != 9; ++i) m_scroller.ScrollNext();
        break;
    case 0x406415E3u:
    {
        const int index = static_cast<CountryScrollerDatum*>(m_scroller.GetSelectedDatum())->index;
        OnlineLoginScreenManager::GetCreateAccountSettings()->CountryIndex = index;
        FEngStrCpy(FEDatabase->GetOnlineSettings()->CountryCode, gCOUNTRY_CODES[index]);
        cFEng::Get()->QueueMessage(0x3BF5B345u, GetPackage()->GetParentPackage()->GetName(),
            reinterpret_cast<FEObject*>(-1), 0xFFu);
        cFEng::Get()->SendPackageNotification(0x587C018Bu, GetPackageName(), 0);
        break;
    }
    case 0x9803F6E2u: m_scroller.UpdateMousePC(); break;
    case 0xE1FDE1D1u: cFEng::Get()->QueuePackagePop(1); break;
    }
}

void UICreateUserPart2::Setup()
{
    FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xE33DC0E1u);
    FEngSetLanguageHash(GetPackageName(),0x03312A84u,0x8E7F3EEEu);
}

void UISelectPersona::EnableDeletePersona(const bool& boEnable)
{
    FEObject* delete_object=FEngResolvePackageObject(GetPackageName(),0x43578DEAu);
    if (delete_object) FEngSetVisibility(delete_object,boEnable);
}

void UIEATerms::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch (msg) {
    case 0x911AB364u:
        OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        return;
    case 0xB19BA115u: break;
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

char* GetTranslatedString(int);
bool IsDigit(char);
void ExitOnlineMode(const char*);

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
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,GetTranslatedString(static_cast<int>(0xA5CF4291u)));
        return false;
    }
    eEACreateUserOutcomes result=current->Validate();
    if (result==CREATE_USER_PASSWORDS_DONT_MATCH) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0xFF99D845u));
        return false;
    }
    if (result==CREATE_USER_INVALID_BIRTHDAY) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0xA8DA51CFu));
        return false;
    }
    if (bStrLen(pInfo->AccountName)<4 || bStrLen(pInfo->AccountName)>16) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,0x4DA10F66u,4,16); return false;
    }
    if (IsDigit(pInfo->AccountName[0])) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,0x536C452Du); return false;
    }
    if (bStrLen(pInfo->Password)<4 || bStrLen(pInfo->Password)>16) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,0xD29A1A18u,4,16); return false;
    }
    if (!IsEmailAddressValid(pInfo->Email)) {
        DialogInterface::ShowOk(GetPackageName(),"",dialog_alert,0x7E77208Cu); return false;
    }
    return true;
}

void UICreateUserPart2::CreateAccount()
{
    CreateAccountSettings* settings=OnlineLoginScreenManager::GetCreateAccountSettings();
    LobbyAccountT acct(settings->AccountName,settings->Password,settings->Email,settings->birthDay,settings->birthMonth,settings->birthYear,!settings->IsFemale,settings->InformEA,settings->ShareInfo,settings->ParentEmail);
    int rc=LobbyAccount::Instance().CreateAccount(acct,CreateAccountCB,this);
    if (rc<0) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x906B132Au));
    } else {
        creatingAccount=true;
        msgHandle=DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,GetLocalizedString(0x44345F7Fu));
        OnlineLoginScreenManager::Instance()->NeedToDNASAuthenticate=true;
    }
}

void UICreateUserPart2::CreateAccountCB(LobbyApiMsgT* msg,void* context)
{
    UICreateUserPart2* menuScreen=static_cast<UICreateUserPart2*>(context);
    DialogInterface::DismissDialog(menuScreen->msgHandle); menuScreen->msgHandle=0;
    if (msg->code==0) {
        cFEng::Get()->SendGameNotification(0xB34A760Fu,menuScreen->GetPackageName(),0xFFu);
    } else if (msg->code==0x6475706C) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x67F1D911u));
    } else if (msg->code==0x64626572) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x91C92A94u));
    } else if (msg->code==0x6D61696C) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x7E77208Cu));
    } else if (msg->code==0x706D616C) {
        if (bStrCmp(menuScreen->GetPackageName(),gOL_PARENT_EMAIL)!=0) menuScreen->showParentEmail=true;
        return;
    } else if (msg->code==0x69706173) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0xD29A1A18u),4,16);
    } else if (msg->code==0x70617373) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0xC042C11Cu));
    } else if (msg->code==0x696E616D) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x4DA10F66u),4,16);
    } else if (msg->code==0x656C656E) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x6864BFEDu),50);
    } else if (msg->code==0x66696C74) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0xFE641264u));
    } else if (msg->code==0x746F6F79) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,GetLocalizedString(0x87983521u));
    } else if (msg->code==0x697A6970) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,"I18N: Your postal code is incorrect.");
    } else if (msg->code==0x696D7374) {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,"I18N: Your account name contains invalid characters");
    } else {
        DialogInterface::ShowOneButton(menuScreen->GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x2EB94B88u));
    }
}

void uiGetUserEmailAddress::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    bool highlightonexit=false;
    switch (msg) {
    case 0x2C0E485Au: ExitOnlineMode(GetPackageName()); break;
    case 0x0C407210u: case 0x406415E3u:
        if (pobj->NameHash==0xD79B07A0u) m_exit=true;
        break;
    case 0x34DC1BECu: m_exit=true; break;
    case 0xDA5B8712u:
        bStrNCpy(m_UserEmailAddress,GetCurrentInputWidget()->GetInputText(),50);
        m_emailResult=IsEmailAddressValid(m_UserEmailAddress)?EMAIL_DO_REQUEST:EMAIL_RESULT_BAD_ADDRESS;
        break;
    case 0xC9D30688u: RefreshWidgets(); break;
    case 0x911AB364u:
        cFEng::Get()->QueuePackagePop(1);
        highlightonexit=true;
        break;
    case 0xC98356BAu:
        if (m_exit) {
            cFEng::Get()->QueuePackagePop(1);
            highlightonexit=true;
        } else if (m_emailResult==EMAIL_RESULT_BAD_ADDRESS) {
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x7E77208Cu));
            m_emailResult=EMAIL_RESULT_NOTHING;
        } else if (m_emailResult==EMAIL_DO_REQUEST) {
            LobbyAccount::Instance().RequestLostUsername(m_UserEmailAddress,0,0);
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x34DC1BECu,0x34DC1BECu,GetLocalizedString(0xD4966F2Cu));
            RefreshWidgets(); m_emailResult=EMAIL_RESULT_NOTHING;
        }
        break;
    }
    if (highlightonexit) {
        FEPackage* package=FEPackageManager::Get()->FindPackage("OL_UseExisting.fng");
        if (package) {
            FEObject* button=package->GetCurrentButton();
            if (button && button->NameHash==0xB2980BABu) FEngApplyScript(button,0x249DB7B7u,true);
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
    const char* titleText = GetLocalizedString(0xBEDF2B09u);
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
    case 0x3098BF25u:
        cFEng::Get()->QueuePackageMessage(0xABC08912u,GetPackageName(),FEngFindObject(GetPackageName(),0xD79B07A0u)); return;
    case 0x0C407210u: case 0x406415E3u:
        if (!pobj || pobj->NameHash!=0xD79B07A0u) return;
        if (IsEmailAddressValid(OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail)) {
            gbParentalEmailHasBeenEntered=true; ResendData=true;
            FEngEnqueuePackageMessage(cFEng::Get(),0x587C018Bu,0,0);
        } else DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x3098BF25u,0x3098BF25u,GetLocalizedString(0x34D83742u));
        return;
    case 0x81017864u:
        bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail); return;
    case 0x911AB364u:
        ComingBack=true;
        std::memset(OnlineLoginScreenManager::GetCreateAccountSettings()->ParentEmail,0,64);
        FEngEnqueuePackageMessage(cFEng::Get(),0x587C018Bu,0,0); return;
    case 0xE1FDE1D1u: cFEng::Get()->QueuePackageSwitch(gOL_CREATE_USER_B,0,0,false); return;
    case 0xC9D30688u: case 0xDA5B8712u: RefreshWidgets(); return;
    default: return;
    }
}

void UIUseExisting::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case 0x35F8620Bu:
        cFEng::Get()->FindPackage(GetPackageName())->SetControlMask(0xFFu); return;
    case 0x0C407210u:
        if (!pobj || pobj->NameHash!=0xD79B07A0u) return;
        if (boAccountInfoFilled()) { m_boTryLogin=true; cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0); }
        return;
    case 0x406415E3u:
        if (boAccountInfoFilled()) { m_boTryLogin=true; cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0); }
        return;
    case 0x81017864u:
        if (pCurrentOption==AccountNameWidget) bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,FEDatabase->GetOnlineSettings()->GetLobbyAccountName());
        return;
    case 0x72619778u: FEngSetScript(GetPackageName(),0x444969FDu,0x0280164Fu,true); return;
    case 0x911C0A4Bu: FEngSetScript(GetPackageName(),0x444969FEu,0x0280164Fu,true); return;
    case 0x911AB364u:
        m_boTryLogin=false;
        FEDatabase->GetOnlineSettings()->SetLobbyAccountName(OnlineLoginScreenManager::Instance()->ValidExistingAccountName);
        FEDatabase->GetOnlineSettings()->SetLobbyPassword(OnlineLoginScreenManager::Instance()->ValidExistingPassword);
        OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case 0xC9D30688u: RefreshWidgets(); return;
    case 0xDA5B8712u: {
        FEInputWidget* widget=GetCurrentInputWidget();
        if (widget==AccountNameWidget) {
            if (bStrLen(widget->GetInputText())==0) {
                FEDatabase->GetOnlineSettings()->SetLobbyAccountName("");
                widget->SetInputText(GetLocalizedString(0xBB298A80u));
            } else FEDatabase->GetOnlineSettings()->SetLobbyAccountName(widget->GetInputText());
        } else if (widget==PasswordWidget) {
            if (bStrLen(widget->GetInputText())==0) {
                FEDatabase->GetOnlineSettings()->SetLobbyPassword("");
                widget->SetInputText(GetLocalizedString(0xBB298A80u));
            } else FEDatabase->GetOnlineSettings()->SetLobbyPassword(widget->GetInputText());
        }
        RefreshWidgets(); return;
    }
    case 0xE1FDE1D1u:
        if (m_boTryLogin) {
            ContinueLoggingin();
            m_boTryLogin=false;
        }
        else if (boAccountInfoFilled()) { m_boTryLogin=true; cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0); }
        return;
    default: return;
    }
}

void UICreateUserPart2::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case 0x11F8BE10u:
        OnlineLoginScreenManager::Instance()->NoNetworkConfig=true;
        cFEng::Get()->QueuePackageSwitch(gOL_PARENT_EMAIL,0,0,false); return;
    case 0x0C407210u:
        if (pobj->NameHash==0xD79B07A0u)
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,0x417B2601u,0x1A294DADu,0xA365B3D5u,0xB4623F67u,0xB4623F67u,first_dialog_button2,0x7E630FACu);
        return;
    case 0x24C7BE5Cu: cFEng::Get()->QueuePackageSwitch(gOL_LOGIN,0,0,false); return;
    case 0x3098BF25u: creatingAccount=false; ComingBack=true; OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case 0x911AB364u: case 0x904ACA43u: ComingBack=true; OnlineLoginScreenManager::Instance()->ChangeToPrevScreen(); return;
    case 0xB34A760Fu: {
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
    case 0xA365B3D5u: CreateAccount(); return;
    case 0xB4623F67u:
    {
        FEObject* object=FEngResolvePackageObject(GetPackageName(),0xD79B07A0u);
        const char* package=GetPackageName();
        if (object) {
            cFEng::Get()->SendPackageNotification(0xABC08912u,package,object);
            return;
        }
        cFEng::Get()->SendPackageNotification(0xABC08912u,package,0);
        return;
    }
    case 0xC9D30688u: RefreshWidgets(); return;
    case 0xC98356BAu:
        if (ResendData==true) { CreateAccount(); ResendData=false; return; }
        if (showParentEmail==true) {
            if (OnlineLoginScreenManager::Instance()->NoNetworkConfig)
                DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x11F8BE10u,0x34D83742u);
            else cFEng::Get()->SendGameNotification(0x11F8BE10u,GetPackageName(),0xFFu);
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
    case 0x3BF5B345u: case 0xDA52AF6Bu:
        pCurrentOption->Act(GetPackageName(),0xDA5B8712u); RefreshWidgets(); return;
    case 0x0C407210u:
        if (pobj->NameHash!=0xD79B07A0u) return;
        if (!cFEng::Get()->IsPackageInControl(GetPackageName())) return;
        if (!VerifyInformation(OnlineLoginScreenManager::GetCreateAccountSettings())) return;
        ConfigureWebOfferForTOS(); gbParentalEmailHasBeenEntered=false;
        FEngEnqueuePackageMessage(cFEng::Get(), 0x587C018Bu,0,0); return;
    case 0x81017864u: {
        FEInputWidget* currWidget=GetCurrentInputWidget();
        if (currWidget==GetWidget(m_uAccountNameWidgetId))
            bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,OnlineLoginScreenManager::GetCreateAccountSettings()->AccountName);
        else if (currWidget==GetWidget(m_uEmailWidgetId))
            bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,OnlineLoginScreenManager::GetCreateAccountSettings()->Email);
        return;
    }
    case 0x911AB364u:
        if (bAllowScroll) FEngEnqueuePackageMessage(cFEng::Get(), 0x587C018Bu,0,0);
        if (iPrevButtonMessage==0x911AB364u) OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        else OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        return;
    case 0xE1FDE1D1u:
        if (iPrevButtonMessage==0x911AB364u) OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        else OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        return;
    case 0xC9D30688u: case 0xDA5B8712u: {
        RefreshWidgets();
        float mouse_x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        float mouse_y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float center_x,center_y;
        FEngGetCenter(FEngResolvePackageObject(GetPackageName(),0x78B4E2A9u),center_x,center_y);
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
        if (msg->code==0x6475706C)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x5498E449u));
        else if (msg->code==0x66696C74)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x346CA432u));
        else if (msg->code==0x69706572)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0xE16C24E3u));
        else if (msg->code==0x6D617870)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x39B57034u));
        else if (msg->code==0x696E616D)
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x4904CDDEu),3,12);
        else
            DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x39B57034u));
    } else selectPersona->EnableDeletePersona(true);
    cFEng::Get()->SendGameNotification(0xAF0BBD92u,selectPersona->GetPackageName(),0xFFu);
}

void UISelectPersona::DeletePersonaCB(LobbyApiMsgT* msg,void* context)
{
    UISelectPersona* selectPersona=static_cast<UISelectPersona*>(context);
    DialogInterface::DismissDialog(selectPersona->msgHandle); selectPersona->msgHandle=0;
    if (msg->code!=0) DialogInterface::ShowOneButton(selectPersona->GetPackageName(),"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x6A4EC4ABu));
    cFEng::Get()->SendGameNotification(0xAF0BBD92u,selectPersona->GetPackageName(),0xFFu);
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
    static_assert(sizeof(ScreenNode)==20,"Native single-inheritance member pointers are4 bytes");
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
static_assert(sizeof(OnlineLoginScreenManager)==356,"Native constructor fields and EnterFront allocation");
#endif

MenuScreen* CreateUIOLEATermsScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(UIEATerms)==0x774,"Native complete allocation extent");
    return ::new ("UIEATerms",0) UIEATerms(data);
}

MenuScreen* CreateUIOLCreateUserScreenPart1(ScreenConstructorData* data)
{
    static_assert(sizeof(UICreateUserPart1)==0x12C,"Native complete allocation extent");
    return ::new ("UICreateUserPart1",0) UICreateUserPart1(data);
}

MenuScreen* CreateUIOLCreateUserCountry(ScreenConstructorData* data)
{
    static_assert(sizeof(UICreateUserCountry)==0xE4,"Native complete allocation extent");
    return ::new ("UICreateUserCountry",0) UICreateUserCountry(data);
}

MenuScreen* CreateUIOLSelectPersonaScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(UISelectPersona)==0x134,"Native complete allocation extent");
    return ::new ("UISelectPersona",0) UISelectPersona(data);
}

MenuScreen* CreateUIOLEALoginScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(UIEALogin)==0xE8,"Native complete allocation extent");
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
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),0xBE3C17B7u));
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),0xCA8CA439u));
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
        static_assert(sizeof(ScrollerSlot)==44,"Native account slot fields");
        void* memory=::operator new[](sizeof(ScrollerSlot));
        ScrollerSlot* slot=memory ? ::new(memory) ScrollerSlot : 0;
        FEngSNPrintf(szTemp,33,"option_%d",i+1);
        FEObject* object=FEngLookupObject(GetPackageName(),FEHashUpper(szTemp));
        FEString* str=(object && object->Type==FE_String) ? static_cast<FEString*>(object) : 0;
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
        static_assert(sizeof(AccountScrollerDatum)==28,"Native account datum fields");
        void* memory=::operator new[](sizeof(AccountScrollerDatum));
        AccountScrollerDatum* datum=memory ? ::new(memory) AccountScrollerDatum : 0;
        switch (i)
        {
        case 0:
            if (boAccountNameExist)
            {
                FEngSNPrintf(szOption,33,GetLocalizedString(0x3D0447AAu),szName);
                datum->m_eEALoginOutcome=USE_FOUND_ACCOUNT;
            }
            else
            {
                strcpy(szOption,GetLocalizedString(0xED21B47Fu));
                datum->m_eEALoginOutcome=WANTS_NEW_ACCOUNT;
            }
            break;
        case 1:
            if (boAccountNameExist)
            {
                strcpy(szOption,GetLocalizedString(0xED21B47Fu));
                datum->m_eEALoginOutcome=WANTS_NEW_ACCOUNT;
            }
            else
            {
                strcpy(szOption,GetLocalizedString(0x036E79B9u));
                datum->m_eEALoginOutcome=WANTS_EXISTING_ACCOUNT;
            }
            break;
        case 2:
            if (boAccountNameExist)
            {
                strcpy(szOption,GetLocalizedString(0x036E79B9u));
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
    FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xC033EA98u);
    PopulateAccountSlots();
    PopulateAccountOptions();
    m_AccountOptionScroller.SetMouseDownMsg(0x0C407210u);
    m_AccountOptionScroller.SetClickToSelectMode(true);
    LobbyLogin& login=LobbyLogin::Instance();
    if (login.IsStarted() && static_cast<int>(login.GetContext())>1)
    {
        login.Finish();
        ConnectionCore::Instance().Reset();
    }
}

void UIEALogin::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    switch (message)
    {
    case 0x0C407210u:
    case 0x406415E3u:
        if (OnlineLoginScreenManager* manager=OnlineLoginScreenManager::Instance())
            manager->EALoginOutcome=static_cast<AccountScrollerDatum*>(m_AccountOptionScroller.GetSelectedDatum())->m_eEALoginOutcome;
        cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
        return;
    case 0x2C0E485Au:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
        m_boExitOnline=true;
        cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
        return;
    case 0x34DC1BCFu:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
        return;
    case 0x72619778u: m_AccountOptionScroller.ScrollPrev(); return;
    case 0x911C0A4Bu: m_AccountOptionScroller.ScrollNext(); return;
    case 0x911AB364u:
    {
        const char* package=GetPackageName();
        msgHandle=DialogInterface::ShowTwoButtons(package,"",dialog_alert,
            0x70E01038u,0x417B25E4u,0x2C0E485Au,0x34DC1BCFu,
            first_dialog_button2,GetLocalizedString(0xAFFF7C7Au));
        return;
    }
    case 0xC98356BAu: m_AccountOptionScroller.UpdateMousePC(); return;
    case 0xE1FDE1D1u:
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
                static_cast<FEInputWidget*>(GetWidget(id))->SetTitle(GetLocalizedString(0x72BB728Eu));
            }
            ++emptyCount;
        } else {
            AddInputOption(::new (__FILE__,__LINE__) OLSPPersonaThing(true,true,personas.strNames[i],2));
            break;
        }
    }
    SetInitialOption(0);
    unsigned int heading=0x5DC29751u;
    if (inDeleteMode) heading=0x50EAC1E3u;
    FEngSetLanguageHash(GetPackageName(),0x03C458C1u,heading);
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
    case 0x2C0E485Bu:
        ExitOnlineMode(GetPackageName());
        break;
    case 0x1FAB5998u:
        if (msgHandle) { DialogInterface::DismissDialog(msgHandle);msgHandle=0; }
        FEDatabase->GetOnlineSettings()->SetLobbyPersona("");
        LobbyAccount::Instance().CancelPersonaCreation(m_nCreatePersonaCmdID);
        cFEng::Get()->SendGameNotification(0xC9D30688u,GetPackageName(),0xFF);
        break;
    case 0x347820BAu:
    {
        const char* package=GetPackageName();
        DialogInterface::ShowTwoButtons(package,"",dialog_alert,0x70E01038u,0x417B25E4u,
            0x34DC1BECu,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,
            GetLocalizedString(0x10A27A02u));
        break;
    }
    case 0x35F8620Bu:
        if (OnlineLoginScreenManager::Instance()->EALoginOutcome!=USE_FOUND_ACCOUNT)
            MemcardEnter(GetPackageName(),GetPackageName(),0x9141,0,0,0,0);
        for (int i=1;i<4;++i)
        {
            char temp[32];
            bSPrintf(temp,"option_backing_%d",i+1);
            const char* package=GetPackageName();
            RestartPersonaObjectScript(FEngResolvePackageObject(package,FEHashUpper(temp)),0x7AB5521Au);
        }
        break;
    case 0x34DC1BECu:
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
            DialogInterface::ShowOneButton(package,"",dialog_alert,0x417B2601u,
                0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x167BCF0Bu));
            break;
        }
        const char* package=GetPackageName();
        msgHandle=DialogInterface::ShowMessage(package,"",dialog_alert,
            GetLocalizedString(0xB709ACA9u),persona);
        const bool disabled=false;
        EnableDeletePersona(disabled);
        inDeleteMode=false;
        FEngSetVisible(GetPackageName(),0x95016184u);
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x5DC29751u);
        break;
    }
    case 0x34DC1BCFu:
        inDeleteMode=false;
        FEngSetVisible(GetPackageName(),0x95016184u);
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x5DC29751u);
        break;
    case 0x0C407210u:
    case 0x406415E3u:
    {
        OLSPPersonaThing* widget=static_cast<OLSPPersonaThing*>(pCurrentOption);
        if (!widget || !widget->bHasPersona || m_boLeavePersona || inDeleteMode)
            break;
        m_boLeavePersona=true;
        FEDatabase->GetOnlineSettings()->SetLobbyPersona(widget->GetInputText());
        cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
        break;
    }
    case 0xC519BFC0u:
    case 0xC519BFC3u:
        if (LobbyLogin::Instance().GetPersonaList().iNumNames>0)
        {
            inDeleteMode=true;
            FEngSetInvisible(GetPackageName(),0x95016184u);
            FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x50EAC1E3u);
            const char* package=GetPackageName();
            DialogInterface::ShowTwoButtons(package,"",dialog_alert,0x70E01038u,0x417B25E4u,
                0x347820BAu,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,
                GetLocalizedString(0x46527FD0u));
        }
        break;
    case 0x911AB364u:
    case 0xAA54BF29u:
        if (inDeleteMode)
        {
            inDeleteMode=false;
            cFEng::Get()->SendGameNotification(0xAF0BBD92u,GetPackageName(),0xFF);
        }
        else if (bAllowScroll)
            OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        break;
    case 0xE1FDE1D1u:
        if (m_boLeavePersona && bAllowScroll)
        {
            OnlineLoginScreenManager::Instance()->NeedToChoosePersona=false;
            OnlineLoginScreenManager::Instance()->HasChosenPersona=true;
            OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
            m_boLeavePersona=false;
        }
        break;
    case 0xDA5B8712u:
    {
        FEInputWidget* widget=static_cast<FEInputWidget*>(pCurrentOption);
        const char* persona=widget->GetInputText();
        if (!bStrLen(persona))
        {
            widget->SetInputText(GetLocalizedString(0x9700A5ADu));
            widget->Draw();
            break;
        }
        const char* package=GetPackageName();
        msgHandle=DialogInterface::ShowOneButton(package,"",dialog_alert,0x1A294DADu,
            0x1FAB5998u,0x1FAB5998u,GetLocalizedString(0x17828BEAu),persona);
        m_nCreatePersonaCmdID=LobbyAccount::Instance().CreatePersona(persona,&UISelectPersona::CreatePersonaCB,this);
        if (m_nCreatePersonaCmdID<0)
        {
            DialogInterface::DismissDialog(msgHandle);
            const char* errorPackage=GetPackageName();
            msgHandle=0;
            DialogInterface::ShowOneButton(errorPackage,"",dialog_alert,0x417B2601u,
                0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x150DFD4Cu));
            widget->SetInputText(GetLocalizedString(0x9700A5ADu));
            widget->Draw();
        }
        break;
    }
    case 0xC9D30688u:
    {
        FEInputWidget* widget=static_cast<FEInputWidget*>(pCurrentOption);
        widget->SetInputText(GetLocalizedString(0x9700A5ADu));
        widget->Draw();
        RestartPersonaObjectScript(object,0x249DB7B7u);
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
    const char* package=(this->*CurrentScreen->BackwardFunction)();
    CurrentScreen=FindScreen(package);
    cFEng::Get()->QueuePackageSwitch(package,0,0,false);
    if(IsFrontdoor(package)) {
        NetworkCore::Instance().Destroy();
        CommitSuicide();
    }
}

void UICreateUserCountry::SetupSlots()
{
    m_scroller.DeleteScrollerData();
    m_scroller.UnHighlightSelected();
    for (int i = 1; i <= 9; ++i)
    {
        ScrollerSlot* slot = ::new ScrollerSlot;
        char name[32];
        FEngSNPrintf(name, sizeof(name), "OPTION_NAME_%d", i);
        slot->AddData(FEngFindString(GetPackageName(), FEHashUpper(name)));
        FEngSNPrintf(name, sizeof(name), "OPTION_MOUSE_%d", i);
        slot->SetBacking(FEngFindObject(GetPackageName(), FEHashUpper(name)));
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
            char separator[] = "";
            datum = ::new CountryScrollerDatum(separator, index, 0);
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
    int NetConnConnect(const void*,const char*,int);
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetString(const char*,char*,int,const char*);
}
void ResetLobbySubsystems();
bool ShowOnlineConnectionError(unsigned int);
enum eOnlineConnectingType;
MenuScreen* CreateOnlineGameSessionSearch(ScreenConstructorData*,const eOnlineConnectingType&);
enum eLanguages;
eLanguages GetCurrentLanguage();
extern int ExitTheGameFlag;

namespace {
// PC 0091CA6F/70, 00982974. Provisional PC storage names.
bool pcIspAwaitingSave,pcIspDelayedSave;
char pcIspRegistrationText[21];

// PC 0089A250 and 0089A350. The PC stored language keys in the body field.
const unsigned int ispAlertText[LOBBYLOGIN_NUMALERTS]={
    0xccc6b264u,0x4a69f7aau,0xfe641264u,0x4a69f7aau,
    0x9bb9ccc3u,0x6cacf1ecu,0x3b33c4fcu,0x2eb94b88u,
    0xf3843955u,0xccc6b264u,0xf3843955u,0xf5ad272bu,
    0x9bb9ccc3u,0x6cacf1ecu,0xc042c11cu,0u
};
extern "C" __declspec(selectany) __declspec(allocate(".rdata")) const LobbyLoginAlertT ispAlerts[LOBBYLOGIN_NUMALERTS]={
    {0,0,reinterpret_cast<const char*>(0xccc6b264u),0},{1,0,reinterpret_cast<const char*>(0x4a69f7aau),0},
    {2,0,reinterpret_cast<const char*>(0xfe641264u),0},{3,0,reinterpret_cast<const char*>(0x4a69f7aau),0},
    {4,0,reinterpret_cast<const char*>(0x9bb9ccc3u),0},{5,0,reinterpret_cast<const char*>(0x6cacf1ecu),0},
    {6,0,reinterpret_cast<const char*>(0x3b33c4fcu),0},{7,0,reinterpret_cast<const char*>(0x2eb94b88u),0},
    {8,0,reinterpret_cast<const char*>(0xf3843955u),0},{9,0,reinterpret_cast<const char*>(0xccc6b264u),0},
    {10,0,reinterpret_cast<const char*>(0xf3843955u),0},{11,0,reinterpret_cast<const char*>(0xf5ad272bu),0},
    {12,0,reinterpret_cast<const char*>(0x9bb9ccc3u),0},{13,0,reinterpret_cast<const char*>(0x6cacf1ecu),0},
    {14,0,reinterpret_cast<const char*>(0xc042c11cu),0},{0,0,0,0}
};

void IspDisconnected(LobbyCoreN::OnlineDisconnectReason reason,LobbyApiMsgT*,void*)
{
    BuddyCore::instance()->handledisconnect();
    ShowOnlineConnectionError(reason==LobbyCoreN::DISC_SERVER_DOWN?0xccc6b264u:0);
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
    void ShowAlert(LobbyLogin&,OnlineLoginScreenManager*);
    static void BuddyConnected(int,void*);
public:
    explicit UIOnlineIspConnect(ScreenConstructorData*);
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};
static_assert(sizeof(UIOnlineIspConnect)==0x44,"PC ISP screen allocation");

// PC 00533650
UIOnlineIspConnect::UIOnlineIspConnect(ScreenConstructorData* data)
    :MenuScreen(data),stage(0),dialog(0),launched(!pcIspAwaitingSave),leaving(false),
     networkState(1),alerted(false),goBack(false),countdown(-1)
{
    const unsigned int title=LobbyLogin::Instance().IsStarted()?
        (FEDatabase->IsLANMode()?0x60129941u:0x1b9c916eu):0xd5344356u;
    FEngSetLanguageHash(GetPackageName(),0x42adb44cu,title);
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if (online->GetState()==cOnlineSettings::OLS_NETWORK_UNINITIALIZED) {
        NetworkCore::Instance().Init();
        NetConnConnect(0,0,0);
        online->SetState(cOnlineSettings::OLS_CONNECTED_TO_ISP);
    }
}

extern "C" void HLBApiPresenceDiff(HLBApiRefT*,const char*,const char*);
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
            0x417b2601u,0x2c0e485au,0x13138f54u);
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
            dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417b2601u,0x80e8874fu,0x1973da3au);
        } else {
            dialog=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                0x70e01038u,0x417b25e4u,0x80e8874fu,0x406415e3u,0x406415e3u,first_dialog_button1,0xc5c25c87u);
        }
        return;
    }
    ResetLobbySubsystems();
    unsigned int text=ispAlertText[kind];
    if (FEDatabase->IsLANMode() && (kind==LOBBYLOGIN_ALERT_SERVERDOWN ||
        kind==LOBBYLOGIN_ALERT_CONNTIMEOUT || kind==LOBBYLOGIN_ALERT_DISC)) text=0xa2717c2au;
    FEngSetScript(GetPackageName(),0xed03d1d3u,0xbcbfcc87u,true);
    if (alert->uFlags==-1 && alert->pBody && !bStrCmp(alert->pBody,"NEED_UPDATE")) {
        dialog=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
            0x417b2601u,0x1a294dadu,0xa8de4cd2u,0xcac20c24u,0xcac20c24u,first_dialog_button1,0x10073c4fu);
    } else {
        unsigned int action=0xcac20c24u;
        if (kind==LOBBYLOGIN_ALERT_CONNTIMEOUT) action=0x94292dd0u;
        if (kind==LOBBYLOGIN_ALERT_CHEAT_DEVICE || kind==LOBBYLOGIN_ALERT_DASHBOARD) action=0x406415e3u;
        if (kind==LOBBYLOGIN_ALERT_PERSONA_SET) action=0x5577a88bu;
        dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417b2601u,action,0u,text);
    }
}

// PC 00553980
void UIOnlineIspConnect::ProcessLogin()
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if (online->GetState()!=cOnlineSettings::OLS_CONNECTED_TO_ISP) return;
    LobbyLogin& login=LobbyLogin::Instance();
    LobbyCore& core=LobbyCore::Instance();
    if (!login.IsStarted()) {
        core.InitSubsystems();
        FEngSetLanguageHash(GetPackageName(),0x42adb44cu,FEDatabase->IsLANMode()?0x60129941u:0x1b9c916eu);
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

// PC 0055BD10
void UIOnlineIspConnect::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    OnlineLoginScreenManager* manager=OnlineLoginScreenManager::Instance();
    switch (message) {
    case 0x0c407210u:
    case 0x406415e3u:
        if (dialog) { DialogInterface::DismissDialog(dialog); dialog=0; }
        if (leaving || (manager->HasChosenPersona && !LobbyLogin::Instance().IsStarted())) return;
        leaving=true;
        manager->ChangeToPrevScreen();
        break;
    case 0x5577a88bu:
        if (!pcIspAwaitingSave) manager->ChangeToPrevScreen();
        else {
            cFEng::Get()->QueueGameMessage(0x461a18eeu,0,0);
            goBack=true;
        }
        break;
    case 0x5afe12f4u:
        countdown=pcIspDelayedSave?30:25;
        break;
    case 0x7e998e5eu:
        if (!pcIspAwaitingSave) return;
        pcIspAwaitingSave=pcIspDelayedSave=false;
        if (goBack) manager->ChangeToPrevScreen();
        else manager->ChangeToNextScreen();
        break;
    case 0x80e8874fu:
        manager->NeedToChooseNetworkConfig=true;
        manager->hasShownParentEmail=true;
        manager->ChangeToNextScreen();
        break;
    case 0x94292dd0u:
        leaving=true;
        ExitOnlineMode(GetPackageName());
        break;
    case 0xa8de4cd2u:
#ifdef _WIN32
        if (OpenOnlinePatchPage()) { ExitTheGameFlag=1; return; }
#endif
        DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
            0x417b2601u,0x1a294dadu,0xa8de4cd2u,0x2c0e485au,0x2c0e485au,first_dialog_button2,
            GetLocalizedString(0x10073c4fu));
        break;
    case 0xc98356bau:
        ProcessLogin();
        if (stage==2) {
            manager->ChangeToNextScreen();
            OnlineLoginScreenManager::CommitSuicide();
        }
        break;
    }
}

// PC 00570910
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
