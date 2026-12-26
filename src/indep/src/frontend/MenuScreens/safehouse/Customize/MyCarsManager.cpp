#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuActions.hpp"
#include "../../../FECarViewer.hpp"
#include <new>
#include "MyCarsManager.hpp"
#include "CustomizeManager.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../FEPackageManager.hpp"
#include "../career/uiRepSheetRivalStreamer.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdarg>
#include <cstdint>
extern int IsMemcardEnabled;

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig; class feDialogScreen;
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

class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData* sd);~Showcase() ;
    void NotificationMessage(unsigned int message,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    static const char* FromPackage;
    static unsigned int FromArgs,FromIndex,FromCarHandle,BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;FEImage* pTagImg;uiRepSheetRivalStreamer RivalStreamer;
};

void CarDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if (msg!=FE_KEY_BUTTON_PRESSED && msg!=FE_MSG_PAD_ACCEPT) return;
    if (Handle==FE_CAR_INVALID_HANDLE) {
        FEDatabase->SetGameMode(eFE_GAME_MODE_CUSTOMIZE);
        cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,0,false);
    } else {
        FEPlayerCarDB* stringTable=FEDatabase->GetPlayerCarStable(0);
        FECarRecord* carRecord=stringTable->GetCarRecordByHandle(Handle);
        if (carRecord) {
            if (!carRecord->IsCustomized()) carRecord=stringTable->CreateNewCustomCar(carRecord->Handle);
            BeginCarCustomize(static_cast<eCustomizeEntryPoint>(1),carRecord);
        }
    }
}

MyCarsManager::MyCarsManager(ScreenConstructorData* sd)
    : ArrayScrollerMenu(sd,5,2,true),AccelerationSlider(),TopSpeedSlider(),HandlingSlider(),
      pSelectedCar(0),tCarLoadTimer(),bGoToShowcase(false)
{
    SetClickToSelectMode(true);
    Setup();
}

bool MyCarsManager::CanAddMoreCars()
{
    if (FEDatabase->GetPlayerCarStable(0)->GetNumQuickRaceCars()<20
        && FEDatabase->GetPlayerCarStable(0)->CanCreateNewCustomizationRecord()
        && FEDatabase->GetPlayerCarStable(0)->CanCreateNewCarRecord()) return true;
    return false;
}

void MyCarsManager::RefreshCarList()
{
    ClearData();
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    int start_index=0;
    int added=0;
    for (int i=0;i<200;++i) {
        FECarRecord* fe_car=stable->GetCarByIndex(i);
        if (fe_car->IsValid() && fe_car->MatchesFilter(FE_CAR_QUICK_RACE_FILTER)) {
            AddDatum(::new ("CarDatum", 0) CarDatum(fe_car->GetManuLogoHash(),fe_car->GetNameHash(),fe_car->Handle));
            if (FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0)==fe_car->Handle)
                start_index=added;
            ++added;
        }
    }
    if (CanAddMoreCars())
        AddDatum(::new ("CarDatum", 0) CarDatum(FE_TEXTURE_GENERIC_ADDCAR,FE_TEXT_ADD_NEW_CAR,FE_CAR_INVALID_HANDLE));
    SetInitialPosition(start_index);
    GarageMainScreen* garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    if (garage->RenderingCar) garage->RenderingCar->Visible=0;
    UpdateCar();
}

void MyCarsManager::Setup()
{
    for (int i=0;i<GetWidth()*GetHeight();++i) {
        const char* currentPackageName=GetPackageName();
        FEImage* img=FEngFindImage(currentPackageName,static_cast<int>(FEngHashString("CAR_ICON_%d",i+1)));
        AddSlot(::new ("ImageArraySlot", 0) ImageArraySlot(img));
    }
    SetDescLabel(FE_KEY_CAR_NAME);
    RefreshCarList();
    AccelerationSlider.Init(GetPackageName(),"ACCELERATION",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    TopSpeedSlider.Init(GetPackageName(),"TOPSPEED",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    HandlingSlider.Init(GetPackageName(),"HANDLING",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    RefreshHeader();
}

void MyCarsManager::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();
    if (!GetCurrentDatum()) return;
    unsigned int handle=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
    FEPlayerCarDB* stringTable=FEDatabase->GetPlayerCarStable(0);
    const char* currentPackageName;
    if (stringTable->GetCarRecordByHandle(handle)->IsValid()) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(FEngFindImage(currentPackageName,static_cast<int>(FE_CUSTOM_CAR_BADGE)),stringTable->GetCarRecordByHandle(handle)->GetLogoHash());
    }
    if (static_cast<CarDatum*>(GetCurrentDatum())->Handle==FE_CAR_INVALID_HANDLE) {
        FEngSetLanguageHash(GetPackageName(),FE_CUSTOM_CAR_LABEL,FE_TEXT_MY_CARS_MANAGER_ADD_NEW_CAR);
        cFEng::Get()->QueuePackageMessage(FE_KEY_ADD_CAR,GetPackageName(),0);
    } else {
        FEngSetLanguageHash(GetPackageName(),FE_CUSTOM_CAR_LABEL,FE_TEXT_CUSTOMIZE_CAR);
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_SELECT_CAR,GetPackageName(),0);
        for (int entryIndex=0;entryIndex<11;++entryIndex) {
            handle=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(entryIndex))->SetSelectedCar(handle,0);
        }
    }
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_NUMBER),"%d",GetCurrentDatumNum()+1);
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_MAXIMUM),"%d",GetNumDatum());
    UpdateSliders();
    UpdateCar();
}

