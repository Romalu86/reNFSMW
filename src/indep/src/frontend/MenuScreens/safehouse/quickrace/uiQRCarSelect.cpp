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
int FEngMapJoyParamToJoyport(int);
char* GetLocalizedString(unsigned int);
extern const char* const gOnlineMainMenu;

class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData*); ~Showcase() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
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

QRCarSelectBustedManager::QRCarSelectBustedManager(const char* package, int flags)
    : WorkingCareerRecord(0), WorkingCarRecord(0), Flags(static_cast<eBustedAnimationTypes>(flags)),
      ImpoundStampHash(0), ParentPkg(package), bWantsImpound(false)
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
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xCE18427Du), ImpoundStampHash);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0x5B8F2A45u), ImpoundStampHash);
        if (ShowImpoundedAnimation())
        {
            FEngSetScript(GetPackageName(), 0x0BC7B91Fu, 0x5A8E4EBEu, true);
            Flags = BUSTED_ANIM_NOTHING;
        }
        else FEngSetScript(GetPackageName(), 0x0BC7B91Fu, 0x6EBBFB68u, true);
    }
    else FEngSetScript(GetPackageName(), 0x0BC7B91Fu, 0x0016A259u, true);
}

void QRCarSelectBustedManager::LoadImpoundTexture()
{
    switch (static_cast<int>(GetCurrentLanguage()))
    {
    case 1: ImpoundStampHash=0xCE184740u; break;
    case 2: ImpoundStampHash=0xCE1849E1u; break;
    case 3: ImpoundStampHash=0xCE185441u; break;
    case 4: ImpoundStampHash=0xCE187E47u; break;
    case 5: ImpoundStampHash=0xCE183F30u; break;
    case 6: ImpoundStampHash=0xCE187F32u; break;
    case 7: ImpoundStampHash=0xCE183C96u; break;
    case 8: ImpoundStampHash=0xCE185C2Fu; break;
    case 9: ImpoundStampHash=0xCE183937u; break;
    case 10: ImpoundStampHash=0xCE18561Eu; break;
    case 11: ImpoundStampHash=0xCE188180u; break;
    case 12: ImpoundStampHash=0xCE18716Eu; break;
    case 13: ImpoundStampHash=0xCE184620u; break;
    default: ImpoundStampHash=0xCE18427Du; break;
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
            DialogInterface::ShowThreeButtons(GetPackageName(), "", dialog_confirmation, 0xF9C73CC2u, 0x4EB9591Fu, 0x1A294DADu,
                0xE845BC1Cu, 0xA0FC39F9u, 0x5EE58948u, 0x5EE58948u, first_dialog_button2, 0xB715AE8Fu, static_cast<int>(cost));
        else
            DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, 0x417B2601u, 0x1A294DADu,
                0xA0FC39F9u, 0x5EE58948u, first_dialog_button1, 0xCAD5722Eu, static_cast<int>(cost));
    }
    else if (marker)
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, 0x417B2601u, 0x1A294DADu,
            0xE845BC1Cu, 0x5EE58948u, first_dialog_button1, 0xED4DD591u, static_cast<int>(cost));
    else
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u, 0x5EE58948u, 0xE96FA0C5u);
}

