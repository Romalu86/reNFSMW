#include "../WCollision.h"
#include <cstring>

float pcCollisionVertexScale=0.0078125f;

// Complete inlined constructor in native7839C9..7839D8. The original object
// has exactly112 named bytes; no additional geometry or ownership is added.
WCollisionObject::WCollisionObject() { std::memset(this,0,sizeof(*this)); }
static_assert(sizeof(WCollisionObject)==0x70,"Native collision object allocation");

float WCollisionInstance::CalcSphericalRadius() const
{
    float extent = fInvPosRadius.w > fInvMatRow2Length.w ? fInvPosRadius.w : fInvMatRow2Length.w;
    extent = extent > fHeight ? extent : fHeight;
    return extent > fInvMatRow0Width.w ? extent : fInvMatRow0Width.w;
}
const char* WCollisionInstance::GetName() const
{
    return "<unnamed>";
}
void WCollisionInstance::SetOrientation(const UMath::Matrix4& orientation)
{
    UMath::Matrix4 inverse = orientation;
    ::OrthoInverse(inverse);
    fFlags |= 1;
    fInvMatRow0Width.x = inverse.v0.x;
    fInvMatRow0Width.y = inverse.v0.y;
    fInvMatRow0Width.z = inverse.v0.z;
    fInvMatRow2Length.x = inverse.v2.x;
    fInvMatRow2Length.y = inverse.v2.y;
    fInvMatRow2Length.z = inverse.v2.z;
    fInvPosRadius.x = inverse.v3.x;
    fInvPosRadius.y = inverse.v3.y;
    fInvPosRadius.z = inverse.v3.z;
}
WCollisionInstance::WCollisionInstance(const WCollisionArticle* article)
    : CARP::CollisionInstance(article)
{
    SetOrientation(UMath::Matrix4::kIdentity);
    fIterStamp = 0;
    fRenderInstanceInd = 0;
    fCollisionArticle = 0;
    fHeight = 0.0f;
    fFlags = 3;
    fInvPosRadius = UMath::Vector4::kIdentity;
    fInvMatRow2Length = fInvPosRadius;
    fInvMatRow0Width = fInvPosRadius;
}

// PC00763110..0076319E; original native binding provisional.
void WCollisionInstance::CalcPosition(UMath::Vector3& pos) const
{
    pos.x = static_cast<float>((-(fInvMatRow0Width.x * fInvPosRadius.x) - fInvMatRow0Width.y * fInvPosRadius.y) - fInvMatRow0Width.z * fInvPosRadius.z);
    const double coefficient=fInvPosRadius.x;
    pos.z = static_cast<float>((-(coefficient * fInvMatRow2Length.x) - fInvMatRow2Length.y * fInvPosRadius.y) - fInvMatRow2Length.z * fInvPosRadius.z);
    if (NeedsCrossProduct())
    {
        UMath::Vector4 upVec;
        PcCrossUMathVector4XYZ(fInvMatRow2Length, fInvMatRow0Width, upVec);
        pos.y = static_cast<float>((-(upVec.x * fInvPosRadius.x) - upVec.y * fInvPosRadius.y) - upVec.z * fInvPosRadius.z);
    }
    else
        pos.y = -fInvPosRadius.y;
}

// PC007632B0..00763347; original native binding provisional.
void WCollisionInstance::MakeMatrix(UMath::Matrix4& m, bool addXLate) const
{
    m.v0.x = fInvMatRow0Width.x;
    m.v0.y = fInvMatRow0Width.y;
    m.v0.z = fInvMatRow0Width.z;
    m.v0.w = 0.0f;
    if (NeedsCrossProduct())
        PcCrossUMathVector4XYZ(fInvMatRow2Length, fInvMatRow0Width, m.v1);
    else
    {
        m.v1.x = 0.0f;
        m.v1.y = 1.0f;
        m.v1.z = 0.0f;
    }
    m.v1.w = 0.0f;
    m.v2.x = fInvMatRow2Length.x;
    m.v2.y = fInvMatRow2Length.y;
    m.v2.z = fInvMatRow2Length.z;
    m.v2.w = 0.0f;
    if (addXLate)
    {
        m.v3.x = fInvPosRadius.x;
        m.v3.y = fInvPosRadius.y;
        m.v3.z = fInvPosRadius.z;
    }
    else
    {
        m.v3.x = 0.0f;
        m.v3.y = 0.0f;
        m.v3.z = 0.0f;
    }
    m.v3.w = 1.0f;
}

#include "../../Sim/SimSurface.h"

// PC00763960..007639AD. Surface identifiers are replaced in place by PC pointers.
void WCollisionArticle::PcResolveSurfaceReferences()
{
    if(fResolvedFlag) return;
    for(int i=0;i<fNumSurfaces;++i)
    {
        unsigned int* entries=reinterpret_cast<unsigned int*>(
            reinterpret_cast<unsigned char*>(this)+16+fStripsSize+fEdgesSize);
        UCrc32 name(entries[i]);
        entries[i]=reinterpret_cast<unsigned int>(SimSurface::Lookup(name));
    }
    fResolvedFlag=1;
}
