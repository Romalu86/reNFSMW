#include "../../indep/src/Input/InputDevice.h"
#include "../../indep/src/Input/IOModule.h"
#include <cstdint>
#include <cstring>

char* PcSaveInputBindings(char* cursor, void* end)
{
    InputDevice* device = IOModule::GetIOModule().GetDevice(0);
    unsigned int nameHash = device->PcGetStoredDeviceNameHash(3);
    if (reinterpret_cast<std::uintptr_t>(cursor) + 4 <= reinterpret_cast<std::uintptr_t>(end))
    {
        std::memcpy(cursor, &nameHash, 4);
        cursor += 4;
    }
    for (int index = 0; index < 19; ++index)
    {
        const int bytes = device->PcGetStoredControlByteSize();
        void* controls = device->PcGetStoredControlData(index);
        if (reinterpret_cast<std::uintptr_t>(cursor) + static_cast<unsigned int>(bytes) <= reinterpret_cast<std::uintptr_t>(end))
        {
            std::memcpy(cursor, controls, bytes);
            cursor += bytes;
        }
    }
    return cursor;
}

#pragma optimize("s", on)
char* PcLoadInputBindings(char* cursor, void* end)
{
    InputDevice* device = IOModule::GetIOModule().GetDevice(0);
    unsigned int nameHash=0; // A truncated header has no saved device hash.
    if (reinterpret_cast<std::uintptr_t>(cursor) + 4 <= reinterpret_cast<std::uintptr_t>(end))
        std::memcpy(&nameHash, cursor, 4);
    cursor += 4;
    for (int index = 0; index < 19; ++index)
    {
        const int bytes = device->PcGetStoredControlByteSize();
        void* controls = device->PcGetStoredControlData(index);
        if (reinterpret_cast<std::uintptr_t>(cursor) + static_cast<unsigned int>(bytes) <= reinterpret_cast<std::uintptr_t>(end))
            std::memcpy(controls, cursor, bytes);
        cursor += bytes;
    }
    const unsigned int currentNameHash = device->PcGetStoredDeviceNameHash(3);
    if (nameHash != currentNameHash && currentNameHash != 0)
        device->PcResetStoredControlBindings();
    return cursor;
}
#pragma optimize("", on)
