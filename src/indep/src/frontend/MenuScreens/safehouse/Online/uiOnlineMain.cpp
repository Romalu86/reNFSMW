#include "../../../../Identifiers/FrontEndFlags.hpp"
#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#include "../../../../Identifiers/Sound.hpp"
#pragma section(".data$Y30", read, write)
#pragma section(".data$Y31", read, write)
#pragma section(".data$Y32", read, write)
#line 1
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "uiOnlineMain.hpp"
#include "../../../FEManager.hpp"
#include "../../../../../../pc/src/NetworkLinkStatus.hpp"
int FEngMapJoyportToJoyParam(int joyport);
extern bool pcSessionHurryStart,pcSessionHurryStop;

PlayerScrollerDatum::~PlayerScrollerDatum() {}

PlayerScrollerDatum* UIOLGameRoom::mSelectedPlayerDatum=0;
#include "../../../FEngFont.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
char* GetLocalizedString(unsigned int string_label);
#include "../../../../feng/FEString.h"
#include "../../../../../bware/inc/bware.hpp"
#include <cstring>
#include <new>
#include <cstdarg>
#include "../../../../online/LobbyCore.hpp"
#include "../../../../online/LobbyGameSessions.hpp"
#include "../../../../online/LobbyGames.hpp"
#include "../../../../online/LobbyUsers.hpp"
#include "../../../../online/ConnectionCore.hpp"
#include "../../../../online/RichPresence.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"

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


UIOLGameRoom::ChatBuffer::ChatBuffer(const char* packagename)
    : mpArrow1(FEngResolvePackageObject(packagename,FEHashUpper("Chat_ScrollBar_Arrow_1"))),
      mpArrow2(FEngResolvePackageObject(packagename,FEHashUpper("Chat_ScrollBar_Arrow_2"))),
      mScrollBar(packagename,"Chat_ScrollBar",true,false,false),
      mpChatBody(FEngResolvePackageString(packagename,FE_ONLINE_CHAT_BODY_INT)),
      mpFont(FindFont(mpChatBody->Handle))
{
    mWidth=static_cast<int>(mpChatBody->MaxWidth);
    mFlags=0;
    mScroll=2;
    mLines=0;
    mBuffer[0]=0;
    mpChatBody->Flags|=FE_TEXT_SKIP_WORD_LOOKAHEAD;
    mFlags=static_cast<int>(mpChatBody->Flags);
    FEPrintf(mpChatBody,"");
    Display();
}

int UIOLGameRoom::ChatBuffer::WordWrap(char* message)
{
    float width=0.0f;
    int size=0;
    int spacesize=0;
    short prevChar=0;
    short currChar=static_cast<short>(*message++);
    while (currChar) {
        if (currChar==' ') spacesize=size;
        long double textWidth=static_cast<float>(mpFont->GetCharacterWidth(currChar,prevChar,mFlags))+width;
        width=static_cast<float>(textWidth);


        if (textWidth>=static_cast<float>(mWidth))
            return spacesize>0?spacesize:size;
        prevChar=currChar;
        ++size;
        currChar=static_cast<short>(*message++);
    }
    return size;
}

void UIOLGameRoom::ChatBuffer::AddLine(char* message,int size)
{
    int buffersize=static_cast<int>(std::strlen(mBuffer));
    char* bufferptr=mBuffer;
    while (buffersize+size+1>=4096) {
        while (*bufferptr!='\n') { ++bufferptr; --buffersize; }
        ++bufferptr;
        --buffersize;
        --mLines;
    }
    if (bufferptr>mBuffer) bStrCpy(mBuffer,bufferptr);
    bufferptr=mBuffer+buffersize;
    bStrNCpy(bufferptr,message,size);
    bufferptr+=size;
    bufferptr[0]='\n';
    bufferptr[1]='\0';
    ++mLines;
    if (mScroll>2) {
        ++mScroll;
        if (mScroll>mLines) mScroll=mLines;
    }
}

void UIOLGameRoom::ChatBuffer::Display()
{
    if (!mpChatBody) return;
    int linesback=0;
    char* bufferend=mBuffer+bStrLen(mBuffer);
    char* displayptr=bufferend;
    while (displayptr>mBuffer) {
        if (displayptr[-1]=='\n' && ++linesback>mScroll) break;
        --displayptr;
    }
    int linesdisplayed=0;
    char* displayend=displayptr;
    while (displayend<bufferend) {
        if (*displayend++=='\n' && ++linesdisplayed>=2) break;
    }
    int length=static_cast<int>(displayend-displayptr);
    CopyString(mpChatBody->string.AllocateString(length+1),displayptr,length);
    mpChatBody->Flags|=FE_DIRTY_CUSTOM_STRING;
    int b=mLines-mScroll+1;
    if (b<1) b=1;
    mScrollBar.Update(2,mLines,b,-1);
}

void UIOLGameRoom::ChatBuffer::Receive(char* message)
{
    while (*message) {
        int size=WordWrap(message);
        if (size+1>=4096) return;
        AddLine(message,size);
        message+=size;
        while (*message==' ') ++message;
    }
    Display();
}

void UIOLGameRoom::ChatBuffer::ScrollChatBodyUp()
{
    if (mScroll<mLines) {
        FEngApplyScript(mpArrow1,FE_KEY_BLINK,true);
        ++mScroll;
        Display();
    }
}

void UIOLGameRoom::ChatBuffer::ScrollChatBodyDown()
{
    if (mScroll>2) {
        FEngApplyScript(mpArrow2,FE_KEY_BLINK,true);
        --mScroll;
        Display();
    }
}

void UIOLGameRoom::ReceiveChatCB(void* online_chat_panel,char* message,bool is_private ,bool is_special ,bool is_local )
{
    static_cast<ChatBuffer*>(online_chat_panel)->Receive(message);
}

void UIOLGameRoom::ExitToOnlineMain()
{
    if (msgHandle) {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle=0;
    }
    if (FEDatabase->IsLANMode()) {
        FEDatabase->ResetGameMode();
        FEDatabase->SetGameMode(eFE_GAME_MODE_LAN);
    } else {
        FEDatabase->ResetGameMode();
        FEDatabase->SetGameMode(eFE_GAME_MODE_ONLINE);
    }
    cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
}



__declspec(noinline) void UIOLGameRoom::Redraw()
{
    PlayerScrollerDatum* datum=static_cast<PlayerScrollerDatum*>(playerScroller.GetSelectedDatum());
    if (datum && !bStrCmp(datum->name,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))
        FEngSetLanguageHash(GetPackageName(),FE_ONLINE_CHANGE_CAR_LABEL,FE_KEY_OL_CHANGE_CAR);
    else FEngSetLanguageHash(GetPackageName(),FE_ONLINE_CHANGE_CAR_LABEL,FE_KEY_OL_VIEW_PLAYER);
}

void UIOLGameRoom::ScrollPlayerList(int direction)
{
    if (direction<0) playerScroller.ScrollPrev();
    else if (direction>0) playerScroller.ScrollNext();
    playerScroller.HighlightSelected();
    playerScroller.Update(true);
    if (!m_viewingModalDisplay) Redraw();
}

void UIOLGameRoom::InitializePlayerList()
{
    playerScroller.DeleteScrollerData();
    for (int i=0;i<static_cast<int>(cOnlineSettings::MaxOnlinePlayers)+1;++i) {
        PlayerScrollerDatum* datum=::new (__FILE__,__LINE__) PlayerScrollerDatum;
        datum->AddData("",0);
        FEngSNPrintf(datum->name,16,"");
        playerScroller.AddData(datum);
        playerScroller.Disable(datum);
        const char* currentPackageName=GetPackageName();
        FEngApplyScript(FEngLookupObject(currentPackageName,FEngHashString("STATUS_%d",i+1)),FE_KEY_HIDE,true);
    }
    playerScroller.Reset(true);
    ScrollPlayerList(0);
}

void UIOLGameRoom::AddOpenSlotAtIndex(int index)
{
    PlayerScrollerDatum* datum=::new (__FILE__,__LINE__) PlayerScrollerDatum;
    datum->AddData("",0);
    FEngSNPrintf(datum->name,16,"");
    playerScroller.AddData(datum);
    playerScroller.Disable(datum);
    const int slotNumber=index+1;
    const char* currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("READY_INDICATOR_%d",slotNumber),FE_KEY_HIDE,true);
    currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("STATUS_%d",slotNumber),FE_KEY_HIDE,true);
    currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("HIGH_LIGHT_%d",slotNumber),FE_KEY_UNHIGHLIGHT,true);
    currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("SCROLL_TEXT_%d",slotNumber),FE_KEY_HIDE,true);
}

extern const char* const g_LOBBY_ROOM_SCREEN;

template<void (UIOLGameRoom::*method)(LobbyApiMsgT*)>
struct LobbyCmd_callback
{
    static void call(LobbyApiMsgT* msg,void* context)
    {
        (static_cast<UIOLGameRoom*>(context)->*method)(msg);
    }
};

void UIOLGameRoom::Setup()
{
    FEngApplyScript(GetPackageName(), FE_KEY_START_GROUP, FE_KEY_HIDE, true);
    FEngApplyScript(GetPackageName(), FE_ONLINE_CHANGE_CAR_PANEL, FE_KEY_HIDE, true);
    FEngApplyScript(GetPackageName(), FE_KEY_COUNTDOWN, FE_KEY_HIDE, true);
    FEngApplyScript(GetPackageName(), FE_KEY_LOADER, FE_KEY_HIDE, true);
    char sztemp[36];
    const char* currentPackageName;
    for (int i=0;i<static_cast<int>(cOnlineSettings::MaxOnlinePlayers);++i) {
        ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
        FEngSNPrintf(sztemp,36,"scroll_text_%d",i+1);
        currentPackageName=GetPackageName();
        FEString* feString=FEngLookupString(currentPackageName,FEHashUpper(sztemp));
        slot->AddData(feString);
        playerScroller.AddSlot(slot);
    }
    if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
        FEPrintf(GetPackageName(),FE_ONLINE_RACE_OPTIONS_LABEL,GetLocalizedString(FE_KEY_OL_EDIT_RACE_OPTIONS));
    else
        FEPrintf(GetPackageName(),FE_ONLINE_RACE_OPTIONS_LABEL,GetLocalizedString(FE_TEXT_VIEW_TRACK));
}

void UIOLGameRoom::SetDelayedDialog(unsigned int titleHash,unsigned int pressMessage,unsigned int cancelMessage,const char* text)
{
    delayedDialogDetails.dialogTitle=titleHash;
    delayedDialogDetails.buttonPressedMessage=pressMessage;
    delayedDialogDetails.buttonCancelMessage=cancelMessage;
    delayedDialogDetails.dialogText=text;
    delayedDialogDetails.showDialog=true;
}

void UIOLGameRoom::MaybeShowDelayedDialog()
{
    if (delayedDialogDetails.showDialog==true) {
        delayedDialogDetails.showDialog=false;
        if (msgHandle) {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
        msgHandle=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
            delayedDialogDetails.dialogTitle,delayedDialogDetails.buttonPressedMessage,
            delayedDialogDetails.buttonCancelMessage,delayedDialogDetails.dialogText);
    }
}

void UIOLGameRoom::MaybeDismissDialog()
{
    if (doDismissDialog==true) {
        doDismissDialog=false;
        if (msgHandle) {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
        }
    }
}

