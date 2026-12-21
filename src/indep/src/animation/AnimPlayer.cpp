#include "../world/SpaceNode.hpp"
#include "../world/VisibleSection.hpp"
#include <new>
struct TextureInfo;
extern TextureInfo* CharacterShadowTexture;
#include "AnimPlayer.hpp"
#include "AnimDirectory.hpp"
#include "AnimEntity_WorldEntity.hpp"
#include "WorldAnimInstanceDirectory.hpp"
#include "../world/CarLoader.hpp"
#include "../world/TrackStreamer.hpp"
#include "../misc/bFile.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstdio>
class ResourceFile;
class CAnimResourceFileProxy : public bTNode<CAnimResourceFileProxy> {
public:
    enum MemoryPool { Main=0,TrackStream=1,CarPool=2 };
    // Own original CPP-local constructor scope, lines 80..83 in the PS2
    // AnimLoader_LoadResourceFile procedure. Native three stores are preserved.
    CAnimResourceFileProxy(ResourceFile* res_file_ptr,void* mem_ptr,MemoryPool mem_pool_used)
    {
        mMemPointer=mem_ptr;
        mResourceFile=res_file_ptr;
        mMemoryPool=mem_pool_used;
    }
    ~CAnimResourceFileProxy();
    ResourceFile* mResourceFile; void* mMemPointer; MemoryPool mMemoryPool;
};
static_assert(sizeof(void*) != 4 || sizeof(CAnimResourceFileProxy) == 20,
              "native animation resource proxy allocation size");
bTList<CAnimResourceFileProxy> gAnimLoader_ResourceFileList;
#pragma bss_seg(push, ".bss$A00")
CAnimPlayer TheAnimPlayer;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$ZZ1")
bool CAnimPlayer::m_audioQueued;
#pragma bss_seg()
#pragma bss_seg(".bss$571")
bool CAnimSettings::mDebugPrintEnabled;
#pragma bss_seg()
unsigned int CAnimMarker::mMarkerHash_StartCountdown=0;
#pragma bss_seg(push, ".bss$A01")
AnimSceneLoadInfo gAnimLoader_Info;
#pragma bss_seg(pop)
static bool gAnimLoader_InProgress=false;
static int gAnimLoader_CurSharedFilePosition=0;
static int gAnimLoader_CurSceneFilePosition=0;
static void* gAnimLoader_MemPointer=0;
static void* gAnimLoader_MovingPointer=0;
static CAnimResourceFileProxy::MemoryPool gAnimLoader_UsingMemoryPool=CAnimResourceFileProxy::Main;
#pragma data_seg(push, ".data$W23")
int gAnimCfg_Small_NIS_Size=20000;
#pragma data_seg(pop)
extern int AnimCfg_DisableWorldAnimations;
extern float NISCopCarDoorOpenAmount[4];
#pragma bss_seg(push, ".bss$A02")
float gCopCarDoorAnim_CurrentTime[4]={0,0,0,0};
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A04")
float gCopCarDoorAnim_AnimLength[4]={0,0,0,0};
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A03")
float gCopCarDoorAnim_StartPos[4]={0,0,0,0};
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A05")
float gCopCarDoorAnim_Delta[4]={0,0,0,0};
#pragma bss_seg(pop)
void AnimLoader_LoadResourceFile(const char*);
void AnimLoader_NextStep();
void AnimLoader_Callback(int);
void AnimLoader_IncrementAndAlignUp(int&,int);
void UpdateCopDoorPositions(float);
#include "AnimEntity_WorldEntity.hpp"
#include "AnimScene.hpp"
class ReplaySnapshot;
class CAnimWorldScene : public bTNode<CAnimWorldScene> {
public:
    CAnimWorldScene(); virtual ~CAnimWorldScene();
    void ClearAllAnimations(); CWorldAnimEntityTree* GetAnimTree(int);
    CWorldAnimEntityTree* GetAnimTreeFromHash(unsigned int); void UpdateTime(float);
    bMatrix4* GetAnimLocation(int); CWorldAnimEntityTree* InstantiateAnimTree(WorldAnimInstance*);
    void DoSnapshot(ReplaySnapshot*);
private:
    AnimHandle mHandle;
    bTList<CWorldAnimEntityTree> mInstancedAnimTreeList;
};
static_assert(sizeof(void*) != 4 || sizeof(CAnimWorldScene) == 24,
              "native world animation scene allocation size");

