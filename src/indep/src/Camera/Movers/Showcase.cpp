#include "../../camera/CameraMover.hpp"
#include "../../../../pc/src/ecstasy/eViewPlat.hpp"

static bVector3 gPhoto_CarPosBias(2.0f, 0.0f, 0.0f, 0.0f); // Original raw009C5FFC, native008EE2C0.


ShowcaseCameraMover::ShowcaseCameraMover(int view_id,CameraAnchor* car,bool mirror)
    : CameraMover(view_id,CM_SHOWCASE),pCar(car)
{
    pCamera->ClearVelocity();
    SetFromTweakables();
    if (mirror) mLatAng=-mLatAng;
    BuildPhotoCameraMatrix();
}


ShowcaseCameraMover::~ShowcaseCameraMover() {}


void ShowcaseCameraMover::SetFromTweakables()
{
    mLatAng=90.0f; mUpAng=10.0f; mDist=5.0f;
    mCarPosBias.x=gPhoto_CarPosBias.x;
    mCarPosBias.y=gPhoto_CarPosBias.y;
    mCarPosBias.z=gPhoto_CarPosBias.z;
    mFOV=90.0f; mFd=0.0f; mDOF=0.0f;
}


void ShowcaseCameraMover::SetShowcaseCameraParams(float lat_ang,float up_ang,float dist,float carpos_bias_x,float carpos_bias_y,float carpos_bias_z,float fov,float fd,float dof)
{
    mLatAng=lat_ang; mUpAng=up_ang; mDist=dist;
    mCarPosBias.x=carpos_bias_x; mCarPosBias.y=carpos_bias_y; mCarPosBias.z=carpos_bias_z;
    mFOV=fov; mFd=fd; mDOF=dof;
}


void ShowcaseCameraMover::ResetState()
{
    pCamera->ClearVelocity();
}


void ShowcaseCameraMover::Update(float elapsed_time)
{
    BuildPhotoCameraMatrix();
    if (!Camera::StopUpdating) {
        const int angle=static_cast<int>(static_cast<long long>(static_cast<float>(mFOV)*65536.0f));
        pCamera->SetFieldOfView(static_cast<unsigned short>(angle/360));
        pCamera->SetDepthOfField(mDOF);
        pCamera->SetFocalDistance(mFd);
    }
    pCamera->SetCameraMatrix(mCameraMatrix,elapsed_time);
}

#pragma optimize("y", off)
void ShowcaseCameraMover::BuildPhotoCameraMatrix()
{
    bMatrix4 orientation;
    PcCopyMatrix4(&orientation,pCar->GetGeometryOrientation());
    { const bVector4 value = {0.0f,0.0f,1.0f,0.0f}; orientation.v2 = value; }
    orientation.v0.z=0.0f;
    orientation.v1.z=0.0f;
    PcCrossVector3(reinterpret_cast<bVector3*>(&orientation.v0),reinterpret_cast<const bVector3*>(&orientation.v1),reinterpret_cast<const bVector3*>(&orientation.v2));
    PcCrossVector3(reinterpret_cast<bVector3*>(&orientation.v1),reinterpret_cast<const bVector3*>(&orientation.v2),reinterpret_cast<const bVector3*>(&orientation.v0));
    PcNormalizeVector4XYZ(&orientation.v0,&orientation.v0);
    PcNormalizeVector4XYZ(&orientation.v1,&orientation.v1);
    bVector3 bias;
    bMulMatrix(&bias,&orientation,&mCarPosBias);
    const bVector3* position=pCar->GetGeometryPosition();
    bVector3 target(bias.x+position->x, bias.y+position->y, bias.z+position->z, 0.0f);
    const int horizontal=static_cast<int>(mLatAng*65536.0f)/360;
    float horizontalSin,horizontalCos;
    bSinCos(&horizontalSin,&horizontalCos,static_cast<unsigned short>(horizontal));
    if (mUpAng<3.0f) mUpAng=3.0f;
    const int vertical=static_cast<int>(mUpAng*65536.0f)/360;
    float verticalSin,verticalCos;
    bSinCos(&verticalSin,&verticalCos,static_cast<unsigned short>(vertical));
    const bVector3 offset(horizontalCos*mDist, horizontalSin*mDist, verticalSin*mDist, 0.0f);
    bVector3 eye;
    bMulMatrix(&eye,&orientation,&offset);
    eye.x+=target.x;
    eye.y+=target.y;
    eye.z+=target.z;
    const bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
    bMatrix4 matrix;
    BuildGraphicsLookAtMatrix(&matrix,&eye,&target,&up);
    MinGapTopology(&matrix,pCar->GetGeometryPosition());
    mCameraMatrix=matrix;
}
#pragma optimize("", on)
