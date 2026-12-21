#include "../Misc/MD5.hpp"
#include "../../bware/inc/bware.hpp"

// PC 0065B6E0 | PS2 Update__3MD5PCvi
void MD5::Update(const void* buffer, int length)
{
    const unsigned char* input = static_cast<const unsigned char*>(buffer);
    if (computed == true) Reset();
    if (length < 0) length = bStrLen(reinterpret_cast<const char*>(input));
    unsigned int index = uCount & 0x3Fu;
    for (; length > 0; --length)
    {
        strData[index++] = *input;
        ++input;
        ++uCount;
        if (index == 64)
        {
            _Transform();
            index = 0;
        }
    }
}

// PC 0065B760 | PS2 GetRaw__3MD5
void* MD5::GetRaw()
{
    if (!uCount) return 0;
    if (!computed) _Final();
    return rawMD5;
}

// PC 0065B790 | PS2 GetString__3MD5
const char* MD5::GetString()
{
    if (!uCount) return 0;
    if (!computed) _Final();
    return reinterpret_cast<const char*>(strMD5);
}

// PC 00650410 | PS2 _Transform__3MD5
void MD5::_Transform()
{
    unsigned int uData[16];
    const unsigned char* input = strData + 64;
    for (unsigned int i = 16; i > 0; )
    {
        unsigned int word = *--input;
        word = (word << 8) + *--input;
        word = (word << 8) + *--input;
        word = (word << 8) + *--input;
        uData[--i] = word;
    }
    unsigned int a = uRegs[0], b = uRegs[1], c = uRegs[2], d = uRegs[3];

    // PC round 1: all sixteen updates retain their decoded word/constant/rotation.
    a += (d ^ ((c ^ d) & b)) + uData[0] + 0xD76AA478u;
    a = (a << 7) | (a >> 25);
    a += b;
    d += (c ^ ((b ^ c) & a)) + uData[1] + 0xE8C7B756u;
    d = (d << 12) | (d >> 20);
    d += a;
    c += (b ^ ((a ^ b) & d)) + uData[2] + 0x242070DBu;
    c = (c << 17) | (c >> 15);
    c += d;
    b += (a ^ ((d ^ a) & c)) + uData[3] + 0xC1BDCEEEu;
    b = (b << 22) | (b >> 10);
    b += c;
    a += (d ^ ((c ^ d) & b)) + uData[4] + 0xF57C0FAFu;
    a = (a << 7) | (a >> 25);
    a += b;
    d += (c ^ ((b ^ c) & a)) + uData[5] + 0x4787C62Au;
    d = (d << 12) | (d >> 20);
    d += a;
    c += (b ^ ((a ^ b) & d)) + uData[6] + 0xA8304613u;
    c = (c << 17) | (c >> 15);
    c += d;
    b += (a ^ ((d ^ a) & c)) + uData[7] + 0xFD469501u;
    b = (b << 22) | (b >> 10);
    b += c;
    a += (d ^ ((c ^ d) & b)) + uData[8] + 0x698098D8u;
    a = (a << 7) | (a >> 25);
    a += b;
    d += (c ^ ((b ^ c) & a)) + uData[9] + 0x8B44F7AFu;
    d = (d << 12) | (d >> 20);
    d += a;
    c += (b ^ ((a ^ b) & d)) + uData[10] + 0xFFFF5BB1u;
    c = (c << 17) | (c >> 15);
    c += d;
    b += (a ^ ((d ^ a) & c)) + uData[11] + 0x895CD7BEu;
    b = (b << 22) | (b >> 10);
    b += c;
    a += (d ^ ((c ^ d) & b)) + uData[12] + 0x6B901122u;
    a = (a << 7) | (a >> 25);
    a += b;
    d += (c ^ ((b ^ c) & a)) + uData[13] + 0xFD987193u;
    d = (d << 12) | (d >> 20);
    d += a;
    c += (b ^ ((a ^ b) & d)) + uData[14] + 0xA679438Eu;
    c = (c << 17) | (c >> 15);
    c += d;
    b += (a ^ ((d ^ a) & c)) + uData[15] + 0x49B40821u;
    b = (b << 22) | (b >> 10);
    b += c;

    // PC round 2: all sixteen updates retain their decoded word/constant/rotation.
    a += (c ^ ((b ^ c) & d)) + uData[1] + 0xF61E2562u;
    a = (a << 5) | (a >> 27);
    a += b;
    d += (b ^ ((a ^ b) & c)) + uData[6] + 0xC040B340u;
    d = (d << 9) | (d >> 23);
    d += a;
    c += (a ^ ((d ^ a) & b)) + uData[11] + 0x265E5A51u;
    c = (c << 14) | (c >> 18);
    c += d;
    b += (d ^ ((c ^ d) & a)) + uData[0] + 0xE9B6C7AAu;
    b = (b << 20) | (b >> 12);
    b += c;
    a += (c ^ ((b ^ c) & d)) + uData[5] + 0xD62F105Du;
    a = (a << 5) | (a >> 27);
    a += b;
    d += (b ^ ((a ^ b) & c)) + uData[10] + 0x02441453u;
    d = (d << 9) | (d >> 23);
    d += a;
    c += (a ^ ((d ^ a) & b)) + uData[15] + 0xD8A1E681u;
    c = (c << 14) | (c >> 18);
    c += d;
    b += (d ^ ((c ^ d) & a)) + uData[4] + 0xE7D3FBC8u;
    b = (b << 20) | (b >> 12);
    b += c;
    a += (c ^ ((b ^ c) & d)) + uData[9] + 0x21E1CDE6u;
    a = (a << 5) | (a >> 27);
    a += b;
    d += (b ^ ((a ^ b) & c)) + uData[14] + 0xC33707D6u;
    d = (d << 9) | (d >> 23);
    d += a;
    c += (a ^ ((d ^ a) & b)) + uData[3] + 0xF4D50D87u;
    c = (c << 14) | (c >> 18);
    c += d;
    b += (d ^ ((c ^ d) & a)) + uData[8] + 0x455A14EDu;
    b = (b << 20) | (b >> 12);
    b += c;
    a += (c ^ ((b ^ c) & d)) + uData[13] + 0xA9E3E905u;
    a = (a << 5) | (a >> 27);
    a += b;
    d += (b ^ ((a ^ b) & c)) + uData[2] + 0xFCEFA3F8u;
    d = (d << 9) | (d >> 23);
    d += a;
    c += (a ^ ((d ^ a) & b)) + uData[7] + 0x676F02D9u;
    c = (c << 14) | (c >> 18);
    c += d;
    b += (d ^ ((c ^ d) & a)) + uData[12] + 0x8D2A4C8Au;
    b = (b << 20) | (b >> 12);
    b += c;

    // PC round 3: all sixteen updates retain their decoded word/constant/rotation.
    a += (b ^ c ^ d) + uData[5] + 0xFFFA3942u;
    a = (a << 4) | (a >> 28);
    a += b;
    d += (a ^ b ^ c) + uData[8] + 0x8771F681u;
    d = (d << 11) | (d >> 21);
    d += a;
    c += (d ^ a ^ b) + uData[11] + 0x6D9D6122u;
    c = (c << 16) | (c >> 16);
    c += d;
    b += (c ^ d ^ a) + uData[14] + 0xFDE5380Cu;
    b = (b << 23) | (b >> 9);
    b += c;
    a += (b ^ c ^ d) + uData[1] + 0xA4BEEA44u;
    a = (a << 4) | (a >> 28);
    a += b;
    d += (a ^ b ^ c) + uData[4] + 0x4BDECFA9u;
    d = (d << 11) | (d >> 21);
    d += a;
    c += (d ^ a ^ b) + uData[7] + 0xF6BB4B60u;
    c = (c << 16) | (c >> 16);
    c += d;
    b += (c ^ d ^ a) + uData[10] + 0xBEBFBC70u;
    b = (b << 23) | (b >> 9);
    b += c;
    a += (b ^ c ^ d) + uData[13] + 0x289B7EC6u;
    a = (a << 4) | (a >> 28);
    a += b;
    d += (a ^ b ^ c) + uData[0] + 0xEAA127FAu;
    d = (d << 11) | (d >> 21);
    d += a;
    c += (d ^ a ^ b) + uData[3] + 0xD4EF3085u;
    c = (c << 16) | (c >> 16);
    c += d;
    b += (c ^ d ^ a) + uData[6] + 0x04881D05u;
    b = (b << 23) | (b >> 9);
    b += c;
    a += (b ^ c ^ d) + uData[9] + 0xD9D4D039u;
    a = (a << 4) | (a >> 28);
    a += b;
    d += (a ^ b ^ c) + uData[12] + 0xE6DB99E5u;
    d = (d << 11) | (d >> 21);
    d += a;
    c += (d ^ a ^ b) + uData[15] + 0x1FA27CF8u;
    c = (c << 16) | (c >> 16);
    c += d;
    b += (c ^ d ^ a) + uData[2] + 0xC4AC5665u;
    b = (b << 23) | (b >> 9);
    b += c;

    // PC round 4: all sixteen updates retain their decoded word/constant/rotation.
    a += (c ^ (b | ~d)) + uData[0] + 0xF4292244u;
    a = (a << 6) | (a >> 26);
    a += b;
    d += (b ^ (a | ~c)) + uData[7] + 0x432AFF97u;
    d = (d << 10) | (d >> 22);
    d += a;
    c += (a ^ (d | ~b)) + uData[14] + 0xAB9423A7u;
    c = (c << 15) | (c >> 17);
    c += d;
    b += (d ^ (c | ~a)) + uData[5] + 0xFC93A039u;
    b = (b << 21) | (b >> 11);
    b += c;
    a += (c ^ (b | ~d)) + uData[12] + 0x655B59C3u;
    a = (a << 6) | (a >> 26);
    a += b;
    d += (b ^ (a | ~c)) + uData[3] + 0x8F0CCC92u;
    d = (d << 10) | (d >> 22);
    d += a;
    c += (a ^ (d | ~b)) + uData[10] + 0xFFEFF47Du;
    c = (c << 15) | (c >> 17);
    c += d;
    b += (d ^ (c | ~a)) + uData[1] + 0x85845DD1u;
    b = (b << 21) | (b >> 11);
    b += c;
    a += (c ^ (b | ~d)) + uData[8] + 0x6FA87E4Fu;
    a = (a << 6) | (a >> 26);
    a += b;
    d += (b ^ (a | ~c)) + uData[15] + 0xFE2CE6E0u;
    d = (d << 10) | (d >> 22);
    d += a;
    c += (a ^ (d | ~b)) + uData[6] + 0xA3014314u;
    c = (c << 15) | (c >> 17);
    c += d;
    b += (d ^ (c | ~a)) + uData[13] + 0x4E0811A1u;
    b = (b << 21) | (b >> 11);
    b += c;
    a += (c ^ (b | ~d)) + uData[4] + 0xF7537E82u;
    a = (a << 6) | (a >> 26);
    a += b;
    d += (b ^ (a | ~c)) + uData[11] + 0xBD3AF235u;
    d = (d << 10) | (d >> 22);
    d += a;
    c += (a ^ (d | ~b)) + uData[2] + 0x2AD7D2BBu;
    c = (c << 15) | (c >> 17);
    c += d;
    b += (d ^ (c | ~a)) + uData[9] + 0xEB86D391u;
    b = (b << 21) | (b >> 11);
    b += c;
    uRegs[0] += a;
    uRegs[1] += b;
    uRegs[2] += c;
    uRegs[3] += d;
}

