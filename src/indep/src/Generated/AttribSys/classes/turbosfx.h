#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class turbosfx : public Instance {
public:

    struct _LayoutStruct
    {
        StringKey BankName;
        unsigned int Vol_Spool;
        float pc_ChargeTime;
        unsigned int Vol_Blowoff1;
        unsigned int Vol_Blowoff2;
    };
    float& ChargeTime() const;

    static unsigned int ClassKey() { return ATTR_CLASS_TURBO_SFX; }

    void ChangeWithDefault(const RefSpec &refspec) { Instance::ChangeWithDefault(refspec); }

    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    float& Leak_Rate() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_LEAK_RATE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    turbosfx(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    ~turbosfx() {}

    StringKey& BankName() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BankName; }

    unsigned int& Vol_Blowoff1() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Vol_Blowoff1; }

    unsigned int& Vol_Blowoff2() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Vol_Blowoff2; }

    unsigned int& Vol_Spool() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Vol_Spool; }

};

} }

inline float& Attrib::Gen::turbosfx::ChargeTime() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->pc_ChargeTime;
}