void MyCarsManager::UpdateSliders()
{
    unsigned int handle=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
    if (handle==FE_CAR_INVALID_HANDLE) return;
    FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(handle);
    Physics::Info::Performance performance;
    if (car) {
        Attrib::Gen::pvehicle pvehicle(car->VehicleKey,0,0);
        if (car->IsCustomized())
            FEDatabase->GetPlayerCarStable(0)->GetCustomizationRecordByHandle(car->Customization)->WriteRecordIntoPhysics(pvehicle);
        Physics::Info::EstimatePerformance(pvehicle,performance);
    }
    AccelerationSlider.SetValue(performance.Acceleration);
    AccelerationSlider.SetPreviewValue(performance.Acceleration);
    AccelerationSlider.Draw();
    TopSpeedSlider.SetValue(performance.TopSpeed);
    TopSpeedSlider.SetPreviewValue(performance.TopSpeed);
    TopSpeedSlider.Draw();
    HandlingSlider.SetValue(performance.Handling);
    HandlingSlider.SetPreviewValue(performance.Handling);
    HandlingSlider.Draw();
}

void MyCarsManager::UpdateCar()
{
    if (!GetCurrentDatum()) return;
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    unsigned int handle=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
    if (pSelectedCar?pSelectedCar->Handle==handle:handle==FE_CAR_INVALID_HANDLE) return;
    GarageMainScreen::GetInstance()->DisableCarRendering();
    if (handle==FE_CAR_INVALID_HANDLE) {
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_SHOW_CAR,0,0);
        pSelectedCar=0;
        CarViewer::CancelCarLoad(eCARVIEWER_PLAYER1_CAR);
    } else {
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_HIDE_CAR,0,0);
        pSelectedCar=stable->GetCarRecordByHandle(handle);
    }
    tCarLoadTimer=RealTimer;
}

void MyCarsManager::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    FEPlayerCarDB* stringTable;
    switch (msg) {
    case FE_KEY_INIT_COMPLETE: FEDatabase->BackupCarStable();break;
    case FE_KEY_PAD_BACK:
        if (!pSelectedCar) {
            RideInfo ride;
            stringTable=FEDatabase->GetPlayerCarStable(0);
            stringTable->BuildRideForPlayer(FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0),0,&ride);
            CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
        }
        if (FEDatabase->IsCarStableDirty() && IsMemcardEnabled)
            MemcardEnter(GetPackageName(),"MainMenu.fng",FE_CARD_OPERATION_SAVE_CAR_CHANGES,0,0,0,0);
        else cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        break;
    case FE_MSG_PAD_BUTTON5:
        stringTable=FEDatabase->GetPlayerCarStable(0);
        if (stringTable->GetCarRecordByHandle(static_cast<CarDatum*>(GetCurrentDatum())->Handle)->IsValid())
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button2,FE_TEXT_CONFIRM_REMOVE_CAR);
        break;
    case dialog_message_yes:
        {
            stringTable=FEDatabase->GetPlayerCarStable(0);
            unsigned int car=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
            FEDatabase->NotifyDeleteCar(car);
            stringTable->DeleteCustomCar(car);
            RefreshCarList();
            if (GetNumDatum()>1)
                pSelectedCar=stringTable->GetCarRecordByHandle(static_cast<CarDatum*>(GetCurrentDatum())->Handle);
            else pSelectedCar=0;
            RefreshHeader();
        }
        break;
    case FE_MSG_PAD_BUTTON0:
        if (pSelectedCar) {
            cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
            bGoToShowcase=true;
        }
        break;
    case FE_KEY_EXIT_COMPLETE:
        if (bGoToShowcase) {
            Showcase::FromArgs=0;
            Showcase::FromPackage=GetPackageName();
            cFEng::Get()->QueuePackageSwitch("Showcase.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(pSelectedCar)),0,false);
        }
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (tCarLoadTimer.IsSet()) {
            float CarLoadDelay=(RealTimer-tCarLoadTimer).GetSeconds();
            if (CarLoadDelay>=0.25f && pSelectedCar) {
                RideInfo ride;
                unsigned int resourceHandle=pSelectedCar->Handle;
                FEDatabase->GetPlayerCarStable(0)->BuildRideForPlayer(resourceHandle,0,&ride);
                CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
                tCarLoadTimer.UnSet();
            }
        }
        break;
    }
}

eMenuSoundTriggers MyCarsManager::NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe)
{
    ArrayScrollerMenu::NotifySoundMessage(message,maybe);
    return message==FE_MSG_DISMISS_DIALOG ? static_cast<eMenuSoundTriggers>(5) : maybe;
}
