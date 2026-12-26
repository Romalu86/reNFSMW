#include "../../src/Identifiers/AsciiCodes.hpp"
#include "../../src/Identifiers/EngineLimits.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include "../inc/bware.hpp"
#include <cstddef>
#include <cstring>

unsigned int bStringHashUpper(const char* text)
{
    unsigned int hash = ~0u;
    for (signed char character = *text; character != 0; character = *++text) {
        hash *= 33u;
        character = bUpperAsciiByte(character);
        hash += static_cast<unsigned int>(static_cast<int>(character));
    }
    return hash;
}

unsigned int bStringHash(const char* text)
{
    unsigned int hash = ~0u;
    while (*text != 0) {
        hash = hash * 33u + static_cast<unsigned char>(*text);
        ++text;
    }
    return hash;
}

unsigned int bStringHash(const char* text, int prefix_hash)
{
    unsigned int hash = static_cast<unsigned int>(prefix_hash);
    while (*text != 0) {
        hash = hash * 33u + static_cast<unsigned char>(*text);
        ++text;
    }
    return hash;
}

int bStrLen(const char* text)
{
    int length = 0;
    if (text != 0) while (text[length] != 0) ++length;
    return length;
}

char* bStrCpy(char* destination, const char* source)
{
    unsigned int i = 0;
    while ((destination[i] = source[i]) != 0)
        ++i;
    return destination;
}

char* bStrNCpy(char* destination, const char* source, int count)
{
    unsigned int i = 0;
    unsigned int remaining = static_cast<unsigned int>(count);
    while (remaining-- != 0 && (destination[i] = source[i]) != 0)
        ++i;
    return destination;
}

char* bSafeStrCpy(char* destination, const char* from, int max_size)
{
    int i = 0;
    if (from != 0) {
        const int limit = static_cast<int>(static_cast<unsigned int>(max_size) - 1u);
        while (i < limit && from[i] != 0) {
            destination[i] = from[i];
            ++i;
        }
    }
    destination[i] = 0;
    return destination;
}

int bStrCmp(const char* first, const char* second)
{
    if (first == 0) return second != 0 ? -1 : 0;
    if (second == 0) return 1;
    signed char a;
    signed char b;
    do {
        a = static_cast<signed char>(*first++);
        b = static_cast<signed char>(*second++);
    } while (a != 0 && b != 0 && a == b);
    return static_cast<int>(a) - static_cast<int>(b);
}

int bStrNCmp(const char* first, const char* second, int count)
{
    if (first == 0) return second != 0 ? -1 : 0;
    if (second == 0) return 1;
    unsigned int remaining = static_cast<unsigned int>(count);
    while (remaining-- && *first && *second && *first++ == *second++) {}
    if (static_cast<int>(remaining) >= 0) {
        if (*first) return 1;
        if (*second) return -1;
        return static_cast<signed char>(first[-1]) - static_cast<signed char>(second[-1]);
    }
    return 0;
}

int bStrICmp(const char* first, const char* second)
{
    if (first == 0) return second != 0 ? -1 : 0;
    if (second == 0) return 1;
    signed char a;
    signed char b;
    do {
        a = bUpperAsciiByte(*first++);
        b = bUpperAsciiByte(*second++);
    } while (a != 0 && b != 0 && a == b);
    return a - b;
}

int bStrNICmp(const char* s1, const char* s2, int n)
{
    if (s1 == 0) return s2 != 0 ? -1 : 0;
    unsigned int remaining;
    if (!s2) goto greater;
    remaining = static_cast<unsigned int>(n);
    while (remaining-- && *s1 && *s2 && bUpperAsciiByte(*s1++) == bUpperAsciiByte(*s2++)) {}
    if (static_cast<int>(remaining) >= 0) {
        if (*s1) {
        greater:
            return 1;
        }
        if (*s2) return -1;
        return bUpperAsciiByte(s1[-1]) - bUpperAsciiByte(s2[-1]);
    }
    return 0;
}

