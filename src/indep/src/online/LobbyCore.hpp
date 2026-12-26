#pragma once
#include <new>
#include "../../bware/inc/bList.hpp"
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct LobbyApiRefT;
struct LobbyPingManagerRefT;
struct LobbyApiMsgT { int id,type,kind,code; const char* pData; void* pMisc; };
struct LobbyApiServerStatT {
    int iEnabled,iUpdate;
    unsigned int uUsersInLobby,uUsersInRooms,uUsersInGames,uGamesInProgress,uGamesCreated,uGamesCompleted;
};
enum LobbyApiCBTypeE { LOBBYAPI_CBTYPE_INVALID=-1, LOBBYAPI_CBTYPE_RESP=0, LOBBYAPI_CBTYPE_CHAT=1, LOBBYAPI_CBTYPE_DISP=2, LOBBYAPI_CBTYPE_CONN=3, LOBBYAPI_CBTYPE_EVNT=4, LOBBYAPI_CBTYPE_IDLE=5, LOBBYAPI_CBTYPE_TOTAL=6 };
namespace LobbyCoreN {
enum OnlineDisconnectReason { DISC_DISCONNECTED=0, DISC_SERVER_DOWN=1, DISC_IDLE_TIMEOUT=2, DISC_MAX_TIMEOUT=3, DISC_NEED_UPDATE=4 };
}
class LobbyCore {
    friend void ResetLobbySubsystems();
    friend class NetworkCore;
    friend class ConnectionCore;
    friend class LobbyGames;
    friend class LobbyRanks;
    friend class LobbyRooms;
    friend class LobbyGameSessions;
    friend class LobbyChat;
    friend class LobbyUsers;
    friend class LobbyAccount;
    struct GlobalCB : public bTNode<GlobalCB> {
        void (*cbFunc)(LobbyApiRefT*,LobbyApiMsgT*,void*);
        void* context;

    };
    struct LobbyCommand : public bTNode<LobbyCommand> {
        int kind;
        char* req;
        void (*lobbyCB)(LobbyApiRefT*,LobbyApiMsgT*,void*);
        void* lobbyContext;
        void (*commandCB)(LobbyApiMsgT*,void*);
        void* commandContext;
        int commandID,groupID,lobbyCallbackID;
        LobbyCommand(int kind,const char* req,bool commandGroup,void (*lobbyCB)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* lobbyContext,void (*commandCB)(LobbyApiMsgT*,void*),void* commandContext);
        ~LobbyCommand();
    };
    struct RaceResults {
        char auth[64];
        unsigned long when;
        char rept[16],name[4][16],results[1024];
        RaceResults();
        ~RaceResults();
        void Clear();
    };
    bTList<GlobalCB> globalCBList[LOBBYAPI_CBTYPE_TOTAL];
    bTList<LobbyCommand> lobbyCommandQueue;
    LobbyApiRefT* pLobbyRef;
    LobbyPingManagerRefT* pingManagerRef;
    LobbyCommand* currentCommand;
    static RaceResults raceResults;
    void (*disconnectCB)(LobbyCoreN::OnlineDisconnectReason,LobbyApiMsgT*,void*);
    void* disconnectContext;
    bool groupStarted,raceResultsAccepted,cheatResponseActive;
    char cheatResponse[33];
    bool sendCDKey,mIsSuspended;
    LobbyCore();
    void FinishCommand(LobbyApiMsgT* msg,bool doCallback);
    void AbortCurrentCommand();
    void AbortAllCommands_HaveMutex();
    void Reset();
    void SetAsyncServerMessages_HaveMutex();
    int SendSavedRaceResults(void (*callback)(LobbyApiMsgT*,void*),void* context);
    int RegisterGlobalCallback(LobbyApiCBTypeE type,void (*func)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
    void UnregisterGlobalCallback(LobbyApiCBTypeE type,void (*func)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);

    __forceinline void UnregisterEventCallback(void (*func)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context)
    {
        GlobalCB* const end=globalCBList[LOBBYAPI_CBTYPE_EVNT].EndOfList();

        _ReadWriteBarrier();
        for (GlobalCB* cb=globalCBList[LOBBYAPI_CBTYPE_EVNT].GetHead();cb!=end;cb=cb->GetNext()) {
            if (cb->cbFunc==func && cb->context==context) {
                cb->Remove();
                ::delete cb;
                return;
            }
        }
    }
    static void GlobalConnStatusCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void RankCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    int FindCommandID(int kind,void (*lobbyCallback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* lobbyContext,void (*commandCallback)(LobbyApiMsgT*,void*),void* commandContext);
    LobbyCommand* FindCommandByID(int commandID);
    static void LobbyPrintf(void* context,const char* text);
    static void GlobalResponseCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void GlobalEventCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
public:
    int Init();
    int InitSubsystems();
    void SetAsyncServerMessages();
    ~LobbyCore();
    static LobbyCore& Instance();
    void Resume(bool fullResume);
    bool IsSuspended();
    void Suspend();
    void DoProcessing();
    int QueueCommand(int kind,const char* req,void (*lobbyCB)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* lobbyContext,void (*commandCB)(LobbyApiMsgT*,void*),void* commandContext,bool makeNextCommand);
    void AbortCommand(int commandID);
    void AbortGroup(int commandID);
    void AbortAllCommands();
    void AbortCommand(void (*commandCB)(LobbyApiMsgT*, void*), bool abortAll);
    static void DefaultCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);

    void SaveRaceResults(const char* results);
    LobbyApiServerStatT* GetServerStats();
    void SetDisconnectCallback(void (*callback)(LobbyCoreN::OnlineDisconnectReason,LobbyApiMsgT*,void*),void* context);
    const char* GetServerConfig();
    LobbyApiRefT* GetLobbyApiRef();
};

__declspec(noinline) inline LobbyCore::LobbyCommand::~LobbyCommand()
{
    if (req) delete[] req;
}

inline bool LobbyCore::IsSuspended() { return mIsSuspended; }

inline LobbyApiRefT* LobbyCore::GetLobbyApiRef()
{
    return pLobbyRef;
}

inline int LobbyCore::FindCommandID(int kind,void (*lobbyCallback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* lobbyContext,void (*commandCallback)(LobbyApiMsgT*,void*),void* commandContext)
{
    LobbyCommand* command=currentCommand;
    if(command && kind==command->kind && (!lobbyCallback || lobbyCallback==command->lobbyCB) && (!lobbyContext || lobbyContext==command->lobbyContext) && (!commandCallback || commandCallback==command->commandCB) && (!commandContext || commandContext==command->commandContext))return command->commandID;
    command=lobbyCommandQueue.GetHead();
    LobbyCommand* end=lobbyCommandQueue.EndOfList();
    while(command!=end) {
        if(kind==command->kind && (!lobbyCallback || lobbyCallback==command->lobbyCB) && (!lobbyContext || lobbyContext==command->lobbyContext) && (!commandCallback || commandCallback==command->commandCB) && (!commandContext || commandContext==command->commandContext))return command->commandID;
        command=command->GetNext();
    }
    return -1;
}

inline void LobbyCore::FinishCommand(LobbyApiMsgT* msg,bool doCallback)
{
    if(currentCommand) {
        if(doCallback == true && currentCommand->commandCB)
            currentCommand->commandCB(msg,currentCommand->commandContext);

        delete currentCommand;
        currentCommand=0;
    }
}

inline void LobbyCore::DefaultCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    (void)pData;
    Instance().FinishCommand(pMsg,true);
}
