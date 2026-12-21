#include "stringhash.h"
#include <cstring>

// PC 005CC090..005CC205. PS2 hash32__FPCUcUiUi.
static unsigned int hash32(const unsigned char* k, unsigned int length, unsigned int initval)
{
    unsigned int a,b,c,remaining;
    remaining=length;
    a=b=0x9E3779B9u;
    c=initval;
    while (remaining >= 12)
    {
        b += *reinterpret_cast<const unsigned int*>(k+4);
        c += *reinterpret_cast<const unsigned int*>(k+8);
        a += *reinterpret_cast<const unsigned int*>(k);
        a -= b; a -= c; a ^= c >> 13;
        b -= c; b -= a; b ^= a << 8;
        c -= a; c -= b; c ^= b >> 13;
        a -= b; a -= c; a ^= c >> 12;
        b -= c; b -= a; b ^= a << 16;
        c -= a; c -= b; c ^= b >> 5;
        a -= b; a -= c; a ^= c >> 3;
        b -= c; b -= a; b ^= a << 10;
        c -= a; c -= b; c ^= b >> 15;
        k += 12;
        remaining -= 12;
    }
    c += length;
    switch (remaining)
    {
    case 11: c += static_cast<unsigned int>(k[10]) << 24; 
    case 10: c += static_cast<unsigned int>(k[9]) << 16; 
    case 9: c += static_cast<unsigned int>(k[8]) << 8; 
    case 8: b += static_cast<unsigned int>(k[7]) << 24; 
    case 7: b += static_cast<unsigned int>(k[6]) << 16; 
    case 6: b += static_cast<unsigned int>(k[5]) << 8; 
    case 5: b += k[4]; 
    case 4: a += static_cast<unsigned int>(k[3]) << 24; 
    case 3: a += static_cast<unsigned int>(k[2]) << 16; 
    case 2: a += static_cast<unsigned int>(k[1]) << 8; 
    case 1: a += k[0];
    }
    a -= b; a -= c; a ^= c >> 13;
        b -= c; b -= a; b ^= a << 8;
        c -= a; c -= b; c ^= b >> 13;
        a -= b; a -= c; a ^= c >> 12;
        b -= c; b -= a; b ^= a << 16;
        c -= a; c -= b; c ^= b >> 5;
        a -= b; a -= c; a ^= c >> 3;
        b -= c; b -= a; b ^= a << 10;
        c -= a; c -= b; c ^= b >> 15;
    return c;
}

// PC 005CC240..005CC26E. PS2 stringhash32__FPCc.
unsigned int stringhash32(const char* k)
{
    if (!k || !*k) return 0;
    const unsigned int length = static_cast<unsigned int>(std::strlen(k));
    return hash32(reinterpret_cast<const unsigned char*>(k), length, 0xABCDEF00u);
}

// PC 005CC270..005CC292. PS2 stringhash32__FPCvUi.
unsigned int stringhash32(const void* k, unsigned int bytes)
{
    return k && bytes > 0 ? hash32(static_cast<const unsigned char*>(k), bytes, 0xABCDEF00u) : 0;
}

// PC 005CC2A0..005CC2C1. PS2 stringhash32__FPCvUiUi.
unsigned int stringhash32(const void* k, unsigned int bytes, unsigned int seed)
{
    return k && bytes > 0 ? hash32(static_cast<const unsigned char*>(k), bytes, seed) : 0;
}

