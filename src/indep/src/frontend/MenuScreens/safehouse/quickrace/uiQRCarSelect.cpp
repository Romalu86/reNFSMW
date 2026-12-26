#include "../../../../Identifiers/FrontEndFlags.hpp"
#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Gameplay.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "uiQRCarSelect.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../../../FEManager.hpp"
#include "../../../FEPackageManager.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
#include <cstdarg>
#include <cstdint>
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../RaceStarter.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../career/uiRepSheetRivalStreamer.hpp"
#include "../../../../online/LobbyUsers.hpp"
int FEngMapJoyParamToJoyport(int feng_param);
char* GetLocalizedString(unsigned int string_label);
extern const char* const gOnlineMainMenu;

class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData* sd); ~Showcase() ;
    void NotificationMessage(unsigned int message, FEObject* pObj, unsigned int param1, unsigned int param2) ;
    static const char* FromPackage;
    static unsigned int FromArgs, FromIndex, FromCarHandle, BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;
    FEImage* pTagImg;
    uiRepSheetRivalStreamer RivalStreamer;
};
enum eLanguages;
eLanguages GetCurrentLanguage();
int CheatBustedCount;
int CheatMaxBusted;
bool CheatImpounded;
bool CheatReleasable;
int GetMikeMannBuild();
struct feDialogConfig;
class feDialogScreen;
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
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

QRCarSelectBustedManager::QRCarSelectBustedManager(const char* pkg_name, int flags)
    : WorkingCareerRecord(0), WorkingCarRecord(0), Flags(static_cast<eBustedAnimationTypes>(flags)),
      ImpoundStampHash(0), ParentPkg(pkg_name), bWantsImpound(false)
{}

QRCarSelectBustedManager::~QRCarSelectBustedManager()
{
    if (ImpoundStampHash != 0)
    {
        unsigned int hash = ImpoundStampHash;
        eUnloadStreamingTexture(&hash, 1);
        ImpoundStampHash = 0;
    }
}

bool QRCarSelectBustedManager::IsImpoundInfoVisible()
{
    return (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAREER) != 0 &&
           (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) == 0;
}

bool QRCarSelectBustedManager::ShowImpoundedTexture()
{
    return WorkingCareerRecord->TheImpoundData.IsImpounded();
}

void QRCarSelectBustedManager::TextureLoadedCallback()
{
    if (ShowImpoundedTexture())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_IMPOUND_STAMP), ImpoundStampHash);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_IMPOUND_STAMP_SHADOW), ImpoundStampHash);
        if (ShowImpoundedAnimation())
        {
            FEngSetScript(GetPackageName(), FE_KEY_IMPOUND_ANIMATION, FE_KEY_ANIMATE, true);
            Flags = BUSTED_ANIM_NOTHING;
        }
        else FEngSetScript(GetPackageName(), FE_KEY_IMPOUND_ANIMATION, FE_KEY_NORMAL, true);
    }
    else FEngSetScript(GetPackageName(), FE_KEY_IMPOUND_ANIMATION, FE_KEY_HIDE, true);
}

void QRCarSelectBustedManager::LoadImpoundTexture()
{
    switch (static_cast<int>(GetCurrentLanguage()))
    {
    case 1: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_FRENCH; break;
    case 2: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_GERMAN; break;
    case 3: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_ITALIAN; break;
    case 4: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_SPANISH; break;
    case 5: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_DUTCH; break;
    case 6: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_SWEDISH; break;
    case 7: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_DANISH; break;
    case 8: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_KOREAN; break;
    case 9: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_CHINESE; break;
    case 10: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_JAPANESE; break;
    case 11: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_THAI; break;
    case 12: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_POLISH; break;
    case 13: ImpoundStampHash=FE_TEXTURE_IMPOUNDED_FINNISH; break;
    default: ImpoundStampHash=FE_KEY_IMPOUND_STAMP; break;
    }
    unsigned int hash = ImpoundStampHash;
    eLoadStreamingTexture(&hash, 1, TextureLoadedCallbackAccessor, reinterpret_cast<unsigned int>(this), 0);
}

void QRCarSelectBustedManager::SetSelectedCar(FECarRecord* record)
{
    WorkingCarRecord = record;
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
    WorkingCareerRecord = cars->GetCareerRecordByHandle(WorkingCarRecord->CareerHandle);
    if (CheatImpounded)
    {
        WorkingCareerRecord->TheImpoundData.MaxBusted = static_cast<unsigned char>(CheatMaxBusted);
        WorkingCareerRecord->TheImpoundData.TimesBusted = static_cast<signed char>(CheatMaxBusted);
        WorkingCareerRecord->TheImpoundData.BecomeImpounded(FEImpoundData::IMPOUND_REASON_STRIKE_LIMIT_REACHED);
        Flags = BUSTED_ANIM_SHOW_IMPOUNDED;
    }
    else if (CheatBustedCount)
    {
        WorkingCareerRecord->TheImpoundData.TimesBusted = static_cast<signed char>(CheatBustedCount);
        WorkingCareerRecord->TheImpoundData.MaxBusted = static_cast<unsigned char>(CheatMaxBusted);
        Flags = BUSTED_ANIM_SHOW_STRIKE;
    }
    if (CheatReleasable)
        while (!WorkingCareerRecord->TheImpoundData.NotifyWin()) {}
    RefreshHeader();
}

bool QRCarSelectBustedManager::CalcGameOver()
{
    bool result=false;
    if (FEDatabase->GetPlayerCarStable(0)->GetNumAvailableCareerCars() < 1 &&
        TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0) <= 0)
        result=true;
    return result;
}

void QRCarSelectBustedManager::MaybeReleaseCar()
{
    FECareerRecord* career = FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(WorkingCarRecord->CareerHandle);
    float cost = static_cast<float>(WorkingCarRecord->GetReleaseFromImpoundCost());
    int cash = FEDatabase->GetCareerSettings()->GetCash();
    bool marker = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0) > 0;
    if (career->TheImpoundData.IsReleasable() && cash >= static_cast<int>(cost))
    {
        if (marker)
            DialogInterface::ShowThreeButtons(GetPackageName(), "", dialog_confirmation, FE_TEXT_USE_MARKER, FE_TEXT_USE_CASH, text_hash_cancel,
                FE_CAR_SELECT_PRIMARY_RELEASE_OPTION, FE_CAR_SELECT_SECONDARY_RELEASE_OPTION, FE_CAR_SELECT_CANCEL_RELEASE, FE_CAR_SELECT_CANCEL_RELEASE, first_dialog_button2, FE_TEXT_IMPOUND_RELEASE_HELP, static_cast<int>(cost));
        else
            DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, text_hash_ok, text_hash_cancel,
                FE_CAR_SELECT_SECONDARY_RELEASE_OPTION, FE_CAR_SELECT_CANCEL_RELEASE, first_dialog_button1, FE_TEXT_CONFIRM_IMPOUND_PAYMENT, static_cast<int>(cost));
    }
    else if (marker)
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, text_hash_ok, text_hash_cancel,
            FE_CAR_SELECT_PRIMARY_RELEASE_OPTION, FE_CAR_SELECT_CANCEL_RELEASE, first_dialog_button1, FE_TEXT_CONFIRM_IMPOUND_RELEASE, static_cast<int>(cost));
    else
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok, FE_CAR_SELECT_CANCEL_RELEASE, FE_TEXT_INSUFFICIENT_IMPOUND_FUNDS);
}

