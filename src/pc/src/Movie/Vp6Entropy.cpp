#include "Vp6Decoder.hpp"
#include <cstdint>
#include <cstring>
#include <new>
#if defined(_MSC_VER)
#include <CpuInstructions.h>
#endif

extern const short VP6_DcQuant[64] = {
    47,47,47,47,45,43,43,43,43,43,42,41,41,40,40,40,
    40,35,35,35,35,33,33,33,33,32,32,32,27,27,26,26,
    25,25,24,24,23,23,19,19,19,19,18,18,17,16,16,16,
    16,16,15,11,11,11,10,10,9,8,7,5,3,3,2,2,
};

extern const unsigned int dequant_index[64] = {
    0,1,8,16,9,2,3,10,17,24,32,25,18,11,4,5,
    12,19,26,33,40,48,41,34,27,20,13,6,7,14,21,28,
    35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,
    58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63,
};

extern const unsigned int transIndexMmx[64] = {
    0,8,1,2,9,16,24,17,10,3,32,11,18,25,4,12,
    5,26,19,40,33,34,41,48,27,6,13,20,28,21,14,7,
    56,49,42,35,43,50,57,36,15,22,29,30,23,44,37,58,
    51,59,38,45,52,31,60,53,46,39,47,54,61,62,55,63,
};

extern const unsigned int transIndexSse2[64] = {
    0,8,1,2,9,16,24,17,10,3,4,11,18,25,32,40,
    33,26,19,12,5,6,13,20,27,34,41,48,56,49,42,35,
    28,21,14,7,15,22,29,36,43,50,57,58,51,44,37,30,
    23,31,38,45,52,59,60,53,46,39,47,54,61,62,55,63,
};

namespace {
const unsigned int VP6_QThreshTable[64] = {
    94,92,90,88,86,82,78,74,70,66,62,58,54,53,52,51,
    50,49,48,47,46,45,44,43,42,40,39,37,36,35,34,33,
    32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,
    16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,
};
const unsigned int VP6_UvQThreshTable[64] = {
    94,92,90,88,86,82,78,74,70,66,62,58,54,53,52,51,
    50,49,48,47,46,45,44,43,42,40,39,37,36,35,34,33,
    32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,
    16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,
};
const short VP6_UvDcQuant[64] = {
    47,47,47,47,45,43,43,43,43,43,42,41,41,40,40,40,
    40,35,35,35,35,33,33,33,33,32,32,32,27,27,26,26,
    25,25,24,24,23,23,19,19,19,19,18,18,17,16,16,16,
    16,16,15,11,11,11,10,10,9,8,7,5,3,3,2,2,
};
const unsigned int transIndexC[64] = {
    0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,
    16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,
    32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,
    48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,
};
const unsigned int quantizationOrder[64] = {
    0,1,5,6,14,15,27,28,2,4,7,13,16,26,29,42,
    3,8,12,17,25,30,41,43,9,11,18,24,31,40,44,53,
    10,19,23,32,39,45,52,54,20,22,33,38,46,51,55,60,
    21,34,37,47,50,56,59,61,35,36,48,49,57,58,62,63,
};

}

bool HasSse2Transform()
{
#if defined(_MSC_VER)
    int regs[4];
    CpuInstructions::Identify(regs,0);
    const int vendor[3] = {regs[1],regs[3],regs[2]};
    if (std::memcmp(vendor,"GenuineIntel",12) && std::memcmp(vendor,"AuthenticAMD",12))
        return false;
    CpuInstructions::Identify(regs,1);
    return (static_cast<unsigned int>(regs[3]) & (1u<<26)) != 0;
#else
    return (__builtin_cpu_is("intel") || __builtin_cpu_is("amd")) && __builtin_cpu_supports("sse2");
#endif
}

