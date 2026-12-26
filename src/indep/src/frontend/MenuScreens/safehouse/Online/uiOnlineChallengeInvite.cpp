#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../online/LobbyChat.hpp"
#include "../../../../online/LobbyGameSessions.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>
#include <cstring>
#include <cstddef>

char* GetLocalizedString(unsigned int string_label);
bool DoesStringExist(unsigned int label);
unsigned int CalcLanguageHash(const char* prefix,GRaceParameters* pRaceParams);
extern "C" {
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetNumber(const char* value,int defaultValue);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
}
extern BuddySettings gBuddySettings;

struct ChallengeInfo
{
    bool isActive;
    int gameIdent,gameMode,ranked,numPlayers,collisionDetection;
    int performanceMatchingLevel,gameBreaker,numLaps;
    unsigned int eventHash;
    int trackDirection;
    char hostName[32],challengeName[32],gameRoomName[128],password[32];
    int privateSession;
    std::uint8_t challengeInvitationState;
};
ChallengeInfo* gSelfChallengeInfo=0;

class uiOnlineChallengeInvite : public MenuScreen
{
public:
    uiOnlineChallengeInvite(ScreenConstructorData* sd);
    ~uiOnlineChallengeInvite() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    int msgHandle;
    bool m_exitToParent;
    ChallengeInfo m_challengeInfo;
    Invite* m_pInvite;
    bool m_enteringChallenge,m_bDontDisplayCancelledCallbacks,m_waitingForChallInfo;
    std::uint8_t m_inviteBlockedByGameRoom;
    void Setup();
    void ShowWaitingForCallbackDialog(unsigned int StringHash,char* pString);
    void CloseWaitingDialog(bool bCancelBuddyOp);
    void BlockPlayerCB(int resultCode,int playerIndex);
    void AnswerGameInviteCB(int op,int status);
    void AnswerGameInviteAcceptCB(int op,int status);
    void SwitchToOnlineCareerCar();
    void BuildSelfInvite();
    void PopulateSettings();
};

uiOnlineChallengeInvite::uiOnlineChallengeInvite(ScreenConstructorData* sd)
    : MenuScreen(sd)
{
    msgHandle=0;
    m_exitToParent=false;
    std::memset(&m_challengeInfo,0,offsetof(ChallengeInfo,gameIdent));
    m_enteringChallenge=false;
    m_bDontDisplayCancelledCallbacks=false;
    m_waitingForChallInfo=false;
    m_inviteBlockedByGameRoom=0;
    if (gSelfChallengeInfo) {
        m_waitingForChallInfo=true;
        if (gSelfChallengeInfo->challengeInvitationState==1)
            FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,FE_KEY_DECLINE);
        else
            FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,text_hash_cancel);
    } else {
        m_pInvite=LobbyChat::Instance().GetReceivedInvite(gBuddySettings.buddyName,gBuddySettings.gameIdent);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,FE_KEY_DECLINE);
    }
    FEngSetLanguageHash(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,FE_KEY_ACCEPT);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_THIRD_BUTTON_LABEL,FE_KEY_OL_BLOCK);
    Setup();
}

MenuScreen* CreateuiOnlineChallengeInvite(ScreenConstructorData* sd)
{
    return ::new ("uiOnlineChallengeInvite", 0) uiOnlineChallengeInvite(sd);
}

