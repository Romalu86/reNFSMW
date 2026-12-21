#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class emittergroup : public Instance {
public:
    // R20 PC layout136. Array/field spellings absent from the PS2 layout are

    struct _LayoutStruct {
        Private _Array_Emitters;
        RefSpec Emitters[6];
        Private _Array_IntensityRanges;
        UMath::Vector2 IntensityRanges[5];
        const char* CollectionName;
        float FarClip;
    };
    // PC0050CAB8..0050CAC9; original explicit destructor of the temporary.
    ~emittergroup() {}
    emittergroup(const Collection*, unsigned int, UTL::COM::IUnknown*);
    emittergroup(unsigned int, unsigned int, UTL::COM::IUnknown*);
    // PC004FD6C0; full unsigned bound check and default12.
    const RefSpec& Emitters(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_Emitters.GetLength())
            return layout->Emitters[index];
        return *static_cast<const RefSpec*>(DefaultDataArea(sizeof(layout->Emitters[0])));
    }
    // PC004FD6F0.
    unsigned int Num_Emitters() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_Emitters.GetLength(); }
    // PC004FD700.
    const float& FarClip() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->FarClip; }
    // PC004FD710; full unsigned bound check and default8.
    const UMath::Vector2& IntensityRanges(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_IntensityRanges.GetLength())
            return layout->IntensityRanges[index];
        return *static_cast<const UMath::Vector2*>(DefaultDataArea(sizeof(layout->IntensityRanges[0])));
    }
    // PC004FD740.
    unsigned int Num_IntensityRanges() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_IntensityRanges.GetLength(); }
    // PC 00738880.
    static unsigned int ClassKey() { return 0xABA86E60u; }
};

} }
// R08 original generated constructor.
namespace Attrib { namespace Gen {
// PC004FD630..004FD696; original emittergroup.h line19.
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