// PC 0044A530..0044A5D0. BeginLoading precedes proxy allocation and insertion.
void AnimLoader_LoadResourceFile(const char* filename)
{
    int file_size=bFileSize(filename);
    ResourceFile* res_file=CreateResourceFile(filename,RESOURCE_FILE_NIS,0,0,file_size);
    res_file->AssignMemory(gAnimLoader_MovingPointer,0,filename);
    res_file->BeginLoading(AnimLoader_Callback,0);
    gAnimLoader_ResourceFileList.AddTail(::new (__FILE__, __LINE__)
        CAnimResourceFileProxy(res_file,gAnimLoader_MovingPointer,gAnimLoader_UsingMemoryPool));
    AnimLoader_IncrementAndAlignUp(reinterpret_cast<int&>(gAnimLoader_MovingPointer),file_size);
}

// PC 0044CDE0..0044CE91. The native search returns after its first proxy with
// a resource; it does not continue through the rest of the list after freeing.
bool CAnimPlayer::Unload(unsigned int anim_id)
{
    if (gAnimLoader_InProgress) {
        return false;
    } else {
        TheTrackStreamer.EnableZoneSwitching();
        if (!CAnimSceneData::FindAnimSceneData(anim_id))
            return false;
        for (CAnimResourceFileProxy* proxy=gAnimLoader_ResourceFileList.GetHead();
             proxy!=gAnimLoader_ResourceFileList.EndOfList();proxy=proxy->GetNext())
        {
            if (!proxy->mResourceFile)
                continue;
            UnloadResourceFile(proxy->mResourceFile);
            if (proxy->mMemoryPool==CAnimResourceFileProxy::TrackStream)
            {
                if (proxy->mResourceFile->pFirstChunk)
                    TheTrackStreamer.FreeUserMemory(proxy->mResourceFile->pFirstChunk);
            }
            else if (proxy->mMemoryPool==CAnimResourceFileProxy::CarPool)
            {
                if (proxy->mResourceFile->pFirstChunk)
                    bFree(proxy->mResourceFile->pFirstChunk);
            }
            else
                bFree(proxy->mResourceFile->pFirstChunk);
            proxy->Remove();
            ::delete proxy;
            return true;
        }
        return false;
    }
}

// PC 0044E3C0..0044E462; all inherited fields of the 24-byte object are known.
#pragma inline_depth(0)
void CAnimPlayer::InitWorldAnimScene()
{
    if (!DisableWorldAnimations && !AnimCfg_DisableWorldAnimations)
    {
        int directory_size=TheWorldAnimInstanceDirectory.GetNumInstanceEntries();
        if (!mWorldAnimScene && directory_size>0)
            mWorldAnimScene=::new ("CAnimWorldScene", 0) CAnimWorldScene;
    }
}
#pragma inline_depth()


void CAnimSettings::SetDebugPrintEnabled(bool enabled)
{
    mDebugPrintEnabled=enabled;
}


bool CAnimSettings::IsDebugPrintEnabled()
{
    return mDebugPrintEnabled;
}


CAnimPlayer::CAnimPlayer()
{
    CAnimMarker::mMarkerHash_StartCountdown=bStringHash("StartCountdown");
    mWorldAnimScene=0;
}


CAnimPlayer::~CAnimPlayer()
{
    KillWorldAnimScene(true,false);
}


void AnimLoader_Init()
{
    gAnimLoader_CurSharedFilePosition=0;
    gAnimLoader_CurSceneFilePosition=0;
    void* memory=gAnimLoader_MemPointer;
    gAnimLoader_InProgress=true;
    gAnimLoader_MovingPointer=memory;
}


void AnimLoader_IncrementAndAlignUp(int& position,int size)
{
    position+=size;
    const int extra=position&15;
    if(extra) position=position-extra+16;
}


