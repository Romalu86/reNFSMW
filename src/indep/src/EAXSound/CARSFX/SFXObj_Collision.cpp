#include <DMixInputs.hpp>
#include "../../Generated/Messages/MAudioReflection.h"
#include "../EAXSound.hpp"
#include "../SoundCollision.hpp"
#include "../EAXCarState.hpp"
#include "../../generated/attribsys/classes/audioimpact.h"
#include "../../generated/attribsys/classes/aud_moment_strm.h"
#include "../../Main/Event.h"
#include "../SND_GEN/MAIN_AEMS.h"
#include "../STICH_Playback.h"
#include "../States/STATE_Collision.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"
#include "../carsfx/SFXObj_Collision.hpp"

// PC TypeInfo 0x8efb8c; all four original fields traced.
SndBase::TypeInfo SFXObj_Collision::s_TypeInfo = {static_cast<int>(0x70000u), const_cast<char*>("SFXObj_Collision"), &SndBase::s_TypeInfo, &SFXObj_Collision::CreateObject};


SndBase::TypeInfo* SFXObj_Collision::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_Collision::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_Collision::GetController(int index)
{
    switch (index)
    {
        case 0: return 0;
        case 1: return 1;
        default: return -1;
    }
}


void SFXObj_Collision::Detach()
{
    Destroy();
}


void SFXObj_Collision::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 0: m_p3DColPos = static_cast<SFXCTL_3DObjPos*>(control); break;
    case 1: m_p3DScrapePos = static_cast<SFXCTL_3DObjPos*>(control); break;
    }
}


void SFXObj_Collision::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_pCollisionState = static_cast<CSTATE_Collision*>(m_pStateBase);
}


void SFXObj_Collision::Destroy()
{
    if (m_pCollisionStich) {
        delete m_pCollisionStich;
        m_pCollisionStich = 0;
    }
    if (m_pcsisScrape) {
        delete m_pcsisScrape;
        m_pcsisScrape = 0;
    }
    m_pCollisionEvent = 0;
}


SFXObj_Collision::~SFXObj_Collision()
{
    Destroy();
}


SFXObj_Collision::SFXObj_Collision()
{
    vCollisionPos.x=0.0f;
    vCollisionPos.y=0.0f;
    vCollisionPos.z=0.0f;
    vScrapePos.x=0.0f;
    vScrapePos.y=0.0f;
    vScrapePos.z=0.0f;
    vVelocity.x=0.0f;
    vVelocity.y=0.0f;
    vVelocity.z=0.0f;
    FirstUpdate=false;
    VolSlot=static_cast<eVOL_COLLISION>(7);
    AzimSlot=static_cast<eVOL_COLLISION>(0);
    PitchSlot=static_cast<eVOL_COLLISION>(16);
    ReverbSlot=static_cast<eVOL_COLLISION>(13);
    m_pCollisionStich=0;
    m_pcsisScrape=0;
    m_pCollisionEvent=0;
}


#pragma optimize("y", off)
void SFXObj_Collision::UpdateParams(float t )
{
    SetDMIX_Input(0,0);
    SetDMIX_Input(1,0);
    SetDMIX_Input(2,0);
    if (!m_pCollisionState->IsAttached()) return;
    if (m_pCollisionStich && !m_pCollisionStich->IsPlaying()) {
        m_pCollisionState->Detach();
        return;
    }
    if (FirstUpdate && !m_pcsisScrape) {
        if (m_pCollisionEvent->IsDescribed(8)) SetDMIX_Input(0,32767);
        else if (m_pCollisionEvent->IsDescribed(2)) SetDMIX_Input(2,32767);
        else if (m_pCollisionEvent->IsDescribed(16)) {
            SetDMIX_Input(1,32767);
            UCrc32 port("FRONT_BARRIER_HIT");
            MAudioReflection(m_pCollisionEvent->GetParameters().object,0.0f,false).Send(port);
        }
        SetDMIX_Input(4,m_pCollisionEvent->GetIntensity()*255);
    }
    if (m_pCollisionEvent->IsDescribed(1) && m_pCollisionEvent->IsDescribed(16) && m_pCollisionEvent->IsDescribed(4) && m_pcsisScrape) {
        UCrc32 port("FRONT_BARRIER_HIT");
        MAudioReflection(m_pCollisionEvent->GetParameters().object,0.0f,false).Send(port);
    }
    vScrapePos.x=m_pCollisionEvent->GetCurrentContactPoint()->x;
    vScrapePos.y=m_pCollisionEvent->GetCurrentContactPoint()->y;
    vScrapePos.z=m_pCollisionEvent->GetCurrentContactPoint()->z;
}
#pragma optimize("", on)


