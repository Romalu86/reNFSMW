#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class chopperspecs : public Instance {
public:
    // Original FDR24 type01443B60. Native key constructor requests108 bytes;
    // the final bool has the platform's ordinary trailing structure alignment.
    struct _LayoutStruct
    {
        UMath::Vector4 AIR_RESISTANCE_SCALE;
        float YAW_STRENGTH_FRONT;
        float YAW_DAMP;
        float YAW_LIMIT_FRONT;
        float PITCH_ALIGN_SCALE;
        float AIR_RESISTANCE;
        float PITCH_STOP_SPEED;
        float YAW_BOOST_LIMIT;
        float ROLL_SPEED_MIN;
        float ROLL_SLOW_DOWN_RATE;
        float ROLL_START_SPEED;
        float PITCH_ANG;
        float YAW_STRENGTH_REAR;
        float ROLL_ANG;
        float MAX_SPEED_MPS;
        float STRAFE_SCALEY;
        float STRAFE_SCALEX;
        float YAW_LIMIT_REAR;
        float TURN_BOOST_SPEED;
        float PITCH_SLOW_DOWN_RATE;
        float DRIVE_SPEED;
        float ROLL_ALIGN_SCALE;
        float SAME_ALIGN_SCALE;
        bool SCALE_STEERING;
    };
    // Original scalar reference contracts, inlined in the SimpleChopper chain.
    float& PITCH_ANG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->PITCH_ANG; }
    float& PITCH_ALIGN_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->PITCH_ALIGN_SCALE; }
    float& ROLL_ANG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->ROLL_ANG; }
    float& ROLL_ALIGN_SCALE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->ROLL_ALIGN_SCALE; }
    float& MAX_SPEED_MPS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MAX_SPEED_MPS; }
    // PC 0068AC50.
    static unsigned int ClassKey() { return 0x5D898EE7u; }
    // PC 0068AC40.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 006963A0.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 00696320; original explicit key constructor.
    chopperspecs(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(108);
    }

    // PC 0068AC30; explicit original destructor calls the Instance base destructor.
    ~chopperspecs() {}

};

} }

static_assert(sizeof(Attrib::Gen::chopperspecs::_LayoutStruct)==108,"PC chopperspecs layout");