void QRCarSelectBustedManager::NotificationMessage(unsigned int message, FEObject* object , unsigned int param1 , unsigned int param2 )
{
    switch (message)
    {
    case FE_CAR_SELECT_USE_IMPOUND_MARKER:
        TheFEMarkerManager.UtilizeMarker(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0);
        WorkingCareerRecord->TheImpoundData.AddMaxBusted();
        RefreshHeader();
        break;
    case FE_CAR_SELECT_SECONDARY_RELEASE_OPTION:
        WorkingCareerRecord->TheImpoundData.NotifyPlayerPaidToRelease();
        WorkingCareerRecord->SetVehicleHeat(0.0f);
        FEDatabase->GetCareerSettings()->SpendCash(static_cast<int>(static_cast<double>(WorkingCarRecord->GetReleaseFromImpoundCost())));
        RefreshHeader();
        break;
    case FE_CAR_SELECT_PRIMARY_RELEASE_OPTION:
        WorkingCareerRecord->TheImpoundData.NotifyPlayerUsedMarkerToRelease();
        WorkingCareerRecord->SetVehicleHeat(0.0f);
        TheFEMarkerManager.UtilizeMarker(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0);
        RefreshHeader();
        break;
    case FE_MSG_FEMSG_IMPOUNDED:
        if (CalcGameOver())
        {
            FEDatabase->GetCareerSettings()->SpecialFlags |= CS_GAME_OVER_UINT;
            DialogInterface::ShowOneButton(GetPackageName(), "GameOver.fng", dialog_alert, text_hash_ok, FE_CAR_SELECT_GAME_OVER_PROMPT, FE_KEY_GAME_OVER);
        }
        break;
    case FE_CAR_SELECT_GAME_OVER_PROMPT:
        FEManager::Get()->SetGarageType(GARAGETYPE_MAIN_FE);
        FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER);
        FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER);
        cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
        break;
    }

}

void QRCarSelectBustedManager::RefreshHeader()
{
    if (!IsImpoundInfoVisible()) return;
    if (ShowImpoundedTexture())
    {
        if (GetTextureInfo(ImpoundStampHash, 0, 0))
        {
            FEngSetScript(GetPackageName(), FE_KEY_IMPOUND_ANIMATION, FE_KEY_NORMAL, true);
            FEngSetScript(GetPackageName(), FE_CAR_SELECT_SELECTION_PANEL, FE_KEY_APPEAR, true);
            FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_IMPOUND_STAMP), ImpoundStampHash);
            FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_IMPOUND_STAMP_SHADOW), ImpoundStampHash);
        }
        float cost = static_cast<float>(WorkingCarRecord->GetReleaseFromImpoundCost());
        int cash = FEDatabase->GetCareerSettings()->GetCash();
        bool marker = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0) > 0;
        if (WorkingCareerRecord->TheImpoundData.IsReleasable() && cash >= static_cast<int>(cost))
            FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_CART_ACTION, FE_TEXT_RELEASE);
        else if (marker) FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_CART_ACTION, FE_TEXT_USE_MARKER);
        else FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_CART_ACTION, FE_TEXT_ACCEPT);
    }
    else
    {
        FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_CART_ACTION, FE_TEXT_ACCEPT);
        FEngSetScript(GetPackageName(), FE_CAR_SELECT_SELECTION_PANEL, FE_KEY_HIDE, true);
    }
    if (WorkingCareerRecord->TheImpoundData.TimesBusted >= 0)
    {
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CAR_SELECT_SELECTION_DETAILS));
        int position = 1;
        unsigned int script4 = FE_KEY_HIDE, script5 = FE_KEY_HIDE;
        switch (WorkingCareerRecord->TheImpoundData.MaxBusted)
        {
        case 4: position=2; script4=FE_KEY_SHOW; break;
        case 5: position=3; script4=FE_KEY_SHOW; script5=FE_KEY_SHOW; break;
        }
        FEngSetScript(GetPackageName(), FE_CAR_SELECT_STATS_PRIMARY, script4, true);
        FEngSetScript(GetPackageName(), FE_CAR_SELECT_STATS_SECONDARY, script5, true);
        FEngSetScript(GetPackageName(), FE_CAR_SELECT_FIRST_POSITION, FEngHashString("POS%d", position), true);
        FEngSetScript(GetPackageName(), FE_CAR_SELECT_SECOND_POSITION, FEngHashString("POS%d", position), true);
        if (ShowNewStrikeAnimation())
        {
            FEngSetScript(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", WorkingCareerRecord->TheImpoundData.TimesBusted), FE_KEY_ANIMATE, true);
            Flags = BUSTED_ANIM_NOTHING;
        }
        for (int n=1; n<=WorkingCareerRecord->TheImpoundData.MaxBusted; ++n)
        {
            if (n <= WorkingCareerRecord->TheImpoundData.TimesBusted)
            {
                if (!FEngIsScriptSet(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", n), FE_KEY_ANIMATE))
                    FEngSetScript(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", n), FE_KEY_SHOW, true);
            }
            else FEngSetScript(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", n), FE_KEY_HIDE, true);
        }
    }
    else if (WorkingCareerRecord->TheImpoundData.IsReleasable() || WorkingCareerRecord->TheImpoundData.IsImpounded())
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CAR_SELECT_SELECTION_DETAILS));
    else
    {
        FEngSetScript(GetPackageName(), FE_KEY_IMPOUND_ANIMATION, FE_KEY_HIDE, true);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CAR_SELECT_SELECTION_DETAILS));
        FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_CART_ACTION, FE_TEXT_ACCEPT);
    }
}

UIQRCarSelect::~UIQRCarSelect() {}

bool UIQRCarSelect::IsCarImpounded(unsigned int handle)
{
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
    FECarRecord* car = cars->GetCarRecordByHandle(handle);
    FECareerRecord* career = cars->GetCareerRecordByHandle(car->CareerHandle);
    if (!career) return false;
    return career->TheImpoundData.IsImpounded();
}

int UIQRCarSelect::GetFilterType()
{
    switch (static_cast<unsigned short>(filter))
    {
    case 1: return LIST_STOCK;
    case 2: return LIST_CAREER;
    case 4: return LIST_QUICK_RACE;
    case 8: return LIST_BONUS;
    case 16: return LIST_PRESET;
    case 32: return LIST_DEBUG;
    default: return LIST_STOCK;
    }
}

FECarRecord* UIQRCarSelect::GetSelectedCarRecord()
{
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(iPlayerNum);
    return cars->GetCarRecordByHandle(pSelectedCar->mHandle);
}

void UIQRCarSelect::InitStatsSliders()
{
    TheHeatMeter.Init(GetPackageName(), "", 1.0f, 5.0f, 1.0f, 1.0f);
    AccelerationSlider.Init(GetPackageName(), "ACCELERATION", 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 160.0f);
    TopSpeedSlider.Init(GetPackageName(), "TOPSPEED", 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 160.0f);
    HandlingSlider.Init(GetPackageName(), "HANDLING", 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 160.0f);
}

