#include "../../../../Identifiers/Menus.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include <cstdarg>
#include "uiInfractions.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
void WaitForResourceLoadingComplete();
enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};

eLanguages GetCurrentLanguage();

PostPursuitInfractionsScreen::~PostPursuitInfractionsScreen()
{ unsigned int hash=BustedTexture;eUnloadStreamingTexture(&hash,1);WaitForResourceLoadingComplete(); }

void PostPursuitInfractionsScreen::NotifyBustedTextureLoaded()
{ FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_INFRACTIONS_OVERLAY)); }

unsigned int PostPursuitInfractionsScreen::CalcBustedTexture()
{
    switch(GetCurrentLanguage())
    {
    case eLANGUAGE_FRENCH:return FE_TEXTURE_BUSTED_FRENCH;case eLANGUAGE_GERMAN:return FE_TEXTURE_BUSTED_GERMAN;
    case eLANGUAGE_ITALIAN:return FE_TEXTURE_BUSTED_ITALIAN;case eLANGUAGE_SPANISH:return FE_TEXTURE_BUSTED_SPANISH;
    case eLANGUAGE_DUTCH:return FE_TEXTURE_BUSTED_DUTCH;case eLANGUAGE_SWEDISH:return FE_TEXTURE_BUSTED_SWEDISH;
    case eLANGUAGE_DANISH:return FE_TEXTURE_BUSTED_DANISH;case eLANGUAGE_KOREAN:return FE_TEXTURE_BUSTED_KOREAN;
    case eLANGUAGE_CHINESE:return FE_TEXTURE_BUSTED_CHINESE;case eLANGUAGE_JAPANESE:return FE_TEXTURE_BUSTED_JAPANESE;
    case eLANGUAGE_THAI:return FE_TEXTURE_BUSTED_THAI;case eLANGUAGE_POLISH:return FE_TEXTURE_BUSTED_POLISH;
    case eLANGUAGE_FINNISH:return FE_TEXTURE_BUSTED_FINNISH;default:return FE_TEXTURE_BUSTED_ENGLISH;
    }
}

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

void PostPursuitInfractionsScreen::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch (msg)
    {
    case FE_KEY_INIT_COMPLETE_INT:
        if (bFirstTimeBusted)
        {
            FEngSetCurrentButton(GetPackageName(), FE_KEY_BUTTON1_NATIVE);
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok_INT, dialog_message_cancelled_NATIVE, FE_TEXT_SETTLE_INFRACTIONS_HELP);
        }
        else
            FEngSetCurrentButton(GetPackageName(), FE_KEY_BUTTON2_NATIVE);
        break;
    case FE_KEY_BUTTON_PRESSED_INT:
    {
        bool paid_with_marker = pobj->NameHash == FE_KEY_BUTTON1_NATIVE;
        if (pobj->NameHash == FE_KEY_BUTTON2_NATIVE)
        {
            FEDatabase->GetCareerSettings()->SpendCash(AmountToPay);
            bStrikeLimitReached = WorkingCareerRecord->TheImpoundData.NotifyBusted();
            WorkingCareerRecord->ServeAllIncractions();
            WorkingCareerRecord->SetVehicleHeat(1.0f);
        }
        else if (paid_with_marker)
        {
            TheFEMarkerManager.UtilizeMarker(FEMarkerManager::MARKER_GET_OUT_OF_JAIL, 0);
            int num_markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL, 0);
            FEPrintf(GetPackageName(), FE_KEY_JAIL_MARKER_COUNT, "%d", num_markers);
            FEPrintf(GetPackageName(), FE_KEY_JAIL_MARKER_COUNT_SHADOW_NATIVE, "%d", num_markers);
            if (num_markers <= 0)
            {
                FEngSetScript(GetPackageName(), FE_KEY_MARKER, FE_KEY_GREY_INT, true);
                FEngSetScript(GetPackageName(), FE_KEY_JAIL_MARKER_BUTTON_INT, FE_KEY_GREY_INT, true);
            }
            WorkingCareerRecord->WaiveIncractions(GInfractionManager::Get().GetInfractions());
        }
        bool not_enough_cash = !paid_with_marker && AmountToPay > AmountPlayerHas;
        FEImpoundData::eImpoundReasons impound_reason = FEImpoundData::IMPOUND_REASON_NONE;
        unsigned int message_hash = 0;
        if (bStrikeLimitReached)
        {
            message_hash = FE_TEXT_IMPOUND_STRIKE_LIMIT;
            impound_reason = FEImpoundData::IMPOUND_REASON_STRIKE_LIMIT_REACHED;
        }
        else if (not_enough_cash)
        {
            message_hash = FE_TEXT_FINES_EXCEED_CASH;
            impound_reason = FEImpoundData::IMPOUND_REASON_INSUFFICIENT_FUNDS;
        }
        if (message_hash)
        {
            WorkingCareerRecord->TheImpoundData.BecomeImpounded(impound_reason);
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok_INT, dialog_message_ok_INT, message_hash);
        }
        else
            cFEng::Get()->QueuePackageSwitch("Car_Select.fng", paid_with_marker ? 0 : FE_CAR_SELECT_FINES_PAID, 0, false);
        break;
    }
    case dialog_message_ok_INT:
        cFEng::Get()->QueuePackageSwitch("Car_Select.fng", FE_CAR_SELECT_CAR_IMPOUNDED, 0, false);
        break;
    }
}

