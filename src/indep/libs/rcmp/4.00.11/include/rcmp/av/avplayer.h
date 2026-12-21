#pragma once
#include <cstddef>
#include <cstdint>
namespace RealShape { class Shape; }
namespace RCMP {
class DECODER;
class CODEC;
class AV_CHUNK_PARSER;
class AV_SUBTITLE_ARRAY;

enum FRAME_TYPE_ENUM { FRAME_MPC=0,FRAME_MAD=1,FRAME_PS2_SONY=2,FRAME_VP6=3 };
enum DETECTED_USABILITY_ENUM { NOT_USEABLE=0,USABILITY_UNSURE=1,USEABLE=2 };

class FRAME {
public:
    FRAME() {}
    FRAME(FRAME_TYPE_ENUM type,RealShape::Shape* shape) : m_FrameType(type),m_Shp(shape) {}
    RealShape::Shape* GetShape();
private:
    FRAME_TYPE_ENUM m_FrameType;
    RealShape::Shape* m_Shp;
};
static_assert(sizeof(FRAME)==8,"RCMP frame layout");
class CHUNK {
public:
    CHUNK();
    
    void SetUserChunkData(void* data) { m_UserChunkData=data; }
    void SetDataToDecode(void* data) { m_DataToDecode=data; }
    void SetSizeOfDataToDecode(unsigned int bytes) { m_DataToDecodeSize=bytes; }
    void* GetUserChunkData() { return m_UserChunkData; }
    void* GetDataToDecode() { return m_DataToDecode; }
    unsigned int GetSizeOfDataToDecode() { return m_DataToDecodeSize; }
private:
    void* m_UserChunkData;
    void* m_DataToDecode;
    unsigned int m_DataToDecodeSize;
};
class STREAMER {
public:
    explicit STREAMER(void* streamer):m_Streamer(streamer) {}
    void SetStreamer(void* streamer) { m_Streamer=streamer; }
    void* GetStreamer() { return m_Streamer; }
private:
    void* m_Streamer;
};
typedef void (*GETDATACALLBACK)(DECODER*,STREAMER*,CHUNK**);
typedef void (*RELEASEDATACALLBACK)(DECODER*,STREAMER*,CHUNK*);
struct CODEC_IDATA {
    CODEC_IDATA();
    CODEC_IDATA(STREAMER*,GETDATACALLBACK,RELEASEDATACALLBACK,unsigned int);
    STREAMER* m_Streamer;
    GETDATACALLBACK m_GetDataFunc;
    RELEASEDATACALLBACK m_ReleaseDataFunc;
    unsigned int m_MaxFramesOutstanding;
};
class CODEC {
public:
    virtual ~CODEC();
    static void operator delete(void*);
    virtual DETECTED_USABILITY_ENUM Init(DECODER*,CHUNK*)=0;
    virtual FRAME* GetFrame(unsigned int)=0;
    virtual unsigned int GetCurrentFrameNumber()=0;
    virtual float GetFrameRate()=0;
    virtual void ReleaseFrame(FRAME*)=0;
};
class DECODER {
public:
    explicit DECODER(const CODEC_IDATA*);
    virtual ~DECODER();
    static void operator delete(void*);
    bool HasCodec();
    DETECTED_USABILITY_ENUM ChooseCodec(CODEC*,CHUNK*);
    void FreeChosenCodec();
    unsigned int GetCurrentFrameNumber();
    float GetFrameRate();
    FRAME* GetFrame(unsigned int);
    void ReleaseFrame(FRAME*);
    CODEC_IDATA* GetCodecIData();
    CHUNK* GetChunk();
    void ReleaseChunk(CHUNK*);
private:
    CHUNK* m_FirstChunk;
    CODEC_IDATA m_IData;
    CODEC* m_codec;
};
class AUDIO_PLAYER {
public:
    AUDIO_PLAYER(int,int);
    ~AUDIO_PLAYER();
    static void operator delete(void*);
    int SetSpeed(unsigned int);
    int SetVol(unsigned int);
    int GetStreamHandle() { return m_sndstreamhandle; }
    int StartSound();
    bool IsAudioFinished();
private:
    float m_speed;
    unsigned char* m_audiobuff;
    int m_audiotap;
    int m_sndstreamhandle;
    int m_sndrequesthandle;
};
class AV_MS_TIMER {
public:
    AV_MS_TIMER();
    