void UIOLGameRoom::MaybeSwitchToLobby()
{
    if (doSwitchToLobby==true) {
        doSwitchToLobby=false;
        if (FEDatabase->GetOnlineSettings()->QuickJoinRace ||
            FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
            ExitToOnlineMain();
        else cFEng::Get()->QueuePackageSwitch(g_LOBBY_ROOM_SCREEN,0,0,false);
    }
}

void UIOLGameRoom::StartGameCB(LobbyApiMsgT* msg,void* context)
{
    if (msg->code)
        static_cast<UIOLGameRoom*>(context)->SetDelayedDialog(text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,
            GetLocalizedString(FE_TEXT_GAME_START_FAILED));
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

void UIOLGameRoom::GetUserOnlineRecordCB(LobbyApiMsgT* msg ,void* context)
{
    static_cast<UIOLGameRoom*>(context)->doUpdateSession=true;
}

void UIOLGameRoom::SubmitComplaintCB(LobbyApiMsgT* msg)
{
    doDismissDialog=true;
    if (msg->code)
        SetDelayedDialog(text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,"Unable to submit complaint");
    else
        SetDelayedDialog(text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_FEEDBACK_SUBMITTED));
}

void UIOLGameRoom::CreateSessionCB(LobbyApiMsgT* msg,void* context)
{
    UIOLGameRoom* gameRoomUI=static_cast<UIOLGameRoom*>(context);
    gameRoomUI->doDismissDialog=true;
    if (msg->code==FE_MSG_SELECTED_CAR_UNAVAILABLE)
        gameRoomUI->SetDelayedDialog(text_hash_ok,FE_KEY_CLOSE_DIALOG_NOTIFICATION,FE_KEY_CLOSE_DIALOG_NOTIFICATION,GetLocalizedString(FE_TEXT_INVALID_CAR_OR_SETTINGS));
    else if (msg->code)
        gameRoomUI->SetDelayedDialog(text_hash_ok,FE_MSG_FEMSG_DISCONNECT,FE_MSG_FEMSG_DISCONNECT,GetLocalizedString(FE_TEXT_EA_CONNECTION_LOST_RETURN_TO_MENU));
    else cFEng::Get()->SendGameNotification(FE_MSG_FEMSG_DISPLAY_GAME_DETAILS,gameRoomUI->GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

void UIOLGameRoom::LeaveSessionCB(LobbyApiMsgT* msg,void* context)
{
    UIOLGameRoom* gameRoom=static_cast<UIOLGameRoom*>(context);
    if (!msg->code || msg->code==FE_ONLINE_SESSION_NOT_FOUND || msg->code==NET_TAG_JOIN) {
        ConnectionCore::Instance().LeaveSession();
        if (gameRoom->exitToParentAfterLeavingSession==1)
            cFEng::Get()->SendGameNotification(FE_ONLINE_ROOM_NOTIFICATION,gameRoom->GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
        else gameRoom->doSwitchToLobby=true;
    } else if (msg->code!=FE_MSG_MATCH_STARTED && msg->code!=NET_TAG_LOCK) {
        gameRoom->SetDelayedDialog(text_hash_ok,FE_MSG_FEMSG_DISCONNECT,FE_MSG_FEMSG_DISCONNECT,GetLocalizedString(FE_TEXT_GAME_SERVER_UNAVAILABLE));
    }
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
    RichPresence::Instance()->SetSession("");
}


unsigned char uIOnlineByte;
bool DoesStringExist(unsigned int hash);
extern "C" {
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetNumber(const char* value,int defaultValue);
}

void UIOLGameRoom::DisplayGameDetails(MenuScreen* pGameRoom)
{
    LobbyApiUserSetT* session=LobbyGameSessions::Instance().GetMySession();
    if (!session) {
        uIOnlineByte=0;
        return;
    }
    unsigned int raceHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(session->strParams,"E"),0));
    GRaceParameters* parms=GRaceDatabase::Get().GetRaceFromHash(raceHash);
    unsigned int hash,texhash;
    switch (static_cast<int>(parms->GetRaceType())) {
    case 1: hash=FE_TEXT_CIRCUIT; texhash=FE_ICON_CIRCUIT; break;
    case 0: hash=FE_TEXT_SPRINT; texhash=FE_ICON_SPRINT; break;
    case 2: hash=FE_TEXT_DRAG; texhash=FE_ICON_DRAG; break;
    case 3: hash=FE_TEXT_LAP_KNOCKOUT; texhash=FE_ICON_KNOCKOUT; break;
    default: hash=FE_KEY_PHIL; texhash=FE_ICON_KNOCKOUT; break;
    }
    FEngSetTextureHash(pGameRoom->GetPackageName(),FE_GAME_ROOM_MODE_IMAGE,texhash);
    FEngSetLanguageHash(pGameRoom->GetPackageName(),FE_GAME_ROOM_OPTION1,hash);
    hash=CalcLanguageHash("TRACKNAME_",parms);
    const char* currentPackageName;
    if (DoesStringExist(hash)) FEngSetLanguageHash(pGameRoom->GetPackageName(),FE_GAME_ROOM_OPTION2,hash);
    else {
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION2,parms->GetEventID());
    }
    unsigned char number=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(session->strParams,"M"),0));
    FEPrintf(pGameRoom->GetPackageName(),FE_GAME_ROOM_OPTION3,"%d",static_cast<int>(number));
    currentPackageName=pGameRoom->GetPackageName();
    if ((session->uCustFlags&FE_ROOM_FLAG_RANKED))
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION4,GetLocalizedString(FE_KEY_COMMON_YES));
    else
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION4,GetLocalizedString(FE_KEY_COMMON_NO));
    const char* distUnits;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        distUnits=GetLocalizedString(FE_KEY_HUD_KMS);
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION5,"%$0.1f %s",
            static_cast<double>(parms->GetRaceLengthMeters()*0.001f),distUnits);
    } else {
        distUnits=GetLocalizedString(FE_KEY_HUD_MILES);
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION5,"%$0.1f %s",
            static_cast<double>(parms->GetRaceLengthMeters()*0.000621372776f),distUnits);
    }
    unsigned char laps=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(session->strParams,"L"),0));
    if (parms->GetRaceType()==1)
        FEPrintf(pGameRoom->GetPackageName(),FE_GAME_ROOM_OPTION6,"%d",static_cast<int>(laps));
    else {
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION6,GetLocalizedString(FE_TEXT_NA_UPPER));
    }
    currentPackageName=pGameRoom->GetPackageName();
    if ((session->uCustFlags&FE_ROOM_FLAG_NITROUS))
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION7,GetLocalizedString(FE_KEY_COMMON_ON));
    else
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION7,GetLocalizedString(FE_KEY_COMMON_OFF));
    currentPackageName=pGameRoom->GetPackageName();
    if (FEDatabase->GetOnlineSettings()->PerformanceMatching)
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION8,GetLocalizedString(FE_KEY_COMMON_ON));
    else
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION8,GetLocalizedString(FE_KEY_COMMON_OFF));
    currentPackageName=pGameRoom->GetPackageName();
    if ((session->uCustFlags&FE_ROOM_FLAG_COLLISION_DETECTION))
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION9,GetLocalizedString(FE_KEY_COMMON_ON));
    else
        FEPrintf(currentPackageName,FE_GAME_ROOM_OPTION9,GetLocalizedString(FE_KEY_COMMON_OFF));
}

void UIOLGameRoom::MaybeUpdateSession()
{
    if (!doUpdateSession) return;
    doUpdateSession=false;
    LobbyApiUserSetT* session=LobbyGameSessions::Instance().GetMySession();
    if (session) {
        RichPresence::Instance()->SetSession(session->strName);
        unsigned int eventHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(session->strParams,"E"),0));
        RichPresence::Instance()->SetEventHash(eventHash);
        RichPresence::Instance()->SetSessionPasswordProtected(FEDatabase->GetOnlineSettings()->Passworded);
        RichPresence::Instance()->SetPassword(FEDatabase->GetOnlineSettings()->Password);
        RichPresence::Instance()->SetSessionPrivate(FEDatabase->GetOnlineSettings()->IsPrivateRoom);
        PopulatePlayerList();
        if (LobbyGames::Instance().GetMyGame()) DisplayGameDetails(this);
    }
}

struct SDisqRatingHighlights
{
    int MaxDisqualifications;
    char* pHighlightName;
    char* pUnHighlightName;
};
static SDisqRatingHighlights gsDisqRatings[5]={
    {25,const_cast<char*>("Highlight"),const_cast<char*>("UnHighlight")},
    {75,const_cast<char*>("D1_Highlight"),const_cast<char*>("D1_UnHighlight")},
    {150,const_cast<char*>("D2_Highlight"),const_cast<char*>("D2_UnHighlight")},
    {300,const_cast<char*>("D3_Highlight"),const_cast<char*>("D3_UnHighlight")},
    {0,const_cast<char*>("D4_Highlight"),const_cast<char*>("D4_UnHighlight")}
};

SDisqRatingHighlights* __fastcall UIOLGameRoom::gGetDisqRatingHighlightsFor(int NumDisqs)
{
    SDisqRatingHighlights* pRet=0;
    for (int i=0;i<4 && !pRet;++i)
        if (NumDisqs<=gsDisqRatings[i].MaxDisqualifications) pRet=&gsDisqRatings[i];
    if (!pRet) pRet=gsDisqRatings+4;
    return pRet;
}

extern "C" int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);

void UIOLGameRoom::AddSessionPlayers()
{
    LobbyGameSessions& lgs=LobbyGameSessions::Instance();
    LobbyApiUserSetT* mySession=lgs.GetMySession();
    LobbyApiPlayT* myGame=LobbyGames::Instance().GetMyGame();
    ScrollerSlot* slot=playerScroller.GetSelectedSlot();
    for (int i=0;i<mySession->iCount;++i) {

        slot=slot->GetNext();
        LobbyApiUserSetMemberT* member=lgs.GetMemberByIndex(i);
        if (!member) {
            AddOpenSlotAtIndex(i);
            continue;
        }
        PlayerScrollerDatum* datum=::new (__FILE__,__LINE__) PlayerScrollerDatum;
        if (myGame && !FEDatabase->IsLANMode()) {
            char name[32]={0};
            if (bStrCmp(member->strPers,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
                bStrCpy(name,member->strPers);
                HLBListFlagTempBuddy(BuddyCore::instance()->getApiRef(),name,BUDDY_NOTICE_TEMPORARY);
            }
        }
        datum->makingChanges=lgs.IsMemberMakingChanges(i);
        datum->AddData(member->strPers,0);
        FEngSNPrintf(datum->name,16,member->strPers);
        unsigned int NumDisqualifications=0;
        LobbyUsers& lobbyUsers=LobbyUsers::Instance();
        _OnlineRaceModeE currentRaceMode=lgs.GetRaceMode(0);
        if (lobbyUsers.GetUserRecord(mySession->strOwner) &&
            lobbyUsers.GetCarNameFromUserRecord(member->strPers,datum->carNameHash,datum->carPerformance) &&
            lobbyUsers.GetPointsFromUserRecord(member->strPers,datum->points,currentRaceMode) &&
            lobbyUsers.GetDisqualificationsFromUserRecord(member->strPers,NumDisqualifications))
            datum->m_bValidData=true;
        else lobbyUsers.GetUserOnlineRecord(member->strPers,GetUserOnlineRecordCB,this);
        if (FEDatabase->GetOnlineSettings()->RankedGame==false) NumDisqualifications=0;
        gGetDisqRatingHighlightsFor(static_cast<int>(NumDisqualifications));
        playerScroller.AddData(datum);
        playerScroller.Enable(datum);
        const char* currentPackageName=GetPackageName();
        FEngApplyScript(currentPackageName,FEngHashString("SCROLL_TEXT_%d",i+1),FE_KEY_SHOW,true);
    }
}

#pragma bss_seg(push, ".bss$723")
static bool gNeedToReCreateGame;
#pragma bss_seg(pop)

void UIOLGameRoom::MaybeCreateGameInSession()
{
    LobbyApiPlayT* myGame=LobbyGames::Instance().GetMyGame();
    LobbyGameSessions& lgs=LobbyGameSessions::Instance();
    LobbyApiUserSetT* mySession=lgs.GetMySession();
    if (gNeedToReCreateGame && mySession && (!myGame || myGame->iIdent<0) &&
        FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING) {
        bool gameAlreadyExists=false;
        for (int i=0;i<mySession->iCount;++i) {
            LobbyApiUserSetMemberT* thisPlayer=lgs.GetMemberByIndex(i);
            if (thisPlayer && thisPlayer->iGame>0) gameAlreadyExists=true;
        }
        if (!gameAlreadyExists) {
            gNeedToReCreateGame=false;
            lgs.CreateGameInSession();
            lgs.SettingsHaveChanged();
        }
    }
}



struct InvitationList
{
    int numberOfInvitedPlayers;
    char* pInvitedPlayerNames[32];
    bool isXGameInvite[32];
    bool isInRoom[32];
};

InvitationList g_inviteList;
extern BuddySettings gBuddySettings;
BuddySettings EA_Messenger_GetBuddySettings(HLBBudT* buddy);

void UIOLGameRoom::SendChallengeInvite(char* name)
{
    bool newChallenge=false;
    if (!name) {
        name=gBuddySettings.buddyName;
        newChallenge=true;
    }
    BuddySettings buddySettings;
    buddySettings=EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(name));
    if (buddySettings.isPassive) {
        DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,FE_TEXT_SESSION_REQUEST_DECLINED,name);
        return;
    }
    bool bAlreadyInvited=false;
    for (int i=0;i<32;++i) {
        if (!bStrCmp(g_inviteList.pInvitedPlayerNames[i],name)) {
            if (newChallenge) g_inviteList.isXGameInvite[i]=!gBuddySettings.IsSameProduct;
            bAlreadyInvited=true;
            break;
        }
    }
    if (g_inviteList.numberOfInvitedPlayers<32 && !bAlreadyInvited) {
        bStrCpy(g_inviteList.pInvitedPlayerNames[g_inviteList.numberOfInvitedPlayers++],name);
        g_inviteList.isXGameInvite[g_inviteList.numberOfInvitedPlayers-1]=!gBuddySettings.IsSameProduct;
    }
}



