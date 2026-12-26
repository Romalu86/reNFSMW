#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "FEMenuScreen.hpp"
#include "feDialogBox.hpp"
#include "../../FEPackageManager.hpp"
#include "../../FEngFont.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../feng/FEString.h"
#include "../../../misc/GameFlow.hpp"
#include "../../../misc/Timer.hpp"
#include "../../../../bware/inc/bware.hpp"
#include <cstdarg>

struct feDialogConfig {
    char BlurbString[512]; eDialogTitle Title;
    unsigned int Button1TextHash,Button1PressedMessage,Button2TextHash,Button2PressedMessage,
        Button3TextHash,Button3PressedMessage,DialogCancelledMessage,FirstButton;
    const char *ParentPackage,*DialogPackage;
    int NumButtons;
    bool bIsDismissable,bDetectController,bBlurbIsUTF8;
    unsigned int DismissedByOtherDialogMsg;
    int DialogHandle;float pcCountdownSeconds;
    feDialogConfig();
};

class feDialogScreen : public MenuScreen {
public:
    feDialogScreen(ScreenConstructorData* sd); ~feDialogScreen() ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void BuildFromConfig();
    unsigned int ReturnWithMessage,mLastButtonHash;
    feDialogConfig Config;
    unsigned int ControllerPort;Timer pcCreationTimer;
};
static feDialogConfig SecretDialogInfo;
char* GetLocalizedString(unsigned int hash);
void GetLocalizedString(char* destination,unsigned int capacity,unsigned int hash);

int PcShowTimedChoiceDialog(const char* parent,const char* package,
    unsigned int firstText,unsigned int secondText,unsigned int firstMessage,
    unsigned int secondMessage,unsigned int cancelMessage,int firstButton,
    float seconds,unsigned int messageHash)
{
    char text[512];
    bStrNCpy(text,GetLocalizedString(messageHash),512);
    feDialogConfig config;
    bStrNCpy(config.BlurbString,text,512);
    config.Title=static_cast<eDialogTitle>(5);
    config.Button1TextHash=firstText;
    config.Button1PressedMessage=firstMessage;
    config.Button2TextHash=secondText;
    config.Button2PressedMessage=secondMessage;
    config.ParentPackage=parent;
    config.DialogPackage=package;
    config.DialogCancelledMessage=cancelMessage;
    config.FirstButton=firstButton;
    config.NumButtons=2;
    config.bIsDismissable=true;
    config.pcCountdownSeconds=seconds;
    return DialogInterface::ShowDialog(&config);
}

static void FormatMessage(char* buffer,int bufsize ,const char* fmt,va_list arglist)
{ bVSPrintf(buffer,fmt,arglist); }

int DialogInterface::ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.NumButtons=0; config.bIsDismissable=false;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    return ShowDialog(&config);
}

int DialogInterface::ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowMessage(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.NumButtons=1; config.bIsDismissable=true; config.Button1TextHash=text_hash_ok; config.Button1PressedMessage=dialog_message_ok; config.DialogCancelledMessage=dialog_message_cancelled; config.FirstButton=0;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    return ShowDialog(&config);
}

int DialogInterface::ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOk(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.NumButtons=2; config.Button1TextHash=text_hash_ok; config.Button1PressedMessage=dialog_message_ok; config.Button2TextHash=text_hash_cancel; config.Button2PressedMessage=dialog_message_cancel; config.DialogCancelledMessage=dialog_message_cancelled; config.FirstButton=1; config.bIsDismissable=true;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    return ShowDialog(&config);
}

int DialogInterface::ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOkCancel(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.Button1TextHash=button_text_hash;
    config.Button1PressedMessage=button_pressed_message; config.DialogCancelledMessage=cancel_message;
    config.NumButtons=1; config.FirstButton=0;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    config.bIsDismissable=dismissable;
    return ShowDialog(&config);
}

int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title;
    config.Button1TextHash=button1_text_hash; config.Button1PressedMessage=button1_pressed_message;
    config.Button2TextHash=button2_text_hash; config.Button2PressedMessage=button2_pressed_message;
    config.DialogCancelledMessage=cancel_message; config.FirstButton=first_button;
    config.NumButtons=2; config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    config.bIsDismissable=dismissable;
    return ShowDialog(&config);
}

