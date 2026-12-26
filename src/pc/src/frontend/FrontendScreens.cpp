#include "../../../indep/src/Identifiers/FrontEndFlags.hpp"
#include "../../../indep/src/Identifiers/Menus.hpp"
#include "../../../indep/src/Identifiers/Network.hpp"
#include "../../../indep/src/frontend/MenuScreens/Common/FEMenuScreen.hpp"
#include "../../../indep/src/frontend/Database/FEDatabase.hpp"
#include "../../../indep/src/frontend/fenginterfaces/FEngInterface.hpp"
#include "../../../indep/src/frontend/fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../indep/src/frontend/FEPackageManager.hpp"
#include "../../../indep/src/frontend/MenuScreens/loading/FEBootFlowManager.hpp"
#include "../../../indep/src/frontend/MenuScreens/Common/feDialogBox.hpp"
#include "../../../indep/src/frontend/MenuScreens/Common/feUIWidgetMenu.hpp"
#include "../../../indep/src/frontend/MenuScreens/safehouse/Online/uiOnlineLogin.hpp"
#include "../../../indep/src/frontend/fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../indep/src/online/LobbyRuntime.hpp"
#include "../../../indep/src/Misc/Timer.hpp"
#include "../../../indep/src/Misc/BuildRegion.hpp"
#include "../../../indep/src/online/NetworkCore.hpp"
#include "../../../indep/src/frontend/MenuScreens/Common/feScrollerina.hpp"
#include "../Network/NetworkRuntime.hpp"
#include "../../../indep/src/feng/FEPackage.h"
#include "../../../indep/src/feng/FEScript.h"
#include "../../../indep/src/feng/FEString.h"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include <new>
#include <utility>
#include "../../../indep/src/frontend/MenuScreens/Common/feArrayScrollerMenu.hpp"
#include "../../../indep/src/Input/IOModule.h"
#include "../../../indep/src/Main/Event.h"
#include "../Input/PcCombinedInputDevice.hpp"
#include <cstring>

char* GetLocalizedString(unsigned int string_label);
char* GetTranslatedString(int label_hash);
extern unsigned int pcEndGameScreenIndex;
void PcAdvanceEndGameScreens();
bool PcCheckBootDisc();
extern int ExitTheGameFlag;

class GameCompletionScreen : public MenuScreen
{
public:
    explicit GameCompletionScreen(ScreenConstructorData* screenData);

    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};

GameCompletionScreen::GameCompletionScreen(ScreenConstructorData* screenData)
    : MenuScreen(screenData)
{
    const unsigned int page=pcEndGameScreenIndex;
    if(page==4)
    {
        UserProfile* profile=FEDatabase->GetUserProfile(0);
        FEPlayerCarDB* cars=&profile->PlayersCarStable;
        {
            const char* package=GetPackageName();
            const char* caseFileName=profile->GetCareer()->GetCaseFileName();
            const char* format=GetLocalizedString(FE_TEXT_CASE_FILE);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_CASE_FILE),format,caseFileName);
        }
        {
            const char* package=GetPackageName();
            const char* profileName=profile->GetProfileName();
            const char* format=GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_NAME),format,profileName);
        }
        {
            const char* package=GetPackageName();
            const char* profileName=profile->GetProfileName();
            const char* format=GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME);
            FEPrintf(package,static_cast<int>(FE_KEY_SCREEN_VALUE),format,profileName);
        }
        {
            const char* package=GetPackageName();
            const unsigned int totalBounty=cars->GetTotalBounty();
            const char* format=GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_BOUNTY),format,totalBounty);
        }
        {
            const char* package=GetPackageName();
            const int costToState=profile->HighScores.CareerPursuitDetails.GetValue(PD_COST_TO_STATE);
            const char* format=GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_COST_TO_STATE);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_COST_SUMMARY),format,costToState);
        }
        {
            const char* package=GetPackageName();
            const unsigned int impoundedCars=cars->GetNumImpoundedCars();
            const char* format=GetLocalizedString(FE_TEXT_CARS_IMPOUNDED);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_IMPOUNDED_CARS),format,impoundedCars);
        }
        {
            const char* package=GetPackageName();
            const unsigned int finesDue=cars->GetTotalFines(true);
            const char* format=GetLocalizedString(FE_TEXT_FINES_DUE);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_FINES_DUE),format,finesDue);
        }
        {
            const char* package=GetPackageName();
            const unsigned int pursuitsEvaded=cars->GetTotalEvadedPursuits();
            const char* format=GetLocalizedString(FE_TEXT_PURSUITS_EVADED);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_PURSUITS_EVADED),format,pursuitsEvaded);
        }
        {
            const char* package=GetPackageName();
            const unsigned int pursuitsBusted=cars->GetTotalBustedPursuits();
            const char* format=GetLocalizedString(FE_TEXT_BUSTED);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_BUSTED),format,pursuitsBusted);
        }
        {
            const char* package=GetPackageName();
            const unsigned int monitoredCars=cars->GetNumCareerCarsWithARecord();
            const char* format=GetLocalizedString(FE_TEXT_CARS_MONITORED);
            FEPrintf(package,static_cast<int>(FE_RAP_SHEET_CARS_MONITORED),format,monitoredCars);
        }
    }
    else if(page==3)
    {
        UserProfile* profile=FEDatabase->GetUserProfile(0);
        const char* package=GetPackageName();
        const char* name=profile->GetProfileName();
        FEPrintf(package,static_cast<int>(FE_RAP_SHEET_LOGIN_NAME),"> %s",name);
    }
}

void GameCompletionScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_EXIT_COMPLETE) PcAdvanceEndGameScreens();
}

MenuScreen* CreateGameCompletionScreen(ScreenConstructorData* screenData)
{

    void* memory=::operator new[](sizeof(GameCompletionScreen));
    if(!memory) return 0;
    try { return ::new(memory) GameCompletionScreen(screenData); }
    catch(...) { ::operator delete[](memory);throw; }
}

class PcDiscErrorScreen : public MenuScreen
{
    unsigned int initialState_;
    static void TextureLoaded(unsigned int textureHash);
public:
    explicit PcDiscErrorScreen(ScreenConstructorData* screenData);

    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};

PcDiscErrorScreen::PcDiscErrorScreen(ScreenConstructorData* screenData)
    : MenuScreen(screenData),initialState_(0)
{
    unsigned int texture=bStringHash("DEMO_DISC_MARKETING_BLURB");
    eLoadStreamingTexture(&texture,1,TextureLoaded,0,0);
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_LAN_SCREEN_GROUP));
}

void PcDiscErrorScreen::TextureLoaded(unsigned int textureHash)
{
    MenuScreen* screen=FEPackageManager::Get()->FindScreen("LS_Demo_Marketing.fng");
    if(screen) FEngSetVisible(FEngFindObject(screen->GetPackageName(),FE_KEY_LAN_SCREEN_GROUP));
}

void PcDiscErrorScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(message!=FE_KEY_BUTTON_PRESSED || !object) return;
    if(object->NameHash==FE_KEY_ACCEPT)
    {
        if(PcCheckBootDisc()) BootFlowManager::Get()->ChangeToNextBootFlowScreen(255);
    }
    else ExitTheGameFlag=1;
}

MenuScreen* CreatePcDiscErrorScreen(ScreenConstructorData* screenData)
{

    void* memory=::operator new[](sizeof(PcDiscErrorScreen));
    if(!memory) return 0;
    try { return ::new(memory) PcDiscErrorScreen(screenData); }
    catch(...) { ::operator delete[](memory);throw; }
}

char PCSearchName[16];

class OnlineSearchScreen : public MenuScreen
{
    unsigned int initialState_;
    bool inputComplete_;
    void Setup();
public:
    explicit OnlineSearchScreen(ScreenConstructorData* screenData);
    ~OnlineSearchScreen() ;
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};

OnlineSearchScreen::OnlineSearchScreen(ScreenConstructorData* screenData)
    : MenuScreen(screenData),initialState_(0),inputComplete_(false)
{
    for(unsigned int i=0;i<sizeof(PCSearchName);++i) PCSearchName[i]=0;
    Setup();
}

OnlineSearchScreen::~OnlineSearchScreen()
{
    FEngAbortTextInput();
}

void OnlineSearchScreen::Setup()
{
    const char* packageName=GetPackageName();
    if(packageName)
    {
        FEPackage* package=cFEng::Get()->FindPackage(packageName);
        if(package)
        {
            FEObject* feObject=package->FindObjectByHash(FE_KEY_PC_NAME_ENTRY_UINT);
            if(feObject)
            {
                FEScript* script=feObject->FindScript(FE_KEY_SHOW);
                if(script)
                {
                    feObject->SetScript(script,false);
                    script->CurTime=0;
                }
            }
        }
    }
    FEngFindString(GetPackageName(),static_cast<int>(FE_KEY_ALTERNATE_REPLACEMENT_FONT))->SetString("");
}

void OnlineSearchScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    switch(message)
    {
    case FE_KEY_INIT_COMPLETE:
        FEngBeginTextInput(FE_KEY_ALTERNATE_REPLACEMENT_FONT,6,"",GetLocalizedString(FE_KEY_LAN_ENTER_NAME),12);
        break;
    case FE_KEY_CANCEL_TEXT_ENTRY:
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueueGameMessage(FE_KEY_CANCEL_TEXT_ENTRY,"OL_EAMessenger.fng",255);
        break;
    case FE_KEY_EXIT_COMPLETE:
        cFEng::Get()->QueuePackagePop(1);
        break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
        bStrCpy(PCSearchName,FEngGetEditedString());
        inputComplete_=true;
        cFEng::Get()->QueuePackagePop(1);
        cFEng::Get()->QueueGameMessage(FE_MESSENGER_START_USER_SEARCH,"OL_EAMessenger.fng",255);
        break;
    }
}

MenuScreen* CreateOnlineSearchScreen(ScreenConstructorData* screenData)
{

    void* memory=::operator new[](56);
    if(!memory) return 0;
    try { return ::new(memory) OnlineSearchScreen(screenData); }
    catch(...) { ::operator delete[](memory);throw; }
}

class LanMenuScreen : public MenuScreen
{
    int dialogHandle_;
    Timer connectAt_;
    bool hasConnected_;
    void Setup();
public:
    explicit LanMenuScreen(ScreenConstructorData* screenData);

    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};

