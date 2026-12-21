// These original named definitions use their own /Oa compiler context.
// Other translation units keep their original options and inline contexts.
#include "../../indep/src/online/RichPresence.hpp"

void RichPresence::SetIsRacing(bool isRacing)
{
    mCurrentRichPresence.isRacing=isRacing?1u:0u;
    const HLBStatE buddyState=mBuddyState;
    const RichPresenceMsg message=mCurrentRichPresence;
    BuddyCore::instance()->SetPresence(message,buddyState);
}

void RichPresence::SetSessionPasswordProtected(bool isPasswordProtected)
{
    mCurrentRichPresence.isSessionPassworded=isPasswordProtected?1u:0u;
    const HLBStatE buddyState=mBuddyState;
    const RichPresenceMsg message=mCurrentRichPresence;
    BuddyCore::instance()->SetPresence(message,buddyState);
}

void RichPresence::SetSessionPrivate(bool isPrivate)
{
    mCurrentRichPresence.isSessionPrivate=isPrivate?1u:0u;
    const HLBStatE buddyState=mBuddyState;
    const RichPresenceMsg message=mCurrentRichPresence;
    BuddyCore::instance()->SetPresence(message,buddyState);
}
