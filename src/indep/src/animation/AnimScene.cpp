#include <new>
#include "../interfaces/simables/IRigidBody.h"
#include "../interfaces/simables/IINput.h"
#include "../interfaces/simables/IVehicle.h"
#include "AnimScene.hpp"
#include "AnimDirectory.hpp"
#include "../world/WorldModel.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../../bware/inc/bware.hpp"
#include "AnimCtrl.hpp"
#include "AnimPlayer.hpp"
#pragma bss_seg(push, ".bss$W98")
bTList<CAnimSceneData> g_loadedAnimSceneDataList;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$653")
CarAnimationState gCarAnimationStates[16];
#pragma bss_seg(pop)
unsigned int skel_ROOT_hash=bStringHash("ROOT");
int bEnableNisTextDisplay=0;
bool CAnimEntityCreationContext::mIsRaceStart=false;
#pragma bss_seg(push, ".bss$W99")
int CAnimScene::mHandleCounter;
#pragma bss_seg(pop)

static_assert(sizeof(void*) != 4 || sizeof(CAnimEntityData) == 20,
              "native animation entity data allocation size");
static_assert(sizeof(void*) != 4 || sizeof(CAnimSceneData) == 28,
              "native animation scene data allocation size");

// PC 0044AC70..0044ACB4. The original endian dispatch is an independently
// named inline boundary; no unknown standalone call is absorbed here.
#pragma optimize("y", off)
void CAnimSceneData::AddEntityData(void* data,int size)
{
    CAnimEntityFactory::EndianSwapEntityData(data,size);
    mAnimEntityDataList.AddTail(::new (__FILE__, __LINE__)
        CAnimEntityData(*static_cast<unsigned int*>(data),data,size));
}
#pragma optimize("", on)

// PC 0044E4D0..0044E528. Failed allocation leaves the scene list untouched.
CAnimSceneData* CreateAnimSceneData(bChunk* nested_chunk,bChunk* sub_chunk)
{
    CAnimSceneData* anim_scene_data=::new (__FILE__, __LINE__) CAnimSceneData(nested_chunk);
    if (anim_scene_data)
    {
        anim_scene_data->InitHeaderData(sub_chunk->GetData(),sub_chunk->Size);
        g_loadedAnimSceneDataList.AddTail(anim_scene_data);
    }
    return anim_scene_data;
}

CarAnimationState::CarAnimationState()
{
    AnimCtrl=0; HaveLastCarPosition=0; CarIndex=-1;
}

void ResetCarAnimState(IVehicle* vehicle)
{
    for (int i=0;i<16;++i) {
        if (gCarAnimationStates[i].CarIndex>=0 && gCarAnimationStates[i].mIVehicle==vehicle) {
            gCarAnimationStates[i].HaveLastCarPosition=0;
            return;
        }
    }
}

CAnimSceneData* CAnimSceneData::FindAnimSceneData(unsigned int id)
{
    for (CAnimSceneData* data=g_loadedAnimSceneDataList.GetHead();data!=g_loadedAnimSceneDataList.EndOfList();data=data->GetNext())
        if (id==data->GetAnimID()) return data;
    return 0;
}

CAnimSceneData::CAnimSceneData(bChunk* chunk)
    : mChunk(chunk), mNisScene(0)
{
}

CAnimSceneData::~CAnimSceneData()
{

}

void CAnimSceneData::InitHeaderData(void* data,int)
{
    mNisScene=static_cast<NisScene*>(data);
    mNisScene->Description=reinterpret_cast<char*>(mNisScene+1);
}

