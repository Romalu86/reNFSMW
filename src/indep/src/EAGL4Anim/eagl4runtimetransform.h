#pragma once
#include "../../libs/support/utility/UMath.h"
#include <cstddef>
namespace EAGL4 {
class Transform {
public:
    Transform();
    Transform(const Transform& other);
    Transform& operator=(const Transform& other);
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new[](std::size_t size,const char* allocationName);
    static void operator delete(void* memory,std::size_t size);
    static void operator delete[](void* memory,std::size_t size);
    void BuildSRT(float sx,float sy,float sz,float rx,float ry,float rz,float tx,float ty,float tz);
    void BuildSQT(float sx,float sy,float sz,float qx,float qy,float qz,float qw,float tx,float ty,float tz);
    void BuildQT(float qx,float qy,float qz,float qw,float tx,float ty,float tz);
    void BuildScale(float x,float y,float z,float w);
    void BuildTranslate(float x,float y,float z);
    void BuildIdentity();
    void BuildZero();
    void BuildRotTrans(const UMath::Matrix3* pRot,const UMath::Vector4* pTrans);
    void BuildRotTrans(const UMath::Matrix3* pRot,const UMath::Vector3* pTrans);
    void ExtractRotTrans(UMath::Matrix3* pRot,UMath::Vector3* pTrans) const;
    void BuildMatrix(const UMath::Matrix4* pMat);
    void BuildRotate(float angle360,float vectorx,float vectory,float vectorz);
    void ReplaceRotate(float angle360,float vectorx,float vectory,float vectorz);
    void TransformPoints(unsigned int num,const UMath::Vector3* source,unsigned int sourceStride,UMath::Vector3* dest,unsigned int destStride) const;
    void TransformPoints(unsigned int num,const UMath::Vector3* source,UMath::Vector3* dest) const;
    void TransformPoints(unsigned int num,const UMath::Vector4* source,unsigned int sourceStride,UMath::Vector4* dest,unsigned int destStride) const;
    void TransformPoints(unsigned int num,const UMath::Vector4* source,UMath::Vector4* dest) const;
    void TransformPoints(unsigned int num,const UMath::Vector3* source,unsigned int sourceStride,UMath::Vector4* dest,unsigned int destStride) const;
    void TransformPoints(unsigned int num,const UMath::Vector3* source,UMath::Vector4* dest) const;
    void TransformPoints(unsigned int num,const UMath::Vector4* source,unsigned int sourceStride,UMath::Vector3* dest,unsigned int destStride) const;
    void TransformPoints(unsigned int num,const UMath::Vector4* source,UMath::Vector3* dest) const;
    void TransformVector(const UMath::Vector3& src,UMath::Vector3& dest) const;
    void TransformPoint(const UMath::Vector3& src,UMath::Vector3& dest) const;
    void OrthoInverse(Transform* retOutput) const;
    void Inverse(Transform* retOutput) const;
    void Inverse();
    void Transpose();
    static void Transpose(const Transform& a,Transform& at);
    static float Invert(const Transform& input,Transform& output);
    void AddWeightedSRT(float weight,const Transform& srt);
    void PostMult(const Transform& second,Transform* pOutput) const;
    void PostMult(const Transform& second);
    void PreMult(const Transform& first);
    void AppendScale(float x,float y,float z,float w);
    void AppendRotate(float angle360,float vectorx,float vectory,float vectorz);
    void AppendTranslate(float x,float y,float z);
    void AppendRotTrans(const UMath::Matrix3* pRot,const UMath::Vector4* pTrans);
    void AppendRotTrans(const UMath::Matrix3* pRot,const UMath::Vector3* pTrans);
    void AppendMatrix(const UMath::Matrix4* pMat);
    void PrependScale(float x,float y,float z,float w);
    void PrependRotate(float angle360,float vectorx,float vectory,float vectorz);
    void PrependTranslate(float x,float y,float z);
    void PrependRotTrans(const UMath::Matrix3* pRot,const UMath::Vector4* pTrans);
    void PrependMatrix(const UMath::Matrix4* pMat);
    UMath::Matrix4 m;
};
void MultMatrix(const UMath::Matrix4* pm1,const UMath::Matrix4* pm2,UMath::Matrix4* presult);
}
