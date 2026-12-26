#pragma once
#include "../../../Identifiers/Vehicles.hpp"
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

namespace Attrib { namespace Gen {

class tires : public Instance {
public:
    tires& operator=(const tires& rhs);
    const Instance& GetBase() const
    {
        return *this;
    }
    tires& operator=(const Instance& rhs);
    struct _LayoutStruct
    {
        Private _Array_YAW_CONTROL;
        float YAW_CONTROL[4];
        AxlePair GRIP_SCALE;
        AxlePair DYNAMIC_GRIP;
        AxlePair ASPECT_RATIO;
        AxlePair RIM_SIZE;
        AxlePair STATIC_GRIP;
        AxlePair SECTION_WIDTH;
        float STEERING;
        float YAW_SPEED;
    };

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_TIRES; }

    void Change(const Collection *collection) { Instance::Change(collection); }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    AxlePair& ASPECT_RATIO() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->ASPECT_RATIO; }

    AxlePair& DYNAMIC_GRIP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DYNAMIC_GRIP; }

    AxlePair& GRIP_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GRIP_SCALE; }

    AxlePair& STATIC_GRIP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->STATIC_GRIP; }

    AxlePair& RIM_SIZE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RIM_SIZE; }

    AxlePair& SECTION_WIDTH() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SECTION_WIDTH; }

    float& STEERING() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->STEERING; }

    float& YAW_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->YAW_SPEED; }

    float& YAW_CONTROL(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_YAW_CONTROL.GetLength())
            return layout->YAW_CONTROL[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->YAW_CONTROL[0])));
    }

    unsigned int Num_YAW_CONTROL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_YAW_CONTROL.GetLength(); }

    tires(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    tires(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    tires(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    ~tires() {}

};

} }

inline Attrib::Gen::tires& Attrib::Gen::tires::operator=(const Instance& rhs)
{
    Instance::operator=(rhs);
    return *this;
}

inline Attrib::Gen::tires& Attrib::Gen::tires::operator=(const tires& rhs)
{
    return operator=(rhs.GetBase());
}
