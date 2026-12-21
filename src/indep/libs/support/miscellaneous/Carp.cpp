#include "CARP.h"
#include <cstring>
#include <new>
#include "../utility/UGroup.h"
#include "../utility/UStandard.h"

// Original global declaration; native 005C8500 is restored with UMath.
bool ValidateMatrix(const UMath::Matrix4& m);
void PcCrossUMathVector3(const UMath::Vector4& first, const UMath::Vector4& second, UMath::Vector3& destination);

namespace CARP
{
// Original names: PS2 records 0108E27C / 0108FB54. PC 0091DD8C / 0091DD94.
#pragma bss_seg(push, ".bss$X57")
bool (*gDiagnosticFunc)(const char*, bool);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$0HQ$B")
static unsigned int gDeltaAddress;
#pragma bss_seg(pop)

static_assert(sizeof(TagReference) == sizeof(unsigned int) && sizeof(unsigned int) == 4,
              "A reference occupies one serialized word");

// Placement construction reuses a word in the resource buffer. Read its
// byte representation before initializing the reference at the same address.
static unsigned int ReadSerializedTag(const void* storage)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(storage);
    unsigned int tag;
    std::memcpy(&tag, bytes, sizeof(tag));
    return tag;
}

// PC 005D0DF0..005D0F19; original procedure 01090B38.
// This constructor resolves the existing serialized word in place.
#pragma optimize("s", on)
TagReference::TagReference(const UGroup* context)
    : fData(ReadSerializedTag(this))
{
    bool (*diagnostic)(const char*, bool) = gDiagnosticFunc;
    if (diagnostic && !gDeltaAddress)
    {
        bool stop;
        if (!fData) stop = diagnostic("Null Reference", false);
        else if (fData == ~0u) stop = diagnostic("Container Reference", true);
        else
        {
            const UData* data = context->DataLocateTag(fData);
            if (data == context->DataEnd()) stop = diagnostic("Invalid TagReference", true);
            else if (data->Type() == 0x73722020u)
            {
                const void* pointer = data->fEmbedded
                    ? reinterpret_cast<const char*>(data) + data->fOffset : data->fPointer;
                stop = diagnostic(static_cast<const char*>(pointer), true);
            }
            else
            {
                char tag[12];
                UDataGroupEncodeTag(data->Tag(), data->IsIndexed(), tag);
                stop = gDiagnosticFunc(tag, true);
            }
        }
        if (stop) return;
    }
    if (fData)
    {
        if (gDeltaAddress) fData += gDeltaAddress;
        else if (fData == ~0u) fData = reinterpret_cast<unsigned int>(context);
        else
        {
            const UData* data = context->DataLocateTag(fData);
            const void* array = context->fEmbedded ? context + context->fOffset : context->fPointer;
            const UData* end = static_cast<const UData*>(array) + context->fGroupCount + context->fDataCount;
            if (data == end)
                fData = 0;
            else
                fData = reinterpret_cast<unsigned int>(data->fEmbedded
                    ? reinterpret_cast<const char*>(data) + data->fOffset : data->fPointer);
        }
    }
}
#pragma optimize("", on)
}

// A06 original CARP resolver definitions.
#include <vector>
#include <algorithm>
#include "../../../src/Main/Event.h"

// Original QueryDefs.cpp procedure01247900; names-only callee of CARP resolver.
namespace Query { void ResolveStaticData(const void*, const UGroup*); }

