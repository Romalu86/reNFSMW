#include "Camera.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
#include <cstring>

// Original global declarations; addresses used only in the evidence ledger.
#pragma bss_seg(".bss$008")
int Camera::StopUpdating;
#pragma bss_seg()
JollyRancherResponsePacket Camera::JollyRancherResponse;
static unsigned short aBaselineFovNoise=0x2AAA;

void UpdateCameraMovers(float elapsed);
void UpdateCameraShakers(float elapsed);

Camera::Camera()
{
    bClearVelocity=false; LastUpdateTime=static_cast<int>(0x80000000u);
    ElapsedTime=1.0f; LastDisparateTime=RealTimeFrames; RenderDash=0;
    CurrentKey.TargetDistance=10.0f; CurrentKey.FocalDistance=0.0f; CurrentKey.DepthOfField=0.0f;
    CurrentKey.NearZ=0.5f; CurrentKey.FarZ=10000.0f; CurrentKey.FieldOfView=0x36FB;
    CurrentKey.LB_height=0.0f; CurrentKey.SimTimeMultiplier=1.0f;
    { const bVector4 value={1.0f,1.0f,1.0f,1.0f}; CurrentKey.NoiseFrequency1=value; }
    { const bVector4 value={1.0f,1.0f,1.0f,1.0f}; CurrentKey.NoiseFrequency2=value; }
    { const bVector4 value={0.0f,0.0f,0.0f,0.0f}; CurrentKey.NoiseAmplitude1=value; }
    { const bVector4 value={0.0f,0.0f,0.0f,0.0f}; CurrentKey.NoiseAmplitude2=value; }
    bMatrix4 matrix;
    { const bVector4 value={1.0f,0.0f,0.0f,0.0f}; matrix.v0=value; } { const bVector4 value={0.0f,-1.0f,0.0f,0.0f}; matrix.v1=value; }
    { const bVector4 value={0.0f,0.0f,-1.0f,100.0f}; matrix.v2=value; } { const bVector4 value={0.0f,0.0f,1200.0f,1.0f}; matrix.v3=value; }
    SetCameraMatrix(matrix,1.0f); SetCameraMatrix(matrix,1.0f);
}

Camera::Camera(const Camera& other)
{
    bClearVelocity=false; ElapsedTime=other.ElapsedTime;
    LastUpdateTime=static_cast<int>(0x80000000u); LastDisparateTime=RealTimeFrames;
    RenderDash=other.RenderDash;
    std::memcpy(&CurrentKey,&other.CurrentKey,sizeof(CameraParams));
    std::memcpy(&PreviousKey,&other.PreviousKey,sizeof(CameraParams));
    std::memcpy(&VelocityKey,&other.VelocityKey,sizeof(CameraParams));
}

void Camera::ProjectNormalized(bVector3* pIn,bVector2* pOut)
{
    bVector3 position;
    bMulMatrix(&position,&CurrentKey.Matrix,pIn);
    if(position.z==0.0f){pOut->x=0.0f;pOut->y=0.0f;return;}
    float reciprocal=1.0f/position.z;
    float x=position.x*reciprocal;
    float y=position.y*reciprocal;
    unsigned short half=static_cast<unsigned short>(CurrentKey.FieldOfView>>1);
    float sine=bSin(half);
    float tangent=sine/bCos(half);
    float heightScale=static_cast<float>(eGetScreenHeight())*tangent;
    float width=static_cast<float>(eGetScreenWidth());
    pOut->x=x/tangent;
    pOut->y=y/(heightScale/width);
}

float NoiseBase(int x)
{
    unsigned int value=static_cast<unsigned int>(x);
    value=(value<<13)^value;
    unsigned int hash=(value*(value*value*15731u+789221u)+1376312589u)&0x7FFFFFFFu;
    return 1.0f-static_cast<float>(hash)*9.313225746154785e-10f;
}

