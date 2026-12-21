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
        LobbyCommand(int,const char*,bool,void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*,void (*)(LobbyApiMsgT*,void*),void*);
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
    void FinishCommand(LobbyApiMsgT*,bool);
    void AbortCurrentCommand();
    void AbortAllCommands_HaveMutex();
    void Reset();
    void SetAsyncServerMessages_HaveMutex();
    int SendSavedRaceResults(void (*)(LobbyApiMsgT*,void*),void*);
    int RegisterGlobalCallback(LobbyApiCBTypeE,void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*);
    void UnregisterGlobalCallback(LobbyApiCBTypeE,void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*);
    // PC 0079B780 and 0079C410 both remove an EVNT handler in the caller.
    __forceinline void UnregisterEventCallback(void (*func)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context)
    {
        GlobalCB* const end=globalCBList[LOBBYAPI_CBTYPE_EVNT].EndOfList();
        // Keep the EVNT list selection before the first read of its callback links.
        _ReadWriteBarrier();
        for (GlobalCB* cb=globalCBList[LOBBYAPI_CBTYPE_EVNT].GetHead();cb!=end;cb=cb->GetNext()) {
            if (cb->cbFunc==func && cb->context==context) {
                cb->Remove();
                ::delete cb;
                return;
            }
        }
    }
    static void GlobalConnStatusCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void RankCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    int FindCommandID(int,void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*,void (*)(LobbyApiMsgT*,void*),void*);
    LobbyCommand* FindCommandByID(int);
    static void LobbyPrintf(void*,const char*);
    static void GlobalResponseCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void GlobalEventCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
public:
    int Init();
    int InitSubsystems();
    void SetAsyncServerMessages();
    ~LobbyCore();
    static LobbyCore& Instance();
    void Resume(bool);
    bool IsSuspended();
    void Suspend();
    void DoProcessing();
    int QueueCommand(int,const char*,void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*,void (*)(LobbyApiMsgT*,void*),void*,bool);
    void AbortCommand(int);
    void AbortGroup(int);
    void AbortAllCommands();
    void AbortCommand(void (*)(LobbyApiMsgT*, void*), bool);
    static void DefaultCB(LobbyApiRefT*,LobbyApiMsgT*,void*);

    void SaveRaceResults(const char*);
    LobbyApiServerStatT* GetServerStats();
    void SetDisconnectCallback(void (*)(LobbyCoreN::OnlineDisconnectReason,LobbyApiMsgT*,void*),void*);
    const char* GetServerConfig();
    LobbyApiRefT* GetLobbyApiRef();
};
static_assert(sizeof(LobbyCore)==116,"PC packed bool fields and original typed lists");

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
        // The callback can change currentCommand; reload the member for deletion.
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
