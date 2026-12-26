#include "../../indep/src/Input/InputDevice.h"
#include "Input/PcCombinedInputDevice.hpp"

int InputDevice::PcGetStoredControlByteSize() { return 48; }

void* InputDevice::PcGetStoredControlData(int index)
{ return pcControlRecords[index].bindings; }