int onlineSessionCountdown=-1;

extern __declspec(allocate(".data$Y30")) const char* const g_GameRoomName="OL_GameRoom.fng";

extern __declspec(allocate(".data$Y31")) const char* const g_LOBBY_ROOM_SCREEN="OL_LobbyRoom.fng";



extern __declspec(allocate(".data$Y32")) const char* const gOnlineMainMenu="OL_MAIN.fng";

void UIOLGameRoom::PopulatePlayerList()
{
    LobbyApiUserSetT* session = LobbyGameSessions::Instance().GetMySession();
    LobbyGames::Instance().GetMyGame();
    unsigned int previousIndex = playerScroller.GetSelectedSlotIndex();
    PlayerScrollerDatum* previous = static_cast<PlayerScrollerDatum*>(playerScroller.GetSelectedDatum());
    unsigned int localHash = FEngHashString(FEDatabase->GetOnlineSettings()->GetLobbyPersona());

    if (!session || LobbyCore::Instance().IsSuspended())
    {
        InitializePlayerList();
        return;
    }

    unsigned int previousHash = 0;
    if (playerScroller.GetSelectedSlot() != m_startReadySlot && previous)
        previousHash = FEngHashString(previous->name);

    playerScroller.DeleteScrollerData();
    AddSessionPlayers();
    for (int i = session->iCount; i < session->iSize; ++i)
        AddOpenSlotAtIndex(i);

    for (int i = session->iSize; i < cOnlineSettings::MaxOnlinePlayers; ++i)
    {
        void* memory = ::operator new[](sizeof(PlayerScrollerDatum));
        PlayerScrollerDatum* datum = memory ? ::new(memory) PlayerScrollerDatum : 0;
        datum->AddData("", 0);
        FEngSNPrintf(datum->name, sizeof(datum->name), "");
        playerScroller.AddData(datum);
        playerScroller.Disable(datum);
        FEngSetScript(GetPackageName(), FEngHashString("READY_INDICATOR_%d", i + 1), FE_KEY_HIDE, true);
        FEngSetScript(GetPackageName(), FEngHashString("STATUS_%d", i + 1), FE_KEY_HIDE, true);
        FEngSetScript(GetPackageName(), FEngHashString("HIGH_LIGHT_%d", i + 1), FE_KEY_UNHIGHLIGHT, true);
    }

    ScrollerSlot* previousSlot = 0;
    ScrollerSlot* localSlot = 0;
    ScrollerSlot* slot = playerScroller.GetFirstSlot();
    for (unsigned int index = 1; index < playerScroller.GetNumSlots(); ++index)
    {
        slot = slot->GetNext();
        PlayerScrollerDatum* datum = static_cast<PlayerScrollerDatum*>(playerScroller.FindDatumInSlot(slot));
        unsigned int hash = FEngHashString(datum->name);
        if (previousHash && previousHash == hash && bStrCmp(datum->name, ""))
            previousSlot = slot;
        if (localHash == hash)
            localSlot = slot;
    }

    playerScroller.Reset(true);
    if (!m_bSetSelectionToUser && localSlot)
    {
        m_bSetSelectionToUser = true;
        playerScroller.SetSelected(localSlot);
    }
    else if (previousSlot)
        playerScroller.SetSelected(previousSlot);
    else
        playerScroller.SetSelected(playerScroller.GetSlot(previousIndex ? previousIndex - 1 : 0));
    mSelectedPlayerDatum = static_cast<PlayerScrollerDatum*>(playerScroller.GetSelectedDatum());
    playerScroller.HighlightSelected();
    playerScroller.Update(true);
    Redraw();
}

#include "OnlineMenuScreens.hpp"
#include "../../../FECarViewer.hpp"
#include "../../../FEPackageManager.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../../world/OnlineManager.hpp"
#include "../../../../world/CarInfo.hpp"
#include "../../../../online/NetworkCore.hpp"

void ExitOnlineMode(const char* currentPackageName);
extern "C" int HLBListCancelGameInvite(HLBApiRefT* api,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" void LobbyChalDeclineChallenge(LobbyChalRefT* challenge,int reason);
void OnlineManager::SetGameSeed(unsigned int seed) { GameSeed=seed; }

void UIOLGameRoom::VerifyMyCar()
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    RaceSettings* settings=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11));
    m_carHandle=settings->GetSelectedCar(0);
    m_carRecord=stable->GetCarRecordByHandle(m_carHandle);
    m_rideInfo=CarViewer::GetRideInfo(eCARVIEWER_PLAYER1_CAR);
}

void UIOLGameRoom::LeaveSession()
{
    LobbyChat::Instance().CancelAllInvites();
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    if (sessions.GetMySession()) {
        if (sessions.LeaveSession(LeaveSessionCB,this)>0) settings->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
        else DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,FE_MSG_FEMSG_DISCONNECT,GetLocalizedString(FE_TEXT_GAME_SERVER_UNAVAILABLE));
    } else {
        sessions.LeaveSession(0,0);
        if (settings->GetState()==cOnlineSettings::OLS_CONNECTED_TO_ISP) TheOnlineManager.Disconnect(true);
        ExitToOnlineMain();
    }
    RichPresence::Instance()->SetBuddyState(HLB_STAT_CHAT);
}

UIOLGameRoom::UIOLGameRoom(ScreenConstructorData* data)
    :MenuScreen(data),m_InfoBoxTimer(),playerScroller(GetPackageName(),"scroll_area","scrollbar",true,true,false,true),
      mChat(GetPackageName()),startButtonEnabled(false),the_type_area(0),msgHandle(0),m_initialRoomState(0),
      m_rideInfo(0),m_carHandle(0),m_carRecord(0),m_viewingModalDisplay(false),m_setDimState(false),
      m_startGameTimer(),m_bTestStartGameTimeOut(false),m_sendPrivateMsg(false),m_startReadySlot(0),
      m_isPrivateRoom(false),m_numPlayers(0),m_bWaitingToViewCar(false),m_slotIndex(0),m_bShowingHostModal(false),
      m_bShowingClientModal(false),m_bSetSelectionToUser(false),m_bLocallyReady(true),m_bReadyButtonPressed(false),
      doUpdateSession(false),doDismissDialog(false),doSwitchToLobby(false),m_bChangingSettings(false),
      m_isRaceStarted(0),m_leavingAfterDecline(0),exitToParentAfterLeavingSession(0),
      m_loadingPlayerDetails(0),delayedDialogDetails()
{
    const char* pkg=GetPackageName();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    if (TheOnlineManager.GetState()!=OLS_LOBBY_IN_LOBBY)
    {
        if (LobbyCore::Instance().IsSuspended()) LobbyCore::Instance().Resume(true);
        TheOnlineManager.StartLobby();
    }
    struct ConnectionUpdate { static void OnUpdate(ConnApiRefT* connApiRefT,ConnApiCbInfoT* event,void* context) {
        if (event->eType!=CONNAPI_CBTYPE_GAMEEVENT || event->eNewStatus!=CONNAPI_STATUS_DISC) return;
        UIOLGameRoom* screen=static_cast<UIOLGameRoom*>(context);
        ConnectionCore& connection=ConnectionCore::Instance();
        if (LobbyGameSessions::Instance().GetMySession() && connection.GetPlayer(event->iClientId)==connection.GetPlayer(0))
        {
            screen->exitToParentAfterLeavingSession=true;
            screen->LeaveSession();
        }
    } };
    ConnectionCore::Instance().SetCallback(ConnectionUpdate::OnUpdate,this);
    m_isPrivateRoom=settings->IsPrivateRoom;
    for (int i=0;i<32;++i) g_inviteList.pInvitedPlayerNames[i]=new char[32]();
    std::memset(g_inviteList.isXGameInvite,0,sizeof(g_inviteList.isXGameInvite));
    std::memset(g_inviteList.isInRoom,0,sizeof(g_inviteList.isInRoom));
    g_inviteList.numberOfInvitedPlayers=1;
    g_inviteList.isInRoom[0]=true;
    bStrCpy(g_inviteList.pInvitedPlayerNames[0],settings->GetLobbyPersona());
    VerifyMyCar();
    the_type_area=FEngFindObject(pkg,FE_ONLINE_CHAT_BODY);
    Setup();
    for (int i=1;i<=4;++i) FEngSetScript(pkg,FEngHashString("STATUS_%d",i),FE_KEY_HIDE,true);
    InitializePlayerList();
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    struct SessionUpdate { static void OnUpdate(LobbyGameSessionsN::SessionStatusCode code,const LobbyApiUserSetT* lobbyApiUserSetT,void* context){
        UIOLGameRoom* screen=static_cast<UIOLGameRoom*>(context);
        switch (code) {
        case LobbyGameSessionsN::SESSION_DELETED:
            DialogInterface::ShowOneButton(screen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_CLOSE_DIALOG_NOTIFICATION,FE_KEY_CLOSE_DIALOG_NOTIFICATION,GetLocalizedString(FE_TEXT_UNAVAILABLE_SESSION_ALERT));
            RichPresence::Instance()->SetSession("");
            break;
        case LobbyGameSessionsN::SESSION_CHANGED: screen->doUpdateSession=true;break;
        case LobbyGameSessionsN::SESSION_KICKED:
            ConnectionCore::Instance().LeaveSession();
            DialogInterface::ShowOneButton(screen->GetPackageName(),"",dialog_alert,text_hash_ok,FE_KEY_CLOSE_DIALOG_NOTIFICATION,FE_KEY_CLOSE_DIALOG_NOTIFICATION,GetLocalizedString(FE_TEXT_REMOVED_BY_HOST));
            DialogInterface::SetDismissedByAnotherDialogMsg(FE_KEY_CLOSE_DIALOG_NOTIFICATION);
            break;
        case LobbyGameSessionsN::GAME_STARTED:
            if (LobbyApiPlayT* game=LobbyGames::Instance().GetMyGame()) {
                char personas[4][16]={};
                for (int i=0;i<game->iCount && i<4;++i) bStrCpy(personas[i],game->aOpponents[i].strPers);
                TheOnlineManager.SetPlayerIDs(personas);
                TheOnlineManager.SetGameSeed(game->uSeed);
                if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
                    LobbyGameSessions::Instance().UpdateSessionOption(true);
                cFEng::Get()->QueueGameMessage(FE_ONLINE_SESSION_NOTIFICATION,screen->GetPackageName(),255);
            }
            break;
        default:break;
        }
    } };
    sessions.SetSessionUpdateCB(SessionUpdate::OnUpdate,this);
    sessions.FinishSessionChanges();
    if (settings->GameDetails==eHOSTING)
    {
        if (!sessions.GetMySession())
        {
            if (sessions.CreateSession(settings->GetLobbyPersona(),CreateSessionCB,this)>0) {
                settings->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
                msgHandle=DialogInterface::ShowMessage(pkg,"",dialog_alert,GetLocalizedString(FE_KEY_OL_CREATING_GAME));
            } else DialogInterface::ShowOneButton(pkg,"",dialog_alert,text_hash_ok,FE_KEY_CLOSE_DIALOG_NOTIFICATION,FE_KEY_CLOSE_DIALOG_NOTIFICATION,GetLocalizedString(FE_TEXT_SESSION_CREATION_FAILED));
        }
        else { sessions.CreateGameInSession();sessions.SettingsHaveChanged(); }
    }
    else {
        FEngSetInvisible(pkg,FE_ONLINE_PENDING_INDICATOR);
        FEngSetInvisible(pkg,FE_KEY_PC_EDIT_RACE_OPTIONS);
    }
    DisplayGameDetails(this);
    LobbyChat::Instance().SetChatCallback(&mChat,ReceiveChatCB);
    FEPrintf(pkg,FE_ONLINE_CHAT_BODY_INT,"");
    Redraw();
    LobbyChat& chat=LobbyChat::Instance();
    while (chat.GetNumReceivedInvites()) {
        Invite* invite=chat.GetReceivedInvite(0u);
        if (!invite || chat.RespondToInvite(invite->player,invite->gameIdent,LobbyChatN::RESPONSE_DECLINE)<0) break;
    }
    UpdateStatusIcons(1,false);
    playerScroller.SetMouseDownMsg(FE_KEY_BUTTON_PRESSED);
    playerScroller.SetClickToSelectMode(true);
    if (LobbyApiUserSetT* session=sessions.GetMySession())
    {
        FilterGameSessionParamsT filter(1,session->strName);
        struct SessionSearch { static void OnUpdate(LobbyApiMsgT* lobbyMessage,void* context) {
            static_cast<UIOLGameRoom*>(context)->doUpdateSession=true;
        } };
        sessions.FindSessions(filter,SessionSearch::OnUpdate,this);
    }
}

