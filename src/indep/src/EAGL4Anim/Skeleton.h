#pragma once
#include "SkeletonData.h"
namespace EAGL4Anim {
class BoneMask;
typedef void (*MatrixMultiplier)(EAGL4::Transform*,const EAGL4::Transform*,const EAGL4::Transform*);
extern MatrixMultiplier MatrixMultiply;
class Skeleton : public SkeletonData {
public:
    Skeleton();
    void BuildBoneMask(int boneIdx,bool subtree,BoneMask& bm,int rootBoneIdx) const;
    void BuildMirrorBoneMask(const BoneMask& bm,BoneMask& result) const;
    void BuildSymmetricBoneMask(const BoneMask& bm,BoneMask& result) const;
    void GetOrthoScale(int boneIndex,EAGL4::Transform& transform) const;
    void RestoreOrthoScale(int boneIndex,const EAGL4::Transform& transform);
    void OrthoScaleBone(int boneId,const EAGL4::Transform& orthoScalingMatrix);
    void ScaleBoneLength(int boneId,float scale,float* invScaleBuffer);
    void GetBoneLengthScale(float* originalScale) const;
    void RestoreBoneLengthScale(const float* originalScale);
    void GetStillPose(float* pose,const BoneMask* mask) const;
    void GetStillPose(int boneIdx,float* pose) const;
    static int ComputePoseBufferLength(int boneCount);
    int GetPoseBufferLength() const;
    void GetStillTrans(float* trans);
    void PoseTrans(float* trans,EAGL4::Transform* output);
    void MirrorPose(float* pose,float* mirrorPose,bool local,const BoneMask* mask);
    void MirrorPose(int beginBoneIdx,int endBoneIdx,float* pose,float* mirrorPose,bool local);
    void PoseLocal(float* localPose,EAGL4::Transform* transform);
    void PoseSQTToLocal(float* pose,EAGL4::Transform* output,BoneMask* mask);
    void Pose(float* poseBuffer,EAGL4::Transform* pose) { PoseSQTToGlobal(poseBuffer,pose,0); }
    void Pose(EAGL4::Transform* pose,EAGL4::Transform* outputWorld);
    void PoseSQTToGlobal(float* pose,EAGL4::Transform* output,BoneMask* mask);
    void PoseQTToGlobal(int beginBoneIdx,int endBoneIdx,float* pose,EAGL4::Transform* output);
    void PoseQTToSkin(int beginBoneIdx,int endBoneIdx,float* pose,EAGL4::Transform* output);
    void PoseTToGlobal(int beginBoneIdx,int endBoneIdx,float* pose,EAGL4::Transform* output);
    void PoseBoneSQTToGlobal(int boneIdx,float* pose,EAGL4::Transform& boneWorld);
    void PoseLocalToGlobal(EAGL4::Transform* local,EAGL4::Transform* output,BoneMask* mask);
    void PoseSkin(float* skelWorldPose,EAGL4::Transform* output);
    void PoseSkin(EAGL4::Transform* skelWorldPose,EAGL4::Transform* output) { PoseGlobalToSkin(skelWorldPose,output,0); }
    void PoseSQTToSkin(float* pose,EAGL4::Transform* output,BoneMask* mask);
    void PoseGlobalToSkin(EAGL4::Transform* skelPose,EAGL4::Transform* output,BoneMask* mask);
    void PoseLocalToSkin(EAGL4::Transform* localTransforms,EAGL4::Transform* skinTransforms,BoneMask* boneMask);
};
}