char* bStrCat(char* to, const char* s1, const char* s2)
{
    int index = 0;
    while (s1[index] != 0)
    {
        to[index] = s1[index];
        ++index;
    }
    int next = 0;
    while (s2[next]) to[index++] = s2[next++];
    to[index] = 0;
    return to;
}

const char* bStrChr(const char* text, int character)
{
    if (text != 0) {
        do {
            if (static_cast<signed char>(*text) == character) return text;
        } while (*text++ != 0);
    }
    return 0;
}

void bToUpper(char* s)
{
    signed char* cursor = reinterpret_cast<signed char*>(s);
    if (*cursor)
    {
        signed char next;
        do
        {
            signed char character = *cursor;
            if (character >= 'a' && character <= 'z')
                character &= ASCII_UPPERCASE_MASK;
            *cursor = character;
            next = cursor[1];
            ++cursor;
        } while (next);
    }
}

long bStrToLong(const char* s)
{
    if (s[0] == '0' && s[1] == 'x') {
        s += 2;
        unsigned int result = 0;
        while (*s != 0) {
            signed char character = static_cast<signed char>(*s);
            int digit;
            if (bIsAsciiDigit(character)) digit = character - '0';
            else {
                character = bUpperAsciiByte(character);
                if (character < 'A' || character > 'F') break;
                digit = character - '7';
            }
            result = (result << 4) + static_cast<unsigned int>(digit);
            ++s;
        }
        return static_cast<long>(static_cast<int>(result));
    }
    bool negative = false;
    if (*s == '-') { negative = true; ++s; }
    else if (*s == '+') ++s;
    unsigned int result = 0;
    while (*s != 0) {
        signed char character = static_cast<signed char>(*s);
        if (!bIsAsciiDigit(character)) break;
        result = result * 10u + static_cast<unsigned int>(character - '0');
        ++s;
    }
    if (negative) result = 0u - result;
    return static_cast<long>(static_cast<int>(result));
}

int bStrLen(const unsigned short* text)
{
    int length = 0;
    if (text != 0) while (text[length] != 0) ++length;
    return length;
}

unsigned short* bStrCpy(unsigned short* destination, const unsigned short* source)
{
    unsigned int i = 0;
    while ((destination[i] = source[i]) != 0)
        ++i;
    return destination;
}

unsigned short* bStrCpy(unsigned short* destination, const char* source)
{
    unsigned int i = 0;
    while ((destination[i] = static_cast<unsigned short>(static_cast<signed char>(source[i]))) != 0)
        ++i;
    return destination;
}

unsigned short* bStrNCpy(unsigned short* to, const unsigned short* from, int m)
{
    unsigned int i = 0;
    unsigned int remaining = static_cast<unsigned int>(m);
    while (remaining-- != 0 && (to[i] = from[i]) != 0)
        ++i;
    return to;
}

unsigned short* bStrNCpy(unsigned short* destination, const char* source, int count)
{
    unsigned int i = 0;
    unsigned int remaining = static_cast<unsigned int>(count);
    while (remaining-- != 0 && (destination[i] = static_cast<unsigned short>(static_cast<signed char>(source[i]))) != 0)
        ++i;
    return destination;
}

int bStrCmp(const unsigned short* s1, const unsigned short* s2)
{
    unsigned short a;
    unsigned short b;
    do {
        a = *s1++;
        b = *s2++;
    } while (a != 0 && b != 0 && a == b);
    return static_cast<int>(a) - static_cast<int>(b);
}

int bStrNCmp(const unsigned short* s1, const unsigned short* s2, int n)
{
    unsigned int remaining = static_cast<unsigned int>(n);
    while (remaining-- && *s1 && *s2 && *s1++ == *s2++) {}
    if (static_cast<int>(remaining) >= 0) {
        if (*s1) return 1;
        if (*s2) return -1;
        return s1[-1] - s2[-1];
    }
    return 0;
}

const char* bStrStr(const char* s1, const char* s2)
{
    int length = bStrLen(s2);
    while (*s1 != 0) {
        if (*s1 == *s2 && bStrNCmp(s1, s2, length) == 0) return s1;
        ++s1;
    }
    return 0;
}

