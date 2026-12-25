extern "C" void SNDSYS_service();
#include "../../Gameplay/GRaceDatabase.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../frontend/FEManager.hpp"
#include "../../world/ParameterMaps.hpp"
#include "../eaxcar.hpp"
#include "../EAXCarState.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "../../frontend/movieplayer/MoviePlayer.hpp"
#include "../../speech/SoundAI.h"
#include "../../Generated/Messages/MControlPathfinder.h"
#include "../../Generated/Messages/MPerpBusted.h"
#include "../../generated/messages/MNotifyMusicFlow.h"
#include "../EAXAemsManager.h"
#include "../Stream/SpeechModule.hpp"
#include "../../frontend/database/FEDatabase.hpp"
extern int IsAudioStreamingEnabled;
#include "../EAXSound.hpp"
#include "../ug/SndDataParams.hpp"
#include "../SFXCTL/SFXCTL_Pathfinder5.hpp"
#include "../carsfx/SFXObj_Pathfinder.hpp"
#include "../EAXSndUtil.h"
#include "../../../bware/inc/bware.hpp"

// PC TypeInfo 0x8efd08; all four original fields traced.
SndBase::TypeInfo SFXObj_Pathfinder::s_TypeInfo = {static_cast<int>(0x1010000u), const_cast<char*>("SFXObj_Pathfinder"), &SndBase::s_TypeInfo, &SFXObj_Pathfinder::CreateObject};

// PC 004DF030; original name/owner evidence in FUNCTIONS.json.
SndBase::TypeInfo* SFXObj_Pathfinder::GetTypeInfo() const
{
    return &s_TypeInfo;
}

// PC 004DF040; original name/owner evidence in FUNCTIONS.json.
const char* SFXObj_Pathfinder::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efd58; all four original fields traced.
SndBase::TypeInfo SFXObj_PFEATrax::s_TypeInfo = {static_cast<int>(0x1010010u), const_cast<char*>("SFXObj_PFEATrax"), &SFXObj_Pathfinder::s_TypeInfo, &SFXObj_PFEATrax::CreateObject};

// PC 004DF090; original name/owner evidence in FUNCTIONS.json.
SndBase::TypeInfo* SFXObj_PFEATrax::GetTypeInfo() const
{
    return &s_TypeInfo;
}

// PC 004DF0A0; original name/owner evidence in FUNCTIONS.json.
const char* SFXObj_PFEATrax::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

// PC 004DF050; original name/owner evidence in FUNCTIONS.json.
int SFXObj_Pathfinder::GetController(int index)
{
    return index == 0 ? 0 : -1;
}

// PC 004DF060; original name/owner evidence in FUNCTIONS.json.
void SFXObj_Pathfinder::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 0: m_pSFXCTL_Pathfinder = static_cast<SFXCTL_Pathfinder*>(control); break;
    }
}

// PC 004E7B50; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::SetupLoadData()
{
    if (IsAudioStreamingEnabled) {
        LoadAsset(m_PFParms[0].mapfile,SNDPATH_PATHFINDER,SDT_GENERIC_DATA,eBANK_SLOT_NONE,true);
        if (g_pEAXSound->GetPlayerMixMode()!=static_cast<e3DPlayerMix>(1)) m_Flags&=~2u;
        else m_Flags|=2;
    }
}

// PC 004F6C30; original name/owner evidence in FUNCTIONS.json.
SFXObj_Pathfinder::SFXObj_Pathfinder()
{
    m_pSFXCTL_Pathfinder=nullptr;
    m_PFParms[0].pmapfile=nullptr;
    m_Flags=64;
}

// PC 004DF2D0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::Stop()
{
    m_EATraxState=EATRAX_OFF;
    PATH_clearallevents(0x0F000000);
    PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
    m_PFParms[m_ActiveProject].queue_next=0;
}

// PC 004DF110; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::StartAmbience(unsigned int PathEvent)
{
    m_PrevMusicType=m_MusicType;
    m_MusicType=eMUSIC_TYPE_AMBIENCE;
    PATH_clearallevents(0x0F000000);
    m_ActiveProject=PF_LICENSED_MUSIC;
    m_PFParms[0].bAttached=true;
    if (SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject] &&
        SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject]->track_status==3)
        PATH_pause(m_PFParms[m_ActiveProject].PATH_TRACK,0);
    m_PrevPathEvent=m_CurPathEvent;
    m_CurPathEvent=PathEvent;
    m_PFParms[0].queue_next=1;
    m_bSkipUpdate=true;
    mPcClearSkipUpdate=false;
    EAXS_StreamChannel* channel=g_pEAXSound->GetStreamManager()->GetStreamChannel(1);
    if (channel) channel->SetVol(0,false);
}

// PC 004DF9F0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_PFParms[0].projnum=-1;
    m_PFParms[0].bAttached=false;
    m_PFParms[0].bdataloaded=false;
    m_PFParms[0].curnodeparm=-1;
    m_PFParms[0].procflags=2;
    m_PFParms[0].mapfile=const_cast<char*>("MW_Music.mpf");
    m_PFParms[0].musfile=const_cast<char*>("MW_Music.mus");
    m_PFParms[0].ramfile=nullptr;
    m_PFParms[0].pmapfile=nullptr;
    m_PFParms[0].PATH_TRACK=0x11000001;
    m_PFParms[0].PATH_VOICE=-1;
    m_PFParms[0].PATH_TRACKID=-1;
    m_PFParms[0].PATH_TRACK_BYTESPERSEC=94670;
    m_EATraxState=GenEATraxState();
    m_Flags&=~8u;
}

// PC 004DF460; original name/owner evidence in FUNCTIONS.json.
eEATRAXSTATES SFXObj_PFEATrax::GenEATraxState()
{
    if (FEDatabase->GetAudioSettings()->MasterVol<=0.0f) return EATRAX_OFF;
    return g_pEAXSound->GetSndGameMode()==SND_FRONTEND ? EATRAX_FE : EATRAX_IG;
}

