#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "uiEATraxJukebox.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../feng/FEString.h"
#include "../../../../Generated/Messages/MControlPathfinder.h"
#include <cstring>
char* GetLocalizedString(unsigned int string_label);
unsigned int UIEATraxScreen::GetPlaybilityString(unsigned char playability)
{
    switch(playability) { case 0:return FE_TEXT_OFF;case 1:return FE_TEXT_MENU;case 2:return FE_TEXT_RACING;case 3:return FE_TEXT_EA_TRAX_JUKEBOX_ALL;default:return 0; }
}
unsigned int UIEATraxScreen::GetStateString(unsigned char state)
{
    switch(state) { case 0:return FE_TEXT_SEQUENTIAL;case 1:return FE_TEXT_RANDOM;default:return 0; }
}

bool UIEATraxScreen::OptionsDidNotChange()
{
    UserProfile* profile=FEDatabase->GetUserProfile(0);
    bool equal=std::memcmp(profile->Playlist,OriginalPlaylist,static_cast<unsigned int>(NumSongs)*8u)==0;
    return equal & (profile->GetOptions()->TheAudioSettings.PlayState==originalPlayState_);
}

void UIEATraxScreen::RestoreOriginals()
{
    std::memcpy(FEDatabase->GetUserProfile(0)->Playlist,OriginalPlaylist,static_cast<unsigned int>(NumSongs)*8u);
    FEDatabase->GetUserProfile(0)->GetOptions()->TheAudioSettings.PlayState=originalPlayState_;
}

void UIEATraxScreen::RefreshHeader()
{
    unsigned int hash=GetStateString(static_cast<unsigned char>(FEDatabase->GetAudioSettings()->PlayState));
    FEngAssignStringLanguage(trackOrder,hash);
}

#pragma optimize("s", on)
void UIEATraxScreen::ScrollOrderState(unsigned int msg )
{
    AudioSettings* settings=FEDatabase->GetAudioSettings();
    settings->PlayState=static_cast<unsigned char>(settings->PlayState)==0?1:0;
    RefreshHeader();MControlPathfinder(true,0,0,0).Send("EATraxInit");
}
#pragma optimize("", on)

void UIEATraxScreen::ScrollTracks(unsigned int msg)
{
    if (msg==FE_KEY_PAD_UP) { if (!Tracks.IsAtHead()) Tracks.ScrollPrev(); }
    else if (!Tracks.IsAtTail()) Tracks.ScrollNext();
}

void UIEATraxScreen::ScrollTrackPlayability(unsigned int msg)
{
    JukeboxEntry* playlist=FEDatabase->GetUserProfile(0)->Playlist;
    JukeBoxScrollerDatum* datum=static_cast<JukeBoxScrollerDatum*>(Tracks.GetSelectedDatum());
    unsigned int index=datum->SongIndex;JukeboxEntry* entry=0;
    for (int i=0;i<NumSongs;++i) { entry=&playlist[i];if (entry->SongIndex==index) break; }
    int value=entry->PlayabilityField;
    if (msg==FE_MSG_PAD_LEFT) { if (--value<0) value=3; }
    else if (msg==FE_MSG_PAD_RIGHT) { if (++value>3) value=0; }
    entry->PlayabilityField=static_cast<unsigned char>(value);datum->PlayabilityField=static_cast<unsigned char>(value);
    ScrollerDatumNode* node=datum->Strings.GetTail();
    FEngSNPrintf(node->String,128,GetLocalizedString(GetPlaybilityString(entry->PlayabilityField)));
    Tracks.Update(true);MControlPathfinder(true,0,0,0).Send("EATraxInit");
}

#pragma optimize("s", on)
#pragma auto_inline(off)
void UIEATraxScreen::ReInsertSong()
{
    JukeboxEntry* playlist=FEDatabase->GetUserProfile(0)->Playlist;
    ScrollerDatum* datum=Tracks.GetFirstDatum();
    for (int i=0;i<NumSongs;++i) {
        JukeBoxScrollerDatum* song=static_cast<JukeBoxScrollerDatum*>(datum);
        playlist[i].SongIndex=song->SongIndex;playlist[i].PlayabilityField=song->PlayabilityField;
        datum=datum->GetNext();
    }
    MControlPathfinder(true,0,0,0).Send("EATraxInit");
}
#pragma auto_inline(on)
#pragma optimize("", on)

void UIEATraxScreen::MoveTrack(unsigned int msg)
{
    Tracks.GetSelectedSlotIndex();
    if (msg==FE_KEY_PAD_UP) Tracks.MovePrev();else if (msg==FE_KEY_PAD_DOWN) Tracks.MoveNext();
    int num=1;ScrollerDatum* datum=Tracks.GetFirstDatum();
    while (datum!=Tracks.GetLastDatum()) {
        ScrollerDatumNode* node=datum->Strings.GetHead();
        if (node) { FEngSNPrintf(node->String,8,"%.2d",num);++num; }
        datum=datum->GetNext();
    }
    Tracks.Update(true);ReInsertSong();
}

#include "../../../../eaxsound/EAXSoundTypes.h"


#pragma optimize("s", on)
void UIEATraxScreen::PreviewSong()
{
    JukeBoxScrollerDatum* selectedTrack=static_cast<JukeBoxScrollerDatum*>(Tracks.GetSelectedDatum());
    int path_event=Songs[selectedTrack->SongIndex]->PathEvent;
    MControlPathfinder(true,path_event,0,0).Send("Pathfinder5");
}
#pragma optimize("", on)

#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>
#include <cstdarg>
unsigned int FEngHashString(const char* fmt,...);
void GetLocalizedString(char* buffer,unsigned int bufsize,unsigned int string_label);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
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

