#pragma once
#include "../../../libs/support/utility/UCOM.h"
struct InputControls;
class IInput : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void ClearInput()=0;
    virtual InputControls& GetControls() const=0;
    virtual bool GetControlHandBrake() const=0;
    virtual bool GetControlActionButton() const=0;
    virtual void SetControlSteering(float)=0;
    virtual void SetControlGas(float)=0;
    virtual void SetControlBrake(float)=0;
    virtual void SetControlNOS(bool)=0;
    virtual void SetControlHandBrake(float)=0;
    virtual void SetControlActionButton(bool)=0;
    virtual void SetControlSteeringVertical(float)=0;
    virtual void SetControlBanking(float)=0;
    virtual float GetControlBanking()=0;
    virtual bool IsLookBackButtonPressed() const=0;
    virtual bool IsPullBackButtonPressed() const=0;
    virtual bool IsAutomaticShift() const=0;
protected:
    IInput(UTL::COM::Object*);
    virtual ~IInput();
private:
    IInput(const IInput&);
    IInput& operator=(const IInput&);
};

#include "../../../libs/support/utility/UListable.h"
// Original IInputPlayer declarations; existing list/container ABI remains partial.
class IInputPlayer : public UTL::COM::IUnknown,
    public UTL::Collections::Listable<IInputPlayer,8> {
public:
    static void* _IHandle();
    virtual void BlockInput(bool)=0;
    virtual bool IsBlocked() const=0;
    virtual void FlushInput()=0;
    virtual void FetchInput()=0;
    virtual void ClearInput()=0;
protected:
    IInputPlayer(UTL::COM::Object*);
    virtual ~IInputPlayer();
private:
    IInputPlayer(const IInputPlayer&);
    IInputPlayer& operator=(const IInputPlayer&);
};


inline void* IInputPlayer::_IHandle() { return reinterpret_cast<void*>(&IInputPlayer::_IHandle); }


inline void* IInput::_IHandle() { return reinterpret_cast<void*>(&IInput::_IHandle); }

inline IInputPlayer::IInputPlayer(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()),
      UTL::Collections::Listable<IInputPlayer,8>()
{}

// Actual base registration/automatic cleanup in PInput0069CAD0/0069CCC0
// and InputPlayer006B6910; no separate authored source credit.
inline IInput::IInput(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IInput::~IInput() {}
inline IInputPlayer::~IInputPlayer() {}
