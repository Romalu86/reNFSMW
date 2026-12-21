#include "MovieRuntime.hpp"
#include "Vp6Decoder.hpp"
#include "../../../indep/libs/allocator/1.5.0/include/allocator/iallocator.h"
#include "../../../indep/src/EAXSound/RealStream/src/stream.hpp"
#include <cstdint>
#include <new>
#if defined(__MINGW32__) && defined(__i386__)
#include <cfenv>
#elif defined(_MSC_VER) || defined(__MINGW32__)
#include <float.h>
#else
#include <fpu_control.h>
#endif

namespace
{
    class MyAllocator  : public EA::Allocator::IAllocator
    {
        int mRefcount;
        int mHighWater;
        int mMemUsage;
        int mAllocCount;
    public:
        MyAllocator() : mRefcount(1),mHighWater(0),mMemUsage(0),mAllocCount(0) {}
        void* Alloc(unsigned int size,const EA::TagValuePair&) 
        {
            mMemUsage+=size;
            if (mMemUsage>mHighWater) mHighWater=mMemUsage;
            ++mAllocCount;
            unsigned int* block=static_cast<unsigned int*>(RCMP::rcmp_sys.AllocMemFunc("MyAllocator::Alloc",
                size+sizeof(unsigned int),0,4,RCMP::rcmp_sys.m_DefaultMemDir));
            *block=size;
            return block+1;
        }
        void Free(void* address,unsigned int) 
        {
            unsigned int* block=static_cast<unsigned int*>(address)-1;
            mMemUsage-=*block;
            RCMP::rcmp_sys.FreeMemFunc(block);
        }
        int AddRef()  { return ++mRefcount; }
        int Release() 
        {
            const int remaining=--mRefcount;
            if (!remaining) delete this;
            return remaining;
        }
    };
    static_assert(sizeof(MyAllocator)==20);
    MyAllocator myalloc;

    unsigned int GetChunkType(RCMP::CHUNK* Chunk)
    {
        if (!Chunk) return 0x4D56304Bu;
        const unsigned char* p=static_cast<const unsigned char*>(Chunk->GetDataToDecode());
        return (static_cast<unsigned int>(p[0])<<24)|(p[1]<<16)|(p[2]<<8)|p[3];
    }

    unsigned int ReadWord(const unsigned char*& cursor)
    {
        const unsigned int result=cursor[0]|(cursor[1]<<8);
        cursor+=2;
        return result;
    }

    unsigned int ReadDword(const unsigned char*& cursor)
    {
        const unsigned int low=ReadWord(cursor);
        return low|(ReadWord(cursor)<<16);
    }
}

namespace RCON
{
    struct DLNode
    {
        DLNode *Next,*Prev;

        void Mark(std::uintptr_t state)
        {
            Next=Prev=reinterpret_cast<DLNode*>(state);
        }
        DLNode() { Mark(3); }
        ~DLNode() { Mark(7); }
        void Remove()
        {
            Prev->Next=Next;
            Next->Prev=Prev;
            Mark(11);
        }
        void AddBefore(DLNode* node)
        {
            node->Next=this;
            node->Prev=Prev;
            Prev->Next=node;
            Prev=node;
        }
    };
    template<typename T> struct TDLNode : DLNode {};
    template<typename T>
    class TDLList
    {
        DLNode HeadNode;
    public:
        TDLList() { HeadNode.Next=HeadNode.Prev=&HeadNode; }
        bool IsEmpty() const { return HeadNode.Next==&HeadNode; }
        void AddHead(T* node) { HeadNode.Next->AddBefore(node); }
        void AddTail(T* node) { HeadNode.AddBefore(node); }
        T* RemoveHead()
        {
            DLNode* node=HeadNode.Next;
            node->Remove();
            return static_cast<T*>(node);
        }
    };
}

class VP6_FRAME : public RCMP::FRAME, public RCON::TDLNode<VP6_FRAME>
{
public:
    int m_ReferenceCount;
    VP6_FRAME(unsigned int Width,unsigned int Height)
        : FRAME(RCMP::FRAME_VP6,MovieRuntime::CreateYuvMovieShape(Width,Height,true)),m_ReferenceCount(0) {}
    ~VP6_FRAME()
    {
        if (GetShape()) FreeMovieShape(GetShape());
    }
    static void operator delete(void* block) { RCMP::rcmp_sys.FreeMemFunc(block); }
};

static_assert(sizeof(VP6_FRAME)==20);

int RCMP_global_VP6_skipK;
int RCMP_global_VP6_skipK_frameNo;

namespace RCMP
{
    bool VP6_CODEC_is_chunk_for_codec(unsigned int type)
    {
        return type==0x4D563046u || type==0x4D56304Bu;
    }
}

