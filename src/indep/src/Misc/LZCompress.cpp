#include "../Identifiers/CompressionValues.hpp"
#include "../Identifiers/EngineFlags.hpp"
#include "../Identifiers/Resources.hpp"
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
    JLZHashPool(int WindowSize);
    ~JLZHashPool();
    void Update(unsigned char* pData, int offset);
    JLZHash* FindList(unsigned char* pData);
};

struct HUFFMemStruct { char* ptr; int len; };

struct HuffEncodeContext
{
    unsigned char qleapcode[256];
    unsigned int count[768];
    unsigned int bitnum[17];
    unsigned int repbits[252];
    unsigned int repbase[252];
    unsigned int tree_left[520];
    unsigned int tree_right[520];
    unsigned int bitsarray[256];
    unsigned int patternarray[256];
    unsigned int masks[17];
    unsigned int packbits;
    unsigned int workpattern;
    unsigned char* buffer;
    unsigned char* bufptr;
    int flen;
    unsigned int csum;
    unsigned int mostbits;
    unsigned int codes;
    unsigned int chainused;
    unsigned int clue;
    unsigned int dclue;
    unsigned int clues;
    unsigned int dclues;
    int mindelta;
    int maxdelta;
    unsigned int plen;
    unsigned int ulen;
    unsigned int sortptr[256];
};

int HUFF_decode(void* destination, const void* compresseddata);
int HUFF_encode(void* compresseddata, const void* source, int sourcesize);
int HUFFDecompress(unsigned char* source, unsigned char* destination);

 static int Compare(unsigned char* first, unsigned char* second, int MaxLen)
{
    int count = 0;
    while (count + 3 < MaxLen)
    {
        if (*reinterpret_cast<unsigned int*>(first + count) != *reinterpret_cast<unsigned int*>(second + count)) break;
        count += 4;
    }
    while (count < MaxLen && first[count] == second[count]) ++count;
    return count;
}

 static void ShortMove(unsigned char* destination, unsigned char* source, int Len)
{
    int count = 0;
    do { destination[count] = source[count]; ++count; } while (count < Len);
}

JLZHashPool::JLZHashPool(int WindowSize)
{
    PoolSize = WindowSize;
    pPool = static_cast<JLZHash*>(malloc(static_cast<unsigned int>(WindowSize) * 16));
    pHead = static_cast<JLZHash**>(malloc(JDLZ_HASH_TABLE_BYTES));
    memset(pPool, 0, static_cast<unsigned int>(PoolSize) * 16);
    memset(pHead, 0, JDLZ_HASH_TABLE_BYTES);
}

JLZHashPool::~JLZHashPool()
{
    free(pPool);
    free(pHead);
}

 static int GetTableHash(unsigned char* pData)
{
    return static_cast<int>(((((static_cast<unsigned int>(pData[2]) << 4) ^ pData[1]) << 4) ^ pData[0]) * JDLZ_HASH_MULTIPLIER & JDLZ_HASH_INDEX_MASK);
}