UIOLGameRoom::~UIOLGameRoom()
{
    if (HLBApiRefT* api=BuddyCore::instance()->getApiRef()) HLBListCancelGameInvite(api,0,0);
    for (int i=0;i<32;++i) { delete[] g_inviteList.pInvitedPlayerNames[i];g_inviteList.pInvitedPlayerNames[i]=0; }
    g_inviteList.numberOfInvitedPlayers=0;
    if (msgHandle) DialogInterface::DismissDialog(msgHandle);
    if (FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN)
    {
        LobbyChat::Instance().SetChatCallback(0,0);
        LobbyGameSessions::Instance().SetSessionUpdateCB(0,0);
        LobbyCore::Instance().AbortAllCommands();
    }
    ConnectionCore::Instance().SetCallback(0,0);
    mSelectedPlayerDatum=0;
}

extern Timer KBCreationTimer;
extern float g_KBDelaySeconds;

static bool GameRoomKeyboardReady()
{
    const int ticks=static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-
        static_cast<unsigned int>(KBCreationTimer.GetPackedTime()));
    return !(static_cast<long double>(ticks)*0.00025f<g_KBDelaySeconds);
}

void UIOLGameRoom::BeginChat(bool direct)
{
    if (!GameRoomKeyboardReady()) return;
    if (direct) {
        m_sendPrivateMsg=true;
        m_setDimState=m_viewingModalDisplay=true;
        ScrollPlayerList(0);
        FEngBeginTextInput(FE_ONLINE_CHAT_BODY,0,"","",115);
        bEnableEAMessenger=false;
    } else if (LobbyGames::Instance().GetMyGame()) {
        LobbyGameSessions::Instance().StartSessionChanges();
        FEngBeginTextInput(FE_ONLINE_CHAT_BODY,0,"",GetLocalizedString(FE_KEY_UI_CHAT),115);
    }
}


void UIOLGameRoom::SetRoomConnecting(int row, bool connecting)
{
    if (row==1) return;
    const unsigned int spinner=FE_ONLINE_SPINNER_BASE+row;
    const unsigned int phase=connecting?FE_KEY_SHOW:FE_KEY_HIDE;
    FEObject* icon=FEngResolvePackageObject(GetPackageName(),spinner);
    if (!FEngIsScriptRunning(icon,phase))
        FEngApplyScript(GetPackageName(),spinner,phase,true);
}

void UIOLGameRoom::SetRoomPing(int row, int strength, bool pending)
{
    const char* pkg=GetPackageName();
    const unsigned int signal=pending?FE_KEY_UNKNOWN_SIGNAL:(strength==3?FE_ONLINE_SIGNAL_STRONG:(strength==2?FE_ONLINE_SIGNAL_MEDIUM:FE_ONLINE_SIGNAL_WEAK));
    for (int level=1;level<=3;++level) {
        char name[32]={0};
        FEngSNPrintf(name,sizeof(name),"Ping_Circle_%d_%d",row,level);
        const unsigned int circle=FEHashUpper(name);
        const unsigned int script=level<=strength?signal:FE_KEY_OFF;
        if (!FEngIsScriptRunning(pkg,circle,script)) FEngSetScript(pkg,circle,script,true);
    }
    const unsigned int indicator=FE_ONLINE_SIGNAL_INDICATOR_BASE+row;
    const unsigned int phase=pending?FE_KEY_SHOW:FE_KEY_HIDE;
    if (!FEngIsScriptRunning(pkg,indicator,phase)) FEngSetScript(pkg,indicator,phase,true);
}



void UIOLGameRoom::UpdateRoomConnections()
{
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    ConnectionCore& connection=ConnectionCore::Instance();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    int latency=-1;
    if (settings->GameDetails==eHOSTING) latency=0;
    else if (connection.GetNumPlayers() && connection.GetPlayer(0)) {

        ConnApiClientT* host=connection.GetPlayer(0);
        if (host && host->GameInfo.eStatus==CONNAPI_STATUS_ACTV) {
            host=connection.GetPlayer(0);
            if (host && host->GameInfo.eStatus==CONNAPI_STATUS_ACTV && host->pGameLinkRef) {
                NetworkLinkStatistics* statistics=NetGameLinkStatus(host->pGameLinkRef);
                if (statistics) latency=static_cast<int>(statistics->peerLatency);
            }
        }
    }
    sessions.SetSessionLatency(latency);
    LobbyApiUserSetT* session=sessions.GetMySession();
    if (session && session->iIdent>0) {
        int index=0;
        const int count=session->iCount;
        for (;index<count;++index) {
            const int row=index+1;
            const int status=sessions.GetMemberConnectionStatusLocked(index);
            if (!sessions.GetMemberByIndex(index) || (index && !status)) {
                SetRoomPing(row,0,false);
                SetRoomConnecting(row,false);
            } else if (status && status!=CONNAPI_STATUS_ACTV) {
                SetRoomPing(row,0,false);
                SetRoomConnecting(row,true);
            } else {
                SetRoomConnecting(row,false);
                const int ping=sessions.GetMemberLatency(index);
                SetRoomPing(row,ping<=50?3:(ping<=150?2:1),ping<0);
            }
        }
        for (;index<4;++index) {
            SetRoomPing(index+1,0,false);
            SetRoomConnecting(index+1,false);
        }
    }
    SetRoomPing(1,0,false);
}

void UIOLGameRoom::UpdateCountdown()
{
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    LobbyApiPlayT* game=LobbyGames::Instance().GetMyGame();
    LobbyApiUserSetT* session=sessions.GetMySession();
    const char* pkg=GetPackageName();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    ConnectionCore& connection=ConnectionCore::Instance();


    m_bChangingSettings=false;
    for (unsigned int i=0;i<playerScroller.GetNumSlots();++i) {
        ScrollerSlot* slot=playerScroller.GetSlot(i);
        PlayerScrollerDatum* datum=slot?static_cast<PlayerScrollerDatum*>(playerScroller.FindDatumInSlot(slot)):0;
        unsigned int script=FE_KEY_GREY;
        if (datum && datum->IsEnabled()) {
            if (datum->makingChanges || (i && sessions.GetMemberConnectionStatusLocked(i)!=3)) {
                script=FE_ONLINE_CHANGING_SETTINGS;
                m_bChangingSettings=true;
            } else {
                LobbyApiUserSetMemberT* member=sessions.GetMemberByIndex(i);
                script=(!game && member && member->iGame>0)?FE_ONLINE_CHANGING_SETTINGS:FE_KEY_READY;
            }
        }
        FEngSetScript(pkg,FEngHashString("READY %d",i+1),script,true);
    }
    FEngSetScript(pkg,FE_KEY_LOADER,m_bChangingSettings?FE_KEY_SHOW:FE_KEY_HIDE,true);
    if ((m_InfoBoxTimer-RealTimer).GetPackedTime()<=0) {
        FEngSetScript(pkg,FE_ONLINE_ROOM_OPTIONS,FE_KEY_HIDE,true);
        unsigned int label=0;
        if (session && !game && !m_isRaceStarted) label=FE_KEY_OL_RACE_IN_PROGRESS;
        else if (session && settings->MinOnlinePlayers>session->iCount) label=FE_TEXT_WAITING_FOR_PLAYERS;
        else if (session && connection.GetNumConnectedPlayers()+1!=session->iCount) label=FE_TEXT_WAITING_PLAYERS_CONNECT;
        else if (onlineSessionCountdown>=0 && onlineSessionCountdown<=5) label=FE_TEXT_ALL_PLAYERS_ESTABLISHED_LOCKED;
        else if (pcSessionHurryStop) { label=FE_TEXT_COUNTDOWN_RESUMED; pcSessionHurryStop=false; }
        else if (pcSessionHurryStart) {
            label=FE_TEXT_ALL_PLAYERS_READY;
            pcSessionHurryStart=false;
            m_InfoBoxTimer.SetTime(RealTimer.GetSeconds()+3.0f);
        }
        if (label) {
            FEngSetScript(pkg,FE_ONLINE_ROOM_OPTIONS,FE_KEY_SHOW,true);
            FEngSetLanguageHash(pkg,FE_ONLINE_ROOM_STATUS,label);
        }
    }


    if (!session || m_isRaceStarted) return;
    onlineSessionCountdown=static_cast<int>(sessions.GetSecsBeforeHostCanStart());
    if (onlineSessionCountdown>0) {
        if (!FEngIsScriptRunning(pkg,FE_KEY_START_GROUP,FE_KEY_SHOW)) {
            FEngSetScript(pkg,FE_KEY_START_GROUP,FE_KEY_SHOW,true);
            FEngSetScript(pkg,FE_ONLINE_CHANGE_CAR_PANEL,FE_KEY_SHOW,true);
            FEngSetLanguageHash(pkg,FE_ONLINE_CHANGE_CAR_PANEL,FE_TEXT_RACE_BEGINS);
        }
        const unsigned int phase=onlineSessionCountdown>10?FE_KEY_SHOW:
            (onlineSessionCountdown>5?FE_KEY_FLASH:FE_ONLINE_COUNTDOWN_URGENT);
        if (!FEngIsScriptRunning(pkg,FE_KEY_COUNTDOWN,phase)) FEngSetScript(pkg,FE_KEY_COUNTDOWN,phase,true);
        FEPrintf(pkg,static_cast<int>(FE_KEY_COUNTDOWN),"%d",onlineSessionCountdown);
    } else if (!onlineSessionCountdown) {
        FEPrintf(pkg,static_cast<int>(FE_KEY_COUNTDOWN),"0");
        m_isRaceStarted=1;
    } else if (!FEngIsScriptRunning(pkg,FE_KEY_COUNTDOWN,FE_KEY_HIDE)) {
        FEngSetScript(pkg,FE_KEY_COUNTDOWN,FE_KEY_HIDE,true);
        FEngSetScript(pkg,FE_KEY_START_GROUP,FE_KEY_HIDE,true);
        FEngSetScript(pkg,FE_ONLINE_CHANGE_CAR_PANEL,FE_KEY_HIDE,true);
    }
    if (!onlineSessionCountdown && settings->GameDetails==eHOSTING && game) {
        LobbyGames& games=LobbyGames::Instance();
        if (games.GetMyGame()->iCount<2)
        {
            DialogInterface::ShowOneButton(pkg,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,
                "Game failed to start. <UNLOCALIZED TEXT>");
            return;
        }
        LobbyChat::Instance().CancelAllInvites();
        const int result=games.StartGame(StartGameCB,this,false);
        if (result>0)
        {
            RichPresence::Instance()->SetBuddyState(HLB_STAT_PASSIVE);
            FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
            msgHandle=0;
            DialogInterface::ShowMessage(pkg,"",dialog_alert,FE_TEXT_STARTING_GAME_SESSION);
            m_startGameTimer.SetTime(RealTimer.GetSeconds()+65.0f);
            m_bTestStartGameTimeOut=true;
        }
        else
        {
            if (!result) games.UnlockGame(0,0);
            DialogInterface::ShowOneButton(pkg,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,
                GetLocalizedString(result?FE_TEXT_GAME_START_FAILED:FE_TEXT_INSUFFICIENT_READY_PLAYERS));
        }
    }
    cFEng::Get()->QueueGameMessage(FE_KEY_UPDATE_COUNTDOWN_UINT,0,0);
    FEObject* timer=FEngFindObject(pkg,FE_KEY_COUNTDOWN);
    if (timer) timer->Flags|=FE_TEXT_PLAIN;
}