UIEATraxScreen::UIEATraxScreen(ScreenConstructorData* sd)
    : MenuScreen(sd), Tracks(GetPackageName(),"ARRAY_SCROLL_REGION","ScrollBar",true,true,false,true)
{
    NumSlots=4;
    NumSongs=static_cast<int>(Songs.size());
    bTrackGrabbed=false;
    Tracks.SetClickToSelectMode(true);
    Tracks.SetMouseDownMsg(1);
    trackOrder=FEngResolvePackageString(GetPackageName(),FE_KEY_JUKEBOX_TRACK_ORDER);
    JukeboxEntry* playlist=FEDatabase->GetUserProfile(0)->Playlist;
    OriginalPlaylist=::new (__FILE__,__LINE__) JukeboxEntry[NumSongs];
    std::memcpy(OriginalPlaylist,playlist,static_cast<unsigned int>(NumSongs)*8u);
    originalPlayState_=FEDatabase->GetUserProfile(0)->GetOptions()->TheAudioSettings.PlayState;
    SetupSongList();
}

UIEATraxScreen::~UIEATraxScreen()
{
    ::delete[] OriginalPlaylist;
}

void UIEATraxScreen::AddTrackSlot(ScrollerSlot* slot,unsigned int baseHash,int num)
{
    FEObject* string=FEngFindObject(GetPackageName(),baseHash+static_cast<unsigned int>(num));
    slot->AddData(string);
}

void UIEATraxScreen::SetupSongList()
{
    for (int i=0;i<NumSlots;++i)
    {
        JukeBoxScrollerSlot* slot=::new (__FILE__,__LINE__) JukeBoxScrollerSlot();
        slot->SetBacking(FEngLookupObject(GetPackageName(),FEngHashString("MOUSE_REGION_%d",i+1)));
        slot->AddData(FEngLookupObject(GetPackageName(),FE_KEY_JUKEBOX_TRACK_TITLE+static_cast<unsigned int>(i)));
        slot->AddData(FEngLookupObject(GetPackageName(),FE_KEY_JUKEBOX_ARTIST+static_cast<unsigned int>(i)));
        slot->AddData(FEngLookupObject(GetPackageName(),FE_KEY_JUKEBOX_ALBUM+static_cast<unsigned int>(i)));
        slot->AddData(FEngLookupObject(GetPackageName(),FE_KEY_JUKEBOX_MODE+static_cast<unsigned int>(i)));
        slot->AddData(FEngLookupObject(GetPackageName(),FE_KEY_JUKEBOX_POSITION+static_cast<unsigned int>(i)));
        Tracks.AddSlot(slot);
    }
    for (int i=0;i<NumSongs;++i)
    {
        JukeBoxScrollerDatum* datum=::new (__FILE__,__LINE__) JukeBoxScrollerDatum();
        Tracks.AddData(datum);
        char num_string[8];
        FEngSNPrintf(num_string,8,"%.2d",i+1);
        datum->AddData(num_string,0);
        JukeboxEntry* playlist=FEDatabase->GetUserProfile(0)->Playlist;
        datum->AddData(Songs[playlist[i].SongIndex]->Artist,0);
        datum->AddData(Songs[playlist[i].SongIndex]->SongName,0);
        datum->AddData(Songs[playlist[i].SongIndex]->Album,0);
        datum->SongIndex=playlist[i].SongIndex;
        datum->PlayabilityField=playlist[i].PlayabilityField;
        char playability_string[128];
        GetLocalizedString(playability_string,128,GetPlaybilityString(datum->PlayabilityField));
        datum->AddData(playability_string,0);
    }
    Tracks.Update(true);
    RefreshHeader();
}

void UIEATraxScreen::NotificationMessage(unsigned int msg,FEObject* pObject ,unsigned int Param1 ,unsigned int Param2 )
{
    switch(msg)
    {
    case FE_KEY_INIT_COMPLETE: Tracks.HighlightSelected();break;
    case FE_KEY_PAD_LTRIGGER:
    case FE_KEY_PAD_RTRIGGER: ScrollOrderState(msg);break;
    case FE_KEY_PAD_UP:
    case FE_KEY_PAD_DOWN:
        if (bTrackGrabbed) MoveTrack(msg);else ScrollTracks(msg);
        break;
    case FE_KEY_REVERT:
        RestoreOriginals();
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
        break;
    case FE_KEY_PAD_BACK:
        if (OptionsDidNotChange())
            cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
        else
            DialogInterface::ShowTwoButtons(GetPackageName(),"Dialog.fng",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_KEY_REVERT,dialog_message_no,dialog_message_no,first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_DISCARD_CHANGES));
        MControlPathfinder(true,0,0,0).Send("EATraxInit");
        break;
    case FE_MSG_PAD_LEFT:
    case FE_MSG_PAD_RIGHT: ScrollTrackPlayability(msg);break;
    case FE_KEY_UPDATE_MOUSE_SELECTION: if (!bTrackGrabbed) Tracks.UpdateMousePC();break;
    case FE_MSG_PAD_BUTTON4: PreviewSong();break;
    case FE_MSG_PAD_BUTTON5: bTrackGrabbed=!bTrackGrabbed;break;
    case FE_KEY_EXIT_COMPLETE:
        MControlPathfinder(true,FE_PATHFINDER_EVENT_UNSPECIFIED,0,0).Send("EATraxInit");
        {
            cFrontendDatabase* database=FEDatabase;
            database->SetOptionsDirty(database->IsOptionsDirty() || !OptionsDidNotChange());
        }
        cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
        break;
    }
}

#if UINTPTR_MAX == 0xffffffffu




#endif