LanMenuScreen::LanMenuScreen(ScreenConstructorData* screenData)
    : MenuScreen(screenData),dialogHandle_(0),connectAt_(0),hasConnected_(false)
{
    Setup();
}

void LanMenuScreen::Setup()
{
    const char* packageName=GetPackageName();
    if(packageName)
    {
        FEPackage* package=cFEng::Get()->FindPackage(packageName);
        if(package)
        {
            FEObject* feObject=package->FindObjectByHash(FE_KEY_PC_NAME_ENTRY_UINT);
            if(feObject)
            {
                FEScript* script=feObject->FindScript(FE_KEY_SHOW);
                if(script)
                {
                    feObject->SetScript(script,false);
                    script->CurTime=0;
                }
            }
        }
    }
    const char* title=GetLocalizedString(FE_KEY_LAN_ENTER_NAME);
    const char* initial=GetLocalizedString(FE_TEXT_FRONTEND_SCREENS_NAME_UPPER);
    FEngBeginTextInput(FE_KEY_ALTERNATE_REPLACEMENT_FONT,6,initial,title,12);
    packageName=GetPackageName();
    FEPrintf(packageName,static_cast<int>(FE_KEY_HEADER_TEXT),GetTranslatedString(FE_KEY_LAN_ENTER_NAME_INT));
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    online->SetLobbyAccountName(GetTranslatedString(static_cast<int>(FE_TEXT_PLAYER_UPPER)));
    online=FEDatabase->GetOnlineSettings();
    online->SetLobbyPersona(GetTranslatedString(static_cast<int>(FE_TEXT_PLAYER_UPPER)));
    online=FEDatabase->GetOnlineSettings();
    online->SetLobbyPassword(GetTranslatedString(static_cast<int>(FE_TEXT_PLAYER_UPPER)));
}

void LanMenuScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    switch(message)
    {
    case FE_KEY_INPUT_NOTIFICATION:
        if(!hasConnected_ && connectAt_.IsSet() && RealTimer>connectAt_)
        {
            hasConnected_=true;
            DialogInterface::DismissDialog(dialogHandle_);
            dialogHandle_=0;
            cOnlineSettings* online=FEDatabase->GetOnlineSettings();
            online->SetLANServerAddressPC(SocketInAddrGetText(NetConnStatus(NET_TAG_ADDRESS,0,0)));
            connectAt_.UnSet();
            cFEng::Get()->QueuePackagePop(1);
            OnlineLoginScreenManager::EnterFront(GetPackageName());
        }
        break;
    case FE_KEY_CANCEL_TEXT_ENTRY:
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackagePop(1);
        break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
        {
            cOnlineSettings* online=FEDatabase->GetOnlineSettings();
            online->SetLobbyAccountName(FEngGetEditedString());
            online=FEDatabase->GetOnlineSettings();
            online->SetLobbyPersona(FEngGetEditedString());
            online=FEDatabase->GetOnlineSettings();
            online->SetLobbyPassword(FEngGetEditedString());
            if(FEDatabase->GetOnlineSettings()->IsUserHostingLANServer)
            {
                const char* name=FEDatabase->GetOnlineSettings()->GetLobbyAccountName();
                if(!StartLocalLobbyServer(name))
                {
                    DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
                        text_hash_ok,FE_KEY_PAD_BACK,FE_TEXT_LAN_SERVER_STARTUP_FAILED);
                    return;
                }
                const double when=(static_cast<double>(RealTimer.GetPackedTime())*
                    static_cast<double>(0.00025f)+2.0)*4000.0+0.5;
                connectAt_.SetPackedTime(static_cast<int>(static_cast<long long>(when)));
                dialogHandle_=DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,FE_TEXT_STARTING_LAN_SERVER);
            }
            else
            {
                cFEng::Get()->QueuePackagePop(1);
                OnlineLoginScreenManager::EnterFront(GetPackageName());
            }
        }
        break;
    }
}

MenuScreen* CreateLanMenuScreen(ScreenConstructorData* screenData)
{

    void* memory=::operator new[](60);
    if(!memory) return 0;
    try { return ::new(memory) LanMenuScreen(screenData); }
    catch(...) { ::operator delete[](memory);throw; }
}

template<class T>
static T* CreateFrontendComponent()
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new(memory) T(); }
    catch(...) { ::operator delete[](memory);throw; }
}

template<class T,class A0>
static T* CreateFrontendComponent(A0 a0)
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new(memory) T(a0); }
    catch(...) { ::operator delete[](memory);throw; }
}

template<class T,class A0,class A1,class A2>
static T* CreateFrontendComponent(A0 a0,A1 a1,A2 a2)
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new(memory) T(a0,a1,a2); }
    catch(...) { ::operator delete[](memory);throw; }
}

