#pragma once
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
static_assert(sizeof(NetGamePacketT)==536,"Original packet storage");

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
    int Send(NetGameLinkRefT*,char*,int,bool);
    void Flush(NetGameLinkRefT* const*,int);
    bool Recv(NetGameLinkRefT*,NetGamePacketT&,bool&);
    static unsigned int MyIPAddress();
    static char* MyIPAddressText();
    static DirtyAddrT& MyDirtyAddr();
    unsigned char GetNetworkVersionNumber();
    bool IsInitialized();
    int RegisterProcessingFunc(int (*)(void*),void*);
    void UnregisterProcessingFunc(int (*)(void*),void*);
    bool Init();
    int GetConnectionStatusPC();
    void SetConnectionFlagPC(unsigned char);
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
    static int NetworkThreadFunc(void*);
    friend class RichPresence;
    static unsigned int myIPAddress;
    static NetworkCore mInstance;
};
inline NetworkCore& NetworkCore::Instance() { return mInstance; }

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(NetworkCore)==20,"Native singleton ctor and adjacent mutex establish20 bytes");
#endif

inline PlatformNetworkCore::PlatformNetworkCore() {}

inline unsigned char NetworkCore::GetNetworkVersionNumber()
{
    return 0x14;
}
