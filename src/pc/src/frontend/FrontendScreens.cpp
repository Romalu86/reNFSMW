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

char* GetLocalizedString(unsigned int);
char* GetTranslatedString(int);
extern unsigned int pcEndGameScreenIndex;
void PcAdvanceEndGameScreens();
bool PcCheckBootDisc();
extern int ExitTheGameFlag;

class GameCompletionScreen : public MenuScreen
{
public:
    explicit GameCompletionScreen(ScreenConstructorData* data);
    
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};

GameCompletionScreen::GameCompletionScreen(ScreenConstructorData* data)
    : MenuScreen(data)
{
    const unsigned int page=pcEndGameScreenIndex;
    if(page==4)
    {
        UserProfile* profile=FEDatabase->GetUserProfile(0);
        FEPlayerCarDB* cars=&profile->PlayersCarStable;
        {
            const char* package=GetPackageName();
            const char* value=profile->GetCareer()->GetCaseFileName();
            const char* format=GetLocalizedString(0xE21D083Cu);
            FEPrintf(package,static_cast<int>(0x1232703Au),format,value);
        }
        {
            const char* package=GetPackageName();
            const char* value=profile->GetProfileName();
            const char* format=GetLocalizedString(0x6031106Eu);
            FEPrintf(package,static_cast<int>(0xE3DA78E7u),format,value);
        }
        {
            const char* package=GetPackageName();
            const char* value=profile->GetProfileName();
            const char* format=GetLocalizedString(0x6031106Eu);
            FEPrintf(package,static_cast<int>(0x22F33E0Au),format,value);
        }
        {
            const char* package=GetPackageName();
            const unsigned int value=cars->GetTotalBounty();
            const char* format=GetLocalizedString(0x364E4525u);
            FEPrintf(package,static_cast<int>(0xE3DA78E8u),format,value);
        }
        {
            const char* package=GetPackageName();
            const int value=profile->HighScores.CareerPursuitDetails.GetValue(PD_COST_TO_STATE);
            const char* format=GetLocalizedString(0xA355FEDDu);
            FEPrintf(package,static_cast<int>(0xE3DA78E9u),format,value);
        }
        {
            const char* package=GetPackageName();
            const unsigned int value=cars->GetNumImpoundedCars();
            const char* format=GetLocalizedString(0xB1E58DB1u);
            FEPrintf(package,static_cast<int>(0xE3DA78EAu),format,value);
        }
        {
            const char* package=GetPackageName();
            const unsigned int value=cars->GetTotalFines(true);
            const char* format=GetLocalizedString(0x79FB7D16u);
            FEPrintf(package,static_cast<int>(0xE3DA78EBu),format,value);
        }
        {
            const char* package=GetPackageName();
            const unsigned int value=cars->GetTotalEvadedPursuits();
            const char* format=GetLocalizedString(0x463B461Bu);
            FEPrintf(package,static_cast<int>(0xE3DA78ECu),format,value);
        }
        {
            const char* package=GetPackageName();
            const unsigned int value=cars->GetTotalBustedPursuits();
            const char* format=GetLocalizedString(0xC5094459u);
            FEPrintf(package,static_cast<int>(0xE3DA78EDu),format,value);
        }
        {
            const char* package=GetPackageName();
            const unsigned int value=cars->GetNumCareerCarsWithARecord();
            const char* format=GetLocalizedString(0x6DEE0C7Au);
            FEPrintf(package,static_cast<int>(0xE3DA78EEu),format,value);
        }
    }
    else if(page==3)
    {
        UserProfile* profile=FEDatabase->GetUserProfile(0);
        const char* package=GetPackageName();
        const char* name=profile->GetProfileName();
        FEPrintf(package,static_cast<int>(0x03CC94D6u),"> %s",name);
    }
}

void GameCompletionScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0xE1FDE1D1u) PcAdvanceEndGameScreens();
}

MenuScreen* CreateGameCompletionScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(GameCompletionScreen)==44,"Completion screen fields");
    void* memory=::operator new[](sizeof(GameCompletionScreen));
    if(!memory) return 0;
    try { return ::new(memory) GameCompletionScreen(data); }
    catch(...) { ::operator delete[](memory);throw; }
}

