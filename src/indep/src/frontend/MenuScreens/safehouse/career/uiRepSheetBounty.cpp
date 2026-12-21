#include "uiRepSheetBounty.hpp"
#include <new>
#include "../../../../Gameplay/GManager.h"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
char* GetLocalizedString(unsigned int);
#pragma bss_seg(".bss$184")
unsigned int theMarker;
#pragma bss_seg(MW_ZERO_SECTION)

#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../Main/Event.h"
#include <cstdarg>
int FEngMapJoyParamToJoyport(int feng_param);
#include "../../../RaceStarter.hpp"
class ERaceSheetOff : public Event
{
public:
    struct StaticData : public Event::StaticData {};
    ERaceSheetOff();
    virtual ~ERaceSheetOff();
    virtual const char* GetEventName() const;
};
// Original CPP-local static interfaces and SubTitler declaration are repeated.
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

// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../../SubTitle.hpp"
#include "../../common/FEAnyTutorialScreen.hpp"
#include "../../ingame/InGameTutorialScreen.hpp"
// Original spelling is unavailable for PC data8F3228; declaration only.
extern const char* const bountyTutorialMovie = "bounty_tutorial";

// PC 0052FFC0. The native icon lookup precedes the selected-datum guard.
void uiRepSheetBounty::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();
    const char* currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x5A856A34u),"%d",GetCurrentDatumNum()+1);
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0x2D4D22C8u),"%d",GetNumDatum());
    currentPackageName=GetPackageName();
    unsigned int amount=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    FEPrintf(currentPackageName,static_cast<int>(0xB514E2D8u),"%s %$d",GetLocalizedString(0xCE6B99B1u),amount);
    amount=FEDatabase->GetCareerSettings()->CurrentCash;
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(0xF91A59F6u),"%s %$d",GetLocalizedString(0x073B79E0u),amount);
    int markerTag=GManager::Get().GetBountySpawnMarkerTag(static_cast<unsigned int>(GetCurrentDatumNum()));
    currentPackageName=GetPackageName();
    FEngSetTextureHash(currentPackageName,0xF97EC5D5u,FEDatabase->GetBountyIconHash(static_cast<unsigned int>(markerTag)));
    if (!GetCurrentDatum()) return;
    unsigned int message=GetCurrentDatum()->IsLocked()?0xC5DD9D68u:0x38091FA1u;
    cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
    currentPackageName=GetPackageName();
    unsigned int entryIndex=static_cast<unsigned int>(GetCurrentDatumNum()+1);
    FEngSetLanguageHash(currentPackageName,0x028049D6u,FEDatabase->GetBountyDescHash(entryIndex));
    for (int i=0;i<GetNumSlots();++i) {
        ArrayDatum* datum=GetDatumAt(GetStartDatumNum()+i);
        unsigned int check_hash=FEngHashString("CHECK_%d",i+1);
        FEngSetTextureHash(GetPackageName(),check_hash,0x0018ED48u);
        if (datum) FEngSetInvisible(GetPackageName(),check_hash);
    }
}

// PC 00552570. Bounty warps before creating ERaceSheetOff; this order is intentional.
void uiRepSheetBounty::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    int oldDatum=GetCurrentDatumNum();
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg) {
    case 0x0C407210u:
        {
            ArrayDatum* selectedEntry=GetCurrentDatum();
            if (GetNumDatum()>0 && !selectedEntry->IsLocked()) {
                if (!bIsInGame) {
                    int port=FEngMapJoyParamToJoyport(static_cast<int>(param1));
                    FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));
                }
                const char* dialog=bIsInGame?"InGameDialog.fng":"";
                DialogInterface::ShowTwoButtons(GetPackageName(),dialog,dialog_alert,
                    0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,
                    first_dialog_button2,0xCD195D0Bu);
            }
        }
        break;
    case 0x911AB364u:
        if (bIsInGame)
            cFEng::Get()->QueuePackageSwitch("InGameReputationOverview.fng",1,0,false);
        else
            cFEng::Get()->QueuePackageSwitch("SafeHouseReputationOverview.fng",0,0,false);
        break;
    case 0x72619778u:
    case 0x911C0A4Bu:
    case 0x9120409Eu:
    case 0xB5971BF1u:
        if (oldDatum!=GetCurrentDatumNum() && GetCurrentDatum()) RefreshTrack();
        break;
    case 0xC519BFC3u:
        if (!bIsInGame) {
            pcMoviePreview=true;
            FEngSetScript(GetPackageName(),0x99344537u,0x0016A259u,true);
            FEAnyTutorialScreen::LaunchMovie(bountyTutorialMovie,GetPackageName());
        }
        break;
    case 0xC3960EB9u:
        if (pcMoviePreview) {
            pcMoviePreview=false;
            FEngSetScript(GetPackageName(),0x99344537u,0x001744B3u,true);
        } else if (bIsInGame) {
            FEngSetVisible("InGameBackground.fng",0x2716CDBFu);
            GManager::Get().WarpToMarker(theMarker,true);
            new ERaceSheetOff();
        } else {
            GManager::Get().OverrideFreeRoamStartMarker(theMarker);
            GManager::Get().QueueFreeRoamPursuit(0.0f);
            RaceStarter::StartCareerFreeRoam();
        }
        break;
    case 0xC98356BAu:
        if (TrackMapStreamer) TrackMapStreamer->UpdateAnimation();
        break;
    case 0xD05FC3A3u:
        {
            CareerSettings* career=FEDatabase->GetCareerSettings();
            if ((career->SpecialFlags&0x400u)==0) {
                if (bIsInGame) {
                    delete TrackMapStreamer;
                    TrackMapStreamer=0;
                    InGameAnyTutorialScreen::LaunchMovie(bountyTutorialMovie,GetPackageName());
                    FEngSetInvisible("InGameBackground.fng",0x2716CDBFu);
                } else {
                    FEAnyTutorialScreen::LaunchMovie(bountyTutorialMovie,GetPackageName());
                }
                FEngSetScript(GetPackageName(),0x99344537u,0x0016A259u,true);
                const char* currentPackageName=GetPackageName();
                FEngSetInvisible(currentPackageName,FEngHashString("TRACK_MAP"));
                career->SpecialFlags|=0x400u;
            } else {
                cFEng::Get()->SendGameNotification(0xC3960EB9u,GetPackageName(),0xFFu);
            }
        }
        break;
    }
}