void QRCarSelectBustedManager::NotificationMessage(unsigned int message, FEObject* object , unsigned int param1 , unsigned int param2 )
{
    switch (message)
    {
    case 0x8DEFA48Bu:
        TheFEMarkerManager.UtilizeMarker(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0);
        WorkingCareerRecord->TheImpoundData.AddMaxBusted();
        RefreshHeader();
        break;
    case 0xA0FC39F9u:
        WorkingCareerRecord->TheImpoundData.NotifyPlayerPaidToRelease();
        WorkingCareerRecord->SetVehicleHeat(0.0f);
        FEDatabase->GetCareerSettings()->SpendCash(static_cast<int>(static_cast<double>(WorkingCarRecord->GetReleaseFromImpoundCost())));
        RefreshHeader();
        break;
    case 0xE845BC1Cu:
        WorkingCareerRecord->TheImpoundData.NotifyPlayerUsedMarkerToRelease();
        WorkingCareerRecord->SetVehicleHeat(0.0f);
        TheFEMarkerManager.UtilizeMarker(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0);
        RefreshHeader();
        break;
    case 0xE0B38195u:
        if (CalcGameOver())
        {
            FEDatabase->GetCareerSettings()->SpecialFlags |= 0x800u;
            DialogInterface::ShowOneButton(GetPackageName(), "GameOver.fng", dialog_alert, 0x417B2601u, 0x3FDC64C1u, 0x164BED94u);
        }
        break;
    case 0x3FDC64C1u:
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
            FEngSetScript(GetPackageName(), 0x0BC7B91Fu, 0x6EBBFB68u, true);
            FEngSetScript(GetPackageName(), 0x64F3A49Cu, 0x5079C8F8u, true);
            FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xCE18427Du), ImpoundStampHash);
            FEngSetTextureHash(FEngFindImage(GetPackageName(), 0x5B8F2A45u), ImpoundStampHash);
        }
        float cost = static_cast<float>(WorkingCarRecord->GetReleaseFromImpoundCost());
        int cash = FEDatabase->GetCareerSettings()->GetCash();
        bool marker = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0) > 0;
        if (WorkingCareerRecord->TheImpoundData.IsReleasable() && cash >= static_cast<int>(cost))
            FEngSetLanguageHash(GetPackageName(), 0xB94139F4u, 0x281DEE8Au);
        else if (marker) FEngSetLanguageHash(GetPackageName(), 0xB94139F4u, 0xF9C73CC2u);
        else FEngSetLanguageHash(GetPackageName(), 0xB94139F4u, 0x2B65A216u);
    }
    else
    {
        FEngSetLanguageHash(GetPackageName(), 0xB94139F4u, 0x2B65A216u);
        FEngSetScript(GetPackageName(), 0x64F3A49Cu, 0x0016A259u, true);
    }
    if (WorkingCareerRecord->TheImpoundData.TimesBusted >= 0)
    {
        FEngSetVisible(FEngFindObject(GetPackageName(), 0x75721326u));
        int position = 1;
        unsigned int script4 = 0x0016A259u, script5 = 0x0016A259u;
        switch (WorkingCareerRecord->TheImpoundData.MaxBusted)
        {
        case 4: position=2; script4=0x001CA7C0u; break;
        case 5: position=3; script4=0x001CA7C0u; script5=0x001CA7C0u; break;
        }
        FEngSetScript(GetPackageName(), 0x5BC78037u, script4, true);
        FEngSetScript(GetPackageName(), 0x48095518u, script5, true);
        FEngSetScript(GetPackageName(), 0xF9A5CE86u, FEngHashString("POS%d", position), true);
        FEngSetScript(GetPackageName(), 0xEBF0016Eu, FEngHashString("POS%d", position), true);
        if (ShowNewStrikeAnimation())
        {
            FEngSetScript(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", WorkingCareerRecord->TheImpoundData.TimesBusted), 0x5A8E4EBEu, true);
            Flags = BUSTED_ANIM_NOTHING;
        }
        for (int n=1; n<=WorkingCareerRecord->TheImpoundData.MaxBusted; ++n)
        {
            if (n <= WorkingCareerRecord->TheImpoundData.TimesBusted)
            {
                if (!FEngIsScriptSet(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", n), 0x5A8E4EBEu))
                    FEngSetScript(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", n), 0x001CA7C0u, true);
            }
            else FEngSetScript(GetPackageName(), FEngHashString("IMPOUND_STATE_%d", n), 0x0016A259u, true);
        }
    }
    else if (WorkingCareerRecord->TheImpoundData.IsReleasable() || WorkingCareerRecord->TheImpoundData.IsImpounded())
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x75721326u));
    else
    {
        FEngSetScript(GetPackageName(), 0x0BC7B91Fu, 0x0016A259u, true);
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x75721326u));
        FEngSetLanguageHash(GetPackageName(), 0xB94139F4u, 0x2B65A216u);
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
    DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, 0x317D3005u, 0x8CD532A0u,
        0x5F5E3886u, 0x1A2826E1u, 0x34DC1BCFu, first, 0x6F5401D1u);
}

void UIQRCarSelect::ClearCarList()
{
    FilteredCarsList.DeleteAllElements();
}

void UIQRCarSelect::ScrollLists(eScrollDir direction)
{
    if ((FEDatabase->GetGameMode() & eFE_GAME_MODE_CAREER) || FEDatabase->IsCustomizeMode()) return;
    unsigned int region = static_cast<unsigned int>(filter) & 0xFFFF0000u;
    unsigned int list = static_cast<unsigned int>(filter) & 0xFFFFu;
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

bool IsValidMikeMannCar(FECarRecord* car, unsigned int filter)
{
    if (GetMikeMannBuild() == 1) return static_cast<int>(car->GetType()) != 63;
    if (GetMikeMannBuild() == 2)
    {
        if ((filter & 0xFFFFu) == 1)
        {
            switch (static_cast<int>(car->GetType()))
            {
            case 5: case 12: case 22: case 63: case 67: case 74: return true;
            default: return false;
            }
        }
        if ((filter & 0xFFFFu) == 16) return car->Handle == bStringHash("M3GTRCAREERSTART");
    }
    return true;
}

#include "../FEPkg_GarageMain.hpp"

void UIQRCarSelect::SetSelectedCar(SelectableCar* car, int player)
{
    pSelectedCar = car;
    if (TheBustedManager.IsImpoundInfoVisible() && car)
        TheBustedManager.SetSelectedCar(GetSelectedCarRecord());
    if (car)
    {
        ListHandles[GetFilterType()] = car->mHandle;
        GarageMainScreen::GetInstance()->DisableCarRendering();
        cFEng::Get()->QueuePackageMessage(0xA05A328Eu, 0, 0);
        cFEng::Get()->QueuePackageMessage(0x9C0A27EBu, GetPackageName(), 0);
        bLoadingBarActive = true;
        if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAREER)
        {
            if (!(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
                FEDatabase->GetCareerSettings()->SetCurrentCar(car->mHandle);
        }
        else if (!FEDatabase->IsCustomizeMode())
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(car->mHandle, player);
        tLastEventTimer = RealTimer;
    }
}

#include "../../../../generated/attribsys/classes/frontend.h"
// Temporary R20 names, kept separate from proven original globals.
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
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, 0x417B2601u, 0x1A294DADu,
            0x8DEFA48Bu, 0xB4EDEB6Du, first_dialog_button2, 0x0CEBDA20u);
    else if (WorkingCareerRecord->TheImpoundData.MaxBusted >= g_MaximumMaximumTimesBusted)
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_info, 0x417B2601u, 0xB4EDEB6Du, 0xBCAE8539u);
}