void UIQRCarSelect::UpdateSliders()
{
    Physics::Info::Performance performance, current;
    if (pSelectedCar)
    {
        FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(iPlayerNum);
        if (cars)
        {
            FECarRecord* car = cars->GetCarRecordByHandle(pSelectedCar->mHandle);
            if (car)
            {
                Attrib::Gen::pvehicle vehicle(car->VehicleKey, 0, 0);
                if (car->IsCustomized())
                    cars->GetCustomizationRecordByHandle(car->Customization)->WriteRecordIntoPhysics(vehicle);
                Physics::Info::EstimatePerformance(vehicle, performance);
            }
            if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAREER)
                car = cars->GetCarRecordByHandle(originalCar);
            if (car)
            {
                Attrib::Gen::pvehicle vehicle(car->VehicleKey, 0, 0);
                if (car->IsCustomized())
                    cars->GetCustomizationRecordByHandle(car->Customization)->WriteRecordIntoPhysics(vehicle);
                Physics::Info::EstimatePerformance(vehicle, current);
            }
        }
    }
    if (FEDatabase->IsDDay()) current = performance;
    AccelerationSlider.SetValue(performance.Acceleration);
    AccelerationSlider.SetPreviewValue(current.Acceleration);
    AccelerationSlider.Draw();
    TopSpeedSlider.SetValue(performance.TopSpeed);
    TopSpeedSlider.SetPreviewValue(current.TopSpeed);
    TopSpeedSlider.Draw();
    HandlingSlider.SetValue(performance.Handling);
    HandlingSlider.SetPreviewValue(current.Handling);
    HandlingSlider.Draw();
}

void UIQRCarSelect::ChooseTransmission()
{
    eDialogFirstButtons first = first_dialog_button1;
    if (!FEDatabase->GetPlayerSettings(iPlayerNum)->Transmission) first=first_dialog_button2;
    DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, FE_KEY_COMMON_MANUAL, FE_KEY_COMMON_AUTO,
        FE_KEY_TRANSMISSION_MANUAL, FE_CAR_SELECT_TRANSMISSION, dialog_message_no, first, FE_KEY_COMMON_TRANSMISSION);
}

void UIQRCarSelect::ClearCarList()
{
    FilteredCarsList.DeleteAllElements();
}

void UIQRCarSelect::ScrollLists(eScrollDir direction)
{
    if ((FEDatabase->GetGameMode() & eFE_GAME_MODE_CAREER) || FEDatabase->IsCustomizeMode()) return;
    unsigned int region = static_cast<unsigned int>(filter) & FE_CAR_FILTER_REGION_MASK;
    unsigned int list = static_cast<unsigned int>(filter) & FE_CAR_FILTER_LIST_MASK;
    if (GetMikeMannBuild() == 2)
    {
        if (list == 1) list = 4;
        else if (list == 4) list = 16;
        else if (list == 16) list = 1;
    }
    else if (direction == eSD_PREV) list = list == 1 ? 8 : list >> 1;
    else if (direction == eSD_NEXT) list = list == 8 ? 1 : list << 1;
    filter = static_cast<int>(list | region);
    RefreshCarList();
    RefreshHeader();
}

bool IsValidMikeMannCar(FECarRecord* fe_car, unsigned int filter)
{
    if (GetMikeMannBuild() == 1) return static_cast<int>(fe_car->GetType()) != 63;
    if (GetMikeMannBuild() == 2)
    {
        if ((filter & FE_CAR_FILTER_LIST_MASK) == 1)
        {
            switch (static_cast<int>(fe_car->GetType()))
            {
            case 5: case 12: case 22: case 63: case 67: case 74: return true;
            default: return false;
            }
        }
        if ((filter & FE_CAR_FILTER_LIST_MASK) == 16) return fe_car->Handle == bStringHash("M3GTRCAREERSTART");
    }
    return true;
}

#include "../FEPkg_GarageMain.hpp"

void UIQRCarSelect::SetSelectedCar(SelectableCar* newCar, int player_num)
{
    pSelectedCar = newCar;
    if (TheBustedManager.IsImpoundInfoVisible() && newCar)
        TheBustedManager.SetSelectedCar(GetSelectedCarRecord());
    if (newCar)
    {
        ListHandles[GetFilterType()] = newCar->mHandle;
        GarageMainScreen::GetInstance()->DisableCarRendering();
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_HIDE_CAR, 0, 0);
        cFEng::Get()->QueuePackageMessage(FE_CAR_SELECT_SELECTION_ACCEPTED, GetPackageName(), 0);
        bLoadingBarActive = true;
        if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAREER)
        {
            if (!(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
                FEDatabase->GetCareerSettings()->SetCurrentCar(newCar->mHandle);
        }
        else if (!FEDatabase->IsCustomizeMode())
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(newCar->mHandle, player_num);
        tLastEventTimer = RealTimer;
    }
}

#include "../../../../generated/attribsys/classes/frontend.h"

#pragma bss_seg(push, ".bss$W83")
int gQRSortPlayer;
#pragma bss_seg(pop)
extern int g_MaximumMaximumTimesBusted;
bool CheatCanAddImpoundBox;
bool CheatReleaseFromImpoundMarker;

int SortCarsByUnlock(SelectableCar* before, SelectableCar* after)
{
    FEPlayerCarDB* stable = FEDatabase->GetPlayerCarStable(gQRSortPlayer);
    Attrib::Gen::frontend before_fe(stable->GetCarRecordByHandle(before->mHandle)->FEKey, 0, 0);
    Attrib::Gen::frontend after_fe(stable->GetCarRecordByHandle(after->mHandle)->FEKey, 0, 0);
    int before_num = before_fe.UnlockedAt();
    int after_num = after_fe.UnlockedAt();
    return before_num > after_num;
}

void QRCarSelectBustedManager::MaybeAddImpoundBox()
{
    bool can_add_impound_box = WorkingCareerRecord->TheImpoundData.CanAddMaxBusted() &&
        TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0) > 0;
    if (can_add_impound_box || CheatCanAddImpoundBox)
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, text_hash_ok, text_hash_cancel,
            FE_CAR_SELECT_USE_IMPOUND_MARKER, dialog_message_cancelled, first_dialog_button2, FE_TEXT_CONFIRM_EXTRA_IMPOUND_STRIKE);
    else if (WorkingCareerRecord->TheImpoundData.MaxBusted >= g_MaximumMaximumTimesBusted)
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_info, text_hash_ok, dialog_message_cancelled, FE_TEXT_CAR_STRIKE_LIMIT);
}

UIQRCarSelect::UIQRCarSelect(ScreenConstructorData* sd)
    : MenuScreen(sd), FilteredCarsList(), tLastEventTimer(), pManuLogo(0), pCarBadge(0),
      pCarName(0), pCarNameShadow(0), pFilter(0), originalCar(FE_CAR_INVALID_HANDLE),
      TheBustedManager(GetPackageName(), (static_cast<unsigned int>(sd->Arg) >> 8) & FE_CAR_SELECT_BUSTED_FLAGS_MASK), TheHeatMeter(),
      AccelerationSlider(), TopSpeedSlider(), HandlingSlider(), bLoadingBarActive(false), bShowcaseMode(false),
      iPlayerNum(sd->Arg & FE_CAR_SELECT_PLAYER_MASK), filter(0), iPrevButtonMsg(0)
{
    tLastEventTimer.ResetLow();
    pManuLogo = FEngFindImage(GetPackageName(), FE_KEY_QUICK_RACE_LOGO_INT);
    pCarBadge = FEngFindImage(GetPackageName(), FE_CUSTOM_CAR_BADGE_NATIVE);
    pCarName = FEngFindString(GetPackageName(), FE_KEY_CARNAME_NATIVE);
    pCarNameShadow = FEngFindString(GetPackageName(), FE_CAR_SELECT_CAR_NAME_SHADOW);
    pFilter = FEngFindString(GetPackageName(), FE_KEY_FILTER);
    if (FEDatabase->IsSplitScreenMode())
    {
        if (iPlayerNum == 0)
        {
            gQRSortPlayer = 0;
            FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_FIRST_PLAYER_LABEL, GAMEPLAY_SYMBOL_COMMON_PLAYER1);
            FEDatabase->DeleteMultiplayerProfile(1);
        }
        else
        {
            gQRSortPlayer = 1;
            FEDatabase->CreateMultiplayerProfile(1);
            FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_FIRST_PLAYER_LABEL, GAMEPLAY_SYMBOL_COMMON_PLAYER2);
        }
    }
    else gQRSortPlayer = 0;
    if (!(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
    {
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_CASH_TEXT);
        FEngSetInvisible(GetPackageName(), FE_KEY_CASH_DATA);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_COST_TEXT);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_PURCHASE_BUTTON);
    }
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_REPUTATION);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_GROUP);
    }
    if (TheBustedManager.IsImpoundInfoVisible()) TheBustedManager.LoadImpoundTexture();
    InitStatsSliders();
    SetAsGarageScreen();
    Setup();
    if (!FEDatabase->IsCareerMode() || !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
        GarageMainScreen::GetInstance()->CancelCameraPush();
}