void JLZHashPool::Update(unsigned char* data, int offset)
{
    JLZHash* entry = &pPool[offset % PoolSize];
    if (entry->pData)
    {
        if (entry->pNext) entry->pNext->pPrev = entry->pPrev;
        if (entry->pPrev) entry->pPrev->pNext = entry->pNext;
        int oldHash = static_cast<int>(((((static_cast<unsigned int>(entry->pData[2]) << 4) ^ entry->pData[1]) << 4) ^ entry->pData[0]) * JDLZ_HASH_MULTIPLIER & JDLZ_HASH_INDEX_MASK);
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

JLZHash* JLZHashPool::FindList(unsigned char* pData)
{
    return pHead[GetTableHash(pData)];
}

int JLZCompress(unsigned char* source, int size, unsigned char* destination)
{
    JLZHashPool pool(JDLZ_HASH_WINDOW_ENTRIES);
    LZHeader* header = reinterpret_cast<LZHeader*>(destination);
    header->ID = COMPRESSION_FORMAT_JDLZ;
    header->Version = 2;
    header->HeaderSize = 16;
    header->Flags = 0;
    header->UncompressedSize = size;
    header->CompressedSize = 0;
    unsigned char* output = destination + 16;
    unsigned char* flagLocation = output++;
    unsigned char* distanceFlagLocation = output++;
    unsigned short flags = JDLZ_PENDING_FLAG_BITS;
    unsigned short distanceFlags = JDLZ_PENDING_FLAG_BITS;
    int offset = 0;
    int originalSize = size;
    int steps = 0;
    int progress = 0;
    JLZHash* entry;
    JLZHash* best;
    int maximum, length, matched, distance;
    while (size >= 0)
    {
        maximum = JDLZ_MAX_MATCH_LENGTH;
        if (size < maximum) maximum = size;
        best = 0;
        length = 2;
        for (entry = pool.FindList(source); entry && length < JDLZ_MAX_MATCH_LENGTH; entry = entry->pNext)
        {
            matched = Compare(source, entry->pData, maximum);
            if (matched > length && (matched <= JDLZ_SHORT_MATCH_LIMIT || offset - entry->Offset < JDLZ_NEAR_DISTANCE_LIMIT || length <= JDLZ_SHORT_MATCH_LIMIT))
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
                distanceFlags = static_cast<unsigned short>((distanceFlags >> 1) & JDLZ_ADVANCE_FLAGS_MASK);
                output[0] = static_cast<unsigned char>(((distance - 16) >> 3 & JDLZ_FAR_DISTANCE_HIGH_MASK) | (length - 3));
                output[1] = static_cast<unsigned char>(distance - 16);
            }
            else
            {
                distanceFlags >>= 1;
                output[0] = static_cast<unsigned char>(((length - 3) >> 4 & JDLZ_NEAR_LENGTH_HIGH_MASK) | distance);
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
            flags = static_cast<unsigned short>((flags >> 1) & JDLZ_ADVANCE_FLAGS_MASK);
            ++offset;
            --size;
        }
        if (flags < JDLZ_FLAG_BYTE_LIMIT)
        {
            *flagLocation = static_cast<unsigned char>(flags);
            flagLocation = output++;
            flags = JDLZ_PENDING_FLAG_BITS;
        }
        if (distanceFlags < JDLZ_FLAG_BYTE_LIMIT)
        {
            *distanceFlagLocation = static_cast<unsigned char>(distanceFlags);
            distanceFlagLocation = output++;
            distanceFlags = JDLZ_PENDING_FLAG_BITS;
        }
        if ((++steps & JDLZ_PROGRESS_INTERVAL_MASK) == 0)
        {
            int value = 10 - static_cast<int>(static_cast<unsigned int>(size) * 10u) / originalSize;
            if (value != progress) progress = value;
        }
    }
    while (flags & JDLZ_PENDING_FLAG_BITS) flags >>= 1;
    *flagLocation = static_cast<unsigned char>(flags);
    while (distanceFlags & JDLZ_PENDING_FLAG_BITS) distanceFlags >>= 1;
    *distanceFlagLocation = static_cast<unsigned char>(distanceFlags);
    header->CompressedSize = static_cast<unsigned int>(output - destination);
    return static_cast<int>(header->CompressedSize);
}

int JLZDecompress(unsigned char* source, unsigned char* destination)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(source);
    if (header->ID != COMPRESSION_FORMAT_JDLZ || header->Version != 2) return 0;
    unsigned char* input = source + 16;
    unsigned char* output = destination;
    unsigned char* end = destination + header->UncompressedSize;
    short flags = *input++ | JDLZ_FLAG_SENTINEL;
    short distanceFlags = *input++ | JDLZ_FLAG_SENTINEL;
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
        if (flags == 1) { flags = *input++ | JDLZ_FLAG_SENTINEL; --remaining; }
        if (distanceFlags == 1) { distanceFlags = *input++ | JDLZ_FLAG_SENTINEL; --remaining; }
    }
    return static_cast<int>(header->UncompressedSize);
}