class RegistrationKeyWidget : public FEInputWidget
{
    char registrationKey_[21];
public:
    explicit RegistrationKeyWidget(const char* initial)
        : FEInputWidget(20,initial,1,true)
    { bStrNCpy(registrationKey_,initial,21); }
    void Act(const char* package,unsigned int message)
    {
        FEInputWidget::Act(package,message);
        if(message==FE_KEY_CONFIRM_TEXT_ENTRY)
        {
            bStrNCpy(registrationKey_,GetInputText(),21);
            bToUpper(registrationKey_);
        }
    }
    void Draw()
    {
        FEPrintf(GetTitleObject(),"");
        if(registrationKey_[0]) FEPrintf(GetDataObject(),registrationKey_);
        else
        {
            FEString* string=GetDataObject();
            if(string)
            {
                string->SetLabelHash(FE_KEY_REQUIRED);
                string->Flags=(string->Flags&~2u)|FF_DIRTY_CODE;
            }
        }
    }
    const char* GetRegistrationKey() const { return registrationKey_; }
};

class OnlineRegistrationScreen : public UIWidgetMenu
{
    __declspec(align(4)) bool accepted_;
    RegistrationKeyWidget* keyWidget_;
    void Setup() ;
public:
    explicit OnlineRegistrationScreen(ScreenConstructorData* screenData)
        : UIWidgetMenu(screenData),accepted_(false)
    { Setup(); }

    void NotificationMessage(unsigned int message,FEObject* object,unsigned int first,unsigned int second) ;
};

void OnlineRegistrationScreen::Setup()
{

    void* memory=::operator new[](sizeof(RegistrationKeyWidget));
    if(memory)
    {
        try
        {
            const char* text=FEDatabase->GetOnlineSettings()->GetUppercaseTextPC();
            keyWidget_=::new(memory) RegistrationKeyWidget(text);
        }
        catch(...) { ::operator delete[](memory);throw; }
    }
    else keyWidget_=0;
    AddInputOption(keyWidget_);
    SetInitialOption(1);
}

void OnlineRegistrationScreen::NotificationMessage(unsigned int message,FEObject* object,
    unsigned int first,unsigned int second)
{
    UIWidgetMenu::NotificationMessage(message,object,first,second);
    switch(message)
    {
    case FE_KEY_PAD_BACK:
        accepted_=false;
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,0,0);
        break;
    case FE_MSG_WIDGET_UPDATE:
        bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,keyWidget_->GetRegistrationKey());
        break;
    case FE_KEY_BUTTON_PRESSED:
        if(object->NameHash==FE_KEY_DONE_BUTTON)
        {
            const char* package=GetPackageName();
            const char* text=GetLocalizedString(FE_TEXT_CONFIRM_BIND_CD_KEY);
            DialogInterface::ShowTwoButtons(package,"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                FE_KEY_CONFIRM_LAN_SELECTION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,text);
        }
        break;
    case FE_KEY_CONFIRM_LAN_SELECTION:
        accepted_=true;
        FEDatabase->GetOnlineSettings()->SetUppercaseTextPC(keyWidget_->GetRegistrationKey());
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,0,0);
        break;
    case FE_KEY_EXIT_COMPLETE:
        if(accepted_) OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        else OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        break;
    case FE_KEY_CANCEL_TEXT_ENTRY:
    case FE_KEY_CONFIRM_TEXT_ENTRY:
        {
            RefreshWidgets();
            float mouseX,mouseY;
            FEngGetMousePositionPC(mouseX,mouseY);
            FEObject* anchor=FEngFindObject(GetPackageName(),FE_KEY_WIDGET_CENTER);
            float left,top;
            FEngGetTopLeft(anchor,left,top);
            if(FEngTestForIntersection(mouseX-left,mouseY-top,pDone) && bAllowScroll)
            {
                if(pCurrentOption)
                {
                    pCurrentOption->UnsetFocus();
                    pCurrentOption=0;
                }
                FEngSetCurrentButton(GetPackageName(),pDone->NameHash);
            }
        }
        break;
    }
}

MenuScreen* CreateOnlineRegistrationScreen(ScreenConstructorData* screenData)
{

    return CreateFrontendComponent<OnlineRegistrationScreen>(screenData);
}

namespace
{
PcCombinedInputDevice& GetControllerInputDevice()
{
    return *static_cast<PcCombinedInputDevice*>(IOModule::GetIOModule().GetDevice(0));
}
bool& ControllerRumbleSetting()
{
    return FEDatabase->GetUserProfile(0)->GetOptions()->ThePlayerSettings[0].Rumble;
}
}

class ControllerBindingDatum : public ArrayDatum
{
public:
    explicit ControllerBindingDatum(unsigned int hash):ArrayDatum(0,0),labelHash(hash)
    { bStrNCpy(bindingText,"",260); }
    char bindingText[260];
    unsigned int labelHash;
};

class ControllerBindingSlot : public ArraySlot
{
public:
    ControllerBindingSlot(FEObject* object,FEString* label,FEString* binding)
        :ArraySlot(object),label_(label),binding_(binding) {}
    void Update(ArrayDatum* datum,bool selected)
    {
        ArraySlot::Update(datum,selected);
        if(!datum) return;
        ControllerBindingDatum* binding=static_cast<ControllerBindingDatum*>(datum);
        const unsigned int hash=binding->labelHash;
        FEString* label=label_;
        if(label)
        {
            label->SetLabelHash(hash);
            label->Flags=(label->Flags&~2u)|FF_DIRTY_CODE;
        }
        FEPrintf(binding_,"%s",binding->bindingText);
    }
private:
    FEString* label_;
    FEString* binding_;
};