bool QRCarSelectBustedManager::bPlayerJustGotBusted=false;

#include "../../../MemoryCard/MemoryCard.hpp"
#include <new>

static unsigned int PendingCarSelectionHandle = FE_CAR_INVALID_HANDLE;

void UIQRCarSelect::ScrollCars(eScrollDir direction)
{
    if (!pSelectedCar) return;
    SelectableCar* previous = pSelectedCar;
    SelectableCar* next = previous->GetPrev();
    if (next == FilteredCarsList.EndOfList()) next = FilteredCarsList.GetTail();
    if (direction == eSD_NEXT)
    {
        next = previous->GetNext();
        if (next == FilteredCarsList.EndOfList()) next = FilteredCarsList.GetHead();
    }
    if (next != previous)
    {
        SetSelectedCar(next, iPlayerNum);
        RefreshHeader();
    }
}

void UIQRCarSelect::Setup()
{
    unsigned int mode = FEDatabase->GetGameMode();
    unsigned int message = 0;
    if (mode & eFE_GAME_MODE_CAR_LOT)
        message = FEDatabase->GetCareerSettings()->CurrentBin > 15 ? FE_KEY_FIRST_TIME : FE_KEY_CARLOT;
    else if (mode & eFE_GAME_MODE_QUICK_RACE)
        message = FEDatabase->iNumPlayers == 2 ? FE_CAR_SELECT_TWO_PLAYER_MODE : FE_KEY_QUICKRACE;
    else if (mode & (eFE_GAME_MODE_ONLINE | eFE_GAME_MODE_LAN))
        message = FE_KEY_ONLINE;
    else if (mode & eFE_GAME_MODE_CUSTOMIZE)
        message = FE_KEY_CUSTOMIZE;
    else if (mode & eFE_GAME_MODE_CAREER)
        message = FE_KEY_CAREER;
    if (message) cFEng::Get()->QueuePackageMessage(message, GetPackageName(), 0);
    FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_CAR_DETAILS);
    if (FEDatabase->IsCareerMode())
    {
        originalCar = FEDatabase->GetCareerSettings()->CurrentCar;
        if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT)
        {
            filter = FE_KEY_QUICK_RACE_CAR_FILTER;
            if (!(FEDatabase->GetCareerSettings()->SpecialFlags & 2))
            {
                cFEng::Get()->QueuePackageMessage(FEHashUpper("DISABLE_INPUTS"), GetPackageName(), 0);
                MemoryCard::GetInstance()->StartListingOldSaveFiles();
            }
        }
        else filter = FE_CAR_CAREER_FILTER;
    }
    else
    {
        originalCar = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(iPlayerNum);
        if (!FEDatabase->IsCustomizeMode() && originalCar != FE_CAR_INTRO_HANDLE &&
            originalCar != FEHashUpper("M3GTRCAREERSTART"))
        {
            FECarRecord* car = FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCarRecordByHandle(originalCar);
            filter = car ? static_cast<int>((car->FilterBits & FE_CAR_FILTER_ALL_LISTS) | FE_CAR_FILTER_REGION_ALL) : FE_KEY_QUICK_RACE_CAR_FILTER;
        }
        else filter = FE_KEY_QUICK_RACE_CAR_FILTER;
    }
    for (int list = 0; list < NUM_LISTS; ++list) ListHandles[list] = FE_CAR_INVALID_HANDLE;
    RefreshCarList();
    RefreshHeader();
}

void UIQRCarSelect::SetupForPlayer(int player)
{
    SelectableCar* selected = 0;
    for (SelectableCar* car = FilteredCarsList.GetHead(); car != FilteredCarsList.EndOfList(); car = car->GetNext())
    {
        bool match;
        if (PendingCarSelectionHandle != FE_CAR_INVALID_HANDLE)
            match = car->mHandle == PendingCarSelectionHandle;
        else
        {
            match = car->mHandle == ListHandles[GetFilterType()];
            if (!match)
            {
                if (FEDatabase->IsCareerMode()) match = car->mHandle == FEDatabase->GetCareerSettings()->CurrentCar;
                else match = car->mHandle == FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(iPlayerNum);
            }
        }
        if (match) { selected = car; break; }
    }
    if ((FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) && PendingCarSelectionHandle == FE_CAR_INVALID_HANDLE)
    {
        GarageMainScreen* garage = cFEng::Get()->IsPackagePushed("GarageMain.fng") ? GarageMainScreen::GetInstance() : 0;
        garage->CancelCarLoad();
        selected = FilteredCarsList.GetHead();
        originalCar = selected->mHandle;
    }
    PendingCarSelectionHandle = FE_CAR_INVALID_HANDLE;
    if (!selected && !FilteredCarsList.IsEmpty()) selected = FilteredCarsList.GetHead();
    SetSelectedCar(selected, iPlayerNum);
    RefreshHeader();
}

