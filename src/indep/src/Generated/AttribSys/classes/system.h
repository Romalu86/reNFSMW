#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class system : public Instance {
public:
    struct _LayoutStruct { Private _Array_SimTasks; Attrib::StringKey SimTasks[14]; };
    system(unsigned int key,unsigned int port,UTL::COM::IUnknown* owner);
    ~system();
    const Attrib::StringKey& SimSubSystems(unsigned int index) const;
    unsigned int Num_SimSubSystems() const;
    const Attrib::StringKey& SimTasks(unsigned int index) const;
    unsigned int Num_SimTasks() const;

    static unsigned int ClassKey() { return ATTR_CLASS_SYSTEM; }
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
    const Attrib::StringKey* value=static_cast<const Attrib::StringKey*>(GetAttributePointer(ATTR_KEY_SIM_SUB_SYSTEMS,index));
    if (!value) value=static_cast<const Attrib::StringKey*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline unsigned int Attrib::Gen::system::Num_SimSubSystems() const { return Get(ATTR_KEY_SIM_SUB_SYSTEMS).GetLength(); }

inline const Attrib::StringKey& Attrib::Gen::system::SimTasks(unsigned int index) const
{
    const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
    if (index < layout->_Array_SimTasks.GetLength()) return layout->SimTasks[index];
    return *static_cast<const Attrib::StringKey*>(DefaultDataArea(sizeof(layout->SimTasks[0])));
}

inline unsigned int Attrib::Gen::system::Num_SimTasks() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_SimTasks.GetLength(); }
