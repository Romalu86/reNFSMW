#include "Rain.hpp"
#include "WeatherMan.hpp"
#include "TrackPath.hpp"
#include "../camera/CameraMover.hpp"
#include <cmath>
#include "../ecstasy/Texture.hpp"
#include "../../bware/inc/bware.hpp"

// All spellings are supplied PS2 globals. Upstream names AlwaysRain and
// GeneralRainAmount are not present in the debug file and are not adopted.
unsigned int precipDEBUG=0;              // PC009B0A30
float precipPERCENT=1.0f;                 // PC00904A14
#pragma bss_seg(push, ".bss$W68")
float rainOverrideIntensity;         // PC009B0A48
#pragma bss_seg(pop)
float twkCloudsMinAmount=0.0f;            // PC009B0A3C
int FogControlOverRide=0;                // PC009B0A70
float RAINX=0.02f,RAINY=0.02f,RAINZ=0.03f,RAINZconstant=0.35f;
float precipBoundX=20.0f,precipBoundY=7.0f,precipBoundZ=6.0f;
float precipAheadX=8.0f,precipAheadY=0.0f,precipAheadZ=0.0f;
float RAINwindEffect=0.3f;
float RAINRadiusX=0.01f,RAINRadiusY=0.45f,RAINRadiusZ=0.05f;

// PC00749D70..00749DB4. Both player views are initialized unconditionally.
void SetRainBase()
{
    eGetView(EVIEW_PLAYER1,false)->Precipitation->SetRoadDampness(0.0f);
    eGetView(EVIEW_PLAYER1,false)->Precipitation->Init(INACTIVE,1.0f);
    eGetView(EVIEW_PLAYER2,false)->Precipitation->SetRoadDampness(0.0f);
    eGetView(EVIEW_PLAYER2,false)->Precipitation->Init(INACTIVE,1.0f);
}

// PC00749DC0..00749F92. Original OnScreenRain/ePoly member constructors
// remain their own named calls. Unknown ePoly bytes are not silently omitted.
Rain::Rain(eView* view,RainType StartType)
{
    RoadDampness=0.0f;
    intensity=0.0f;
    CloudIntensity=twkCloudsMinAmount;
    percentPrecip[RAIN]=0.0f;
    percentPrecip[INACTIVE]=0.0f;
    percentPrecip[StartType]=1.0f;
    MyView=view;
    NoRain=0;
    NoRainAhead=0;
    NumRainPoints=-1;
    // PC749DC0: the two complete polygon records are initialized separately.
    PRECIPpoly[RAIN].UVs[0][0]=0.0f;
    PRECIPpoly[RAIN].UVs[0][1]=1.0f;
    PRECIPpoly[RAIN].UVs[1][0]=0.1f;
    PRECIPpoly[RAIN].UVs[1][1]=1.0f;
    PRECIPpoly[RAIN].UVs[2][0]=0.1f;
    PRECIPpoly[RAIN].UVs[2][1]=0.0f;
    PRECIPpoly[RAIN].UVs[3][0]=0.0f;
    PRECIPpoly[RAIN].UVs[3][1]=0.0f;
    PRECIPpoly[RAIN].Colours[0][0]=128;
    PRECIPpoly[RAIN].Colours[0][1]=128;
    PRECIPpoly[RAIN].Colours[0][2]=128;
    PRECIPpoly[RAIN].Colours[0][3]=128;
    PRECIPpoly[RAIN].Colours[1][0]=128;
    PRECIPpoly[RAIN].Colours[1][1]=128;
    PRECIPpoly[RAIN].Colours[1][2]=128;
    PRECIPpoly[RAIN].Colours[1][3]=128;
    PRECIPpoly[RAIN].Colours[2][0]=128;
    PRECIPpoly[RAIN].Colours[2][1]=128;
    PRECIPpoly[RAIN].Colours[2][2]=128;
    PRECIPpoly[RAIN].Colours[2][3]=128;
    PRECIPpoly[RAIN].Colours[3][0]=128;
    PRECIPpoly[RAIN].Colours[3][1]=128;
    PRECIPpoly[RAIN].Colours[3][2]=128;
    PRECIPpoly[RAIN].Colours[3][3]=128;
    PRECIPpoly[INACTIVE].UVs[0][0]=0.0f;
    PRECIPpoly[INACTIVE].UVs[0][1]=1.0f;
    PRECIPpoly[INACTIVE].UVs[1][0]=0.1f;
    PRECIPpoly[INACTIVE].UVs[1][1]=1.0f;
    PRECIPpoly[INACTIVE].UVs[2][0]=0.1f;
    PRECIPpoly[INACTIVE].UVs[2][1]=0.0f;
    PRECIPpoly[INACTIVE].UVs[3][0]=0.0f;
    PRECIPpoly[INACTIVE].UVs[3][1]=0.0f;
    PRECIPpoly[INACTIVE].Colours[0][0]=100;
    PRECIPpoly[INACTIVE].Colours[0][1]=100;
    PRECIPpoly[INACTIVE].Colours[0][2]=100;
    PRECIPpoly[INACTIVE].Colours[0][3]=28;
    PRECIPpoly[INACTIVE].Colours[1][0]=100;
    PRECIPpoly[INACTIVE].Colours[1][1]=100;
    PRECIPpoly[INACTIVE].Colours[1][2]=100;
    PRECIPpoly[INACTIVE].Colours[1][3]=28;
    PRECIPpoly[INACTIVE].Colours[2][0]=100;
    PRECIPpoly[INACTIVE].Colours[2][1]=100;
    PRECIPpoly[INACTIVE].Colours[2][2]=100;
    PRECIPpoly[INACTIVE].Colours[2][3]=28;
    PRECIPpoly[INACTIVE].Colours[3][0]=100;
    PRECIPpoly[INACTIVE].Colours[3][1]=100;
    PRECIPpoly[INACTIVE].Colours[3][2]=100;
    PRECIPpoly[INACTIVE].Colours[3][3]=28;
    SetPrecipFogColour(0,0,0);
    inTunnel=0;
    inOverpass=0;
    IsValidRainCurtainPos=CT_INACTIVE;
}

