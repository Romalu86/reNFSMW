
#pragma once
#include "BuddyCore.hpp"
class RichPresence {
    RichPresenceMsg mCurrentRichPresence;
    HLBStatE mBuddyState;
    RichPresence();
    ~RichPresence();
public:
    static RichPresence* Instance();
    void Init();
    void SetEventHash(unsigned int);
    void SetSession(const char*);
    void SetBuddyState(HLBStatE);
    void SetIsRacing(bool);
    void SetSessionPasswordProtected(bool);
    void SetPassword(const char*);
    void SetSessionPrivate(bool);
    void UpdatePresence();
};
static_assert(sizeof(RichPresence)==116,"PC buddy state at112");