float NoiseInterpolated(float x)
{
    int index=static_cast<int>(x);
    if(static_cast<float>(index)>x)--index;
    float fraction=x-static_cast<float>(index);
    float first=NoiseBase(index); float second=NoiseBase(index+1);
    return (1.0f-fraction)*first+second*fraction;
}

float Noise(float x)
{
    float total=0.0f,frequency=1.0f,amplitude=1.0f;
    for(int i=0;i<6;++i)
    {
        total+=NoiseInterpolated(frequency*x)*amplitude;
        frequency+=frequency; amplitude*=0.5f;
    }
    return total;
}

unsigned short Camera::FovRelativeAngle(unsigned short a)
{
    float halfSine=bSin(static_cast<unsigned short>(CurrentKey.FieldOfView>>1));
    float product=bSin(a)*halfSine;
    float value=product/bSin(static_cast<unsigned short>(aBaselineFovNoise>>1));
    return bASin(value);
}

void Camera::UpdateAll(float dT)
{
    UpdateCameraMovers(dT); UpdateCameraShakers(dT);
}

void Camera::ApplyNoise(bMatrix4* p_matrix,float time,float intensity)
{
    __declspec(align(16)) bVector4 v;
    v.x=CurrentKey.NoiseFrequency1.x; v.y=CurrentKey.NoiseFrequency1.y; v.z=CurrentKey.NoiseFrequency1.z; v.w=CurrentKey.NoiseFrequency1.w;
    v.x*=time; v.y*=time; v.z*=time; v.w*=time;
    __declspec(align(16)) bVector4 v1;
    v1.x=Noise(v.x); v1.y=Noise(v.y); v1.z=Noise(v.z);
    v1.w=Noise(v.w);
    v1.x*=CurrentKey.NoiseAmplitude1.x;
    v1.y*=CurrentKey.NoiseAmplitude1.y;
    v1.z*=CurrentKey.NoiseAmplitude1.z;
    v1.w*=CurrentKey.NoiseAmplitude1.w;
    v.x=CurrentKey.NoiseFrequency2.x; v.y=CurrentKey.NoiseFrequency2.y; v.z=CurrentKey.NoiseFrequency2.z; v.w=CurrentKey.NoiseFrequency2.w;
    v.x*=time; v.y*=time; v.z*=time; v.w*=time;
    __declspec(align(16)) bVector4 v2;
    v2.x=Noise(v.x); v2.y=Noise(v.y); v2.z=Noise(v.z);
    v2.w=Noise(v.w);
    v2.x*=CurrentKey.NoiseAmplitude2.x;
    v2.y*=CurrentKey.NoiseAmplitude2.y;
    v2.z*=CurrentKey.NoiseAmplitude2.z;
    v2.w*=CurrentKey.NoiseAmplitude2.w;
    bVector4& v_noise=v;
    v_noise.x=v2.x+v1.x;
    v_noise.y=v2.y+v1.y;
    v_noise.z=v2.z+v1.z;
    v_noise.w=v2.w+v1.w;
    v_noise.x*=intensity;
    v_noise.y*=intensity;
    v_noise.z*=intensity;
    v_noise.w*=intensity;
    __declspec(align(16)) bMatrix4 m;
    m.v0.x=1.0f; m.v0.y=0.0f; m.v0.z=0.0f; m.v0.w=0.0f;
    m.v1.x=0.0f; m.v1.y=1.0f; m.v1.z=0.0f; m.v1.w=0.0f;
    m.v2.x=0.0f; m.v2.y=0.0f; m.v2.z=1.0f; m.v2.w=0.0f;
    m.v3.x=v_noise.x; m.v3.y=v_noise.y; m.v3.z=0.0f; m.v3.w=1.0f;
    int angle=static_cast<int>(static_cast<long long>(v_noise.z*65536.0f));
    eRotateX(&m,&m,FovRelativeAngle(static_cast<unsigned short>(angle/360)));
    angle=static_cast<int>(static_cast<long long>(v_noise.w*65536.0f));
    eRotateY(&m,&m,FovRelativeAngle(static_cast<unsigned short>(angle/360)));
    eMulMatrix(p_matrix,p_matrix,&m);
}


