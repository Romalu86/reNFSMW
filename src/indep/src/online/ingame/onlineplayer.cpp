#include "onlineplayer.hpp"



void OnlinePlayer::SetClientState(int new_state)
{
    m_clientState=new_state;
}

// Native7924A0..7924C3, installed by global vector initializer88DA70.
// The same original reset effects leave m_ticker untouched.
OnlinePlayer::OnlinePlayer() { Reset(); }
// Native78EC00: scalar destructor is RET, also the vector cleanup callback.
OnlinePlayer::~OnlinePlayer() {}