#pragma optimize("y", off)
void SFXObj_Collision::ProcessUpdate()
{
    SND_Params impactParams;
    if (FirstUpdate) {
        InitialAz=GetDMixAzimuthOutput(AzimSlot);
        FirstUpdate=false;
    }
    if (m_pCollisionEvent) impactParams.Vol=(GetDMixLevelOutput(VolSlot)*m_pCollisionEvent->GetVolume())>>15;
    else impactParams.Vol=GetDMixLevelOutput(VolSlot);
    impactParams.Pitch=GetDMixPitchOutput(PitchSlot);
    impactParams.RVerb=GetDMixLevelOutput(ReverbSlot);
    impactParams.Az=InitialAz;
    if (m_pCollisionStich) m_pCollisionStich->Update(&impactParams);
    if (m_pcsisScrape) {
        if (!m_pCollisionEvent->IsStillActive()) {
            long double faded=static_cast<float>(m_fScrapeFade)-(m_pStateBase->GetDeltaTime())*4.0f;
            m_fScrapeFade=static_cast<float>(faded);
            if (faded<0.0f) {
                m_pStateBase->Detach();
                return;
            }
        }
        m_pcsisScrape->SetVolume(GetDMixLevelOutput(12));
        m_pcsisScrape->SetPitch(GetDMixPitchOutput(18));
        m_pcsisScrape->SetAzimuth(GetDMixAzimuthOutput(1));
        m_pcsisScrape->SetFilter_Effects_Dry_FX(32767);
        m_pcsisScrape->SetFilter_Effects_Wet_FX(GetDMixLevelOutput(15));
        m_pcsisScrape->SetFilter_Effects_LoPass(25000);
        m_pcsisScrape->SetImpulse_magnitude(m_pCollisionEvent->GetIntensity());
        m_pcsisScrape->CommitMemberData();
    }
}
#pragma optimize("", on)


SndBase* SFXObj_Collision::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXObj_Collision;
    return new (GetStaticTypeInfo()->typeName, true) SFXObj_Collision;
}

// Original event type and exact allocating contract; shared declaration placement
// is provisional and carries no authored definition credit.
class EMomentStrm : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        const char* fAttribStrm;
        unsigned int fAttribKey;
    };
    EMomentStrm(UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity,
                unsigned int phSimable, const char* pAttribStrm, unsigned int pAttribKey);
    virtual ~EMomentStrm();
    virtual const char* GetEventName() const;
private:
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    unsigned int fhSimable;
    const char* fAttribStrm;
    unsigned int fAttribKey;
};
static_assert(sizeof(EMomentStrm)==68, "PC moment event allocation");
bool IsWorldDataStreaming(unsigned int strmhandle);