// PC 004DF9A0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::Pause()
{
    m_Flags|=0x400u;
}

// PC 004DF9B0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::UnPause()
{
    if (m_Flags&0x400u) m_Flags&=~0x400u;
}

// PC 004DF420; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessageInitSongsList(const MControlPathfinder& message)
{
    if (message.GetPathEvent()==0xFFFFFFFFu) {
        PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
        InitializeEATrax(true);
    } else InitializeEATrax(false);
}

int PATH_control(int, unsigned int);
int PATH_event(int, unsigned int);
int PATH_volume(int, signed char);
void SummonChyron(char*, char*, char*);
extern int PFXMAP[4][21][2];
stEATraxParms SFXObj_PFEATrax::m_EATrax[2] = {
    {0,0xFFFFFFFFu,0,-1,-1,-1}, {0,0xFFFFFFFFu,0,-1,-1,-1}
};

// PC 004DF0B0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::RestartRace()
{
    if (m_MusicType==eMUSIC_TYPE_INTERACTIVE || m_MusicType==eMUSIC_TYPE_LICENCED) {
        PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
        PATH_clearallevents(0x0F000000);
        m_MusicType=eMUSIC_TYPE_LICENCED;
        mPcPathFailed=false;
    }
    mT_ambienceStart=Timer(0);
}

// PC 004F0834; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::SwapInteractiveProjects()
{
    m_Flags|=0x10;
}

// PC 004F0660; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::SendPathEvent()
{
    if (m_EATraxState==EATRAX_UNINIT || !(m_Flags&4) || m_CurPathEvent==m_PrevPathEvent || (m_Flags&0x800)) return;
    m_PrevPathEvent=m_CurPathEvent;
    mPcPathFailed=false;
    int status=PATH_event(m_PFParms[m_ActiveProject].PATH_TRACK,m_CurPathEvent);
    if (status!=0) { m_PrevPathEvent=0; mPcPathFailed=true; return; }
    PATH_volume(m_PFParms[m_ActiveProject].PATH_TRACK,0);
    if (m_pSFXCTL_Pathfinder) {
        SNDSYS_entercritical();
        int frequency=GetDMixOutput(9,DMX_FREQ);
        int handle=m_pSFXCTL_Pathfinder->GetHandle(m_ActiveProject);
        SNDSTRM_lowpass(handle,frequency);
        SNDSYS_leavecritical();
    }
    m_PFParms[m_ActiveProject].queue_next=0;
    if (m_CurPathEvent==0x01C53FC7u) {
        m_PrevMusicType=m_MusicType;
        m_MusicType=eMUSIC_TYPE_SPLASH;
    }
}

// PC 004F0770; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessageSendPathEvent(const MControlPathfinder& message)
{
    if (!IsAudioStreamingEnabled) return;
    unsigned int curr_event=m_CurPathEvent;
    int ntmp=static_cast<int>(message.GetPathEvent());
    if (m_MusicType==eMUSIC_TYPE_LICENCED || m_MusicType==eMUSIC_TYPE_AMBIENCE || m_MusicType==eMUSIC_TYPE_SPLASH) {
        if (ntmp==9) m_CurPathEvent=0x01C3FA91u;
        else if (ntmp==16) m_CurPathEvent=0x01C53FC7u;
        else if (ntmp>9) return;
    } else m_CurPathEvent=PFXMAP[m_InteractiveProj][ntmp][0];
    if (m_CurPathEvent!=curr_event) {
        m_PrevPathEvent=curr_event;
        m_PFParms[m_ActiveProject].queue_next=1;
        if (m_MusicType==eMUSIC_TYPE_AMBIENCE) PATH_pause(m_PFParms[m_ActiveProject].PATH_TRACK,0);
        SendPathEvent();
        if (ntmp==19 || ntmp==20) SwapInteractiveProjects();
    }
}

// PC 004DFB80; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessageSendPathControl(const MControlPathfinder& message)
{
    if (IsAudioStreamingEnabled && m_MusicType==eMUSIC_TYPE_INTERACTIVE && message.GetPathControl()!=static_cast<unsigned int>(static_cast<int>(m_CurIntensity))) {
        m_PrevIntensity=m_CurIntensity;
        m_CurIntensity=static_cast<signed char>(message.GetPathControl());
        PATH_control(m_PFParms[m_ActiveProject].PATH_TRACKID,static_cast<unsigned int>(static_cast<int>(m_CurIntensity)));
    }
}

// PC 004DFBE0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessagePartUpdate(const MControlPathfinder& message)
{
    m_CurPart=static_cast<int>(message.GetPartID());
    mPcClearSkipUpdate=true;
    if (m_CurPart<-1 || m_CurPart>8) return;
    if (m_Flags&0x100) m_Flags&=~0x100u;
}

// PC 004DFC20; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessagePerpBusted(const MPerpBusted& message [[maybe_unused]])
{

}

// PC 004DFC30; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessageInteractiveDone(const MControlPathfinder& message [[maybe_unused]])
{
    mT_ambienceStart=WorldTimer;
}

// PC 004F4FC0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::NotifyChyron()
{
    int index=m_EATrax[m_EATraxState].PlayTrackIndex;
    if (index<0 || index>static_cast<int>(Songs.size())) return;
    Sound::stSongInfo* currSong=Songs[index];
    SummonChyron(currSong->SongName,currSong->Artist,currSong->Album);
    m_Flags|=0x40;
}