int AnimLoader_SizeNeeded()
{
    int shared=0,scene=0,size=0;
    for(;;) {
        if(shared<static_cast<int>(gAnimLoader_Info.mSharedFileCount)) {
            char* name=TheAnimDirectory->GetFileName(shared+gAnimLoader_Info.mSharedFileStartIndex);
            AnimLoader_IncrementAndAlignUp(size,bFileSize(name));
            ++shared;
        } else if(scene<static_cast<int>(gAnimLoader_Info.mSceneFileCount)) {
            char* name=TheAnimDirectory->GetFileName(scene+gAnimLoader_Info.mSceneFileStartIndex);
            AnimLoader_IncrementAndAlignUp(size,bFileSize(name));
            ++scene;
        } else return size;
    }
}


void AnimLoader_NextStep()
{
    if(!gAnimLoader_InProgress) return;
    if(gAnimLoader_CurSharedFilePosition<static_cast<int>(gAnimLoader_Info.mSharedFileCount)) {
        char* name=TheAnimDirectory->GetFileName(gAnimLoader_CurSharedFilePosition+gAnimLoader_Info.mSharedFileStartIndex);
        AnimLoader_LoadResourceFile(name);
        ++gAnimLoader_CurSharedFilePosition;
    } else if(gAnimLoader_CurSceneFilePosition<static_cast<int>(gAnimLoader_Info.mSceneFileCount)) {
        char* name=TheAnimDirectory->GetFileName(gAnimLoader_CurSceneFilePosition+gAnimLoader_Info.mSceneFileStartIndex);
        AnimLoader_LoadResourceFile(name);
        ++gAnimLoader_CurSceneFilePosition;
    } else gAnimLoader_InProgress=false;
}


void AnimLoader_Callback(int)
{
    AnimLoader_NextStep();
}


char* GetDescription(unsigned int id)
{
    CAnimSceneData* data=CAnimSceneData::FindAnimSceneData(id);
    return data?data->GetSceneInfo()->Description:0;
}


bool CAnimPlayer::Load(unsigned int id,int,bool)
{
    if(gAnimLoader_InProgress) return false;
    if(CAnimSceneData::FindAnimSceneData(id) || !TheAnimDirectory) return false;
    const unsigned int count=TheAnimDirectory->GetSceneCount();
    bool found=false;
    for(unsigned int i=0;i<count;++i) {
        AnimSceneLoadInfo info;
        TheAnimDirectory->GetSceneLoadInfo(i,info);
        if(info.mAnimSceneHash==id) { found=true; gAnimLoader_Info=info; break; }
    }
    bool loaded=false;
    if(found) {
        const int needed=AnimLoader_SizeNeeded();
        if(needed>3000000) gAnimLoader_MemPointer=0;
        else if(needed>gAnimCfg_Small_NIS_Size) {
            TheTrackStreamer.BlockUntilLoadingComplete();
            TheTrackStreamer.MakeSpaceInPool(needed,true);
            gAnimLoader_MemPointer=TheTrackStreamer.AllocateUserMemory(needed,"NISMemory",0);
            gAnimLoader_UsingMemoryPool=CAnimResourceFileProxy::CarPool;
            if(!gAnimLoader_MemPointer) {
                TheCarLoader.MakeSpaceInPool(needed);
                void* memory=TheCarLoader.AllocateUserMemory(needed,"NISMemory");
                gAnimLoader_UsingMemoryPool=CAnimResourceFileProxy::TrackStream;
                gAnimLoader_MemPointer=memory;
            }
        } else {
            gAnimLoader_UsingMemoryPool=CAnimResourceFileProxy::Main;
            gAnimLoader_MemPointer=bMalloc(needed,0x2000);
        }
        if(gAnimLoader_MemPointer) {
            gAnimLoader_InProgress=true;
            gAnimLoader_CurSharedFilePosition=0;
            gAnimLoader_CurSceneFilePosition=0;
            gAnimLoader_MovingPointer=gAnimLoader_MemPointer;
            AnimLoader_NextStep();
            loaded=true;
        }
    }
    return loaded;
}


