#include "../../Identifiers/Resources.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../../bware/inc/bMath.hpp"
namespace ICE { void FireEventTag(int key); }
#include "ICEManager.hpp"
#include "ICEReplay.hpp"
float GetGroundElevation(const ICE::Vector3* position);
#include "../../misc/Timer.hpp"
#include "../../animation/AnimDirectory.hpp"


ICEManager TheICEManager;



void ICEManager::Init()
{
    pNisCameras = new ICEGroup[256];
    pFmvCameras = new ICEGroup[10];
    pReplayCameras = new ICEGroup[50];
    pGenericCameras = new ICEGroup[50];
    pShakeGroup = new (__FILE__, __LINE__) ICEShakeGroup;
}


ICEGroup* ICEManager::GetNisCameraGroup(unsigned int scene_hash)
{
    for (int i=0;i<nNisCameras;++i)
        if (scene_hash==pNisCameras[i].GetHandle()) return &pNisCameras[i];
    return 0;
}


ICEGroup* ICEManager::GetFmvCameraGroup(unsigned int scene_hash)
{
    for (int i=0;i<nFmvCameras;++i)
        if (scene_hash==pFmvCameras[i].GetHandle()) return &pFmvCameras[i];
    return 0;
}


ICEGroup* ICEManager::GetReplayCameraGroup(unsigned int category_hash)
{
    for (int i=0;i<nReplayCameras;++i)
        if (category_hash==pReplayCameras[i].GetHandle()) return &pReplayCameras[i];
    return 0;
}


ICEGroup* ICEManager::GetGenericCameraGroup(unsigned int name_hash)
{
    for (int i=0;i<nGenericCameras;++i)
        if (name_hash==pGenericCameras[i].GetHandle()) return &pGenericCameras[i];
    return 0;
}


ICEGroup* ICEManager::GetCurrentGroup()
{
    switch (nContext)
    {
    case eDCE_NIS: {
        int handle=nHandle>0 ? nHandle : 0;
        if (nNisCameras-1<handle) handle=nNisCameras-1;
        if (nHandle!=handle) return 0;
        return &pNisCameras[nHandle];
    }
    case eDCE_FMV: {
        int handle=nHandle>0 ? nHandle : 0;
        if (nFmvCameras-1<handle) handle=nFmvCameras-1;
        if (nHandle!=handle) return 0;
        return &pFmvCameras[nHandle];
    }
    case eDCE_REPLAY: {
        int handle=nHandle>0 ? nHandle : 0;
        if (nReplayCameras-1<handle) handle=nReplayCameras-1;
        if (nHandle!=handle) return 0;
        return &pReplayCameras[nHandle];
    }
    case eDCE_GENERIC: {
        int handle=nHandle>0 ? nHandle : 0;
        if (nGenericCameras-1<handle) handle=nGenericCameras-1;
        if (nHandle!=handle) return 0;
        return &pGenericCameras[nHandle];
    }
    default: return 0;
    }
}


int ICEManager::GetCameraIndex(float f_param,ICETrack* track)
{
    if (!track) return 0;
    return track->GetKeyNumber(f_param);
}


float ICEManager::GetParameter(int i,ICETrack* track)
{
    if (!track) return 0.0f;
    return track->GetParameter(i);
}


float ICEManager::GetIntervalSize(ICEData* data,ICETrack* track)
{
    const int key=track ? track->GetKeyNumber(data) : 0;
    return GetParameter(key+1,track)-GetParameter(key,track);
}


float ICEManager::GetIntervalSize(int i)
{
    return 0.0f;
}


ICEData* ICEManager::GetNeighbour(ICEData* data,int key,ICETrack* track)
{
    if (!track) return 0;
    return track->GetKey(track->GetKeyNumber(data)+(key ? 1 : -1));
}


int ICEManager::GetNumGroups()
{
    switch (nContext)
    {
    case eDCE_NIS: return nNisCameras;
    case eDCE_FMV: return nFmvCameras;
    case eDCE_REPLAY: return nReplayCameras;
    case eDCE_GENERIC: return nGenericCameras;
    default: return 0;
    }
}


