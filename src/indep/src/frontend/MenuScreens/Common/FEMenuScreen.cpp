#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "FEMenuScreen.hpp"
#include "../../../eaxsound/EAXSound.hpp"

#pragma bss_seg(push, ".bss$W92")
int MenuScreen::gEAMIconState;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$743")
bool MenuScreen::ShowingEAMessenger;
#pragma bss_seg(pop)

// PC 00572E80 | PS2 UpdateStatusIcons__10MenuScreenib
void MenuScreen::UpdateStatusIcons(int iconType, bool on)
{
    unsigned int mask = 1u << iconType;
    int oldState = gEAMIconState;
    if (on) gEAMIconState |= mask;
    else gEAMIconState &= mask ^ 0xFFu;
    if (gEAMIconState != oldState) cFEng::Get()->QueueGameMessage(0x9757A0C0u, 0, 0xFFu);
}

// PC 00572ED0 | PS2 UpdateEAMIcons__10MenuScreen
void MenuScreen::UpdateEAMIcons()
{
    for (int i = 0; i < 4; ++i)
    {
        switch (i)
        {
        case 0:
            if (gEAMIconState & 1) FEngSetScript(GetPackageName(), 0xFC050956u, 0x4F90CF9Bu, false);
            else FEngSetScript(GetPackageName(), 0xFC050956u, 0x00171A7Du, true);
            break;
        case 1:
            if (gEAMIconState & 2) FEngSetScript(GetPackageName(), 0x94D342D6u, 0x4F90CF9Bu, false);
            else FEngSetScript(GetPackageName(), 0x94D342D6u, 0x00171A7Du, true);
            break;
        case 2:
            if (gEAMIconState & 4) FEngSetScript(GetPackageName(), 0x7D50BD09u, 0x4F90CF9Bu, false);
            else FEngSetScript(GetPackageName(), 0x7D50BD09u, 0x00171A7Du, true);
            break;
        case 3:
            if (gEAMIconState & 8) FEngSetScript(GetPackageName(), 0x024C278Bu, 0x4F90CF9Bu, false);
            else FEngSetScript(GetPackageName(), 0x024C278Bu, 0x00171A7Du, true);
            break;
        }
    }
}

#include "feKeyboardInput.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../database/OnlineDB.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../online/LobbyCore.hpp"
#include "../../../../bware/inc/bware.hpp"
#include <cstdarg>
void FESoundControl(bool,const char*);
char* GetLocalizedString(unsigned int);
extern const char* const g_GameRoomName;
MenuScreen* currentOnlineMenu_=0;
unsigned int gAcceptingGameDialogHandle=0;
#include "../../../online/BuddyCore.hpp"
extern BuddySettings gBuddySettings;
char gCallingScreenPackageName[64];
unsigned int Button_Action_Hashes_PC[17][5];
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


MenuScreen::MenuScreen(ScreenConstructorData* data)
{
    mDirectionForNextSound=0;bEnableEAMessenger=false;
    ConstructData=*data;PackageFilename=data->PackageFilename;
    IsGarageScreen=false;TextInputObject=0;mPlaySound=true;
    FESoundControl(true,PackageFilename);mStartCapturingFromKeyboard=0;
    UpdateEAMIcons();bEnableEAMessenger=!FEDatabase->IsLANMode();
    cFrontendDatabase* database=FEDatabase;
    if(database->IsOnlineMode() && database->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN)
        cFEng::Get()->QueuePackageMessage(0x41AAF577u,PackageFilename,0);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x6B364F8Bu),0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x79354351u),0x682u);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x1BB3C514u),0x1BB3C514u);
    if(bStrCmp(GetPackageName(),"InGameDialog.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_Dialog.fng")!=0 &&
        bStrCmp(GetPackageName(),"ControllerUnplugged.fng")!=0 &&
        bStrCmp(GetPackageName(),"Dialog.fng")!=0 &&
        bStrCmp(GetPackageName(),"EA_Trax.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_Dialog_Stacked_Buttons.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_GameRoom_Car_Select.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_GameRoom_Edit_Race.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_GameRoom_Player_Details.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_EAMessenger.fng")!=0 &&
        !cFEng::Get()->IsPackagePushed("OL_EAMessenger.fng")) currentOnlineMenu_=this;
}