void uiOnlineChallengeInvite::Setup()
{
    const char* currentPackageName=GetPackageName();
    if (gSelfChallengeInfo) {
        if (gSelfChallengeInfo->challengeInvitationState==1)
            FEPrintf(currentPackageName,FE_KEY_HEADER_TEXT,GetLocalizedString(FE_TEXT_INVITED));
        else
            FEPrintf(currentPackageName,FE_KEY_HEADER_TEXT,GetLocalizedString(FE_TEXT_SELECTED_PLAYER));
        FEPrintf(GetPackageName(),FE_KEY_CHALLENGE_NAME,gSelfChallengeInfo->hostName);
    } else {
        FEPrintf(currentPackageName,FE_KEY_HEADER_TEXT,GetLocalizedString(FE_TEXT_INVITED));
        m_challengeInfo.gameMode=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"GAMEMODE"),0);
        m_challengeInfo.ranked=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"RANKED"),0);
        m_challengeInfo.numPlayers=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"NUMPLYS"),0);
        m_challengeInfo.collisionDetection=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"COLLON"),0);
        m_challengeInfo.performanceMatchingLevel=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"CCLASS"),1);
        m_challengeInfo.gameBreaker=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"NOS"),0);
        m_challengeInfo.eventHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"EVHASH"),0));
        m_challengeInfo.trackDirection=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"TRKDIR"),0);
        m_challengeInfo.numLaps=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"NUMLAPS"),0);
        TagFieldGetString(TagFieldFind(m_pInvite->gameSettings,"PASSWORD"),m_challengeInfo.password,32,"crusoe");
        m_challengeInfo.privateSession=TagFieldGetNumber(TagFieldFind(m_pInvite->gameSettings,"PRIV"),0);
        FEPrintf(GetPackageName(),FE_KEY_CHALLENGE_NAME,m_pInvite->player);
    }
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_MODE_LABEL,FE_KEY_OL_RACE_MODE);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_GAME_TYPE_LABEL,FE_TEXT_GAME_TYPE);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_TRACK_LABEL,FE_KEY_OL_TRACK_NAME);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_LAPS_LABEL,FE_KEY_OL_NUMBER_OF_LAPS);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_NITROUS_LABEL,FE_TEXT_N2_O);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_COLLISION_LABEL,FE_KEY_OL_COLLISION_DETECTION);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_PERFORMANCE_LABEL,FE_TEXT_ONLINE_CHALLENGE_INVITE_PERFORMANCE);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_PLAYERS_LABEL,FE_TEXT_NUMBER_PLAYERS);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_PRIVATE_LABEL,FE_TEXT_PRIVATE_ROOM);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_WARNING,FE_TEXT_UNREAD_MESSAGES_WARNING);
    if (!gSelfChallengeInfo) PopulateSettings();
}

void uiOnlineChallengeInvite::PopulateSettings()
{
    const char* currentPackageName;
    unsigned int hash=0;
    switch (m_challengeInfo.gameMode) {
    case 0: hash=FE_TEXT_SPRINT;break;
    case 1: hash=FE_TEXT_CIRCUIT;break;
    case 2: hash=FE_TEXT_DRAG;break;
    }
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_MODE_VALUE,hash);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_GAME_TYPE_VALUE,m_challengeInfo.ranked?FE_KEY_OL_RANKED:FE_KEY_OL_UNRANKED);
    GRaceParameters* raceParams=GRaceDatabase::Get().GetRaceFromHash(m_challengeInfo.eventHash);
    if (raceParams) {
        hash=CalcLanguageHash("TRACKNAME_",raceParams);
        if (DoesStringExist(hash)) FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_TRACK_VALUE,hash);
        else {
            currentPackageName=GetPackageName();
            FEPrintf(currentPackageName,FE_CHALLENGE_TRACK_VALUE,raceParams->GetEventID());
        }
    } else FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_TRACK_VALUE,FE_TEXT_UNKNOWN_SIGNAL);
    if (m_challengeInfo.gameMode==1)
        FEPrintf(GetPackageName(),FE_CHALLENGE_LAPS_VALUE,"%d",m_challengeInfo.numLaps);
    else {
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,FE_CHALLENGE_LAPS_VALUE,GetLocalizedString(FE_TEXT_NA_UPPER));
    }
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_NITROUS_VALUE,m_challengeInfo.gameBreaker?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_COLLISION_VALUE,m_challengeInfo.collisionDetection?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_PERFORMANCE_VALUE,m_challengeInfo.performanceMatchingLevel?FE_KEY_COMMON_ON:FE_KEY_COMMON_OFF);
    FEPrintf(GetPackageName(),FE_CHALLENGE_PLAYER_COUNT,"%d / 4",m_challengeInfo.numPlayers);
    FEngSetLanguageHash(GetPackageName(),FE_CHALLENGE_PRIVATE_VALUE,m_challengeInfo.privateSession?FE_KEY_COMMON_YES:FE_KEY_COMMON_NO);
}

