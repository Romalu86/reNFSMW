#pragma once

template<int Base>
int RaiseToPower(int power)
{
    if (!power)
        return 1;
    return Base * RaiseToPower<Base>(power - 1);
}

template<class T, int Base, int Digits, int ExponentBits, int MantissaBits>
class FloatingPoint
{
public:
    FloatingPoint();
    FloatingPoint(float value);
    operator float()
    {
        int exponent = mExp;
        int magnitude = exponent < 0 ? -exponent : exponent;
        int scale = 1;
        while (magnitude > 0) {
            scale *= Base;
            --magnitude;
        }
        return exponent < 0 ? static_cast<float>(mMan) / scale
                            : static_cast<float>(mMan) * scale;
    }
    operator int()
    {
        return static_cast<int>(static_cast<float>(*this));
    }
private:
    static int GetNormalizedLower();
    static int GetNormalizedUpper();
    T mExp : ExponentBits;
    T mMan : MantissaBits;
};

template<class T, int Base, unsigned int Precision>
class FixedPoint
{
public:
    FixedPoint() {}
    FixedPoint(float value);
    operator float()
    {
        return static_cast<float>(mWord) / GetScale();
    }
private:
    static int GetScale()
    {
        static unsigned int scale = RaiseToPower<Base>(Precision);
        return scale;
    }
    T mWord;
};

typedef FloatingPoint<signed char, 10, 1, 3, 5> decimal8;
typedef FloatingPoint<short, 10, 3, 5, 11> decimal16;
typedef FixedPoint<short, 10, 2> decfix16;
typedef FixedPoint<unsigned short, 10, 2> udecfix16;
static_assert(sizeof(decimal8) == 1, "decimal8 layout");
static_assert(sizeof(decimal16) == 2, "decimal16 layout");
static_assert(sizeof(decfix16) == 2, "decfix16 layout");
static_assert(sizeof(udecfix16) == 2, "udecfix16 layout");

// R24 native effect and original own header definition scope.
template<class T, int Base, unsigned int Precision> inline FixedPoint<T, Base, Precision>::FixedPoint(float nativeValue)
{
    mWord = static_cast<T>(static_cast<__int64>(static_cast<long double>(GetScale()) * nativeValue));
}

// Native decimal16 normalization retains the original lazy integer constants.
template<class T, int Base, int Digits, int ExponentBits, int MantissaBits>
inline int FloatingPoint<T, Base, Digits, ExponentBits, MantissaBits>::GetNormalizedLower()
{
    static int lower = RaiseToPower<Base>(Digits - 1);
    return lower;
}

template<class T, int Base, int Digits, int ExponentBits, int MantissaBits>
inline int FloatingPoint<T, Base, Digits, ExponentBits, MantissaBits>::GetNormalizedUpper()
{
    static int upper = RaiseToPower<Base>(Digits);
    return upper;
}

template<class T, int Base, int Digits, int ExponentBits, int MantissaBits>
inline FloatingPoint<T, Base, Digits, ExponentBits, MantissaBits>::FloatingPoint(float value)
{
    int exponent = 0;
    int mantissa = 0;
    bool negative = false;
    if (value < 0.0f)
    {
        negative = true;
        value = -value;
    }
    if (value > 0.0f)
    {
        while (value < static_cast<float>(GetNormalizedLower()))
        {
            --exponent;
            value = static_cast<float>(value * Base);
        }
        mantissa = static_cast<int>(static_cast<__int64>(value));
        while (mantissa >= GetNormalizedUpper())
        {
            mantissa /= Base;
            ++exponent;
        }
    }
    if (negative)
        mantissa = -mantissa;
    mExp = static_cast<T>(exponent);
    mMan = static_cast<T>(mantissa);
}