inline char* UIOLGameRoom::ChatBuffer::GetChatBuffer()
{
    return mBuffer;
}

bool UIOLGameRoom::HandleSessionMessage(unsigned int message,FEObject* obj)
{
    cFEng* engine=cFEng::Get();
    const char* pkg=GetPackageName();
    switch (message)
    {
    case FE_ONLINE_ROOM_PROMPT:
        DialogInterface::ShowTwoButtons(pkg,"",dialog_alert,FE_KEY_OL_SUBMIT,text_hash_cancel,
            dialog_message_yes,dialog_message_cancel,dialog_message_cancel,first_dialog_button2,FE_TEXT_REPORT_ABUSIVE_LANGUAGE);
        break;
    case dialog_message_yes:
        if (mSelectedPlayerDatum) {
            LobbyUsers::Instance().SubmitFeedback(mSelectedPlayerDatum->name,mChat.GetChatBuffer(),
                LobbyCmd_callback<&UIOLGameRoom::SubmitComplaintCB>::call,this);
            msgHandle=DialogInterface::ShowMessage(pkg,"animating",dialog_none,FE_TEXT_SENDING_FEEDBACK_PLEASE_WAIT);
        }
        break;
    case FE_ONLINE_RESTORE_ROOM: {
        FEPackage* current=engine->FindPackageWithControl();
        if (current && bStrCmp(current->GetName(),pkg)) engine->QueueChildPackagePops(pkg);
        doSwitchToLobby=true;
        break;
    }
    case FE_ONLINE_SESSION_NOTIFICATION:
        FEManager::Get()->SuppressControllerError(true);
        engine->PopErrorPackage();
        LobbyCore::Instance().Suspend();
        TheOnlineManager.StartOnlineRace();
        if (FEDatabase->GetOnlineSettings()->GameDetails!=eHOSTING) {
            if (msgHandle) DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
            DialogInterface::ShowMessage(pkg,"",dialog_alert,FE_TEXT_STARTING_GAME_SESSION);
            RichPresence::Instance()->SetBuddyState(HLB_STAT_PASSIVE);
            m_startGameTimer.SetTime(RealTimer.GetSeconds()+70.0f);
            m_bTestStartGameTimeOut=true;
        }
        break;
    case FE_KEY_HANDLE_MOUSE_OBJECT: {
        if (!obj) break;
        const int row=static_cast<int>(obj->NameHash-FE_GAME_ROOM_OPTION_BUTTON1);
        if (row<0 || row>=4) break;
        const int current=static_cast<int>(playerScroller.GetSelectedNodeIndex())-1;
        if (row==current) engine->SendGameNotification(FE_MSG_PAD_ACCEPT,pkg,255);
        else if (row>current) {
            for (int i=current;i<row;++i) ScrollPlayerList(1);
        } else {
            for (int i=current;i>row;--i) ScrollPlayerList(-1);
        }
        break;
    }
    case FE_KEY_PAD_UP:
    case FE_KEY_PAD_DOWN:
        ScrollPlayerList(message==FE_KEY_PAD_UP?-1:1);
        m_slotIndex=playerScroller.GetSelectedNodeIndex();
        break;
    default: return false;
    }
    return true;
}

void UIOLGameRoom::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if (HandleSessionMessage(message,obj)) return;
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    cFEng* engine=cFEng::Get();
    const char* pkg=GetPackageName();
    PlayerScrollerDatum* selected=static_cast<PlayerScrollerDatum*>(playerScroller.GetSelectedDatum());

    switch (message)
    {
    case FE_KEY_CLOSE_DIALOG_NOTIFICATION:
        if (HLBApiRefT* api=BuddyCore::instance()->getApiRef()) HLBListCancelGameInvite(api,0,0);
        if (LobbyChalRefT* challenge=BuddyCore::instance()->GetLobbyChallengeApiRef()) LobbyChalDeclineChallenge(challenge,1);
        m_leavingAfterDecline=1;
        LeaveSession();
        break;
    case FE_ONLINE_EXIT_ROOM: ExitToOnlineMain();break;
    case FE_MSG_FEMSG_DISCONNECT: ExitOnlineMode(pkg);break;
    case FE_KEY_INIT_COMPLETE:
        if (sessions.GetMySession()) DisplayGameDetails(this);
        UpdateEAMIcons();break;
    case FE_ONLINE_ROOM_NOTIFICATION:
        DialogInterface::ShowOneButton(pkg,"",dialog_alert,text_hash_ok,FE_ONLINE_RESTORE_ROOM,GetLocalizedString(FE_TEXT_PEER_CONNECTION_FAILED));break;
    case FE_MESSENGER_INVITE_EXPIRED:case FE_ONLINE_INVITE_CHANGED:case FE_ONLINE_INVITE_CLOSED:case FE_GAME_ROOM_CHANGE_SELECTION:case FE_MESSENGER_REFRESH_MESSENGER:
        m_viewingModalDisplay=false;bEnableEAMessenger=true;break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (m_setDimState) { playerScroller.UnHighlightSelected();m_setDimState=false; }
        if (NetworkCore::Instance().GetConnectionStatusPC()) break;
        MaybeCreateGameInSession();
        MaybeDismissDialog();
        MaybeShowDelayedDialog();
        MaybeSwitchToLobby();
        MaybeUpdateSession();
        UpdateCountdown();
        if (!LobbyGames::Instance().GetMyGame()) {
            FEngSetInvisible(pkg,FE_KEY_BUTTON3);
            FEngSetInvisible(pkg,FE_ONLINE_MATCH_PRIMARY);
            FEngSetInvisible(pkg,FE_ONLINE_MATCH_SECONDARY);
        } else {
            FEngSetVisible(pkg,FE_KEY_BUTTON3);
            FEngSetVisible(pkg,FE_ONLINE_MATCH_PRIMARY);
            FEngSetVisible(pkg,FE_ONLINE_MATCH_SECONDARY);
        }
        LobbyUsers::Instance().UpdateCarName();
        if (TheOnlineManager.GetState()!=OLS_DISCONNECTED) UpdateRoomConnections();
        if (TheOnlineManager.GetState()!=OLS_DISCONNECTED && m_bTestStartGameTimeOut &&
            RealTimer.GetSeconds()>m_startGameTimer.GetSeconds()) {
            m_bTestStartGameTimeOut=false;
            if (msgHandle) { DialogInterface::DismissDialog(msgHandle);msgHandle=0; }
            DialogInterface::ShowOneButton(pkg,"",dialog_alert,text_hash_ok,FE_ONLINE_EXIT_ROOM,FE_ONLINE_EXIT_ROOM,
                GetLocalizedString(TheOnlineManager.IsServer()?FE_TEXT_SESSION_CONNECTION_FAILED:FE_TEXT_CLIENT_SESSION_ENDED));
            TheOnlineManager.Disconnect(true);
            BuddyCore::instance()->resume();
        }
        break;
    case FE_MSG_PAD_ACCEPT: case FE_KEY_BUTTON_PRESSED:
        if (selected && selected->name[0]) {
            if (!bStrCmp(selected->name,settings->GetLobbyPersona())) {
        m_viewingModalDisplay=true;
        engine->QueuePackagePush("OL_GameRoom_Car_Select.fng",0,0,false);
        FEngSetScript(pkg,FE_ONLINE_MATCH_OPTIONS,FE_KEY_HIDE,true);
        FEngSetScript(pkg,FE_ONLINE_MATCH_DETAILS,FE_KEY_HIDE,true);
        FEngSetScript(pkg,FE_GAME_ROOM_INFO_GROUP,FE_KEY_HIDE,true);
        }
            else {
                mSelectedPlayerDatum=selected;
                m_viewingModalDisplay=true;
                m_loadingPlayerDetails=1;
                struct UserRecord { static void OnUpdate(LobbyApiMsgT* msg,void* context){
                    UIOLGameRoom* room=static_cast<UIOLGameRoom*>(context);
                    room->m_loadingPlayerDetails=0;
                    if (!msg->code) cFEng::Get()->QueuePackagePush("OL_GameRoom_Player_Details.fng",0,0,false);
                    else room->m_viewingModalDisplay=false;
                } };
                LobbyUsers::Instance().GetUserOnlineRecord(selected->name,UserRecord::OnUpdate,this);
            }
        }
        break;
    case FE_KEY_PAD_BACK:
        if (settings->GameDetails==eHOSTING) {
            m_viewingModalDisplay=true;
            DialogInterface::ShowTwoButtons(pkg,"",dialog_alert,text_hash_ok,text_hash_cancel,FE_KEY_CLOSE_DIALOG_NOTIFICATION,FE_ONLINE_INVITE_CLOSED,FE_ONLINE_INVITE_CLOSED,
                first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_CLOSE_GAME_ROOM));
        } else LeaveSession();
        break;
    case FE_KEY_PAD_LTRIGGER:mChat.ScrollChatBodyUp();break;
    case FE_KEY_PAD_RTRIGGER:mChat.ScrollChatBodyDown();break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        playerScroller.UpdateMousePC();
        if (selected!=playerScroller.GetSelectedDatum()) ScrollPlayerList(0);
        mChat.mScrollBar.UpdateMouse();
        if (FEngIsPrimaryPressedOverObjectPC(the_type_area)) {
            if (!GameRoomKeyboardReady()) break;
            bEnableEAMessenger=false;
            FEngBeginTextInput(FE_ONLINE_CHAT_BODY,0,"","",115);
        } else if (FEngIsPrimaryPressedOverObjectPC(mChat.mpArrow1)) mChat.ScrollChatBodyUp();
        else if (FEngIsPrimaryPressedOverObjectPC(mChat.mpArrow2)) mChat.ScrollChatBodyDown();
        switch (mChat.mScrollBar.pcScrollDirection) {
        case eSD_PREV: case eSD_PAGE_PREV: mChat.ScrollChatBodyUp();break;
        case eSD_NEXT: case eSD_PAGE_NEXT: mChat.ScrollChatBodyDown();break;
        }
        {
            float wheel;
            FEngGetMouseWheelPC(wheel);
            if (wheel>0) mChat.ScrollChatBodyUp();
            else if (wheel<0) mChat.ScrollChatBodyDown();
        }
        break;
    case FE_MSG_PAD_BUTTON4:
        if (settings->GameDetails==eHOSTING) { {
        m_viewingModalDisplay=true;
        engine->QueuePackagePush("OL_GameRoom_Edit_Race.fng",0,0,false);
        FEngSetScript(pkg,FE_ONLINE_MATCH_OPTIONS,FE_KEY_HIDE,true);
        FEngSetScript(pkg,FE_ONLINE_MATCH_DETAILS,FE_KEY_HIDE,true);
        FEngSetScript(pkg,FE_GAME_ROOM_INFO_GROUP,FE_KEY_HIDE,true);
        }m_bShowingHostModal=true; }
        break;
    case FE_MSG_PAD_BUTTON1:
        if (bEnableEAMessenger) m_setDimState=m_viewingModalDisplay=true;
        break;
    case FE_KEY_SEND_PRIVATE_MESSAGE:BeginChat(true);break;
    case FE_MSG_PAD_BUTTON5:BeginChat(false);break;
    case FE_ONLINE_SHOW_GAME_DETAILS:m_viewingModalDisplay=false;DisplayGameDetails(this);break;
    case FE_KEY_CONFIRM_TEXT_ENTRY:
    case FE_KEY_CANCEL_TEXT_ENTRY:
        sessions.FinishSessionChanges();
        bEnableEAMessenger=!FEDatabase->IsLANMode();
        m_viewingModalDisplay=false;
        m_bShowingClientModal=m_bShowingHostModal=false;
        if (message==FE_KEY_CONFIRM_TEXT_ENTRY) {
            if (m_sendPrivateMsg) {
                char text[256];
                FEngSNPrintf(text,sizeof(text),"%s",FEngGetEditedString());
                if (selected) LobbyChat::Instance().SendChatMessage(text,selected->name,0,this);
            } else LobbyChat::Instance().SendChatMessage(FEngGetEditedString(),0,0,this);
        }
        m_sendPrivateMsg=false;
        PopulatePlayerList();
        ScrollPlayerList(0);
        break;
    case FE_MSG_FEMSG_DISPLAY_GAME_DETAILS:DisplayGameDetails(this);break;
    case FE_ONLINE_SEND_CHALLENGE:SendChallengeInvite(0);break;
    case FE_ONLINE_CHALLENGE_SENT:
        playerScroller.UnHighlightSelected();
        engine->QueuePackagePush("UI_OLViewTrack.fng",0,0,false);break;
    case FE_GAME_ROOM_UPDATE_ROOM:
        FEngSetScript(pkg,FE_ONLINE_MATCH_OPTIONS,FE_KEY_SHOW,true);
        FEngSetScript(pkg,FE_ONLINE_MATCH_DETAILS,FE_KEY_SHOW,true);
        ScrollPlayerList(0);
        break;
    }
}

