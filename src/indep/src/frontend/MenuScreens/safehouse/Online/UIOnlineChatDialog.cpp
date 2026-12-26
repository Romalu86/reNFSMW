#include "../../../../Identifiers/InterfaceValues.hpp"
#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../FEngFont.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../feng/FEString.h"
#include "../../../../../bware/inc/bware.hpp"
#include <cstring>
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);
void DisplayHLBerrorType(const char* pkgName,int errorNum);
BuddySettings EA_Messenger_GetBuddySettings(HLBBudT* pBuddy);
extern BuddySettings gBuddySettings;
extern int gBuddyListHasChanged;
extern "C" int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
extern "C" int HLBMsgListGetUnreadCount(HLBBudT* buddy);
struct Utf8EncodeTblT { unsigned short uCodeTbl[256]; };
struct Utf8TransTblT { unsigned int uRangeBegin,uRangeEnd; unsigned char* pCodeTbl; };
struct BuddyApiMsgT {
    int iType,iKind,iCode;
    unsigned int uTimeStamp,uUserFlags;
    const char* pData;
};
extern "C" int Utf8EncodeFrom8Bit(char* destination,int length,const char* source,const Utf8EncodeTblT* table);
extern "C" int Utf8TranslateTo8Bit(char* destination,int length,const char* source,char replacement,const Utf8TransTblT* tables);
extern "C" int HLBListSendMsgToGroup(HLBApiRefT* api,int messageType,const char* text,int clearGroup,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListSendChatMsg(HLBApiRefT* api,const char* name,const char* text,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" BuddyApiMsgT* HLBMsgListGetFirstUnreadMsg(HLBBudT* buddy,int start,int markRead);
extern "C" const char* TagFieldFind(const char* record,const char* name);
extern "C" int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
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
class UIOnlineChatDialog : public MenuScreen
{
public:
    UIOnlineChatDialog(ScreenConstructorData* sd);
    ~UIOnlineChatDialog() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();
    static void _DoWithStackBuddyMessage(UIOnlineChatDialog* pThis,const char* message);
    void _SendBuddyMessage(const char* message);
    void SendBuddyMessage(const char* message);
    void SendBuddyMessageCB(int op,int status);
    void ReadBuddyMessage();
    BuddySettings getThisBuddysSettings(int index);
    void AddNewBuddyMsgs();
    void Receive(char* message);
    int WordWrap(char* message);
    void AddLine(char* message,int size);
    void Display();
    void ScrollChatBodyUp();
    void ScrollChatBodyDown();
    int msgHandle;
    bool m_complete,m_exitToParent;
    int m_buddyCount;
    HLBBudT* m_pBuddyData;
    int m_currentBuddyIndex;
    bool m_inKeyboardMode;
    Scrollerina m_msgBodyScroller;
    FEScrollBar m_ScrollBar;
    char m_strBuf[4096];
    FEString* m_pChatBody;
    FEngFont* m_pFont;
    int m_Width,m_Flags,m_Scroll,m_Lines;
    Utf8EncodeTblT m_ASCIIToUTF8Table;
    bool m_waitingForCB;
};


UIOnlineChatDialog::UIOnlineChatDialog(ScreenConstructorData* sd)
    : MenuScreen(sd),msgHandle(0),m_complete(false),m_exitToParent(false),m_inKeyboardMode(false),
      m_msgBodyScroller(GetPackageName(),"scroll_area","junk",true,true,false,true),
      m_ScrollBar(GetPackageName(),"scrollbar",true,false,false)
{
    m_pChatBody=FEngResolvePackageString(GetPackageName(),FE_KEY_MESSAGE_BODY);
    m_pFont=FindFont(m_pChatBody->Handle);
    m_Width=static_cast<int>(m_pChatBody->MaxWidth);
    m_Flags=static_cast<int>(m_pChatBody->Flags);
    m_Scroll=12;
    m_Lines=0;
    m_waitingForCB=false;
    std::memset(m_strBuf,0,sizeof(m_strBuf));
    Setup();
    HLBBudT* pBud=BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName);
    if (pBud) gBuddySettings=EA_Messenger_GetBuddySettings(pBud);
    else {
        HLBListFlagTempBuddy(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,1);
        pBud=BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName);
        gBuddySettings=EA_Messenger_GetBuddySettings(pBud);
    }
    if (HLBMsgListGetUnreadCount(gBuddySettings.pBuddy)) ReadBuddyMessage();
    else FEngBeginTextInput(FE_KEY_MESSAGE_BODY_UINT,0,"",GetLocalizedString(FE_KEY_OL_ENTER_MESSAGE),FE_ONLINE_CHAT_MAX_TEXT_LENGTH);
    for (int i=0;i<256;++i) m_ASCIIToUTF8Table.uCodeTbl[i]=static_cast<unsigned short>(i);
}