class PcDiscErrorScreen : public MenuScreen
{
    unsigned int initialState_;
    static void TextureLoaded(unsigned int);
public:
    explicit PcDiscErrorScreen(ScreenConstructorData* data);
    
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};

PcDiscErrorScreen::PcDiscErrorScreen(ScreenConstructorData* data)
    : MenuScreen(data),initialState_(0)
{
    unsigned int texture=bStringHash("DEMO_DISC_MARKETING_BLURB");
    eLoadStreamingTexture(&texture,1,TextureLoaded,0,0);
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x505E82BFu));
}

void PcDiscErrorScreen::TextureLoaded(unsigned int)
{
    MenuScreen* screen=FEPackageManager::Get()->FindScreen("LS_Demo_Marketing.fng");
    if(screen) FEngSetVisible(FEngFindObject(screen->GetPackageName(),0x505E82BFu));
}

void PcDiscErrorScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int,unsigned int)
{
    if(message!=0x0C407210u || !object) return;
    if(object->NameHash==0x4F876B6Fu)
    {
        if(PcCheckBootDisc()) BootFlowManager::Get()->ChangeToNextBootFlowScreen(255);
    }
    else ExitTheGameFlag=1;
}

MenuScreen* CreatePcDiscErrorScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(PcDiscErrorScreen)==48,"Disc screen fields");
    void* memory=::operator new[](sizeof(PcDiscErrorScreen));
    if(!memory) return 0;
    try { return ::new(memory) PcDiscErrorScreen(data); }
    catch(...) { ::operator delete[](memory);throw; }
}

char PCSearchName[16];

class OnlineSearchScreen : public MenuScreen
{
    unsigned int initialState_;
    bool inputComplete_;
    void Setup();
public:
    explicit OnlineSearchScreen(ScreenConstructorData* data);
    ~OnlineSearchScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};

OnlineSearchScreen::OnlineSearchScreen(ScreenConstructorData* data)
    : MenuScreen(data),initialState_(0),inputComplete_(false)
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
            FEObject* object=package->FindObjectByHash(0x6042A783u);
            if(object)
            {
                FEScript* script=object->FindScript(0x001CA7C0u);
                if(script)
                {
                    object->SetScript(script,false);
                    script->CurTime=0;
                }
            }
        }
    }
    FEngFindString(GetPackageName(),static_cast<int>(0x5B9D88B9u))->SetString("");
}

void OnlineSearchScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    switch(message)
    {
    case 0x35F8620Bu:
        FEngBeginTextInput(0x5B9D88B9u,6,"",GetLocalizedString(0x22729437u),12);
        break;
    case 0xC9D30688u:
    case 0x911AB364u:
        cFEng::Get()->QueueGameMessage(0xC9D30688u,"OL_EAMessenger.fng",255);
        break;
    case 0xE1FDE1D1u:
        cFEng::Get()->QueuePackagePop(1);
        break;
    case 0xDA5B8712u:
        bStrCpy(PCSearchName,FEngGetEditedString());
        inputComplete_=true;
        cFEng::Get()->QueuePackagePop(1);
        cFEng::Get()->QueueGameMessage(0x1C6D9C35u,"OL_EAMessenger.fng",255);
        break;
    }
}

MenuScreen* CreateOnlineSearchScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(OnlineSearchScreen)<=56,"Private search screen allocation");
    void* memory=::operator new[](56);
    if(!memory) return 0;
    try { return ::new(memory) OnlineSearchScreen(data); }
    catch(...) { ::operator delete[](memory);throw; }
}

class LanMenuScreen : public MenuScreen
{
    int dialogHandle_;
    Timer connectAt_;
    bool hasConnected_;
    void Setup();
public:
    explicit LanMenuScreen(ScreenConstructorData* data);
    
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};

