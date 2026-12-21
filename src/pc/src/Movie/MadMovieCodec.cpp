#if defined(_MSC_VER) && _MSC_VER == 1310 && !defined(_WIN32_WINNT)
#define _WIN32_WINNT 0x0400
#endif
#include "MovieRuntime.hpp"
#include "../RealCorePrint.hpp"
#include "../../../indep/src/EAXSound/RealStream/src/stream.hpp"
#include <cstdint>
#include <cstring>
#include <new>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <float.h>
#if _MSC_VER >= 1400
#include <intrin.h>
#endif
#else
#include <csignal>
#endif

namespace {
void PrintMovieAlert(const char* format,...)
{
    std::va_list args;
    va_start(args,format);
    PrintFormattedChannel(2,format,args);
    va_end(args);
}
}

void MovieRuntime::ReportCodecError(const char* text)
{
    PrintMovieAlert("ERROR: %s",text);
#if defined(_WIN32)
    if (IsDebuggerPresent()) __debugbreak();
    else DebugBreak();
#else
    std::raise(SIGTRAP);
#endif
}

namespace {
typedef std::uint8_t Byte;
typedef std::uint32_t Word;
typedef std::int32_t SignedWord;

// The low bit of the prefix selects the sign. The stored prefix is left
// aligned and names the positive member of each pair.
struct Codeword
{
    std::uint16_t prefix;
    Byte length;
    Byte run;
    Byte magnitude;
};

const Codeword commonCodes[] = {
    {0xc000, 3,  0,  1}, {0x6000, 4,  1,  1}, {0x4000, 5,  0,  2}, {0x5000, 5,  2,  1},
    {0x2800, 6,  0,  3}, {0x3800, 6,  3,  1}, {0x3000, 6,  4,  1}, {0x1800, 7,  1,  2},
    {0x1c00, 7,  5,  1}, {0x1400, 7,  6,  1}, {0x1000, 7,  7,  1}, {0x0c00, 8,  0,  4},
    {0x0800, 8,  2,  2}, {0x0e00, 8,  8,  1}, {0x0a00, 8,  9,  1}, {0x2600, 9,  0,  5},
    {0x2100, 9,  0,  6}, {0x2500, 9,  1,  3}, {0x2400, 9,  3,  2}, {0x2700, 9, 10,  1},
    {0x2300, 9, 11,  1}, {0x2200, 9, 12,  1}, {0x2000, 9, 13,  1}, {0x0280, 11,  0,  7},
    {0x0300, 11,  1,  4}, {0x02c0, 11,  2,  3}, {0x03c0, 11,  4,  2}, {0x0240, 11,  5,  2},
    {0x0380, 11, 14,  1}, {0x0340, 11, 15,  1}, {0x0200, 11, 16,  1}, {0x01d0, 13,  0,  8},
    {0x0180, 13,  0,  9}, {0x0130, 13,  0, 10}, {0x0100, 13,  0, 11}, {0x01b0, 13,  1,  5},
    {0x0140, 13,  2,  4}, {0x01c0, 13,  3,  3}, {0x0120, 13,  4,  3}, {0x01e0, 13,  6,  2},
    {0x0150, 13,  7,  2}, {0x0110, 13,  8,  2}, {0x01f0, 13, 17,  1}, {0x01a0, 13, 18,  1},
    {0x0190, 13, 19,  1}, {0x0170, 13, 20,  1}, {0x0160, 13, 21,  1},
};

const Codeword extendedCodes[] = {
    {0xd000, 6,  0, 12}, {0xc800, 6,  0, 13}, {0xc000, 6,  0, 14}, {0xb800, 6,  0, 15},
    {0xb000, 6,  1,  6}, {0xa800, 6,  1,  7}, {0xa000, 6,  2,  5}, {0x9800, 6,  3,  4},
    {0x9000, 6,  5,  3}, {0x8800, 6,  9,  2}, {0x8000, 6, 10,  2}, {0xf800, 6, 22,  1},
    {0xf000, 6, 23,  1}, {0xe800, 6, 24,  1}, {0xe000, 6, 25,  1}, {0xd800, 6, 26,  1},
    {0x7c00, 7,  0, 16}, {0x7800, 7,  0, 17}, {0x7400, 7,  0, 18}, {0x7000, 7,  0, 19},
    {0x6c00, 7,  0, 20}, {0x6800, 7,  0, 21}, {0x6400, 7,  0, 22}, {0x6000, 7,  0, 23},
    {0x5c00, 7,  0, 24}, {0x5800, 7,  0, 25}, {0x5400, 7,  0, 26}, {0x5000, 7,  0, 27},
    {0x4c00, 7,  0, 28}, {0x4800, 7,  0, 29}, {0x4400, 7,  0, 30}, {0x4000, 7,  0, 31},
    {0x3000, 8,  0, 32}, {0x2e00, 8,  0, 33}, {0x2c00, 8,  0, 34}, {0x2a00, 8,  0, 35},
    {0x2800, 8,  0, 36}, {0x2600, 8,  0, 37}, {0x2400, 8,  0, 38}, {0x2200, 8,  0, 39},
    {0x2000, 8,  0, 40}, {0x3e00, 8,  1,  8}, {0x3c00, 8,  1,  9}, {0x3a00, 8,  1, 10},
    {0x3800, 8,  1, 11}, {0x3600, 8,  1, 12}, {0x3400, 8,  1, 13}, {0x3200, 8,  1, 14},
    {0x1300, 9,  1, 15}, {0x1200, 9,  1, 16}, {0x1100, 9,  1, 17}, {0x1000, 9,  1, 18},
    {0x1400, 9,  6,  3}, {0x1a00, 9, 11,  2}, {0x1900, 9, 12,  2}, {0x1800, 9, 13,  2},
    {0x1700, 9, 14,  2}, {0x1600, 9, 15,  2}, {0x1500, 9, 16,  2}, {0x1f00, 9, 27,  1},
    {0x1e00, 9, 28,  1}, {0x1d00, 9, 29,  1}, {0x1c00, 9, 30,  1}, {0x1b00, 9, 31,  1},
};

const int transformScale[64] = {
    8192, 5906, 6270, 6967, 8192, 10426, 15137, 29692,
    5906, 4258, 4520, 5023, 5906, 7517, 10913, 21407,
    6270, 4520, 4799, 5332, 6270, 7980, 11585, 22725,
    6967, 5023, 5332, 5925, 6967, 8867, 12873, 25251,
    8192, 5906, 6270, 6967, 8192, 10426, 15137, 29692,
    10426, 7517, 7980, 8867, 10426, 13270, 19266, 37791,
    15137, 10913, 11585, 12873, 15137, 19266, 27969, 54864,
    29692, 21407, 22725, 25251, 29692, 37791, 54864, 107619,
};

const Byte zigzag[64] = {
    0, 8, 1, 2, 9, 16, 24, 17,
    10, 3, 4, 11, 18, 25, 32, 40,
    33, 26, 19, 12, 5, 6, 13, 20,
    27, 34, 41, 48, 56, 49, 42, 35,
    28, 21, 14, 7, 15, 22, 29, 36,
    43, 50, 57, 58, 51, 44, 37, 30,
    23, 31, 38, 45, 52, 59, 60, 53,
    46, 39, 47, 54, 61, 62, 55, 63,
};

const Byte quantization[64] = {
    8, 16, 19, 22, 26, 27, 29, 34,
    16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38,
    22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48,
    26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69,
    27, 29, 35, 38, 46, 56, 69, 83,
};

struct RunLevel
{
    int length;
    int run;
    int level;
};

struct DecoderTables
{
    RunLevel first[512];
    RunLevel longCode[256];
    RunLevel longestCode[256];
    RunLevel motion[64];
    Byte clip[512];

