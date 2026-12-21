#include "UMath.h"
extern unsigned int pcFixedPointMask;
extern float pcFixedPointScale, pcFixedPointReciprocal;
extern "C" void xyzrottom3(float rx, float ry, float rz, UMath::Matrix3* result);
extern "C" void m3toquat(const UMath::Matrix3* matrix, UMath::Quaternion* result);
extern "C" void quattom3(const UMath::Quaternion* q, UMath::Matrix3* matrix);
extern "C" void m3toxyzrot(const UMath::Matrix3* matrix, float* rx, float* ry, float* rz);
// Original source owner: indep/libs/support/utility/UBitPack.cpp.

// PC 005C5CE0..005C5D3F. Aligned-word addressing and the original crossing
// shifts are retained; they are not replaced by a normalized bitstream reader.
unsigned int GetIntBitField(const void* data, unsigned int start, unsigned int size)
{
    unsigned int address = reinterpret_cast<unsigned int>(data);
    const unsigned int* word = reinterpret_cast<const unsigned int*>((address + (start >> 3)) & ~3u);
    unsigned int offset = start + (address << 3) - (reinterpret_cast<unsigned int>(word) << 3);
    int spill = static_cast<int>(offset + size - 32);
    if (spill < 0) spill = 0;
    unsigned int value = *word;
    value = (value >> offset) & (~0u >> (spill - size + 32));
    if (spill > 0) value |= word[1] << (32 - spill);
    return value;
}

// PC 005C5D40..005C5DBF.
void SetIntBitField(unsigned int value, void* data, unsigned int start, unsigned int size)
{
    unsigned int address = reinterpret_cast<unsigned int>(data);
    unsigned int* word = reinterpret_cast<unsigned int*>((address + (start >> 3)) & ~3u);
    unsigned int offset = start + (address - reinterpret_cast<unsigned int>(word)) * 8;
    int spill = static_cast<int>(offset + size - 32);
    if (spill < 0) spill = 0;
    unsigned int mask = ~0u >> ((32 - size + spill) & 31);
    *word = (*word & ~(mask << (offset & 31))) | ((value & mask) << (offset & 31));
    if (spill > 0)
    {
        unsigned int shift = (32 - spill) & 31;
        word[1] = (word[1] & (~0u >> shift)) | (value >> shift);
    }
}

// PC 005C5DC0..005C5DFE; denominator is the original signed 32-bit value.
float GetFloatBitField(const void* data, unsigned int start, unsigned int size)
{
    unsigned int value = GetIntBitField(data, start, size);
    int denominator = static_cast<int>((1u << size) - 1);
    return static_cast<float>(value) / denominator;
}

// PC 005C5E00..005C5E32. The original ftol2 returns a 64-bit integer and the
// bit-field writer consumes its low dword.
void SetFloatBitField(float value, void* data, unsigned int start, unsigned int size)
{
    int denominator = static_cast<int>((1u << size) - 1);
    unsigned int integer = static_cast<unsigned int>(static_cast<long long>(denominator * value));
    SetIntBitField(integer, data, start, size);
}

// R26 native 005CE330..005CE3BD.
void DecompressQuaternion(const unsigned int* compressedQuat, UMath::Vector4& q)
{
    const float rz = static_cast<float>(static_cast<float>(compressedQuat[2] & pcFixedPointMask) * pcFixedPointReciprocal);
    const float ry = static_cast<float>(static_cast<float>(compressedQuat[1] & pcFixedPointMask) * pcFixedPointReciprocal);
    const float rx = static_cast<float>(static_cast<float>(compressedQuat[0] & pcFixedPointMask) * pcFixedPointReciprocal);
    UMath::Matrix3 m;
    xyzrottom3(rx, ry, rz, &m);
    m3toquat(&m, &q);
}

// R26 native 005D1ED0..005D1F4B.
#pragma optimize("w", on)
void CompressQuaternion(const UMath::Vector4& q, unsigned int* compressedQuat)
{
    UMath::Matrix3 m;
    float rx, ry, rz;
    quattom3(&q, &m);
    m3toxyzrot(&m, &rx, &ry, &rz);
    compressedQuat[0] = static_cast<unsigned int>(static_cast<long long>(rx * pcFixedPointScale)) & pcFixedPointMask;
    compressedQuat[1] = static_cast<unsigned int>(static_cast<long long>(ry * pcFixedPointScale)) & pcFixedPointMask;
    compressedQuat[2] = static_cast<unsigned int>(static_cast<long long>(rz * pcFixedPointScale)) & pcFixedPointMask;
}
#pragma optimize("", on)