// PC 004F8AC0; original name/owner evidence in FUNCTIONS.json.
SFXObj_PFEATrax::~SFXObj_PFEATrax()
{
    if (mMsgControlPF5) Hermes::Handler::Destroy(mMsgControlPF5);
    if (mMsgControlInitSongslist) Hermes::Handler::Destroy(mMsgControlInitSongslist);
    if (mMsgSendPathEvent) Hermes::Handler::Destroy(mMsgSendPathEvent);
    if (mMsgSendPathControl) Hermes::Handler::Destroy(mMsgSendPathControl);
    if (mMsgNotifyPartUpdate) Hermes::Handler::Destroy(mMsgNotifyPartUpdate);
    if (mMsgPerpBusted) Hermes::Handler::Destroy(mMsgPerpBusted);
    if (mMsgInteractiveDone) Hermes::Handler::Destroy(mMsgInteractiveDone);
    if (mPcSwapHandler) Hermes::Handler::Destroy(mPcSwapHandler);
    Destroy();
}

extern int g_MaxSongs;
extern unsigned int SoundRandomSeed;

// PC 004DF330; original name/owner evidence in FUNCTIONS.json.
void InitializeEATrax(bool breset)
{
    SFXObj_PFEATrax::m_EATrax[0].PBMode=FEDatabase->GetAudioSettings()->PlayState;
    int maxSongs=g_MaxSongs;
    SFXObj_PFEATrax::m_EATrax[1].PBMode=FEDatabase->GetAudioSettings()->PlayState;
    SFXObj_PFEATrax::m_EATrax[0].TraxMask=0;
    SFXObj_PFEATrax::m_EATrax[1].TraxMask=0;
    SFXObj_PFEATrax::m_EATrax[0].NumEnabledSongs=0;
    SFXObj_PFEATrax::m_EATrax[1].NumEnabledSongs=0;
    JukeboxEntry* playlist=FEDatabase->GetUserProfile(0)->Playlist;
    for (int n=0;n<maxSongs;++n) {
        unsigned int songindex=playlist[n].SongIndex;
        switch (playlist[n].PlayabilityField) {
        case 1:
            SFXObj_PFEATrax::m_EATrax[0].TraxMask|=1u<<(songindex&31);
            ++SFXObj_PFEATrax::m_EATrax[0].NumEnabledSongs;
            break;
        case 2:
            SFXObj_PFEATrax::m_EATrax[1].TraxMask|=1u<<(songindex&31);
            ++SFXObj_PFEATrax::m_EATrax[1].NumEnabledSongs;
            break;
        case 3:
            SFXObj_PFEATrax::m_EATrax[0].TraxMask|=1u<<(songindex&31);
            ++SFXObj_PFEATrax::m_EATrax[0].NumEnabledSongs;
            SFXObj_PFEATrax::m_EATrax[1].TraxMask|=1u<<(songindex&31);
            ++SFXObj_PFEATrax::m_EATrax[1].NumEnabledSongs;
            break;
        default: break;
        }
    }
    SFXObj_PFEATrax::m_EATrax[1].PlayBits=SFXObj_PFEATrax::m_EATrax[1].TraxMask;
    SFXObj_PFEATrax::m_EATrax[0].PlayBits=SFXObj_PFEATrax::m_EATrax[0].TraxMask;
    if (breset) {
        SFXObj_PFEATrax::m_EATrax[0].LastPlaylistSong=-1;
        SFXObj_PFEATrax::m_EATrax[1].LastPlaylistSong=-1;
    }
}

