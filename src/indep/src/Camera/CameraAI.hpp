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
// Original FDR4 declarations. Historical shared collection ABI remains open;
// the Director's complete native object geometry is recorded separately.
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
    IDebugWatchCar(const IDebugWatchCar&);
    IDebugWatchCar& operator=(const IDebugWatchCar&);
};
extern bool CameraDebugWatchCar;
extern bool Tweak_EnableICEAuthoring;
extern bool Tweak_ForceICEReplay;
namespace CameraAI {
// Original FDR4 record00908954; the PC list object occupies12 bytes.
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
    // Preserve the factory subobject at its PC location under GNU empty-base optimization.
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
    static void* operator new(std::size_t) noexcept;
    static void operator delete(void*,std::size_t);
    Action();
    virtual ~Action();
    virtual void Update(float) = 0;
    virtual void Reset() = 0;
    virtual const Attrib::StringKey& GetName() const = 0;
    virtual Attrib::StringKey GetNext() const = 0;
    virtual CameraMover* GetMover() = 0;
    virtual void SetSpecial(float) = 0;
};
class Director : public UTL::Collections::Listable<Director,2>
{
    friend class ::CDActionDrive;
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* mem,std::size_t size);
    Director(EVIEW_ID); virtual ~Director();
    EVIEW_ID GetViewID() const;
    void Update(float); void Reset(); CameraMover* GetMover(); Action* GetAction();
    void SetAction(Attrib::StringKey); void SelectAction(); void UpdateData(float);
    void ReleaseAction(); void TotaledStart(); void PursuitStart(); void EndPursuitStart();
    void JumpStart(float); void EndJumping(); bool IsJumping(); bool IsCinematicMomement();
    float GetCinematicSlowdown(); void SetCinematicSlowdown(float);
private:
    // PC stores these members at08/10. Explicit alignment also preserves the
    // MSVC32 geometry in the GNU32 source check; no padding member is added.
    __declspec(align(8)) EVIEW_ID mViewID;
    __declspec(align(8)) Attrib::StringKey mDesiredMode;
    Action* mAction;
    ActionQueue mInputQ;
    bool mPrepareToEnableIce;
    float mPursuitStartTime,mJumpTime;
    bool mIsCinematicMomement;
    float mCinematicSlowdownSeconds;
};
void SetAction(EVIEW_ID,const char*);
CameraMover* GetMover(EVIEW_ID);
void StartCinematicSlowdown(EVIEW_ID,float);
void MaybeDoJumpCam(ISimable*);
void MaybeDoPursuitCam(IVehicle*);
void MaybeDoTotaledCam(IPlayer*);
void MaybeKillPursuitCam(unsigned int); void MaybeKillJumpCam(unsigned int);
void Reset(); void Update(float); void Init(); void Shutdown();
}

inline void* CameraAI::Director::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}

inline void CameraAI::Director::operator delete(void* mem,std::size_t size)
{
    if (mem) gFastMem.Free(mem,static_cast<unsigned int>(size),0);
}

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(CameraAI::Action)==24,"PC camera action base extent");
static_assert(sizeof(ActionQueue)==652,"PC Director action queue geometry");
static_assert(sizeof(CameraAI::Director)==712,"PC Director allocation geometry");
#endif

// PC 004678B0 | PS2 _IHandle__14IDebugWatchCar
inline void* IDebugWatchCar::_IHandle()
{ return reinterpret_cast<void*>(&_IHandle); }

// PC 004706D0 | PS2 _$_Q28CameraAI6Action
// F09850: preserve the original VC7.1 call boundaries/code-size choice.
#pragma optimize("s",on)
inline CameraAI::Action::~Action()
{ }
#pragma optimize("",on)

// PC 004677D0 | PS2 GetViewID__CQ28CameraAI8Director
inline EVIEW_ID CameraAI::Director::GetViewID() const
{ return mViewID; }

// PC 004677E0 | PS2 GetAction__Q28CameraAI8Director
inline CameraAI::Action* CameraAI::Director::GetAction()
{ return mAction; }

// PC 004677F0 | PS2 IsJumping__Q28CameraAI8Director
inline bool CameraAI::Director::IsJumping()
{ return mJumpTime>0.0f; }

// PC 00467810 | PS2 IsCinematicMomement__Q28CameraAI8Director
inline bool CameraAI::Director::IsCinematicMomement()
{ return mIsCinematicMomement; }

// PC 00467820 | PS2 GetCinematicSlowdown__Q28CameraAI8Director
inline float CameraAI::Director::GetCinematicSlowdown()
{ return mCinematicSlowdownSeconds; }

// PC 00467830 | PS2 SetCinematicSlowdown__Q28CameraAI8Directorf
inline void CameraAI::Director::SetCinematicSlowdown(float seconds)
{ mCinematicSlowdownSeconds=seconds; }

namespace CameraAI { void AddAvoidable(IBody*); void RemoveAvoidable(IBody*); }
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
