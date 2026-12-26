#include "../../../../../../src/Identifiers/MovieFlags.hpp"
#include "../../../../../../src/Identifiers/Resources.hpp"
#include "../../../include/rcmp/rcmp.h"
#include "../../../include/rcmp/av/avplayer.h"
#include "../../../../../../../pc/src/Audio/SndRuntime.hpp"
#include "../../../../../../../pc/src/Movie/MovieRuntime.hpp"
#include "../../../../../realcore/6.24.00/include/common/realcore/file.h"
#include "../../../../../realcore/6.24.00/include/common/realcore/system.h"
#include <windows.h>
#include <mmsystem.h>
#include <new>

RCMP::AV_MS_TIMER::AV_MS_TIMER():m_AccTime(0)
{
    m_OldTime=timeGetTime();
    m_Speed=4096;
}

void RCMP::AV_MS_TIMER::Update()
{
    const unsigned int now=timeGetTime();
    const unsigned int elapsed=now-m_OldTime;
    if(m_Speed==4096) m_AccTime+=elapsed;
    else m_AccTime+=(static_cast<std::uint64_t>(elapsed)*m_Speed)>>12;
    m_OldTime=now;
}

unsigned int RCMP::AV_MS_TIMER::GetMS()
{
    Update();
    return static_cast<unsigned int>(m_AccTime);
}

void RCMP::AV_MS_TIMER::SetSpeed(unsigned int speed)
{
    Update();
    m_Speed=speed;
}

RCMP::DECODER* RCMP::AV_PLAYER::GetDecoder()
{
    return m_pdecoder;
}

float RCMP::AV_PLAYER::GetGoalFrame()
{
    return m_GoalFrame;
}

RCMP::FRAME* RCMP::AV_PLAYER::GetFrame(float GoalFrame)
{
    m_GoalFrame=GoalFrame;
    m_CurRCMPFrame=m_pdecoder->GetFrame(static_cast<unsigned int>(static_cast<std::int64_t>(GoalFrame)));
    m_CurFrame=m_pdecoder->GetCurrentFrameNumber();
    return m_CurRCMPFrame;
}

bool RCMP::AV_PLAYER::IsAudioFinished()
{
    return !m_ap || m_ap->IsAudioFinished();
}

int RCMP::AV_PLAYER::SetSpeed(unsigned int speed)
{
    if(speed>16384) speed=16384;
    if(m_ap) m_ap->SetSpeed(speed);
    m_MSTimer->SetSpeed(speed);
    return 0;
}

int RCMP::AV_PLAYER::Pause()
{
    return SetSpeed(0);
}

int RCMP::AV_PLAYER::UnPause()
{
    return SetSpeed(4096);
}

int RCMP::AV_PLAYER::SetVol(unsigned int Vol)
{
    return m_ap ? m_ap->SetVol(Vol) : 0;
}

unsigned int RCMP::AV_PLAYER::SyncedAudioTime()
{
    const unsigned int now=m_MSTimer->GetMS();
    unsigned int elapsed=now-m_refms;
    if(m_trackingaudio)
    {
        SNDSYS_entercritical();
        SNDSTREAMSTATUS stream;
        SNDSTRM_status(m_ap->GetStreamHandle(),&stream);
        SNDREQUESTSTATUS request;
        SNDSTRM_requeststatus(stream.currentrequest,&request);
        SNDSYS_leavecritical();
        const int audioTime=request.currenttime-SNDPROFILE_outputlatency();
        if(audioTime>m_oldaudiotime)
        {
            m_oldaudiotime=audioTime;
            m_filterederror=m_filterederror-m_filterederror/8-static_cast<int>(elapsed)+audioTime;
            const int magnitude=m_filterederror>0 ? m_filterederror : -m_filterederror;
            if(magnitude>264)
            {
                m_refms+=m_filterederror/-8;
                m_filterederror=0;
                elapsed=now-m_refms;
            }
        }
    }
    return elapsed;
}

bool RCMP::AV_PLAYER::IsTimeForDecode()
{
    const unsigned int elapsed=SyncedAudioTime();
    const float rate=m_pdecoder->GetFrameRate();
    const unsigned int targetTime=elapsed+static_cast<unsigned int>(m_VideoLatencyInMs);
    const double target=static_cast<double>(rate)*0.0010000000474974513f*targetTime;
    m_GoalFrame=static_cast<float>(target);
    return target>static_cast<double>(m_CurFrame);
}

