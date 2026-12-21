#include <cmath>
#include "../../camera/CameraMover.hpp"
#include "../../ecstasy/eMath.hpp"
#include "../../../../pc/src/ecstasy/eViewPlat.hpp"

// PC 0046B980 | PS2 FindBestAngleGoal__20SelectCarCameraMoverff
float SelectCarCameraMover::FindBestAngleGoal(float start,float goal)
{
    float distance=std::fabs(start-goal);
    float plus=goal+360.0f;
    float plusDistance=std::fabs(start-plus);
    float minus=goal-360.0f;
    float minusDistance=std::fabs(start-minus);
    if (plusDistance<distance && plusDistance<minusDistance) return plus;
    if (minusDistance<distance && minusDistance<plusDistance) return minus;
    return goal;
}

// PC 0046B920 | PS2 SetCurrentOrientation__20SelectCarCameraMoverR8bVector3ffT1
void SelectCarCameraMover::SetCurrentOrientation(bVector3& orbit,float roll,float fov,bVector3& lookAt)
{
    CurrentCameraData.OrbitVAngle = orbit.x;
    CurrentCameraData.OrbitHAngle = orbit.y;
    CurrentCameraData.Radius = orbit.z;
    CurrentCameraData.RollAngle = roll;
    CurrentCameraData.FOV = fov;
    const float z = lookAt.z;
    const float y = lookAt.y;
    const float x = lookAt.x;
    CurrentCameraData.LookAt.x = x;
    CurrentCameraData.LookAt.y = y;
    CurrentCameraData.LookAt.z = z;
}

// PC 00476E70 | PS2 SetVRotateSpeed__20SelectCarCameraMoverf
void SelectCarCameraMover::SetVRotateSpeed(float f)
{
    if (ControlMode==0) return;
    if (ControlMode!=1) {
        StartAnimCameraData.RollAngle=CurrentCameraData.RollAngle;
        StartAnimCameraData.FOV=CurrentCameraData.FOV;
        GoalAnimCameraData.RollAngle=0.0f;
        GoalAnimCameraData.FOV=45.0f;
        StartAnimCameraData.LookAt=CurrentCameraData.LookAt;
        GoalAnimCameraData.LookAt.x=0.0f;
        GoalAnimCameraData.LookAt.y=0.0f;
        GoalAnimCameraData.LookAt.z=0.75f;
        GoalAnimCameraData.RollAngle=FindBestAngleGoal(StartAnimCameraData.RollAngle,GoalAnimCameraData.RollAngle);
        CurrentAnimationTime=0.0f;
        TotalAnimationTime=0.555f;
    }
    ControlMode=1;
    OrbitVSpeed=f;
}

// PC 00476F30 | PS2 SetHRotateSpeed__20SelectCarCameraMoverf
void SelectCarCameraMover::SetHRotateSpeed(float f)
{
    if (ControlMode==0) return;
    if (ControlMode!=1) {
        StartAnimCameraData.RollAngle=CurrentCameraData.RollAngle;
        StartAnimCameraData.FOV=CurrentCameraData.FOV;
        GoalAnimCameraData.RollAngle=0.0f;
        GoalAnimCameraData.FOV=45.0f;
        StartAnimCameraData.LookAt=CurrentCameraData.LookAt;
        GoalAnimCameraData.LookAt.x=0.0f;
        GoalAnimCameraData.LookAt.y=0.0f;
        GoalAnimCameraData.LookAt.z=0.75f;
        GoalAnimCameraData.RollAngle=FindBestAngleGoal(StartAnimCameraData.RollAngle,GoalAnimCameraData.RollAngle);
        CurrentAnimationTime=0.0f;
        TotalAnimationTime=0.555f;
    }
    ControlMode=1;
    OrbitHSpeed=f;
}

// PC 00476FF0 | PS2 SetZoomSpeed__20SelectCarCameraMoverf
void SelectCarCameraMover::SetZoomSpeed(float f)
{
    if (ControlMode==0) return;
    if (ControlMode!=1) {
        StartAnimCameraData.RollAngle=CurrentCameraData.RollAngle;
        StartAnimCameraData.FOV=CurrentCameraData.FOV;
        GoalAnimCameraData.RollAngle=0.0f;
        GoalAnimCameraData.FOV=45.0f;
        StartAnimCameraData.LookAt=CurrentCameraData.LookAt;
        GoalAnimCameraData.LookAt.x=0.0f;
        GoalAnimCameraData.LookAt.y=0.0f;
        GoalAnimCameraData.LookAt.z=0.75f;
        GoalAnimCameraData.RollAngle=FindBestAngleGoal(StartAnimCameraData.RollAngle,GoalAnimCameraData.RollAngle);
        CurrentAnimationTime=0.0f;
        TotalAnimationTime=0.555f;
    }
    ControlMode=1;
    RadiusSpeed=f;
}

