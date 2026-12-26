#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "uiRepSheetBounty.hpp"
#include <new>
#include "../../../../Gameplay/GManager.h"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
char* GetLocalizedString(unsigned int string_label);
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


#include "../../../SubTitle.hpp"
#include "../../common/FEAnyTutorialScreen.hpp"
#include "../../ingame/InGameTutorialScreen.hpp"

extern const char* const bountyTutorialMovie = "bounty_tutorial";


void uiRepSheetBounty::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();
    const char* currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(FE_REP_SHEET_CURRENT_ENTRY),"%d",GetCurrentDatumNum()+1);
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(FE_REP_SHEET_ENTRY_TOTAL),"%d",GetNumDatum());
    currentPackageName=GetPackageName();
    unsigned int amount=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    FEPrintf(currentPackageName,static_cast<int>(FE_REP_SHEET_BOUNTY_VALUE),"%s %$d",GetLocalizedString(FE_TEXT_REP_SHEET_BOUNTY_BOUNTY),amount);
    amount=FEDatabase->GetCareerSettings()->CurrentCash;
    currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(FE_REP_SHEET_CASH_VALUE),"%s %$d",GetLocalizedString(FE_TEXT_CASH),amount);
    int markerTag=GManager::Get().GetBountySpawnMarkerTag(static_cast<unsigned int>(GetCurrentDatumNum()));
    currentPackageName=GetPackageName();
    FEngSetTextureHash(currentPackageName,FE_REP_SHEET_BOUNTY_ICON,FEDatabase->GetBountyIconHash(static_cast<unsigned int>(markerTag)));
    if (!GetCurrentDatum()) return;
    unsigned int message=GetCurrentDatum()->IsLocked()?FE_KEY_SHOW_LOCK:FE_KEY_HIDE_LOCK;
    cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
    currentPackageName=GetPackageName();
    unsigned int entryIndex=static_cast<unsigned int>(GetCurrentDatumNum()+1);
    FEngSetLanguageHash(currentPackageName,FE_KEY_BLURB,FEDatabase->GetBountyDescHash(entryIndex));
    for (int i=0;i<GetNumSlots();++i) {
        ArrayDatum* datum=GetDatumAt(GetStartDatumNum()+i);
        unsigned int check_hash=FEngHashString("CHECK_%d",i+1);
        FEngSetTextureHash(GetPackageName(),check_hash,FE_KEY_LOCK);
        if (datum) FEngSetInvisible(GetPackageName(),check_hash);
    }
}


void uiRepSheetBounty::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    int oldDatum=GetCurrentDatumNum();
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg) {
    case FE_KEY_BUTTON_PRESSED:
        {
            ArrayDatum* selectedEntry=GetCurrentDatum();
            if (GetNumDatum()>0 && !selectedEntry->IsLocked()) {
                if (!bIsInGame) {
                    int port=FEngMapJoyParamToJoyport(static_cast<int>(param1));
                    FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));
                }
                const char* dialog=bIsInGame?"InGameDialog.fng":"";
                DialogInterface::ShowTwoButtons(GetPackageName(),dialog,dialog_alert,
                    FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,
                    first_dialog_button2,FE_TEXT_CONFIRM_JUMP_TO_PURSUIT);
            }
        }
        break;
    case FE_KEY_PAD_BACK:
        if (bIsInGame)
            cFEng::Get()->QueuePackageSwitch("InGameReputationOverview.fng",1,0,false);
        else
            cFEng::Get()->QueuePackageSwitch("SafeHouseReputationOverview.fng",0,0,false);
        break;
    case FE_KEY_PAD_UP:
    case FE_KEY_PAD_DOWN:
    case FE_MSG_PAD_LEFT:
    case FE_MSG_PAD_RIGHT:
        if (oldDatum!=GetCurrentDatumNum() && GetCurrentDatum()) RefreshTrack();
        break;
    case FE_MSG_PAD_BUTTON4:
        if (!bIsInGame) {
            pcMoviePreview=true;
            FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_HIDE,true);
            FEAnyTutorialScreen::LaunchMovie(bountyTutorialMovie,GetPackageName());
        }
        break;
    case FE_KEY_MOVIE_PLAYBACK_FINISHED:
        if (pcMoviePreview) {
            pcMoviePreview=false;
            FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_INIT,true);
        } else if (bIsInGame) {
            FEngSetVisible("InGameBackground.fng",FE_KEY_BACKGROUND);
            GManager::Get().WarpToMarker(theMarker,true);
            new ERaceSheetOff();
        } else {
            GManager::Get().OverrideFreeRoamStartMarker(theMarker);
            GManager::Get().QueueFreeRoamPursuit(0.0f);
            RaceStarter::StartCareerFreeRoam();
        }
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (TrackMapStreamer) TrackMapStreamer->UpdateAnimation();
        break;
    case dialog_message_yes:
        {
            CareerSettings* career=FEDatabase->GetCareerSettings();
            if ((career->SpecialFlags&FE_TUTORIAL_FLAG_BOUNTY_UINT)==0) {
                if (bIsInGame) {
                    delete TrackMapStreamer;
                    TrackMapStreamer=0;
                    InGameAnyTutorialScreen::LaunchMovie(bountyTutorialMovie,GetPackageName());
                    FEngSetInvisible("InGameBackground.fng",FE_KEY_BACKGROUND);
                } else {
                    FEAnyTutorialScreen::LaunchMovie(bountyTutorialMovie,GetPackageName());
                }
                FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_HIDE,true);
                const char* currentPackageName=GetPackageName();
                FEngSetInvisible(currentPackageName,FEngHashString("TRACK_MAP"));
                career->SpecialFlags|=FE_TUTORIAL_FLAG_BOUNTY_UINT;
            } else {
                cFEng::Get()->SendGameNotification(FE_KEY_MOVIE_PLAYBACK_FINISHED,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
            }
        }
        break;
    }
}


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
    FEngSetRotationZ(FEngResolvePackageObject(GetPackageName(),FE_REP_SHEET_ROTATING_ICON),rotation);
}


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
    SetDescLabel(FE_REP_SHEET_BOUNTY_DESCRIPTION);
    SetInitialPosition(0);
    RefreshTrack();
    RefreshHeader();
}

void BountyDatum::NotificationMessage(unsigned int msg,FEObject* pObj ,unsigned int param1 ,unsigned int param2 )
{
    if (msg==FE_KEY_BUTTON_PRESSED) theMarker=GManager::Get().GetBountySpawnMarker(static_cast<unsigned int>(index));
}

eMenuSoundTriggers uiRepSheetBounty::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    if(msg==FE_SOUND_ACCEPT && bIsInGame) return static_cast<eMenuSoundTriggers>(-1);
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
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_BOUNTY_TITLE,bIsInGame?FE_TEXT_BOUNTY_UPPER:FE_KEY_REP_SHEET_BOUNTY);
    Setup();
}
#if UINTPTR_MAX == 0xffffffffu


#endif