    static void Expand(RunLevel* table,int lookahead,int prefix,int length,const Codeword& code)
    {
        const int count = 1 << (lookahead-length);
        for (int i=0; i<count; ++i)
        {
            { const RunLevel value = {length,code.run,code.magnitude}; table[prefix+i] = value; }
            { const RunLevel value = {length,code.run,-code.magnitude}; table[prefix+count+i] = value; }
        }
    }

    DecoderTables()
    {
        for (int i=-256; i<255; ++i)
        {
            const int value = i < -128 ? -128 : (i>127 ? 127 : i);
            clip[i&511] = static_cast<Byte>(value+128);
        }
        first[0].length = 15;
        for (int i=1; i<8; ++i) first[i].length = 31;
        for (int i=8; i<16; ++i) first[i].length = 47;
        for (int i=256; i<384; ++i) first[i].length = 63;
        for (unsigned int index=0; index<sizeof(commonCodes)/sizeof(commonCodes[0]); ++index)
        {
            const Codeword& code=commonCodes[index];
            if (code.prefix & 0xfc00)
                Expand(first,9,code.prefix>>7,code.length,code);
            else
                Expand(longCode,8,code.prefix>>2,code.length-6,code);
        }
        for (unsigned int index=0; index<sizeof(extendedCodes)/sizeof(extendedCodes[0]); ++index)
        {
            const Codeword& code=extendedCodes[index];
            if (code.prefix & 0x8000)
                Expand(longCode,8,code.prefix>>10,code.length+2,code);
            else
                Expand(longestCode,8,code.prefix>>7,code.length-1,code);
        }
        for (int i=0; i<32; ++i) { const RunLevel value = {1,0,0}; motion[i] = value; }
        for (int i=0; i<16; ++i)
        {
            { const RunLevel value = {6,0,i+1}; motion[32+i] = value; }
            { const RunLevel value = {6,0,i-16}; motion[48+i] = value; }
        }
    }
};

const DecoderTables& Tables()
{
    static const DecoderTables tables;
    return tables;
}

class MadBitStream
{
    const Byte* next;
    Word window;
    int available;

