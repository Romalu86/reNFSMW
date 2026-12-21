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
char* GetLocalizedString(unsigned int);
char* GetTranslatedString(int);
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
    int HLBListClearGroup(HLBApiRefT*);
    int HLBListSort(HLBApiRefT*);
    int HLBApiFindUsers(HLBApiRefT*,const char*,void (*)(HLBApiRefT*,int,int,void*),void*);
    int HLBListFlagTempBuddy(HLBApiRefT*,const char*,int);
    int HLBListAddToGroup(HLBApiRefT*,const char*);
    int HLBListRemoveFromGroup(HLBApiRefT*,const char*);
    BuddyApiUserT* HLBApiUserFound(HLBApiRefT*,int);
    char* HLBBudGetTitle(HLBBudT*);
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
    unsigned int PopulateFriendList(bool);
    void InititalizeBuddyList();
    void SearchForUser(const char*);
    void SearchForUserCB(int,int);
    void UpdateBuddyCount();
    void ScrollBuddys(int direction);
    BuddySettings getThisBuddysSettings(int index);
    BuddySettings getThisBuddysSettings(const char* name);
    void ShowBuddyOptions(bool);
    void AddBuddyToGroup();
    void RemoveBuddyFromGroup();
    void BuddyListChangeCB(int,int);
    void SetBuddyIconState(int index,BuddySettings buddySettings);
    BuddySettings GetNextBuddyFromList();
    void SetHeading();
    bool TestSearchStringLength();
    void UpdateAllBuddyIcons();
    void UpdateMousePC();
    void UpdateBuddyPresenceDisplay(BuddySettings);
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
    DialogInterface::ShowOneButton("","",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0xD1F8F281u));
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
    if (msg!=0x7B6B89D7u) return maybe;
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
        FEngApplyScript(FEngLookupObject(currentPackageName,FEngHashString("STATUS_%d",i)),0x0016A259u,true);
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
        FEString* str=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(str);
        FEngSNPrintf(sztemp,32,"option_mouse_%d",i+1);
        currentPackageName=GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
        m_buddyScroller.AddSlot(slot);
        slot->m_slotIndex=i;
    }
    actionImage2=FEngLookupImage(GetPackageName(),static_cast<int>(0xCF6F0439u));
    actionImage3=FEngLookupImage(GetPackageName(),static_cast<int>(0xABA93D3Fu));
    actionImage4=FEngLookupImage(GetPackageName(),static_cast<int>(0xFA2CA290u));
    actionImage5=FEngLookupImage(GetPackageName(),static_cast<int>(0x69BA0836u));
    actionImage6=FEngLookupImage(GetPackageName(),static_cast<int>(0x69BA0837u));
    actionImage7=FEngLookupImage(GetPackageName(),static_cast<int>(0x69BA0838u));
    actionImage0=FEngLookupImage(GetPackageName(),static_cast<int>(0x444969FDu));
    actionImage1=FEngLookupImage(GetPackageName(),static_cast<int>(0x444969FEu));
    FEngHideObject(FEngLookupObject(GetPackageName(),0xB8A7C6CCu));
    FEngHideObject(FEngLookupObject(GetPackageName(),0x15A0BCAFu));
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
        const char* text=GetTranslatedString(static_cast<int>(0xB204477Cu));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 0: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(0x8CAC9D6Au));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 3: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(0x7087CE45u));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 2: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(0x0B1B1FC4u));
        FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_HEADER")),"%s",text);
        break;
    }
    case 4: {
        const char* currentPackageName=GetPackageName();
        const char* text=GetTranslatedString(static_cast<int>(0xF155AB34u));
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
    FEngApplyScript(GetPackageName(),voipImageHash,0x0016A259u,true);
    FEngApplyScript(GetPackageName(),statusImageHash,0x0016A259u,true);
    FEngApplyScript(GetPackageName(),flagHash,0x0016A259u,true);
    bool showVoipImage=false;
    bool showStatusImage=false;
    if (!buddySettings.buddyName[0]) return;
    if (buddySettings.isInGroup) FEngApplyScript(GetPackageName(),flagHash,0x001CA7C0u,true);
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
    if (buddySettings.isRealBuddy && (buddySettings.IWannaPlayBuddy || (buddySettings.gameInviteFlags&0x00020000u))) {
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
        if (buddySettings.gameInviteFlags&0x00400000u) {
            currentPackageName=GetPackageName();
            FEngSetTextureHash(currentPackageName,statusImageHash,FEHashUpper("OL_CHALLENGE"));
            showStatusImage=true;m_haveGameInvites=true;
        }
        if (gVOIP_InviteState==2 && BuddyCore::instance()->DoIHaveAVOIPInviteFromThisBuddy(buddySettings.buddyName)) {
            currentPackageName=GetPackageName();
            FEngSetTextureHash(currentPackageName,voipImageHash,FEHashUpper("OL_VOICE_REQUEST"));
            showVoipImage=true;m_haveGameInvites=true;
        }
    } else if ((buddySettings.BuddyWantsToPlay || (buddySettings.gameInviteFlags&0x00400000u)) && gBuddySettings.isRealBuddy) {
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
        FEngSetScript(GetPackageName(),voipImageHash,0x001CA7C0u,true);
    if (showStatusImage) FEngApplyScript(GetPackageName(),statusImageHash,0x001CA7C0u,true);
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
                    FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("OPTION_NAME_%d",i+1)), 0x001CA7C0u, true);
                } else {
                    currentPackageName=GetPackageName();
                    FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("OPTION_NAME_%d",i+1)), 0x00163C76u, true);
                }
            }
        } else {
            currentPackageName=GetPackageName();
            FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("GROUP_FLAG_%d",i+1)), 0x0016A259u, true);
            currentPackageName=GetPackageName();
            FEngApplyScript(FEngResolvePackageObject(currentPackageName, FEngHashString("STATUS_%d",i+1)), 0x0016A259u, true);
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
            DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x8B207E1Au));
        }
    } else DisplayHLBerrorType(GetPackageName(),status);
}

