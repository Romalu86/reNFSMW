#pragma once
#include "SkeletonData.h"
namespace EAGL4Anim {
class BoneMask;
typedef void (*MatrixMultiplier)(EAGL4::Transform*,const EAGL4::Transform*,const EAGL4::Transform*);
extern MatrixMultiplier MatrixMultiply;
class Skeleton : public SkeletonData {
public:
    Skeleton();
    void BuildBoneMask(int,bool,BoneMask&,int) const;
    void BuildMirrorBoneMask(const BoneMask&,BoneMask&) const;
    void BuildSymmetricBoneMask(const BoneMask&,BoneMask&) const;
    void GetOrthoScale(int,EAGL4::Transform&) const;
    void RestoreOrthoScale(int,const EAGL4::Transform&);
    void OrthoScaleBone(int,const EAGL4::Transform&);
    void ScaleBoneLength(int,float,float*);
    void GetBoneLengthScale(float*) const;
    void RestoreBoneLengthScale(const float*);
    void GetStillPose(float*,const BoneMask*) const;
    void GetStillPose(int,float*) const;
    static int ComputePoseBufferLength(int);
    int GetPoseBufferLength() const;
    void GetStillTrans(float*);
    void PoseTrans(float*,EAGL4::Transform*);
    void MirrorPose(float*,float*,bool,const BoneMask*);
    void MirrorPose(int,int,float*,float*,bool);
    void PoseLocal(float*,EAGL4::Transform*);
    void PoseSQTToLocal(float*,EAGL4::Transform*,BoneMask*);
    void Pose(float* poseBuffer,EAGL4::Transform* pose) { PoseSQTToGlobal(poseBuffer,pose,0); }
    void Pose(EAGL4::Transform*,EAGL4::Transform*);
    void PoseSQTToGlobal(float*,EAGL4::Transform*,BoneMask*);
    void PoseQTToGlobal(int,int,float*,EAGL4::Transform*);
    void PoseQTToSkin(int,int,float*,EAGL4::Transform*);
    void PoseTToGlobal(int,int,float*,EAGL4::Transform*);
    void PoseBoneSQTToGlobal(int,float*,EAGL4::Transform&);
    void PoseLocalToGlobal(EAGL4::Transform*,EAGL4::Transform*,BoneMask*);
    void PoseSkin(float*,EAGL4::Transform*);
    void PoseSkin(EAGL4::Transform* pose,EAGL4::Transform* skin) { PoseGlobalToSkin(pose,skin,0); }
    void PoseSQTToSkin(float*,EAGL4::Transform*,BoneMask*);
    void PoseGlobalToSkin(EAGL4::Transform*,EAGL4::Transform*,BoneMask*);
    void PoseLocalToSkin(EAGL4::Transform*,EAGL4::Transform*,BoneMask*);
};
}
