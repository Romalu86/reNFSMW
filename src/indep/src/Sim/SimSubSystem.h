#pragma once
#include "../../libs/support/utility/UCrc.h"

namespace Sim {

class SubSystem
{
public:
    SubSystem(const char* name, void (*initialize)(), void (*restore)());
    static void Init(const UCrc32& signature);
    static void Shutdown(const UCrc32& signature);
private:
    void ValidateHeap(bool before, bool initializing);
    void (*mInit)();
    void (*mRestore)();
    SubSystem* mNext;
    UCrc32 mSig;
    const char* mName;
    static SubSystem* mHead;
};

inline SubSystem::SubSystem(const char* name, void (*initialize)(), void (*restore)())
    : mInit(initialize), mRestore(restore), mSig(name), mName(name)
{
    mNext = mHead;
    mHead = this;
}

inline void SubSystem::Init(const UCrc32& signature)
{
    for (SubSystem* system = mHead; system; system = system->mNext)
        if (system->mSig == signature && system->mInit)
        {
            system->mInit();
            return;
        }
}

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