int ICEManager::GetNumTracks()
{
    ICEGroup* group=GetCurrentGroup();
    return group ? group->GetNumTracks() : 0;
}


void ICEManager::Update()
{

}


void ICEManager::Render(eView* p_view)
{

}


bool ICEManager::RefreshCameraSplines()
{
    return false;
}


int ICEManager::GetNumSceneCameraTrack(unsigned int scene_hash)
{
    int availableTracks = 0;
    ICEGroup* group = GetNisCameraGroup(scene_hash);
    if (group)
        availableTracks = group->GetNumTracks();
    return availableTracks;
}


float ICEManager::GetTimerSeconds()
{
    return bUseRealTime ? RealTimer.GetSeconds() : WorldTimer.GetSeconds();
}


int ICEManager::GetNumGroupsWithData(ICEContext context)
{
    ICEGroup* groups; int count;
    switch (context)
    {
    case eDCE_NIS: groups=pNisCameras; count=nNisCameras; break;
    case eDCE_FMV: groups=pFmvCameras; count=nFmvCameras; break;
    case eDCE_REPLAY: groups=pReplayCameras; count=nReplayCameras; break;
    case eDCE_GENERIC: groups=pGenericCameras; count=nGenericCameras; break;
    default: return 0;
    }
    int result=0;
    for (int i=0;i<count;++i) if (groups[i].GetNumTracks()!=0) ++result;
    return result;
}


ICEGroup* ICEManager::GetCameraGroup(ICEContext context,unsigned int handle)
{
    ICEGroup* groups=0; int count=0;
    switch (context)
    {
    case eDCE_NIS: groups=pNisCameras; count=nNisCameras; break;
    case eDCE_FMV: groups=pFmvCameras; count=nFmvCameras; break;
    case eDCE_REPLAY: groups=pReplayCameras; count=nReplayCameras; break;
    case eDCE_GENERIC: groups=pGenericCameras; count=nGenericCameras; break;
    default: break;
    }
    for (int i=0;i<count;++i) if (groups[i].GetHandle()==handle) return &groups[i];
    return 0;
}


ICEGroup* ICEManager::AddCameraGroup(ICEContext context,unsigned int handle)
{
    ICEGroup* group=GetCameraGroup(context,handle);
    if (group) return group;
    switch (context)
    {
    case eDCE_NIS: if (nNisCameras<256) group=&pNisCameras[nNisCameras++]; break;
    case eDCE_FMV: if (nFmvCameras<10) group=&pFmvCameras[nFmvCameras++]; break;
    case eDCE_REPLAY: if (nReplayCameras<50) group=&pReplayCameras[nReplayCameras++]; break;
    case eDCE_GENERIC: if (nGenericCameras<50) group=&pGenericCameras[nGenericCameras++]; break;
    default: break;
    }
    if (group) { group->SetContext(context); group->SetHandle(handle); }
    return group;
}


ICEManager::ICEManager()
{
    nState=0; nTrack=0; nHandle=0; nOption=0; nContext=eDCE_GENERIC;
    nSetting=0; fAnimElevation=0.0f; nSceneHash=0;
    fParameterStart=0.0f; fParameterLength=0.0f; fParameterLengthBackup=0.0f;
    nExitConfirmOption=0; nDeleteConfirmOption=0; nCopyMode=0;
    nNisCameras=0; nFmvCameras=0; nReplayCameras=0; nGenericCameras=0;
    pNisCameras=0; pFmvCameras=0; pReplayCameras=0;
    pGenericCameras=0; pShakeGroup=0;
    nPlayGenericGroupHash=bStringHash(""); nPlayGenericTrackName[0]='\0';
    pPlaybackTrack=0; ICEReplay::ClearRecentlyUsed();
    bSmoothExit=false; bUseRealTime=false; nMarkerIndex=-1;
}