    unsigned int GetMS();
    void Update();
    void SetSpeed(unsigned int);
    unsigned int GetSpeed() { return m_Speed; }
private:
    unsigned int m_OldTime;
    std::uint64_t m_AccTime;
    unsigned int m_Speed;
};
class AV_PLAYER {
public:
    enum LOAD_ENUM { STREAM=0,PRELOAD=1,FROM_MEM=2 };
    enum SOUND_ENUM { SOUND_ON=0,SOUND_OFF=1 };
    AV_PLAYER(const char*,int,LOAD_ENUM,SOUND_ENUM);
    ~AV_PLAYER();
    static void operator delete(void*);
    unsigned int GetCurFrame() { return m_CurFrame; }
    int Pause();
    int SetSpeed(unsigned int);
    int UnPause();
    FRAME* GetFirstFrame(unsigned int,int);
    FRAME* GetFrame(float);
    DECODER* GetDecoder();
    float GetGoalFrame();
    bool IsTimeForDecode();
    bool IsAudioFinished();
    int SetVol(unsigned int);
    void SetSubtitle(AV_SUBTITLE_ARRAY* subtitles) { m_SubtitleArray=subtitles; }
    int GetVideoStreamHandle() { return m_VideoStream; }
private:
    void Init(const char*,int,int,int,const char*,int,int,int,LOAD_ENUM,SOUND_ENUM);
    void GetRCMPChunk(DECODER*,CHUNK**);
    static void StaticGetRCMPChunk(DECODER*,STREAMER*,CHUNK**);
    void ReleaseRCMPChunk(CHUNK*);
    static void StaticReleaseRCMPChunk(DECODER*,STREAMER*,CHUNK*);
    unsigned int SyncedAudioTime();
    AUDIO_PLAYER* m_ap;
    unsigned char* m_VideoStreamBuff;
    unsigned char* m_AudioStreambuff;
    const char* m_VideoFileName;
    const char* m_AudioFileName;
    bool m_SndFromDifferentFile;
    LOAD_ENUM m_LoadMode;
    SOUND_ENUM m_SndMode;
    unsigned char* m_VideoData;
    int m_AyncVideoFileHandle;
    unsigned char* m_AudioData;
    int m_AyncAudioFileHandle;
    int m_VideoStream,m_AudioStream;
    int m_VideoStreamRequestID,m_AudioStreamRequestID;
    int m_VideoLatencyInMs;
    unsigned int m_CurFrame;
    float m_GoalFrame;
    unsigned int m_refms;
    int m_oldaudiotime,m_trackingaudio,m_filterederror;
    AV_MS_TIMER* m_MSTimer;
    STREAMER m_data_streamer;
    DECODER* m_pdecoder;
    AV_CHUNK_PARSER* m_VideoChunkParser;
    AV_CHUNK_PARSER* m_AudioChunkParser;
    AV_SUBTITLE_ARRAY* m_SubtitleArray;
    FRAME* m_CurRCMPFrame;
    CHUNK m_ChunkPool[2];
    int m_CurChunk;
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(FRAME)==8,"Movie frame fields");
static_assert(sizeof(CHUNK)==12 && sizeof(STREAMER)==4,"Movie chunk and streamer fields");
static_assert(sizeof(CODEC_IDATA)==16 && sizeof(CODEC)==4,"Movie codec interfaces");
static_assert(sizeof(DECODER)==28,"Movie decoder fields");
static_assert(sizeof(AUDIO_PLAYER)==20,"Movie audio player fields");
static_assert(sizeof(AV_MS_TIMER)==24,"Movie millisecond timer fields");
static_assert(sizeof(AV_PLAYER)==148,"Movie player fields");
#endif
}

