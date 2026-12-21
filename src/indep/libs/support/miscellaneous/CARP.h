#pragma once

namespace CARP
{
// Original declaration 0x0108DAE4. PC expression callbacks return this 4-byte union.
union ExprValType
{
    float f;
    unsigned int u;
    int i;
    bool b;
};

// Original type records 0x011E45C4/0x011E45D0. PC queue readers prove offsets.
struct EventStaticData
{
    unsigned int fEventID;
    unsigned int fEventSize;
    unsigned int fDataOffset;
    unsigned int fPad;
    // Original const overload, header line252; PC004FA279..004FA27E.
    const char* StaticData() const
    { return reinterpret_cast<const char*>(this) + fDataOffset; }
    const EventStaticData* NextEvent() const
    { return this + 1; }
};
struct EventList
{
    unsigned int fNumEvents;
    unsigned int fPad[3];
    EventStaticData* Event()
    { return reinterpret_cast<EventStaticData*>(this + 1); }
    const EventStaticData* Event() const
    { return reinterpret_cast<const EventStaticData*>(this + 1); }
};
}

class UGroup;
namespace CARP
{
// Original type record 0x011E4558. Context constructor: PC 0x005D0DF0;
// original procedure 0x01090B38 in miscellaneous/Carp.cpp.
struct TagReference
{
    TagReference();
    explicit TagReference(unsigned int value);
    explicit TagReference(const UGroup* context);
    unsigned int fData;
};
}

// A06 original CARP declarations.
#include "../utility/UMath.h"
class UData;
class WCollisionArticle;
namespace CARP
{
struct EventSeqSystem;
struct EventSeqState;
struct EventSeqAction;
struct StimulusFilter;
// Original declarations0108DA84,0108DA9C,0108DAA8,0108DAB4,0108DAC0.
struct EventSeqEngine
{
    const char* mName;
    unsigned int mNumSystems;
    const unsigned int* GetSystemIDs() const;
    const EventSeqSystem* const* GetSystems() const;
    unsigned int FindSystemIndex(unsigned int) const;
};
struct EventSeqSystem
{
    unsigned int mInitialState, mDefaultState, mNumStates;
    const unsigned int* GetStateIDs() const;
    const EventSeqState* const* GetStates() const;
    const EventSeqState* FindState(unsigned int) const;
};
struct EventSeqResponse { unsigned int mEndState; EventSeqAction* mActionSeq; };
struct EventSeqState
{
    unsigned int mNumStimuli;
    StimulusFilter* mFilter;
    const unsigned int* GetStimuli() const;
    const EventSeqResponse* GetResponses() const;
    const EventSeqResponse* FindResponse(unsigned int) const;
};
struct EventSeqAction
{
    unsigned int mName, mNumTags, mNumTimes;
    float mDuration;
    const unsigned int* GetTagList() const;
    const float* GetTimeList() const;
    const EventList* const* GetEventListArray() const;
    const EventList* GetEventList(bool, unsigned int) const;
    unsigned int GetTagIndex(unsigned int) const;
    unsigned int GetTimeIndex(float) const;
};
struct QueryDesc
{
    unsigned int mQueryName, mInputName, mIndex, mCount, mDataOffset;
    bool operator<(unsigned int inputName) const;
    bool operator==(unsigned int inputName) const;
};
struct Expression
{
    unsigned int mNumOpCodes, mNumParams;
    // PC ExpressionEvaluator 005D7FF4..005D7FFE: parameters follow the eight-byte header.
    unsigned int* ParamNames() { return reinterpret_cast<unsigned int*>(this + 1); }
    const unsigned int* ParamNames() const { return reinterpret_cast<const unsigned int*>(this + 1); }
    unsigned char* OpCodes()
    { return reinterpret_cast<unsigned char*>(this + 1) + mNumParams * sizeof(unsigned int); }
    const unsigned char* OpCodes() const
    { return reinterpret_cast<const unsigned char*>(this + 1) + mNumParams * sizeof(unsigned int); }
    unsigned int Size() const;
};
typedef ExprValType (*InputLookupFunc)(unsigned int, unsigned int, const void*, const ExprValType*);
ExprValType ExpressionEvaluator(const Expression*, InputLookupFunc, const void*, const ExprValType*);
struct StimulusFilter
{
    unsigned int mNumQueries, mNumInputs, mExpressionSize, mPad;
    const QueryDesc* GetQueries() const;
    const Expression* GetExpression() const;
    const char* GetStaticData() const;
};
// Original declaration0108DA18; PC resolver increments by64 and resolves field+28.
struct CollisionInstance
{
    CollisionInstance(const WCollisionArticle* article);
    UMath::Vector4 fInvMatRow0Width;
    unsigned short fIterStamp, fFlags;
    float fHeight;
    unsigned short fGroupNumber, fRenderInstanceInd;
    WCollisionArticle* fCollisionArticle;
    UMath::Vector4 fInvMatRow2Length, fInvPosRadius;
};
void EnableResolveWarnings(bool enable);
void AddUDataTagResolver(unsigned int tag, void (*resolver)(const UData*, const UGroup*));
void ResolveData(const UGroup* context, const UData* data);
void InitResolvers();
unsigned int ResolveTagReferences(const UGroup* group, unsigned int delta);
void SetDiagnosticFunc(bool (*function)(const char*, bool));
}