bool CAnimPlayer::IsLoaded(unsigned int id)
{
    if (!gAnimLoader_InProgress && CAnimSceneData::FindAnimSceneData(id))
    {
        m_audioQueued = false;
        return true;
    }
    return false;
}


CAnimScene* CAnimPlayer::FindAnimScene(int handle)
{
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext())
        if(handle==scene->mHandle) return scene;
    return 0;
}


int CAnimPlayer::FindHandle(eAnimCategory)
{
    CAnimScene* scene=mInstancedAnimSceneList.GetHead();
    return scene!=mInstancedAnimSceneList.EndOfList()?scene->mHandle:0;
}


int CAnimPlayer::GetSceneType(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    return scene?scene->mAnimSceneData->GetSceneInfo()->SceneType:-1;
}


bool CAnimPlayer::AreAnyControllingCamera()
{
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext())
        if(scene->IsControllingCamera()) return true;
    return false;
}


bool CAnimPlayer::SetTime(int handle,float time)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) {
        scene->SetTime(time);
        return true;
    }
    return false;
}


bool CAnimPlayer::GetTime(int handle,float& time)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) {
        time=scene->mTimeElapsed;
        return true;
    }
    return false;
}


bool CAnimPlayer::Pause(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    return scene?scene->Pause():false;
}


bool CAnimPlayer::UnPause(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    return scene?scene->UnPause():false;
}


bool CAnimPlayer::IsPlaying(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    return scene?scene->IsPlaying():false;
}


bool CAnimPlayer::IsStopped(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) return scene->mPlayStatus==CAnimScene::Stopped;
    return false;
}


bool CAnimPlayer::IsPaused(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) return scene->mPlayStatus==CAnimScene::Paused;
    return false;
}


bool CAnimPlayer::IsFinished(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) return scene->IsFinished();
    return false;
}


bool CAnimPlayer::PauseAll()
{
    bool success=false;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext()) {
        const bool current=scene->Pause();
        if(!success) success=current;
    }
    return success;
}


bool CAnimPlayer::UnPauseAll()
{
    bool success=false;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext()) {
        const bool current=scene->UnPause();
        if(!success) success=current;
    }
    return success;
}


bool CAnimPlayer::AreAllPlaying()
{
    bool any=false,all=true;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext()) {
        any=true;
        if(!scene->IsPlaying()) all=false;
    }
    return any && all;
}


bool CAnimPlayer::AreAllStopped()
{
    bool any=false,all=true;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext()) {
        any=true;
        const bool current=scene->mPlayStatus==CAnimScene::Stopped;
        if(!current) all=current;
    }
    return any && all;
}


bool CAnimPlayer::AreAllPaused()
{
    bool any=false,all=true;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext()) {
        any=true;
        const bool current=scene->mPlayStatus==CAnimScene::Paused;
        if(!current) all=current;
    }
    return any && all;
}


bool CAnimPlayer::IsPropertyEnabled(int handle,eAnimProperty property)
{
    CAnimScene* scene=FindAnimScene(handle);
    if(scene) {
        CAnimProperty* item=scene->FindProperty(property);
        if(item) return static_cast<bool>(item->mEnabled);
    }
    return false;
}


bool CAnimPlayer::AreAnyWithThisPropertyEnabled(eAnimProperty property)
{
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();scene=scene->GetNext()) {
        bool enabled=false;
        for(CAnimProperty* item=scene->mAnimPropertyList.GetHead();item!=scene->mAnimPropertyList.EndOfList();item=item->GetNext()) {
            if(item->mType==property) {
                enabled=static_cast<bool>(item->mEnabled);
                break;
            }
        }
        if(enabled) return true;
    }
    return false;
}


bool CAnimPlayer::SetPropertyEnabled(int handle,eAnimProperty property,bool enabled)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) {
        CAnimProperty* item=scene->FindProperty(property);
        if(item) {
            item->mEnabled=enabled;
            return true;
        }
        scene->AddProperty(property,enabled);
        return false;
    }
    return false;
}


void CAnimPlayer::UpdateTime(float step)
{
    if(mWorldAnimScene) mWorldAnimScene->UpdateTime(step);
    UpdateCopDoorPositions(step);
}



