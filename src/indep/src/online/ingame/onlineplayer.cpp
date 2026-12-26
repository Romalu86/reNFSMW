#include "onlineplayer.hpp"

void OnlinePlayer::SetClientState(int new_state)
{
    m_clientState=new_state;
}

OnlinePlayer::OnlinePlayer() { Reset(); }

OnlinePlayer::~OnlinePlayer() {}