namespace {
void VP6_BuildQuantIndex_Generic(QUANTIZER* qi)
{
    qi->transIndex = transIndexC;
    for (unsigned int i=0; i<64; ++i)
        qi->quant_index[dequant_index[i]] = static_cast<unsigned char>(i);
}

const unsigned int* TransformOrder;

void VP6_BuildQuantIndex(QUANTIZER* qi)
{
    if (!TransformOrder)
        return VP6_BuildQuantIndex_Generic(qi);
    qi->transIndex = TransformOrder;
    for (unsigned int i=0; i<64; ++i)
        qi->quant_index[qi->transIndex[quantizationOrder[i]]] = static_cast<unsigned char>(i);
}

void VP6_init_dequantizer(QUANTIZER* qi,unsigned int Vp3VersionNo)
{
    const unsigned int index = qi->FrameQIndex;
    for (int i=1; i<64; ++i)
        qi->dequant_coeffs[0][qi->quant_index[i]] = static_cast<short>(VP6_QThreshTable[index]*4);
    qi->dequant_coeffs[0][0] = static_cast<short>(VP6_DcQuant[index]*4);
    for (int uv=1; uv<64; ++uv)
        qi->dequant_coeffs[1][qi->quant_index[uv]] = static_cast<short>(VP6_UvQThreshTable[index]*4);
    qi->dequant_coeffs[1][0] = static_cast<short>(VP6_UvDcQuant[index]*4);
}

void DeleteQuantizerBuffers(QUANTIZER* qi)
{
    for (int i=0; i<2; ++i)
    {
        if (qi->dequant_coeffsAlloc[i]) Vp6::Free(qi->dequant_coeffsAlloc[i]);
        qi->dequant_coeffsAlloc[i] = 0;
        qi->dequant_coeffs[i] = 0;
    }
}

int AllocateQuantizerBuffers(QUANTIZER* qi)
{
    DeleteQuantizerBuffers(qi);
    for (int i=0; i<2; ++i)
    {
        short* memory = static_cast<short*>(Vp6::Alloc(64*sizeof(short)+32));
        qi->dequant_coeffsAlloc[i] = memory;
        if (!memory)
        {
            DeleteQuantizerBuffers(qi);
            return 0;
        }
        const std::uintptr_t aligned = (reinterpret_cast<std::uintptr_t>(memory)+31u) & ~std::uintptr_t(31);
        qi->dequant_coeffs[i] = reinterpret_cast<short*>(aligned);
    }
    return 1;
}

unsigned int ReadBigEndianWord(const unsigned char* buffer)
{
    return (static_cast<unsigned int>(buffer[0])<<24) | (static_cast<unsigned int>(buffer[1])<<16)
        | (static_cast<unsigned int>(buffer[2])<<8) | buffer[3];
}

void ShiftDecoder(BOOL_CODER* br)
{
    br->range <<= 1;
    br->value <<= 1;
    if (--br->count == 0)
    {
        br->value |= br->buffer[br->pos++];
        br->count = 8;
    }
}
}

void VP6_DMachineSpecificConfig()
{
    TransformOrder = HasSse2Transform() ? transIndexSse2 : transIndexMmx;
}

void VP6_InitQTables(QUANTIZER* qi,unsigned char Vp3VersionNo)
{
    std::memcpy(qi->QThreshTable,VP6_QThreshTable,sizeof(VP6_QThreshTable));
}

void VP6_UpdateQ(QUANTIZER* qi,unsigned int version)
{
    if (qi->QThreshTable[qi->FrameQIndex] != qi->LastQuantizerValue)
    {
        qi->LastQuantizerValue = qi->ThisFrameQuantizerValue;
        VP6_BuildQuantIndex(qi);
        VP6_init_dequantizer(qi,version);
    }
}

void VP6_DeleteQuantizer(QUANTIZER** qi)
{
    if (!*qi) return;
    DeleteQuantizerBuffers(*qi);
    Vp6::Free(*qi);
    *qi = 0;
}

QUANTIZER* VP6_CreateQuantizer()
{
    void* data = Vp6::Alloc(sizeof(QUANTIZER));
    if (!data) return 0;
    QUANTIZER* qi = ::new (data) QUANTIZER;
    std::memset(qi,0,sizeof(*qi));
    if (!AllocateQuantizerBuffers(qi)) VP6_DeleteQuantizer(&qi);
    return qi;
}

