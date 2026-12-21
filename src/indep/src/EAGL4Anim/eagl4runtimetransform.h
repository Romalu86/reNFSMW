#pragma once
#include "../../libs/support/utility/UMath.h"
#include <cstddef>
namespace EAGL4 {
class Transform {
public:
    Transform();
    Transform(const Transform&);
    Transform& operator=(const Transform&);
    static void* operator new(std::size_t,const char*);
    static void* operator new[](std::size_t,const char*);
    static void operator delete(void*,std::size_t);
    static void operator delete[](void*,std::size_t);
    void BuildSRT(float,float,float,float,float,float,float,float,float);
    void BuildSQT(float,float,float,float,float,float,float,float,float,float);
    void BuildQT(float,float,float,float,float,float,float);
    void BuildScale(float,float,float,float);
    void BuildTranslate(float,float,float);
    void BuildIdentity();
    void BuildZero();
    void BuildRotTrans(const UMath::Matrix3*,const UMath::Vector4*);
    void BuildRotTrans(const UMath::Matrix3*,const UMath::Vector3*);
    void ExtractRotTrans(UMath::Matrix3*,UMath::Vector3*) const;
    void BuildMatrix(const UMath::Matrix4*);
    void BuildRotate(float,float,float,float);
    void ReplaceRotate(float,float,float,float);
    void TransformPoints(unsigned int,const UMath::Vector3*,unsigned int,UMath::Vector3*,unsigned int) const;
    void TransformPoints(unsigned int,const UMath::Vector3*,UMath::Vector3*) const;
    void TransformPoints(unsigned int,const UMath::Vector4*,unsigned int,UMath::Vector4*,unsigned int) const;
    void TransformPoints(unsigned int,const UMath::Vector4*,UMath::Vector4*) const;
    void TransformPoints(unsigned int,const UMath::Vector3*,unsigned int,UMath::Vector4*,unsigned int) const;
    void TransformPoints(unsigned int,const UMath::Vector3*,UMath::Vector4*) const;
    void TransformPoints(unsigned int,const UMath::Vector4*,unsigned int,UMath::Vector3*,unsigned int) const;
    void TransformPoints(unsigned int,const UMath::Vector4*,UMath::Vector3*) const;
    void TransformVector(const UMath::Vector3&,UMath::Vector3&) const;
    void TransformPoint(const UMath::Vector3&,UMath::Vector3&) const;
    void OrthoInverse(Transform*) const;
    void Inverse(Transform*) const;
    void Inverse();
    void Transpose();
    static void Transpose(const Transform&,Transform&);
    static float Invert(const Transform&,Transform&);
    void AddWeightedSRT(float,const Transform&);
    void PostMult(const Transform&,Transform*) const;
    void PostMult(const Transform&);
    void PreMult(const Transform&);
    void AppendScale(float,float,float,float);
    void AppendRotate(float,float,float,float);
    void AppendTranslate(float,float,float);
    void AppendRotTrans(const UMath::Matrix3*,const UMath::Vector4*);
    void AppendRotTrans(const UMath::Matrix3*,const UMath::Vector3*);
    void AppendMatrix(const UMath::Matrix4*);
    void PrependScale(float,float,float,float);
    void PrependRotate(float,float,float,float);
    void PrependTranslate(float,float,float);
    void PrependRotTrans(const UMath::Matrix3*,const UMath::Vector4*);
    void PrependMatrix(const UMath::Matrix4*);
    UMath::Matrix4 m;
};
void MultMatrix(const UMath::Matrix4*,const UMath::Matrix4*,UMath::Matrix4*);
}