class PcControllerOptionsScreen : public ArrayScrollerMenu
{
public:
    explicit PcControllerOptionsScreen(ScreenConstructorData* screenData);

    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
    void RefreshHeader() ;
private:
    void BuildSlots();
    void LoadControls();
    void UpdateBindingLabels();
    bool SettingsUnchanged();
    void RestoreOriginalBindings();
    void ClearSelectedBinding();
    void RestoreDefaults();
    void SwitchDevice();
    void ToggleAssignment();
    __declspec(align(4)) bool fromPause_;
    bool assigning_;
    int deviceKind_;
    PcControlBinding originalBindings_[19][2];
    bool originalRumble_;
};

PcControllerOptionsScreen::PcControllerOptionsScreen(ScreenConstructorData* screenData)
    :ArrayScrollerMenu(screenData,2,8,true),fromPause_(screenData->Arg!=0),assigning_(false),deviceKind_(1)
{
    SetClickToSelectMode(true);
    SetMouseDownMsg(FE_KEY_BUTTON_RELEASED);
    BuildSlots();
    LoadControls();
    RefreshHeader();
}

void PcControllerOptionsScreen::BuildSlots()
{
    for(int row=1;row<=GetHeight();++row)
    {
        FEString* label=FEngLookupString(GetPackageName(),FEngHashString("KEY_TEXT_%d",row));
        FEObject* primary=FEngLookupObject(GetPackageName(),FEngHashString("KEY_BOX_P%d",row));
        FEString* primaryText=FEngLookupString(GetPackageName(),FEngHashString("KEY_TEXT_P%d",row));
        AddSlot(CreateFrontendComponent<ControllerBindingSlot>(primary,label,primaryText));
        FEObject* secondary=FEngLookupObject(GetPackageName(),FEngHashString("KEY_BOX_S%d",row));
        FEString* secondaryText=FEngLookupString(GetPackageName(),FEngHashString("KEY_TEXT_S%d",row));
        AddSlot(CreateFrontendComponent<ControllerBindingSlot>(secondary,label,secondaryText));
    }
}

void PcControllerOptionsScreen::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();
    PcCombinedInputDevice& device=GetControllerInputDevice();
    if(!device.HasJoystick()) FEngApplyScript(GetPackageName(),FE_KEY_RESULTS_PARENT,FE_KEY_HIDE,false);
    else
    {
        const char* text=GetLocalizedString(ControllerRumbleSetting() ? FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF);
        const char* format=GetLocalizedString(FE_TEXT_RUMBLE);
        FEPrintf(GetPackageName(),FE_KEY_SCREEN_CAPTION,format,text);
    }
    FEPrintf(GetPackageName(),FE_KEY_DEVICE_NAME,"%s",device.GetDeviceName(deviceKind_));
}

void PcControllerOptionsScreen::LoadControls()
{
    originalRumble_=ControllerRumbleSetting();
    ClearData();
    const int first=deviceKind_==1 ? 0:2;
    PcCombinedInputDevice& device=GetControllerInputDevice();
    if(deviceKind_==1 || deviceKind_==3)
    {
        for(int control=0;control<(deviceKind_==1 ? 18:19);++control)
        {
            originalBindings_[control][0]=static_cast<PcControlBinding*>(device.PcGetStoredControlData(control))[first];
            originalBindings_[control][1]=static_cast<PcControlBinding*>(device.PcGetStoredControlData(control))[first+1];
            ControllerBindingDatum* primary=CreateFrontendComponent<ControllerBindingDatum>(GetPcControlNameHash(control));
            FormatPcControlBinding(primary->bindingText,deviceKind_,control,true);
            AddDatum(primary);
            ControllerBindingDatum* secondary=CreateFrontendComponent<ControllerBindingDatum>(GetPcControlNameHash(control));
            FormatPcControlBinding(secondary->bindingText,deviceKind_,control,false);
            AddDatum(secondary);
        }
    }
    if(deviceKind_==1) FEngSetInvisible(GetPackageName(),FE_KEY_DEVICE_HELP);
    else FEngSetVisible(GetPackageName(),FE_KEY_DEVICE_HELP);
    SetInitialPosition(0);
    RefreshHeader();
}

void PcControllerOptionsScreen::UpdateBindingLabels()
{
    if(deviceKind_==1 || deviceKind_==3)
        for(int control=0;control<(deviceKind_==1 ? 18:19);++control)
        {
            ControllerBindingDatum* primary=static_cast<ControllerBindingDatum*>(GetDatumAt(GetWidth()*control));
            FormatPcControlBinding(primary->bindingText,deviceKind_,control,true);
            ControllerBindingDatum* secondary=static_cast<ControllerBindingDatum*>(GetDatumAt(GetWidth()*control+1));
            FormatPcControlBinding(secondary->bindingText,deviceKind_,control,false);
        }
    RefreshHeader();
}

bool PcControllerOptionsScreen::SettingsUnchanged()
{
    const int first=deviceKind_==1 ? 0:2;
    PcCombinedInputDevice& device=GetControllerInputDevice();
    for(int control=0;control<(deviceKind_==1 ? 18:19);++control)
    {
        const PcControlBinding* deviceSlots=static_cast<PcControlBinding*>(device.PcGetStoredControlData(control));
        if(std::memcmp(&originalBindings_[control][0],deviceSlots+first,12)!=0) return false;
        deviceSlots=static_cast<PcControlBinding*>(device.PcGetStoredControlData(control));
        if(std::memcmp(&originalBindings_[control][1],deviceSlots+first+1,12)!=0) return false;
    }
    return ControllerRumbleSetting()==originalRumble_;
}