void RCMP::AV_PLAYER::ReleaseRCMPChunk(CHUNK* dchunk)
{
    STREAM_release(m_VideoStream,static_cast<STREAMCHUNKHDR*>(dchunk->GetUserChunkData()));
}

void RCMP::AV_PLAYER::StaticReleaseRCMPChunk(DECODER* decoder,STREAMER* streamer,CHUNK* chunk)
{
    static_cast<AV_PLAYER*>(streamer->GetStreamer())->ReleaseRCMPChunk(chunk);
}

void RCMP::AV_PLAYER::StaticGetRCMPChunk(DECODER* decoder,STREAMER* streamer,CHUNK** ppdchunk)
{
    static_cast<AV_PLAYER*>(streamer->GetStreamer())->GetRCMPChunk(decoder,ppdchunk);
}

namespace {
void ReleaseLoadedMovieData(void* data)
{
    FILESYSOPTS options;
    options.size=72;
    FILE_getopts(&options);
    options.allocator->Free(data,0);
}
}

RCMP::AV_PLAYER::~AV_PLAYER()
{
    if(m_pdecoder)
    {
        delete m_pdecoder;
        m_pdecoder=0;
    }
    if(m_ap)
    {
        delete m_ap;
        m_ap=0;
    }
    if(m_MSTimer)
    {
        rcmp_sys.FreeMemFunc(m_MSTimer);
        m_MSTimer=0;
    }
    STREAM_destroy(m_VideoStream);
    m_VideoStream=0;
    if(m_SndFromDifferentFile)
    {
        STREAM_destroy(m_AudioStream);
        m_AudioStream=0;
    }
    if(m_VideoData)
    {
        ReleaseLoadedMovieData(m_VideoData);
        m_VideoData=0;
    }
    if(m_AudioData)
    {
        ReleaseLoadedMovieData(m_AudioData);
        m_AudioData=0;
    }
    if(m_VideoStreamBuff)
    {
        rcmp_sys.FreeMemFunc(m_VideoStreamBuff);
        m_VideoStreamBuff=0;
    }
    if(m_AudioStreambuff)
    {
        rcmp_sys.FreeMemFunc(m_AudioStreambuff);
        m_AudioStreambuff=0;
    }
}

RCMP::AV_PLAYER::AV_PLAYER(const char* VideoFileName,int bufferSize,LOAD_ENUM loadMode,SOUND_ENUM SndMode)
    :m_data_streamer(0)
{
    Init(VideoFileName,0,bufferSize,0,0,0,0,0,loadMode,SndMode);
}

