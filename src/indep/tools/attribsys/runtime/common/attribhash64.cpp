#include "../../../../src/Identifiers/MathValues.hpp"
#include "../attribsys.h"
#include <cstring>

namespace Attrib {

static unsigned __int64 hash64(const unsigned char *k, unsigned int length, unsigned __int64 initval) {
    unsigned int len = length;
    unsigned __int64 a, b, c;
    a = b = initval;
    c = STRING_HASH64_INITIAL_MIX;
    while (len >= 24u) {
        b += ((((((static_cast<unsigned __int64>(k[15]) * 256u + k[14])
            * 256u + k[13]) * 256u + k[12]) * 256u + k[11])
            * 256u + k[10]) * 256u + k[9]) * 256u + k[8];
        c += ((((((static_cast<unsigned __int64>(k[23]) * 256u + k[22])
            * 256u + k[21]) * 256u + k[20]) * 256u + k[19])
            * 256u + k[18]) * 256u + k[17]) * 256u + k[16];
        a += ((((((static_cast<unsigned __int64>(k[7]) * 256u + k[6])
            * 256u + k[5]) * 256u + k[4]) * 256u + k[3])
            * 256u + k[2]) * 256u + k[1]) * 256u + k[0];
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
        len -= 24u;
    }
    c += length;
    switch (len) {
    case 23: c += static_cast<unsigned __int64>(k[22]) << 56;
    case 22: c += static_cast<unsigned __int64>(k[21]) << 48;
    case 21: c += static_cast<unsigned __int64>(k[20]) << 40;
    case 20: c += static_cast<unsigned __int64>(k[19]) << 32;
    case 19: c += static_cast<unsigned __int64>(k[18]) << 24;
    case 18: c += static_cast<unsigned __int64>(k[17]) << 16;
    case 17: c += static_cast<unsigned __int64>(k[16]) << 8;
    case 16: b += static_cast<unsigned __int64>(k[15]) << 56;
    case 15: b += static_cast<unsigned __int64>(k[14]) << 48;
    case 14: b += static_cast<unsigned __int64>(k[13]) << 40;
    case 13: b += static_cast<unsigned __int64>(k[12]) << 32;
    case 12: b += static_cast<unsigned __int64>(k[11]) << 24;
    case 11: b += static_cast<unsigned __int64>(k[10]) << 16;
    case 10: b += static_cast<unsigned __int64>(k[9]) << 8;
    case 9: b += static_cast<unsigned __int64>(k[8]);
    case 8: a += static_cast<unsigned __int64>(k[7]) << 56;
    case 7: a += static_cast<unsigned __int64>(k[6]) << 48;
    case 6: a += static_cast<unsigned __int64>(k[5]) << 40;
    case 5: a += static_cast<unsigned __int64>(k[4]) << 32;
    case 4: a += static_cast<unsigned __int64>(k[3]) << 24;
    case 3: a += static_cast<unsigned __int64>(k[2]) << 16;
    case 2: a += static_cast<unsigned __int64>(k[1]) << 8;
    case 1: a += static_cast<unsigned __int64>(k[0]);
    default: break;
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

unsigned __int64 StringHash64(const char *k) {
    if (!k || !*k)
        return 0;
    return hash64(reinterpret_cast<const unsigned char *>(k), static_cast<unsigned int>(std::strlen(k)), STRING_HASH64_SEED);
}

unsigned __int64 StringHash64(const void *k, unsigned int bytes) {
    if (!k || bytes <= 0u)
        return 0;
    return hash64(static_cast<const unsigned char *>(k), bytes, STRING_HASH64_SEED);
}

}
