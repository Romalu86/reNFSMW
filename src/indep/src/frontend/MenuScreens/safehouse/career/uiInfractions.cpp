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
{ FEngSetVisible(FEngFindObject(GetPackageName(),0x2347122Au)); }


unsigned int PostPursuitInfractionsScreen::CalcBustedTexture()
{
    switch(GetCurrentLanguage())
    {
    case eLANGUAGE_FRENCH:return 0xB419F122u;case eLANGUAGE_GERMAN:return 0xB419F3C3u;
    case eLANGUAGE_ITALIAN:return 0xB419FE23u;case eLANGUAGE_SPANISH:return 0xB41A2829u;
    case eLANGUAGE_DUTCH:return 0xB419E912u;case eLANGUAGE_SWEDISH:return 0xB41A2914u;
    case eLANGUAGE_DANISH:return 0xB419E678u;case eLANGUAGE_KOREAN:return 0xB41A0611u;
    case eLANGUAGE_CHINESE:return 0xB419E319u;case eLANGUAGE_JAPANESE:return 0xB41A0000u;
    case eLANGUAGE_THAI:return 0xB41A2B62u;case eLANGUAGE_POLISH:return 0xB41A1B50u;
    case eLANGUAGE_FINNISH:return 0xB419F002u;default:return 0xB419EC5Fu;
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
// PC 005A15B0; full payment, marker, impound and post-dialog dispatch.
void PostPursuitInfractionsScreen::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch (msg)
    {
    case 0x35F8620B:
        if (bFirstTimeBusted)
        {
            FEngSetCurrentButton(GetPackageName(), 0xB8A7C6CC);
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601, 0xB4EDEB6D, 0x9C14B5F1);
        }
        else
            FEngSetCurrentButton(GetPackageName(), 0xB8A7C6CD);
        break;
    case 0x0C407210:
    {
        bool paid_with_marker = pobj->NameHash == 0xB8A7C6CC;
        if (pobj->NameHash == 0xB8A7C6CD)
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
            FEPrintf(GetPackageName(), 0x5B875870, "%d", num_markers);
            FEPrintf(GetPackageName(), 0xEA8AECD9, "%d", num_markers);
            if (num_markers <= 0)
            {
                FEngSetScript(GetPackageName(), 0x6B6973C1, 0x00163C76, true);
                FEngSetScript(GetPackageName(), 0x39F11E5C, 0x00163C76, true);
            }
            WorkingCareerRecord->WaiveIncractions(GInfractionManager::Get().GetInfractions());
        }
        bool not_enough_cash = !paid_with_marker && AmountToPay > AmountPlayerHas;
        FEImpoundData::eImpoundReasons impound_reason = FEImpoundData::IMPOUND_REASON_NONE;
        unsigned int message_hash = 0;
        if (bStrikeLimitReached)
        {
            message_hash = 0x78F0E298;
            impound_reason = FEImpoundData::IMPOUND_REASON_STRIKE_LIMIT_REACHED;
        }
        else if (not_enough_cash)
        {
            message_hash = 0x1ECFFA6E;
            impound_reason = FEImpoundData::IMPOUND_REASON_INSUFFICIENT_FUNDS;
        }
        if (message_hash)
        {
            WorkingCareerRecord->TheImpoundData.BecomeImpounded(impound_reason);
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601, 0x34DC1BEC, message_hash);
        }
        else
            cFEng::Get()->QueuePackageSwitch("Car_Select.fng", paid_with_marker ? 0 : 0x100, 0, false);
        break;
    }
    case 0x34DC1BEC:
        cFEng::Get()->QueuePackageSwitch("Car_Select.fng", 0x200, 0, false);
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
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x2347122Au));
    BustedTexture=CalcBustedTexture();
    unsigned int textureHash=BustedTexture;
    FEngSetTextureHash(FEngFindImage(GetPackageName(),0x2347122Au),textureHash);
    textureHash=BustedTexture;
    eLoadStreamingTexture(&textureHash,1,TextureLoadedCallback,reinterpret_cast<unsigned int>(this),0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    WorkingCareerRecord=stable->GetCareerRecordByHandle(
        stable->GetCarRecordByHandle(FEDatabase->GetCareerSettings()->GetCurrentCar())->CareerHandle);
    FEInfractionsData scott_says_i_should_call_this_previous_infractions_and_phil_needs_to_have_it_spelled_correctly(
        GInfractionManager::Get().GetInfractions());
    int this_pursuit_cost=static_cast<int>(scott_says_i_should_call_this_previous_infractions_and_phil_needs_to_have_it_spelled_correctly.GetFineValue());
    FEPrintf(GetPackageName(),0xBD66334Au,"%$d",this_pursuit_cost);
    unsigned short numInfractions=scott_says_i_should_call_this_previous_infractions_and_phil_needs_to_have_it_spelled_correctly.NumInfractions();
    FEPrintf(GetPackageName(),0xB967F64Du,"%d",numInfractions);
    FEPrintf(GetPackageName(),0xA4C79522u,"%$d",
        WorkingCareerRecord->GetInfractions(true).GetFineValue()-static_cast<unsigned int>(this_pursuit_cost));
    FEPrintf(GetPackageName(),0x5344F2A6u,"%d",
        static_cast<int>(WorkingCareerRecord->GetInfractions(true).NumInfractions())-numInfractions);
    bHasMarker=TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0)>0;
    FEPrintf(GetPackageName(),0x5B875870u,"%d",TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0));
    FEPrintf(GetPackageName(),0xEA8AECD9u,"%d",TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_GET_OUT_OF_JAIL,0));
    if (!bHasMarker) {
        FEngSetScript(GetPackageName(),0xF9363F30u,0x00163C76u,true);
        FEngSetScript(GetPackageName(),0x6B6973C1u,0x00163C76u,true);
        FEngSetScript(GetPackageName(),0x39F11E5Cu,0x00163C76u,true);
        FEngSetButtonState(GetPackageName(),0xB8A7C6CCu,false);
    } else FEngSetScript(GetPackageName(),0x39F11E5Cu,0x6EBBFB68u,true);
    AmountToPay=static_cast<int>(WorkingCareerRecord->GetInfractions(true).GetFineValue());
    FEPrintf(GetPackageName(),0x854AF1F4u,"%$d",AmountToPay);
    AmountPlayerHas=FEDatabase->GetCareerSettings()->GetCash();
    FEPrintf(GetPackageName(),0x1930B057u,"%$d",AmountPlayerHas);
}
