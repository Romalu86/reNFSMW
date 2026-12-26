#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class rigidbodyspecs : public Instance {
public:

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

    static unsigned int ClassKey() { return ATTR_KEY_RIGID_BODY_SPECS; }

    void Change(const Collection *collection) { Instance::Change(collection); }

    void Change(unsigned int key) { Instance::Change(FindCollection(ClassKey(), key)); }

    rigidbodyspecs(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(264);
    }

    ~rigidbodyspecs() {}

    StringKey& BASE_MATERIAL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BASE_MATERIAL; }

    StringKey& DEFAULT_COL_BOX() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DEFAULT_COL_BOX; }

    UMath::Vector4& CG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CG; }

    UMath::Vector4& DRAG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DRAG; }

    UMath::Vector4& DRAG_ANGULAR() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DRAG_ANGULAR; }

    UMath::Vector4& WALL_ELASTICITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->WALL_ELASTICITY; }

    UMath::Vector4& OBJ_ELASTICITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->OBJ_ELASTICITY; }

    UMath::Vector4& GROUND_ELASTICITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GROUND_ELASTICITY; }

    float& GRAVITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GRAVITY; }

    UMath::Vector4& GROUND_MOMENT_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->GROUND_MOMENT_SCALE; }

    bool& IMMOBILE_OBJECT_COLLISIONS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IMMOBILE_OBJECT_COLLISIONS; }

    bool& NO_OBJ_COLLISIONS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_OBJ_COLLISIONS; }

    bool& NO_WORLD_COLLISIONS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_WORLD_COLLISIONS; }

    UMath::Vector4& OBJ_MOMENT_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->OBJ_MOMENT_SCALE; }

    UMath::Vector4& WORLD_MOMENT_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->WORLD_MOMENT_SCALE; }

    float& GROUND_FRICTION(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_GROUND_FRICTION.GetLength())
            return layout->GROUND_FRICTION[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

    float& OBJ_FRICTION(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_OBJ_FRICTION.GetLength())
            return layout->OBJ_FRICTION[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

    float& WALL_FRICTION(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_WALL_FRICTION.GetLength())
            return layout->WALL_FRICTION[index];
        return *static_cast<float*>(DefaultDataArea(4));
    }

};

} }

inline Attrib::Gen::rigidbodyspecs::rigidbodyspecs(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(264);
}
