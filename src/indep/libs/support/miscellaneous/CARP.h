#pragma once
#include "../../../src/Identifiers/WorldFlags.hpp"

namespace CARP
{

union ExprValType
{
    float f;
    unsigned int u;
    int i;
    bool b;
};

struct EventStaticData
{
    unsigned int fEventID;
    unsigned int fEventSize;
    unsigned int fDataOffset;
    unsigned int fPad;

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

struct TagReference
{
    TagReference();
    explicit TagReference(unsigned int value);
    explicit TagReference(const UGroup* context);
    unsigned int fData;
};
}

#include "../utility/UMath.h"
class UData;
class WCollisionArticle;
namespace CARP
{
struct EventSeqSystem;
struct EventSeqState;
struct EventSeqAction;
struct StimulusFilter;

struct EventSeqEngine
{
    const char* mName;
    unsigned int mNumSystems;
    const unsigned int* GetSystemIDs() const;
    const EventSeqSystem* const* GetSystems() const;
    unsigned int FindSystemIndex(unsigned int id) const;
};
struct EventSeqSystem
{
    unsigned int mInitialState, mDefaultState, mNumStates;
    const unsigned int* GetStateIDs() const;
    const EventSeqState* const* GetStates() const;
    const EventSeqState* FindState(unsigned int id) const;
};
struct EventSeqResponse { unsigned int mEndState; EventSeqAction* mActionSeq; };
struct EventSeqState
{
    unsigned int mNumStimuli;
    StimulusFilter* mFilter;
    const unsigned int* GetStimuli() const;
    const EventSeqResponse* GetResponses() const;
    const EventSeqResponse* FindResponse(unsigned int stimulus) const;
};
struct EventSeqAction
{
    unsigned int mName, mNumTags, mNumTimes;
    float mDuration;
    const unsigned int* GetTagList() const;
    const float* GetTimeList() const;
    const EventList* const* GetEventListArray() const;
    const EventList* GetEventList(bool tag, unsigned int index) const;
    unsigned int GetTagIndex(unsigned int tag) const;
    unsigned int GetTimeIndex(float timeValue) const;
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