void RCMP::AV_PLAYER::Init(const char* VideoFileName,int SizeOfVideoFile,int VideoBufferSize,int VideoStreamOffset,
    const char* AudioFileName,int SizeOfAudioFile,int AudioBufferSize,int AudioStreamOffset,LOAD_ENUM loadMode,SOUND_ENUM SndMode)
{
    const SOUND_ENUM selectedSound=SndRuntime::Installed()==1 ? SndMode : SOUND_OFF;
    m_ap=0;m_VideoStreamBuff=0;m_AudioStreambuff=0;
    m_VideoFileName=0;m_AudioFileName=0;m_SndFromDifferentFile=false;
    m_LoadMode=STREAM;m_SndMode=SOUND_ON;m_VideoData=0;m_AyncVideoFileHandle=0;
    m_AudioData=0;m_AyncAudioFileHandle=0;m_VideoStream=0;m_AudioStream=0;
    m_VideoStreamRequestID=0;m_AudioStreamRequestID=0;m_VideoLatencyInMs=0;
    m_CurFrame=0;m_GoalFrame=0.0f;m_refms=0;m_oldaudiotime=0;m_trackingaudio=0;m_filterederror=0;
    m_MSTimer=0;m_data_streamer.SetStreamer(0);m_pdecoder=0;
    m_VideoChunkParser=0;m_AudioChunkParser=0;m_SubtitleArray=0;m_CurRCMPFrame=0;
    for(int index=0;index<2;++index)
    {
        m_ChunkPool[index].SetUserChunkData(0);
        m_ChunkPool[index].SetDataToDecode(0);
        m_ChunkPool[index].SetSizeOfDataToDecode(0);
    }
    m_CurChunk=0;
    m_LoadMode=loadMode;m_VideoFileName=VideoFileName;m_SndMode=selectedSound;m_AudioFileName=AudioFileName;
    if(!rcmp_sys.AllocMemFunc || !rcmp_sys.FreeMemFunc) { DebugBreak();return; }
    if(AudioFileName)
    {
        m_SndFromDifferentFile=true;
        m_VideoStreamBuff=static_cast<unsigned char*>(rcmp_sys.AllocMemFunc("AV::VideoStreamBuffer",VideoBufferSize,0,0,rcmp_sys.m_DefaultMemDir));
        m_AudioStreambuff=static_cast<unsigned char*>(rcmp_sys.AllocMemFunc("AV::AudioStreamBuffer",AudioBufferSize,0,0,rcmp_sys.m_DefaultMemDir));
        m_VideoStream=STREAM_create(2,2,1,m_VideoStreamBuff,VideoBufferSize);
        m_AudioStream=STREAM_create(2,2,1,m_AudioStreambuff,AudioBufferSize);
        STREAM_setpriority(m_AudioStream,152,52);
        STREAM_setpriority(m_VideoStream,152,52);
        STREAM_setfilter(m_VideoStream,1,255,STREAM_VIDEO_FILTER_VALUE,1);
        STREAM_setfilter(m_VideoStream,2,0,0,-2);
        STREAM_setfilter(m_AudioStream,1,65535,STREAM_AUDIO_FILTER_VALUE,m_SndMode==SOUND_ON ? 1 : -1);
        STREAM_setfilter(m_AudioStream,2,0,0,-2);
        if(m_LoadMode==PRELOAD)
        {
            m_AyncAudioFileHandle=ASYNCFILE_load(AudioFileName,rcmp_sys.m_DefaultMemDir);
            m_AyncVideoFileHandle=ASYNCFILE_load(VideoFileName,rcmp_sys.m_DefaultMemDir);
        }
        else if(m_LoadMode==STREAM)
        {
            m_AudioStreamRequestID=STREAM_queuefile(m_AudioStream,AudioFileName,AudioStreamOffset,0);
            m_VideoStreamRequestID=STREAM_queuefile(m_VideoStream,VideoFileName,VideoStreamOffset,0);
        }
        else
        {
            m_VideoStreamRequestID=STREAM_queuemem(m_VideoStream,const_cast<char*>(VideoFileName),SizeOfVideoFile,0);
            m_AudioStreamRequestID=STREAM_queuemem(m_AudioStream,const_cast<char*>(AudioFileName),SizeOfAudioFile,0);
        }
    }
    else
    {
        m_SndFromDifferentFile=false;
        m_VideoStreamBuff=static_cast<unsigned char*>(rcmp_sys.AllocMemFunc("AV::VideoStreamBuffer",VideoBufferSize,0,0,rcmp_sys.m_DefaultMemDir));
        m_AudioStreambuff=0;
        m_VideoStream=STREAM_create(2,3,2,m_VideoStreamBuff,VideoBufferSize);
        m_AudioStream=STREAM_taphandle(m_VideoStream,2);
        STREAM_setpriority(m_AudioStream,152,52);
        STREAM_setpriority(m_VideoStream,152,52);
        STREAM_setfilter(m_VideoStream,1,255,STREAM_VIDEO_FILTER_VALUE,1);
        STREAM_setfilter(m_VideoStream,2,0,0,-2);
        STREAM_setfilter(m_AudioStream,2,65535,STREAM_AUDIO_FILTER_VALUE,m_SndMode==SOUND_ON ? 2 : -1);
        if(m_LoadMode==PRELOAD) m_AyncVideoFileHandle=ASYNCFILE_load(VideoFileName,rcmp_sys.m_DefaultMemDir);
        else if(m_LoadMode==STREAM) m_VideoStreamRequestID=STREAM_queuefile(m_VideoStream,VideoFileName,VideoStreamOffset,0);
        else m_VideoStreamRequestID=STREAM_queuemem(m_VideoStream,const_cast<char*>(VideoFileName),SizeOfVideoFile,0);
    }
}

