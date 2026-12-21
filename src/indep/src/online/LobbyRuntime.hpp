#pragma once
#include <cstdint>
extern void* pcLocalServerModule;
extern std::uintptr_t pcLocalServerStartProcedure,pcLocalServerStopProcedure,pcLocalServerRunningProcedure;
bool StartLocalLobbyServer(const char* account);
