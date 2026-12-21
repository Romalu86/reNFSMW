#pragma once
#include <cstring>

// Candidate declarations; PC accesses establish these component offsets.
// The PC polygon traversal at 0x00460493 uses a 16-byte bVector3 stride.
struct bVector2 { float x, y; bVector2() {} bVector2(float a, float b) : x(a), y(b) {} bVector2 operator+(const bVector2& other) const; bVector2 operator*(float scale) const; bVector2& operator-=(const bVector2& other); bVector2& operator/=(float divisor); bVector2 operator-(const bVector2& other) const; };
struct bVector3 { float x, y, z, pad; bVector3() {} bVector3(const bVector3& from) : x(from.x), y(from.y), z(from.z) {} bVector3(float a, float b, float c) : x(a), y(b), z(c) {} bVector3(float a, float b, float c, float d) : x(a), y(b), z(c), pad(d) {} float PcDistanceSquared(const bVector3& other) const; bVector3& operator*=(float scale); bVector3& operator/=(float divisor); bVector3& operator-=(const bVector3& source); bVector3& operator+=(const bVector3& source); void PcAccumulate(const bVector3& source); bVector3 operator+(const bVector3& other) const; bVector3 operator-() const; bVector3 operator-(const bVector3& other) const; bVector3 operator*(float scale) const; };
struct bVector4 {
    float x, y, z, w;
    bVector4& operator=(const bVector4& source);
    bVector4& operator+=(const bVector4& other);
    bVector4& operator*=(float scale);
    bVector4 operator+(const bVector4& other) const;
    bVector4 operator-(const bVector4& other) const;
    // Original bMath.hpp line1150; PC inline in bMatrixToQuaternion.
    const float& operator[](int index) const { return (&x)[index]; }
};
struct bMatrix4 {
    bVector4 v0, v1, v2, v3;
    bMatrix4& operator=(const bMatrix4& source);
    void PcSetTranslation(const bVector3& position);
    // Original bMath.hpp line1246; native row stride is16 bytes.
    const bVector4& operator[](int index) const { return (&v0)[index]; }
};
struct bPolar { float r; unsigned short a; };
struct bQuaternion {
    float x, y, z, w;
    bQuaternion& Slerp(bQuaternion& destination, const bQuaternion& other, float t) const;
    void GetMatrix(bMatrix4* destination) const;
    void PcSetAxisAngleTurns(const bVector3& axis,float turns);
    void GetMatrix(bMatrix4& destination) const;
};

extern unsigned int bDefaultSeed;
void bEndianSwap64(void* value);
void bEndianSwap32(void* value);
void bEndianSwap16(void* value);
int bInverse(int value);
int bDiv(int numerator, int denominator);
unsigned int bSqrt32(unsigned int value);
void bSetRandomSeed(unsigned int seed, unsigned int* state);
unsigned int bRandom(int range, unsigned int* state);
unsigned int bRandom(int range);
int bSignedMod(int value, int period);
float bSin(unsigned short angle);
float bSin(float angle);
float bCos(unsigned short angle);
void bInitializeBoundingBox(bVector2* minimum, bVector2* maximum);
void bInitializeBoundingBox(bVector2* minimum, bVector2* maximum, const bVector2* point);
void bExpandBoundingBox(bVector2* minimum, bVector2* maximum, const bVector2* point);
void bExpandBoundingBox(bVector2* minimum, bVector2* maximum, const bVector2* point, float radius);
void bExpandBoundingBox(bVector2* minimum, bVector2* maximum, const bVector2* other_minimum, const bVector2* other_maximum);
int bBoundingBoxIsInside(const bVector2* minimum, const bVector2* maximum, const bVector2* point, float tolerance);
int bBoundingBoxIsInside(const bVector2* minimum, const bVector2* maximum, const bVector2* other_minimum, const bVector2* other_maximum);
int bBoundingBoxOverlapping(const bVector2* minimum, const bVector2* maximum, const bVector2* other_minimum, const bVector2* other_maximum);
float bBoundingBoxDistOutside(const bVector2* minimum, const bVector2* maximum, const bVector2* point);
void bInitializeBoundingBox(bVector3* minimum, bVector3* maximum);
void bInitializeBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* point);
void bExpandBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* point);
void bExpandBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* point, float radius);
void bExpandBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* other_minimum, const bVector3* other_maximum);
int bBoundingBoxIsInside(const bVector3* minimum, const bVector3* maximum, const bVector3* point, float tolerance);
int bBoundingBoxIsInside(const bVector3* minimum, const bVector3* maximum, const bVector3* other_minimum, const bVector3* other_maximum);
int bBoundingBoxOverlapping(const bVector3* minimum, const bVector3* maximum, const bVector3* other_minimum, const bVector3* other_maximum);
float bBoundingBoxDistOutside(const bVector3* minimum, const bVector3* maximum, const bVector3* point);
bVector2* bNormalize(bVector2* destination, const bVector2* source);
bVector2* bNormalize(bVector2* destination, const bVector2* source, float scale);
bVector2* bScaleAdd(bVector2* destination, const bVector2* first, const bVector2* second, float scale);
int bEqual(const bVector2* first, const bVector2* second, float tolerance);

