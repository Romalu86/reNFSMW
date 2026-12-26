#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "FEMessageResponse.h"
#include "FEngStandard.h"
#include "ObjectPool.h"

FEResponse::~FEResponse() { ReleaseParam(); }
void FEResponse::ReleaseParam()
{
    if (HasString()) delete[] reinterpret_cast<char*>(ResponseParam);
    ResponseParam = 0;
}
FEResponse& FEResponse::operator=(FEResponse& response)
{
    ReleaseParam();
    ResponseID = response.ResponseID;
    if (HasString()) SetParam(reinterpret_cast<const char*>(response.ResponseParam));
    else SetParam(response.ResponseParam);
    ResponseTarget = response.ResponseTarget;
    return *this;
}
void FEResponse::SetParam(const char* pString)
{
    ReleaseParam();
    if (pString)
    {
        char* copy = new char[FEngStrLen(pString) + 1];
        FEngStrCpy(copy, pString);
        ResponseParam = reinterpret_cast<unsigned int>(copy);
    }
}

ObjectPool<FEMessageResponse, 64> FEMessageResponse::NodePool;
FEMessageResponse::~FEMessageResponse() { PurgeResponses(); }
void* FEMessageResponse::operator new(std::size_t size)
{
    FEMessageResponse* node = NodePool.AllocSingle();
    node->Init();
    return node;
}
void FEMessageResponse::operator delete(void* pointer)
{
    static_cast<FEMessageResponse*>(pointer)->~FEMessageResponse();
    NodePool.FreeSingle(static_cast<FEMessageResponse*>(pointer));
}
void FEMessageResponse::PurgeResponses()
{
    delete[] pResponseList;
    pResponseList = 0;
    Count = 0;
}
void FEMessageResponse::SetCount(unsigned int NewCount)
{
    if (NewCount == Count) return;
    if (NewCount == 0) { PurgeResponses(); return; }
    FEResponse* responses = new FEResponse[NewCount];
    unsigned int copyCount = Count;
    if (NewCount < copyCount) copyCount = NewCount;
    for (unsigned int i = 0; i < copyCount; ++i) responses[i] = pResponseList[i];
    delete[] pResponseList;
    pResponseList = responses;
    Count = NewCount;
}
unsigned int FEMessageResponse::FindResponse(unsigned int CommandID) const
{
    for (unsigned int i = 0; i < Count; ++i)
        if (pResponseList[i].ResponseID == CommandID) return i;
    return FE_RESPONSE_NOT_FOUND;
}
unsigned int FEMessageResponse::FindConditionBranchTarget(unsigned int index) const
{
    if (index == Count - 1) return Count;
    unsigned int cursor = index;
    unsigned int nest = 1;
    do
    {
        ++cursor;
        switch (pResponseList[cursor].ResponseID)
        {
            case FE_RESPONSE_IF_CONDITION: case FE_RESPONSE_IF_ALTERNATE: ++nest; break;
            case FE_RESPONSE_ELSE_BRANCH: if (nest == 1) nest = 0; break;
            case FE_RESPONSE_END_CONDITION: --nest; break;
        }
    } while (cursor < Count && nest != 0);
    return cursor;
}
