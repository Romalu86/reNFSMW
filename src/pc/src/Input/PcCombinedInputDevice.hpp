#pragma once
#include "../../../indep/src/Input/InputDevice.h"
#include "../../../indep/src/input/IFeedBack.h"

struct PcControlBinding
{
    int type;
    int device;
    int object;
};
struct PcControlRecord
{
    const char* name;
    PcControlBinding bindings[4];
};
extern PcControlRecord pcControlRecords[76];

#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/input.h"
extern RealInput::Device* pcJoystickProviders[8];
extern RealInput::Device* pcKeyboardProvider;
extern RealInput::Device* pcMouseProvider;
class PcSteeringWheel;

class PcCombinedInputDevice : public InputDevice, public IFeedback
{
public:
    explicit PcCombinedInputDevice(int index);
    virtual ~PcCombinedInputDevice();
    static InputDevice* Construct(int index);
    static void* operator new(unsigned int size) noexcept;
    static void operator delete(void* memory,unsigned int size);
    virtual bool IsConnected();
    virtual bool IsWheel();
    virtual void Initialize();
    virtual void PollDevice();
    virtual int GetNumDeviceScalar();
    virtual void StartVibration();
    virtual void HandleControllerErrorPC();
    virtual UTL::COM::IUnknown* GetInterfaces();
    virtual UTL::COM::IUnknown* GetSecondaryDevice();
    void StartControlAssignment(int kind,int control,bool primary);
    bool HasJoystick() const;
    const char* GetDeviceName(int kind) const;
    bool IsControlAssignmentActive() const;

    virtual void PauseEffects();
    virtual void ResumeEffects();
    virtual void ResetEffects();
    virtual void BeginUpdate();
    virtual void EndUpdate();
    virtual void UpdateRoadNoise(bool front, const SimSurface& surface, float speed);
    virtual void UpdateTireSkid(bool front, const SimSurface& surface, float speed);
    virtual void UpdateTireSlip(bool front, const SimSurface& surface, float speed);
    virtual void UpdateRPM(float powerband, float overrev, float throttle);
    virtual void UpdateShiftPotential(ShiftPotential potential);
    virtual void UpdateNOS(bool engaged, float NOSLevel);
    virtual void UpdateEngineBlown(bool blown);
    virtual void UpdateShifting(bool shifting);
    virtual void ReportCollision(const Sim::Collision::Info& info, bool iamA);

private:
    void PollControlAssignment();
    bool TryAssignJoystickControl(RealInput::Event* event);
    void AssignControlBinding(RealInput::Event* event,const PcControlBinding& binding);
    float GetBindingValue(int control, int binding);
    void AccumulateBinding(int control, int binding, float* value);
    DeviceScalar scalars[256];
    float previousValues[256];
    float currentValues[256];
    __declspec(align(8)) int scalarCount;
    bool assignmentActive;
    int assignmentKind;
    int assignmentSlot;
    int assignmentControl;
    PcSteeringWheel* steeringWheel;
};

unsigned int GetPcControlNameHash(int control);
void FormatPcControlBinding(char* destination,int kind,int control,bool primary);
void ClearPcControlBinding(int kind,int control,bool primary);
void ResetPcKeyboardControlBindings();
