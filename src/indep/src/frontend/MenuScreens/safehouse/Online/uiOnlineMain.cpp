#pragma section(".data$Y30", read, write)
#pragma section(".data$Y31", read, write)
#pragma section(".data$Y32", read, write)
#line 1
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "uiOnlineMain.hpp"
#include "../../../FEManager.hpp"
#include "../../../../../../pc/src/NetworkLinkStatus.hpp"
int FEngMapJoyportToJoyParam(int);
extern bool pcSessionHurryStart,pcSessionHurryStop;

PlayerScrollerDatum::~PlayerScrollerDatum() {}

PlayerScrollerDatum* UIOLGameRoom::mSelectedPlayerDatum=0;
#include "../../../FEngFont.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
char* GetLocalizedString(unsigned int);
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
      mpChatBody(FEngResolvePackageString(packagename,0x4162454C)),
      mpFont(FindFont(mpChatBody->Handle))
{
    mWidth=static_cast<int>(mpChatBody->MaxWidth);
    mFlags=0;
    mScroll=2;
    mLines=0;
    mBuffer[0]=0;
    mpChatBody->Flags|=0x200u;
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
        // FST stores the rounded next accumulator, while FCOM uses the original
        // extended sum. Equal widths break; unordered comparisons continue.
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
    mpChatBody->Flags|=0x400002u;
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
        FEngApplyScript(mpArrow1,0x0280164Fu,true);
        ++mScroll;
        Display();
    }
}

void UIOLGameRoom::ChatBuffer::ScrollChatBodyDown()
{
    if (mScroll>2) {
        FEngApplyScript(mpArrow2,0x0280164Fu,true);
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

// The original dim parameter is erased/unused in the native common body.
// Native callers keep their modal predicate before entering this body.
__declspec(noinline) void UIOLGameRoom::Redraw()
{
    PlayerScrollerDatum* datum=static_cast<PlayerScrollerDatum*>(playerScroller.GetSelectedDatum());
    if (datum && !bStrCmp(datum->name,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))
        FEngSetLanguageHash(GetPackageName(),0x478F18D7u,0x36282214u);
    else FEngSetLanguageHash(GetPackageName(),0x478F18D7u,0x552094E0u);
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
        FEngApplyScript(FEngLookupObject(currentPackageName,FEngHashString("STATUS_%d",i+1)),0x0016A259u,true);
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
    FEngApplyScript(currentPackageName,FEngHashString("READY_INDICATOR_%d",slotNumber),0x0016A259u,true);
    currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("STATUS_%d",slotNumber),0x0016A259u,true);
    currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("HIGH_LIGHT_%d",slotNumber),0x7AB5521Au,true);
    currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FEngHashString("SCROLL_TEXT_%d",slotNumber),0x0016A259u,true);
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
    FEngApplyScript(GetPackageName(), 0xC52B0819u, 0x0016A259u, true);
    FEngApplyScript(GetPackageName(), 0x6E266928u, 0x0016A259u, true);
    FEngApplyScript(GetPackageName(), 0xABF6F060u, 0x0016A259u, true);
    FEngApplyScript(GetPackageName(), 0x6A0831F6u, 0x0016A259u, true);
    char sztemp[36];
    const char* currentPackageName;
    for (int i=0;i<static_cast<int>(cOnlineSettings::MaxOnlinePlayers);++i) {
        ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
        FEngSNPrintf(sztemp,36,"scroll_text_%d",i+1);
        currentPackageName=GetPackageName();
        FEString* str=FEngLookupString(currentPackageName,FEHashUpper(sztemp));
        slot->AddData(str);
        playerScroller.AddSlot(slot);
    }
    if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
        FEPrintf(GetPackageName(),0xDA0A16CCu,GetLocalizedString(0xFECE4E04u));
    else
        FEPrintf(GetPackageName(),0xDA0A16CCu,GetLocalizedString(0x459EA230u));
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
        static_cast<UIOLGameRoom*>(context)->SetDelayedDialog(0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,
            GetLocalizedString(0xD99CFE5Eu));
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

void UIOLGameRoom::GetUserOnlineRecordCB(LobbyApiMsgT* msg ,void* context)
{
    static_cast<UIOLGameRoom*>(context)->doUpdateSession=true;
}

void UIOLGameRoom::SubmitComplaintCB(LobbyApiMsgT* msg)
{
    doDismissDialog=true;
    if (msg->code) delayedDialogDetails.dialogText="Unable to submit complaint";
    else delayedDialogDetails.dialogText=GetLocalizedString(0xA19617BDu);
    delayedDialogDetails.dialogTitle=0x417B2601u;
    delayedDialogDetails.buttonPressedMessage=0xFFFFFFFFu;
    delayedDialogDetails.buttonCancelMessage=0xFFFFFFFFu;
    delayedDialogDetails.showDialog=true;
}