// PC 005CC2D0..005CCB2F. PS2 hash64__FPCUcUiUl.
static uint64_t hash64(const unsigned char* k, unsigned int length, uint64_t initval)
{
    uint64_t a = initval, b = initval, c = UINT64_C(0x9E3779B97F4A7C13);
    unsigned int remaining = length;
    while (remaining >= 24)
    {
        b += ((((((uint64_t(k[15]) * 256u + k[14]) * 256u + k[13])
            * 256u + k[12]) * 256u + k[11]) * 256u + k[10])
            * 256u + k[9]) * 256u + k[8];
        c += ((((((uint64_t(k[23]) * 256u + k[22]) * 256u + k[21])
            * 256u + k[20]) * 256u + k[19]) * 256u + k[18])
            * 256u + k[17]) * 256u + k[16];
        a += ((((((uint64_t(k[7]) * 256u + k[6]) * 256u + k[5])
            * 256u + k[4]) * 256u + k[3]) * 256u + k[2])
            * 256u + k[1]) * 256u + k[0];
        a -= b; a -= c; a ^= c >> 43;
        b -= c; b -= a; b ^= a << 9;
        c -= a; c -= b; c ^= b >> 8;
        a -= b; a -= c; a ^= c >> 38;
        b -= c; b -= a; b ^= a << 23;
        c -= a; c -= b; c ^= b >> 5;
        a -= b; a -= c; a ^= c >> 35;
        b -= c; b -= a; b ^= a << 49;
        c -= a; c -= b; c ^= b >> 11;
        a -= b; a -= c; a ^= c >> 12;
        b -= c; b -= a; b ^= a << 18;
        c -= a; c -= b; c ^= b >> 22;
        k += 24;
        remaining -= 24;
    }
    c += length;
    switch (remaining)
    {
    case 23: c += uint64_t(k[22]) << 56; 
    case 22: c += uint64_t(k[21]) << 48; 
    case 21: c += uint64_t(k[20]) << 40; 
    case 20: c += uint64_t(k[19]) << 32; 
    case 19: c += uint64_t(k[18]) << 24; 
    case 18: c += uint64_t(k[17]) << 16; 
    case 17: c += uint64_t(k[16]) << 8; 
    case 16: b += uint64_t(k[15]) << 56; 
    case 15: b += uint64_t(k[14]) << 48; 
    case 14: b += uint64_t(k[13]) << 40; 
    case 13: b += uint64_t(k[12]) << 32; 
    case 12: b += uint64_t(k[11]) << 24; 
    case 11: b += uint64_t(k[10]) << 16; 
    case 10: b += uint64_t(k[9]) << 8; 
    case 9: b += uint64_t(k[8]) << 0; 
    case 8: a += uint64_t(k[7]) << 56; 
    case 7: a += uint64_t(k[6]) << 48; 
    case 6: a += uint64_t(k[5]) << 40; 
    case 5: a += uint64_t(k[4]) << 32; 
    case 4: a += uint64_t(k[3]) << 24; 
    case 3: a += uint64_t(k[2]) << 16; 
    case 2: a += uint64_t(k[1]) << 8; 
    case 1: a += uint64_t(k[0]) << 0;
    }
    a -= b; a -= c; a ^= c >> 43;
        b -= c; b -= a; b ^= a << 9;
        c -= a; c -= b; c ^= b >> 8;
        a -= b; a -= c; a ^= c >> 38;
        b -= c; b -= a; b ^= a << 23;
        c -= a; c -= b; c ^= b >> 5;
        a -= b; a -= c; a ^= c >> 35;
        b -= c; b -= a; b ^= a << 49;
        c -= a; c -= b; c ^= b >> 11;
        a -= b; a -= c; a ^= c >> 12;
        b -= c; b -= a; b ^= a << 18;
        c -= a; c -= b; c ^= b >> 22;
    return c;
}

// PC 005CCB90..005CCBC6. PS2 stringhash64__FPCc.
uint64_t stringhash64(const char* k)
{
    if (!k || !*k) return 0;
    const unsigned int length=static_cast<unsigned int>(std::strlen(k));
    return hash64(reinterpret_cast<const unsigned char*>(k), length, UINT64_C(0xABCDEF0011223344));
}

// PC 005CCBD0..005CCBF9. PS2 stringhash64__FPCvUi.
uint64_t stringhash64(const void* k, unsigned int bytes)
{
    return k && bytes > 0 ? hash64(static_cast<const unsigned char*>(k), bytes, UINT64_C(0xABCDEF0011223344)) : 0;
}

// PC 005CCC00..005CCC29. PS2 stringhash64__FPCvUiUl.
uint64_t stringhash64(const void* k, unsigned int bytes, uint64_t seed)
{
    return k && bytes > 0 ? hash64(static_cast<const unsigned char*>(k), bytes, seed) : 0;
}
