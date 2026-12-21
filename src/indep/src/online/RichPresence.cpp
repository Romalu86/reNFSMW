#include "RichPresence.hpp"
extern "C" char* SocketInAddrGetText(unsigned int);


void RichPresence::UpdatePresence()
{
    const HLBStatE buddyState=mBuddyState;
    const RichPresenceMsg message=mCurrentRichPresence;
    BuddyCore::instance()->SetPresence(message,buddyState);
}


void RichPresence::Init()
{
    std::memset(&mCurrentRichPresence,0,sizeof(mCurrentRichPresence));
    bStrCpy(mCurrentRichPresence.IPaddress,SocketInAddrGetText(NetworkCore::myIPAddress));
    mBuddyState=HLB_STAT_CHAT;
    UpdatePresence();
}


void RichPresence::SetEventHash(unsigned int eventHash)
{
    if(mCurrentRichPresence.eventHash!=eventHash) {
        mCurrentRichPresence.eventHash=eventHash;
        UpdatePresence();
    }
}


void RichPresence::SetSession(const char* session)
{
    if(bStrCmp(mCurrentRichPresence.session,session)) {
        bStrCpy(mCurrentRichPresence.session,session);
        UpdatePresence();
    }
}


void RichPresence::SetPassword(const char* password)
{
    if(bStrCmp(mCurrentRichPresence.password,password)) {
        bStrCpy(mCurrentRichPresence.password,password);
        UpdatePresence();
    }
}


void RichPresence::SetBuddyState(HLBStatE buddyState)
{
    mBuddyState=buddyState;
    UpdatePresence();
}


// Definition compiled in pc/src/OnlineAliasDefinitions.cpp with its isolated alias mode.



// Definition compiled in pc/src/OnlineAliasDefinitions.cpp with its isolated alias mode.



// Definition compiled in pc/src/OnlineAliasDefinitions.cpp with its isolated alias mode.


// Complete native singleton793910..79393F has a116-byte BSS value and an
// empty destructor registered with atexit. These lifetimes add0 authored effects.
RichPresence::RichPresence() {}
RichPresence::~RichPresence() {}
RichPresence* RichPresence::Instance() { static RichPresence the;return &the; }
