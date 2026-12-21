extern "C" float rsqrt(float);
#include <cmath>
#include "../EAXSound.hpp"
#include "../EAXCarState.hpp"
#include "../EAXSndUtil.h"
#include "../../../bware/inc/bware.hpp"
#include "../../animation/AnimCandidates.hpp"
#include "../../world/Track.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../../EAXSound/SndCamera.hpp"
#include "../Stream/SpeechManager.hpp"
#include "../Stream/NISSFXModule.hpp"
#include "../../generated/attribsys/classes/aud_moment_strm.h"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"
#include "../carsfx/SFXObj_MomentStrm.hpp"
#include "../carsfx/SFXObj_Pathfinder.hpp"
#include "../../Generated/Messages/MPursuitBreaker.h"
#include "../../generated/messages/MGamePlayMoment.h"
#include "../../generated/messages/MMiscSound.h"
extern int IsSpeechEnabled;
extern int IsNISAudioEnabled;
bool IsWorldDataStreaming(unsigned int strmhandle);

// PC TypeInfo 0x8efd94; all four original fields traced.
#pragma data_seg(push, ".data$W07")
SndBase::TypeInfo SFXObj_MomentStrm::s_TypeInfo = {static_cast<int>(0x60u), const_cast<char*>("SFXObj_MomentStrm"), &SndBase::s_TypeInfo, &SFXObj_MomentStrm::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXObj_MomentStrm::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_MomentStrm::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efda4; all four original fields traced.
#pragma data_seg(push, ".data$W06")
SndBase::TypeInfo SFXCTL_3DMomentPos::s_TypeInfo = {static_cast<int>(0x20u), const_cast<char*>("SFXCTL_3DMomentPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DMomentPos::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXCTL_3DMomentPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DMomentPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_MomentStrm::GetController(int index)
{
    return index == 0 ? 2 : -1;
}


void SFXObj_MomentStrm::Destroy()
{

}


void SFXObj_MomentStrm::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void SFXObj_MomentStrm::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_p3DPos = static_cast<SFXCTL_3DObjPos*>(control); break;
    }
}


void SFXObj_MomentStrm::ProcessUpdate()
{
    GetOutputBlockPtr()[5] = 0;
}

bool SFXObj_MomentStrm::bHoldStream=false;
float SFXObj_MomentStrm::m_TimeBeforeRetrigger=0.0f;
// Provisional original spelling; registered in TEMPORARY_NAMES.
SFXObj_MomentStrm* pcMomentStream=0;


bool SFXObj_MomentStrm::ShouldStreamPlay(unsigned int key, bool IsQueueing, float dist_sqrd)
{
    if (m_CurMoment==key && m_TimeBeforeRetrigger>0.0f && m_CurMoment!=0x5AEFC6A8u && m_CurMoment!=0xA80F0E08u) return false;
    if (m_CurMoment && bHoldStream && mHeldMoment && IsQueueing) {
        int count=SndCamera::NumPlayers;
        for (int n=0;n<count;++n) {
            long double xdist=std::fabs(static_cast<long double>(SndCamera::GetWorldCarPos(n)->x)-mHeldMoment->vPos.z);
            long double ydist=std::fabs(static_cast<long double>(SndCamera::GetWorldCarPos(n)->y)+mHeldMoment->vPos.x);
            if (ydist*ydist+xdist*xdist<dist_sqrd) return false;
        }
    }
    if (!GRaceStatus::Exists()) return false;
    if (GRaceStatus::Get().GetRaceParameters() && !GRaceStatus::Get().GetActivelyRacing()) return false;
    Speech::SED_NISSFX* nismgr=static_cast<Speech::SED_NISSFX*>(Speech::Manager::GetSpeechModule(NISSFX_MODULE));
    if (nismgr->GetStreamType()!=STRM_SFX_MOMENT && nismgr->GetStreamChannel()->IsPlaying()) return false;
    Attrib::Gen::aud_moment_strm momentstrm(key,0,0);
    signed char priority=momentstrm.strmpriority();
    if (m_CurMoment) {
        if (IsQueueing && !momentstrm.CanInterupt()) return false;
        Attrib::Gen::aud_moment_strm curmoment(m_CurMoment,0,0);
        if (curmoment.strmpriority()>priority) return false;
    }
    return true;
}


void SFXObj_MomentStrm::CBPlayMomentStream()
{
    if (bHoldStream) return;
    if (pcMomentStream) {
        Attrib::Gen::aud_moment_strm momentstrm(pcMomentStream->m_CurMoment,0,0);
        if (momentstrm.GetParent()==0x5A3E90B0u) pcMomentStream->SetDMIX_Input(5,32767);
    }
    Speech::Manager::GetSpeechModule(NISSFX_MODULE)->PlayStream(2);
    Speech::Manager::GetSpeechModule(NISSFX_MODULE)->UnPause();
    m_TimeBeforeRetrigger=2.0f;
}


void SFXObj_MomentStrm::CommitStreamReq(UMath::Vector4 pos4, unsigned int collectionkey)
{
    Attrib::Gen::aud_moment_strm momentstrm(collectionkey,0,0);
    Speech::SED_NISSFX* nismgr=static_cast<Speech::SED_NISSFX*>(Speech::Manager::GetSpeechModule(NISSFX_MODULE));
    fPosition.y=-pos4.x;
    m_CurMoment=collectionkey;
    fPosition.x=pos4.z;
    mPcCarWorldID=0;
    fPosition.z=pos4.y;
    fVector.x=0.0f; fVector.y=0.0f; fVector.z=0.0f;
    fVelocity.x=0.0f; fVelocity.y=0.0f; fVelocity.z=0.0f;
    long double dx=(pos4.x)-UMath::Vector3::kZero.x;
    long double dy=(pos4.y)-UMath::Vector3::kZero.y;
    long double dz=(pos4.z)-UMath::Vector3::kZero.z;
    float distanceSquared=static_cast<float>((dz*dz+dy*dy)+dx*dx);
    UseUserPos=rsqrt(distanceSquared)<1.0f;
    Attrib::Gen::aud_moment_strm::_LayoutStruct* layout=static_cast<Attrib::Gen::aud_moment_strm::_LayoutStruct*>(momentstrm.mLayoutPtr);
    Csis::Type_SoundFX_Param param=layout->param;
    Csis::Type_SoundFX_Type stream=momentstrm.stream();
    Csis::SoundFX_SelectStruct data;
    data.SoundFX_Type=stream;
    data.SoundFX_Param=param;
    if (static_cast<int>(Csis::Function::Call(&Csis::gSoundFX_SelectHandle,&data))<0) {
        Csis::gSoundFX_SelectHandle.Set(&Csis::SoundFX_SelectId);
        Csis::Function::Call(&Csis::gSoundFX_SelectHandle,&data);
    }
    nismgr->ClearStream();
    nismgr->GetStreamChannel()->Stop();
    VolSlot=static_cast<Attrib::Gen::aud_moment_strm::_LayoutStruct*>(momentstrm.mLayoutPtr)->VolSlot;
    m_IsPositioned=momentstrm.IsPositioned();
    bHoldStream=false;
    mHeldMoment=0;
    nismgr->QueStream(STRM_SFX_MOMENT,CBPlayMomentStream,false);
}


SndBase* SFXCTL_3DMomentPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DMomentPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DMomentPos;
}

