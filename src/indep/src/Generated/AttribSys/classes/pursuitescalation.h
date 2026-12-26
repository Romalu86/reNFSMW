#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class pursuitescalation : public Instance {
public:

    static unsigned int ClassKey() { return ATTR_CLASS_PURSUIT_ESCALATION; }

    RefSpec& heattable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_HEAT_TABLE, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& racetable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_RACE_TABLE, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& supportracetable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_SUPPORT_RACE_TABLE, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& supporttable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_SUPPORT_TABLE, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    pursuitescalation(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {}

    ~pursuitescalation() {}

    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), true);
        if (size > 0)
            return AttribAlloc::Allocate(static_cast<unsigned int>(size), 0);
        return 0;
    }

    static void operator delete(void* memory, size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), false);
        if (memory && size > 0)
            AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
    }

};

} }
