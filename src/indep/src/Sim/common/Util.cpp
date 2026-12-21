#include "../../../libs/support/utility/UMath.h"
#include "../../../libs/support/utility/UVector.h"

// PC 006E8F50 | PS2 Util_GenerateCarTensor__FffffRCQ25UMath7Vector3
// Explicit float stores retain the native x87 staging. MSVC matching remains
// unverified; y2/z2 and the Z-axis factor stay extended until their observed stores.
UMath::Vector3 Util_GenerateCarTensor(float mass,float width,float height,float length,
                                    const UMath::Vector3& tensorScale)
{
    float z2=static_cast<float>(length)+length;
    float y2=static_cast<float>(height)+height;
    float x2=static_cast<float>(width)+width;
    x2=static_cast<float>(x2*x2);
    y2=y2*y2;
    z2=z2*z2;
    UMath::Vector3 t;
    t.x=static_cast<float>((z2+y2)*0.083333335816860198974609375f);
    t.y=static_cast<float>((z2+x2)*0.083333335816860198974609375f);
    t.x=static_cast<float>(static_cast<float>(t.x)*mass);
    t.y=static_cast<float>(static_cast<float>(t.y)*mass);
    t.z=static_cast<float>(((y2+x2)*0.083333335816860198974609375f)*mass);
    t.x=static_cast<float>(static_cast<float>(t.x)*tensorScale.x);
    t.y=static_cast<float>(static_cast<float>(t.y)*tensorScale.y);
    t.z=static_cast<float>(static_cast<float>(t.z)*tensorScale.z);
    return t;
}

#include <cmath>

float gPcArcSineTable[512]={};
#pragma bss_seg(push, ".bss$B30")
bool gPcArcSineTableInitialized;
#pragma bss_seg(pop)

void PcInitializeArcSineTable()
{
    if(gPcArcSineTableInitialized) return;
    for(int index=0;index<512;++index)
        gPcArcSineTable[index]=static_cast<float>(std::sin((static_cast<float>(index)*0.00048828125f)*6.2831854820251465f));
    gPcArcSineTableInitialized=true;
}

float PcArcSineTurns(float value)
{
    if(value==1.0f) return 0.25f;
    if(value==-1.0f) return -0.25f;
    if(!gPcArcSineTableInitialized) PcInitializeArcSineTable();
    bool negative=false;
    if(value<0.0f) { negative=true;value*=-1.0f; }
    int lower=0;
    int upper=static_cast<int>(static_cast<long long>(static_cast<float>(value)*512.0f));
    while(upper-lower>1)
    {
        const int middle=(upper+lower)>>1;
        if(gPcArcSineTable[middle]>value) upper=middle;
        else lower=middle;
    }
    const float fraction=(static_cast<float>(value)-gPcArcSineTable[lower])/(static_cast<float>(gPcArcSineTable[upper])-gPcArcSineTable[lower]);
    float result=(fraction+lower)*0.00048828125f;
    if(negative) result*=-1.0f;
    return static_cast<float>(result);
}

UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3& vec,const UMath::Vector3* InUp)
{
    UMath::Vector4 up;
    up.x=0.0f;up.y=1.0f;up.z=0.0f;up.w=0.0f;
    if(InUp) { up.x=InUp->x;up.y=InUp->y;up.z=InUp->z; }
    UMath::Matrix4 result;
    result.v2.x=vec.x;result.v2.y=vec.y;result.v2.z=vec.z;result.v2.w=0.0f;
    PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(result.v2),reinterpret_cast<UMath::Vector3&>(result.v2));
    PcNormalizedCrossUMathVector3(reinterpret_cast<const UMath::Vector3&>(up),reinterpret_cast<const UMath::Vector3&>(result.v2),reinterpret_cast<UMath::Vector3&>(result.v0));
    PcCrossUMathVector4XYZ(result.v2,result.v0,result.v1);
    result.v3=UMath::Vector4::kIdentity;
    result.v0.w=0.0f;result.v2.w=0.0f;result.v1.w=0.0f;
    return result;
}

