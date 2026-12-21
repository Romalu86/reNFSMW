#include "LobbyRuntime.hpp"
#include "../world/OnlineManager.hpp"
#include "../Misc/BuildRegion.hpp"
#include <windows.h>
void* pcLocalServerModule;
std::uintptr_t pcLocalServerStartProcedure,pcLocalServerStopProcedure,pcLocalServerRunningProcedure;

bool StartLocalLobbyServer(const char* account)
{
    if(!pcLocalServerModule)
    {
        HMODULE module=LoadLibraryA("server");
        pcLocalServerModule=module;
        if(!module) return false;
        pcLocalServerStartProcedure=reinterpret_cast<std::uintptr_t>(GetProcAddress(module,"StartServer"));
        pcLocalServerStopProcedure=reinterpret_cast<std::uintptr_t>(GetProcAddress(module,"StopServer"));
        pcLocalServerRunningProcedure=reinterpret_cast<std::uintptr_t>(GetProcAddress(module,"IsServerRunning"));
        if(!pcLocalServerStartProcedure || !pcLocalServerStopProcedure || !pcLocalServerRunningProcedure)
        {
            TheOnlineManager.StopLocalLobbyServer();
            return false;
        }
    }
    typedef bool (__cdecl*IsServerRunning)();
    if(reinterpret_cast<IsServerRunning>(pcLocalServerRunningProcedure)()) return true;
    typedef bool (__cdecl*StartServer)(const char*,int,int,int);
    return reinterpret_cast<StartServer>(pcLocalServerStartProcedure)(account,
        PcIsNonAmericanBuildRegion()?1:0,0,0);
}