void SFXObj_Collision::InitSFX()
{
    SndBase::InitSFX();
    m_pCollisionEvent=m_pCollisionState->m_pCollisionEvent;
    FirstUpdate=true;
    vCollisionPos.x=m_pCollisionEvent->GetInitialContactPoint()->x;
    vCollisionPos.z=m_pCollisionEvent->GetInitialContactPoint()->z;
    vCollisionPos.y=m_pCollisionEvent->GetInitialContactPoint()->y;
    vScrapePos.x=m_pCollisionEvent->GetCurrentContactPoint()->x;
    vScrapePos.y=m_pCollisionEvent->GetCurrentContactPoint()->y;
    vScrapePos.z=m_pCollisionEvent->GetCurrentContactPoint()->z;
    vVelocity.x=m_pCollisionEvent->GetCurrentVelocity()->x;
    vVelocity.y=m_pCollisionEvent->GetCurrentVelocity()->y;
    vVelocity.z=m_pCollisionEvent->GetCurrentVelocity()->z;
    m_p3DColPos->AssignPositionVector(&vCollisionPos);
    m_p3DColPos->AssignVelocityVector(&vVelocity);
    m_p3DScrapePos->AssignPositionVector(&vScrapePos);
    m_p3DScrapePos->AssignVelocityVector(&vVelocity);
    AzimSlot=static_cast<eVOL_COLLISION>(0);
    PitchSlot=static_cast<eVOL_COLLISION>(16);
    ReverbSlot=static_cast<eVOL_COLLISION>(13);
    unsigned int description=m_pCollisionEvent->GetDescription();
    if ((description&0x412u)==0x412u) {
        VolSlot=static_cast<eVOL_COLLISION>(10);
        AzimSlot=static_cast<eVOL_COLLISION>(2);
        PitchSlot=static_cast<eVOL_COLLISION>(17);
        ReverbSlot=static_cast<eVOL_COLLISION>(13);
    } else if (description&2u) {
        VolSlot=static_cast<eVOL_COLLISION>(11);
        AzimSlot=static_cast<eVOL_COLLISION>(2);
        PitchSlot=static_cast<eVOL_COLLISION>(17);
        ReverbSlot=static_cast<eVOL_COLLISION>(14);
    } else if (description&0x10u) {
        if (description&4u) VolSlot=static_cast<eVOL_COLLISION>((description&0x80u)?7:8);
        else if (description&0x40u) VolSlot=static_cast<eVOL_COLLISION>(6);
        else if (description&0x20u) VolSlot=static_cast<eVOL_COLLISION>(5);
        else if (description&0x100u) VolSlot=static_cast<eVOL_COLLISION>(4);
        else if (description&0x80u) VolSlot=static_cast<eVOL_COLLISION>(3);
    }
    description=m_pCollisionEvent->GetDescription();
    if (((description&1u)&&(description&8u)) || (description&0x400u)) {
        int intensity=m_pCollisionEvent->GetIntensity();
        Attrib::Gen::audioimpact AudioFX(m_pCollisionEvent->GetAudioFX(),0,0);
        const CollisionStream* streamsweet=0;
        for (int n=static_cast<int>(AudioFX.Num_StreamSweetner())-1;n>=0;--n) {
            const CollisionStream& stream=AudioFX.StreamSweetner(static_cast<unsigned int>(n));
            if (stream.Threshold<=intensity) streamsweet=&stream;
        }
        if (streamsweet && IsWorldDataStreaming(0)!=true) {
            Attrib::Gen::aud_moment_strm streaminfo(streamsweet->StreamMoment,0,0);
            UMath::Vector4 vpos;
            vpos.x=-vCollisionPos.y;
            vpos.y=vCollisionPos.z;
            vpos.z=vCollisionPos.x;
            unsigned int hSimable=0;
            if (static_cast<int>(EAX_CarState::GetList().size())>0) {
                Sound::CollisionEvent* collision=m_pCollisionEvent;
                unsigned int actor=collision->GetActor();
                EAX_CarState** cars=EAX_CarState::GetList().begin();
                for (int n=0;n<static_cast<int>(EAX_CarState::GetList().size());++n) {
                    EAX_CarState* car=cars[n];
                    if ((car->mWorldID==actor || car->mWorldID==collision->GetActee()) &&
                        car->mContext!=Sound::CONTEXT_PLAYER) {
                        hSimable=cars[n]->mWorldID;
                        break;
                    }
                }
            }
            // Native leaves the fourth position word unwritten.
            new EMomentStrm(vpos,UMath::Vector4::kZero,UMath::Vector4::kZero,
                            hSimable,0,streaminfo.GetCollection());
        }
    }
    if (m_pCollisionEvent->GetDescription()&0x200u) {
        g_pEAXSound->SetCsisName(const_cast<char*>("Csis::Scrape"));
        m_fScrapeFade=1.0f;
        m_pcsisScrape=new Csis::FX_Scrape(0,0,0,0,0,25000,0,32767,0);
    } else {
        m_pCollisionStich=new cStichWrapper(*m_pCollisionEvent->GetImpactStich());
        m_pCollisionStich->Play(0,0,0);
    }
}
