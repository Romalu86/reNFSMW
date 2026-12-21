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
// Exact original CPP-local interfaces, repeated for these static consumers.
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
    Showcase(ScreenConstructorData*);~Showcase() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static const char* FromPackage;
    static unsigned int FromArgs,FromIndex,FromCarHandle,BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;FEImage* pTagImg;uiRepSheetRivalStreamer RivalStreamer;
};

void CarDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if (msg!=0x0C407210u && msg!=0x406415E3u) return;
    if (Handle==0xFFFFFFFFu) {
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
        if (fe_car->IsValid() && fe_car->MatchesFilter(0xF0004)) {
            AddDatum(::new ("CarDatum", 0) CarDatum(fe_car->GetManuLogoHash(),fe_car->GetNameHash(),fe_car->Handle));
            if (FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0)==fe_car->Handle)
                start_index=added;
            ++added;
        }
    }
    if (CanAddMoreCars())
        AddDatum(::new ("CarDatum", 0) CarDatum(0x91D3A6BAu,0x29AE0714u,0xFFFFFFFFu));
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
    SetDescLabel(0xB271B295u);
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
        FEngSetTextureHash(FEngFindImage(currentPackageName,static_cast<int>(0xB05DD708u)),stringTable->GetCarRecordByHandle(handle)->GetLogoHash());
    }
    if (static_cast<CarDatum*>(GetCurrentDatum())->Handle==0xFFFFFFFFu) {
        FEngSetLanguageHash(GetPackageName(),0xBFA25765u,0xC2598BD8u);
        cFEng::Get()->QueuePackageMessage(0x42EA22DDu,GetPackageName(),0);
    } else {
        FEngSetLanguageHash(GetPackageName(),0xBFA25765u,0xC9847935u);
        cFEng::Get()->QueuePackageMessage(0x06D41CCCu,GetPackageName(),0);
        for (int entryIndex=0;entryIndex<11;++entryIndex) {
            handle=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(entryIndex))->SetSelectedCar(handle,0);
        }
    }
    FEPrintf(GetPackageName(),static_cast<int>(0x6F25A248u),"%d",GetCurrentDatumNum()+1);
    FEPrintf(GetPackageName(),static_cast<int>(0xB2037BDCu),"%d",GetNumDatum());
    UpdateSliders();
    UpdateCar();
}

void MyCarsManager::UpdateSliders()
{
    unsigned int handle=static_cast<CarDatum*>(GetCurrentDatum())->Handle;
    if (handle==0xFFFFFFFFu) return;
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
    if (pSelectedCar?pSelectedCar->Handle==handle:handle==0xFFFFFFFFu) return;
    GarageMainScreen::GetInstance()->DisableCarRendering();
    if (handle==0xFFFFFFFFu) {
        cFEng::Get()->QueuePackageMessage(0x913FA282u,0,0);
        pSelectedCar=0;
        CarViewer::CancelCarLoad(eCARVIEWER_PLAYER1_CAR);
    } else {
        cFEng::Get()->QueuePackageMessage(0xA05A328Eu,0,0);
        pSelectedCar=stable->GetCarRecordByHandle(handle);
    }
    tCarLoadTimer=RealTimer;
}

void MyCarsManager::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    FEPlayerCarDB* stringTable;
    switch (msg) {
    case 0x35F8620Bu: FEDatabase->BackupCarStable();break;
    case 0x911AB364u:
        if (!pSelectedCar) {
            RideInfo ride;
            stringTable=FEDatabase->GetPlayerCarStable(0);
            stringTable->BuildRideForPlayer(FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0),0,&ride);
            CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
        }
        if (FEDatabase->IsCarStableDirty() && IsMemcardEnabled)
            MemcardEnter(GetPackageName(),"MainMenu.fng",0x002000B3u,0,0,0,0);
        else cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        break;
    case 0xC519BFC4u:
        stringTable=FEDatabase->GetPlayerCarStable(0);
        if (stringTable->GetCarRecordByHandle(static_cast<CarDatum*>(GetCurrentDatum())->Handle)->IsValid())
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,0x70E01038u,0x417B25E4u,
                0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,0x4F68196Eu);
        break;
    case 0xD05FC3A3u:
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
    case 0xC519BFBFu:
        if (pSelectedCar) {
            cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);
            bGoToShowcase=true;
        }
        break;
    case 0xE1FDE1D1u:
        if (bGoToShowcase) {
            Showcase::FromArgs=0;
            Showcase::FromPackage=GetPackageName();
            cFEng::Get()->QueuePackageSwitch("Showcase.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(pSelectedCar)),0,false);
        }
        break;
    case 0xC98356BAu:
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




// Whole original007A7410. The base result is intentionally ignored; its
// selection-change flag is consumed before the local message sound is chosen.
eMenuSoundTriggers MyCarsManager::NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe)
{
    ArrayScrollerMenu::NotifySoundMessage(message,maybe);
    return message==0x480C9A58u ? static_cast<eMenuSoundTriggers>(5) : maybe;
}
