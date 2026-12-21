#pragma once
#include "../Sim/SimConn.h"
#include "../../libs/support/utility/UMath.h"
#include "../../bware/inc/bMath.hpp"

namespace Attrib { class Collection; }
namespace WorldConn {

class Reference
{
public:
    explicit Reference(unsigned int worldid);
    Reference(const Reference& other);
    ~Reference();
    void Set(unsigned int worldid);
    void Lock();
    void Unlock();
    bool IsValid() const;
    void operator=(const Reference& other);
    void operator=(unsigned int worldid);
    unsigned int GetWorldID() const { return mWorldID; }
    const bMatrix4* GetMatrix() const { return mMatrix; }
    const bVector3* GetVelocity() const { return mVelocity; }
    const bVector3* GetAcceleration() const { return mAcceleration; }
private:
    unsigned int mWorldID;
    const bMatrix4* mMatrix;
    const bVector3* mVelocity;
    const bVector3* mAcceleration;
};

class Pkt_Body_Open : public Sim::Packet
{
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("WorldBodyConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Body_Open); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Body_Open");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Body_Open() {}
    Pkt_Body_Open(unsigned int id, const UMath::Matrix4& matrix);
    UMath::Matrix4 mMatrix;
    unsigned int mID;
};

// Full native inline0067B5A6..0067B5C3; no extra packet state is present.
inline WorldConn::Pkt_Body_Open::Pkt_Body_Open(unsigned int id, const UMath::Matrix4& matrix)
    : mMatrix(matrix), mID(id)
{
}

class Pkt_Body_Send : public Sim::Packet
{
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("World_UpdateBody");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Body_Send); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Body_Send");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Body_Send() {}
    Pkt_Body_Send(unsigned int id, const UMath::Matrix4& matrix);
    UMath::Matrix4 mMatrix;
    unsigned int mID;
};

// Full native inline00685F1D..00685F44: inherited packet vptr, matrix, then ID.
inline WorldConn::Pkt_Body_Send::Pkt_Body_Send(unsigned int id, const UMath::Matrix4& matrix)
    : mMatrix(matrix), mID(id)
{
}

class Pkt_Body_Service : public Sim::Packet
{
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("WorldBodyConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Body_Service); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Body_Service");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Body_Service() {}
    Pkt_Body_Service() : mMatrix(UMath::Matrix4::kIdentity) {}
    void SetMatrix(const UMath::Matrix4& matrix) { mMatrix=matrix; }
    void SetVelocity(const UMath::Vector3& velocity) { mVelocity=velocity; }
    UMath::Matrix4 mMatrix;
    UMath::Vector3 mVelocity;
};

class Pkt_Effect_Open : public Sim::Packet
{
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("WorldEffectConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Effect_Open); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Effect_Open");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Effect_Open() {}
    Pkt_Effect_Open(const Attrib::Collection* group, unsigned int owner,
        const Attrib::Collection* ownerAttributes, const Attrib::Collection* context,
        unsigned int actee);
    const Attrib::Collection* mEffectGroup;
    unsigned int mOwner;
    const Attrib::Collection* mOwnerAttributes;
    const Attrib::Collection* mContext;
    unsigned int mActee;
};

class Pkt_Effect_Send : public Sim::Packet
{
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("World_OneShotEffect");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Effect_Send); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Effect_Send");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Effect_Send() {}
    Pkt_Effect_Send(const Attrib::Collection* group, const UMath::Vector3& position,
        const UMath::Vector3& magnitude, unsigned int owner,
        const Attrib::Collection* ownerAttributes, const Attrib::Collection* context,
        unsigned int actee);
    UMath::Vector3 mPosition;
    unsigned int mOwner;
    UMath::Vector3 mMagnitude;
    const Attrib::Collection* mEffectGroup;
    const Attrib::Collection* mOwnerAttributes;
    const Attrib::Collection* mContext;
    unsigned int mActee;
};

class Pkt_Effect_Service : public Sim::Packet
{
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("WorldEffectConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Effect_Service); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Effect_Service");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Effect_Service() {}
    Pkt_Effect_Service()
        : mPosition(UMath::Vector3::kZero), mTracking(false),
          mMagnitude(UMath::Vector3::kZero) {}
    void SetPosition(const UMath::Vector3& position);
    void SetMagnitude(const UMath::Vector3& magnitude);
    void SetTracking(bool tracking);
    UMath::Vector3 mPosition;
    bool mTracking;
    UMath::Vector3 mMagnitude;
};

void InitServices();
void RestoreServices();
void UpdateServices(float dT);

}

inline WorldConn::Pkt_Effect_Open::Pkt_Effect_Open(
    const Attrib::Collection* group, unsigned int owner,
    const Attrib::Collection* ownerAttributes, const Attrib::Collection* context,
    unsigned int actee)
    : mEffectGroup(group), mOwner(owner), mOwnerAttributes(ownerAttributes),
      mContext(context), mActee(actee)
{
}

inline WorldConn::Pkt_Effect_Send::Pkt_Effect_Send(
    const Attrib::Collection* group, const UMath::Vector3& position,
    const UMath::Vector3& magnitude, unsigned int owner,
    const Attrib::Collection* ownerAttributes, const Attrib::Collection* context,
    unsigned int actee)
    : mPosition(position), mOwner(owner), mMagnitude(magnitude),
      mEffectGroup(group), mOwnerAttributes(ownerAttributes), mContext(context),
      mActee(actee)
{
}

inline void WorldConn::Pkt_Effect_Service::SetPosition(const UMath::Vector3& position)
{
    mPosition = position;
}

inline void WorldConn::Pkt_Effect_Service::SetMagnitude(const UMath::Vector3& magnitude)
{
    mMagnitude = magnitude;
}

inline void WorldConn::Pkt_Effect_Service::SetTracking(bool tracking)
{
    mTracking = tracking;
}

inline bool WorldConn::Reference::IsValid() const
{
    return mMatrix != 0;
}
