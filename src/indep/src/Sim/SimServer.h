#pragma once
#include "SimConn.h"
#include "../interfaces/IServiceable.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>

namespace Sim {

enum ConnStatus
{
    CONNSTATUS_INVALID = -1,
    CONNSTATUS_CONNECTING = 0,
    CONNSTATUS_READY = 1,
    CONNSTATUS_OTHER = 4
};

struct ConnectionData
{
    IServiceable* client;
    Packet* pkt;
    UCrc32 server;
};

typedef UTL::COM::Factory<Packet*, int, UCrc32> ConnDirect;

// Original bases and named members. PC legacy empty-base layout places mClient
// at +8 and mClosed at +C.
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
class Connection : public UTL::Collections::Countable<Connection>
{
    // Preserve the factory subobject at its PC location under GNU empty-base optimization.
    struct ConnectionFactory : UTL::COM::Factory<const ConnectionData&, Connection, UCrc32> {} mFactory;
public:
    typedef ConnectionFactory::Prototype Prototype;
    static const auto& CreateInstance = ConnectionFactory::CreateInstance;
#else
class Connection : public UTL::COM::Factory<const ConnectionData&, Connection, UCrc32>,
                   public UTL::Collections::Countable<Connection>
{
public:
#endif
    static void* operator new(std::size_t size) noexcept
    {
        return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
    }
    static void operator delete(void* memory, std::size_t size) noexcept
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
    }
    static void* operator new(std::size_t size, void* memory);
    static void operator delete(void* memory, void* placement);
    static void* operator new(std::size_t size, const char* name);
    static void operator delete(void* memory, const char* name);
    static void operator delete(void* memory, std::size_t size, const char* name);
    void Close();
    ConnStatus DoStatusCheck();
protected:
    explicit Connection(const ConnectionData& data);
    virtual ~Connection();
    virtual void OnClose() = 0;
    virtual ConnStatus OnStatusCheck() = 0;
    bool Service(Packet* packet);
private:
    friend class Object;
    IServiceable* mClient;
    bool mClosed;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(Connection)==16, "PC connection base extent");
#endif

HSIMSERVICE OpenService(UCrc32 server, IServiceable* client, Packet* packet);
void SendService(UCrc32 server, Packet* packet);
ConnStatus CheckService(HSIMSERVICE service);
void CloseService(HSIMSERVICE service);
}