// PC0073C6B0..0073C96F. Percent is unused by this PC implementation.
void Rain::Init(RainType type,float percent )
{
    texture_info[RAIN]=GetTextureInfo(bStringHash("RAINDROP"),0,0);
    NumRainPoints=350;
    NumOfType[RAIN]=DesiredNumOfType[RAIN]=0;
    NumOfType[INACTIVE]=DesiredNumOfType[INACTIVE]=0;
    NewSwapBuffer=0;
    OldSwapBuffer=1;
    NumOfType[type]=NumRainPoints;
    precipWindEffect[RAIN][0]=RAINwindEffect;
    precipWindEffect[INACTIVE][0]=1.0f;
    precipWindEffect[INACTIVE][1]=1.0f;
    precipWindEffect[RAIN][1]=RAINwindEffect*0.5f;
    precipRadius[RAIN].x=RAINRadiusX;
    precipRadius[RAIN].y=RAINRadiusY;
    precipRadius[RAIN].z=RAINRadiusZ;
    precipSpeedRange[RAIN].x=RAINX;
    precipSpeedRange[RAIN].y=RAINY;
    precipSpeedRange[RAIN].z=RAINZ;
    precipZconstant[RAIN]=RAINZconstant;
    windType[RAIN]=VECTOR_WIND;
    windTime=0.0f;
    windSpeed.x=0.0f;
    windSpeed.y=0.0f;
    windSpeed.z=0.0f;
    for (int i=0;i<NumRainPoints;++i)
    {
        RainPointsInf[i].status=2;
        RainPointsInf[i].type=static_cast<unsigned char>(type);
        RainPointsInf[i].subType=static_cast<unsigned char>(bRandom(2));
        RainPoints[i].NormalizedPoint[NewSwapBuffer].x=(bRandom(precipBoundX)-precipBoundX*0.5f)+precipAheadX;
        RainPoints[i].NormalizedPoint[NewSwapBuffer].y=(bRandom(precipBoundY)-precipBoundY*0.5f)+precipAheadY;
        RainPoints[i].NormalizedPoint[NewSwapBuffer].z=bRandom(precipBoundZ)+precipAheadZ;
        const bVector3& current=RainPoints[i].NormalizedPoint[NewSwapBuffer];
        bVector3& previous=RainPoints[i].NormalizedPoint[OldSwapBuffer];
        const float x=current.x;
        const long double y=current.y,z=current.z;
        previous.y=static_cast<float>(y);
        previous.x=static_cast<float>(x);
        previous.z=static_cast<float>(z);
    }
    for (int j=0;j<2;++j)
    {
        for (int i=0;i<10;++i)
        {
            Velocities[j][i].x=bRandom(precipSpeedRange[j].x)-precipSpeedRange[j].x*0.5f;
            Velocities[j][i].y=bRandom(precipSpeedRange[j].y)-precipSpeedRange[j].y*0.5f;
            Velocities[j][i].z=-bRandom(precipSpeedRange[j].z)-precipZconstant[j];
            Velocities[j][i].pad=-99999.9f;
        }
    }
}

// PC0073C970..0073C97A.
void SetOverRideRainIntensity(float intensity)
{
    rainOverrideIntensity=intensity;
}

// PC0073CC30..0073CC79. CameraPosition/CameraDirection are unused.
void Rain::Seed(RainPointsDef* rainpoints,bVector3* CameraPosition ,bVector3* CameraDirection )
{
    rainpoints->NormalizedPoint[NewSwapBuffer].z=precipAheadZ+precipBoundZ;
    const bVector3& current=rainpoints->NormalizedPoint[NewSwapBuffer];
    bVector3& dest=rainpoints->NormalizedPoint[OldSwapBuffer];
    const long double y=current.y,z=current.z;
    const float x=current.x;
    dest.x=x;
    dest.y=static_cast<float>(y);
    dest.z=static_cast<float>(z);
}

// PC0073CC80..0073CCE7.
void Rain::SetRainIntensity(float percent)
{
    if (precipDEBUG)
        intensity=precipPERCENT;
    else
        intensity=percent;
    DesiredNumOfType[INACTIVE]=static_cast<unsigned int>((1.0f-intensity)*350.0f);
    DesiredActive=350-DesiredNumOfType[INACTIVE];
    Percentages[INACTIVE]=1.0f-Percentages[RAIN];
}

// PC0073CCF0..0073CD2E.
void Rain::Change(RainType type,float percent)
{
    unsigned int desired=static_cast<unsigned int>(static_cast<float>(DesiredActive)*percent);
    Percentages[type]=percent;
    DesiredNumOfType[type]=desired;
}

// PC0073CD30..0073CD96. DripSpeed uses the original double constant0.02.
OnScreenRain::OnScreenRain()
{
    NumOnScreen=0;
    for (int i=0;i<20;++i)
    {
        Points[i].x=0.0f;
        Points[i].y=0.0f;
        Points[i].timer=0.0f;
        Points[i].Maxtimer=bRandom(5.0f)+0.3f;
        Points[i].DripSpeed=static_cast<float>(bRandom(0.1f)+0.02);
        Points[i].Size=bRandom(1.0f);
        Points[i].DripShape=i&3;
    }
}

// PC0073CFA0..0073CFE0.
void OnScreenRain::GetData(int index,float* x,float* y,float* decay,float* size,int* dripShape)
{
    *x=Points[index].x;
    *y=Points[index].y;
    *decay=Points[index].timer/Points[index].Maxtimer;
    *size=Points[index].Size;
    if (dripShape) *dripShape=Points[index].DripShape;
}

// PC0073CFE0..0073D017.
int AmIinATunnel(eView* view,int CheckOverPass)
{
    if (!view->Precipitation) return 0;
    if (CheckOverPass) return view->Precipitation->inTunnel!=0 || view->Precipitation->inOverpass!=0;
    return view->Precipitation->inTunnel;
}


// Original globals FDR30 01880CFC/01880D08/01880D14.
float snowPercent=1.0f;  // PC00904AD4
float rainPercent=1.0f;  // PC00904AD8
float fogPercent=0.0f;   // PC009B0A40
extern float TUNHEIGHT;

// PC00749FB0..0074A06A. Twelve scalar stores; vector pad components untouched.
void Rain::AttachRainCurtain(float x0,float y0,float z0,float x1,float y1,float z1,
                            float x2,float y2,float z2,float x3,float y3,float z3)
{
    RainCurtainPos[0].x=x0; RainCurtainPos[0].y=y0; RainCurtainPos[0].z=z0;
    RainCurtainPos[1].x=x1; RainCurtainPos[1].y=y1; RainCurtainPos[1].z=z1;
    RainCurtainPos[2].x=x2; RainCurtainPos[2].y=y2; RainCurtainPos[2].z=z2;
    RainCurtainPos[3].x=x3; RainCurtainPos[3].y=y3; RainCurtainPos[3].z=z3;
    const bVector3& t=RainCurtainPos[1];
    const bVector3& o=RainCurtainPos[0];
    __declspec(align(16)) bVector3 d;
    d.x=t.x-o.x;
    d.y=t.y-o.y;
    d.z=t.z-o.z;
    float vfq=d.x*d.x;
    vfq+=d.z*d.z;
    vfq+=d.y*d.y;
    CurtainLength=std::sqrt(vfq);
}

