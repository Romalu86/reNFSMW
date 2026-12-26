#include "../Identifiers/Gameplay.hpp"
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

bool QSimTime(const UTL::COM::IUnknown* _actee ,
              const UTL::COM::IUnknown* _actor , const void* _params ,
              unsigned int _length , void* _output)
{
    *static_cast<float*>(_output) = Sim::GetTime();
    return true;
}

void QSimTime_Resolver(void* staticData, const UGroup* context)
{
}

void QSimTime_ByteSwapper(void* staticData)
{
}

extern "C" {
extern __declspec(selectany) const unsigned int QueryIds[1] = {GAME_QUERY_KEY_SIM_TIME};
}
static QueryFunc gQueryFunctionTable[1] = {QSimTime};
#pragma data_seg(push, ".data$535")
static QueryResolver gQueryResolverTable[1] = {QSimTime_Resolver};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$536")
static QueryByteSwapper gQueryByteSwapperTable[1] = {QSimTime_ByteSwapper};
#pragma data_seg(pop)
static bool gVerbose;

void SetVerbose(bool v)
{
    gVerbose = v;
}

bool IsVerbose()
{
    return gVerbose;
}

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

QueryFunc LookupQueryFunc(unsigned int funcName)
{
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == funcName)
            break;
        index = index * 2 + 1 + (key < funcName ? 1u : 0u);
    }
    if (index >= 1)
        return 0;
    return gQueryFunctionTable[index];
}

void ResolveStaticData(const void* staticData, const UGroup* context)
{
    const unsigned int queryID = static_cast<const StaticData*>(staticData)->fQueryID;
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == queryID)
            break;
        index = index * 2 + 1 + (key < queryID ? 1u : 0u);
    }
    if (index < 1)
        gQueryResolverTable[index](const_cast<void*>(staticData), context);
}

void ByteSwapStaticData(const void* staticData)
{
    const unsigned int queryID = static_cast<const StaticData*>(staticData)->fQueryID;
    unsigned int index = 0;
    while (index < 1)
    {
        const unsigned int key = QueryIds[index];
        if (key == queryID)
            break;
        index = index * 2 + 1 + (key < queryID ? 1u : 0u);
    }
    if (index < 1)
        gQueryByteSwapperTable[index](const_cast<void*>(staticData));
}
}
