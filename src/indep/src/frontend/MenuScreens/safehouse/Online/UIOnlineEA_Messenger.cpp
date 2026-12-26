#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../database/RaceDB.hpp"
#include "../../../FEPackageManager.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include <OnlineFEObjects.hpp>
#include "../../../../feng/FEString.h"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../online/LobbyGameSessions.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);
char* GetTranslatedString(int label_hash);
BuddySettings EA_Messenger_GetBuddySettings(HLBBudT* pBuddy);
extern BuddySettings gBuddySettings;
extern const char* const g_GameRoomName;
extern Timer MessengerCreationTimer;
extern int gVOIP_InviteState;
extern const char* gNewBuddyName;
extern int gBuddyListHasChanged;
void DisplayHLBerrorType(const char* pkgName,int errorNum);
struct BuddyApiUserT { char name[17],domain[5],product[17]; };
extern "C" {
    int HLBListClearGroup(HLBApiRefT* api);
    int HLBListSort(HLBApiRefT* api);
    int HLBApiFindUsers(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
    int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
    int HLBListAddToGroup(HLBApiRefT* api,const char* name);
    int HLBListRemoveFromGroup(HLBApiRefT* api,const char* name);
    BuddyApiUserT* HLBApiUserFound(HLBApiRefT* api,int index);
    char* HLBBudGetTitle(HLBBudT* buddy);
}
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
class UIOnlineEA_Messenger : public MenuScreen
{
public:
    UIOnlineEA_Messenger(ScreenConstructorData* sd);
    ~UIOnlineEA_Messenger() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    class BuddySlot : public ScrollerSlot {
    public:
        ~BuddySlot() ;
        int m_slotIndex;
    };
    class BuddyScrollerData : public ScrollerDatum {
    public:
        BuddyScrollerData();
        ~BuddyScrollerData() ;
        char buddyName[32];
        int m_count;
        bool m_isOnline;
    };
    void Setup();
    unsigned int PopulateFriendList(bool init);
    void InititalizeBuddyList();
    void SearchForUser(const char* name);
    void SearchForUserCB(int op,int status);
    void UpdateBuddyCount();
    void ScrollBuddys(int direction);
    BuddySettings getThisBuddysSettings(int index);
    BuddySettings getThisBuddysSettings(const char* name);
    void ShowBuddyOptions(bool isNewBuddy);
    void AddBuddyToGroup();
    void RemoveBuddyFromGroup();
    void BuddyListChangeCB(int op,int status);
    void SetBuddyIconState(int index,BuddySettings buddySettings);
    BuddySettings GetNextBuddyFromList();
    void SetHeading();
    bool TestSearchStringLength();
    void UpdateAllBuddyIcons();
    void UpdateMousePC();
    void UpdateBuddyPresenceDisplay(BuddySettings buddySettings);
    int msgHandle;
    bool m_complete,m_exitToParent;
    int m_buddyCount;
    HLBBudT* m_pBuddyData;
    int m_currentBuddyIndex;
    bool m_inKeyboardMode;
    Scrollerina m_buddyScroller;
    bool m_haveUnreadMsgs;
    int m_currentBuddyListView,m_buddyListIndex,m_usedCount,m_buddyListStartIndex;
    bool m_enteringChallenge,m_haveGameInvites;
    FEString m_dummyString;
    FEImage *actionImage0,*actionImage1,*actionImage2,*actionImage3,
            *actionImage4,*actionImage5,*actionImage6,*actionImage7;
    bool bWaitOneFrame;
    Timer m_iconUpdateTimer;
    int m_totalUnreadMsgs;
};
bool UIOnlineEA_Messenger::TestSearchStringLength()
{
    if(bStrLen(FEngGetEditedString())>=3 && FEngGetEditedString()[0]!=' ')return true;
    DialogInterface::ShowOneButton("","",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_MINIMUM_SEARCH_LENGTH));
    return false;
}