// PC0074A070..0074A157. The otherwise unused normalized perpendicular is
// retained: the original PC makes this call before GetOpposite.
void Rain::FindCurtains()
{
    CameraMover* cameraMover=MyView->GetCameraMover();
    if (!cameraMover || !cameraMover->GetAnchor()) return;
    Camera* camera=MyView->GetCamera();
    const bVector3& Position=*camera->GetPosition();
    const bVector3& CameraDirection=*camera->GetDirection();
    const bVector2 offset(CameraDirection.x*4.0f,CameraDirection.y*4.0f);
    __declspec(align(16)) bVector2 twoDentry(Position.x-offset.x,Position.y-offset.y);
    static_cast<TrackPathZone*>(the_zone)->GetSegmentNextTo(&twoDentry,&ent0,&ent1);
    bVector2 direction;
    direction.x=ent0.y-ent1.y;
    direction.y=-(ent0.x-ent1.x);
    bNormalize(&direction,&direction);
    static_cast<TrackPathZone*>(the_zone)->GetOpposite(&ent0,&ent1,&ext0,&ext1);
}

// PC0074A160..0074A31C. Receiver of AttachRainCurtain is the view's
// precipitation object; no assumption that it is this object is introduced.
void Rain::FindCurtain()
{
    CameraMover* cameraMover=MyView->GetCameraMover();
    if (!cameraMover) return;
    CameraAnchor* cameraAnchor=cameraMover->GetAnchor();
    if (!cameraAnchor) return;
    const bVector3& forward=*MyView->GetCamera()->GetDirection();
    bVector2 CameraDirection(forward.x,forward.y);
    bNormalize(&CameraDirection,&CameraDirection);
    __declspec(align(16)) const bVector3 Position=*cameraAnchor->GetGeometryPosition();
    const bVector2 midpoint((ent0.x+ent1.x)*0.5f,(ent1.y+ent0.y)*0.5f);
    bVector2 ent(midpoint.x-Position.x,midpoint.y-Position.y);
    bNormalize(&ent,&ent);
    Rain* precipitation=MyView->Precipitation;
    if (ent.y*CameraDirection.y+ent.x*CameraDirection.x>0.0f)
    {
        if (precipitation)
            precipitation->AttachRainCurtain(
                ent0.x,ent0.y,TUNHEIGHT+Position.z,
                ent1.x,ent1.y,TUNHEIGHT+Position.z,
                ent0.x,ent0.y,Position.z,ent1.x,ent1.y,Position.z);
    }
    else
    {
        if (precipitation)
            precipitation->AttachRainCurtain(
                ext0.x,ext0.y,TUNHEIGHT+Position.z,
                ext1.x,ext1.y,TUNHEIGHT+Position.z,
                ext0.x,ext0.y,Position.z,ext1.x,ext1.y,Position.z);
    }
}

// PC0074AB20..0074ACB6. zspeed is the original function static, raw01887B6C.
void Rain::Debug()
{
    static float zspeed=0.0f;
    snowPercent=1.0f-rainPercent;
    precipWindEffect[RAIN][0]=RAINwindEffect;
    precipWindEffect[RAIN][1]=RAINwindEffect*0.5f;
    precipRadius[RAIN].x=RAINRadiusX;
    precipRadius[RAIN].y=RAINRadiusY;
    precipRadius[RAIN].z=RAINRadiusZ;
    precipSpeedRange[RAIN].x=RAINX;
    precipSpeedRange[RAIN].y=RAINY;
    precipSpeedRange[RAIN].z=RAINZ;
    precipZconstant[RAIN]=RAINZconstant;
    if (zspeed!=RAINZconstant)
    {
        for (int j=0;j<2;++j)
        {
            for (int i=0;i<10;++i)
            {
                Velocities[j][i].x=bRandom(precipSpeedRange[j].x)-precipSpeedRange[j].x*0.5f;
                Velocities[j][i].y=bRandom(precipSpeedRange[j].y)-precipSpeedRange[j].y*0.5f;
                Velocities[j][i].z=-bRandom(precipSpeedRange[j].z)-precipZconstant[j];
                Velocities[j][i].pad=-99999.9f;
            }
        }
        zspeed=RAINZconstant;
    }
    Change(RAIN,(1.0f-fogPercent)*rainPercent);
}

#include "ParameterMaps.hpp"
#include "../camera/Camera.hpp"
#include <cstdint>

// Original arrays and exact native CRT labels. Compiler initialization and
// destruction use the existing48/28-byte ParameterAccessor implementations.
// Own PS2 globals0187F1CC/0187F1D8/0188D5B4; native CRT88C5B0/5D0/620.
ParameterAccessor RainAccessor("Rain");
ParameterAccessor CloudAccessor("Clouds");
ParameterAccessorBlendByDistance WindAccessor[2]={
    ParameterAccessorBlendByDistance("Wind"),ParameterAccessorBlendByDistance("Wind")
}; //009B2A90/009B0C3C/00905800, canonical named constructors and destructors.
ParameterAccessorBlendByDistance FogAccessor[2]={
    ParameterAccessorBlendByDistance("Normal Fog"),ParameterAccessorBlendByDistance("Normal Fog")
}; //00905860; CRT0088C860
ParameterAccessorBlendByDistance RainFogAccessor[2]={
    ParameterAccessorBlendByDistance("Rain Fog"),ParameterAccessorBlendByDistance("Rain Fog")
}; //009058C0; CRT0088CAA0
ParameterAccessor FogBlendDistAccessor[2]={
    ParameterAccessor("Fog Blend Distance"),ParameterAccessor("Fog Blend Distance")
}; //00905920; CRT0088CCE0
FogQuery sceneFogQuery; //009AE364

