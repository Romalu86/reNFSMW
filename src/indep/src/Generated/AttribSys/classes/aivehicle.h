#pragma once
#include "../../../Identifiers/Attributes.hpp"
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

    float& TETHER_WEIGHT() const
    {
        return static_cast<_LayoutStruct*>(GetLayoutPointer())->TETHER_WEIGHT;
    }

    float& MAXIMUM_AI_SPEED() const
    {
        return static_cast<_LayoutStruct*>(GetLayoutPointer())->MAXIMUM_AI_SPEED;
    }

    float& AccelerationMultiplier() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_ACCELERATION_MULTIPLIER, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    AICollisionReactionRecord& PlayerCollisions(unsigned int index) const
    {
        AICollisionReactionRecord* value = static_cast<AICollisionReactionRecord*>(GetAttributePointer(ATTR_KEY_PLAYER_COLLISIONS, index));
        if (!value)
            value = static_cast<AICollisionReactionRecord*>(DefaultDataArea(16));
        return *value;
    }

    RefSpec& PlayerCollisionsDefault() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_PLAYER_COLLISIONS_DEFAULT, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RepPointsForDestroying(unsigned int index) const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_REP_POINTS_FOR_DESTROYING, index));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TopSpeedMultiplier() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_TOP_SPEED_MULTIPLIER, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_PlayerCollisions() const { return Get(ATTR_KEY_PLAYER_COLLISIONS).GetLength(); }

    aivehicle(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(12);
    }

    ~aivehicle() {}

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