void uiOnlineChallengeInvite::BuildSelfInvite()
{
    LobbyApiUserSetT* thisSession=LobbyGameSessions::Instance().GetSessionByName(gSelfChallengeInfo->challengeName);
    unsigned int eventHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(thisSession->strParams,"E"),0));
    GRaceParameters* raceParameters=GRaceDatabase::Get().GetRaceFromHash(eventHash);
    m_challengeInfo.eventHash=eventHash;
    m_challengeInfo.gameMode=static_cast<int>(raceParameters->GetRaceType());
    m_challengeInfo.collisionDetection=static_cast<int>(thisSession->uCustFlags&FE_ROOM_FLAG_COLLISION_DETECTION);
    m_challengeInfo.gameBreaker=static_cast<int>(thisSession->uCustFlags&FE_ROOM_FLAG_NITROUS);
    m_challengeInfo.ranked=static_cast<int>(thisSession->uCustFlags&FE_ROOM_FLAG_RANKED);
    m_challengeInfo.trackDirection=static_cast<int>((thisSession->uCustFlags>>12)&1u);
    m_challengeInfo.numLaps=TagFieldGetNumber(TagFieldFind(thisSession->strParams,"L"),0);
    m_challengeInfo.numPlayers=thisSession->iCount;
    m_challengeInfo.privateSession=static_cast<int>(thisSession->uCustFlags&2u);
    m_challengeInfo.performanceMatchingLevel=static_cast<int>(thisSession->uCustFlags&FE_ROOM_FLAG_PERFORMANCE_MATCHING);
    PopulateSettings();
}

uiOnlineChallengeInvite::~uiOnlineChallengeInvite()
{
    m_bDontDisplayCancelledCallbacks=true;
    CloseWaitingDialog(true);
}

#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
class DialogInterface
{
public:
    static void DismissDialog(int handle);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,
        unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
};
extern "C" void HLBApiCancelOp(HLBApiRefT* api);

void uiOnlineChallengeInvite::CloseWaitingDialog(bool bCancelBuddyOp)
{
    if (msgHandle)
    {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle = 0;
    }
    if (bCancelBuddyOp && BuddyCore::instance()->GetConnectedState() == connected
        && BuddyCore::instance()->getApiRef())
        HLBApiCancelOp(BuddyCore::instance()->getApiRef());
}