__declspec(noinline) float ICEManager::GetAnimElevationFixup(ICE::Vector3* position)
{
    const float ground=GetGroundElevation(position);
    return ground>0.0f ? ground-fAnimElevation : 0.0f;
}

#include "ICEMath.hpp"
#include "../../../bware/inc/bChunk.hpp"
#include "../../world/WCollisionMgr.h"
#include "../../misc/GameFlow.hpp"
namespace ICE {
    unsigned int GetSceneCount();
    unsigned int GetSceneHash(unsigned int slot);
    void GetNameOfSceneHash(unsigned int hash,char* name);
}

#pragma data_seg(push, ".data$ICG")
static const char* GenericCategoryNames[2]={"Cinematics","Debug"};
#pragma data_seg(pop)

float GetGroundElevation(const ICE::Vector3* position)
{
    float elevation=0.0f;
    if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING) {
        struct GroundPoint { UMath::Vector3 position; float w; };
        __declspec(align(16)) GroundPoint sample;
        UMath::Vector3& point=sample.position;
        point.x=-position->y;
        point.y=static_cast<float>(static_cast<float>(position->z)+4.0f);
        sample.w=0.0f;
        point.z=position->x;
        WCollisionMgr collision(0,3);
        if (!collision.GetWorldHeightAtPointRigorous(point,elevation,0)) return position->z;
    }
    return elevation;
}

void ICEManager::LoadCameraSet(bChunk* set_chunk)
{
    const unsigned int id=set_chunk->ID;
    ICEContext context=eDCE_NOCONTEXT;
    switch (id) {
    case WORLD_CHUNK_CINEMATIC_CAMERA_SET: context=eDCE_NIS; break;
    case WORLD_CHUNK_MOVIE_CAMERA_SET: context=eDCE_FMV; break;
    case WORLD_CHUNK_REPLAY_CAMERA_SET: context=eDCE_REPLAY; break;
    case WORLD_CHUNK_GENERIC_CAMERA_SET: context=eDCE_GENERIC; break;
    }
    bChunk* chunk=reinterpret_cast<bChunk*>(set_chunk+1);
    while (reinterpret_cast<char*>(chunk)!=reinterpret_cast<char*>(set_chunk+1)+set_chunk->Size) {
        ICEGroup* group=AddCameraGroup(context,*reinterpret_cast<const unsigned int*>(chunk+1));
        if (group) {
            const int num_tracks=*reinterpret_cast<const int*>(reinterpret_cast<const char*>(chunk)+12);
            ICETrack* track=reinterpret_cast<ICETrack*>(reinterpret_cast<char*>(chunk)+16);
            for (int i=0;i<num_tracks;++i) {
                group->AddTrack(track);
                track=reinterpret_cast<ICETrack*>(reinterpret_cast<char*>(track)+track->MemoryImageSize());
            }
        }
        chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size);
    }
}

void ICEManager::LoadCameraShakes(bChunk* set_chunk)
{
    int* data=reinterpret_cast<int*>(set_chunk+1);
    ICEShakeGroup* group=pShakeGroup;
    if (group) {
        const int num_tracks=*data;
        ICEShakeTrack* track=reinterpret_cast<ICEShakeTrack*>(data+1);
        for (int i=0;i<num_tracks;++i) {
            group->AddTrack(track);
            track=reinterpret_cast<ICEShakeTrack*>(reinterpret_cast<char*>(track)+track->MemoryImageSize());
        }
    }
}

