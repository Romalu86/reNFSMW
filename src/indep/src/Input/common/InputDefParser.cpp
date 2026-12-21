#include "../InputDefParser.h"
#include "../InputDevice.h"
#include "../../generated/attribsys/classes/controller.h"

// Original record and member names (raw FDR19:011E5E48). This local declaration
// has provisional source placement; no unobserved allocation extent is claimed.
struct ControllerDataRecord
{
    Attrib::StringKey mDeviceID;
    InputUpdateType mUpdateType;
    float mLowerDZ;
    float mUpperDZ;
};

// PC 006479D0..00647BD3. Container allocation is the existing original UTL type.
#pragma inline_depth(1)
InputMapping::InputMapping(InputDevice* device, const Attrib::Collection* spec)
{
    if (!spec)
        return;
    Attrib::Gen::controller atr(spec, 0, 0);
    for (int actionid = 0; actionid < 0x8A; ++actionid) {
        const char* actionName = getActionIDString(static_cast<ActionID>(actionid));
        if (!actionName)
            continue;
        Attrib::Attribute attribute = atr.Get(Attrib::StringToKey(actionName));
        unsigned int numattribs = attribute.GetLength();
        for (unsigned int control = 0; control < numattribs; ++control) {
            const ControllerDataRecord& button = attribute.Get<ControllerDataRecord>(control);
            const char* pcDeviceName = button.mDeviceID.GetString();
            if (!pcDeviceName || !*pcDeviceName)
                continue;
            int buttonIndex = -1;
            for (int j = 0; j < device->GetNumDeviceScalar(); ++j) {
                DeviceScalar* pcScalar = device->GetDeviceScalar(j);
                if (pcScalar && pcScalar->GetDeviceScalarName().GetValue() == button.mDeviceID.GetHash32()) {
                    buttonIndex = j;
                    break;
                }
            }
            if (buttonIndex == -1)
                continue;
            InputMapEntry tableEntry;
            tableEntry.UpdateType = button.mUpdateType;
            tableEntry.LowerDZ = button.mLowerDZ;
            tableEntry.UpperDZ = button.mUpperDZ;
            tableEntry.Action = static_cast<ActionID>(actionid);
            tableEntry.DeviceScalarIndex = buttonIndex;
            tableEntry.PreviousValue = -1.0f;
            tableEntry.CurrentValue = -1.0f;
            mEntries.push_back(tableEntry);
        }
    }
}
#pragma inline_depth()
