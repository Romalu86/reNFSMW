#include "../../bware/inc/bware.hpp"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

struct LZHeader
{
    unsigned int ID;
    unsigned char Version;
    unsigned char HeaderSize;
    unsigned short Flags;
    unsigned int UncompressedSize;
    unsigned int CompressedSize;
};

// Every offset here is read/written by PC 0064DA50/0064DB10.
struct JLZHash
{
    int Offset;
    unsigned char* pData;
    JLZHash* pPrev;
    JLZHash* pNext;
};
class JLZHashPool
{
public:
    JLZHash* pPool;
    JLZHash** pHead;
    int PoolSize;
    JLZHashPool(int size);
    ~JLZHashPool();
    void Update(unsigned char* data, int offset);
    JLZHash* FindList(unsigned char* data);
};

struct HUFFMemStruct { char* ptr; int len; };
// Field names are from the PS2 type record; PC accesses establish these offsets.
// The PC allocator at 00650098 requests exactly 0x31EC bytes.
struct HuffEncodeContext
{
    unsigned char qleapcode[256];     // PC +0000
    unsigned int count[768];         // +0100
    unsigned int bitnum[17];         // +0D00
    unsigned int repbits[252];       // +0D44
    unsigned int repbase[252];       // +1134
    unsigned int tree_left[520];     // +1524
    unsigned int tree_right[520];    // +1D44
    unsigned int bitsarray[256];     // +2564
    unsigned int patternarray[256];  // +2964
    unsigned int masks[17];          // +2D64
    unsigned int packbits;           // +2DA8
    unsigned int workpattern;        // +2DAC
    unsigned char* buffer;           // +2DB0
    unsigned char* bufptr;           // +2DB4
    int flen;                       // +2DB8
    unsigned int csum;               // +2DBC
    unsigned int mostbits;           // +2DC0
    unsigned int codes;              // +2DC4
    unsigned int chainused;          // +2DC8
    unsigned int clue;               // +2DCC
    unsigned int dclue;              // +2DD0
    unsigned int clues;              // +2DD4
    unsigned int dclues;             // +2DD8
    int mindelta;                   // +2DDC
    int maxdelta;                   // +2DE0
    unsigned int plen;               // +2DE4
    unsigned int ulen;               // +2DE8
    unsigned int sortptr[256];       // +2DEC
};
static_assert(sizeof(LZHeader) == 16, "PC LZ header");
static_assert(sizeof(JLZHash) == 16, "PC JLZ hash entry");
static_assert(sizeof(HuffEncodeContext) == 0x31EC, "PC HUFF allocation");
static_assert(offsetof(HuffEncodeContext, repbits) == 0xD44, "PC repbits");
static_assert(offsetof(HuffEncodeContext, clue) == 0x2DCC, "PC clue");

// Original forward declarations; all internal HUFF dependencies are defined below.
int HUFF_decode(void* destination, const void* source);
int HUFF_encode(void* destination, const void* source, int size);
int HUFFDecompress(unsigned char* source, unsigned char* destination);

// PC 0064D9B0..0064DA00. PS2 Compare__FPUcT0i.
 static int Compare(unsigned char* first, unsigned char* second, int size)
{
    int count = 0;
    while (count + 3 < size)
    {
        if (*reinterpret_cast<unsigned int*>(first + count) != *reinterpret_cast<unsigned int*>(second + count)) break;
        count += 4;
    }
    while (count < size && first[count] == second[count]) ++count;
    return count;
}

// PC 0064DA00..0064DA14. PS2 ShortMove__FPUcT0i.
 static void ShortMove(unsigned char* destination, unsigned char* source, int size)
{
    int count = 0;
    do { destination[count] = source[count]; ++count; } while (count < size);
}

// PC 0065AF70..0065AFC1. PS2 __11JLZHashPooli.
JLZHashPool::JLZHashPool(int WindowSize)
{
    PoolSize = WindowSize;
    pPool = static_cast<JLZHash*>(malloc(static_cast<unsigned int>(WindowSize) * 16));
    pHead = static_cast<JLZHash**>(malloc(0x8000));
    memset(pPool, 0, static_cast<unsigned int>(PoolSize) * 16);
    memset(pHead, 0, 0x8000);
}

// PC 0065AFD0..0065AFE9. PS2 _$_11JLZHashPool.
JLZHashPool::~JLZHashPool()
{
    free(pPool);
    free(pHead);
}

// PC 0064DA20..0064DA41. PS2 GetTableHash__FPUc.
 static int GetTableHash(unsigned char* data)
{
    return static_cast<int>(((((static_cast<unsigned int>(data[2]) << 4) ^ data[1]) << 4) ^ data[0]) * 0xFFFFFE5Fu & 0x1FFFu);
}

// PC 0064DA50..0064DB07. PS2 Update__11JLZHashPoolPUci.
void JLZHashPool::Update(unsigned char* data, int offset)
{
    JLZHash* entry = &pPool[offset % PoolSize];
    if (entry->pData)
    {
        if (entry->pNext) entry->pNext->pPrev = entry->pPrev;
        if (entry->pPrev) entry->pPrev->pNext = entry->pNext;
        int oldHash = static_cast<int>(((((static_cast<unsigned int>(entry->pData[2]) << 4) ^ entry->pData[1]) << 4) ^ entry->pData[0]) * 0xFFFFFE5Fu & 0x1FFFu);
        if (pHead[oldHash] == entry) pHead[oldHash] = entry->pNext;
    }
    entry->pData = data;
    entry->Offset = offset;
    int hash = GetTableHash(data);
    entry->pPrev = 0;
    entry->pNext = pHead[hash];
    pHead[hash] = entry;
    if (entry->pNext) entry->pNext->pPrev = entry;
}

// PC 0064DB10..0064DB40. PS2 FindList__11JLZHashPoolPUc.
JLZHash* JLZHashPool::FindList(unsigned char* pData)
{
    return pHead[GetTableHash(pData)];
}

