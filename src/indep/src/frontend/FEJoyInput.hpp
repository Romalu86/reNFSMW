#pragma once
class ActionQueue;
enum JoystickPort { JOYSTICK_PORT_NONE=-1,JOYSTICK_PORT1=0,JOYSTICK_PORT2=1,JOYSTICK_PORT3=2,JOYSTICK_PORT4=3,JOYSTICK_PORT_ALL=4 };
// Native PC has one queue pointer; the PS2 two-port extent is not transplanted.
class cFEngJoyInput
{
public:
    static cFEngJoyInput* mInstance;
    static cFEngJoyInput* Get() { return mInstance; }
    cFEngJoyInput();~cFEngJoyInput();
    void SetRequiredJoy(JoystickPort,bool);
    bool IsJoyPluggedIn(JoystickPort);
    void JoyDisable(JoystickPort,bool);void JoyEnable(JoystickPort,bool);
    bool IsJoyEnabled(JoystickPort);
    void FlushActions();void ClearInputQueue();void HandleJoy();
    unsigned int GetJoyPadMask(unsigned char);
    unsigned int GetJoyPadTexture(const char*,JoystickPort);
private:
    bool CheckUnplugged();
    ActionQueue* mActionQ[1];
};