    Word ReadWord()
    {
        const Word value = next[0] | (Word(next[1])<<8);
        next += 2;
        return value;
    }

public:
    explicit MadBitStream(const Byte* source) : next(source), available(32)
    {
        window = ReadWord()<<16;
        window |= ReadWord();
    }

    Word Peek(int count) const { return window>>(32-count); }

    void Consume(int count)
    {
        window <<= count;
        available -= count;
        if (available<16)
        {
            window |= ReadWord()<<(16-available);
            available += 16;
        }
    }

    Word Read(int count)
    {
        const Word value = Peek(count);
        Consume(count);
        return value;
    }
};

// Fixed-point sums keep the low 32 bits, including after a wrap.
Word Rescale(Word value,int scale)
{
    const std::int64_t product = std::int64_t(static_cast<SignedWord>(value))*scale;
    return static_cast<Word>((product+32768)>>16);
}

Word Rotate(Word value)
{
    const std::int64_t product = std::int64_t(static_cast<SignedWord>(value))*1518500250;
    return static_cast<Word>(product>>32)*2u;
}

Word RoundTransform(double value)
{
    const double rounded = value + 6755399441055744.0;
    Word low;
    std::memcpy(&low,&rounded,sizeof(low));
    return low;
}

void InverseLine(const Word* in,Word* out,int step,bool checkAC)
{
    if (checkAC && !(in[1]|in[2]|in[3]|in[4]|in[5]|in[6]|in[7]))
    {
        for (int i=0; i<8; ++i) out[i*step] = in[0];
        return;
    }

    const Word inner = in[3]+in[5];
    const Word outer = in[1]+in[7];
    const double a = static_cast<SignedWord>(in[5]-in[3]);
    const double b = static_cast<SignedWord>(in[1]-in[7]);
    const double common = (a+b)*0.3826834261417389f;
    const Word odd3 = RoundTransform(a*0.5411961078643799f+common);
    const Word difference = RoundTransform(b*1.3065630197525024f-common);
    const Word rotOdd = Rotate(outer-inner);
    const Word odd2 = odd3+rotOdd;
    const Word odd1 = difference+rotOdd;
    const Word odd0 = difference+inner+outer;

    const Word rotEven = Rotate(in[2]-in[6]);
    const Word evenSide = in[2]+in[6]+rotEven;
    const Word even0 = in[0]+in[4]+evenSide;
    const Word even1 = in[0]-in[4]+rotEven;
    const Word even2 = in[0]-in[4]-rotEven;
    const Word even3 = in[0]+in[4]-evenSide;
    out[0] = even0+odd0;
    out[step] = even1+odd1;
    out[step*2] = even2+odd2;
    out[step*3] = even3+odd3;
    out[step*4] = even3-odd3;
    out[step*5] = even2-odd2;
    out[step*6] = even1-odd1;
    out[step*7] = even0-odd0;
}

void InverseTransform(const Word* coefficients,Word* output,int stride)
{
    Word transposed[64];
    for (int i=0; i<8; ++i) InverseLine(coefficients+8*i,transposed+i,8,true);
    for (int i=0; i<8; ++i) InverseLine(transposed+8*i,output+i*stride,1,false);
}

struct ImagePlanes
{
    Byte* y;
    Byte* firstChroma;
    Byte* secondChroma;

