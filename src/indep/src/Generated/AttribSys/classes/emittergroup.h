#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class emittergroup : public Instance {
public:

    struct _LayoutStruct {
        Private _Array_Emitters;
        RefSpec Emitters[6];
        Private _Array_IntensityRanges;
        UMath::Vector2 IntensityRanges[5];
        const char* CollectionName;
        float FarClip;
    };

    ~emittergroup() {}
    emittergroup(const Collection* collection, unsigned int msg_port, UTL::COM::IUnknown* owner);
    emittergroup(unsigned int key, unsigned int msg_port, UTL::COM::IUnknown* owner);

    const RefSpec& Emitters(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_Emitters.GetLength())
            return layout->Emitters[index];
        return *static_cast<const RefSpec*>(DefaultDataArea(sizeof(layout->Emitters[0])));
    }

    unsigned int Num_Emitters() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_Emitters.GetLength(); }

    const float& FarClip() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->FarClip; }

    const UMath::Vector2& IntensityRanges(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_IntensityRanges.GetLength())
            return layout->IntensityRanges[index];
        return *static_cast<const UMath::Vector2*>(DefaultDataArea(sizeof(layout->IntensityRanges[0])));
    }

    unsigned int Num_IntensityRanges() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_IntensityRanges.GetLength(); }

    static unsigned int ClassKey() { return ATTR_KEY_EMITTER_GROUP; }
};

} }

namespace Attrib { namespace Gen {

inline emittergroup::emittergroup(const Collection* collection,unsigned int msg_port,UTL::COM::IUnknown* owner)
    : Instance(collection,msg_port,owner)
{
    if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(136);
}
} }

namespace Attrib { namespace Gen {
inline emittergroup::emittergroup(unsigned int key,unsigned int msg_port,UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(),key),msg_port,owner)
{
    if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(136);
}
} }