void PcControllerOptionsScreen::RestoreOriginalBindings()
{
    const int first=deviceKind_==1 ? 0:2;
    PcCombinedInputDevice& device=GetControllerInputDevice();
    for(int control=0;control<(deviceKind_==1 ? 18:19);++control)
    {
        static_cast<PcControlBinding*>(device.PcGetStoredControlData(control))[first]=originalBindings_[control][0];
        static_cast<PcControlBinding*>(device.PcGetStoredControlData(control))[first+1]=originalBindings_[control][1];
    }
    ControllerRumbleSetting()=originalRumble_;
    UpdateBindingLabels();
}

void PcControllerOptionsScreen::ClearSelectedBinding()
{
    GetControllerInputDevice();
    const int control=GetCurrentDatumNum()/GetWidth();
    const bool primary=GetCurrentDatumNum()%GetWidth()==0;
    ClearPcControlBinding(deviceKind_,control,primary);
    UpdateBindingLabels();
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void PcControllerOptionsScreen::RestoreDefaults()
{
    PcCombinedInputDevice& device=GetControllerInputDevice();
    if(device.HasJoystick() && deviceKind_==3) device.PcResetStoredControlBindings();
    else ResetPcKeyboardControlBindings();
    ControllerRumbleSetting()=true;
    UpdateBindingLabels();
}
#pragma inline_depth()
#pragma optimize("", on)

void PcControllerOptionsScreen::SwitchDevice()
{
    PcCombinedInputDevice& device=GetControllerInputDevice();
    const int next=deviceKind_==1 && device.HasJoystick() ? 3:1;
    if(deviceKind_==next) return;
    deviceKind_=next;
    LoadControls();
    RefreshHeader();
}

void PcControllerOptionsScreen::ToggleAssignment()
{
    const int control=GetCurrentDatumNum()/GetWidth();
    const bool primary=GetCurrentDatumNum()%GetWidth()==0;
    if(!assigning_)
    {
        assigning_=true;
        GetControllerInputDevice().StartControlAssignment(deviceKind_,control,primary);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_CONTROL_NAME,GetPcControlNameHash(control));
        FEPrintf(GetPackageName(),FE_KEY_BINDING_VALUE,"%s",static_cast<ControllerBindingDatum*>(GetCurrentDatum())->bindingText);
        FEngEnqueuePackageMessage(cFEng::Get(), FE_KEY_CONTROL_CAPTURED,0,0);
        FEngEnqueuePackageMessage(cFEng::Get(), FE_CUSTOM_RESTORE_SCREEN,0,0);
    }
    else
    {
        assigning_=false;
        UpdateBindingLabels();
        RefreshHeader();
        FEngEnqueuePackageMessage(cFEng::Get(), FE_KEY_BINDING_CHANGED,0,0);
        FEngEnqueuePackageMessage(cFEng::Get(), FE_MSG_EMPTY_KEYBOARD_TEXT,0,0);
    }
}

#pragma inline_depth(0)
void PcControllerOptionsScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(message,object,param1,param2);
    switch(message)
    {
    case FE_KEY_SCREEN_CONFIRM:
        if(deviceKind_==3) { ControllerRumbleSetting()=!ControllerRumbleSetting();RefreshHeader(); }
        break;
    case FE_KEY_SCREEN_CANCEL:
        IOModule::GetIOModule();ClearSelectedBinding();break;
    case FE_KEY_SCREEN_REFRESH:
        RestoreOriginalBindings();SwitchDevice();break;
    case FE_KEY_BUTTON_RELEASED:
        ToggleAssignment();break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),MsgTarget_PackageAndContents);break;
    case FE_MSG_PAD_START:
        if(fromPause_) new EUnPause;
        break;
    case FE_KEY_INPUT_NOTIFICATION:
    {
        PcCombinedInputDevice& device=GetControllerInputDevice();
        if(assigning_ && !device.IsControlAssignmentActive()) ToggleAssignment();
        break;
    }
    case FE_MSG_PAD_BUTTON5:
        DialogInterface::ShowTwoButtons(GetPackageName(),fromPause_ ? "InGameDialog.fng":"Dialog.fng",dialog_alert,
            FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button2,FE_TEXT_CONFIRM_RESTORE_DEFAULTS);
        break;
    case FE_KEY_SCREEN_DISMISS:
        FEDatabase->SetOptionsDirty(FEDatabase->IsOptionsDirty() || !SettingsUnchanged());
        SwitchDevice();break;
    case dialog_message_yes:
        RestoreDefaults();break;
    case FE_KEY_EXIT_COMPLETE:
        FEDatabase->SetOptionsDirty(FEDatabase->IsOptionsDirty() || !SettingsUnchanged());
        if(fromPause_) cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",1,0,false);
        else cFEng::Get()->QueuePackageSwitch((FEDatabase->GetGameMode()&8) ? "OL_MAIN.fng":"MainMenu_Sub.fng",0,0,false);
        break;
    case FE_KEY_PAD_LTRIGGER: case FE_KEY_PAD_RTRIGGER:
        if(GetControllerInputDevice().HasJoystick())
        {
            if(SettingsUnchanged()) SwitchDevice();
            else DialogInterface::ShowTwoButtons(GetPackageName(),fromPause_ ? "InGameDialog.fng":"Dialog.fng",dialog_alert,
                FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_KEY_SCREEN_DISMISS,FE_KEY_SCREEN_REFRESH,dialog_message_no,first_dialog_button2,FE_TEXT_CONFIRM_KEEP_SETTINGS);
        }
        break;
    }
}
#pragma inline_depth()