void UIOnlineEA_Messenger::UpdateBuddyPresenceDisplay(BuddySettings buddySettings)
{
    const char* pTitle=HLBBudGetTitle(buddySettings.pBuddy);
    if (!buddySettings.buddyState) {
        const char* currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0xA0ED7306u),GetLocalizedString(0x221E85B4u));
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
                bSPrintf(richPresStr,GetLocalizedString(0x36915B3Eu),raceText);
            } else bSPrintf(richPresStr," ");
        } else bSPrintf(richPresStr,GetLocalizedString(0x56A46B33u));
    } else bSPrintf(richPresStr," ");
    if (buddySettings.isPassive) bSPrintf(presStr,GetLocalizedString(0x679FD4E9u),pTitle);
    else if (pTitle) bSPrintf(presStr,GetLocalizedString(0x8D3EE1AFu),pTitle);
    else bSPrintf(presStr,GetLocalizedString(0x02D32A79u));
    FEPrintf(GetPackageName(),static_cast<int>(0xA0ED7306u),"%s %s",presStr,richPresStr);
}

template<void (UIOnlineEA_Messenger::*method)(int,int)>
class hlb_op_callback {
public:
    static void call(HLBApiRefT*,int op,int status,void* context)
    { (static_cast<UIOnlineEA_Messenger*>(context)->*method)(op,status); }
};

void UIOnlineEA_Messenger::SearchForUser(const char* name)
{
    char nameToUse[16]={};
    bStrCpy(nameToUse,name);
    if (FEngPackageIsPushed(cFEng::Get(), "ControllerUnplugged.fng")) return;
    const char* currentPackageName=GetPackageName();
    msgHandle=DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,0x1A294DADu,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x2F0CFB04u));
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
        FEngApplyScript(FEngLookupObject(currentPackageName, FEngHashString("STATUS_%dA",i+1)), 0x0016A259u, true);
        currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName, FEngHashString("STATUS_%d",i+1)), 0x0016A259u, true);
        currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName, FEngHashString("GROUP_FLAG_%d",i+1)), 0x0016A259u, true);
    }
    FEPrintf(GetPackageName(),static_cast<int>(0xA0ED7306u),"");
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
    if (!m_usedCount) FEngApplyScript(FEngLookupObject(GetPackageName(), 0x06745352u), 0x0016A259u, true);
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
    FEPrintf(GetPackageName(),static_cast<int>(0xB2037BDCu),"%d",m_usedCount);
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
extern char pcBuddySearchName[16];