// PC 004770B0 | PS2 SetDesiredOrientation__20SelectCarCameraMoverR8bVector3ffT1ffi
void SelectCarCameraMover::SetDesiredOrientation(bVector3& orbit,float roll,float fov,bVector3& lookAt,float animSpeed,float damping,int periods)
{
    ControlMode=0;
    StartAnimCameraData.OrbitVAngle=CurrentCameraData.OrbitVAngle;
    StartAnimCameraData.OrbitHAngle=CurrentCameraData.OrbitHAngle;
    StartAnimCameraData.Radius=CurrentCameraData.Radius;
    StartAnimCameraData.RollAngle=CurrentCameraData.RollAngle;
    StartAnimCameraData.FOV=CurrentCameraData.FOV;
    StartAnimCameraData.LookAt=CurrentCameraData.LookAt;
    GoalAnimCameraData.OrbitVAngle=CurrentCameraData.OrbitVAngle;
    GoalAnimCameraData.OrbitHAngle=CurrentCameraData.OrbitHAngle;
    GoalAnimCameraData.Radius=CurrentCameraData.Radius;
    GoalAnimCameraData.RollAngle=CurrentCameraData.RollAngle;
    GoalAnimCameraData.FOV=CurrentCameraData.FOV;
    GoalAnimCameraData.LookAt=CurrentCameraData.LookAt;
    GoalAnimCameraData.OrbitVAngle=orbit.x;
    GoalAnimCameraData.OrbitHAngle=orbit.y;
    GoalAnimCameraData.Radius=orbit.z;
    GoalAnimCameraData.RollAngle=roll;
    GoalAnimCameraData.FOV=fov;
    GoalAnimCameraData.LookAt=lookAt;
    Damping=damping;
    Periods=periods;
    GoalAnimCameraData.OrbitVAngle=FindBestAngleGoal(StartAnimCameraData.OrbitVAngle,GoalAnimCameraData.OrbitVAngle);
    GoalAnimCameraData.OrbitHAngle=FindBestAngleGoal(StartAnimCameraData.OrbitHAngle,GoalAnimCameraData.OrbitHAngle);
    GoalAnimCameraData.RollAngle=FindBestAngleGoal(StartAnimCameraData.RollAngle,GoalAnimCameraData.RollAngle);
    CurrentAnimationTime=0.0f;
    TotalAnimationTime=animSpeed;
}


SelectCarCameraMover::SelectCarCameraMover(int view_id) : CameraMover(view_id,CM_SELECT_CAR)
{
    ControlMode=1;
    LookingAtParts=0;
    CurrentCameraData.OrbitVAngle=0.0f;
    CurrentCameraData.OrbitHAngle=0.0f;
    CurrentCameraData.Radius=0.0f;
    CurrentCameraData.RollAngle=0.0f;
    CurrentCameraData.FOV=0.0f;
    CurrentCameraData.LookAt.x=0.0f;
    CurrentCameraData.LookAt.y=0.0f;
    CurrentCameraData.LookAt.z=0.0f;
    StartAnimCameraData=CurrentCameraData;
    GoalAnimCameraData=CurrentCameraData;
    RadiusSpeed=0.0f;
    OrbitVSpeed=0.0f;
    OrbitHSpeed=0.0f;
    CurrentAnimationTime=0.0f;
    TotalAnimationTime=1.0f;
    Damping=10.0f;
    Periods=2;
}


SelectCarCameraMover::~SelectCarCameraMover() {}

extern bool AllowUnrestrictedCarCamera;

#pragma inline_depth(0)
void SelectCarCameraMover::CreateCameraMatrix(bMatrix4* matrix,SelectCarCameraData* data)
{
    (*matrix).v0.x=1.0f;(*matrix).v0.y=0.0f;(*matrix).v0.z=0.0f;(*matrix).v0.w=0.0f;
    (*matrix).v1.x=0.0f;(*matrix).v1.y=1.0f;(*matrix).v1.z=0.0f;(*matrix).v1.w=0.0f;
    (*matrix).v2.x=0.0f;(*matrix).v2.y=0.0f;(*matrix).v2.z=1.0f;(*matrix).v2.w=0.0f;
    (*matrix).v3.x=0.0f;(*matrix).v3.y=0.0f;(*matrix).v3.z=0.0f;(*matrix).v3.w=1.0f;
    const unsigned short horizontal=static_cast<unsigned short>(static_cast<int>(
        static_cast<float>(data->OrbitHAngle)*65536.0f)/360);
    const unsigned short vertical=static_cast<unsigned short>(static_cast<int>(
        static_cast<float>(data->OrbitVAngle)*65536.0f)/360);
    eRotateZ(matrix,matrix,horizontal);
    eRotateX(matrix,matrix,vertical);
    bVector3 offset(0.0f, 0.0f, data->Radius, 0.0f);
    eTranslate(matrix,matrix,&offset);
    bMatrix4 inverse;
    eInvertTransformationMatrix(&inverse,matrix);
    bVector3 eye(inverse.v3.x, inverse.v3.y, inverse.v3.z, 0.0f);
    bVector3 up;
    const unsigned short bank=static_cast<unsigned short>(static_cast<int>(
        static_cast<float>(data->RollAngle)*65536.0f)/360);
    ComputeBankedUpVector(&up,&eye,&data->LookAt,bank);
    BuildGraphicsLookAtMatrix(matrix,&eye,&data->LookAt,&up);
}
#pragma inline_depth()

