#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include "../inc/bware.hpp"
#include <cstddef>
#include <cstring>

// PC 00460BC0..00460BED. Uppercase hashing sign-extends each byte.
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

// PC 00460BF0..00460C10. This overload zero-extends each byte.
unsigned int bStringHash(const char* text)
{
    unsigned int hash = ~0u;
    while (*text != 0) {
        hash = hash * 33u + static_cast<unsigned char>(*text);
        ++text;
    }
    return hash;
}

// PC 00460C20..00460C40.
unsigned int bStringHash(const char* text, int seed)
{
    unsigned int hash = static_cast<unsigned int>(seed);
    while (*text != 0) {
        hash = hash * 33u + static_cast<unsigned char>(*text);
        ++text;
    }
    return hash;
}

// PC 00460C50..00460C69.
int bStrLen(const char* text)
{
    int length = 0;
    if (text != 0) while (text[length] != 0) ++length;
    return length;
}

// PC 00460C70..00460C91.
char* bStrCpy(char* destination, const char* source)
{
    unsigned int i = 0;
    while ((destination[i] = source[i]) != 0)
        ++i;
    return destination;
}

// PC 00460CA0..00460CC7. The original does not pad the remainder.
char* bStrNCpy(char* destination, const char* source, int count)
{
    unsigned int i = 0;
    unsigned int remaining = static_cast<unsigned int>(count);
    while (remaining-- != 0 && (destination[i] = source[i]) != 0)
        ++i;
    return destination;
}

// PC 00460CD0..00460D11. Even a nonpositive size writes destination[0].
char* bSafeStrCpy(char* destination, const char* source, int count)
{
    int i = 0;
    if (source != 0) {
        const int limit = static_cast<int>(static_cast<unsigned int>(count) - 1u);
        while (i < limit && source[i] != 0) {
            destination[i] = source[i];
            ++i;
        }
    }
    destination[i] = 0;
    return destination;
}

// PC 00460D20..00460D5D.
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

// PC 00460D60..00460DC5. The final tests use the advanced pointers.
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

// PC 00460DD0..00460E24.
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

// PC 00460E30..00460EC7. Preserve the same pointer/count rules as bStrNCmp.
int bStrNICmp(const char* s1, const char* s2, int n)
{
    if (s1 == 0) return s2 != 0 ? -1 : 0;
    if (s2 == 0) return 1;
    unsigned int remaining = static_cast<unsigned int>(n);
    for (;;) {
        unsigned int before = remaining--;
        if (before == 0 || *s1 == 0 || *s2 == 0) break;
        signed char a = static_cast<signed char>(*s1++);
        signed char b = static_cast<signed char>(*s2++);
        a = bUpperAsciiByte(a);
        b = bUpperAsciiByte(b);
        if (a != b) break;
    }
    if (static_cast<int>(remaining) < 0) return 0;
    if (*s1 != 0) return 1;
    if (*s2 != 0) return -1;
    signed char a = static_cast<signed char>(s1[-1]);
    signed char b = static_cast<signed char>(s2[-1]);
    a = bUpperAsciiByte(a);
    b = bUpperAsciiByte(b);
    return static_cast<int>(a) - static_cast<int>(b);
}

// PC 00460ED0..00460F11. The two inputs are copied into a third buffer.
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

// PC 00460F20..00460F41. The search compares a sign-extended byte to int.
const char* bStrChr(const char* text, int character)
{
    if (text != 0) {
        do {
            if (static_cast<signed char>(*text) == character) return text;
        } while (*text++ != 0);
    }
    return 0;
}

// PC 00460F50..00460F79.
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
                character &= 0x5F;
            *cursor = character;
            next = cursor[1];
            ++cursor;
        } while (next);
    }
}

// PC 00460F80..00461017. Only an initial lowercase "0x" selects hexadecimal.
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

// PC 00461160..00461178.
int bStrLen(const unsigned short* text)
{
    int length = 0;
    if (text != 0) while (text[length] != 0) ++length;
    return length;
}

// PC 00461180..004611B1.
unsigned short* bStrCpy(unsigned short* destination, const unsigned short* source)
{
    unsigned int i = 0;
    while ((destination[i] = source[i]) != 0)
        ++i;
    return destination;
}

// PC 004611C0..004611E9. Bytes 80..FF are sign-extended to FF80..FFFF.
unsigned short* bStrCpy(unsigned short* destination, const char* source)
{
    unsigned int i = 0;
    while ((destination[i] = static_cast<unsigned short>(static_cast<signed char>(source[i]))) != 0)
        ++i;
    return destination;
}

// PC 004611F0..0046121C.
unsigned short* bStrNCpy(unsigned short* to, const unsigned short* from, int m)
{
    unsigned int i = 0;
    unsigned int remaining = static_cast<unsigned int>(m);
    while (remaining-- != 0 && (to[i] = from[i]) != 0)
        ++i;
    return to;
}

// PC 00461220..0046124B.
unsigned short* bStrNCpy(unsigned short* destination, const char* source, int count)
{
    unsigned int i = 0;
    unsigned int remaining = static_cast<unsigned int>(count);
    while (remaining-- != 0 && (destination[i] = static_cast<unsigned short>(static_cast<signed char>(source[i]))) != 0)
        ++i;
    return destination;
}

// PC 00461250..00461284. This overload has no null-pointer guard.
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

// PC 00461290..004612F1. This overload has no null-pointer guard.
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

// PC 00461300..00461358.
const char* bStrStr(const char* s1, const char* s2)
{
    int length = bStrLen(s2);
    while (*s1 != 0) {
        if (*s1 == *s2 && bStrNCmp(s1, s2, length) == 0) return s1;
        ++s1;
    }
    return 0;
}

// PC 00461360..004613A6.
const char* bStrIStr(const char* s1, const char* s2)
{
    int length = bStrLen(s2);
    while (*s1 != 0) {
        if (bStrNICmp(s1, s2, length) == 0) return s1;
        ++s1;
    }
    return 0;
}

// PC 004613B0..0046140A.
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

// PC 00461410..004614D5.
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

static_assert(sizeof(bSharedString) == 8, "PC shared string unit");
static_assert(sizeof(bSharedStringPool) == 0x2840, "PC shared string pool size");
static_assert(sizeof(bMutex) == 32 && offsetof(bSharedStringPool, Mutex) == 12, "Shared string pool mutex");
static_assert(offsetof(bSharedStringPool, LargestFreeString) == 0x283C, "PC pool tail");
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
    unsigned int hash = bStringHash(text) & 0x7FF;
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
        unsigned int hash = bStringHash(s) & 0x7FF;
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
    // Preserve the header reads even when diagnostic output is disabled.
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
        // Process the high exp in groups of eight without reassociating the products.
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