static void HUFF_writebits(HuffEncodeContext* context, HUFFMemStruct* memory, unsigned int bitpattern, unsigned int bits)
{
    while (bits > 16)
    {
        HUFF_writebits(context, memory, bitpattern >> 16, bits - 16);
        bits = 16;
    }
    context->packbits += bits;
    context->workpattern += (context->masks[bits] & bitpattern) << (24 - context->packbits);
    while (context->packbits > 7)
    {
        memory->ptr[memory->len] = static_cast<unsigned char>(context->workpattern >> 16);
        ++memory->len;
        context->workpattern <<= 8;
        context->packbits -= 8;
        ++context->plen;
    }
}

void HUFF_treechase(HuffEncodeContext* context, unsigned int node, unsigned int bits)
{
    while (node >= 256)
    {
        ++bits;
        HUFF_treechase(context, context->tree_left[node], bits);
        node = context->tree_right[node];
    }
    context->bitsarray[node] = bits;
}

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

static void HUFF_writenum(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int num)
{
    unsigned int bits;
    unsigned int base;
    if (num < HUFFMAN_REPEAT_BASE_6_BITS) { bits = EC->repbits[num]; base = EC->repbase[num]; }
    else if (num < HUFFMAN_REPEAT_BASE_7_BITS) { bits = 6; base = HUFFMAN_REPEAT_BASE_6_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_8_BITS) { bits = 7; base = HUFFMAN_REPEAT_BASE_7_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_9_BITS) { bits = 8; base = HUFFMAN_REPEAT_BASE_8_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_10_BITS) { bits = 9; base = HUFFMAN_REPEAT_BASE_9_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_11_BITS) { bits = 10; base = HUFFMAN_REPEAT_BASE_10_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_12_BITS) { bits = 11; base = HUFFMAN_REPEAT_BASE_11_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_13_BITS) { bits = 12; base = HUFFMAN_REPEAT_BASE_12_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_14_BITS) { bits = 13; base = HUFFMAN_REPEAT_BASE_13_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_15_BITS) { bits = 14; base = HUFFMAN_REPEAT_BASE_14_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_16_BITS) { bits = 15; base = HUFFMAN_REPEAT_BASE_15_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_17_BITS) { bits = 16; base = HUFFMAN_REPEAT_BASE_16_BITS; }
    else if (num < HUFFMAN_REPEAT_BASE_18_BITS) { bits = 17; base = HUFFMAN_REPEAT_BASE_17_BITS; }
    else { bits = 18; base = HUFFMAN_REPEAT_BASE_18_BITS; }
    HUFF_writebits(EC, dest, 1, bits + 1);
    HUFF_writebits(EC, dest, num - base, bits + 2);
}

static void HUFF_writeexp(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int code)
{
    HUFF_writebits(EC, dest, EC->patternarray[EC->clue], EC->bitsarray[EC->clue]);
    unsigned int bits = EC->repbits[0];
    unsigned int base = EC->repbase[0];
    HUFF_writebits(EC, dest, 1, bits + 1);
    HUFF_writebits(EC, dest, 0u - base, bits + 2);
    HUFF_writebits(EC, dest, code, 9);
}

static void HUFF_writecode(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int code)
{
    if (code == EC->clue) HUFF_writeexp(EC, dest, code);
    else HUFF_writebits(EC, dest, EC->patternarray[code], EC->bitsarray[code]);
}

static void HUFF_init(HuffEncodeContext* context)
{
    for (unsigned int i = 0; i < 4; ++i) { context->repbits[i] = 0; context->repbase[i] = 0; }
    for (; i < 12; ++i) { context->repbits[i] = 1; context->repbase[i] = 4; }
    for (; i < 28; ++i) { context->repbits[i] = 2; context->repbase[i] = 12; }
    for (; i < 60; ++i) { context->repbits[i] = 3; context->repbase[i] = 28; }
    for (; i < 124; ++i) { context->repbits[i] = 4; context->repbase[i] = 60; }
    for (; i < 252; ++i) { context->repbits[i] = 5; context->repbase[i] = 124; }
}

