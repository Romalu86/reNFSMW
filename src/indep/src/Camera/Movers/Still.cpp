#include "../../camera/CameraMover.hpp"

#include "../../ecstasy/eMath.hpp"


StillCameraMover::StillCameraMover(int view_id) : CameraMover(view_id,CM_STILL)
{
    {
        bVector3& dest=Eye;
        dest.z=dest.y=dest.x=1.0f;
    }
    {
        bVector3& dest=Look;
        dest.z=dest.y=dest.x=0.0f;
    }
    {
        bVector3& dest=Up;
        dest.y=dest.x=0.0f;
        dest.z=1.0f;
    }
    FOV=6000;
}


StillCameraMover::~StillCameraMover() {}


void StillCameraMover::Update(float elapsed_time)
{
    __declspec(align(16)) bVector3 eye,look,up;
    eye.x=Eye.x; eye.y=Eye.y; eye.z=Eye.z;
    look.x=Look.x; look.y=Look.y; look.z=Look.z;
    up.x=Up.x; up.y=Up.y; up.z=Up.z;
    const unsigned short fov=FOV;
    __declspec(align(16)) bMatrix4 matrix;
    eCreateLookAtMatrix(&matrix,eye,look,up);
    pCamera->SetFieldOfView(fov);
    pCamera->SetCameraMatrix(matrix,elapsed_time);
}
