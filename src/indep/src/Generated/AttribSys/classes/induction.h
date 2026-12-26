#pragma once
#include "../../../Identifiers/Vehicles.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class induction : public Instance {
public:
    struct _LayoutStruct
    {
        float LOW_BOOST;
        float SPOOL_TIME_DOWN;
        float VACUUM;
        float SPOOL;
        float SPOOL_TIME_UP;
        float PSI;
        float HIGH_BOOST;
    };

    float& VACUUM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->VACUUM; }

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_INDUCTION; }

    void Change(const Collection *collection) { Instance::Change(collection); }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    float& HIGH_BOOST() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->HIGH_BOOST; }

    float& LOW_BOOST() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LOW_BOOST; }

    float& PSI() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->PSI; }

    float& SPOOL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SPOOL; }

    float& SPOOL_TIME_DOWN() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SPOOL_TIME_DOWN; }

    float& SPOOL_TIME_UP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SPOOL_TIME_UP; }

    induction(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    induction(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    induction(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    ~induction() {}

};

} }