int DialogInterface::ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title;
    config.Button1TextHash=button1_text_hash; config.Button1PressedMessage=button1_pressed_message;
    config.Button2TextHash=button2_text_hash; config.Button2PressedMessage=button2_pressed_message;
    config.Button3TextHash=button3_text_hash; config.Button3PressedMessage=button3_pressed_message;
    config.DialogCancelledMessage=cancel_message; config.FirstButton=first_button;
    config.NumButtons=3; config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    config.bIsDismissable=true;
    return ShowDialog(&config);
}

int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,cancel_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,button_pressed_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,cancel_message,true,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,0,false,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowThreeButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button3_text_hash,button1_pressed_message,button2_pressed_message,button3_pressed_message,cancel_message,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

void DialogInterface::SetBlurbIsUTF8()
{ SecretDialogInfo.bBlurbIsUTF8=true; }

void DialogInterface::SetDismissedByAnotherDialogMsg(unsigned int Msg)
{ SecretDialogInfo.DismissedByOtherDialogMsg=Msg; }

feDialogScreen* DialogInterface::FindDialogBox(int handle)
{
    if (SecretDialogInfo.DialogHandle!=handle) return 0;
    FEPackageData* packageData = FEPackageManager::mInstance->FindFEPackageData(SecretDialogInfo.DialogPackage);
    return static_cast<feDialogScreen*>(packageData ? packageData->GetScreen() : 0);
}

void DialogInterface::DismissDialog(int handle)
{
    if (SecretDialogInfo.DialogHandle!=handle) return;
    if (cFEng::Get()->IsPackageInControl(SecretDialogInfo.DialogPackage)) {
        if (SecretDialogInfo.Title==static_cast<eDialogTitle>(4)) cFEng::Get()->PopErrorPackage();
        else cFEng::Get()->QueuePackagePop(1);
    }
    SecretDialogInfo.DialogHandle=0;
    cFEng::Get()->QueuePackageMessage(FE_KEY_DIALOG_CLEARED,0,0);
}

bool DialogInterface::SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8)
{
    bool success = false;
    if (SecretDialogInfo.DialogHandle)
    {
        FEPackageData* packageData = FEPackageManager::mInstance->FindFEPackageData(SecretDialogInfo.DialogPackage);
        if (packageData)
        {
            MenuScreen* screen = packageData->GetScreen();
            if (screen)
            {
                unsigned int hashes[3]={FE_KEY_PRIMARY_BUTTON_LABEL,FE_KEY_SECONDARY_BUTTON_LABEL,FE_KEY_THIRD_BUTTON_LABEL};
                FEString* text=FEngFindString(screen->GetPackageName(),hashes[ButtonNum]);
                if (text)
                {
                    if (bTextIsUTF8) text->SetStringFromUTF8(pText);
                    else { text->string=pText; text->Flags|=FF_DIRTY_CODE; }
                    success = true;
                }
            }
        }
    }
    return success;
}

#pragma optimize("y", off)
eMenuSoundTriggers feDialogScreen::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    if (msg==FE_SOUND_LEFT || msg==FE_SOUND_RIGHT) {
        if (FEngGetCurrentButton(GetPackageName()) && FEngGetCurrentButton(GetPackageName())->NameHash!=mLastButtonHash) {
            mLastButtonHash=FEngGetCurrentButton(GetPackageName())->NameHash; return maybe;
        }
        return static_cast<eMenuSoundTriggers>(-1);
    }
    if (msg==FE_MSG_DISMISS_DIALOG && !Config.bIsDismissable) return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}
#pragma optimize("", on)

feDialogScreen::~feDialogScreen()
{
    if (ReturnWithMessage!=DIALOG_MESSAGE_NOTHING)
        cFEng::Get()->QueueGameMessage(ReturnWithMessage,Config.ParentPackage,ControllerPort);
}

