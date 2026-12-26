#pragma once
#include "onlineplayer.hpp"
class OnlinePlayerMgr {
    friend class Server;
    static OnlinePlayer m_OnlinePlayer[3];
    static int m_numPlayers;
public:
    static void Init();
    static void Close();
    static OnlinePlayer* AddOnlinePlayer(int client_id);
    static void RemoveOnlinePlayer(int client_id);
    static OnlinePlayer* GetOnlinePlayer(int index);
    static OnlinePlayer* FindPlayerWithClientId(int client_id);
    static OnlinePlayer* FindPlayerWithDriverNumber(int driver_number);
};

__forceinline OnlinePlayer* OnlinePlayerMgr::GetOnlinePlayer(int index)
{ OnlinePlayer* player=0; if (m_OnlinePlayer[index].m_clientId != -1) player=&m_OnlinePlayer[index]; return player; }

__forceinline OnlinePlayer* OnlinePlayerMgr::FindPlayerWithClientId(int client_id)
{
    OnlinePlayer* player=0;
    for(int i=0;i<3;++i) {
        OnlinePlayer* candidate=&m_OnlinePlayer[i];
        if(candidate->m_clientId==client_id) {
            player=candidate;
            break;
        }
    }
    return player;
}