UIOnlineEA_Messenger::UIOnlineEA_Messenger(ScreenConstructorData* sd)
    : MenuScreen(sd),msgHandle(0),m_complete(false),m_exitToParent(false),m_buddyCount(0),
      m_currentBuddyIndex(0),m_inKeyboardMode(false),
      m_buddyScroller(GetPackageName(),"ScrollBar","ScrollBar",true,true,false,false),
      m_haveUnreadMsgs(false),m_currentBuddyListView(0),m_buddyListIndex(0),m_usedCount(0),
      m_buddyListStartIndex(0),m_enteringChallenge(false),m_haveGameInvites(false),m_dummyString(),
      bWaitOneFrame(false),m_iconUpdateTimer(),m_totalUnreadMsgs(0)
{
    MessengerCreationTimer=RealTimer;
    InititalizeBuddyList();
    UpdateBuddyCount();
    Setup();
    PopulateFriendList(true);
    m_iconUpdateTimer=RealTimer;
    if (cFEng::Get()->FindPackage(g_GameRoomName)) LobbyGameSessions::Instance().StartSessionChanges();
    m_buddyScroller.SetClickToSelectMode(true);
}

eMenuSoundTriggers UIOnlineEA_Messenger::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    if (msg!=FE_SOUND_ACCEPT) return maybe;
    if (m_usedCount>0) return maybe;
    return static_cast<eMenuSoundTriggers>(-1);
}

BuddySettings UIOnlineEA_Messenger::getThisBuddysSettings(int index)
{ return EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByIndex(index)); }

BuddySettings UIOnlineEA_Messenger::getThisBuddysSettings(const char* name)
{ return EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(name)); }

void UIOnlineEA_Messenger::InititalizeBuddyList()
{
    for (int i=1;i<8;++i) {
        const char* currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_NAME_%d",i)),"%s","");
        currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName,FEngHashString("STATUS_%d",i)),FE_KEY_HIDE,true);
    }
}

void UIOnlineEA_Messenger::UpdateBuddyCount()
{
    m_buddyCount=BuddyCore::instance()->getBuddyCount();
    BuddySettings pBuddySettings;
    for (int i=0;i<m_buddyCount;++i) {
        pBuddySettings=getThisBuddysSettings(i);
        if (pBuddySettings.unreadMsgCount && pBuddySettings.isRealBuddy) ++m_totalUnreadMsgs;
    }
    if (!m_totalUnreadMsgs) UpdateStatusIcons(0,false);
}

void UIOnlineEA_Messenger::Setup()
{
    char sztemp[32];
    const char* currentPackageName;
    for (int i=0;i<8;++i) {
        BuddySlot* slot=::new (__FILE__,__LINE__) BuddySlot;
        FEngSNPrintf(sztemp,32,"OPTION_NAME_%d",i+1);
        currentPackageName=GetPackageName();
        FEString* feString=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(feString);
        FEngSNPrintf(sztemp,32,"option_mouse_%d",i+1);
        currentPackageName=GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
        m_buddyScroller.AddSlot(slot);
        slot->m_slotIndex=i;
    }
    actionImage2=FEngLookupImage(GetPackageName(),static_cast<int>(FE_MESSENGER_ACTION_IMAGE2));
    actionImage3=FEngLookupImage(GetPackageName(),static_cast<int>(FE_MESSENGER_ACTION_IMAGE3));
    actionImage4=FEngLookupImage(GetPackageName(),static_cast<int>(FE_MESSENGER_ACTION_IMAGE4));
    actionImage5=FEngLookupImage(GetPackageName(),static_cast<int>(FE_KEY_UI_PC_GENERIC_BUTTON_SM2));
    actionImage6=FEngLookupImage(GetPackageName(),static_cast<int>(FE_KEY_UI_PC_GENERIC_BUTTON_SM3));
    actionImage7=FEngLookupImage(GetPackageName(),static_cast<int>(FE_KEY_UI_PC_GENERIC_BUTTON_SM4));
    actionImage0=FEngLookupImage(GetPackageName(),static_cast<int>(FE_GAME_ROOM_MATCH_PRIMARY));
    actionImage1=FEngLookupImage(GetPackageName(),static_cast<int>(FE_GAME_ROOM_MATCH_SECONDARY));
    FEngHideObject(FEngLookupObject(GetPackageName(),FE_KEY_BUTTON1));
    FEngHideObject(FEngLookupObject(GetPackageName(),FE_MESSENGER_ACTION_GROUP));
}