const char* bStrIStr(const char* s1, const char* s2)
{
    int length = bStrLen(s2);
    while (*s1 != 0) {
        if (bStrNICmp(s1, s2, length) == 0) return s1;
        ++s1;
    }
    return 0;
}

unsigned short* bStrCat(unsigned short* to, const unsigned short* s1, const unsigned short* s2)
{
    int index = 0;
    while (s1[index] != 0)
    {
        to[index] = s1[index];
        ++index;
    }
    int next = 0;
    while (s2[next]) to[index++] = s2[next++];
    to[index] = 0;
    return to;
}

int bMatchNameWithWildcard(const char* wild, const char* string)
{
    const char* savedPattern = 0;
    const char* savedName = 0;
    while (*string != 0 && *wild != '*') {
        signed char a = static_cast<signed char>(*wild);
        signed char b = static_cast<signed char>(*string);
        a = bUpperAsciiByte(a);
        b = bUpperAsciiByte(b);
        if (a != b && *wild != '?') return 0;
        ++wild;
        ++string;
    }
    while (*string != 0) {
        if (*wild == '*') {
            ++wild;
            if (*wild == 0) return 1;
            savedPattern = wild;
            savedName = string + 1;
        } else {
            signed char a = static_cast<signed char>(*wild);
            signed char b = static_cast<signed char>(*string);
            a = bUpperAsciiByte(a);
            b = bUpperAsciiByte(b);
            if (a == b || *wild == '?') {
                ++wild;
                ++string;
            } else {
                string = savedName++;
                wild = savedPattern;
            }
        }
    }
    while (*wild == '*') ++wild;
    return *wild == 0;
}

struct bSharedString
{
    unsigned short Size;
    unsigned short Prev;
    unsigned short Count;
    char String[2];
    bSharedString* GetNext();
    bSharedString* GetPrev();
};

class bSharedStringPool
{
public:
    int StringTableSize;
    int StringTableSizeBytes;
    bSharedString* StringTable;
    bMutex Mutex;
    int NumBytesAllocated;
    int MostBytesAllocated;
    int NumStringsAllocated;
    int MostStringsAllocated;
    bSharedString* FastLookupTable[2048];
    unsigned char FastLookupTableCount[2048];
    bSharedString* LargestFreeString;

    bSharedStringPool();
    ~bSharedStringPool();
    void Init(int size);
    void Close();
    const char* Allocate(const char* text);
    void Free(const char* text);
    void Dump();
    void Validate();
    short GetIndex(const char* text);
    bSharedString* GetSharedString(int index);
    const char* GetString(int index);
private:
    bSharedString* GetStringTableStart();
    bSharedString* GetStringTableEnd();
};

bSharedStringPool gSharedStringPool;

void bSharedStringPool::Init(int size)
{
    unsigned int units = static_cast<unsigned int>(size) >> 3;
    unsigned int bytes = units << 3;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Create();
    bSharedString* table = static_cast<bSharedString*>(bWareMalloc(static_cast<int>(bytes), 0, 0, 0));
    StringTableSize = static_cast<int>(units);
    StringTableSizeBytes = static_cast<int>(bytes);
    StringTable = table;
    table->Count = 0;
    table->Size = static_cast<unsigned short>(StringTableSize);
    table->Prev = 0;
    table->String[0] = 0;
    LargestFreeString = table;
}

void bSharedStringPool::Close()
{
    if (StringTable)
    {
        bFree(StringTable);
        StringTable = 0;
        StringTableSizeBytes = 0;
        StringTableSize = 0;
        LargestFreeString = 0;
        reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Destroy();
    }
}