int LoaderAnimSceneData(bChunk* chunk)
{
    if (chunk->GetID()==0x80037020) {
        CAnimSceneData* data=0;
        for (bChunk* sub=chunk->GetFirstChunk(),*end=chunk->GetLastChunk();sub!=end;sub=sub->GetNext()) {
            switch (sub->GetID()) {
            case 0:
                continue;
            case 0x37030:
                data=CreateAnimSceneData(chunk,sub);
                break;
            case 0x37040:
                if (data) data->AddEntityData(sub->GetAlignedData(16),sub->GetAlignedSize(16));
                break;
            }
        }
        return 1;
    }
    return 0;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
int UnloaderAnimSceneData(bChunk* chunk)
{
    if (chunk->GetID()!=0x80037020) return 0;
    for (CAnimSceneData* data=g_loadedAnimSceneDataList.GetHead();data!=g_loadedAnimSceneDataList.EndOfList();) {
        CAnimSceneData* next=data->GetNext();
        if (data->GetChunk()==chunk) { data->Remove(); delete data; break; }
        data=next;
    }
    return 1;
}
#pragma inline_depth()
#pragma optimize("", on)

CAnimMarker::CAnimMarker(unsigned int hash,float time)
{
    mNameHash=hash; mTime=time;
}

CAnimMarker::~CAnimMarker()
{

}

unsigned int CAnimMarker::GetNameHash()
{
    return mNameHash;
}

float CAnimMarker::GetTime()
{
    return mTime;
}

CAnimProperty::CAnimProperty(eAnimProperty type,bool enabled)
{
    mType=type; mEnabled=enabled;
}

CAnimProperty::~CAnimProperty()
{

}

eAnimProperty CAnimProperty::GetType()
{
    return mType;
}

void CAnimProperty::SetEnabled(bool enabled)
{
    mEnabled=enabled;
}

bool CAnimProperty::IsEnabled()
{
    return static_cast<bool>(mEnabled);
}

int CAnimScene::GenerateHandle()
{
    ++mHandleCounter;
    if (mHandleCounter>=0x10000) mHandleCounter=1;
    return mHandleCounter;
}

static __forceinline void InitializeSceneMatrix(bMatrix4& m)
{
    m.v0.y=0.0f;
    m.v0.z=0.0f;
    m.v0.w=0.0f;
    m.v1.x=0.0f;
    m.v1.z=0.0f;
    m.v1.w=0.0f;
    m.v2.x=0.0f;
    m.v2.y=0.0f;
    m.v2.w=0.0f;
    m.v3.x=0.0f;
    m.v3.y=0.0f;
    m.v3.z=0.0f;
    m.v0.x=1.0f;
    m.v1.y=1.0f;
    m.v2.z=1.0f;
    m.v3.w=1.0f;

}
CAnimScene::CAnimScene(CAnimSceneData* data,int track,int candidate_type,int candidate_index)
    : mAnimSceneData(data), mHandle(0), mPlayStatus(Stopped), mTimeElapsed(0.0f), mTimeDelta(0.0f), mTimeStart(0.0f), mTimeTotalLength(0.0f)
{


    mCameraTrackNumber=track; mAnimCandidateType=candidate_type; mAnimCandidateIndex=candidate_index;
    mIsBoundToGame=false; mControllingCamera=false; mSpaceNode=0;
    ++mHandleCounter;
    if(mHandleCounter>=0x10000) mHandleCounter=1;
    mHandle=mHandleCounter;
InitializeSceneMatrix(mSceneRotationMatrix);
    mSceneTranslationMatrix.v0.x=1.0f;
    mSceneTranslationMatrix.v0.y=0.0f;
    mSceneTranslationMatrix.v0.z=0.0f;
    mSceneTranslationMatrix.v0.w=0.0f;
    mSceneTranslationMatrix.v1.x=0.0f;
    mSceneTranslationMatrix.v1.y=1.0f;
    mSceneTranslationMatrix.v1.z=0.0f;
    mSceneTranslationMatrix.v1.w=0.0f;
    mSceneTranslationMatrix.v2.x=0.0f;
    mSceneTranslationMatrix.v2.y=0.0f;
    mSceneTranslationMatrix.v2.z=1.0f;
    mSceneTranslationMatrix.v2.w=0.0f;
    mSceneTranslationMatrix.v3.x=0.0f;
    mSceneTranslationMatrix.v3.y=0.0f;
    mSceneTranslationMatrix.v3.z=0.0f;
    mSceneTranslationMatrix.v3.w=1.0f;
    mSceneTransformMatrix.v0.x=1.0f;
    mSceneTransformMatrix.v0.y=0.0f;
    mSceneTransformMatrix.v0.z=0.0f;
    mSceneTransformMatrix.v0.w=0.0f;
    mSceneTransformMatrix.v1.x=0.0f;
    mSceneTransformMatrix.v1.y=1.0f;
    mSceneTransformMatrix.v1.z=0.0f;
    mSceneTransformMatrix.v1.w=0.0f;
    mSceneTransformMatrix.v2.x=0.0f;
    mSceneTransformMatrix.v2.y=0.0f;
    mSceneTransformMatrix.v2.z=1.0f;
    mSceneTransformMatrix.v2.w=0.0f;
    mSceneTransformMatrix.v3.x=0.0f;
    mSceneTransformMatrix.v3.y=0.0f;
    mSceneTransformMatrix.v3.z=0.0f;
    mSceneTransformMatrix.v3.w=1.0f;
}

CAnimScene::~CAnimScene()
{

}

AnimHandle CAnimScene::GetHandle()
{
    return mHandle;
}

unsigned int CAnimScene::GetAnimID()
{
    return mAnimSceneData->GetSceneInfo()->mSceneNameHash;
}

unsigned int CAnimScene::GetSceneHash()
{
    return GetAnimID();
}

int CAnimScene::GetSceneType()
{
    return mAnimSceneData->GetSceneInfo()->SceneType;
}

void CAnimScene::GetSceneName(char* name)
{
    TheAnimDirectory->GetNameOfSceneHash(GetSceneHash(),name);
}

int CAnimScene::GetCameraTrackNumber()
{
    return mCameraTrackNumber;
}

const char* CAnimScene::GetAnimDescription()
{
    return mAnimSceneData->GetSceneInfo()->Description;
}

bool CAnimScene::IsBoundToGame()
{
    return mIsBoundToGame;
}

bool CAnimScene::IsPlaying()
{
    return mPlayStatus!=Stopped && mPlayStatus!=Paused;
}

bool CAnimScene::IsStopped()
{
    return mPlayStatus==Stopped;
}

bool CAnimScene::IsPaused()
{
    return mPlayStatus==Paused;
}

void CAnimScene::ResetTime()
{
    SetTime(mTimeStart);
}

void CAnimScene::JumpToEnd()
{
    SetTime(mTimeTotalLength);
}

void CAnimScene::GetTime(float& time)
{
    time=mTimeElapsed;
}

bool CAnimScene::SetPropertyEnabled(eAnimProperty property,bool enabled)
{
    CAnimProperty* found=FindProperty(property);
    if (found) { found->SetEnabled(enabled); return true; }
    AddProperty(property,enabled);
    return false;
}

bool CAnimScene::IsPropertyEnabled(eAnimProperty property)
{
    CAnimProperty* found=FindProperty(property);
    return found?found->IsEnabled():false;
}

bool CAnimScene::BindToGame()
{
    if (!mIsBoundToGame) {
        SetCameraControl(true);
        NisScene* info=mAnimSceneData->GetSceneInfo();
        mTimeStart=static_cast<float>(info->StartFrame)*0.0333333350718021392822265625f;
        mTimeTotalLength=static_cast<float>(info->VanishFrame)*0.0333333350718021392822265625f;
        AnimatedCars_Bind();
        mIsBoundToGame=true;
    }
    return true;
}

__declspec(noinline) bool CAnimScene::UnBindToGame()
{
    if (mIsBoundToGame) {
        if (IsControllingCamera()) SetCameraControl(false);
        AnimatedCars_UnBind();
        mIsBoundToGame=false;
    }
    return true;
}

void CAnimScene::ChangePlayStatus(ePlayStatus state)
{
    switch(mPlayStatus) {
    case Playing:
        switch(state) {
        case Stopped:
            mPlayStatus=Stopped;
            UnBindToGame();
            SetTime(mTimeStart);
            break;
        case Paused: mPlayStatus=Paused; break;
        }
        break;
    case Paused:
        switch(state) {
        case Stopped:
            mPlayStatus=Stopped;
            UnBindToGame();
            SetTime(mTimeStart);
            break;
        case Playing: mPlayStatus=Playing; break;
        }
        break;
    case Stopped:
        switch(state) {
        case Playing:
            SetTime(mTimeStart);
            BindToGame();
            mPlayStatus=Playing;
            break;
        }
        break;
    }
}

bool CAnimScene::Play()
{
    ChangePlayStatus(Playing);
    return true;
}

#pragma inline_depth(0)
bool CAnimScene::Stop()
{
    switch(mPlayStatus) {
    case Stopped:
        return true;
    case Playing:
        mPlayStatus=Stopped;
        UnBindToGame();
        SetTime(mTimeStart);
        break;
    case Paused:
        mPlayStatus=Stopped;
        UnBindToGame();
        SetTime(mTimeStart);
        break;
    default: break;
    }
    return true;
}
#pragma inline_depth()


bool CAnimScene::Pause()
{
    ChangePlayStatus(Paused);
    return true;
}

bool CAnimScene::UnPause()
{
    ChangePlayStatus(Playing);
    return true;
}

void CAnimScene::SetTime(float time)
{
    for (bPNode* node=mInstancedAnimEntityList.GetTail();node!=mInstancedAnimEntityList.EndOfList();node=static_cast<bPNode*>(node->Prev))
        static_cast<IAnimEntity*>(node->GetObject())->SetTime(time);
    AnimatedCars_SetTime(time);
    mTimeElapsed=time; mTimeDelta=0.0f;
}

void CAnimScene::UpdateTime(float step)
{
    if (!IsPlaying()) {
        if (IsPaused()) AnimatedCars_Update(0.0f);
        return;
    }
    if (bEnableNisTextDisplay) { char scene_name[16]; GetSceneName(scene_name); }
    for (bPNode* node=mInstancedAnimEntityList.GetTail();node!=mInstancedAnimEntityList.EndOfList();node=static_cast<bPNode*>(node->Prev))
        static_cast<IAnimEntity*>(node->GetObject())->UpdateTimeStep(mTimeDelta);
    int type=mAnimSceneData->GetSceneInfo()->SceneType;
    if (type==0) {
        if (IsFinished() && IsControllingCamera()) SetCameraControl(false);
    } else if (type==2 || type==4) {
        if (IsFinished()) IsControllingCamera();
    }
    mTimeElapsed+=mTimeDelta;
    mTimeDelta=step;
}

void CAnimScene::RenderEffects(eView* view,int reflection)
{
    for (bPNode* node=mInstancedAnimEntityList.GetTail();node!=mInstancedAnimEntityList.EndOfList();node=static_cast<bPNode*>(node->Prev))
        static_cast<IAnimEntity*>(node->GetObject())->RenderEffects(view,reflection);
}

void CAnimScene::RemoveProperties()
{
    while (!mAnimPropertyList.IsEmpty()) mAnimPropertyList.GetTail()->Remove();
}

CAnimProperty* CAnimScene::FindProperty(eAnimProperty property)
{
    for(CAnimProperty* item=mAnimPropertyList.GetHead();item!=mAnimPropertyList.EndOfList();item=item->GetNext())
        if(item->mType==property) return item;
    return 0;
}

template<> __declspec(noinline)
bPNode* bPList<IAnimEntity>::AddTail(IAnimEntity* object)
{
    bPNode* node=new bPNode(object);
    bNode* previous=HeadNode.Prev;
    previous->Next=node;
    HeadNode.Prev=node;
    node->Next=&HeadNode;
    node->Prev=previous;
    return node;
}

void CAnimScene::CreateAnimEntities()
{
    bTList<CAnimEntityData>* list=mAnimSceneData->GetAnimEntityDataList();
    for (CAnimEntityData* data=list->GetHead();data!=list->EndOfList();data=data->GetNext()) {
        const int type=data->GetType();
        void* payload=data->GetData();
        IAnimEntity* entity=CAnimEntityFactory::CreateAnimEntity(type);
        if (entity->Init(payload,mSpaceNode)) mInstancedAnimEntityList.AddTail(entity);
        else { entity->Purge(); delete entity; }
    }
}

void CAnimScene::ClearAnimEntities()
{
    for (bPNode* node=mInstancedAnimEntityList.GetTail();node!=mInstancedAnimEntityList.EndOfList();node=static_cast<bPNode*>(node->Prev)) {
        IAnimEntity* entity=static_cast<IAnimEntity*>(node->GetObject());
        entity->Purge(); delete entity;
    }
    while (!mInstancedAnimEntityList.IsEmpty()) mInstancedAnimEntityList.Remove(mInstancedAnimEntityList.GetTail());
}

IAnimEntity* CAnimScene::GetAnimEntityWithModelName(const char* name)
{
    unsigned int hash=bStringHash(name);
    for (bPNode* node=mInstancedAnimEntityList.GetTail();node!=mInstancedAnimEntityList.EndOfList();node=static_cast<bPNode*>(node->Prev)) {
        IAnimEntity* entity=static_cast<IAnimEntity*>(node->GetObject());
        if (entity->GetWorldModel() && entity->GetWorldModel()->GetModel()->NameHash==hash) return entity;
    }
    return 0;
}

void CAnimScene::ClearCarAnimStates()
{
    for (int i=0;i<16;++i) gCarAnimationStates[i].CarIndex=-1;
}

void CAnimScene::SetCarAnimationPositions()
{
    for(int i=0;i<16;++i) gCarAnimationStates[i].CarIndex=-1;
    int type=mAnimSceneData->GetSceneInfo()->SceneType;
    if (type==3 || type==0) InitCarAnimStatesFromStartingPositions();
    else if (type==2 || type==4) InitCarAnimStatesFromNIS();
}

void CAnimScene::ClearCarAnimationControllers()
{
    for (int i=0;i<16;++i) {
        CAnimCtrl* ctrl=gCarAnimationStates[i].AnimCtrl;
        if (ctrl) {
            ctrl->GetAnimPart()->Purge();
            gCarAnimationStates[i].AnimCtrl->Cleanup();
            DestroyAnimCtrl(gCarAnimationStates[i].AnimCtrl);
            gCarAnimationStates[i].AnimCtrl=0;
        }
        gCarAnimationStates[i].HaveLastCarPosition=0;
        gCarAnimationStates[i].CarIndex=-1;
    }
}

void CAnimScene::AnimatedCars_ClearLastPose()
{
    for (int i=0;i<16;++i) gCarAnimationStates[i].HaveLastCarPosition=0;
}

void CAnimScene::AnimatedCars_ResetToBeginning()
{
    AnimatedCars_ClearLastPose();
    for (int i=0;i<16;++i) if (gCarAnimationStates[i].AnimCtrl) gCarAnimationStates[i].AnimCtrl->SetEvalTime(0.0f);
    AnimatedCars_Update(0.0f);
}

void CAnimScene::AnimatedCars_SetTime(float time)
{
    for (int i=0;i<16;++i) {
        gCarAnimationStates[i].HaveLastCarPosition=0;
        CAnimCtrl* ctrl=gCarAnimationStates[i].AnimCtrl;
        if (ctrl) { ctrl->SetEvalTime(0.0f); ctrl->AdvanceAnimTime(0.0f); ctrl->UpdateAnimPose(true); }
    }
    AnimatedCars_Update(time);
}

void CAnimScene::AnimatedCars_Update(float step)
{
    if (!IsPropertyEnabled(eAnimProp_ControlRaceCars)) return;
    if (IsPropertyEnabled(eAnimProp_UnBindRaceCars) && mTimeElapsed>mTimeTotalLength) { AnimatedCars_UnBind(); return; }
    for (int i=0;i<16;++i) {
        CAnimCtrl* ctrl=gCarAnimationStates[i].AnimCtrl;
        if (ctrl && gCarAnimationStates[i].CarIndex>=0) {
            ctrl->AdvanceAnimTime(step); ctrl->UpdateAnimPose(true);
            AnimatedCars_SetMainAndWheels(i,ctrl,step);
        }
    }
}

#include "../interfaces/simactivities/INIS.h"
// PC0044B190: original INIS virtual GetAnimScene slot, no synthetic dispatch.
void RenderAnimSceneEffects(eView* view,int exc_flag)
{
    if (INIS::Get()) {
        CAnimScene* scene=INIS::Get()->GetAnimScene();
        if (scene) scene->RenderEffects(view,exc_flag&0x800);
    }
}

void CAnimScene::InitCarAnimStatesFromNIS()
{
    for(int i=0;i<8;++i) {
        char channelName[32];
        bSPrintf(channelName,"car%d",i+1);
        INIS* activity=INIS::Get();
        IVehicle* NISCar=activity->GetCar(UCrc32(channelName));
        if(NISCar) {
            gCarAnimationStates[i].CarIndex=i;
            gCarAnimationStates[i].mIVehicle=NISCar;
            NISCar->Deactivate();
        }
    }
    INIS* activity=INIS::Get();
    IVehicle* copCar=activity->GetCar(UCrc32("cop1"));
    if(copCar) {
        gCarAnimationStates[8].CarIndex=8;
        gCarAnimationStates[8].mIVehicle=copCar;
    }
    for(int j=0;j<7;++j) {
        char channelName[32];
        bSPrintf(channelName,"cop%d",j+2);
        activity=INIS::Get();
        IVehicle* copVehicle=activity->GetCar(UCrc32(channelName));
        if(copVehicle) {
            gCarAnimationStates[j+9].CarIndex=j+9;
            gCarAnimationStates[j+9].mIVehicle=copVehicle;
        }
    }
}

CAnimEntityData::~CAnimEntityData() {}


// Whole PC0044CF90..0044CFDD. No duplicate property is allocated. Native
// insertion retains its original null-allocation behavior.
__declspec(noinline) void CAnimScene::AddProperty(eAnimProperty type,bool enabled)
{
    if (!FindProperty(type)) {
        void* memory=::operator new[](sizeof(CAnimProperty));
        CAnimProperty* property=memory ? ::new(memory) CAnimProperty(type,enabled) : 0;
        mAnimPropertyList.AddTail(property);
    }
}

// Whole PC0044AE50..0044AED5. Context4 skips this eight-car race-start setup.
void CAnimScene::InitCarAnimStatesFromStartingPositions()
{
    if (mAnimCandidateType==4) return;
    for (int i=0;i<8;++i) {
        char channelName[32];
        bSPrintf(channelName,"car%d",i+1);
        INIS* activity=INIS::Get();
        IVehicle* vehicle=activity->GetCar(UCrc32(channelName));
        if (vehicle) {
            gCarAnimationStates[i].CarIndex=i;
            gCarAnimationStates[i].mIVehicle=vehicle;
            vehicle->Deactivate();
        }
    }
}

// Whole PC0044CFE0..0044D0B7. Reload the vehicle for each query after virtual
// calls; those callbacks can change the shared animation state.
void CAnimScene::AnimatedCars_Bind()
{
    if (!IsPropertyEnabled(eAnimProp_ControlRaceCars)) return;
    for (int i=0;i<16;++i) {
        const int car_index = gCarAnimationStates[i].CarIndex;
        if (car_index >= 0) {
            gCarAnimationStates[i].mIVehicle->SetSpeed(0.0f);
            IRigidBody* rigidBody;
            gCarAnimationStates[i].mIVehicle->PcQueryInterface(&rigidBody);
            if (rigidBody) {
                UMath::Vector3 zeroVec={0.0f,0.0f,0.0f};
                rigidBody->SetLinearVelocity(zeroVec);
                rigidBody->SetAngularVelocity(zeroVec);
            }
            IInput* input;
            gCarAnimationStates[i].mIVehicle->PcQueryInterface(&input);
            if (input) {
                input->SetControlHandBrake(1.0f);
                input->SetControlGas(0.0f);
                input->SetControlBrake(1.0f);
            }
        }
    }
}

// Whole PC0044E9B0..0044EA22. Race-car control is disabled before changing
// vehicles. Slots8..15 additionally return to their inactive state.
void CAnimScene::AnimatedCars_UnBind()
{
    if (IsPropertyEnabled(eAnimProp_ControlRaceCars))
        SetPropertyEnabled(eAnimProp_ControlRaceCars,false);
    for (int i=0;i<16;++i) {
        if (gCarAnimationStates[i].CarIndex>=0) {
            gCarAnimationStates[i].mIVehicle->SetAnimating(false);
            if (i>=8) gCarAnimationStates[i].mIVehicle->Deactivate();
        }
    }
}


// Complete native scene and character providers
#include "AnimationSceneBindings.hpp"
#include "../world/TrackStreamer.hpp"
#include "../world/VisibleSection.hpp"
#include "../ecstasy/eMath.hpp"
#include "AnimPlayer.hpp"
using namespace EAGL4Internal;


#include "AnimLocator.hpp"
#include "../interfaces/simables/INISCarControl.h"
#include "../world/WCollisionMgr.h"
#include "../ecstasy/Texture.hpp"
void CAnimScene::CreateCarAnimationControllers()
{
    const NisScene* info=mAnimSceneData->GetSceneInfo();
    if(!info->HaveCarAnimation) return;
    CAnimSkeleton* skeleton=GetSkeletonFromList(skel_ROOT_hash);
    if(!skeleton) return;
    for(int i=0;i<16;++i) {
        CarAnimationState& state=gCarAnimationStates[i];
        if(state.CarIndex==-1) continue;
        char name[36];
        bSPrintf(name,"%s%s",mAnimSceneData->GetSceneInfo()->mSceneName,AnimationSceneRuntime::CarAnimationSkeletonNames[i]);
        const unsigned int nameHash=bStringHash(name);
        bSPrintf(name,"%s%s_t",mAnimSceneData->GetSceneInfo()->mSceneName,AnimationSceneRuntime::CarAnimationSkeletonNames[i]);
        const unsigned int translationHash=bStringHash(name);
        bSPrintf(name,"%s%s_q",mAnimSceneData->GetSceneInfo()->mSceneName,AnimationSceneRuntime::CarAnimationSkeletonNames[i]);
        const unsigned int rotationHash=bStringHash(name);
        if(!nameHash || !translationHash || !rotationHash) continue;
        CAnimCtrl* controller=::new (AllocateAnimCtrl) CAnimCtrl;
        controller->SetNameHash(nameHash); controller->SetTimeScale(0.5f); controller->HaltAnim();
        controller->GetAnimPart()->Init(skeleton);
        controller->CreateFnAnimFromNamehash(translationHash,0);
        controller->CreateFnAnimFromNamehash(rotationHash,1);
        if(controller->GetAllocated()) { state.AnimCtrl=controller;state.mIVehicle->Activate(); }
        else {
            if(AnimationSceneRuntime::AnimationControllerFailureDiagnosticsEnabled) DumpAnimBanks();
            controller->Purge();controller->Cleanup();DestroyAnimCtrl(controller);state.AnimCtrl=0;
        }
    }
    AddProperty(eAnimProp_ControlRaceCars,true);
}
void CAnimScene::AnimatedCars_SetMainAndWheels(int index,CAnimCtrl* controller,float delta)
{
    const UMath::Matrix4& pose=controller->GetAnimPart()->GetGlobalMatrices()[1].m;
    __declspec(align(16)) bMatrix4 matrix;
    PcCopyMatrix4(&matrix, reinterpret_cast<const bMatrix4*>(&pose));
    bMulMatrix(&matrix, &mSceneRotationMatrix, &matrix);
    bMulMatrix(&matrix, &mSceneTranslationMatrix, &matrix);
    bConvertToBond(matrix, matrix);
    const UMath::Vector3& point = reinterpret_cast<const UMath::Vector3&>(matrix.v3);
    float elevation=0.0f;
    if (WCollisionMgr(0, 3).GetWorldHeightAtPointRigorous(point, elevation, 0))
        matrix.v3.y = elevation + 5.0f;

    const bool first = gCarAnimationStates[index].HaveLastCarPosition == 0;
    INISCarControl* control = gCarAnimationStates[index].mIVehicle->PcQueryInterface<INISCarControl>();
    if (control && !control->SetNISPosition(reinterpret_cast<const UMath::Matrix4&>(matrix), first, delta))
        gCarAnimationStates[index].HaveLastCarPosition = -1;
    ++gCarAnimationStates[index].HaveLastCarPosition;
}
bool CAnimScene::Init()
{
    const NisScene* info=mAnimSceneData->GetSceneInfo();
    CAnimEntityCreationContext::SetRaceStartContext(info->SceneType==0);
    __declspec(align(16)) bMatrix4 rotation,translation,combined;
    bool useOrigin=info->SceneType==0 || info->SceneType==3 || info->SceneType==2;
    CAnimLocator::GetInitialAnimMatricies(&rotation,&translation,useOrigin);
    mSceneRotationMatrix=rotation;mSceneTranslationMatrix=translation;
    bMulMatrix(&combined,&translation,&rotation);mSceneTransformMatrix=combined;
    mSpaceNode=CreateSpaceNode(0);mSpaceNode->SetLocalMatrix(&combined);
    ClearCarAnimationControllers();SetCarAnimationPositions();CreateCarAnimationControllers();CreateAnimEntities();
    if(info->SceneType==0 || info->SceneType==3) {
        AddProperty(eAnimProp_ControlRaceCountdown,true);AddProperty(eAnimProp_UnBindRaceCars,true);
    }
    BindToGame();
    AnimatedCars_ResetToBeginning();
    CharacterShadowTexture=GetTextureInfo(bStringHash("CHARACTERSHADOW"),1,0);
    info=mAnimSceneData->GetSceneInfo();
    if(info->SeeulatorOverlayName[0]) TheVisibleSectionManager.ActivateOverlay(info->SeeulatorOverlayName);
    return true;
}
