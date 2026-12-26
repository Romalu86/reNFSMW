#include "../../../include/rcmp/rcmp.h"
#include "../../../include/rcmp/av/avplayer.h"

RealShape::Shape* RCMP::FRAME::GetShape()
{
    return m_Shp;
}

RCMP::CHUNK::CHUNK():m_UserChunkData(0),m_DataToDecode(0),m_DataToDecodeSize(0) {}

RCMP::CODEC::~CODEC() {}

void RCMP::CODEC::operator delete(void* memory)
{
    rcmp_sys.FreeMemFunc(memory);
}

RCMP::CODEC_IDATA::CODEC_IDATA()
    :m_Streamer(0),m_GetDataFunc(0),m_ReleaseDataFunc(0),m_MaxFramesOutstanding(2) {}

RCMP::CODEC_IDATA::CODEC_IDATA(STREAMER* streamer,GETDATACALLBACK GetDataFunc,
    RELEASEDATACALLBACK ReleaseDataFunc,unsigned int NumberOfFramesToBuffer)
    :m_Streamer(streamer),m_GetDataFunc(GetDataFunc),m_ReleaseDataFunc(ReleaseDataFunc),m_MaxFramesOutstanding(NumberOfFramesToBuffer) {}

RCMP::DECODER::DECODER(const CODEC_IDATA* IData)
    :m_FirstChunk(0),m_IData(*IData),m_codec(0) {}

RCMP::DECODER::~DECODER()
{
    FreeChosenCodec();
}

void RCMP::DECODER::operator delete(void* memory)
{
    rcmp_sys.FreeMemFunc(memory);
}

bool RCMP::DECODER::HasCodec()
{
    return m_codec!=0;
}

RCMP::DETECTED_USABILITY_ENUM RCMP::DECODER::ChooseCodec(CODEC* codec,CHUNK* firstChunk)
{
    m_codec=codec;
    m_FirstChunk=firstChunk;
    return codec->Init(this,firstChunk);
}

void RCMP::DECODER::FreeChosenCodec()
{
    if(m_codec)
    {
        delete m_codec;
        m_codec=0;
    }
}

unsigned int RCMP::DECODER::GetCurrentFrameNumber()
{
    return m_codec ? m_codec->GetCurrentFrameNumber() : 0;
}

float RCMP::DECODER::GetFrameRate()
{
    return m_codec ? m_codec->GetFrameRate() : 0.0f;
}

RCMP::FRAME* RCMP::DECODER::GetFrame(unsigned int GoalFrame)
{
    if(!m_codec)
    {
        if(!m_FirstChunk) m_IData.m_GetDataFunc(this,m_IData.m_Streamer,&m_FirstChunk);
        if(!m_codec) return 0;
    }
    return m_codec->GetFrame(GoalFrame);
}

void RCMP::DECODER::ReleaseFrame(FRAME* frame)
{
    m_codec->ReleaseFrame(frame);
}

RCMP::CODEC_IDATA* RCMP::DECODER::GetCodecIData()
{
    return &m_IData;
}

RCMP::CHUNK* RCMP::DECODER::GetChunk()
{
    if(m_FirstChunk)
    {
        CHUNK* chunk=m_FirstChunk;
        m_FirstChunk=0;
        return chunk;
    }
    CHUNK* chunk;
    m_IData.m_GetDataFunc(this,m_IData.m_Streamer,&chunk);
    return chunk;
}

void RCMP::DECODER::ReleaseChunk(CHUNK* chunk)
{
    m_IData.m_ReleaseDataFunc(this,m_IData.m_Streamer,chunk);
}
