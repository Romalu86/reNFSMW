#include "../../../Identifiers/MenuFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "../../../Identifiers/Network.hpp"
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

void MenuScreen::UpdateStatusIcons(int iconType, bool on)
{
    unsigned int mask = 1u << iconType;
    int oldState = gEAMIconState;
    if (on) gEAMIconState |= mask;
    else gEAMIconState &= mask ^ FE_EA_MESSENGER_ICON_MASK;
    if (gEAMIconState != oldState) cFEng::Get()->QueueGameMessage(FE_MSG_UPDATE_MESSENGER_ICONS, 0, FE_MSG_ALL_PLAYERS_UINT);
}

void MenuScreen::UpdateEAMIcons()
{
    for (int i = 0; i < 4; ++i)
    {
        switch (i)
        {
        case 0:
            if (gEAMIconState & 1) FEngSetScript(GetPackageName(), FE_KEY_MESSAGE_STATUS_ICON, FE_KEY_ACTIVE, false);
            else FEngSetScript(GetPackageName(), FE_KEY_MESSAGE_STATUS_ICON, FE_KEY_IDLE, true);
            break;
        case 1:
            if (gEAMIconState & 2) FEngSetScript(GetPackageName(), FE_KEY_INVITE_STATUS_ICON, FE_KEY_ACTIVE, false);
            else FEngSetScript(GetPackageName(), FE_KEY_INVITE_STATUS_ICON, FE_KEY_IDLE, true);
            break;
        case 2:
            if (gEAMIconState & 4) FEngSetScript(GetPackageName(), FE_KEY_FRIEND_STATUS_ICON, FE_KEY_ACTIVE, false);
            else FEngSetScript(GetPackageName(), FE_KEY_FRIEND_STATUS_ICON, FE_KEY_IDLE, true);
            break;
        case 3:
            if (gEAMIconState & 8) FEngSetScript(GetPackageName(), FE_KEY_ONLINE_STATUS_ICON, FE_KEY_ACTIVE, false);
            else FEngSetScript(GetPackageName(), FE_KEY_ONLINE_STATUS_ICON, FE_KEY_IDLE, true);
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
void FESoundControl(bool bOn,const char* name);
char* GetLocalizedString(unsigned int string_label);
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
        cFEng::Get()->QueuePackageMessage(FE_KEY_ONLINE_INIT,PackageFilename,0);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_PRIMARY_HELP_BUTTON),FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_SECONDARY_HELP_BUTTON),FE_KEY_RIGHT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_DEFAULT_LOCALIZED_IMAGE),FE_KEY_DEFAULT_LOCALIZED_IMAGE);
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
    if(msg==FE_KEY_INPUT_NOTIFICATION && TextInputObject) {
        if(mStartCapturingFromKeyboard==1) {mStartCapturingFromKeyboard=2;return true;}
        if(mStartCapturingFromKeyboard==2) {mStartCapturingFromKeyboard=3;gKeyboardManager.Enable();}
    }
    if(!TextInputObject) return false;
    if(msg==FE_MSG_CANCEL_KEYBOARD_ENTRY) {
        gKeyboardManager.RevertToOriginalString();gKeyboardManager.EndCapture();
        TextInputObject->Notify(FE_KEY_INPUT_NOTIFICATION);FEngEndTextInput();return false;
    }
    if(gKeyboardManager.IsCapturing()) {
        if(msg==FE_KEY_PAD_BACK) TextInputObject->EscapePressed();
        else if(msg==FE_MSG_PAD_ACCEPT) TextInputObject->ReturnPressed();
        else TextInputObject->Notify(msg);
    }
    return true;
}
#pragma auto_inline(on)

