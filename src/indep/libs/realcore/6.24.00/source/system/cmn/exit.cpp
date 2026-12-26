#include "../../../include/common/realcore/system.h"

namespace { void (*ExitCallbacks[64])(); }

void SYSTEM_restore()
{
    for (int index=63;index>=0;--index) {
        void (*callback)()=ExitCallbacks[index];
        if (callback) callback();
        ExitCallbacks[index]=0;
    }
}

void SYSTEM_addexit(void (*exitfunc)())
{
    for (int index=0;index<64;++index)
        if (ExitCallbacks[index]==exitfunc) return;
    for (int index=0;index<64;++index)
        if (!ExitCallbacks[index]) {
            ExitCallbacks[index]=exitfunc;
            return;
        }
}

void SYSTEM_removeexit(void (*exitfunc)())
{
    for (int index=0;index<64;++index)
        if (ExitCallbacks[index]==exitfunc) {
            ExitCallbacks[index]=0;
            return;
        }
}