UIOnlineChatDialog::~UIOnlineChatDialog()
{
    if (msgHandle) {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle=0;
    }
}

void UIOnlineChatDialog::Setup()
{
    ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
    slot->AddData(FEngResolvePackageString(GetPackageName(),FE_KEY_MESSAGE_BODY));
    m_msgBodyScroller.AddSlot(slot);
    FEPrintf(GetPackageName(),FE_KEY_MESSAGE_BODY," ");
}

void UIOnlineChatDialog::SendBuddyMessageCB(int op ,int status)
{
    m_waitingForCB=false;
    if (status==-108) return;
    if (status==-5) {
        const char* currentPackageName=GetPackageName();
        DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,text_hash_ok,
            dialog_message_ok,dialog_message_ok,GetLocalizedString(FE_TEXT_RECIPIENT_INBOX_FULL));
    } else if (status==FE_NETWORK_RATE_LIMITED) {
        const char* currentPackageName=GetPackageName();
        DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,text_hash_ok,
            DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_CHAT_RATE_LIMIT));
    } else if (status) DisplayHLBerrorType(GetPackageName(),status);
    else if (gBuddySettings.isInGroup)
        FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
}

inline void CopyChatString(short* destination, const char* source, unsigned int length)
{
    if (destination && length) {
        if (source) {
            unsigned int used=0;
            const unsigned int maxLength=length-1;
            while (*source) {
                if (maxLength==used) break;
                *destination++=static_cast<short>(*source++);
                ++used;
            }
        }
        *destination=0;
    }
}

int UIOnlineChatDialog::WordWrap(char* message)
{
    int messagesize=static_cast<int>(std::strlen(message));
    int size=messagesize;
    short widestring[152];
    CopyString(widestring,message);
    while (static_cast<long double>(m_pFont->GetLineWidth(widestring,m_Flags,0,false))
           >= static_cast<long double>(m_Width-16)) {
        --size;
        if (size<=1) break;
        CopyChatString(widestring,message,static_cast<unsigned int>(size));
    }
    if (size<messagesize) {
        int wordbreak=size-1;
        while (wordbreak>0) {
            if (message[wordbreak]==' ') break;
            --wordbreak;
        }
        if (wordbreak>0) {
            size=wordbreak;
            while (wordbreak>0) {
                if (message[wordbreak]!=' ') break;
                --wordbreak;
            }
            if (wordbreak>0) size=wordbreak;
            ++size;
        }
    }
    return size;
}

void UIOnlineChatDialog::AddLine(char* message,int size)
{
    int buffersize=static_cast<int>(std::strlen(m_strBuf));
    char* bufferptr=m_strBuf;
    while (buffersize+size+1>=4096) {
        while (*bufferptr!='\n') { ++bufferptr; --buffersize; }
        ++bufferptr;
        --buffersize;
        --m_Lines;
    }
    if (bufferptr>m_strBuf) bStrCpy(m_strBuf,bufferptr);
    bufferptr=m_strBuf+buffersize;
    bStrNCpy(bufferptr,message,size);
    bufferptr+=size;
    bufferptr[0]='\n';
    bufferptr[1]='\0';
    ++m_Lines;
    if (m_Scroll>12) {
        ++m_Scroll;
        if (m_Scroll>m_Lines) m_Scroll=m_Lines;
    }
}

void UIOnlineChatDialog::Display()
{
    if (!m_pChatBody) return;
    int linesback=0;
    char* bufferend=m_strBuf+bStrLen(m_strBuf);
    char* displayptr=bufferend;
    while (displayptr>m_strBuf) {
        if (displayptr[-1]=='\n' && ++linesback>m_Scroll) break;
        --displayptr;
    }
    int linesdisplayed=0;
    char* displayend=displayptr;
    while (displayend<bufferend) {
        if (*displayend++=='\n' && ++linesdisplayed>=12) break;
    }
    int length=static_cast<int>(displayend-displayptr);
    CopyString(m_pChatBody->string.AllocateString(length+1),displayptr,length);
    m_pChatBody->Flags|=FE_CHAT_BODY_FLAGS;
    if (m_Lines<=12) m_ScrollBar.SetBackingVisibility(false);
    else {
        m_ScrollBar.SetBackingVisibility(true);
        m_ScrollBar.SetArrow1Visibility(true);
        m_ScrollBar.SetArrow2Visibility(true);
    }
    int b=m_Lines-m_Scroll+1;
    if (b<1) b=1;
    m_ScrollBar.Update(12,m_Lines,b,-1);
}