UIQRCarSelect::UIQRCarSelect(ScreenConstructorData* sd)
    : MenuScreen(sd), FilteredCarsList(), tLastEventTimer(), pManuLogo(0), pCarBadge(0),
      pCarName(0), pCarNameShadow(0), pFilter(0), originalCar(0xFFFFFFFFu),
      TheBustedManager(GetPackageName(), (static_cast<unsigned int>(sd->Arg) >> 8) & 0xFF), TheHeatMeter(),
      AccelerationSlider(), TopSpeedSlider(), HandlingSlider(), bLoadingBarActive(false), bShowcaseMode(false),
      iPlayerNum(sd->Arg & 0xFF), filter(0), iPrevButtonMsg(0)
{
    tLastEventTimer.ResetLow();
    pManuLogo = FEngFindImage(GetPackageName(), 0x3E01AD1D);
    pCarBadge = FEngFindImage(GetPackageName(), 0xB05DD708);
    pCarName = FEngFindString(GetPackageName(), 0xD6D32016);
    pCarNameShadow = FEngFindString(GetPackageName(), 0x79D6E45C);
    pFilter = FEngFindString(GetPackageName(), 0x5BA2F765);
    if (FEDatabase->IsSplitScreenMode())
    {
        if (iPlayerNum == 0)
        {
            gQRSortPlayer = 0;
            FEngSetLanguageHash(GetPackageName(), 0xE3FE27FEu, 0x7B070984u);
            FEDatabase->DeleteMultiplayerProfile(1);
        }
        else
        {
            gQRSortPlayer = 1;
            FEDatabase->CreateMultiplayerProfile(1);
            FEngSetLanguageHash(GetPackageName(), 0xE3FE27FEu, 0x7B070985u);
        }
    }
    else gQRSortPlayer = 0;
    if (!(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
    {
        FEngSetInvisible(GetPackageName(), 0x19398802u);
        FEngSetInvisible(GetPackageName(), 0x1930B057u);
        FEngSetInvisible(GetPackageName(), 0x20D113DCu);
        FEngSetInvisible(GetPackageName(), 0x20C83C31u);
    }
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        FEngSetInvisible(GetPackageName(), 0x0E9ED0A2u);
        FEngSetInvisible(GetPackageName(), 0x18A4384Fu);
    }
    if (TheBustedManager.IsImpoundInfoVisible()) TheBustedManager.LoadImpoundTexture();
    InitStatsSliders();
    SetAsGarageScreen();
    Setup();
    if (!FEDatabase->IsCareerMode() || !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
        GarageMainScreen::GetInstance()->CancelCameraPush();
}

// Native BSS009B9E6C, shared by the original static setter and arrest activity.
bool QRCarSelectBustedManager::bPlayerJustGotBusted=false;

#include "../../../MemoryCard/MemoryCard.hpp"
#include <new>

static unsigned int PendingCarSelectionHandle = 0xFFFFFFFFu;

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
        message = FEDatabase->GetCareerSettings()->CurrentBin > 15 ? 0x3A12D2F5u : 0x5415E304u;
    else if (mode & eFE_GAME_MODE_QUICK_RACE)
        message = FEDatabase->iNumPlayers == 2 ? 0x2CF6C390u : 0xDE511657u;
    else if (mode & (eFE_GAME_MODE_ONLINE | eFE_GAME_MODE_LAN))
        message = 0x70FBB1E4u;
    else if (mode & eFE_GAME_MODE_CUSTOMIZE)
        message = 0xA936C3A2u;
    else if (mode & eFE_GAME_MODE_CAREER)
        message = 0x5415C3F1u;
    if (message) cFEng::Get()->QueuePackageMessage(message, GetPackageName(), 0);
    FEngSetInvisible(GetPackageName(), 0x64F6D21Fu);
    if (FEDatabase->IsCareerMode())
    {
        originalCar = FEDatabase->GetCareerSettings()->CurrentCar;
        if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT)
        {
            filter = 0x000F0001;
            if (!(FEDatabase->GetCareerSettings()->SpecialFlags & 2))
            {
                cFEng::Get()->QueuePackageMessage(FEHashUpper("DISABLE_INPUTS"), GetPackageName(), 0);
                MemoryCard::GetInstance()->StartListingOldSaveFiles();
            }
        }
        else filter = 0x000F0002;
    }
    else
    {
        originalCar = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(iPlayerNum);
        if (!FEDatabase->IsCustomizeMode() && originalCar != 0x12345678u &&
            originalCar != FEHashUpper("M3GTRCAREERSTART"))
        {
            FECarRecord* car = FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCarRecordByHandle(originalCar);
            filter = car ? static_cast<int>((car->FilterBits & 0x3Fu) | 0x000F0000u) : 0x000F0001;
        }
        else filter = 0x000F0001;
    }
    for (int list = 0; list < NUM_LISTS; ++list) ListHandles[list] = 0xFFFFFFFFu;
    RefreshCarList();
    RefreshHeader();
}