MenuScreen::~MenuScreen()
{
    FESoundControl(false,PackageFilename);bEnableEAMessenger=false;
    if(bStrCmp(GetPackageName(),"InGameDialog.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_Dialog.fng")!=0 &&
        bStrCmp(GetPackageName(),"ControllerUnplugged.fng")!=0 &&
        bStrCmp(GetPackageName(),"Dialog.fng")!=0 &&
        bStrCmp(GetPackageName(),"EA_Trax.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_Dialog_Stacked_Buttons.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_GameRoom_Car_Select.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_GameRoom_Edit_Race.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_GameRoom_Player_Details.fng")!=0 &&
        bStrCmp(GetPackageName(),"OL_EAMessenger.fng")!=0 &&
        !cFEng::Get()->IsPackagePushed("OL_EAMessenger.fng")) currentOnlineMenu_=0;
}


const char* MenuScreen::FEngGetEditedString()
{
    return TextInputObject?gKeyboardManager.GetEditedString():0;
}


#pragma auto_inline(off)
bool MenuScreen::CheckKeyboard(unsigned int msg)
{
    if(msg==0xC98356BAu && TextInputObject) {
        if(mStartCapturingFromKeyboard==1) {mStartCapturingFromKeyboard=2;return true;}
        if(mStartCapturingFromKeyboard==2) {mStartCapturingFromKeyboard=3;gKeyboardManager.Enable();}
    }
    if(!TextInputObject) return false;
    if(msg==0xD15C04ECu) {
        gKeyboardManager.RevertToOriginalString();gKeyboardManager.EndCapture();
        TextInputObject->Notify(0xC98356BAu);FEngEndTextInput();return false;
    }
    if(gKeyboardManager.IsCapturing()) {
        if(msg==0x911AB364u) TextInputObject->EscapePressed();
        else if(msg==0x406415E3u) TextInputObject->ReturnPressed();
        else TextInputObject->Notify(msg);
    }
    return true;
}
#pragma auto_inline(on)


void MenuScreen::HandleGameSessionJoinDialog(int result)
{
    if(result>=0) {
        gAcceptingGameDialogHandle=DialogInterface::ShowMessage(PackageFilename,"animating",dialog_none,0x984B3ECBu,gBuddySettings.buddyName);
    } else {
        const char* text=GetLocalizedString(0x331F4F58u);
        DialogInterface::ShowOneButton(PackageFilename,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,text);
    }
}


