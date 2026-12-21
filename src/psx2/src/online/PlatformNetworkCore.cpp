#include "../../../indep/src/online/NetworkCore.hpp"
// Original source owner is the supplied platform path. These are native PC
// bodies, with the PC external SDK contract; no PS2 platform logic is copied.
extern "C" int NetConnStartup(const char*);
extern "C" int NetConnShutdown(unsigned int);
extern "C" void NetConnIdle();

bool PlatformNetworkCore::IsOnline() { return true; }
bool PlatformNetworkCore::Init()
{
    NetConnStartup("");
    NetConnIdle();
    return true;
}
void PlatformNetworkCore::Destroy() { NetConnShutdown(1); }
