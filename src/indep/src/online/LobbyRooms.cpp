#include "LobbyRooms.hpp"
#include "OnlineMutex.hpp"
#include "../../bware/inc/bware.hpp"
extern OnlineMutex lobbyMutex;
extern "C" int DispListShown(DispListRef* list);
extern "C" void* DispListIndex(DispListRef* list,int index);

LobbyRooms::LobbyRooms()
{
    roomList=0;
    roomUpdateCB=0;
    roomUpdateContext=0;
    currentRoomName[0]=0;
}

CreateRoomParamsT::CreateRoomParamsT(char* room_name,bool fail_if_exists,char* room_password,unsigned int room_capacity,unsigned int room_flags)
{
    failIfExists=fail_if_exists;
    capacity=room_capacity;
    flags=room_flags;
    bStrNCpy(name,room_name?room_name:"",35);
    bStrNCpy(password,room_password?room_password:"",19);
}

void LobbyRooms::SetRoomUpdateCB(void (*callback)(void*),void* context)
{
    lobbyMutex.Lock(0);
    roomUpdateCB=callback;
    roomUpdateContext=context;
    lobbyMutex.Unlock(0);
}

int LobbyRooms::GetNumRooms()
{
    lobbyMutex.Lock(0);
    const int count=roomList?DispListShown(roomList):0;
    lobbyMutex.Unlock(0);
    return count;
}

LobbyApiRoomT* LobbyRooms::GetRoom(int index)
{
    lobbyMutex.Lock(0);
    LobbyApiRoomT* room=roomList?static_cast<LobbyApiRoomT*>(DispListIndex(roomList,index)):0;
    lobbyMutex.Unlock(0);
    return room;
}

const char* LobbyRooms::MyRoomName()
{
    lobbyMutex.Lock(0);
    const char* name=currentRoomName[0]?currentRoomName:0;
    lobbyMutex.Unlock(0);
    return name;
}

void LobbyRooms::RoomsDispListCB(LobbyApiRefT* pRef ,LobbyApiMsgT* message ,void* context)
{
    LobbyRooms* rooms=static_cast<LobbyRooms*>(context);
    if(rooms->roomUpdateCB)rooms->roomUpdateCB(rooms->roomUpdateContext);
}

#include "LobbyCore.hpp"
extern "C" void LobbyApiListFree(LobbyApiRefT* lobby,int kind,DispListRef* list);
extern "C" DispListRef* LobbyApiListAlloc(LobbyApiRefT* lobby,int kind,
    void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);

LobbyRooms& LobbyRooms::Instance()
{
    static LobbyRooms instance;
    return instance;
}

void LobbyRooms::Reset()
{
    if(LobbyCore::Instance().GetLobbyApiRef() && roomList) {
        LobbyApiListFree(LobbyCore::Instance().pLobbyRef,0,roomList);
        roomList=0;
    }
    roomUpdateCB=0;
    roomUpdateContext=0;
    currentRoomName[0]=0;
}

LobbyRooms::~LobbyRooms()
{
    Reset();
}

int LobbyRooms::Init()
{
    if(!roomList) {
        if(!LobbyCore::Instance().GetLobbyApiRef())return -1;
        roomList=LobbyApiListAlloc(LobbyCore::Instance().pLobbyRef,0,
                                  &LobbyRooms::RoomsDispListCB,this);
        if(!roomList) {
            Reset();
            return -1;
        }
    }
    return 0;
}