// PC00753D90..00754286; own original rain.cpp scope01892B70.
int FogQuery::CalculateFogInfo(eView* view,int unused)
{
    (void)unused;
    const int index=static_cast<int>(view->ID)-1;
    ParameterAccessorBlendByDistance& normal=FogAccessor[index];
    if (!normal.IsValid()) return 0;
    const bVector3* position=view->pCamera->GetPosition();
    const float x=position->x,y=position->y;
    normal.CaptureData(x,y,50.0f);
    const float power=normal.GetDataFloat(0);
    const float start=normal.GetDataFloat(1);
    float red=normal.GetDataFloat(2);
    float green=normal.GetDataFloat(3);
    float blue=normal.GetDataFloat(4);
    const float falloff=normal.GetDataFloat(5);
    const float falloffX=normal.GetDataFloat(6);
    const float falloffY=normal.GetDataFloat(7);
    FogFalloff=falloff;
    FogFalloffX=falloffX;
    FogFalloffY=falloffY;
    DistFogStart=start;
    DistFogPower=power;
    std::uint32_t blueValue=static_cast<std::uint32_t>(static_cast<long long>(blue));
    std::uint32_t greenValue=static_cast<std::uint32_t>(static_cast<long long>(green));
    std::uint32_t redValue=static_cast<std::uint32_t>(static_cast<long long>(red));
    DistFogColour=((((blueValue|0xFFFF8000u)<<8)|greenValue)<<8)|redValue;
    if (FogControlOverRide)
    {
        FogFalloff=BaseFogFalloff;
        FogFalloffX=BaseFogFalloffX;
        FogFalloffY=BaseFogFalloffY;
        DistFogStart=BaseWeatherFogStart;
        DistFogPower=BaseWeatherFog;
        const std::uint32_t colour=((static_cast<std::uint32_t>(BaseWeatherFogColourB)<<8)
            |static_cast<std::uint32_t>(BaseWeatherFogColourG))<<8
            |static_cast<std::uint32_t>(BaseWeatherFogColourR);
        redValue=colour&255u;
        greenValue=(colour>>8)&255u;
        blueValue=(colour>>16)&255u;
        red=static_cast<float>(redValue);
        green=static_cast<float>(greenValue);
        blue=static_cast<float>(blueValue);
        DistFogStart=BaseWeatherFogStart;
        DistFogColour=((((blueValue|0xFFFF8000u)<<8)|greenValue)<<8)|redValue;
    }
    float amount=view->Precipitation?view->Precipitation->GetRainIntensity():0.0f;
    if (amount==0.0f)
        amount=static_cast<float>(static_cast<float>(view->Precipitation?
            view->Precipitation->GetCloudIntensity():0.0f)*0.3333333432674408f);
    if (amount>0.0f)
    {
        float distance=50.0f;
        if (FogBlendDistAccessor[index].IsValid())
        {
            FogBlendDistAccessor[index].CaptureData(x,y);
            distance=FogBlendDistAccessor[index].GetDataFloat(0);
        }
        ParameterAccessorBlendByDistance& rain=RainFogAccessor[index];
        if (rain.IsValid())
        {
            const float clearAmount=static_cast<float>(1.0f-amount);
            rain.CaptureData(x,y,distance);
            const float rainPower=rain.GetDataFloat(0);
            const float rainStart=rain.GetDataFloat(1);
            const float rainRed=rain.GetDataFloat(2);
            const float rainGreen=rain.GetDataFloat(3);
            const float rainBlue=rain.GetDataFloat(4);
            const float rainFalloffX=rain.GetDataFloat(6);
            const float rainFalloffY=rain.GetDataFloat(7);
            const float rainFalloff=rain.GetDataFloat(5);
            FogFalloff=static_cast<float>(static_cast<float>(rainFalloff)*amount+
                static_cast<float>(clearAmount)*FogFalloff);
            FogFalloffX=static_cast<float>(static_cast<float>(clearAmount)*FogFalloffX+
                static_cast<float>(amount)*rainFalloffX);
            FogFalloffY=static_cast<float>(static_cast<float>(clearAmount)*FogFalloffY+
                static_cast<float>(amount)*rainFalloffY);
            DistFogStart=static_cast<float>(static_cast<float>(clearAmount)*DistFogStart+
                static_cast<float>(amount)*rainStart);
            DistFogPower=static_cast<float>(static_cast<float>(clearAmount)*DistFogPower+
                static_cast<float>(amount)*rainPower);
            redValue=static_cast<std::uint32_t>(static_cast<long long>(static_cast<float>(rainRed)*amount+
                static_cast<float>(clearAmount)*red));
            greenValue=static_cast<std::uint32_t>(static_cast<long long>(static_cast<float>(rainGreen)*amount+
                static_cast<float>(clearAmount)*green));
            blueValue=static_cast<std::uint32_t>(static_cast<long long>(static_cast<float>(rainBlue)*amount+
                static_cast<float>(clearAmount)*blue));
            if (view->Precipitation)
                view->Precipitation->SetPrecipFogColour(
                    static_cast<unsigned int>(static_cast<long long>(rainRed)),
                    static_cast<unsigned int>(static_cast<long long>(rainGreen)),
                    static_cast<unsigned int>(static_cast<long long>(rainBlue)));
            DistFogColour=((((blueValue|0xFFFF8000u)<<8)|greenValue)<<8)|redValue;
        }
    }
    return 1;
}

#include "../ecstasy/eMath.hpp"

// Own original variables0188C840/4C/64; PS2 windAxis has16-byte ELF storage.
float windAng; //native009B0A50
float swayMax=1.5f; //native00904AE8
bVector3 windAxis; //native009B3510

// PC0073CAD0..0073CC15. Full wind transform and shared-axis updates.
#pragma optimize("y", off)
void CreateWindRotMatrix(eView* pcView, bMatrix4* pcOutput,
                               int pcAngle, bMatrix4* pcSource)
{
    bMatrix4 pcMatrix;
    PcCopyMatrix4(&pcMatrix, pcSource);
    const int pcPhase = static_cast<int>((static_cast<float>(pcAngle) + windAng) * 65536.0f);
    const float pcSway = static_cast<float>(
        static_cast<float>(bSin(static_cast<unsigned short>(pcPhase / 360))) * swayMax);
    const bMatrix4 identity = { {1,0,0,0}, {0,1,0,0}, {0,0,1,0}, {0,0,0,1} };
    *pcOutput = identity;
    windAxis.x = 1.0f;
    windAxis.y = 0.0f;
    windAxis.z = 0.0f;
    if (pcView->Precipitation)
        PcNormalizeVector3(&windAxis, pcView->Precipitation->GetWind());
    pcMatrix.v1.x = -pcMatrix.v1.x;
    pcMatrix.v0.y = -pcMatrix.v0.y;
    pcMatrix.v3.x = pcMatrix.v3.y = pcMatrix.v3.z = 0.0f;
    pcMatrix.v3.w = 1.0f;
    eMulVector(&windAxis, &pcMatrix, &windAxis);
    const int pcRotation = static_cast<int>(static_cast<float>(pcSway) * 65536.0f) / 360;
    eCreateAxisRotationMatrix(pcOutput, windAxis, static_cast<unsigned short>(pcRotation));
    eRotateZ(pcOutput, pcOutput, static_cast<unsigned short>(pcRotation));
}
#pragma optimize("", on)



#include "OnlineManager.hpp"
#include "../misc/GameFlow.hpp"
#include "ScreenEffects.hpp"
#include "Scenery.hpp"
#include <cstring>

extern int PrecipitationEnable;
extern int TweakerPauseWorld;
unsigned int precipRENDER=1;
int OverRide;
float BaseDampness=1.0f;
float cameraMod=-0.03f;
float wspeed=45.0f;
float PrevailingMult=0.01f;
float maxWindEffect=25.0f;
int ONEpNoRainConnexion;

float GetPrecipitationTime()
{
    if (!TheOnlineManager.IsOnlineRace()) return WorldTimeSeconds;
    const unsigned int seconds=TheOnlineManager.mSunPhaseTime;
    return ((TheOnlineManager.GetMasterTime()+(seconds%503u)*1000u)%503000u)*0.001f;
}

