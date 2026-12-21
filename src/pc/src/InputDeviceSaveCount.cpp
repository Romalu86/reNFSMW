#include "../../indep/src/Input/InputDevice.h"
#include "Input/PcCombinedInputDevice.hpp"

// Native00628CC0: independent nonvirtual receiver call, receiver not dereferenced.
int InputDevice::PcGetStoredControlByteSize() { return 48; }

// Native00628CB0: four12-byte bindings at record+4; stride52 includes the
// scalar-name pointer. Storage is shared with initialization and polling.
void* InputDevice::PcGetStoredControlData(int index)
{ return pcControlRecords[index].bindings; }