// PC 00548300. Each manager and streamer is read again after the preceding call.
void uiRepSheetBounty::RefreshTrack()
{
    if (!GetCurrentDatum()) return;
    bVector2 position;
    float rotation=0.0f;
    if (TrackMapStreamer) {
        TrackMapStreamer->Init(0,TrackMap,0,0);
        TrackMapStreamer->ResetZoom(false);
    }
    unsigned int marker=GManager::Get().GetBountySpawnMarker(
        static_cast<unsigned int>(static_cast<BountyDatum*>(GetCurrentDatum())->index));
    GManager::Get().CalcMapCoordsForMarker(marker,position,rotation);
    if (TrackMapStreamer) {
        TrackMapStreamer->PanTo(position);
        bVector2 zoom(0.27f, 0.27f);
        TrackMapStreamer->ZoomTo(zoom);
    }
    FEngSetRotationZ(FEngResolvePackageObject(GetPackageName(),0xAF51DD73u),rotation);
}

// PC 005529F0. PC hides nine check marks and filters the ordered locations by bin.
void uiRepSheetBounty::Setup()
{
    ClearData();
    unsigned int bin=FEDatabase->GetCareerSettings()->CurrentBin;
    for (int i=0;i<9;) {
        unsigned int lookupHash=FEngHashString("CHECK_%d",++i);
        FEngSetInvisible(GetPackageName(),lookupHash);
    }
    for (unsigned int i=0;i<GManager::Get().GetNumBountySpawnMarkers();++i)
        orderedList[GManager::Get().GetBountySpawnMarkerTag(i)-1]=static_cast<char>(i);
    for (unsigned int i=0;i<GManager::Get().GetNumBountySpawnMarkers();++i) {
        if (i<4 || (i<8 && bin<=12) || bin<=8) {
            void* allocation=::operator new(sizeof(BountyDatum),__FILE__,__LINE__);
            BountyDatum* datum=0;
            if (allocation) {
                const unsigned int index=static_cast<unsigned int>(static_cast<int>(static_cast<signed char>(orderedList[i])));
                const unsigned int description=FEDatabase->GetBountyHeaderHash(i+1);
                const unsigned int icon=FEDatabase->GetBountyIconHash(i+1);
                datum=::new (allocation) BountyDatum(icon,description,index);
            }
            AddDatum(datum);
        }
    }
    SetDescLabel(0xB5117FDEu);
    SetInitialPosition(0);
    RefreshTrack();
    RefreshHeader();
}

void BountyDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if (msg==0x0C407210u) theMarker=GManager::Get().GetBountySpawnMarker(static_cast<unsigned int>(index));
}

eMenuSoundTriggers uiRepSheetBounty::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    if(msg==0x7B6B89D7u && bIsInGame) return static_cast<eMenuSoundTriggers>(-1);
    return GetCurrentDatum()->IsLocked()?static_cast<eMenuSoundTriggers>(7):maybe;
}

#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>

uiRepSheetBounty::uiRepSheetBounty(ScreenConstructorData* sd)
    : ArrayScrollerMenu(sd,3,3,true),bIsInGame(sd->Arg!=0),TrackMapStreamer(0),TrackMap(0),pcMoviePreview(false)
{
    TrackMapStreamer=::new (__FILE__,__LINE__) UITrackMapStreamer();
    for (int index=0;index<static_cast<int>(static_cast<unsigned int>(GetWidth())*static_cast<unsigned int>(GetHeight()));++index)
    {
        const char* package=GetPackageName();
        unsigned int hash=FEngHashString("EVENT_ICON_%d",index+1);
        FEImage* image=FEngLookupImage(package,hash);
        if (image) AddSlot(::new ("ImageArraySlot", 0) ImageArraySlot(image));
    }
    const char* package=GetPackageName();
    unsigned int hash=FEngHashString("TRACK_MAP");
    TrackMap=static_cast<FEMultiImage*>(FEngLookupObject(package,hash));
    FEngSetLanguageHash(GetPackageName(),0xBDE82FCCu,bIsInGame?0x6DDFA694u:0xE451941Eu);
    Setup();
}
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(UITrackMapStreamer)==208,"Track map native allocation");
static_assert(sizeof(ImageArraySlot)==20,"Image slot native allocation");
#endif
