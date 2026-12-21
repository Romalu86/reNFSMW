#pragma once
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
    // PC 00403AD0.
    static unsigned int ClassKey() { return 0x20D08342u; }
    // PC 00403AB0.
    trafficpattern &operator=(const Instance &from) { Instance::operator=(from); return *this; }
    // PC 00403AF0; original own-header definition scope retained.
    float& SpawnTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xBF2FDB5Cu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403B10; original own-header definition scope retained.
    float& SpeedHighway() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x9E404E33u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403B30; original own-header definition scope retained.
    float& SpeedStreet() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x7C44962Fu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403B50; original own-header definition scope retained.
    TrafficPatternRecord& Vehicles(unsigned int index) const
    {
        TrafficPatternRecord* value = static_cast<TrafficPatternRecord*>(GetAttributePointer(0x94E3C795u, index));
        if (!value)
            value = static_cast<TrafficPatternRecord*>(DefaultDataArea(24));
        return *value;
    }

    // PC 00403B70.
    unsigned int Num_Vehicles() const { return Get(0x94E3C795u).GetLength(); }

    // PC00403AE0; original one-field named layout.
    const char*& CollectionName() const { return *static_cast<const char**>(mLayoutPtr); }

    // PC 00403A10; original explicit collection constructor.
    trafficpattern(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(4);
    }

    // PC 00410460; original explicit key constructor.
    trafficpattern(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(4);
    }

    // PC 00403A80; explicit original destructor calls the Instance base destructor.
    ~trafficpattern() {}

};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::trafficpattern& Attrib::Gen::trafficpattern::operator=(const trafficpattern& rhs)
{
    return operator=(rhs.GetBase());
}