LanMenuScreen::LanMenuScreen(ScreenConstructorData* data)
    : MenuScreen(data),dialogHandle_(0),connectAt_(0),hasConnected_(false)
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
            FEObject* object=package->FindObjectByHash(0x6042A783u);
            if(object)
            {
                FEScript* script=object->FindScript(0x001CA7C0u);
                if(script)
                {
                    object->SetScript(script,false);
                    script->CurTime=0;
                }
            }
        }
    }
    const char* title=GetLocalizedString(0x22729437u);
    const char* initial=GetLocalizedString(0x818F0385u);
    FEngBeginTextInput(0x5B9D88B9u,6,initial,title,12);
    packageName=GetPackageName();
    FEPrintf(packageName,static_cast<int>(0x42ADB44Cu),GetTranslatedString(0x22729437));
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    online->SetLobbyAccountName(GetTranslatedString(static_cast<int>(0xD9DC2F12u)));
    online=FEDatabase->GetOnlineSettings();
    online->SetLobbyPersona(GetTranslatedString(static_cast<int>(0xD9DC2F12u)));
    online=FEDatabase->GetOnlineSettings();
    online->SetLobbyPassword(GetTranslatedString(static_cast<int>(0xD9DC2F12u)));
}

void LanMenuScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    switch(message)
    {
    case 0xC98356BAu:
        if(!hasConnected_ && connectAt_.IsSet() && RealTimer>connectAt_)
        {
            hasConnected_=true;
            DialogInterface::DismissDialog(dialogHandle_);
            dialogHandle_=0;
            cOnlineSettings* online=FEDatabase->GetOnlineSettings();
            online->SetLANServerAddressPC(SocketInAddrGetText(NetConnStatus(0x61646472,0,0)));
            connectAt_.UnSet();
            cFEng::Get()->QueuePackagePop(1);
            OnlineLoginScreenManager::EnterFront(GetPackageName());
        }
        break;
    case 0xC9D30688u:
    case 0x911AB364u:
        cFEng::Get()->QueuePackagePop(1);
        break;
    case 0xDA5B8712u:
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
                        0x417B2601u,0x911AB364u,0xA8CD6FD3u);
                    return;
                }
                const double when=(static_cast<double>(RealTimer.GetPackedTime())*
                    static_cast<double>(0.00025f)+2.0)*4000.0+0.5;
                connectAt_.SetPackedTime(static_cast<int>(static_cast<long long>(when)));
                dialogHandle_=DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,0xB13D6A9Bu);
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

MenuScreen* CreateLanMenuScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(LanMenuScreen)<=60,"Private LAN menu allocation");
    void* memory=::operator new[](60);
    if(!memory) return 0;
    try { return ::new(memory) LanMenuScreen(data); }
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
        if(message==0xDA5B8712u)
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
                string->SetLabelHash(0xBB298A80u);
                string->Flags=(string->Flags&~2u)|0x400000u;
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
    explicit OnlineRegistrationScreen(ScreenConstructorData* data)
        : UIWidgetMenu(data),accepted_(false)
    { Setup(); }
    
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};