MenuScreen* CreatePcControllerOptionsScreen(ScreenConstructorData* screenData)
{

    return CreateFrontendComponent<PcControllerOptionsScreen>(screenData);
}

class LanServerSelectScreen : public MenuScreen
{
    struct Server : bTNode<Server>
    {
        char name[16];
        unsigned int address;
        unsigned short advertValue;
        int racers;

        Server() : address(0), advertValue(0), racers(0) { name[0] = 0; }
    };

    struct ServerDatum : ScrollerDatum
    {
        Server* server;
    };

    Scrollerina servers_;
    Timer nextRefresh_;
    NetGameUtilRefT* utility_;
    char lastResponse_[2048];
    Timer timeout_;
    int dialog_;
    bTList<Server> serverList_;
    unsigned int serverState_;
    unsigned int serverCount_;
    char advert_[16];

    void Setup();
    void AddServer(Server* server);
    void RebuildList();
    void Query();

public:
    explicit LanServerSelectScreen(ScreenConstructorData* screenData);
    ~LanServerSelectScreen() ;
    void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2) ;
};

LanServerSelectScreen::LanServerSelectScreen(ScreenConstructorData* screenData)
    : MenuScreen(screenData), servers_(GetPackageName(), "ScrollBar", "ScrollBar", true, false, false, true),
      nextRefresh_(static_cast<int>(static_cast<long long>(
          (static_cast<double>(RealTimer.GetPackedTime()) * 0.00025f - 1.0) * 4000.0 + 0.5))),
      utility_(0), timeout_(0), dialog_(0), serverState_(0), serverCount_(0)
{

    std::memset(lastResponse_, 0, sizeof(lastResponse_));
    Setup();
    bStrCpy(advert_, BuildRegion::GetAdvertString());
    dialog_ = DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_cancel,
        FE_KEY_CANCEL_LAN_SEARCH, GetTranslatedString(FE_TEXT_LOOKING_LAN_SERVERS));
    timeout_.SetPackedTime(static_cast<int>(static_cast<long long>(
        (static_cast<double>(RealTimer.GetPackedTime()) * 0.00025f + 5.0) * 4000.0 + 0.5)));
    if (NetworkCore::Instance().Init() && NetConnStatus(NET_TAG_OPEN, 0, 0) == 1 &&
        (utility_ = NetGameUtilCreate()) != 0)
    {
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_CONNECTED_TO_ISP);
        NetConnConnect(0, 0, 0);
    }
    else
    {
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
            FE_KEY_PAD_BACK, GetTranslatedString(static_cast<int>(FE_TEXT_LAN_CONNECTION_FAILED)));
    }
    if (OnlineLoginScreenManager::Instance())
        OnlineLoginScreenManager::CommitSuicide();
}

LanServerSelectScreen::~LanServerSelectScreen()
{
    servers_.DeleteScrollerData();
    if (dialog_)
        DialogInterface::DismissDialog(dialog_);
    if (utility_)
        NetGameUtilDestroy(utility_);
    if (FEDatabase->GetOnlineSettings()->GetState() == cOnlineSettings::OLS_NETWORK_UNINITIALIZED)
        NetworkCore::Instance().Destroy();
}

void LanServerSelectScreen::Setup()
{
    for (int i = 1; i <= 15; ++i)
    {
        ScrollerSlot* slot = CreateFrontendComponent<ScrollerSlot>();
        char name[32];
        FEngSNPrintf(name, sizeof(name), "scroll_text_%d", i);
        slot->AddData(FEngFindString(GetPackageName(), FEHashUpper(name)));
        FEngSNPrintf(name, sizeof(name), "scroll_racers_%d", i);
        slot->AddData(FEngFindString(GetPackageName(), FEHashUpper(name)));
        FEngSNPrintf(name, sizeof(name), "mouse_option_%d", i);
        slot->SetBacking(FEngFindObject(GetPackageName(), FEHashUpper(name)));
        servers_.AddSlot(slot);
    }
    RebuildList();
}

void LanServerSelectScreen::AddServer(Server* server)
{
    ServerDatum* row = CreateFrontendComponent<ServerDatum>();
    row->server = server;
    row->AddData(server->name, 0);
    char text[12] = {};
    bSPrintf(text, "%d", server->racers);
    row->AddData(text, 0);
    servers_.AddData(row);
    servers_.Enable(row);
}

