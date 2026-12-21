#include "CARP.h"
#include <math.h>
#include "stringhash.h"
#include "../utility/UStandard.h"
#include <algorithm>
#include <vector>

// Original callbacks in ExpressionEvaluator.cpp. PC x87 operations and final
// float32 stores determine these expressions; PS2 records supply names/owners.

// PC 005CCD60..005CCD6F
CARP::ExprValType sinf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(sin(static_cast<double>(v.f)));
    return result;
}

// PC 005CCD70..005CCD7F
CARP::ExprValType cosf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(cos(static_cast<double>(v.f)));
    return result;
}

// PC 005CCD80..005CCD91
CARP::ExprValType tanf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(tan(static_cast<double>(v.f)));
    return result;
}

// PC 005CCDA0..005CCDB2
static CARP::ExprValType asinf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(asin(static_cast<double>(v.f)));
    return result;
}

// PC 005CCDC0..005CCDD2
static CARP::ExprValType acosf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(acos(static_cast<double>(v.f)));
    return result;
}

// PC 005CCDE0..005CCDF1
CARP::ExprValType atanf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(atan(static_cast<double>(v.f)));
    return result;
}

// PC 005CCE20..005CCE32
static CARP::ExprValType sinhf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(sinh(static_cast<double>(v.f)));
    return result;
}

// PC 005CCE40..005CCE52
static CARP::ExprValType coshf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(cosh(static_cast<double>(v.f)));
    return result;
}

// PC 005CCE60..005CCE72
static CARP::ExprValType tanhf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(tanh(static_cast<double>(v.f)));
    return result;
}

// PC 005CCE80..005CCEA3
CARP::ExprValType expf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(exp(static_cast<double>(v.f)));
    return result;
}

// PC 005CCEB0..005CCEC3
CARP::ExprValType logf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(log(static_cast<double>(v.f)));
    return result;
}

// PC 005CCED0..005CCEE3
CARP::ExprValType log10f(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(log10(static_cast<double>(v.f)));
    return result;
}

// PC 005CCF30..005CCF3F
CARP::ExprValType sqrtf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(sqrt(static_cast<double>(v.f)));
    return result;
}

// PC 005CCF40..005CCF5B
static CARP::ExprValType ceilf(CARP::ExprValType v)
{
    CARP::ExprValType result=v;
    result.f = static_cast<float>(ceil(static_cast<double>(v.f)));
    return result;
}

// PC 005CCF60..005CCF6F
CARP::ExprValType fabsf(CARP::ExprValType v)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(fabs(static_cast<double>(v.f)));
    return result;
}

// PC 005CCF70..005CCF8B
static CARP::ExprValType floorf(CARP::ExprValType v)
{
    CARP::ExprValType result=v;
    result.f = static_cast<float>(floor(static_cast<double>(v.f)));
    return result;
}

// PC 005CCE00..005CCE13
CARP::ExprValType atan2f(CARP::ExprValType v1, CARP::ExprValType v2)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(atan2(static_cast<double>(v1.f), static_cast<double>(v2.f)));
    return result;
}

// PC 005CCEF0..005CCF06
static CARP::ExprValType fmodf(CARP::ExprValType v1, CARP::ExprValType v2)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(fmod(static_cast<double>(v1.f), static_cast<double>(v2.f)));
    return result;
}

// PC 005CCF10..005CCF26
static CARP::ExprValType powf(CARP::ExprValType v1, CARP::ExprValType v2)
{
    CARP::ExprValType result;
    result.f = static_cast<float>(pow(static_cast<double>(v1.f), static_cast<double>(v2.f)));
    return result;
}

// PC 005CCF90..005CCFCA
static CARP::ExprValType roundf(CARP::ExprValType v)
{
    CARP::ExprValType result = v;
    result.f = static_cast<float>(floor((v.f < 0.0f ? -0.5f : 0.5f) + static_cast<double>(v.f)));
    return result;
}

// PC 005CCFD0..005CCFED
CARP::ExprValType hypotf(CARP::ExprValType x, CARP::ExprValType y)
{
    y.f = static_cast<float>(sqrt(x.f * x.f + y.f * y.f));
    return y;
}

// PC 005CCFF0..005CD017
CARP::ExprValType hypot3d(CARP::ExprValType x, CARP::ExprValType y, CARP::ExprValType z)
{
    z.f = static_cast<float>(sqrt(x.f * x.f + (y.f * y.f + z.f * z.f)));
    return z;
}

