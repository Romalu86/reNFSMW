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
// Native complete0x240 config. PC-only float countdown tail has a registered temporary name.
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
// Complete native0x27C screen; PC creation timestamp is a registered Timer field.
class feDialogScreen : public MenuScreen {
public:
    feDialogScreen(ScreenConstructorData*); ~feDialogScreen() ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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


// PC 0059852C | PS2 FormatMessage__FPciPCcT0
static void FormatMessage(char* buffer,int bufsize ,const char* fmt,va_list arglist)
{ bVSPrintf(buffer,fmt,arglist); }

// PC 00598510 | PS2 ShowMessage__15DialogInterfacePCcT112eDialogTitleT1Pc
int DialogInterface::ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.NumButtons=0; config.bIsDismissable=false;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    return ShowDialog(&config);
}

// PC 00598590 | PS2 ShowMessage__15DialogInterfacePCcT112eDialogTitleT1e
int DialogInterface::ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowMessage(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598620 | PS2 ShowOk__15DialogInterfacePCcT112eDialogTitleT1Pc
int DialogInterface::ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.NumButtons=1; config.bIsDismissable=true; config.Button1TextHash=0x417B2601u; config.Button1PressedMessage=0x34DC1BECu; config.DialogCancelledMessage=0xB4EDEB6Du; config.FirstButton=0;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    return ShowDialog(&config);
}

// PC 005986D0 | PS2 ShowOk__15DialogInterfacePCcT112eDialogTitleT1e
int DialogInterface::ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOk(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598760 | PS2 ShowOkCancel__15DialogInterfacePCcT112eDialogTitleT1Pc
int DialogInterface::ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list)
{
    feDialogConfig config; FormatMessage(config.BlurbString,512,fmt,arg_list);
    config.Title=title; config.NumButtons=2; config.Button1TextHash=0x417B2601u; config.Button1PressedMessage=0x34DC1BECu; config.Button2TextHash=0x1A294DADu; config.Button2PressedMessage=0x1FAB5998u; config.DialogCancelledMessage=0xB4EDEB6Du; config.FirstButton=1; config.bIsDismissable=true;
    config.ParentPackage=from_pkg; config.DialogPackage=dlg_pkg;
    return ShowDialog(&config);
}

// PC 00598820 | PS2 ShowOkCancel__15DialogInterfacePCcT112eDialogTitleT1e
int DialogInterface::ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOkCancel(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 005988B0 | PS2 ShowOneButton__15DialogInterfacePCcT112eDialogTitleUiUiUibT1Pc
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

// PC 00598AE0 | PS2 ShowTwoButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUiUib19eDialogFirstButtonsT1Pc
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

// PC 00598E60 | PS2 ShowThreeButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUiUiUiUi19eDialogFirstButtonsT1Pc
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

// PC 00598970 | PS2 ShowOneButton__15DialogInterfacePCcT112eDialogTitleUiUiUiT1e
int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,cancel_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598A30 | PS2 ShowOneButton__15DialogInterfacePCcT112eDialogTitleUiUiT1e
int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,button_pressed_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598BB0 | PS2 ShowTwoButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUiUi19eDialogFirstButtonsT1e
int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,cancel_message,true,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598D90 | PS2 ShowTwoButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUi19eDialogFirstButtonsT1e
int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,0,false,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598F50 | PS2 ShowThreeButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUiUiUiUi19eDialogFirstButtonsT1e
int DialogInterface::ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...)
{
    va_list arg_list; va_start(arg_list,fmt);
    int handle=ShowThreeButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button3_text_hash,button1_pressed_message,button2_pressed_message,button3_pressed_message,cancel_message,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 0056C750 | PS2 SetBlurbIsUTF8__15DialogInterface
void DialogInterface::SetBlurbIsUTF8()
{ SecretDialogInfo.bBlurbIsUTF8=true; }

// PC 0056C760 | PS2 SetDismissedByAnotherDialogMsg__15DialogInterfaceUi
void DialogInterface::SetDismissedByAnotherDialogMsg(unsigned int Msg)
{ SecretDialogInfo.DismissedByOtherDialogMsg=Msg; }

// PC 00598390 | PS2 FindDialogBox__15DialogInterfacei
feDialogScreen* DialogInterface::FindDialogBox(int handle)
{
    if (SecretDialogInfo.DialogHandle!=handle) return 0;
    FEPackageData* data = FEPackageManager::mInstance->FindFEPackageData(SecretDialogInfo.DialogPackage);
    return static_cast<feDialogScreen*>(data ? data->GetScreen() : 0);
}

// PC 0056C6E0 | PS2 DismissDialog__15DialogInterfacei
void DialogInterface::DismissDialog(int handle)
{
    if (SecretDialogInfo.DialogHandle!=handle) return;
    if (cFEng::Get()->IsPackageInControl(SecretDialogInfo.DialogPackage)) {
        if (SecretDialogInfo.Title==static_cast<eDialogTitle>(4)) cFEng::Get()->PopErrorPackage();
        else cFEng::Get()->QueuePackagePop(1);
    }
    SecretDialogInfo.DialogHandle=0;
    cFEng::Get()->QueuePackageMessage(0xD731D75Eu,0,0);
}

// PC 00599050 | PS2 SetButtonText__15DialogInterfaceiPCcb
bool DialogInterface::SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8)
{
    bool success = false;
    if (SecretDialogInfo.DialogHandle)
    {
        FEPackageData* data = FEPackageManager::mInstance->FindFEPackageData(SecretDialogInfo.DialogPackage);
        if (data)
        {
            MenuScreen* screen = data->GetScreen();
            if (screen)
            {
                unsigned int hashes[3]={0xF9363F30u,0xFB8B67D1u,0xFDE09072u};
                FEString* text=FEngFindString(screen->GetPackageName(),hashes[ButtonNum]);
                if (text)
                {
                    if (bTextIsUTF8) text->SetStringFromUTF8(pText);
                    else { text->string=pText; text->Flags|=0x400000u; }
                    success = true;
                }
            }
        }
    }
    return success;
}

