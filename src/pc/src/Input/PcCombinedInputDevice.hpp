#pragma once
#include "../../../indep/src/Input/InputDevice.h"
#include "../../../indep/src/input/IFeedBack.h"

// PC control records contain a scalar name and four three-word bindings.
// The first nineteen records are the user-remappable control subset.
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
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(PcControlBinding)==12,"Native control binding extent");
static_assert(sizeof(PcControlRecord)==52,"Native named control record extent");
#endif

#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/input.h"
extern RealInput::Device* pcJoystickProviders[8];
extern RealInput::Device* pcKeyboardProvider;
extern RealInput::Device* pcMouseProvider;
class PcSteeringWheel;

// Private host representation. Only named, observed state is retained; callers
// use the input interfaces and scalar pointers rather than a binary image.
class PcCombinedInputDevice : public InputDevice, public IFeedback
{
public:
    explicit PcCombinedInputDevice(int index);
    virtual ~PcCombinedInputDevice();
    static InputDevice* Construct(int index);
    static void* operator new(unsigned int) noexcept;
    static void operator delete(void*,unsigned int);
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
    virtual void UpdateRoadNoise(bool, const SimSurface&, float);
    virtual void UpdateTireSkid(bool, const SimSurface&, float);
    virtual void UpdateTireSlip(bool, const SimSurface&, float);
    virtual void UpdateRPM(float, float, float);
    virtual void UpdateShiftPotential(ShiftPotential);
    virtual void UpdateNOS(bool, float);
    virtual void UpdateEngineBlown(bool);
    virtual void UpdateShifting(bool);
    virtual void ReportCollision(const Sim::Collision::Info&, bool);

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

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(InputDevice)==0x2C,"Native primary input base extent");
static_assert(sizeof(IFeedback)==8,"Native secondary feedback base extent");
static_assert(sizeof(DeviceScalar)==16,"Native scalar stride");
static_assert(sizeof(PcCombinedInputDevice)<=0x1858,"Input host fits original allocation request");
#endif

unsigned int GetPcControlNameHash(int control);
void FormatPcControlBinding(char* destination,int kind,int control,bool primary);
void ClearPcControlBinding(int kind,int control,bool primary);
void ResetPcKeyboardControlBindings();
