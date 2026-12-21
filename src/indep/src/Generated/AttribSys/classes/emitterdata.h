#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"
// Original record declarations needed by this original generated consumer.
// This moves the identical prior CPP-local Texture record; declaration credit0.
enum eTEG_ParticleTextures;
static_assert(sizeof(eTEG_ParticleTextures) == 4, "Particle texture hash width");
struct ParticleTextureRecord { eTEG_ParticleTextures mEnum; unsigned int mIndex; };
enum EffectParticleAnimation {
    ANIMATE_PARTICLE_NONE=0, ANIMATE_PARTICLE_2x2=2, ANIMATE_PARTICLE_4x4=4,
    ANIMATE_PARTICLE_8x8=8, ANIMATE_PARTICLE_16x16=16
};
struct ParticleAnimationInfo {
    EffectParticleAnimation AnimType;
    unsigned char FPS,RandomStartFrame;
};
enum EffectParticleConstraint {
    CONSTRAIN_PARTICLE_NONE=0,CONSTRAIN_PARTICLE_XY_AXIS=6,
    CONSTRAIN_PARTICLE_XZ_AXIS=5,CONSTRAIN_PARTICLE_YZ_AXIS=3,
    CONSTRAIN_PARTICLE_CAMERA=8
};
namespace Attrib { namespace Gen {
class emitterdata : public Instance
{
public:
    // PC layout280 differs from PS2 layout292 only in the four boolean widths.
    struct _LayoutStruct {
        UMath::Vector4 VelocityStart,AccelDelta,RelativeAngle,VelocityDelta;
        UMath::Vector4 Size,KeyPositions,VolumeExtent,AccelStart,VolumeCenter;
        ParticleAnimationInfo TextureAnimation;
        ParticleTextureRecord Texture;
        const char* CollectionName;
        float InitialAngleRange,Drag;
        unsigned int Color1,Color3,Color4;
        float OnCycle,Life,NumParticlesVariance,NumParticles;
        EffectParticleConstraint AxisConstraint;
        float OnCycleVariance,OffCycleVariance,FarClip,OffCycle,RotationVariance;
        int MotionLive;
        unsigned int Color2;
        float LifeVariance,MotionInherit,Speed,StartDelay,SpreadAngle;
        int RandomRotationDirection;
        float SpeedVariance,MotionInheritVariance,Gravity;
        int SpreadAsDisc;
        signed char AlphaToKillAt;
        bool NoKillAtAlpha,IsOneShot,StartDelayRandomVariance,EliminateUnnecessaryRandomness;
    };
    // PC0050C404..0050C415: explicit original temporary cleanup.
    ~emitterdata() {}
    // Original declarations: FDR11 records00C6F74C/758/770.
    const char* const& CollectionName() const;
    const ParticleTextureRecord& Texture() const;
    float& SpreadAngle() const;
    float& StartDelay() const;
    bool& StartDelayRandomVariance() const;
    float& OnCycle() const;
    float& OnCycleVariance() const;
    float& OffCycle() const;
    float& OffCycleVariance() const;
    // PC004FD8A0; original own-header line531.
    bool& IsOneShot() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IsOneShot; }
    // PC004FD820; original own-header line494.
    unsigned int& Color1() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Color1; }
    unsigned int& Color2() const;
    unsigned int& Color3() const;
    unsigned int& Color4() const;
    UMath::Vector4& Size() const;
    // PC004FD8B0; original own-header line535.
    UMath::Vector4& KeyPositions() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->KeyPositions; }
    // PC004FD990; original own-header line592.
    UMath::Vector4& RelativeAngle() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RelativeAngle; }
    // PC004FD860; original own-header line510.
    float& Drag() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Drag; }
    // PC004FDA30; original own-header line634.
    const ParticleAnimationInfo& TextureAnimation() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TextureAnimation; }
    UMath::Vector4& AccelDelta() const;
    UMath::Vector4& AccelStart() const;
    signed char& AlphaToKillAt() const;
    EffectParticleConstraint& AxisConstraint() const;
    bool& EliminateUnnecessaryRandomness() const;
    float& Gravity() const;
    float& InitialAngleRange() const;
    float& Life() const;
    float& LifeVariance() const;
    float& MotionInherit() const;
    float& MotionInheritVariance() const;
    int& MotionLive() const;
    bool& NoKillAtAlpha() const;
    float& NumParticles() const;
    float& NumParticlesVariance() const;
    int& RandomRotationDirection() const;
    float& RotationVariance() const;
    float& Speed() const;
    float& SpeedVariance() const;
    int& SpreadAsDisc() const;
    UMath::Vector4& VelocityDelta() const;
    UMath::Vector4& VelocityStart() const;
    UMath::Vector4& VolumeCenter() const;
    UMath::Vector4& VolumeExtent() const;
    emitterdata(const Collection*, unsigned int, UTL::COM::IUnknown*);
};
} }
// R08 original generated constructor.
namespace Attrib { namespace Gen {
// PC004FD750..004FD7B6; original emitterdata.h line21.
inline emitterdata::emitterdata(const Collection* collection,unsigned int msg_port,UTL::COM::IUnknown* owner)
    : Instance(collection,msg_port,owner)
{
    if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(280);
}
} }

