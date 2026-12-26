#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../misc/Timer.hpp"

struct __declspec(align(16)) CameraParams
{
    bMatrix4 Matrix;
    bVector3 Position,Direction,Target;
    bVector4 NoiseFrequency1,NoiseAmplitude1,NoiseFrequency2,NoiseAmplitude2;
    float TargetDistance,FocalDistance,DepthOfField,NearZ,FarZ;
    unsigned short FieldOfView;
    float LB_height,SimTimeMultiplier;
    unsigned short DummyAngle;
};
struct JollyRancherResponsePacket
{
    volatile int UseMatrix,Pad1,Pad2,Pad3;
    volatile bMatrix4 CamMatrix;
    JollyRancherResponsePacket();
};

class Camera
{
    friend struct CameraMatrixLayout;
public:
    static int StopUpdating;
    static JollyRancherResponsePacket JollyRancherResponse;
    Camera(); Camera(const Camera& other);
    static void UpdateAll(float elapsed);
    void CommunicateWithJollyRancher(char* cameraname);
    bMatrix4* GetCameraMatrix();
    int GetRenderDash();
    float GetFocalDistance(); float GetDepthOfField();
    unsigned short GetFieldOfView();
    void ComputeEye(bVector4* eye);
    bMatrix4* GetWorldToCameraMatrix();
    bVector3* GetPosition(); bVector3* GetDirection(); bVector3* GetUpVec(); bVector3* GetTarget();
    unsigned short GetFov(); bVector3 GetPositionSimSpace();
    bVector3* GetPreviousPosition(); bVector3* GetPreviousDirection(); bVector3* GetPreviousTarget();
    unsigned short GetPreviousFov();
    bVector3* GetVelocityPosition(); bVector3* GetVelocityDirection(); bVector3* GetVelocityTarget();
    unsigned short GetVelocityFov(); unsigned int GetLastDisparateTime();
    void SetCameraMatrix(const bMatrix4& matrix,float fTime);
    void ClearVelocity(); void SetRenderDash(int value);
    void SetTargetDistance(float value); void SetFocalDistance(float value); void SetDepthOfField(float value);
    void SetFieldOfView(unsigned short value);
    void SetNoiseFrequency1(float x,float y,float z,float w);
    void SetNoiseFrequency1(bVector4* value);
    void SetNoiseFrequency1(float* value);
    void SetNoiseFrequency2(float x,float y,float z,float w);
    void SetNoiseFrequency2(bVector4* value);
    void SetNoiseFrequency2(float* value);
    void SetNoiseAmplitude1(float x,float y,float z,float w);
    void SetNoiseAmplitude1(bVector4* value);
    void SetNoiseAmplitude1(float* value);
    void SetNoiseAmplitude2(float x,float y,float z,float w);
    void SetNoiseAmplitude2(bVector4* value);
    void SetNoiseAmplitude2(float* value);
    void ApplyNoise(bMatrix4* p_matrix,float time,float intensity);
    void SetNearZ(float value); void SetFarZ(float value); float GetNearZ(); float GetFarZ();
    void SetLetterBox(float value); float GetLetterBox();
    void SetSimTimeMultiplier(float value); float GetSimTimeMultiplier();
    void ProjectNormalized(bVector3* pIn,bVector2* pOut);
    void UpdateSeeulatorTool();
private:
    unsigned short FovRelativeAngle(unsigned short angle);
    CameraParams CurrentKey,PreviousKey,VelocityKey;
    bool bClearVelocity;
    float ElapsedTime;
    int LastUpdateTime,LastDisparateTime,RenderDash;
};
float NoiseBase(int x);
float NoiseInterpolated(float x);
float Noise(float x);

inline bMatrix4* Camera::GetCameraMatrix()
{
    return &CurrentKey.Matrix;
}

inline int Camera::GetRenderDash()
{
    return RenderDash;
}

inline float Camera::GetFocalDistance()
{
    return CurrentKey.FocalDistance;
}

inline float Camera::GetDepthOfField()
{
    return CurrentKey.DepthOfField;
}

inline unsigned short Camera::GetFieldOfView()
{
    return CurrentKey.FieldOfView;
}

inline bVector3* Camera::GetPosition()
{
    return &CurrentKey.Position;
}

inline bVector3* Camera::GetTarget()
{
    return &CurrentKey.Target;
}

inline unsigned short Camera::GetFov()
{
    return CurrentKey.FieldOfView;
}

inline bVector3* Camera::GetVelocityPosition()
{
    return &VelocityKey.Position;
}

inline bVector3* Camera::GetVelocityTarget()
{
    return &VelocityKey.Target;
}