void UIOnlineEA_Messenger::ScrollBuddys(int direction)
{
    if (!m_usedCount) return;
    if (direction<0) m_buddyScroller.ScrollPrev();
    else if (direction>0) m_buddyScroller.ScrollNext();
    BuddySettings buddySettings=getThisBuddysSettings(static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum())->buddyName);
    UpdateBuddyPresenceDisplay(buddySettings);
    UpdateAllBuddyIcons();
}

void UIOnlineEA_Messenger::SetHeading()
{
    switch (m_currentBuddyListView) {
    case 1: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(FE_TEXT_FRIENDS_LIST));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 0: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(FE_TEXT_ALL));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 3: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(FE_TEXT_BLOCKED));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 2: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(FE_TEXT_FRIEND_REQUESTS));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 4: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(FE_TEXT_PLAYERS_LIST));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    }
}

void UIOnlineEA_Messenger::SetBuddyIconState(int index,BuddySettings buddySettings)
{
    unsigned int voipImageHash=FEngHashString("STATUS_%dA",index+1);
    unsigned int statusImageHash=FEngHashString("STATUS_%d",index+1);
    unsigned int flagHash=FEngHashString("GROUP_FLAG_%d",index+1);
    FEngApplyScript(GetPackageName(),voipImageHash,FE_KEY_HIDE,true);
    FEngApplyScript(GetPackageName(),statusImageHash,FE_KEY_HIDE,true);
    FEngApplyScript(GetPackageName(),flagHash,FE_KEY_HIDE,true);
    bool showVoipImage=false;
    bool showStatusImage=false;
    if (!buddySettings.buddyName[0]) return;
    if (buddySettings.isInGroup) FEngApplyScript(GetPackageName(),flagHash,FE_KEY_SHOW,true);
    const char* currentPackageName;
    if (buddySettings.IsIWannaBeHisBuddy) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_FRIEND_SENT"));
        showStatusImage=true;
    }
    if (buddySettings.unreadMsgCount) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_MAIL"));
        showStatusImage=true;m_haveUnreadMsgs=true;
    }
    if (buddySettings.IsWannaBeMyBuddy) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_FRIEND"));
        showStatusImage=true;
    }
    if (buddySettings.isRealBuddy && (buddySettings.IWannaPlayBuddy || (buddySettings.gameInviteFlags&ROSTER_FLAG_GAME_INVITE_SENT))) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_CHALLENGE_SENT"));
        showStatusImage=true;
    }
    if (!FEDatabase->GetOnlineSettings()->AppearOffline && buddySettings.isRealBuddy) {
        if (buddySettings.BuddyWantsToPlay) {
            currentPackageName=GetPackageName();
            FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_CHALLENGE"));
            showStatusImage=true;m_haveGameInvites=true;
        }
        if (buddySettings.gameInviteFlags&BUDDY_NOTICE_RECEIVED) {
            currentPackageName=GetPackageName();
            FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_CHALLENGE"));
            showStatusImage=true;m_haveGameInvites=true;
        }
        if (gVOIP_InviteState==2 && BuddyCore::instance()->DoIHaveAVOIPInviteFromThisBuddy(buddySettings.buddyName)) {
            currentPackageName=GetPackageName();
            FEngSetTextureHash(currentPackageName,voipImageHash,FEHashUpper("OL_VOICE_REQUEST"));
            showVoipImage=true;m_haveGameInvites=true;
        }
    } else if ((buddySettings.BuddyWantsToPlay || (buddySettings.gameInviteFlags&BUDDY_NOTICE_RECEIVED)) && gBuddySettings.isRealBuddy) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_CHALLENGE"));
        showStatusImage=true;m_haveGameInvites=true;
    }
    if (buddySettings.isBlocked) {
        currentPackageName=GetPackageName();
        FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_BLOCKED"));
        showStatusImage=true;
    }
    if (showVoipImage && buddySettings.IsSameProduct)
        FEngSetScript(GetPackageName(),voipImageHash,FE_KEY_SHOW,true);
    if (showStatusImage) FEngApplyScript(GetPackageName(),statusImageHash,FE_KEY_SHOW,true);
}