    explicit ImagePlanes(RCMP::FRAME* frame,int width,int height)
    {
        const int size = width*height;
        y = static_cast<Byte*>(frame->GetShape()->GetTexture()->GetData());
        firstChroma = y+size;
        secondChroma = y+(size*5)/4;
    }
};

class MadPicture
{
    const DecoderTables& tables;
    MadBitStream bits;
    bool inter;
    Word scale[64];

    int MotionValue()
    {
        const RunLevel& code = tables.motion[bits.Peek(6)];
        bits.Consume(code.length);
        return code.level;
    }

    bool ReadCoefficient(RunLevel& code)
    {
        code = tables.first[bits.Peek(9)];
        if (code.length>9)
        {
            if (code.length<16)
            {
                bits.Consume(9);
                code = tables.longestCode[bits.Peek(8)];
            }
            else if (code.length<32)
            {
                bits.Consume(6);
                code = tables.longCode[bits.Peek(8)];
            }
            else if (code.length<48)
            {
                bits.Consume(6);
                const Word escape = bits.Peek(16);
                { const RunLevel value = {16,static_cast<int>(escape&63),static_cast<int>(escape>>6)}; code = value; }
                if (code.level>=512) code.level -= 1024;
            }
            else
            {
                bits.Consume(2);
                return false;
            }
        }
        bits.Consume(code.length);
        return true;
    }

    void DecodeBlock(Word* dest,int stride)
    {
        Word coefficients[64]={};
        coefficients[0] = static_cast<Word>(static_cast<std::int8_t>(bits.Read(8)))*scale[0];
        int position = 1;
        RunLevel code;
        while (ReadCoefficient(code))
        {
            position += code.run;
            const int index = zigzag[position++];
            coefficients[index] = static_cast<Word>(code.level)*scale[index];
        }
        if (position==1)
        {
            for (int row=0; row<8; ++row)
                for (int col=0; col<8; ++col)
                    dest[row*stride+col] = coefficients[0];
        }
        else InverseTransform(coefficients,dest,stride);
    }

    void CopyPrediction(Word* dest,int stride,const Byte* source,int pitch)
    {
        const int adjustment = 2*MotionValue()-128;
        for (int row=0; row<8; ++row)
            for (int col=0; col<8; ++col)
                dest[row*stride+col] = static_cast<Word>(source[row*pitch+col]+adjustment)<<16;
    }

    void WritePlane(Byte* dest,int pitch,const Word* samples,int side) const
    {
        for (int row=0; row<side; ++row)
            for (int col=0; col<side; ++col)
                dest[row*pitch+col] = tables.clip[(samples[row*side+col]>>16)&511u];
    }

public:
    MadPicture(const Byte* source,bool predicted,int quantizer)
        : tables(Tables()),bits(source),inter(predicted)
    {
        scale[0] = Rescale(8u<<16,transformScale[0]);
        for (int i=1; i<64; ++i)
            scale[i] = Rescale(static_cast<Word>(quantization[i]*quantizer)<<13,transformScale[i]);
    }

    void DecodeMacroblock(const ImagePlanes* previous,const ImagePlanes& output,int width,int x,int y)
    {
        const int halfWidth = width/2;
        const int luma = y*width+x;
        const int chroma = (y*width)/4+x/2;
        Word predicted = 0;
        int motionLuma = 0;
        int motionChroma = 0;
        if (inter)
        {
            if (bits.Peek(2)==0) bits.Consume(2);
            else
            {
                if (bits.Peek(1))
                {
                    bits.Consume(1);
                    predicted = 0x3ff;
                }
                else predicted = bits.Read(8);
                const int dx = MotionValue();
                const int dy = MotionValue();
                motionLuma = dx+dy*width;
                motionChroma = (dx>>1)+(dy>>1)*halfWidth;
            }
        }

        Word luminance[16*16];
        Word chrominance[2][8*8];
        for (int i=0; i<4; ++i)
        {
            const int col = (i&1)*8;
            const int row = (i>>1)*8;
            Word* block = luminance+row*16+col;
            if (predicted&(1u<<i))
                CopyPrediction(block,16,previous->y+(luma+motionLuma+row*width+col),width);
            else DecodeBlock(block,16);
        }
        for (int i=0; i<2; ++i)
        {
            if (predicted&(16u<<i))
            {
                const Byte* plane = i ? previous->secondChroma : previous->firstChroma;
                CopyPrediction(chrominance[i],8,plane+(chroma+motionChroma),halfWidth);
            }
            else DecodeBlock(chrominance[i],8);
        }
        WritePlane(output.y+luma,width,luminance,16);
        WritePlane(output.firstChroma+chroma,halfWidth,chrominance[0],8);
        WritePlane(output.secondChroma+chroma,halfWidth,chrominance[1],8);
    }
};

namespace MadTag
{
enum Value
{
    Key = 'M' | ('A'<<8) | ('D'<<16) | ('k'<<24),
    Reference = 'M' | ('A'<<8) | ('D'<<16) | ('m'<<24),
    Disposable = 'M' | ('A'<<8) | ('D'<<16) | ('e'<<24)
};
}

MadTag::Value ChunkTag(RCMP::CHUNK* chunk)
{
    if (!chunk) return MadTag::Key;
    const STREAMCHUNKHDR* envelope = static_cast<const STREAMCHUNKHDR*>(chunk->GetDataToDecode());
    return static_cast<MadTag::Value>(envelope->type);
}

class MadPacket
{
    const Byte* cursor;

