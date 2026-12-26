#pragma once
#include "../../../indep/src/online/BuddyCore.hpp"
#include "../../../indep/src/online/ConnectionCore.hpp"
#include "../../../indep/src/online/LobbyCore.hpp"
#include "../../../indep/src/online/LobbyLogin.hpp"
#include "../../../indep/src/online/WebOffer.hpp"
#include "../../../indep/src/online/LobbyGameSessions.hpp"
struct Utf8EncodeTblT { unsigned short uCodeTbl[256]; };
struct Utf8TransTblT { unsigned int uRangeBegin,uRangeEnd; unsigned char* pCodeTbl; };
struct BuddyApiMsgT;
struct HostentT;
struct ProtoAriesRefT;
struct LobbyHashTable;
struct BuddyRosterT;
struct BuddyApiRefT;
struct BuddyApiUserT { char name[17],domain[5],product[17]; };
typedef void (*BuddyResponseCallback)(BuddyApiRefT*,BuddyApiMsgT*,void*);

struct BuddyTransaction
{
    int type,id;
    unsigned int deadline;
    void* context;
    BuddyResponseCallback callback;
};

struct BuddyApiRefT
{
    void* (*allocate)(int);
    void (*release)(void*);
    HostentT* lookup;
    ProtoAriesRefT* transport;
    int status;
    unsigned int deadline;
    int port;
    unsigned int serial;
    int allowDots;
    char server[128];
    int timeout;
    char authentication[128],resource[128];
    int reconnect;
    unsigned int randomSeed,productToken;
    struct RosterState
    {
        char samePresence[256],otherPresence[256],extraPresence[128],presence[128];
        int joinable,noText,extraFlags;
        unsigned int sendPresenceAt;
        int show;
        char productName[64];
        int languageCount;
        unsigned short languages[4];
        char product[64],version[64],login[256],localResource[16],forwardAddress[512];
        unsigned int forwarding;
        LobbyHashTable* hash;
        DispListRef* roster;
        void* messageContext;
        BuddyResponseCallback messageCallback;
        void* rosterContext;
        BuddyResponseCallback rosterCallback;
        int remaining;
        void* connectContext;
        BuddyResponseCallback connectCallback;
        void (*deleted)(BuddyApiRefT*,BuddyRosterT*,void*);
        void* deleteContext;
        void (*changed)(BuddyApiRefT*,BuddyRosterT*,int,int,void*);
        void* changeContext;
        char pendingInvite[20];
        BuddyTransaction operations[9];
        void* debugContext;
        void (*debug)(void*,const char*);
        int searchRemaining;
        BuddyApiUserT users[21];
        int rosterReady;
        char title[100],lastPresence[512],gameString[17];
    };
    enum { RosterStateOffset = 0x1D4 };
    __forceinline RosterState& Roster()
    {
        return *reinterpret_cast<RosterState*>(reinterpret_cast<unsigned char*>(this)+RosterStateOffset);
    }
    __forceinline const RosterState& Roster() const
    {
        return *reinterpret_cast<const RosterState*>(reinterpret_cast<const unsigned char*>(this)+RosterStateOffset);
    }

};
extern "C" int Utf8StrLen(const char* string);
extern "C" int Utf8DecodeToUCS2(unsigned short* destination, int length, const char* source);
extern "C" int DirtyAddrFromHostAddr(DirtyAddrT* destination,const void* source);
extern "C" int LobbyApiDisconnect(LobbyApiRefT* lobby,int code);
extern "C" int HLBListAnswerGameInvite(HLBApiRefT* api,const char* name,int response, void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" const char* TagFieldFind(const char* record,const char* name);
extern "C" int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
extern "C" int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
extern "C" int HLBMsgListGetUnreadCount(HLBBudT* buddy);
extern "C" int Utf8EncodeFrom8Bit(char* destination,int length,const char* source,const Utf8EncodeTblT* table);
extern "C" int Utf8TranslateTo8Bit(char* destination,int length,const char* source,char replacement,const Utf8TransTblT* tables);
extern "C" int HLBListSendMsgToGroup(HLBApiRefT* api,int messageType,const char* text,int clearGroup,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListSendChatMsg(HLBApiRefT* api,const char* name,const char* text,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" BuddyApiMsgT* HLBMsgListGetFirstUnreadMsg(HLBBudT* buddy,int start,int markRead);
extern "C" int HLBListClearGroup(HLBApiRefT* api);
extern "C" int HLBListSort(HLBApiRefT* api);
extern "C" int HLBApiFindUsers(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListAddToGroup(HLBApiRefT* api,const char* name);
extern "C" int HLBListRemoveFromGroup(HLBApiRefT* api,const char* name);
extern "C" BuddyApiUserT* HLBApiUserFound(HLBApiRefT* api,int index);
extern "C" char* HLBBudGetTitle(HLBBudT* buddy);
extern "C" int TagFieldGetNumber(const char* value,int defaultValue);
extern "C" int HLBListInviteBuddy(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListUnFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
extern "C" int HLBListAnswerInvite(HLBApiRefT* api,const char* name,int response,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" void HLBApiUpdate(HLBApiRefT* api);
extern "C" void HLBApiCancelOp(HLBApiRefT* api);
extern "C" HLBBudT* HLBListGetBuddyByIndex(HLBApiRefT* api,int index);
extern "C" HLBBudT* HLBListGetBuddyByName(HLBApiRefT* api,const char* name);
extern "C" int HLBListGetBuddyCount(HLBApiRefT* api);
extern "C" int HLBBudIsRealBuddy(HLBBudT* buddy);
extern "C" int HLBBudIsBlocked(HLBBudT* buddy);
extern "C" int HLBBudIsTemporary(HLBBudT* buddy);
extern "C" int HLBBudIsWannaBeMyBuddy(HLBBudT* buddy);
extern "C" int HLBBudIsIWannaBeHisBuddy(HLBBudT* buddy);
extern "C" int HLBBudTempBuddyIs(HLBBudT* buddy,int flags);
extern "C" int HLBApiPresenceSend(HLBApiRefT* api,HLBStatE presence,int extra,const char* text,int flags);
extern "C" int TagFieldSetNumber(char* record,int length,const char* name,int value);
extern "C" int TagFieldSetString(char* record,int length,const char* name,const char* value);
extern "C" unsigned int HLBBudGetGameInviteFlags(HLBBudT* buddy);
extern "C" const char* HLBBudGetName(HLBBudT* buddy);
extern "C" int HLBApiRegisterBuddyChangeCallback(HLBApiRefT* api, void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBApiRegisterConnectCallback(HLBApiRefT* api, void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBApiRegisterGameInviteCallback(HLBApiRefT* api, void (*callback)(HLBApiRefT*,HLBBudT*,int,void*),void* context);
extern "C" void HLBApiDisconnect(HLBApiRefT* api);
extern "C" void HLBApiDestroy(HLBApiRefT* api);
extern "C" void LobbyChalDeclineChallenge(LobbyChalRefT* challenge,int reason);
extern "C" void LobbyChalDestroy(LobbyChalRefT* challenge);
extern "C" void ConnApiRemoveClient(struct ConnApiRefT* connections,const char* name,int index);
extern "C" void ConnApiAddClient(ConnApiRefT* connections,const ConnApiUserInfoT* user);
extern "C" const ConnApiClientListT* ConnApiGetClientList(ConnApiRefT* connections);
extern "C" void ConnApiDisconnect(ConnApiRefT* connections);
extern "C" void ConnApiDestroy(ConnApiRefT* connections);
extern "C" void NetConnIdle();
extern "C" ConnApiRefT* ConnApiCreate(const char* application,int port,int maximumClients, void (*callback)(ConnApiRefT*,ConnApiCbInfoT*,void*),void* context);
extern "C" int ConnApiControl(ConnApiRefT* connections,int selector,int value,int secondaryValue,void* pointer);
extern "C" void ConnApiOnline(ConnApiRefT* connections,const char* name,const DirtyAddrT* address);
extern "C" void ConnApiHost(ConnApiRefT* connections,const ConnApiUserInfoT* users,int count,int sessionId);
extern "C" void ConnApiConnect(ConnApiRefT* connections,const ConnApiUserInfoT* users,int count,int sessionId);
extern "C" int ConnApiStatus2(ConnApiRefT* connections,int selector,void* output,int capacity);
extern "C" int TagFieldSetFlags(char* record,int length,const char* name,unsigned int flags);
extern "C" int LobbyApiGlobalCallback(LobbyApiRefT* lobby,int type, void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
extern "C" void* LobbyApiInfoPtr(LobbyApiRefT* lobby,int kind);
extern "C" void LobbyApiDebug(LobbyApiRefT* lobbyRef,LobbyApiMsgT* lobbyMessage);
extern "C" void LobbyApiUpdate(LobbyApiRefT* lobby);
extern "C" int LobbyApiRequestCB(LobbyApiRefT* lobby,int kind,char* parameters, void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
extern "C" int LobbyApiCancelCB(LobbyApiRefT* lobby,int id);
extern "C" int LobbyApiClearCallback(LobbyApiRefT* lobby,int id);
extern "C" void LobbyApiDestroy(LobbyApiRefT* lobby);
extern "C" void PingManagerDestroy(LobbyPingManagerRefT* manager);
extern "C" int DispListCount(DispListRef* list);
extern "C" void* DispListIndex(DispListRef* list,int index);
extern "C" void* DispListGet(DispListRef* displayList,void* handle);
extern "C" void DispListSort(DispListRef* list,void* context,int argument,int (*compare)(void*,int,void*,void*));
extern "C" void DispListFilt(DispListRef* list,void* context,int argument,int (*filter)(void*,int,void*));
extern "C" int DispListChange(DispListRef* list,int changed);
extern "C" int DispListOrder(DispListRef* list);
extern "C" DispListRef* LobbyApiListAlloc(LobbyApiRefT* lobby,int kind, void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
extern "C" void LobbyApiListFree(LobbyApiRefT* lobby,int kind,DispListRef* list);
extern "C" void* LobbyApiListFindByName(LobbyApiRefT* lobby,int kind,const char* name);
extern "C" int TagFieldGetStructure(const char* value,void* destination,int byteCount,const char* pattern);
extern "C" int TagFieldPrintf(char* record,int length,const char* format,...);
extern "C" int LobbyApiInfo(LobbyApiRefT* lobby,int kind);
extern "C" int PingManagerPingAddress(LobbyPingManagerRefT* manager,DirtyAddrT* address, void (*callback)(DirtyAddrT*,unsigned int,void*),void* context);
extern "C" void LobbyApiExtractUserSet(LobbyApiUserSetT* set,const char* record);
extern "C" void LobbyApiExtractPlayRecord(LobbyApiPlayT* game,const char* record);
extern "C" LobbyLoginRefT* LobbyLoginCreate(const LobbyApiRefT* lobby,const LobbyLoginAlertT* alerts);
extern "C" void LobbyLoginDestroy(LobbyLoginRefT* login);
extern "C" int LobbyLoginAbort(LobbyLoginRefT* login,LobbyLoginContextE context);
extern "C" void LobbyLoginAutomaticCB(LobbyLoginRefT* login,LobbyLoginNameListT* names,int automatic,void (*callback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void* context);
extern "C" void LobbyLoginSetContextCB(LobbyLoginRefT* login,LobbyLoginContextE context,void (*callback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void* callbackData);
extern "C" int LobbyLoginSubmitCB(LobbyLoginRefT* login,LobbyLoginContextE context,char* parameters,void (*callback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void* callbackData);
extern "C" LobbyLoginContextE LobbyLoginGetContext(LobbyLoginRefT* login);
extern "C" LobbyLoginStatusE LobbyLoginGetStatus(LobbyLoginRefT* login,LobbyLoginContextE context);
extern "C" LobbyApiMsgT* LobbyLoginGetLastResponse(LobbyLoginRefT* login,LobbyApiMsgT* response);
extern "C" LobbyLoginNameListT* LobbyLoginGetNameList(LobbyLoginRefT* login,int type);
extern "C" LobbyLoginAlertT* LobbyLoginAlert(LobbyLoginRefT* login,LobbyLoginContextE context);
extern "C" LobbyLoginAlertE LobbyLoginGetAlertEnum(LobbyLoginRefT* login,LobbyLoginAlertT* alert);
extern "C" int DispListShown(DispListRef* list);
extern "C" int TagFieldSetStructure(char* record,int length,const char* name,const void* source,int byteCount,const char* pattern);
extern "C" int TagFieldDelete(char* record,const char* name);
extern "C" int NetGameLinkSend(NetGameLinkRefT* link,NetGamePacketT* packets,int count);
extern "C" int NetGameLinkRecv(NetGameLinkRefT* link,NetGamePacketT* packets,int capacity);
extern "C" char* SocketInAddrGetText(unsigned int address);
extern "C" int NetConnStatus(int kind,void* buffer,int bufferSize);
extern "C" WebOfferT* WebOfferCreate(unsigned int scriptSize);
extern "C" int WebOfferDestroy(WebOfferT* offer);
extern "C" void WebOfferSetup(WebOfferT* offer,const WebOfferSetupT* setup);
extern "C" void WebOfferExecute(WebOfferT* webOfferT,const char* script);
extern "C" WebOfferCommandT* WebOfferCommand(WebOfferT* offer);
extern "C" void WebOfferGetAlert(WebOfferT* offer,WebOfferAlertT* data);
extern "C" void WebOfferGetPromo(WebOfferT* offer,WebOfferPromoT* data);
extern "C" void WebOfferGetCredit(WebOfferT* offer,WebOfferCreditT* data);
extern "C" void WebOfferGetBusy(WebOfferT* offer,WebOfferBusyT* data);
extern "C" const char* WebOfferGetNews(WebOfferT* offer,WebOfferNewsT* data);
extern "C" void WebOfferHttp(WebOfferT* offer);
extern "C" void WebOfferAction(WebOfferT* offer,int action);
extern "C" void WebOfferSetPromo(WebOfferT* offer,const WebOfferPromoT* data);
extern "C" void WebOfferSetCredit(WebOfferT* offer,const WebOfferCreditT* data);
extern "C" int WebOfferHttpComplete(WebOfferT* offer);
extern "C" int WebOfferResultData(WebOfferT* offer,char* result,int capacity);
extern "C" int NetConnStartup(const char* parameters);
extern "C" int NetConnShutdown(unsigned int flags);

namespace NetworkText {
unsigned int DecodeCharacter(const char* source,unsigned short& code);
}

extern "C" int TagFieldSetAddress(char* record,int length,const char* name,unsigned int address);
extern "C" unsigned int TagFieldGetAddress(const char* value,unsigned int defaultValue);
extern "C" int TagFieldSetToken(char* record,int length,const char* name,unsigned int token);
extern "C" unsigned int TagFieldGetToken(const char* value,unsigned int defaultValue);
extern "C" unsigned int TagFieldGetFlags(const char* value,unsigned int defaultValue);
extern "C" int TagFieldSetEpoch(char* record,int length,const char* name,unsigned int seconds);
extern "C" float TagFieldGetFloat(const char* value,float defaultValue);
extern "C" int TagFieldSetRaw(char* record,int length,const char* name,const char* value);
extern "C" int TagFieldSetBinary(char* record,int length,const char* name,const void* source,int byteCount);
extern "C" int TagFieldGetBinary(const char* value,void* destination,int length);

extern "C" void* NetAlloc(int iSize);
extern "C" void NetFree(void* pMem);
extern "C" DispListRef* DispListCreate(int initialSize,int expansionIncrement,int expansionPercentage);
extern "C" void DispListDestroy(DispListRef* list);
extern "C" void* DispListAdd(DispListRef* list,void* data);
extern "C" void DispListSet(DispListRef* list,void* handle,void* data);
extern "C" void* DispListDelByIndex(DispListRef* list,int index);
extern "C" void* DispListDel(DispListRef* list,void* handle);
extern "C" int DispListDirty(DispListRef* list,int dirty);
extern "C" void DispListDataSet(DispListRef* list,void* data);
extern "C" void* DispListDataGet(DispListRef* list);
extern "C" void LobbyMSort(void* context,void* objects,int count,int width,int (*compare)(void*,const void*,const void*));

extern "C" int NetConnConnect(const void* configuration,const char* options,int data);
extern "C" int NetConnIdleAdd(void (*function)(void*,unsigned int),void* context);
extern "C" int NetConnIdleDel(void (*function)(void*,unsigned int),void* context);
extern "C" void NetConnIdleProcs();
extern "C" void NetConnIdleShutdown();
extern "C" int DirtyAddrToHostAddr(void* destination,int length,const DirtyAddrT* source);
extern "C" unsigned int SocketHtonl(unsigned int value);
extern "C" unsigned int SocketNtohl(unsigned int value);

extern "C" void* LobbyAlloc(int iSize);
extern "C" void LobbyFree(void* pMem);
extern "C" unsigned int SocketInTextGetAddr(const char* text);

struct CommRef;
extern "C" NetGameLinkRefT* NetGameLinkCreate(CommRef* transport,int ownsTransport,int receiveCapacity);
extern "C" void NetGameLinkDestroy(NetGameLinkRefT* link);
extern "C" void NetGameLinkCallback(NetGameLinkRefT* link,void* context,void (*callback)(void*,int));
extern "C" int NetGameLinkControl(NetGameLinkRefT* link,int selector,int value);

extern "C" int TagFieldSetFloat(char* record,int length,const char* name,float value);

extern "C" NetGameUtilRefT* NetGameUtilCreate();
extern "C" void NetGameUtilDestroy(NetGameUtilRefT* utility);
extern "C" void NetGameUtilControl(NetGameUtilRefT* utility,int selector,int value);
extern "C" int NetGameUtilConnect(NetGameUtilRefT* utility,int flags,const char* endpoint);
extern "C" CommRef* NetGameUtilComplete(NetGameUtilRefT* utility);
extern "C" int NetGameUtilStatus(NetGameUtilRefT* utility,int selector);
extern "C" int NetGameUtilAdvert2(NetGameUtilRefT* utility,const char* kind,const char* name,const char* note);
extern "C" unsigned int NetGameUtilFind(NetGameUtilRefT* utility,const char* kind,const char* name);
extern "C" int NetGameUtilQuery(NetGameUtilRefT* utility,const char* kind,char* output,int capacity);

typedef void (*LobbyChalCallbackT)(LobbyChalRefT*,LobbyApiMsgT*,void*);
struct LobbyChalRefT
{
    LobbyApiRefT* lobby;
    int type;
    int chatSlot,eventSlot,idleSlot,request;
    unsigned int timeout,deadline;
    LobbyChalCallbackT callback;
    void* context;
    enum State { Idle,Sent,Received,Matched,Playing } state;
    char peer[16],persona[16],options[128];
};