void MenuScreen::HandleGameSessionJoinDialog(int result)
{
    if(result>=0) {
        gAcceptingGameDialogHandle=DialogInterface::ShowMessage(PackageFilename,"animating",dialog_none,FE_TEXT_JOINING_SESSION,gBuddySettings.buddyName);
    } else {
        const char* text=GetLocalizedString(FE_TEXT_MATCH_UNAVAILABLE);
        DialogInterface::ShowOneButton(PackageFilename,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,text);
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
        FEngSetScript(gCallingScreenPackageName,FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_NORMAL,true);
        unsigned int hash;
        switch(static_cast<unsigned int>(message->code)) {
        case NET_TAG_SESSION_GAME_UINT:hash=FE_TEXT_MATCH_UNAVAILABLE;break;
        case NET_TAG_FULL_UINT:hash=FE_TEXT_GAME_SESSION_FULL;break;
        case NET_TAG_PASSWORD_UINT:hash=FE_TEXT_INCORRECT_PASSWORD;break;
        case FE_MSG_MATCH_STARTED_UINT:hash=FE_TEXT_GAME_ALREADY_STARTED;break;
        case FE_MSG_SELECTED_CAR_UNAVAILABLE_UINT:hash=FE_TEXT_SELECTED_CAR_UNAVAILABLE;break;
        default:hash=FE_TEXT_MATCH_EXPIRED;break;
        }
        const char* text=GetLocalizedString(hash);
        DialogInterface::ShowOneButton(package,"",dialog_alert,text_hash_ok,FE_MSG_DISMISS_MATCH_ERROR,FE_MSG_DISMISS_MATCH_ERROR,text);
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
    TextInputObject=::new ("FEngTextInputObject",0) FEngTextInputObject(this,object_hash,edit_mode,initial_string,max_text_length);
    gKeyboardManager.Disable();
    mStartCapturingFromKeyboard=1;
}

void MenuScreen::BaseNotifySound(unsigned int message, FEObject* obj, unsigned int controller_mask, unsigned int pkg_ptr)
{
    eMenuSoundTriggers trigger = static_cast<eMenuSoundTriggers>(-1);
    switch (message)
    {
    case FE_SOUND_DOWN:
    case FE_SOUND_COMMON_DOWN:
    case FE_SOUND_UP:
    case FE_SOUND_COMMON_UP:
        trigger = static_cast<eMenuSoundTriggers>(0); break;
    case FE_SOUND_LEFT:
    case FE_SOUND_COMMON_LEFT:
    case FE_SOUND_RIGHT:
        trigger = static_cast<eMenuSoundTriggers>(2); break;
    case FE_SOUND_COMMON_RIGHT:
        trigger = static_cast<eMenuSoundTriggers>(3); break;
    case FE_SOUND_ACCEPT:
    case FE_SOUND_COMMON_SELECT:
        trigger = static_cast<eMenuSoundTriggers>(4); break;
    case FE_MSG_DISMISS_DIALOG:
    case FE_SOUND_COMMON_BACK:
        trigger = static_cast<eMenuSoundTriggers>(5); break;
    case FE_SOUND_COMMON_START_PAUSE:
        trigger = static_cast<eMenuSoundTriggers>(6); break;
    case FE_SOUND_BUTTON0:
    case FE_SOUND_BUTTON1:
    case FE_SOUND_BUTTON2:
    case FE_SOUND_BUTTON3:
    case FE_SOUND_BUTTON4:
    case FE_SOUND_BUTTON5:
    case FE_SOUND_COMMON_WRONG:
        trigger = static_cast<eMenuSoundTriggers>(7); break;
    case FE_SOUND_OPEN_DIALOG:
    case FE_SOUND_ENTER_DIALOG:
    case FE_SOUND_COMMON_DLGBOX_IN:
        trigger = static_cast<eMenuSoundTriggers>(10); break;
    case FE_SOUND_CLOSE_DIALOG:
    case FE_SOUND_LEAVE_DIALOG:
    case FE_SOUND_COMMON_DLGBOX_OUT:
        trigger = static_cast<eMenuSoundTriggers>(11); break;
    case FE_SOUND_COMMON_SCROLL_START:
    case FE_SOUND_COMMON_COOL_DOWN_FLIP:
        trigger = static_cast<eMenuSoundTriggers>(12); break;
    case FE_KEY_UISNN_HUD_ENGAGE_MAIL_POPUP:
        trigger = static_cast<eMenuSoundTriggers>(13); break;
    case FE_SOUND_HUD_ENGAGE_PHONE:
        trigger = static_cast<eMenuSoundTriggers>(14); break;
    case FE_SOUND_HUD_ENGAGE_DPAD:
        trigger = static_cast<eMenuSoundTriggers>(15); break;
    case FE_SOUND_HUD_ENGAGE_MAIL:
        trigger = static_cast<eMenuSoundTriggers>(16); break;
    case FE_SOUND_MILESTONE_REWARD_SYMBOL_ON:
        trigger = static_cast<eMenuSoundTriggers>(17); break;
    case FE_SOUND_MILESTONE_REWARD_SYMBOL_MOVE:
        trigger = static_cast<eMenuSoundTriggers>(18); break;
    case FE_SOUND_ENTER_TRIGGER:
        trigger = static_cast<eMenuSoundTriggers>(19); break;
    case FE_SOUND_MAP_LOCK_TARGER:
        trigger = static_cast<eMenuSoundTriggers>(20); break;
    case FE_SOUND_MAP_ZOOM_IN:
        trigger = static_cast<eMenuSoundTriggers>(21); break;
    case FE_SOUND_MAP_ZOOM_OUT:
        trigger = static_cast<eMenuSoundTriggers>(22); break;
    case FE_SOUND_CARSEL_BASSLOOP_RESERVED00:
        trigger = static_cast<eMenuSoundTriggers>(24); break;
    case FE_SOUND_CARSEL_BASSLOOP_RESERVED01:
    case FE_SOUND_MENU_SCREEN_CARSEL_BASSLOOP_RESERVED01:
        trigger = static_cast<eMenuSoundTriggers>(25); break;
    case FE_SOUND_CARSEL_CAMROTATE:
    case FE_SOUND_MENU_SCREEN_CARSEL_CAMROTATE:
        trigger = static_cast<eMenuSoundTriggers>(26); break;
    case FE_SOUND_CARSEL_CAMROTATE_RESERVED00:
        trigger = static_cast<eMenuSoundTriggers>(27); break;
    case FE_SOUND_CARSEL_CAMROTATE_RESERVED01:
    case FE_SOUND_MENU_SCREEN_CARSEL_CAMROTATE_RESERVED01:
        trigger = static_cast<eMenuSoundTriggers>(28); break;
    case FE_SOUND_CUST_INST_PAINT:
        trigger = static_cast<eMenuSoundTriggers>(38); break;
    case FE_SOUND_CUST_PAINT_COLOUR_LEFT:
        trigger = static_cast<eMenuSoundTriggers>(39); break;
    case FE_SOUND_CUST_PAINT_COLOUR_RIGHT:
        trigger = static_cast<eMenuSoundTriggers>(40); break;
    case FE_SOUND_CUST_PAINT_TYPE_LEFT:
    case FE_SOUND_MENU_SCREEN_CUST_PAINT_TYPE_LEFT:
        trigger = static_cast<eMenuSoundTriggers>(41); break;
    case FE_SOUND_CUST_PAINT_TYPE_RIGHT:
        trigger = static_cast<eMenuSoundTriggers>(42); break;
    case FE_SOUND_UGNEW_KBTYPE:
        trigger = static_cast<eMenuSoundTriggers>(46); break;
    case FE_SOUND_UGNEW_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(47); break;
    case FE_SOUND_UGNEW_DELETE:
        trigger = static_cast<eMenuSoundTriggers>(48); break;
    case FE_SOUND_CUST_INST_EXHAUST:
        trigger = static_cast<eMenuSoundTriggers>(49); break;
    case FE_SOUND_CUST_INST_GENERIC:
        trigger = static_cast<eMenuSoundTriggers>(50); break;
    case FE_SOUND_CUST_INST_TURBO:
        trigger = static_cast<eMenuSoundTriggers>(51); break;
    case FE_SOUND_CUST_INST_NOS:
        trigger = static_cast<eMenuSoundTriggers>(52); break;
    case FE_SOUND_CUST_INST_TRANSMISSION:
        trigger = static_cast<eMenuSoundTriggers>(53); break;
    case FE_SOUND_CUST_INST_TIRES:
        trigger = static_cast<eMenuSoundTriggers>(54); break;
    case FE_SOUND_EA_MSGR_OPEN:
    case FE_SOUND_MENU_SCREEN_EA_MSGR_OPEN:
    case FE_SOUND_EA_MESSENGER_OPEN_ALTERNATE:
        trigger = static_cast<eMenuSoundTriggers>(74); break;
    case FE_SOUND_EA_MSGR_LOGOFF:
    case FE_SOUND_MENU_SCREEN_EA_MSGR_LOGOFF:
        trigger = static_cast<eMenuSoundTriggers>(75); break;
    case FE_SOUND_EA_MSGR_CHAT_REQ:
        trigger = static_cast<eMenuSoundTriggers>(85); break;
    case FE_SOUND_EA_MSGR_MAIL_RECEIVE:
        trigger = static_cast<eMenuSoundTriggers>(86); break;
    case FE_SOUND_EA_MSGR_CHALLENGE_REQ:
        trigger = static_cast<eMenuSoundTriggers>(87); break;
    case FE_SOUND_MAIN_MENU:
    case FE_SOUND_MENU_SCREEN_MAIN_MENU:
        trigger = static_cast<eMenuSoundTriggers>(88); break;
    case FE_SOUND_BUSTED_SCREEN:
    case FE_SOUND_MAIN_SUB:
    case FE_SOUND_MENU_SCREEN_MAIN_SUB:
        trigger = static_cast<eMenuSoundTriggers>(89); break;
    case FE_SOUND_IMPOUNDED:
        trigger = static_cast<eMenuSoundTriggers>(90); break;
    case FE_SOUND_RAPSHEET_LOGIN:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_LOGIN:
        trigger = static_cast<eMenuSoundTriggers>(103); break;
    case FE_SOUND_RAPSHEET_LOGIN2:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_LOGIN2:
        trigger = static_cast<eMenuSoundTriggers>(104); break;
    case FE_SOUND_RAPSHEET_MAIN:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_MAIN:
        trigger = static_cast<eMenuSoundTriggers>(105); break;
    case FE_SOUND_RAPSHEET_SUMMARY:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_SUMMARY:
        trigger = static_cast<eMenuSoundTriggers>(106); break;
    case FE_SOUND_RAPSHEET_VEHICLE:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_VEHICLE:
        trigger = static_cast<eMenuSoundTriggers>(107); break;
    case FE_SOUND_RAPSHEET_SELECT:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_SELECT:
        trigger = static_cast<eMenuSoundTriggers>(108); break;
    case FE_SOUND_RAPSHEET_BACKUP:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_BACKUP:
        trigger = static_cast<eMenuSoundTriggers>(109); break;
    case FE_SOUND_RAPSHEET_MOVE_BAR_UP:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_MOVE_BAR_UP:
        trigger = static_cast<eMenuSoundTriggers>(110); break;
    case FE_SOUND_RAPSHEET_MOVE_BAR_DOWN:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_MOVE_BAR_DOWN:
        trigger = static_cast<eMenuSoundTriggers>(111); break;
    case FE_SOUND_RAPSHEET_CTS:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_CTS:
        trigger = static_cast<eMenuSoundTriggers>(112); break;
    case FE_SOUND_RAPSHEET_INFRAC:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_INFRAC:
        trigger = static_cast<eMenuSoundTriggers>(113); break;
    case FE_SOUND_RAPSHEET_PD:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_PD:
        trigger = static_cast<eMenuSoundTriggers>(114); break;
    case FE_SOUND_RAPSHEET_RANKINGS:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_RANKINGS:
        trigger = static_cast<eMenuSoundTriggers>(115); break;
    case FE_SOUND_RAPSHEET_RANKING_DETAIL:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_RANKING_DETAIL:
        trigger = static_cast<eMenuSoundTriggers>(116); break;
    case FE_SOUND_RAPSHEET_TEP:
    case FE_SOUND_MENU_SCREEN_RAPSHEET_TEP:
        trigger = static_cast<eMenuSoundTriggers>(117); break;
    case FE_SOUND_RAPSHEET_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(118); break;
    case FE_SOUND_MAIN_MENU_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(123); break;
    case FE_SOUND_MAIN_MENU_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(124); break;
    case FE_SOUND_MAIN_SUB_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(125); break;
    case FE_SOUND_MAIN_SUB_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(126); break;
    case FE_SOUND_MC_MAIN_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(127); break;
    case FE_SOUND_BLACKLIST_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(128); break;
    case FE_SOUND_BLACKLIST_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(129); break;
    case FE_SOUND_BIO_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(130); break;
    case FE_SOUND_BIO_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(131); break;
    case FE_SOUND_BIO_TO_RIVALCAR_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(132); break;
    case FE_SOUND_CUST_MAIN_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(133); break;
    case FE_SOUND_CUST_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(134); break;
    case FE_SOUND_CUST_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(135); break;
    case FE_SOUND_SHOWCASE_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(136); break;
    case FE_SOUND_SHOWCASE_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(137); break;
    case FE_SOUND_QUICKRACE_BRIEF_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(138); break;
    case FE_SOUND_QUICK_GAMBLE_BLIP:
        trigger = static_cast<eMenuSoundTriggers>(139); break;
    case FE_SOUND_RACESHEET_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(140); break;
    case FE_SOUND_RACESHEET_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(141); break;
    case FE_SOUND_TRACK_SELECT_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(142); break;
    case FE_SOUND_QUICK_BRIEF_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(143); break;
    case FE_SOUND_QUICK_RACE_CAR_ON:
        trigger = static_cast<eMenuSoundTriggers>(144); break;
    case FE_SOUND_CAR_SEL_TO_SHOWCASE:
        trigger = static_cast<eMenuSoundTriggers>(145); break;
    case FE_SOUND_CHAL_SER_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(146); break;
    case FE_SOUND_CAR_SELECT_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(147); break;
    case FE_SOUND_SAFEH_MARK_CONGRATS_OFF:
        trigger = static_cast<eMenuSoundTriggers>(148); break;
    case FE_SOUND_RANDOMIZE_BUTTON:
        trigger = static_cast<eMenuSoundTriggers>(149); break;
    case FE_SOUND_SAFEH_MARK_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(150); break;
    case FE_SOUND_SAFEH_MARK_SPIN_COIN:
        trigger = static_cast<eMenuSoundTriggers>(151); break;
    case FE_SOUND_CHAL_SER_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(152); break;
    case FE_SOUND_MAP_REPOSITION:
        trigger = static_cast<eMenuSoundTriggers>(153); break;
    case FE_SOUND_OPTION_MENU_ENTER:
        trigger = static_cast<eMenuSoundTriggers>(154); break;
    case FE_SOUND_OPTION_MENU_EXIT:
        trigger = static_cast<eMenuSoundTriggers>(155); break;
    case FE_SOUND_RIVAL_BIO_OFF:
        trigger = static_cast<eMenuSoundTriggers>(156); break;
    case FE_SOUND_BIO_ENTER2:
        trigger = static_cast<eMenuSoundTriggers>(157); break;
    case FE_SOUND_RIV_BIO_CLOUD_ON:
        trigger = static_cast<eMenuSoundTriggers>(158); break;
    case FE_SOUND_RIV_BIO_LOGO_FLY_IN:
        trigger = static_cast<eMenuSoundTriggers>(159); break;
    }
    trigger = NotifySoundMessage(message, trigger);
    if (trigger != static_cast<eMenuSoundTriggers>(-1)) g_pEAXSound->PlayUISoundFX(trigger);
}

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
extern unsigned int pcOnlineErrorDialogHandle,pcOnlineErrorStringHash;
extern unsigned char pcOnlineErrorPending,pcOnlineErrorPauseRequestSent;
extern int onlineSessionCountdown;

static int challengeEntryFrameCountdown=-1;
bool MenuScreen::EnteringChallenge;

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

bool ShowOnlineConnectionError(unsigned int messageHash);
void ResetLobbySubsystems();
void ExitOnlineMode(const char* currentPackageName);
extern "C" {
    int LobbyApiDisconnect(LobbyApiRefT* lobby,int code);
    int HLBListAnswerGameInvite(HLBApiRefT* api,const char* name,int response,
        void (*callback)(HLBApiRefT*,int,int,void*),void* context);
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
}

#pragma optimize("y", off)
void MenuScreen::BaseNotify(unsigned int message,FEObject* object,
                            unsigned int param1,unsigned int param2)
{
    if (CheckKeyboard(message))
        return;
    switch (message)
    {
    case FE_MSG_END_KEYBOARD_CAPTURE_INT:
    {
        FEPackage* base=cFEng::Get()->FindPackageAtBase();
        FEPackage* fePackage=cFEng::Get()->FindPackageWithControl();
        FEPackage* package=GetPackage();
        if (TheGameFlowManager.IsInFrontend())
        {

            const unsigned int hash=GetPackage()->GetNameHash();
            bool allowed=hash!=FEngHashString("EA_TRAX_JUKEBOX.FNG");
            allowed&=hash!=FEngHashString("MC_MAIN.FNG");
            allowed&=hash!=FEngHashString("FEANYMOVIE.FNG");
            allowed&=hash!=FEngHashString("LS_PSA.FNG");
            allowed&=hash!=FEngHashString("LS_EALOGO.FNG");
            allowed&=hash!=FEngHashString("MW_LS_ATTRACTFMV.FNG");
            allowed&=hash!=FEngHashString("MW_LS_SPLASH.FNG");
            allowed&=hash!=FEngHashString("LOADING.FNG");
            if (allowed && package->IsInputEnabled() && package==fePackage && fePackage==base)
                DialogInterface::ShowTwoButtons(PackageFilename,"",dialog_confirmation,
                    FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_MSG_CONFIRM_QUIT_GAME,dialog_message_no,
                    dialog_message_no,first_dialog_button2,FE_TEXT_CONFIRM_QUIT_UNSAVED);
        }
        break;
    }
    case FE_MSG_FEMSG_DISCONNECT_INT:
        if (TheOnlineManager.IsOnlineRace())
        {
            TheOnlineManager.EndOnlineRace(true);
            new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        }
        break;
    case FE_MSG_RACE_RESULTS_UNBLOCKED_INT:
        {
            pcOnlineErrorDialogHandle=0;
            pcOnlineErrorPauseRequestSent=0;
            pcOnlineErrorStringHash=0;
        }
        new EQuitToFE(GARAGETYPE_MAIN_FE,0);
        break;
    case FE_KEY_UPDATE_COUNTDOWN:
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            if (onlineSessionCountdown>0)
            {
                FEngSetScript(PackageFilename,FE_KEY_RACE_RESULTS_COUNTDOWN,FE_KEY_FLASH,false);
                FEPrintf(PackageFilename,FE_KEY_RACE_RESULTS_COUNTDOWN,"%s %d",
                         GetLocalizedString(FE_TEXT_RACE_BEGINS),onlineSessionCountdown);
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
                FEngSetScript(PackageFilename,FE_KEY_RACE_RESULTS_COUNTDOWN,FE_KEY_HIDE,true);
        }
        break;
    case FE_MSG_UPDATE_MESSENGER_ICONS_NATIVE:
        UpdateEAMIcons();
        break;
    case FE_KEY_UPDATE_MOUSE_SELECTION_NATIVE:
        if (!GetPackage()->GetControlMask())
            return;
        break;
    case FE_MSG_FEMSG_EXIT_ONLINE_MODE_NATIVE:
        {
            pcOnlineErrorDialogHandle=0;
            pcOnlineErrorPauseRequestSent=0;
            pcOnlineErrorStringHash=0;
        }
        cFEng::Get()->QueuePackagePop(0);
        cFEng::Get()->PopErrorPackage();
        ExitOnlineMode(PackageFilename);
        break;
    case FE_KEY_INPUT_NOTIFICATION_NATIVE:
        if (challengeEntryFrameCountdown>=0 &&
            GetPackage()==cFEng::Get()->FindPackageAtBase())
        {
            if (challengeEntryFrameCountdown>0)
                --challengeEntryFrameCountdown;
            if (!challengeEntryFrameCountdown)
            {
                challengeEntryFrameCountdown=-1;
                cFEng::Get()->QueueGameMessage(FE_MSG_RACE_COUNTDOWN_FINISHED,PackageFilename,FE_MSG_ALL_PLAYERS);
            }
        }
        if (FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN &&
            NetworkCore::Instance().GetConnectionStatusPC()!=0)
        {
            LobbyApiRefT* lobbyRef=LobbyCore::Instance().GetLobbyApiRef();
            if (lobbyRef)
                LobbyApiDisconnect(lobbyRef,0);
        }
        if (pcOnlineErrorPending==1 && pcOnlineErrorDialogHandle==0)
            ShowOnlineConnectionError(0);
        break;
    case FE_MSG_PAD_BUTTON1_NATIVE:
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
    case FE_MSG_CONFIRM_QUIT_GAME_NATIVE:
        ExitTheGameFlag=1;
        break;
    case FE_MSG_LOBBY_RESET_NATIVE:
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
    case FE_MSG_CHALLENGE_ENTRY:
        challengeEntryFrameCountdown=5;
        break;
    case FE_MSG_RACE_COUNTDOWN_FINISHED_NATIVE:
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
                    text_hash_ok,~0u,~0u,GetLocalizedString(FE_TEXT_MATCH_UNAVAILABLE));
        }
        EnteringChallenge=false;
        break;
    }
    }
    NotificationMessage(message,object,param1,param2);
}
#pragma optimize("", on)