void LanServerSelectScreen::RebuildList()
{
    char selected[64] = {};
    if (serverCount_)
    {
        bStrCpy(selected, servers_.GetActiveSelection());
        servers_.UnHighlightSelected();
    }
    servers_.DeleteScrollerData();
    int count = 0;
    for (Server* server = serverList_.GetHead(); server != serverList_.EndOfList(); server = server->GetNext())
    {
        if (!servers_.FindDatum(server->name))
        {
            AddServer(server);
            ++count;
        }
    }
    for (int i = count; i < 15; ++i)
    {
        void* memory = ::operator new[](sizeof(ServerDatum));
        ServerDatum* row = memory ? ::new(memory) ServerDatum : 0;
        row->AddData("", 0);
        row->AddData("", 0);
        servers_.AddData(row);
        servers_.Disable(row);
    }
    if (count == 0)
        servers_.UnHighlightSelected();
    else
    {
        if (ScrollerDatum* previous = servers_.FindDatum(selected))
            servers_.SetSelectedDatum(previous);
        else
            servers_.SetSelectedDatum(0u);
        servers_.HighlightSelected();
    }
    servers_.Update(true);
}

void LanServerSelectScreen::Query()
{
    char response[2048] = {};
    const unsigned int count = NetGameUtilQuery(utility_, advert_, response, sizeof(response));
    if (count == serverCount_ && !std::memcmp(lastResponse_, response, sizeof(response)))
        return;

    std::memcpy(lastResponse_, response, sizeof(response));
    serverCount_ = count;
    serverList_.DeleteAllElements();
    const char* record = response;
    for (unsigned int i = 0; i < serverCount_; ++i)
    {
        const char* end = std::strchr(record, '\n');
        if (!end)
            break;
        const char* first = std::strchr(record, '\t');
        const char* second = first && first < end ? std::strchr(first + 1, '\t') : 0;
        char detail[192];
        if (second && second < end && second - first <= static_cast<int>(sizeof(detail)))
        {
            const int size = static_cast<int>(second - first - 1);
            bStrNCpy(detail, first + 1, size);
            detail[size] = 0;
            if (char* separator = std::strchr(detail, '|'))
            {
                Server* server = CreateFrontendComponent<Server>();
                int length = static_cast<int>(first - record);
                if (length > 12)
                    length = 12;
                bStrNCpy(server->name, record, length);
                server->name[length] = 0;
                *separator = 0;
                server->advertValue = static_cast<unsigned short>(bStrToLong(detail));
                server->racers = bStrToLong(separator + 1);
                server->address = NetGameUtilFind(utility_, advert_, server->name);
                if (server->address)
                    serverList_.AddTail(server);
                else
                    delete server;
            }
        }
        record = end + 1;
    }
    RebuildList();
    if (dialog_)
    {
        DialogInterface::DismissDialog(dialog_);
        dialog_ = 0;
        timeout_.UnSet();
    }
}

void LanServerSelectScreen::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    switch (message)
    {
    case FE_KEY_INIT_COMPLETE:
        if (serverCount_)
            FEngSetCurrentButton(GetPackageName(), FEHashUpper("scroll_text_1"));
        break;
    case FE_MSG_PAD_ACCEPT:
    case FE_KEY_BUTTON_PRESSED:
        if (!cFEng::Get()->IsPackagePushed("UI_PC_LAN.fng"))
        {
            FEDatabase->GetOnlineSettings()->IsUserHostingLANServer = false;
            ServerDatum* row = static_cast<ServerDatum*>(servers_.FindDatum(servers_.GetActiveSelection()));
            if (row && row->IsEnabled())
            {
                FEDatabase->GetOnlineSettings()->SetLANServerAddressPC(SocketInAddrGetText(row->server->address));
                cFEng::Get()->QueuePackagePush("UI_PC_LAN.fng", 0, 0, false);
            }
        }
        break;
    case FE_KEY_PAD_UP:
        if (serverCount_)
            servers_.ScrollPrev();
        break;
    case FE_KEY_PAD_DOWN:
        if (serverCount_)
            servers_.ScrollNext();
        break;
    case FE_KEY_CANCEL_LAN_SEARCH:
        timeout_.UnSet();
        dialog_ = 0;
        break;
    case FE_KEY_PAD_BACK:
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_NETWORK_UNINITIALIZED);
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng", 0, 0, false);
        break;
    case FE_MSG_PAD_BUTTON1:
        FEDatabase->GetOnlineSettings()->IsUserHostingLANServer = true;
        cFEng::Get()->QueuePackagePush("UI_PC_LAN.fng", 0, 0, false);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        servers_.UpdateMousePC();
        if (utility_)
        {
            NetConnIdle();
            if (timeout_.IsSet() || RealTimer > nextRefresh_)
            {
                nextRefresh_.SetPackedTime(static_cast<int>(static_cast<long long>(
                    (static_cast<double>(RealTimer.GetPackedTime()) * 0.00025f + 3.0) * 4000.0 + 0.5)));
                Query();
            }
            if (dialog_ && timeout_.IsSet() && RealTimer > timeout_)
            {
                DialogInterface::DismissDialog(dialog_);
                dialog_ = 0;
                timeout_.UnSet();
            }
        }
        break;
    }
}

MenuScreen* CreateLanServerSelectScreen(ScreenConstructorData* screenData)
{

    return CreateFrontendComponent<LanServerSelectScreen>(screenData);
}
