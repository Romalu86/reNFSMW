#pragma once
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
    // PC 0068ADF0.
    static unsigned int ClassKey() { return 0xBD38D1CAu; }
    // PC 0068ADE0.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 00696500.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0066B940: named layout field +0x28.
    AxlePair& ASPECT_RATIO() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->ASPECT_RATIO; }

    // PC 0068AE00: named layout field +0x20.
    AxlePair& DYNAMIC_GRIP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DYNAMIC_GRIP; }

    // PC 0068AE10: named layout field +0x18.
    AxlePair& GRIP_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GRIP_SCALE; }

    // Native inline0069DAD9: original named layout field +0x38.
    AxlePair& STATIC_GRIP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->STATIC_GRIP; }

    // PC 0066B950: named layout field +0x30.
    AxlePair& RIM_SIZE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RIM_SIZE; }

    // PC 0066B960: named layout field +0x40.
    AxlePair& SECTION_WIDTH() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SECTION_WIDTH; }

    // PC 0068AE20: named layout field +0x48.
    float& STEERING() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->STEERING; }

    // Native inline006AADC3: original named layout field +0x4C.
    float& YAW_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->YAW_SPEED; }

    // PC 0068AE30; original checked layout-array access.
    float& YAW_CONTROL(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_YAW_CONTROL.GetLength())
            return layout->YAW_CONTROL[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->YAW_CONTROL[0])));
    }

    // PC 0068AE60.
    unsigned int Num_YAW_CONTROL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_YAW_CONTROL.GetLength(); }

    // PC 00407510; original explicit ref constructor.
    tires(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 00696480; original explicit key constructor.
    tires(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 00736DA0; original explicit collection constructor.
    tires(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 00407580; explicit original destructor calls the Instance base destructor.
    ~tires() {}

};

} }

// PC 0075D553; R24 independent native audit in evidence.
inline Attrib::Gen::tires& Attrib::Gen::tires::operator=(const Instance& rhs)
{
    Instance::operator=(rhs);
    return *this;
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::tires& Attrib::Gen::tires::operator=(const tires& rhs)
{
    return operator=(rhs.GetBase());
}