class VP6_CODEC_INTERNAL  : public RCMP::CODEC
{
    PB_INSTANCE* m_pPB_INST;
    int m_Width,m_Height,m_YPlaneSize,m_UVPlaneSize;
    float m_FrameRate;
    int m_FirstTime;
    unsigned int m_CurrentFrameNumber;
    RCON::TDLList<VP6_FRAME> m_UsedFrames,m_FreeFrames;
    RCMP::DECODER* m_Decoder;

    void CreateFrame(unsigned int Width,unsigned int Height);
    VP6_FRAME* GetFrameFromList();
    void GetNextChunk(RCMP::CHUNK** NextChunk);
    void ReleaseChunk(RCMP::CHUNK* Chunk);
    VP6_FRAME* DecodeChunk(RCMP::CHUNK* NextChunk);

public:
    VP6_CODEC_INTERNAL();
    ~VP6_CODEC_INTERNAL() ;
    RCMP::DETECTED_USABILITY_ENUM Init(RCMP::DECODER* Decoder,RCMP::CHUNK*) ;
    unsigned int GetCurrentFrameNumber()  { return m_CurrentFrameNumber; }
    float GetFrameRate()  { return m_FrameRate; }
    RCMP::FRAME* GetFrame(unsigned int GoalFrame) ;
    void ReleaseFrame(RCMP::FRAME* Frame) ;
};

static_assert(sizeof(VP6_CODEC_INTERNAL)==56);

VP6_CODEC_INTERNAL::VP6_CODEC_INTERNAL()
    : m_pPB_INST(0),m_Width(0),m_Height(0),m_YPlaneSize(0),m_UVPlaneSize(0),
      m_FrameRate(0.0f),m_FirstTime(1)
{
    RCMP_global_VP6_skipK_frameNo=-1;
    RCMP_global_VP6_skipK=0;
    Vp6::SetAllocator(&myalloc);
    VP6_VPInitLibrary();
}

VP6_CODEC_INTERNAL::~VP6_CODEC_INTERNAL()
{
    while (!m_UsedFrames.IsEmpty()) delete m_UsedFrames.RemoveHead();
    while (!m_FreeFrames.IsEmpty()) delete m_FreeFrames.RemoveHead();
    VP6_StopDecoder(&m_pPB_INST);
    VP6_VPDeInitLibrary();
}

RCMP::DETECTED_USABILITY_ENUM VP6_CODEC_INTERNAL::Init(RCMP::DECODER* Decoder,RCMP::CHUNK*)
{
    m_CurrentFrameNumber=0;
    m_Decoder=Decoder;
    return RCMP::USEABLE;
}

void VP6_CODEC_INTERNAL::GetNextChunk(RCMP::CHUNK** NextChunk)
{
    *NextChunk=m_Decoder->GetChunk();
    ++m_CurrentFrameNumber;
}

void VP6_CODEC_INTERNAL::ReleaseChunk(RCMP::CHUNK* Chunk)
{
    if (Chunk) m_Decoder->ReleaseChunk(Chunk);
}

void VP6_CODEC_INTERNAL::CreateFrame(unsigned int Width,unsigned int Height)
{
    void* storage=RCMP::rcmp_sys.AllocMemFunc("",sizeof(VP6_FRAME),0,0,RCMP::rcmp_sys.m_DefaultMemDir);
    m_FreeFrames.AddHead(storage ? ::new(storage) VP6_FRAME(Width,Height) : 0);
}

VP6_FRAME* VP6_CODEC_INTERNAL::GetFrameFromList()
{
    if (m_FreeFrames.IsEmpty())
    {
        MovieRuntime::ReportCodecError("VP6_CODEC_INTERNAL::GetFrameFromList() out of frames did you call CODEC::ReleaseFrame( FRAME *Frame )\n");
        return 0;
    }
    VP6_FRAME* Frame=m_FreeFrames.RemoveHead();
    m_UsedFrames.AddTail(Frame);
    Frame->m_ReferenceCount=1;
    return Frame;
}

void VP6_CODEC_INTERNAL::ReleaseFrame(RCMP::FRAME* frame)
{
    VP6_FRAME* Frame=static_cast<VP6_FRAME*>(frame);
    if (--Frame->m_ReferenceCount<=0)
    {
        Frame->Remove();
        m_FreeFrames.AddTail(Frame);
    }
}