MenuScreen* CreateOnlineGameRoomScreen(ScreenConstructorData* data)
{

    return AllocateOnlineMenuScreen<UIOLGameRoom>(data);
}

UIOLGameRoom::ChatBuffer::~ChatBuffer() {}

char* GetTranslatedString(int label_hash);

class UIOLLobbyRoom : public MenuScreen
{
    struct LobbyScrollerDatum : ScrollerDatum
    {
        int ident;
        char name[36];
        LobbyScrollerDatum() : ident(-1) { name[0]=0; }
    };
    Scrollerina sessions,options;
    bool focused,searchComplete;
    int count,dialog,searchDialog;
    FEObject* region;
    bool skipQualityCheck,wasQuickJoin,dirty,switchToRoom,dismissDialog;
    struct Dialog
    {
        bool pending;
        unsigned int label,accept,cancel;
        const char* text;
        Dialog() : pending(false),label(0),accept(0),cancel(0),text(0) {}
        Dialog(bool isPending,unsigned int labelHash,unsigned int acceptMessage,unsigned int cancelMessage,const char* dialogText)
            : pending(isPending),label(labelHash),accept(acceptMessage),cancel(cancelMessage),text(dialogText) {}
    } delayed;
    bool ascending[5];
    FEObject* actions[12];
    FEScrollBar bar;
    bool waiting;
    int joinCode;
    bool received;
    int sortColumn;
    eOnlineDisconnectPerc disconnectLimit;
    static void JoinSessionCB(LobbyApiMsgT* msg,void* context)
    {
        UIOLLobbyRoom* screen=static_cast<UIOLLobbyRoom*>(context);
        screen->joinCode=msg->code;
        screen->received=true;
    }
    static void FindSessionsCB(LobbyApiMsgT* msg,void* context)
    {
        UIOLLobbyRoom* screen=static_cast<UIOLLobbyRoom*>(context);
        screen->dismissDialog=true;
        screen->searchComplete=true;
        if (msg->code) {
            const char* text=GetLocalizedString(FE_TEXT_FILTER_UPDATE_FAILED);
            screen->delayed.label=text_hash_ok;
            screen->delayed.accept=DIALOG_MESSAGE_NOTHING;
            screen->delayed.cancel=DIALOG_MESSAGE_NOTHING;
            screen->delayed.text=text;
            screen->delayed.pending=true;
        }
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
    }

