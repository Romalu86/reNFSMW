#pragma once

extern unsigned char pcRawMousePrimary,pcRawMouseSecondary,pcRawMouseMiddle;
extern int pcRawMouseWheel;
unsigned char PcGetRawMousePrimary();
unsigned char PcGetRawMouseSecondary();
unsigned char PcGetRawMouseMiddle();
int PcGetRawMouseWheel();

class PcFrontendMouse
{
    unsigned int initialState;
    int x,y,previousX,previousY,deltaX,deltaY,wheelDelta;
    unsigned char primaryButton,primaryPressed,primaryReleased;
    unsigned char secondaryButton,secondaryPressed,secondaryReleased;
    unsigned char middleButton,middlePressed,middleReleased;
public:
    PcFrontendMouse();
    
    void UpdatePosition();
    int Update();
    bool HasActivity();
    int GetXPosition() const { return x; }
    int GetYPosition() const { return y; }
    int GetDeltaX() const { return deltaX; }
    int GetDeltaY() const { return deltaY; }
    int GetWheelDelta() const { return wheelDelta; }
    unsigned char GetPrimaryButton() const { return primaryButton; }
    unsigned char GetPrimaryPressed() const { return primaryPressed; }
    unsigned char GetPrimaryReleased() const { return primaryReleased; }
    unsigned char GetSecondaryButton() const { return secondaryButton; }
    unsigned char GetSecondaryPressed() const { return secondaryPressed; }
    unsigned char GetSecondaryReleased() const { return secondaryReleased; }
};
extern PcFrontendMouse pcFrontendMouse;