// PC 0065AFF0..0065B343. PS2 JLZCompress__FPUciT0.
int JLZCompress(unsigned char* source, int size, unsigned char* destination)
{
    JLZHashPool pool(0x810);
    LZHeader* header = reinterpret_cast<LZHeader*>(destination);
    header->ID = 0x5A4C444Au;
    header->Version = 2;
    header->HeaderSize = 16;
    header->Flags = 0;
    header->UncompressedSize = size;
    header->CompressedSize = 0;
    unsigned char* output = destination + 16;
    unsigned char* flagLocation = output++;
    unsigned char* distanceFlagLocation = output++;
    unsigned short flags = 0xFF00;
    unsigned short distanceFlags = 0xFF00;
    int offset = 0;
    int originalSize = size;
    int steps = 0;
    int progress = 0;
    JLZHash* entry;
    JLZHash* best;
    int maximum, length, matched, distance;
    while (size >= 0)
    {
        maximum = 0x1002;
        if (size < maximum) maximum = size;
        best = 0;
        length = 2;
        for (entry = pool.FindList(source); entry && length < 0x1002; entry = entry->pNext)
        {
            matched = Compare(source, entry->pData, maximum);
            if (matched > length && (matched <= 0x22 || offset - entry->Offset < 0x10 || length <= 0x22))
            {
                length = matched;
                best = entry;
            }
        }
        if (length > 2)
        {
            distance = offset - best->Offset - 1;
            flags >>= 1;
            if (distance >= 16)
            {
                if (length > 34) length = 34;
                distanceFlags = static_cast<unsigned short>((distanceFlags >> 1) & 0x7F7F);
                output[0] = static_cast<unsigned char>(((distance - 16) >> 3 & 0xE0) | (length - 3));
                output[1] = static_cast<unsigned char>(distance - 16);
            }
            else
            {
                distanceFlags >>= 1;
                output[0] = static_cast<unsigned char>(((length - 3) >> 4 & 0xF0) | distance);
                output[1] = static_cast<unsigned char>(length - 3);
            }
            output += 2;
            size -= length;
            do { pool.Update(source++, offset++); } while (--length);
        }
        else
        {
            pool.Update(source, offset);
            *output++ = *source++;
            flags = static_cast<unsigned short>((flags >> 1) & 0x7F7F);
            ++offset;
            --size;
        }
        if (flags < 0x100)
        {
            *flagLocation = static_cast<unsigned char>(flags);
            flagLocation = output++;
            flags = 0xFF00;
        }
        if (distanceFlags < 0x100)
        {
            *distanceFlagLocation = static_cast<unsigned char>(distanceFlags);
            distanceFlagLocation = output++;
            distanceFlags = 0xFF00;
        }
        if ((++steps & 0x1FFF) == 0)
        {
            int value = 10 - static_cast<int>(static_cast<unsigned int>(size) * 10u) / originalSize;
            if (value != progress) progress = value;
        }
    }
    while (flags & 0xFF00) flags >>= 1;
    *flagLocation = static_cast<unsigned char>(flags);
    while (distanceFlags & 0xFF00) distanceFlags >>= 1;
    *distanceFlagLocation = static_cast<unsigned char>(distanceFlags);
    header->CompressedSize = static_cast<unsigned int>(output - destination);
    return static_cast<int>(header->CompressedSize);
}

// PC 0064DB40..0064DC91. PS2 JLZDecompress__FPUcT0.
int JLZDecompress(unsigned char* source, unsigned char* destination)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(source);
    if (header->ID != 0x5A4C444Au || header->Version != 2) return 0;
    unsigned char* input = source + 16;
    unsigned char* output = destination;
    unsigned char* end = destination + header->UncompressedSize;
    short flags = *input++ | 0x100;
    short distanceFlags = *input++ | 0x100;
    int remaining = static_cast<int>(header->CompressedSize - 18);
    while (remaining)
    {
        if (flags & 1)
        {
            if (distanceFlags & 1)
            {
                int length = ((input[0] & ~15) << 4 | input[1]) + 3;
                int distance = (input[0] & 15) + 1;
                ShortMove(output, output-distance, length);
                output += length;
                input += 2;
                remaining -= 2;
                distanceFlags >>= 1;
            }
            else
            {
                int distance = ((input[0] & ~31) << 3 | input[1]) + 17;
                int length = (input[0] & 31) + 3;
                ShortMove(output, output-distance, length);
                output += length;
                input += 2;
                remaining -= 2;
                distanceFlags >>= 1;
            }
        }
        else
        {
            if (output < end) *output++ = *input++;
            --remaining;
        }
        flags >>= 1;
        if (flags == 1) { flags = *input++ | 0x100; --remaining; }
        if (distanceFlags == 1) { distanceFlags = *input++ | 0x100; --remaining; }
    }
    return static_cast<int>(header->UncompressedSize);
}



// PC 0064E940..0064E9F4. PS2 HUFF_writebits__FP17HuffEncodeContextP13HUFFMemStructUiUi.
static void HUFF_writebits(HuffEncodeContext* context, HUFFMemStruct* memory, unsigned int pattern, unsigned int bits)
{
    while (bits > 16)
    {
        HUFF_writebits(context, memory, pattern >> 16, bits - 16);
        bits = 16;
    }
    context->packbits += bits;
    context->workpattern += (context->masks[bits] & pattern) << (24 - context->packbits);
    while (context->packbits > 7)
    {
        memory->ptr[memory->len] = static_cast<unsigned char>(context->workpattern >> 16);
        ++memory->len;
        context->workpattern <<= 8;
        context->packbits -= 8;
        ++context->plen;
    }
}

// PC 0064EA00..0064EA55. PS2 HUFF_treechase__FP17HuffEncodeContextUiUi.
void HUFF_treechase(HuffEncodeContext* context, unsigned int node, unsigned int depth)
{
    while (node >= 256)
    {
        ++depth;
        HUFF_treechase(context, context->tree_left[node], depth);
        node = context->tree_right[node];
    }
    context->bitsarray[node] = depth;
}