    int FindSessions()
    {
        if (FEDatabase->GetOnlineSettings()->GetState()==cOnlineSettings::OLS_LOBBY_IDLE) {
            if (FEDatabase->IsLANMode()) FEDatabase->GetOnlineSettings()->RankedGame=false;
            CarViewer::GetRideInfo(eCARVIEWER_PLAYER1_CAR);
            if (LobbyGameSessions::Instance().FindSessions(OnlineSessionFilter,FindSessionsCB,this)>=0) {
                FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
                searchDialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
                    text_hash_cancel,FE_ONLINE_CANCEL_SEARCH,GetLocalizedString(FE_TEXT_FETCHING_GAME_LIST));
                return 0;
            }
        }
        return -1;
    }
    void RefreshSessions()
    {
        if (FindSessions()>=0) return;
        if (dialog) DialogInterface::DismissDialog(dialog);
        dialog=0;
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
            text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,GetLocalizedString(FE_TEXT_FILTER_UNAVAILABLE));
    }
    LobbyApiUserSetT* selected()
    {
        if (!sessions.GetSelectedDatum()) return 0;
        LobbyScrollerDatum* row=static_cast<LobbyScrollerDatum*>(sessions.GetSelectedDatum());
        return row->name[0]?LobbyGameSessions::Instance().GetSessionByName(row->name):0;
    }
    void Setup()
    {
        const char* pkg=GetPackageName();
        for (int i=1;i<=9;++i) {
            ScrollerSlot* slot=::new(__FILE__,__LINE__) ScrollerSlot;
            char name[36];
            FEngSNPrintf(name,sizeof(name),"scroll_text_%d",i);
            slot->AddData(FEngFindString(pkg,FEHashUpper(name)));
            slot->AddData(FEngFindString(pkg,FE_ONLINE_SEARCH_TITLE));
            FEngSNPrintf(name,sizeof(name),"scroll_racers_%d",i);
            slot->AddData(FEngFindString(pkg,FEHashUpper(name)));
            FEngSNPrintf(name,sizeof(name),"High_Light_%d",i);
            slot->SetBacking(FEngFindObject(pkg,FEHashUpper(name)));
            sessions.AddSlot(slot);
        }
        ScrollerSlot* option=::new(__FILE__,__LINE__) ScrollerSlot;
        option->AddData(FEngFindString(pkg,FE_KEY_OPTION_BUTTON));
        options.AddSlot(option);
        const unsigned int labels[]={FE_TEXT_JOIN_GAME_SESSION,FE_TEXT_CREATE_NEW_GAME_SESSION,FE_TEXT_REFRESH,FE_TEXT_FILTER};
        for (int i=0;i<4;++i) {
            const unsigned int label=labels[i];
            ScrollerDatum* datum=::new(__FILE__,__LINE__) ScrollerDatum;
            datum->AddData(GetLocalizedString(label),0);
            options.AddData(datum);
            options.ScrollPrev();
            options.Update(true);
        }
        PopulateSessionsList();
    }


    void DisplaySessionDetails()
    {
        const char* pkg=GetPackageName();
        const char* selection=sessions.GetActiveSelection();
        LobbyScrollerDatum* row=selection && *selection?
            static_cast<LobbyScrollerDatum*>(sessions.FindDatum(selection)):0;
        LobbyApiUserSetT* session=row && row->name[0]?
            LobbyGameSessions::Instance().GetSessionByName(row->name):0;
        unsigned char laps=0;
        GRaceParameters* race=0;
        if (session) {
            unsigned int eventHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(session->strParams,"E"),0));
            laps=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(session->strParams,"L"),0));
            race=GRaceDatabase::Get().GetRaceFromHash(eventHash);
        }


        const bool visible=race!=0;
        FEngSetVisibility(FEngResolvePackageObject(pkg,FE_GAME_ROOM_MODE_IMAGE),visible);
        FEngSetVisibility(FEngResolvePackageObject(pkg,FE_ONLINE_SEARCH_TITLE),visible);
        for (unsigned int field=FE_GAME_ROOM_OPTION1;field<=FE_GAME_ROOM_OPTION7;++field)
            FEngSetVisibility(FEngResolvePackageObject(pkg,field),visible);
        if (!race) return;

        unsigned int label,texture;
        const int type=static_cast<int>(race->GetRaceType());
        switch (type) {
        case 0: label=FE_TEXT_SPRINT;texture=FE_ICON_SPRINT;break;
        case 1: label=FE_TEXT_CIRCUIT;texture=FE_ICON_CIRCUIT;break;
        case 2: label=FE_TEXT_DRAG;texture=FE_ICON_DRAG;break;
        case 3: label=FE_TEXT_LAP_KNOCKOUT;texture=FE_ICON_KNOCKOUT;break;
        default:label=FE_KEY_PHIL;texture=FE_ICON_KNOCKOUT;break;
        }
        FEngSetTextureHash(pkg,FE_GAME_ROOM_MODE_IMAGE,texture);
        FEngSetLanguageHash(pkg,FE_ONLINE_SEARCH_TITLE,label);
        const unsigned int track=CalcLanguageHash("TRACKNAME_",race);
        if (DoesStringExist(track)) FEngSetLanguageHash(pkg,FE_GAME_ROOM_OPTION1,track);
        else FEPrintf(pkg,FE_GAME_ROOM_OPTION1,"%s",race->GetEventID());
        const bool metric=FEDatabase->GetGameplaySettings()->SpeedoUnits==1;
        const char* units=GetLocalizedString(metric?FE_KEY_HUD_KMS:FE_KEY_HUD_MILES);
        const float scale=metric?0.001f:0.000621372776f;
        const double distance=static_cast<double>(race->GetRaceLengthMeters())*scale;
        FEPrintf(pkg,FE_GAME_ROOM_OPTION2,"%$0.1f %s",distance,units);
        if (type==1) FEPrintf(pkg,FE_GAME_ROOM_OPTION3,"%d",static_cast<int>(laps));
        else FEPrintf(pkg,FE_GAME_ROOM_OPTION3,"%s",GetLocalizedString(FE_TEXT_NA_UPPER));
        const unsigned int flags=session->uCustFlags;
        FEPrintf(pkg,FE_GAME_ROOM_OPTION4,"%s",GetLocalizedString(flags&FE_ROOM_FLAG_NITROUS?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF));
        FEPrintf(pkg,FE_GAME_ROOM_OPTION5,"%s",GetLocalizedString(flags&FE_ROOM_FLAG_RANKED?FE_KEY_COMMON_YES:FE_KEY_COMMON_NO));
        FEPrintf(pkg,FE_GAME_ROOM_OPTION6,"%s",GetLocalizedString(flags&FE_ROOM_FLAG_PERFORMANCE_MATCHING?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF));
        FEPrintf(pkg,FE_GAME_ROOM_OPTION7,"%s",GetLocalizedString(flags&FE_ROOM_FLAG_COLLISION_DETECTION?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF));
    }
    void DrawSessionsList()
    {

        const char* pkg=GetPackageName();
        LobbyScrollerDatum* datum=static_cast<LobbyScrollerDatum*>(sessions.GetTopDatum());
        for (int row=1;row<=9;++row)
        {
            ExtraSessionData* extra=datum?LobbyGameSessions::Instance().GetExtraSessionDataByIdent(datum->ident):0;
            const int ping=extra?extra->pingToHostInMsec:-1;
            const bool pending=extra && ping<0;
            const int strength=!extra?0:(ping<=75?3:(ping<=175?2:1));
            const unsigned int signal=pending?FE_KEY_UNKNOWN_SIGNAL:(strength==3?FE_ONLINE_SIGNAL_STRONG:(strength==2?FE_ONLINE_SIGNAL_MEDIUM:FE_ONLINE_SIGNAL_WEAK));
            for (int level=1;level<=3;++level)
            {
                char name[32]={0};
                FEngSNPrintf(name,sizeof(name),"Ping_Circle_%d_%d",row,level);
                const unsigned int circle=FEHashUpper(name);
                const unsigned int script=level<=strength?signal:FE_KEY_OFF;
                if (!FEngIsScriptRunning(pkg,circle,script))
                    FEngSetScript(pkg,circle,script,true);
            }

            const unsigned int indicator=FE_ONLINE_SIGNAL_INDICATOR_BASE+row;
            const unsigned int status=pending?FE_KEY_SHOW:FE_KEY_HIDE;
            if (!FEngIsScriptRunning(pkg,indicator,status))
                FEngSetScript(pkg,indicator,status,true);
            if (datum && datum!=sessions.GetLastDatum()) datum=static_cast<LobbyScrollerDatum*>(datum->GetNext());
            else datum=0;
        }
        sessions.Update(true);
        DisplaySessionDetails();
    }
    void PopulateSessionsList()
    {

        char old[64]={};
        if (const char* selection=sessions.GetActiveSelection()) {
            bStrNCpy(old,selection,63);
            sessions.UnHighlightSelected();
        }
        sessions.DeleteScrollerData();
        LobbyGameSessions& lobby=LobbyGameSessions::Instance();
        count=lobby.GetNumSessions();
        for (int i=0;i<count || i<9;++i)
        {
            LobbyScrollerDatum* row=::new(__FILE__,__LINE__) LobbyScrollerDatum;
            LobbyApiUserSetT* session=i<count?lobby.GetSessionByIndex(i):0;
            if (session) {
                row->ident=session->iIdent;
                bStrCpy(row->name,session->strName);
                const char* display=lobby.GetSessionDisplayName(session);
                row->AddData(display?display:row->name,0);
                const unsigned int flags=session->uCustFlags;
                if (flags&MIX_OBJ_TYPE_MASK) {
                    const unsigned int mode=flags&SESSION_FLAG_CIRCUIT?FE_TEXT_CIRCUIT:(flags&SESSION_FLAG_SPRINT?FE_TEXT_SPRINT:FE_TEXT_DRAG);
                    row->AddData(GetLocalizedString(mode),0);
                }
                char racers[8];
                FEngSNPrintf(racers,sizeof(racers),"%$d/%$d",session->iCount,session->iSize);
                row->AddData(racers,0);
                sessions.AddData(row);
                sessions.Enable(row);
            } else {
                for (int n=0;n<3;++n) row->AddData("",0);
                sessions.AddData(row);
                sessions.Disable(row);
            }
        }
        if (count) {
            ScrollerDatum* previous=old[0]?sessions.FindDatum(old):0;
            if (previous) sessions.SetSelectedDatum(previous);
            else sessions.SetSelectedDatum(0u);
            sessions.HighlightSelected();
        }
        if (searchDialog && count>0) { DialogInterface::DismissDialog(searchDialog);searchDialog=0; }
        DrawSessionsList();
    }
    void JoinSession(const char* password)
    {
        LobbyGameSessions& lobby=LobbyGameSessions::Instance();
        LobbyApiUserSetT* room=selected();
        if (!room) return;
        FEDatabase->GetOnlineSettings()->GameDetails=eJOINING;
        const ExtraSessionData* extra=lobby.GetExtraSessionDataByIdent(room->iIdent);
        if (!skipQualityCheck && extra && (extra->pingToHostInMsec==-2 || extra->pingToHostInMsec==-1 || extra->pingToHostInMsec>175))
        {
            waiting=true;
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                FE_ONLINE_CONFIRM_MATCH,FE_ONLINE_CANCEL_MATCH,FE_ONLINE_CANCEL_MATCH,first_dialog_button1,
                GetLocalizedString(extra->pingToHostInMsec>175?FE_TEXT_POOR_CONNECTION_WARNING:FE_TEXT_UNKNOWN_CONNECTION_QUALITY));
            return;
        }
        if ((room->uCustFlags&2) && !password)
        {
            cFEng::Get()->QueuePackagePush("UI_OLPassword.fng",0,0,false);
            waiting=true;
            return;
        }
        cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
        settings->Passworded=password!=0;
        settings->SetGamePassword(password?password:"");
        settings->SetGameVerifyPassword(password?password:"");
        if (lobby.JoinSession(room->strName,password,JoinSessionCB,this)<0) {
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
                text_hash_ok,FE_MSG_DISMISS_MATCH_ERROR,FE_MSG_DISMISS_MATCH_ERROR,GetLocalizedString(FE_TEXT_SESSION_ENDED));
            return;
        }
        settings->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
        if (dialog) DialogInterface::DismissDialog(dialog);
        dialog=DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,GetLocalizedString(FE_TEXT_JOINING_GAME),lobby.GetSessionDisplayName(room));
    }
    void Process()
    {
        cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
        if (dismissDialog) {
            dismissDialog=false;
            if (dialog) DialogInterface::DismissDialog(dialog);
            dialog=0;
        }
        if (delayed.pending)
        {
            delayed.pending=false;
            if (dialog) DialogInterface::DismissDialog(dialog);
            dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,delayed.label,delayed.accept,delayed.cancel,delayed.text);
        }
        if (switchToRoom) {
            switchToRoom=false;
            if (dialog) DialogInterface::DismissDialog(dialog);
            dialog=0;
            FEManager::Get()->AllowControllerError(true);
            cFEng::Get()->QueuePackageSwitch("OL_GameRoom.fng",0,
                FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0)),false);
            return;
        }
        if (TheOnlineManager.GetState()==OLS_DISCONNECTED) return;

        if (!searchComplete && settings->GetState()==cOnlineSettings::OLS_LOBBY_IDLE && FindSessions()<0) {
            searchComplete=true;
            dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
                text_hash_ok,FE_KEY_PAD_BACK,GetLocalizedString(FE_TEXT_FILTER_UNAVAILABLE));
        }

        static Timer lastUpdate=RealTimer;
        if (settings->GetState()>=cOnlineSettings::OLS_LOBBY_IDLE && dirty &&
            static_cast<long double>((RealTimer-lastUpdate).GetPackedTime())*0.00025f>0.75f) {
            dirty=false;
            lastUpdate=RealTimer;
            PopulateSessionsList();
        }
        static Timer lastStats=RealTimer;
        if (settings->GetState()>=cOnlineSettings::OLS_LOBBY_IDLE &&
            static_cast<long double>((RealTimer-lastStats).GetPackedTime())*0.00025f>5.0f) {
            LobbyApiServerStatT* stats=LobbyCore::Instance().GetServerStats();
            if (stats) {
                FEPrintf(GetPackageName(),FE_ONLINE_LOBBY_POPULATION,"%$d",stats->uUsersInLobby+stats->uUsersInGames);
                FEPrintf(GetPackageName(),FE_ONLINE_TOTAL_GAMES,"%$d",stats->uGamesInProgress+stats->uGamesCreated+stats->uGamesCompleted);
            }
            lastStats=RealTimer;
        }
        if (!received) return;
        received=false;
        dismissDialog=true;
        settings->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
        if (!joinCode) {
            settings->GameDetails=eJOINING;
            switchToRoom=true;
            return;
        }
        unsigned int error=FE_TEXT_UNAVAILABLE_SESSION_ALERT;
        unsigned int response=FE_ONLINE_JOIN_FAILED;
        switch(joinCode) {
        case NET_TAG_SESSION_GAME:error=FE_TEXT_MATCH_UNAVAILABLE;break;
        case NET_TAG_FULL:error=FE_TEXT_GAME_SESSION_FULL;break;
        case NET_TAG_PASSWORD:error=FE_TEXT_INCORRECT_PASSWORD;response=DIALOG_MESSAGE_NOTHING;break;
        case FE_MSG_MATCH_STARTED:error=FE_TEXT_GAME_ALREADY_STARTED;break;
        case FE_MSG_SELECTED_CAR_UNAVAILABLE:error=FE_TEXT_SELECTED_CAR_UNAVAILABLE;response=DIALOG_MESSAGE_NOTHING;break;
        default:response=FE_MSG_DISMISS_MATCH_ERROR;break;
        }
        delayed=Dialog(true,text_hash_ok,response,response,GetLocalizedString(error));
    }