const char* bSharedStringPool::Allocate(const char* text)
{
    if (!text) return 0;
    if (!StringTable) return 0;
    Mutex.Lock();
    unsigned int hash = bStringHash(text) & B_STRING_POOL_BUCKET_MASK;
    bSharedString* cached = FastLookupTable[hash];
    if (cached && !bStrCmp(text, cached->String))
    {
        ++cached->Count;
        Mutex.Unlock();
        return cached->String;
    }
    if (FastLookupTableCount[hash] && (FastLookupTableCount[hash] != 1 || !cached))
    {
        for (bSharedString* entry = StringTable; entry != StringTable + StringTableSize; entry += entry->Size)
        {
            if (entry->Count && !bStrCmp(text, entry->String))
            {
                FastLookupTable[hash] = entry;
                ++entry->Count;
                Mutex.Unlock();
                return entry->String;
            }
        }
    }
    unsigned int required = (static_cast<unsigned int>(bStrLen(text)) + 14u) >> 3;
    bSharedString* entry = LargestFreeString;
    for (;;)
    {
        if (!entry->Count && static_cast<int>(entry->Size) >= static_cast<int>(required))
            break;
        entry += entry->Size;
        if (entry == StringTable + StringTableSize)
            entry = StringTable;
        if (entry == LargestFreeString)
        {
            Mutex.Unlock();
            return 0;
        }
    }
    if (static_cast<int>(entry->Size) > static_cast<int>(required))
    {
        bSharedString* remainder = entry + required;
        remainder->Size = static_cast<unsigned short>(entry->Size - required);
        remainder->Prev = static_cast<unsigned short>(remainder - entry);
        remainder->Count = 0;
        remainder->String[0] = 0;
        bSharedString* next = remainder + remainder->Size;
        if (next != StringTable + StringTableSize)
            next->Prev = static_cast<unsigned short>(next - remainder);
    }
    entry->Size = static_cast<unsigned short>(required);
    entry->Count = 1;
    bStrCpy(entry->String, text);
    FastLookupTable[hash] = entry;
    ++FastLookupTableCount[hash];
    NumBytesAllocated += static_cast<int>(required << 3);
    if (NumBytesAllocated > MostBytesAllocated)
        MostBytesAllocated = NumBytesAllocated;
    ++NumStringsAllocated;
    if (NumStringsAllocated > MostStringsAllocated)
        MostStringsAllocated = NumStringsAllocated;
    LargestFreeString = entry + entry->Size;
    if (LargestFreeString == StringTable + StringTableSize)
        LargestFreeString = StringTable;
    Mutex.Unlock();
    return entry->String;
}

void bSharedStringPool::Free(const char* s)
{
    if (!s)
        return;
    const int index = GetIndex(s);
    if (index == -1)
        return;
    bSharedString* entry = StringTable + index;
    Mutex.Lock();
    --entry->Count;
    if (!entry->Count)
    {
        unsigned int hash = bStringHash(s) & B_STRING_POOL_BUCKET_MASK;
        if (FastLookupTable[hash] == entry)
            FastLookupTable[hash] = 0;
        --FastLookupTableCount[hash];
        entry->String[0] = 0;
        NumBytesAllocated += -static_cast<int>(entry->Size) * 8;
        --NumStringsAllocated;
        bSharedString* next = entry + entry->Size;
        if (next != StringTable + StringTableSize && !next->Count)
        {
            entry->Size = static_cast<unsigned short>(entry->Size + next->Size);
            next += next->Size;
            if (next != StringTable + StringTableSize)
                next->Prev = static_cast<unsigned short>(next - entry);
        }
        bSharedString* previous = entry - entry->Prev;
        if (entry != StringTable && !previous->Count)
        {
            previous->Size = static_cast<unsigned short>(previous->Size + entry->Size);
            next = entry + entry->Size;
            if (next != StringTable + StringTableSize)
                next->Prev = static_cast<unsigned short>(next - previous);
            entry = previous;
        }
        if (entry->Size > LargestFreeString->Size)
            LargestFreeString = entry;
    }
    Mutex.Unlock();
}

void bSharedStringPool::Dump()
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    Validate();
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
}

void bSharedStringPool::Validate()
{
    const bSharedString* end = GetStringTableEnd();

    for (const volatile bSharedString* entry = StringTable; entry != end; entry += entry->Size) {}
}

