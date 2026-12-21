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

char* GetLocalizedString(unsigned int);
bool DoesStringExist(unsigned int);
unsigned int CalcLanguageHash(const char*,GRaceParameters*);
extern "C" {
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetNumber(const char*,int);
    int TagFieldGetString(const char*,char*,int,const char*);
}
extern BuddySettings gBuddySettings;

// Original ChallengeInfo declaration; the observed PC byte at +0x110 is
// retained without assigning it a PS2 member name. Alignment is natural.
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
static_assert(sizeof(ChallengeInfo)==276,"Native challenge value geometry");

class uiOnlineChallengeInvite : public MenuScreen
{
public:
    uiOnlineChallengeInvite(ScreenConstructorData* sd);
    ~uiOnlineChallengeInvite() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    int msgHandle;
    bool m_exitToParent;
    ChallengeInfo m_challengeInfo;
    Invite* m_pInvite;
    bool m_enteringChallenge,m_bDontDisplayCancelledCallbacks,m_waitingForChallInfo;
    std::uint8_t unclassifiedInvitationState;
    void Setup();
    void ShowWaitingForCallbackDialog(unsigned int,char*);
    void CloseWaitingDialog(bool);
    void BlockPlayerCB(int,int);
    void AnswerGameInviteCB(int,int);
    void AnswerGameInviteAcceptCB(int,int);
    void SwitchToOnlineCareerCar();
    void BuildSelfInvite();
    void PopulateSettings();
};
static_assert(sizeof(uiOnlineChallengeInvite)==336,"Native allocating screen geometry");

uiOnlineChallengeInvite::uiOnlineChallengeInvite(ScreenConstructorData* sd)
    : MenuScreen(sd)
{
    msgHandle=0;
    m_exitToParent=false;
    std::memset(&m_challengeInfo,0,offsetof(ChallengeInfo,gameIdent));
    m_enteringChallenge=false;
    m_bDontDisplayCancelledCallbacks=false;
    m_waitingForChallInfo=false;
    unclassifiedInvitationState=0;
    if (gSelfChallengeInfo) {
        m_waitingForChallInfo=true;
        if (gSelfChallengeInfo->challengeInvitationState!=1)
            FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,0x1A294DADu);
        else FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,0x2C119933u);
    } else {
        int gameIdentifier=gBuddySettings.gameIdent;
        m_pInvite=LobbyChat::Instance().GetReceivedInvite(gBuddySettings.buddyName,gameIdentifier);
        FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,0x2C119933u);
    }
    FEngSetLanguageHash(GetPackageName(),0xF9363F30u,0x4F876B6Fu);
    FEngSetLanguageHash(GetPackageName(),0xFDE09072u,0x308DB484u);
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
            FEPrintf(currentPackageName,0x42ADB44Cu,GetLocalizedString(0xD4ABF03Du));
        else
            FEPrintf(currentPackageName,0x42ADB44Cu,GetLocalizedString(0x79DFA0B9u));
        FEPrintf(GetPackageName(),0xCC8D0942u,gSelfChallengeInfo->hostName);
    } else {
        FEPrintf(currentPackageName,0x42ADB44Cu,GetLocalizedString(0xD4ABF03Du));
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
        FEPrintf(GetPackageName(),0xCC8D0942u,m_pInvite->player);
    }
    FEngSetLanguageHash(GetPackageName(),0x7248670Au,0xFD143578u);
    FEngSetLanguageHash(GetPackageName(),0x7248670Bu,0x145890EEu);
    FEngSetLanguageHash(GetPackageName(),0x7248670Cu,0xC419592Eu);
    FEngSetLanguageHash(GetPackageName(),0x7248670Du,0x9C302C85u);
    FEngSetLanguageHash(GetPackageName(),0x7248670Eu,0xCFB4CAA6u);
    FEngSetLanguageHash(GetPackageName(),0x7248670Fu,0x932538C3u);
    FEngSetLanguageHash(GetPackageName(),0x72486710u,0x911D6309u);
    FEngSetLanguageHash(GetPackageName(),0x72486711u,0x12F6A0B7u);
    FEngSetLanguageHash(GetPackageName(),0x72486712u,0x883D13CAu);
    FEngSetLanguageHash(GetPackageName(),0x57AD6797u,0xD157C200u);
    if (!gSelfChallengeInfo) PopulateSettings();
}