void UIOnlineChatDialog::Receive(char* message)
{
    char* tempMsg=message;
    while (*tempMsg) {
        if (*tempMsg=='^') *tempMsg='*';
        ++tempMsg;
    }
    tempMsg=message;
    while (*tempMsg) {
        int size=WordWrap(tempMsg);
        if (size+1>=4096) return;
        AddLine(tempMsg,size);
        tempMsg+=size;
        while (*tempMsg==' ') ++tempMsg;
    }
    Display();
}

void UIOnlineChatDialog::ScrollChatBodyUp()
{
    if (m_Scroll<m_Lines) ++m_Scroll;
    Display();
}

void UIOnlineChatDialog::ScrollChatBodyDown()
{
    if (m_Scroll>12) --m_Scroll;
    Display();
}

MenuScreen* CreateUIOnlineChatDialog(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineChatDialog", 0) UIOnlineChatDialog(sd);
}

template<void (UIOnlineChatDialog::*method)(int,int)>
struct hlb_onlinechat_op_callback
{
    static void call(HLBApiRefT* buddyRef,int op,int status,void* context)
    {
        (static_cast<UIOnlineChatDialog*>(context)->*method)(op,status);
    }
};

void UIOnlineChatDialog::_SendBuddyMessage(const char* message)
{
    char UTF8Message[201];
    Utf8EncodeFrom8Bit(UTF8Message,200,message,&m_ASCIIToUTF8Table);
    int rc;
    if (gBuddySettings.isInGroup)
        rc=HLBListSendMsgToGroup(BuddyCore::instance()->getApiRef(),NET_TAG_CHAT,UTF8Message,1,
            &hlb_onlinechat_op_callback<&UIOnlineChatDialog::SendBuddyMessageCB>::call,this);
    else
        rc=HLBListSendChatMsg(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,UTF8Message,
            &hlb_onlinechat_op_callback<&UIOnlineChatDialog::SendBuddyMessageCB>::call,this);
    if (rc) DisplayHLBerrorType(GetPackageName(),rc);
    else m_waitingForCB=true;
}

void UIOnlineChatDialog::ReadBuddyMessage()
{
    UpdateStatusIcons(0,false);
    gBuddyListHasChanged=1;
    if (HLBMsgListGetUnreadCount(gBuddySettings.pBuddy)) {
        BuddyApiMsgT* buddyApiMsg=HLBMsgListGetFirstUnreadMsg(gBuddySettings.pBuddy,0,1);
        char buf[256]=" ";
        bStrCat(buf,buf,gBuddySettings.buddyName);
        bStrCat(buf,buf,"> ");
        char msgBuf[256]=" ";
        TagFieldGetString(TagFieldFind(buddyApiMsg->pData,"BODY"),msgBuf,256,"Not Present");
        Utf8TransTblT UTF8ToASCIITranslate;
        unsigned char UTF8ToASCIITable[256];
        UTF8ToASCIITranslate.uRangeBegin=0;
        UTF8ToASCIITranslate.uRangeEnd=255;
        UTF8ToASCIITranslate.pCodeTbl=UTF8ToASCIITable;
        for (unsigned int i=0;i<256;++i) UTF8ToASCIITable[i]=static_cast<unsigned char>(i);
        int textLength=static_cast<int>(std::strlen(buf));
        Utf8TranslateTo8Bit(buf+std::strlen(buf),255-textLength,msgBuf,0,&UTF8ToASCIITranslate);
        Receive(buf);
    }
}

void UIOnlineChatDialog::AddNewBuddyMsgs()
{
    BuddyApiMsgT* buddyApiMsg=HLBMsgListGetFirstUnreadMsg(gBuddySettings.pBuddy,0,1);
    char buf[256]=" ";
    bStrCat(buf,buf,gBuddySettings.buddyName);
    bStrCat(buf,buf,"> ");
    char msgBuf[256]=" ";
    TagFieldGetString(TagFieldFind(buddyApiMsg->pData,"BODY"),msgBuf,256,"Not Present");
    Utf8TransTblT UTF8ToASCIITranslate;
    unsigned char UTF8ToASCIITable[256];
    UTF8ToASCIITranslate.uRangeBegin=0;
    UTF8ToASCIITranslate.uRangeEnd=255;
    UTF8ToASCIITranslate.pCodeTbl=UTF8ToASCIITable;
    for (unsigned int i=0;i<256;++i) UTF8ToASCIITable[i]=static_cast<unsigned char>(i);
    int textLength=static_cast<int>(std::strlen(buf));
    Utf8TranslateTo8Bit(buf+std::strlen(buf),255-textLength,msgBuf,0,&UTF8ToASCIITranslate);
    Receive(buf);
}