void ICEManager::UnloadCameraSet(bChunk* set_chunk)
{
    const unsigned int id=set_chunk->ID;
    ICEContext context=eDCE_NOCONTEXT;
    switch (id) {
    case WORLD_CHUNK_CINEMATIC_CAMERA_SET: context=eDCE_NIS; break;
    case WORLD_CHUNK_MOVIE_CAMERA_SET: context=eDCE_FMV; break;
    case WORLD_CHUNK_REPLAY_CAMERA_SET: context=eDCE_REPLAY; break;
    case WORLD_CHUNK_GENERIC_CAMERA_SET: context=eDCE_GENERIC; break;
    }
    bChunk* chunk=reinterpret_cast<bChunk*>(set_chunk+1);
    while (reinterpret_cast<char*>(chunk)!=reinterpret_cast<char*>(set_chunk+1)+set_chunk->Size) {
        ICEGroup* group=GetCameraGroup(context,*reinterpret_cast<const unsigned int*>(chunk+1));
        if (group) group->FlushTracks();
        chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size);
    }
    int num_groups=0;
    ICEGroup* groups=0;
    switch (context) {
    case eDCE_NIS: num_groups=nNisCameras; groups=pNisCameras; break;
    case eDCE_FMV: num_groups=nFmvCameras; groups=pFmvCameras; break;
    case eDCE_REPLAY: num_groups=nReplayCameras; groups=pReplayCameras; break;
    case eDCE_GENERIC: num_groups=nGenericCameras; groups=pGenericCameras; break;
    default: break;
    }
    for (int i=0;i<num_groups;++i) groups[i].FlushAllocatedTracks();
}

void ICEManager::UnloadCameraShakes(bChunk* set_chunk)
{
    ICEShakeGroup* group=pShakeGroup;
    group->FlushTracks();
    group->FlushAllocatedTracks();
}

int LoaderICECameras(bChunk* pChunk)
{
    if (pChunk->ID!=WORLD_CHUNK_CAMERA_SHAKES) {
        if (pChunk->ID>WORLD_CHUNK_CAMERA_SET_LOWER_BOUND && pChunk->ID<=WORLD_CHUNK_GENERIC_CAMERA_SET) { TheICEManager.LoadCameraSet(pChunk); return 1; }
        return 0;
    }
    TheICEManager.LoadCameraShakes(pChunk);
    return 1;
}
int UnloaderICECameras(bChunk* pChunk)
{
    if (pChunk->ID!=WORLD_CHUNK_CAMERA_SHAKES) {
        if (pChunk->ID>WORLD_CHUNK_CAMERA_SET_LOWER_BOUND && pChunk->ID<=WORLD_CHUNK_GENERIC_CAMERA_SET) { TheICEManager.UnloadCameraSet(pChunk); return 1; }
        return 0;
    }
    TheICEManager.UnloadCameraShakes(pChunk);
    return 1;
}

void ICEManager::Resolve()
{
    const unsigned int num_scenes=ICE::GetSceneCount();
    for (unsigned int scene=0;scene<num_scenes;++scene) {
        const unsigned int scene_hash=ICE::GetSceneHash(scene);
        char scene_name[16];
        ICE::GetNameOfSceneHash(scene_hash,scene_name);
        if (bStrNICmp(scene_name,"FMV",3)!=0 && bStrNICmp(scene_name,"replay",6)!=0 && bStrNICmp(scene_name,"clip",4)!=0) {
            if (!GetNisCameraGroup(scene_hash) && nNisCameras<256) {
                pNisCameras[nNisCameras].SetContext(eDCE_NIS);
                pNisCameras[nNisCameras].SetHandle(scene_hash);
                ++nNisCameras;
            }
        }
    }
    for (unsigned int fmv=0;fmv<num_scenes;++fmv) {
        const unsigned int scene_hash=ICE::GetSceneHash(fmv);
        char scene_name[16];
        ICE::GetNameOfSceneHash(scene_hash,scene_name);
        if (bStrNICmp(scene_name,"FMV",3)==0) {
            if (!GetFmvCameraGroup(scene_hash) && nFmvCameras<10) {
                pFmvCameras[nFmvCameras].SetContext(eDCE_FMV);
                pFmvCameras[nFmvCameras].SetHandle(scene_hash);
                ++nFmvCameras;
            }
        }
    }
    const int num_categories=ICE::GetReplayCategoryNumElements();
    for (int category=0;category<num_categories;++category) {
        const unsigned int category_hash=ICE::GetReplayCategoryHash(category);
        if (!GetReplayCameraGroup(category_hash) && nReplayCameras<50) {
            pReplayCameras[nReplayCameras].SetContext(eDCE_REPLAY);
            pReplayCameras[nReplayCameras].SetHandle(category_hash);
            ++nReplayCameras;
        }
    }
    for (int name=0;name<2;++name) {
        const unsigned int name_hash=bStringHash(GenericCategoryNames[name]);
        if (!GetGenericCameraGroup(name_hash) && nGenericCameras<50) {
            pGenericCameras[nGenericCameras].SetContext(eDCE_GENERIC);
            pGenericCameras[nGenericCameras].SetHandle(name_hash);
            ++nGenericCameras;
        }
    }
}