void UIOnlineEA_Messenger::UpdateAllBuddyIcons()
{
    BuddyScrollerData* selectedEntry=static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum());
    for (int i=0;i<8;++i) {
        BuddySlot* slot=static_cast<BuddySlot*>(m_buddyScroller.GetSlot(i));
        if (!slot) continue;
        BuddyScrollerData* data=static_cast<BuddyScrollerData*>(m_buddyScroller.FindDatumInSlot(m_buddyScroller.GetSlot(i)));
        const char* currentPackageName;
        if (data && data->IsEnabled()) {
            BuddySettings buddyConfiguration=getThisBuddysSettings(data->buddyName);
            SetBuddyIconState(slot->m_slotIndex,buddyConfiguration);
            if (selectedEntry!=data) {
                if (data->m_isOnline) {
                    currentPackageName=GetPackageName();
                    FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("OPTION_NAME_%d",i+1)), FE_KEY_SHOW, true);
                } else {
                    currentPackageName=GetPackageName();
                    FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("OPTION_NAME_%d",i+1)), FE_KEY_GREY, true);
                }
            }
        } else {
            currentPackageName=GetPackageName();
            FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("GROUP_FLAG_%d",i+1)), FE_KEY_HIDE, true);
            currentPackageName=GetPackageName();
            FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("STATUS_%d",i+1)), FE_KEY_HIDE, true);
        }
    }
}

MenuScreen* CreateOnlineEA_Messenger(ScreenConstructorData* sd)
{ return ::new ("UIOnlineEA_Messenger", 0) UIOnlineEA_Messenger(sd); }

UIOnlineEA_Messenger::~UIOnlineEA_Messenger()
{
    if (BuddyCore::instance()->GetConnectedState()==connected)
        HLBListClearGroup(BuddyCore::instance()->getApiRef());
    if (msgHandle) {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle=0;
    }
    ShowingEAMessenger=false;
    bEnableEAMessenger=true;
    gBuddyListHasChanged=1;
    if (cFEng::Get()->FindPackage(g_GameRoomName)) LobbyGameSessions::Instance().FinishSessionChanges();
}

static inline void GetBuddyListEntry(BuddySettings& settings, int index)
{
    settings=EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByIndex(index));
}

BuddySettings UIOnlineEA_Messenger::GetNextBuddyFromList()
{
    BuddySettings pBuddySettings;
    switch (m_currentBuddyListView) {
    case 1:
        while (m_buddyListIndex<m_buddyCount) {
            GetBuddyListEntry(pBuddySettings,m_buddyListIndex);
            ++m_buddyListIndex;
            if (pBuddySettings.isRealBuddy) return pBuddySettings;
        }
        break;
    case 0:
        if (m_buddyListIndex<m_buddyCount) {
            pBuddySettings=getThisBuddysSettings(m_buddyListIndex);
            ++m_buddyListIndex;
            return pBuddySettings;
        }
        break;
    case 3:
        while (m_buddyListIndex<m_buddyCount) {
            GetBuddyListEntry(pBuddySettings,m_buddyListIndex);
            ++m_buddyListIndex;
            if (pBuddySettings.isBlocked) return pBuddySettings;
        }
        break;
    case 2:
        while (m_buddyListIndex<m_buddyCount) {
            GetBuddyListEntry(pBuddySettings,m_buddyListIndex);
            ++m_buddyListIndex;
            if (pBuddySettings.IsIWannaBeHisBuddy || pBuddySettings.IsWannaBeMyBuddy) return pBuddySettings;
        }
        break;
    case 4:
        while (m_buddyListIndex<m_buddyCount) {
            GetBuddyListEntry(pBuddySettings,m_buddyListIndex);
            ++m_buddyListIndex;
            if (pBuddySettings.isTemporary) return pBuddySettings;
        }
        break;
    }
    pBuddySettings.pBuddy=0;
    return pBuddySettings;
}

void UIOnlineEA_Messenger::AddBuddyToGroup()
{
    if (!m_usedCount) return;
    BuddySettings buddySettings=getThisBuddysSettings(static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum())->buddyName);
    if (!buddySettings.pBuddy || !buddySettings.isRealBuddy || buddySettings.isBlocked) return;
    if (buddySettings.isInGroup) { RemoveBuddyFromGroup();return; }
    int result=HLBListAddToGroup(BuddyCore::instance()->getApiRef(),buddySettings.buddyName);
    if (result) DisplayHLBerrorType(GetPackageName(),result);
    UpdateAllBuddyIcons();
}