void UIOLGameRoom::CreateSessionCB(LobbyApiMsgT* msg,void* context)
{
    UIOLGameRoom* gameRoomUI=static_cast<UIOLGameRoom*>(context);
    gameRoomUI->doDismissDialog=true;
    if (msg->code==0x696E7670)
        gameRoomUI->SetDelayedDialog(0x417B2601u,0xD828E52Cu,0xD828E52Cu,GetLocalizedString(0xF2AAB6B5u));
    else if (msg->code)
        gameRoomUI->SetDelayedDialog(0x417B2601u,0x2C0E485Au,0x2C0E485Au,GetLocalizedString(0x3F920248u));
    else cFEng::Get()->SendGameNotification(0xECED0B24u,gameRoomUI->GetPackageName(),0xFFu);
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

void UIOLGameRoom::LeaveSessionCB(LobbyApiMsgT* msg,void* context)
{
    UIOLGameRoom* gameRoom=static_cast<UIOLGameRoom*>(context);
    if (!msg->code || msg->code==0x6E666E64 || msg->code==0x6A6F696E) {
        ConnectionCore::Instance().LeaveSession();
        if (gameRoom->exitToParentAfterLeavingSession==1)
            cFEng::Get()->SendGameNotification(0x9AC4D6D1u,gameRoom->GetPackageName(),0xFFu);
        else gameRoom->doSwitchToLobby=true;
    } else if (msg->code!=0x61737461 && msg->code!=0x6C6F636B) {
        gameRoom->SetDelayedDialog(0x417B2601u,0x2C0E485Au,0x2C0E485Au,GetLocalizedString(0xACC1F7DAu));
    }
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
    RichPresence::Instance()->SetSession("");
}

// Existing provisional identity; exact native byte91D261 is initially BSS0.
unsigned char uIOnlineByte;
bool DoesStringExist(unsigned int hash);
extern "C" {
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetNumber(const char*,int);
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
    case 1: hash=0x034FA2C1u; texhash=0xE9638D3Eu; break;
    case 0: hash=0xB94FD70Eu; texhash=0x2521E5EBu; break;
    case 2: hash=0x6F547E4Cu; texhash=0xAAAB31E9u; break;
    case 3: hash=0x4930F5FCu; texhash=0x3A015595u; break;
    default: hash=0x001B01CCu; texhash=0x3A015595u; break;
    }
    FEngSetTextureHash(pGameRoom->GetPackageName(),0xCEB82625u,texhash);
    FEngSetLanguageHash(pGameRoom->GetPackageName(),0x4B4E3888u,hash);
    hash=CalcLanguageHash("TRACKNAME_",parms);
    const char* currentPackageName;
    if (DoesStringExist(hash)) FEngSetLanguageHash(pGameRoom->GetPackageName(),0x4B4E3889u,hash);
    else {
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,0x4B4E3889u,parms->GetEventID());
    }
    unsigned char number=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(session->strParams,"M"),0));
    FEPrintf(pGameRoom->GetPackageName(),0x4B4E388Au,"%d",static_cast<int>(number));
    currentPackageName=pGameRoom->GetPackageName();
    if ((session->uCustFlags&0x200u))
        FEPrintf(currentPackageName,0x4B4E388Bu,GetLocalizedString(0x70E01038u));
    else
        FEPrintf(currentPackageName,0x4B4E388Bu,GetLocalizedString(0x417B25E4u));
    const char* distUnits;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        distUnits=GetLocalizedString(0x8569A26Au);
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,0x4B4E388Cu,"%$0.1f %s",
            static_cast<double>(parms->GetRaceLengthMeters()*0.001f),distUnits);
    } else {
        distUnits=GetLocalizedString(0x867DCFD9u);
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,0x4B4E388Cu,"%$0.1f %s",
            static_cast<double>(parms->GetRaceLengthMeters()*0.000621372776f),distUnits);
    }
    unsigned char laps=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(session->strParams,"L"),0));
    if (parms->GetRaceType()==1)
        FEPrintf(pGameRoom->GetPackageName(),0x4B4E388Du,"%d",static_cast<int>(laps));
    else {
        currentPackageName=pGameRoom->GetPackageName();
        FEPrintf(currentPackageName,0x4B4E388Du,GetLocalizedString(0x7F2F7AD6u));
    }
    currentPackageName=pGameRoom->GetPackageName();
    if ((session->uCustFlags&0x800u))
        FEPrintf(currentPackageName,0x4B4E388Eu,GetLocalizedString(0x417B2604u));
    else
        FEPrintf(currentPackageName,0x4B4E388Eu,GetLocalizedString(0x70DFE5C2u));
    currentPackageName=pGameRoom->GetPackageName();
    if (FEDatabase->GetOnlineSettings()->PerformanceMatching)
        FEPrintf(currentPackageName,0x4B4E388Fu,GetLocalizedString(0x417B2604u));
    else
        FEPrintf(currentPackageName,0x4B4E388Fu,GetLocalizedString(0x70DFE5C2u));
    currentPackageName=pGameRoom->GetPackageName();
    if ((session->uCustFlags&0x400u))
        FEPrintf(currentPackageName,0x4B4E3890u,GetLocalizedString(0x417B2604u));
    else
        FEPrintf(currentPackageName,0x4B4E3890u,GetLocalizedString(0x70DFE5C2u));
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

SDisqRatingHighlights* gGetDisqRatingHighlightsFor(int NumDisqs)
{
    SDisqRatingHighlights* pRet=0;
    for (int i=0;i<4 && !pRet;++i)
        if (NumDisqs<=gsDisqRatings[i].MaxDisqualifications) pRet=&gsDisqRatings[i];
    if (!pRet) pRet=gsDisqRatings+4;
    return pRet;
}

extern "C" int HLBListFlagTempBuddy(HLBApiRefT*,const char*,int);

void UIOLGameRoom::AddSessionPlayers()
{
    LobbyGameSessions& lgs=LobbyGameSessions::Instance();
    LobbyApiUserSetT* mySession=lgs.GetMySession();
    LobbyApiPlayT* myGame=LobbyGames::Instance().GetMyGame();
    ScrollerSlot* slot=playerScroller.GetSelectedSlot();
    for (int i=0;i<mySession->iCount;++i) {
        // Native retains this traversal even though its final pointer is unused.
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
                HLBListFlagTempBuddy(BuddyCore::instance()->getApiRef(),name,0x40);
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
        FEngApplyScript(currentPackageName,FEngHashString("SCROLL_TEXT_%d",i+1),0x001CA7C0u,true);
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

// Full PC InvitationList: the original third member isInRoom is written at
// +A4 in55CBF6 and +A4[0] in55CC14. PC capacity32, PS2 capacity4 differ.
struct InvitationList
{
    int numberOfInvitedPlayers;
    char* pInvitedPlayerNames[32];
    bool isXGameInvite[32];
    bool isInRoom[32];
};
static_assert(sizeof(InvitationList)==196,"Native32 pointers and two32-byte flag arrays");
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
        DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,0xA424C082u,name);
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

// Native initialized shared room countdown008F32BC, producer539EC3.
// Original identifier/definition owner remain provisional.
int onlineSessionCountdown=-1;

extern __declspec(allocate(".data$Y30")) const char* const g_GameRoomName="OL_GameRoom.fng"; // Native initialized pointer cell 0x8f32b0

extern __declspec(allocate(".data$Y31")) const char* const g_LOBBY_ROOM_SCREEN="OL_LobbyRoom.fng"; // Native initialized pointer cell 0x8f32b4


// Independent MMOnlineNews carrier53A280 reads the initialized pointer8F3220.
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
        FEngSetScript(GetPackageName(), FEngHashString("READY_INDICATOR_%d", i + 1), 0x0016A259u, true);
        FEngSetScript(GetPackageName(), FEngHashString("STATUS_%d", i + 1), 0x0016A259u, true);
        FEngSetScript(GetPackageName(), FEngHashString("HIGH_LIGHT_%d", i + 1), 0x7AB5521Au, true);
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

void ExitOnlineMode(const char*);
extern "C" int HLBListCancelGameInvite(HLBApiRefT*,void (*)(HLBApiRefT*,int,int,void*),void*);
extern "C" void LobbyChalDeclineChallenge(LobbyChalRefT*,int);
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
        else DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x2C0E485Au,GetLocalizedString(0xACC1F7DAu));
    } else {
        sessions.LeaveSession(0,0);
        if (settings->GetState()==cOnlineSettings::OLS_CONNECTED_TO_ISP) TheOnlineManager.Disconnect(true);
        ExitToOnlineMain();
    }
    RichPresence::Instance()->SetBuddyState(HLB_STAT_CHAT);
}