float bRandom(float range, unsigned int* seed);
float bRandom(float range);
float bFMod(float a, float b);
void bSinCos(float* result_sin, float* result_cos, unsigned short angle);
unsigned short bASin(float x);
unsigned short bFastATan(float x, float y);
unsigned short bATan(float x, float y);
unsigned short bOldATan(float x, float y);
void bFixSinCos(int* result_sin, int* result_cos, unsigned short angle);
float DegreesFromBinaryAngle(unsigned short angle);
float TangentFromBinaryAngle(unsigned short angle);
int bFixSin(unsigned short angle);
unsigned short bFixATan(int x);
unsigned short bFixATan(int x, int y);
bPolar* bToPolar(bPolar* destination, const bVector2* cartesian);
void bConvertToBond(bMatrix4& destination, const bMatrix4& source);
void bConvertFromBond(bMatrix4& destination, const bMatrix4& source);
void bMathTimingTest();
int bEqual(const bVector4* first, const bVector4* second, float tolerance);
float bDistToLine(const bVector2* point, const bVector2* first, const bVector2* second);
float bGetPolyArea(const bVector2* vertices, int count);
bool bIsPointInPoly(const bVector2* point, const bVector2* vertices, int count);
bool bIsPointInPoly(const bVector2* point, const bVector3* vertices, int count);
void bInvertMatrix(bMatrix4* destination, const bMatrix4* source);
float fDeterminant(bMatrix4* matrix);
void fInvertMatrix(bMatrix4* destination, bMatrix4* source);
void hermite_basis(bMatrix4* destination, bMatrix4* source, float t0, float t1, float t2, float t3);
void hermite_parameter(bVector4* destination, const bMatrix4* basis, float t);
void bMulMatrix(bMatrix4* destination, const bMatrix4* first, const bMatrix4* second);
void bMulMatrix(bVector4* destination, const bMatrix4* matrix, const bVector4* vector);
void bMulMatrix(bVector3* destination, const bMatrix4* matrix, const bVector3* vector);
bMatrix4* bTransposeMatrix(bMatrix4* destination, const bMatrix4* source);
void bMatrixToQuaternion(bQuaternion& destination, const bMatrix4& matrix);
bQuaternion* bConjugate(bQuaternion* destination, const bQuaternion* source);
float bLength(const bQuaternion* quaternion);

// Original bMath.hpp lines1477/1478, including original parameter spellings.
// PC004700C0..004700CF forwards to bQuaternion::GetMatrix(bMatrix4*).
inline void bQuaternionToMatrix(bMatrix4* matrix, const bQuaternion* quaternion)
{
    quaternion->GetMatrix(matrix);
}

// Original bMath.hpp bBitTable declaration: FDR29 record017380B8.
class bBitTable
{
    int NumBits;
    unsigned char* Bits;
public:
    bBitTable();
    bBitTable(void* memory,int bits);
    void Init(void* memory,int bits);
    // PC inline0072397F..007239A1 in RemoveCurrentStreamingSections.
    void ClearTable() { std::memset(Bits,0,NumBits>>3); }
    void Set(int bit) { Bits[bit>>3]|=static_cast<unsigned char>(1u<<(bit&7)); }
    void Clear(int bit);
    // PC00445100..00445121 returns the selected bit mask, not a Boolean.
    // Original bMath.hpp line1536; original parameter spelling is bit.
    int IsSet(int bit) { return Bits[bit >> 3] & (1 << (bit & 7)); }
};