#include "../../animation/AnimScene.hpp"
#include "../../Interfaces/simactivities/INIS.h"
namespace ICE { ICEScene* FindAnimScene(); }


void ICEManager::SetupAnimElevation()
{
    fAnimElevation=0.0f;
    INIS* const nis=INIS::Get();
    ICEScene* const scene=nis ? nis->GetScene() : 0;
    if (scene && scene->IsCameraFixingElevation())
        fAnimElevation=GetGroundElevation(reinterpret_cast<const ICE::Vector3*>(&scene->GetSceneTransformMatrix().v3));
}


void ICEManager::FixAnimElevation(ICE::Vector3* position)
{
    INIS* const nis=INIS::Get();
    ICEScene* const scene=nis ? nis->GetScene() : 0;
    if (scene && scene->IsCameraFixingElevation()) {
        __declspec(align(16)) ICE::Vector3 world_position;
        ICE::MulMatrix(&world_position,reinterpret_cast<const ICE::Matrix4*>(&scene->GetSceneTransformMatrix()),position);
        if (nState<=0)
            fAnimElevation=GetGroundElevation(reinterpret_cast<const ICE::Vector3*>(&scene->GetSceneTransformMatrix().v3));
        position->z=static_cast<float>(static_cast<float>(GetAnimElevationFixup(&world_position))+position->z);
    }
    return;
}


float ICEManager::GetParameter()
{
    float parameter=0.0f;
    INIS* const nis=INIS::Get();
    ICEScene* const scene=nis ? nis->GetScene() : 0;
    if (scene && fParameterLength>0.0f)
        parameter=(scene->GetTimeElapsed()-fParameterStart)/fParameterLength;
    return parameter;
}


unsigned int ICEManager::GetRelativeShakeType(unsigned int shake_type,int inc)
{
    if (shake_type==0) --inc;
    ICEShakeGroup* group=pShakeGroup;
    if (!group) return 0;
    const int num_tracks=group->GetNumTracks();
    for (int i=0;i<num_tracks;++i) {
        ICEShakeTrack* track=group->GetTrack(i);
        if (!track) continue;
        const unsigned int new_shake_type=bStringHash(track->GetName());
        if (new_shake_type!=shake_type && shake_type!=0) continue;
        int index=i+inc;
        const int count=group->GetNumTracks()+1;
        if (count>0) {
            while (index<0) index+=count;
            index-=index/count*count;
        } else index=0;
        track=group->GetTrack(index);
        return track?bStringHash(track->GetName()):0;
    }
    return 0;
}


char* ICEManager::GetShakeTypeName(unsigned int shake_type)
{
    if (shake_type==0) return const_cast<char*>("<NONE>");
    ICEShakeGroup* group=pShakeGroup;
    if (group) {
        const int num_tracks=group->GetNumTracks();
        for (int i=0;i<num_tracks;++i) {
            ICEShakeTrack* track=group->GetTrack(i);
            if (track && bStringHash(track->GetName())==shake_type) return track->GetName();
        }
    }
    return const_cast<char*>("<BAD>");
}


ICEShakeTrack* ICEManager::GetShakeTrack(unsigned int shake_type)
{
    if (shake_type==0) return 0;
    ICEShakeGroup* group=pShakeGroup;
    if (group) {
        const int num_tracks=group->GetNumTracks();
        for (int i=0;i<num_tracks;++i) {
            ICEShakeTrack* track=group->GetTrack(i);
            if (track && bStringHash(track->GetName())==shake_type) return track;
        }
    }
    return 0;
}