// R07 original CARP inline definitions.
#include <algorithm>

// PC 0x006454D5..0x006454D8 | original CARP.h line 311
inline const unsigned int* CARP::EventSeqEngine::GetSystemIDs() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

// PC 0x0064520A..0x00645219 | original CARP.h line 312
inline const CARP::EventSeqSystem* const* CARP::EventSeqEngine::GetSystems() const
{
    return reinterpret_cast<const EventSeqSystem* const*>(GetSystemIDs() + mNumSystems);
}

// PC 0x006454D0..0x0064550A | original CARP.h line 318
inline unsigned int CARP::EventSeqEngine::FindSystemIndex(unsigned int id) const
{
    const unsigned int* begin = GetSystemIDs();
    const unsigned int* end = begin + mNumSystems;
    const unsigned int* found = std::lower_bound(begin, end, id);
    return found < end && *found == id ? static_cast<unsigned int>(found - begin) : ~0u;
}

// PC 0x00643959..0x0064395E | original CARP.h line 345
inline const unsigned int* CARP::EventSeqSystem::GetStateIDs() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

// PC 0x0064397C..0x00643987 | original CARP.h line 346
inline const CARP::EventSeqState* const* CARP::EventSeqSystem::GetStates() const
{
    return reinterpret_cast<const EventSeqState* const*>(GetStateIDs() + mNumStates);
}

// PC 0x00643950..0x00643997 | original CARP.h line 352
inline const CARP::EventSeqState* CARP::EventSeqSystem::FindState(unsigned int id) const
{
    const unsigned int* begin = GetStateIDs();
    const unsigned int* end = begin + mNumStates;
    const unsigned int* found = std::lower_bound(begin, end, id);
    return found < end && *found == id ? GetStates()[found - begin] : 0;
}

// PC 0x006439AA..0x006439AD | original CARP.h line 376
inline const unsigned int* CARP::EventSeqState::GetStimuli() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

// PC 0x006439CB..0x006439D8 | original CARP.h line 377
inline const CARP::EventSeqResponse* CARP::EventSeqState::GetResponses() const
{
    return reinterpret_cast<const EventSeqResponse*>(GetStimuli() + mNumStimuli);
}

// PC 0x006439A0..0x006439E7 | original CARP.h line 383
inline const CARP::EventSeqResponse* CARP::EventSeqState::FindResponse(unsigned int stimulus) const
{
    const unsigned int* begin = GetStimuli();
    const unsigned int* end = begin + mNumStimuli;
    const unsigned int* found = std::lower_bound(begin, end, stimulus);
    return found < end && *found == stimulus ? GetResponses() + (found - begin) : 0;
}

// PC 0x006439F5..0x006439F8 | original CARP.h line 403
inline const unsigned int* CARP::EventSeqAction::GetTagList() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

// PC 0x00643A30..0x00643A39 | original CARP.h line 404
inline const float* CARP::EventSeqAction::GetTimeList() const
{
    return reinterpret_cast<const float*>(GetTagList() + mNumTags);
}

