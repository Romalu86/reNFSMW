#include "../../Main/Event.h"
#include "../SimActivity.h"
#include "../../../libs/support/utility/UStandard.h"
#include <new>
#include <cstdint>
#include "../Simulation.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../interfaces/simactivities/IVehicleCache.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../Main/EventSequencer.h"
#include "../../animation/AnimPlayer.hpp"
#include "../../Camera/ICE/ICEManager.hpp"
#include "../../Camera/ICE/ICEMath.hpp"
#include "../../eaxsound/EAXSound.hpp"
#include "../../eaxsound/SFXCTL/SFXCTL_NISReving.hpp"
#include "../../input/ISteeringWheel.h"
#include "../../Input/ActionQueue.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../world/OnlineManager.hpp"
#include "../../interfaces/simmodels/IModel.h"
#include "../../../bware/inc/bware.hpp"
#include "../../../libs/support/utility/FastMem.h"

#include "../../Misc/Timer.hpp"
#include "../../World/TrackStreamer.hpp"
#include "../../World/VisualTreatment.h"
#include "../../Input/IFeedBack.h"
#include "../../EAXSound/Stream/SpeechManager.hpp"
#include "../../speech/SoundAI.h"
#include "../../speech/EAXCharacter.h"
#include "../../Main/EventDynamicData.h"
#include "../../Generated/Events/EPlayRaceMovie.h"

// In this translation unit PC reads the simulation clock and user mode directly.
namespace Sim { namespace Internal {
    extern "C" float mTime;
    extern eUserMode mUserMode;
} }
class MNotifyMovieFinished;
// Exact original declarations; no absent AnimLocator.hpp path is created.
class CAnimLocator {
public:
    static void SetAnimOriginPosition(const bVector3&,unsigned short);
    static bool GetAnimOriginPosition(bVector3*,unsigned short*,bool);
    static bool GetInitialAnimMatricies(bMatrix4*,bMatrix4*,bool);
};
class NISCar {
public:
    NISCar(UCrc32,IVehicle*); ~NISCar();
    static void* operator new(std::size_t);
    static void operator delete(void*,std::size_t);
    IVehicle* mIVehiclePtr;
    UCrc32 mChannelName;
};
// Original mVehicleTable is restored from FDR27 type31407 and its PC consumers.
// PC field contracts are retained by the constructor and INIS-adjusted consumers.
class NISActivity : public Sim::Activity, public INIS,
                    public EventSequencer::IContext, public IVehicleCache {
public:
    const char* PcGetVehicleCacheName() const ;
    enum NISACTIVITY_STATE;
    NISActivity(); virtual ~NISActivity();
    static Sim::IActivity* Construct(Sim::Param);
    virtual void Load(CAnimChooser::eType,const char*,int,bool);
    virtual void AddCar(UCrc32,IVehicle*);
    virtual IVehicle* GetCar(UCrc32);
    virtual void StartLocation(const UMath::Vector3&,float);
    virtual void StartLocationInRenderCoords(const bVector3&,unsigned short);
    virtual const UMath::Vector3* GetStartLocation();
    virtual const UMath::Vector3* GetStartCameraLocation();
    virtual CAnimChooser::eType GetType();
    virtual void SetPreMovie(const char*);
    virtual void SetPostMovie(const char*);
    virtual void ResetEvents(float);
    virtual void StartEvents();
    virtual void FireEventTag(const char*);
    virtual void ServiceLoads();
    virtual ICEScene* GetScene() const;
    virtual CAnimScene* GetAnimScene() const;
    virtual bool IsLoaded() const;
    virtual bool IsPlaying() const;
    virtual bool InMovie() const;
    virtual void StartPlayingNow();
    virtual void Pause();
    virtual void UnPause();
    virtual void Release();
    virtual bool SetDynamicData(const EventSequencer::System*,EventDynamicData*);
    virtual eVehicleCacheResult OnQueryVehicleCache(const IVehicle*,const IVehicleCache*) const;
    virtual void OnRemovedVehicleCache(IVehicle*);
    virtual bool OnTask(HSIMTASK,float);
    virtual void OnDetached(IAttachable*);
    virtual bool SkipOverNIS();
    virtual bool IsWorldMomement() const;
    static void NISStreamTimeCallback(unsigned int,int);
private:
    void OnMovieComplete(const MNotifyMovieFinished&);
    void Unload(); void Reload(); void RemoveCar(IVehicle*);
    bool GetNISStartLocation(UMath::Vector3&);
    void UpdatePreloading(); void UpdateLoading(); void Play();
    void UpdatePlaying(float); void PrepareVehicles(int);
    bool IsAudioStreamQueued(); bool IsCarListLoaded();
    void DebugDumpNISLoadingStatus(); void JoyHandle(IPlayer*);
    HSIMTASK mUpdate;
    float mNISElapsedTime;
    ActionQueue mActionQ;
    NISACTIVITY_STATE mState;
    Hermes::HHANDLER mMsgMovieComplete;
    CAnimChooser::eType mNISType;
    __declspec(align(16)) bVector3 mNISPosition;
    float mNISDirection;
    char mPreMovie[64],mPostMovie[64];
    unsigned int mSceneHash;
    UCrc32 mSequencerID;
    CAnimScene* mAnimScene;
    int mAnimHandle;
    int mCameraTrackNumber;
    float mDefault_MaxTicksPerTimestep;
    mutable UTL::Std::map<UCrc32,NISCar*> mVehicleTable;
    EventSequencer::IEngine* mSequencer;
    UMath::Vector3 mStartLocation,mStartCameraLocation;
    bool mStartPlayingNow,mRunningThroughICE;
    int mLoadAttemptCount,mSuspensionSettle;
    CAnimMomentScene* mMomentScene;
    bool mUsingFEngOverlay,mCareerNIS,mDDayNIS,mDDayNISSkipped;
    bool mRequiresSkipPermission;
    char mSkippedSceneName[16];
    bool mSkipRecorded;
    float mSkipDeadline;
    int mIsPrecipitationEnable;
    bool mPause;
    float loadStartTime;
    static int mElapsedmsAudioTime;
};
int NISActivity::mElapsedmsAudioTime=-1;
extern bool Tweak_FullSpeedMode;