void MenuScreen::ChallengeAcceptGameCB(LobbyApiMsgT* message,void* context)
{
    if(gAcceptingGameDialogHandle) {
        DialogInterface::DismissDialog(static_cast<int>(gAcceptingGameDialogHandle));gAcceptingGameDialogHandle=0;
    }
    if(message->code==0) {
        FEDatabase->GetOnlineSettings()->GameDetails=eJOINING;
        cFEng::Get()->FindPackageWithControl();
        int port=FEDatabase->GetPlayersJoystickPort(0);
        unsigned int mask=port==0?1u:port==1?2u:port==2?4u:port==3?8u:0u;
        cFEng::Get()->QueuePackageSwitch(g_GameRoomName,0,mask,false);
    } else {
        MenuScreen* screen=static_cast<MenuScreen*>(context);
        const char* package=screen?screen->PackageFilename:"";
        FEngSetScript(gCallingScreenPackageName,0x47FF4E7Cu,0x6EBBFB68u,true);
        unsigned int hash;
        switch(static_cast<unsigned int>(message->code)) {
        case 0x7567616Du:hash=0x331F4F58u;break;
        case 0x66756C6Cu:hash=0xD155595Au;break;
        case 0x70617373u:hash=0xB5EAA702u;break;
        case 0x61737461u:hash=0x1C098DDFu;break;
        case 0x696E7670u:hash=0x4AD41E75u;break;
        default:hash=0x7AA591CCu;break;
        }
        const char* text=GetLocalizedString(hash);
        DialogInterface::ShowOneButton(package,"",dialog_alert,0x417B2601u,0x0B1FB0B6u,0x0B1FB0B6u,text);
    }
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

void MenuScreen::FEngEndTextInput()
{
    delete TextInputObject;
    TextInputObject=0;
    mStartCapturingFromKeyboard=0;
}

void MenuScreen::FEngAbortTextInput()
{
    delete TextInputObject;
    TextInputObject=0;
    mStartCapturingFromKeyboard=0;
}

void MenuScreen::FEngBeginTextInput(unsigned int object_hash,unsigned int edit_mode,const char* initial_string,const char* title_string ,unsigned int max_text_length)
{
    TextInputObject=::new ("FEngTextInputObject",0) FEngTextInputObject(this,FEngFindString(PackageFilename,object_hash),edit_mode,initial_string,max_text_length);
    gKeyboardManager.Disable();
    mStartCapturingFromKeyboard=1;
}

void MenuScreen::BaseNotifySound(unsigned int message, FEObject*, unsigned int, unsigned int)
{
    eMenuSoundTriggers trigger = static_cast<eMenuSoundTriggers>(-1);
    switch (message)
    {
    case 0x480DF13Fu:
    case 0x4A7C2341u:
    case 0xB205316Cu:
    case 0xE7DAFAEEu:
        trigger = static_cast<eMenuSoundTriggers>(0); break;
    case 0x48122792u:
    case 0x4A805994u:
    case 0x4AC5E165u:
        trigger = static_cast<eMenuSoundTriggers>(2); break;
    case 0x9AFA53A7u:
        trigger = static_cast<eMenuSoundTriggers>(3); break;
    case 0x7B6B89D7u:
    case 0xFC543E69u:
        trigger = static_cast<eMenuSoundTriggers>(4); break;
    case 0x480C9A58u:
    case 0x4A7ACC5Au:
        trigger = static_cast<eMenuSoundTriggers>(5); break;
    case 0xDC49A694u:
        trigger = static_cast<eMenuSoundTriggers>(6); break;
    case 0x610FB233u:
    case 0x610FB234u:
    case 0x610FB235u:
    case 0x610FB236u:
    case 0x610FB237u:
    case 0x610FB238u:
    case 0x9B59E056u:
        trigger = static_cast<eMenuSoundTriggers>(7); break;
    case 0x6B283007u:
    case 0x6BC1CD5Du:
    case 0xC989909Fu:
        trigger = static_cast<eMenuSoundTriggers>(10); break;
    case 0xE3FB93BEu:
    case 0xF4B32D4Du:
    case 0xFABBBF40u:
        trigger = static_cast<eMenuSoundTriggers>(11); break;
    case 0x7D35DA25u:
    case 0x905FB857u:
        trigger = static_cast<eMenuSoundTriggers>(12); break;
    case 0xEE54C987u:
        trigger = static_cast<eMenuSoundTriggers>(13); break;
    case 0x5C928AC2u:
        trigger = static_cast<eMenuSoundTriggers>(14); break;
    case 0x6A95F040u:
        trigger = static_cast<eMenuSoundTriggers>(15); break;
    case 0x6A9AA0EAu:
        trigger = static_cast<eMenuSoundTriggers>(16); break;
    case 0x65A03426u:
        trigger = static_cast<eMenuSoundTriggers>(17); break;
    case 0x4E7CCC80u:
        trigger = static_cast<eMenuSoundTriggers>(18); break;
    case 0xAC57BDB2u:
        trigger = static_cast<eMenuSoundTriggers>(19); break;
    case 0x1CFAD52Bu:
        trigger = static_cast<eMenuSoundTriggers>(20); break;
    case 0x91970159u:
        trigger = static_cast<eMenuSoundTriggers>(21); break;
    case 0xC477473Au:
        trigger = static_cast<eMenuSoundTriggers>(22); break;
    case 0x5A0FDF7Cu:
        trigger = static_cast<eMenuSoundTriggers>(24); break;
    case 0x5A0FDF7Du:
    case 0xC45AF53Bu:
        trigger = static_cast<eMenuSoundTriggers>(25); break;
    case 0x43BE891Au:
    case 0x4FB99CCDu:
        trigger = static_cast<eMenuSoundTriggers>(26); break;
    case 0x334F3B79u:
        trigger = static_cast<eMenuSoundTriggers>(27); break;
    case 0x334F3B7Au:
    case 0x4810A91Bu:
        trigger = static_cast<eMenuSoundTriggers>(28); break;
    case 0x2DD4FE18u:
        trigger = static_cast<eMenuSoundTriggers>(38); break;
    case 0x56D0CB98u:
        trigger = static_cast<eMenuSoundTriggers>(39); break;
    case 0x3159062Bu:
        trigger = static_cast<eMenuSoundTriggers>(40); break;
    case 0x46BB84C6u:
    case 0x4FB99CCEu:
        trigger = static_cast<eMenuSoundTriggers>(41); break;
    case 0x1E9AE519u:
        trigger = static_cast<eMenuSoundTriggers>(42); break;
    case 0x90429475u:
        trigger = static_cast<eMenuSoundTriggers>(46); break;
    case 0x2AC2CD24u:
        trigger = static_cast<eMenuSoundTriggers>(47); break;
    case 0x802009F9u:
        trigger = static_cast<eMenuSoundTriggers>(48); break;
    case 0xDDD9C41Eu:
        trigger = static_cast<eMenuSoundTriggers>(49); break;
    case 0x4BEAF019u:
        trigger = static_cast<eMenuSoundTriggers>(50); break;
    case 0x2E287C68u:
        trigger = static_cast<eMenuSoundTriggers>(51); break;
    case 0xED78878Cu:
        trigger = static_cast<eMenuSoundTriggers>(52); break;
    case 0xB8AFE646u:
        trigger = static_cast<eMenuSoundTriggers>(53); break;
    case 0x2E21E843u:
        trigger = static_cast<eMenuSoundTriggers>(54); break;
    case 0x4FBFB02Bu:
    case 0x7358A1F0u:
    case 0xAAB576ABu:
        trigger = static_cast<eMenuSoundTriggers>(74); break;
    case 0xA4F871DBu:
    case 0xDEDF0B4Cu:
        trigger = static_cast<eMenuSoundTriggers>(75); break;
    case 0x4E1DA7E5u:
        trigger = static_cast<eMenuSoundTriggers>(85); break;
    case 0xB25C8563u:
        trigger = static_cast<eMenuSoundTriggers>(86); break;
    case 0x299148C8u:
        trigger = static_cast<eMenuSoundTriggers>(87); break;
    case 0x145B13C0u:
    case 0x58AA827Au:
        trigger = static_cast<eMenuSoundTriggers>(88); break;
    case 0x478FFB47u:
    case 0x8C40ED95u:
    case 0xC4A06D0Fu:
        trigger = static_cast<eMenuSoundTriggers>(89); break;
    case 0xB6471CC6u:
        trigger = static_cast<eMenuSoundTriggers>(90); break;
    case 0x1ABBE49Bu:
    case 0xB1BF9795u:
        trigger = static_cast<eMenuSoundTriggers>(103); break;
    case 0x7238782Du:
    case 0xE9B28A67u:
        trigger = static_cast<eMenuSoundTriggers>(104); break;
    case 0x52F69B81u:
    case 0xAB7A5FC7u:
        trigger = static_cast<eMenuSoundTriggers>(105); break;
    case 0x4949060Au:
    case 0xE28CAC90u:
        trigger = static_cast<eMenuSoundTriggers>(106); break;
    case 0x0A888DDCu:
    case 0xA3CC3462u:
        trigger = static_cast<eMenuSoundTriggers>(107); break;
    case 0x81DA4B22u:
    case 0xF9545D5Cu:
        trigger = static_cast<eMenuSoundTriggers>(108); break;
    case 0x59E562D8u:
    case 0xD15F7512u:
        trigger = static_cast<eMenuSoundTriggers>(109); break;
    case 0x8F7385ABu:
    case 0xD792FF31u:
        trigger = static_cast<eMenuSoundTriggers>(110); break;
    case 0x08464444u:
    case 0x3A62513Eu:
        trigger = static_cast<eMenuSoundTriggers>(111); break;
    case 0x3B7FAC4Cu:
    case 0x8E2658C6u:
        trigger = static_cast<eMenuSoundTriggers>(112); break;
    case 0x6B267E15u:
    case 0xE2A0904Fu:
        trigger = static_cast<eMenuSoundTriggers>(113); break;
    case 0x01CD9276u:
    case 0x97B397B0u:
        trigger = static_cast<eMenuSoundTriggers>(114); break;
    case 0x4688F23Fu:
    case 0x84D07AF9u:
        trigger = static_cast<eMenuSoundTriggers>(115); break;
    case 0x40927E58u:
    case 0xCAF4D21Eu:
        trigger = static_cast<eMenuSoundTriggers>(116); break;
    case 0x3B7FF2ABu:
    case 0x8E269F25u:
        trigger = static_cast<eMenuSoundTriggers>(117); break;
    case 0x52F29A56u:
        trigger = static_cast<eMenuSoundTriggers>(118); break;
    case 0x54EBD897u:
        trigger = static_cast<eMenuSoundTriggers>(123); break;
    case 0xB4FF8CD3u:
        trigger = static_cast<eMenuSoundTriggers>(124); break;
    case 0xADCE9EECu:
        trigger = static_cast<eMenuSoundTriggers>(125); break;
    case 0x14C85C88u:
        trigger = static_cast<eMenuSoundTriggers>(126); break;
    case 0x2E70DC92u:
        trigger = static_cast<eMenuSoundTriggers>(127); break;
    case 0xFA274177u:
        trigger = static_cast<eMenuSoundTriggers>(128); break;
    case 0xBA0159B3u:
        trigger = static_cast<eMenuSoundTriggers>(129); break;
    case 0xAD0FBB98u:
        trigger = static_cast<eMenuSoundTriggers>(130); break;
    case 0x14C293B4u:
        trigger = static_cast<eMenuSoundTriggers>(131); break;
    case 0xA07F7EA9u:
        trigger = static_cast<eMenuSoundTriggers>(132); break;
    case 0x4A7E0941u:
        trigger = static_cast<eMenuSoundTriggers>(133); break;
    case 0x672DFAFDu:
        trigger = static_cast<eMenuSoundTriggers>(134); break;
    case 0x50B3FA79u:
        trigger = static_cast<eMenuSoundTriggers>(135); break;
    case 0x7F63059Bu:
        trigger = static_cast<eMenuSoundTriggers>(136); break;
    case 0x9F032957u:
        trigger = static_cast<eMenuSoundTriggers>(137); break;
    case 0x1B325F9Du:
        trigger = static_cast<eMenuSoundTriggers>(138); break;
    case 0xA6362B4Bu:
        trigger = static_cast<eMenuSoundTriggers>(139); break;
    case 0x00B06E92u:
        trigger = static_cast<eMenuSoundTriggers>(140); break;
    case 0xD93BCF6Eu:
        trigger = static_cast<eMenuSoundTriggers>(141); break;
    case 0x0BDDC0D2u:
        trigger = static_cast<eMenuSoundTriggers>(142); break;
    case 0xEE0EEA7Eu:
        trigger = static_cast<eMenuSoundTriggers>(143); break;
    case 0x48ED7349u:
        trigger = static_cast<eMenuSoundTriggers>(144); break;
    case 0x44D43738u:
        trigger = static_cast<eMenuSoundTriggers>(145); break;
    case 0x0217C99Fu:
        trigger = static_cast<eMenuSoundTriggers>(146); break;
    case 0xB11FB113u:
        trigger = static_cast<eMenuSoundTriggers>(147); break;
    case 0x1CA2354Cu:
        trigger = static_cast<eMenuSoundTriggers>(148); break;
    case 0xEA2747C5u:
        trigger = static_cast<eMenuSoundTriggers>(149); break;
    case 0x63E5ED6Fu:
        trigger = static_cast<eMenuSoundTriggers>(150); break;
    case 0x958E0BD3u:
        trigger = static_cast<eMenuSoundTriggers>(151); break;
    case 0x746D7CDBu:
        trigger = static_cast<eMenuSoundTriggers>(152); break;
    case 0x7C002DCAu:
        trigger = static_cast<eMenuSoundTriggers>(153); break;
    case 0xB86367CBu:
        trigger = static_cast<eMenuSoundTriggers>(154); break;
    case 0x4B680587u:
        trigger = static_cast<eMenuSoundTriggers>(155); break;
    case 0x80F21152u:
        trigger = static_cast<eMenuSoundTriggers>(156); break;
    case 0x4F072ECAu:
        trigger = static_cast<eMenuSoundTriggers>(157); break;
    case 0x997DD91Du:
        trigger = static_cast<eMenuSoundTriggers>(158); break;
    case 0x6E437A7Bu:
        trigger = static_cast<eMenuSoundTriggers>(159); break;
    }
    trigger = NotifySoundMessage(message, trigger);
    if (trigger != static_cast<eMenuSoundTriggers>(-1)) g_pEAXSound->PlayUISoundFX(trigger);
}

// Native frontend notification and online challenge dependency chain.
#include "../../../world/OnlineManager.hpp"
#include "../../../misc/GameFlow.hpp"
#include "../../../Main/Event.h"
#include "../../../online/LobbyChat.hpp"
#include "../../../online/LobbyLogin.hpp"
#include "../../../online/LobbyGameSessions.hpp"
#include "../../../online/BuddyCore.hpp"
#include "../../../online/NetworkCore.hpp"
#include "../safehouse/Online/uiOnlineLogin.hpp"
#include <cstdint>

extern Timer MessengerCreationTimer;
extern float g_KBDelaySeconds;
extern int ExitTheGameFlag;
extern unsigned int pcRaceResultsBlockState,pcMainMenuOnlineState;
extern unsigned char pcRaceResultsBlockFlag,pcMainMenuOnlineFlagA;
extern int onlineSessionCountdown;
// Native initialized value8F48E8 isFFFFFFFF. Original spelling is unresolved.
static int challengeEntryFrameCountdown=-1;
bool MenuScreen::EnteringChallenge;

// Same original class definition as the existing challenge screen owner.
struct ChallengeInfo
{
    bool isActive;
    int gameIdent,gameMode,ranked,numPlayers,collisionDetection;
    int performanceMatchingLevel,gameBreaker,numLaps;
    unsigned int eventHash;
    int trackDirection;
    char hostName[32],challengeName[32],gameRoomName[128],password[32];
    int privateSession;
    std::uint8_t challengeInvitationState;
};
extern ChallengeInfo* gSelfChallengeInfo;

// Complete distinct native scopes549460 and79F450; original spellings of
// these helpers remain unproved. Their providers are tracked separately.
bool ShowOnlineConnectionError(unsigned int messageHash);
void ResetLobbySubsystems();
void ExitOnlineMode(const char*);
extern "C" {
    int LobbyApiDisconnect(LobbyApiRefT*,int);
    int HLBListAnswerGameInvite(HLBApiRefT*,const char*,int,
        void (*)(HLBApiRefT*,int,int,void*),void*);
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetString(const char*,char*,int,const char*);
}

// Complete native005A4820..005A5012. A consumed keyboard message and the
// explicit package-control/challenge exclusions bypass the derived callback.
#pragma optimize("y", off)
void MenuScreen::BaseNotify(unsigned int message,FEObject* object,
                            unsigned int param1,unsigned int param2)
{
    if (CheckKeyboard(message))
        return;
    switch (message)
    {
    case 0x62799A4C:
    {
        FEPackage* base=cFEng::Get()->FindPackageAtBase();
        FEPackage* control=cFEng::Get()->FindPackageWithControl();
        FEPackage* package=GetPackage();
        if (TheGameFlowManager.IsInFrontend())
        {
            // Native5864B0 evaluates all eight hash calls, even after a match.
            const unsigned int hash=GetPackage()->GetNameHash();
            bool allowed=hash!=FEngHashString("EA_TRAX_JUKEBOX.FNG");
            allowed&=hash!=FEngHashString("MC_MAIN.FNG");
            allowed&=hash!=FEngHashString("FEANYMOVIE.FNG");
            allowed&=hash!=FEngHashString("LS_PSA.FNG");
            allowed&=hash!=FEngHashString("LS_EALOGO.FNG");
            allowed&=hash!=FEngHashString("MW_LS_ATTRACTFMV.FNG");
            allowed&=hash!=FEngHashString("MW_LS_SPLASH.FNG");
            allowed&=hash!=FEngHashString("LOADING.FNG");
            if (allowed && package->IsInputEnabled() && package==control && control==base)
                DialogInterface::ShowTwoButtons(PackageFilename,"",dialog_confirmation,
                    0x70E01038u,0x417B25E4u,0xBE34E004u,0x34DC1BCFu,
                    0x34DC1BCFu,first_dialog_button2,0x075CAC3Bu);
        }
        break;
    }
    case 0x2C0E485A:
        if (TheOnlineManager.IsOnlineRace())
        {
            TheOnlineManager.EndOnlineRace(true);
            new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        }
        break;
    case 0x12B277AA:
        {
            pcRaceResultsBlockState=0;
            pcMainMenuOnlineFlagA=0;
            pcMainMenuOnlineState=0;
        }
        new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        break;
    case 0x971391A2:
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            if (onlineSessionCountdown>0)
            {
                FEngSetScript(PackageFilename,0xB977EEB0u,0x02C856EDu,false);
                FEPrintf(PackageFilename,0xB977EEB0u,"%s %d",
                         GetLocalizedString(0x250D0152u),onlineSessionCountdown);
            }
            else if (onlineSessionCountdown==0)
            {
                onlineSessionCountdown=-1;
                if (GetPackage()->GetNameHash()!=FEHashUpper("GarageMain.fng") &&
                    GetPackage()->GetNameHash()!=FEHashUpper("EA_Trax.fng") &&
                    GetPackage()->GetNameHash()!=FEHashUpper("OL_GameRoom.fng"))
                    cFEng::Get()->QueuePackagePop(1);
            }
            else
                FEngSetScript(PackageFilename,0xB977EEB0u,0x0016A259u,true);
        }
        break;
    case 0x9757A0C0:
        UpdateEAMIcons();
        break;
    case 0x9803F6E2:
        if (!GetPackage()->GetControlMask())
            return;
        break;
    case 0xA94D69F2:
        {
            pcRaceResultsBlockState=0;
            pcMainMenuOnlineFlagA=0;
            pcMainMenuOnlineState=0;
        }
        cFEng::Get()->QueuePackagePop(0);
        cFEng::Get()->PopErrorPackage();
        ExitOnlineMode(PackageFilename);
        break;
    case 0xC98356BA:
        if (challengeEntryFrameCountdown>=0 &&
            GetPackage()==cFEng::Get()->FindPackageAtBase())
        {
            if (challengeEntryFrameCountdown>0)
                --challengeEntryFrameCountdown;
            if (!challengeEntryFrameCountdown)
            {
                challengeEntryFrameCountdown=-1;
                cFEng::Get()->QueueGameMessage(0xE92E4847u,PackageFilename,0xFF);
            }
        }
        if (FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN &&
            NetworkCore::Instance().GetConnectionStatusPC()!=0)
        {
            LobbyApiRefT* ref=LobbyCore::Instance().GetLobbyApiRef();
            if (ref)
                LobbyApiDisconnect(ref,0);
        }
        if (pcRaceResultsBlockFlag==1 && pcRaceResultsBlockState==0)
            ShowOnlineConnectionError(0);
        break;
    case 0xC519BFC0:
        if (!cFEng::Get()->FindPackage("Dialog.fng"))
        {
            const int elapsed=static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-
                static_cast<unsigned int>(MessengerCreationTimer.GetPackedTime()));
            if (static_cast<float>(elapsed)*0.00025f>g_KBDelaySeconds &&
                FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN &&
                bEnableEAMessenger && !cFEng::Get()->FindPackage("Dialog.fng") &&
                !ShowingEAMessenger)
            {
                cFEng::Get()->QueuePackagePush("OL_EAMessenger.fng",0,param1,false);
                ShowingEAMessenger=true;
            }
        }
        break;
    case 0xBE34E004:
        ExitTheGameFlag=1;
        break;
    case 0xCAC20C24:
        ResetLobbySubsystems();
        LobbyLogin::Instance().Finish();
        if (FEDatabase->IsLANMode())
        {
            FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_NETWORK_UNINITIALIZED);
            cFEng::Get()->QueuePackageSwitch("UI_PC_LAN_ServerSelect.fng",0,0,false);
        }
        else
            OnlineLoginScreenManager::Instance()->Start(PackageFilename,"OLEALogin.fng");
        break;
    case 0xF764CBE7:
        challengeEntryFrameCountdown=5;
        break;
    case 0xE92E4847:
    {
        if (GetPackage()->GetNameHash()==FEHashUpper("GarageMain.fng") ||
            GetPackage()->GetNameHash()==FEHashUpper("EA_Trax.fng") ||
            GetPackage()->GetNameHash()==FEHashUpper("OL_EAMessenger.fng"))
            return;
        if (FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN)
        {
            char session[36]={};
            char password[13]={};
            bool found=false;
            bool eligible=gSelfChallengeInfo!=0;
            int gameIdent=0;
            if (gSelfChallengeInfo)
                gameIdent=gSelfChallengeInfo->gameIdent;
            else
            {
                unsigned int i=0;
                if (LobbyChat::Instance().GetNumReceivedInvites()>0)
                    do
                    {
                        Invite* invite=LobbyChat::Instance().GetReceivedInvite(i);
                        if (!invite)
                            break;
                        if (!bStrCmp(invite->player,gBuddySettings.buddyName))
                        {
                            gameIdent=invite->gameIdent;
                            found=true;
                        }
                        ++i;
                    } while (static_cast<int>(i)<LobbyChat::Instance().GetNumReceivedInvites());
            }
            if (!eligible)
                eligible=found;
            if (eligible)
            {
                if (gSelfChallengeInfo)
                {
                    bStrCpy(session,gSelfChallengeInfo->challengeName);
                    bStrCpy(password,gSelfChallengeInfo->password);
                    if (gSelfChallengeInfo->challengeInvitationState==1)
                        HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(),
                            gBuddySettings.buddyName,0,0,0);
                    delete gSelfChallengeInfo;
                    gSelfChallengeInfo=0;
                }
                else
                {
                    Invite* invite=LobbyChat::Instance().GetReceivedInvite(
                        gBuddySettings.buddyName,gameIdent);
                    TagFieldGetString(TagFieldFind(invite->gameSettings,"GAMENAME"),
                                      session,36,"unknown game");
                    TagFieldGetString(TagFieldFind(invite->gameSettings,"PASSWORD"),
                                      password,13,"");
                    LobbyChat::Instance().RespondToInvite(invite->player,invite->gameIdent,
                                                         LobbyChatN::RESPONSE_ACCEPT);
                }
                cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
                bStrCpy(settings->Password,password[0]?password:"");
                bStrCpy(settings->VerifyPassword,password[0]?password:"");
                settings->Passworded=password[0]!=0;
                HandleGameSessionJoinDialog(LobbyGameSessions::Instance().JoinSession(
                    session,password,&MenuScreen::ChallengeAcceptGameCB,this));
            }
            else
                DialogInterface::ShowOneButton(PackageFilename,"",dialog_alert,
                    0x417B2601u,~0u,~0u,GetLocalizedString(0x331F4F58u));
        }
        EnteringChallenge=false;
        break;
    }
    }
    NotificationMessage(message,object,param1,param2);
}
#pragma optimize("", on)