inline unsigned short Camera::GetVelocityFov()
{
    return VelocityKey.FieldOfView;
}

inline void Camera::ClearVelocity()
{
    bClearVelocity=true; LastDisparateTime=RealTimeFrames;
}

inline void Camera::SetRenderDash(int value)
{
    if(!StopUpdating)RenderDash=value;
}

inline void Camera::SetTargetDistance(float value)
{
    if(!StopUpdating)CurrentKey.TargetDistance=value;
}

inline void Camera::SetFocalDistance(float value)
{
    if(!StopUpdating)CurrentKey.FocalDistance=value;
}

inline void Camera::SetDepthOfField(float value)
{
    if(!StopUpdating)CurrentKey.DepthOfField=value;
}

inline void Camera::SetFieldOfView(unsigned short value)
{
    if(!StopUpdating)CurrentKey.FieldOfView=value;
}

inline void Camera::SetNearZ(float value)
{
    CurrentKey.NearZ=value;
}

inline void Camera::SetFarZ(float value)
{
    CurrentKey.FarZ=value;
}

inline float Camera::GetNearZ()
{
    return CurrentKey.NearZ;
}

inline float Camera::GetFarZ()
{
    return CurrentKey.FarZ;
}

inline void Camera::SetLetterBox(float value)
{
    CurrentKey.LB_height=value;
}

inline void Camera::SetSimTimeMultiplier(float value)
{
    CurrentKey.SimTimeMultiplier=value;
}

inline void Camera::SetNoiseFrequency1(float x,float y,float z,float w)
{
    CurrentKey.NoiseFrequency1.x=x; CurrentKey.NoiseFrequency1.y=y; CurrentKey.NoiseFrequency1.z=z; CurrentKey.NoiseFrequency1.w=w;
}

inline void Camera::SetNoiseFrequency1(bVector4* value)
{
    const float x=value->x;
    const float y=value->y;
    const float z=value->z;
    const float w=value->w;
    CurrentKey.NoiseFrequency1.x=x;
    CurrentKey.NoiseFrequency1.y=y;
    CurrentKey.NoiseFrequency1.z=z;
    CurrentKey.NoiseFrequency1.w=w;
}

inline void Camera::SetNoiseFrequency2(float x,float y,float z,float w)
{
    CurrentKey.NoiseFrequency2.x=x; CurrentKey.NoiseFrequency2.y=y; CurrentKey.NoiseFrequency2.z=z; CurrentKey.NoiseFrequency2.w=w;
}

inline void Camera::SetNoiseFrequency2(bVector4* value)
{
    const float x=value->x;
    const float y=value->y;
    const float z=value->z;
    const float w=value->w;
    CurrentKey.NoiseFrequency2.x=x;
    CurrentKey.NoiseFrequency2.y=y;
    CurrentKey.NoiseFrequency2.z=z;
    CurrentKey.NoiseFrequency2.w=w;
}

inline void Camera::SetNoiseAmplitude1(float x,float y,float z,float w)
{
    CurrentKey.NoiseAmplitude1.x=x; CurrentKey.NoiseAmplitude1.y=y; CurrentKey.NoiseAmplitude1.z=z; CurrentKey.NoiseAmplitude1.w=w;
}

inline void Camera::SetNoiseAmplitude1(bVector4* value)
{
    const float x=value->x;
    const float y=value->y;
    const float z=value->z;
    const float w=value->w;
    CurrentKey.NoiseAmplitude1.x=x;
    CurrentKey.NoiseAmplitude1.y=y;
    CurrentKey.NoiseAmplitude1.z=z;
    CurrentKey.NoiseAmplitude1.w=w;
}

inline void Camera::SetNoiseAmplitude2(float x,float y,float z,float w)
{
    CurrentKey.NoiseAmplitude2.x=x; CurrentKey.NoiseAmplitude2.y=y; CurrentKey.NoiseAmplitude2.z=z; CurrentKey.NoiseAmplitude2.w=w;
}

inline void Camera::SetNoiseAmplitude2(bVector4* value)
{
    const float x=value->x;
    const float y=value->y;
    const float z=value->z;
    const float w=value->w;
    CurrentKey.NoiseAmplitude2.x=x;
    CurrentKey.NoiseAmplitude2.y=y;
    CurrentKey.NoiseAmplitude2.z=z;
    CurrentKey.NoiseAmplitude2.w=w;
}

inline JollyRancherResponsePacket::JollyRancherResponsePacket()
{
    UseMatrix=0;
}

inline bVector3* Camera::GetDirection()
{
    return &CurrentKey.Direction;
}

inline float Camera::GetSimTimeMultiplier()
{
    return CurrentKey.SimTimeMultiplier;
}