void UIQRCarSelect::RefreshCarList()
{
    ClearCarList();
    struct CarList { static void Append(bTList<SelectableCar>& cars,unsigned int handle, bool locked) {
        void* memory = ::operator new[](sizeof(SelectableCar));
        SelectableCar* car = memory ? ::new (memory) SelectableCar(handle, locked) : 0;
        cars.AddTail(car);
    } };
    if (filter & 8)
    {
        const unsigned int handles[] = {
            FE_CAR_BLACKLIST15, FE_CAR_BLACKLIST14, FE_CAR_BLACKLIST13, FE_CAR_BLACKLIST12, FE_CAR_BLACKLIST11, FE_CAR_BLACKLIST10,
            FE_CAR_BLACKLIST9, FE_CAR_BLACKLIST8, FE_CAR_BLACKLIST7, FE_CAR_BLACKLIST6, FE_CAR_BLACKLIST5, FE_CAR_BLACKLIST4,
            FE_CAR_BLACKLIST3, FE_CAR_BLACKLIST2, FE_KEY_E3_DEMO_BMW, FE_CAR_BONUS_REWARD, FE_CAR_BMW_BONUS, FE_CAR_BONUS_CHALLENGE
        };
        for (unsigned int i=0;i<sizeof(handles)/sizeof(handles[0]);++i)
            CarList::Append(FilteredCarsList,handles[i], !UnlockSystem::IsCarUnlocked(static_cast<eUnlockFilters>(1), handles[i], iPlayerNum));
        if (UnlockSystem::IsCarUnlocked(static_cast<eUnlockFilters>(1), FE_KEY_CASTROLGT, iPlayerNum))
            CarList::Append(FilteredCarsList,FE_KEY_CASTROLGT, false);
        if (GetIsCollectorsEdition())
        {
            const unsigned int collectorHandles[] = { FE_CAR_COLLECTOR_SPECIALTY_H, FE_CAR_COLLECTOR_SPECIALTY_I, FE_CAR_COLLECTOR_SPECIALTY_A,
                FE_CAR_COLLECTOR_SPECIALTY_B, FE_CAR_COLLECTOR_SPECIALTY_C, FE_CAR_COLLECTOR_SPECIALTY_E, FE_CAR_COLLECTOR_SPECIALTY_J, FE_CAR_COLLECTOR_SPECIALTY_F, FE_CAR_COLLECTOR_SPECIALTY_G, FE_CAR_COLLECTOR_SPECIALTY_D };
            for (unsigned int i=0;i<sizeof(collectorHandles)/sizeof(collectorHandles[0]);++i) CarList::Append(FilteredCarsList,collectorHandles[i], false);
        }
        SetupForPlayer(iPlayerNum);
        return;
    }
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(iPlayerNum);
    eUnlockFilters unlockFilter = static_cast<eUnlockFilters>(1);
    if (FEDatabase->IsCareerMode()) unlockFilter = static_cast<eUnlockFilters>(2);
    else if (!FEDatabase->IsQuickRaceMode() && (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()))
        unlockFilter = static_cast<eUnlockFilters>(7);
    for (int index = 0; index < 200; ++index)
    {
        FECarRecord* car = cars->GetCarByIndex(index);
        if (car->Handle != FE_CAR_INVALID_HANDLE && car->MatchesFilter(filter))
        {
            bool unlocked = UnlockSystem::IsCarUnlocked(unlockFilter, car->Handle, iPlayerNum);
            if (!GetMikeMannBuild() || IsValidMikeMannCar(car, static_cast<unsigned int>(filter)))
                CarList::Append(FilteredCarsList,car->Handle, !unlocked);
        }
    }
    unsigned int kind = static_cast<unsigned short>(filter);
    if (kind == 1 || kind == 2 || kind == 8 || kind == 16) FilteredCarsList.Sort(SortCarsByUnlock);
    SetupForPlayer(iPlayerNum);
}

static unsigned int GetBonusCarUnlockMessage(const FECarRecord* car)
{
    unsigned int handle = car->Handle;
    if ((handle >= FE_CAR_BLACKLIST10 && handle <= FE_CAR_BLACKLIST15) ||
        (handle >= FE_CAR_BLACKLIST2 && handle <= FE_CAR_BLACKLIST9)) return FE_TEXT_UNLOCK_CAR_BY_DEFEATING_RIVAL;
    switch (handle)
    {
    case FE_KEY_E3_DEMO_BMW: return FE_TEXT_UNLOCK_CAR_BY_CAREER;
    case FE_CAR_BMW_BONUS: return FE_TEXT_UNLOCK_CAR_BY_FULL_COMPLETION;
    case FE_CAR_BONUS_CHALLENGE: return FE_TEXT_UNLOCK_CAR_BY_ALL_CHALLENGES;
    case FE_CAR_BONUS_REWARD: return FE_TEXT_UNLOCK_CAR_BY_EVENT68;
    default: return 0;
    }
}

static int GetBonusCarBlacklistNumber(const FECarRecord* car)
{
    unsigned int handle = car->Handle;
    if (handle >= FE_CAR_BLACKLIST2 && handle <= FE_CAR_BLACKLIST9) return static_cast<int>(handle - FE_CAR_BLACKLIST2) + 2;
    if (handle >= FE_CAR_BLACKLIST10 && handle <= FE_CAR_BLACKLIST15) return static_cast<int>(handle - FE_CAR_BLACKLIST10) + 10;
    return -1;
}