void UIOnlineEA_Messenger::RemoveBuddyFromGroup()
{
    if (!m_usedCount) return;
    BuddySettings buddySettings=getThisBuddysSettings(static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum())->buddyName);
    if (!buddySettings.pBuddy || !buddySettings.isRealBuddy || !buddySettings.isInGroup) return;
    int result=HLBListRemoveFromGroup(BuddyCore::instance()->getApiRef(),buddySettings.buddyName);
    if (result) DisplayHLBerrorType(GetPackageName(),result);
    UpdateAllBuddyIcons();
}

void UIOnlineEA_Messenger::ShowBuddyOptions(bool isNewBuddy)
{
    int result=0;
    if (!isNewBuddy) {
        if (!m_usedCount) return;
        gBuddySettings=EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(
            static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum())->buddyName));
        HLBListFlagTempBuddy(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,1);
    } else {
        if (FEngFindScreen(g_GameRoomName)) {
            result=HLBListFlagTempBuddy(BuddyCore::instance()->getApiRef(),gNewBuddyName,1);
        }
        if (!result) {
            gBuddySettings=getThisBuddysSettings(gNewBuddyName);
            bStrCpy(gBuddySettings.buddyName,gNewBuddyName);
        }
    }
    if (!result) cFEng::Get()->QueuePackagePush("OL_FriendDialogue.fng",0,0,false);
    else DisplayHLBerrorType(GetPackageName(),result);
}

void UIOnlineEA_Messenger::SearchForUserCB(int op ,int status)
{
    if (FEngPackageIsPushed(cFEng::Get(), "ControllerUnplugged.fng")) return;
    if (msgHandle) { DialogInterface::DismissDialog(msgHandle);msgHandle=0; }
    if (!status) {
        BuddyApiUserT* pUser=HLBApiUserFound(BuddyCore::instance()->getApiRef(),0);
        BuddyApiUserT* pSecondUser=HLBApiUserFound(BuddyCore::instance()->getApiRef(),1);
        if (pUser && (pSecondUser || bStrCmp(pUser->name,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))) {
            cFEng::Get()->QueuePackagePush("OLX_FindResults.fng",0,0,false);
        } else {
            const char* currentPackageName=GetPackageName();
            DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_PLAYER_SEARCH_EMPTY));
        }
    } else DisplayHLBerrorType(GetPackageName(),status);
}

void UIOnlineEA_Messenger::UpdateBuddyPresenceDisplay(BuddySettings buddySettings)
{
    const char* pTitle=HLBBudGetTitle(buddySettings.pBuddy);
    if (!buddySettings.buddyState) {
        const char* currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(FE_KEY_OPTION_FOOTER),GetLocalizedString(FE_TEXT_OFFLINE));
        return;
    }
    RichPresenceMsg rpMsg;
    rpMsg.Default();
    rpMsg=BuddyCore::instance()->GetRichPresence(&buddySettings);
    char presStr[128],richPresStr[128];
    if (buddySettings.isRealBuddy && rpMsg.session[0] && !rpMsg.isSessionPrivate) {
        if (rpMsg.isRacing) {
            GRaceParameters* buddysRace=GRaceDatabase::Get().GetRaceFromHash(rpMsg.eventHash);
            if (buddysRace) {
                const char* raceText=GetLocalizedString(CalcLanguageHash("TRACKNAME_",buddysRace));
                bSPrintf(richPresStr,GetLocalizedString(FE_TEXT_RACING_IN_LOWER),raceText);
            } else bSPrintf(richPresStr," ");
        } else bSPrintf(richPresStr,GetLocalizedString(FE_TEXT_GAME_ROOM_WAITING_RACE));
    } else bSPrintf(richPresStr," ");
    if (buddySettings.isPassive) bSPrintf(presStr,GetLocalizedString(FE_TEXT_PLAYING),pTitle);
    else if (pTitle) bSPrintf(presStr,GetLocalizedString(FE_TEXT_IS_ONLINE_IN_LOWER),pTitle);
    else bSPrintf(presStr,GetLocalizedString(FE_KEY_OL_IS_ONLINE));
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_OPTION_FOOTER),"%s %s",presStr,richPresStr);
}