// PC 0064EBF0..0064EC9E. PS2 HUFF_minrep__FP17HuffEncodeContextUiUi.
static int HUFF_minrep(HuffEncodeContext* EC, unsigned int remaining, unsigned int r)
{
    if (r)
    {
        int result = HUFF_minrep(EC, remaining, r - 1);
        if (EC->count[EC->clue + r])
        {
            unsigned int quotient = remaining / r;
            int candidate = static_cast<int>(static_cast<unsigned int>(HUFF_minrep(EC, remaining - quotient * r, r - 1)) + EC->bitsarray[EC->clue + r] * quotient);
            return candidate < result ? candidate : result;
        }
        return result;
    }
    int result=0;
    if (remaining) {
        result=20;
        if (remaining<252)
            result=static_cast<int>(EC->bitsarray[EC->clue] + 2 * EC->repbits[remaining] + 3);
    }
    return result;
}

// PC 0064ECA0..0064EDFC. PS2 HUFF_writenum__FP17HuffEncodeContextP13HUFFMemStructUi.
static void HUFF_writenum(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int num)
{
    unsigned int bits;
    unsigned int base;
    if (num < 0xFC) { bits = EC->repbits[num]; base = EC->repbase[num]; }
    else if (num < 0x1FC) { bits = 6; base = 0xFC; }
    else if (num < 0x3FC) { bits = 7; base = 0x1FC; }
    else if (num < 0x7FC) { bits = 8; base = 0x3FC; }
    else if (num < 0xFFC) { bits = 9; base = 0x7FC; }
    else if (num < 0x1FFC) { bits = 10; base = 0xFFC; }
    else if (num < 0x3FFC) { bits = 11; base = 0x1FFC; }
    else if (num < 0x7FFC) { bits = 12; base = 0x3FFC; }
    else if (num < 0xFFFC) { bits = 13; base = 0x7FFC; }
    else if (num < 0x1FFFC) { bits = 14; base = 0xFFFC; }
    else if (num < 0x3FFFC) { bits = 15; base = 0x1FFFC; }
    else if (num < 0x80000) { bits = 16; base = 0x3FFFC; }
    else if (num < 0x100000) { bits = 17; base = 0x80000; }
    else { bits = 18; base = 0x100000; }
    HUFF_writebits(EC, dest, 1, bits + 1);
    HUFF_writebits(EC, dest, num - base, bits + 2);
}

// PC 0064EE00..0064EE5A. PS2 HUFF_writeexp__FP17HuffEncodeContextP13HUFFMemStructUi.
static void HUFF_writeexp(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int code)
{
    HUFF_writebits(EC, dest, EC->patternarray[EC->clue], EC->bitsarray[EC->clue]);
    unsigned int bits = EC->repbits[0];
    unsigned int base = EC->repbase[0];
    HUFF_writebits(EC, dest, 1, bits + 1);
    HUFF_writebits(EC, dest, 0u - base, bits + 2);
    HUFF_writebits(EC, dest, code, 9);
}

// PC 0064EE60..0064EE97. PS2 HUFF_writecode__FP17HuffEncodeContextP13HUFFMemStructUi.
static void HUFF_writecode(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int code)
{
    if (code == EC->clue) HUFF_writeexp(EC, dest, code);
    else HUFF_writebits(EC, dest, EC->patternarray[code], EC->bitsarray[code]);
}

// PC 0064EEA0..0064EFC4. PS2 HUFF_init__FP17HuffEncodeContext.
static void HUFF_init(HuffEncodeContext* context)
{
    for (unsigned int i = 0; i < 4; ++i) { context->repbits[i] = 0; context->repbase[i] = 0; }
    for (; i < 12; ++i) { context->repbits[i] = 1; context->repbase[i] = 4; }
    for (; i < 28; ++i) { context->repbits[i] = 2; context->repbase[i] = 12; }
    for (; i < 60; ++i) { context->repbits[i] = 3; context->repbase[i] = 28; }
    for (; i < 124; ++i) { context->repbits[i] = 4; context->repbase[i] = 60; }
    for (; i < 252; ++i) { context->repbits[i] = 5; context->repbase[i] = 124; }
}





// PC 00650120..0065015A. PS2 HUFFCompress__FPUciT0.
int HUFFCompress(unsigned char* pSrc, int Size, unsigned char* pDest)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(pDest);
    header->ID = 0x46465548u;
    header->Version = 1;
    header->HeaderSize = 16;
    header->Flags = 0;
    header->UncompressedSize = Size;
    header->CompressedSize = HUFF_encode(pDest + 16, pSrc, Size);
    return static_cast<int>(header->CompressedSize + 16);
}

// PC 00650160..00650195. PS2 RAWDecompress__FPUcT0.
int RAWDecompress(unsigned char* source, unsigned char* destination)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(source);
    if (header->ID != 0x57574152u || header->Version != 1) return 0;
    memcpy(destination, source + 16, header->UncompressedSize);
    return static_cast<int>(header->UncompressedSize);
}

// PC 006501A0..006501E2. PS2 RAWCompress__FPUciT0.
int RAWCompress(unsigned char* pSrc, int Size, unsigned char* pDest)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(pDest);
    header->UncompressedSize = Size;
    header->CompressedSize = Size;
    header->ID = 0x57574152u;
    header->Version = 1;
    header->HeaderSize = 16;
    header->Flags = 0;
    memcpy(pDest + 16, pSrc, static_cast<unsigned int>(Size));
    return static_cast<int>(header->CompressedSize + 16);
}

// PC 006501F0..006502E9. PS2 OldLZDecompress__FPUcT0.
unsigned int OldLZDecompress(unsigned char* p_src_first, unsigned char* p_dst_first)
{
    if (!p_src_first || !p_dst_first) return 0;
    LZHeader* header = reinterpret_cast<LZHeader*>(p_src_first);
    unsigned int compressed_size=header->CompressedSize;
    if (header->ID != 0x504D4F43u) return 0;
    unsigned char* input = p_src_first + 16;
    unsigned char* output = p_dst_first;
    unsigned char* end = p_src_first + compressed_size;
    unsigned char* max16 = end - 32;
    unsigned int flags = 1;
    if (header->Flags == 1)
    {
        unsigned int size = compressed_size - 16;
        memcpy(output, input, size);
        return size;
    }
    while (input != end)
    {
        if (flags == 1) { flags = *input++ | 0x10000; flags |= *input++ << 8; }
        int batch = max16 < input ? 1 : 16;
        do
        {
            if (flags & 1)
            {
                int first = *input++;
                unsigned char* match = output - (((first & 0xF0) << 4) | *input++);
                *output++ = *match++;
                *output++ = *match++;
                *output++ = *match++;
                for (first &= 15; first; --first) *output++ = *match++;
            }
            else *output++ = *input++;
            flags >>= 1;
        } while (--batch);
    }
    return static_cast<unsigned int>(output - p_dst_first);
}