// Original FuncDesc type: FDR15 record010935D4. Constructor spellings and
// owner bindings are retained as provisional inline reconstructions in R26.
struct FuncDesc
{
    unsigned int mNameHash;
    union
    {
        CARP::ExprValType (*mFunc1)(CARP::ExprValType);
        CARP::ExprValType (*mFunc2)(CARP::ExprValType, CARP::ExprValType);
        CARP::ExprValType (*mFunc3)(CARP::ExprValType, CARP::ExprValType, CARP::ExprValType);
        CARP::ExprValType (*mFunc4)(CARP::ExprValType, CARP::ExprValType, CARP::ExprValType, CARP::ExprValType);
    };

    explicit FuncDesc(unsigned int key) : mNameHash(key) {}
    FuncDesc(const char* name, CARP::ExprValType (*function)(CARP::ExprValType))
        : mNameHash(stringhash32(name)), mFunc1(function) {}
    FuncDesc(const char* name, CARP::ExprValType (*function)(CARP::ExprValType, CARP::ExprValType))
        : mNameHash(stringhash32(name)), mFunc2(function) {}
    FuncDesc(const char* name, CARP::ExprValType (*function)(CARP::ExprValType, CARP::ExprValType, CARP::ExprValType))
        : mNameHash(stringhash32(name)), mFunc3(function) {}
    bool operator<(const FuncDesc& other) const { return mNameHash < other.mNameHash; }
};

// Original type01093628 derives from the default-STL vector. The recovered
// runtime dependency preserves its native16-byte stride and "STL" allocation.
struct FuncMap : UTL::Std::NativeVector<FuncDesc, UTL::Std::StlAllocator<FuncDesc> > {};
static FuncMap gFunctions[5]; // Original static010A7AD0; native0091DDE8.
static bool pcExpressionTablesInitialized; // Native0091DD98; provisional name.

// PC005D7B70..005D7FD2. Keep the complete native registration order.
static void InitializeTables()
{
    if (pcExpressionTablesInitialized)
        return;
    gFunctions[1].push_back(FuncDesc("sin", sinf));
    gFunctions[1].push_back(FuncDesc("cos", cosf));
    gFunctions[1].push_back(FuncDesc("tan", tanf));
    gFunctions[1].push_back(FuncDesc("asin", asinf));
    gFunctions[1].push_back(FuncDesc("acos", acosf));
    gFunctions[1].push_back(FuncDesc("atan", atanf));
    gFunctions[2].push_back(FuncDesc("atan2", atan2f));
    gFunctions[1].push_back(FuncDesc("sinh", sinhf));
    gFunctions[1].push_back(FuncDesc("cosh", coshf));
    gFunctions[1].push_back(FuncDesc("tanh", tanhf));
    gFunctions[1].push_back(FuncDesc("exp", expf));
    gFunctions[1].push_back(FuncDesc("log", logf));
    gFunctions[1].push_back(FuncDesc("log10", log10f));
    gFunctions[2].push_back(FuncDesc("mod", fmodf));
    gFunctions[2].push_back(FuncDesc("pow", powf));
    gFunctions[1].push_back(FuncDesc("sqrt", sqrtf));
    gFunctions[1].push_back(FuncDesc("ceil", ceilf));
    gFunctions[1].push_back(FuncDesc("abs", fabsf));
    gFunctions[1].push_back(FuncDesc("floor", floorf));
    gFunctions[1].push_back(FuncDesc("round", roundf));
    gFunctions[2].push_back(FuncDesc("hypot", hypotf));
    gFunctions[3].push_back(FuncDesc("hypot3d", hypot3d));
    for (unsigned int i = 0; i < 5; ++i)
        std::sort(gFunctions[i].begin(), gFunctions[i].end());
    pcExpressionTablesInitialized = true;
}

// PC005D5BB0..005D5BE9. Native lower_bound has no equality/end check.
CARP::ExprValType __cdecl PcExpressionCallOne(unsigned int key, CARP::ExprValType a)
{
    FuncDesc query(key);
    FuncMap::iterator found =
        std::lower_bound(gFunctions[1].begin(), gFunctions[1].end(), query);
    return found->mFunc1(a);
}

// PC005D5BF0..005D5C2E.
CARP::ExprValType __cdecl PcExpressionCallTwo(unsigned int key, CARP::ExprValType a,
                                              CARP::ExprValType b)
{
    FuncDesc query(key);
    FuncMap::iterator found =
        std::lower_bound(gFunctions[2].begin(), gFunctions[2].end(), query);
    return found->mFunc2(a, b);
}

