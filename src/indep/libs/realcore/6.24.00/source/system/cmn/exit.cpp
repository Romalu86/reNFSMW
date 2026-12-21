#include "../../../include/common/realcore/system.h"

// Original RealCore6.24 source owner and names are in PS2 Debug exit.cpp.
// The PC registry has64 actual callback cells. It is separate from CRT atexit.
namespace { void (*ExitCallbacks[64])(); }

// PC008621D0..008621EE. Clear each cell after its callback, in reverse order.
void SYSTEM_restore()
{
    for (int index=63;index>=0;--index) {
        void (*callback)()=ExitCallbacks[index];
        if (callback) callback();
        ExitCallbacks[index]=0;
    }
}

// PC008621EE..00862224. Duplicate registrations are retained only once.
void SYSTEM_addexit(void (*callback)())
{
    for (int index=0;index<64;++index)
        if (ExitCallbacks[index]==callback) return;
    for (int index=0;index<64;++index)
        if (!ExitCallbacks[index]) {
            ExitCallbacks[index]=callback;
            return;
        }
}

// PC00862224..00862247. Removal clears the matching cell without compacting.
void SYSTEM_removeexit(void (*callback)())
{
    for (int index=0;index<64;++index)
        if (ExitCallbacks[index]==callback) {
            ExitCallbacks[index]=0;
            return;
        }
}