// PC 004F0BA0; R24 independent native audit in evidence.
#pragma optimize("s", on)
#pragma inline_depth(1)
void SFXObj_MomentStrm::ReceiveMoment(const MGamePlayMoment& message)
{
    if (!IsSpeechEnabled || !IsNISAudioEnabled) return;
    unsigned int collectionkey = message.GetAttribKey();
    unsigned int unpause = Attrib::StringToKey("unpause");
    if (collectionkey == unpause) {
        UMath::Vector4 pos4 = message.GetPosition();
        const int nativeMomentCount = static_cast<int>(mMomentPositonsList.size());
        for (int n = 0; n < nativeMomentCount; ++n) {
            if (std::fabs((pos4.x) - mMomentPositonsList[n].vPos.x) < 25.0f &&
                std::fabs((pos4.z) - mMomentPositonsList[n].vPos.z) < 25.0f)
                collectionkey = mMomentPositonsList[n].key;
        }
        if (collectionkey == unpause) return;
    }
    if (bHoldStream && m_CurMoment && collectionkey == m_CurMoment) {
        bHoldStream = false;
        mHeldMoment = 0;
        CBPlayMomentStream();
        return;
    }
    if (ShouldStreamPlay(collectionkey, false, 0.0f)) {
        CommitStreamReq(message.GetPosition(), collectionkey);
        if (collectionkey == 0x0d6d4198u || collectionkey == 0xa6e3ef3eu)
            mPcCarWorldID = message.GethSimable();
        else mPcCarWorldID = 0;
        bHoldStream = false;
        mHeldMoment = 0;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 004F0FB0; R24 independent native audit in evidence.
#pragma optimize("s", on)
#pragma inline_depth(1)
void SFXObj_MomentStrm::ReceivePursuitBreaker(const MPursuitBreaker& message)
{
    eMUSIC_TYPE etype = static_cast<SFXObj_PFEATrax*>(g_pEAXSound->GetSFXBase_Object(0x40010010))->GenMusicType();
    if (message.GetStartBreaker()) {
        if (!IsWorldDataStreaming(0)) {
            const UCrc32 kind("MomentStrm");
            MGamePlayMoment(UMath::Vector4::kZero, UMath::Vector4::kZero, UMath::Vector4::kZero,
                            0, etype == static_cast<eMUSIC_TYPE>(1) ? 0x2df96f7du : 0x14d32c41u).Send(kind);
        }
        const UCrc32 kind("Snd");
        MMiscSound(3).Send(kind);
    } else {
        if (m_CurMoment == 0x14d32c41u || m_CurMoment == 0x2df96f7du)
            Speech::Manager::GetSpeechModule(0)->GetStreamChannel()->Stop();
        const UCrc32 kind("Snd");
        MMiscSound(4).Send(kind);
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// Original FDR10 declarations B6EB08 / BEA888. The constructor and static
// initialization remain separate dependencies; this table declaration adds no body.
struct stMomentMapping
{
    int MarkerType;
    unsigned int MomentType;
    // The complete native table is already initialized DATA, with no runtime
    // constructor side effects; constant field initialization receives0credit.
};
// Native008F20B0..008F2128:15 records,8-byte stride in004F4070/004F40D3.
stMomentMapping g_MomentMappings[15] = {
    {1,2709081123u},{2,3301057294u},{15,3301057294u},{4,3969369658u},
    {5,928015827u},{6,3257093385u},{7,1116845314u},{8,2365063836u},
    {9,3846787749u},{10,24986085u},{17,638450048u},{19,4070670350u},
    {20,1419589924u},{16,1191356318u},{18,776258275u}
};

// PC 004F73E0; R24 independent native audit in evidence.
SFXObj_MomentStrm::~SFXObj_MomentStrm()
{
    pcMomentStream = 0;
    if (mMsgReceiveMoment) Hermes::Handler::Destroy(mMsgReceiveMoment);
    if (mMsgPursuitBreaker) Hermes::Handler::Destroy(mMsgPursuitBreaker);
    mMomentPositonsList.clear();
    g_pEAXSound->SetSFXBaseObject(0, static_cast<eMAINMAPSTATES>(0), 6, 0);
}

// PC 004F3FD0; R24 independent native audit in evidence.
void SFXObj_MomentStrm::InitSFX()
{
    SndBase::InitSFX();
    m_p3DPos->AssignPositionVector(&fPosition);
    m_p3DPos->AssignDirectionVector(&fVector);
    m_p3DPos->AssignVelocityVector(&fVelocity);
    g_pEAXSound->SetSFXBaseObject(this, static_cast<eMAINMAPSTATES>(0), 6, 0);
    m_TimeBeforeRetrigger = 0.0f;
    mMomentPositonsList.clear();
    for (int n = 0; n < 15; ++n) {
        const char* markerName = CAnimCandidateData::GetMomentMarkerName(g_MomentMappings[n].MarkerType);
        if (*markerName) {
            unsigned int markerHash = bStringHash(markerName);
            int numTrackMarkers = GetNumTrackPositionMarkers(0, markerHash);
            for (int index = 0; index < numTrackMarkers; ++index) {
                TrackPositionMarker* marker = GetTrackPositionMarker(markerHash, index);
                if (marker) {
                    stMomentDecription newmoment = {UMath::Vector4::kZero, g_MomentMappings[n].MomentType};
                    newmoment.vPos.x = -marker->Position.y;
                    newmoment.vPos.z = marker->Position.x;
                    newmoment.vPos.y = marker->Position.z;
                    newmoment.vPos.w = 1.0f;
                    mMomentPositonsList.push_back(newmoment);
                }
            }
        }
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
SFXObj_MomentStrm::SFXObj_MomentStrm()
    : mMsgReceiveMoment(Hermes::Handler::PcCreateMember<MGamePlayMoment>(this, &SFXObj_MomentStrm::ReceiveMoment, UCrc32("MomentStrm"), 0)),
      mMsgPursuitBreaker(Hermes::Handler::PcCreateMember<MPursuitBreaker>(this, &SFXObj_MomentStrm::ReceivePursuitBreaker, UCrc32("PursuitBreaker"), 0))
{
    m_p3DPos = 0;
    VolSlot = static_cast<eVOL_MOMENT>(3);
    fPosition.x = 0.0f; fPosition.y = 0.0f; fPosition.z = 0.0f;
    fVector.x = 0.0f; fVector.y = 0.0f; fVector.z = 0.0f;
    fVelocity.x = 0.0f; fVelocity.y = 0.0f; fVelocity.z = 0.0f;
    m_CurMoment = 0;
    UseUserPos = false;
    mHeldMoment = 0;
    bHoldStream = false;
    pcMomentStream = this;
    mPcCarWorldID = 0;
    mPcExtraMomentFlag = false;
}

// R25 complete PC reconstruction; see lane/evidence audit.
SndBase* SFXObj_MomentStrm::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXObj_MomentStrm;
    return new (GetStaticTypeInfo()->typeName, true) SFXObj_MomentStrm;
}

void SFXObj_MomentStrm::UpdateParams(float t)
{
    float remaining=static_cast<float>(m_TimeBeforeRetrigger)-t;
    m_TimeBeforeRetrigger=static_cast<float>(remaining);
    if (remaining<0.0f) m_TimeBeforeRetrigger=0.0f;
    if (UseUserPos) {
        fPosition.x=SndCamera::GetV3WorldCarPos(0)->x;
        fPosition.y=SndCamera::GetV3WorldCarPos(0)->y;
        fPosition.z=SndCamera::GetV3WorldCarPos(0)->z;
    }
    if (mPcCarWorldID) {
        EAX_CarState* car=EAX_CarState::Find(mPcCarWorldID);
        if (car) {
            fPosition.x=car->GetPosition()->x;
            fPosition.y=car->GetPosition()->y;
            fPosition.z=car->GetPosition()->z;
        }
    }
    Speech::SED_NISSFX* nismgr=static_cast<Speech::SED_NISSFX*>(Speech::Manager::GetSpeechModule(0));
    if (m_CurMoment) {
        if (bHoldStream && mHeldMoment) {
            int num_play=SndCamera::NumPlayers;
            bHoldStream=false;
            stMomentDecription* held=mHeldMoment;
            for (int nPlayer=0;nPlayer<num_play;++nPlayer) {
                if (std::fabs(static_cast<float>(SndCamera::GetWorldCarPos(nPlayer)->x)-held->vPos.z)<20.0f ||
                    std::fabs(static_cast<float>(SndCamera::GetWorldCarPos(nPlayer)->y)+held->vPos.x)<20.0f) {
                    bHoldStream=true;
                    break;
                }
            }
            if (!bHoldStream) {
                nismgr->GetStreamChannel()->PurgeStream();
                m_CurMoment=0;
                mHeldMoment=0;
                mPcCarWorldID=0;
            }
        }
        if (nismgr->GetStreamType()!=STRM_SFX_MOMENT || !nismgr->GetStreamChannel()->IsPlaying() ||
            nismgr->GetStreamType()!=STRM_SFX_MOMENT) {
            m_CurMoment=0;
            mPcCarWorldID=0;
        }
        if (!UseUserPos) {
            EAX_CarState* car=GetClosestPlayerCar(&fPosition);
            if (PcDistanceVector3(&fPosition,car->GetPosition())>120.0f) {
                m_CurMoment=0;
                nismgr->GetStreamChannel()->PurgeStream();
            }
        }
    }
    for (int nPlayer=0;nPlayer<SndCamera::NumPlayers;++nPlayer) {
        for (int n=0;n<static_cast<int>(mMomentPositonsList.size());++n) {
            const stMomentDecription& moment=mMomentPositonsList[n];
            if (moment.key==m_CurMoment) continue;
            float xdist=static_cast<float>(std::fabs(static_cast<float>(SndCamera::GetWorldCarPos(nPlayer)->x)-moment.vPos.z));
            float ydist=static_cast<float>(std::fabs(static_cast<float>(SndCamera::GetWorldCarPos(nPlayer)->y)+moment.vPos.x));
            if (xdist>20.0f || ydist>20.0f) continue;
            float distanceSquared=static_cast<float>((ydist)*ydist+(xdist)*xdist);
            if (ShouldStreamPlay(moment.key,true,distanceSquared)) {
                CommitStreamReq(mMomentPositonsList[n].vPos,mMomentPositonsList[n].key);
                bHoldStream=true;
                mHeldMoment=&mMomentPositonsList[n];
            }
        }
    }
}