#include <cstddef>
bool CameraDebugWatchCar;
static unsigned int CameraRemoteControlDisabled;
static unsigned int CameraPreviousRemoteMatrixMode;
struct CameraMatrixLayout
{
    static_assert(sizeof(CameraParams)==224,"Camera key layout");
    static_assert(offsetof(Camera,CurrentKey)==0 && offsetof(Camera,PreviousKey)==224 && offsetof(Camera,VelocityKey)==448,"Camera key positions");
    static_assert(offsetof(Camera,bClearVelocity)==672 && offsetof(Camera,ElapsedTime)==676,"Camera state layout");
    static_assert(offsetof(JollyRancherResponsePacket,CamMatrix)==16,"Remote camera matrix");
};
#pragma optimize("s", on)
#pragma inline_depth(1)
void Camera::SetCameraMatrix(const bMatrix4& matrix,float elapsed)
{
    if (StopUpdating) return;
    PreviousKey=CurrentKey;
    ElapsedTime=elapsed;
    if (JollyRancherResponse.UseMatrix && !CameraRemoteControlDisabled)
    {
        if (!CameraPreviousRemoteMatrixMode) CameraPreviousRemoteMatrixMode=1;
        struct MatrixRow { static bVector4 read(const volatile bVector4& row) { const bVector4 result={row.x,row.y,row.z,row.w};return result; } };
        __declspec(align(16)) bMatrix4 remote;
        remote.v0=MatrixRow::read(JollyRancherResponse.CamMatrix.v0);
        remote.v1=MatrixRow::read(JollyRancherResponse.CamMatrix.v1);
        remote.v2=MatrixRow::read(JollyRancherResponse.CamMatrix.v2);
        remote.v3=MatrixRow::read(JollyRancherResponse.CamMatrix.v3);
        remote.v3.x*=0.01f;remote.v3.y*=0.01f;remote.v3.z*=0.01f;remote.v3.w=1.0f;
        CurrentKey.Matrix=remote;
    }
    else
    {
        if (CameraPreviousRemoteMatrixMode) CameraPreviousRemoteMatrixMode=0;
        CurrentKey.Matrix=matrix;
    }
    __declspec(align(16)) bMatrix4 transposed;
    bTransposeMatrix(&transposed,&CurrentKey.Matrix);
    transposed.v0.w=0.0f;transposed.v1.w=0.0f;transposed.v2.w=0.0f;
    const bVector3 translation(CurrentKey.Matrix.v3.x, CurrentKey.Matrix.v3.y, CurrentKey.Matrix.v3.z, CurrentKey.Matrix.v3.w);
    eMulVector(&CurrentKey.Position,&transposed,&translation);
    CurrentKey.Position.x=-CurrentKey.Position.x;
    CurrentKey.Position.y=-CurrentKey.Position.y;
    CurrentKey.Position.z=-CurrentKey.Position.z;
    const bVector3 forward(transposed.v2.x, transposed.v2.y, transposed.v2.z, transposed.v2.w);
    PcNormalizeVector3(&CurrentKey.Direction,&forward);
    CurrentKey.Target.x=CurrentKey.Direction.x*CurrentKey.TargetDistance;
    CurrentKey.Target.y=CurrentKey.Direction.y*CurrentKey.TargetDistance;
    CurrentKey.Target.z=CurrentKey.Direction.z*CurrentKey.TargetDistance;
    CurrentKey.Target.x+=CurrentKey.Position.x;
    CurrentKey.Target.y+=CurrentKey.Position.y;
    CurrentKey.Target.z+=CurrentKey.Position.z;
    if (bClearVelocity)
    {
        bClearVelocity=false;
        PreviousKey=CurrentKey;
        ElapsedTime=1.0f;
    }
    if (ElapsedTime>0.0f)
    {
        const float inverseTime=1.0f/ElapsedTime;
        struct Rate3 { static void compute(float inverseTime,bVector3& result,const bVector3& current,const bVector3& previous)
        {
            result.x=(current.x-previous.x)*inverseTime;
            result.y=(current.y-previous.y)*inverseTime;
            result.z=(current.z-previous.z)*inverseTime;
        } };
        struct Rate4 { static void compute(float inverseTime,bVector4& result,const bVector4& current,const bVector4& previous)
        {
            result.x=(current.x-previous.x)*inverseTime;
            result.y=(current.y-previous.y)*inverseTime;
            result.z=(current.z-previous.z)*inverseTime;
            result.w=(current.w-previous.w)*inverseTime;
        } };
        Rate3::compute(inverseTime,VelocityKey.Position,CurrentKey.Position,PreviousKey.Position);
        Rate3::compute(inverseTime,VelocityKey.Direction,CurrentKey.Direction,PreviousKey.Direction);
        Rate3::compute(inverseTime,VelocityKey.Target,CurrentKey.Target,PreviousKey.Target);
        VelocityKey.TargetDistance=(CurrentKey.TargetDistance-PreviousKey.TargetDistance)*inverseTime;
        VelocityKey.FocalDistance=(CurrentKey.FocalDistance-PreviousKey.FocalDistance)*inverseTime;
        VelocityKey.DepthOfField=(CurrentKey.DepthOfField-PreviousKey.DepthOfField)*inverseTime;
        VelocityKey.NearZ=(CurrentKey.NearZ-PreviousKey.NearZ)*inverseTime;
        VelocityKey.FarZ=(CurrentKey.FarZ-PreviousKey.FarZ)*inverseTime;
        const unsigned short fovChange=static_cast<unsigned short>(CurrentKey.FieldOfView-PreviousKey.FieldOfView);
        VelocityKey.FieldOfView=static_cast<unsigned short>(static_cast<long long>(fovChange*inverseTime));
        VelocityKey.LB_height=(CurrentKey.LB_height-PreviousKey.LB_height)*inverseTime;
        VelocityKey.SimTimeMultiplier=(CurrentKey.SimTimeMultiplier-PreviousKey.SimTimeMultiplier)*inverseTime;
        Rate4::compute(inverseTime,VelocityKey.NoiseFrequency1,CurrentKey.NoiseFrequency1,PreviousKey.NoiseFrequency1);
        Rate4::compute(inverseTime,VelocityKey.NoiseFrequency2,CurrentKey.NoiseFrequency2,PreviousKey.NoiseFrequency2);
        Rate4::compute(inverseTime,VelocityKey.NoiseAmplitude1,CurrentKey.NoiseAmplitude1,PreviousKey.NoiseAmplitude1);
        Rate4::compute(inverseTime,VelocityKey.NoiseAmplitude2,CurrentKey.NoiseAmplitude2,PreviousKey.NoiseAmplitude2);
    }
}
#pragma inline_depth()
#pragma optimize("", on)


#include "../../bware/inc/bFunk.hpp"
#include "../../bware/inc/bware.hpp"

void Camera::CommunicateWithJollyRancher(char* cameraname)
{
    if (CameraRemoteControlDisabled) return;
    struct MonitorRequest
    {
        JollyRancherResponsePacket* replyBuffer;
        unsigned int replyControl;
        bMatrix4 transform;
        char cameraName[24];
    };
    static_assert(sizeof(MonitorRequest)==96,"Camera monitor packet size");
    static_assert(offsetof(MonitorRequest,transform)==8 && offsetof(MonitorRequest,cameraName)==72,
        "Camera monitor packet fields");
    bMatrix4 transform;
    PcCopyMatrix4(&transform, &CurrentKey.Matrix);
    transform.v3.x*=100.0f;
    transform.v3.y*=100.0f;
    transform.v3.z*=100.0f;
    transform.v3.w=1.0f;
    MonitorRequest data;
    data.replyBuffer=&JollyRancherResponse;
    data.replyControl=0;
    std::memcpy(&data.transform, &transform, sizeof(transform));
    bStrCpy(data.cameraName,cameraname);
    bFunkCallASync("JR2Server",1,&data,sizeof(data));
}
