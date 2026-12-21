#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../misc/Timer.hpp"

// Original field/type names: FDR11 00C4D33C..00C4D360.
// PC constructors copy three 224-byte keys; the byte flag is at 0x2A0.
// Alignment supplies the observed tail; no unnamed padding is introduced.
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
// Narrow access for translation-unit compile-time geometry guards only.
class Camera
{
    friend struct CameraMatrixLayout;
public:
    static int StopUpdating;
    static JollyRancherResponsePacket JollyRancherResponse;
    Camera(); Camera(const Camera& other);
    static void UpdateAll(float elapsed);
    void CommunicateWithJollyRancher(char* name);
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
    void SetCameraMatrix(const bMatrix4& matrix,float elapsed);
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
    void ApplyNoise(bMatrix4* matrix,float time,float intensity);
    void SetNearZ(float value); void SetFarZ(float value); float GetNearZ(); float GetFarZ();
    void SetLetterBox(float value); float GetLetterBox();
    void SetSimTimeMultiplier(float value); float GetSimTimeMultiplier();
    void ProjectNormalized(bVector3* input,bVector2* output);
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

// PC 00466C40 | PS2 GetCameraMatrix
inline bMatrix4* Camera::GetCameraMatrix()
{
    return &CurrentKey.Matrix;
}

// PC 00466C50 | PS2 GetRenderDash
inline int Camera::GetRenderDash()
{
    return RenderDash;
}

// PC 006E73DE | PS2 GetFocalDistance
inline float Camera::GetFocalDistance()
{
    return CurrentKey.FocalDistance;
}

// PC 006E73E4 | PS2 GetDepthOfField
inline float Camera::GetDepthOfField()
{
    return CurrentKey.DepthOfField;
}

// PC 00466C60 | PS2 GetFieldOfView
inline unsigned short Camera::GetFieldOfView()
{
    return CurrentKey.FieldOfView;
}

// PC 00468C6D | PS2 GetPosition
inline bVector3* Camera::GetPosition()
{
    return &CurrentKey.Position;
}

// PC 00466C70 | PS2 GetTarget
inline bVector3* Camera::GetTarget()
{
    return &CurrentKey.Target;
}

// PC 00468BEB | PS2 GetFov
inline unsigned short Camera::GetFov()
{
    return CurrentKey.FieldOfView;
}

// PC 00468C66 | PS2 GetVelocityPosition
inline bVector3* Camera::GetVelocityPosition()
{
    return &VelocityKey.Position;
}

// PC 00466C80 | PS2 GetVelocityTarget
inline bVector3* Camera::GetVelocityTarget()
{
    return &VelocityKey.Target;
}

// PC 00466C90 | PS2 GetVelocityFov
inline unsigned short Camera::GetVelocityFov()
{
    return VelocityKey.FieldOfView;
}

// PC 00466CA0 | PS2 ClearVelocity
inline void Camera::ClearVelocity()
{
    bClearVelocity=true; LastDisparateTime=RealTimeFrames;
}

// PC 00466CC0 | PS2 SetRenderDash
inline void Camera::SetRenderDash(int value)
{
    if(!StopUpdating)RenderDash=value;
}

// PC 00466CE0 | PS2 SetTargetDistance
inline void Camera::SetTargetDistance(float value)
{
    if(!StopUpdating)CurrentKey.TargetDistance=value;
}

// PC 00466D00 | PS2 SetFocalDistance
inline void Camera::SetFocalDistance(float value)
{
    if(!StopUpdating)CurrentKey.FocalDistance=value;
}

// PC 00466D20 | PS2 SetDepthOfField
inline void Camera::SetDepthOfField(float value)
{
    if(!StopUpdating)CurrentKey.DepthOfField=value;
}

// PC 00466D40 | PS2 SetFieldOfView
inline void Camera::SetFieldOfView(unsigned short value)
{
    if(!StopUpdating)CurrentKey.FieldOfView=value;
}

// PC 00466ED0 | PS2 SetNearZ
inline void Camera::SetNearZ(float value)
{
    CurrentKey.NearZ=value;
}

// PC 00466EE0 | PS2 SetFarZ
inline void Camera::SetFarZ(float value)
{
    CurrentKey.FarZ=value;
}

// PC 00466EF0 | PS2 GetNearZ
inline float Camera::GetNearZ()
{
    return CurrentKey.NearZ;
}

// Original named getter; native inline006CF4AA reads the float atC0.
inline float Camera::GetFarZ()
{
    return CurrentKey.FarZ;
}

// PC 00466F00 | PS2 SetLetterBox
inline void Camera::SetLetterBox(float value)
{
    CurrentKey.LB_height=value;
}

// PC 00466F10 | PS2 SetSimTimeMultiplier
inline void Camera::SetSimTimeMultiplier(float value)
{
    CurrentKey.SimTimeMultiplier=value;
}

// PC 00466D60 | PS2 SetNoiseFrequency1
inline void Camera::SetNoiseFrequency1(float x,float y,float z,float w)
{
    CurrentKey.NoiseFrequency1.x=x; CurrentKey.NoiseFrequency1.y=y; CurrentKey.NoiseFrequency1.z=z; CurrentKey.NoiseFrequency1.w=w;
}

// PC 00466E10 | PS2 SetNoiseFrequency1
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

// PC 00466D80 | PS2 SetNoiseFrequency2
inline void Camera::SetNoiseFrequency2(float x,float y,float z,float w)
{
    CurrentKey.NoiseFrequency2.x=x; CurrentKey.NoiseFrequency2.y=y; CurrentKey.NoiseFrequency2.z=z; CurrentKey.NoiseFrequency2.w=w;
}

// PC 00466E40 | PS2 SetNoiseFrequency2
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

// PC 00466DB0 | PS2 SetNoiseAmplitude1
inline void Camera::SetNoiseAmplitude1(float x,float y,float z,float w)
{
    CurrentKey.NoiseAmplitude1.x=x; CurrentKey.NoiseAmplitude1.y=y; CurrentKey.NoiseAmplitude1.z=z; CurrentKey.NoiseAmplitude1.w=w;
}

// PC 00466E70 | PS2 SetNoiseAmplitude1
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

// PC 00466DE0 | PS2 SetNoiseAmplitude2
inline void Camera::SetNoiseAmplitude2(float x,float y,float z,float w)
{
    CurrentKey.NoiseAmplitude2.x=x; CurrentKey.NoiseAmplitude2.y=y; CurrentKey.NoiseAmplitude2.z=z; CurrentKey.NoiseAmplitude2.w=w;
}

// PC 00466EA0 | PS2 SetNoiseAmplitude2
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

// PC 00466C30 | PS2 JollyRancherResponsePacket
inline JollyRancherResponsePacket::JollyRancherResponsePacket()
{
    UseMatrix=0;
}


inline bVector3* Camera::GetDirection()
{
    return &CurrentKey.Direction;
}

// PC 006F4D51; own Camera.hpp line 164 in QuickGame::OnManageTime.
inline float Camera::GetSimTimeMultiplier()
{
    return CurrentKey.SimTimeMultiplier;
}