// PC 006502F0..006502F9. PS2 LZGetMaxCompressedSize__FUi.
unsigned int LZGetMaxCompressedSize(unsigned int size) { return size * 2 + 18; }

// PC 00650300..00650301. PS2 LZByteSwapHeader__FP8LZHeader.
void LZByteSwapHeader(LZHeader*) {}

// PC 00650310..0065034F. PS2 LZValidHeader__FP8LZHeader.
int LZValidHeader(LZHeader* header)
{
    switch (header->ID)
    {
    case 0x57574152u:
    case 0x46465548u:
    case 0x504D4F43u:
        return header->Version == 1;
    case 0x5A4C444Au:
        return header->Version == 2;
    default:
        return 0;
    }
}

// PC 0065B350..0065B3FC. PS2 LZCompress__FPUcUiT0.
unsigned int LZCompress(unsigned char* pSrc, unsigned int sourceSize, unsigned char* pDst)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(pDst);
    header->ID = 0x46465548u;
    header->Version = 1;
    header->HeaderSize = 16;
    header->Flags = 0;
    header->UncompressedSize = sourceSize;
    header->CompressedSize = HUFF_encode(pDst + 16, pSrc, static_cast<int>(sourceSize));
    unsigned int huffSize = header->CompressedSize + 16;
    unsigned int jlzSize = JLZCompress(pSrc, static_cast<int>(sourceSize), pDst);
    if (huffSize > jlzSize) return jlzSize;
    header->UncompressedSize = sourceSize;
    header->Flags = 0;
    header->HeaderSize = 16;
    header->Version = 1;
    if (huffSize > sourceSize + 16)
    {
        header->CompressedSize = sourceSize;
        header->ID = 0x57574152u;
        memcpy(pDst + 16, pSrc, sourceSize);
        return header->CompressedSize + 16;
    }
    header->ID = 0x46465548u;
    header->CompressedSize = HUFF_encode(pDst + 16, pSrc, static_cast<int>(sourceSize));
    return header->CompressedSize + 16;
}

// PC 00650350..006503B7. PS2 LZDecompress__FPUcT0.
unsigned int LZDecompress(unsigned char* pSrc, unsigned char* pDst)
{
    if (!pSrc || !pDst) return 0;
    switch (reinterpret_cast<LZHeader*>(pSrc)->ID)
    {
    case 0x504D4F43u: return OldLZDecompress(pSrc, pDst);
    case 0x46465548u: return HUFFDecompress(pSrc, pDst);
    case 0x57574152u: return RAWDecompress(pSrc, pDst);
    case 0x5A4C444Au: return JLZDecompress(pSrc, pDst);
    default: return 0;
    }
}

// PC 0064EA60..0064EBEE. PS2 HUFF_maketree__FP17HuffEncodeContext.
static void HUFF_maketree(HuffEncodeContext* EC)
{
    unsigned int weights[258], symbols[258];
    weights[0] = 0;
    unsigned int count = 1;
    for (unsigned int code = 0; code < 256; ++code)
    {
        EC->bitsarray[code] = 99;
        if (EC->count[code])
        {
            weights[count] = EC->count[code];
            symbols[count++] = code;
        }
    }
    EC->codes = count - 1;
    if (count <= 2)
    {
        HUFF_treechase(EC, symbols[count - 1], 1);
        return;
    }
    unsigned int node = 256;
    do
    {
        unsigned int scan = count - 2;
        unsigned int highIndex = count - 1, lowIndex = scan;
        unsigned int high = weights[highIndex], low = weights[lowIndex];
        if (high < low)
        {
            low = high; lowIndex = highIndex;
            high = weights[scan]; highIndex = scan;
        }
        while (scan)
        {
            --scan;
            while (weights[scan] > high) --scan;
            if (scan)
            {
                high = weights[scan]; highIndex = scan;
                if (high <= low)
                {
                    high = low; highIndex = lowIndex;
                    low = weights[scan]; lowIndex = scan;
                }
            }
        }
        EC->tree_left[node] = symbols[highIndex];
        EC->tree_right[node] = symbols[lowIndex];
        weights[highIndex] = high + low;
        symbols[highIndex] = node++;
        --count;
        weights[lowIndex] = weights[count];
        symbols[lowIndex] = symbols[count];
    } while (count > 2);
    HUFF_treechase(EC, node - 1, 0);
}