// PC 00650CB0 | PS2 _Final__3MD5
void MD5::_Final()
{
    static char hexChars[17] = "0123456789abcdef";
    unsigned int index = uCount & 0x3Fu;
    unsigned char pad = 0x80;
    do
    {
        strData[index++] = pad;
        pad = 0;
        if (index == 64)
        {
            _Transform();
            index = 0;
        }
    } while (index != 56);
    strData[56] = static_cast<unsigned char>(uCount << 3);
    strData[57] = static_cast<unsigned char>(uCount >> 5);
    strData[58] = static_cast<unsigned char>(uCount >> 13);
    strData[59] = static_cast<unsigned char>(uCount >> 21);
    strData[60] = static_cast<unsigned char>(uCount >> 29);
    strData[61] = 0;
    strData[62] = 0;
    strData[63] = 0;
    _Transform();
    unsigned int word = 0;
    unsigned char* text = strMD5;
    for (unsigned int i = 0; i < 16; ++i)
    {
        if ((i & 3) == 0) word = uRegs[i >> 2];
        rawMD5[i] = static_cast<unsigned char>(word);
        *text++ = static_cast<unsigned char>(hexChars[(word >> 4) & 15]);
        *text++ = static_cast<unsigned char>(hexChars[word & 15]);
        word >>= 8;
    }
    *text = 0;
    computed = true;
}