ICETrack* ICEManager::GetCurrentTrack()
{
    ICEGroup* group=GetCurrentGroup();
    return group?group->GetTrack(nTrack):0;
}

#include "ICEMover.hpp"
#include "../../ecstasy/Ecstasy.hpp"


ICEAnchor* GetICEAnchor()
{
    CameraMover* m=eGetView(EVIEW_PLAYER1,false)->GetCameraMover();
    return m && m->GetType()==CM_ICE ? static_cast<ICEMover*>(m)->GetICEAnchor() : 0;
}

ICEData* ICEManager::GetCameraData(ICETrack** p_track,float* p_start,float* p_end)
{
    if(p_track) *p_track=pPlaybackTrack;
    return pPlaybackTrack ? pPlaybackTrack->GetCameraData(p_start,p_end,0) : 0;
}

ICEData* ICEManager::GetCameraData(unsigned int scene_hash,int camTrack)
{
    ICEGroup* group=GetNisCameraGroup(scene_hash);
    if(!group) return 0;
    char name[16];
    bSPrintf(name,"Track %d",camTrack);
    pPlaybackTrack=group->GetTrack(name);
    ICETrack* const track=pPlaybackTrack;
    if(!track) return 0;
    const float parameter=track->GetParameter();
    if (!ICETrack::IsParameterInRange(parameter)) return 0;
    const int key=track->GetKeyNumber(parameter);
    return track->GetKey(key);
}

void ICECompleteEventTags()
{
    ICETrack* p_track;
    float fParameter0,fParameter1;
    TheICEManager.GetCameraData(&p_track,&fParameter0,&fParameter1);
    int key=0;
    if(p_track) {
        key=TheICEManager.GetCameraIndex(static_cast<float>((static_cast<float>(fParameter0)+fParameter1)*0.5f),p_track);
    }
    ++key;
    if(p_track) {
        const int keyCount=p_track->GetNumKeys();
        for(;key<keyCount;++key) ICE::FireEventTag(key);
    }
}

#pragma data_seg(".data$115")
bool NISMotionBlurEnabled=true;
#pragma data_seg()

#pragma data_seg(push, ".data$ICG")
bool bUseOldDutch=true;
#pragma data_seg(pop)

ICETrack* ICEManager::ChooseGenericCamera()
{
    ICETrack* track=0;
    ICEGroup* group=GetGenericCameraGroup(nPlayGenericGroupHash);
    if (group) {
        track=group->GetTrack(nPlayGenericTrackName);
        if (track) track->SetStart(GetTimerSeconds());
    }
    return track;
}

void ICEManager::ChooseReplayCamera()
{
    if(pPlaybackTrack && !((GetTimerSeconds()-pPlaybackTrack->GetStart())/pPlaybackTrack->GetLength()>=1.0f)) return;
    ICETrack* track=ICEReplay::ChooseGoodCamera(GetICEAnchor(),pReplayCameras,nReplayCameras);
    if(track) { pPlaybackTrack=track;pPlaybackTrack->SetStart(GetTimerSeconds()); }
}

bool ICEManager::ChooseCameraPlaybackTrack()
{
    pPlaybackTrack=0;
    bUseOldDutch=false;
    ICEScene* scene=ICE::FindAnimScene();
    if(scene) {
        const unsigned int sceneHash=scene->GetSceneHash();
        ICEGroup* group=GetNisCameraGroup(sceneHash);
        if(!group) return false;
        char trackName[14];
        bSPrintf(trackName,"Track %d",scene->GetCameraTrackNumber());
        pPlaybackTrack=group->GetTrack(trackName);
        if(!pPlaybackTrack && TheAnimDirectory) {
            char sceneName[16];
            sceneName[0]='\0';
            TheAnimDirectory->GetNameOfSceneHash(sceneHash,sceneName);
        }
        bUseOldDutch=true;
    }
    else {
        pPlaybackTrack=ChooseGenericCamera();
        if(!pPlaybackTrack) {
            pPlaybackTrack=ICEReplay::ChooseGoodCamera(GetICEAnchor(),pReplayCameras,nReplayCameras);
            if(pPlaybackTrack) pPlaybackTrack->SetStart(GetTimerSeconds());
        }
    }
    return pPlaybackTrack!=0;
}

