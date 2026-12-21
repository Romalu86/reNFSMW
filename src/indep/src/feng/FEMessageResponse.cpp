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
void FEResponse::SetParam(const char* text)
{
    ReleaseParam();
    if (text)
    {
        char* copy = new char[FEngStrLen(text) + 1];
        FEngStrCpy(copy, text);
        ResponseParam = reinterpret_cast<unsigned int>(copy);
    }
}

ObjectPool<FEMessageResponse, 64> FEMessageResponse::NodePool;
FEMessageResponse::~FEMessageResponse() { PurgeResponses(); }
void* FEMessageResponse::operator new(std::size_t)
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
void FEMessageResponse::SetCount(unsigned int count)
{
    if (count == Count) return;
    if (count == 0) { PurgeResponses(); return; }
    FEResponse* responses = new FEResponse[count];
    unsigned int copyCount = Count;
    if (count < copyCount) copyCount = count;
    for (unsigned int i = 0; i < copyCount; ++i) responses[i] = pResponseList[i];
    delete[] pResponseList;
    pResponseList = responses;
    Count = count;
}
unsigned int FEMessageResponse::FindResponse(unsigned int id) const
{
    for (unsigned int i = 0; i < Count; ++i)
        if (pResponseList[i].ResponseID == id) return i;
    return 0xffffffff;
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
            case 0x300: case 0x301: ++nest; break;
            case 0x500: if (nest == 1) nest = 0; break;
            case 0x501: --nest; break;
        }
    } while (cursor < Count && nest != 0);
    return cursor;
}