    template<class T>
    T Read()
    {
        T value;
        std::memcpy(&value,cursor,sizeof(value));
        cursor += sizeof(value);
        return value;
    }

public:
    SignedWord framePeriod;
    int width;
    int height;
    int quantizer;

    explicit MadPacket(RCMP::CHUNK* chunk)
        : cursor(static_cast<const Byte*>(chunk->GetDataToDecode()))
    {
        Read<STREAMCHUNKHDR>();
        Read<Word>();
        framePeriod = Read<SignedWord>();
        width = Read<std::uint16_t>();
        height = Read<std::uint16_t>();
        Read<Byte>();
        quantizer = Read<std::int8_t>();
        Read<std::uint16_t>();
    }

    const Byte* Payload() const { return cursor; }
};

void* AllocateMadObject(std::size_t size)
{
    RCMP::RCMP_SYSTEM& system = RCMP::rcmp_sys;
    return system.AllocMemFunc("",static_cast<int>(size),0,0,system.m_DefaultMemDir);
}

struct FrameLink
{
    FrameLink* next;
    FrameLink* previous;

    FrameLink() : next(this),previous(this) {}

    void Remove()
    {
        previous->next = next;
        next->previous = previous;
    }

    void LinkAfter(FrameLink* node)
    {
        previous = node;
        next = node->next;
        node->next = this;
        next->previous = this;
    }
};

struct MadFrame : RCMP::FRAME, FrameLink
{
    int references;

    MadFrame(int width,int height)
        : FRAME(RCMP::FRAME_MAD,MovieRuntime::CreateYuvMovieShape(width,height)),references(0) {}

    ~MadFrame()
    {
        if (GetShape()) FreeMovieShape(GetShape());
    }

    static void* operator new(std::size_t bytes) noexcept { return AllocateMadObject(bytes); }
    static void operator delete(void* memory) noexcept { RCMP::rcmp_sys.FreeMemFunc(memory); }
};

class MAD_CODEC_INTERNAL : public RCMP::CODEC
{
    float frameRate;
    SignedWord framePeriod;
    int firstPicture;
    int width;
    int height;
    MadFrame* reference;
    Word frameNumber;
    FrameLink active;
    FrameLink available;
    RCMP::DECODER* decoder;

    RCMP::CHUNK* NextChunk()
    {
        RCMP::CHUNK* chunk = decoder->GetChunk();
        ++frameNumber;
        return chunk;
    }

    void ReleaseChunk(RCMP::CHUNK* chunk)
    {
        if (chunk) decoder->ReleaseChunk(chunk);
    }

    static void ClearFrames(FrameLink& list)
    {
        while (list.next!=&list)
        {
            MadFrame* frame = static_cast<MadFrame*>(list.next);
            frame->Remove();
            delete frame;
        }
    }

    MadFrame* AcquireFrame(int references,const char* error)
    {
        if (available.next==&available)
        {
            MovieRuntime::ReportCodecError(error);
            return 0;
        }
        MadFrame* frame = static_cast<MadFrame*>(available.next);
        frame->Remove();
        frame->LinkAfter(active.previous);
        frame->references = references;
        return frame;
    }

    MadFrame* CreateIorP()
    {
        return AcquireFrame(2,"MAD_CODEC_INTERNAL::CreateIorP() out of frames did you call CODEC::ReleaseFrame( FRAME *Frame )\n");
    }

    MadFrame* CreateB()
    {
        return AcquireFrame(1,"MAD_CODEC_INTERNAL::CreateB() out of frames did you call CODEC::ReleaseFrame( FRAME *Frame )\n");
    }

