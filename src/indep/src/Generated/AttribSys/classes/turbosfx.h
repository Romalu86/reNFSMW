#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class turbosfx : public Instance {
public:
    // PC32-byte payload. pc_ChargeTime is an explicitly provisional field spelling; native type/offset and original accessor are proven.
    struct _LayoutStruct
    {
        StringKey BankName;
        unsigned int Vol_Spool;
        float pc_ChargeTime;
        unsigned int Vol_Blowoff1;
        unsigned int Vol_Blowoff2;
    };
    float& ChargeTime() const;
    // PC 004D5890.
    static unsigned int ClassKey() { return 0x55624A85u; }
    // PC 004D5880.
    void ChangeWithDefault(const RefSpec &refspec) { Instance::ChangeWithDefault(refspec); }
    // PC 004E4FA0.
    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }
    // PC 004D5870.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 004D58C0; original own-header definition scope retained.
    float& Leak_Rate() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xFDF3BC20u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D57F0; original explicit collection constructor.
    turbosfx(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    // PC 004D5860; explicit original destructor calls the Instance base destructor.
    ~turbosfx() {}

    // PC 004D58A0: named layout field +0x0.
    StringKey& BankName() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BankName; }

    // PC 004D58E0: named layout field +0x18.
    unsigned int& Vol_Blowoff1() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Vol_Blowoff1; }

    // PC 004D58F0: named layout field +0x1C.
    unsigned int& Vol_Blowoff2() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Vol_Blowoff2; }

    // PC 004D5900: named layout field +0x10.
    unsigned int& Vol_Spool() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Vol_Spool; }

};

} }


inline float& Attrib::Gen::turbosfx::ChargeTime() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->pc_ChargeTime;
}
