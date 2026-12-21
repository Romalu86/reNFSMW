#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class rigidbodyspecs : public Instance {
public:
    // Original Vector4 reference accessor; own definition scope remains pending.
    UMath::Vector4& COLLISION_BOX_PAD() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->COLLISION_BOX_PAD;
    }
    rigidbodyspecs(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    bool& NO_GROUND_COLLISIONS() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_GROUND_COLLISIONS;
    }
    bool& INSTANCE_COLLISIONS_3D() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->INSTANCE_COLLISIONS_3D;
    }
    float& SLEEP_VELOCITY() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->SLEEP_VELOCITY;
    }
    struct _LayoutStruct
    {
        UMath::Vector4 COLLISION_BOX_PAD;
        UMath::Vector4 DRAG;
        UMath::Vector4 WORLD_MOMENT_SCALE;
        UMath::Vector4 OBJ_MOMENT_SCALE;
        UMath::Vector4 GROUND_ELASTICITY;
        UMath::Vector4 OBJ_ELASTICITY;
        UMath::Vector4 DRAG_ANGULAR;
        UMath::Vector4 WALL_ELASTICITY;
        UMath::Vector4 GROUND_MOMENT_SCALE;
        UMath::Vector4 CG;
        StringKey BASE_MATERIAL;
        StringKey DEFAULT_COL_BOX;
        Private _Array_OBJ_FRICTION;
        float OBJ_FRICTION[2];
        Private _Array_WALL_FRICTION;
        float WALL_FRICTION[2];
        Private _Array_GROUND_FRICTION;
        float GROUND_FRICTION[2];
        float GRAVITY;
        float NATURAL_ANGULAR_DAMPING;
        float SLEEP_VELOCITY;
        bool NO_GROUND_COLLISIONS;
        bool IMMOBILE_OBJECT_COLLISIONS;
        bool NO_WORLD_COLLISIONS;
        bool INSTANCE_COLLISIONS_3D;
        bool NO_OBJ_COLLISIONS;
    };
    // PC 00669BF0.
    static unsigned int ClassKey() { return 0x7C90BB38u; }
    // PC 00669BE0.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 006709B0.
    void Change(unsigned int key) { Instance::Change(FindCollection(ClassKey(), key)); }
    // PC 00670930; original explicit key constructor.
    rigidbodyspecs(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(264);
    }

    // PC 00669D30; explicit original destructor calls the Instance base destructor.
    ~rigidbodyspecs() {}

    // PC 0068B2D0: named layout field +0xA0.
    StringKey& BASE_MATERIAL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BASE_MATERIAL; }

    // PC 0068B300: named layout field +0xB0.
    StringKey& DEFAULT_COL_BOX() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DEFAULT_COL_BOX; }

    // Native inline006B5E1F..006B5E43, original generated CG accessor.
    UMath::Vector4& CG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CG; }

    // PC 0068B310: named layout field +0x10.
    UMath::Vector4& DRAG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DRAG; }

    // PC 0068B320: named layout field +0x60.
    UMath::Vector4& DRAG_ANGULAR() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DRAG_ANGULAR; }

    // Native inline00699553..0069955B.
    UMath::Vector4& WALL_ELASTICITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->WALL_ELASTICITY; }

    UMath::Vector4& OBJ_ELASTICITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->OBJ_ELASTICITY; }

    UMath::Vector4& GROUND_ELASTICITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GROUND_ELASTICITY; }

    // PC 0068A280: named layout field +0xF0.
    float& GRAVITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GRAVITY; }

    // PC 0068B370: named layout field +0x80.
    UMath::Vector4& GROUND_MOMENT_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GROUND_MOMENT_SCALE; }

    // PC 0068B380: named layout field +0xFD.
    bool& IMMOBILE_OBJECT_COLLISIONS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IMMOBILE_OBJECT_COLLISIONS; }

    // PC 0068B3B0: named layout field +0x100.
    bool& NO_OBJ_COLLISIONS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_OBJ_COLLISIONS; }

    // PC 0068B3C0: named layout field +0xFE.
    bool& NO_WORLD_COLLISIONS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_WORLD_COLLISIONS; }

    // PC 0068B410: named layout field +0x30.
    UMath::Vector4& OBJ_MOMENT_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->OBJ_MOMENT_SCALE; }

    // PC 0068B470: named layout field +0x20.
    UMath::Vector4& WORLD_MOMENT_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->WORLD_MOMENT_SCALE; }

    // PC 0068B340; original checked layout-array access.
    float& GROUND_FRICTION(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_GROUND_FRICTION.GetLength())
            return layout->GROUND_FRICTION[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

    // PC 0068B3E0; original checked layout-array access.
    float& OBJ_FRICTION(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_OBJ_FRICTION.GetLength())
            return layout->OBJ_FRICTION[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

    // PC 0068B440; original checked layout-array access.
    float& WALL_FRICTION(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_WALL_FRICTION.GetLength())
            return layout->WALL_FRICTION[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::rigidbodyspecs::rigidbodyspecs(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(264);
}