PostPursuitInfractionsScreen::PostPursuitInfractionsScreen(ScreenConstructorData* sd)
    : MenuScreen(sd)
{
    WorkingCareerRecord=0;
    bStrikeLimitReached=false;
    BustedTexture=0;
    bFirstTimeBusted=false;
    if (!FEDatabase->GetCareerSettings()->HasBeenBustedOnce()) {
        if (TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0)<1) {
            for (int grant=0;grant<4;++grant)
                TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0);
        }
        bFirstTimeBusted=true;
    }
    FEDatabase->GetCareerSettings()->SetBeenBustedOnce();
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_INFRACTIONS_OVERLAY));
    BustedTexture=CalcBustedTexture();
    unsigned int textureHash=BustedTexture;
    FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_INFRACTIONS_OVERLAY),textureHash);
    textureHash=BustedTexture;
    eLoadStreamingTexture(&textureHash,1,TextureLoadedCallback,reinterpret_cast<unsigned int>(this),0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    WorkingCareerRecord=stable->GetCareerRecordByHandle(
        stable->GetCarRecordByHandle(FEDatabase->GetCareerSettings()->GetCurrentCar())->CareerHandle);
    FEInfractionsData scott_says_i_should_call_this_previous_infractions_and_phil_needs_to_have_it_spelled_correctly(
        GInfractionManager::Get().GetInfractions());
    int this_pursuit_cost=static_cast<int>(scott_says_i_should_call_this_previous_infractions_and_phil_needs_to_have_it_spelled_correctly.GetFineValue());
    FEPrintf(GetPackageName(),FE_KEY_THIS_PURSUIT_COST,"%$d",this_pursuit_cost);
    unsigned short numInfractions=scott_says_i_should_call_this_previous_infractions_and_phil_needs_to_have_it_spelled_correctly.NumInfractions();
    FEPrintf(GetPackageName(),FE_KEY_CURRENT_INFRACTIONS,"%d",numInfractions);
    FEPrintf(GetPackageName(),FE_KEY_PREVIOUS_COST,"%$d",
        WorkingCareerRecord->GetInfractions(true).GetFineValue()-static_cast<unsigned int>(this_pursuit_cost));
    FEPrintf(GetPackageName(),FE_KEY_PREVIOUS_INFRACTIONS,"%d",
        static_cast<int>(WorkingCareerRecord->GetInfractions(true).NumInfractions())-numInfractions);
    bHasMarker=TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0)>0;
    FEPrintf(GetPackageName(),FE_KEY_JAIL_MARKER_COUNT_UINT,"%d",TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0));
    FEPrintf(GetPackageName(),FE_KEY_JAIL_MARKER_COUNT_SHADOW,"%d",TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0));
    if (!bHasMarker) {
        FEngSetScript(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,FE_KEY_GREY,true);
        FEngSetScript(GetPackageName(),FE_KEY_MARKER_UINT,FE_KEY_GREY,true);
        FEngSetScript(GetPackageName(),FE_KEY_JAIL_MARKER_BUTTON,FE_KEY_GREY,true);
        FEngSetButtonState(GetPackageName(),FE_KEY_BUTTON1,false);
    } else FEngSetScript(GetPackageName(),FE_KEY_JAIL_MARKER_BUTTON,FE_KEY_NORMAL,true);
    AmountToPay=static_cast<int>(WorkingCareerRecord->GetInfractions(true).GetFineValue());
    FEPrintf(GetPackageName(),FE_KEY_AMOUNT_TO_PAY,"%$d",AmountToPay);
    AmountPlayerHas=FEDatabase->GetCareerSettings()->GetCash();
    FEPrintf(GetPackageName(),FE_KEY_CASH_DATA,"%$d",AmountPlayerHas);
}