int HUFFCompress(unsigned char* pSrc, int Size, unsigned char* pDest)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(pDest);
    header->ID = COMPRESSION_FORMAT_HUFFMAN;
    header->Version = 1;
    header->HeaderSize = 16;
    header->Flags = 0;
    header->UncompressedSize = Size;
    header->CompressedSize = HUFF_encode(pDest + 16, pSrc, Size);
    return static_cast<int>(header->CompressedSize + 16);
}

int RAWDecompress(unsigned char* source, unsigned char* destination)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(source);
    if (header->ID != COMPRESSION_FORMAT_RAW || header->Version != 1) return 0;
    memcpy(destination, source + 16, header->UncompressedSize);
    return static_cast<int>(header->UncompressedSize);
}

int RAWCompress(unsigned char* pSrc, int Size, unsigned char* pDest)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(pDest);
    header->UncompressedSize = Size;
    header->CompressedSize = Size;
    header->ID = COMPRESSION_FORMAT_RAW;
    header->Version = 1;
    header->HeaderSize = 16;
    header->Flags = 0;
    memcpy(pDest + 16, pSrc, static_cast<unsigned int>(Size));
    return static_cast<int>(header->CompressedSize + 16);
}

unsigned int OldLZDecompress(unsigned char* p_src_first, unsigned char* p_dst_first)
{
    if (!p_src_first || !p_dst_first) return 0;
    LZHeader* header = reinterpret_cast<LZHeader*>(p_src_first);
    unsigned int compressed_size=header->CompressedSize;
    if (header->ID != COMPRESSION_FORMAT_COMPRESSED) return 0;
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
        if (flags == 1) { flags = *input++ | OLD_LZ_FLAG_SENTINEL; flags |= *input++ << 8; }
        int batch = max16 < input ? 1 : 16;
        do
        {
            if (flags & 1)
            {
                int first = *input++;
                unsigned char* match = output - (((first & OLD_LZ_DISTANCE_HIGH_MASK) << 4) | *input++);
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

unsigned int LZGetMaxCompressedSize(unsigned int source_data_size) { return source_data_size * 2 + 18; }

void LZByteSwapHeader(LZHeader* header) {}

int LZValidHeader(LZHeader* header)
{
    switch (header->ID)
    {
    case COMPRESSION_FORMAT_RAW:
    case COMPRESSION_FORMAT_HUFFMAN:
    case COMPRESSION_FORMAT_COMPRESSED:
        return header->Version == 1;
    case COMPRESSION_FORMAT_JDLZ:
        return header->Version == 2;
    default:
        return 0;
    }
}

unsigned int LZCompress(unsigned char* pSrc, unsigned int sourceSize, unsigned char* pDst)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(pDst);
    header->ID = COMPRESSION_FORMAT_HUFFMAN;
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
        header->ID = COMPRESSION_FORMAT_RAW;
        memcpy(pDst + 16, pSrc, sourceSize);
        return header->CompressedSize + 16;
    }
    header->ID = COMPRESSION_FORMAT_HUFFMAN;
    header->CompressedSize = HUFF_encode(pDst + 16, pSrc, static_cast<int>(sourceSize));
    return header->CompressedSize + 16;
}

unsigned int LZDecompress(unsigned char* pSrc, unsigned char* pDst)
{
    if (!pSrc || !pDst) return 0;
    switch (reinterpret_cast<LZHeader*>(pSrc)->ID)
    {
    case COMPRESSION_FORMAT_COMPRESSED: return OldLZDecompress(pSrc, pDst);
    case COMPRESSION_FORMAT_HUFFMAN: return HUFFDecompress(pSrc, pDst);
    case COMPRESSION_FORMAT_RAW: return RAWDecompress(pSrc, pDst);
    case COMPRESSION_FORMAT_JDLZ: return JLZDecompress(pSrc, pDst);
    default: return 0;
    }
}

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

static void HUFF_analysis(HuffEncodeContext* context, unsigned int options, unsigned int chainsaw)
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
    if (99 > chainsaw)
    {
        for (;;)
        {
            unsigned int length = 0;
            for (unsigned int code = 0; code < 256; ++code)
                if (context->count[code] && context->bitsarray[code] >= length)
                {
                    other = longest; longest = code; length = context->bitsarray[code];
                }
            if (length <= chainsaw) break;
            unsigned int branch = 0;
            while (branch < 256 && (!context->count[branch] || context->bitsarray[branch] >= chainsaw)) ++branch;
            for (unsigned int code = branch; code < 256; ++code)
                if (context->count[code] && context->bitsarray[code] < chainsaw && context->bitsarray[code] > context->bitsarray[branch]) branch = code;
            unsigned int graft = context->bitsarray[branch] + 1;
            context->bitsarray[branch] = context->bitsarray[longest] = graft;
            --context->bitsarray[other];
            context->chainused = chainsaw;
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

static void HUFF_pack(HuffEncodeContext* context, HUFFMemStruct* output, unsigned int opt)
{
    unsigned int remaining;
    int maximumLag = 0;
    HUFF_writebits(context, output, context->clue, 8);
    for (unsigned int bits = 1; bits <= context->mostbits; ++bits) HUFF_writenum(context, output, context->bitnum[bits]);
    memset(context->qleapcode, 0, sizeof(context->qleapcode));
    unsigned int last = 255;
    for (unsigned int i = 0; i < context->codes; ++i)
    {
        unsigned int delta = HUFFMAN_INITIAL_SYMBOL_DELTA;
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

static int HUFF_packfile(HuffEncodeContext* context, HUFFMemStruct* infile, HUFFMemStruct* outfile, int size)
{
    context->packbits = 0;
    context->workpattern = 0;
    context->masks[0] = 0;
    for (unsigned int i = 1; i <= 16; ++i) context->masks[i] = context->masks[i - 1] * 2 + 1;
    HUFF_init(context);
    context->buffer = reinterpret_cast<unsigned char*>(infile->ptr);
    context->flen = infile->len;
    context->ulen = context->flen;
    context->bufptr = context->buffer + context->flen;
    outfile->len = 0;
    context->packbits = 0;
    context->workpattern = 0;
    context->plen = 0;
    HUFF_analysis(context, 57, 15);
    if (size>HUFFMAN_MAX_LENGTH_24) {
        if (size==infile->len) {
            HUFF_writebits(context,outfile,COMPRESSION_HUFFMAN_LENGTH32,16);
            HUFF_writebits(context,outfile,infile->len,32);
        } else {
            HUFF_writebits(context,outfile,COMPRESSION_HUFFMAN_DUAL_LENGTH32,16);
            HUFF_writebits(context,outfile,size,32);
            HUFF_writebits(context,outfile,infile->len,32);
        }
    } else {
        if (size==infile->len) {
            HUFF_writebits(context,outfile,COMPRESSION_HUFFMAN_LENGTH24,16);
            HUFF_writebits(context,outfile,infile->len,24);
        } else {
            HUFF_writebits(context,outfile,COMPRESSION_HUFFMAN_DUAL_LENGTH24,16);
            HUFF_writebits(context,outfile,size,24);
            HUFF_writebits(context,outfile,infile->len,24);
        }
    }
    HUFF_pack(context, outfile, 57);
    return outfile->len;
}

static int ZERO = 0;

static int HUFF_decompress(unsigned char* packbuf, unsigned char* unpackbuf)
{
    if (!packbuf) return 0;
    unsigned char* qs = packbuf;
    unsigned char* qd = unpackbuf;
    unsigned int bits = 0, bitsunshifted = 0, value = 0, type;
    int bitsleft = -16, size;
    { if (ZERO) { value = bits >> ((32 - (ZERO)) & 31); bits <<= (ZERO) & 31; bitsleft -= (ZERO); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
    { { type = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
    if (type & HUFFMAN_LENGTH_32_BIT)
    {
        if (type & HUFFMAN_DUAL_LENGTH_BIT) { { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
        type &= ~HUFFMAN_DUAL_LENGTH_BIT_UINT;
        { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        { { size = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } }
        size |= value << 16;
    }
    else
    {
        if (type & HUFFMAN_DUAL_LENGTH_BIT) { { { value = bits >> ((32 - (8)) & 31); bits <<= (8) & 31; bitsleft -= (8); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } { { value = bits >> ((32 - (16)) & 31); bits <<= (16) & 31; bitsleft -= (16); }
if (bitsleft < 0) { bitsunshifted = (bitsunshifted << 16) | (static_cast<unsigned int>(qs[0]) << 8) | qs[1]; qs += 2; bits = bitsunshifted << ((-bitsleft) & 31); bitsleft += 16; } } }
        type &= ~HUFFMAN_DUAL_LENGTH_BIT_UINT;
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
        compare = count ? (base << ((16 - width) & 31)) & HUFFMAN_CODE_WORD_MASK : 0;
        comparisons[width++] = compare;
    } while (!count || compare);
    comparisons[width - 1] = HUFFMAN_COMPARISON_SENTINEL;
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
    if (type == COMPRESSION_HUFFMAN_DELTA24 || type == COMPRESSION_HUFFMAN_DELTA32)
    {
        unsigned int sum = 0;
        for (unsigned char* out = unpackbuf; out < unpackbuf + size; ++out)
        {
            sum += *out; *out = static_cast<unsigned char>(sum);
        }
    }
    else if (type == COMPRESSION_HUFFMAN_DOUBLE_DELTA24 || type == COMPRESSION_HUFFMAN_DOUBLE_DELTA32)
    {
        unsigned int sum = 0, character = 0;
        for (unsigned char* out = unpackbuf; out < unpackbuf + size; ++out)
        {
            sum += *out; character += sum; *out = static_cast<unsigned char>(character);
        }
    }
    return size;
}

int HUFF_decode(void* destination, const void* compresseddata)
{
    return HUFF_decompress(static_cast<unsigned char*>(const_cast<void*>(compresseddata)), static_cast<unsigned char*>(destination));
}

int HUFF_encode(void* compresseddata, const void* source, int sourcesize)
{
    HUFFMemStruct output, input;
    int result = 0;
    HuffEncodeContext* context = static_cast<HuffEncodeContext*>(bMalloc(HUFFMAN_ENCODE_CONTEXT_BYTES, 0));
    if (context)
    {
        input.ptr=static_cast<char*>(const_cast<void*>(source));
        input.len=sourcesize;
        output.ptr=static_cast<char*>(compresseddata);
        output.len=sourcesize;
        result = HUFF_packfile(context, &input, &output, sourcesize);
        bFree(context);
    }
    return result;
}

int HUFFDecompress(unsigned char* source, unsigned char* destination)
{
    LZHeader* header = reinterpret_cast<LZHeader*>(source);
    if (header->ID != COMPRESSION_FORMAT_HUFFMAN || header->Version != 1) return 0;
    HUFF_decompress(source + 16, destination);
    return static_cast<int>(header->UncompressedSize);
}

struct PcQueuedCompressedBlock
{
    unsigned int HeaderWord;
    unsigned int UnpackedSize;
    unsigned int PackedSize;
    unsigned int OutputOffset;
    unsigned int MetadataWord;
    PcQueuedCompressedBlock* Previous;
};

void PcDecompressQueuedBlocks(unsigned char* buffer, int unpackedSize, int compressedSize)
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

    PcQueuedCompressedBlock* saved = static_cast<PcQueuedCompressedBlock*>(malloc(COMPRESSED_BLOCK_SCRATCH_BYTES));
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
        case COMPRESSION_FORMAT_COMPRESSED:
            OldLZDecompress(source, destination);
            break;
        case COMPRESSION_FORMAT_HUFFMAN:
            if (header->Version == 1)
                HUFF_decompress(source + 16, destination);
            break;
        case COMPRESSION_FORMAT_RAW:
            if (header->ID == COMPRESSION_FORMAT_RAW && header->Version == 1)
                memcpy(destination, source + 16, header->UncompressedSize);
            break;
        case COMPRESSION_FORMAT_JDLZ:
            JLZDecompress(source, destination);
            break;
        }
    }
    LZDecompress(reinterpret_cast<unsigned char*>(saved + 1), buffer + saved->OutputOffset);
    free(saved);
}