namespace CARP
{
// Original globals0108E258/64/70 and0108FB48. PC0091DD88/89/8A/90.
#pragma bss_seg(push, ".bss$750")
static bool gResolversSorted;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$751")
static bool gHaveInitialized;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$752")
static bool gResolveWarnings;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$0HQ$A")
static bool gResolving;
#pragma bss_seg(pop)

// Original class0108E1F8 and vector3890. The native vector dependency below
// retains the observed allocator member, three pointers and allocation label.
struct TagResolverNode
{
    unsigned int fTag;
    void (*fFunc)(const UData*, const UGroup*);
    TagResolverNode();
    TagResolverNode(unsigned int, void (*)(const UData*, const UGroup*));
    bool operator<(const TagResolverNode&) const;
};
// Original default-STL vector; native allocation uses the "STL" label.
#pragma bss_seg(push, ".bss$W06")
static UTL::Std::NativeVector<TagResolverNode,
    UTL::Std::StlAllocator<TagResolverNode> > gDataResolverMap;
#pragma bss_seg(pop)

// PC 005D798E..005D799C
TagResolverNode::TagResolverNode(unsigned int tag, void (*resolver)(const UData*, const UGroup*)) : fTag(tag), fFunc(resolver)
{
}

// PC 005D4A67..005D4A6C
bool TagResolverNode::operator<(const TagResolverNode& other) const
{
    return fTag < other.fTag;
}

// PC 005D2F40..005D2FE8
static void EventSeqEngineResolver(const UData* d, const UGroup* context)
{
    EventSeqEngine* engine = const_cast<EventSeqEngine*>(static_cast<const EventSeqEngine*>(d->GetDataConst()));
    new (&engine->mName) TagReference(context);
    TagReference* systems = reinterpret_cast<TagReference*>(reinterpret_cast<unsigned int*>(engine + 1) + engine->mNumSystems);
    for (unsigned int i = 0; i < engine->mNumSystems; ++i)
    {
        new (&systems[i]) TagReference(context);
    }
}

// PC 005D2FF0..005D3074
static void EventSeqSystemResolver(const UData* d, const UGroup* context)
{
    EventSeqSystem* system = const_cast<EventSeqSystem*>(static_cast<const EventSeqSystem*>(d->GetDataConst()));
    TagReference* states = reinterpret_cast<TagReference*>(reinterpret_cast<unsigned int*>(system + 1) + system->mNumStates);
    for (unsigned int i = 0; i < system->mNumStates; ++i)
    {
        new (&states[i]) TagReference(context);
    }
}

// PC 005D3080..005D3128
static void EventSeqStateResolver(const UData* d, const UGroup* context)
{
    EventSeqState* state = const_cast<EventSeqState*>(static_cast<const EventSeqState*>(d->GetDataConst()));
    new (&state->mFilter) TagReference(context);
    EventSeqResponse* responses = reinterpret_cast<EventSeqResponse*>(reinterpret_cast<unsigned int*>(state + 1) + state->mNumStimuli);
    for (unsigned int i = 0; i < state->mNumStimuli; ++i)
    {
        new (&responses[i].mActionSeq) TagReference(context);
    }
}

// PC 005D3130..005D31BE
static void EventSeqActionResolver(const UData* d, const UGroup* context)
{
    EventSeqAction* action = const_cast<EventSeqAction*>(static_cast<const EventSeqAction*>(d->GetDataConst()));
    unsigned int numTimes = action->mNumTimes;
    TagReference* events = reinterpret_cast<TagReference*>(reinterpret_cast<unsigned int*>(action + 1) + numTimes + action->mNumTags);
    for (unsigned int i = 0; i < numTimes + action->mNumTags; ++i)
    {
        new (&events[i]) TagReference(context);
        numTimes = action->mNumTimes;
    }
}

// PC 005D31C0..005D323B
static void CollisionInstanceResolver(const UData* d, const UGroup* context)
{
    CollisionInstance* const instances = const_cast<CollisionInstance*>(static_cast<const CollisionInstance*>(d->GetDataConst()));
    CollisionInstance* instance = instances;
    for (unsigned int i = 0; i < d->DataCount(); ++i, ++instance)
    {
        new (&instance->fCollisionArticle) TagReference(context);
    }
}

// PC 005CBBF0..005CBC36
static void EventListResolver(const UData* d, const UGroup* context)
{
    const EventList* list = static_cast<const EventList*>(d->GetDataConst());
    unsigned int remaining = list->fNumEvents;
    const EventStaticData* event = list->Event();
    while (remaining > 0)
    {
        void (*resolve)(void*, const UGroup*) = RegisterEvent::ResolveEvent(event->fEventID);
        if (resolve)
            resolve(const_cast<char*>(reinterpret_cast<const char*>(event)) + event->fDataOffset, context);
        event = event->NextEvent();
        --remaining;
    }
}

// PC 005CBCC0..005CBCCA
void EnableResolveWarnings(bool on)
{
    gResolveWarnings = on;
}

// PC 005CBC40..005CBC97
static void StimulusFilterResolver(const UData* data, const UGroup* context)
{
    const StimulusFilter* filter = static_cast<const StimulusFilter*>(data->GetDataConst());
    const QueryDesc* queries = reinterpret_cast<const QueryDesc*>(filter + 1);
    const char* staticData = reinterpret_cast<const char*>(queries + filter->mNumQueries) + filter->mExpressionSize;
    const QueryDesc* query = reinterpret_cast<const QueryDesc*>(filter + 1);
    for (unsigned int i = 0; i < filter->mNumQueries; ++i, ++query)
        if (query->mQueryName)
            Query::ResolveStaticData(staticData + query->mDataOffset, context);
}

// Original class declaration0108FB60; PC object12 bytes, base processor8 bytes.
class CarpResolver : public UGroup::Processor
{
    unsigned int fDeltaAddress;
public:
    explicit CarpResolver(unsigned int delta);
    void ProcessSymRefs(const UGroup* group);
    bool ProcessTagRefs(const UGroup* group);
    bool StartGroup(const UGroup* group);
};

// PC 005CBCA0..005CBCBA
CarpResolver::CarpResolver(unsigned int delta) : UGroup::Processor(), fDeltaAddress(delta)
{
}

// PC 005D7980..005D79A5
void AddUDataTagResolver(unsigned int tag, void (*resolver)(const UData*, const UGroup*))
{
    gDataResolverMap.push_back(TagResolverNode(tag, resolver));
}

// PC 005D5AA0..005D5B0B
void ResolveData(const UGroup* g, const UData* d)
{
    const unsigned int type = d->Type();
    UTL::Std::NativeVector<TagResolverNode, UTL::Std::StlAllocator<TagResolverNode> >::iterator found = std::lower_bound(
        gDataResolverMap.begin(), gDataResolverMap.end(), TagResolverNode(type, 0));
    if (found != gDataResolverMap.end() && found->fTag == type)
        found->fFunc(d, g);
}

// PC 005D5B30..005D5BA8
bool CarpResolver::ProcessTagRefs(const UGroup* group)
{
    gDeltaAddress = fDeltaAddress;
    gResolving = true;
    const UData* end = group->DataEnd();
    for (const UData* data = group->DataBegin(); data != end; ++data)
        ResolveData(group, data);
    gResolving = false;
    return true;
}

// PC 005D5B10..005D5B26
bool CarpResolver::StartGroup(const UGroup* g)
{
    ProcessTagRefs(g);
    SkipData();
    return true;
}

// PC 005D79B0..005D7ACB
void InitResolvers()
{
    if (gHaveInitialized) return;
    gDataResolverMap.reserve(16);
    gDataResolverMap.push_back(TagResolverNode(0x63692020u, CollisionInstanceResolver));
    gDataResolverMap.push_back(TagResolverNode(0x65452020u, EventSeqEngineResolver));
    gDataResolverMap.push_back(TagResolverNode(0x65532020u, EventSeqSystemResolver));
    gDataResolverMap.push_back(TagResolverNode(0x65542020u, EventSeqStateResolver));
    gDataResolverMap.push_back(TagResolverNode(0x65412020u, EventSeqActionResolver));
    gDataResolverMap.push_back(TagResolverNode(0x73662020u, StimulusFilterResolver));
    gDataResolverMap.push_back(TagResolverNode(0x656c2020u, EventListResolver));
    std::sort(gDataResolverMap.begin(), gDataResolverMap.end());
    gHaveInitialized = true;
    gResolversSorted = true;
}

// PC 005D7AD0..005D7B54
unsigned int ResolveTagReferences(const UGroup* g, unsigned int deltaAddress)
{
    if (!gHaveInitialized) InitResolvers();
    CarpResolver resolver(deltaAddress);
    g->ProcessBreadthFirst(resolver);
    const UData* sections = g->DataLocateTag(0x53656374u);
    if (sections != reinterpret_cast<const UData*>(g->GroupBegin()) + (g->GroupCount() + g->DataCount()))
        return static_cast<const unsigned int*>(sections->GetDataConst())[31];
    return 0;
}

// PC 005D7B60..005D7B6E
void SetDiagnosticFunc(bool (*function)(const char*, bool))
{
    gDiagnosticFunc = function;
    InitResolvers();
}

// PC 005CBCD0..005CBD8C. fFlags occupies bits8..31 of the word at+0x10.
void Trigger::MakeMatrix(UMath::Matrix4& m, bool addXLate) const
{
    UMath::Vector3 n;
    if (fFlags & 0x1000u)
    {
        PcCrossUMathVector3(fMatRow2Length, fMatRow0Width, n);
    }
    else
    {
        n.x = 0.0f;
        n.y = 1.0f;
        n.z = 0.0f;
    }

    m.v0.x = fMatRow0Width.x;
    m.v0.y = fMatRow0Width.y;
    m.v0.z = fMatRow0Width.z;
    m.v0.w = 0.0f;
    volatile UMath::Vector4& normal = m.v1;
    normal.x = n.x;
    normal.y = n.y;
    normal.z = n.z;
    normal.w = 0.0f;
    m.v2.x = fMatRow2Length.x;
    m.v2.y = fMatRow2Length.y;
    m.v2.z = fMatRow2Length.z;
    m.v2.w = 0.0f;
    if (addXLate)
    {
        m.v3.x = fPosRadius.x;
        m.v3.y = fPosRadius.y;
        m.v3.z = fPosRadius.z;
    }
    else
    {
        m.v3.x = 0.0f;
        m.v3.y = 0.0f;
        m.v3.z = 0.0f;
    }
    m.v3.w = 1.0f;
}

// PC 005D0F20..005D0F3C; both real call boundaries are retained.
bool Trigger::ValidateMatrix() const
{
    UMath::Matrix4 m;
    MakeMatrix(m, false);
    return ::ValidateMatrix(m);
}

}