float GetRainPhase(float x,float)
{
    const int phase=static_cast<int>((GetPrecipitationTime()*0.7142857313156128f+x*0.02f)*65536.0f);
    float value=bCos(static_cast<unsigned short>(phase/360));
    if (value<0.0f) value=0.0f;
    return 1.0f-std::fabs(value);
}

float GetCloudPhase(float x,float)
{
    const int phase=static_cast<int>((GetPrecipitationTime()*0.7142857313156128f+x*0.02f)*65536.0f);
    float value=bSin(static_cast<unsigned short>(phase/360));
    if (value<0.0f && !TheOnlineManager.IsOnlineRace()) value=0.0f;
    return 1.0f-std::fabs(value);
}

float GetDesiredRainIntensity(float x,float y)
{
    if (!TheOnlineManager.IsOnlineRace())
    {
        if (rainOverrideIntensity>0.0f) return rainOverrideIntensity;
        if (rainOverrideIntensity<0.0f) return 0.0f;
    }
    float rolly=GetRainPhase(x,y);
    if (TheOnlineManager.IsOnlineRace()) rolly*=rolly;
    if (RainAccessor.IsValid())
    {
        RainAccessor.CaptureData(x,y);
        if (!(rolly>RainAccessor.GetDataFloat(1))) return RainAccessor.GetDataFloat(0);
    }
    return 0.0f;
}

float GetDesiredCloudyness(float x,float y)
{
    const float rolly=GetCloudPhase(x,y);
    if (CloudAccessor.IsValid())
    {
        CloudAccessor.CaptureData(x,y);
        if (!(rolly>CloudAccessor.GetDataFloat(1))) return CloudAccessor.GetDataFloat(0);
    }
    return twkCloudsMinAmount;
}

int AmIinATunnelSlow(eView* view,int checkOverPass)
{
    CameraMover* mover=view->GetCameraMover();
    if (!mover) return 0;
    CameraAnchor* anchor=mover->GetAnchor();
    if (!anchor) return 0;
    const bVector3* position=anchor->GetGeometryPosition();
    bVector2 point(position->x, position->y);
    const float height=position->z;
    struct TestZone { static bool below(bVector2& point,float height,eTrackPathZoneType type)
    {
        TrackPathZone* zone=TheTrackPathManager.FindZone(&point,type,0);
        return zone && zone->Elevation>height;
    } };
    int state=TestZone::below(point,height,TRACK_PATH_ZONE_TUNNEL)?1:0;
    if (checkOverPass && (TestZone::below(point,height,TRACK_PATH_ZONE_OVERPASS) || TestZone::below(point,height,TRACK_PATH_ZONE_OVERPASS_SMALL) ||
                          TestZone::below(point,height,TRACK_PATH_ZONE_GARAGE)))
        state+=2;
    return state;
}

void OnScreenRain::Update(eView* view)
{
    const float elapsed=WorldTimeElapsed;
    const bVector3& velocity=*view->GetCamera()->GetVelocityPosition();
    const float speed=std::sqrt(velocity.z*velocity.z+velocity.x*velocity.x+velocity.y*velocity.y)*0.0001f;
    if (view->Precipitation->NoRain)
        NumOnScreen=0;
    else
    {
        if (eGetCurrentViewMode()>=EVIEWMODE_TWOH)
            NumOnScreen=view->Precipitation->GetRainIntensity()==0.0f?0:10;
        else
            NumOnScreen=view->Precipitation->GetRainIntensity()==0.0f?0:20;
    }
    for (int i=0;i<NumOnScreen;++i)
    {
        OnScreenRainPointsDef& point=Points[i];
        if (!OverRide) point.timer-=elapsed;
        if (point.timer<=0.0f)
        {
            point.timer=point.Maxtimer;
            point.x=bRandom(1.0f);
            point.y=bRandom(1.0f);
            continue;
        }
        point.y+=0.2f*point.DripSpeed*elapsed;
        if (point.y>1.0f || point.x>1.0f || point.x<0.0f)
            point.timer=0.0f;
        else
        {
            __declspec(align(16)) bVector3 sv(point.x-0.5f,point.y-0.1f,0.0f);
            PcNormalizeVector3(&sv,&sv);
            sv.x*=speed;
            sv.y*=speed;
            sv.z*=speed;
            point.x+=sv.x;
        }
        if (speed>0.0025f) point.DripShape=(point.DripShape+1)%4;
    }
}

void Rain::SeedCurtainXZ(RainPointsDef* rainpoints)
{
    const float distX=bRandom(CurtainLength);
    const float distZ=bRandom(TUNHEIGHT);
    const float offset=bRandom(10.0f);
    const bVector3& start=RainCurtainPos[0];
    const bVector3& end=RainCurtainPos[1];
    __declspec(align(16)) bVector3 along(end.x-start.x,end.y-start.y,end.z-start.z);
    PcNormalizeVector3(&along,&along);
    const bVector3 outward(outvex.x*offset,outvex.y*offset,outvex.z*offset);
    const bVector3 onEdge(start.x+along.x*distX,start.y+along.y*distX,start.z+along.z*distX);
    bVector3& point=rainpoints->NormalizedPoint[NewSwapBuffer];
    point.z=onEdge.z+outward.z;
    point.x=onEdge.x+outward.x;
    point.y=onEdge.y+outward.y;
    rainpoints->NormalizedPoint[NewSwapBuffer].z-=distZ;
    const bVector3& current=rainpoints->NormalizedPoint[NewSwapBuffer];
    bVector3& previous=rainpoints->NormalizedPoint[OldSwapBuffer];
    const float x=current.x;
    const long double y=current.y,z=current.z;
    previous.x=x;
    previous.y=static_cast<float>(y);
    previous.z=static_cast<float>(z);
}

void Rain::SeedCurtainX(RainPointsDef* rainpoints)
{
    const float distX=bRandom(CurtainLength);
    const float offset=bRandom(10.0f);
    const bVector3& start=RainCurtainPos[0];
    const bVector3& end=RainCurtainPos[1];
    __declspec(align(16)) bVector3 along(end.x-start.x,end.y-start.y,end.z-start.z);
    PcNormalizeVector3(&along,&along);
    const bVector3 outward(outvex.x*offset,outvex.y*offset,outvex.z*offset);
    const bVector3 onEdge(start.x+along.x*distX,start.y+along.y*distX,start.z+along.z*distX);
    bVector3& point=rainpoints->NormalizedPoint[NewSwapBuffer];
    point.z=onEdge.z+outward.z;
    point.x=onEdge.x+outward.x;
    point.y=onEdge.y+outward.y;
    const bVector3& current=rainpoints->NormalizedPoint[NewSwapBuffer];
    bVector3& previous=rainpoints->NormalizedPoint[OldSwapBuffer];
    const float x=current.x;
    const long double y=current.y,z=current.z;
    previous.y=static_cast<float>(y);
    previous.x=x;
    previous.z=static_cast<float>(z);
}

