#pragma once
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
    WTrigger(const UMath::Matrix4&, const UMath::Vector3&, CARP::EventList*, unsigned int);
    WTrigger(const UMath::Matrix4&, float, float, CARP::EventList*, unsigned int);
    ~WTrigger();
    void FireEvents(HSIMABLE__*);
    void Enable();
    void Disable();
    bool IsEnabled() const;
    bool IsEnabled(bool allowSilencables) const
    { return (fFlags&1)!=0 && ((fFlags&0x400)==0 || allowSilencables); }
    bool UpdatePos(const UMath::Vector3&, unsigned int);
    void UpdateBox(const UMath::Matrix4&, const UMath::Vector3&);
    void UpdateCylinder(const UMath::Vector3&, const UMath::Matrix4&, const UMath::Vector3&);
    void MakeMatrix(UMath::Matrix4&, bool, bool) const;
    void GetCenter(UMath::Vector3&) const;
    void GetBase(UMath::Vector3&) const;
    bool HasEvent(unsigned int, const CARP::EventStaticData**) const;
    bool TestDirection(const UMath::Vector3&) const;
    bool TestDirection(const UMath::Vector4*) const;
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
    void SubmitForFire(WTrigger&,HSIMABLE__*);
    void ProcessRB(IRigidBody*,float);
    void ProcessSRB(IRigidBody*,float);
    void SetTargetability(WTrigger*,bool);
    static void FindTriggers(unsigned int,WTriggerList&);
    void GetIntersectingTriggers(const UMath::Vector3&,float,WTriggerList*) const;
private:
    bool CheckCollide(const UMath::Vector3&,float,const WTrigger*) const;
    bool CheckCollide(const UMath::Vector3&,float,float,float,const WTrigger*) const;
    bool CheckCollide(const UMath::Vector4*,float,const WTrigger*) const;
    bool CheckCollideRB(const IRigidBody*,const WTrigger*,float) const;
    bool CheckCollideSRB(const IRigidBody*,const WTrigger*,float) const;
    void Process(int);
    WTriggerManager();
    ~WTriggerManager();
    bool fSilencableEnabled;
    int fProcessingStimulus;
    FireOnExitList* fgFireOnExitList;
    static WTriggerManager* fgTriggerManager;
    mutable unsigned short fIterCount;
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(WTrigger) == 64, "PC WTrigger layout");
#endif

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
    if(fFlags&0x1000U)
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