void feDialogScreen::BuildFromConfig()
{
    if (Config.bBlurbIsUTF8)
        FEngFindString(GetPackageName(),FE_KEY_MESSAGE_BLURB)->SetStringFromUTF8(Config.BlurbString);
    else FEPrintf(GetPackageName(),FE_KEY_MESSAGE_BLURB,Config.BlurbString);
    if (Config.NumButtons==3) {
        FEngSetLanguageHash(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,Config.Button1TextHash);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,Config.Button2TextHash);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_THIRD_BUTTON_LABEL,Config.Button3TextHash);
    } else if (Config.NumButtons==2) {
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON3,false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_BUTTON3));
        FEPrintf(GetPackageName(),FE_KEY_THIRD_BUTTON_LABEL,"");
        FEngSetLanguageHash(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,Config.Button1TextHash);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,Config.Button2TextHash);
    } else if (Config.NumButtons==1) {
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON3,false);
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON2,false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_BUTTON3));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_BUTTON2));
        FEPrintf(GetPackageName(),FE_KEY_THIRD_BUTTON_LABEL,""); FEPrintf(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,"");
        FEngSetLanguageHash(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,Config.Button1TextHash);
    } else {
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON1,false);
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON2,false);
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON3,false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_BUTTON1));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_BUTTON2));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_BUTTON3));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_DIALOG_DECORATION));
        FEPrintf(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,""); FEPrintf(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,"");
        FEPrintf(GetPackageName(),FE_KEY_THIRD_BUTTON_LABEL,"");
    }
    float fontHeight=FindFont(FE_KEY_EUROPEAN_BODY_FONT)->GetHeight();
    float size=static_cast<float>(bStrLen(Config.BlurbString))*fontHeight;
    if (size<2200.0f) cFEng::Get()->QueuePackageMessage(FE_KEY_DIALOG_SMALL,GetPackageName(),0);
    else if (size<4400.0f) cFEng::Get()->QueuePackageMessage(FE_KEY_DIALOG_MEDIUM,GetPackageName(),0);
    else cFEng::Get()->QueuePackageMessage(FE_KEY_DIALOG_LARGE,GetPackageName(),0);
    switch (static_cast<int>(Config.Title)) {
    case 1: case 4:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING ? FE_TEXT_ATTENTION : FE_KEY_DIALOG_ATTENTION);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_TITLE_ICON),FE_KEY_DIALOG_ATTENTION_TEXTURE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_TITLE_ICON_SHADOW),FE_KEY_DIALOG_ATTENTION_TEXTURE);
        break;
    case 0: case 2: case 5:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_KEY_DIALOG_INFORMATION);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_TITLE_ICON),FE_KEY_DIALOG_INFORMATION_TEXTURE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_TITLE_ICON_SHADOW),FE_KEY_DIALOG_INFORMATION_TEXTURE);
        break;
    case 3:
        FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_KEY_DIALOG_SELECTION);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_TITLE_ICON),FE_KEY_DIALOG_SPECIAL_TEXTURE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_TITLE_ICON_SHADOW),FE_KEY_DIALOG_SPECIAL_TEXTURE);
        break;
    }
}

#include "../../database/FEDatabase.hpp"
#include <cstring>
#include <cstdint>
static int gDialogHandle=1;
static MenuScreen* DialogCreater(ScreenConstructorData* sd);
void FEngSetCreateCallback(const char* abstract_pkg_name,MenuScreen* (*function)(ScreenConstructorData*));

feDialogConfig::feDialogConfig()
{
    std::memset(BlurbString,0,sizeof(BlurbString));Title=dialog_info;
    Button1TextHash=0;Button1PressedMessage=0;Button2TextHash=0;Button2PressedMessage=0;
    Button3TextHash=0;Button3PressedMessage=0;DialogCancelledMessage=0;FirstButton=0;
    ParentPackage=0;DialogPackage=0;NumButtons=0;
    bIsDismissable=false;bDetectController=false;bBlurbIsUTF8=false;
    DialogHandle=0;pcCountdownSeconds=0.0f;
}

feDialogScreen::feDialogScreen(ScreenConstructorData* sd):MenuScreen(sd),Config(),ControllerPort(255),pcCreationTimer()
{
    ReturnWithMessage=0;Config=*reinterpret_cast<feDialogConfig*>(sd->Arg);
    BuildFromConfig();pcCreationTimer=RealTimer;
}

