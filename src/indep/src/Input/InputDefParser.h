#pragma once
#include "actiondata.h"
#include "../../libs/support/utility/UStandard.h"

class InputDevice;
namespace Attrib { class Collection; }

enum InputUpdateType { kUpdate, kPress, kRelease, kAnalogPress, kAnalogRelease, kCenterControl };

struct InputMapEntry
{
    InputUpdateType UpdateType;
    float LowerDZ;
    float UpperDZ;
    ActionID Action;
    int DeviceScalarIndex;
    float PreviousValue;
    float CurrentValue;
    // The observed record is scalar-only; implicit default construction has no credit.
    
    bool HasChanged() const;
};

class InputMapping
{
    UTL::Std::list<InputMapEntry> mEntries;
public:
    InputMapping(InputDevice* device, const Attrib::Collection* collection);
    ~InputMapping();
    UTL::Std::list<InputMapEntry>& GetEntries() { return mEntries; }
    static void* operator new(unsigned int size);
    static void operator delete(void* memory, unsigned int size);
};