// PC 0056C660 | PS2 NotifySoundMessage__14feDialogScreenUi18eMenuSoundTriggers
#pragma optimize("y", off)
eMenuSoundTriggers feDialogScreen::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    if (msg==0x48122792u || msg==0x4AC5E165u) {
        if (FEngGetCurrentButton(GetPackageName()) && FEngGetCurrentButton(GetPackageName())->NameHash!=mLastButtonHash) {
            mLastButtonHash=FEngGetCurrentButton(GetPackageName())->NameHash; return maybe;
        }
        return static_cast<eMenuSoundTriggers>(-1);
    }
    if (msg==0x480C9A58u && !Config.bIsDismissable) return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}
#pragma optimize("", on)

// PC 0057F0D0 | PS2 _$_14feDialogScreen
feDialogScreen::~feDialogScreen()
{
    if (ReturnWithMessage!=0xFFFFFFFFu)
        cFEng::Get()->QueueGameMessage(ReturnWithMessage,Config.ParentPackage,ControllerPort);
}

// PC 0058F720 | PS2 BuildFromConfig__14feDialogScreen
void feDialogScreen::BuildFromConfig()
{
    if (Config.bBlurbIsUTF8)
        FEngFindString(GetPackageName(),0x1E2640FAu)->SetStringFromUTF8(Config.BlurbString);
    else FEPrintf(GetPackageName(),0x1E2640FAu,Config.BlurbString);
    if (Config.NumButtons==3) {
        FEngSetLanguageHash(GetPackageName(),0xF9363F30u,Config.Button1TextHash);
        FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,Config.Button2TextHash);
        FEngSetLanguageHash(GetPackageName(),0xFDE09072u,Config.Button3TextHash);
    } else if (Config.NumButtons==2) {
        FEngSetButtonState(GetPackageName(),0xB8A7C6CEu,false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xB8A7C6CEu));
        FEPrintf(GetPackageName(),0xFDE09072u,"");
        FEngSetLanguageHash(GetPackageName(),0xF9363F30u,Config.Button1TextHash);
        FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,Config.Button2TextHash);
    } else if (Config.NumButtons==1) {
        FEngSetButtonState(GetPackageName(),0xB8A7C6CEu,false);
        FEngSetButtonState(GetPackageName(),0xB8A7C6CDu,false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xB8A7C6CEu));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xB8A7C6CDu));
        FEPrintf(GetPackageName(),0xFDE09072u,""); FEPrintf(GetPackageName(),0xFB8B67D1u,"");
        FEngSetLanguageHash(GetPackageName(),0xF9363F30u,Config.Button1TextHash);
    } else {
        FEngSetButtonState(GetPackageName(),0xB8A7C6CCu,false);
        FEngSetButtonState(GetPackageName(),0xB8A7C6CDu,false);
        FEngSetButtonState(GetPackageName(),0xB8A7C6CEu,false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xB8A7C6CCu));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xB8A7C6CDu));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xB8A7C6CEu));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x07F9DCA9u));
        FEPrintf(GetPackageName(),0xF9363F30u,""); FEPrintf(GetPackageName(),0xFB8B67D1u,"");
        FEPrintf(GetPackageName(),0xFDE09072u,"");
    }
    float fontHeight=FindFont(0x545570C6u)->GetHeight();
    float size=static_cast<float>(bStrLen(Config.BlurbString))*fontHeight;
    if (size<2200.0f) cFEng::Get()->QueuePackageMessage(0x79B0C1C7u,GetPackageName(),0);
    else if (size<4400.0f) cFEng::Get()->QueuePackageMessage(0xA13ADCAFu,GetPackageName(),0);
    else cFEng::Get()->QueuePackageMessage(0x792BC959u,GetPackageName(),0);
    switch (static_cast<int>(Config.Title)) {
    case 1: case 4:
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING ? 0x2BD146D3u : 0x6FD91524u);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0x0D4F4069u),0x6948E2B3u);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0xFAC88427u),0x6948E2B3u);
        break;
    case 0: case 2: case 5:
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0xDBE419D4u);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0x0D4F4069u),0x1A7AFE27u);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0xFAC88427u),0x1A7AFE27u);
        break;
    case 3:
        FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x60249A74u);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0x0D4F4069u),0x39949433u);
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0xFAC88427u),0x39949433u);
        break;
    }
}