UIOLGameRoom::UIOLGameRoom(ScreenConstructorData* data)
    :MenuScreen(data),m_InfoBoxTimer(),playerScroller(GetPackageName(),"scroll_area","scrollbar",true,true,false,true),
      mChat(GetPackageName()),startButtonEnabled(false),the_type_area(0),msgHandle(0),unclassifiedRoomState(0),
      m_rideInfo(0),m_carHandle(0),m_carRecord(0),m_viewingModalDisplay(false),m_setDimState(false),
      m_startGameTimer(),m_bTestStartGameTimeOut(false),m_sendPrivateMsg(false),m_startReadySlot(0),
      m_isPrivateRoom(false),m_numPlayers(0),m_bWaitingToViewCar(false),m_slotIndex(0),m_bShowingHostModal(false),
      m_bShowingClientModal(false),m_bSetSelectionToUser(false),m_bLocallyReady(true),m_bReadyButtonPressed(false),
      doUpdateSession(false),doDismissDialog(false),doSwitchToLobby(false),m_bChangingSettings(false),
      unclassifiedRoomFlagFirst(0),unclassifiedRoomFlagSecond(0),exitToParentAfterLeavingSession(0),
      unclassifiedRoomFlagLast(0),delayedDialogDetails()
{
    const char* pkg=GetPackageName();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    if (TheOnlineManager.GetState()!=OLS_LOBBY_IN_LOBBY)
    {
        if (LobbyCore::Instance().IsSuspended()) LobbyCore::Instance().Resume(true);
        TheOnlineManager.StartLobby();
    }
    struct ConnectionUpdate { static void OnUpdate(ConnApiRefT*,ConnApiCbInfoT* event,void* context) {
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
    the_type_area=FEngFindObject(pkg,0x4162454Cu);
    Setup();
    for (int i=1;i<=4;++i) FEngSetScript(pkg,FEngHashString("STATUS_%d",i),0x0016A259u,true);
    InitializePlayerList();
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    struct SessionUpdate { static void OnUpdate(LobbyGameSessionsN::SessionStatusCode code,const LobbyApiUserSetT*,void* context){
        UIOLGameRoom* screen=static_cast<UIOLGameRoom*>(context);
        switch (code) {
        case LobbyGameSessionsN::SESSION_DELETED:
            DialogInterface::ShowOneButton(screen->GetPackageName(),"",dialog_alert,0x417B2601u,0xD828E52Cu,0xD828E52Cu,GetLocalizedString(0x4B5C9721u));
            RichPresence::Instance()->SetSession("");
            break;
        case LobbyGameSessionsN::SESSION_CHANGED: screen->doUpdateSession=true;break;
        case LobbyGameSessionsN::SESSION_KICKED:
            ConnectionCore::Instance().LeaveSession();
            DialogInterface::ShowOneButton(screen->GetPackageName(),"",dialog_alert,0x417B2601u,0xD828E52Cu,0xD828E52Cu,GetLocalizedString(0x7D162708u));
            DialogInterface::SetDismissedByAnotherDialogMsg(0xD828E52Cu);
            break;
        case LobbyGameSessionsN::GAME_STARTED:
            if (LobbyApiPlayT* game=LobbyGames::Instance().GetMyGame()) {
                char personas[4][16]={};
                for (int i=0;i<game->iCount && i<4;++i) bStrCpy(personas[i],game->aOpponents[i].strPers);
                TheOnlineManager.SetPlayerIDs(personas);
                TheOnlineManager.SetGameSeed(game->uSeed);
                if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
                    LobbyGameSessions::Instance().UpdateSessionOption(true);
                cFEng::Get()->QueueGameMessage(0x37C873AFu,screen->GetPackageName(),255);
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
                msgHandle=DialogInterface::ShowMessage(pkg,"",dialog_alert,GetLocalizedString(0xCC6C959Fu));
            } else DialogInterface::ShowOneButton(pkg,"",dialog_alert,0x417B2601u,0xD828E52Cu,0xD828E52Cu,GetLocalizedString(0xAB13CAE4u));
        }
        else { sessions.CreateGameInSession();sessions.SettingsHaveChanged(); }
    }
    else {
        FEngSetInvisible(pkg,0x69593A1Du);
        FEngSetInvisible(pkg,0x9347E41Cu);
    }
    DisplayGameDetails(this);
    LobbyChat::Instance().SetChatCallback(&mChat,ReceiveChatCB);
    FEPrintf(pkg,0x4162454C,"");
    Redraw();
    LobbyChat& chat=LobbyChat::Instance();
    while (chat.GetNumReceivedInvites()) {
        Invite* invite=chat.GetReceivedInvite(0u);
        if (!invite || chat.RespondToInvite(invite->player,invite->gameIdent,LobbyChatN::RESPONSE_DECLINE)<0) break;
    }
    UpdateStatusIcons(1,false);
    playerScroller.SetMouseDownMsg(0x0C407210u);
    playerScroller.SetClickToSelectMode(true);
    if (LobbyApiUserSetT* session=sessions.GetMySession())
    {
        FilterGameSessionParamsT filter(1,session->strName);
        struct SessionSearch { static void OnUpdate(LobbyApiMsgT*,void* context) {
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
        FEngBeginTextInput(0x4162454Cu,0,"","",115);
        bEnableEAMessenger=false;
    } else if (LobbyGames::Instance().GetMyGame()) {
        LobbyGameSessions::Instance().StartSessionChanges();
        FEngBeginTextInput(0x4162454Cu,0,"",GetLocalizedString(0x53F9FD5Cu),115);
    }
}

// PC 005392B0 and 00539380 use the active package for the connection spinner.
void UIOLGameRoom::SetRoomConnecting(int row, bool connecting)
{
    if (row==1) return;
    const unsigned int spinner=0xFD943F3Du+row;
    const unsigned int phase=connecting?0x001CA7C0u:0x0016A259u;
    FEObject* icon=FEngResolvePackageObject(GetPackageName(),spinner);
    if (!FEngIsScriptRunning(icon,phase))
        FEngApplyScript(GetPackageName(),spinner,phase,true);
}

void UIOLGameRoom::SetRoomPing(int row, int strength, bool pending)
{
    const char* pkg=GetPackageName();
    const unsigned int signal=pending?0x5E40072Fu:(strength==3?0xE8EE5B38u:(strength==2?0x76D72A2Du:0x2D02FCD6u));
    for (int level=1;level<=3;++level) {
        char name[32]={0};
        FEngSNPrintf(name,sizeof(name),"Ping_Circle_%d_%d",row,level);
        const unsigned int circle=FEHashUpper(name);
        const unsigned int script=level<=strength?signal:0x0000CCFAu;
        if (!FEngIsScriptRunning(pkg,circle,script)) FEngSetScript(pkg,circle,script,true);
    }
    const unsigned int indicator=0x61726C4Fu+row;
    const unsigned int phase=pending?0x001CA7C0u:0x0016A259u;
    if (!FEngIsScriptRunning(pkg,indicator,phase)) FEngSetScript(pkg,indicator,phase,true);
}

// PC 0054AD70, called after UpdateCarName at 0055E066.
// Publish local latency before looking up the current session and its members.
void UIOLGameRoom::UpdateRoomConnections()
{
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    ConnectionCore& connection=ConnectionCore::Instance();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    int latency=-1;
    if (settings->GameDetails==eHOSTING) latency=0;
    else if (connection.GetNumPlayers() && connection.GetPlayer(0)) {
        // Each GetPlayer reads the current client list under networkMutex.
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

    // PC 00539920. Empty seats, unconnected peers and ready racers use distinct scripts.
    m_bChangingSettings=false;
    for (unsigned int i=0;i<playerScroller.GetNumSlots();++i) {
        ScrollerSlot* slot=playerScroller.GetSlot(i);
        PlayerScrollerDatum* datum=slot?static_cast<PlayerScrollerDatum*>(playerScroller.FindDatumInSlot(slot)):0;
        unsigned int script=0x00163C76u;
        if (datum && datum->IsEnabled()) {
            if (datum->makingChanges || (i && sessions.GetMemberConnectionStatusLocked(i)!=3)) {
                script=0xF4E45F25u;
                m_bChangingSettings=true;
            } else {
                LobbyApiUserSetMemberT* member=sessions.GetMemberByIndex(i);
                script=(!game && member && member->iGame>0)?0xF4E45F25u:0x039DA474u;
            }
        }
        FEngSetScript(pkg,FEngHashString("READY %d",i+1),script,true);
    }
    FEngSetScript(pkg,0x6A0831F6u,m_bChangingSettings?0x001CA7C0u:0x0016A259u,true);
    if ((m_InfoBoxTimer-RealTimer).GetPackedTime()<=0) {
        FEngSetScript(pkg,0x07792134u,0x0016A259u,true);
        unsigned int label=0;
        if (session && !game && !unclassifiedRoomFlagFirst) label=0x1A9AFBFEu;
        else if (session && settings->MinOnlinePlayers>session->iCount) label=0x8C68DFB4u;
        else if (session && connection.GetNumConnectedPlayers()+1!=session->iCount) label=0x5FD01268u;
        else if (onlineSessionCountdown>=0 && onlineSessionCountdown<=5) label=0x06F816E4u;
        else if (pcSessionHurryStop) { label=0x148F8752u; pcSessionHurryStop=false; }
        else if (pcSessionHurryStart) {
            label=0x3CD25D49u;
            pcSessionHurryStart=false;
            m_InfoBoxTimer.SetTime(RealTimer.GetSeconds()+3.0f);
        }
        if (label) {
            FEngSetScript(pkg,0x07792134u,0x001CA7C0u,true);
            FEngSetLanguageHash(pkg,0x2D6970C7u,label);
        }
    }

    // PC 00539E90. Both peers display the timer, only the host requests the start.
    if (!session || unclassifiedRoomFlagFirst) return;
    onlineSessionCountdown=static_cast<int>(sessions.GetSecsBeforeHostCanStart());
    if (onlineSessionCountdown>0) {
        if (!FEngIsScriptRunning(pkg,0xC52B0819u,0x001CA7C0u)) {
            FEngSetScript(pkg,0xC52B0819u,0x001CA7C0u,true);
            FEngSetScript(pkg,0x6E266928u,0x001CA7C0u,true);
            FEngSetLanguageHash(pkg,0x6E266928u,0x250D0152u);
        }
        const unsigned int phase=onlineSessionCountdown>10?0x001CA7C0u:
            (onlineSessionCountdown>5?0x02C856EDu:0x7F4038D4u);
        if (!FEngIsScriptRunning(pkg,0xABF6F060u,phase)) FEngSetScript(pkg,0xABF6F060u,phase,true);
        FEPrintf(pkg,static_cast<int>(0xABF6F060u),"%d",onlineSessionCountdown);
    } else if (!onlineSessionCountdown) {
        FEPrintf(pkg,static_cast<int>(0xABF6F060u),"0");
        unclassifiedRoomFlagFirst=1;
    } else if (!FEngIsScriptRunning(pkg,0xABF6F060u,0x0016A259u)) {
        FEngSetScript(pkg,0xABF6F060u,0x0016A259u,true);
        FEngSetScript(pkg,0xC52B0819u,0x0016A259u,true);
        FEngSetScript(pkg,0x6E266928u,0x0016A259u,true);
    }
    if (!onlineSessionCountdown && settings->GameDetails==eHOSTING && game) {
        LobbyGames& games=LobbyGames::Instance();
        if (games.GetMyGame()->iCount<2)
        {
            DialogInterface::ShowOneButton(pkg,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,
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
            DialogInterface::ShowMessage(pkg,"",dialog_alert,0x9C6E60A4u);
            m_startGameTimer.SetTime(RealTimer.GetSeconds()+65.0f);
            m_bTestStartGameTimeOut=true;
        }
        else
        {
            if (!result) games.UnlockGame(0,0);
            DialogInterface::ShowOneButton(pkg,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,
                GetLocalizedString(result?0xD99CFE5Eu:0xD616E55Au));
        }
    }
    cFEng::Get()->QueueGameMessage(0x971391A2u,0,0);
    FEObject* timer=FEngFindObject(pkg,0xABF6F060u);
    if (timer) timer->Flags|=0x20u;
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
    case 0x0F918BAAu:
        DialogInterface::ShowTwoButtons(pkg,"",dialog_alert,0x6A87DDEDu,0x1A294DADu,
            0xD05FC3A3u,0x1FAB5998u,0x1FAB5998u,first_dialog_button2,0xD152ED92u);
        break;
    case 0xD05FC3A3u:
        if (mSelectedPlayerDatum) {
            LobbyUsers::Instance().SubmitFeedback(mSelectedPlayerDatum->name,mChat.GetChatBuffer(),
                LobbyCmd_callback<&UIOLGameRoom::SubmitComplaintCB>::call,this);
            msgHandle=DialogInterface::ShowMessage(pkg,"animating",dialog_none,0xFF12B5C5u);
        }
        break;
    case 0x271F5BC6u: {
        FEPackage* current=engine->FindPackageWithControl();
        if (current && bStrCmp(current->GetName(),pkg)) engine->QueueChildPackagePops(pkg);
        doSwitchToLobby=true;
        break;
    }
    case 0x37C873AFu:
        FEManager::Get()->SuppressControllerError(true);
        engine->PopErrorPackage();
        LobbyCore::Instance().Suspend();
        TheOnlineManager.StartOnlineRace();
        if (FEDatabase->GetOnlineSettings()->GameDetails!=eHOSTING) {
            if (msgHandle) DialogInterface::DismissDialog(msgHandle);
            msgHandle=0;
            DialogInterface::ShowMessage(pkg,"",dialog_alert,0x9C6E60A4u);
            RichPresence::Instance()->SetBuddyState(HLB_STAT_PASSIVE);
            m_startGameTimer.SetTime(RealTimer.GetSeconds()+70.0f);
            m_bTestStartGameTimeOut=true;
        }
        break;
    case 0x7EABCA56u: {
        if (!obj) break;
        const int row=static_cast<int>(obj->NameHash-0xD9DF8590u);
        if (row<0 || row>=4) break;
        const int current=static_cast<int>(playerScroller.GetSelectedNodeIndex())-1;
        if (row==current) engine->SendGameNotification(0x406415E3u,pkg,255);
        else if (row>current) {
            for (int i=current;i<row;++i) ScrollPlayerList(1);
        } else {
            for (int i=current;i>row;--i) ScrollPlayerList(-1);
        }
        break;
    }
    case 0x72619778u:
    case 0x911C0A4Bu:
        ScrollPlayerList(message==0x72619778u?-1:1);
        m_slotIndex=playerScroller.GetSelectedNodeIndex();
        break;
    default: return false;
    }
    return true;
}

void UIOLGameRoom::NotificationMessage(unsigned int message,FEObject* obj,unsigned int,unsigned int)
{
    if (HandleSessionMessage(message,obj)) return;
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    cFEng* engine=cFEng::Get();
    const char* pkg=GetPackageName();
    PlayerScrollerDatum* selected=static_cast<PlayerScrollerDatum*>(playerScroller.GetSelectedDatum());

    switch (message)
    {
    case 0xD828E52Cu:
        if (HLBApiRefT* api=BuddyCore::instance()->getApiRef()) HLBListCancelGameInvite(api,0,0);
        if (LobbyChalRefT* challenge=BuddyCore::instance()->GetLobbyChallengeApiRef()) LobbyChalDeclineChallenge(challenge,1);
        unclassifiedRoomFlagSecond=1;
        LeaveSession();
        break;
    case 0x2C03FBA3u: ExitToOnlineMain();break;
    case 0x2C0E485Au: ExitOnlineMode(pkg);break;
    case 0x35F8620Bu:
        if (sessions.GetMySession()) DisplayGameDetails(this);
        UpdateEAMIcons();break;
    case 0x9AC4D6D1u:
        DialogInterface::ShowOneButton(pkg,"",dialog_alert,0x417B2601u,0x271F5BC6u,GetLocalizedString(0xD6C9AAABu));break;
    case 0x1CAD26E2u:case 0x99C73215u:case 0x8D770E25u:case 0x53409360u:case 0x5D1A570Fu:
        m_viewingModalDisplay=false;bEnableEAMessenger=true;break;
    case 0xC98356BAu:
        if (m_setDimState) { playerScroller.UnHighlightSelected();m_setDimState=false; }
        if (NetworkCore::Instance().GetConnectionStatusPC()) break;
        MaybeCreateGameInSession();
        MaybeDismissDialog();
        MaybeShowDelayedDialog();
        MaybeSwitchToLobby();
        MaybeUpdateSession();
        UpdateCountdown();
        if (!LobbyGames::Instance().GetMyGame()) {
            FEngSetInvisible(pkg,0xB8A7C6CEu);
            FEngSetInvisible(pkg,0x1AC94CA9u);
            FEngSetInvisible(pkg,0x6208C3F7u);
        } else {
            FEngSetVisible(pkg,0xB8A7C6CEu);
            FEngSetVisible(pkg,0x1AC94CA9u);
            FEngSetVisible(pkg,0x6208C3F7u);
        }
        LobbyUsers::Instance().UpdateCarName();
        if (TheOnlineManager.GetState()!=OLS_DISCONNECTED) UpdateRoomConnections();
        if (TheOnlineManager.GetState()!=OLS_DISCONNECTED && m_bTestStartGameTimeOut &&
            RealTimer.GetSeconds()>m_startGameTimer.GetSeconds()) {
            m_bTestStartGameTimeOut=false;
            if (msgHandle) { DialogInterface::DismissDialog(msgHandle);msgHandle=0; }
            DialogInterface::ShowOneButton(pkg,"",dialog_alert,0x417B2601u,0x2C03FBA3u,0x2C03FBA3u,
                GetLocalizedString(TheOnlineManager.IsServer()?0x9B90975Bu:0xB62E143Cu));
            TheOnlineManager.Disconnect(true);
            BuddyCore::instance()->resume();
        }
        break;
    case 0x406415E3u: case 0x0C407210u:
        if (selected && selected->name[0]) {
            if (!bStrCmp(selected->name,settings->GetLobbyPersona())) {
        m_viewingModalDisplay=true;
        engine->QueuePackagePush("OL_GameRoom_Car_Select.fng",0,0,false);
        FEngSetScript(pkg,0xFC8C5406u,0x0016A259u,true);
        FEngSetScript(pkg,0xCD3F1D2Fu,0x0016A259u,true);
        FEngSetScript(pkg,0x5D974277u,0x0016A259u,true);
        }
            else {
                mSelectedPlayerDatum=selected;
                m_viewingModalDisplay=true;
                unclassifiedRoomFlagLast=1;
                struct UserRecord { static void OnUpdate(LobbyApiMsgT* msg,void* context){
                    UIOLGameRoom* room=static_cast<UIOLGameRoom*>(context);
                    room->unclassifiedRoomFlagLast=0;
                    if (!msg->code) cFEng::Get()->QueuePackagePush("OL_GameRoom_Player_Details.fng",0,0,false);
                    else room->m_viewingModalDisplay=false;
                } };
                LobbyUsers::Instance().GetUserOnlineRecord(selected->name,UserRecord::OnUpdate,this);
            }
        }
        break;
    case 0x911AB364u:
        if (settings->GameDetails==eHOSTING) {
            m_viewingModalDisplay=true;
            DialogInterface::ShowTwoButtons(pkg,"",dialog_alert,0x417B2601u,0x1A294DADu,0xD828E52Cu,0x8D770E25u,0x8D770E25u,
                first_dialog_button2,GetLocalizedString(0xFE84C4D1u));
        } else LeaveSession();
        break;
    case 0x5073EF13u:mChat.ScrollChatBodyUp();break;
    case 0xD9FEEC59u:mChat.ScrollChatBodyDown();break;
    case 0x9803F6E2u:
        playerScroller.UpdateMousePC();
        if (selected!=playerScroller.GetSelectedDatum()) ScrollPlayerList(0);
        mChat.mScrollBar.UpdateMouse();
        if (FEngIsPrimaryPressedOverObjectPC(the_type_area)) {
            if (!GameRoomKeyboardReady()) break;
            bEnableEAMessenger=false;
            FEngBeginTextInput(0x4162454Cu,0,"","",115);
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
    case 0xC519BFC3u:
        if (settings->GameDetails==eHOSTING) { {
        m_viewingModalDisplay=true;
        engine->QueuePackagePush("OL_GameRoom_Edit_Race.fng",0,0,false);
        FEngSetScript(pkg,0xFC8C5406u,0x0016A259u,true);
        FEngSetScript(pkg,0xCD3F1D2Fu,0x0016A259u,true);
        FEngSetScript(pkg,0x5D974277u,0x0016A259u,true);
        }m_bShowingHostModal=true; }
        break;
    case 0xC519BFC0u:
        if (bEnableEAMessenger) m_setDimState=m_viewingModalDisplay=true;
        break;
    case 0xC3DAD747u:BeginChat(true);break;
    case 0xC519BFC4u:BeginChat(false);break;
    case 0xCAC72E3Du:m_viewingModalDisplay=false;DisplayGameDetails(this);break;
    case 0xDA5B8712u:
    case 0xC9D30688u:
        sessions.FinishSessionChanges();
        bEnableEAMessenger=!FEDatabase->IsLANMode();
        m_viewingModalDisplay=false;
        m_bShowingClientModal=m_bShowingHostModal=false;
        if (message==0xDA5B8712u) {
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
    case 0xECED0B24u:DisplayGameDetails(this);break;
    case 0xFA94652Cu:SendChallengeInvite(0);break;
    case 0xFDAC2D2Bu:
        playerScroller.UnHighlightSelected();
        engine->QueuePackagePush("UI_OLViewTrack.fng",0,0,false);break;
    case 0xD9656BECu:
        FEngSetScript(pkg,0xFC8C5406u,0x001CA7C0u,true);
        FEngSetScript(pkg,0xCD3F1D2Fu,0x001CA7C0u,true);
        ScrollPlayerList(0);
        break;
    }
}

MenuScreen* CreateOnlineGameRoomScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(UIOLGameRoom)==0x11c0,"sizeof(UIOLGameRoom)==0x11c0");
    return AllocateOnlineMenuScreen<UIOLGameRoom>(data);
}

UIOLGameRoom::ChatBuffer::~ChatBuffer() {}

char* GetTranslatedString(int);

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
        Dialog(bool p,unsigned int l,unsigned int a,unsigned int c,const char* t)
            : pending(p),label(l),accept(a),cancel(c),text(t) {}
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
            const char* text=GetLocalizedString(0xEF94AFFDu);
            screen->delayed.label=0x417B2601u;
            screen->delayed.accept=0xFFFFFFFFu;
            screen->delayed.cancel=0xFFFFFFFFu;
            screen->delayed.text=text;
            screen->delayed.pending=true;
        }
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
    }
    // PC 00536310, 00537500
    int FindSessions()
    {
        if (FEDatabase->GetOnlineSettings()->GetState()==cOnlineSettings::OLS_LOBBY_IDLE) {
            if (FEDatabase->IsLANMode()) FEDatabase->GetOnlineSettings()->RankedGame=false;
            CarViewer::GetRideInfo(eCARVIEWER_PLAYER1_CAR);
            if (LobbyGameSessions::Instance().FindSessions(OnlineSessionFilter,FindSessionsCB,this)>=0) {
                FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
                searchDialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
                    0x1A294DADu,0x00CA4CE1u,GetLocalizedString(0x65FDA335u));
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
            0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,GetLocalizedString(0x8173FC6Bu));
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
            slot->AddData(FEngFindString(pkg,0x116D2D5Cu));
            FEngSNPrintf(name,sizeof(name),"scroll_racers_%d",i);
            slot->AddData(FEngFindString(pkg,FEHashUpper(name)));
            FEngSNPrintf(name,sizeof(name),"High_Light_%d",i);
            slot->SetBacking(FEngFindObject(pkg,FEHashUpper(name)));
            sessions.AddSlot(slot);
        }
        ScrollerSlot* option=::new(__FILE__,__LINE__) ScrollerSlot;
        option->AddData(FEngFindString(pkg,0x980822B3u));
        options.AddSlot(option);
        const unsigned int labels[]={0x063D57A0u,0x7AD18F04u,0x39751BDFu,0x813251F6u};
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
    // PC 00535DD0. The slot text is a display name. Look up the complete
    // session name stored on its row before reading the event parameters.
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

        // Hide FNG sample values when the selection has no matching event.
        const bool visible=race!=0;
        FEngSetVisibility(FEngResolvePackageObject(pkg,0xCEB82625u),visible);
        FEngSetVisibility(FEngResolvePackageObject(pkg,0x116D2D5Cu),visible);
        for (unsigned int field=0x4B4E3888u;field<=0x4B4E388Eu;++field)
            FEngSetVisibility(FEngResolvePackageObject(pkg,field),visible);
        if (!race) return;

        unsigned int label,texture;
        const int type=static_cast<int>(race->GetRaceType());
        switch (type) {
        case 0: label=0xB94FD70Eu;texture=0x2521E5EBu;break;
        case 1: label=0x034FA2C1u;texture=0xE9638D3Eu;break;
        case 2: label=0x6F547E4Cu;texture=0xAAAB31E9u;break;
        case 3: label=0x4930F5FCu;texture=0x3A015595u;break;
        default:label=0x001B01CCu;texture=0x3A015595u;break;
        }
        FEngSetTextureHash(pkg,0xCEB82625u,texture);
        FEngSetLanguageHash(pkg,0x116D2D5Cu,label);
        const unsigned int track=CalcLanguageHash("TRACKNAME_",race);
        if (DoesStringExist(track)) FEngSetLanguageHash(pkg,0x4B4E3888u,track);
        else FEPrintf(pkg,0x4B4E3888u,"%s",race->GetEventID());
        const bool metric=FEDatabase->GetGameplaySettings()->SpeedoUnits==1;
        const char* units=GetLocalizedString(metric?0x8569A26Au:0x867DCFD9u);
        const float scale=metric?0.001f:0.000621372776f;
        const double distance=static_cast<double>(race->GetRaceLengthMeters())*scale;
        FEPrintf(pkg,0x4B4E3889u,"%$0.1f %s",distance,units);
        if (type==1) FEPrintf(pkg,0x4B4E388Au,"%d",static_cast<int>(laps));
        else FEPrintf(pkg,0x4B4E388Au,"%s",GetLocalizedString(0x7F2F7AD6u));
        const unsigned int flags=session->uCustFlags;
        FEPrintf(pkg,0x4B4E388Bu,"%s",GetLocalizedString(flags&0x800u?0x417B2604u:0x70DFE5C2u));
        FEPrintf(pkg,0x4B4E388Cu,"%s",GetLocalizedString(flags&0x200u?0x70E01038u:0x417B25E4u));
        FEPrintf(pkg,0x4B4E388Du,"%s",GetLocalizedString(flags&0x2000u?0x417B2604u:0x70DFE5C2u));
        FEPrintf(pkg,0x4B4E388Eu,"%s",GetLocalizedString(flags&0x400u?0x417B2604u:0x70DFE5C2u));
    }
    void DrawSessionsList()
    {
        // PC 0054AB00. Missing data and an outstanding ping have different scripts.
        const char* pkg=GetPackageName();
        LobbyScrollerDatum* datum=static_cast<LobbyScrollerDatum*>(sessions.GetTopDatum());
        for (int row=1;row<=9;++row)
        {
            ExtraSessionData* extra=datum?LobbyGameSessions::Instance().GetExtraSessionDataByIdent(datum->ident):0;
            const int ping=extra?extra->pingToHostInMsec:-1;
            const bool pending=extra && ping<0;
            const int strength=!extra?0:(ping<=75?3:(ping<=175?2:1));
            const unsigned int signal=pending?0x5E40072Fu:(strength==3?0xE8EE5B38u:(strength==2?0x76D72A2Du:0x2D02FCD6u));
            for (int level=1;level<=3;++level)
            {
                char name[32]={0};
                FEngSNPrintf(name,sizeof(name),"Ping_Circle_%d_%d",row,level);
                const unsigned int circle=FEHashUpper(name);
                const unsigned int script=level<=strength?signal:0x0000CCFAu;
                if (!FEngIsScriptRunning(pkg,circle,script))
                    FEngSetScript(pkg,circle,script,true);
            }
            // PC 008F328C..008F32AC, consecutive indicators for rows 1..9.
            const unsigned int indicator=0x61726C4Fu+row;
            const unsigned int status=pending?0x001CA7C0u:0x0016A259u;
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
        static_assert(sizeof(LobbyScrollerDatum)==0x40,"PC session list row");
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
                if (flags&0xE0000000u) {
                    const unsigned int mode=flags&0x80000000u?0x034FA2C1u:(flags&0x40000000u?0xB94FD70Eu:0x6F547E4Cu);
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
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,0x70E01038u,0x417B25E4u,
                0xBD6234AFu,0xF7F19667u,0xF7F19667u,first_dialog_button1,
                GetLocalizedString(extra->pingToHostInMsec>175?0xA492AE15u:0x243F8E1Eu));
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
                0x417B2601u,0x0B1FB0B6u,0x0B1FB0B6u,GetLocalizedString(0xE3A9AB2Au));
            return;
        }
        settings->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
        if (dialog) DialogInterface::DismissDialog(dialog);
        dialog=DialogInterface::ShowMessage(GetPackageName(),"",dialog_alert,GetLocalizedString(0xD48FBA40u),lobby.GetSessionDisplayName(room));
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
        // PC 005373E0. The flag stays clear until completion or cancellation.
        if (!searchComplete && settings->GetState()==cOnlineSettings::OLS_LOBBY_IDLE && FindSessions()<0) {
            searchComplete=true;
            dialog=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,
                0x417B2601u,0x911AB364u,GetLocalizedString(0x8173FC6Bu));
        }
        // PC 00554D70 and 00537440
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
                FEPrintf(GetPackageName(),0x04059A9C,"%$d",stats->uUsersInLobby+stats->uUsersInGames);
                FEPrintf(GetPackageName(),0x154D771C,"%$d",stats->uGamesInProgress+stats->uGamesCreated+stats->uGamesCompleted);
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
        unsigned int error=0x4B5C9721u;
        unsigned int response=0x023F1BFAu;
        switch(joinCode) {
        case 0x7567616D:error=0x331F4F58u;break;
        case 0x66756C6C:error=0xD155595Au;break;
        case 0x70617373:error=0xB5EAA702u;response=0xFFFFFFFFu;break;
        case 0x61737461:error=0x1C098DDFu;break;
        case 0x696E7670:error=0x4AD41E75u;response=0xFFFFFFFFu;break;
        default:response=0x0B1FB0B6u;break;
        }
        delayed=Dialog(true,0x417B2601u,response,response,GetLocalizedString(error));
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
            FEPrintf(pkg,0x42ADB44Cu,GetTranslatedString(static_cast<int>(0xE50258B1u)));
        disconnectLimit=FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc;
        struct LobbyUpdate { static void OnUpdate(LobbyGameSessionsN::SessionStatusCode status,const LobbyApiUserSetT*,void* context){
            if (status==LobbyGameSessionsN::SESSION_LIST_CHANGED)
                static_cast<UIOLLobbyRoom*>(context)->dirty=true;
        } };
        LobbyGameSessions::Instance().SetSessionUpdateCB(LobbyUpdate::OnUpdate,this);
        sessions.SetMouseDownMsg(0x0C407210u);
        sessions.SetClickToSelectMode(true);
        FEPrintf(pkg,0x04059A9C,"0");
        FEPrintf(pkg,0x154D771C,"0");
        FEDatabase->GetOnlineSettings()->QuickJoinRace=false;
        Setup();
        actions[0]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_1"));
        actions[1]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_2"));
        actions[2]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_3"));
        actions[3]=FEngFindObject(pkg,FEHashUpper("UI_PC_Generic_Button_sm_4"));
        const unsigned int hashes[]={0x626EB826u,0xD4D9D042u,0x14B76941u,0x68CF7B18u,0x444969FDu,0x444969FEu};
        for (int i=0;i<4;++i) actions[i+4]=FEngFindObject(pkg,hashes[i]);
        actions[10]=FEngFindObject(pkg,hashes[4]);
        actions[11]=FEngFindObject(pkg,hashes[5]);
        region=FEngFindObject(pkg,FEHashUpper("ARRAY_SCROLL_REGION"));
        sessions.SetScrollRegionPC(region);
        FEngSetInvisible(pkg,0x444969FDu);
        FEngSetInvisible(pkg,0x444969FEu);
        FEngSetInvisible(pkg,0x3FBB7A4Eu);
        FEngSetInvisible(pkg,0x688A1551u);
        if (FEDatabase->IsLANMode()) FEngSetInvisible(pkg,0x1E617415u);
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
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int,unsigned int) 
    {
        const char* pkg=GetPackageName();
        cFEng* engine=cFEng::Get();
        switch(msg)
        {
        case 0xC98356BAu:Process();break;
        case 0x08905384u: case 0x59337816u:waiting=false;JoinSession(0);break;
        case 0xBD6234AFu:waiting=false;skipQualityCheck=true;JoinSession(0);break;
        case 0xDA5B8712u:waiting=false;JoinSession(FEngGetEditedString());bEnableEAMessenger=!FEDatabase->IsLANMode();break;
        case 0xF7F19667u:waiting=false;break;
        case 0x023F1BFAu:searchComplete=false;break;
        case 0x00CA4CE1u:
            if (searchDialog) DialogInterface::DismissDialog(searchDialog);
            searchDialog=0;
            LobbyCore::Instance().AbortCommand(FindSessionsCB,true);
            searchComplete=true;
            if (FEDatabase->GetOnlineSettings()->GetState()==cOnlineSettings::OLS_LOBBY_REQUEST_PENDING)
                FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
            break;
        case 0x35F8620Bu:PopulateSessionsList();break;
        case 0x406415E3u:case 0x0C407210u:
            {
                LobbyScrollerDatum* row=static_cast<LobbyScrollerDatum*>(sessions.GetSelectedDatum());
                if (!row || row->ident<0) break;
                LobbyApiUserSetT* room=selected();
                if (!room) {
                    delayed.text=GetLocalizedString(0x4B5C9721u);
                    delayed.label=0x417B2601u;
                    delayed.accept=delayed.cancel=0x0B1FB0B6u;
                    delayed.pending=true;
                    break;
                }
                cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
                settings->RankedGame=(room->uCustFlags&0x200u)!=0;
                if (!settings->RankedGame) skipQualityCheck=!settings->ShowBadConnectionWarning;
                if (FEDatabase->IsLANMode() && !settings->RankedGame)
                    engine->QueueGameMessage(0x59337816u,pkg,255);
                else {
                    const int confirmation=DialogInterface::ShowTwoButtons(pkg,"",dialog_alert,
                        0x1A294DADu,0x417B2601u,0xFFFFFFFFu,0x59337816u,0,first_dialog_button2,
                        GetLocalizedString(0xD157C200u));
                    if (settings->RankedGame) dialog=confirmation;
                }
            }
            break;
        case 0x72619778u:case 0x911C0A4Bu:
            if (focused) {
                if (msg==0x72619778u) sessions.ScrollPrev();else sessions.ScrollNext();
                DrawSessionsList();
            }
            break;
        case 0x911AB364u:engine->QueuePackageSwitch("OL_MAIN.fng",0,0,false);break;
        case 0x904ACA43u:ExitOnlineMode(pkg);break;
        case 0x9803F6E2u:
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
                    engine->QueueGameMessage(0x406415E3u,pkg,255);
                else if (FEngIsPrimaryPressedOverObjectPC(actions[2])) RefreshSessions();
                else if (FEngIsPrimaryPressedOverObjectPC(actions[3]))
                    engine->QueuePackageSwitch("UI_OLFilters.fng",0,0,false);
                else if (FEngIsPrimaryPressedOverObjectPC(actions[10])) {
                    engine->QueueGameMessage(0x72619778u,pkg,255);
                    FEngSetScript(pkg,0x444969FDu,0x0280164Fu,true);
                    break;
                } else if (FEngIsPrimaryPressedOverObjectPC(actions[11])) {
                    engine->QueueGameMessage(0x911C0A4Bu,pkg,255);
                    FEngSetScript(pkg,0x444969FEu,0x0280164Fu,true);
                    break;
                }
                // PC 00555095. The PC header has five separate sort buttons.
                const unsigned int headers[]={0x6E351C30u,0x5B80B337u,0x8E3E2242u,0x17C1230Au,0xAAA423ABu};
                const unsigned int arrows[]={0x31E62B1Au,0x601EAB61u,0xBBB3F6ACu,0x3EF66D74u,0x9979A2D5u};
                const LobbyGameSessionsN::SortField fields[]={LobbyGameSessionsN::SORT_SESSION_NAME,
                    LobbyGameSessionsN::SORT_GAME_MODE,LobbyGameSessionsN::SORT_PLAYER_COUNT,
                    LobbyGameSessionsN::SORT_PING,LobbyGameSessionsN::SORT_COURSE_NAME};
                for (int i=0;i<5;++i) {
                    FEObject* header=FEngFindObject(pkg,headers[i]);
                    FEObject* arrow=FEngFindObject(pkg,arrows[i]);
                    if ((header && FEngIsPrimaryPressedOverObjectPC(header)) ||
                        (arrow && FEngIsPrimaryPressedOverObjectPC(arrow))) {
                        if (arrow) FEngSetScript(pkg,arrows[i],ascending[i]?0x172143BFu:0xC721E3ECu,true);
                        ascending[i]=!ascending[i];
                        LobbyGameSessions::Instance().SetSortField(fields[i],ascending[i]);
                        dirty=true;
                    }
                }
            }
            break;
        case 0x7EABCA56u:
            if (obj) {
                // PC 008F3A30. The header and nine rows each have three controls.
                const unsigned int header[]={0x7B678309u,0xEB3DBAD4u,0x27D0BB77u};
                const unsigned int first[]={0xB5F2EFDBu,0x02ED2C9Cu,0x4FE7695Du,0x9CE1A61Eu,
                    0xE9DBE2DFu,0x36D61FA0u,0x83D05C61u,0xD0CA9922u,0x1DC4D5E3u};
                for (int row=0;row<=9;++row) for (int col=0;col<3;++col) {
                    if (obj->NameHash!=(row?first[row-1]+col:header[col])) continue;
                    if (!row) engine->QueueGameMessage(0xC519BFC4u,pkg,255);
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
                        FEngSetScript(pkg,0x9321399Cu,FEngHashString("POS%d",sortColumn),true);
                    }
                }
            }
            break;
        case 0x9120409Eu:case 0xB5971BF1u:
            sortColumn+=msg==0x9120409Eu?-1:1;
            if (sortColumn<1) sortColumn=1;
            if (sortColumn>3) sortColumn=3;
            FEngSetScript(pkg,0x9321399Cu,FEngHashString("POS%d",sortColumn),true);
            break;
        case 0xABC08912u:focused=obj && obj->NameHash==0x980822B3u;break;
        case 0xB5AF2461u:case 0x0B1FB0B6u:RefreshSessions();break;
        case 0xC519BFC3u:
            FEDatabase->GetOnlineSettings()->ePrevPage=ePrevPage_LobbyRoom;
            engine->QueuePackageSwitch("UI_OLX_OptiMatch_Filters.fng",0,0,false);
            break;
        case 0xC519BFC4u: {
            LobbyGameSessionsN::SortField field=sortColumn==1?LobbyGameSessionsN::SORT_SESSION_NAME:(sortColumn==2?LobbyGameSessionsN::SORT_PLAYER_COUNT:LobbyGameSessionsN::SORT_PING);
            LobbyGameSessions::Instance().SetSortField(field,ascending[0]);
            FEngSetScript(pkg,0x551015CDu,0x001B20C1u+sortColumn,true);
            dirty=true;
            break;
        }
        }
    }
};
MenuScreen* CreateOnlineLobbyRoomScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(UIOLLobbyRoom)==0x26c,"sizeof(UIOLLobbyRoom)==0x26c");
    return AllocateOnlineMenuScreen<UIOLLobbyRoom>(data);
}