template<void (UIOnlineEA_Messenger::*method)(int,int)>
class hlb_op_callback {
public:
    static void call(HLBApiRefT* buddyRef,int op,int status,void* context)
    { (static_cast<UIOnlineEA_Messenger*>(context)->*method)(op,status); }
};

void UIOnlineEA_Messenger::SearchForUser(const char* name)
{
    char nameToUse[16]={};
    bStrCpy(nameToUse,name);
    if (FEngPackageIsPushed(cFEng::Get(), "ControllerUnplugged.fng")) return;
    const char* currentPackageName=GetPackageName();
    msgHandle=DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,text_hash_cancel,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_SEARCHING));
    int result=HLBApiFindUsers(BuddyCore::instance()->getApiRef(),nameToUse,
        &hlb_op_callback<&UIOnlineEA_Messenger::SearchForUserCB>::call,this);
    if (result) DisplayHLBerrorType(GetPackageName(),result);
}

unsigned int UIOnlineEA_Messenger::PopulateFriendList(bool init)
{
    if (FEDatabase->GetOnlineSettings()->GetState()<cOnlineSettings::OLS_LOBBY_LOGGED_IN) return 0;
    char lastSelectedBuddyName[32]={0};
    BuddyScrollerData* thisDatum=static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum());
    if (thisDatum && thisDatum->buddyName) bStrCpy(lastSelectedBuddyName,thisDatum->buddyName);
    HLBListSort(BuddyCore::instance()->getApiRef());
    if (init) { m_buddyScroller.UnHighlightSelected();m_buddyListStartIndex=0; }
    SetHeading();
    m_buddyScroller.DeleteScrollerData();
    m_usedCount=0;
    m_buddyListIndex=0;
    for (int i=m_buddyListStartIndex;i<100;++i) {
        BuddySettings buddySettings=GetNextBuddyFromList();
        if (!buddySettings.pBuddy) break;
        thisDatum=::new (__FILE__,__LINE__) BuddyScrollerData;
        thisDatum->AddData(buddySettings.buddyName,0);
        thisDatum->m_count=i;
        bStrCpy(thisDatum->buddyName,buddySettings.buddyName);
        thisDatum->m_isOnline=buddySettings.buddyState!=0;
        if (m_usedCount<=8) SetBuddyIconState(m_usedCount,buddySettings);
        m_buddyScroller.AddData(thisDatum);
        m_buddyScroller.Enable(thisDatum);
        ++m_usedCount;
    }
    for (int i=m_usedCount;i<=8;++i) {
        const char* currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName, FEngHashString("STATUS_%dA",i+1)), FE_KEY_HIDE, true);
        currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName, FEngHashString("STATUS_%d",i+1)), FE_KEY_HIDE, true);
        currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName, FEngHashString("GROUP_FLAG_%d",i+1)), FE_KEY_HIDE, true);
    }
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_OPTION_FOOTER),"");
    if (init) {
        m_buddyScroller.Reset(true);
        if (m_usedCount) {
            m_buddyScroller.HighlightSelected();
            thisDatum=static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum());
            const char* buddyName=thisDatum->buddyName;
            if (buddyName) {
                BuddySettings buddySettings=getThisBuddysSettings(buddyName);
                UpdateBuddyPresenceDisplay(buddySettings);
            }
        }
    }
    if (!m_usedCount) FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SCROLLER_PARENT_ITEM), FE_KEY_HIDE, true);
    if (m_usedCount>0 && lastSelectedBuddyName[0]) {
        thisDatum=static_cast<BuddyScrollerData*>(m_buddyScroller.GetFirstDatum());
        for (unsigned int x=0;x<m_buddyScroller.GetNumData();++x) {
            if (!bStrCmp(thisDatum->buddyName,lastSelectedBuddyName)) {
                m_buddyScroller.SetSelectedDatum(thisDatum);
                break;
            }
            thisDatum=static_cast<BuddyScrollerData*>(thisDatum->GetNext());
        }
    }
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_MAXIMUM),"%d",m_usedCount);
    ScrollBuddys(0);
    return m_buddyCount;
}