// PC 0064EFD0..0064F9F7. PS2 HUFF_analysis__FP17HuffEncodeContextUiUi.
static void HUFF_analysis(HuffEncodeContext* context, unsigned int options, unsigned int maximumBits)
{
    memset(context->count, 0, sizeof(context->count));
    unsigned int previous = 256, checksum = 0, threshold = 0;
    unsigned char* input = context->buffer;
    while (input < context->bufptr)
    {
        unsigned int code = *input++;
        checksum += code;
        if (code == previous)
        {
            unsigned int repeats = 0;
            unsigned char* end = input + 30000;
            if (end > context->bufptr) end = context->bufptr;
            while (code == previous && input < end)
            {
                ++repeats; code = *input++; checksum += code;
            }
            ++context->count[512 + (repeats < 255 ? repeats : 0)];
        }
        ++context->count[code];
        ++context->count[256 + ((code - previous) & 255)];
        previous = code;
    }
    context->csum = checksum;
    if (!context->count[512]) ++context->count[512];
    context->clues = context->dclues = 0;
    unsigned int least = 0;
    for (unsigned int code = 0; code < 256; ++code)
    {
        unsigned int start = code, length = 0;
        if (context->count[code] < context->count[least]) least = code;
        while (!context->count[code] && code < 256) { ++code; ++length; }
        if (length >= context->dclues)
        {
            context->dclue = start; context->dclues = length;
            if (length >= context->clues)
            {
                context->dclue = context->clue; context->dclues = context->clues;
                context->clue = start; context->clues = length;
            }
        }
    }
    if ((options & 32) && !context->clues) { context->clues = 1; context->clue = least; }
    if (!(options & 2))
    {
        if (context->clues > 1) context->clues = 1;
        if (!(options & 1)) context->clues = 0;
    }
    if (!(options & 4)) context->dclues = 0;
    else
    {
        if (context->dclues > 10)
        {
            unsigned int start = context->clue, length = context->clues;
            context->clue = context->dclue; context->clues = context->dclues;
            context->dclue = start; context->dclues = length;
        }
        if (context->clues * 4 < context->dclues)
        {
            context->clues = context->dclues / 4;
            context->dclues -= context->clues;
            context->clue = context->dclue + context->dclues;
        }
    }
    if (context->dclues)
    {
        context->mindelta = -static_cast<int>(context->dclues) / 2;
        context->maxdelta = context->dclues + context->mindelta;
        threshold = context->ulen / 25;
        for (unsigned int i = 1; i <= static_cast<unsigned int>(context->maxdelta); ++i)
            if (context->count[256 + i] > threshold) context->count[context->dclue + (i - 1) * 2] = context->count[256 + i];
        for (unsigned int i = 1; i <= static_cast<unsigned int>(-context->mindelta); ++i)
            if (context->count[512 - i] > threshold) context->count[context->dclue + (i - 1) * 2 + 1] = context->count[512 - i];
        unsigned int last = 0;
        for (unsigned int i = 0; i < context->dclues; ++i)
            if (context->count[context->dclue + i]) last = i;
        unsigned int removed = context->dclues - last - 1;
        context->dclues -= removed;
        if (context->clue == context->dclue + context->dclues + removed)
        {
            context->clue -= removed; context->clues += removed;
        }
        context->mindelta = -static_cast<int>(context->dclues) / 2;
        context->maxdelta = context->dclues + context->mindelta;
    }
    for (unsigned int i = 0; i < context->clues; ++i) context->count[context->clue + i] = context->count[512 + i];
    HUFF_maketree(context);
    for (unsigned int i = 1; i < context->clues; ++i)
    {
        unsigned int limit = i - 1;
        if (limit > 8) limit = 8;
        if (context->count[context->clue + i])
        {
            unsigned int cost = HUFF_minrep(context, i, limit);
            unsigned int bits = context->bitsarray[context->clue + i];
            if (cost <= bits || context->count[context->clue + i] * (cost - bits) < i / 2)
                context->count[context->clue + i] = 0;
        }
    }
    unsigned int counts[256];
    for (unsigned int i = 0; i < 256; ++i)
    {
        counts[i] = context->count[i];
        context->count[i] = context->count[256 + i] = context->count[512 + i] = 0;
    }
    previous = 256;
    input = context->buffer;
    while (input < context->bufptr)
    {
        unsigned int code = *input++;
        if (code == previous)
        {
            unsigned int repeats = 0;
            unsigned char* end = input + 30000;
            if (end > context->bufptr) end = context->bufptr;
            while (code == previous && input < end) { code = *input++; ++repeats; }
            unsigned int repeatCost = 32000, impliedCost = 32000;
            unsigned int literalCost = repeats * context->bitsarray[previous];
            if (context->clues)
            {
                if (counts[context->clue])
                    repeatCost = repeats < 252 ? context->bitsarray[context->clue] + 3 + context->repbits[repeats] * 2 : 20;
                if (context->clues > 1)
                {
                    unsigned int remaining = repeats;
                    impliedCost = 0;
                    for (unsigned int i = context->clues - 1; i; --i)
                        if (counts[context->clue + i])
                        {
                            unsigned int uses = remaining / i;
                            impliedCost += uses * context->bitsarray[context->clue + i]; remaining -= uses * i;
                        }
                    if (remaining) impliedCost = 32000;
                }
            }
            if (literalCost <= repeatCost && literalCost <= impliedCost) context->count[previous] += repeats;
            else if (repeatCost < impliedCost) ++context->count[context->clue];
            else
            {
                unsigned int remaining = repeats;
                for (unsigned int i = context->clues - 1; i; --i)
                    if (counts[context->clue + i])
                    {
                        unsigned int uses = remaining / i;
                        remaining -= uses * i; context->count[context->clue + i] += uses;
                    }
            }
        }
        bool delta = false;
        int difference = static_cast<int>(code - previous);
        if (context->dclues && difference <= context->maxdelta && difference >= context->mindelta)
        {
            difference = code < previous ? (previous - code - 1) * 2 + context->dclue + 1 : (code - previous - 1) * 2 + context->dclue;
            if (counts[difference] > threshold)
                delta = counts[code] < 4 || context->bitsarray[difference] < context->bitsarray[code]
                    || (context->bitsarray[difference] == context->bitsarray[code] && context->count[difference] > context->count[code]);
        }
        ++context->count[delta ? difference : code];
        previous = code;
    }
    if (options & 32) ++context->count[context->clue];
    HUFF_maketree(context);
    context->chainused = 0;
    unsigned int longest = 0, other = 0;
    if (99 > maximumBits)
    {
        for (;;)
        {
            unsigned int length = 0;
            for (unsigned int code = 0; code < 256; ++code)
                if (context->count[code] && context->bitsarray[code] >= length)
                {
                    other = longest; longest = code; length = context->bitsarray[code];
                }
            if (length <= maximumBits) break;
            unsigned int branch = 0;
            while (branch < 256 && (!context->count[branch] || context->bitsarray[branch] >= maximumBits)) ++branch;
            for (unsigned int code = branch; code < 256; ++code)
                if (context->count[code] && context->bitsarray[code] < maximumBits && context->bitsarray[code] > context->bitsarray[branch]) branch = code;
            unsigned int graft = context->bitsarray[branch] + 1;
            context->bitsarray[branch] = context->bitsarray[longest] = graft;
            --context->bitsarray[other];
            context->chainused = maximumBits;
        }
    }
    if (!(options & 8)) for (unsigned int i = 0; i < 256; ++i) context->bitsarray[i] = 8;
    memset(context->bitnum, 0, sizeof(context->bitnum));
    for (unsigned int i = 0; i < 256; ++i)
        if (context->bitsarray[i] <= 16) ++context->bitnum[context->bitsarray[i]];
    unsigned int count = 0, most = 0;
    for (unsigned int bits = 1; bits <= 16; ++bits)
        if (context->bitnum[bits])
        {
            for (unsigned int i = 0; i < 256; ++i)
                if (context->bitsarray[i] == bits) context->sortptr[count++] = i;
            most = bits;
        }
    context->mostbits = most;
    unsigned int pattern = 0, length = 0;
    for (unsigned int i = 0; i < context->codes; ++i)
    {
        unsigned int code = context->sortptr[i];
        while (length < context->bitsarray[code]) { ++length; pattern <<= 1; }
        context->patternarray[code] = pattern++;
    }
}