void UIQRCarSelect::RefreshHeader()
{
    UpdateSliders();
    unsigned int title = 0, icon = 0;
    switch (static_cast<unsigned short>(filter))
    {
    case 1: title = FE_TEXT_GAME_ROOM_SUB_MENUS_STOCK; icon = FE_TEXTURE_CARBUCKET_STOCKCARS; break;
    case 2: title = FE_TEXT_CAREER; icon = FE_TEXTURE_CARBUCKET_CAREERCARS; break;
    case 4: title = FE_TEXT_CARS; icon = FE_TEXTURE_CARBUCKET_CUSTOMIZECARS; break;
    case 8: title = FE_TEXT_BONUS; icon = FE_TEXTURE_CARBUCKET_BONUSCARS; break;
    case 16: title = FE_TEXT_PRESET; icon = FE_TEXTURE_MAIN_ICON_CAREER; break;
    case 32: title = FE_TEXT_DEBUG; icon = FE_TEXTURE_MAIN_ICON_CAREER; break;
    default: break;
    }
    if ((FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) || !FEDatabase->IsCareerMode())
    {
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_MARKER_GROUP);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_MARKER_DETAILS);
    }
    FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_MENU_TITLE, title);
    FEngSetTextureHash(FEngFindImage(GetPackageName(), static_cast<int>(FE_CAR_SELECT_PART_ICON)), icon);
    FEngSetScript(GetPackageName(), FE_CAR_SELECT_LOCKED_GROUP, FE_KEY_HIDE, true);
    if (!pSelectedCar || pSelectedCar->bLocked) FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_LOCK_INDICATION);
    if (!pSelectedCar)
    {
        FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_NO_CARS_LABEL, FE_TEXT_NO_CARS_LIST);
        cFEng::Get()->QueuePackageMessage(FE_CAR_SELECT_EMPTY_LIST, GetPackageName(), 0);
        FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_NO_CARS_HELP, filter & 4 ? FE_TEXT_ADD_CARS_FROM_MAIN_MENU : FE_TEXT_NO_CARS_LIST);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_REPUTATION);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_GROUP);
        CarViewer::CancelCarLoad(eCARVIEWER_PLAYER1_CAR);
        GarageMainScreen* garage = static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
        if (garage->RenderingCar) garage->RenderingCar->Visible = 0;
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_SHOW_CAR, GetPackageName(), 0);
        bLoadingBarActive = false;
        tLastEventTimer.UnSet();
        return;
    }
    if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
    {
        FEngSetVisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_REPUTATION);
        FEngSetVisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_GROUP);
    }
    FEngSetVisible(GetPackageName(), FE_CAR_SELECT_LOCK_INDICATION);
    cFEng::Get()->QueuePackageMessage(FE_CAR_SELECT_EXIT_LIST, GetPackageName(), 0);
    FEPrintf(GetPackageName(), FE_KEY_NUMBER_INT, "%d", FilteredCarsList.TraversebList(pSelectedCar));
    FEPrintf(GetPackageName(), static_cast<int>(FE_CUSTOM_MAXIMUM), "%d", FilteredCarsList.TraversebList(0));
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(iPlayerNum);
    if (pSelectedCar->bLocked)
    {
        FEngSetScript(GetPackageName(), FE_CAR_SELECT_LOCKED_GROUP, FE_KEY_SHOW, true);
        FECarRecord* car = cars->GetCarRecordByHandle(pSelectedCar->mHandle);
        if (car->MatchesFilter(FE_CAR_BONUS_FILTER_INT))
        {
            unsigned int message = GetBonusCarUnlockMessage(car);
            if (message == FE_TEXT_UNLOCK_CAR_BY_DEFEATING_RIVAL)
            {
                int number = GetBonusCarBlacklistNumber(car);
                char rival[128];
                FEngSNPrintf(rival, 128, "blacklist_rival_%02d_aka", number);
                const char* name = GetLocalizedString(FEHashUpper(rival));
                FEPrintf(GetPackageName(), FE_CAR_SELECT_NO_CARS_LABEL_INT, GetLocalizedString(FE_TEXT_UNLOCK_CAR_BY_DEFEATING_RIVAL), name, number);
            }
            else FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_NO_CARS_LABEL, message);
        }
        else
        {
            Attrib::Gen::frontend frontend(car->FEKey, 0, 0);
            int number = frontend.UnlockedAt() + 1;
            char rival[128];
            FEngSNPrintf(rival, 128, "blacklist_rival_%02d_aka", number);
            const char* name = GetLocalizedString(FEHashUpper(rival));
            FEPrintf(GetPackageName(), FE_CAR_SELECT_NO_CARS_LABEL_INT, GetLocalizedString(FE_TEXT_UNLOCK_CAR_BY_DEFEATING_RIVAL), name, number);
        }
    }
    FECarRecord* car = cars->GetCarRecordByHandle(pSelectedCar->mHandle);
    FEngSetInvisible(GetPackageName(), FE_KEY_CARNAME);
    FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_CAR_NAME_SHADOW_UINT);
    FEngSetTextureHash(pManuLogo, car->GetManuLogoHash());
    FEngSetTextureHash(pCarBadge, car->GetLogoHash());
    if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT)
    {
        FEPrintf(GetPackageName(), FE_KEY_CASH_DATA_INT, "%$d", FEDatabase->GetCareerSettings()->CurrentCash);
        FEPrintf(GetPackageName(), FE_CAR_SELECT_PURCHASE_BUTTON_INT, "%$d", car->GetCost());
        FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_EXIT_LABEL, FE_TEXT_EXIT);
        FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_CART_ACTION, FE_TEXT_BUY_CAR);
    }
    TheHeatMeter.SetVisibility(FEDatabase->IsCareerMode() && !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT));
    if (car->CareerHandle == FE_RECORD_INVALID_HANDLE)
    {
        TheHeatMeter.SetVisibility(false);
        return;
    }
    FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_MARKER_GROUP);
    FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_MARKER_DETAILS);
    FECareerRecord* career = cars->GetCareerRecordByHandle(car->CareerHandle);
    if (TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0) > 0 ||
        (CheatCanAddImpoundBox && career->TheImpoundData.ImpoundedState == 0))
    {
        int markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0);
        FEngSetVisible(GetPackageName(), FE_CAR_SELECT_MARKER_GROUP);
        FEPrintf(GetPackageName(), FE_KEY_JAIL_MARKER_COUNT, "%2d", markers);
        FEPrintf(GetPackageName(), static_cast<int>(FE_KEY_JAIL_MARKER_COUNT_SHADOW), "%2d", markers);
    }
    else FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_MARKER_GROUP);
    int state = career->TheImpoundData.ImpoundedState;
    if (state == 4)
    {
        FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_RELEASE_COST, FE_TEXT_RELEASE_COST);
        FEngSetLanguageHash(GetPackageName(), FE_RAP_SHEET_INFRACTIONS_TITLE, FE_TEXT_CASH);
        FEPrintf(GetPackageName(), FE_KEY_BOUNTY_DATA, "%$0.0f", static_cast<double>(car->GetReleaseFromImpoundCost()));
        FEPrintf(GetPackageName(), FE_CAR_SELECT_PLAYER_CASH, "%$d", FEDatabase->GetCareerSettings()->CurrentCash);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_REPUTATION);
    }
    else if (state != 0)
    {
        FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_RELEASE_COST, FE_TEXT_RELEASE_COST);
        FEngSetLanguageHash(GetPackageName(), FE_RAP_SHEET_INFRACTIONS_TITLE, FE_TEXT_CASH);
        FEngSetLanguageHash(GetPackageName(), FE_KEY_BOUNTY_DATA_UINT, FE_TEXT_PENDING);
        FEPrintf(GetPackageName(), FE_CAR_SELECT_PLAYER_CASH, "%$d", FEDatabase->GetCareerSettings()->CurrentCash);
        FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_REPUTATION);
        if (TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0) > 0 || CheatReleaseFromImpoundMarker)
        {
            int markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0);
            FEngSetVisible(GetPackageName(), FE_CAR_SELECT_MARKER_DETAILS);
            FEPrintf(GetPackageName(), static_cast<int>(FE_CAR_SELECT_AVAILABLE_MARKERS), "%2d", markers);
            FEPrintf(GetPackageName(), static_cast<int>(FE_CAR_SELECT_AVAILABLE_MARKERS_SHADOW), "%2d", markers);
            FEngSetInvisible(GetPackageName(), FE_CAR_SELECT_MARKER_GROUP);
        }
    }
    else
    {
        FEngSetLanguageHash(GetPackageName(), FE_CAR_SELECT_RELEASE_COST, FE_TEXT_QR_CAR_SELECT_BOUNTY);
        FEngSetLanguageHash(GetPackageName(), FE_RAP_SHEET_INFRACTIONS_TITLE, FE_TEXT_QR_CAR_SELECT_FINES_DUE);
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode()) FEngSetVisible(GetPackageName(), FE_CAR_SELECT_SHOWCASE_REPUTATION);
        FECareerRecord* current = cars->GetCareerRecordByHandle(car->CareerHandle);
        if (current)
        {
            FEPrintf(GetPackageName(), FE_KEY_BOUNTY_DATA, "%$d", current->GetBounty());
            FEPrintf(GetPackageName(), FE_CAR_SELECT_PLAYER_CASH, "%$d", current->GetInfractions(true).GetFineValue());
        }
    }
    TheHeatMeter.SetCurrent(career->GetVehicleHeat());
    TheHeatMeter.SetPreview(career->GetVehicleHeat());
    TheHeatMeter.Draw();
}

