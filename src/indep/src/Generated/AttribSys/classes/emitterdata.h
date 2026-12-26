#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

enum eTEG_ParticleTextures;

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

    ~emitterdata() {}

    const char* const& CollectionName() const;
    const ParticleTextureRecord& Texture() const;
    float& SpreadAngle() const;
    float& StartDelay() const;
    bool& StartDelayRandomVariance() const;
    float& OnCycle() const;
    float& OnCycleVariance() const;
    float& OffCycle() const;
    float& OffCycleVariance() const;

    bool& IsOneShot() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IsOneShot; }

    unsigned int& Color1() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Color1; }
    unsigned int& Color2() const;
    unsigned int& Color3() const;
    unsigned int& Color4() const;
    UMath::Vector4& Size() const;

    UMath::Vector4& KeyPositions() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->KeyPositions; }

    UMath::Vector4& RelativeAngle() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RelativeAngle; }

    float& Drag() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Drag; }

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
    emitterdata(const Collection* collection, unsigned int msg_port, UTL::COM::IUnknown* owner);
};
} }

namespace Attrib { namespace Gen {

inline emitterdata::emitterdata(const Collection* collection,unsigned int msg_port,UTL::COM::IUnknown* owner)
    : Instance(collection,msg_port,owner)
{
    if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(280);
}
} }

inline UMath::Vector4& Attrib::Gen::emitterdata::AccelDelta() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelDelta; }

inline UMath::Vector4& Attrib::Gen::emitterdata::AccelStart() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelStart; }

inline signed char& Attrib::Gen::emitterdata::AlphaToKillAt() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AlphaToKillAt; }

inline EffectParticleConstraint& Attrib::Gen::emitterdata::AxisConstraint() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->AxisConstraint; }

inline const char* const& Attrib::Gen::emitterdata::CollectionName() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName; }

inline unsigned int& Attrib::Gen::emitterdata::Color2() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Color2; }

inline unsigned int& Attrib::Gen::emitterdata::Color3() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Color3; }

inline unsigned int& Attrib::Gen::emitterdata::Color4() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Color4; }

inline bool& Attrib::Gen::emitterdata::EliminateUnnecessaryRandomness() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->EliminateUnnecessaryRandomness; }

inline float& Attrib::Gen::emitterdata::Gravity() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Gravity; }

inline float& Attrib::Gen::emitterdata::InitialAngleRange() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->InitialAngleRange; }

inline float& Attrib::Gen::emitterdata::Life() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Life; }

inline float& Attrib::Gen::emitterdata::LifeVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->LifeVariance; }

inline float& Attrib::Gen::emitterdata::MotionInherit() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->MotionInherit; }

inline float& Attrib::Gen::emitterdata::MotionInheritVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->MotionInheritVariance; }

inline int& Attrib::Gen::emitterdata::MotionLive() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->MotionLive; }

inline bool& Attrib::Gen::emitterdata::NoKillAtAlpha() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->NoKillAtAlpha; }

inline float& Attrib::Gen::emitterdata::NumParticles() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->NumParticles; }

inline float& Attrib::Gen::emitterdata::NumParticlesVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->NumParticlesVariance; }

inline float& Attrib::Gen::emitterdata::OffCycle() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OffCycle; }

inline float& Attrib::Gen::emitterdata::OffCycleVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OffCycleVariance; }

inline float& Attrib::Gen::emitterdata::OnCycle() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OnCycle; }

inline float& Attrib::Gen::emitterdata::OnCycleVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->OnCycleVariance; }

inline int& Attrib::Gen::emitterdata::RandomRotationDirection() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->RandomRotationDirection; }

inline float& Attrib::Gen::emitterdata::RotationVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->RotationVariance; }

inline UMath::Vector4& Attrib::Gen::emitterdata::Size() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Size; }

inline float& Attrib::Gen::emitterdata::Speed() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Speed; }

inline float& Attrib::Gen::emitterdata::SpeedVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SpeedVariance; }

inline float& Attrib::Gen::emitterdata::SpreadAngle() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SpreadAngle; }

inline int& Attrib::Gen::emitterdata::SpreadAsDisc() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SpreadAsDisc; }

inline float& Attrib::Gen::emitterdata::StartDelay() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->StartDelay; }

inline bool& Attrib::Gen::emitterdata::StartDelayRandomVariance() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->StartDelayRandomVariance; }

inline const ParticleTextureRecord& Attrib::Gen::emitterdata::Texture() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Texture; }

inline UMath::Vector4& Attrib::Gen::emitterdata::VelocityDelta() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VelocityDelta; }

inline UMath::Vector4& Attrib::Gen::emitterdata::VelocityStart() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VelocityStart; }

inline UMath::Vector4& Attrib::Gen::emitterdata::VolumeCenter() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VolumeCenter; }

inline UMath::Vector4& Attrib::Gen::emitterdata::VolumeExtent() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->VolumeExtent; }