// PC 0064FA00..0064FF4E. PS2 HUFF_pack__FP17HuffEncodeContextP13HUFFMemStructUi.
static void HUFF_pack(HuffEncodeContext* context, HUFFMemStruct* output, unsigned int)
{
    unsigned int remaining;
    int maximumLag = 0;
    HUFF_writebits(context, output, context->clue, 8);
    for (unsigned int bits = 1; bits <= context->mostbits; ++bits) HUFF_writenum(context, output, context->bitnum[bits]);
    memset(context->qleapcode, 0, sizeof(context->qleapcode));
    unsigned int last = 255;
    for (unsigned int i = 0; i < context->codes; ++i)
    {
        unsigned int delta = 0xFFFFFFFFu;
        do { last = (last + 1) & 255; if (!context->qleapcode[last]) ++delta; } while (context->sortptr[i] != last);
        context->qleapcode[last] = 1;
        HUFF_writenum(context, output, delta);
    }
    if (!context->clues) context->clue = 32000;
    unsigned int previous = 256;
    unsigned char* input = context->buffer;
    while (input < context->bufptr)
    {
        unsigned int code = *input++;
        if (code == previous)
        {
            unsigned int repeats = 0;
            unsigned char* end = input + 30000;
            if (end > context->bufptr) end = context->bufptr;
            while (code == previous && input < end) { code = *input++; ++repeats; }
            unsigned int repeatCost = 32000, impliedCost = 32000;
            unsigned int literalCost = repeats * context->bitsarray[previous];
            if (context->clues)
            {
                if (context->count[context->clue]) {
                    repeatCost = 20;
                    if (repeats < 252) repeatCost = context->bitsarray[context->clue] + 3 + context->repbits[repeats] * 2;
                }
                if (context->clues > 1)
                {
                    remaining = repeats; impliedCost = 0;
                    for (unsigned int i = context->clues - 1; i; --i)
                        if (context->count[context->clue + i])
                        {
                            unsigned int uses = remaining / i;
                            impliedCost += uses * context->bitsarray[context->clue + i]; remaining -= uses * i;
                        }
                    if (remaining) impliedCost = 32000;
                }
            }
            if (literalCost <= repeatCost && literalCost <= impliedCost)
                while (repeats--) HUFF_writecode(context, output, previous);
            else if (repeatCost < impliedCost)
            {
                HUFF_writebits(context, output, context->patternarray[context->clue], context->bitsarray[context->clue]);
                HUFF_writenum(context, output, repeats);
            }
            else
            {
                remaining = repeats;
                for (unsigned int i = context->clues - 1; i; --i)
                    if (context->count[context->clue + i])
                    {
                        unsigned int uses = remaining / i; remaining -= uses * i;
                        while (uses--) HUFF_writecode(context, output, context->clue + i);
                    }
            }
        }
        unsigned int delta = 0;
        if (context->dclues)
        {
            int di = static_cast<int>(code - previous);
            if (di <= context->maxdelta && di >= context->mindelta)
            {
                unsigned int difference = (code - previous - 1) * 2 + context->dclue;
                if (code < previous) difference = (previous - code - 1) * 2 + context->dclue + 1;
                if (context->bitsarray[difference] < context->bitsarray[code])
                {
                    HUFF_writebits(context, output, context->patternarray[difference], context->bitsarray[difference]);
                    delta = 1;
                }
            }
        }
        previous = code;
        if (!delta) HUFF_writecode(context, output, code);
        unsigned char* const buffer = context->buffer;
        const unsigned int packed = context->plen;
        if (input - buffer >= maximumLag + static_cast<int>(packed))
            maximumLag = static_cast<int>(input - buffer) - packed;
    }
    HUFF_writebits(context, output, context->patternarray[context->clue], context->bitsarray[context->clue]);
    HUFF_writenum(context, output, 0);
    HUFF_writebits(context, output, 2, 2);
    HUFF_writebits(context, output, 0, 7);
}

// PC 0064FF50..0065008B. PS2 HUFF_packfile__FP17HuffEncodeContextP13HUFFMemStructT1i.
static int HUFF_packfile(HuffEncodeContext* context, HUFFMemStruct* input, HUFFMemStruct* output, int size)
{
    context->packbits = 0;
    context->workpattern = 0;
    context->masks[0] = 0;
    for (unsigned int i = 1; i <= 16; ++i) context->masks[i] = context->masks[i - 1] * 2 + 1;
    HUFF_init(context);
    context->buffer = reinterpret_cast<unsigned char*>(input->ptr);
    context->flen = input->len;
    context->ulen = context->flen;
    context->bufptr = context->buffer + context->flen;
    output->len = 0;
    context->packbits = 0;
    context->workpattern = 0;
    context->plen = 0;
    HUFF_analysis(context, 57, 15);
    if (size>0xFFFFFF) {
        if (size==input->len) {
            HUFF_writebits(context,output,0xB0FB,16);
            HUFF_writebits(context,output,input->len,32);
        } else {
            HUFF_writebits(context,output,0xB1FB,16);
            HUFF_writebits(context,output,size,32);
            HUFF_writebits(context,output,input->len,32);
        }
    } else {
        if (size==input->len) {
            HUFF_writebits(context,output,0x30FB,16);
            HUFF_writebits(context,output,input->len,24);
        } else {
            HUFF_writebits(context,output,0x31FB,16);
            HUFF_writebits(context,output,size,24);
            HUFF_writebits(context,output,input->len,24);
        }
    }
    HUFF_pack(context, output, 57);
    return output->len;
}