void ICEManager::GetSlope(ICE::Vector3* eye,ICE::Vector3* look,float* dutch,float* lens,
    ICEData* p_camera,int direction,ICETrack* p_track)
{
    __declspec(align(16)) ICE::Vector3 eyeResult,lookResult;
    float dutchResult=0.0f,lensResult=0.0f;
    if(p_camera->nType) {
        ICEData* neighbour=GetNeighbour(p_camera,direction,p_track);
        struct Delta { ICE::Vector3 eye,look;float dutch,lens; };
        struct KeyDifference { static Delta get(ICEData* camera) {
            Delta result;
            __declspec(align(16)) ICE::Vector3 first,second;
            camera->GetEye(0,&first);camera->GetEye(1,&second);
            result.eye.x=second.x-first.x;result.eye.y=second.y-first.y;result.eye.z=second.z-first.z;
            camera->GetLook(0,&first);camera->GetLook(1,&second);
            result.look.x=second.x-first.x;result.look.y=second.y-first.y;result.look.z=second.z-first.z;
            result.dutch=camera->fDutch[1]-camera->fDutch[0];
            result.lens=camera->fLens[1]-camera->fLens[0];
            return result;
        } };
        if(neighbour && neighbour->nType && ICE::KeysShared(p_camera,direction,neighbour,direction^1)) {
            const Delta adjacent=KeyDifference::get(neighbour);
            const Delta current=KeyDifference::get(p_camera);
            const float currentInterval=GetIntervalSize(p_camera,p_track);
            const float neighbourInterval=GetIntervalSize(neighbour,p_track);
            float neighbourWeight=static_cast<float>(currentInterval)/(neighbourInterval+currentInterval);
            const float currentWeight=1.0f-neighbourWeight;
            if(neighbourInterval>1.0e-06) neighbourWeight=neighbourWeight/neighbourInterval*currentInterval;
            const float a=static_cast<float>(p_camera->fTangentLength[direction]*neighbourWeight);
            const float b=static_cast<float>(p_camera->fTangentLength[direction]*currentWeight);
            eyeResult.x=adjacent.eye.x*a;eyeResult.y=adjacent.eye.y*a;eyeResult.z=adjacent.eye.z*a;
            PcScaleAddVector3(reinterpret_cast<bVector3*>(&eyeResult),
                reinterpret_cast<const bVector3*>(&eyeResult),
                reinterpret_cast<const bVector3*>(&current.eye),b);
            lookResult.x=adjacent.look.x*a;lookResult.y=adjacent.look.y*a;lookResult.z=adjacent.look.z*a;
            PcScaleAddVector3(reinterpret_cast<bVector3*>(&lookResult),
                reinterpret_cast<const bVector3*>(&lookResult),
                reinterpret_cast<const bVector3*>(&current.look),b);
            dutchResult=b*current.dutch+a*adjacent.dutch;
            lensResult=b*current.lens+a*adjacent.lens;
        }
        else {
            __declspec(align(16)) ICE::Vector3 firstEye,secondEye,firstLook,secondLook;
            p_camera->GetEye(0,&firstEye);
            p_camera->GetEye(1,&secondEye);
            p_camera->GetLook(0,&firstLook);
            p_camera->GetLook(1,&secondLook);
            eyeResult.z=secondEye.z-firstEye.z;
            lookResult.x=secondLook.x-firstLook.x;
            lookResult.y=secondLook.y-firstLook.y;
            lookResult.z=secondLook.z-firstLook.z;
            const float tangent=p_camera->fTangentLength[direction];
            eyeResult.x=(secondEye.x-firstEye.x)*tangent;
            eyeResult.y=(secondEye.y-firstEye.y)*tangent;
            eyeResult.z*=tangent;
            lookResult.x*=tangent;
            lookResult.y*=tangent;
            lookResult.z*=tangent;
            dutchResult=(p_camera->fDutch[1]-p_camera->fDutch[0])*tangent;
            lensResult=(p_camera->fLens[1]-p_camera->fLens[0])*tangent;
        }
    }
    *eye=eyeResult;*look=lookResult;*dutch=dutchResult;*lens=lensResult;
}

