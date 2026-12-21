#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include <cstddef>

namespace Attrib { namespace Gen {

class camerainfo : public Instance {
public:

    struct _LayoutStruct
    {
        Private _Array_STIFFNESS;
        float STIFFNESS[2];
        Private _Array_LATOFFSET;
        float LATOFFSET[2];
        Private _Array_LAG;
        float LAG[2];
        Private _Array_FOV;
        float FOV[2];
        Private _Array_HEIGHT;
        float HEIGHT[2];
        Private _Array_ANGLE;
        float ANGLE[2];
        const char* CollectionName;
        Private _Array_TILTING;
        bool TILTING[2];
        Private _Array_SELECTABLE;
        bool SELECTABLE[2];
    };
    static_assert(sizeof(_LayoutStruct)==120,"Camera attribute layout");
    static_assert(offsetof(_LayoutStruct,ANGLE)==0x58,"Camera angle array");
    static_assert(offsetof(_LayoutStruct,TILTING)==0x6C,"Camera tilt array");
    static_assert(offsetof(_LayoutStruct,SELECTABLE)==0x76,"Camera selection array");

    const float& ANGLE(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_ANGLE.GetLength()
            ?data.ANGLE[index]:*static_cast<const float*>(DefaultDataArea(sizeof(float)));
    }
    unsigned int Num_ANGLE() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_ANGLE.GetLength(); }

    const float& FOV(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_FOV.GetLength()
            ?data.FOV[index]:*static_cast<const float*>(DefaultDataArea(sizeof(float)));
    }
    unsigned int Num_FOV() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_FOV.GetLength(); }

    const float& HEIGHT(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_HEIGHT.GetLength()
            ?data.HEIGHT[index]:*static_cast<const float*>(DefaultDataArea(sizeof(float)));
    }
    unsigned int Num_HEIGHT() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_HEIGHT.GetLength(); }

    const float& LAG(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_LAG.GetLength()
            ?data.LAG[index]:*static_cast<const float*>(DefaultDataArea(sizeof(float)));
    }
    unsigned int Num_LAG() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_LAG.GetLength(); }

    const float& LATOFFSET(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_LATOFFSET.GetLength()
            ?data.LATOFFSET[index]:*static_cast<const float*>(DefaultDataArea(sizeof(float)));
    }
    unsigned int Num_LATOFFSET() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_LATOFFSET.GetLength(); }

    const bool& SELECTABLE(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_SELECTABLE.GetLength()
            ?data.SELECTABLE[index]:*static_cast<const bool*>(DefaultDataArea(sizeof(bool)));
    }
    unsigned int Num_SELECTABLE() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_SELECTABLE.GetLength(); }

    const float& STIFFNESS(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_STIFFNESS.GetLength()
            ?data.STIFFNESS[index]:*static_cast<const float*>(DefaultDataArea(sizeof(float)));
    }
    unsigned int Num_STIFFNESS() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_STIFFNESS.GetLength(); }

    const bool& TILTING(unsigned int index) const
    {
        const _LayoutStruct& data=*static_cast<const _LayoutStruct*>(mLayoutPtr);
        return index<data._Array_TILTING.GetLength()
            ?data.TILTING[index]:*static_cast<const bool*>(DefaultDataArea(sizeof(bool)));
    }
    unsigned int Num_TILTING() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TILTING.GetLength(); }

    const char* const& CollectionName() const
    { return static_cast<const _LayoutStruct*>(mLayoutPtr)->CollectionName; }
    void Change(const RefSpec& refspec);
    ~camerainfo();
    camerainfo(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    static unsigned int ClassKey() { return 0x93C171E4u; }
    void ChangeWithDefault(const RefSpec &refspec) { Instance::ChangeWithDefault(refspec); }
    void Change(const Collection *collection) { Instance::Change(collection); }
    void Change(unsigned int key) { Instance::Change(FindCollection(ClassKey(), key)); }
};

} }
inline Attrib::Gen::camerainfo::camerainfo(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(120);
}
inline Attrib::Gen::camerainfo::~camerainfo()
{

}
inline void Attrib::Gen::camerainfo::Change(const RefSpec& refspec)
{
    Instance::Change(refspec);
}
