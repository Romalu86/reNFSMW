#pragma once
#include "../Identifiers/Network.hpp"
#include "../../bware/inc/bList.hpp"
struct NetGameLinkRefT;
struct NetGamePacketSyncT { unsigned int repl,echo; short late; };
struct NetGamePacketT {
    struct { int size; unsigned short len; unsigned char kind,pad; } head;
    union {
        struct { short count; } echo;
        struct { int ident,kind,size; unsigned char data[200]; } strm;
        unsigned char data[512];
    } body;
    struct { NetGamePacketSyncT sync; unsigned char kind; } tail;
};

struct DirtyAddrT { char strMachineAddr[64]; };
extern int OnlineIsServer;
class PlatformNetworkCore {
public:
    PlatformNetworkCore();
    virtual ~PlatformNetworkCore() {}
    bool IsOnline();
protected:
    bool Init();
    void Destroy();
};
class NetworkCore : public PlatformNetworkCore {
public:
    static NetworkCore& Instance();
    unsigned int GetTime();
    bool IsNetworkThread() const;
    int Send(NetGameLinkRefT* pLinkRef,char* data,int num_bytes,bool is_reliable);
    void Flush(NetGameLinkRefT* const* pLinkRef,int numEntries);
    bool Recv(NetGameLinkRefT* pLinkRef,NetGamePacketT& sGamePacketInbound,bool& reliable);
    static unsigned int MyIPAddress();
    static char* MyIPAddressText();
    static DirtyAddrT& MyDirtyAddr();
    unsigned char GetNetworkVersionNumber();
    bool IsInitialized();
    int RegisterProcessingFunc(int (*func)(void*),void* context);
    void UnregisterProcessingFunc(int (*func)(void*),void* context);
    bool Init();
    int GetConnectionStatusPC();
    void SetConnectionFlagPC(unsigned char value);
    void SignalThread();
    static void DoNetworkProcessing();
    void Destroy();
private:
    void LobbyDisconnect();
    struct ProcFuncNode : public bTNode<ProcFuncNode> {
        int (*func)(void*);
        void* context;
    };
    bool networkIsInitialized;
    bTList<ProcFuncNode> procFuncList;
    unsigned char pcConnectionLost,pcConnectionActivity,pcConnectionFlag;
    NetworkCore();
    ~NetworkCore() ;
    static void NetworkTimerFunc();
    static int NetworkThreadFunc(void* param);
    friend class RichPresence;
    friend class ConnectionCore;
    static DirtyAddrT dirtyAddr;
    static unsigned int myIPAddress;
    static NetworkCore mInstance;
};
inline NetworkCore& NetworkCore::Instance() { return mInstance; }

inline PlatformNetworkCore::PlatformNetworkCore() {}

inline unsigned char NetworkCore::GetNetworkVersionNumber()
{
    return LOBBY_SESSION_NETWORK_VERSION;
}