// PC 0x006341BF..0x006341C8 | original CARP.h line 405
inline const CARP::EventList* const* CARP::EventSeqAction::GetEventListArray() const
{
    return reinterpret_cast<const EventList* const*>(GetTimeList() + mNumTimes);
}

// PC 0x006341B4..0x006341DD | original CARP.h line 412
inline const CARP::EventList* CARP::EventSeqAction::GetEventList(bool tag, unsigned int index) const
{
    return GetEventListArray()[(tag ? 0 : mNumTags) + index];
}

// PC 0x006439F0..0x00643A2A | original CARP.h line 419
inline unsigned int CARP::EventSeqAction::GetTagIndex(unsigned int tag) const
{
    const unsigned int* begin = GetTagList();
    const unsigned int* end = begin + mNumTags;
    const unsigned int* found = std::lower_bound(begin, end, tag);
    return found < end && *found == tag ? static_cast<unsigned int>(found - begin) : ~0u;
}

// PC 0x00643A30..0x00643A66 | original CARP.h line 429
inline unsigned int CARP::EventSeqAction::GetTimeIndex(float time) const
{
    const float* begin = GetTimeList();
    const float* end = begin + mNumTimes;
    const float* found = std::lower_bound(begin, end, time);
    return found < end ? static_cast<unsigned int>(found - begin) : ~0u;
}

// PC 0x00634220..0x00634224 | original CARP.h line 540
inline const CARP::QueryDesc* CARP::StimulusFilter::GetQueries() const
{
    return reinterpret_cast<const QueryDesc*>(this + 1);
}

// PC 0x00634282..0x00634294 | original CARP.h line 543
inline const CARP::Expression* CARP::StimulusFilter::GetExpression() const
{
    return reinterpret_cast<const Expression*>(GetQueries() + mNumQueries);
}

// PC 0x00634234..0x0063424A | original CARP.h line 546
inline const char* CARP::StimulusFilter::GetStaticData() const
{
    return reinterpret_cast<const char*>(GetExpression()) + mExpressionSize;
}

// PC 0x0063404C..0x00634054 | original CARP.h line 526
inline bool CARP::QueryDesc::operator<(unsigned int inputName) const
{
    return mInputName < inputName;
}

// PC 0x00634048..0x00634050 | original CARP.h line 528
inline bool CARP::QueryDesc::operator==(unsigned int inputName) const
{
    return mInputName == inputName;
}

// R09 original CARP trigger declaration.
namespace CARP
{
// Original type 0x010B479C; PC WTrigger constructor clears64 bytes and
// GTrigger reads fPosRadius at WTrigger+0x30. Flags occupy bits8..31.
struct Trigger
{
    UMath::Vector4 fMatRow0Width;
    unsigned int fType : 4;
    unsigned int fShape : 4;
    unsigned int fFlags : 24;
    float fHeight;
    EventList* fEvents;
    unsigned short fIterStamp, fFingerprint;
    UMath::Vector4 fMatRow2Length;
    UMath::Vector4 fPosRadius;
    bool ValidateMatrix() const;
    void MakeMatrix(UMath::Matrix4& matrix, bool addTranslation) const;
};
}

namespace CARP
{
// Original raw declarations; complete PC collision-object resource112 bytes.
struct CollisionSurface { unsigned char fSurface,fFlags; };
struct CollisionObject
{
    UMath::Vector4 fPosRadius,fDimensions;
    unsigned char fType,fShape;
    unsigned short fFlags,fRenderInstanceInd;
    CollisionSurface fSurface;
    float fPAD[2];
    UMath::Matrix4 fMat;
    void Enable();void Disable();bool isEnabled();
};
}

// Original CARP.h lines200/201; complete native inline operations00621854/5F.
inline void CARP::CollisionObject::Enable()
{
    fFlags=static_cast<unsigned short>(fFlags&~0x20u);
}
inline void CARP::CollisionObject::Disable()
{
    fFlags=static_cast<unsigned short>(fFlags|0x20u);
}

// PC00762410; own original CARP.h definition line121.
inline CARP::CollisionInstance::CollisionInstance(const WCollisionArticle* article)
    : fIterStamp(0), fFlags(0), fHeight(0.0f), fGroupNumber(0),
      fRenderInstanceInd(0), fCollisionArticle(const_cast<WCollisionArticle*>(article))
{
}