void CAnimPlayer::KillWorldAnimScene(bool full,bool dragRestart)
{
    if((DisableWorldAnimations || AnimCfg_DisableWorldAnimations) && !mWorldAnimScene) return;
    if(mWorldAnimScene) {
        mWorldAnimScene->ClearAllAnimations();
        delete mWorldAnimScene;
        mWorldAnimScene=0;
    }
    TheWorldAnimInstanceDirectory.DeInit(full,dragRestart);
}


bool CAnimPlayer::GetWorlAnim(unsigned int hash)
{
    if(mWorldAnimScene) {
        CWorldAnimEntityTree* tree=mWorldAnimScene->GetAnimTreeFromHash(hash);
        if(tree) {
            std::printf("Found Animation for trigger\n");
            tree->root_entity->SetTime(0.0f);
        }
    }
    return false;
}


bool CAnimPlayer::Play(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) {
        switch(scene->mPlayStatus) {
        case CAnimScene::Stopped:
            scene->SetTime(scene->mTimeStart);
            scene->BindToGame();
            scene->mPlayStatus=CAnimScene::Playing;
            break;
        case CAnimScene::Paused:
            scene->mPlayStatus=CAnimScene::Playing;
            break;
        default: break;
        }
        return true;
    }
    return false;
}


bool CAnimPlayer::Stop(int handle,bool remove)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene)
    {
        const bool stopped = scene->Stop();
        if (stopped && remove) DeleteAnimInstance(handle);
        return stopped;
    }
    return false;
}


bool CAnimPlayer::StopAll(bool remove)
{
    bool any=false;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();) {
        CAnimScene* next=scene->GetNext();
        switch(scene->mPlayStatus) {
        case CAnimScene::Stopped: goto scene_done;
        case CAnimScene::Playing:
            scene->mPlayStatus=CAnimScene::Stopped;
            if(scene->mIsBoundToGame) {
                if(scene->IsControllingCamera()) scene->mControllingCamera=false;
                scene->AnimatedCars_UnBind();
                scene->mIsBoundToGame=false;
            }
            scene->SetTime(scene->mTimeStart);
            break;
        case CAnimScene::Paused:
            scene->mPlayStatus=CAnimScene::Stopped;
            if(scene->mIsBoundToGame) {
                if(scene->IsControllingCamera()) scene->mControllingCamera=false;
                scene->AnimatedCars_UnBind();
                scene->mIsBoundToGame=false;
            }
            scene->SetTime(scene->mTimeStart);
            break;
        default: break;
        }
    scene_done:
        if(remove) DestroyAnimScene(scene->mHandle);
        if(!any) any=true;
        scene=next;
    }
    return any;
}


bool CAnimPlayer::StopCategory(eAnimCategory,bool remove)
{
    bool any=false;
    for(CAnimScene* scene=mInstancedAnimSceneList.GetHead();scene!=mInstancedAnimSceneList.EndOfList();) {
        CAnimScene* next=scene->GetNext();
        switch(scene->mPlayStatus) {
        case CAnimScene::Stopped: goto scene_done;
        case CAnimScene::Playing:
            scene->mPlayStatus=CAnimScene::Stopped;
            if(scene->mIsBoundToGame) {
                if(scene->IsControllingCamera()) scene->mControllingCamera=false;
                scene->AnimatedCars_UnBind();
                scene->mIsBoundToGame=false;
            }
            scene->SetTime(scene->mTimeStart);
            break;
        case CAnimScene::Paused:
            scene->mPlayStatus=CAnimScene::Stopped;
            if(scene->mIsBoundToGame) {
                if(scene->IsControllingCamera()) scene->mControllingCamera=false;
                scene->AnimatedCars_UnBind();
                scene->mIsBoundToGame=false;
            }
            scene->SetTime(scene->mTimeStart);
            break;
        default: break;
        }
    scene_done:
        if(remove) DestroyAnimScene(scene->mHandle);
        if(!any) any=true;
        scene=next;
    }
    return any;
}