void Rain::Wind(float elapsed)
{
    static ChangingStatus windState=CHANGE;
    static float changetime;
    ParameterAccessorBlendByDistance& wind=WindAccessor[MyView->ID-1];
    if (wind.IsValid())
    {
        const bVector3* position=MyView->GetCamera()->GetPosition();
        wind.CaptureData(position->x,position->y,50.0f);
        const int angle=static_cast<int>(wind.GetDataFloat(1)*65536.0f)/360;
        PrevailingWindSpeed.x=bSin(static_cast<unsigned short>(angle));
        PrevailingWindSpeed.y=bCos(static_cast<unsigned short>(angle));
        PrevailingWindSpeed.z=0;
    }
    PrevailingWindSpeed*=PrevailingMult;
    eMulVector(&PrevailingWindSpeed,&world2localrot,&PrevailingWindSpeed);
    switch (windState)
    {
    case STEADY:
        windTime+=elapsed;
        if (windTime>=DesiredWindTime) windState=CHANGE;
        break;
    case CHANGE:
        DesiredWindTime=bRandom(5.0f)+1.0f;
        windTime=0;
        windState=CHANGING;
        DesiredwindSpeed.x=(bRandom(0.05f)-0.025f)*maxWindEffect;
        DesiredwindSpeed.y=(bRandom(0.05f)-0.025f)*maxWindEffect;
        DesiredwindSpeed.z=0;
        DesiredwindSpeed+=PrevailingWindSpeed;
        break;
    case CHANGING:
        windSpeed.x+=(DesiredwindSpeed.x-windSpeed.x)*elapsed;
        windSpeed.y+=(DesiredwindSpeed.y-windSpeed.y)*elapsed;
        changetime+=elapsed;
        if (changetime>=1.0f)
        {
            changetime=0;
            windState=STEADY;
        }
        break;
    }
}

void Rain::Update()
{
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING || TweakerPauseWorld) return;
    float tempMod=WorldTimeElapsed*30.0f;
    if (tempMod>1.0f) tempMod=1.0f;
    tempMod=1.0f-tempMod;
    const float timeMod=1.0f-tempMod*tempMod*tempMod;
    Camera* camera=MyView->GetCamera();
    const bVector3* cameraPosition=camera->GetPosition();
    const bVector3* cameraVelocity=camera->GetVelocityPosition();
    CameraMover* mover=MyView->GetCameraMover();
    CameraAnchor* anchor=mover->GetAnchor();
    __declspec(align(16)) bVector3 position,carDirection;
    if (mover->GetType()==CM_DRIVE_CUBIC && anchor)
    {
        local2world=*anchor->GetGeometryOrientation();
        const bVector3& anchorPosition=*anchor->GetGeometryPosition();
        position.x=anchorPosition.x;
        position.y=anchorPosition.y;
        position.z=anchorPosition.z;
        const bVector3& forward=*anchor->GetForwardVector();
        carDirection.x=forward.x;
        carDirection.y=forward.y;
        carDirection.z=forward.z;
        if (mover->GetLookbackAngle()) position-=carDirection*10.0f;
    }
    else
    {
        PcCopyMatrix4(&local2world,camera->GetCameraMatrix());
        local2world.v3.x=0.0f;local2world.v3.y=0.0f;local2world.v3.z=0.0f;local2world.v3.w=1.0f;
        const bVector3& forward=*camera->GetDirection();
        carDirection.x=forward.x;
        carDirection.y=forward.y;
        carDirection.z=forward.z;
        const bVector3 ahead=*cameraPosition+carDirection*1.0f;
        position.x=ahead.x;
        position.y=ahead.y;
        position.z=ahead.z;
    }
    twoDpos.x=cameraPosition->x;
    twoDpos.y=cameraPosition->y;
    inTunnel=0;
    inOverpass=0;
    float curElev=9999.0f;
    TrackPathZone* tunnel=TheTrackPathManager.FindZone(&twoDpos,TRACK_PATH_ZONE_TUNNEL,0);
    if (tunnel && tunnel->Elevation>position.z)
    {
        curElev=tunnel->Elevation;
        inTunnel=1;
        the_zone=tunnel;
    }
    const eTrackPathZoneType overpasses[]={
        TRACK_PATH_ZONE_OVERPASS,TRACK_PATH_ZONE_OVERPASS_SMALL,TRACK_PATH_ZONE_GARAGE
    };
    for (unsigned idx=0;idx<sizeof(overpasses)/sizeof(overpasses[0]);++idx)
    {
        const eTrackPathZoneType type=overpasses[idx];
        TrackPathZone* zone=TheTrackPathManager.FindZone(&twoDpos,type,0);
        if (zone && zone->Elevation>position.z && zone->Elevation<curElev)
        {
            curElev=zone->Elevation;
            the_zone=zone;
            inOverpass=1;
        }
    }
    fInvertMatrix(&world2localrot,&local2world);
    Wind(WorldTimeElapsed);
    Change(RAIN,rainPercent);
    if (mover->GetType()==CM_DRIVE_CUBIC)
    {
        eMulVector(&CamVelLOCAL,&world2localrot,cameraVelocity);
        CamVelLOCAL*=cameraMod;
        CamVelLOCAL.y=0.0f;
        LenModifier=PcMagnitudeVector3(&CamVelLOCAL);
        if (LenModifier>1.0f)
        {
            LenModifier=1.0f;
            PcNormalizeVector3(&CamVelLOCAL,&CamVelLOCAL);
        }
    }
    else CamVelLOCAL.x=CamVelLOCAL.y=CamVelLOCAL.z=0;
    if (precipDEBUG) Debug();
    PcNormalizeVector3(&carDirection,&carDirection);
    unsigned short angle=static_cast<unsigned short>(0x4000-bASin(carDirection.x+
        (carDirection.z+carDirection.y)*0.0f));
    if (carDirection.y<0.0f) angle=static_cast<unsigned short>(0xfbb4-angle);
    __declspec(align(16)) bMatrix4 matrix;
    eCreateRotationZ(&matrix,angle);
    { const bVector4 row = {position.x,position.y,position.z,1.0f}; matrix.v3 = row; }
    PcCopyMatrix4(&local2world,&matrix);
    __declspec(align(16)) bVector3 carCross;
    PcCrossVector3(&carCross,&carDirection,&OldCarDirection);
    static unsigned short oldangle[2];
    const int player=MyView->ID==EVIEW_PLAYER1?0:1;
    float floatAngle=static_cast<unsigned short>(oldangle[player]-angle);
    oldangle[player]=angle;
    if (floatAngle>=32768.0f) floatAngle-=65536.0f;
    if (floatAngle>400.0f) floatAngle=400.0f;
    if (floatAngle<-400.0f) floatAngle=-400.0f;
    aabbMax.x=precipBoundX*0.5f+precipAheadX;
    aabbMin.x=precipBoundX*-0.5f+precipAheadX;
    aabbMax.y=precipBoundY*0.5f+precipAheadY;
    aabbMin.y=precipBoundY*-0.5f+precipAheadY;
    const unsigned int tb=NewSwapBuffer;
    NewSwapBuffer=OldSwapBuffer;
    OldSwapBuffer=tb;
    const unsigned int diff=350u-(DesiredNumOfType[RAIN]+DesiredNumOfType[INACTIVE]);
    if (diff)
    {
        for (int type=0;type<NUMTYPES;++type)
            if (DesiredNumOfType[type]>=diff)
            {
                DesiredNumOfType[type]-=diff;
                break;
            }
    }
    bool steadyPrecip=true;
    for (int type=0;type<NUMTYPES;++type)
        if (NumOfType[type]!=DesiredNumOfType[type]) steadyPrecip=false;
    twoDpos.x=position.x;
    twoDpos.y=position.y;
    NoRain=inOverpass || inTunnel;
    if (MyView->ID==EVIEW_PLAYER1) ONEpNoRainConnexion=NoRain;
    NoRainAhead=NoRain;
    renderCount=0;
    for (int i=0;i<NumRainPoints;++i)
    {
        RainPointsDef2& info=RainPointsInf[i];
        const unsigned int type=info.type;
        bVector3& point=RainPoints[i].NormalizedPoint[NewSwapBuffer];
        bVector3& old=RainPoints[i].NormalizedPoint[OldSwapBuffer];
        if (info.status==1 || info.status==2)
        {
            if (!steadyPrecip)
            {
                for (unsigned int candidate=0;candidate<NUMTYPES;++candidate)
                    if (candidate!=type && NumOfType[candidate]<DesiredNumOfType[candidate])
                    {
                        --NumOfType[type];
                        info.type=static_cast<unsigned char>(candidate);
                        ++NumOfType[candidate];
                        break;
                    }
            }
            if (info.type!=INACTIVE)
            {
                if (info.status==1)
                {
                    point.z+=precipBoundZ;
                    old.z+=precipBoundZ;
                }
                info.status=0;
                ++renderCount;
            }
            else if (info.status==1)
            {
                point.z=bRandom(precipBoundZ)+precipAheadZ;
                info.status=2;
            }
        }
        else if (!info.status)
        {
            ++renderCount;
            const float drift=floatAngle*0.00005f;
            point.y+=point.x*drift;
            old.y+=old.x*drift;
            const float wind=precipWindEffect[type][info.subType];
            const bVector3& velocity=Velocities[type][i%10];
            point.x=old.x+CamVelLOCAL.x+(windSpeed.x*wind+velocity.x)*timeMod;
            point.y=old.y+CamVelLOCAL.y+(windSpeed.y*wind+velocity.y)*timeMod;
            point.z=old.z+CamVelLOCAL.z+(windSpeed.z*wind+velocity.z)*timeMod;
            if (point.z<0.0f)
            {
                info.status=1;
                --renderCount;
            }
            else if (point.x>aabbMax.x)
            {
                point.x-=precipBoundX; old.x-=precipBoundX;
            }
            else if (point.x<aabbMin.x)
            {
                point.x+=precipBoundX; old.x+=precipBoundX;
            }
            else if (point.y>aabbMax.y)
            {
                point.y-=precipBoundY; old.y-=precipBoundY;
            }
            else if (point.y<aabbMin.y)
            {
                point.y+=precipBoundY; old.y+=precipBoundY;
            }
        }
        if (NoRain)
        {
            if (!info.status) --renderCount;
            --NumOfType[info.type];
            info.type=INACTIVE;
            ++NumOfType[INACTIVE];
            info.status=2;
        }
    }
}

