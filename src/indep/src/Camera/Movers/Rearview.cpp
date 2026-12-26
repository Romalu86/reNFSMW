#include "../../Identifiers/EngineLimits.hpp"
#include "../../camera/CameraMover.hpp"
#include "../../frontend/Database/FEDatabase.hpp"
#include "../../ecstasy/eMath.hpp"
void ApplyCameraShake(int nViewID,bMatrix4* pMatrix);

RearViewMirrorCameraMover::RearViewMirrorCameraMover(int view_id,CameraAnchor* car)
    : CameraMover(view_id,CM_REAR_VIEW_MIRROR),pCar(car)
{
    pCamera->SetRenderDash(0);
}

RearViewMirrorCameraMover::~RearViewMirrorCameraMover() {}

float RVMnearz=0.75f;
float RVMfarz=192.0f;
static bVector3 RVMOffsetInCar(0.0f, 0.5f, 0.0f, 0.0f);

#pragma inline_depth(0)
void RearViewMirrorCameraMover::Update(float elapsed)
{
    if (!FEDatabase->GetOptionsSettings()->TheGameplaySettings.RearviewOn) return;
    const bVector3* position=pCar->GetGeometryPosition();
    bMatrix4 translation={{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},{0.0f,0.0f,1.0f,0.0f},{-position->x,-position->y,-position->z,1.0f}};
    bMatrix4 orientation;
    PcCopyMatrix4(&orientation,pCar->GetGeometryOrientation());
    bMatrix4 rotated;
    bTransposeMatrix(&rotated,&orientation);
    eRotateX(&rotated,&rotated,B_ANGLE_QUARTER_TURN);
    eRotateY(&rotated,&rotated,B_ANGLE_QUARTER_TURN);
    eRotateZ(&rotated,&rotated,0);
    bMatrix4 matrix;
    eMulMatrix(&matrix,&translation,&rotated);
    matrix.v3.x+=RVMOffsetInCar.x;
    matrix.v3.y+=RVMOffsetInCar.y;
    matrix.v3.z+=RVMOffsetInCar.z;
    pCamera->SetFieldOfView(20000);
    pCamera->SetNearZ(RVMnearz);
    pCamera->SetFarZ(RVMfarz);
    ApplyCameraShake(ViewID,&matrix);
    pCamera->SetCameraMatrix(matrix,elapsed);
}
#pragma inline_depth()