// PC 004F4CD0; original name/owner evidence in FUNCTIONS.json.
#pragma optimize("s", on)
#pragma inline_depth(1)
void SFXObj_PFEATrax::GenNextMusicTrackID()
{
    m_EATrax[m_EATraxState].PlayTrackIndex=-1;
    m_EATrax[m_EATraxState].TraxMask&=0x0FFFFFFFu;
    if (m_EATraxState==EATRAX_OFF) return;
    int maxSongs=g_MaxSongs;
    while (m_EATrax[m_EATraxState].TraxMask!=0 && m_EATraxState!=EATRAX_OFF) {
        UserProfile* puser=FEDatabase->GetUserProfile(0);
        if (m_EATrax[m_EATraxState].PlayBits==0 && m_EATrax[m_EATraxState].NumEnabledSongs!=0) {
            m_EATrax[m_EATraxState].PlayBits=m_EATrax[m_EATraxState].TraxMask&0x0FFFFFFFu;
            m_EATrax[m_EATraxState].LastPlaylistSong=-1;
        }
        if (m_EATrax[m_EATraxState].PBMode==0) {
            int n=m_EATrax[m_EATraxState].LastPlaylistSong+1;
            unsigned int bits=m_EATrax[m_EATraxState].PlayBits;
            for (;n<maxSongs;++n) {
                unsigned int nSongindex=puser->Playlist[n].SongIndex;
                if (bits&(1u<<(nSongindex&31))) {
                    m_EATrax[m_EATraxState].PlayTrackIndex=static_cast<int>(nSongindex);
                    m_EATrax[m_EATraxState].PlayBits^=1u<<(nSongindex&31);
                    if (m_EATrax[m_EATraxState].PlayBits==0) {
                        m_EATrax[m_EATraxState].PlayBits=m_EATrax[m_EATraxState].TraxMask&0x0FFFFFFFu;
                        m_EATrax[m_EATraxState].PlayBits^=1u<<(static_cast<unsigned int>(n)&31);
                    }
                    return;
                }
                maxSongs=g_MaxSongs;
            }
            if (m_EATrax[m_EATraxState].NumEnabledSongs==0) return;
            m_EATrax[m_EATraxState].PlayBits=m_EATrax[m_EATraxState].TraxMask&0x0FFFFFFFu;
            m_EATrax[m_EATraxState].LastPlaylistSong=-1;
            m_EATrax[m_EATraxState].PlayTrackIndex=-1;
            m_EATrax[m_EATraxState].TraxMask&=0x0FFFFFFFu;
            if (m_EATraxState==EATRAX_OFF) return;
            continue;
        }
        int nrandcount=0;
        unsigned int bits=m_EATrax[m_EATraxState].PlayBits;
        for (int npb=0;npb<maxSongs;++npb) if (bits&(1u<<(static_cast<unsigned int>(npb)&31))) ++nrandcount;
        SoundRandomSeed=bGetTicker();
        int nSongNumber=g_pEAXSound->Random(nrandcount);
        maxSongs=g_MaxSongs;
        int ncount=0;
        bits=m_EATrax[m_EATraxState].PlayBits;
        for (int n=0;n<maxSongs;++n) {
            if (bits&(1u<<(static_cast<unsigned int>(n)&31))) {
                if (nSongNumber==ncount) {
                    m_EATrax[m_EATraxState].PlayTrackIndex=n;
                    m_EATrax[m_EATraxState].PlayBits^=1u<<(static_cast<unsigned int>(n)&31);
                    if (m_EATrax[m_EATraxState].PlayBits==0) {
                        m_EATrax[m_EATraxState].PlayBits=m_EATrax[m_EATraxState].TraxMask&0x0FFFFFFFu;
                        m_EATrax[m_EATraxState].PlayBits^=1u<<(static_cast<unsigned int>(n)&31);
                    }
                    return;
                }
                ++ncount;
            }
        }
        return;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 004F6C80; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::StartLicensedMusic(unsigned int PathEvent)
{
    if (!(m_Flags&0x800)) {
        if (m_ActiveProject!=PF_LICENSED_MUSIC) {
            PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
            m_ActiveProject=PF_LICENSED_MUSIC;
            return;
        }
        m_ActiveProject=PF_LICENSED_MUSIC;
        m_PFParms[0].bAttached=true;
    }
    eSndGameMode esgm=g_pEAXSound->GetSndGameMode();
    if (esgm!=SND_FRONTEND && esgm!=SND_FREEROAM) {
        if (esgm==SND_CHALLENGERACE) {
            if (g_pEAXSound->GetCurAudioSettings()->InteractiveMusicMode!=0) return;
        } else if (!(m_Flags&1) || (m_Flags&0x200)) return;
    }
    m_PrevMusicType=m_MusicType;
    m_MusicType=eMUSIC_TYPE_LICENCED;
    if (m_Flags&0x800) return;
    PATH_clearallevents(0x0F000000);
    m_PrevPathEvent=m_CurPathEvent;
    if (m_EATrax[m_EATraxState].PlayTrackIndex!=-1)
        m_EATrax[m_EATraxState].LastPlaylistSong=m_EATrax[m_EATraxState].PlayTrackIndex;
    int PathEventToUse=0;
    if (PathEvent!=0) {
        bool foundevent=false;
        for (int n=0;n<g_MaxSongs;++n) {
            Sound::stSongInfo* CurSong=Songs[n];
            if (CurSong->PathEvent==static_cast<int>(PathEvent)) {
                m_EATrax[m_EATraxState].PlayTrackIndex=n;
                PathEventToUse=Songs[m_EATrax[m_EATraxState].PlayTrackIndex]->PathEvent;
                m_Flags&=~0x40u;
                m_PrevPathEvent=0;
                foundevent=true;
            }
        }
        if (!foundevent) {
            m_EATrax[m_EATraxState].PlayTrackIndex=0;
            m_EATrax[m_EATraxState].PlayBits^=1;
            PathEventToUse=static_cast<int>(PathEvent);
        }
    } else {
        GenNextMusicTrackID();
        if (m_EATrax[m_EATraxState].PlayTrackIndex==-1) return;
        PathEventToUse=Songs[m_EATrax[m_EATraxState].PlayTrackIndex]->PathEvent;
        m_Flags&=~0x40u;
        m_PrevPathEvent=0;
    }
    m_CurPathEvent=static_cast<unsigned int>(PathEventToUse);
    m_PFParms[0].queue_next=1;
    if (SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject] && SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject]->track_status==3)
        PATH_pause(m_PFParms[m_ActiveProject].PATH_TRACK,0);
    if (m_CurPathEvent!=m_PrevPathEvent) {
        m_bSkipUpdate=true;
        mPcClearSkipUpdate=false;
    }
}

// PC 004E7470; original name/owner evidence in FUNCTIONS.json.
eMUSIC_TYPE SFXObj_PFEATrax::GenMusicType()
{
    if (m_EATraxState==EATRAX_IG) {
        if (FEDatabase->GetAudioSettings()->IGMusicVol>0.0f) {
            if (!(m_Flags&0x800)) {
                SoundAI* ai=SoundAI::Get();
                if (ai && (ai->GetPursuitState()==SoundAI::kActive || ai->GetPursuitState()==SoundAI::kSearching)) return eMUSIC_TYPE_INTERACTIVE;
            }
            return eMUSIC_TYPE_LICENCED;
        }
        return (m_Flags&0x800)?eMUSIC_TYPE_LICENCED:eMUSIC_TYPE_AMBIENCE;
    } else if (m_EATraxState==EATRAX_FE) {
        if (FEDatabase->GetAudioSettings()->FEMusicVol>0.0f) return eMUSIC_TYPE_LICENCED;
        return (m_Flags&0x800)?eMUSIC_TYPE_LICENCED:eMUSIC_TYPE_AMBIENCE;
    } else if (m_EATraxState==EATRAX_OFF) {
        return (m_Flags&0x800)?eMUSIC_TYPE_LICENCED:eMUSIC_TYPE_AMBIENCE;
    }
    return eMUSIC_TYPE_AMBIENCE;
}

