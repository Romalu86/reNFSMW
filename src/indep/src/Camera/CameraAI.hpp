#pragma once
#include "CameraMover.hpp"
#include <cstddef>
#include "../ecstasy/Ecstasy.hpp"
#include "../Input/ActionQueue.h"
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/utility/UCrc.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../tools/attribsys/runtime/attribsys.h"
class CDActionDrive;
class ISimable;
class IPlayer;
class IVehicle;
class IBody;
struct _type_CameraAIAvoidables;

class IDebugWatchCar : public UTL::COM::IUnknown,
    public UTL::Collections::Listable<IDebugWatchCar,2>
{
public:
    static void* _IHandle();
    virtual ISimable* GetSimable() = 0;
protected:
    IDebugWatchCar(UTL::COM::Object* owner);
    virtual ~IDebugWatchCar();
private:
    IDebugWatchCar(const IDebugWatchCar& debugWatchCar);
    IDebugWatchCar& operator=(const IDebugWatchCar& other);
};
extern bool CameraDebugWatchCar;
extern bool Tweak_EnableICEAuthoring;
extern bool Tweak_ForceICEReplay;
namespace CameraAI {

class Avoidables : public UTL::Std::list<IBody*, _type_CameraAIAvoidables>
{
public:

    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
};
class Director;
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
class Action : public UTL::COM::Object
{

    struct ActionFactory : UTL::COM::Factory<Director*,Action,UCrc32> {} mFactory;
public:
    typedef ActionFactory::Prototype Prototype;
    static const auto& CreateInstance = ActionFactory::CreateInstance;
#else
class Action : public UTL::COM::Object,
    public UTL::COM::Factory<Director*,Action,UCrc32>
{
public:
#endif
    static void* operator new(std::size_t size) noexcept;
    static void operator delete(void* memory,std::size_t size);
    Action();
    virtual ~Action();
    virtual void Update(float deltaTime) = 0;
    virtual void Reset() = 0;
    virtual const Attrib::StringKey& GetName() const = 0;
    virtual Attrib::StringKey GetNext() const = 0;
    virtual CameraMover* GetMover() = 0;
    virtual void SetSpecial(float special) = 0;
};
class Director : public UTL::Collections::Listable<Director,2>
{
    friend class ::CDActionDrive;
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* mem,std::size_t size);
    Director(EVIEW_ID viewID); virtual ~Director();
    EVIEW_ID GetViewID() const;
    void Update(float dT); void Reset(); CameraMover* GetMover(); Action* GetAction();
    void SetAction(Attrib::StringKey desiredMode); void SelectAction(); void UpdateData(float deltaTime);
    void ReleaseAction(); void TotaledStart(); void PursuitStart(); void EndPursuitStart();
    void JumpStart(float timeValue); void EndJumping(); bool IsJumping(); bool IsCinematicMomement();
    float GetCinematicSlowdown(); void SetCinematicSlowdown(float seconds);
private:

    __declspec(align(8)) EVIEW_ID mViewID;
    __declspec(align(8)) Attrib::StringKey mDesiredMode;
    Action* mAction;
    ActionQueue mInputQ;
    bool mPrepareToEnableIce;
    float mPursuitStartTime,mJumpTime;
    bool mIsCinematicMomement;
    float mCinematicSlowdownSeconds;
};
void SetAction(EVIEW_ID viewID,const char* desiredMode);
CameraMover* GetMover(EVIEW_ID viewID);
void StartCinematicSlowdown(EVIEW_ID viewID,float seconds);
void MaybeDoJumpCam(ISimable* isimable);
void MaybeDoPursuitCam(IVehicle* ivehicle);
void MaybeDoTotaledCam(IPlayer* iplayer);
void MaybeKillPursuitCam(unsigned int id); void MaybeKillJumpCam(unsigned int id);
void Reset(); void Update(float dT); void Init(); void Shutdown();
}

inline void* CameraAI::Director::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}

inline void CameraAI::Director::operator delete(void* mem,std::size_t size)
{
    if (mem) gFastMem.Free(mem,static_cast<unsigned int>(size),0);
}

inline void* IDebugWatchCar::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

#pragma optimize("s",on)
inline CameraAI::Action::~Action()
{ }
#pragma optimize("",on)

inline EVIEW_ID CameraAI::Director::GetViewID() const
{ return mViewID; }

inline CameraAI::Action* CameraAI::Director::GetAction()
{ return mAction; }

inline bool CameraAI::Director::IsJumping()
{ return mJumpTime>0.0f; }

inline bool CameraAI::Director::IsCinematicMomement()
{ return mIsCinematicMomement; }

inline float CameraAI::Director::GetCinematicSlowdown()
{ return mCinematicSlowdownSeconds; }

inline void CameraAI::Director::SetCinematicSlowdown(float seconds)
{ mCinematicSlowdownSeconds=seconds; }

namespace CameraAI { void AddAvoidable(IBody* body); void RemoveAvoidable(IBody* body); }
extern CameraAI::Avoidables* TheAvoidables;

inline CameraAI::Action::Action() : UTL::COM::Object(0) {}

inline void* CameraAI::Action::operator new(std::size_t size) noexcept
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}

__forceinline void CameraAI::Action::operator delete(void* memory,std::size_t size)
{
    if(memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0);
}

inline IDebugWatchCar::IDebugWatchCar(UTL::COM::Object* owner)
    : UTL::COM::IUnknown(owner,_IHandle()) {}
inline IDebugWatchCar::~IDebugWatchCar() {}