void SelectCarCameraMover::Update(float elapsed)
{
    if (ControlMode!=2)
    {
        CurrentAnimationTime+=elapsed;
        float progress=1.0f;
        if (TotalAnimationTime>0.0f && CurrentAnimationTime<TotalAnimationTime)
            progress=CurrentAnimationTime/TotalAnimationTime;
        const float phase=static_cast<float>(progress)*progress;
        const float blend=1.0f-std::cos(phase*(Periods+0.5f)*3.141592502593994f)*std::exp(-phase*Damping);
        if (ControlMode==1)
        {
            const float step=static_cast<float>(elapsed)*60.0f;
            CurrentCameraData.OrbitHAngle=static_cast<float>(CurrentCameraData.OrbitHAngle+step*OrbitHSpeed);
            float vertical=CurrentCameraData.OrbitVAngle+step*OrbitVSpeed;
            if (!AllowUnrestrictedCarCamera)
            {
                if (vertical>110.0f) vertical=110.0f;
                else if (vertical<94.5f) vertical=94.5f;
            }
            CurrentCameraData.OrbitVAngle=static_cast<float>(vertical);
            float radius=CurrentCameraData.Radius+step*RadiusSpeed*0.125f;
            if (!AllowUnrestrictedCarCamera)
            {
                if (radius>6.650000095367432f) radius=6.650000095367432f;
                else if (radius<4.650000095367432f) radius=4.650000095367432f;
            }
            CurrentCameraData.Radius=static_cast<float>(radius);
        }
        if (ControlMode==0 || ControlMode==1)
        {
            const float start=1.0f-blend;
            if (ControlMode==0)
            {
                CurrentCameraData.OrbitVAngle=static_cast<float>(start*StartAnimCameraData.OrbitVAngle+blend*GoalAnimCameraData.OrbitVAngle);
                CurrentCameraData.OrbitHAngle=static_cast<float>(start*StartAnimCameraData.OrbitHAngle+blend*GoalAnimCameraData.OrbitHAngle);
                CurrentCameraData.Radius=static_cast<float>(start*StartAnimCameraData.Radius+blend*GoalAnimCameraData.Radius);
            }
            CurrentCameraData.RollAngle=static_cast<float>(start*StartAnimCameraData.RollAngle+blend*GoalAnimCameraData.RollAngle);
            CurrentCameraData.FOV=static_cast<float>(start*StartAnimCameraData.FOV+blend*GoalAnimCameraData.FOV);
            const float dx=static_cast<float>(blend*(GoalAnimCameraData.LookAt.x-StartAnimCameraData.LookAt.x));
            const float dy=static_cast<float>(blend*(GoalAnimCameraData.LookAt.y-StartAnimCameraData.LookAt.y));
            const float dz=static_cast<float>(blend*(GoalAnimCameraData.LookAt.z-StartAnimCameraData.LookAt.z));
            CurrentCameraData.LookAt.x=StartAnimCameraData.LookAt.x+dx;
            CurrentCameraData.LookAt.y=StartAnimCameraData.LookAt.y+dy;
            CurrentCameraData.LookAt.z=StartAnimCameraData.LookAt.z+dz;
            if (CurrentCameraData.OrbitHAngle>360.0f) CurrentCameraData.OrbitHAngle-=360.0f;
            if (CurrentCameraData.OrbitHAngle<0.0f) CurrentCameraData.OrbitHAngle+=360.0f;
            if (ControlMode==0)
            {
                if (CurrentCameraData.RollAngle>360.0f) CurrentCameraData.RollAngle-=360.0f;
                if (CurrentCameraData.RollAngle<0.0f) CurrentCameraData.RollAngle+=360.0f;
                if (progress>=1.0f) ControlMode=2;
            }
        }
    }
    bMatrix4 matrix;
    CreateCameraMatrix(&matrix,&CurrentCameraData);
    pCamera->SetFieldOfView(static_cast<unsigned short>(static_cast<int>(
        static_cast<float>(CurrentCameraData.FOV)*65536.0f)/360));
    pCamera->SetTargetDistance(CurrentCameraData.Radius);
    pCamera->SetCameraMatrix(matrix,elapsed);
}