ICEManager::~ICEManager()
{
    delete[] pNisCameras;
    delete[] pFmvCameras;
    delete[] pReplayCameras;
    delete[] pGenericCameras;
    delete pShakeGroup;
}

#include "../../Interfaces/simentities/IPlayer.h"
#include "../../Interfaces/simables/ISimable.h"
#include "../../Interfaces/simables/IRigidBody.h"

static void GetPlayerCameraTransform(bMatrix4& matrix)
{
    PcIdentityMatrix4(&matrix);
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (!player) return;
    IRigidBody* body = player->GetSimable()->GetRigidBody();
    if (!body) return;

    UMath::Matrix4 transform;
    body->GetMatrix4(transform);
    const bMatrix4 source = {
        {transform.v0.x,transform.v0.y,transform.v0.z,transform.v0.w},
        {transform.v1.x,transform.v1.y,transform.v1.z,transform.v1.w},
        {transform.v2.x,transform.v2.y,transform.v2.z,transform.v2.w},
        {transform.v3.x,transform.v3.y,transform.v3.z,transform.v3.w}
    };
    bConvertFromBond(matrix,source);
    const UMath::Vector3& position = body->GetPosition();
    matrix.v3.x = position.z;
    matrix.v3.y = -position.x;
    matrix.v3.z = position.y;
}

static void TransformSceneCameraPoint(bVector3& point, unsigned char space,
                                      const bMatrix4& player, const ICE::Matrix4* scene)
{
    switch (space)
    {
    case 0:
        eMulVector(&point,&player,&point);
        break;
    case 2:
        point.x += player.v3.x;
        point.y += player.v3.y;
        point.z += player.v3.z;
        break;
    case 3:
        eMulVector(&point,reinterpret_cast<const bMatrix4*>(scene),&point);
        break;
    }
}

int ICEManager::ChooseGoodSceneCameraTrackIndex(unsigned int scene_hash, const ICE::Matrix4* scene_origin)
{
    __declspec(align(16)) bMatrix4 player;
    GetPlayerCameraTransform(player);
    int selected = 0;
    for (int groupIndex = 0; groupIndex < nNisCameras; ++groupIndex)
    {
        ICEGroup& group = pNisCameras[groupIndex];
        if (group.GetHandle() != scene_hash) continue;
        const int tracks = group.GetNumTracks();
        if (tracks < 2) return 0;
        float best = -1.0f;
        for (int index = 0; index < tracks; ++index)
        {
            ICETrack* track = group.GetTrack(index);
            if (track->GetNumKeys() <= 0) continue;
            ICEData* first = track->GetKey(0);
            const int end = first->bSmooth ? 1 : 0;
            ICEData& key = first[end];
            ICE::Vector3 eye, look;
            key.GetEye(end,&eye);
            bVector3 cameraEye(eye.x, eye.y, eye.z, 0.0f);
            TransformSceneCameraPoint(cameraEye,key.nSpaceEye,player,scene_origin);
            key.GetLook(end,&look);
            bVector3 cameraLook(look.x, look.y, look.z, 0.0f);
            TransformSceneCameraPoint(cameraLook,key.nSpaceLook,player,scene_origin);
            bVector3 direction(cameraEye.x-cameraLook.x, cameraEye.y-cameraLook.y, 0.0f, 0.0f);
            PcNormalizeVector3(&direction,&direction);
            const float score = direction.y * player.v0.y + direction.x * player.v0.x
                              + direction.z * player.v0.z;
            if (score > best)
            {
                best = score;
                selected = index;
            }
        }
    }
    return selected;
}
