#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
struct AirSupport;
struct HeavySupport;
struct LeaderSupport;

namespace Attrib { namespace Gen {
class pursuitsupport : public Instance
{
public:

    AirSupport& AirSupportOptions(unsigned int index) const
    {
        AirSupport* value = static_cast<AirSupport*>(GetAttributePointer(ATTR_KEY_AIR_SUPPORT_OPTIONS, index));
        if (!value)
            value = static_cast<AirSupport*>(DefaultDataArea(12));
        return *value;
    }

    unsigned int Num_AirSupportOptions() const { return Get(ATTR_KEY_AIR_SUPPORT_OPTIONS).GetLength(); }

    HeavySupport& HeavySupportOptions(unsigned int index) const
    {
        HeavySupport* value = static_cast<HeavySupport*>(GetAttributePointer(ATTR_KEY_HEAVY_SUPPORT_OPTIONS, index));
        if (!value)
            value = static_cast<HeavySupport*>(DefaultDataArea(16));
        return *value;
    }

    unsigned int Num_HeavySupportOptions() const { return Get(ATTR_KEY_HEAVY_SUPPORT_OPTIONS).GetLength(); }

    LeaderSupport& LeaderSupportOptions(unsigned int index) const
    {
        LeaderSupport* value = static_cast<LeaderSupport*>(GetAttributePointer(ATTR_KEY_LEADER_SUPPORT_OPTIONS, index));
        if (!value)
            value = static_cast<LeaderSupport*>(DefaultDataArea(20));
        return *value;
    }

    unsigned int Num_LeaderSupportOptions() const { return Get(ATTR_KEY_LEADER_SUPPORT_OPTIONS).GetLength(); }

    float& MinimumSupportDelay() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_MINIMUM_SUPPORT_DELAY, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    pursuitsupport(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {}

    ~pursuitsupport() {}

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