void Rain::UpdateAndRenderCurtain()
{
    TrackPathZone* zone=static_cast<TrackPathZone*>(the_zone);
    if (zone->NumPoints>5) return;
    const int numCurtainPoints=static_cast<int>(intensity*200.0f);
    const bVector3* direction=MyView->GetCamera()->GetDirection();
    __declspec(align(16)) bMatrix4 l2w;
    PcCopyMatrix4(&l2w,&local2world);
    l2w.v3.x=0.0f;l2w.v3.y=0.0f;l2w.v3.z=0.0f;l2w.v3.w=1.0f;
    __declspec(align(16)) bVector3 camVelloc;
    eMulVector(&camVelloc,&l2w,&CamVelLOCAL);
    const bVector2 center((zone->BBoxMin.x+zone->BBoxMax.x)*0.5f,(zone->BBoxMin.y+zone->BBoxMax.y)*0.5f);
    const bVector2 cp((RainCurtainPos[1].x+RainCurtainPos[0].x)*0.5f,(RainCurtainPos[1].y+RainCurtainPos[0].y)*0.5f);
    bVector2 outvex2(cp.x-center.x,cp.y-center.y);
    bNormalize(&outvex2,&outvex2);
    outvex.x=outvex2.x;
    outvex.y=outvex2.y;
    outvex.z=0;
    bVector2 outside(cp.x+5.0f*outvex2.x, cp.y+5.0f*outvex2.y);
    TrackPathZone* other=TheTrackPathManager.FindZone(&outside,TRACK_PATH_ZONE_TUNNEL,0);
    if (other && other!=the_zone) return;
    for (int i=0;i<numCurtainPoints;++i)
    {
        RainPointsDef& drop=CurtainRainPoints[i];
        bVector3& point=drop.NormalizedPoint[NewSwapBuffer];
        const bVector3& old=drop.NormalizedPoint[OldSwapBuffer];
        const float wind=precipWindEffect[RAIN][HEAVY];
        const bVector3& velocity=Velocities[RAIN][i%10];
        point.x=old.x+camVelloc.x+(windSpeed.x*wind+velocity.x);
        point.y=old.y+camVelloc.y+(windSpeed.y*wind+velocity.y);
        point.z=old.z+camVelloc.z+(windSpeed.z*wind+velocity.z);
        if (point.z<RainCurtainPos[3].z || point.z>RainCurtainPos[0].z)
        {
            SeedCurtainX(&drop);
            continue;
        }
        __declspec(align(16)) bVector3 down(old.x-point.x,old.y-point.y,old.z-point.z),across;
        PcNormalizeVector3(&down,&down);
        PcCrossVector3(&across,direction,&down);
        const float width=2.0f*precipRadius[RAIN].x;
        across.x*=width; across.y*=width; across.z*=width;
        const float length=LenModifier+precipRadius[RAIN].y;
        down.x*=length; down.y*=length; down.z*=length;
        bVector3* corners=PRECIPpoly[RAIN].Vertices;
        const bVector3 diagonal(down.x+across.x,down.y+across.y,down.z+across.z);
        corners[0].z=point.z-diagonal.z;
        corners[0].x=point.x-diagonal.x;
        corners[0].y=point.y-diagonal.y;
        corners[1].z=point.z+(across.z-down.z);
        corners[1].x=point.x+(across.x-down.x);
        corners[1].y=point.y+(across.y-down.y);
        corners[3].z=point.z+(down.z-across.z);
        corners[3].x=point.x+(down.x-across.x);
        corners[3].y=point.y+(down.y-across.y);
        corners[2].z=point.z+diagonal.z;
        corners[2].x=point.x+diagonal.x;
        corners[2].y=point.y+diagonal.y;
        MyView->Render(&PRECIPpoly[RAIN],texture_info[RAIN],&eMathIdentityMatrix,0,0.5f);
    }
}