void OnlineRegistrationScreen::Setup()
{
    static_assert(sizeof(RegistrationKeyWidget)==420,"Registration input fields");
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
    case 0x911AB364u:
        accepted_=false;
        cFEng::Get()->QueuePackageMessage(0x587C018Bu,0,0);
        break;
    case 0x81017864u:
        bStrCpy(FEDatabase->GetFEKeyboardSettings()->Buffer,keyWidget_->GetRegistrationKey());
        break;
    case 0x0C407210u:
        if(object->NameHash==0xD79B07A0u)
        {
            const char* package=GetPackageName();
            const char* text=GetLocalizedString(0x82EC12C8u);
            DialogInterface::ShowTwoButtons(package,"",dialog_alert,0x70E01038u,0x417B25E4u,
                0xF6734AD3u,0xB4623F67u,first_dialog_button2,text);
        }
        break;
    case 0xF6734AD3u:
        accepted_=true;
        FEDatabase->GetOnlineSettings()->SetUppercaseTextPC(keyWidget_->GetRegistrationKey());
        cFEng::Get()->QueuePackageMessage(0x587C018Bu,0,0);
        break;
    case 0xE1FDE1D1u:
        if(accepted_) OnlineLoginScreenManager::Instance()->ChangeToNextScreen();
        else OnlineLoginScreenManager::Instance()->ChangeToPrevScreen();
        break;
    case 0xC9D30688u:
    case 0xDA5B8712u:
        {
            RefreshWidgets();
            float mouseX,mouseY;
            FEngGetMousePositionPC(mouseX,mouseY);
            FEObject* anchor=FEngFindObject(GetPackageName(),0x78B4E2A9u);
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

MenuScreen* CreateOnlineRegistrationScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(OnlineRegistrationScreen)==300,"Registration screen fields");
    return CreateFrontendComponent<OnlineRegistrationScreen>(data);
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
            label->Flags=(label->Flags&~2u)|0x400000u;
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
    explicit PcControllerOptionsScreen(ScreenConstructorData* data);
    
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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

PcControllerOptionsScreen::PcControllerOptionsScreen(ScreenConstructorData* data)
    :ArrayScrollerMenu(data,2,8,true),fromPause_(data->Arg!=0),assigning_(false),deviceKind_(1)
{
    SetClickToSelectMode(true);
    SetMouseDownMsg(0x936A6A7Fu);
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
    if(!device.HasJoystick()) FEngApplyScript(GetPackageName(),0x8A41F5B9u,0x0016A259u,false);
    else
    {
        const char* text=GetLocalizedString(ControllerRumbleSetting() ? 0x417B2604u:0x70DFE5C2u);
        const char* format=GetLocalizedString(0x3DF9961Bu);
        FEPrintf(GetPackageName(),0x52CC164Au,format,text);
    }
    FEPrintf(GetPackageName(),0x4E11CF90u,"%s",device.GetDeviceName(deviceKind_));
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
    if(deviceKind_==1) FEngSetInvisible(GetPackageName(),0x9CCF9099u);
    else FEngSetVisible(GetPackageName(),0x9CCF9099u);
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
        FEngSetLanguageHash(GetPackageName(),0xB2D837B0u,GetPcControlNameHash(control));
        FEPrintf(GetPackageName(),0x3BBE5E51u,"%s",static_cast<ControllerBindingDatum*>(GetCurrentDatum())->bindingText);
        FEngEnqueuePackageMessage(cFEng::Get(), 0xD707AE8Du,0,0);
        FEngEnqueuePackageMessage(cFEng::Get(), 0x13FD3296u,0,0);
    }
    else
    {
        assigning_=false;
        UpdateBindingLabels();
        RefreshHeader();
        FEngEnqueuePackageMessage(cFEng::Get(), 0x9B2BA546u,0,0);
        FEngEnqueuePackageMessage(cFEng::Get(), 0x8CB81F09u,0,0);
    }
}

#pragma inline_depth(0)
void PcControllerOptionsScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int p1,unsigned int p2)
{
    ArrayScrollerMenu::NotificationMessage(message,object,p1,p2);
    switch(message)
    {
    case 0x36D64627u:
        if(deviceKind_==3) { ControllerRumbleSetting()=!ControllerRumbleSetting();RefreshHeader(); }
        break;
    case 0x2DCC19C8u:
        IOModule::GetIOModule();ClearSelectedBinding();break;
    case 0x06DC9631u:
        RestoreOriginalBindings();SwitchDevice();break;
    case 0x936A6A7Fu:
        ToggleAssignment();break;
    case 0x911AB364u:
        cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),MsgTarget_PackageAndContents);break;
    case 0xB5AF2461u:
        if(fromPause_) new EUnPause;
        break;
    case 0xC98356BAu:
    {
        PcCombinedInputDevice& device=GetControllerInputDevice();
        if(assigning_ && !device.IsControlAssignmentActive()) ToggleAssignment();
        break;
    }
    case 0xC519BFC4u:
        DialogInterface::ShowTwoButtons(GetPackageName(),fromPause_ ? "InGameDialog.fng":"Dialog.fng",dialog_alert,
            0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,0x8AEF5AE8u);
        break;
    case 0xB850B019u:
        FEDatabase->SetOptionsDirty(FEDatabase->IsOptionsDirty() || !SettingsUnchanged());
        SwitchDevice();break;
    case 0xD05FC3A3u:
        RestoreDefaults();break;
    case 0xE1FDE1D1u:
        FEDatabase->SetOptionsDirty(FEDatabase->IsOptionsDirty() || !SettingsUnchanged());
        if(fromPause_) cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",1,0,false);
        else cFEng::Get()->QueuePackageSwitch((FEDatabase->GetGameMode()&8) ? "OL_MAIN.fng":"MainMenu_Sub.fng",0,0,false);
        break;
    case 0x5073EF13u: case 0xD9FEEC59u:
        if(GetControllerInputDevice().HasJoystick())
        {
            if(SettingsUnchanged()) SwitchDevice();
            else DialogInterface::ShowTwoButtons(GetPackageName(),fromPause_ ? "InGameDialog.fng":"Dialog.fng",dialog_alert,
                0x70E01038u,0x417B25E4u,0xB850B019u,0x06DC9631u,0x34DC1BCFu,first_dialog_button2,0xF98FA043u);
        }
        break;
    }
}
#pragma inline_depth()

MenuScreen* CreatePcControllerOptionsScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(ControllerBindingDatum)==288,"Control binding datum fields");
    static_assert(sizeof(ControllerBindingSlot)==28,"Control binding slot fields");
    static_assert(sizeof(PcControllerOptionsScreen)==692,"Controller screen fields");
    return CreateFrontendComponent<PcControllerOptionsScreen>(data);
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
    void AddServer(Server*);
    void RebuildList();
    void Query();

public:
    explicit LanServerSelectScreen(ScreenConstructorData*);
    ~LanServerSelectScreen() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
};

LanServerSelectScreen::LanServerSelectScreen(ScreenConstructorData* data)
    : MenuScreen(data), servers_(GetPackageName(), "ScrollBar", "ScrollBar", true, false, false, true),
      nextRefresh_(static_cast<int>(static_cast<long long>(
          (static_cast<double>(RealTimer.GetPackedTime()) * 0.00025f - 1.0) * 4000.0 + 0.5))),
      utility_(0), timeout_(0), dialog_(0), serverState_(0), serverCount_(0)
{
    static_assert(sizeof(Server) == 0x24, "LAN server entry");
    static_assert(sizeof(ServerDatum) == 0x1C, "LAN server row");
    std::memset(lastResponse_, 0, sizeof(lastResponse_));
    Setup();
    bStrCpy(advert_, BuildRegion::GetAdvertString());
    dialog_ = DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x1A294DADu,
        0x7345710Fu, GetTranslatedString(0x43003B5B));
    timeout_.SetPackedTime(static_cast<int>(static_cast<long long>(
        (static_cast<double>(RealTimer.GetPackedTime()) * 0.00025f + 5.0) * 4000.0 + 0.5)));
    if (NetworkCore::Instance().Init() && NetConnStatus(0x6F70656E, 0, 0) == 1 &&
        (utility_ = NetGameUtilCreate()) != 0)
    {
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_CONNECTED_TO_ISP);
        NetConnConnect(0, 0, 0);
    }
    else
    {
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
            0x911AB364u, GetTranslatedString(static_cast<int>(0xA392D977u)));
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

void LanServerSelectScreen::NotificationMessage(unsigned int message, FEObject*, unsigned int, unsigned int)
{
    switch (message)
    {
    case 0x35F8620Bu:
        if (serverCount_)
            FEngSetCurrentButton(GetPackageName(), FEHashUpper("scroll_text_1"));
        break;
    case 0x406415E3u:
    case 0x0C407210u:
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
    case 0x72619778u:
        if (serverCount_)
            servers_.ScrollPrev();
        break;
    case 0x911C0A4Bu:
        if (serverCount_)
            servers_.ScrollNext();
        break;
    case 0x7345710Fu:
        timeout_.UnSet();
        dialog_ = 0;
        break;
    case 0x911AB364u:
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_NETWORK_UNINITIALIZED);
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng", 0, 0, false);
        break;
    case 0xC519BFC0u:
        FEDatabase->GetOnlineSettings()->IsUserHostingLANServer = true;
        cFEng::Get()->QueuePackagePush("UI_PC_LAN.fng", 0, 0, false);
        break;
    case 0xC98356BAu:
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

MenuScreen* CreateLanServerSelectScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(LanServerSelectScreen) == 0x910, "LAN server selection screen");
    return CreateFrontendComponent<LanServerSelectScreen>(data);
}

static_assert(__alignof(UIWidgetMenu) == 4, "Preserve source alignment");

static_assert(__alignof(ArrayScrollerMenu) == 4, "Preserve source alignment");