int CAnimPlayer::CreateAnimInstance(unsigned int id,int camera,int candidateType,int candidateIndex)
{
    CAnimSceneData* data=CAnimSceneData::FindAnimSceneData(id);
    return data?CreateAnimScene(data,camera,candidateType,candidateIndex):0;
}


int CAnimPlayer::CreateAndPlayAnim(unsigned int id,int camera,int candidateType,int candidateIndex)
{
    CAnimSceneData* data=CAnimSceneData::FindAnimSceneData(id);
    if(data) {
        const int handle=CreateAnimScene(data,camera,candidateType,candidateIndex);
        if(handle) {
            Play(handle);
            return handle;
        }
    }
    return 0;
}


void StartCopDoorAnim(int door,float start,float length,float end)
{
    if(door<0 || door>=4) return;
    gCopCarDoorAnim_CurrentTime[door]=0.0f;
    if(length>0.0f) {
        gCopCarDoorAnim_AnimLength[door]=length;
        gCopCarDoorAnim_StartPos[door]=start;
        gCopCarDoorAnim_Delta[door]=end-start;
    } else gCopCarDoorAnim_AnimLength[door]=0.0f;
    NISCopCarDoorOpenAmount[door]=start;
}


void UpdateCopDoorPositions(float step)
{
    for(int door=0;door<4;++door) {
        if(gCopCarDoorAnim_AnimLength[door]!=0.0f) {
            gCopCarDoorAnim_CurrentTime[door]+=step;
            if(gCopCarDoorAnim_CurrentTime[door]<=0.0f)
                NISCopCarDoorOpenAmount[door]=gCopCarDoorAnim_StartPos[door];
            else if(gCopCarDoorAnim_CurrentTime[door]<gCopCarDoorAnim_AnimLength[door])
                NISCopCarDoorOpenAmount[door]=(gCopCarDoorAnim_CurrentTime[door]/gCopCarDoorAnim_AnimLength[door])*gCopCarDoorAnim_Delta[door]+gCopCarDoorAnim_StartPos[door];
            else {
                gCopCarDoorAnim_AnimLength[door]=0.0f;
                NISCopCarDoorOpenAmount[door]=gCopCarDoorAnim_Delta[door]+gCopCarDoorAnim_StartPos[door];
            }
        }
    }
}


void CAnimPlayer::DeleteAnimInstance(int handle)
{
    DestroyAnimScene(handle);
}


void CAnimPlayer::BeginOnlinePause()
{

}


void CAnimPlayer::EndOnlinePause()
{

}

// Own PS2 destructor00014F4B0 only tails to bTNode destruction; PC0044CE78
// list splice and00652B00 deletion have no extra member destruction effects.
CAnimResourceFileProxy::~CAnimResourceFileProxy() {}

// PC uses the array allocator (00652AD0) without a placement delete handler.
inline void* operator new(size_t size,CAnimPlayer*) { return ::operator new[](size); }

// Whole PC00450DC0..00450E2B. Init runs even for a null allocation, matching
// the original, and failed Init does not insert or destroy the new scene.
int CAnimPlayer::CreateAnimScene(CAnimSceneData* data,int camera,int candidateType,int candidateIndex)
{
    CAnimScene* scene=::new(this) CAnimScene(data,camera,candidateType,candidateIndex);
    if (scene->Init()) {
        mInstancedAnimSceneList.AddTail(scene);
        return scene->mHandle;
    }
    return 0;
}

// Whole PC00450700..00450767. Preserve the observed inlined cleanup without
// inventing the unused return contract of the separately declared Purge API.
__declspec(noinline) void CAnimPlayer::DestroyAnimScene(int handle)
{
    CAnimScene* scene=FindAnimScene(handle);
    if (scene) {
        scene->ClearAnimEntities();
        scene->ClearCarAnimationControllers();
        DeleteSpaceNode(scene->mSpaceNode);
        CharacterShadowTexture=0;
        if (scene->mAnimSceneData->GetSceneInfo()->SeeulatorOverlayName[0])
            TheVisibleSectionManager.UnactivateOverlay();
        scene->Remove();
        delete scene;
    }
}
