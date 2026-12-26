#include "../eagl4anim/Skeleton.h"
#include "../eagl4anim/BoneMask.h"
#include <cstring>

namespace EAGL4Anim {
void Skeleton::BuildBoneMask(int boneIdx,bool subtree,BoneMask& bm,int rootBoneIdx) const
{
    bm.SetAll(false);
    const BoneData* bones=GetBoneData();
    int i=boneIdx;
    do { bm.SetBone(i,true); i=bones[i].mParentIdx; } while (i>=rootBoneIdx);
    if (subtree) for (i=GetNumBones()-1;i>boneIdx;--i) {
        int parentIndex=bones[i].mParentIdx;
        while (parentIndex>boneIdx) parentIndex=bones[parentIndex].mParentIdx;
        if (parentIndex==boneIdx) bm.SetBone(i,true);
    }
}

void Skeleton::BuildMirrorBoneMask(const BoneMask& bm,BoneMask& result) const
{
    if (&bm==&result) {
        BoneMask sourceMask(bm);
        result.SetAll(false);
        for (int i=0;i<GetNumBones();++i) if (sourceMask.GetBone(i)) result.SetBone(GetBoneData(i).mLeftRightIdx,true);
    } else {
        result.SetAll(false);
        for (int i=0;i<GetNumBones();++i) if (bm.GetBone(i)) result.SetBone(GetBoneData(i).mLeftRightIdx,true);
    }
}

void Skeleton::BuildSymmetricBoneMask(const BoneMask& bm,BoneMask& result) const
{
    if (&bm==&result) {
        for (int i=0;i<GetNumBones();++i) if (bm.GetBone(i)) result.SetBone(GetBoneData(i).mLeftRightIdx,true);
    } else {
        result.SetAll(false);
        for (int i=0;i<GetNumBones();++i) if (bm.GetBone(i)) {
            result.SetBone(GetBoneData(i).mLeftRightIdx,true);
            result.SetBone(i,true);
        }
    }
}

void Skeleton::GetBoneLengthScale(float* originalScale) const
{
    for (int i=0;i<GetNumBones();++i) originalScale[i]=GetBoneData(i).mS.x;
}

void Skeleton::RestoreBoneLengthScale(const float* originalScale)
{
    for (int i=0;i<GetNumBones();++i) GetBoneData(i).mS.x=originalScale[i];
    SetInvBoneScales(0);
}

void Skeleton::ScaleBoneLength(int boneId,float scale,float* invScaleBuffer)
{
    const float inv=static_cast<float>(1.0f/scale);
    BoneData* bone=&GetBoneData(boneId);
    BoneData* boneEnd=GetBoneData()+GetNumBones()-1;
    if (GetInvBoneScales()!=invScaleBuffer) {
        for (int i=0;i<GetNumBones();++i) invScaleBuffer[i]=1.0f;
        SetInvBoneScales(invScaleBuffer);
    }
    bone->mS.x=static_cast<float>(static_cast<float>(scale)*bone->mS.x);
    for (BoneData* child=bone+1;child<=boneEnd;++child) if (child->mParentIdx==boneId) {
        const int i=static_cast<int>(child-GetBoneData());
        invScaleBuffer[i]=static_cast<float>(static_cast<float>(inv)*invScaleBuffer[i]);
    }
}

void Skeleton::GetStillPose(float* pose,const BoneMask* mask) const
{
    const int n = GetNumBones();
    if (mask)
    {
        if (GetInvBoneScales())
        {
            for (int i = 0; i < n; pose+=12, ++i)
            {
                if (!mask->GetBone(i))
                    continue;
                const BoneData& b=GetBoneData(i);
                pose[0] = b.mS.x;
                pose[1] = b.mS.y;
                pose[2] = b.mS.z;
                pose[3] = GetInvBoneScales()[i];
                pose[4] = b.mQ.x;
                pose[5] = b.mQ.y;
                pose[6] = b.mQ.z;
                pose[7] = b.mQ.w;
                pose[8] = b.mT.x;
                pose[9] = b.mT.y;
                pose[10] = b.mT.z;
                pose[11] = 1.0f;
            }
        }
        else
        {
            for (int i = 0; i < n; pose+=12, ++i)
            {
                if (!mask->GetBone(i))
                    continue;
                const BoneData& b=GetBoneData(i);
                pose[0] = b.mS.x;
                pose[1] = b.mS.y;
                pose[2] = b.mS.z;
                pose[3] = 1.0f;
                pose[4] = b.mQ.x;
                pose[5] = b.mQ.y;
                pose[6] = b.mQ.z;
                pose[7] = b.mQ.w;
                pose[8] = b.mT.x;
                pose[9] = b.mT.y;
                pose[10] = b.mT.z;
                pose[11] = 1.0f;
            }
        }
    }
    else
    {
        if (GetInvBoneScales())
        {
            for (int i = 0; i < n; pose+=12, ++i)
            {
                const BoneData& b=GetBoneData(i);
                pose[0] = b.mS.x;
                pose[1] = b.mS.y;
                pose[2] = b.mS.z;
                pose[3] = GetInvBoneScales()[i];
                pose[4] = b.mQ.x;
                pose[5] = b.mQ.y;
                pose[6] = b.mQ.z;
                pose[7] = b.mQ.w;
                pose[8] = b.mT.x;
                pose[9] = b.mT.y;
                pose[10] = b.mT.z;
                pose[11] = 1.0f;
            }
        }
        else
        {
            for (int i = 0; i < n; pose+=12, ++i)
            {
                const BoneData& b=GetBoneData(i);
                pose[0] = b.mS.x;
                pose[1] = b.mS.y;
                pose[2] = b.mS.z;
                pose[3] = 1.0f;
                pose[4] = b.mQ.x;
                pose[5] = b.mQ.y;
                pose[6] = b.mQ.z;
                pose[7] = b.mQ.w;
                pose[8] = b.mT.x;
                pose[9] = b.mT.y;
                pose[10] = b.mT.z;
                pose[11] = 1.0f;
            }
        }
    }
}

void Skeleton::GetStillPose(int boneIdx,float* pose) const
{
    const BoneData& bone = GetBoneData(boneIdx);
    pose[0] = bone.mS.x;
    pose[1] = bone.mS.y;
    pose[2] = bone.mS.z;
    pose[3] = 1.0f;
    pose[4] = bone.mQ.x;
    pose[5] = bone.mQ.y;
    pose[6] = bone.mQ.z;
    pose[7] = bone.mQ.w;
    pose[8] = bone.mT.x;
    pose[9] = bone.mT.y;
    pose[10] = bone.mT.z;
    pose[11] = 1.0f;
}

void Skeleton::GetStillTrans(float* trans)
{
    const int n = GetNumBones();
    for (int i = 0; i < n; ++i, trans += 3)
    {
        trans[0] = GetBoneData(i).mT.x;
        trans[1] = GetBoneData(i).mT.y;
        trans[2] = GetBoneData(i).mT.z;
    }
}

void Skeleton::PoseSQTToLocal(float* pose,EAGL4::Transform* output,BoneMask* mask)
{
    const int n=GetNumBones();
    for (int i=0;i<n;++i) {
        if (mask && !mask->GetBone(i)) continue;
        float* poseData=pose+12*i;
        output[i].BuildSQT(poseData[0],poseData[1],poseData[2],poseData[4],poseData[5],poseData[6],poseData[7],poseData[8],poseData[9],poseData[10]);
        output[i].m.v0.x=static_cast<float>(static_cast<long double>(poseData[3])*output[i].m.v0.x);
        if (mask) {
            output[i].m.v1.x=static_cast<float>(static_cast<long double>(output[i].m.v1.x)*poseData[3]);
            output[i].m.v2.x=static_cast<float>(static_cast<long double>(output[i].m.v2.x)*poseData[3]);
        } else {
            output[i].m.v1.x=static_cast<float>(static_cast<long double>(poseData[3])*output[i].m.v1.x);
            output[i].m.v2.x=static_cast<float>(static_cast<long double>(poseData[3])*output[i].m.v2.x);
        }
    }
}

void Skeleton::PoseSQTToGlobal(float* pose,EAGL4::Transform* output,BoneMask* mask)
{
    if (mask) {
        const int n=GetNumBones();
        for (int i=0;i<n;++i) {
            if (!mask->GetBone(i)) continue;
            float* poseData=pose+12*i;
            output[i].BuildSQT(poseData[0],poseData[1],poseData[2],poseData[4],poseData[5],poseData[6],poseData[7],poseData[8],poseData[9],poseData[10]);
            output[i].m.v0.x=static_cast<float>(static_cast<long double>(output[i].m.v0.x)*poseData[3]);
            output[i].m.v1.x=static_cast<float>(static_cast<long double>(output[i].m.v1.x)*poseData[3]);
            output[i].m.v2.x=static_cast<float>(static_cast<float>(poseData[3])*output[i].m.v2.x);
            const int p=GetBoneData(i).mParentIdx;
            if (p>=0) MatrixMultiply(output+i,output+p,output+i);
        }
    } else {
        const int n=GetNumBones();
        for (int i=0;i<n;++i) {
            float* poseData=pose+12*i;
            output[i].BuildSQT(poseData[0],poseData[1],poseData[2],poseData[4],poseData[5],poseData[6],poseData[7],poseData[8],poseData[9],poseData[10]);
            output[i].m.v0.x=poseData[3]*output[i].m.v0.x;
            output[i].m.v1.x=static_cast<float>(static_cast<long double>(output[i].m.v1.x)*poseData[3]);
            output[i].m.v2.x=static_cast<float>(static_cast<float>(poseData[3])*output[i].m.v2.x);
            const int p=GetBoneData(i).mParentIdx;
            if (p>=0) MatrixMultiply(output+i,output+p,output+i);
        }
    }
}

void Skeleton::PoseLocalToGlobal(EAGL4::Transform* local,EAGL4::Transform* output,BoneMask* mask)
{
    const int n=GetNumBones();
    for (int i=0;i<n;++i) {
        if (mask && !mask->GetBone(i)) continue;
        const int p=GetBoneData(i).mParentIdx;
        if (p>=0) MatrixMultiply(output+i,output+p,local+i);
        else output[i].m=local[i].m;
    }
}

void Skeleton::PoseGlobalToSkin(EAGL4::Transform* skelPose,EAGL4::Transform* output,BoneMask* mask)
{
    const int n=GetNumBones();
    for (int i=0;i<n;++i) {
        if (mask && !mask->GetBone(i)) continue;
        MatrixMultiply(output+i,skelPose+i,reinterpret_cast<const EAGL4::Transform*>(&GetBoneData(i).mInvBaseMatrix));
        UMath::Matrix4& matrix=output[i].m;
        const float t10=matrix.v1.x;
        matrix.v1.x=matrix.v0.y;
        const float t20=matrix.v2.x;
        const float t30=matrix.v3.x;
        matrix.v2.x=matrix.v0.z;
        const float t03=matrix.v0.w;
        matrix.v0.y=t10;
        const float t21=matrix.v2.y;
        matrix.v3.x=t03;
        const float t12=matrix.v1.z;
        matrix.v0.z=t20;
        const float t31=matrix.v3.y;
        matrix.v2.y=t12;
        const float t13=matrix.v1.w;
        matrix.v0.w=t30;
        const float t32=matrix.v3.z;
        matrix.v3.y=t13;
        const float t23=matrix.v2.w;
        matrix.v3.z=t23;
        matrix.v1.z=t21;
        matrix.v1.w=t31;
        matrix.v2.w=t32;
    }
}

void Skeleton::PoseSQTToSkin(float* pose,EAGL4::Transform* output,BoneMask* mask)
{
    const int n=GetNumBones();
    PoseSQTToGlobal(pose,output,0);
    for (int i=0;i<n;++i) {
        if (mask && !mask->GetBone(i)) continue;
        MatrixMultiply(output+i,output+i,reinterpret_cast<const EAGL4::Transform*>(&GetBoneData(i).mInvBaseMatrix));
        UMath::Matrix4& matrix=output[i].m;
        const float t10=matrix.v1.x;
        matrix.v1.x=matrix.v0.y;
        const float t20=matrix.v2.x;
        const float t30=matrix.v3.x;
        matrix.v2.x=matrix.v0.z;
        const float t03=matrix.v0.w;
        matrix.v0.y=t10;
        const float t21=matrix.v2.y;
        matrix.v3.x=t03;
        const float t12=matrix.v1.z;
        matrix.v0.z=t20;
        const float t31=matrix.v3.y;
        matrix.v2.y=t12;
        const float t13=matrix.v1.w;
        matrix.v0.w=t30;
        const float t32=matrix.v3.z;
        matrix.v3.y=t13;
        const float t23=matrix.v2.w;
        matrix.v3.z=t23;
        matrix.v1.z=t21;
        matrix.v1.w=t31;
        matrix.v2.w=t32;
    }
}

void Skeleton::PoseQTToGlobal(int beginBoneIdx,int endBoneIdx,float* pose,EAGL4::Transform* output)
{
    for (int i=beginBoneIdx;i<=endBoneIdx;++i) {
        float* poseData=pose+12*i;
        output[i].BuildQT(poseData[4],poseData[5],poseData[6],poseData[7],poseData[8],poseData[9],poseData[10]);
        const int parentIndex=GetBoneData(i).mParentIdx;
        if (parentIndex>=0) MatrixMultiply(output+i,output+parentIndex,output+i);
    }
}

void Skeleton::PoseQTToSkin(int beginBoneIdx,int endBoneIdx,float* pose,EAGL4::Transform* output)
{
    PoseQTToGlobal(beginBoneIdx,endBoneIdx,pose,output);
    for (int i=beginBoneIdx;i<=endBoneIdx;++i) {
        MatrixMultiply(output+i,output+i,reinterpret_cast<const EAGL4::Transform*>(&GetBoneData(i).mInvBaseMatrix));
        UMath::Matrix4& matrix=output[i].m;
        const float t10=matrix.v1.x;
        matrix.v1.x=matrix.v0.y;
        const float t20=matrix.v2.x;
        const float t30=matrix.v3.x;
        matrix.v2.x=matrix.v0.z;
        const float t03=matrix.v0.w;
        matrix.v0.y=t10;
        const float t21=matrix.v2.y;
        matrix.v3.x=t03;
        const float t12=matrix.v1.z;
        matrix.v0.z=t20;
        const float t31=matrix.v3.y;
        matrix.v2.y=t12;
        const float t13=matrix.v1.w;
        matrix.v0.w=t30;
        const float t32=matrix.v3.z;
        matrix.v3.y=t13;
        const float t23=matrix.v2.w;
        matrix.v3.z=t23;
        matrix.v1.z=t21;
        matrix.v1.w=t31;
        matrix.v2.w=t32;
    }
}

void Skeleton::PoseBoneSQTToGlobal(int boneIdx,float* pose,EAGL4::Transform& boneWorld)
{
    int idxStack[20];
    int idx=0;
    for (int p=boneIdx;p>=0;p=GetBoneData(p).mParentIdx) idxStack[idx++]=p;
    float* cbp=pose+12*idxStack[idx-1];
    boneWorld.BuildSQT(cbp[0],cbp[1],cbp[2],cbp[4],cbp[5],cbp[6],cbp[7],cbp[8],cbp[9],cbp[10]);
    for (int i=idx-2;i>=0;--i) {
        cbp=pose+12*idxStack[i];
        EAGL4::Transform localMat;
        localMat.BuildSQT(cbp[0],cbp[1],cbp[2],cbp[4],cbp[5],cbp[6],cbp[7],cbp[8],cbp[9],cbp[10]);
        MatrixMultiply(&boneWorld,&boneWorld,&localMat);
    }
}

void Skeleton::PoseTrans(float* trans,EAGL4::Transform* output)
{
    const int n=GetNumBones();
    for (int i=0;i<n;++i) {
        output[i].m.v0.x=1.0f; output[i].m.v0.y=0.0f; output[i].m.v0.z=0.0f; output[i].m.v0.w=0.0f;
        output[i].m.v1.x=0.0f; output[i].m.v1.y=1.0f; output[i].m.v1.z=0.0f; output[i].m.v1.w=0.0f;
        output[i].m.v2.x=0.0f; output[i].m.v2.y=0.0f; output[i].m.v2.z=1.0f; output[i].m.v2.w=0.0f;
        output[i].m.v3.x=trans[3*i]; output[i].m.v3.y=trans[3*i+1]; output[i].m.v3.z=trans[3*i+2]; output[i].m.v3.w=1.0f;
        const int parentIndex=GetBoneData(i).mParentIdx;
        if (parentIndex>=0) MatrixMultiply(output+i,output+parentIndex,output+i);
    }
    PoseGlobalToSkin(output,output,0);
}

void Skeleton::PoseTToGlobal(int beginBoneIdx,int endBoneIdx,float* pose,EAGL4::Transform* output)
{
    for (int i=beginBoneIdx;i<=endBoneIdx;++i) {
        const float tz=pose[12*i+10],ty=pose[12*i+9],tx=pose[12*i+8];
        output[i].m.v0.x=1.0f;
        output[i].m.v3.x=tx;
        output[i].m.v0.y=0.0f; output[i].m.v0.z=0.0f;
        output[i].m.v3.y=ty;
        output[i].m.v0.w=0.0f; output[i].m.v1.x=0.0f;
        output[i].m.v3.z=tz;
        output[i].m.v1.y=1.0f; output[i].m.v1.z=0.0f; output[i].m.v1.w=0.0f;
        output[i].m.v2.x=0.0f; output[i].m.v2.y=0.0f; output[i].m.v2.z=1.0f; output[i].m.v2.w=0.0f; output[i].m.v3.w=1.0f;
        const int parentIndex=GetBoneData(i).mParentIdx;
        if (parentIndex>=0) MatrixMultiply(output+i,output+parentIndex,output+i);
    }
}

void Skeleton::OrthoScaleBone(int boneId,const EAGL4::Transform& orthoScalingMatrix)
{
    __declspec(align(16)) UMath::Matrix4 result;
    EAGL4::MultMatrix(&GetBoneData(boneId).mInvBaseMatrix,&orthoScalingMatrix.m,&result);
    GetBoneData(boneId).mInvBaseMatrix=result;
}

void Skeleton::MirrorPose(float* pose,float* mirrorPose,bool local,const BoneMask* mask)
{
    const int numBones=GetNumBones();
    if (pose==mirrorPose) {
        for (int i=0;i<numBones;++i) {
            if (mask && !mask->GetBone(i)) continue;
            const int lrIdx=GetBoneData(i).mLeftRightIdx;
            float* pd=mirrorPose+i*12;
            if (lrIdx>i) {
                float* partner=mirrorPose+lrIdx*12;
                float partnerComponent=partner[4]; partner[4]=-pd[4]; pd[4]=-partnerComponent;
                partnerComponent=partner[5]; partner[5]=-pd[5]; pd[5]=-partnerComponent;
                partnerComponent=partner[6]; std::memcpy(partner+6,pd+6,sizeof(float)); pd[6]=partnerComponent;
                partnerComponent=partner[7]; std::memcpy(partner+7,pd+7,sizeof(float)); pd[7]=partnerComponent;
                partnerComponent=partner[8]; std::memcpy(partner+8,pd+8,sizeof(float)); pd[8]=partnerComponent;
                partnerComponent=partner[9]; std::memcpy(partner+9,pd+9,sizeof(float)); pd[9]=partnerComponent;
                partnerComponent=partner[10]; partner[10]=-pd[10]; pd[10]=-partnerComponent;
            } else if (lrIdx==i) {
                pd[4]=-pd[4]; pd[5]=-pd[5]; pd[10]=-pd[10];
            }
        }
    } else {
        for (int i=0;i<numBones;++i) {
            if (mask && !mask->GetBone(i)) continue;
            const int lrIdx=GetBoneData(i).mLeftRightIdx;
            const float* pd=pose+i*12;
            float* partner=mirrorPose+lrIdx*12;
            std::memcpy(partner,pd,sizeof(float));
            std::memcpy(partner+1,pd+1,sizeof(float));
            std::memcpy(partner+2,pd+2,sizeof(float));
            partner[4]=-pd[4]; partner[5]=-pd[5];
            std::memcpy(partner+6,pd+6,sizeof(float));
            std::memcpy(partner+7,pd+7,sizeof(float));
            std::memcpy(partner+8,pd+8,sizeof(float));
            std::memcpy(partner+9,pd+9,sizeof(float));
            partner[10]=-pd[10];
        }
    }
    if (!local) {
        float quat[4];
        std::memcpy(quat,mirrorPose+4,sizeof(quat));
        if (mask) {
            mirrorPose[6]=-quat[0]; mirrorPose[7]=-quat[1];
            mirrorPose[8]=-mirrorPose[8];
            std::memcpy(mirrorPose+4,quat+2,sizeof(float));
            mirrorPose[10]=-mirrorPose[10];
            std::memcpy(mirrorPose+5,quat+3,sizeof(float));
        } else {
            mirrorPose[6]=-quat[0];
            std::memcpy(mirrorPose+4,quat+2,sizeof(float));
            mirrorPose[7]=-quat[1];
            std::memcpy(mirrorPose+5,quat+3,sizeof(float));
            mirrorPose[8]=-mirrorPose[8]; mirrorPose[10]=-mirrorPose[10];
        }
    }
}

void Skeleton::MirrorPose(int beginBoneIdx,int endBoneIdx,float* pose,float* mirrorPose,bool local)
{
    if (pose==mirrorPose) {
        for (int i=beginBoneIdx;i<=endBoneIdx;++i) {
            const int lrIdx=GetBoneData(i).mLeftRightIdx;
            float* pd=mirrorPose+i*12;
            if (lrIdx>i) {
                float* partner=mirrorPose+lrIdx*12;
                float partnerComponent=partner[4]; partner[4]=-pd[4]; pd[4]=-partnerComponent;
                partnerComponent=partner[5]; partner[5]=-pd[5]; pd[5]=-partnerComponent;
                partnerComponent=partner[6]; std::memcpy(partner+6,pd+6,sizeof(float)); pd[6]=partnerComponent;
                partnerComponent=partner[7]; std::memcpy(partner+7,pd+7,sizeof(float)); pd[7]=partnerComponent;
                partnerComponent=partner[8]; std::memcpy(partner+8,pd+8,sizeof(float)); pd[8]=partnerComponent;
                partnerComponent=partner[9]; std::memcpy(partner+9,pd+9,sizeof(float)); pd[9]=partnerComponent;
                partnerComponent=partner[10]; partner[10]=-pd[10]; pd[10]=-partnerComponent;
            } else if (lrIdx==i) {
                pd[4]=-pd[4]; pd[5]=-pd[5]; pd[10]=-pd[10];
            }
        }
    } else {
        for (int i=beginBoneIdx;i<=endBoneIdx;++i) {
            const int lrIdx=GetBoneData(i).mLeftRightIdx;
            const float* pd=pose+i*12;
            float* partner=mirrorPose+lrIdx*12;
            std::memcpy(partner,pd,sizeof(float));
            std::memcpy(partner+1,pd+1,sizeof(float));
            std::memcpy(partner+2,pd+2,sizeof(float));
            partner[4]=-pd[4]; partner[5]=-pd[5];
            std::memcpy(partner+6,pd+6,sizeof(float));
            std::memcpy(partner+7,pd+7,sizeof(float));
            std::memcpy(partner+8,pd+8,sizeof(float));
            std::memcpy(partner+9,pd+9,sizeof(float));
            partner[10]=-pd[10];
        }
    }
    if (!local) {
        float quat[4];
        std::memcpy(quat,mirrorPose+4,sizeof(quat));
        mirrorPose[6]=-quat[0]; mirrorPose[7]=-quat[1];
        std::memcpy(mirrorPose+4,quat+2,sizeof(float));
        std::memcpy(mirrorPose+5,quat+3,sizeof(float));
        mirrorPose[8]=-mirrorPose[8]; mirrorPose[10]=-mirrorPose[10];
    }
}
}
