#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class system : public Instance {
public:
    struct _LayoutStruct { Private _Array_SimTasks; Attrib::StringKey SimTasks[14]; };
    system(unsigned int,unsigned int,UTL::COM::IUnknown*);
    ~system();
    const Attrib::StringKey& SimSubSystems(unsigned int) const;
    unsigned int Num_SimSubSystems() const;
    const Attrib::StringKey& SimTasks(unsigned int) const;
    unsigned int Num_SimTasks() const;
    // PC 006E8470.
    static unsigned int ClassKey() { return 0x4E8DCE05u; }
};

} }


inline Attrib::Gen::system::system(unsigned int key, unsigned int port, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), port, owner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
}


inline Attrib::Gen::system::~system() {}


inline const Attrib::StringKey& Attrib::Gen::system::SimSubSystems(unsigned int index) const
{
    const Attrib::StringKey* value=static_cast<const Attrib::StringKey*>(GetAttributePointer(0x0DFC2418u,index));
    if (!value) value=static_cast<const Attrib::StringKey*>(DefaultDataArea(sizeof(*value)));
    return *value;
}


inline unsigned int Attrib::Gen::system::Num_SimSubSystems() const { return Get(0x0DFC2418u).GetLength(); }


inline const Attrib::StringKey& Attrib::Gen::system::SimTasks(unsigned int index) const
{
    const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
    if (index < layout->_Array_SimTasks.GetLength()) return layout->SimTasks[index];
    return *static_cast<const Attrib::StringKey*>(DefaultDataArea(sizeof(layout->SimTasks[0])));
}


inline unsigned int Attrib::Gen::system::Num_SimTasks() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_SimTasks.GetLength(); }
