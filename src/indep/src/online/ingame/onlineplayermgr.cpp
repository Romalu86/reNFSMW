#include "onlineplayermgr.hpp"


void OnlinePlayerMgr::Init()
{
    m_OnlinePlayer[0].Reset();
    m_OnlinePlayer[1].Reset();
    m_OnlinePlayer[2].Reset();
}


void OnlinePlayerMgr::Close()
{
    m_OnlinePlayer[0].Reset();
    m_OnlinePlayer[1].Reset();
    m_OnlinePlayer[2].Reset();
    m_numPlayers=0;
}


OnlinePlayer* OnlinePlayerMgr::AddOnlinePlayer(int client_id)
{
    OnlinePlayer* p_player=0;
    for(int id=0;id<3;++id) {
        if(m_OnlinePlayer[id].m_clientId==-1) {
            m_OnlinePlayer[id].m_clientId=client_id;
            const int count=m_numPlayers+1;
            p_player=&m_OnlinePlayer[id];
            m_numPlayers=count;
            break;
        }
    }
    return p_player;
}


void OnlinePlayerMgr::RemoveOnlinePlayer(int client_id)
{
    for(int i=0;i<3;++i) {
        if(m_OnlinePlayer[i].m_clientId==client_id) {
            OnlinePlayer* p_player=&m_OnlinePlayer[i];
            p_player->m_clientId=-1;
            p_player->m_driverNumber=-1;
            p_player->m_oneWayLatencyMs=0;
            p_player->m_clientState=0;
            p_player->m_clientTimestamp=0.0f;
            p_player->m_lastClockSyncRealTimeReceived=-1.0f;
            --m_numPlayers;
            return;
        }
    }
}


OnlinePlayer* OnlinePlayerMgr::FindPlayerWithDriverNumber(int driver_number)
{
    OnlinePlayer* p_player=0;
    for(int i=0;i<3;++i) {
        OnlinePlayer* p_temp_player=&m_OnlinePlayer[i];
        if(p_temp_player->m_clientId!=-1 && p_temp_player->m_driverNumber==driver_number) {
            p_player=p_temp_player;
            break;
        }
    }
    return p_player;
}

// Complete native array9B4250..9B42A4: three28-byte objects, next singleton at42A4.
OnlinePlayer OnlinePlayerMgr::m_OnlinePlayer[3];
int OnlinePlayerMgr::m_numPlayers=0;
