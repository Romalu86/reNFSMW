#pragma once
class ActionQueue;
enum JoystickPort { JOYSTICK_PORT_NONE=-1,JOYSTICK_PORT1=0,JOYSTICK_PORT2=1,JOYSTICK_PORT3=2,JOYSTICK_PORT4=3,JOYSTICK_PORT_ALL=4 };

class cFEngJoyInput
{
public:
    static cFEngJoyInput* mInstance;
    static cFEngJoyInput* Get() { return mInstance; }
    cFEngJoyInput();~cFEngJoyInput();
    void SetRequiredJoy(JoystickPort port,bool required);
    bool IsJoyPluggedIn(JoystickPort port);
    void JoyDisable(JoystickPort port,bool do_flush);void JoyEnable(JoystickPort port,bool do_flush);
    bool IsJoyEnabled(JoystickPort port);
    void FlushActions();void ClearInputQueue();void HandleJoy();
    unsigned int GetJoyPadMask(unsigned char pPadIndex);
    unsigned int GetJoyPadTexture(const char* eventString,JoystickPort port);
private:
    friend class cFEng;
    bool CheckUnplugged();
    ActionQueue* mActionQ[1];
};