void VP6_StartDecode(BOOL_CODER* bc,unsigned char* buffer)
{
    bc->lowvalue = 0;
    bc->range = 255;
    bc->count = 8;
    bc->buffer = buffer;
    bc->value = ReadBigEndianWord(buffer);
    bc->pos = 4;
}

void VP6_StopDecode(BOOL_CODER* bc) {}

int VP6_DecodeBool(BOOL_CODER* br,int probability)
{
    const unsigned int split = 1u + (((br->range-1u)*static_cast<unsigned int>(probability))>>8);
    const unsigned int threshold = split<<24;
    const int bit = br->value >= threshold;
    if (bit)
    {
        br->range -= split;
        br->value -= threshold;
    }
    else br->range = split;
    while (br->range < 128) ShiftDecoder(br);
    return bit;
}

int VP6_DecodeBool128(BOOL_CODER* br)
{
    const unsigned int split = (br->range+1u)>>1;
    const unsigned int threshold = split<<24;
    const int bit = br->value >= threshold;
    if (bit)
    {
        br->range -= split;
        br->value -= threshold;
    }
    else br->range = split;
    ShiftDecoder(br);
    return bit;
}

unsigned int VP6_bitread(BOOL_CODER* br,int bits)
{
    unsigned int result = 0;
    while (bits > 0)
    {
        --bits;
        result |= static_cast<unsigned int>(VP6_DecodeBool128(br)) << (bits & 31);
    }
    return result;
}

int VP6_DecodeValue(BOOL_CODER* bc,int bits)
{
    return static_cast<int>(VP6_bitread(bc,bits));
}

unsigned int VP6_bitread1(BOOL_CODER* br)
{
    return VP6_DecodeBool128(br);
}

void InitHeaderBuffer(FRAME_HEADER* Header,unsigned char* Buffer)
{
    Header->buffer = Buffer;
    Header->value = ReadBigEndianWord(Buffer);
    Header->bits_available = 32;
    Header->pos = 4;
}

unsigned int ReadHeaderBits(FRAME_HEADER* Header,unsigned int BitsRequired)
{
    unsigned int available = Header->bits_available;
    unsigned int value = Header->value;
    unsigned int RetVal = 0;
    if (available < BitsRequired)
    {
        BitsRequired -= available;
        RetVal = (value >> ((32u-available)&31u)) << (BitsRequired&31u);
        value = ReadBigEndianWord(Header->buffer+Header->pos);
        Header->pos += 4;
        available = 32;
    }
    Header->bits_available = static_cast<int>(available-BitsRequired);
    Header->value = value << (BitsRequired&31u);
    return RetVal | (value >> ((32u-BitsRequired)&31u));
}

void VP6_SetFrameType(PB_INSTANCE* pbi,unsigned char FrType)
{
    pbi->FrameType = FrType;
}

unsigned char VP6_GetFrameType(PB_INSTANCE* pbi)
{
    return pbi->FrameType;
}