NISCar::NISCar(UCrc32 channel , IVehicle* vehicle) : mIVehiclePtr(vehicle), mChannelName() {}


NISCar::~NISCar() { if (mIVehiclePtr) mIVehiclePtr=0; }


void* NISCar::operator new(std::size_t size) { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }


void NISCar::operator delete(void* memory, std::size_t size) { if (memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }


unsigned int CAnimMomentScene::GetSceneHash() { return mSceneHash; }


int CAnimMomentScene::GetCameraTrackNumber() { return mCamera_track_number; }


bool CAnimMomentScene::IsControllingCamera() { return true; }


bool CAnimMomentScene::IsCameraFixingElevation() { return false; }


void CAnimMomentScene::SetTime(float time ) {  }


bool CAnimMomentScene::Pause() { return true; }


bool CAnimMomentScene::UnPause() { return true; }


bool CAnimMomentScene::IsPlaying() { return true; }


float CAnimMomentScene::GetTimeStart() { return 0.0f; }


float CAnimMomentScene::GetTimeTotalLength() { return mTotalTime; }


float CAnimMomentScene::GetTimeElapsed() { return mTimeElapsed; }


const bMatrix4& CAnimMomentScene::GetSceneRotationMatrix() { return mSceneRotationMatrix; }


const bMatrix4& CAnimMomentScene::GetSceneTransformMatrix() { return mSceneTransformMatrix; }


CAnimMomentScene::~CAnimMomentScene() {}


void CAnimMomentScene::Update(float step) { mTimeElapsed+=step; }


bool CAnimMomentScene::IsFinished() { return mTimeElapsed>=mTotalTime; }


ICEScene* NISActivity::GetScene() const
{
    return mMomentScene ? static_cast<ICEScene*>(mMomentScene) : GetAnimScene();
}


CAnimScene* NISActivity::GetAnimScene() const
{
    if(!IsLoaded()) return 0;
    if(!mAnimHandle) return 0;
    return TheAnimPlayer.FindAnimScene(mAnimHandle);
}


void NISActivity::OnRemovedVehicleCache(IVehicle* vehicle )
{
    
}


void NISActivity::StartLocation(const UMath::Vector3& position, float direction)
{
    mStartLocation=position;
    bVector3& p=mNISPosition;
    const float y=-position.x, z=position.y, x=position.z;
    p.x=x; p.y=y; p.z=z;
    mNISDirection=direction;
    CAnimLocator::SetAnimOriginPosition(mNISPosition,static_cast<unsigned short>(direction*65536.0f));
}


void NISActivity::StartLocationInRenderCoords(const bVector3& position, unsigned short direction)
{
    const float sy=position.y, sz=position.z;
    mNISPosition.x=position.x; mNISPosition.y=sy; mNISPosition.z=sz;
    const float z=position.z, x=position.x, y=position.y;
    mStartLocation.x=-y; mStartLocation.y=z; mStartLocation.z=x;
    mNISDirection=static_cast<float>(direction)*(1.0f/65536.0f);
    CAnimLocator::SetAnimOriginPosition(position,direction);
}


const UMath::Vector3* NISActivity::GetStartLocation()
{
    return &mStartLocation;
}


const UMath::Vector3* NISActivity::GetStartCameraLocation()
{
    if (mLoadAttemptCount==0)
    {
        UMath::Vector3 position;
        if (GetNISStartLocation(position)) mStartCameraLocation=position;
        else mStartCameraLocation=mStartLocation;
    }
    return &mStartCameraLocation;
}


void NISActivity::SetPreMovie(const char* movieName)
{
    mPreMovie[0]='\0';
    if (movieName && bStrLen(movieName)>0) bSafeStrCpy(mPreMovie,movieName,64);
}


void NISActivity::SetPostMovie(const char* movieName)
{
    mPostMovie[0]='\0';
    if (movieName && bStrLen(movieName)>0) bSafeStrCpy(mPostMovie,movieName,64);
}


bool NISActivity::GetNISStartLocation(UMath::Vector3& position)
{
    if (!mSceneHash) return false;
    ICEData* data=TheICEManager.GetCameraData(mSceneHash,mCameraTrackNumber);
    if (!data) return false;
    const unsigned char space=data->nSpaceEye;
    ICE::Vector3 eye;
    if (space==1) data->GetEye(0,&eye);
    else if (space==3)
    {
        ICE::Vector3 localEye;
        __declspec(align(16)) bMatrix4 rotation,translation,transform;
        data->GetEye(0,&localEye);
        CAnimLocator::GetInitialAnimMatricies(&rotation,&translation,true);
        bMulMatrix(&transform,&translation,&rotation);
        eMulVector(reinterpret_cast<bVector3*>(&eye),&transform,reinterpret_cast<const bVector3*>(&localEye));
    }
    else return false;
    position.x=-eye.y; position.y=eye.z; position.z=eye.x;
    return true;
}


void NISActivity::Unload()
{
    if (mSequencer) { mSequencer->Release(); mSequencer=0; }
    if (mAnimHandle) { TheAnimPlayer.Stop(mAnimHandle,true); mAnimHandle=0; }
    if (mSceneHash) TheAnimPlayer.Unload(mSceneHash);
}


void NISActivity::NISStreamTimeCallback(unsigned int animid , int elapsed)
{
    mElapsedmsAudioTime=elapsed;
}


bool NISActivity::IsAudioStreamQueued()
{
    return g_pEAXSound->IsNISStreamQueued();
}


void NISActivity::StartEvents()
{
    if (mSequencer)
    {
        mSequencer->Reset(Sim::Internal::mTime);
        mSequencer->ProcessStimulus(0xA6A56EA1u,Sim::Internal::mTime,0,EventSequencer::QUEUE_ALLOW);
    }
}


void NISActivity::FireEventTag(const char* tagName)
{
    if (mSequencer) mSequencer->FireEventTag(stringhash32(tagName),0);
}


void NISActivity::Pause()
{
    mPause=true;
}


void NISActivity::UnPause()
{
    mPause=false;
}


void NISActivity::OnMovieComplete(const MNotifyMovieFinished& message )
{
    if (static_cast<int>(mState)==4)
    { mState=static_cast<NISACTIVITY_STATE>(1); UpdatePreloading(); }
    else if (static_cast<int>(mState)==6)
    { mState=static_cast<NISACTIVITY_STATE>(7); Release(); }
}


void NISActivity::ServiceLoads()
{
    switch (static_cast<int>(mState))
    {
        case 1: UpdatePreloading(); break;
        case 2: case 3: UpdateLoading(); break;
        default: break;
    }
}


CAnimChooser::eType NISActivity::GetType()
{
    return mNISType;
}


bool NISActivity::IsLoaded() const
{
    return static_cast<int>(mState)>2;
}


bool NISActivity::IsPlaying() const
{
    return static_cast<int>(mState)==5;
}


bool NISActivity::InMovie() const
{
    return static_cast<int>(mState)==4 || static_cast<int>(mState)==6;
}


void NISActivity::StartPlayingNow()
{
    if (IsLoaded() && !mStartPlayingNow) mStartPlayingNow=true;
}


bool NISActivity::IsWorldMomement() const
{
    return mNISType==CAnimChooser::Moment;
}


bool NISActivity::OnTask(HSIMTASK task, float dT)
{
    if (task==mUpdate) {
        JoyHandle(IPlayer::First(PLAYER_LOCAL));
        switch (static_cast<int>(mState))
        {
            case 3:
                if (mStartPlayingNow && !mPause && mSuspensionSettle>30) Play();
                else { ++mSuspensionSettle; if (mAnimScene) mAnimScene->UpdateTime(0.0f); }
                break;
            case 5: UpdatePlaying(dT); break;
            case 7: Tweak_FullSpeedMode=false; Release(); break;
            default: break;
        }
        return true;
    }
    return false;
}

// Same flag read by IsTempChunk, SplitPermTempChunks and ClobberPermChunks.
extern bool gPcNisPreloadChunkFlag;

// PC 006EF490; named animation/audio boundaries and own NIS scope.
void NISActivity::UpdatePreloading()
{
    if(mSceneHash) {
        const bool arrest=mNISType==CAnimChooser::Arrest;
        if(mNISType==CAnimChooser::Arrest) gPcNisPreloadChunkFlag=false;
        if(TheAnimPlayer.Load(mSceneHash,mCameraTrackNumber,arrest)) {
            g_pEAXSound->QueueNISStream(mSceneHash,mCameraTrackNumber,NISStreamTimeCallback);
            if(g_pNISRevMgr) g_pNISRevMgr->OpenNISRevData(mSceneHash);
            mState=static_cast<NISACTIVITY_STATE>(2);
            return;
        }
    }
    mState=static_cast<NISACTIVITY_STATE>(7);
}

// PC 006EF570; original mActionQ and installed IPlayer dispatch witnesses.
void NISActivity::JoyHandle(IPlayer* player)
{
    const bool wheelConnected=player->GetSteeringDevice() && player->GetSteeringDevice()->IsConnected();
    mActionQ.SetPort(player->GetControllerPort());
    mActionQ.SetConfig(player->GetSettings()->GetControllerAttribs(CA_HUD,wheelConnected),"FEngHud");
    while(!mActionQ.IsEmpty()) {
        ActionRef aRef=mActionQ.GetAction();
        if(!aRef.IsNull() && aRef.ID()==HUDACTION_SKIPNIS && !TheOnlineManager.IsOnlineRace() && INIS::Get())
            INIS::Get()->SkipOverNIS();
        mActionQ.PopAction();
    }
}

// Original named predicate boundary; its private COM-dependent implementation is pending.
bool IsValidModelToNuke(const IModel*);

// PC 006F3560; radius test uses unrounded native coordinate differences.
void NIS_NukeSmackablesWithinRange(const UMath::Vector3& position,float radius)
{
    const float radiusSquared=static_cast<float>(static_cast<float>(radius)*radius);
    for(IModel** iter=IModel::GetList().begin();iter!=IModel::GetList().end();++iter) {
        IModel* model=*iter;
        if(IsValidModelToNuke(model)) {
            UMath::Matrix4 transform;
            model->GetTransform(transform);
            const float deltaZ=static_cast<float>(position.z)-transform.v3.z;
            const float deltaY=static_cast<float>(position.y)-transform.v3.y;
            const float deltaX=static_cast<float>(position.x)-transform.v3.x;
            if((deltaX*deltaX+deltaY*deltaY)+deltaZ*deltaZ<radiusSquared) {
                model->HideModel();
                model->ReleaseModel();
            }
        }
    }
}

#include "../../interfaces/simmodels/ISceneryModel.h"
#include "../../interfaces/simmodels/IPlaceableScenery.h"
#include "../../interfaces/simables/ISimable.h"

bool IsValidModelToNuke(const IModel* model)
{
    if(!model) return false;
    if ((model->PcQueryInterface<ISceneryModel>()) || (model->PcQueryInterface<IPlaceableScenery>())) return true;
    if(model->IsRootModel()) return false;
    IModel* root=model->GetRootModel();
    if(!root) return false;
    if ((PcHasInterface<ISceneryModel>(root)) || (PcHasInterface<IVehicle>(root->GetSimable()))) return true;
    return PcHasInterface<IPlaceableScenery>(root);
}


// Native006FD1F0..006FD1F6; installed IVehicleCache table008B0D60, entry+4.
const char* NISActivity::PcGetVehicleCacheName() const
{
    return "NISActivity";
}


// Native006F5190..006F51EB. Null/null COM identity is also a match.
eVehicleCacheResult NISActivity::OnQueryVehicleCache(const IVehicle* removethis,const IVehicleCache* whosasking) const
{
    (void)whosasking;
    for(UTL::Std::map<UCrc32,NISCar*>::iterator i=mVehicleTable.begin();i!=mVehicleTable.end();++i)
    {
        NISCar* car=i->second;
        if(PcCompareCOMIdentity(car->mIVehiclePtr,removethis)) return VCR_WANT;
    }
    return VCR_DONTCARE;
}

// Native006F70E0..006F711B, INIS table008B0D78 entry+8.
IVehicle* NISActivity::GetCar(UCrc32 channelname)
{
    IVehicle* result=0;
    UTL::Std::map<UCrc32,NISCar*>::iterator iter=mVehicleTable.find(channelname);
    if(iter!=mVehicleTable.end())
    {
        NISCar* nisCar=iter->second;
        result=nisCar->mIVehiclePtr;
    }
    return result;
}

// Native006FC920..006FC9DE. Allocation failure stores a null map value.
void NISActivity::AddCar(UCrc32 channel,IVehicle* vehicle)
{
    if(!Attach(vehicle)) return;
    vehicle->SetAnimating(true);
    vehicle->SetSpeed(0.0f);
    UTL::Std::map<UCrc32,NISCar*>::iterator iter=mVehicleTable.find(channel);
    if(iter!=mVehicleTable.end()) delete iter->second;
    void* memory=NISCar::operator new(sizeof(NISCar));
    NISCar* car=memory ? ::new(memory) NISCar(channel,vehicle) : 0;
    mVehicleTable[channel]=car;
}


#include "../../interfaces/simables/INISCarControl.h"
#include "../../interfaces/simables/IDamageable.h"

// Native006FC230..006FC255. IAttachable adjustment is handled by C++ inheritance.
void NISActivity::OnDetached(IAttachable* pOther)
{
    IVehicle* vehicle=pOther->PcQueryInterface<IVehicle>();
    if(vehicle) RemoveCar(vehicle);
}

// Native006FB930..006FB9C6: erase first identity match, clear animation, then free car.
void NISActivity::RemoveCar(IVehicle* vehicle)
{
    for(UTL::Std::map<UCrc32,NISCar*>::iterator i=mVehicleTable.begin();i!=mVehicleTable.end();++i)
    {
        NISCar* car=i->second;
        if(PcCompareCOMIdentity(vehicle,car->mIVehiclePtr))
        {
            mVehicleTable.erase(i);
            vehicle->SetAnimating(false);
            delete car;
            return;
        }
    }
}

// Native006F7440..006F74E6 ignores its float operand and reads the actual Sim clock.
void NISActivity::ResetEvents(float SetTime)
{
    (void)SetTime;
    if(mSequencer)
    {
        mSequencer->SetVerbose(false);
        mSequencer->Reset(Sim::Internal::mTime);
    }
    typedef UTL::Std::map<UCrc32,NISCar*>::iterator Iter;
    Iter& (Iter::*increment)()=&Iter::operator++;
    for(UTL::Std::map<UCrc32,NISCar*>::iterator i=mVehicleTable.begin();i!=mVehicleTable.end();(i.*increment)())
    {
        NISCar* car=i->second;
        if(car && car->mIVehiclePtr)
        {
            car->mIVehiclePtr->SetAnimating(true);
            INISCarControl* control;
            if(car->mIVehiclePtr->PcQueryInterface(&control)) control->RestoreState();
            IDamageable* damage;
            if(car->mIVehiclePtr->PcQueryInterface(&damage)) damage->ResetDamage();
        }
    }
}


#include "../../interfaces/simables/IRenderable.h"
#include "../../world/CarLoader.hpp"

// Native006F71B0..006F7221; first non-renderable available interface stops the scan.
bool NISActivity::IsCarListLoaded()
{
    if(TheCarLoader.IsLoadingInProgress()) return false;
    bool loaded=true;
    for(UTL::Std::map<UCrc32,NISCar*>::iterator i=mVehicleTable.begin();i!=mVehicleTable.end();++i)
    {
        NISCar* car=i->second;
        if(car && car->mIVehiclePtr)
        {
            IRenderable* renderable;
            car->mIVehiclePtr->PcQueryInterface(&renderable);
            if(renderable && !renderable->IsRenderable()) { loaded=false; break; }
        }
    }
    return loaded;
}


// The same original event declarations are shared with their existing owners.
class ESndGameState : public Event
{
public:
    // Original nested type record 0x011FF0D8.
    struct StaticData : public Event::StaticData
    {
        int fState;
        bool fTurningOn;
    };
    ESndGameState(int pState, bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};

class EFadeScreenOff : public Event
{
public:
    // Original nested type record 0x011FF108.
    struct StaticData : public Event::StaticData
    {
        int fDurationScript;
    };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};

class ELoadingScreenOff : public Event
{
public:
    // Original nested type record 0x01206BE4.
    struct StaticData : public Event::StaticData
    {
    };
    ELoadingScreenOff();
    virtual ~ELoadingScreenOff();
    virtual const char* GetEventName() const;
};





class FadeScreen { public: static bool IsFadeScreenOn(); };
void EmitterSystem_OnStartNIS();
void CloseTopologyAndSceneryGroups();
void SetNISRaceDriverVisible(int);
void ICECompleteEventTags();
extern int DisablePrecullerCounter;
extern int SkipMovies;
// Native shared words; original identifier spelling remains unproved.
#pragma data_seg(push, ".data$W21")
const char* nisPrecullerSceneName="IntroNisBL09";
#pragma data_seg(pop) // 00901B20
int nisPreloading=0;                            // 00911024
#pragma bss_seg(push, ".bss$Z22")
int nisSkipRequested;
#pragma bss_seg(pop)                         // 009260A4

// Native006EA600..006EA61D; original own Reload scope.
void NISActivity::Reload()
{
    if(static_cast<int>(mState)==5)
    {
        Unload();
        mState=static_cast<NISACTIVITY_STATE>(1);
    }
}

// Native006F7120..006F71AA, IContext receiver at whole-object+50.
bool NISActivity::SetDynamicData(const EventSequencer::System* system,EventDynamicData* data)
{
    UTL::Std::map<UCrc32,NISCar*>::iterator i=mVehicleTable.find(UCrc32(system->ID()));
    if(i!=mVehicleTable.end())
    {
        IVehicle* vehicle=i->second->mIVehiclePtr;
        if(vehicle)
        {
            EventSequencer::IContext* context;
            vehicle->PcQueryInterface(&context);
            if(context) return context->SetDynamicData(system,data);
        }
        return false;
    }
    if(system->ID()==0x8DA18577u)
    {
        data->fhActivity=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(Sim::IActivity::GetInstanceHandle()));
        return true;
    }
    return false;
}

// Native006F7230..006F7431; stream, animation and vehicle gates stay ordered.
void NISActivity::UpdateLoading()
{
    GetStartCameraLocation();
    ++mLoadAttemptCount;
    if(TheAnimPlayer.IsLoaded(mSceneHash) && !TheTrackStreamer.IsLoadingInProgress()
       && !mPause && !mAnimScene)
    {
        mAnimHandle=TheAnimPlayer.CreateAndPlayAnim(mSceneHash,mCameraTrackNumber,mNISType,0);
        mAnimScene=TheAnimPlayer.FindAnimScene(mAnimHandle);
        mAnimScene->Pause();
    }
    const bool audioQueued=g_pEAXSound->IsNISStreamQueued();
    if(!TheAnimPlayer.IsLoaded(mSceneHash) || !IsCarListLoaded() || !mAnimScene || !audioQueued) return;
    if(mNISType!=CAnimChooser::Arrest || TheICEManager.IsEditorOn()
       || RealTimer.GetPackedTime()*0.00025f-2.0f>loadStartTime)
    {
        mState=static_cast<NISACTIVITY_STATE>(3);
        if(mNISType!=CAnimChooser::Moment)
        {
            if(mDDayNIS) SetSoundControlState(true,SNDSTATE_NIS_INTRO,const_cast<char*>("NIS Load DDay"));
            else if(mCareerNIS || mNISType==CAnimChooser::Intro)
            {
                if(mDDayNISSkipped) SetSoundControlState(true,SNDSTATE_NIS_BLK,const_cast<char*>("NIS Play BLK"));
                else if(mCareerNIS) SetSoundControlState(true,SNDSTATE_NIS_STORY,const_cast<char*>("NIS Play Story"));
                else SetSoundControlState(true,SNDSTATE_NIS_INTRO,const_cast<char*>("NIS Play Intro"));
            }
            else if(mNISType==CAnimChooser::Arrest)
                SetSoundControlState(true,SNDSTATE_NIS_ARREST,const_cast<char*>("NIS Play Arrest"));
        }
    }
    if(mNISType==CAnimChooser::Arrest)
    {
        Speech::Manager::ClearPlayback();
        if(SoundAI::Get()) SoundAI::Get()->GetDispatch()->ArrestReply();
    }
    if(mNISType==CAnimChooser::Intro)
    {
        for(UTL::Std::map<UCrc32,NISCar*>::iterator i=mVehicleTable.begin();i!=mVehicleTable.end();++i)
        {
            NISCar* car=i->second;
            if(car && car->mIVehiclePtr)
            {
                IDamageable* damage;
                if(car->mIVehiclePtr->PcQueryInterface(&damage)) damage->ResetDamage();
            }
        }
    }
}

// Native006F5750..006F58C2; no additional null guards are introduced.
void NISActivity::Play()
{
    EmitterSystem_OnStartNIS();
    if(mSceneHash==static_cast<unsigned int>(bStringHash(nisPrecullerSceneName))) ++DisablePrecullerCounter;
    mDefault_MaxTicksPerTimestep=MaxTicksPerTimestep;
    MaxTicksPerTimestep=7.0f;
    nisPreloading=0;
    mNISElapsedTime=0.0f;
    if(mSequencer) mSequencer->Release();
    CloseTopologyAndSceneryGroups();
    mSequencer=EventSequencer::Create(this,this,mSequencerID,Sim::Internal::mTime,1.0f);
    mState=static_cast<NISACTIVITY_STATE>(5);
    StartEvents();
    g_pEAXSound->PlayNIS();
    if(g_pNISRevMgr) g_pNISRevMgr->StartNISReving();
    mAnimScene->Play();
    if(mAnimScene->GetSceneType()==2)
    {
        SetNISRaceDriverVisible(0);
        IVisualTreatment* treatment=IVisualTreatment::Get();
        if(treatment)
        {
            treatment->Reset();
            treatment->SetState(IVisualTreatment::COPCAM_LOOK);
        }
        new ESndGameState(4,true);
    }
    if(IPlayer::GetList(PLAYER_LOCAL).size())
    {
        IPlayer* player=*IPlayer::GetList(PLAYER_LOCAL).begin();
        if(player)
        {
            IFeedback* feedback=player->GetFFB();
            if(feedback) feedback->PauseEffects();
        }
    }
}

// Native006EA750..006EA956; scene elapsed time is stored before its length query.
void NISActivity::UpdatePlaying(float step)
{
    if(mPause) step=0.0f;
    mNISElapsedTime+=step;
    if(FadeScreen::IsFadeScreenOn())
    {
        new EFadeScreenOff(0x0161A918);
        new ESndGameState(11,false);
    }
    if(mUsingFEngOverlay)
    {
        mUsingFEngOverlay=false;
        new ELoadingScreenOff();
    }
    if(mMomentScene)
    {
        if(!mMomentScene->IsFinished()) mMomentScene->Update(step);
        else
        {
            mState=static_cast<NISACTIVITY_STATE>(7);
            Release();
        }
    }
    else
    {
        CAnimScene* const scene=mAnimScene;
        bool running=false;
        if(scene)
        {
            const float elapsed=scene->GetTimeElapsed();
            const float total=scene->GetTimeTotalLength();
            running=!(total<elapsed) || TheICEManager.IsEditorOn();
        }
        if(running)
        {
            if(!mAnimScene->IsPaused())
            {
                mAnimScene->UpdateTime(step);
                mAnimScene->AnimatedCars_Update(step);
            }
            else if(mAnimScene->IsPaused()) mAnimScene->AnimatedCars_Update(0.0f);
        }
        else if(bStrLen(mPostMovie)>0)
        {
            new EPlayRaceMovie(mPostMovie);
            mState=static_cast<NISACTIVITY_STATE>(6);
        }
        else
        {
            mState=static_cast<NISACTIVITY_STATE>(7);
            Release();
        }
    }
    if(!TheICEManager.IsEditorOn() && nisSkipRequested) SkipOverNIS();
}

// Native006EA960..006EAA80; the speech-module resource is released, not a player slot.
bool NISActivity::SkipOverNIS()
{
    if(TheICEManager.IsEditorOn() || (mRequiresSkipPermission && !SkipMovies)
       || static_cast<int>(mState)!=5 || mNISType==CAnimChooser::Arrest || mNISType==CAnimChooser::Ending)
        return false;
    if(mSkippedSceneName[0])
    {
        if(mNISElapsedTime>mSkipDeadline) return false;
        mSkipRecorded=true;
    }
    if(mSequencer) mSequencer->Complete(Sim::Internal::mTime,true,0);
    mState=static_cast<NISACTIVITY_STATE>(7);
    Speech::Manager::ClearPlayback();
    Speech::Module* module=Speech::Manager::GetSpeechModule(1);
    if(module) module->ReleaseResource();
    ICECompleteEventTags();
    if(mAnimScene) mAnimScene->JumpToEnd();
    new EFadeScreenOn(false);
    return true;
}

#include "../../animation/AnimCandidates.hpp"
#include "../../World/Track.hpp"
#include "../../World/WCollisionMgr.h"
#include "../../World/Scenery.hpp"
#include "../../World/FacePixelate.hpp"
#include "../../World/rain.hpp"
#include "../../Physics/PVehicle.h"
#include "../../Generated/Messages/MNotifyMovieFinished.h"
#include "../../Generated/Messages/MNISComplete.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../feng/FEList.h"

class EBecomeAiCar : public Event {
public:
    struct StaticData : public Event::StaticData {};
    EBecomeAiCar(); virtual ~EBecomeAiCar(); virtual const char* GetEventName() const;
};
class EBecomePlayerCar : public Event {
public:
    struct StaticData : public Event::StaticData {};
    EBecomePlayerCar(); virtual ~EBecomePlayerCar(); virtual const char* GetEventName() const;
};
class EPlayEndNIS : public Event {
public:
    explicit EPlayEndNIS(const char* sceneName);
    virtual ~EPlayEndNIS(); virtual const char* GetEventName() const;
private:
    const char* pcSceneName;
};
namespace ICE { void HideOverlay(); }
void InitTopologyAndSceneryGroups();
void EmitterSystem_OnEndNis();
void SoundPause(bool pause,eSNDPAUSE_REASON reason);
extern bool gTWEAKER_NISLightEnabled;
extern int Tweak_DisableRoadNoise;
extern int PrecipitationEnable;
extern int sceneEffectsDisabled;
extern int SkipNISs;
bool Tweak_EnableNISMomements=true;

NISActivity::NISActivity()
    : Sim::Activity(3),INIS(this),EventSequencer::IContext(this),IVehicleCache(this),
      mNISElapsedTime(0.0f),mActionQ(true),mState(static_cast<NISACTIVITY_STATE>(0)),
      mMsgMovieComplete(Hermes::Handler::PcCreateMember(this,&NISActivity::OnMovieComplete,UCrc32(0x20D60DBFu),0)),
      mNISType(CAnimChooser::Intro),mSceneHash(0),mSequencerID(0u),mAnimScene(0),
      mAnimHandle(0),mCameraTrackNumber(0),mDefault_MaxTicksPerTimestep(4.0f),
      mSequencer(0),mStartPlayingNow(true),mRunningThroughICE(false),
      mLoadAttemptCount(0),mSuspensionSettle(0),mMomentScene(0),mUsingFEngOverlay(false),
      mCareerNIS(false),mDDayNIS(false),mDDayNISSkipped(false),mRequiresSkipPermission(false),
      mSkipRecorded(false),mSkipDeadline(0.0f),mPause(false),loadStartTime(0.0f)
{
    mPreMovie[0]=0;mPostMovie[0]=0;mSkippedSceneName[0]=0;
    mUpdate=AddTask(UCrc32("WorldUpdate"),1.0f,0.0f,Sim::TASK_FRAME_FIXED);
    mIsPrecipitationEnable=PrecipitationEnable;
}

Sim::IActivity* NISActivity::Construct(Sim::Param params )
{
    if(INIS::Exists()) return 0;
    return new NISActivity;
}
Sim::IActivity::Prototype _NISActivity(UCrc32("NISActivity"),&NISActivity::Construct);

NISActivity::~NISActivity()
{
    Hermes::Handler::Destroy(mMsgMovieComplete);
    if(mUpdate) RemoveTask(mUpdate);
    Unload();
    g_pEAXSound->NISFinished();
    if(mSceneHash==static_cast<unsigned int>(bStringHash("IntroNisFlyInDD")))
        SetSoundControlState(false,SNDSTATE_NIS_321,const_cast<char*>("DDAY flyin"));
    for(int i=1;i<8;++i) {
        char name[32];bSPrintf(name,"cop%d",i);
        UTL::Std::map<UCrc32,NISCar*>::iterator entry=mVehicleTable.find(UCrc32(name));
        if(entry!=mVehicleTable.end() && entry->second->mIVehiclePtr) {
            IVehicle* vehicle=entry->second->mIVehiclePtr;
            RemoveCar(vehicle);
            ISimable* simable=vehicle->PcQueryInterface<ISimable>();
            if(simable) simable->Kill();
        }
    }
    for(UTL::Std::map<UCrc32,NISCar*>::iterator entry=mVehicleTable.begin();entry!=mVehicleTable.end();++entry) {
        NISCar* car=entry->second;
        if(car->mIVehiclePtr) car->mIVehiclePtr->SetAnimating(false);
        car->mIVehiclePtr=0;
        delete car;
    }
    mVehicleTable.clear();
    if(mMomentScene) { delete mMomentScene;mMomentScene=0; }
    mElapsedmsAudioTime=-1;
    new ESndGameState(4,false);
    if(mSkipRecorded) new EPlayEndNIS(mSkippedSceneName);
    else MNISComplete(0).Post(UCrc32(0x20D60DBFu));
}

FECustomizationRecord* GetCustomCar(char* carName)
{
    FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
    unsigned int key=FEHashUpper(carName);
    RideInfo ride;
    cars->BuildRideForPlayer(key,0,&ride);
    return cars->GetCustomizationRecordByHandle(cars->GetCarRecordByHandle(key)->Customization);
}

void NISActivity::PrepareVehicles(int carList)
{
    if(carList==-1) return;
    const UMath::Vector3 forward={1.0f,0.0f,0.0f};
    const UMath::Vector3 origin={0.0f,0.0f,0.0f};
    if(carList==11) {
        VehicleParams params(this,static_cast<DriverClass>(5),0x7A49CCCBu,forward,origin,2,
                             GetCustomCar(const_cast<char*>("COP_CROSS")),0);
        ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
        if(!simable) return;
        IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
        if(!vehicle) return;
        INIS::Get()->AddCar(UCrc32("cop1"),vehicle);
        IDamageable* damage=vehicle->PcQueryInterface<IDamageable>();
        if(damage) damage->ResetDamage();
        return;
    }
    if(carList>=2 && carList<=10) {
        unsigned int* lists[9]={SpecialCarList1,SpecialCarList2,SpecialCarList3,SpecialCarList4,
            SpecialCarList5,SpecialCarList6,SpecialCarList7,SpecialCarList8,SpecialCarList9};
        unsigned int* keys=lists[carList-2];
        for(int i=0;i<8;++i) {
            VehicleParams params(this,static_cast<DriverClass>(5),keys[i],forward,origin,2,0,0);
            ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
            if(!simable) continue;
            IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
            if(!vehicle) continue;
            char name[32];bSPrintf(name,"cop%d",i+1);
            INIS::Get()->AddCar(UCrc32(name),vehicle);
            IDamageable* damage=vehicle->PcQueryInterface<IDamageable>();
            if(damage) damage->ResetDamage();
        }
        return;
    }
    if(carList!=0 && carList!=1) return;
    VehicleParams params(this,static_cast<DriverClass>(5),0x9537ACB7u,forward,origin,2,0,0);
    ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
    if(simable) {
        IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
        if(vehicle) {
            INIS::Get()->AddCar(UCrc32("cop1"),vehicle);
            IDamageable* damage=vehicle->PcQueryInterface<IDamageable>();
            if(damage) damage->ResetDamage();
        }
    }
    if(carList==1) {
        for(int i=2;i<9;++i) {
            VehicleParams next(this,static_cast<DriverClass>(5),0x5D6E3E54u,forward,origin,2,0,0);
            ISimable* other=ISimable::CreateInstance(UCrc32("PVehicle"),next);
            if(!other) continue;
            IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
            if(!vehicle) continue;
            char name[32];bSPrintf(name,"cop%d",i);
            INIS::Get()->AddCar(UCrc32(name),vehicle);
            IDamageable* damage=vehicle->PcQueryInterface<IDamageable>();
            if(damage) damage->ResetDamage();
        }
    }
}

CAnimMomentScene::CAnimMomentScene(unsigned int hash,int camera,bMatrix4& rotation,bMatrix4& transform)
    : mSceneHash(hash),mCamera_track_number(camera),mTimeElapsed(0.0f),mTotalTime(1.0f)
{
    PcCopyMatrix4(&mSceneRotationMatrix,&rotation);
    PcCopyMatrix4(&mSceneTransformMatrix,&transform);
    if(TheICEManager.GetCameraData(hash,camera) && TheICEManager.GetPlaybackTrack())
        mTotalTime=TheICEManager.GetPlaybackTrack()->GetLength();
}

void NISActivity::Load(CAnimChooser::eType type,const char* sceneName,int cameraTrack,bool playNow)
{
    loadStartTime=static_cast<float>(RealTimer.GetPackedTime()*0.00025f);
    mNISType = type;
    mSceneHash = bStringHash(sceneName);
    if(bStrNICmp(sceneName,"IntroNisBL",10)==0 || bStrNICmp(sceneName,"IntroNisDD",10)==0
       || bStrNICmp(sceneName,"IntroNis10",10)==0 || bStrNICmp(sceneName,"EndingNIS",9)==0)
        mRequiresSkipPermission=true;
    if(bStrNICmp(sceneName,"IntroNisDD",10)==0) mDDayNIS=true;
    if(bStrNICmp(sceneName,"IntroNisBL",10)==0) mDDayNISSkipped=true;
    if(bStrNICmp(sceneName,"IntroNisBL",10)==0 || bStrNICmp(sceneName,"IntroNis10",10)==0
       || bStrNICmp(sceneName,"EndingNIS",9)==0) mCareerNIS=true;
    const bool skip=SkipNISs || Sim::Internal::mUserMode==Sim::USER_SPLIT_SCREEN;
    if((sceneEffectsDisabled && type==CAnimChooser::Arrest) || skip
       || (!Tweak_EnableNISMomements && type==CAnimChooser::Moment && !TheICEManager.IsEditorOn())) {
        mState=static_cast<NISACTIVITY_STATE>(7);return;
    }
    int markerIndex=-1;float markerDistance=75.0f;
    const int direction=static_cast<int>(mNISDirection*23592960.0f)/360;
    TrackPositionMarker* marker=TheAnimCandidateData->GetClosestMarker(mSceneHash,mNISPosition,
        &markerIndex,&markerDistance,static_cast<unsigned short>(direction));
    if(marker) {
        NISActivity::StartLocationInRenderCoords(marker->Position,marker->Angle);
        if(!TheICEManager.IsEditorOn()) {
            if(type==CAnimChooser::Arrest) {
                UMath::Vector3 point={-marker->Position.y,marker->Position.z,marker->Position.x};
                float height=0.0f;
                if(WCollisionMgr(0,3).GetWorldHeightAtPointRigorous(point,height,0)) {
                    marker->Position.z=height;
                    NISActivity::StartLocationInRenderCoords(marker->Position,marker->Angle);
                    NIS_NukeSmackablesWithinRange(mStartLocation,10.0f);
                }
            }
            __declspec(align(16)) bMatrix4 rotation,translation,transform;
            CAnimLocator::GetInitialAnimMatricies(&rotation,&translation,true);
            bMulMatrix(&transform,&translation,&rotation);
            cameraTrack=TheICEManager.ChooseGoodSceneCameraTrackIndex(bStringHash(sceneName),reinterpret_cast<ICE::Matrix4*>(&transform));
            if(type==CAnimChooser::Moment) {
                if(!(markerDistance<75.0f)) {mState=static_cast<NISACTIVITY_STATE>(7);return;}
                new EBecomeAiCar;
                mState=static_cast<NISACTIVITY_STATE>(5);
                mMomentScene=new CAnimMomentScene(bStringHash(sceneName),cameraTrack,rotation,transform);
                return;
            }
        }
    }
    mStartPlayingNow=playNow;
    if(TheICEManager.IsEditorOn()) mRunningThroughICE=true;
    TheTrackStreamer.EnableZoneSwitching();
    nisPreloading=1;
    const bool preMovie=bStrLen(mPreMovie)>0;
    if(sceneName) {
        PrepareVehicles(TheAnimCandidateData->GetSpecialCarList(mSceneHash));
        if((mNISType==CAnimChooser::Arrest || mNISType==CAnimChooser::Ending) && !preMovie) {
            mUsingFEngOverlay=true;new ESndGameState(11,true);
        }
        new EFadeScreenOn(false);
        mSequencerID = UCrc32(stringhash32(sceneName));
        mCameraTrackNumber = cameraTrack;
    }
    if(preMovie) {
        mUsingFEngOverlay=true;new EPlayRaceMovie(mPreMovie);
        mState=static_cast<NISACTIVITY_STATE>(4);
    } else {
        mState=static_cast<NISACTIVITY_STATE>(1);UpdatePreloading();
    }
    if(FindSceneryGroup(bStringHash("SCENERY_GROUP_DOOR")))
        DisableSceneryGroup(bStringHash("SCENERY_GROUP_DOOR"));
}

void NISActivity::Release()
{
    IVisualTreatment* treatment=IVisualTreatment::Get();
    if(treatment) {treatment->Reset();treatment->SetState(IVisualTreatment::HEAT_LOOK);}
    gTWEAKER_NISLightEnabled=false;
    ICE::HideOverlay();
    bool arrest=false;
    if(mNISType==CAnimChooser::Arrest && !mCareerNIS) arrest=true;
    else if(mNISType==CAnimChooser::Moment) new EBecomePlayerCar;
    else if(mNISType==CAnimChooser::Ending && !mCareerNIS) new EFadeScreenOn(false);
    NISMotionBlurEnabled=true;FacePixelation::mPixelationOn=false;
    SetNISRaceDriverVisible(1);Tweak_DisableRoadNoise=0;
    PrecipitationEnable=mIsPrecipitationEnable;SetOverRideRainIntensity(0.0f);
    if(mUsingFEngOverlay) {mUsingFEngOverlay=false;cFEng::Get()->QueuePackagePop(1);}
    MaxTicksPerTimestep=mDefault_MaxTicksPerTimestep;
    InitTopologyAndSceneryGroups();
    // The editor path deletes immediately in the native build; cache values
    // required by the following cleanup before ending this object's lifetime.
    const unsigned int scene=mSceneHash;
    const CAnimChooser::eType type=mNISType;
    if(TheICEManager.IsEditorOn()) delete this;
    else Sim::Activity::Release();
    if(scene==static_cast<unsigned int>(bStringHash(nisPrecullerSceneName))) --DisablePrecullerCounter;
    EmitterSystem_OnEndNis();
    if(g_pNISRevMgr) g_pNISRevMgr->Start321Reving();
    if(type!=CAnimChooser::Moment) SoundPause(false,eSNDPAUSE_NISON);
    gPcNisPreloadChunkFlag=true;
    if(arrest) {
        if(!GRaceStatus::Get().GetRaceParameters()) new EQuitToFE(GARAGETYPE_CAREER_SAFEHOUSE,"Infractions.fng");
        else new EPause(0,1,0);
    }
}