// PC 004E7BC0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::MessageStartPathfinder(const MControlPathfinder& message)
{
    if (m_EATraxState==EATRAX_OFF) { Stop(); return; }
    if (!IsAudioStreamingEnabled) return;
    unsigned int event=message.GetPathEvent();
    if (m_MusicType==eMUSIC_TYPE_SPLASH && event==0xFFFFFFFFu) return;
    if (event==0) { m_MusicType=GenMusicType(); return; }
    if (event==0xFFFFFFFFu) {
        if (!(g_pEAXSound->GetCurMusicVolume()<=0.0f) && !(m_Flags&0x800) && g_pEAXSound->GetCurAudioSettings()->EATraxMode!=0 && m_EATrax[m_EATraxState].TraxMask!=0 && m_MusicType==eMUSIC_TYPE_LICENCED && !m_bSkipUpdate) {
            PATH_clearallevents(0x0F000000);
            PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
        }
        return;
    }
    if (m_EATrax[0].TraxMask==0) m_EATrax[0].TraxMask=0x80000000u;
    PATH_clearallevents(0x0F000000);
    m_MusicType=GenMusicType();
    m_CurPathEvent=event;
    m_PrevPathEvent=event;
    StartLicensedMusic(event);
    m_bSkipUpdate=true;
    mPcClearSkipUpdate=false;
}

// PC 004F6EA0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::ProcessUpdate()
{
    if (!IsAudioStreamingEnabled) return;
    if (mPcClearSkipUpdate) { mPcClearSkipUpdate=false; m_bSkipUpdate=false; }
    if (!(m_Flags&0x800)) {
        if (!(m_Flags&4) || (m_Flags&0x400)) return;
        if (m_PFParms[m_ActiveProject].queue_next==1) {
            SendPathEvent();
            SNDSYS_service();
            EAXS_StreamChannel* pch=g_pEAXSound->GetStreamManager()->GetStreamChannel(1);
            if (pch) pch->SetVol(0,false);
            return;
        }
        if (m_MusicType==eMUSIC_TYPE_LICENCED && !(m_Flags&0x40) && !m_bSkipUpdate && m_CurPathEvent!=0x01C53FC7u && m_CurPathEvent!=0x01C3FA91u) {
            if (!gMoviePlayer || !gMoviePlayer->IsMoviePlaying()) NotifyChyron();
        }
    }
    if (m_bSkipUpdate) {
        EAXS_StreamChannel* pch=g_pEAXSound->GetStreamManager()->GetStreamChannel(1);
        if (pch) pch->SetVol(0,false);
        return;
    }
    if (m_Flags&0x800) return;
    stPFParms* params=&m_PFParms[m_ActiveProject];
    if (params->track_status!=5 && params->track_status!=2) return;
    int nvol=0;
    if (m_EATraxState==EATRAX_IG) {
        switch (m_MusicType) {
        case eMUSIC_TYPE_LICENCED: case eMUSIC_TYPE_SPLASH: nvol=(GetDMixOutput(1,DMX_VOL)*100)>>15; break;
        case eMUSIC_TYPE_INTERACTIVE: nvol=(GetDMixOutput(3,DMX_VOL)*100)>>15; break;
        case eMUSIC_TYPE_AMBIENCE: nvol=(GetDMixOutput(5,DMX_VOL)*100)>>15; break;
        default: break;
        }
    } else if (m_EATraxState==EATRAX_FE) {
        switch (m_MusicType) {
        case eMUSIC_TYPE_LICENCED: case eMUSIC_TYPE_SPLASH: nvol=(GetDMixOutput(0,DMX_VOL)*100)>>15; break;
        case eMUSIC_TYPE_AMBIENCE: nvol=(GetDMixOutput(4,DMX_VOL)*100)>>15; break;
        default: break;
        }
    }
    m_Volume=nvol;
    PATH_volume(params->PATH_TRACK,static_cast<signed char>(nvol));
    SNDSYS_entercritical();
    int frequency=GetDMixOutput(9,DMX_FREQ);
    int handle=m_pSFXCTL_Pathfinder->GetHandle(m_ActiveProject);
    SNDSTRM_lowpass(handle,frequency);
    SNDSYS_leavecritical();
}

// PC 004E7500; original name/owner evidence in FUNCTIONS.json.
bool SFXObj_PFEATrax::TestToPursuit()
{
    if (g_pEAXSound->GetCurAudioSettings()->InteractiveMusicMode==0 || g_pEAXSound->GetCurMusicVolume()==0.0f || (m_Flags&0x802)) return false;
    SoundAI* ai=SoundAI::Get();
    if (!ai || (ai->GetPursuitState()!=SoundAI::kActive && ai->GetPursuitState()!=SoundAI::kSearching)) return false;
    m_CurPathEvent=0;
    StartInteractiveMusic(0x016E7282u);
    return true;
}

extern unsigned int g_ActiveSFXStates;
// C-init00885D00 and destructor0088E2B0 use the original "Ambience" string.
ParameterAccessor AmbientAccessor("Ambience"); // native00914A30
int PURSUIT_TO_LIC_DELAY=40;
unsigned int AmbientCrossMap[14]={0x011BBC15u,0x01E40616u,0x01919B1Bu,0x01C505B7u,0x0134209Fu,0x012F7671u,0x0127205Fu,0x01B2D374u,0x019509F2u,0x0146EDA3u,0x0196E300u,0x017690D2u,0x01E6FF17u,0x01531659u};