#include <cstdlib>
#include <cstdint>
float VU0_Atan2(float opposite,float adjacent);

// Original method candidates are retained; their PC identity is provisional.
UMath::Matrix4 Util_GenerateMatrixUnit(const UMath::Vector3& unitVector)
{
    UMath::Vector4 up;
    up.x=0.0f;up.y=1.0f;up.z=0.0f;up.w=0.0f;
    UMath::Matrix4 result;
    result.v2.x=unitVector.x;result.v2.y=unitVector.y;result.v2.z=unitVector.z;result.v2.w=0.0f;
    PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(result.v2),reinterpret_cast<UMath::Vector3&>(result.v2));
    PcNormalizedCrossUMathVector3(reinterpret_cast<const UMath::Vector3&>(up),reinterpret_cast<const UMath::Vector3&>(result.v2),reinterpret_cast<UMath::Vector3&>(result.v0));
    PcCrossUMathVector4XYZ(result.v2,result.v0,result.v1);
    result.v3=UMath::Vector4::kIdentity;
    result.v0.w=0.0f;result.v2.w=0.0f;result.v1.w=0.0f;
    return result;
}

float Util_GaussRandom()
{
    static bool valueIsSaved=false;
    static float value=0.0f;
    if(valueIsSaved) { valueIsSaved=false;return value; }
    float u1,u2;
    float s;
    do
    {
        u1=static_cast<float>(static_cast<float>(std::rand())*0.00006103701889514923f-1.0f);
        const float second=static_cast<float>(std::rand())*0.00006103701889514923f-1.0f;
        u2=static_cast<float>(second);
        s=second*u2+static_cast<float>(u1)*u1;
    } while(s>=1.0f);
    const float temp=static_cast<float>((std::log(s)/s)*-2.0f);
    const float result=rsqrt(temp);
    valueIsSaved=true;
    value=static_cast<float>(static_cast<float>(u2)*result);
    return static_cast<float>(result*u1);
}

UMath::Vector3 Util_PerturbVector(float yRot,float zRot,const UMath::Vector3& vec)
{
    UMath::Matrix4 mat;
    UMath::Vector3 result;
    VU0_MATRIX4setyrot(mat,yRot);
    PcRotateVector3ByMatrix4(vec,mat,result);
    VU0_MATRIX4setzrot(mat,zRot);
    PcRotateVector3ByMatrix4(result,mat,result);
    return result;
}

UMath::Vector3 Util_PerturbVector(const UMath::Vector3& vec,float arcPct)
{
    const float yRot=static_cast<float>(static_cast<long double>(Util_GaussRandom())*arcPct);
    const float zRot=static_cast<float>(static_cast<long double>(Util_GaussRandom())*arcPct);
    UMath::Matrix4 mat;
    UMath::Vector3 result;
    VU0_MATRIX4setyrot(mat,yRot);
    PcRotateVector3ByMatrix4(vec,mat,result);
    VU0_MATRIX4setzrot(mat,zRot);
    PcRotateVector3ByMatrix4(result,mat,result);
    return result;
}

void Util_VecToPoleDepthAndLong(const UMath::Vector3& vec,float& poleDepth,float& longitude)
{
    const UMath::Vector3 vecNorm=vec;
    poleDepth=static_cast<float>(1.0f-(static_cast<float>(vecNorm.y)+1.0f)*0.5f);
    float a=1.0f-VU0_Atan2(vecNorm.x,vecNorm.z);
    longitude=static_cast<float>(a);
    if(a<0.0f)
    {
        a=longitude;
        do { a+=1.0f; } while(a<0.0f);
        longitude=static_cast<float>(a);
    }
    if(longitude>1.0f)
    {
        a=longitude;
        do { a-=1.0f; } while(a>1.0f);
        longitude=static_cast<float>(a);
    }
}

char Util_CharMapLookup(float x,float y,char* pMap,int width,int height)
{
    const int row=static_cast<int>(static_cast<float>(height-1)*y);
    const int column=static_cast<int>(static_cast<float>(width-1)*x);
    return pMap[row*width+column];
}
