#pragma once
#include "attribsys.h"
struct AirSupport;
struct HeavySupport;
struct LeaderSupport;

namespace Attrib { namespace Gen {
class pursuitsupport : public Instance
{
public:
    // PC 00403560; original own-header definition scope retained.
    AirSupport& AirSupportOptions(unsigned int index) const
    {
        AirSupport* value = static_cast<AirSupport*>(GetAttributePointer(0x3C6DBCB3u, index));
        if (!value)
            value = static_cast<AirSupport*>(DefaultDataArea(12));
        return *value;
    }

    // PC 00403580.
    unsigned int Num_AirSupportOptions() const { return Get(0x3C6DBCB3u).GetLength(); }

    // PC 004035E0; original own-header definition scope retained.
    HeavySupport& HeavySupportOptions(unsigned int index) const
    {
        HeavySupport* value = static_cast<HeavySupport*>(GetAttributePointer(0xA73C3512u, index));
        if (!value)
            value = static_cast<HeavySupport*>(DefaultDataArea(16));
        return *value;
    }

    // PC 00403600.
    unsigned int Num_HeavySupportOptions() const { return Get(0xA73C3512u).GetLength(); }

    // PC 00403660; original own-header definition scope retained.
    LeaderSupport& LeaderSupportOptions(unsigned int index) const
    {
        LeaderSupport* value = static_cast<LeaderSupport*>(GetAttributePointer(0xEBD53935u, index));
        if (!value)
            value = static_cast<LeaderSupport*>(DefaultDataArea(20));
        return *value;
    }

    // PC 00403680.
    unsigned int Num_LeaderSupportOptions() const { return Get(0xEBD53935u).GetLength(); }

    // PC 004036E0; original own-header definition scope retained.
    float& MinimumSupportDelay() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xE4E4BC48u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403530; original explicit ref constructor.
    pursuitsupport(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {}

    // PC 00403550; explicit original destructor calls the Instance base destructor.
    ~pursuitsupport() {}

    // PC 004034D0; original generated allocation operator.
    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), true);
        if (size > 0)
            return AttribAlloc::Allocate(static_cast<unsigned int>(size), 0);
        return 0;
    }

    // PC 00403500; original generated allocation operator.
    static void operator delete(void* memory, size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), false);
        if (memory && size > 0)
            AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
    }

};
} }