void UIOnlineEA_Messenger::NotificationMessage(unsigned int msg, FEObject*, unsigned int, unsigned int)
{
    if (msg == 0xD15C04ECu)
    {
        cFEng::Get()->QueuePackagePop(1);
        return;
    }
    if (uIOnlineByte && msg != 0xC98356BAu && msg != 0xE1FDE1D1u && msg != 0x4FBEE42Au)
        return;

    switch (msg)
    {
    case 100:
        ShowBuddyOptions(true);
        break;
    case 0x0C407210u:
    case 0x406415E3u:
        if (!FEngFindScreen("OL_FriendDialogue.fng"))
            ShowBuddyOptions(false);
        break;
    case 0x1C6D9C35u:
        SearchForUser(pcBuddySearchName);
        m_inKeyboardMode = false;
        break;
    case 0x35F8620Bu:
        PopulateFriendList(true);
        UpdateEAMIcons();
        break;
    case 0x4FBEE42Au:
        m_enteringChallenge = true;
        m_exitToParent = true;
        break;
    case 0x5073EF13u:
        if (--m_currentBuddyListView < 0)
            m_currentBuddyListView = 4;
        PopulateFriendList(true);
        break;
    case 0xD9FEEC59u:
        if (++m_currentBuddyListView > 4)
            m_currentBuddyListView = 0;
        PopulateFriendList(true);
        break;
    case 0x72619778u:
        ScrollBuddys(-1);
        break;
    case 0x911C0A4Bu:
        ScrollBuddys(1);
        break;
    case 0x7A548B3Fu:
        if (m_usedCount)
            UpdateAllBuddyIcons();
        break;
    case 0x911AB364u:
        FEngSetScript(GetPackageName(), 0x47FF4E7Cu, 0xDE6EFF34u, true);
        m_exitToParent = true;
        break;
    case 0x9803F6E2u:
        UpdateMousePC();
        break;
    case 0xC519BFC3u:
    {
        long double elapsed = static_cast<long double>(RealTimer.GetPackedTime()) * 0.00025f
            - static_cast<long double>(KBCreationTimer.GetPackedTime()) * 0.00025f;
        if (!(elapsed < g_KBDelaySeconds) && !m_inKeyboardMode)
        {
            m_inKeyboardMode = true;
            cFEng::Get()->QueuePackagePush("PC_OL_SEARCH.fng", 0, 0, false);
        }
        break;
    }
    case 0xC98356BAu:
    {
        UpdateBuddyCount();
        int ticks = static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime()) -
            static_cast<unsigned int>(m_iconUpdateTimer.GetPackedTime()));
        if (static_cast<long double>(ticks) * 0.00025f > 0.5f && BuddyCore::instance()->GetConnectedState() == connected)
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
            engine->QueueChildPackagePops(engine->FindPackageAtBase()->GetName());
            engine = cFEng::Get();
            for (FEPackage* pkg = engine->FindPackageAtBase(); pkg; pkg = pkg->GetNext())
                engine->QueueGameMessagePkg(0xF764CBE7u, pkg);
        }
        else
        {
            engine->QueuePackagePop(1);
            cFEng::Get()->SendGameNotification(0x0B1FB0B6u, "OL_LobbyRoom.fng", 0xFFu);
        }
        engine = cFEng::Get();
        for (FEPackage* pkg = engine->FindPackageAtBase(); pkg; pkg = pkg->GetNext())
            engine->QueueGameMessagePkg(0x5D1A570Fu, pkg);
        break;
    }
    case 0xDA5B8712u:
        if (TestSearchStringLength())
            SearchForUser(FEngGetEditedString());
        m_inKeyboardMode = false;
        break;
    case 0xC9D30688u:
        m_inKeyboardMode = false;
        break;
    }
}

#include "../../../../feng/FEImage.h"

void UIOnlineEA_Messenger::UpdateMousePC()
{
    struct Action { FEImage* target; unsigned int message,scriptTarget; };
    const Action actions[] = {
        {actionImage4,0xC519BFC0u,0xB7F74A4Cu},
        {actionImage5,0xB5971BF1u,0x22501365u},
        {actionImage6,0x911AB364u,0x001335F0u},
        {actionImage7,0x406415E3u,0xDE02CF84u},
        {actionImage2,0x5073EF13u,0xCF6F0439u},
        {actionImage3,0xD9FEEC59u,0xABA93D3Fu},
        {actionImage0,0x72619778u,0x444969FDu},
        {actionImage1,0x911C0A4Bu,0x444969FEu}
    };
    for (unsigned int index=0;index<sizeof(actions)/sizeof(actions[0]);++index)
    {
        const Action& action=actions[index];
        if (!FEngIsPrimaryPressedOverObjectPC(action.target)) continue;
        cFEng::Get()->QueueGameMessage(action.message,GetPackageName(),255);
        FEngSetScript(GetPackageName(),action.scriptTarget,0x0280164Fu,true);
        return;
    }
    if (!m_usedCount) return;
    ScrollerDatum* previous=m_buddyScroller.GetSelectedDatum();
    m_buddyScroller.UpdateMousePC();
    BuddyScrollerData* current=static_cast<BuddyScrollerData*>(m_buddyScroller.GetSelectedDatum());
    if (previous!=current) UpdateBuddyPresenceDisplay(getThisBuddysSettings(current->buddyName));
}