// R25: complete PC getters admitted with explicit provisional definition ownership.

// PC004FD7D0..004FD7D7; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::AccelDelta() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelDelta; }

// PC004FD7E0..004FD7E7; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::AccelStart() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelStart; }

// PC004FD7F0..004FD7F9; original definition ownership is provisional.
inline signed char& Attrib::Gen::emitterdata::AlphaToKillAt() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AlphaToKillAt; }

// PC004FD800..004FD809; original definition ownership is provisional.
inline EffectParticleConstraint& Attrib::Gen::emitterdata::AxisConstraint() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AxisConstraint; }

// PC004FD810..004FD819; original definition ownership is provisional.
inline const char* const& Attrib::Gen::emitterdata::CollectionName() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName; }

// PC004FD830..004FD839; original definition ownership is provisional.
inline unsigned int& Attrib::Gen::emitterdata::Color2() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Color2; }

// PC004FD840..004FD849; original definition ownership is provisional.
inline unsigned int& Attrib::Gen::emitterdata::Color3() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Color3; }

// PC004FD850..004FD859; original definition ownership is provisional.
inline unsigned int& Attrib::Gen::emitterdata::Color4() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Color4; }

// PC004FD870..004FD879; original definition ownership is provisional.
inline bool& Attrib::Gen::emitterdata::EliminateUnnecessaryRandomness() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->EliminateUnnecessaryRandomness; }

// PC004FD880..004FD889; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::Gravity() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Gravity; }

// PC004FD890..004FD899; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::InitialAngleRange() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->InitialAngleRange; }

// PC004FD8C0..004FD8C9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::Life() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Life; }

// PC004FD8D0..004FD8D9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::LifeVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->LifeVariance; }

// PC004FD8E0..004FD8E9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::MotionInherit() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->MotionInherit; }

// PC004FD8F0..004FD8F9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::MotionInheritVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->MotionInheritVariance; }

// PC004FD900..004FD909; original definition ownership is provisional.
inline int& Attrib::Gen::emitterdata::MotionLive() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->MotionLive; }

// PC004FD910..004FD919; original definition ownership is provisional.
inline bool& Attrib::Gen::emitterdata::NoKillAtAlpha() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->NoKillAtAlpha; }

// PC004FD920..004FD929; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::NumParticles() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->NumParticles; }

// PC004FD930..004FD939; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::NumParticlesVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->NumParticlesVariance; }

// PC004FD940..004FD949; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::OffCycle() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OffCycle; }

// PC004FD950..004FD959; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::OffCycleVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OffCycleVariance; }

// PC004FD960..004FD969; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::OnCycle() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OnCycle; }

// PC004FD970..004FD979; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::OnCycleVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OnCycleVariance; }

// PC004FD980..004FD989; original definition ownership is provisional.
inline int& Attrib::Gen::emitterdata::RandomRotationDirection() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->RandomRotationDirection; }

// PC004FD9A0..004FD9A9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::RotationVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->RotationVariance; }

// PC004FD9B0..004FD9B7; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::Size() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Size; }

// PC004FD9C0..004FD9C9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::Speed() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Speed; }

// PC004FD9D0..004FD9D9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::SpeedVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SpeedVariance; }

// PC004FD9E0..004FD9E9; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::SpreadAngle() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SpreadAngle; }

// PC004FD9F0..004FD9F9; original definition ownership is provisional.
inline int& Attrib::Gen::emitterdata::SpreadAsDisc() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SpreadAsDisc; }

// PC004FDA00..004FDA09; original definition ownership is provisional.
inline float& Attrib::Gen::emitterdata::StartDelay() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->StartDelay; }

// PC004FDA10..004FDA19; original definition ownership is provisional.
inline bool& Attrib::Gen::emitterdata::StartDelayRandomVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->StartDelayRandomVariance; }

// PC004FDA20..004FDA29; original definition ownership is provisional.
inline const ParticleTextureRecord& Attrib::Gen::emitterdata::Texture() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Texture; }

// PC004FDA40..004FDA47; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::VelocityDelta() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VelocityDelta; }

// PC004FDA50..004FDA54; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::VelocityStart() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VelocityStart; }

// PC004FDA60..004FDA69; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::VolumeCenter() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VolumeCenter; }

// PC004FDA70..004FDA77; original definition ownership is provisional.
inline UMath::Vector4& Attrib::Gen::emitterdata::VolumeExtent() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VolumeExtent; }