void UIQRCarSelect::SetupForPlayer(int)
{
    SelectableCar* selected = 0;
    for (SelectableCar* car = FilteredCarsList.GetHead(); car != FilteredCarsList.EndOfList(); car = car->GetNext())
    {
        bool match;
        if (PendingCarSelectionHandle != 0xFFFFFFFFu)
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
    if ((FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) && PendingCarSelectionHandle == 0xFFFFFFFFu)
    {
        GarageMainScreen* garage = cFEng::Get()->IsPackagePushed("GarageMain.fng") ? GarageMainScreen::GetInstance() : 0;
        garage->CancelCarLoad();
        selected = FilteredCarsList.GetHead();
        originalCar = selected->mHandle;
    }
    PendingCarSelectionHandle = 0xFFFFFFFFu;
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
            0x00136253u, 0x00136252u, 0x00136251u, 0x00136250u, 0x0013624Fu, 0x0013624Eu,
            0x00009666u, 0x00009665u, 0x00009664u, 0x00009663u, 0x00009662u, 0x00009661u,
            0x00009660u, 0x0000965Fu, 0x03A94520u, 0xCB6AAF2Fu, 0x2CF370F0u, 0x2CF385B2u
        };
        for (unsigned int i=0;i<sizeof(handles)/sizeof(handles[0]);++i)
            CarList::Append(FilteredCarsList,handles[i], !UnlockSystem::IsCarUnlocked(static_cast<eUnlockFilters>(1), handles[i], iPlayerNum));
        if (UnlockSystem::IsCarUnlocked(static_cast<eUnlockFilters>(1), 0x34498EB2u, iPlayerNum))
            CarList::Append(FilteredCarsList,0x34498EB2u, false);
        if (GetIsCollectorsEdition())
        {
            const unsigned int collectorHandles[] = { 0x634D1BD2u, 0xE1075862u, 0x02D642B8u,
                0x03D3401Au, 0x03D8A6D1u, 0x54653C71u, 0xE115EAD0u, 0x54655133u, 0x582F21D9u, 0x363A1FEAu };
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
        if (car->Handle != 0xFFFFFFFFu && car->MatchesFilter(filter))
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
    if ((handle >= 0x0013624Eu && handle <= 0x00136253u) ||
        (handle >= 0x0000965Fu && handle <= 0x00009666u)) return 0x4EF2A115u;
    switch (handle)
    {
    case 0x03A94520u: return 0xBD8BAC93u;
    case 0x2CF370F0u: return 0xBD8BAC94u;
    case 0x2CF385B2u: return 0xBD8BAC92u;
    case 0xCB6AAF2Fu: return 0xBD8BAC91u;
    default: return 0;
    }
}

static int GetBonusCarBlacklistNumber(const FECarRecord* car)
{
    unsigned int handle = car->Handle;
    if (handle >= 0x0000965Fu && handle <= 0x00009666u) return static_cast<int>(handle - 0x0000965Fu) + 2;
    if (handle >= 0x0013624Eu && handle <= 0x00136253u) return static_cast<int>(handle - 0x0013624Eu) + 10;
    return -1;
}

void UIQRCarSelect::RefreshHeader()
{
    UpdateSliders();
    unsigned int title = 0, icon = 0;
    switch (static_cast<unsigned short>(filter))
    {
    case 1: title = 0xD9D6B954u; icon = 0x3A541F7Fu; break;
    case 2: title = 0xEE053562u; icon = 0xF0BDDECDu; break;
    case 4: title = 0x2414DE28u; icon = 0x9996CA1Eu; break;
    case 8: title = 0xD8A058F7u; icon = 0xBE5AD8A2u; break;
    case 16: title = 0x0D8500C3u; icon = 0x03704F3Du; break;
    case 32: title = 0x3EC63978u; icon = 0x03704F3Du; break;
    default: break;
    }
    if ((FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) || !FEDatabase->IsCareerMode())
    {
        FEngSetInvisible(GetPackageName(), 0x39DC21F9u);
        FEngSetInvisible(GetPackageName(), 0xE998FE99u);
    }
    FEngSetLanguageHash(GetPackageName(), 0xAA9834BCu, title);
    FEngSetTextureHash(FEngFindImage(GetPackageName(), static_cast<int>(0xE3B271B8u)), icon);
    FEngSetScript(GetPackageName(), 0xD0F7C7CCu, 0x0016A259u, true);
    if (!pSelectedCar || pSelectedCar->bLocked) FEngSetInvisible(GetPackageName(), 0x7379349Bu);
    if (!pSelectedCar)
    {
        FEngSetLanguageHash(GetPackageName(), 0x2D25B2C4u, 0x58BBED2Au);
        cFEng::Get()->QueuePackageMessage(0xD9420CD5u, GetPackageName(), 0);
        FEngSetLanguageHash(GetPackageName(), 0x36C1E04Du, filter & 4 ? 0x0DA87B01u : 0x58BBED2Au);
        FEngSetInvisible(GetPackageName(), 0x0E9ED0A2u);
        FEngSetInvisible(GetPackageName(), 0x18A4384Fu);
        CarViewer::CancelCarLoad(eCARVIEWER_PLAYER1_CAR);
        GarageMainScreen* garage = static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
        if (garage->RenderingCar) garage->RenderingCar->Visible = 0;
        cFEng::Get()->QueuePackageMessage(0x913FA282u, GetPackageName(), 0);
        bLoadingBarActive = false;
        tLastEventTimer.UnSet();
        return;
    }
    if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
    {
        FEngSetVisible(GetPackageName(), 0x0E9ED0A2u);
        FEngSetVisible(GetPackageName(), 0x18A4384Fu);
    }
    FEngSetVisible(GetPackageName(), 0x7379349Bu);
    cFEng::Get()->QueuePackageMessage(0x7C4583DCu, GetPackageName(), 0);
    FEPrintf(GetPackageName(), 0x6F25A248, "%d", FilteredCarsList.TraversebList(pSelectedCar));
    FEPrintf(GetPackageName(), static_cast<int>(0xB2037BDCu), "%d", FilteredCarsList.TraversebList(0));
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(iPlayerNum);
    if (pSelectedCar->bLocked)
    {
        FEngSetScript(GetPackageName(), 0xD0F7C7CCu, 0x001CA7C0u, true);
        FECarRecord* car = cars->GetCarRecordByHandle(pSelectedCar->mHandle);
        if (car->MatchesFilter(0x000F0008))
        {
            unsigned int message = GetBonusCarUnlockMessage(car);
            if (message == 0x4EF2A115u)
            {
                int number = GetBonusCarBlacklistNumber(car);
                char rival[128];
                FEngSNPrintf(rival, 128, "blacklist_rival_%02d_aka", number);
                const char* name = GetLocalizedString(FEHashUpper(rival));
                FEPrintf(GetPackageName(), 0x2D25B2C4, GetLocalizedString(0x4EF2A115u), name, number);
            }
            else FEngSetLanguageHash(GetPackageName(), 0x2D25B2C4u, message);
        }
        else
        {
            Attrib::Gen::frontend frontend(car->FEKey, 0, 0);
            int number = frontend.UnlockedAt() + 1;
            char rival[128];
            FEngSNPrintf(rival, 128, "blacklist_rival_%02d_aka", number);
            const char* name = GetLocalizedString(FEHashUpper(rival));
            FEPrintf(GetPackageName(), 0x2D25B2C4, GetLocalizedString(0x4EF2A115u), name, number);
        }
    }
    FECarRecord* car = cars->GetCarRecordByHandle(pSelectedCar->mHandle);
    FEngSetInvisible(GetPackageName(), 0xD6D32016u);
    FEngSetInvisible(GetPackageName(), 0x79D6E45Cu);
    FEngSetTextureHash(pManuLogo, car->GetManuLogoHash());
    FEngSetTextureHash(pCarBadge, car->GetLogoHash());
    if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT)
    {
        FEPrintf(GetPackageName(), 0x1930B057, "%$d", FEDatabase->GetCareerSettings()->CurrentCash);
        FEPrintf(GetPackageName(), 0x20C83C31, "%$d", car->GetCost());
        FEngSetLanguageHash(GetPackageName(), 0xDC18C4D4u, 0xA9950B93u);
        FEngSetLanguageHash(GetPackageName(), 0xB94139F4u, 0x7010BBF2u);
    }
    TheHeatMeter.SetVisibility(FEDatabase->IsCareerMode() && !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT));
    if (car->CareerHandle == 0xFF)
    {
        TheHeatMeter.SetVisibility(false);
        return;
    }
    FEngSetInvisible(GetPackageName(), 0x39DC21F9u);
    FEngSetInvisible(GetPackageName(), 0xE998FE99u);
    FECareerRecord* career = cars->GetCareerRecordByHandle(car->CareerHandle);
    if (TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0) > 0 ||
        (CheatCanAddImpoundBox && career->TheImpoundData.ImpoundedState == 0))
    {
        int markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_ADD_IMPOUND_BOX, 0);
        FEngSetVisible(GetPackageName(), 0x39DC21F9u);
        FEPrintf(GetPackageName(), 0x5B875870, "%2d", markers);
        FEPrintf(GetPackageName(), static_cast<int>(0xEA8AECD9u), "%2d", markers);
    }
    else FEngSetInvisible(GetPackageName(), 0x39DC21F9u);
    int state = career->TheImpoundData.ImpoundedState;
    if (state == 4)
    {
        FEngSetLanguageHash(GetPackageName(), 0x72E7EA88u, 0x9DB4DF7Du);
        FEngSetLanguageHash(GetPackageName(), 0x9D974DF3u, 0x073B79E0u);
        FEPrintf(GetPackageName(), 0x322B18F9, "%$0.0f", static_cast<double>(car->GetReleaseFromImpoundCost()));
        FEPrintf(GetPackageName(), 0x7044A5A4, "%$d", FEDatabase->GetCareerSettings()->CurrentCash);
        FEngSetInvisible(GetPackageName(), 0x0E9ED0A2u);
    }
    else if (state != 0)
    {
        FEngSetLanguageHash(GetPackageName(), 0x72E7EA88u, 0x9DB4DF7Du);
        FEngSetLanguageHash(GetPackageName(), 0x9D974DF3u, 0x073B79E0u);
        FEngSetLanguageHash(GetPackageName(), 0x322B18F9u, 0xAEFEDAD9u);
        FEPrintf(GetPackageName(), 0x7044A5A4, "%$d", FEDatabase->GetCareerSettings()->CurrentCash);
        FEngSetInvisible(GetPackageName(), 0x0E9ED0A2u);
        if (TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0) > 0 || CheatReleaseFromImpoundMarker)
        {
            int markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_IMPOUND_RELEASE, 0);
            FEngSetVisible(GetPackageName(), 0xE998FE99u);
            FEPrintf(GetPackageName(), static_cast<int>(0xCC59B910u), "%2d", markers);
            FEPrintf(GetPackageName(), static_cast<int>(0xB8F9938Au), "%2d", markers);
            FEngSetInvisible(GetPackageName(), 0x39DC21F9u);
        }
    }
    else
    {
        FEngSetLanguageHash(GetPackageName(), 0x72E7EA88u, 0x17574B0Eu);
        FEngSetLanguageHash(GetPackageName(), 0x9D974DF3u, 0x915F4D26u);
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode()) FEngSetVisible(GetPackageName(), 0x0E9ED0A2u);
        FECareerRecord* current = cars->GetCareerRecordByHandle(car->CareerHandle);
        if (current)
        {
            FEPrintf(GetPackageName(), 0x322B18F9, "%$d", current->GetBounty());
            FEPrintf(GetPackageName(), 0x7044A5A4, "%$d", current->GetInfractions(true).GetFineValue());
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
    { SwitchPackage("PressStart.fng", 1, 0xFFu); }
    static void BuildRide(int player, unsigned int handle)
    {
        RideInfo ride;
        FEDatabase->GetPlayerCarStable(player)->BuildRideForPlayer(handle, player, &ride);
        CarViewer::SetRideInfo(&ride, SET_RIDE_INFO_REASON_LOAD_CAR, eCARVIEWER_PLAYER1_CAR);
    }

    };
    switch (message)
    {
    case 0x1A2826E1u:
    case 0x5F5E3886u:
        FEDatabase->SetPlayersJoystickPort(iPlayerNum, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
        FEDatabase->GetPlayerSettings(iPlayerNum)->Transmission = message == 0x5F5E3886u ? 1 : 0;
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            LobbyUsers::Instance().UpdateCarName();
            Selection::SwitchPackage(gOnlineMainMenu);
        }
        else if (FEDatabase->IsSplitScreenMode() && iPlayerNum == 0) Selection::SecondPlayer();
        else Selection::StartRace(false);
        return;

    case 0x1265ECE9u:
        if (FEDatabase->IsCareerMode() && (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
            static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->UpdateCurrentCameraView(false);
        return;

    case 0x1FAB5998u:
        if (FEDatabase->IsCareerMode()) Selection::SwitchPackage(GetPackageName(), iPlayerNum);
        else if (FEDatabase->IsQuickRaceMode() && !FEDatabase->IsSplitScreenMode())
            FEManager::Get()->AllowControllerError(false);
        return;

    case 0x0C407210u:
    case 0x406415E3u:
        if (!pSelectedCar || pSelectedCar->bLocked ||
            (RealTimer - tLastEventTimer).GetSeconds() < 0.25f) return;
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(1))->SetSelectedCar(pSelectedCar->mHandle, 0);
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(0))->SetSelectedCar(pSelectedCar->mHandle, 0);
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(2))->SetSelectedCar(pSelectedCar->mHandle, 0);
            iPrevButtonMsg = 0x406415E3u;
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
                        0x417B2601u, 0x34DC1BCFu, 0x40FA955Du);
                else if (FEDatabase->GetPlayerCarStable(iPlayerNum)->GetNumCareerCars() >= 10)
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                        0x417B2601u, 0x34DC1BCFu, 0x41030A1Bu);
                else if (FEDatabase->GetCareerSettings()->CurrentBin > 15)
                    DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert,
                        0x70E01038u, 0x417B25E4u, 0xD05FC3A3u, 0x34DC1BCFu, 0x34DC1BCFu,
                        first_dialog_button2, 0x74317CBCu);
                else
                    DialogInterface::ShowThreeButtons(GetPackageName(), "", dialog_alert,
                        0x5B9D89D0u, 0x889D822Eu, 0x1A294DADu, 0xD05FC3A3u, 0xB1EE867Du,
                        0x34DC1BCFu, 0x34DC1BCFu, first_dialog_button3, 0x8C451EBAu);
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
        iPrevButtonMsg = 0x406415E3u;
        Selection::Queue(GetPackageName(), 0x2E76EDFBu);
        return;

    case 0x35F8620Bu:
        if (FEDatabase->IsSplitScreenMode()) Selection::Queue(GetPackageName(), 0x841D518Au);
        return;
    case 0x7E998E5Eu:
        filter = 0xF0001;
        RefreshCarList();
        RefreshHeader();
        Selection::Queue(GetPackageName(), FEHashUpper("ENABLE_INPUTS"));
        return;
    case 0x72619778u: ScrollLists(eSD_PREV); return;
    case 0x911C0A4Bu: ScrollLists(eSD_NEXT); return;

    case 0x911AB364u:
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
                    DialogInterface::ShowOk(GetPackageName(), "", dialog_alert, 0x630931B6u);
                    return;
                }
            }
        }
        else if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) Selection::BuildRide(iPlayerNum, originalCar);
        iPrevButtonMsg = 0x911AB364u;
        Selection::Queue(GetPackageName(), 0x93E8A57Cu);
        return;

    case 0x9120409Eu: ScrollCars(eSD_PREV); return;
    case 0xB5971BF1u: ScrollCars(eSD_NEXT); return;
    case 0x8DEFA48Bu:
    case 0xA0FC39F9u:
    case 0xE845BC1Cu: RefreshHeader(); return;

    case 0xA46253BAu:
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
    case 0xB1EE867Du:
    case 0xD05FC3A3u:
    {
        FECarRecord* bought = FEDatabase->GetPlayerCarStable(0)->CreateNewCareerCar(GetSelectedCarRecord()->Handle);
        if (bought)
        {
            FEDatabase->GetCareerSettings()->SpendCash(bought->GetCost());
            if (message == 0xD05FC3A3u) FEDatabase->GetCareerSettings()->CurrentCar = bought->Handle;
        }
        RaceStarter::StartCareerFreeRoam();
        return;
    }
    case 0xC519BFBFu:
        if (!pSelectedCar || pSelectedCar->bLocked || FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) return;
        if (FEDatabase->IsCareerMode() && !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
        {
            FECarRecord* selected = GetSelectedCarRecord();
            FECareerRecord* career = FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(selected->CareerHandle);
            if (career && career->TheImpoundData.ImpoundedState != 0) return;
        }
        Selection::Queue(GetPackageName(), 0x89D0649Cu);
        bShowcaseMode = true;
        return;

    case 0xC519BFC3u:
        if (FEDatabase->IsQuickRaceMode() && FEDatabase->iNumPlayers == 2)
        {
            unsigned int operation = iPlayerNum == 1 ? 0x20411u : 0x411u;
            MemcardEnter(GetPackageName(), GetPackageName(), operation, 0, 0, 0x7E998E5Eu, 0x8867412Du);
        }
        else if (TheBustedManager.IsImpoundInfoVisible()) TheBustedManager.MaybeAddImpoundBox();
        return;

    case 0xC98356BAu:
        if (static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->IsCarRendering() && bLoadingBarActive)
        {
            Selection::Queue(GetPackageName(), 0x913FA282u);
            bLoadingBarActive = false;
        }
        if (tLastEventTimer.IsSet() && (RealTimer - tLastEventTimer).GetSeconds() >= 0.25f)
        {
            Selection::BuildRide(iPlayerNum, pSelectedCar->mHandle);
            tLastEventTimer.UnSet();
        }
        return;

    case 0xC519BFC4u:
        if (!FEDatabase->IsCareerMode() || (FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT) ||
            FEDatabase->GetCareerSettings()->CurrentBin > 15 || !pSelectedCar) return;
        {
            FECarRecord* selected = GetSelectedCarRecord();
            if (selected->CareerHandle != 0xFF &&
                FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCareerRecordByHandle(selected->CareerHandle)->TheImpoundData.ImpoundedState != 0)
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u, 0x34DC1BCFu, 0x80E4F27Cu);
            else if (FEDatabase->GetPlayerCarStable(iPlayerNum)->GetNumAvailableCareerCars() <= 1)
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u, 0x34DC1BCFu, 0x9A772BD6u);
            else
            {
                char price[16], blurb[512];
                bSNPrintf(price, 16, "%$d", selected->GetCost() >> 1);
                bSNPrintf(blurb, 512, GetLocalizedString(0xB4A40135u), price);
                DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, 0x70E01038u, 0x417B25E4u,
                    0xA46253BAu, 0x34DC1BCFu, 0x34DC1BCFu, first_dialog_button2, blurb);
            }
        }
        return;

    case 0x9803F6E2u:
    {
        float x, y, wheel;
        FEngGetMousePositionPC(x, y);
        if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), 0x46CB7764u)))
        {
            FEngGetMouseWheelPC(wheel);
            if (wheel > 0.0f) { Selection::Queue(GetPackageName(), 0x039FEFFDu); ScrollCars(eSD_NEXT); }
            else if (wheel < 0.0f) { Selection::Queue(GetPackageName(), 0x0018C32Au); ScrollCars(eSD_PREV); }
        }
        else if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), 0xD276BA2Fu)))
        {
            FEngGetMouseWheelPC(wheel);
            if (wheel > 0.0f) { Selection::Queue(GetPackageName(), 0x00148CD7u); ScrollLists(eSD_PREV); }
            else if (wheel < 0.0f) { Selection::Queue(GetPackageName(), 0x00000704u); ScrollLists(eSD_NEXT); }
        }
        return;
    }

    case 0xE1FDE1D1u:
        if (bShowcaseMode)
        {
            FECarRecord* selected = FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCarRecordByHandle(pSelectedCar->mHandle);
            PendingCarSelectionHandle = pSelectedCar->mHandle;
            Showcase::FromArgs = iPlayerNum;
            Showcase::FromPackage = GetPackageName();
            Selection::SwitchPackage("Showcase.fng", static_cast<int>(reinterpret_cast<std::uintptr_t>(selected)));
            return;
        }
        PendingCarSelectionHandle = 0xFFFFFFFFu;
        if (iPrevButtonMsg == 0x406415E3u)
        {
            if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) Selection::SwitchPackage("OL_MAIN.fng");
            else if (FEDatabase->IsCareerMode() && !(FEDatabase->GetGameMode() & eFE_GAME_MODE_CAR_LOT))
                Selection::SwitchPackage("MainMenu_Sub.fng");
            else if (FEDatabase->IsCustomizeMode())
            {
                FECarRecord* selected = FEDatabase->GetPlayerCarStable(iPlayerNum)->GetCarRecordByHandle(pSelectedCar->mHandle);
                if (selected->Customization == 0xFF)
                    selected = FEDatabase->GetPlayerCarStable(iPlayerNum)->CreateNewCustomCar(selected->Handle);
                FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(selected->Handle, iPlayerNum);
                Selection::SwitchPackage("MyCarsManager.fng");
            }
            else if (FEDatabase->RaceMode != static_cast<GRace::Type>(2) &&
                     FEDatabase->GetPlayerSettings(iPlayerNum)->TransmissionPromptOn) ChooseTransmission();
            else if (!FEDatabase->IsSplitScreenMode() || iPlayerNum == 1) Selection::StartRace(true);
        }
        else if (iPrevButtonMsg == 0x911AB364u)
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
                    Selection::SwitchPackage("PressStart.fng", 0, 0xFFu);
                }
            }
            else
            {
                FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(originalCar, iPlayerNum);
                unsigned int restore = originalCar;
                FEManager::Get()->AllowControllerError(false);
                Selection::SwitchPackage("Track_Options.fng");
                if (restore != 0xFFFFFFFFu) Selection::BuildRide(iPlayerNum, restore);
            }
        }
        return;
    default: return;
    }
}
