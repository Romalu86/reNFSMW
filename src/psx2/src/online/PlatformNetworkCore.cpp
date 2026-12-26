#include "../../../indep/src/online/NetworkCore.hpp"

extern "C" int NetConnStartup(const char* parameters);
extern "C" int NetConnShutdown(unsigned int flags);
extern "C" void NetConnIdle();

bool PlatformNetworkCore::IsOnline() { return true; }
bool PlatformNetworkCore::Init()
{
    NetConnStartup("");
    NetConnIdle();
    return true;
}
void PlatformNetworkCore::Destroy() { NetConnShutdown(1); }
