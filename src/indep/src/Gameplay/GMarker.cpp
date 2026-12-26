#include "GMarker.h"

extern "C" void MATRIX4_multyrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm);

GMarker::GMarker(const unsigned int& markerKey)
    : GRuntimeInstance(markerKey, kGameplayObjType_Marker)
{
    const UMath::Vector3& evaluatedPosition = Position();
    UMath::Matrix4 rotMat = UMath::Matrix4::kIdentity;
    UMath::Vector3 initialVec;
    initialVec.x = 0.0f;
    initialVec.y = 0.0f;
    initialVec.z = 1.0f;
    MATRIX4_multyrot(&rotMat,
        static_cast<float>(static_cast<float>(Rotation()) * -0.0027777778450399637f),
        &rotMat);
    PcRotateVector3ByMatrix4(initialVec, rotMat, initialVec);
    UMath::Vector3 c;
    c.x = -evaluatedPosition.y;
    c.y = evaluatedPosition.z;
    c.z = evaluatedPosition.x;
    mPosition = c;
    mDirection = initialVec;
}

GMarker::~GMarker()
{
}
