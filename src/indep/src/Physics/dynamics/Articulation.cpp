#include "../Dynamics.h"
#include "../../Debug/Debugable.h"
#include "../../../libs/support/utility/UVector.h"
#include "../../../libs/support/utility/UStandard.h"
#include "../../../libs/support/utility/FastMem.h"
#include "../../../bware/inc/bList.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "../../physics/dynamics/collision.h"
#include <cmath>
#include <cstddef>

float VU0_Atan2(float,float);

namespace Dynamics { namespace Articulation {

// Original CPP-local types. No PS2 padding or speculative virtual slots.
struct HJOINT__ { int unused; };
typedef HJOINT__* HJOINT;
enum eJointFlags { JF_NONE=0, JF_IMMOBILE_MALE=1, JF_IMMOBILE_FEMALE=2 };
enum eConstraint { PRISMATIC=0, HYPERBOLIC=1, CONICAL=2 };

// Original CPP-local type, FDR7 00A06CB8. Its two-vector constructor is
// retained in SetFulcrum's original own source lines39..72.
class Quaternion : public UMath::Vector4
{
public:
    Quaternion() {}
    Quaternion(const UMath::Vector3& from,const UMath::Vector3& to);
};

class Lever : public Debugable
{
public:
    Lever(IEntity* ientity, const UMath::Vector3& arm, bool immobile);
    const IEntity* GetEntity() const;
    IEntity* GetEntity();
    bool IsImmobile() const;
    const UMath::Vector3& GetArm() const;
    void SetFulcrum(const UVector3&, bool);
    virtual void OnDebugDraw();
private:
    UVector3 mArm;
    IEntity* mEntity;
    bool mImmoblie; // Original spelling.
};

class Constraint  : public Debugable
{
public:
    class List : public UTL::Std::list<Constraint*, _type_list> {};
    Constraint(const UMath::Matrix4& orient, float minTheta, float maxTheta,
               Lever& female, Lever& male, const UMath::Vector3& post,
               eConstraint type);
    void Resolve(const UVector3&);
    virtual void OnDebugDraw();
    // Original allocation members; native new has the nullable allocation
    // branch, expressed with noexcept for current C++ compilers.
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size) noexcept
    { if(memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
protected:
    bool React(const UVector3& joint_collision_normal,
               const UVector3& joint_collision_point,const UVector3& joint_fulcrum,
               float deltaA,const Quaternion& joint_rotation,
               const Quaternion& joint_rotationInv);
    void Rotate(Lever& lever,const Quaternion& joint_rotation,
                const Quaternion& joint_rotationInv,const UVector3& joint_fulcrum,
                float angle);
private:
    UMath::Quaternion mOrientation;
    UVector3 mInnerN;
    UVector3 mInnerR;
    UVector3 mOuterN;
    UVector3 mOuterR;
    Lever& mFemale;
    Lever& mMale;
    UVector3 mPost;
    float mInnerA;
    float mOuterA;
    bool mEnabled;
    eConstraint mType;
};

class Joint  : public bTNode<Joint>, public Debugable
{
public:
    Joint(IEntity* female, const UMath::Vector3& female_arm,
          IEntity* male, const UMath::Vector3& male_arm, eJointFlags flags);
    ~Joint();
    void Resolve();
    void AddConstraint(IEntity* female, const UMath::Matrix4& orient,
                       float minTheta, float maxTheta,
                       const UMath::Vector3& post, eConstraint type);
    virtual void OnDebugDraw();
    HJOINT GetHandle() const;
    bool Owns(const IEntity* rb) const;
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size) noexcept
    { if(memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
private:
    Lever mFemale;
    Lever mMale;
    HJOINT mHandle;
    static HJOINT mNextHandle;
    Constraint::List mConstraints;
};

class JoinList : public bTList<Joint>
{
public:
    Joint* Find(HJOINT hjoint);
};

static_assert(sizeof(Constraint)==0x68,"Native articulation constraint allocation");
static_assert(sizeof(Joint)==0x4c,"Native articulation joint allocation");

// Raw original static symbols: FDR7 00A08D34 and 00A1681C.
HJOINT Joint::mNextHandle = reinterpret_cast<HJOINT>(1); // PC 008EE4C0
static JoinList Joints;                                // PC 0091132C

// PC 0048AD40..0048AE26. Preserve the native near-opposite-vector branch,
// including its four-component normalization of the cross product with w=0.
Quaternion::Quaternion(const UMath::Vector3& from,const UMath::Vector3& to)
{
    const float projection=(static_cast<float>(from.z)*to.z+
                                   static_cast<float>(from.y)*to.y)+
                                   static_cast<float>(from.x)*to.x;
    const float roundedProjection=static_cast<float>(projection);
    if(projection>=1.0f)
    {
        z=0.0f;y=0.0f;x=0.0f;w=1.0f;
        return;
    }
    UMath::Vector3 axis;
    PcCrossUMathVector3(from,to,axis);
    if(roundedProjection<-0.999989986419677734375f)
    {
        x=axis.x;y=axis.y;z=axis.z;w=0.0f;
        NormalizeUMathVector4InPlace(*this);
        return;
    }
    const float length=rsqrt(static_cast<float>(
        (static_cast<float>(roundedProjection)+1.0f)*2.0f));
    const float inverseLength=1.0f/length;
    x=static_cast<float>(static_cast<float>(axis.x)*inverseLength);
    y=static_cast<float>(static_cast<float>(axis.y)*inverseLength);
    z=static_cast<float>(static_cast<float>(axis.z)*inverseLength);
    w=static_cast<float>(length*0.5f);
}

// PC 0048AF30..0048B06C. Rotation is optional; repositioning always follows
// the current orientation, including when the lever is declared immobile.
void Lever::SetFulcrum(const UVector3& fulcrum,bool rotate)
{
    if(rotate)
    {
        UVector3 arm;
        PcRotateVector3ByMatrix4(mArm,mEntity->GetRotation(),arm);
        if(arm.Normalize()>0.0f)
        {
            const UMath::Vector3& position=mEntity->GetPosition();
            UVector3 arm2(
                static_cast<float>(static_cast<float>(fulcrum.x)-position.x),
                static_cast<float>(static_cast<float>(fulcrum.y)-position.y),
                static_cast<float>(static_cast<float>(fulcrum.z)-position.z));
            if(arm2.Normalize()!=0.0f)
            {
                Quaternion q(arm,arm2),q2;
                PcMultiplyQuaternionsReversed(
                    reinterpret_cast<const bQuaternion*>(&mEntity->GetOrientation()),
                    reinterpret_cast<const bQuaternion*>(&q),
                    reinterpret_cast<bQuaternion*>(&q2));
                mEntity->SetOrientation(q2);
            }
        }
    }
    UVector3 arm;
    PcRotateVector3ByMatrix4(mArm,mEntity->GetRotation(),arm);
    UVector3 position(
        static_cast<float>(static_cast<float>(fulcrum.x)-arm.x),
        static_cast<float>(static_cast<float>(fulcrum.y)-arm.y),
        static_cast<float>(static_cast<float>(fulcrum.z)-arm.z));
    mEntity->SetPosition(position);
}

// PC 0048B190..0048B28A. Sine uses the extended angle; cosine uses the
// actual float spill before the three ordered quaternion products.
void Constraint::Rotate(Lever& lever,const Quaternion& joint_rotation,
    const Quaternion& joint_rotationInv,const UVector3& joint_fulcrum,float angle)
{
    IEntity* entity=lever.GetEntity();
    const float radians=(static_cast<float>(angle)*0.5f)*6.283185482025146484375f;
    const float roundedRadians=static_cast<float>(radians);
    const float sine=std::sin(radians);
    Quaternion yaw;
    yaw.w=static_cast<float>(std::cos(static_cast<float>(roundedRadians)));
    yaw.x=static_cast<float>(0.0f*sine);
    yaw.y=static_cast<float>(sine);
    yaw.z=static_cast<float>(0.0f*sine);
    Quaternion tmp,result;
    PcMultiplyQuaternionsReversed(
        reinterpret_cast<const bQuaternion*>(&entity->GetOrientation()),
        reinterpret_cast<const bQuaternion*>(&joint_rotationInv),
        reinterpret_cast<bQuaternion*>(&tmp));
    PcMultiplyQuaternionsReversed(reinterpret_cast<const bQuaternion*>(&tmp),
        reinterpret_cast<const bQuaternion*>(&yaw),reinterpret_cast<bQuaternion*>(&result));
    PcMultiplyQuaternionsReversed(reinterpret_cast<const bQuaternion*>(&result),
        reinterpret_cast<const bQuaternion*>(&joint_rotation),reinterpret_cast<bQuaternion*>(&tmp));
    PcNormalizeUMathVector4(tmp,tmp);
    entity->SetOrientation(tmp);
    UVector3 arm;
    PcRotateVector3ByMatrix4(lever.GetArm(),lever.GetEntity()->GetRotation(),arm);
    UVector3 position(
        static_cast<float>(static_cast<float>(joint_fulcrum.x)-arm.x),
        static_cast<float>(static_cast<float>(joint_fulcrum.y)-arm.y),
        static_cast<float>(static_cast<float>(joint_fulcrum.z)-arm.z));
    lever.GetEntity()->SetPosition(position);
}

// PC 0048B290..0048B59A. The original function reports true in every
// branch, even if its moment response produces no velocity change.
bool Constraint::React(const UVector3& joint_collision_normal,
    const UVector3& joint_collision_point,const UVector3& joint_fulcrum,
    float deltaA,const Quaternion& joint_rotation,const Quaternion& joint_rotationInv)
{
    IEntity* female=mFemale.GetEntity();
    IEntity* male=mMale.GetEntity();
    if(mFemale.IsImmobile())
    {
        Rotate(mMale,joint_rotation,joint_rotationInv,joint_fulcrum,deltaA);
        UVector3 av(male->GetAngularVelocity());
        VU0_v3quatrotate(joint_rotationInv,av,av);
        if(static_cast<long double>(av.y)*deltaA<0.0f)
        {
            av.y=0.0f;
            VU0_v3quatrotate(joint_rotation,av,av);
            male->SetAngularVelocity(av);
        }
    }
    else if(mMale.IsImmobile())
    {
        Rotate(mFemale,joint_rotation,joint_rotationInv,joint_fulcrum,-deltaA);
        UVector3 av(female->GetAngularVelocity());
        VU0_v3quatrotate(joint_rotationInv,av,av);
        if(static_cast<long double>(av.y)*deltaA>0.0f)
        {
            av.y=0.0f;
            VU0_v3quatrotate(joint_rotation,av,av);
            female->SetAngularVelocity(av);
        }
    }
    else
    {
        const float firstFemaleMass=female->GetMass();
        const float maleMass=male->GetMass();
        const float weight_opp=static_cast<float>(static_cast<long double>(firstFemaleMass)/
            (static_cast<long double>(female->GetMass())+maleMass));
        Rotate(mFemale,joint_rotation,joint_rotationInv,joint_fulcrum,
            static_cast<float>(-((1.0L-weight_opp)*deltaA)));
        Rotate(mMale,joint_rotation,joint_rotationInv,joint_fulcrum,
            static_cast<float>(static_cast<long double>(weight_opp)*deltaA));
        Collision::Plane plane;
        plane.normal=joint_collision_normal;
        VU0_v3quatrotate(joint_rotation,plane.normal,plane.normal);
        VU0_v3quatrotate_xlate(joint_rotation,joint_collision_point,joint_fulcrum,plane.point);
        Collision::Moment mo_female(female);
        mo_female.MakeImmobile(mFemale.IsImmobile(),0.0f);
        Collision::Moment mo_male(male);
        mo_male.MakeImmobile(mMale.IsImmobile(),0.0f);
        if(mo_male.React(mo_female,plane,32))
        {
            female->SetLinearVelocity(mo_female.GetLinearVelocity());
            female->SetAngularVelocity(mo_female.GetAngularVelocity());
            male->SetLinearVelocity(mo_male.GetLinearVelocity());
            male->SetAngularVelocity(mo_male.GetAngularVelocity());
        }
    }
    return true;
}

// PC 0048C270..0048C540. All three original constraint modes retain their
// ordered pitch/roll frame construction and inner-before-outer angle tests.
void Constraint::Resolve(const UVector3& joint_fulcrum)
{
    if(!mEnabled)
        return;
    IEntity* female=mFemale.GetEntity();
    IEntity* male=mMale.GetEntity();
    const UMath::Vector3 position=male->GetPosition();
    const UMath::Vector3& arm=mMale.GetArm();
    UVector3 opp_point(
        static_cast<float>(static_cast<long double>(arm.x)+mPost.x),
        static_cast<float>(static_cast<long double>(arm.y)+mPost.y),
        static_cast<float>(static_cast<long double>(arm.z)+mPost.z));
    UVector3 rotated;
    PcRotateVector3ByMatrix4(opp_point,male->GetRotation(),rotated);
    const long double worldX=static_cast<long double>(rotated.x)+position.x;
    const long double worldY=static_cast<long double>(rotated.y)+position.y;
    const float worldZ=static_cast<float>(static_cast<long double>(rotated.z)+position.z);
    opp_point.x=static_cast<float>(worldX-joint_fulcrum.x);
    opp_point.y=static_cast<float>(worldY-joint_fulcrum.y);
    opp_point.z=static_cast<float>(static_cast<long double>(worldZ)-joint_fulcrum.z);
    const UMath::Vector4& anchorOrient=female->GetOrientation();
    Quaternion joint_rotation,joint_rotationInv;
    PcMultiplyQuaternionsReversed(reinterpret_cast<const bQuaternion*>(&mOrientation),
        reinterpret_cast<const bQuaternion*>(&anchorOrient),
        reinterpret_cast<bQuaternion*>(&joint_rotation));
    joint_rotationInv.x=-joint_rotation.x;
    joint_rotationInv.y=-joint_rotation.y;
    joint_rotationInv.z=-joint_rotation.z;
    joint_rotationInv.w=joint_rotation.w;
    if(mType!=PRISMATIC)
    {
        UVector3 pt;
        VU0_v3quatrotate(joint_rotationInv,opp_point,pt);
        const long double pitchRadians=(static_cast<long double>(VU0_Atan2(pt.y,pt.z))*-0.5f)*
                                         6.283185482025146484375f;
        const float pitchSine=static_cast<float>(std::sin(pitchRadians));
        Quaternion pitch;
        pitch.x=pitchSine;
        pitch.w=static_cast<float>(std::cos(pitchRadians));
        pitch.y=static_cast<float>(static_cast<long double>(pitchSine)*0.0f);
        pitch.z=static_cast<float>(static_cast<long double>(pitchSine)*0.0f);
        if(mType==CONICAL)
        {
            const long double rollRadians=(static_cast<long double>(VU0_Atan2(pt.y,pt.x))*0.5f)*
                                            6.283185482025146484375f;
            const float roundedRollRadians=static_cast<float>(rollRadians);
            const long double rollSine=std::sin(rollRadians);
            Quaternion roll;
            roll.w=static_cast<float>(std::cos(static_cast<long double>(roundedRollRadians)));
            roll.x=static_cast<float>(0.0f*rollSine);
            roll.y=static_cast<float>(0.0f*rollSine);
            roll.z=static_cast<float>(rollSine);
            PcMultiplyQuaternionsReversed(reinterpret_cast<const bQuaternion*>(&pitch),
                reinterpret_cast<const bQuaternion*>(&roll),reinterpret_cast<bQuaternion*>(&pitch));
        }
        Quaternion m;
        PcMultiplyQuaternionsReversed(reinterpret_cast<const bQuaternion*>(&pitch),
            reinterpret_cast<const bQuaternion*>(&mOrientation),reinterpret_cast<bQuaternion*>(&m));
        PcMultiplyQuaternionsReversed(reinterpret_cast<const bQuaternion*>(&m),
            reinterpret_cast<const bQuaternion*>(&anchorOrient),reinterpret_cast<bQuaternion*>(&joint_rotation));
        joint_rotationInv.x=-joint_rotation.x;
        joint_rotationInv.y=-joint_rotation.y;
        joint_rotationInv.z=-joint_rotation.z;
        joint_rotationInv.w=joint_rotation.w;
    }
    VU0_v3quatrotate(joint_rotationInv,opp_point,opp_point);
    const long double angle_yaw=VU0_Atan2(opp_point.x,opp_point.z);
    if(angle_yaw>mInnerA)
        React(mInnerN,mInnerR,joint_fulcrum,
            static_cast<float>(static_cast<long double>(mInnerA)-angle_yaw),
            joint_rotation,joint_rotationInv);
    else if(angle_yaw<-static_cast<long double>(mOuterA))
        React(mOuterN,mOuterR,joint_fulcrum,
            static_cast<float>(-static_cast<long double>(mOuterA)-angle_yaw),
            joint_rotation,joint_rotationInv);
}

// PC 0048C5D0..0048C8E5. Preserve the actual virtual call order, both
// lever adjustments, moment solver choice, then every registered constraint.
void Joint::Resolve()
{
    IEntity* male=mMale.GetEntity();
    IEntity* female=mFemale.GetEntity();
    if(!female || !male || (mFemale.IsImmobile() && mMale.IsImmobile()))
        return;
    UVector3 position(female->GetPosition());
    UVector3 pos0(mFemale.GetArm());
    UVector3 rotated;
    PcRotateVector3ByMatrix4(pos0,female->GetRotation(),rotated);
    pos0.x=static_cast<float>(static_cast<long double>(rotated.x)+position.x);
    pos0.y=static_cast<float>(static_cast<long double>(rotated.y)+position.y);
    pos0.z=static_cast<float>(static_cast<long double>(rotated.z)+position.z);
    position=male->GetPosition();
    UVector3 pos1(mMale.GetArm());
    PcRotateVector3ByMatrix4(pos1,male->GetRotation(),rotated);
    pos1.x=static_cast<float>(static_cast<long double>(rotated.x)+position.x);
    pos1.y=static_cast<float>(static_cast<long double>(rotated.y)+position.y);
    pos1.z=static_cast<float>(static_cast<long double>(rotated.z)+position.z);
    long double m0;
    if(mMale.IsImmobile())
        m0=0.0f;
    else if(mFemale.IsImmobile())
        m0=1.0f;
    else
    {
        const float firstFemaleMass=female->GetMass();
        const float maleMass=male->GetMass();
        m0=static_cast<long double>(firstFemaleMass)/
            (static_cast<long double>(female->GetMass())+maleMass);
    }
    const long double m1=1.0L-m0;
    const float maleX=static_cast<float>(static_cast<long double>(pos1.x)*m1);
    const float maleY=static_cast<float>(static_cast<long double>(pos1.y)*m1);
    const float maleZ=static_cast<float>(static_cast<long double>(pos1.z)*m1);
    const float femaleX=static_cast<float>(static_cast<long double>(pos0.x)*m0);
    const float femaleY=static_cast<float>(static_cast<long double>(pos0.y)*m0);
    const long double femaleZ=static_cast<long double>(pos0.z)*m0;
    UVector3 fulcrum(
        static_cast<float>(static_cast<long double>(femaleX)+maleX),
        static_cast<float>(static_cast<long double>(femaleY)+maleY),
        static_cast<float>(femaleZ+maleZ));
    mFemale.SetFulcrum(fulcrum,!mFemale.IsImmobile());
    mMale.SetFulcrum(fulcrum,!mMale.IsImmobile());
    Collision::Joint joint;
    joint.fulcrum=fulcrum;
    if(mMale.IsImmobile())
    {
        Collision::Moment mo(female);
        if(mo.React(joint,32))
        {
            female->SetLinearVelocity(mo.GetLinearVelocity());
            female->SetAngularVelocity(mo.GetAngularVelocity());
        }
    }
    else if(mFemale.IsImmobile())
    {
        Collision::Moment mo(male);
        if(mo.React(joint,32))
        {
            male->SetLinearVelocity(mo.GetLinearVelocity());
            male->SetAngularVelocity(mo.GetAngularVelocity());
        }
    }
    else
    {
        Collision::Moment mo0(female),mo1(male);
        if(mo0.React(mo1,joint,32))
        {
            female->SetLinearVelocity(mo0.GetLinearVelocity());
            female->SetAngularVelocity(mo0.GetAngularVelocity());
            male->SetLinearVelocity(mo1.GetLinearVelocity());
            male->SetAngularVelocity(mo1.GetAngularVelocity());
        }
    }
    for(Constraint::List::iterator iter=mConstraints.begin();iter!=mConstraints.end();++iter)
        (*iter)->Resolve(fulcrum);
}

// PC 004873B0..004873DE; repeated inline in the independently bound Joint ctor.
Lever::Lever(IEntity* ientity, const UMath::Vector3& arm, bool immobile)
    : mArm(arm), mEntity(ientity), mImmoblie(immobile)
{
}

// The two native standalone pointer getters are indistinguishable by bytes.
// These original overloads are mapped to separate, typed own inline consumers.
const IEntity* Lever::GetEntity() const { return mEntity; }
IEntity* Lever::GetEntity() { return mEntity; }

// PC 004873F0..004873F4 and 00487410..00487414, respectively.
bool Lever::IsImmobile() const { return mImmoblie; }
const UMath::Vector3& Lever::GetArm() const { return mArm; }

// PC 004874E0..004874E1; installed original OnDebugDraw slot, release no-op.
void Lever::OnDebugDraw() {}

// PC 0048CB90..0048CC20. The namespace HJOINT__ has its original four-byte
// unused member; incrementing the opaque handle advances the native value by4.
// The original Constraint::List uses the restored native list representation.
Joint::Joint(IEntity* female, const UMath::Vector3& female_arm,
             IEntity* male, const UMath::Vector3& male_arm, eJointFlags flags)
    : mFemale(female, female_arm, (flags & JF_IMMOBILE_FEMALE) != 0),
      mMale(male, male_arm, (flags & JF_IMMOBILE_MALE) != 0),
      mHandle(mNextHandle++)
{
}

// PC 0048CA40..0048CAF1. Constraint deletion precedes ordinary implicit
// destruction of the list nodes/sentinel. No clear/destructor adaptation.
Joint::~Joint()
{
    for (Constraint::List::iterator iter = mConstraints.begin();
         iter != mConstraints.end(); ++iter)
        delete *iter;
}

// PC 004874C0..004874D8, including the shared true-return tail.
bool Joint::Owns(const IEntity* rb) const
{ if (rb==mFemale.GetEntity() || rb==mMale.GetEntity()) return true; return false; }

// PC 004874A0..004874A4.
HJOINT Joint::GetHandle() const { return mHandle; }

// PC 004874B0..004874B1; proven installed original slot, release no-op.
void Joint::OnDebugDraw() {}

// PC 0048B070..0048B18A. Extended temporaries express actual x87 register
// stages; fields and the explicit outer cosine spill preserve float rounding.
Constraint::Constraint(const UMath::Matrix4& orient, float minTheta, float maxTheta,
                       Lever& female, Lever& male, const UMath::Vector3& post,
                       eConstraint type)
    : mInnerN(), mInnerR(), mOuterN(), mOuterR(), mFemale(female), mMale(male),
      mPost(post), mInnerA(minTheta * 0.00277777784503996372222900390625f),
      mOuterA(maxTheta * 0.00277777784503996372222900390625f), mEnabled(true), mType(type)
{
    UMath::Matrix4ToQuaternion(orient, mOrientation);
    long double result = rsqrt(static_cast<float>(
        (static_cast<long double>(post.x) * post.x +
         static_cast<long double>(post.y) * post.y) +
        static_cast<long double>(post.z) * post.z));

    long double innerAngle = static_cast<long double>(mInnerA) * 6.283185482025146484375f;
    mInnerN.y = 0.0f;
    mInnerR.y = 0.0f;
    long double innerCosine = std::cos(innerAngle);
    mInnerN.x = static_cast<float>(-innerCosine);
    long double innerSine = std::sin(innerAngle);
    mInnerN.z = static_cast<float>(innerSine);
    mInnerR.x = static_cast<float>(innerSine * result);
    mInnerR.z = static_cast<float>(innerCosine * result);

    long double outerAngle = static_cast<long double>(mOuterA) * 6.283185482025146484375f;
    mOuterN.y = 0.0f;
    mOuterR.y = 0.0f;
    float roundedOuterCosine = static_cast<float>(std::cos(outerAngle));
    mOuterN.x = roundedOuterCosine;
    long double outerSine = std::sin(outerAngle);
    mOuterN.z = static_cast<float>(outerSine);
    mOuterR.x = static_cast<float>(-(outerSine * result));
    mOuterR.z = static_cast<float>(static_cast<long double>(roundedOuterCosine) * result);
}

// PC 004874F0..004874F1; full native release body at the installed slot.
void Constraint::OnDebugDraw() {}

// PC 0048D050..0048D198. Constraint is the fully proved native 104-byte
// value class. Its allocation and typed list insertion preserve the original
// nullable allocation and node ownership behavior.
void Joint::AddConstraint(IEntity* female, const UMath::Matrix4& orient,
                          float minTheta, float maxTheta,
                          const UMath::Vector3& post, eConstraint type)
{
    if (female == mFemale.GetEntity())
        mConstraints.push_back(new Constraint(orient, minTheta, maxTheta,
                                               mFemale, mMale, post, type));
    else
        mConstraints.push_back(new Constraint(orient, minTheta, maxTheta,
                                               mMale, mFemale, post, type));
}

// PC 0048AE30..0048AE62, including the false-return tail. Original own
// CPP definition lines184..191 are retained inside Constrain and Release.
Joint* JoinList::Find(HJOINT hjoint)
{
    for (Joint* joint = GetHead(); joint != EndOfList(); joint = joint->GetNext())
        if (joint->GetHandle() == hjoint)
            return joint;
    return 0;
}

// PC 0048AE80..0048AED5. Both own IsJoined overloads have independent named
// RBSmackable callers; no label is assigned merely from identical signatures.
bool IsJoined(const IEntity* rb0, const IEntity* rb1)
{
    for (Joint* joint = Joints.GetHead(); joint != Joints.EndOfList();
         joint = joint->GetNext())
        if (joint->Owns(rb0) && joint->Owns(rb1))
            return true;
    return false;
}

// PC 0048AEE0..0048AF24.
bool IsJoined(const IEntity* rb)
{
    for (Joint* joint = Joints.GetHead(); joint != Joints.EndOfList();
         joint = joint->GetNext())
        if (joint->Owns(rb))
            return true;
    return false;
}

// PC 0048CD20..0048CD86. Preserve the next pointer before callback/delete.
void Release(IEntity* rb0)
{
    Joint* joint = Joints.GetHead();
    while (joint != Joints.EndOfList())
    {
        Joint* next_joint = joint->GetNext();
        if (joint->Owns(rb0))
        {
            joint->Remove();
            delete joint;
        }
        joint = next_joint;
    }
}

// PC 0048CB30..0048CB8C.
void Release(HJOINT hJoint)
{
    Joint* joint = Joints.Find(hJoint);
    if (joint)
    {
        joint->Remove();
        delete joint;
    }
}

// PC 0048CDD0..0048CE6D. Existing joints for both entities are released
// before allocation. The native path does not recover from a null new result.
HJOINT Create(IEntity* female,const UMath::Vector3& female_arm,
    IEntity* male,const UMath::Vector3& male_arm,eJointFlags flags)
{
    Release(female);
    Release(male);
    Joint* joint=new Joint(female,female_arm,male,male_arm,flags);
    Joints.AddTail(joint);
    return joint->GetHandle();
}

// PC 0048CE70..0048D00E. Both attachment arms are derived from the complete
// inverse world transforms before allocation and insertion in Joints.
HJOINT Create(IEntity* female,IEntity* male,const UMath::Vector3& worldpos,eJointFlags flags)
{
    Release(female);
    Release(male);
    UMath::Matrix4 matrix0=female->GetRotation();
    const UMath::Vector3& position0=female->GetPosition();
    matrix0.v3.x=position0.x;matrix0.v3.y=position0.y;matrix0.v3.z=position0.z;matrix0.v3.w=1.0f;
    ::OrthoInverse(matrix0);
    UMath::Matrix4 matrix1=male->GetRotation();
    const UMath::Vector3& position1=male->GetPosition();
    matrix1.v3.x=position1.x;matrix1.v3.y=position1.y;matrix1.v3.z=position1.z;matrix1.v3.w=1.0f;
    ::OrthoInverse(matrix1);
    UMath::Vector3 lever0,lever1;
    PcTransformPoint3ByMatrix4(worldpos,matrix0,lever0);
    PcTransformPoint3ByMatrix4(worldpos,matrix1,lever1);
    Joint* joint=new Joint(female,lever0,male,lever1,flags);
    Joints.AddTail(joint);
    return joint->GetHandle();
}

// PC 0048D1A0..0048D1FD.
void Constrain(HJOINT hJoint, IEntity* female, const UMath::Matrix4& orient,
               float minTheta, float maxTheta, const UMath::Vector3& post,
               eConstraint type)
{
    Joint* joint = Joints.Find(hJoint);
    if (joint)
        joint->AddConstraint(female, orient, minTheta, maxTheta, post, type);
}

// PC 0048C910..0048C94E. The complete original per-joint dependency is
// restored above; this wrapper remains the already-accounted source body.
void Resolve()
{
    for (Joint* joint = Joints.GetHead(); joint != Joints.EndOfList();
         joint = joint->GetNext())
        joint->Resolve();
}

} }
