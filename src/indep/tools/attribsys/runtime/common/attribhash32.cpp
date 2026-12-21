#include "../attribsys.h"
#include <cstring>

namespace Attrib {
// PC 004517C0; all arithmetic and shifts are from the x86 body.
static unsigned int hash32(const unsigned char *k, unsigned int length, unsigned int initval) {
    unsigned int len = length;
    unsigned int a, b, c;
    a = b = 0x9e3779b9u;
    c = initval;
    while (len >= 12u) {
        b += ((static_cast<unsigned int>(k[7]) * 256u + k[6]) * 256u + k[5]) * 256u + k[4];
        c += ((static_cast<unsigned int>(k[11]) * 256u + k[10]) * 256u + k[9]) * 256u + k[8];
        a += ((static_cast<unsigned int>(k[3]) * 256u + k[2]) * 256u + k[1]) * 256u + k[0];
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
        len -= 12u;
    }
    c += length;
    switch (len) {
    case 11: c += static_cast<unsigned int>(k[10]) << 24; /* fall through */
    case 10: c += static_cast<unsigned int>(k[9]) << 16; /* fall through */
    case 9: c += static_cast<unsigned int>(k[8]) << 8; /* fall through */
    case 8: b += static_cast<unsigned int>(k[7]) << 24; /* fall through */
    case 7: b += static_cast<unsigned int>(k[6]) << 16; /* fall through */
    case 6: b += static_cast<unsigned int>(k[5]) << 8; /* fall through */
    case 5: b += static_cast<unsigned int>(k[4]); /* fall through */
    case 4: a += static_cast<unsigned int>(k[3]) << 24; /* fall through */
    case 3: a += static_cast<unsigned int>(k[2]) << 16; /* fall through */
    case 2: a += static_cast<unsigned int>(k[1]) << 8; /* fall through */
    case 1: a += static_cast<unsigned int>(k[0]); /* fall through */
    default: break;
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

// PC 004519D0.
unsigned int StringHash32(const char *k) {
    if (!k || !*k)
        return 0;
    return hash32(reinterpret_cast<const unsigned char *>(k), static_cast<unsigned int>(std::strlen(k)), 0xabcdef00u);
}

// PC 00451A00.
unsigned int StringHash32(const void *k, unsigned int bytes) {
    if (!k || bytes <= 0u)
        return 0;
    return hash32(static_cast<const unsigned char *>(k), bytes, 0xabcdef00u);
}

}