// Own original bMath.hpp constructor scope in TrackStreamer, lines576/1530.
inline bBitTable::bBitTable()
{
    Bits=0;
    NumBits=0;
}

// Original own Init procedure017B1984; PC complete inlined stores72BD0E..72BD25.
inline void bBitTable::Init(void* mem,int num_bits)
{
    Bits=static_cast<unsigned char*>(mem);
    NumBits=num_bits;
}

// Real PC standalone functions with registered temporary names. Their original
// names and source owners are unproved; this placement follows their purpose.
float PcScalarMinimum(float a, float b);
float PcScalarMaximum(float a, float b);

// Real PC function; original name and ownership remain provisional.
float PcClampScalar(float value, float minimum, float maximum);

// Real PC function; original name and ownership remain provisional.
bMatrix4* PcCopyMatrix4(bMatrix4* destination, const bMatrix4* source);

// Original bMath.hpp line1244, including its nested copy-helper scope.
// PC inline004FB7B7..004FB7C8 calls the existing native matrix copy.
inline bMatrix4& bMatrix4::operator=(const bMatrix4& source)
{
    PcCopyMatrix4(this, &source);
    return *this;
}

// Real PC function; original name and ownership remain provisional.
bMatrix4* PcIdentityMatrix4(bMatrix4* destination);

// Real PC function; original name and ownership remain provisional.
float PcDistanceVector3(const bVector3* first, const bVector3* second);

// Real PC function; original name and ownership remain provisional.
float PcDistanceVector4(const bVector4* first, const bVector4* second);

// Real PC function; original name and ownership remain provisional.
bVector3* PcNormalizeVector3(bVector3* destination, const bVector3* source);

// Real PC function; original name and ownership remain provisional.
bVector3* PcNormalizeVector3Scaled(bVector3* destination, const bVector3* source, float scale);

// Real PC function; original name and ownership remain provisional.
bVector4* PcNormalizeVector4XYZ(bVector4* destination, const bVector4* source);

// Real PC function; original name and ownership remain provisional.
bVector3* PcScaleAddVector3(bVector3* destination, const bVector3* first, const bVector3* second, float scale);

// Real PC function; original name and ownership remain provisional.
bVector4* PcScaleAddVector4(bVector4* destination, const bVector4* first, const bVector4* second, float scale);

// Real PC function; original name and ownership remain provisional.
float PcClampedRangeFraction(float value, float minimum, float maximum);

bVector3* PcCrossVector3(bVector3* destination, const bVector3* first, const bVector3* second);

float PcScalarAbsoluteOrdered(float value);

float PcClampScalarSymmetric(float value, float limit);

float PcClampScalarUpperFirst(float value, float minimum, float maximum);

float PcDistanceVector2(const bVector2& first, const bVector2& second);

bVector3* PcSetVector3(bVector3* destination, float x, float y, float z);

bVector3* PcCopyVector3(bVector3* destination, const bVector3* source);

bVector3* PcSubtractVector3Snapshot(bVector3* destination, const bVector3* first, const bVector3* second);

float PcMagnitudeVector3(const bVector3* vector);

bVector3* PcScaleVector3Snapshot(bVector3* destination, const bVector3* source, float scale);

bVector4* PcSetVector4FromVector3(bVector4* destination, const bVector3* source, float w);

bVector3* PcPermuteVector3NegYZX(bVector3* destination, const bVector3* source);

bVector3* PcPermuteVector3ZNegXY(bVector3* destination, const bVector3* source);

float PcMilesPerHourToMetresPerSecond(float value);

float PcDegreesToTurns(float value);

float PcTurnsToDegrees(float value);

float PcRadiansToTurns(float value);

float PcTurnsToRadians(float value);

float PcArcSinTurns(float value);

float PcArcCosTurns(float value);

float PcSinTurns(float value);

float PcCosTurns(float value);

bVector3* PcAddVector3Staged(bVector3* destination,const bVector3* first,const bVector3* second);

bVector3* PcSubtractVector3Staged(bVector3* destination,const bVector3* first,const bVector3* second);

