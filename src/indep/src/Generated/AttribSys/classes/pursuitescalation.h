#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class pursuitescalation : public Instance {
public:
    // PC 00403440.
    static unsigned int ClassKey() { return 0xD6D4330Bu; }
    // PC 00403450; original own-header definition scope retained.
    RefSpec& heattable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xD4B0CC11u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403470; original own-header definition scope retained.
    RefSpec& racetable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x2283ECAFu, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403490; original own-header definition scope retained.
    RefSpec& supportracetable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xE5332008u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004034B0; original own-header definition scope retained.
    RefSpec& supporttable(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xF3918F68u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004103A0; original explicit key constructor.
    pursuitescalation(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {}

    // PC 00403430; explicit original destructor calls the Instance base destructor.
    ~pursuitescalation() {}

    // PC 004033D0; original generated allocation operator.
    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), true);
        if (size > 0)
            return AttribAlloc::Allocate(static_cast<unsigned int>(size), 0);
        return 0;
    }

    // PC 00403400; original generated allocation operator.
    static void operator delete(void* memory, size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), false);
        if (memory && size > 0)
            AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
    }

};

} }
