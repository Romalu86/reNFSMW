#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
struct TrafficPatternRecord;

namespace Attrib { namespace Gen {

class trafficpattern : public Instance {
public:
    trafficpattern& operator=(const trafficpattern& rhs);
    const Instance& GetBase() const
    {
        return *this;
    }

    static unsigned int ClassKey() { return WORLD_ATTRIBUTE_KEY_TRAFFIC_PATTERN; }

    trafficpattern &operator=(const Instance &from) { Instance::operator=(from); return *this; }

    float& SpawnTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SPAWN_TIME, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& SpeedHighway() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SPEED_HIGHWAY, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& SpeedStreet() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SPEED_STREET, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    TrafficPatternRecord& Vehicles(unsigned int index) const
    {
        TrafficPatternRecord* value = static_cast<TrafficPatternRecord*>(GetAttributePointer(ATTR_KEY_VEHICLES, index));
        if (!value)
            value = static_cast<TrafficPatternRecord*>(DefaultDataArea(24));
        return *value;
    }

    unsigned int Num_Vehicles() const { return Get(ATTR_KEY_VEHICLES).GetLength(); }

    const char*& CollectionName() const { return *static_cast<const char**>(mLayoutPtr); }

    trafficpattern(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(4);
    }

    trafficpattern(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(4);
    }

    ~trafficpattern() {}

};

} }

inline Attrib::Gen::trafficpattern& Attrib::Gen::trafficpattern::operator=(const trafficpattern& rhs)
{
    return operator=(rhs.GetBase());
}
