#pragma once
#include "../Identifiers/FrontEnd.hpp"
#include <new>
#include "FEList.h"
#include <cstddef>

template<class T, int N> class ObjectPool;

class FEResponse
{
public:
    unsigned int ResponseID;
    unsigned int ResponseParam;
    unsigned int ResponseTarget;
    FEResponse(const FEResponse& response);
    FEResponse() : ResponseID(0), ResponseParam(0), ResponseTarget(0) {}
    ~FEResponse();
    void ReleaseParam();
    FEResponse& operator=(FEResponse& response);
    static bool HasString(unsigned int id) { return id >= FE_RESPONSE_FIRST_STRING && id <= FE_RESPONSE_END_STRING && id != FE_RESPONSE_STRING_EXCEPTION; }
    static bool SpawnsPackage(unsigned int id) { return id == FE_RESPONSE_SPAWN_PACKAGE || (id >= FE_RESPONSE_FIRST_STRING && id <= FE_RESPONSE_END_STRING && id != FE_RESPONSE_STRING_EXCEPTION); }
    static bool PostsMessage(unsigned int id);
    static bool IsConditional(unsigned int id);
    bool HasString() const { return HasString(ResponseID); }
    bool SpawnsPackage() const { return SpawnsPackage(ResponseID); }
    void SetID(unsigned int id) { ResponseID = id; }
    void SetParam(unsigned int value) { ResponseParam = value; }
    void SetParam(const char* text);
};

class FEMessageResponse : public FEMinNode
{
    unsigned int MsgID;
    unsigned int Count;
    FEResponse* pResponseList;
    static ObjectPool<FEMessageResponse, 64> NodePool;
    void Init() { MsgID = 0; Count = 0; pResponseList = 0; }
public:
    FEMessageResponse(const FEMessageResponse& response);
    FEMessageResponse() { Init(); }
    virtual ~FEMessageResponse();
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size, const char* file, int line);
    static void operator delete(void* pointer);
    static void operator delete(void* pointer, const char* file, int line);
    FEMessageResponse& operator=(FEMessageResponse& response);
    void PurgeResponses();
    unsigned int GetMsgID() const { return MsgID; }
    void SetMsgID(unsigned int NewID) { MsgID = NewID; }
    unsigned int GetCount() const { return Count; }
    FEResponse* GetResponse(int index) const { return pResponseList + index; }
    bool ResponseHasString(int index) const;
    void SetCount(unsigned int NewCount);
    unsigned int AddResponse(unsigned int id, unsigned int value);
    unsigned int AddResponse(unsigned int id, const char* text);
    void DeleteResponse(unsigned int index);
    unsigned int FindResponse(unsigned int CommandID) const;
    unsigned int FindConditionBranchTarget(unsigned int Index) const;
    FEMessageResponse* GetNext() { return static_cast<FEMessageResponse*>(FEMinNode::GetNext()); }
    FEMessageResponse* GetPrev();
};

enum FEMessageResponseCommands
{
    MR_SetScript = 0,
    MR_PostMessageToFEng = 1,
    MR_PostMessageToGame = 2,
    MR_PostMessageToSound = 3,
    MR_SetActiveButton = 256,
    MR_SetInputProcessing = 257,
    MR_RecordCurrentButton = 258,
    MR_RecallRecordedButton = 259,
    MR_DontNavigate = 260,
    MR_PassControlToChildCurrent = 261,
    MR_PassControlToChildGlobal = 262,
    MR_PassControlToParentCurrent = 263,
    MR_PassControlToParentGlobal = 264,
    MR_SwitchToPackage = 512,
    MR_PushPackageGlobal = 513,
    MR_PushPackageCurrent = 514,
    MR_PopPackage = 515,
    MR_PushPackageNone = 516,
    MR_RecordPackageMarker = 704,
    MR_SwitchToPackageMarker = 705,
    MR_ClearPackageMarkers = 706,
    MR_IfScriptEquals = 768,
    MR_IfScriptNotEquals = 769,
    MR_Else = 1280,
    MR_EndIf = 1281
};