RCMP::FRAME* RCMP::AV_PLAYER::GetFirstFrame(unsigned int MaxFramesOutstanding,int VideoLatencyInMs)
{
    STREAM_setpriority(m_AudioStream,151,51);
    STREAM_setpriority(m_VideoStream,151,51);
    if(m_AyncVideoFileHandle)
    {
        void* data=m_VideoData;
        int bytes;
        ASYNCFILE_release(m_AyncVideoFileHandle,&data,&bytes);
        m_VideoData=static_cast<unsigned char*>(data);
        m_VideoStreamRequestID=STREAM_queuemem(m_VideoStream,m_VideoData,bytes,0);
    }
    if(m_AyncAudioFileHandle)
    {
        void* data=m_AudioData;
        int bytes;
        ASYNCFILE_release(m_AyncAudioFileHandle,&data,&bytes);
        m_AudioData=static_cast<unsigned char*>(data);
        m_AudioStreamRequestID=STREAM_queuemem(m_AudioStream,m_AudioData,bytes,0);
    }
    if(!m_SndFromDifferentFile) m_AudioStreamRequestID=m_VideoStreamRequestID;
    if(m_SndMode==SOUND_ON)
    {
        void* memory=rcmp_sys.AllocMemFunc("",sizeof(AUDIO_PLAYER),0,0,rcmp_sys.m_DefaultMemDir);
        m_ap=memory ? ::new (memory) AUDIO_PLAYER(m_AudioStream,m_AudioStreamRequestID) : 0;
        m_trackingaudio=m_ap->GetStreamHandle()>=0 ? 1 : 0;
    }
    else m_trackingaudio=0;
    m_pdecoder=0;
    if(rcmp_sys.AllocMemFunc && rcmp_sys.FreeMemFunc)
    {
        m_data_streamer.SetStreamer(this);
        CODEC_IDATA data(&m_data_streamer,StaticGetRCMPChunk,StaticReleaseRCMPChunk,MaxFramesOutstanding);
        void* memory=rcmp_sys.AllocMemFunc("",sizeof(DECODER),0,0,rcmp_sys.m_DefaultMemDir);
        m_pdecoder=memory ? ::new (memory) DECODER(&data) : 0;
    }
    m_CurRCMPFrame=m_pdecoder->GetFrame(0);
    void* timerMemory=rcmp_sys.AllocMemFunc("",sizeof(AV_MS_TIMER),0,0,rcmp_sys.m_DefaultMemDir);
    m_MSTimer=timerMemory ? ::new (timerMemory) AV_MS_TIMER : 0;
    m_refms=m_MSTimer->GetMS();
    m_oldaudiotime=0;
    m_filterederror=0;
    m_VideoLatencyInMs=VideoLatencyInMs;
    if(m_ap) m_ap->StartSound();
    SetSpeed(4096);
    return m_CurRCMPFrame;
}

void RCMP::AV_PLAYER::GetRCMPChunk(DECODER* decoder,CHUNK** ppdchunk)
{
    *ppdchunk=0;
    STREAMCHUNKHDR* data;
    int kind=0;
    for(;;)
    {
        data=STREAM_get(m_VideoStream);
        SYNCTASK_run();
        if(data)
        {
            const unsigned char* bytes=reinterpret_cast<const unsigned char*>(data);
            const unsigned int tag=(static_cast<unsigned int>(bytes[0])<<24)|
                (static_cast<unsigned int>(bytes[1])<<16)|(static_cast<unsigned int>(bytes[2])<<8)|bytes[3];
            if(tag==MOVIE_CHUNK_MAD_MOTION || tag==MOVIE_CHUNK_MAD_END || tag==MOVIE_CHUNK_MAD_KEYFRAME) kind=2;
            if(tag==MOVIE_CHUNK_MOTION_FRAME || tag==MOVIE_CHUNK_MOTION_KEYFRAME) kind=5;
            if(tag==MOVIE_CHUNK_MOTION_HEADER) kind=4;
            if(kind) break;
            STREAM_release(m_VideoStream,data);
        }
        if(STREAM_isendofstream(m_VideoStream)) return;
    }
    ++m_CurChunk;
    if(m_CurChunk>=2) m_CurChunk=0;
    CHUNK* chunk=&m_ChunkPool[m_CurChunk];
    *ppdchunk=chunk;
    chunk->SetUserChunkData(data);
    chunk->SetDataToDecode(data);
    chunk->SetSizeOfDataToDecode(static_cast<unsigned int>(data->size));
    if(decoder->HasCodec()) return;
    CODEC* codec;
    if(kind==2) codec=MovieRuntime::CreateMadMovieCodec();
    else if(kind==4) codec=MovieRuntime::CreateMotionVideoCodec();
    else return;
    if(decoder->ChooseCodec(codec,chunk)!=USEABLE)
    {
        decoder->FreeChosenCodec();
        DebugBreak();
    }
}