void UIQRCarSelect::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    unsigned int mode = FEDatabase->GetGameMode();
    if ((mode & eFE_GAME_MODE_CAREER) && !(mode & eFE_GAME_MODE_CAR_LOT))
        TheBustedManager.NotificationMessage(message, object, param1, param2);

    struct Selection { static void Queue(const char* name,unsigned int msg)
    { cFEng::Get()->QueuePackageMessage(msg, name, 0); }
    static void SwitchPackage(const char* package, int arg = 0, unsigned int mask = 0)
    { cFEng::Get()->QueuePackageSwitch(package, arg, mask, false); }
    static void StartRace(bool allowControllerError)
    {
        FEManager::Get()->AllowControllerError(allowControllerError);
        FEDatabase->DeleteMultiplayerProfile(1);
        RaceStarter::StartRace();
    }
    static void SecondPlayer()
    { SwitchPackage("PressStart.fng", 1, FE_MSG_ALL_PLAYERS_UINT); }
    static void BuildRide(int player, unsigned int handle)
    {
        RideInfo ride;
        FEDatabase->GetPlayerCarStable(player)->BuildRideForPlayer(handle, player, &ride);
        CarViewer::SetRideInfo(&ride, SET_RIDE_INFO_REASON_LOAD_CAR, eCARVIEWER_PLAYER1_CAR);
    }

    };
    switch (message)
    {
    case FE_CAR_SELECT_TRANSMISSION:
    case FE_KEY_TRANSMISSION_MANUAL:
        FEDatabase->SetPlayersJoystickPort(iPlayerNum, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
        FEDatabase->GetPlayerSettings(iPlayerNum)->Transmission = message == FE_KEY_TRANSMISSION_MANUAL ? 1 : 0;
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            LobbyUsers::Instance().UpdateCarName();
            Selection::SwitchPackage(gOnlineMainMenu);
        }
        else if (FEDatabase->IsSplitScreenMode() && iPlayerNum == 0) Selection::SecondPlayer();
        else Selection::StartRace(false);
        return;

    case FE_MSG_UPDATE_GARAGE_CAMERA:
        if (FEDatabase->IsCareerMode() && (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
            static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->UpdateCurrentCameraView(false);
        return;

    case dialog_message_cancel:
        if (FEDatabase->IsCareerMode()) Selection::SwitchPackage(GetPackageName(), iPlayerNum);
        else if (FEDatabase->IsQuickRaceMode() && !FEDatabase->IsSplitScreenMode())
            FEManager::Get()->AllowControllerError(false);
        return;

    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if (!pSelectedCar || pSelectedCar->bLocked ||
            (RealTimer - tLastEventTimer).GetSeconds() < 0.25f) return;
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(1))->SetSelectedCar(pSelectedCar->mHandle, 0);
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(0))->SetSelectedCar(pSelectedCar->mHandle, 0);
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(2))->SetSelectedCar(pSelectedCar->mHandle, 0);
            iPrevButtonMsg = FE_MSG_PAD_ACCEPT;
            ChooseTransmission();
            return;
        }
        if (FEDatabase->IsCareerMode())
        {
            if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT)
            {
                if (MemoryCard::GetInstance()->m_bListingOldSaveFiles) return;
                unsigned int cash = FEDatabase->GetCareerSettings()->CurrentCash;
                if (GetSelectedCarRecord()->GetCost() > cash)
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                        text_hash_ok, dialog_message_no, FE_TEXT_NOT_ENOUGH_CASH_BUY_CAR);
                else if (FEDatabase->GetPlayerCarStable(iPlayerNum)->GetNumCareerCars() >= 10)
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                        text_hash_ok, dialog_message_no, FE_TEXT_GARAGE_FULL);
                else if (FEDatabase->GetCareerSettings()->CurrentBin > 15)
                    DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert,
                        FE_KEY_COMMON_YES, FE_KEY_COMMON_NO, dialog_message_yes, dialog_message_no, dialog_message_no,
                        first_dialog_button2, FE_TEXT_CONFIRM_BUY_CAR);
                else
                    DialogInterface::ShowThreeButtons(GetPackageName(), "", dialog_alert,
                        FE_TEXT_DRIVE_NOW, FE_TEXT_DELIVER, text_hash_cancel, dialog_message_yes, FE_KEY_DIALOG_MESSAGE_DELIVER,
                        dialog_message_no, dialog_message_no, first_dialog_button3, FE_TEXT_CHOOSE_CAR_DELIVERY);
                return;
            }
            FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
            FECarRecord* car = cars->GetCarRecordByHandle(pSelectedCar->mHandle);
            FECareerRecord* career = cars->GetCareerRecordByHandle(car->CareerHandle);
            if (career->TheImpoundData.ImpoundedState != 0)
            {
                TheBustedManager.MaybeReleaseCar();
                return;
            }
        }
        else if (!FEDatabase->IsCustomizeMode())
        {
            if (FEDatabase->RaceMode != static_cast<GRace::Type>(2) &&
                FEDatabase->GetPlayerSettings(iPlayerNum)->TransmissionPromptOn)
            {
                ChooseTransmission();
                return;
            }
            FEDatabase->SetPlayersJoystickPort(iPlayerNum, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
            if (FEDatabase->IsSplitScreenMode() && iPlayerNum == 0)
            {
                Selection::SecondPlayer();
                return;
            }
        }
        iPrevButtonMsg = FE_MSG_PAD_ACCEPT;
        Selection::Queue(GetPackageName(), FE_CAR_SELECT_QUEUE_RELEASE);
        return;

    case FE_KEY_INIT_COMPLETE:
        if (FEDatabase->IsSplitScreenMode()) Selection::Queue(GetPackageName(), FE_KEY_SPLIT_SCREEN);
        return;
    case FE_KEY_MEMORY_CARD_OPERATION_COMPLETE:
        filter = FE_KEY_QUICK_RACE_CAR_FILTER;
        RefreshCarList();
        RefreshHeader();
        Selection::Queue(GetPackageName(), FEHashUpper("ENABLE_INPUTS"));
        return;
    case FE_KEY_PAD_UP: ScrollLists(eSD_PREV); return;
    case FE_KEY_PAD_DOWN: ScrollLists(eSD_NEXT); return;

    case FE_KEY_PAD_BACK:
        if (FEDatabase->IsCareerMode())
        {
            if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT)
            {
                if (FEDatabase->GetCareerSettings()->CurrentBin > 15) return;
            }
            else
            {
                FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
                FECarRecord* original = cars->GetCarRecordByHandle(originalCar);
                if (cars->GetCareerRecordByHandle(original->CareerHandle)->TheImpoundData.ImpoundedState != 0)
                {
                    DialogInterface::ShowOk(GetPackageName(), "", dialog_alert, FE_TEXT_CHOOSE_CAR_AFTER_IMPOUND);
                    return;
                }
            }
        }
        else if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) Selection::BuildRide(iPlayerNum, originalCar);
        iPrevButtonMsg = FE_KEY_PAD_BACK;
        Selection::Queue(GetPackageName(), FE_CAR_SELECT_QUEUE_PURCHASE);
        return;

    case FE_MSG_PAD_LEFT: ScrollCars(eSD_PREV); return;
    case FE_MSG_PAD_RIGHT: ScrollCars(eSD_NEXT); return;
    case FE_CAR_SELECT_USE_IMPOUND_MARKER:
    case FE_CAR_SELECT_SECONDARY_RELEASE_OPTION:
    case FE_CAR_SELECT_PRIMARY_RELEASE_OPTION: RefreshHeader(); return;

    case FE_KEY_DIALOG_MESSAGE_DELETE_CAR:
    {
        unsigned int price = GetSelectedCarRecord()->GetCost();
        CareerSettings* career = FEDatabase->GetCareerSettings();
        career->CurrentCash += price >> 1;
        FEDatabase->GetPlayerCarStable(iPlayerNum)->DeleteCareerCar(pSelectedCar->mHandle, true);
        unsigned int sold = pSelectedCar->mHandle;
        RefreshCarList();
        if (sold == originalCar)
        {
            SetupForPlayer(0);
            originalCar = FEDatabase->GetCareerSettings()->CurrentCar;
        }
        RefreshHeader();
        return;
    }
    case FE_KEY_DIALOG_MESSAGE_DELIVER:
    case dialog_message_yes:
    {
        FECarRecord* bought = FEDatabase->GetPlayerCarStable(0)->CreateNewCareerCar(GetSelectedCarRecord()->Handle);
        if (bought)
        {
            FEDatabase->GetCareerSettings()->SpendCash(bought->GetCost());
            if (message == dialog_message_yes) FEDatabase->GetCareerSettings()->CurrentCar = bought->Handle;
        }
        RaceStarter::StartCareerFreeRoam();
        return;
    }
    case FE_MSG_PAD_BUTTON0:
        if (!pSelectedCar || pSelectedCar->bLocked || FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) return;
        if (FEDatabase->IsCareerMode() && !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
        {
            FECarRecord* selected = GetSelectedCarRecord();
            FECareerRecord* career = FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(selected->CareerHandle);
            if (career && career->TheImpoundData.ImpoundedState != 0) return;
        }
        Selection::Queue(GetPackageName(), FE_KEY_SHOWCASE);
        bShowcaseMode = true;
        return;

    case FE_MSG_PAD_BUTTON4:
        if (FEDatabase->IsQuickRaceMode() && FEDatabase->iNumPlayers == 2)
        {
            unsigned int operation = iPlayerNum == 1 ? FE_CARD_OPERATION_LOAD_SECOND_PLAYER : FE_CARD_OPERATION_LOAD_PROFILE;
            MemcardEnter(GetPackageName(), GetPackageName(), operation, 0, 0, FE_KEY_MEMORY_CARD_OPERATION_COMPLETE, FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT);
        }
        else if (TheBustedManager.IsImpoundInfoVisible()) TheBustedManager.MaybeAddImpoundBox();
        return;

    case FE_KEY_INPUT_NOTIFICATION:
        if (static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->IsCarRendering() && bLoadingBarActive)
        {
            Selection::Queue(GetPackageName(), FE_CUSTOM_SHOW_CAR);
            bLoadingBarActive = false;
        }
        if (tLastEventTimer.IsSet() && (RealTimer - tLastEventTimer).GetSeconds() >= 0.25f)
        {
            Selection::BuildRide(iPlayerNum, pSelectedCar->mHandle);
            tLastEventTimer.UnSet();
        }
        return;

    case FE_MSG_PAD_BUTTON5:
        if (!FEDatabase->IsCareerMode() || (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) ||
            FEDatabase->GetCareerSettings()->CurrentBin > 15 || !pSelectedCar) return;
        {
            FECarRecord* selected = GetSelectedCarRecord();
            if (selected->CareerHandle != FE_RECORD_INVALID_HANDLE &&
                FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCareerRecordByHandle(selected->CareerHandle)->TheImpoundData.ImpoundedState != 0)
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok, dialog_message_no, FE_TEXT_CANNOT_SELL_IMPOUNDED_CAR);
            else if (FEDatabase->GetPlayerCarStable(iPlayerNum)->GetNumAvailableCareerCars() <= 1)
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok, dialog_message_no, FE_TEXT_CANNOT_SELL_LAST_CAR);
            else
            {
                char price[16], blurb[512];
                bSNPrintf(price, 16, "%$d", selected->GetCost() >> 1);
                bSNPrintf(blurb, 512, GetLocalizedString(FE_TEXT_CONFIRM_TRADE_IN), price);
                DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, FE_KEY_COMMON_YES, FE_KEY_COMMON_NO,
                    FE_KEY_DIALOG_MESSAGE_DELETE_CAR, dialog_message_no, dialog_message_no, first_dialog_button2, blurb);
            }
        }
        return;

    case FE_KEY_UPDATE_MOUSE_SELECTION:
    {
        float x, y, wheel;
        FEngGetMousePositionPC(x, y);
        if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), FE_CAR_SELECT_HIT_TARGET)))
        {
            FEngGetMouseWheelPC(wheel);
            if (wheel > 0.0f) { Selection::Queue(GetPackageName(), FE_KEY_RIGHT); ScrollCars(eSD_NEXT); }
            else if (wheel < 0.0f) { Selection::Queue(GetPackageName(), FE_KEY_LEFT); ScrollCars(eSD_PREV); }
        }
        else if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), FE_KEY_ARRAY_SCROLL_REGION)))
        {
            FEngGetMouseWheelPC(wheel);
            if (wheel > 0.0f) { Selection::Queue(GetPackageName(), FE_KEY_DOWN); ScrollLists(eSD_PREV); }
            else if (wheel < 0.0f) { Selection::Queue(GetPackageName(), FE_KEY_UP); ScrollLists(eSD_NEXT); }
        }
        return;
    }

    case FE_KEY_EXIT_COMPLETE:
        if (bShowcaseMode)
        {
            FECarRecord* selected = FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCarRecordByHandle(pSelectedCar->mHandle);
            PendingCarSelectionHandle = pSelectedCar->mHandle;
            Showcase::FromArgs = iPlayerNum;
            Showcase::FromPackage = GetPackageName();
            Selection::SwitchPackage("Showcase.fng", static_cast<int>(reinterpret_cast<std::uintptr_t>(selected)));
            return;
        }
        PendingCarSelectionHandle = FE_CAR_INVALID_HANDLE;
        if (iPrevButtonMsg == FE_MSG_PAD_ACCEPT)
        {
            if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) Selection::SwitchPackage("OL_MAIN.fng");
            else if (FEDatabase->IsCareerMode() && !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
                Selection::SwitchPackage("MainMenu_Sub.fng");
            else if (FEDatabase->IsCustomizeMode())
            {
                FECarRecord* selected = FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCarRecordByHandle(pSelectedCar->mHandle);
                if (selected->Customization == FE_RECORD_INVALID_HANDLE)
                    selected = FEDatabase->GetPlayerCarStable(iPlayerNum)->CreateNewCustomCar(selected->Handle);
                FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(selected->Handle, iPlayerNum);
                Selection::SwitchPackage("MyCarsManager.fng");
            }
            else if (FEDatabase->RaceMode != static_cast<GRace::Type>(2) &&
                     FEDatabase->GetPlayerSettings(iPlayerNum)->TransmissionPromptOn) ChooseTransmission();
            else if (!FEDatabase->IsSplitScreenMode() || iPlayerNum == 1) Selection::StartRace(true);
        }
        else if (iPrevButtonMsg == FE_KEY_PAD_BACK)
        {
            if (FEDatabase->IsCareerMode())
            {
                if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) RaceStarter::StartCareerFreeRoam();
                else
                {
                    if (!IsCarImpounded(originalCar)) FEDatabase->GetCareerSettings()->CurrentCar = originalCar;
                    Selection::SwitchPackage("MainMenu_Sub.fng");
                }
            }
            else if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
            {
                FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(originalCar, iPlayerNum);
                Selection::SwitchPackage("OL_MAIN.fng");
            }
            else if (FEDatabase->IsCustomizeMode()) Selection::SwitchPackage("MyCarsManager.fng");
            else if (FEDatabase->IsSplitScreenMode())
            {
                if (iPlayerNum == 1)
                {
                    FEDatabase->SetPlayersJoystickPort(1, -1);
                    Selection::SecondPlayer();
                }
                else
                {
                    FEManager::Get()->AllowControllerError(false);
                    Selection::SwitchPackage("PressStart.fng", 0, FE_MSG_ALL_PLAYERS_UINT);
                }
            }
            else
            {
                FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(originalCar, iPlayerNum);
                unsigned int restore = originalCar;
                FEManager::Get()->AllowControllerError(false);
                Selection::SwitchPackage("Track_Options.fng");
                if (restore != FE_CAR_INVALID_HANDLE) Selection::BuildRide(iPlayerNum, restore);
            }
        }
        return;
    default: return;
    }
}