void Rain::Render()
{
    if (!PrecipitationEnable || !precipRENDER || TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING ||
        !renderCount) return;
    __declspec(align(16)) bVector3 direction=*MyView->GetCamera()->GetDirection();
    eMulVector(&direction,&world2localrot,&direction);
    bMatrix4* matrix=PcAllocateSceneryMatrices(1);
    if (!matrix) return;
    *matrix=local2world;
    const unsigned int count=NumRainPoints;
    for (int type=RAIN;type<INACTIVE;++type)
    {
        if (!NumOfType[type]) continue;
        if (!BeginRainBatch(MyView,texture_info[type],matrix,renderCount)) return;
        for (unsigned int i=0;i<count;++i)
        {
            RainQuad quad;
            if (RainPointsInf[i].type!=type || RainPointsInf[i].status) continue;
            const bVector3& point=RainPoints[i].NormalizedPoint[NewSwapBuffer];
            const bVector3& old=RainPoints[i].NormalizedPoint[OldSwapBuffer];
            __declspec(align(16)) bVector3 down=old-point,across;
            PcNormalizeVector3(&down,&down);
            PcCrossVector3(&across,&direction,&down);
            const float width=precipRadius[type].x;
            across.x*=width; across.y*=width; across.z*=width;
            const float length=precipRadius[type].y+LenModifier;
            down.x*=length; down.y*=length; down.z*=length;
            if (RainPointsInf[i].status) continue;
            const bVector3& current=RainPoints[i].NormalizedPoint[NewSwapBuffer];
            quad.position.x=current.x;
            quad.position.y=current.y;
            quad.position.z=current.z;
            std::memcpy(&quad.colour,PRECIPpoly[RAIN].Colours[0],sizeof(quad.colour));
            quad.across.x=across.x;
            quad.across.y=across.y;
            quad.across.z=across.z;
            quad.down.x=down.x;
            quad.down.y=down.y;
            quad.down.z=down.z;
            quad.u1=(i%10)*0.1f;
            quad.u0=quad.u1+0.1f;
            const float v=quad.v0;
            quad.v0=quad.v1;
            quad.v1=v;
            AppendRainQuad(quad);
        }
        EndRainBatch();
    }
}

void Rain::UpdateAndRender()
{
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING) return;
    float elapsed=WorldTimeElapsed;
    if (TheGameFlowManager.IsPaused())
    {
        ScreenEffectDef effect;
        effect.r=static_cast<float>(fogR);
        effect.g=static_cast<float>(fogG);
        effect.b=static_cast<float>(fogB);
        effect.a=128.0f;
        effect.UpdateFnc=0;
        effect.intensity=eGetCurrentViewMode()>=EVIEWMODE_TWOH && intensity>0.0f ?
            CloudIntensity*8.0f:CloudIntensity;
        MyView->ScreenEffects->AddScreenEffect(SE_TINT,&effect,1,SEC_FRAME);
        Render();
        return;
    }
    OSrain.Update(MyView);
    windAng+=wspeed*elapsed;
    if (windAng>360.0f) windAng=0.0f;
    if (!PrecipitationEnable)
    {
        inTunnel=inOverpass=0;
        inTunnel=AmIinATunnelSlow(MyView,1);
        if (inTunnel&2)
        {
            inOverpass=1;
            inTunnel=0;
        }
        if (inTunnel) inTunnel=1;
        intensity=RoadDampness=0.0f;
        return;
    }
    if (precipDEBUG) RoadDampness=BaseDampness;
    else
    {
        if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING)
        {
            DesiredRoadDampness=1.0f;
            return;
        }
        DesiredRoadDampness=intensity==0.0f?0.0f:BaseDampness;
    }
    const bool increasing=DesiredRoadDampness>RoadDampness;
    RoadDampness+=(DesiredRoadDampness-RoadDampness)*0.005f;
    if (!increasing && RoadDampness<0.05f) RoadDampness=0;
    if (RainAccessor.IsValid() && CloudAccessor.IsValid())
    {
        const bVector3* position=MyView->GetCamera()->GetPosition();
        const float x=position->x,y=position->y;
        DesiredIntensity=GetDesiredRainIntensity(x,y);
        DesiredCloudyness=DesiredIntensity>0.0f?DesiredIntensity:GetDesiredCloudyness(x,y);
        if (eGetCurrentViewMode()>=EVIEWMODE_TWOH) DesiredIntensity*=0.125f;
    }
    if (elapsed==0.0f) elapsed=0.001f;
    const float reciprocal=1.0f/elapsed;
    intensity+=(DesiredIntensity-intensity)/reciprocal;
    if (DesiredIntensity==0.0f && intensity<0.01f) intensity=0;
    if (intensity>1.0f) intensity=1.0f;
    CloudIntensity+=(DesiredCloudyness-CloudIntensity)/(10.0f*reciprocal);
    if (DesiredCloudyness==0.0f && CloudIntensity<twkCloudsMinAmount+0.01f)
        CloudIntensity=twkCloudsMinAmount;
    if (CloudIntensity>1.0f) CloudIntensity=1.0f;
    SetRainIntensity(intensity);
    percentPrecip[RAIN]=1.0f;
    Update();
    Render();
    Rain* precipitation=MyView->Precipitation;
    if (!precipitation || (!precipitation->inTunnel && !precipitation->inOverpass))
    {
        IsValidRainCurtainPos=CT_INACTIVE;
        return;
    }
    switch (IsValidRainCurtainPos)
    {
    case CT_INACTIVE:
        IsValidRainCurtainPos=CT_TURNON;
        FindCurtains();
        FindCurtain();
        for (unsigned idx=0;idx<sizeof(CurtainRainPoints)/sizeof(CurtainRainPoints[0]);++idx) SeedCurtainXZ(&CurtainRainPoints[idx]);
        break;
    case CT_TURNON:
        IsValidRainCurtainPos=CT_ACTIVE;
        FindCurtain();
        break;
    case CT_ACTIVE:
        FindCurtain();
        break;
    case CT_OVERIDE:
        IsValidRainCurtainPos=CT_ACTIVE;
        break;
    }
    UpdateAndRenderCurtain();
}