    unsigned int* ParamNames() { return reinterpret_cast<unsigned int*>(this + 1); }
    const unsigned int* ParamNames() const { return reinterpret_cast<const unsigned int*>(this + 1); }
    unsigned char* OpCodes()
    { return reinterpret_cast<unsigned char*>(this + 1) + mNumParams * sizeof(unsigned int); }
    const unsigned char* OpCodes() const
    { return reinterpret_cast<const unsigned char*>(this + 1) + mNumParams * sizeof(unsigned int); }
    unsigned int Size() const;
};
typedef ExprValType (*InputLookupFunc)(unsigned int, unsigned int, const void*, const ExprValType*);
ExprValType ExpressionEvaluator(const Expression* expr, InputLookupFunc lookup, const void* context, const ExprValType* values);
struct StimulusFilter
{
    unsigned int mNumQueries, mNumInputs, mExpressionSize, mPad;
    const QueryDesc* GetQueries() const;
    const Expression* GetExpression() const;
    const char* GetStaticData() const;
};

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
unsigned int ResolveTagReferences(const UGroup* group, unsigned int deltaAddress);
void SetDiagnosticFunc(bool (*function)(const char*, bool));
}

#include <algorithm>

inline const unsigned int* CARP::EventSeqEngine::GetSystemIDs() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

inline const CARP::EventSeqSystem* const* CARP::EventSeqEngine::GetSystems() const
{
    return reinterpret_cast<const EventSeqSystem* const*>(GetSystemIDs() + mNumSystems);
}

inline unsigned int CARP::EventSeqEngine::FindSystemIndex(unsigned int id) const
{
    const unsigned int* begin = GetSystemIDs();
    const unsigned int* end = begin + mNumSystems;
    const unsigned int* found = std::lower_bound(begin, end, id);
    return found < end && *found == id ? static_cast<unsigned int>(found - begin) : ~0u;
}

inline const unsigned int* CARP::EventSeqSystem::GetStateIDs() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

inline const CARP::EventSeqState* const* CARP::EventSeqSystem::GetStates() const
{
    return reinterpret_cast<const EventSeqState* const*>(GetStateIDs() + mNumStates);
}

inline const CARP::EventSeqState* CARP::EventSeqSystem::FindState(unsigned int id) const
{
    const unsigned int* begin = GetStateIDs();
    const unsigned int* end = begin + mNumStates;
    const unsigned int* found = std::lower_bound(begin, end, id);
    return found < end && *found == id ? GetStates()[found - begin] : 0;
}

inline const unsigned int* CARP::EventSeqState::GetStimuli() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

inline const CARP::EventSeqResponse* CARP::EventSeqState::GetResponses() const
{
    return reinterpret_cast<const EventSeqResponse*>(GetStimuli() + mNumStimuli);
}

inline const CARP::EventSeqResponse* CARP::EventSeqState::FindResponse(unsigned int stimulus) const
{
    const unsigned int* begin = GetStimuli();
    const unsigned int* end = begin + mNumStimuli;
    const unsigned int* found = std::lower_bound(begin, end, stimulus);
    return found < end && *found == stimulus ? GetResponses() + (found - begin) : 0;
}

inline const unsigned int* CARP::EventSeqAction::GetTagList() const
{
    return reinterpret_cast<const unsigned int*>(this + 1);
}

inline const float* CARP::EventSeqAction::GetTimeList() const
{
    return reinterpret_cast<const float*>(GetTagList() + mNumTags);
}

inline const CARP::EventList* const* CARP::EventSeqAction::GetEventListArray() const
{
    return reinterpret_cast<const EventList* const*>(GetTimeList() + mNumTimes);
}

inline const CARP::EventList* CARP::EventSeqAction::GetEventList(bool tag, unsigned int index) const
{
    return GetEventListArray()[(tag ? 0 : mNumTags) + index];
}

inline unsigned int CARP::EventSeqAction::GetTagIndex(unsigned int tag) const
{
    const unsigned int* begin = GetTagList();
    const unsigned int* end = begin + mNumTags;
    const unsigned int* found = std::lower_bound(begin, end, tag);
    return found < end && *found == tag ? static_cast<unsigned int>(found - begin) : ~0u;
}

inline unsigned int CARP::EventSeqAction::GetTimeIndex(float time) const
{
    const float* begin = GetTimeList();
    const float* end = begin + mNumTimes;
    const float* found = std::lower_bound(begin, end, time);
    return found < end ? static_cast<unsigned int>(found - begin) : ~0u;
}

inline const CARP::QueryDesc* CARP::StimulusFilter::GetQueries() const
{
    return reinterpret_cast<const QueryDesc*>(this + 1);
}

inline const CARP::Expression* CARP::StimulusFilter::GetExpression() const
{
    return reinterpret_cast<const Expression*>(GetQueries() + mNumQueries);
}

inline const char* CARP::StimulusFilter::GetStaticData() const
{
    return reinterpret_cast<const char*>(GetExpression()) + mExpressionSize;
}

inline bool CARP::QueryDesc::operator<(unsigned int inputName) const
{
    return mInputName < inputName;
}

inline bool CARP::QueryDesc::operator==(unsigned int inputName) const
{
    return mInputName == inputName;
}

namespace CARP
{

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
    void MakeMatrix(UMath::Matrix4& matrix, bool addXLate) const;
};
}

namespace CARP
{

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

inline void CARP::CollisionObject::Enable()
{
    fFlags=static_cast<unsigned short>(fFlags&~CARP_COLLISION_DISABLED);
}
inline void CARP::CollisionObject::Disable()
{
    fFlags=static_cast<unsigned short>(fFlags|CARP_COLLISION_DISABLED);
}

inline CARP::CollisionInstance::CollisionInstance(const WCollisionArticle* article)
    : fIterStamp(0), fFlags(0), fHeight(0.0f), fGroupNumber(0),
      fRenderInstanceInd(0), fCollisionArticle(const_cast<WCollisionArticle*>(article))
{
}