bVector3* PcScaleVector3Staged(bVector3* destination,float scale,const bVector3* source);

bVector3* PcScaleVector3Staged(bVector3* destination,const bVector3* source,float scale);

bVector2* PcScaleVector2Snapshot(bVector2* destination,const bVector2* source,float scale);

bVector4* PcCopyVector4Snapshot(bVector4* destination,const bVector4* source);

// Original bMath.hpp line1143; PC inline004FB778..004FB798 retains
// the existing copy helper's four-component snapshot and store order.
inline bVector4& bVector4::operator=(const bVector4& source)
{
    const float y = source.y, w = source.w, z = source.z, x = source.x;
    this->y = y;
    this->x = x;
    this->z = z;
    this->w = w;
    return *this;
}

float PcMagnitudeVector2(const bVector2* vector);

float PcDotVector4(const bVector4* first,const bVector4* second);

bVector4* PcScaleVector4Snapshot(bVector4* destination,const bVector4* source,float scale);

bVector4* PcPermuteVector4NegYZXW(bVector4* destination,const bVector4* source);

bVector4* PcPermuteVector4ZNegXYW(bVector4* destination,const bVector4* source);

int PcEqualVector3(const bVector3* first,const bVector3* second,float tolerance);

float PcExponential(float value);

void PcSubtractVector4Sequential(const bVector4* first,const bVector4* second,bVector4* destination);

void PcRotateVector4XYZ(const bVector4* source,const bMatrix4* matrix,bVector4* destination);

bVector3* PcAddVector3Snapshot(bVector3* destination,const bVector3* first,const bVector3* second);

bVector3* PcNegateVector3Snapshot(bVector3* destination,const bVector3* source);

bVector3* PcMultiplyVector3Components(bVector3* destination,const bVector3* first,const bVector3* second);

bVector4* PcMultiplyVector4Components(bVector4* destination,const bVector4* first,const bVector4* second);

bMatrix4* PcCopyBasisAndPositionMatrix4(bMatrix4* destination,const bMatrix4* basis,const bVector3* position);

bQuaternion* PcMultiplyQuaternions(bQuaternion* destination,const bQuaternion* first,const bQuaternion* second);

void PcClampVector3(bVector3* value,const bVector3* minimum,const bVector3* maximum);

bVector3* PcInterpolateVector3WithSpills(bVector3* destination,const bVector3* first,const bVector3* second,float fraction);

namespace UMath { struct Matrix3; }

void PcMultiplyVector3Sequential(const bVector3* first,const bVector3* second,bVector3* destination);

void PcConjugateQuaternionSequential(const bQuaternion* source,bQuaternion* destination);

void PcMultiplyQuaternionsReversed(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination);

void PcInterpolateVector3FractionFirst(float fraction,const bVector3* first,const bVector3* second,bVector3* destination);

void PcQuaternionFromEulerRadians(const bVector3* angles,bQuaternion* destination);

void PcCrossVector3Sequential(const bVector3* first,const bVector3* second,bVector3* destination);

float PcAngleBetweenVector3(const bVector3* first,const bVector3* second);

void PcNormalizeVector3Unchecked(const bVector3* source,bVector3* destination);

void PcRotateVector3ByQuaternion(const bQuaternion* quaternion,const bVector3* source,bVector3* destination);

void PcRotatePoint4ByQuaternion(const bQuaternion* quaternion,const bVector4* source,bVector4* destination);

void PcQuaternionToMatrix3(const bQuaternion* quaternion,UMath::Matrix3* destination);

float PcDeterminant3(float m00,float m01,float m02,float m10,float m11,float m12,float m20,float m21,float m22);

void PcRestoreQuaternionW(int negativeHemisphere,bQuaternion* quaternion);

void PcQuaternionBetweenDirections2(const bVector2* first,const bVector2* second,bQuaternion* destination);

// R25 native RET16 boundary; this annotation is a compatibility declaration.
#ifndef BWARE_PC_STDCALL
#if defined(_MSC_VER)
#define BWARE_PC_STDCALL __stdcall
#elif defined(__GNUC__) && defined(__i386__)
#define BWARE_PC_STDCALL __attribute__((stdcall))
#else
#define BWARE_PC_STDCALL
#endif
#endif