void uiOnlineChallengeInvite::PopulateSettings()
{
    const char* currentPackageName;
    unsigned int hash=0;
    switch (m_challengeInfo.gameMode) {
    case 0: hash=0xB94FD70Eu;break;
    case 1: hash=0x034FA2C1u;break;
    case 2: hash=0x6F547E4Cu;break;
    }
    FEngSetLanguageHash(GetPackageName(),0x0CA49D8Bu,hash);
    FEngSetLanguageHash(GetPackageName(),0x0CA49D8Cu,m_challengeInfo.ranked?0x66CF56AEu:0x0E1F1271u);
    GRaceParameters* raceParams=GRaceDatabase::Get().GetRaceFromHash(m_challengeInfo.eventHash);
    if (raceParams) {
        hash=CalcLanguageHash("TRACKNAME_",raceParams);
        if (DoesStringExist(hash)) FEngSetLanguageHash(GetPackageName(),0x0CA49D8Du,hash);
        else {
            currentPackageName=GetPackageName();
            FEPrintf(currentPackageName,0x0CA49D8Du,raceParams->GetEventID());
        }
    } else FEngSetLanguageHash(GetPackageName(),0x0CA49D8Du,0x7818F85Eu);
    if (m_challengeInfo.gameMode==1)
        FEPrintf(GetPackageName(),0x0CA49D8Eu,"%d",m_challengeInfo.numLaps);
    else {
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,0x0CA49D8Eu,GetLocalizedString(0x7F2F7AD6u));
    }
    FEngSetLanguageHash(GetPackageName(),0x0CA49D8Fu,m_challengeInfo.gameBreaker?0x417B2604u:0x70DFE5C2u);
    FEngSetLanguageHash(GetPackageName(),0x0CA49D90u,m_challengeInfo.collisionDetection?0x417B2604u:0x70DFE5C2u);
    FEngSetLanguageHash(GetPackageName(),0x0CA49D91u,m_challengeInfo.performanceMatchingLevel?0x417B2604u:0x70DFE5C2u);
    FEPrintf(GetPackageName(),0x0CA49D92u,"%d / 4",m_challengeInfo.numPlayers);
    FEngSetLanguageHash(GetPackageName(),0x0CA49D93u,m_challengeInfo.privateSession?0x70E01038u:0x417B25E4u);
}

void uiOnlineChallengeInvite::BuildSelfInvite()
{
    LobbyApiUserSetT* thisSession=LobbyGameSessions::Instance().GetSessionByName(gSelfChallengeInfo->challengeName);
    unsigned int eventHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(thisSession->strParams,"E"),0));
    GRaceParameters* raceParameters=GRaceDatabase::Get().GetRaceFromHash(eventHash);
    m_challengeInfo.eventHash=eventHash;
    m_challengeInfo.gameMode=static_cast<int>(raceParameters->GetRaceType());
    m_challengeInfo.collisionDetection=static_cast<int>(thisSession->uCustFlags&0x400u);
    m_challengeInfo.gameBreaker=static_cast<int>(thisSession->uCustFlags&0x800u);
    m_challengeInfo.ranked=static_cast<int>(thisSession->uCustFlags&0x200u);
    m_challengeInfo.trackDirection=static_cast<int>((thisSession->uCustFlags>>12)&1u);
    m_challengeInfo.numLaps=TagFieldGetNumber(TagFieldFind(thisSession->strParams,"L"),0);
    m_challengeInfo.numPlayers=thisSession->iCount;
    m_challengeInfo.privateSession=static_cast<int>(thisSession->uCustFlags&2u);
    m_challengeInfo.performanceMatchingLevel=static_cast<int>(thisSession->uCustFlags&0x2000u);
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
    static void DismissDialog(int);
    static int ShowOk(const char*,const char*,eDialogTitle,unsigned int,...);
    static int ShowOneButton(const char*,const char*,eDialogTitle,unsigned int,unsigned int,unsigned int,...);
    static int ShowOneButton(const char*,const char*,eDialogTitle,unsigned int,unsigned int,unsigned int,const char*,...);
    static int ShowTwoButtons(const char*,const char*,eDialogTitle,unsigned int,unsigned int,unsigned int,
        unsigned int,unsigned int,eDialogFirstButtons,const char*,...);
};
extern "C" void HLBApiCancelOp(HLBApiRefT*);

void uiOnlineChallengeInvite::CloseWaitingDialog(bool cancelBuddyOperation)
{
    if (msgHandle)
    {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle = 0;
    }
    if (cancelBuddyOperation && BuddyCore::instance()->GetConnectedState() == connected
        && BuddyCore::instance()->getApiRef())
        HLBApiCancelOp(BuddyCore::instance()->getApiRef());
}

extern int gBuddyListHasChanged;
extern unsigned char uIOnlineByte;
extern int onlineInvitationResult;
extern "C" int HLBListBlockBuddy(HLBApiRefT*,const char*,void (*)(HLBApiRefT*,int,int,void*),void*);
extern "C" int HLBListAnswerGameInvite(HLBApiRefT*,const char*,int,void (*)(HLBApiRefT*,int,int,void*),void*);

