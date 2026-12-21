#include "AnimEntity_BasicCharacter.hpp"
#include "../world/WorldModel.hpp"
#include "../ecstasy/Texture.hpp"
#include "../../bware/inc/bware.hpp"
#include "AnimCtrl.hpp"
int RenderCharacterShadows=1;
#pragma bss_seg(".bss$633")
TextureInfo* CharacterShadowTexture;
#pragma bss_seg(MW_ZERO_SECTION)

void InitCharacterEffects()
{
    CharacterShadowTexture=GetTextureInfo(bStringHash("CHARACTERSHADOW"),1,0);
}

void CloseCharacterEffects()
{
    CharacterShadowTexture=0;
}

CBasicCharacterAnimEntity::~CBasicCharacterAnimEntity()
{
    Purge();
}

void CBasicCharacterAnimEntity::Purge()
{
    if (mAnimCtrl) {
        mAnimCtrl->GetAnimPart()->Purge();
        mAnimCtrl->Cleanup();
        DestroyAnimCtrl(mAnimCtrl);
        mAnimCtrl=0;
    }
    if (mWorldModel) { delete mWorldModel; mWorldModel=0; }
    if (mSpaceNode) DeleteSpaceNode(mSpaceNode);
}

void CBasicCharacterAnimEntity::Stop()
{
    if (mAnimCtrl) mAnimCtrl->HaltAnim();
}

bool CBasicCharacterAnimEntity::IsPlaying()
{
    if (mAnimCtrl) return static_cast<bool>(mAnimCtrl->IsPlaying()!=0);
    return false;
}

void CBasicCharacterAnimEntity::SetTime(float time)
{
    if (mAnimCtrl) mAnimCtrl->SetEvalTime(0.0f);
    UpdateTimeStep(time);
}

void CBasicCharacterAnimEntity::SetCurrentEvalTime(float time,bool in_seconds)
{
    if (mAnimCtrl) {
        if (in_seconds) mAnimCtrl->SetEvalTimeInSeconds(time);
        else mAnimCtrl->SetEvalTime(time);
    }
}

float CBasicCharacterAnimEntity::GetCurrentEvalTime(bool in_seconds)
{
    if (mAnimCtrl) {
        if (in_seconds) return mAnimCtrl->GetEvalTimeInSeconds();
        return mAnimCtrl->GetEvalTime();
    }
    return 0.0f;
}

float CBasicCharacterAnimEntity::GetNumSecondsUntilThisFrame(float frame)
{
    float seconds=1.0e13f;
    if (IsPlaying())
        seconds=GetNumSecondsBetweenFrames(mAnimCtrl->GetEvalTime(),frame);
    return seconds;
}

__declspec(noinline) float CBasicCharacterAnimEntity::GetNumSecondsBetweenFrames(float start,float end)
{
    float seconds=9999999.0f;
    if (mAnimCtrl) {
        if (start>mAnimCtrl->GetAnimLength() || end>mAnimCtrl->GetAnimLength()) return 9999999.0f;
        seconds=((end-start)/mAnimCtrl->GetTimeScale())*0.0333333350718021392822265625f;
    }
    return seconds;
}


// Complete native scene and character providers
#include "AnimationSceneBindings.hpp"
#include "../world/TrackStreamer.hpp"
#include "../world/VisibleSection.hpp"
#include "../ecstasy/eMath.hpp"
#include "AnimPlayer.hpp"
using namespace EAGL4Internal;