// PC 004DF490; original name/owner evidence in FUNCTIONS.json.
bool SFXObj_PFEATrax::TestToLicensed(bool bstart)
{
    if (m_bSkipUpdate || (m_Flags&0x800)) return false;
    if (g_pEAXSound->GetCurMusicVolume()>0.0f && g_pEAXSound->GetCurAudioSettings()->EATraxMode==1 && m_EATrax[m_EATraxState].TraxMask!=0) {
        if (g_pEAXSound->GetSndGameMode()==SND_FRONTEND) {
            if (FEDatabase->IsRapSheetMode()) return false;
            if (bstart) {
                PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
                StartLicensedMusic(0);
            }
            return true;
        }
        if (GRaceStatus::Exists()) {
            const GRaceParameters* raceparms=GRaceStatus::Get().GetRaceParameters();
            if (raceparms && raceparms->GetIsLoaded()==true && (raceparms->GetIsDDayRace() || GRaceStatus::IsDragRace())) return false;
        }
        if (m_MusicType==eMUSIC_TYPE_AMBIENCE) {
            long double t_playing_ambience=65535.0f;
            if (mT_ambienceStart.GetPackedTime()>0) {
                int ticks=static_cast<int>(static_cast<unsigned int>(WorldTimer.GetPackedTime())-static_cast<unsigned int>(mT_ambienceStart.GetPackedTime()));
                t_playing_ambience=static_cast<long double>(ticks)*0.0002500000118743628f;
            }
            if (!(t_playing_ambience>PURSUIT_TO_LIC_DELAY)) return false;
            if (bstart) StartLicensedMusic(0);
            mT_ambienceStart=Timer(0);
            return true;
        }
        if (bstart) StartLicensedMusic(0);
        return true;
    }
    if (m_MusicType==eMUSIC_TYPE_INTERACTIVE) {
        if (g_pEAXSound->GetCurMusicVolume()>0.0f && g_pEAXSound->GetCurAudioSettings()->InteractiveMusicMode==0) {
            PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
            if (g_pEAXSound->GetCurAudioSettings()->EATraxMode!=0) {
                m_CurPathEvent=0;
                StartLicensedMusic(0);
                return true;
            }
        }
    } else if (g_pEAXSound->GetSndGameMode()==SND_FRONTEND) {
        if (FEDatabase->IsRapSheetMode()) return false;
        if (!(g_pEAXSound->GetCurMusicVolume()<=0.0f)) {
            int mode=g_pEAXSound->GetCurAudioSettings()->EATraxMode;
            (void)mode;
        }
    }
    return false;
}

// PC 004DF6D0; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::UpdateAmbience(float t [[maybe_unused]])
{
    if (m_EATraxState==EATRAX_IG) {
        int newzone=0;
        EAXCar* peaxcar_0=g_pEAXSound->GetPlayerTunerCar(0);
        if (peaxcar_0) {
            EAX_CarState* pcar=peaxcar_0->GetPhysCar();
            if (pcar && AmbientAccessor.IsValid()) {
                const bVector2* ppos=pcar->GetPosition2D();
                AmbientAccessor.ParameterAccessor::CaptureData(ppos->x,ppos->y);
                newzone=AmbientAccessor.ParameterAccessor::GetDataInt(0);
            }
        }
        if (m_nAmbientZone==newzone && SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject]->track_status!=1) return;
        if (newzone<0 || newzone>=14) return;
        m_nAmbientZone=newzone;
        return;
    }
    if (FEDatabase->IsRapSheetMode()) { m_nAmbientZone=13; return; }
    switch (FEManager::Get()->GetGarageType()) {
    case GARAGETYPE_CAREER_SAFEHOUSE: m_nAmbientZone=9; break;
    case GARAGETYPE_CUSTOMIZATION_SHOP: case GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM: m_nAmbientZone=10; break;
    case GARAGETYPE_CAR_LOT: m_nAmbientZone=12; break;
    default: m_nAmbientZone=11; break;
    }
}

// PC 004E7770; original name/owner evidence in FUNCTIONS.json.
void SFXObj_PFEATrax::UpdateInGame(float t)
{
    if (mPcPathFailed || (g_ActiveSFXStates&1)) return;
    if (!(m_Flags&0x800)) {
        if (!(m_Flags&4) || (m_Flags&0x400) || m_PFParms[m_ActiveProject].track_status==3 || m_bSkipUpdate) return;
    }
    int status=SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject]?SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject]->track_status:1;
    switch (m_MusicType) {
    case eMUSIC_TYPE_AMBIENCE:
        if (TestToPursuit() || TestToLicensed(true) || (m_Flags&0x800)) return;
        if (status==1) {
            if (m_CurPathEvent==m_PrevPathEvent) m_CurPathEvent=0;
            UpdateAmbience(t);
            StartAmbience(AmbientCrossMap[m_nAmbientZone]);
            return;
        }
        UpdateAmbience(t);
        if (AmbientCrossMap[m_nAmbientZone]!=m_CurPathEvent) StartAmbience(AmbientCrossMap[m_nAmbientZone]);
        return;
    case eMUSIC_TYPE_INTERACTIVE:
        if (FEDatabase->GetAudioSettings()->InteractiveMusicMode==0 || g_pEAXSound->GetCurMusicVolume()==0.0f) {
            PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
            if (TestToLicensed(true)) return;
        }
        if (TestToAmbience() || status!=1) return;
        m_CurPathEvent=0;
        if (SoundAI::Get() && !SoundAI::Get()->IsMusicActive()) StartInteractiveMusic(0x016E7282u);
        return;
    case eMUSIC_TYPE_LICENCED:
        if (TestToPursuit() || TestToAmbience()) return;
        if (TestToLicensed(false)) {
            if (!(m_Flags&0x800) && status==1) StartLicensedMusic(0);
        } else if (!(m_Flags&0x800)) {
            UpdateAmbience(t);
            StartAmbience(AmbientCrossMap[m_nAmbientZone]);
        }
        return;
    default: return;
    }
}

// PC 004F87E0; original name/owner evidence in FUNCTIONS.json.
SndBase* SFXObj_Pathfinder::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXObj_Pathfinder;
}

// PC 004E7410; R24 independent native audit in evidence.
void SFXObj_PFEATrax::Destroy()
{
    PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
    m_PFParms[m_ActiveProject].queue_next = 0;
    m_EATraxState = EATRAX_UNINIT;
    ::delete m_FilterFade;
    m_FilterFade = nullptr;
    SNDSYS_service();
}

