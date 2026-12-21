#pragma once
class OnlinePlayerMgr;
class OnlinePlayer {
    friend class OnlinePlayerMgr;
    friend class Client;
    friend class Server;
    int m_driverNumber,m_clientId;
    unsigned short m_oneWayLatencyMs;
    unsigned int m_ticker;
    int m_clientState;
    float m_clientTimestamp,m_lastClockSyncRealTimeReceived;
public:
    OnlinePlayer();
    ~OnlinePlayer();
    void Reset();
    void SetClientState(int);
    int GetDriverNumber() const;
    int GetClientId() const;
    unsigned short GetOneWayLatencyMs() const;
    unsigned int GetTicker() const;
};
static_assert(sizeof(OnlinePlayer)==28,"PC online player stride28");

inline int OnlinePlayer::GetDriverNumber() const { return m_driverNumber; }
inline int OnlinePlayer::GetClientId() const { return m_clientId; }
inline unsigned short OnlinePlayer::GetOneWayLatencyMs() const { return m_oneWayLatencyMs; }
inline unsigned int OnlinePlayer::GetTicker() const { return m_ticker; }


inline void OnlinePlayer::Reset()
{
    m_clientId=-1;
    m_driverNumber=-1;
    m_oneWayLatencyMs=0;
    m_clientState=0;
    m_clientTimestamp=0.0f;
    m_lastClockSyncRealTimeReceived=-1.0f;
}
