#include "../Identifiers/MenuObjects.hpp"
#include "../Identifiers/Network.hpp"
#include "LobbyChat.hpp"
#include <cstring>
#include "OnlineMutex.hpp"
#include "LobbyCore.hpp"
#include "NetworkCore.hpp"
#include "../../bware/inc/bware.hpp"
extern OnlineMutex lobbyMutex;
static const char* serverStatusMessages[8]={
    "has entered the room",
    "has created the room",
    "has left the room",
    "has disconnected from server",
    "is now the room host",
    "is now the assistant room host",
    "Disconnected due to inactivity",
    "Maximum connection time exceeded"
};
static const char* serverStatusPrefixes[2]={
    "You have been kicked out of the room by ",
    "has been kicked out of the room by "
};

void LobbyChat::SetChatCallback(void* chat_wnd,void (*cb_function)(void*,char*,bool,bool,bool))
{
    pChatWindow=chat_wnd;
    userChatCB=cb_function;
}

void LobbyChat::SetInviteCallback(void (*callback)(const char*,int,LobbyChatN::CBReason,void*),void* context)
{
    inviteCB=callback;
    inviteCBContext=context;
}

Invite* LobbyChat::GetReceivedInvite(const char* fromPlayer,int gameIdent)
{
    lobbyMutex.Lock(0);
    Invite* end=receivedInvites.EndOfList();
    Invite* node=receivedInvites.GetHead();
    while(node!=end) {
        if(gameIdent==node->gameIdent && bStrCmp(fromPlayer,node->player)==0)break;
        node=node->GetNext();
    }
    lobbyMutex.Unlock(0);
    return node==end?0:node;
}

Invite* LobbyChat::GetSentInvite(const char* name)
{
    lobbyMutex.Lock(0);
    Invite* end=sentInvites.EndOfList();
    Invite* invite=sentInvites.GetHead();
    while(invite!=end) {
        if(bStrCmp(name,invite->player)==0)break;
        invite=invite->GetNext();
    }
    lobbyMutex.Unlock(0);
    return invite==end?0:invite;
}

Invite* LobbyChat::GetReceivedInvite(unsigned int index)
{
    lobbyMutex.Lock(0);
    Invite* end=receivedInvites.EndOfList();
    Invite* invite=receivedInvites.GetHead();
    unsigned int current=0;
    while(invite!=end) {
        if(current==index)break;
        invite=invite->GetNext();
        ++current;
    }
    lobbyMutex.Unlock(0);
    return invite==end?0:invite;
}

Invite* LobbyChat::GetSentInvite(unsigned int index)
{
    lobbyMutex.Lock(0);
    Invite* end=sentInvites.EndOfList();
    Invite* invite=sentInvites.GetHead();
    unsigned int current=0;
    while(invite!=end) {
        if(current==index)break;
        invite=invite->GetNext();
        ++current;
    }
    lobbyMutex.Unlock(0);
    return invite==end?0:invite;
}

bool LobbyChat::IsServerStatusMessage(const char* from,const char* msg)
{
    for(int i=0;i<8;++i) {
        if(bStrICmp(msg,serverStatusMessages[i])==0)return true;
    }
    for(int i=0;i<2;++i) {
        const char* serverMsg=serverStatusPrefixes[i];
        const int serverMsgLen=bStrLen(serverMsg);
        if(bStrNICmp(msg,serverMsg,serverMsgLen)==0 && !bStrChr(msg+serverMsgLen,' '))return true;
    }
    if (from && !bStrCmp(from,"Server")) return true;
    return false;
}