// PC 004DF7E0; R24 independent native audit in evidence.
void SFXObj_PFEATrax::UpdatePursuitBreaker(float t)
{
    if (static_cast<int>(g_pEAXSound->GetSndGameMode()) == 10) {
        if (static_cast<int>(g_pEAXSound->GetPrevSndGameMode()) != 10 && !m_FilterFade) {
            m_FilterFade = ::new (__FILE__, __LINE__) cPathLine;
            m_FilterFade->AddStage(65535.0f, 630.0f, 1000, static_cast<eCURVETYPE>(5));
            m_FilterFade->AddLinkedStage(1800.0f, 1000, static_cast<eCURVETYPE>(5));
        }
    } else if (static_cast<int>(g_pEAXSound->GetPrevSndGameMode()) == 10) {
        int curr_freq = m_FilterFade ? m_FilterFade->iGetValue() : 1800;
        if (!m_FilterFade) m_FilterFade = ::new (__FILE__, __LINE__) cPathLine;
        if (m_FilterFade) {
            m_FilterFade->ClearStages();
            m_FilterFade->AddStage(static_cast<float>(curr_freq), 65535.0f, 1000, static_cast<eCURVETYPE>(5));
        }
    }
    if (m_FilterFade && m_FilterFade->IsFinished() && static_cast<int>(g_pEAXSound->GetSndGameMode()) != 10) {
        ::delete m_FilterFade;
        m_FilterFade = nullptr;
    }
    if (m_FilterFade) m_FilterFade->Update(t);
    m_FilterFreq = m_FilterFade ? m_FilterFade->iGetValue() : 65535;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXObj_PFEATrax::PcMessageSwapInteractive(const MControlPathfinder& message [[maybe_unused]])
{
    m_CurPathEvent = PFXMAP[m_InteractiveProj][18][0];
    m_PrevPathEvent = 0;
    m_PFParms[m_ActiveProject].queue_next = 1;
}

// R25 dependency-only native SDK boundary; original spelling remains unconfirmed.

// Native 009121E8 is SFXCTL_Pathfinder::m_curinteractive, shared by callbacks.
// Preserve the previously certified standalone storage contribution; no executable code may reference it.
eINTERACTIVE_PROJ_ID gPcCurrentInteractiveProject=PF_INTERACTIVE_00;
extern int GameFlowSndState[15];

// R25 complete PC reconstruction; see lane/evidence audit.
SFXObj_PFEATrax::SFXObj_PFEATrax()
    : m_FilterFade(nullptr), m_FilterFreq(65535), m_Volume(0), m_CurPart(-1),
      m_PartStart(0), mT_ambienceStart(0),
      mMsgControlPF5(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::MessageStartPathfinder, UCrc32("Pathfinder5"), 0)),
      mMsgControlInitSongslist(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::MessageInitSongsList, UCrc32("EATraxInit"), 0)),
      mMsgSendPathEvent(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::MessageSendPathEvent, UCrc32("Event"), 0)),
      mMsgSendPathControl(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::MessageSendPathControl, UCrc32("Control"), 0)),
      mMsgNotifyPartUpdate(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::MessagePartUpdate, UCrc32("PartUpdate"), 0)),
      mMsgPerpBusted(Hermes::Handler::PcCreateMember<MPerpBusted>(this, &SFXObj_PFEATrax::MessagePerpBusted, UCrc32(0x20D60DBFu), 0)),
      mMsgInteractiveDone(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::MessageInteractiveDone, UCrc32("InteractiveDone"), 0)),
      mPcSwapHandler(Hermes::Handler::PcCreateMember<MControlPathfinder>(this, &SFXObj_PFEATrax::PcMessageSwapInteractive, UCrc32("Swap"), 0))
{
    m_EATraxState = static_cast<eEATRAXSTATES>(-1);
    m_PrevMusicType = static_cast<eMUSIC_TYPE>(3);
    m_MusicType = static_cast<eMUSIC_TYPE>(3);
    m_CurPathEvent = 0;
    m_PrevPathEvent = 0xFFFFFFFFu;
    m_nAmbientZone = -1;
    m_AmbZoneVol = 0;
    m_CurIntensity = 0;
    m_PrevIntensity = 0;
    m_ActiveProject = static_cast<ePATHFINDER_PROJ>(0);
    m_PrevActiveProject = static_cast<ePATHFINDER_PROJ>(-1);
    m_InteractiveProj = static_cast<eINTERACTIVE_PROJ_ID>((bRandom(4) + 1u) & 3u);
    m_bSkipUpdate = false;
    mPcClearSkipUpdate = false;
    m_Flags = 0x40;
    mT_ambienceStart = Timer(0);
    mPcPreviousControlValue = 0xFFFFFFFFu;
    mPcPathFailed = false;
    mPcPendingControlValue = 0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
SndBase* SFXObj_PFEATrax::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXObj_PFEATrax;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXObj_PFEATrax::InitSFX()
{
    SndBase::InitSFX();
    SFXCTL_Pathfinder::m_curinteractive = static_cast<int>(m_InteractiveProj);
    PATH_setnamedvalue(m_PFParms[0].PATH_TRACK, "PursuitID", static_cast<int>(m_InteractiveProj) + 1);
    if (!IsAudioStreamingEnabled) return;
    if (!(m_Flags & 8u)) {
        const int asset = gAEMSMgr.IsAssetInList(Attrib::StringKey(m_PFParms[0].mapfile));
        if (asset != -1) {
            m_PFParms[0].pmapfile = static_cast<char*>(g_SndAssetList[asset].pmem);
            m_pSFXCTL_Pathfinder->InitPFParms(&m_PFParms[0], 0, 0);
        }
    }
    const bool frontEnd = g_pEAXSound->GetSndGameMode() == SND_FRONTEND;
    unsigned int flags = m_Flags;
    if (!frontEnd && !(flags & 2u)) {
        flags &= ~8u;
        m_MusicType = static_cast<eMUSIC_TYPE>(0);
    } else if (flags & 2u) {
        m_MusicType = static_cast<eMUSIC_TYPE>(0);
    }
    m_Flags = flags | 4u;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXObj_PFEATrax::UpdateParams(float t)
{
    const unsigned int flags = m_Flags;
    bool active = false;
    if (!(flags & 0x800u)) {
        const int status = m_PFParms[m_ActiveProject].track_status;
        active = status == 5 || status == 6 || status == 2;
    }
    if (m_PFParms[m_ActiveProject].track_status == 3 && !(flags & 0x800u)) return;
    if ((flags & 0x10u) && g_pEAXSound->GetSndGameMode() != SND_FRONTEND &&
        !(flags & 2u) && !(flags & 0x800u)) {
        m_InteractiveProj = static_cast<eINTERACTIVE_PROJ_ID>((static_cast<unsigned int>(m_InteractiveProj) + 1u) & 3u);
        SFXCTL_Pathfinder::m_curinteractive = static_cast<int>(m_InteractiveProj);
        PATH_setnamedvalue(m_PFParms[0].PATH_TRACK, "PursuitID", static_cast<int>(m_InteractiveProj) + 1);
        m_Flags &= ~0x10u;
    }
    if (!active) {
        GetOutputBlockPtr()[6] = 0;
        GetOutputBlockPtr()[7] = 0;
        GetOutputBlockPtr()[8] = 0;
    } else {
        switch (static_cast<unsigned int>(m_MusicType)) {
        case 0:
            GetOutputBlockPtr()[6] = 32767;
            GetOutputBlockPtr()[7] = 0;
            GetOutputBlockPtr()[8] = 0;
            break;
        case 1:
        case 3:
            GetOutputBlockPtr()[6] = 0;
            GetOutputBlockPtr()[7] = 32767;
            GetOutputBlockPtr()[8] = 0;
            break;
        case 2:
            GetOutputBlockPtr()[6] = 0;
            GetOutputBlockPtr()[7] = 0;
            GetOutputBlockPtr()[8] = 32767;
            break;
        }
    }
    if (!IsAudioStreamingEnabled || (m_Flags & 0x2000u)) return;
    if (m_EATraxState == static_cast<eEATRAXSTATES>(-1) &&
        !GameFlowSndState[4] && !GameFlowSndState[5] && !GameFlowSndState[7] &&
        !GameFlowSndState[6] && !GameFlowSndState[11]) {
        m_EATraxState = GenEATraxState();
        UpdatePursuitBreaker(t);
        return;
    }
    UpdateInGame(t);
    UpdatePursuitBreaker(t);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXObj_PFEATrax::StartInteractiveMusic(unsigned int PathEvent)
{
    if (!(m_Flags & 4u) || (m_Flags & 8u) || (m_Flags & 0x800u)) return;
    PATH_setnamedvalue(m_PFParms[0].PATH_TRACK, "PursuitID", static_cast<int>(m_InteractiveProj) + 1);
    m_PrevMusicType = m_MusicType;
    m_MusicType = eMUSIC_TYPE_INTERACTIVE;
    PATH_clearallevents(0x0F000000);
    if (SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject] &&
        SFXCTL_Pathfinder::m_pPFParms[m_ActiveProject]->track_status == PATHTRACK_PAUSED)
        PATH_pause(m_PFParms[m_ActiveProject].PATH_TRACK, 0);
    m_ActiveProject = PF_LICENSED_MUSIC;
    PATH_stop(m_PFParms[0].PATH_TRACK);
    m_PFParms[m_ActiveProject].bAttached = true;
    const unsigned int nativeEvent = (m_PrevPathEvent == 0xFFFFFFFFu || m_PrevPathEvent == 0) ?
        0x016E7282u : PathEvent;
    const UCrc32 nativePort("Init");
    MNotifyMusicFlow(static_cast<int>(nativeEvent)).Send(nativePort);
    m_Flags |= 0x100u;
}

// R26 R26_AUDIO_POLICY_PATHFINDER_CHAIN_32.json.
bool SFXObj_PFEATrax::TestToAmbience()
{
    if (m_Flags & 0x800u)
        return false;
    UpdateAmbience(0.1f);
    if (m_MusicType == eMUSIC_TYPE_INTERACTIVE) {
        if (SoundAI::Exists() && SoundAI::Get()->IsMusicActive() &&
            g_pEAXSound->GetCurMusicVolume() > 0.0f &&
            g_pEAXSound->GetCurAudioSettings()->InteractiveMusicMode > 0)
            return false;
    } else if (m_MusicType == eMUSIC_TYPE_LICENCED) {
        if (g_pEAXSound->GetSndGameMode() == static_cast<eSndGameMode>(1)) {
            // Both native condition chains are retained, including the fresh
            // volume/settings reads and NaN != 0 behavior.
            if (g_pEAXSound->GetCurMusicVolume() != 0.0f &&
                g_pEAXSound->GetCurAudioSettings()->EATraxMode != 0 &&
                m_EATrax[m_EATraxState].TraxMask != 0 &&
                g_pEAXSound->GetCurMusicVolume() != 0.0f &&
                g_pEAXSound->GetCurAudioSettings()->EATraxMode != 0 &&
                m_EATrax[m_EATraxState].TraxMask != 0) {
                if (!FEDatabase->IsRapSheetMode())
                    return false;
                unsigned int project = (static_cast<unsigned int>(m_InteractiveProj) + 1u) & 3u;
                if (project == 3u)
                    project = 2u;
                PATH_setnamedvalue(m_PFParms[0].PATH_TRACK, "rapsheet", static_cast<int>(project + 1u));
            } else {
                PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
            }
        } else {
            if (g_pEAXSound->GetCurMusicVolume() != 0.0f &&
                g_pEAXSound->GetCurAudioSettings()->EATraxMode != 0 &&
                m_EATrax[m_EATraxState].TraxMask != 0)
                return false;
            PATH_stop(m_PFParms[m_ActiveProject].PATH_TRACK);
        }
    } else {
        return false;
    }
    UpdateAmbience(0.1f);
    StartAmbience(AmbientCrossMap[m_nAmbientZone]);
    return true;
}
