// Original source owner: indep/src/Generated/QueryDefs.cpp (PS2 N_SOL).
// PC speed.exe determines dispatch constants, table entries and every body.
namespace UTL { namespace COM { class IUnknown; } }
class UGroup;
namespace Sim { float GetTime(); }

namespace Query
{
struct StaticData { unsigned int fQueryID; };
typedef bool (*QueryFunc)(const UTL::COM::IUnknown*, const UTL::COM::IUnknown*,
                          const void*, unsigned int, void*);
typedef void (*QueryResolver)(void*, const UGroup*);
typedef void (*QueryByteSwapper)(void*);

// PC 00626960..0062696E. The native query writes exactly one float.
bool QSimTime(const UTL::COM::IUnknown* _actee ,
              const UTL::COM::IUnknown* _actor , const void* _params ,
              unsigned int _length , void* _output)
{
    *static_cast<float*>(_output) = Sim::GetTime();
    return true;
}

// PC 00626970..00626971. This query has no static references to resolve.
void QSimTime_Resolver(void*, const UGroup*)
{
}

// PC 00626980..00626981. The retail callback performs no byte swaps.
void QSimTime_ByteSwapper(void*)
{
}

// The three table names and gVerbose are preserved in PS2 Debug.
// QueryIds is a descriptive provisional name for the observed PC key table.
extern "C" {
extern __declspec(selectany) const unsigned int QueryIds[1] = {0xBF50744Eu};
}
static QueryFunc gQueryFunctionTable[1] = {QSimTime};
#pragma data_seg(push, ".data$535")
static QueryResolver gQueryResolverTable[1] = {QSimTime_Resolver};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$536")
static QueryByteSwapper gQueryByteSwapperTable[1] = {QSimTime_ByteSwapper};
#pragma data_seg(pop)
static bool gVerbose;

// PC 00626990..0062699A.
void SetVerbose(bool v)
{
    gVerbose = v;
}

// PC 006269A0..006269A6.
bool IsVerbose()
{
    return gVerbose;
}

// PC 006337E0..00633834. Unsigned binary-tree indexing matches the native loop.
bool Invoke(unsigned int funcName, const UTL::COM::IUnknown* acteeContext,
            const UTL::COM::IUnknown* actorContext, const void* params,
            unsigned int numResults, void* results)
{
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == funcName)
            break;
        index = index * 2 + 1 + (key < funcName ? 1u : 0u);
    }
    if (index < 1)
        return gQueryFunctionTable[index](acteeContext, actorContext, params,
                                          numResults, results);
    return false;
}

// PC 00633840..00633878.
QueryFunc LookupQueryFunc(unsigned int queryID)
{
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == queryID)
            break;
        index = index * 2 + 1 + (key < queryID ? 1u : 0u);
    }
    if (index >= 1)
        return 0;
    return gQueryFunctionTable[index];
}

// PC 00633880..006338C1. Caller supplies a readable StaticData; no null guard.
void ResolveStaticData(const void* data, const UGroup* context)
{
    const unsigned int queryID = static_cast<const StaticData*>(data)->fQueryID;
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == queryID)
            break;
        index = index * 2 + 1 + (key < queryID ? 1u : 0u);
    }
    if (index < 1)
        gQueryResolverTable[index](const_cast<void*>(data), context);
}

// PC 006338D0..0063390C.
void ByteSwapStaticData(const void* data)
{
    const unsigned int queryID = static_cast<const StaticData*>(data)->fQueryID;
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == queryID)
            break;
        index = index * 2 + 1 + (key < queryID ? 1u : 0u);
    }
    if (index < 1)
        gQueryByteSwapperTable[index](const_cast<void*>(data));
}
}