public:
    explicit UIOLLobbyRoom(ScreenConstructorData* sd): MenuScreen(sd),
        sessions(GetPackageName(),"ARRAY_SCROLL_REGION","Scrollbar",true,false,false,true),
        options(GetPackageName(),"option_button","",false,false,false,true),
        focused(true),searchComplete(false),count(0),dialog(0),searchDialog(0),region(0),
        skipQualityCheck(!FEDatabase->GetOnlineSettings()->ShowBadConnectionWarning),wasQuickJoin(FEDatabase->GetOnlineSettings()->QuickJoinRace),
        dirty(false),switchToRoom(false),dismissDialog(false),
        bar(GetPackageName(),"scrollbar",true,false,false),
        waiting(false),joinCode(0),received(false),sortColumn(3),disconnectLimit(OLS_DISCONNECT_PERC_ANY)
    {
        for (int i=0;i<5;++i) ascending[i]=true;
        for (int i=0;i<12;++i) actions[i]=0;
        const char* pkg=GetPackageName();
        if (FEDatabase->IsLANMode())
            FEPrintf(pkg,FE_KEY_HEADER_TEXT,GetTranslatedString(static_cast<int>(FE_KEY_LAN_LOBBY)));
        disconnectLimit=FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc;
        struct LobbyUpdate { static void OnUpdate(LobbyGameSessionsN::SessionStatusCode status,const LobbyApiUserSetT* lobbyApiUserSetT,void* context){
            if (status==LobbyGameSessionsN::SESSION_LIST_CHANGED)
                static_cast<UIOLLobbyRoom*>(context)->dirty=true;
        } };
        LobbyGameSessions::Instance().SetSessionUpdateCB(LobbyUpdate::OnUpdate,this);
        sessions.SetMouseDownMsg(FE_KEY_BUTTON_PRESSED);
        sessions.SetClickToSelectMode(true);
        FEPrintf(pkg,FE_ONLINE_LOBBY_POPULATION,"0");
        FEPrintf(pkg,FE_ONLINE_TOTAL_GAMES,"0");
        FEDatabase->GetOnlineSettings()->QuickJoinRace=false;
        Setup();
        actions[0]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_1"));
        actions[1]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_2"));
        actions[2]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_3"));
        actions[3]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_4"));
        const unsigned int hashes[]={FE_ONLINE_LOBBY_HOST,FE_ONLINE_LOBBY_MODE,FE_ONLINE_LOBBY_TRACK,FE_ONLINE_LOBBY_PLAYERS,FE_GAME_ROOM_MATCH_PRIMARY,FE_GAME_ROOM_MATCH_SECONDARY};
        for (int i=0;i<4;++i) actions[i+4]=FEngFindObject(pkg,hashes[i]);
        actions[10]=FEngFindObject(pkg,hashes[4]);
        actions[11]=FEngFindObject(pkg,hashes[5]);
        region=FEngFindObject(pkg,FEHashUpper("ARRAY_SCROLL_REGION"));
        sessions.SetScrollRegionPC(region);
        FEngSetInvisible(pkg,FE_GAME_ROOM_MATCH_PRIMARY);
        FEngSetInvisible(pkg,FE_GAME_ROOM_MATCH_SECONDARY);
        FEngSetInvisible(pkg,FE_GAME_ROOM_MATCH_STATUS);
        FEngSetInvisible(pkg,FE_GAME_ROOM_MATCH_DETAILS);
        if (FEDatabase->IsLANMode()) FEngSetInvisible(pkg,FE_ONLINE_WIDE_AREA_COLUMN);
        PopulateSessionsList();
        LobbyGameSessions::Instance().SetSortField(LobbyGameSessionsN::SORT_PING,ascending[0]);
    }
    ~UIOLLobbyRoom()
    {
        LobbyGameSessions::Instance().SetSessionUpdateCB(0,0);
        LobbyCore::Instance().AbortCommand(FindSessionsCB,true);
        LobbyCore::Instance().AbortCommand(JoinSessionCB,true);
        if (dialog) DialogInterface::DismissDialog(dialog);
        if (searchDialog) DialogInterface::DismissDialog(searchDialog);
    }
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
    {
        const char* pkg=GetPackageName();
        cFEng* engine=cFEng::Get();
        switch(msg)
        {
        case FE_KEY_INPUT_NOTIFICATION:Process();break;
        case FE_ONLINE_JOIN_READY: case FE_ONLINE_JOIN_CONFIRMED:waiting=false;JoinSession(0);break;
        case FE_ONLINE_CONFIRM_MATCH:waiting=false;skipQualityCheck=true;JoinSession(0);break;
        case FE_KEY_CONFIRM_TEXT_ENTRY:waiting=false;JoinSession(FEngGetEditedString());bEnableEAMessenger=!FEDatabase->IsLANMode();break;
        case FE_ONLINE_CANCEL_MATCH:waiting=false;break;
        case FE_ONLINE_JOIN_FAILED:searchComplete=false;break;
        case FE_ONLINE_CANCEL_SEARCH:
            if (searchDialog) DialogInterface::DismissDialog(searchDialog);
            searchDialog=0;
            LobbyCore::Instance().AbortCommand(FindSessionsCB,true);
            searchComplete=true;
            if (FEDatabase->GetOnlineSettings()->GetState()==cOnlineSettings::OLS_LOBBY_REQUEST_PENDING)
                FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
            break;
        case FE_KEY_INIT_COMPLETE:PopulateSessionsList();break;
        case FE_MSG_PAD_ACCEPT:case FE_KEY_BUTTON_PRESSED:
            {
                LobbyScrollerDatum* row=static_cast<LobbyScrollerDatum*>(sessions.GetSelectedDatum());
                if (!row || row->ident<0) break;
                LobbyApiUserSetT* room=selected();
                if (!room) {
                    delayed.text=GetLocalizedString(FE_TEXT_UNAVAILABLE_SESSION_ALERT);
                    delayed.label=text_hash_ok;
                    delayed.accept=delayed.cancel=FE_MSG_DISMISS_MATCH_ERROR;
                    delayed.pending=true;
                    break;
                }
                cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
                settings->RankedGame=(room->uCustFlags&FE_ROOM_FLAG_RANKED)!=0;
                if (!settings->RankedGame) skipQualityCheck=!settings->ShowBadConnectionWarning;
                if (FEDatabase->IsLANMode() && !settings->RankedGame)
                    engine->QueueGameMessage(FE_ONLINE_JOIN_CONFIRMED,pkg,255);
                else {
                    const int confirmation=DialogInterface::ShowTwoButtons(pkg,"",dialog_alert,
                        text_hash_cancel,text_hash_ok,DIALOG_MESSAGE_NOTHING,FE_ONLINE_JOIN_CONFIRMED,0,first_dialog_button2,
                        GetLocalizedString(FE_TEXT_UNREAD_MESSAGES_WARNING));
                    if (settings->RankedGame) dialog=confirmation;
                }
            }
            break;
        case FE_KEY_PAD_UP:case FE_KEY_PAD_DOWN:
            if (focused) {
                if (msg==FE_KEY_PAD_UP) sessions.ScrollPrev();else sessions.ScrollNext();
                DrawSessionsList();
            }
            break;
        case FE_KEY_PAD_BACK:engine->QueuePackageSwitch("OL_MAIN.fng",0,0,false);break;
        case FE_LOGIN_PREVIOUS_SCREEN:ExitOnlineMode(pkg);break;
        case FE_KEY_UPDATE_MOUSE_SELECTION:
            if (!waiting) {
                ScrollerDatum* previousRow=sessions.GetSelectedDatum();
                sessions.UpdateMousePC();
                bar.UpdateMouse();
                if (previousRow!=sessions.GetSelectedDatum()) DisplaySessionDetails();
                if (FEngIsPrimaryPressedOverObjectPC(actions[0])) {
                    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
                    if (settings->GetState()==cOnlineSettings::OLS_LOBBY_IDLE) {
                        settings->GameDetails=eHOSTING;
                        FEDatabase->SetGameMode(eFE_GAME_MODE_MODE_SELECT);
                        engine->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
                    }
                } else if (FEngIsPrimaryPressedOverObjectPC(actions[1]))
                    engine->QueueGameMessage(FE_MSG_PAD_ACCEPT,pkg,255);
                else if (FEngIsPrimaryPressedOverObjectPC(actions[2])) RefreshSessions();
                else if (FEngIsPrimaryPressedOverObjectPC(actions[3]))
                    engine->QueuePackageSwitch("UI_OLFilters.fng",0,0,false);
                else if (FEngIsPrimaryPressedOverObjectPC(actions[10])) {
                    engine->QueueGameMessage(FE_KEY_PAD_UP,pkg,255);
                    FEngSetScript(pkg,FE_GAME_ROOM_MATCH_PRIMARY,FE_KEY_BLINK,true);
                    break;
                } else if (FEngIsPrimaryPressedOverObjectPC(actions[11])) {
                    engine->QueueGameMessage(FE_KEY_PAD_DOWN,pkg,255);
                    FEngSetScript(pkg,FE_GAME_ROOM_MATCH_SECONDARY,FE_KEY_BLINK,true);
                    break;
                }

                const unsigned int headers[]={FE_KEY_ONLINE_PLAYER_NAME,FE_ONLINE_PLAYER_HEADER2,FE_ONLINE_PLAYER_HEADER3,FE_ONLINE_PLAYER_HEADER4,FE_ONLINE_PLAYER_HEADER5};
                const unsigned int arrows[]={FE_ONLINE_PLAYER_ARROW1,FE_ONLINE_PLAYER_ARROW2,FE_ONLINE_PLAYER_ARROW3,FE_ONLINE_PLAYER_ARROW4,FE_ONLINE_PLAYER_ARROW5};
                const LobbyGameSessionsN::SortField fields[]={LobbyGameSessionsN::SORT_SESSION_NAME,
                    LobbyGameSessionsN::SORT_GAME_MODE,LobbyGameSessionsN::SORT_PLAYER_COUNT,
                    LobbyGameSessionsN::SORT_PING,LobbyGameSessionsN::SORT_COURSE_NAME};
                for (int i=0;i<5;++i) {
                    FEObject* header=FEngFindObject(pkg,headers[i]);
                    FEObject* arrow=FEngFindObject(pkg,arrows[i]);
                    if ((header && FEngIsPrimaryPressedOverObjectPC(header)) ||
                        (arrow && FEngIsPrimaryPressedOverObjectPC(arrow))) {
                        if (arrow) FEngSetScript(pkg,arrows[i],ascending[i]?FE_ONLINE_SORT_ASCENDING:FE_ONLINE_SORT_DESCENDING,true);
                        ascending[i]=!ascending[i];
                        LobbyGameSessions::Instance().SetSortField(fields[i],ascending[i]);
                        dirty=true;
                    }
                }
            }
            break;
        case FE_KEY_HANDLE_MOUSE_OBJECT:
            if (obj) {

                const unsigned int header[]={FE_ONLINE_SESSION_HEADER,FE_KEY_PLAYER_ICON,FE_TEXTURE_CONNECTION_ICON};
                const unsigned int first[]={FE_ONLINE_SESSION_ROW1,FE_ONLINE_SESSION_ROW2,FE_ONLINE_SESSION_ROW3,FE_ONLINE_SESSION_ROW4,
                    FE_ONLINE_SESSION_ROW5,FE_ONLINE_SESSION_ROW6,FE_ONLINE_SESSION_ROW7,FE_ONLINE_SESSION_ROW8,FE_ONLINE_SESSION_ROW9};
                for (int row=0;row<=9;++row) for (int col=0;col<3;++col) {
                    if (obj->NameHash!=(row?first[row-1]+col:header[col])) continue;
                    if (!row) engine->QueueGameMessage(FE_MSG_PAD_BUTTON5,pkg,255);
                    else if (sessions.GetSelectedSlotIndex()!=static_cast<unsigned int>(row)) {
                        ScrollerSlot* slot=sessions.GetSlot(row-1);
                        if (slot) {
                            sessions.SetSelected(slot);
                            sessions.HighlightSelected();
                            DrawSessionsList();
                        }
                    }
                    if (sortColumn!=col+1) {
                        sortColumn=col+1;
                        FEngSetScript(pkg,FE_ONLINE_SORT_COLUMN,FEngHashString("POS%d",sortColumn),true);
                    }
                }
            }
            break;
        case FE_MSG_PAD_LEFT:case FE_MSG_PAD_RIGHT:
            sortColumn+=msg==FE_MSG_PAD_LEFT?-1:1;
            if (sortColumn<1) sortColumn=1;
            if (sortColumn>3) sortColumn=3;
            FEngSetScript(pkg,FE_ONLINE_SORT_COLUMN,FEngHashString("POS%d",sortColumn),true);
            break;
        case FE_KEY_BUTTON_HIGHLIGHT:focused=obj && obj->NameHash==FE_KEY_OPTION_BUTTON;break;
        case FE_MSG_PAD_START:case FE_MSG_DISMISS_MATCH_ERROR:RefreshSessions();break;
        case FE_MSG_PAD_BUTTON4:
            FEDatabase->GetOnlineSettings()->ePrevPage=ePrevPage_LobbyRoom;
            engine->QueuePackageSwitch("UI_OLX_OptiMatch_Filters.fng",0,0,false);
            break;
        case FE_MSG_PAD_BUTTON5: {
            LobbyGameSessionsN::SortField field=sortColumn==1?LobbyGameSessionsN::SORT_SESSION_NAME:(sortColumn==2?LobbyGameSessionsN::SORT_PLAYER_COUNT:LobbyGameSessionsN::SORT_PING);
            LobbyGameSessions::Instance().SetSortField(field,ascending[0]);
            FEngSetScript(pkg,FE_KEY_COLUMN,FE_KEY_POS0+sortColumn,true);
            dirty=true;
            break;
        }
        }
    }
};
MenuScreen* CreateOnlineLobbyRoomScreen(ScreenConstructorData* data)
{

    return AllocateOnlineMenuScreen<UIOLLobbyRoom>(data);
}
