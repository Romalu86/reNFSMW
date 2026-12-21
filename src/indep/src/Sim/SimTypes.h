#pragma once
#include <cstddef>
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/FastMem.h"
namespace Attrib { class Collection; }
struct HSIMABLE__;
typedef HSIMABLE__* HSIMABLE;
// Original DriverClass enum, raw PS2 FDR0 006F78D4; no implementation credit.
enum DriverClass { DRIVER_HUMAN=0, DRIVER_TRAFFIC=1, DRIVER_COP=2, DRIVER_RACER=3, DRIVER_NONE=4, DRIVER_REMOTE=6 };
namespace Sim { namespace Collision {
struct Info
{
    enum CollisionType { NONE=0, OBJECT=1, WORLD=2, GROUND=3 };
    Info();
    CollisionType Type() const { return static_cast<CollisionType>(type); }
    static void* operator new(std::size_t);
    static void operator delete(void*, std::size_t);
    static void* operator new(std::size_t, void*);
    static void operator delete(void*, void*);
    static void* operator new(std::size_t, const char*);
    static void operator delete(void*, const char*);
    static void operator delete(void*, std::size_t, const char*);
    UMath::Vector3 position;
    const Attrib::Collection* objAsurface;
    UMath::Vector3 normal;
    int type : 3;
    int objAImmobile : 1;
    int objADetached : 1;
    int objBImmobile : 1;
    int objBDetached : 1;
    int sliding : 1;
    int unused : 24;
    UMath::Vector3 closingVel;
    float force;
    UMath::Vector3 armA;
    HSIMABLE objA;
    UMath::Vector3 armB;
    HSIMABLE objB;
    UMath::Vector3 objAVel;
    float impulseA;
    UMath::Vector3 objBVel;
    float impulseB;
    UMath::Vector3 slidingVel;
    const Attrib::Collection* objBsurface;
};
} }
typedef Sim::Collision::Info COLLISION_INFO;

// Native0068A2D0..0068A3D8. Only the low eight flag bits are cleared;
// the original unused24-bit member is not initialized by this constructor.
inline Sim::Collision::Info::Info()
{
    position=UMath::Vector3::kZero;
    objAsurface=0;
    normal=UMath::Vector3::kZero;
    type=NONE;
    objAImmobile=0;
    objADetached=0;
    objBImmobile=0;
    objBDetached=0;
    sliding=0;
    closingVel=UMath::Vector3::kZero;
    force=0.0f;
    armA=UMath::Vector3::kZero;
    objA=0;
    armB=UMath::Vector3::kZero;
    objB=0;
    objAVel=UMath::Vector3::kZero;
    impulseA=0.0f;
    objBVel=UMath::Vector3::kZero;
    impulseB=0.0f;
    slidingVel=UMath::Vector3::kZero;
    objBsurface=0;
}

// Original InputControls declaration. PC size 0x24; bool members are at +0x20/+0x21.
struct InputControls {
    InputControls();
    float fBanking;
    float fSteering;
    float fSteeringVertical;
    float fStrafeVertical;
    float fStrafeHorizontal;
    float fGas;
    float fBrake;
    float fHandBrake;
    bool fActionButton;
    bool fNOS;
};


inline InputControls::InputControls()
{
    fBanking=0.0f;
    fSteering=0.0f;
    fSteeringVertical=0.0f;
    fStrafeVertical=0.0f;
    fStrafeHorizontal=0.0f;
    fGas=0.0f;
    fBrake=0.0f;
    fHandBrake=0.0f;
    fActionButton=false;
    fNOS=false;
}

#include <cstdint>
#include "../../libs/support/utility/UCrc.h"
class IRigidBody;
class SimCollisionMap {
public:
    void Clear();
    void Intersect(const SimCollisionMap&);
    void Union(const SimCollisionMap&);
    void Differences(const SimCollisionMap&);
    void Additions(const SimCollisionMap&);
    bool TestBit(unsigned int) const;
    void SetBit(unsigned int);
    bool CollisionWithAny() const;
    bool CollisionWithOrderedBody(int) const;
    bool CollisionWithRB(int) const;
    bool CollisionWithSRB(int) const;
    void SetCollisionWithRB(int);
    void SetCollisionWithSRB(int);
    IRigidBody* GetRB(int) const;
    IRigidBody* GetSRB(int) const;
    IRigidBody* GetOrderedBody(int) const;
private:
    std::uint64_t fBitMap[3];
};
namespace Sim {
class Param {
public:
    Param();
    Param(UCrc32,UCrc32,const void*);
    Param(const Param&);
    Param& operator=(const Param&);
    UCrc32 GetType() const;
    UCrc32 GetName() const;
    const void* GetData() const;
private:
    UCrc32 mType,mName;
    const void* mData;
    unsigned int pad; // Literal original named member in raw record006F78BC.
};
}


inline void SimCollisionMap::Clear() { fBitMap[0]=0;fBitMap[1]=0;fBitMap[2]=0; }


inline bool SimCollisionMap::TestBit(unsigned int index) const { return ((fBitMap[index>>6]>>(index&63))&1u)!=0; }


inline bool SimCollisionMap::CollisionWithAny() const { for(int i=0;i<3;++i) if(fBitMap[i]!=0) return true;
    return false; }


inline bool SimCollisionMap::CollisionWithOrderedBody(int index) const { return TestBit(static_cast<unsigned int>(index)); }

inline Sim::Param::Param() : mType(0u),mName(0u),mData(0)
{
}

inline Sim::Param::Param(const Param& from)
    : mType(from.mType),mName(from.mName),mData(from.mData)
{
}

// Native VehicleParams004105E0 and typed conversion00689849..0068987A.
// The original pad member is not copied or initialized by these operations.
inline Sim::Param::Param(UCrc32 type, UCrc32 name, const void* data)
    : mType(type), mName(name), mData(data)
{
}

inline UCrc32 Sim::Param::GetType() const { return mType; }
inline UCrc32 Sim::Param::GetName() const { return mName; }
inline const void* Sim::Param::GetData() const { return mData; }


inline void SimCollisionMap::SetBit(unsigned int index)
{
    fBitMap[index>>6]|=std::uint64_t(1)<<(index&63u);
}


inline void SimCollisionMap::SetCollisionWithSRB(int index)
{
    const unsigned int bit=static_cast<unsigned int>(index)+64u;
    fBitMap[bit>>6]|=std::uint64_t(1)<<(bit&63u);
}
