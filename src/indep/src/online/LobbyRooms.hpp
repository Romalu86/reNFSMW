#pragma once
struct DispListRef;
struct LobbyApiRoomT;
struct LobbyApiRefT;
struct LobbyApiMsgT;
struct CreateRoomParamsT {
    char name[36]; bool failIfExists; char password[20]; unsigned int capacity,flags;
    CreateRoomParamsT(char*,bool,char*,unsigned int,unsigned int);
};
class LobbyRooms {
    friend void ResetLobbySubsystems();
    friend class LobbyCore;
    DispListRef* roomList;
    void (*roomUpdateCB)(void*);
    void* roomUpdateContext;
    char currentRoomName[36];
    ~LobbyRooms();
    int Init();
    void Reset();
public:
    LobbyRooms();
    static LobbyRooms& Instance();
    void SetRoomUpdateCB(void (*)(void*),void*);
    int GetNumRooms();
    LobbyApiRoomT* GetRoom(int);
    const char* MyRoomName();
    static void RoomsDispListCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(LobbyRooms)==48,"Native singleton extent48 and original room-name36");
#endif