#include "../../../../online/OnlineMenuRuntime.hpp"
UIOnlineEA_Messenger::BuddyScrollerData::BuddyScrollerData()
    : ScrollerDatum(),m_count(-1),m_isOnline(true) {}
UIOnlineEA_Messenger::BuddySlot::~BuddySlot() {}

UIOnlineEA_Messenger::BuddyScrollerData::~BuddyScrollerData() {}

#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../feng/FEPackage.h"
extern Timer KBCreationTimer;
extern float g_KBDelaySeconds;
extern unsigned char uIOnlineByte;
extern char PCSearchName[16];

void UIOnlineEA_Messenger::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    if (msg == FE_MSG_CANCEL_KEYBOARD_ENTRY)
    {
        cFEng::Get()->QueuePackagePop(1);
        return;
    }
    if (uIOnlineByte && msg != FE_KEY_INPUT_NOTIFICATION && msg != FE_KEY_EXIT_COMPLETE && msg != FE_CHALLENGE_INVITE_RESULT)
        return;

    switch (msg)
    {
    case 100:
        ShowBuddyOptions(true);
        break;
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if (!FEngFindScreen("OL_FriendDialogue.fng"))
            ShowBuddyOptions(false);
        break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
        if (TestSearchStringLength())
            SearchForUser(FEngGetEditedString());
        m_inKeyboardMode = false;
        break;
    case FE_MESSENGER_START_USER_SEARCH:
        SearchForUser(PCSearchName);
        m_inKeyboardMode = false;
        break;
    case FE_KEY_INIT_COMPLETE:
        PopulateFriendList(true);
        UpdateEAMIcons();
        break;
    case FE_CHALLENGE_INVITE_RESULT:
        m_enteringChallenge = true;
        m_exitToParent = true;
        break;
    case FE_KEY_PAD_LTRIGGER:
        if (--m_currentBuddyListView < 0)
            m_currentBuddyListView = 4;
        PopulateFriendList(true);
        break;
    case FE_KEY_PAD_RTRIGGER:
        if (++m_currentBuddyListView > 4)
            m_currentBuddyListView = 0;
        PopulateFriendList(true);
        break;
    case FE_KEY_PAD_UP:
        ScrollBuddys(-1);
        break;
    case FE_KEY_PAD_DOWN:
        ScrollBuddys(1);
        break;
    case FE_MESSENGER_USER_SELECTED:
        if (m_usedCount)
            UpdateAllBuddyIcons();
        break;
    case FE_KEY_PAD_BACK:
        FEngSetScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        m_exitToParent = true;
        break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        UpdateMousePC();
        break;
    case FE_MSG_PAD_BUTTON4:
    {
        float elapsed = static_cast<float>(RealTimer.GetPackedTime()) * 0.00025f
            - static_cast<float>(KBCreationTimer.GetPackedTime()) * 0.00025f;
        if (!(elapsed < g_KBDelaySeconds) && !m_inKeyboardMode)
        {
            m_inKeyboardMode = true;
            cFEng::Get()->QueuePackagePush("PC_OL_SEARCH.fng", 0, 0, false);
        }
        break;
    }
    case FE_KEY_INPUT_NOTIFICATION:
    {
        UpdateBuddyCount();
        int ticks = static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime()) -
            static_cast<unsigned int>(m_iconUpdateTimer.GetPackedTime()));
        if (static_cast<float>(ticks) * 0.00025f > 0.5f && BuddyCore::instance()->GetConnectedState() == connected)
        {
            m_iconUpdateTimer = RealTimer;
            UpdateAllBuddyIcons();
        }
        if (bWaitOneFrame)
        {
            gBuddyListHasChanged = 0;
            bWaitOneFrame = false;
        }
        if (gBuddyListHasChanged)
        {
            PopulateFriendList(true);
            bWaitOneFrame = true;
        }
        if (!m_exitToParent)
            break;
        m_exitToParent = false;
        cFEng* engine = cFEng::Get();
        if (m_enteringChallenge)
        {
            FEPackageList* list=engine->GetEngine()->GetPackageList();
            FEPackage* base=list ? list->GetFirstPackage() : 0;
            engine->QueueChildPackagePops(base->GetName());
            list=cFEng::Get()->GetEngine()->GetPackageList();
            engine = cFEng::Get();
            for (FEPackage* pkg = list ? list->GetFirstPackage() : 0; pkg; pkg = pkg->GetNext())
                engine->QueueGameMessagePkg(FE_MSG_CHALLENGE_ENTRY_UINT, pkg);
        }
        else
        {
            engine->QueuePackagePop(1);
            cFEng::Get()->SendGameNotification(FE_MSG_DISMISS_MATCH_ERROR, "OL_LobbyRoom.fng", FE_MSG_ALL_PLAYERS_UINT);
        }
        cFEng* frontend = cFEng::Get();
        FEPackageList* list=cFEng::Get()->GetEngine()->GetPackageList();
        for (FEPackage* pkg = list ? list->GetFirstPackage() : 0; pkg; pkg = pkg->GetNext())
            frontend->QueueGameMessagePkg(FE_MESSENGER_REFRESH_MESSENGER, pkg);
        break;
    }
    case FE_KEY_CANCEL_TEXT_ENTRY:
        m_inKeyboardMode = false;
        break;
    }
}

