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
    void SetEventHash(unsigned int eventHash);
    void SetSession(const char* session);
    void SetBuddyState(HLBStatE buddyState);
    void SetIsRacing(bool isRacing);
    void SetSessionPasswordProtected(bool isPasswordProtected);
    void SetPassword(const char* password);
    void SetSessionPrivate(bool isPrivate);
    void UpdatePresence();
};