namespace {
void SetScale(unsigned int fragments,unsigned int output,unsigned int& scale,unsigned int& ratio)
{
    if (fragments >= output) { scale = 1; ratio = 1; }
    else if (5*fragments >= 4*output) { scale = 5; ratio = 4; }
    else if (5*fragments >= 3*output) { scale = 5; ratio = 3; }
    else { scale = 2; ratio = 1; }
}

int LoadFrameHeader(PB_INSTANCE* pbi)
{
    FRAME_HEADER* Header = &pbi->Header;
    pbi->FrameType = static_cast<unsigned char>(ReadHeaderBits(Header,1));
    const unsigned char DctQMask = static_cast<unsigned char>(ReadHeaderBits(Header,6));
    pbi->MultiStream = ReadHeaderBits(Header,1);
    CONFIG_TYPE& config = pbi->Configuration;
    if (!pbi->FrameType)
    {
        pbi->Vp3VersionNo = static_cast<unsigned char>(ReadHeaderBits(Header,5));
        pbi->VpProfile = static_cast<unsigned char>(ReadHeaderBits(Header,2));
        if (pbi->Vp3VersionNo > 7) return 0;
        VP6_InitQTables(pbi->quantizer,pbi->Vp3VersionNo);
        config.Interlaced = ReadHeaderBits(Header,1);
    }
    const int byteCount = pbi->FrameType ? 1 : 2;
    if (!pbi->MultiStream && pbi->VpProfile)
        VP6_StartDecode(&pbi->br,Header->buffer+byteCount);
    else
    {
        VP6_StartDecode(&pbi->br,Header->buffer+byteCount+2);
        pbi->Buff2Offset = ReadHeaderBits(Header,16);
    }

    BOOL_CODER* br = &pbi->br;
    if (!pbi->FrameType)
    {
        SetPPInterlacedMode(pbi->postproc,config.Interlaced);
        if (config.Interlaced) SetDeInterlaceMode(pbi->postproc,pbi->DeInterlaceMode);
        const unsigned int VFragments = VP6_bitread(br,8)*2;
        const unsigned int HFragments = VP6_bitread(br,8)*2;
        const unsigned int OutputVFragments = VP6_bitread(br,8)*2;
        const unsigned int OutputHFragments = VP6_bitread(br,8)*2;
        if (!config.HRatio) config.HRatio = 1;
        if (!config.VRatio) config.VRatio = 1;
        const unsigned int previousWidth = (8*pbi->HFragments*config.HScale)/config.HRatio;
        const unsigned int previousHeight = (8*pbi->VFragments*config.VScale)/config.VRatio;
        config.ExpandedFrameWidth = 8*OutputHFragments;
        config.ExpandedFrameHeight = 8*OutputVFragments;
        SetScale(VFragments,OutputVFragments,config.VScale,config.VRatio);
        SetScale(HFragments,OutputHFragments,config.HScale,config.HRatio);
        const unsigned int width = (8*HFragments*config.HScale)/config.HRatio;
        const unsigned int height = (8*VFragments*config.VScale)/config.VRatio;
        pbi->ScaleWidth = width;
        pbi->ScaleHeight = height;
        config.ScalingMode = VP6_bitread(br,2);
        if (VFragments != pbi->VFragments || HFragments != pbi->HFragments)
        {
            config.VideoFrameWidth = HFragments*8;
            config.VideoFrameHeight = VFragments*8;
            VP6_InitFrameDetails(pbi);
        }
        if (pbi->ScaleBuffer && (previousWidth != width || previousHeight != height))
        {
            const unsigned int z = (pbi->OutputWidth+32)*(pbi->OutputHeight+32);
            std::memset(pbi->ScaleBuffer,0,z);
            std::memset(pbi->ScaleBuffer+z,128,z/2);
        }
        if (pbi->VpProfile)
        {
            if (VP6_DecodeBool(br,128))
            {
                pbi->PredictionFilterMode = 2;
                pbi->PredictionFilterVarThresh = VP6_bitread(br,5)<<5;
                pbi->PredictionFilterMvSizeThresh = static_cast<unsigned char>(VP6_bitread(br,3));
            }
            else pbi->PredictionFilterMode = static_cast<unsigned char>(VP6_DecodeBool(br,128));
        }
    }
    else
    {
        pbi->RefreshGoldenFrame = VP6_DecodeBool(br,128);
        if (pbi->VpProfile)
        {
            pbi->UseLoopFilter = static_cast<unsigned char>(VP6_DecodeBool(br,128));
            if (pbi->UseLoopFilter)
                pbi->UseLoopFilter = static_cast<unsigned char>((pbi->UseLoopFilter<<1)|VP6_DecodeBool(br,128));
        }
    }
    pbi->UseHuffman = VP6_DecodeBool(br,128);
    pbi->quantizer->FrameQIndex = DctQMask;
    pbi->quantizer->ThisFrameQuantizerValue = pbi->quantizer->QThreshTable[DctQMask];
    VP6_UpdateQ(pbi->quantizer,pbi->Vp3VersionNo);
    return 1;
}
}

int VP6_LoadFrame(PB_INSTANCE* pbi)
{
    return LoadFrameHeader(pbi) != 0;
}