void bInitSharedStringPool(int size)
{
    gSharedStringPool.Init(size);
}

void bCloseSharedStringPool()
{
    gSharedStringPool.Close();
}

const char* bAllocateSharedString(const char* s)
{
    return gSharedStringPool.Allocate(s);
}

void bFreeSharedString(const char* s)
{
    gSharedStringPool.Free(s);
}

void bDumpSharedStrings()
{
    gSharedStringPool.Dump();
}

int bGetSharedStringIndex(const char* s)
{
    int index = static_cast<int>(reinterpret_cast<unsigned int>(s) - reinterpret_cast<unsigned int>(gSharedStringPool.StringTable)) >> 3;
    if (index < 0 || index >= gSharedStringPool.StringTableSize)
        index = -1;
    return index;
}

const char* bGetSharedString(int index)
{
    return gSharedStringPool.GetString(index);
}

bSharedStringPool::~bSharedStringPool()
{
    Close();
}

float bStrToFloat(const char* s)
{
    bool negate = false;
    if (*s == '-')
    {
        negate = true;
        ++s;
    }
    else if (*s == '+')
        ++s;

    float value = 0.0f;
    while (bIsAsciiDigit(*s))
    {
        value = value * 10.0f + (*s - '0');
        ++s;
    }
    if (*s == '.')
    {
        float fractional_part = 0.0f;
        float fraction = 1.0f;
        ++s;
        while (bIsAsciiDigit(*s))
        {
            fraction *= 0.100000001490116119384765625f;
            fractional_part += (*s - '0') * fraction;
            ++s;
        }
        if (fractional_part != 0.0f)
        {
            float roundedFraction = static_cast<float>(fractional_part);
            unsigned int bits;
            std::memcpy(&bits, &roundedFraction, sizeof(bits));
            ++bits;
            std::memcpy(&roundedFraction, &bits, sizeof(bits));
            fractional_part = roundedFraction;
        }
        value += fractional_part;
    }
    if (*s == 'e' || *s == 'E')
    {
        int exp = bStrToLong(s + 1);
        float multiplier = 1.0f;

        while (exp >= 8)
        {
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            multiplier *= 10.0f;
            exp -= 8;
        }
        if (exp > 0)
        {
            do { multiplier *= 10.0f; } while (--exp != 0);
        }
        else if (exp < 0)
        {
            unsigned int remaining = 0u - static_cast<unsigned int>(exp);
            do { multiplier *= 0.100000001490116119384765625f; } while (--remaining != 0);
        }
        value *= multiplier;
    }
    return static_cast<float>(negate ? -value : value);
}

bSharedString* bSharedString::GetNext()
{
    return this + Size;
}

bSharedString* bSharedString::GetPrev()
{
    return this - Prev;
}

bSharedStringPool::bSharedStringPool()
{
    std::memset(this, 0, sizeof(*this));
}

short bSharedStringPool::GetIndex(const char* text)
{
    const int offset = static_cast<int>(reinterpret_cast<unsigned int>(text) - reinterpret_cast<unsigned int>(StringTable));
    const int index = offset >> 3;
    if (index < 0 || index >= StringTableSize) return static_cast<short>(-1);
    return static_cast<short>(index);
}

bSharedString* bSharedStringPool::GetSharedString(int index)
{
    if (index == -1) return 0;
    return reinterpret_cast<bSharedString*>(reinterpret_cast<unsigned int>(StringTable) + (static_cast<unsigned int>(index) << 3));
}

const char* bSharedStringPool::GetString(int index)
{
    bSharedString* entry = GetSharedString(index);
    if (!entry) return 0;
    return entry->String;
}

bSharedString* bSharedStringPool::GetStringTableStart()
{
    return StringTable;
}

bSharedString* bSharedStringPool::GetStringTableEnd()
{
    return reinterpret_cast<bSharedString*>(reinterpret_cast<unsigned int>(StringTable) + (static_cast<unsigned int>(StringTableSize) << 3));
}
