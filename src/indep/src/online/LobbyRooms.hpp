#pragma once
struct DispListRef;
struct LobbyApiRoomT;
struct LobbyApiRefT;
struct LobbyApiMsgT;
struct CreateRoomParamsT {
    char name[36]; bool failIfExists; char password[20]; unsigned int capacity,flags;
    CreateRoomParamsT(char* room_name,bool fail_if_exists,char* room_password,unsigned int room_capacity,unsigned int room_flags);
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
    void SetRoomUpdateCB(void (*callback)(void*),void* context);
    int GetNumRooms();
    LobbyApiRoomT* GetRoom(int index);
    const char* MyRoomName();
    static void RoomsDispListCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
};
