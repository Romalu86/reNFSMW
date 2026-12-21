#pragma once
#include "../../libs/support/utility/UCrc.h"

namespace Sim {

// Original declaration: FDR27 015C49A0. Native storage is five DWORDs.
class SubSystem
{
public:
    SubSystem(const char* name, void (*initialize)(), void (*restore)());
    static void Init(const UCrc32& signature);
    static void Shutdown(const UCrc32& signature);
private:
    void ValidateHeap(bool, bool);
    void (*mInit)();
    void (*mRestore)();
    SubSystem* mNext;
    UCrc32 mSig;
    const char* mName;
    static SubSystem* mHead;
};

// Native00469170..004691AA; insertion follows signature construction.
inline SubSystem::SubSystem(const char* name, void (*initialize)(), void (*restore)())
    : mInit(initialize), mRestore(restore), mSig(name), mName(name)
{
    mNext = mHead;
    mHead = this;
}

// Native006ECB30..006ECB54. A matching null callback does not end the search.
inline void SubSystem::Init(const UCrc32& signature)
{
    for (SubSystem* system = mHead; system; system = system->mNext)
        if (system->mSig == signature && system->mInit)
        {
            system->mInit();
            return;
        }
}

// Native006ECB60..006ECB87.
inline void SubSystem::Shutdown(const UCrc32& signature)
{
    for (SubSystem* system = mHead; system; system = system->mNext)
        if (system->mSig == signature && system->mRestore)
        {
            system->mRestore();
            return;
        }
}

}