void uiOnlineChallengeInvite::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int, unsigned int)
{
    switch (msg)
    {
    case 0x34DC1BECu:
        cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
        break;
    case 0x0C407210u:
        if (!obj) break;
        switch (obj->NameHash)
        {
        case 0xB8A7C6CCu:
        {
            bool valid = gSelfChallengeInfo
                ? (gSelfChallengeInfo->challengeInvitationState != 1 || (gBuddySettings.gameInviteFlags & 0x400000u))
                : gBuddySettings.BuddyWantsToPlay != 0;
            if (valid)
            {
                if (cFEng::Get()->IsPackagePushed("OL_GameRoom.fng"))
                {
                    unclassifiedInvitationState = 1;
                    return;
                }
                cFEng::Get()->QueueGameMessage(0x4FBEE42Au, GetPackageName(), 0xFFu);
            }
            else
            {
                m_exitToParent = false;
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                    0x97C1B72Fu, 0x88A7CF05u);
            }
            onlineInvitationResult = 0;
            UpdateStatusIcons(1, false);
            break;
        }
        case 0xB8A7C6CDu:
            if (!gSelfChallengeInfo)
                LobbyChat::Instance().RespondToInvite(m_pInvite->player, m_pInvite->gameIdent, LobbyChatN::RESPONSE_DECLINE);
            else
            {
                if (gSelfChallengeInfo->challengeInvitationState)
                    HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1, 0, 0);
                delete gSelfChallengeInfo;
                gSelfChallengeInfo = 0;
            }
            cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
            onlineInvitationResult = 0;
            if (!LobbyChat::Instance().GetNumReceivedInvites())
                UpdateStatusIcons(1, false);
            break;
        case 0xB8A7C6CEu:
        {
            char text[512] = {};
            FEngSNPrintf(text, sizeof(text), GetLocalizedString(0x8D0A8371u), gBuddySettings.buddyName);
            DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, 0x70E01038u,
                0x417B25E4u, 0x427304A6u, 0xFFFFFFFFu, 0xFFFFFFFFu, first_dialog_button2, text);
            break;
        }
        }
        break;
    case 0x35F8620Bu:
        FEngSetScript("OL_EAMessenger.fng", 0x47FF4E7Cu, 0x9E99u, true);
        FEngSetScript("OL_FriendDialogue.fng", 0x47FF4E7Cu, 0x9E99u, true);
        FEngSetCurrentButton(GetPackageName(), 0xB8A7C6CDu);
        FEngSetScript(GetPackageName(), 0xB8A7C6CDu, 0x249DB7B7u, true);
        break;
    case 0x4FBEE42Au:
        m_exitToParent = true;
        m_enteringChallenge = true;
        uIOnlineByte = 1;
        break;
    case 0x427304A6u:
        if (!gSelfChallengeInfo)
            LobbyChat::Instance().RespondToInvite(m_pInvite->player, m_pInvite->gameIdent, LobbyChatN::RESPONSE_DECLINE_BLOCK);
        else
        {
            delete gSelfChallengeInfo;
            gSelfChallengeInfo = 0;
        }
        HLBListBlockBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 0, 0);
        cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
        onlineInvitationResult = 0;
        m_exitToParent = true;
        m_enteringChallenge = false;
        uIOnlineByte = 0;
        if (!LobbyChat::Instance().GetNumReceivedInvites())
            UpdateStatusIcons(1, false);
        break;
    case 0x911AB364u:
        cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
        m_exitToParent = true;
        if (gSelfChallengeInfo)
        {
            delete gSelfChallengeInfo;
            gSelfChallengeInfo = 0;
        }
        break;
    case 0xC98356BAu:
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
                cFEng::Get()->QueueGameMessage(0x4FBEE42Au, "OL_FriendDialogue.fng", 0xFFu);
            else
            {
                cFEng::Get()->QueueGameMessage(0x34DC1BECu, "OL_FriendDialogue.fng", 0xFFu);
                if (unclassifiedInvitationState)
                    DialogInterface::ShowOk(GetPackageName(), "", dialog_alert, 0x09BC569Au);
            }
        }
        break;
    case 0x97C1B72Fu:
        cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
        m_exitToParent = true;
        break;
    case 0xE1FDE1D1u:
        FEngSetScript("OL_FriendDialogue.fng", 0x47FF4E7Cu, 0x6EBBFB68u, true);
        m_exitToParent = true;
        break;
    case 0xF9E94D58u:
        if (onlineInvitationResult > 0)
        {
            char text[128];
            FEngSNPrintf(text, sizeof(text), GetLocalizedString(0xC9E362A2u), gBuddySettings.buddyName);
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                0x417B2601u, 0xE1FDE1D1u, 0xE1FDE1D1u, text);
        }
        break;
    }
}