int PcWrapPositivePeriod(int value,int period);

int PcSignedMenuRemainder(int value,int period);

void PcQuaternionFromMatrix3(const UMath::Matrix3* source,bQuaternion* destination);

void PcMultiplyQuaternionXRotation(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination);

void PcMultiplyQuaternionZRotation(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination);

void PcComposeQuaternionAxisRotations(const bQuaternion* xRotation,const bQuaternion* yRotation,const bQuaternion* zRotation,bQuaternion* destination);

void BWARE_PC_STDCALL PcTriangleNormalAtMiddle(const bVector3* first,const bVector3* middle,const bVector3* third,bVector4* destination);

float PcCrossVector2Determinant(const bVector2* first,const bVector2* second);

void PcBlendVector2FirstWeight(const bVector2* first,const bVector2* second,float weight,bVector2* destination);

void PcScaleVector2InPlace(bVector2* vector,float scale);

void PcScaleVector2Sequential(const bVector2* source,float scale,bVector2* destination);

void PcMultiplyAddVector2(const bVector2* first,float scale,const bVector2* second,bVector2* destination);

float PcEvaluateCubic(float parameter,float constant,float linear,float quadratic,float cubic);

float PcMinimumFloatReferences(const float& first,const float& second);

float PcMaximumFloatReferences(const float& first,const float& second);

int PcInsideRadiusXY(float firstX,float firstY,float secondX,float secondY,float radius);

bool PcEqualVector3Strict(const bVector3* first,const bVector3* second,float tolerance);

float PcTriangleCrossAtMiddleXZ(const bVector3* first,const bVector3* middle,const bVector3* third);

// Native mutable global00903658; original spelling remains provisional.
extern float pcXYInterpolationScale;

bVector4* PcAddVector4Snapshot(bVector4* destination,const bVector4* first,const bVector4* second);

bVector4* PcSubtractVector4Snapshot(bVector4* destination,const bVector4* first,const bVector4* second);

float PcTriangleCrossXY(const bVector2* anchor,const bVector2* first,const bVector2* second);

bool BWARE_PC_STDCALL PcFloatsWithinTolerance(float first,float second,float tolerance);

void PcInterpolateNormalizedQuaternion(const bQuaternion* first,const bQuaternion* second,bQuaternion* destination,float fraction);

bool PcIntersectPlaneSegment(const bVector3* planePoint,const bVector3* end,const bVector3* normal,bVector3* intersection,const bVector3* start);

int PcTriangleTurnNonpositive(const bVector2* const* points,int first,int middle,int third);

bVector3* PcBlendXYKeepFirstZ(bVector3* destination,const bVector3* first,const bVector3* second);

void PcAccumulateMatrixXY(bMatrix4* destination,const bMatrix4* source,float scale);

void PcAccumulateScaledVector4(bVector4* destination,const bVector4* source,float scale);

float PcEvaluateUnitCubic(float parameter,const bVector4* coefficients);

void PcInterpolateVector3DestinationFirst(bVector3* destination,float fraction,const bVector3* first,const bVector3* second);

void PcInterpolateFloatReferences(float* destination,float fraction,const float* first,const float* second);

// Observed signed-short receiver prefix at0/2/4/6, native00620AD0.
// Original type/owner and complete allocation geometry are unconfirmed.
// No allocation, sizeof assertion, unobserved suffix or padding is supplied.
struct PcPackedQuaternion
{
    short x,y,z,w;
    bQuaternion* Expand(bQuaternion* destination) const;
};

// R26 full fixed-point native boundaries.
int PcRadiansToFixedAngle(float radians);
float PcFixedAngleToRadians(unsigned short angle);
int PcMultiplyFixed16(int first, int second);
unsigned short PcArcCosFixedAngle(float value);
int PcCosFixed16(unsigned short angle);

// By-value comparisons used in the PC vector and spline code. On equality
// or unordered input, both comparisons select the second operand.
namespace bMath
{
    inline float Minimum(float a, float b) { return a < b ? a : b; }
    inline float Maximum(float a, float b) { return a > b ? a : b; }
    inline float Clamp(float value, float low, float high)
    {
        return Minimum(high, Maximum(value, low));
    }
}