VP6_FRAME* VP6_CODEC_INTERNAL::DecodeChunk(RCMP::CHUNK* NextChunk)
{
#if defined(__MINGW32__) && defined(__i386__)
    // The i386 C environment exposes the x87 control word independently
    // of MXCSR. Only the precision field changes during VP6 decoding.
    const unsigned short precisionMask=0x0300;
    const unsigned short doublePrecision=0x0200;
    std::fenv_t environment;
    std::fegetenv(&environment);
    const unsigned short original=environment.__control_word;
    environment.__control_word=static_cast<unsigned short>((original & ~precisionMask) | doublePrecision);
    std::fesetenv(&environment);
#elif defined(_MSC_VER) || defined(__MINGW32__)
    const unsigned int original=_control87(0,0);
    _control87(_PC_53,_MCW_PC);
#else
    fpu_control_t original;
    _FPU_GETCW(original);
    fpu_control_t precision=(original&~_FPU_EXTENDED)|_FPU_DOUBLE;
    _FPU_SETCW(precision);
#endif
    VP6_FRAME* CurFrame=GetFrameFromList();
    RealShape::Shape* CurShp=CurFrame->GetShape();
    unsigned char* pBuf=static_cast<unsigned char*>(NextChunk->GetDataToDecode())+sizeof(STREAMCHUNKHDR);
    VP6_DecodeFrameToYUV(m_pPB_INST,pBuf,NextChunk->GetSizeOfDataToDecode()-sizeof(STREAMCHUNKHDR),m_Width,m_Height);
    YUV_BUFFER_CONFIG yuv;
    VP6_GetYUVConfig(m_pPB_INST,&yuv);
    const int bytes=(m_Width+96)*(m_Height+96)*3/2;
    CurShp->GetTexture()->SetData(yuv.YBufferStart,bytes);
    CurShp->GetTexture()->SetWidth(static_cast<unsigned short>(m_Width));
    CurShp->GetTexture()->SetHeight(static_cast<unsigned short>(m_Height));
#if defined(__MINGW32__) && defined(__i386__)
    // Keep the status flags produced by the decoder.
    std::fegetenv(&environment);
    environment.__control_word=original;
    std::fesetenv(&environment);
#elif defined(_MSC_VER) || defined(__MINGW32__)
    _control87(original,0xFFFFFu);
#else
    _FPU_SETCW(original);
#endif
    return CurFrame;
}

RCMP::FRAME* VP6_CODEC_INTERNAL::GetFrame(unsigned int GoalFrame)
{
    RCMP::CHUNK* NextChunk;
    GetNextChunk(&NextChunk);
    if (m_FirstTime)
    {
        const unsigned char* src=static_cast<const unsigned char*>(NextChunk->GetDataToDecode())+sizeof(STREAMCHUNKHDR);
        ReadDword(src);
        m_Width=ReadWord(src);
        m_Height=ReadWord(src);
        ReadDword(src);
        ReadDword(src);
        const unsigned int frameRateNumerator=ReadDword(src);
        const unsigned int frameRateDenominator=ReadWord(src);
        m_YPlaneSize=m_Width*m_Height;
        m_UVPlaneSize=m_YPlaneSize>>2;
        m_FrameRate=static_cast<float>(static_cast<double>(frameRateNumerator)/frameRateDenominator);
        const int frames=static_cast<int>(m_Decoder->GetCodecIData()->m_MaxFramesOutstanding+1);
        for (int i=0;i<frames;++i) CreateFrame(m_Width,m_Height);
        m_FirstTime=0;
        VP6_StartDecoder(&m_pPB_INST,m_Width,m_Height);
        VP6_SetPbParam(m_pPB_INST,PBC_SET_POSTPROC,0);
        ReleaseChunk(NextChunk);
        GetNextChunk(&NextChunk);
    }
    else
    {
        const int frameslate=static_cast<int>(GoalFrame-m_CurrentFrameNumber);
        if (frameslate>16)
        {
            ++RCMP_global_VP6_skipK;
            RCMP_global_VP6_skipK_frameNo=m_CurrentFrameNumber;
            do
            {
                ReleaseChunk(NextChunk);
                GetNextChunk(&NextChunk);
            } while (GetChunkType(NextChunk)!=0x4D56304Bu);
        }
        else if (frameslate>0 && NextChunk && RCMP::VP6_CODEC_is_chunk_for_codec(GetChunkType(NextChunk)))
        {
            unsigned char* pBuf=static_cast<unsigned char*>(NextChunk->GetDataToDecode())+sizeof(STREAMCHUNKHDR);
            VP6_DecodeFrameToYUV(m_pPB_INST,pBuf,NextChunk->GetSizeOfDataToDecode()-sizeof(STREAMCHUNKHDR),m_Width,m_Height);
            ReleaseChunk(NextChunk);
            GetNextChunk(&NextChunk);
        }
    }
    if (!NextChunk) return 0;
    VP6_FRAME* CurFrame=DecodeChunk(NextChunk);
    ReleaseChunk(NextChunk);
    return CurFrame;
}

RCMP::CODEC* MovieRuntime::CreateMotionVideoCodec()
{
    void* storage=RCMP::rcmp_sys.AllocMemFunc("",sizeof(VP6_CODEC_INTERNAL),0,0,RCMP::rcmp_sys.m_DefaultMemDir);
    return storage ? ::new(storage) VP6_CODEC_INTERNAL : 0;
}
