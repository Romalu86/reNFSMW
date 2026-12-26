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
    virtual void SetControlSteering(float controlSteering)=0;
    virtual void SetControlGas(float controlGas)=0;
    virtual void SetControlBrake(float controlBrake)=0;
    virtual void SetControlNOS(bool controlNOS)=0;
    virtual void SetControlHandBrake(float controlHandBrake)=0;
    virtual void SetControlActionButton(bool controlActionButton)=0;
    virtual void SetControlSteeringVertical(float controlSteeringVertical)=0;
    virtual void SetControlBanking(float controlBanking)=0;
    virtual float GetControlBanking()=0;
    virtual bool IsLookBackButtonPressed() const=0;
    virtual bool IsPullBackButtonPressed() const=0;
    virtual bool IsAutomaticShift() const=0;
protected:
    IInput(UTL::COM::Object* object);
    virtual ~IInput();
private:
    IInput(const IInput& input);
    IInput& operator=(const IInput& other);
};

#include "../../../libs/support/utility/UListable.h"

class IInputPlayer : public UTL::COM::IUnknown,
    public UTL::Collections::Listable<IInputPlayer,8> {
public:
    static void* _IHandle();
    virtual void BlockInput(bool block)=0;
    virtual bool IsBlocked() const=0;
    virtual void FlushInput()=0;
    virtual void FetchInput()=0;
    virtual void ClearInput()=0;
protected:
    IInputPlayer(UTL::COM::Object* object);
    virtual ~IInputPlayer();
private:
    IInputPlayer(const IInputPlayer& inputPlayer);
    IInputPlayer& operator=(const IInputPlayer& other);
};

inline void* IInputPlayer::_IHandle() { return reinterpret_cast<void*>(&IInputPlayer::_IHandle); }

inline void* IInput::_IHandle() { return reinterpret_cast<void*>(&IInput::_IHandle); }

inline IInputPlayer::IInputPlayer(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()),
      UTL::Collections::Listable<IInputPlayer,8>()
{}

inline IInput::IInput(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}
inline IInput::~IInput() {}
inline IInputPlayer::~IInputPlayer() {}