#include "AnimLocator.hpp"
#include "../world/WCollisionMgr.h"
#include "../world/FacePixelate.hpp"
#include "../eagl4anim/Skeleton.h"
void CBasicCharacterAnimEntity::FindWorldBonePosition(int bone,bVector3* output)
{
    __declspec(align(16)) bMatrix4 world,bind,posed;
    world=*mSpaceNode->GetWorldMatrix();
    EAGL4::Transform* matrices=mAnimCtrl->GetAnimPart()->GetGlobalMatrices();
    EAGL4Anim::Skeleton* skeleton=mAnimCtrl->GetAnimPart()->GetSkeleton()->GetEAGLSkeleton();
    bInvertMatrix(&bind,reinterpret_cast<const bMatrix4*>(&skeleton->GetBoneData(bone).mInvBaseMatrix));
    bMulMatrix(&posed,reinterpret_cast<const bMatrix4*>(&matrices[bone].m),&bind);
    output->x=posed.v3.x;
    output->y=posed.v3.y;
    output->z=posed.v3.z;
    bMulMatrix(output,&world,output);
}
bool CBasicCharacterAnimEntity::Init(void* data,SpaceNode* parent)
{
    Purge();
    BasicCharacterAnimEntityInfo* info=static_cast<BasicCharacterAnimEntityInfo*>(data);
    mTypeID=info->mTypeID;mThisInstanceNameHash=info->mThisInstanceNameHash;
    const unsigned int parentNameHash=info->mParentInstanceNameHash;
    mSpaceNode=CreateSpaceNode(0);mSpaceNode->SetParent(parent);
    mSpaceNode->SetNameHash(mThisInstanceNameHash);mSpaceNode->SetLocalMatrix(&info->mLocalMatrix);
    mWorldModel=new WorldModel(mSpaceNode,info->mLODNameHash,true);
    mAnimCtrl=::new (AllocateAnimCtrl) CAnimCtrl;
    mAnimCtrl->SetNameHash(mSpaceNode->GetNameHash());mAnimCtrl->SetTimeScale(info->mPlaySpeed);
    if(mAnimCtrl->GetTimeScale()==0.0f) mAnimCtrl->SetTimeScale(1.0f);
    const unsigned int flags=info->mPlayFlags;
    unsigned int controllerFlags=0;
    if(flags&0x40) controllerFlags=0x60;
    else if(flags&0x20) controllerFlags=0x20;
    if(flags&0x10) controllerFlags|=0x10;
    else controllerFlags|=8;
    if(flags&0x80) controllerFlags|=0x80;
    if(flags&0x100) controllerFlags|=0x100;
    if(flags&0x200) controllerFlags|=0x200;
    if(flags&0x400) controllerFlags|=0x400;
    CAnimPart* part=mAnimCtrl->GetAnimPart();
    if(info->mSkelNameHash) {
        CAnimSkeleton* skeleton=GetSkeletonFromList(info->mSkelNameHash);
        if(!skeleton) return false;
        part->Init(skeleton);
        mAnimCtrl->SetFlags(controllerFlags?controllerFlags|1:0x29);
    } else {
        CAnimSkeleton* skeleton=GetSkeletonFromList(skel_ROOT_hash);
        if(!skeleton) return false;
        part->Init(skeleton);
        mAnimCtrl->SetFlags(controllerFlags?controllerFlags|2:0x2a);
    }
    if(info->mTransAnimNameHash) mAnimCtrl->CreateFnAnimFromNamehash(info->mTransAnimNameHash,0);
    if(info->mQuatsAnimNameHash) mAnimCtrl->CreateFnAnimFromNamehash(info->mQuatsAnimNameHash,1);
    if(info->mScaleAnimNameHash) mAnimCtrl->CreateFnAnimFromNamehash(info->mScaleAnimNameHash,2);
    bool skelAnimation=false;
    if(info->mSkelNameHash && info->mSkelAnimNameHash) {
        skelAnimation=true;
        mAnimCtrl->CreateFnAnimFromNamehash(info->mSkelAnimNameHash,0);
        mAnimCtrl->SetTimeScale(mAnimCtrl->GetTimeScale()*0.5f);
    }
    if(!mAnimCtrl->GetAllocated()) return false;
    if(mAnimCtrl) {
        if(info->mPlayFlags&0x40) mAnimCtrl->SetLoopRange(info->mLoopRangeStart,info->mLoopRangeEnd);
        mAnimCtrl->SetMasterDelayTime(info->mPlayDelay);
    }
    if(mAnimCtrl && mAnimCtrl->GetFlags()==8) bBreak();
    if(mKeepOnGround && mAnimCtrl) {
        mAnimCtrl->UpdateAnimPose(true);
        bVector3 root;FindWorldBonePosition(1,&root);
        const float worldElevation=mSpaceNode->GetWorldMatrix()->v3.z;
        const UMath::Vector3 point={-root.y,root.z,root.x};float elevation;
        if(WCollisionMgr(0,3).GetWorldHeightAtPointRigorous(point,elevation,0)) {
            mPreviousElevation=elevation;mHavePreviousElevation=true;
            __declspec(align(16)) bMatrix4 matrix;
            matrix=*mSpaceNode->GetLocalMatrix();
            matrix.v3.z=mPreviousElevation-worldElevation+matrix.v3.z+0.05f;
            mSpaceNode->SetLocalMatrix(&matrix);
        }
    }
    if(skelAnimation && mAnimCtrl && part) {
        if(part->GetNumGlobalMatrices()==48) mBoneMapType=(info->mSkelNameHash==bStringHash("Bip23"))?3:2;
        else mBoneMapType=-1;
    }
    return true;
}
void CBasicCharacterAnimEntity::UpdateTimeStep(float delta)
{
    if(!mAnimCtrl) return;
    const bVector4& translation=mSpaceNode->GetLocalMatrix()->v3;
    const UMath::Vector3 previous={translation.x,translation.y,translation.z};
    mAnimCtrl->AdvanceAnimTime(delta);mAnimCtrl->UpdateAnimPose(true);
    EAGL4::Transform* pose=mAnimCtrl->GetAnimPart()->GetGlobalMatrices();
    if(mAnimCtrl->GetFlags()&1) {
        mSpaceNode->SetBlendingMatrices(reinterpret_cast<bMatrix4*>(pose));
        if(mKeepOnGround) {
            bVector3 root;FindWorldBonePosition(1,&root);
            const float worldElevation=mSpaceNode->GetWorldMatrix()->v3.z;
            const UMath::Vector3 point={-root.y,root.z+2.0f,root.x};float elevation;
            if(WCollisionMgr(0,3).GetWorldHeightAtPointRigorous(point,elevation,0)) {
                if(mHavePreviousElevation) mPreviousElevation=static_cast<float>(static_cast<float>(elevation*0.5f)+static_cast<float>(mPreviousElevation*0.5f));
                else {mPreviousElevation=elevation;mHavePreviousElevation=true;}
                bMatrix4& local=AnimationSceneRuntime::Bindings::LocalMatrix(*mSpaceNode);
                local.v3.z=static_cast<float>(static_cast<float>(mPreviousElevation)-worldElevation+local.v3.z+0.05000000074505806f);
            }
        } else {
            __declspec(align(16)) bMatrix4 local,combined;
            local=*mSpaceNode->GetLocalMatrix();
            bMulMatrix(&combined,&local,reinterpret_cast<const bMatrix4*>(&pose[1].m));
            mSpaceNode->SetLocalMatrix(&local);
        }
    } else {
        __declspec(align(16)) bMatrix4 local;
        local=*mSpaceNode->GetLocalMatrix();
        mSpaceNode->SetBlendingMatrices(0);
        __declspec(align(16)) bMatrix4 combined;
        combined.v0.x=1; combined.v0.y=0; combined.v0.z=0; combined.v0.w=0;
        combined.v1.x=0; combined.v1.y=1; combined.v1.z=0; combined.v1.w=0;
        combined.v2.x=0; combined.v2.y=0; combined.v2.z=1; combined.v2.w=0;
        combined.v3.x=0; combined.v3.y=0; combined.v3.z=0; combined.v3.w=1;
        bMulMatrix(&combined,&local,reinterpret_cast<const bMatrix4*>(&pose[1].m));
        mSpaceNode->SetLocalMatrix(&combined);
    }
    if(delta>0.00009999999747378752f) {
        const bVector4& current=mSpaceNode->GetLocalMatrix()->v3;
        bVector3 velocity;
        velocity.x=current.x-previous.x;
        velocity.y=current.y-previous.y;
        velocity.z=current.z-previous.z;
        const float inverse=1.0f/delta;
        velocity.x*=inverse;
        velocity.y*=inverse;
        velocity.z*=inverse;
        mSpaceNode->SetLocalVelocity(&velocity);
    }
}
void CBasicCharacterAnimEntity::RenderEffects(eView* view,int pass)
{
    if(mBoneMapType==3) {
        bVector3 head;FindWorldBonePosition(AnimationSceneRuntime::CharacterBoneIndices[3][4],&head);
        FacePixelation::SetLocation(head);
    }
    if(!RenderCharacterShadows || !mDrawShadow || pass || !CharacterShadowTexture || mBoneMapType==-1) return;
    bVector3 first,second;
    FindWorldBonePosition(AnimationSceneRuntime::CharacterBoneIndices[mBoneMapType][0],&first);
    FindWorldBonePosition(AnimationSceneRuntime::CharacterBoneIndices[mBoneMapType][1],&second);
    bVector2 direction(1, 0);
    if(first.x!=second.x || first.y!=second.y) {
        const bVector2 delta(first.x-second.x, first.y-second.y);
        direction = delta;
        bNormalize(&direction,&direction);
    }
    const float px=-direction.y*0.3499999940395355f,py=direction.x*0.3499999940395355f;
    const float dx=direction.x*0.25f,dy=direction.y*0.25f;
    ePoly polygon;
    const float height=mSpaceNode->GetWorldMatrix()->v3.z+0.009999999776482582f;
    { const bVector3 value(first.x+dx-px, first.y+dy-py, height, 0.0f); polygon.Vertices[0] = value; }
    { const bVector3 value(first.x+dx+px, first.y+dy+py, height, 0.0f); polygon.Vertices[1] = value; }
    { const bVector3 value(second.x-dx+px, second.y-dy+py, height, 0.0f); polygon.Vertices[2] = value; }
    { const bVector3 value(second.x-dx-px, second.y-dy-py, height, 0.0f); polygon.Vertices[3] = value; }
    const float uv[4][2]={{0,0},{1,0},{1,1},{0,1}};
    for(int vertex=0;vertex<4;++vertex) {
        polygon.UVs[vertex][0]=uv[vertex][0];polygon.UVs[vertex][1]=uv[vertex][1];
        for(int channel=0;channel<4;++channel) polygon.Colours[vertex][channel]=128;
    }
    view->Render(&polygon,CharacterShadowTexture,&eMathIdentityMatrix,0,0.0f);
}