#include "../../../../feng/FEImage.h"

void UIOnlineEA_Messenger::UpdateMousePC()
{
    FEImage* feImage=actionImage4;
    if (pcFrontendMouse.GetPrimaryPressed() && FEngTestForIntersection(
        static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f,
        static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f,feImage))
    {
        cFEng::Get()->SendGameNotification(FE_MSG_PAD_BUTTON1,GetPackageName(),255);
        FEngApplyScript(GetPackageName(),FE_TEXT_SEARCH,FE_KEY_BLINK,true);
        return;
    }
    feImage=actionImage5;
    if (pcFrontendMouse.GetPrimaryPressed() && FEngTestForIntersection(
        static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f,
        static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f,feImage))
    {
        cFEng::Get()->SendGameNotification(FE_MSG_PAD_RIGHT,GetPackageName(),255);
        FEngApplyScript(GetPackageName(),FE_KEY_GROUP_FLAG,FE_KEY_BLINK,true);
        return;
    }
    if (FEngIsPrimaryPressedOverObjectPC(actionImage6))
    {
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_BACK,GetPackageName(),255);
        FEngApplyScript(GetPackageName(),FE_KEY_BACK,FE_KEY_BLINK,true);
        return;
    }
    if (FEngIsPrimaryPressedOverObjectPC(actionImage7))
    {
        cFEng::Get()->SendGameNotification(FE_MSG_PAD_ACCEPT,GetPackageName(),255);
        FEngSetScript(GetPackageName(),FE_KEY_CONTINUE,FE_KEY_BLINK,true);
        return;
    }
    if (FEngIsPrimaryPressedOverObjectPC(actionImage2))
    {
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_LTRIGGER,GetPackageName(),255);
        FEngSetScript(GetPackageName(),FE_MESSENGER_ACTION_IMAGE2,FE_KEY_BLINK,true);
        return;
    }
    if (FEngIsPrimaryPressedOverObjectPC(actionImage3))
    {
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_RTRIGGER,GetPackageName(),255);
        FEngSetScript(GetPackageName(),FE_MESSENGER_ACTION_IMAGE3,FE_KEY_BLINK,true);
        return;
    }
    if (FEngIsPrimaryPressedOverObjectPC(actionImage0))
    {
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_UP,GetPackageName(),255);
        FEngSetScript(GetPackageName(),FE_GAME_ROOM_MATCH_PRIMARY,FE_KEY_BLINK,true);
        return;
    }
    if (FEngIsPrimaryPressedOverObjectPC(actionImage1))
    {
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_DOWN,GetPackageName(),255);
        FEngSetScript(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY,FE_KEY_BLINK,true);
        return;
    }
    if (!m_usedCount) return;
    const char* previous=static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum())->buddyName;
    m_buddyScroller.UpdateMousePC();
    const char* current=static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum())->buddyName;
    if (current!=previous) {
        BuddySettings buddySettings=getThisBuddysSettings(current);
        UpdateBuddyPresenceDisplay(buddySettings);
    }
}
