#pragma once
#include "../../libs/support/utility/UMath.h"

// Original OBB declaration raw19:012051EC. All176 bytes have their original
// named members, including the literal original pad[11]. No invented padding.
class OBB
{
public:
    enum eShape { BOX=1, SPHERE=2 };
    OBB();
    ~OBB();
    void Reset(const UMath::Matrix4& orientation,const UMath::Vector3& pos,const UMath::Vector3& dimensions);
    void Reset(const UMath::Vector3& pos,float radius);
    bool CheckOBBOverlap(OBB* other);
    bool CheckOBBOverlapAndFindIntersection(OBB* other);
private:
    UMath::Vector4 position;
    UMath::Vector4 normal[3];
    UMath::Vector4 extent[3];
    UMath::Vector4 collision_point;
    UMath::Vector4 collision_normal;
    union { float best_projected_interval; float penetration_depth; };
    char shape;
    char pad[11];
    UMath::Vector4 dimension;
    static bool BoxVsBox(OBB* obbA,OBB* obbB,OBB* result);
    static bool SphereVsBox(OBB* sphereA,OBB* boxB,OBB* result);
    static bool SphereVsSphere(OBB* a,OBB* b,OBB* result);
};
static_assert(sizeof(OBB)==176,"Observed native OBB stack record");