void feDialogScreen::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2 )
{
    switch(msg)
    {
    case FE_KEY_INIT_COMPLETE:
        if(Config.NumButtons)
        {
            if(Config.FirstButton==0)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON1);
            else if(Config.FirstButton==1)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON2);
            else if(Config.FirstButton==2)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON3);
            mLastButtonHash=Config.FirstButton;
        }
        break;
    case FE_KEY_SETCONTROLLERPORT:ControllerPort=param1;break;
    case FE_KEY_BUTTON_PRESSED:
        switch(obj->NameHash) {
        case FE_KEY_BUTTON1:
            if(Config.NumButtons){ReturnWithMessage=Config.Button1PressedMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
            break;
        case FE_KEY_BUTTON2:
            if(Config.NumButtons){ReturnWithMessage=Config.Button2PressedMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
            break;
        case FE_KEY_BUTTON3:
            if(Config.NumButtons){ReturnWithMessage=Config.Button3PressedMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
            break;
        }
        break;
    case FE_KEY_PAD_UP:
        if(obj->NameHash==FE_KEY_BUTTON2 && Config.NumButtons==3)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON1);
        else if(obj->NameHash==FE_KEY_BUTTON3 && Config.NumButtons!=1)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON2);
        break;
    case FE_KEY_PAD_DOWN:
        if(obj->NameHash==FE_KEY_BUTTON1)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON2);
        else if(obj->NameHash==FE_KEY_BUTTON2)FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON3);
        break;
    case FE_KEY_PAD_BACK:
        if(Config.bIsDismissable){ReturnWithMessage=Config.DialogCancelledMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if(static_cast<int>(Config.Title)==5)
        {
            int elapsed=static_cast<int>(static_cast<std::int64_t>(static_cast<float>(static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-static_cast<unsigned int>(pcCreationTimer.GetPackedTime())))*static_cast<float>(0.00025f)));
            int remaining=static_cast<int>(static_cast<unsigned int>(static_cast<std::int64_t>(Config.pcCountdownSeconds))-static_cast<unsigned int>(elapsed));
            FEPrintf(GetPackageName(),FE_KEY_MESSAGE_BLURB,Config.BlurbString,remaining);
            if(static_cast<float>(elapsed)>=static_cast<float>(Config.pcCountdownSeconds))NotificationMessage(FE_KEY_PAD_BACK,0,0,0);
        }
        break;
    }
}

#pragma optimize("s", on)
int DialogInterface::ShowDialog(feDialogConfig* conf)
{
    const char* package=conf->DialogPackage;
    if(package && *package)
    {
        if(bStrCmp(package,"animating")==0)conf->DialogPackage="OL_Dialog.fng";
        else if(bStrCmp(package,"3button")==0)conf->DialogPackage="Dialog.fng";
        else if(bStrCmp(package,"3buttons_stacked")==0)conf->DialogPackage="OL_Dialog_Stacked_Buttons.fng";
        else conf->DialogPackage=package;
    }
    else conf->DialogPackage=TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING?"InGameDialog.fng":"Dialog.fng";
    if(SecretDialogInfo.DialogHandle)DismissDialog(SecretDialogInfo.DialogHandle);
    SecretDialogInfo=*conf;SecretDialogInfo.DialogHandle=gDialogHandle++;
    FEngSetCreateCallback(SecretDialogInfo.DialogPackage,DialogCreater);
    if(static_cast<int>(SecretDialogInfo.Title)==4)
    {
        int port=static_cast<signed char>(FEDatabase->PlayerJoyports[0]);unsigned int mask=0;
        switch(port){case 0:mask=1;break;case 1:mask=2;break;case 2:mask=4;break;case 3:mask=8;break;}
        cFEng::Get()->PushErrorPackage(SecretDialogInfo.DialogPackage,static_cast<int>(reinterpret_cast<std::uintptr_t>(&SecretDialogInfo)),mask);
    }
    else cFEng::Get()->QueuePackagePush(SecretDialogInfo.DialogPackage,static_cast<int>(reinterpret_cast<std::uintptr_t>(&SecretDialogInfo)),0,false);
    return SecretDialogInfo.DialogHandle;
}
#pragma optimize("", on)

MenuScreen* DialogCreater(ScreenConstructorData* data)
{ return ::new ("feDialogScreen", 0) feDialogScreen(data); }