#include "../../database/FEDatabase.hpp"
#include <cstring>
#include <cstdint>
static int gDialogHandle=1;
static MenuScreen* DialogCreater(ScreenConstructorData*);
void FEngSetCreateCallback(const char*,MenuScreen* (*)(ScreenConstructorData*));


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
    case 0x35F8620Bu:
        if(Config.NumButtons)
        {
            if(Config.FirstButton==0)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CCu);
            else if(Config.FirstButton==1)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CDu);
            else if(Config.FirstButton==2)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CEu);
            mLastButtonHash=Config.FirstButton;
        }
        break;
    case 0x1B91EBF4u:ControllerPort=param1;break;
    case 0x0C407210u:
        switch(obj->NameHash) {
        case 0xB8A7C6CCu:
            if(Config.NumButtons){ReturnWithMessage=Config.Button1PressedMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
            break;
        case 0xB8A7C6CDu:
            if(Config.NumButtons){ReturnWithMessage=Config.Button2PressedMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
            break;
        case 0xB8A7C6CEu:
            if(Config.NumButtons){ReturnWithMessage=Config.Button3PressedMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
            break;
        }
        break;
    case 0x72619778u:
        if(obj->NameHash==0xB8A7C6CDu && Config.NumButtons==3)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CCu);
        else if(obj->NameHash==0xB8A7C6CEu && Config.NumButtons!=1)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CDu);
        break;
    case 0x911C0A4Bu:
        if(obj->NameHash==0xB8A7C6CCu)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CDu);
        else if(obj->NameHash==0xB8A7C6CDu)FEngSetCurrentButton(GetPackageName(),0xB8A7C6CEu);
        break;
    case 0x911AB364u:
        if(Config.bIsDismissable){ReturnWithMessage=Config.DialogCancelledMessage;DialogInterface::DismissDialog(Config.DialogHandle);}
        break;
    case 0xC98356BAu:
        if(static_cast<int>(Config.Title)==5)
        {
            int elapsed=static_cast<int>(static_cast<std::int64_t>(static_cast<float>(static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-static_cast<unsigned int>(pcCreationTimer.GetPackedTime())))*static_cast<float>(0.00025f)));
            int remaining=static_cast<int>(static_cast<unsigned int>(static_cast<std::int64_t>(Config.pcCountdownSeconds))-static_cast<unsigned int>(elapsed));
            FEPrintf(GetPackageName(),0x1E2640FAu,Config.BlurbString,remaining);
            if(static_cast<float>(elapsed)>=static_cast<float>(Config.pcCountdownSeconds))NotificationMessage(0x911AB364u,0,0,0);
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

// Complete native0x27C construction chain using the original retail allocation.
MenuScreen* DialogCreater(ScreenConstructorData* data)
{ return ::new ("feDialogScreen", 0) feDialogScreen(data); }