    void InitializePicture(const MadPacket& packet)
    {
        framePeriod = packet.framePeriod;
        frameRate = static_cast<float>(1000.0/(static_cast<double>(framePeriod)*(1.0f/65535.0f)));
        width = packet.width;
        height = packet.height;
        const int count = static_cast<int>(decoder->GetCodecIData()->m_MaxFramesOutstanding+1);
        for (int i=0; i<count; ++i)
        {
            MadFrame* frame = new MadFrame(width,height);
            frame->LinkAfter(&available);
        }
        firstPicture = 0;
    }

    MadFrame* Decode(RCMP::CHUNK* chunk)
    {
        MadPacket packet(chunk);
        if (firstPicture) InitializePicture(packet);
#if defined(_MSC_VER) && defined(_M_IX86)
        const unsigned previousControl = _control87(0,0);
        _control87(_PC_53,_MCW_PC);
#endif
        const MadTag::Value tag = ChunkTag(chunk);
        if (tag==MadTag::Key && reference)
        {
            ReleaseFrame(reference);
            reference = 0;
        }

        MadFrame* frame = tag==MadTag::Key || tag==MadTag::Reference ? CreateIorP() : CreateB();
        MadPicture picture(packet.Payload(),tag!=MadTag::Key,packet.quantizer);
        const ImagePlanes output(frame,width,height);
        struct Rows { static void Decode(MadPicture& picture,const ImagePlanes& output,int width,int height,const ImagePlanes* source) {
            for (int y=0; y<height; y+=16)
                for (int x=0; x<width; x+=16)
                    picture.DecodeMacroblock(source,output,width,x,y);
        } };
        if (reference)
        {
            const ImagePlanes previous(reference,width,height);
            Rows::Decode(picture,output,width,height,&previous);
        }
        else Rows::Decode(picture,output,width,height,0);
#if defined(_MSC_VER) && defined(_M_IX86)
        _control87(previousControl,0x000fffff);
#endif
        if (tag==MadTag::Reference && reference) ReleaseFrame(reference);
        if (tag==MadTag::Reference || tag==MadTag::Key) reference = frame;
        return frame;
    }

public:
    MAD_CODEC_INTERNAL() : firstPicture(1) {}

    ~MAD_CODEC_INTERNAL() 
    {
        ClearFrames(active);
        ClearFrames(available);
    }

    RCMP::DETECTED_USABILITY_ENUM Init(RCMP::DECODER* owner,RCMP::CHUNK*) 
    {
        frameNumber = 0;
        reference = 0;
        decoder = owner;
        return RCMP::USEABLE;
    }

    RCMP::FRAME* GetFrame(unsigned int requested) 
    {
        RCMP::CHUNK* chunk = NextChunk();
        if (!firstPicture)
        {
            const int skip = static_cast<int>(requested-frameNumber);
            if (skip>2)
            {
                do
                {
                    ReleaseChunk(chunk);
                    chunk = NextChunk();
                } while (ChunkTag(chunk)!=MadTag::Key);
            }
            else
            {
                for (int i=0; i<skip; ++i)
                {
                    if (ChunkTag(chunk)==MadTag::Disposable)
                    {
                        ReleaseChunk(chunk);
                        chunk = NextChunk();
                    }
                }
            }
        }
        if (chunk)
        {
            MadFrame* frame = Decode(chunk);
            ReleaseChunk(chunk);
            return frame;
        }
        if (reference)
        {
            ReleaseFrame(reference);
            reference = 0;
        }
        return 0;
    }

    unsigned int GetCurrentFrameNumber()  { return frameNumber; }
    float GetFrameRate()  { return frameRate; }

    void ReleaseFrame(RCMP::FRAME* released) 
    {
        MadFrame* frame = static_cast<MadFrame*>(released);
        if (--frame->references<=0)
        {
            frame->Remove();
            frame->LinkAfter(available.previous);
        }
    }
};

static_assert(sizeof(MadFrame)==20,"MAD frame allocation");
static_assert(sizeof(MAD_CODEC_INTERNAL)==52,"MAD codec allocation");
}

RCMP::CODEC* MovieRuntime::CreateMadMovieCodec()
{
    void* memory = AllocateMadObject(sizeof(MAD_CODEC_INTERNAL));
    return memory ? ::new (memory) MAD_CODEC_INTERNAL : 0;
}
