#pragma once
#include "../Identifiers/WorldFlags.hpp"
#include "../../libs/support/miscellaneous/CARP.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../libs/support/utility/UStandard.h"
struct HSIMABLE__;
class WTrigger : public CARP::Trigger
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size)
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    WTrigger();
    WTrigger(const UMath::Matrix4& mat, const UMath::Vector3& dimensions, CARP::EventList* eventList, unsigned int flags);
    WTrigger(const UMath::Matrix4& mat, float radius, float height, CARP::EventList* eventList, unsigned int flags);
    ~WTrigger();
    void FireEvents(HSIMABLE__* hSimable);
    void Enable();
    void Disable();
    bool IsEnabled() const;
    bool IsEnabled(bool allowSilencables) const
    { return (fFlags&1)!=0 && ((fFlags&WORLD_TRIGGER_SILENCABLE_INT)==0 || allowSilencables); }
    bool UpdatePos(const UMath::Vector3& newPos, unsigned int triggerInd);
    void UpdateBox(const UMath::Matrix4& mat, const UMath::Vector3& dimension);
    void UpdateCylinder(const UMath::Vector3& position, const UMath::Matrix4& newRot, const UMath::Vector3& dim);
    void MakeMatrix(UMath::Matrix4& matrix, bool position, bool centered) const;
    void GetCenter(UMath::Vector3& center) const;
    void GetBase(UMath::Vector3& vector) const;
    bool HasEvent(unsigned int eventID, const CARP::EventStaticData** foundEvent) const;
    bool TestDirection(const UMath::Vector3& vec) const;
    bool TestDirection(const UMath::Vector4* line) const;
};
class FireOnExitList;class IRigidBody;
class WTriggerList : public UTL::Std::vector<WTrigger*, ::_type_vector> {};
class WTriggerManager
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* mem, std::size_t size)
    { if (mem) gFastMem.Free(mem, static_cast<unsigned int>(size), 0); }
    static void Init();
    static void Shutdown();
    static void Restart();
    static bool Exists();
    static WTriggerManager& Get();
    void ClearAllFireOnExit();
    void Update(float dT);
    void DeleteRefs(const WTrigger* trigger);
    void EnableSilencables() { fSilencableEnabled=true; }
    void DisableSilencables();
    int GetCurrentStimulus() const { return fProcessingStimulus; }
    void SubmitForFire(WTrigger& trig,HSIMABLE__* hSimable);
    void ProcessRB(IRigidBody* rBody,float dT);
    void ProcessSRB(IRigidBody* srBody,float dT);
    void SetTargetability(WTrigger* pTrigger,bool targetable);
    static void FindTriggers(unsigned int eventID,WTriggerList& triggerList);
    void GetIntersectingTriggers(const UMath::Vector3& pt,float radius,WTriggerList* triggerList) const;
private:
    bool CheckCollide(const UMath::Vector3& pos,float radius,const WTrigger* trig) const;
    bool CheckCollide(const UMath::Vector3& pos,float radius,float height,float depth,const WTrigger* trig) const;
    bool CheckCollide(const UMath::Vector4* vector,float radius,const WTrigger* wTrigger) const;
    bool CheckCollideRB(const IRigidBody* rBody,const WTrigger* trig,float dT) const;
    bool CheckCollideSRB(const IRigidBody* srBody,const WTrigger* trig,float dT) const;
    void Process(int rayShellIndex);
    WTriggerManager();
    ~WTriggerManager();
    bool fSilencableEnabled;
    int fProcessingStimulus;
    FireOnExitList* fgFireOnExitList;
    static WTriggerManager* fgTriggerManager;
    mutable unsigned short fIterCount;
};

inline bool WTriggerManager::Exists()
{
    return fgTriggerManager != 0;
}

inline WTriggerManager& WTriggerManager::Get()
{
    return *fgTriggerManager;
}

inline void WTrigger::GetCenter(UMath::Vector3& center) const
{
    center.x = fPosRadius.x;
    center.y = fPosRadius.y;
    center.z = fPosRadius.z;
}

inline void WTrigger::Enable()
{
    fFlags |= 1;
}

inline void WTrigger::Disable()
{
    fFlags &= ~1u;
}

inline void WTrigger::MakeMatrix(UMath::Matrix4& matrix,bool position,bool centered) const
{
    matrix.v0.x=fMatRow0Width.x;matrix.v0.y=fMatRow0Width.y;matrix.v0.z=fMatRow0Width.z;matrix.v0.w=0.0f;
    if(fFlags&WORLD_TRIGGER_NON_UP_Y_VECTOR)
    {
        matrix.v1.x=fMatRow2Length.y*fMatRow0Width.z-fMatRow2Length.z*fMatRow0Width.y;
        matrix.v1.y=fMatRow2Length.z*fMatRow0Width.x-fMatRow2Length.x*fMatRow0Width.z;
        matrix.v1.z=fMatRow0Width.y*fMatRow2Length.x-fMatRow2Length.y*fMatRow0Width.x;
    }
    else { matrix.v1.x=0.0f;matrix.v1.y=1.0f;matrix.v1.z=0.0f; }
    matrix.v1.w=0.0f;
    matrix.v2.x=fMatRow2Length.x;matrix.v2.y=fMatRow2Length.y;matrix.v2.z=fMatRow2Length.z;matrix.v2.w=0.0f;
    if(position)
    {
        matrix.v3.x=fPosRadius.x;matrix.v3.y=fPosRadius.y;matrix.v3.z=fPosRadius.z;matrix.v3.w=1.0f;
        if(centered)
        {
            matrix.v3.x-=static_cast<const volatile float&>(fHeight)*matrix.v1.x*0.5f;
            matrix.v3.y-=static_cast<const volatile float&>(fHeight)*matrix.v1.y*0.5f;
            matrix.v3.z-=matrix.v1.z*fHeight*0.5f;
        }
    }
    else { matrix.v3.x=0.0f;matrix.v3.y=0.0f;matrix.v3.z=0.0f;matrix.v3.w=1.0f; }
}