extern "C" {
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
    int TagFieldSetFlags(char* record,int length,const char* name,unsigned int flags);
    int LobbyApiGlobalCallback(LobbyApiRefT* lobby,int type,
        void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
}

LobbyChat::LobbyChat()
    : userChatCB(0),pChatWindow(0),inviteCB(0),inviteCBContext(0)
{}

LobbyChat& LobbyChat::Instance()
{
    static LobbyChat instance;
    return instance;
}

LobbyChat::~LobbyChat()
{
    Reset();
}

int LobbyChat::PublishSessionCountdown(unsigned int time,bool pause,int hurry)
{
    lobbyMutex.Lock(0);
    char text[48]={0};
    TagFieldSetNumber(text,48,"TIME",static_cast<int>(time));
    TagFieldSetNumber(text,48,"PAUSE",pause?1:0);
    TagFieldSetNumber(text,48,"HURRY",hurry);
    char buffer[96]={0};
    TagFieldSetString(buffer,96,"TEXT",text);
    TagFieldSetFlags(buffer,96,"ATTR",LOBBY_CHAT_FLAG_SEND_COUNTDOWN);
    int command=LobbyCore::Instance().QueueCommand(NET_TAG_MESSAGE,buffer,LobbyCore::DefaultCB,
                                                  0,0,0,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyChat::PublishSessionGameCreated()
{
    lobbyMutex.Lock(0);
    char buffer[32]={0};
    TagFieldSetString(buffer,32,"TEXT","42");
    TagFieldSetFlags(buffer,32,"ATTR",LOBBY_CHAT_FLAG_SEND_GAME_CREATED);
    int command=LobbyCore::Instance().QueueCommand(NET_TAG_MESSAGE,buffer,LobbyCore::DefaultCB,
                                                  0,0,0,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyChat::SendCancelInvite(const Invite* node)
{
    char buffer[128]={0};
    TagFieldSetNumber(buffer,128,"TEXT",node->gameIdent);
    TagFieldSetString(buffer,128,"PRIV",node->player);
    TagFieldSetFlags(buffer,128,"ATTR",LOBBY_CHAT_FLAG_SEND_CANCEL);
    return LobbyCore::Instance().QueueCommand(NET_TAG_MESSAGE,buffer,LobbyCore::DefaultCB,
                                             0,0,0,false);
}

int LobbyChat::QueueInviteResponse(const char* fromPlayer,int gameIdent,LobbyChatN::InviteResponse response)
{
    if (!fromPlayer || !*fromPlayer || response<0 || response>5) return -20;
    unsigned int flags=LOBBY_CHAT_FLAG_INVITE_RESPONSE;
    if (response==LobbyChatN::RESPONSE_ACCEPT) flags=LOBBY_CHAT_FLAG_RESPOND_ACCEPT;
    else if (response==LobbyChatN::RESPONSE_DECLINE) flags=LOBBY_CHAT_FLAG_RESPOND_DECLINE;
    else if (response==LobbyChatN::RESPONSE_DECLINE_BLOCK) flags=LOBBY_CHAT_FLAG_RESPOND_BLOCK;
    else if (response==LobbyChatN::RESPONSE_DECLINE_INVITE_LIST_FULL) flags=LOBBY_CHAT_FLAG_RESPOND_FULL;
    else if (response==LobbyChatN::RESPONSE_DECLINE_PLAYER_IN_GAME) flags=LOBBY_CHAT_FLAG_RESPOND_IN_GAME;
    char buffer[128]={0};
    TagFieldSetNumber(buffer,128,"TEXT",gameIdent);
    TagFieldSetString(buffer,128,"PRIV",fromPlayer);
    TagFieldSetFlags(buffer,128,"ATTR",flags);
    return LobbyCore::Instance().QueueCommand(NET_TAG_MESSAGE,buffer,LobbyCore::DefaultCB,
                                             0,0,0,false);
}

int LobbyChat::CancelAllInvites_HaveMutex()
{
    LobbyCore::Instance().groupStarted=true;
    int command=-1;
    Invite* invite=sentInvites.GetHead();
    while (invite!=sentInvites.EndOfList())
    {
        int result=SendCancelInvite(invite);
        if (result>0) command=result;
        sentInvites.RemoveHead();
        delete invite;
        invite=sentInvites.GetHead();
    }
    LobbyCore::Instance().groupStarted=false;
    return command;
}

int LobbyChat::CancelAllInvites()
{
    lobbyMutex.Lock(0);
    int command=CancelAllInvites_HaveMutex();
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyChat::RespondToInvite_HaveMutex(const char* fromPlayer,int gameIdent,LobbyChatN::InviteResponse response)
{
    if (fromPlayer && *fromPlayer && response>=0 && response<=5)
    {
        Invite* invite=receivedInvites.GetHead();
        while (invite!=receivedInvites.EndOfList())
        {
            if (gameIdent==invite->gameIdent && !bStrCmp(fromPlayer,invite->player)) break;
            invite=invite->GetNext();
        }
        if (invite==receivedInvites.EndOfList()) return -15;
        int command=QueueInviteResponse(fromPlayer,gameIdent,response);
        if (command>0)
        {
            invite->Remove();
            delete invite;
        }
        return command;
    }
    return -20;
}

int LobbyChat::RespondToInvite(const char* fromPlayer,int gameIdent,LobbyChatN::InviteResponse response)
{
    lobbyMutex.Lock(0);
    const int command=RespondToInvite_HaveMutex(fromPlayer,gameIdent,response);
    lobbyMutex.Unlock(0);
    return command;
}

void LobbyChat::Reset()
{
    CancelAllInvites_HaveMutex();
    Invite* invite=receivedInvites.GetHead();
    while (invite!=receivedInvites.EndOfList())
    {
        int command=RespondToInvite(invite->player,invite->gameIdent,LobbyChatN::RESPONSE_DECLINE);
        if (command<0)
        {
            receivedInvites.RemoveHead();
            delete invite;
        }
        invite=receivedInvites.GetHead();
    }
    NetworkCore::Instance().UnregisterProcessingFunc(InviteTimeoutFunc,this);
    if (LobbyCore::Instance().GetLobbyApiRef())
        LobbyApiGlobalCallback(LobbyCore::Instance().pLobbyRef,1,0,0);
    pChatWindow=0;
    userChatCB=0;
    inviteCB=0;
    inviteCBContext=0;
}

#include "LobbyRuntime.hpp"
#include "OnlineMenuRuntime.hpp"
#include "OnlineMenuRuntime.hpp"

int LobbyChat::InviteTimeoutFunc(void* context)
{
    LobbyChat* chat=static_cast<LobbyChat*>(context);
    lobbyMutex.Lock(0);
    bTList<Invite>& sent=chat->sentInvites;
    bTList<Invite>& received=chat->receivedInvites;
    for (Invite* invite=sent.GetHead();invite!=sent.EndOfList();invite=invite->GetNext())
    {
        if (invite->expireTime.GetSeconds()<RealTimer.GetSeconds())
        {
            if (chat->inviteCB)
                chat->inviteCB(invite->player,invite->gameIdent,LobbyChatN::REASON_INVITE_TIMEOUT,chat->inviteCBContext);
            Invite* previous=invite->GetPrev();
            invite->Remove();
            delete invite;
            invite=previous;
        }
    }
    for (Invite* invite=received.GetHead();invite!=received.EndOfList();invite=invite->GetNext())
    {
        if (invite->expireTime.GetSeconds()<RealTimer.GetSeconds())
        {
            Invite* previous=invite->GetPrev();

            char name[16+1];
            bSafeStrCpy(name,invite->player,sizeof(name));
            const int game=invite->gameIdent;
            if (chat->RespondToInvite_HaveMutex(invite->player,game,LobbyChatN::RESPONSE_DECLINE)<0)
            {
                invite->Remove();
                delete invite;
            }
            if (chat->inviteCB)
                chat->inviteCB(name,game,LobbyChatN::REASON_INVITE_TIMEOUT,chat->inviteCBContext);
            invite=previous;
        }
    }
    const int result=sent.GetHead()==sent.EndOfList() && received.GetHead()==received.EndOfList() ? -1 : 0;
    lobbyMutex.Unlock(0);
    return result;
}

int LobbyChat::CancelInvite(const char* toPlayer)
{
    if (toPlayer && *toPlayer)
    {
        lobbyMutex.Lock(0);
        Invite* invite=sentInvites.GetHead();
        for (;invite!=sentInvites.EndOfList();invite=invite->GetNext())
        {
            if (!bStrICmp(toPlayer,invite->player))
            {
                invite->Remove();
                break;
            }
        }
        if (invite==sentInvites.EndOfList())
        {
            lobbyMutex.Unlock(0);
            return 0;
        }
        int result=SendCancelInvite(invite);
        delete invite;
        lobbyMutex.Unlock(0);
        return result;
    }
    return -20;
}

#include "LobbyGames.hpp"
#include "LobbyGameSessions.hpp"
#include "../frontend/database/FEDatabase.hpp"

Invite::Invite(const char* name,const LobbyApiPlayT* game,const LobbyApiUserSetT& session,float expireInSeconds)
    :gameIdent(session.iIdent),gameSettings(0)
{
    if (name) bStrNCpy(player,name,16);
    else player[0]=0;
    expireTime.SetTime(RealTimer.GetSeconds()+expireInSeconds);
    char settings[1024]={};
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    OnlineRaceParameters* race=online->GetRaceSettings();
    TagFieldSetNumber(settings,sizeof(settings),"GAMEID",session.iIdent);
    TagFieldSetString(settings,sizeof(settings),"GAMENAME",session.strName);
    TagFieldSetNumber(settings,sizeof(settings),"GAMEMODE",static_cast<int>(online->RaceMode));
    TagFieldSetNumber(settings,sizeof(settings),"RANKED",online->RankedGame);
    TagFieldSetNumber(settings,sizeof(settings),"NUMPLYS",session.iCount);
    TagFieldSetNumber(settings,sizeof(settings),"COLLON",online->CollisionDetection);
    TagFieldSetNumber(settings,sizeof(settings),"CCLASS",online->PerformanceMatching);
    TagFieldSetNumber(settings,sizeof(settings),"NOS",online->UseNOS);
    TagFieldSetNumber(settings,sizeof(settings),"NUMLAPS",race->NumLaps);
    TagFieldSetString(settings,sizeof(settings),"PASSWORD",online->Password);
    TagFieldSetNumber(settings,sizeof(settings),"PRIV",online->IsPrivateRoom);
    TagFieldSetNumber(settings,sizeof(settings),"EVHASH",static_cast<int>(race->EventHash));
    TagFieldSetNumber(settings,sizeof(settings),"TRKDIR",race->TrackDirection);
    gameSettings=new char[bStrLen(settings)+1];
    bStrCpy(gameSettings,settings);
}

int LobbyChat::SendChatMessage(const char* text,const char* to_persona,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    int command=-1;
    if (bStrLen(text)) {
        char fields[512]={};
        TagFieldSetString(fields,sizeof(fields),"TEXT",text);
        if (to_persona) TagFieldSetString(fields,sizeof(fields),"PRIV",to_persona);
        else TagFieldSetFlags(fields,sizeof(fields),"ATTR",LOBBY_CHAT_FLAG_PUBLIC_MESSAGE);
        command=LobbyCore::Instance().QueueCommand(NET_TAG_MESSAGE,fields,LobbyCore::DefaultCB,0,callback,context,false);
    }
    lobbyMutex.Unlock(0);
    return command;
}

#include "BuddyCore.hpp"
extern "C" {
    const char* TagFieldFind(const char* record,const char* name);
    unsigned int TagFieldGetFlags(const char* value,unsigned int defaultValue);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
    int TagFieldGetNumber(const char* value,int defaultValue);
    void LobbyApiDebug(LobbyApiRefT* lobbyRef,LobbyApiMsgT* lobbyMessage);
}
char* GetLocalizedString(unsigned int string_label);
BuddySettings EA_Messenger_GetBuddySettingsByName(const char* name);

Invite::Invite(const char* name,const char* gameDetails,float expireInSeconds)
    :gameIdent(TagFieldGetNumber(TagFieldFind(gameDetails,"GAMEID"),0)),gameSettings(0)
{
    if (name) bStrNCpy(player,name,16);
    else player[0]=0;
    expireTime.SetTime(RealTimer.GetSeconds()+expireInSeconds);
    gameSettings=new char[bStrLen(gameDetails)+1];
    bStrCpy(gameSettings,gameDetails);
}

int LobbyChat::Init()
{
    LobbyApiRefT* lobbyRef=LobbyCore::Instance().GetLobbyApiRef();
    if (!lobbyRef || LobbyApiGlobalCallback(lobbyRef,LOBBYAPI_CBTYPE_CHAT,GlobalChatCB,this)<0) {
        Reset();
        return -1;
    }
    return 0;
}

bool pcSessionHurryStart,pcSessionHurryStop;

void LobbyChat::GlobalChatCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    using namespace LobbyChatN;
    LobbyChat& chat=*static_cast<LobbyChat*>(context);
    char name[64]={},text[1024]={},line[2048]={};
    TagFieldGetString(TagFieldFind(message->pData,"N"),name,sizeof(name),"");
    if (name[0]=='T' && name[1]=='o' && name[2]==' ') { name[0]='-'; name[1]='>'; }
    const unsigned int flags=TagFieldGetFlags(TagFieldFind(message->pData,"F"),0);
    const char* value=TagFieldFind(message->pData,"T");
    if (flags&LOBBY_CHAT_FLAG_BROADCAST) {
        TagFieldGetString(value,text,sizeof(text),"");
        if (!name[0] || !text[0]) return;
        const int game=TagFieldGetNumber(TagFieldFind(text,"GAMEID"),0);
        if (chat.GetReceivedInvite(name,game)) return;
        if (LobbyGames::Instance().GetMyGame()) {
            chat.QueueInviteResponse(name,game,RESPONSE_DECLINE_PLAYER_IN_GAME);
            return;
        }
        if (chat.GetNumReceivedInvites()==5) {
            chat.QueueInviteResponse(name,game,RESPONSE_DECLINE_INVITE_LIST_FULL);
            return;
        }
        const bool first=chat.receivedInvites.IsEmpty() && chat.sentInvites.IsEmpty();
        Invite* invite=::new Invite(name,text,120.0f);
        if (!invite) return;
        chat.receivedInvites.AddTail(invite);
        if (first && NetworkCore::Instance().RegisterProcessingFunc(InviteTimeoutFunc,&chat)==-1) {
            invite->Remove();
            delete invite;
            return;
        }
        if (chat.inviteCB) chat.inviteCB(name,game,REASON_NEW_INVITE,chat.inviteCBContext);
        return;
    }
    if (flags&LOBBY_CHAT_FLAG_INVITE_RESPONSE_MASK) {
        if (!name[0]) return;
        const int game=TagFieldGetNumber(value,0);
        CBReason reason=REASON_INVALID;
        if (flags&LOBBY_CHAT_FLAG_CANCELLED) reason=REASON_CANCELLED_INVITE;
        else if (flags&LOBBY_CHAT_FLAG_ACCEPTED) reason=REASON_ACCEPTED_INVITE;
        else if (flags&LOBBY_CHAT_FLAG_DECLINED) reason=REASON_DECLINED_INVITE;
        else if (flags&LOBBY_CHAT_FLAG_BLOCKED) reason=REASON_DECLINED_INVITE_AND_BLOCKED;
        else if (flags&LOBBY_CHAT_FLAG_LIST_FULL) reason=REASON_DECLINE_INVITE_LIST_FULL;
        else if (flags&LOBBY_CHAT_FLAG_IN_GAME) reason=REASON_DECLINE_PLAYER_IN_GAME;
        bTList<Invite>& list=reason==REASON_CANCELLED_INVITE?chat.receivedInvites:chat.sentInvites;
        for (Invite* it=list.GetHead();it!=list.EndOfList();it=it->GetNext()) {
            if (it->gameIdent!=game || bStrCmp(it->player,name)) continue;
            it->Remove();
            delete it;
            if (chat.inviteCB) chat.inviteCB(name,game,reason,chat.inviteCBContext);
            break;
        }
        return;
    }
    if (flags&LOBBY_CHAT_FLAG_COUNTDOWN) {
        if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING) return;
        TagFieldGetString(value,text,sizeof(text),"");
        LobbyGameSessions& sessions=LobbyGameSessions::Instance();
        sessions.mHurryTimerStarted=TagFieldGetNumber(TagFieldFind(text,"PAUSE"),0)!=0;
        sessions.hostInactiveTimer=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(text,"TIME"),-1));
        int hurry=TagFieldGetNumber(TagFieldFind(text,"HURRY"),0);
        if (hurry==-1) pcSessionHurryStop=true;
        if (hurry==1) pcSessionHurryStart=true;
        return;
    }

    if (flags&LOBBY_CHAT_FLAG_GAME_CREATED) {
        if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
            LobbyGameSessions::Instance().mHurryTimerStopped=true;
        return;
    }
    TagFieldGetString(value,text,sizeof(text),"");
    if (BuddyCore::instance()->getApiRef()) {
        BuddySettings buddy=EA_Messenger_GetBuddySettingsByName(name);
        if (buddy.pBuddy && buddy.isBlocked) return;
    }
    bool whisper=false;
    if (message->kind==NET_TAG_PRIVATE) {
        whisper=true;
        if (!bStrNICmp(name,"-> ",3)) bSPrintf(line,"%s> %s",GetLocalizedString(FE_KEY_TEXT_CHAT_SENDER),text);
        else bSPrintf(line,"%s%s %s> %s",name,"",GetLocalizedString(FE_KEY_TEXT_CHAT_SENDER),text);
    } else if (message->kind==NET_TAG_CHAT) {
        if (message->code&LOBBY_CHAT_FLAG_CANCELLED) bSPrintf(line,"%s %s",name,text);
        else bSPrintf(line,"%s%s> %s",name,"",text);
    }
    if (!chat.IsServerStatusMessage(name,text) && *line && chat.userChatCB && chat.pChatWindow)
        chat.userChatCB(chat.pChatWindow,line,whisper,false,(message->code&LOBBY_CHAT_FLAG_USER_MESSAGE_ATTRIBUTE)!=0);
    LobbyApiDebug(pRef,message);
}