// PC data 0092592C. PS2 static variable ZERO:S1, ECOFF record 0131C0B4.
static int ZERO = 0;

// PC 0064DCA0..0064E91B. PS2 HUFF_decompress__FPUcT0.
static int HUFF_decompress(unsigned char* source, unsigned char* destination)
{
    if (!source) return 0;
    unsigned char* qs = source;
    unsigned char* qd = destination;
    unsigned int bits = 0, bitsunshifted = 0, value = 0, type;
    int bitsleft = -16, size;
    { if (ZERO) { value = bits >> ((32 - (ZERO)) & 31); bits <<= (ZERO) & 31; bitsleft -= (ZERO); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
    { { type = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
    if (type & 0x8000)
    {
        if (type & 0x100) { { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
        type &= ~0x100u;
        { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        { { size = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        size |= value << 16;
    }
    else
    {
        if (type & 0x100) { { { value = bits >> ((32 - (8)) & 31); bits <<= (8) & 31; bitsleft -= (8); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
        type &= ~0x100u;
        { { value = bits >> ((32 - (8)) & 31); bits <<= (8) & 31; bitsleft -= (8); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        { { size = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        size |= value << 16;
    }
    { { value = bits >> ((32 - (8)) & 31); bits <<= (8) & 31; bitsleft -= (8); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
    unsigned char clue = static_cast<unsigned char>(value);
    unsigned int deltas[16], comparisons[16], lengths[16];
    unsigned char codes[256], quickCodes[256], quickLengths[256];
    unsigned int total = 0, base = 0, count = 0, compare;
    int width = 1;
    do
    {
        base <<= 1;
        deltas[width] = base - total;
        { if (static_cast<int>(bits) < 0) { { { count = bits >> ((32 - (3)) & 31); bits <<= (3) & 31; bitsleft -= (3); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } count -= 4; }
else { int prefixLength = 2; unsigned int low;
if (bits >> 16) { do { bits <<= 1; ++prefixLength; } while (static_cast<int>(bits) >= 0); bits <<= 1; bitsleft -= prefixLength - 1; { if (ZERO) { count = bits >> ((32 - (ZERO)) & 31); bits <<= (ZERO) & 31; bitsleft -= (ZERO); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
else { do { ++prefixLength; { { count = bits >> ((32 - (1)) & 31); bits <<= (1) & 31; bitsleft -= (1); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } } while (!count); }
if (prefixLength > 16) { { if (prefixLength - 16) { count = bits >> ((32 - (prefixLength - 16)) & 31); bits <<= (prefixLength - 16) & 31; bitsleft -= (prefixLength - 16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { low = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } count = (low | (count << 16)) + (1u << (prefixLength & 31)) - 4; }
else { { if (prefixLength) { count = bits >> ((32 - (prefixLength)) & 31); bits <<= (prefixLength) & 31; bitsleft -= (prefixLength); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } count += (1u << (prefixLength & 31)) - 4; } } }
        lengths[width] = count;
        total += count;
        base += count;
        compare = count ? (base << ((16 - width) & 31)) & 0xFFFF : 0;
        comparisons[width++] = compare;
    } while (!count || compare);
    comparisons[width - 1] = 0xFFFFFFFFu;
    int most = width - 1;
    unsigned char visited[256];
    memset(visited, 0, sizeof(visited));
    unsigned char next = 255;
    for (unsigned int i = 0; i < total; ++i)
    {
        unsigned int leap = 0;
        { if (static_cast<int>(bits) < 0) { { { leap = bits >> ((32 - (3)) & 31); bits <<= (3) & 31; bitsleft -= (3); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } leap -= 4; }
else { int prefixLength = 2; unsigned int low;
if (bits >> 16) { do { bits <<= 1; ++prefixLength; } while (static_cast<int>(bits) >= 0); bits <<= 1; bitsleft -= prefixLength - 1; { if (ZERO) { leap = bits >> ((32 - (ZERO)) & 31); bits <<= (ZERO) & 31; bitsleft -= (ZERO); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
else { do { ++prefixLength; { { leap = bits >> ((32 - (1)) & 31); bits <<= (1) & 31; bitsleft -= (1); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } } while (!leap); }
if (prefixLength > 16) { { if (prefixLength - 16) { leap = bits >> ((32 - (prefixLength - 16)) & 31); bits <<= (prefixLength - 16) & 31; bitsleft -= (prefixLength - 16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { low = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } leap = (low | (leap << 16)) + (1u << (prefixLength & 31)) - 4; }
else { { if (prefixLength) { leap = bits >> ((32 - (prefixLength)) & 31); bits <<= (prefixLength) & 31; bitsleft -= (prefixLength); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } leap += (1u << (prefixLength & 31)) - 4; } } }
        ++leap;
        do { ++next; if (!visited[next]) --leap; } while (leap);
        visited[next] = 1;
        codes[i] = next;
    }
    memset(quickLengths, 64, sizeof(quickLengths));
    unsigned char* code = codes;
    unsigned char* quickCode = quickCodes;
    unsigned char* quickLength = quickLengths;
    int clueLength = 0;
    for (int length = 1; length <= most && length < 9; ++length)
    {
        for (unsigned int i = lengths[length]; i; --i)
        {
            unsigned char character = *code++;
            unsigned char tag = static_cast<unsigned char>(length);
            if (character == clue) { clueLength = length; tag = 96; }
            for (int n = 1 << (8 - length); n; --n)
            {
                *quickCode++ = character;
                *quickLength++ = tag;
            }
        }
    }
    for (;;)
    {
        width = quickLengths[bits >> 24];
        bitsleft -= width;
        while (bitsleft >= 0)
        {
            *qd++ = quickCodes[bits >> 24];
            bits <<= width & 31;
            width = quickLengths[bits >> 24];
            bitsleft -= width;
        }
        bitsleft += 16;
        if (bitsleft >= 0)
        {
            *qd++ = quickCodes[bits >> 24];
            bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2;
            bits = bitsunshifted << ((16 - bitsleft) & 31);
            continue;
        }
        bitsleft = bitsleft - 16 + width;
        if (width == 96) width = clueLength;
        else
        {
            compare = bits >> 16;
            width = 8;
            do { ++width; } while (compare >= comparisons[width]);
        }
        compare = bits >> ((32 - width) & 31);
        bits <<= width & 31;
        bitsleft -= width;
        unsigned char character = codes[compare - deltas[width]];
        if (character != clue && bitsleft >= 0) { *qd++ = character; continue; }
        if (bitsleft < 0)
        {
            bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2;
            bits = bitsunshifted << ((-bitsleft) & 31);
            bitsleft += 16;
        }
        if (character != clue) { *qd++ = character; continue; }
        unsigned int run = 0;
        { if (static_cast<int>(bits) < 0) { { { run = bits >> ((32 - (3)) & 31); bits <<= (3) & 31; bitsleft -= (3); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } run -= 4; }
else { int prefixLength = 2; unsigned int low;
if (bits >> 16) { do { bits <<= 1; ++prefixLength; } while (static_cast<int>(bits) >= 0); bits <<= 1; bitsleft -= prefixLength - 1; { if (ZERO) { run = bits >> ((32 - (ZERO)) & 31); bits <<= (ZERO) & 31; bitsleft -= (ZERO); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
else { do { ++prefixLength; { { run = bits >> ((32 - (1)) & 31); bits <<= (1) & 31; bitsleft -= (1); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } } while (!run); }
if (prefixLength > 16) { { if (prefixLength - 16) { run = bits >> ((32 - (prefixLength - 16)) & 31); bits <<= (prefixLength - 16) & 31; bitsleft -= (prefixLength - 16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { low = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } run = (low | (run << 16)) + (1u << (prefixLength & 31)) - 4; }
else { { if (prefixLength) { run = bits >> ((32 - (prefixLength)) & 31); bits <<= (prefixLength) & 31; bitsleft -= (prefixLength); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } run += (1u << (prefixLength & 31)) - 4; } } }
        if (run)
        {
            character = qd[-1];
            unsigned char* end = qd + run;
            do { *qd++ = character; } while (qd < end);
            continue;
        }
        { { value = bits >> ((32 - (1)) & 31); bits <<= (1) & 31; bitsleft -= (1); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        if (value) break;
        { { value = bits >> ((32 - (8)) & 31); bits <<= (8) & 31; bitsleft -= (8); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        *qd++ = static_cast<unsigned char>(value);
    }
    if (type == 0x32FB || type == 0xB2FB)
    {
        unsigned int sum = 0;
        for (unsigned char* out = destination; out < destination + size; ++out)
        {
            sum += *out; *out = static_cast<unsigned char>(sum);
        }
    }
    else if (type == 0x34FB || type == 0xB4FB)
    {
        unsigned int sum = 0, character = 0;
        for (unsigned char* out = destination; out < destination + size; ++out)
        {
            sum += *out; character += sum; *out = static_cast<unsigned char>(character);
        }
    }
    return size;
}

// PC 0064E920..0064E932. PS2 HUFF_decode__FPvPCv.
int HUFF_decode(void* destination, const void* source)
{
    return HUFF_decompress(static_cast<unsigned char*>(const_cast<void*>(source)), static_cast<unsigned char*>(destination));
}

// PC 00650090..006500EA. PS2 HUFF_encode__FPvPCvi.
int HUFF_encode(void* destination, const void* source, int size)
{
    HUFFMemStruct output, input;
    int result = 0;
    HuffEncodeContext* context = static_cast<HuffEncodeContext*>(bMalloc(0x31EC, 0));
    if (context)
    {
        input.ptr=static_cast<char*>(const_cast<void*>(source));
        input.len=size;
        output.ptr=static_cast<char*>(destination);
        output.len=size;
        result = HUFF_packfile(context, &input, &output, size);
        bFree(context);
    }
    return result;
}

// PC 006500F0..0065011C. PS2 HUFFDecompress__FPUcT0.
int HUFFDecompress(unsigned char* source, unsigned char* destination)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(source);
    if (header->ID != 0x46465548u || header->Version != 1) return 0;
    HUFF_decompress(source + 16, destination);
    return static_cast<int>(header->UncompressedSize);
}

// Two serialized header words are preserved verbatim. Their interpretation is unknown.
struct PcQueuedCompressedBlock
{
    unsigned int HeaderWord;
    unsigned int UnpackedSize;
    unsigned int PackedSize;
    unsigned int OutputOffset;
    unsigned int MetadataWord;
    PcQueuedCompressedBlock* Previous;
};
static_assert(sizeof(PcQueuedCompressedBlock) == 24, "Stream block header");

void PcDecompressQueuedBlocks(unsigned char* buffer, int unpackedSize, int)
{
    if (!unpackedSize) return;
    unsigned int output = 0, input = 0;
    PcQueuedCompressedBlock* previous = 0;
    PcQueuedCompressedBlock* block = 0;
    while (static_cast<int>(output) <= unpackedSize)
    {
        block = reinterpret_cast<PcQueuedCompressedBlock*>(buffer + input);
        block->Previous = previous;
        output += block->UnpackedSize;
        input += block->PackedSize;
        if (!block->OutputOffset) break;
        previous = block;
    }
    // The last block must survive writes to the beginning of the input buffer.
    PcQueuedCompressedBlock* saved = static_cast<PcQueuedCompressedBlock*>(malloc(0x8000));
    memcpy(saved, block, block->PackedSize);
    for (block = block->Previous; block; block = block->Previous)
    {
        unsigned char* source = reinterpret_cast<unsigned char*>(block + 1);
        unsigned char* destination = buffer + block->OutputOffset;
        if (!source || !destination)
            continue;
        LZHeader* header = reinterpret_cast<LZHeader*>(source);
        switch (header->ID)
        {
        case 0x504D4F43u:
            OldLZDecompress(source, destination);
            break;
        case 0x46465548u:
            if (header->Version == 1)
                HUFF_decompress(source + 16, destination);
            break;
        case 0x57574152u:
            if (header->ID == 0x57574152u && header->Version == 1)
                memcpy(destination, source + 16, header->UncompressedSize);
            break;
        case 0x5A4C444Au:
            JLZDecompress(source, destination);
            break;
        }
    }
    LZDecompress(reinterpret_cast<unsigned char*>(saved + 1), buffer + saved->OutputOffset);
    free(saved);
}
