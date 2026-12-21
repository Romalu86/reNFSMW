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

void LobbyChat::SetChatCallback(void* window,void (*callback)(void*,char*,bool,bool,bool))
{
    pChatWindow=window;
    userChatCB=callback;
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
    return from && bStrCmp(from,"Server")==0;
}


extern "C" {
    int TagFieldSetString(char*,int,const char*,const char*);
    int TagFieldSetNumber(char*,int,const char*,int);
    int TagFieldSetFlags(char*,int,const char*,unsigned int);
    int LobbyApiGlobalCallback(LobbyApiRefT*,int,
        void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*);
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
    TagFieldSetFlags(buffer,96,"ATTR",0x1000a0);
    int command=LobbyCore::Instance().QueueCommand(0x6d657367,buffer,LobbyCore::DefaultCB,
                                                  0,0,0,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyChat::PublishSessionGameCreated()
{
    lobbyMutex.Lock(0);
    char buffer[32]={0};
    TagFieldSetString(buffer,32,"TEXT","42");
    TagFieldSetFlags(buffer,32,"ATTR",0x800a0);
    int command=LobbyCore::Instance().QueueCommand(0x6d657367,buffer,LobbyCore::DefaultCB,
                                                  0,0,0,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyChat::SendCancelInvite(const Invite* invite)
{
    char buffer[128]={0};
    TagFieldSetNumber(buffer,128,"TEXT",invite->gameIdent);
    TagFieldSetString(buffer,128,"PRIV",invite->player);
    TagFieldSetFlags(buffer,128,"ATTR",0x8010020);
    return LobbyCore::Instance().QueueCommand(0x6d657367,buffer,LobbyCore::DefaultCB,
                                             0,0,0,false);
}

int LobbyChat::QueueInviteResponse(const char* name,int gameIdent,LobbyChatN::InviteResponse response)
{
    if (!name || !*name || response<0 || response>5) return -20;
    unsigned int flags=0x10020;
    if (response==LobbyChatN::RESPONSE_ACCEPT) flags=0x10010020;
    else if (response==LobbyChatN::RESPONSE_DECLINE) flags=0x20010020;
    else if (response==LobbyChatN::RESPONSE_DECLINE_BLOCK) flags=0x40010020;
    else if (response==LobbyChatN::RESPONSE_DECLINE_INVITE_LIST_FULL) flags=0x10060;
    else if (response==LobbyChatN::RESPONSE_DECLINE_PLAYER_IN_GAME) flags=0x4010020;
    char buffer[128]={0};
    TagFieldSetNumber(buffer,128,"TEXT",gameIdent);
    TagFieldSetString(buffer,128,"PRIV",name);
    TagFieldSetFlags(buffer,128,"ATTR",flags);
    return LobbyCore::Instance().QueueCommand(0x6d657367,buffer,LobbyCore::DefaultCB,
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

int LobbyChat::RespondToInvite_HaveMutex(const char* name,int gameIdent,LobbyChatN::InviteResponse response)
{
    if (name && *name && response>=0 && response<=5)
    {
        Invite* invite=receivedInvites.GetHead();
        while (invite!=receivedInvites.EndOfList())
        {
            if (gameIdent==invite->gameIdent && !bStrCmp(name,invite->player)) break;
            invite=invite->GetNext();
        }
        if (invite==receivedInvites.EndOfList()) return -15;
        int command=QueueInviteResponse(name,gameIdent,response);
        if (command>0)
        {
            invite->Remove();
            delete invite;
        }
        return command;
    }
    return -20;
}

int LobbyChat::RespondToInvite(const char* name,int gameIdent,LobbyChatN::InviteResponse response)
{
    lobbyMutex.Lock(0);
    const int command=RespondToInvite_HaveMutex(name,gameIdent,response);
    lobbyMutex.Unlock(0);
    return command;
}

void LobbyChat::Reset()
{
    CancelAllInvites_HaveMutex();
    Invite* invite=receivedInvites.GetHead();
    while (invite!=receivedInvites.EndOfList())
    {
        lobbyMutex.Lock(0);
        int command=RespondToInvite_HaveMutex(invite->player,invite->gameIdent,LobbyChatN::RESPONSE_DECLINE);
        lobbyMutex.Unlock(0);
        if (command<0)
        {
            receivedInvites.RemoveHead();
            delete invite;
        }
        invite=receivedInvites.GetHead();
    }
    NetworkCore::Instance().UnregisterProcessingFunc(InviteTimeoutFunc,this);
    if (LobbyCore::Instance().GetLobbyApiRef())
        LobbyApiGlobalCallback(LobbyCore::Instance().GetLobbyApiRef(),1,0,0);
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
        if (RealTimer>invite->expireTime)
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
        if (RealTimer>invite->expireTime)
        {
            Invite* previous=invite->GetPrev();
            // A successful response removes the invite before notification.
            char name[sizeof(invite->player)];
            std::memcpy(name,invite->player,sizeof(name));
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

int LobbyChat::CancelInvite(const char* name)
{
    if (name && *name)
    {
        lobbyMutex.Lock(0);
        Invite* invite=sentInvites.GetHead();
        for (;invite!=sentInvites.EndOfList();invite=invite->GetNext())
        {
            if (!bStrICmp(name,invite->player))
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

Invite::Invite(const char* name,const LobbyApiPlayT*,const LobbyApiUserSetT& session,float timeout)
    :gameIdent(session.iIdent),gameSettings(0)
{
    if (name) bStrNCpy(player,name,16);
    else player[0]=0;
    expireTime.SetTime(RealTimer.GetSeconds()+timeout);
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

int LobbyChat::SendChatMessage(const char* text,const char* recipient,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    int command=-1;
    if (bStrLen(text)) {
        char fields[512]={};
        TagFieldSetString(fields,sizeof(fields),"TEXT",text);
        if (recipient) TagFieldSetString(fields,sizeof(fields),"PRIV",recipient);
        else TagFieldSetFlags(fields,sizeof(fields),"ATTR",0x80);
        command=LobbyCore::Instance().QueueCommand(0x6d657367,fields,LobbyCore::DefaultCB,0,callback,context,false);
    }
    lobbyMutex.Unlock(0);
    return command;
}

#include "BuddyCore.hpp"
extern "C" {
    const char* TagFieldFind(const char*,const char*);
    unsigned int TagFieldGetFlags(const char*,unsigned int);
    int TagFieldGetString(const char*,char*,int,const char*);
    int TagFieldGetNumber(const char*,int);
    void LobbyApiDebug(LobbyApiRefT*,LobbyApiMsgT*);
}
char* GetLocalizedString(unsigned int);
BuddySettings EA_Messenger_GetBuddySettingsByName(const char*);

Invite::Invite(const char* name,const char* settings,float timeout)
    :gameIdent(TagFieldGetNumber(TagFieldFind(settings,"GAMEID"),0)),gameSettings(0)
{
    if (name) bStrNCpy(player,name,16);
    else player[0]=0;
    expireTime.SetTime(RealTimer.GetSeconds()+timeout);
    gameSettings=new char[bStrLen(settings)+1];
    bStrCpy(gameSettings,settings);
}

int LobbyChat::Init()
{
    LobbyApiRefT* ref=LobbyCore::Instance().GetLobbyApiRef();
    if (!ref || LobbyApiGlobalCallback(ref,LOBBYAPI_CBTYPE_CHAT,GlobalChatCB,this)<0) {
        Reset();
        return -1;
    }
    return 0;
}

// PC 009B41C8/9. Temporary names for the two chat signals.
bool pcSessionHurryStart,pcSessionHurryStop;

// PC 0079E6E0, 0079DBD0, 00793670, 007936F0
void LobbyChat::GlobalChatCB(LobbyApiRefT* ref,LobbyApiMsgT* message,void* context)
{
    using namespace LobbyChatN;
    LobbyChat& chat=*static_cast<LobbyChat*>(context);
    char name[64]={},text[1024]={},line[2048]={};
    TagFieldGetString(TagFieldFind(message->pData,"N"),name,sizeof(name),"");
    if (name[0]=='T' && name[1]=='o' && name[2]==' ') { name[0]='-'; name[1]='>'; }
    const unsigned int flags=TagFieldGetFlags(TagFieldFind(message->pData,"F"),0);
    const char* value=TagFieldFind(message->pData,"T");
    if (flags&0x20000) {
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
    if (flags&0x7c000040u) {
        if (!name[0]) return;
        const int game=TagFieldGetNumber(value,0);
        CBReason reason=REASON_INVALID;
        if (flags&0x8000000) reason=REASON_CANCELLED_INVITE;
        else if (flags&0x10000000) reason=REASON_ACCEPTED_INVITE;
        else if (flags&0x20000000) reason=REASON_DECLINED_INVITE;
        else if (flags&0x40000000) reason=REASON_DECLINED_INVITE_AND_BLOCKED;
        else if (flags&0x40) reason=REASON_DECLINE_INVITE_LIST_FULL;
        else if (flags&0x4000000) reason=REASON_DECLINE_PLAYER_IN_GAME;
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
    if (flags&0x100000) {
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
    // PC 0079E96A. The host replies with the current countdown on its next update.
    if (flags&0x80000) {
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
    if (message->kind==0x70726976) {
        whisper=true;
        if (!bStrNICmp(name,"-> ",3)) bSPrintf(line,"%s> %s",GetLocalizedString(0xda2b33afu),text);
        else bSPrintf(line,"%s%s %s> %s",name,"",GetLocalizedString(0xda2b33afu),text);
    } else if (message->kind==0x63686174) {
        if (message->code&0x8000000) bSPrintf(line,"%s %s",name,text);
        else bSPrintf(line,"%s%s> %s",name,"",text);
    }
    if (!chat.IsServerStatusMessage(name,text) && *line && chat.userChatCB && chat.pChatWindow)
        chat.userChatCB(chat.pChatWindow,line,whisper,false,(message->code&0x200000)!=0);
    LobbyApiDebug(ref,message);
}