// PC005D5C30..005D5C69. The native body reads only a and invokes the unary
// union member even though this table receives three-argument callbacks.
// Preserve the observed ABI mismatch; do not supply invented arguments.
CARP::ExprValType __cdecl PcExpressionCallThree(unsigned int key, CARP::ExprValType a,
                                                CARP::ExprValType, CARP::ExprValType)
{
    FuncDesc query(key);
    FuncMap::iterator found =
        std::lower_bound(gFunctions[3].begin(), gFunctions[3].end(), query);
    return found->mFunc1(a);
}

// PC005D7FE0..005D837A, switch table005D837C..005D83D4.
CARP::ExprValType CARP::ExpressionEvaluator(const Expression* expr,
                                          InputLookupFunc lookup,
                                          const void* context,
                                          const ExprValType* values)
{
    InitializeTables();
    ExprValType evalStack[128];
    const unsigned char* opCodePtr = expr->OpCodes();
    const unsigned int* paramPtr = expr->ParamNames();
    ExprValType* top = evalStack;
    unsigned int count = expr->mNumOpCodes;
    while (count != 0u)
    {
        ExprValType a, b, c;
        switch (*opCodePtr++)
        {
        case 1:
            top->u = *paramPtr++;
            ++top;
            break;
        case 2:
            *top++ = lookup(*paramPtr++, 0u, context, values);
            break;
        case 3:
            b = *--top; a = *--top;
            top->f = b.f + a.f; ++top;
            break;
        case 4:
            b = *--top; a = *--top;
            top->f = a.f - b.f; ++top;
            break;
        case 5:
            b = *--top; a = *--top;
            top->f = b.f * a.f; ++top;
            break;
        case 6:
            b = *--top; a = *--top;
            top->f = a.f / b.f; ++top;
            break;
        case 7:
            b = *--top; a = *--top;
            top->f = static_cast<float>(pow(static_cast<double>(a.f), static_cast<double>(b.f)));
            ++top;
            break;
        case 8:
            a = *--top; top->f = -a.f; ++top;
            break;
        case 9:
            a = *--top; top->f = a.f == 0.0f ? 1.0f : 0.0f; ++top;
            break;
        case 10:
            b = *--top; a = *--top;
            top->u = PcFloatLogicalAndBits(a.f, b.f); ++top;
            break;
        case 11:
            b = *--top; a = *--top;
            top->u = PcFloatLogicalOrBits(a.f, b.f); ++top;
            break;
        case 12:
        case 13: // Both native paths execute the same ordered equality test.
            b = *--top; a = *--top;
            top->f = a.f == b.f ? 1.0f : 0.0f; ++top;
            break;
        case 14:
            b = *--top; a = *--top;
            top->f = a.f < b.f ? 1.0f : 0.0f; ++top;
            break;
        case 15:
            b = *--top; a = *--top;
            top->f = a.f <= b.f ? 1.0f : 0.0f; ++top;
            break;
        case 16:
            b = *--top; a = *--top;
            top->f = a.f > b.f ? 1.0f : 0.0f; ++top;
            break;
        case 17:
            b = *--top; a = *--top;
            top->f = a.f >= b.f ? 1.0f : 0.0f; ++top;
            break;
        case 18:
            c = *--top; b = *--top; a = *--top;
            *top++ = a.f != 0.0f ? b : c;
            break;
        case 19:
            a = *--top;
            *top++ = PcExpressionCallOne(*paramPtr++, a);
            break;
        case 20:
            b = *--top; a = *--top;
            *top++ = PcExpressionCallTwo(*paramPtr++, a, b);
            break;
        case 21:
            c = *--top; b = *--top; a = *--top;
            *top++ = PcExpressionCallThree(*paramPtr++, a, b, c);
            break;
        case 22:
        {
            a = top[-4];
            top -= 4;
            FuncDesc query(*paramPtr++);
            FuncMap::iterator found =
                std::lower_bound(gFunctions[4].begin(), gFunctions[4].end(), query);
            *top++ = found->mFunc1(a); // Native supplies one callback argument.
            break;
        }
        default:
            break;
        }
        --count;
    }
    // The native epilogue loads [top], including the uninitialized case;
    // substituting top[-1] or adding initialization would change this code.
    return *top;
}
