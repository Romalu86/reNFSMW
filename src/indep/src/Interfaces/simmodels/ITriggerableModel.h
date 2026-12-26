#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class ITriggerableModel : public UTL::COM::IUnknown
{
public:
    static void* _IHandle()
    { return reinterpret_cast<void*>(&ITriggerableModel::_IHandle); }
    virtual void PlaceTrigger(const UMath::Matrix4& matrix, bool enable) = 0;
protected:
    explicit ITriggerableModel(UTL::COM::Object* object)
        : UTL::COM::IUnknown(object, _IHandle()) {}
    virtual ~ITriggerableModel() {}
private:
    ITriggerableModel(const ITriggerableModel& triggerableModel);
    ITriggerableModel& operator=(const ITriggerableModel& other);
};