#include "../../../../online/OnlineMenuRuntime.hpp"


#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../database/FEDatabase.hpp"
extern Timer KBCreationTimer;
extern float g_KBDelaySeconds;
extern char pcFeedbackReturnName[];
extern "C" void HLBApiCancelOp(HLBApiRefT* api);
extern "C" void HLBMsgListDeleteAll(HLBBudT* buddy,int readOnly);

void UIOnlineChatDialog::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    switch (msg)
    {
    case FE_KEY_INIT_COMPLETE:
        Display();
        break;
    case FE_KEY_PAD_UP:
        ScrollChatBodyUp();
        break;
    case FE_KEY_PAD_DOWN:
        ScrollChatBodyDown();
        break;
    case FE_MSG_PAD_ACCEPT:
    {
        int ticks = static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime()) -
            static_cast<unsigned int>(KBCreationTimer.GetPackedTime()));
        if (!(static_cast<float>(ticks) * static_cast<float>(0.00025f) < static_cast<float>(g_KBDelaySeconds)))
            FEngBeginTextInput(FE_KEY_MESSAGE_BODY_UINT, 0, "", GetLocalizedString(FE_KEY_OL_ENTER_MESSAGE), FE_ONLINE_CHAT_MAX_TEXT_LENGTH);
        break;
    }
    case FE_KEY_PAD_BACK:
        if (m_waitingForCB)
        {
            HLBApiCancelOp(BuddyCore::instance()->getApiRef());
            m_waitingForCB = false;
        }
        FEngSetScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        m_msgBodyScroller.UpdateMousePC();
        m_ScrollBar.UpdateMouse();
        switch (m_ScrollBar.pcScrollDirection)
        {
        case eSD_PREV:
        case eSD_PAGE_PREV:
            ScrollChatBodyUp();
            break;
        case eSD_NEXT:
        case eSD_PAGE_NEXT:
            ScrollChatBodyDown();
            break;
        }
        break;
    case FE_MSG_PAD_BUTTON4:
        bStrCpy(pcFeedbackReturnName, "OLX_Message.fng");
        cFEng::Get()->QueuePackagePush("OL_Feedback.fng", 0, 0, false);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (m_exitToParent && cFEng::Get()->IsPackageInControl(GetPackageName()))
        {
            cFEng::Get()->QueuePackagePop(1);
            m_exitToParent = false;
        }
        if (BuddyCore::instance()->GetConnectedState() == connected)
        {
            HLBBudT* buddy = BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName);
            if (buddy && HLBMsgListGetUnreadCount(buddy))
                AddNewBuddyMsgs();
        }
        break;
    case FE_MSG_PAD_BUTTON5:
        if (gBuddySettings.IsWannaBeMyBuddy)
        {
            cFEng::Get()->QueueGameMessagePkg(10, cFEng::Get()->FindPackage("OL_FriendDialogue.fng"));
        }
        else
        {
            char question[256] = {0};
            FEngSNPrintf(question, sizeof(question), GetLocalizedString(FE_TEXT_CONFIRM_BLOCK_PLAYER), gBuddySettings.buddyName);
            DialogInterface::ShowTwoButtons("OL_FriendDialogue.fng", "", dialog_alert, FE_KEY_COMMON_YES,
                FE_KEY_COMMON_NO, 8, DIALOG_MESSAGE_NOTHING, DIALOG_MESSAGE_NOTHING, first_dialog_button2, question);
        }
        break;
    case FE_KEY_CANCEL_TEXT_ENTRY:
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_BACK, GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
        cFEng::Get()->SendGameNotification(FE_KEY_EXIT_COMPLETE, GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
        break;
    case FE_KEY_EXIT_COMPLETE:
        if (BuddyCore::instance()->GetConnectedState() == connected)
        {
            HLBBudT* buddy = BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName);
            if (buddy)
                gBuddySettings = EA_Messenger_GetBuddySettings(buddy);
            HLBMsgListDeleteAll(gBuddySettings.pBuddy, 1);
            UpdateStatusIcons(0, false);
            gBuddyListHasChanged = 1;
        }
        m_exitToParent = true;
        break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
    {
        char text[256] = {0};
        bStrCat(text, text, FEngGetEditedString());
        std::memset(text, 0, sizeof(text));
        bStrCat(text, text, FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        bStrCat(text, text, "> ");
        bStrCat(text, text, FEngGetEditedString());
        Receive(text);
        _SendBuddyMessage(FEngGetEditedString());
        m_inKeyboardMode = false;
        break;
    }
    }
}