extern int gBuddyListHasChanged;
extern unsigned char uIOnlineByte;
extern int onlineInvitationResult;
extern "C" int HLBListBlockBuddy(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListAnswerGameInvite(HLBApiRefT* api,const char* name,int response,void (*callback)(HLBApiRefT*,int,int,void*),void* context);

void uiOnlineChallengeInvite::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    switch (msg)
    {
    case dialog_message_ok:
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        break;
    case FE_KEY_BUTTON_PRESSED:
        if (!obj) break;
        switch (obj->NameHash)
        {
        case FE_KEY_BUTTON1:
        {
            bool valid = gSelfChallengeInfo
                ? (gSelfChallengeInfo->challengeInvitationState != 1 || (gBuddySettings.gameInviteFlags & BUDDY_NOTICE_RECEIVED))
                : gBuddySettings.BuddyWantsToPlay != 0;
            if (valid)
            {
                if (cFEng::Get()->IsPackagePushed("OL_GameRoom.fng"))
                {
                    m_inviteBlockedByGameRoom = 1;
                    return;
                }
                cFEng::Get()->QueueGameMessage(FE_CHALLENGE_INVITE_RESULT, GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
            }
            else
            {
                m_exitToParent = false;
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                    FE_CHALLENGE_EXPIRED, FE_KEY_TEXT_INVITE_EXPIRED);
            }
            onlineInvitationResult = 0;
            UpdateStatusIcons(1, false);
            break;
        }
        case FE_KEY_BUTTON2:
            if (!gSelfChallengeInfo)
                LobbyChat::Instance().RespondToInvite(m_pInvite->player, m_pInvite->gameIdent, LobbyChatN::RESPONSE_DECLINE);
            else
            {
                if (gSelfChallengeInfo->challengeInvitationState)
                    HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1, 0, 0);
                delete gSelfChallengeInfo;
                gSelfChallengeInfo = 0;
            }
            cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
            onlineInvitationResult = 0;
            if (!LobbyChat::Instance().GetNumReceivedInvites())
                UpdateStatusIcons(1, false);
            break;
        case FE_KEY_BUTTON3:
        {
            char text[512] = {};
            FEngSNPrintf(text, sizeof(text), GetLocalizedString(FE_TEXT_CONFIRM_BLOCK_PLAYER), gBuddySettings.buddyName);
            DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, FE_KEY_COMMON_YES,
                FE_KEY_COMMON_NO, FE_CHALLENGE_ACCEPT_INVITATION, DIALOG_MESSAGE_NOTHING, DIALOG_MESSAGE_NOTHING, first_dialog_button2, text);
            break;
        }
        }
        break;
    case FE_KEY_INIT_COMPLETE:
        FEngSetScript("OL_EAMessenger.fng", FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_DIM, true);
        FEngSetScript("OL_FriendDialogue.fng", FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_DIM, true);
        FEngSetCurrentButton(GetPackageName(), FE_KEY_BUTTON2);
        FEngSetScript(GetPackageName(), FE_KEY_BUTTON2, FE_KEY_HIGHLIGHT, true);
        break;
    case FE_CHALLENGE_INVITE_RESULT:
        m_exitToParent = true;
        m_enteringChallenge = true;
        uIOnlineByte = 1;
        break;
    case FE_CHALLENGE_ACCEPT_INVITATION:
        if (!gSelfChallengeInfo)
            LobbyChat::Instance().RespondToInvite(m_pInvite->player, m_pInvite->gameIdent, LobbyChatN::RESPONSE_DECLINE_BLOCK);
        else
        {
            delete gSelfChallengeInfo;
            gSelfChallengeInfo = 0;
        }
        HLBListBlockBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 0, 0);
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        onlineInvitationResult = 0;
        m_exitToParent = true;
        m_enteringChallenge = false;
        uIOnlineByte = 0;
        if (!LobbyChat::Instance().GetNumReceivedInvites())
            UpdateStatusIcons(1, false);
        break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        m_exitToParent = true;
        if (gSelfChallengeInfo)
        {
            delete gSelfChallengeInfo;
            gSelfChallengeInfo = 0;
        }
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (m_waitingForChallInfo)
        {
            int count = LobbyGameSessions::Instance().GetNumSessions();
            for (int i = 0; i < count; ++i)
            {
                LobbyApiUserSetT* session = LobbyGameSessions::Instance().GetSessionByIndex(i);
                if (!bStrCmp(session->strName, gSelfChallengeInfo->challengeName))
                {
                    BuildSelfInvite();
                    m_waitingForChallInfo = false;
                }
            }
        }
        BuddyCore::instance()->UpdatePC();
        if (m_exitToParent)
        {
            cFEng::Get()->QueuePackagePop(1);
            gBuddyListHasChanged = 1;
            m_exitToParent = false;
            if (m_enteringChallenge)
                cFEng::Get()->QueueGameMessage(FE_CHALLENGE_INVITE_RESULT, "OL_FriendDialogue.fng", FE_MSG_ALL_PLAYERS_UINT);
            else
            {
                cFEng::Get()->QueueGameMessage(dialog_message_ok, "OL_FriendDialogue.fng", FE_MSG_ALL_PLAYERS_UINT);
                if (m_inviteBlockedByGameRoom)
                    DialogInterface::ShowOk(GetPackageName(), "", dialog_alert, FE_TEXT_LEAVE_SESSION_FOR_INVITE);
            }
        }
        break;
    case FE_CHALLENGE_EXPIRED:
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        m_exitToParent = true;
        break;
    case FE_KEY_EXIT_COMPLETE:
        FEngSetScript("OL_FriendDialogue.fng", FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_NORMAL, true);
        m_exitToParent = true;
        break;
    case FE_CHALLENGE_INVITATION_COMPLETE:
        if (onlineInvitationResult > 0)
        {
            char text[128];
            FEngSNPrintf(text, sizeof(text), GetLocalizedString(FE_TEXT_CANCELED_INVITATION), gBuddySettings.buddyName);
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                text_hash_ok, FE_KEY_EXIT_COMPLETE, FE_KEY_EXIT_COMPLETE, text);
        }
        break;
    }
}
