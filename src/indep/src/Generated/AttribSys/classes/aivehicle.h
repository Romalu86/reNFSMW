#pragma once
#include "attribsys.h"
#include "../../../speech/EAXCharacter.h"
struct AICollisionReactionRecord;

namespace Attrib { namespace Gen {
class aivehicle : public Instance
{
public:
    struct _LayoutStruct
    {
        float TETHER_WEIGHT;
        Csis::Type_subject_battalion DetachmentID;
        float MAXIMUM_AI_SPEED;
    };
    static_assert(sizeof(_LayoutStruct)==12,"Vehicle AI attributes");

    float& TETHER_WEIGHT() const
    {
        return static_cast<_LayoutStruct*>(GetLayoutPointer())->TETHER_WEIGHT;
    }

    float& MAXIMUM_AI_SPEED() const
    {
        return static_cast<_LayoutStruct*>(GetLayoutPointer())->MAXIMUM_AI_SPEED;
    }

    // PC 00402C30; original own-header definition scope retained.
    float& AccelerationMultiplier() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xCC320329u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402C60; original own-header definition scope retained.
    AICollisionReactionRecord& PlayerCollisions(unsigned int index) const
    {
        AICollisionReactionRecord* value = static_cast<AICollisionReactionRecord*>(GetAttributePointer(0x489212DAu, index));
        if (!value)
            value = static_cast<AICollisionReactionRecord*>(DefaultDataArea(16));
        return *value;
    }

    // PC 00402CE0; original own-header definition scope retained.
    RefSpec& PlayerCollisionsDefault() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x75A2BCD7u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402D00; original own-header definition scope retained.
    int& RepPointsForDestroying(unsigned int index) const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xC07C8040u, index));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402D30; original own-header definition scope retained.
    float& TopSpeedMultiplier() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xEC57E16Bu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402C80.
    unsigned int Num_PlayerCollisions() const { return Get(0x489212DAu).GetLength(); }

    // PC 00402BB0; original explicit ref constructor.
    aivehicle(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(12);
    }

    // PC 00402C20; explicit original destructor calls the Instance base destructor.
    ~aivehicle() {}

    // PC 00402B50; original generated allocation operator.
    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), true);
        if (size > 0)
            return AttribAlloc::Allocate(static_cast<unsigned int>(size), 0);
        return 0;
    }

    // PC 00402B80; original generated allocation operator.
    static void operator delete(void* memory, size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), false);
        if (memory && size > 0)
            AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
    }

};
} }
