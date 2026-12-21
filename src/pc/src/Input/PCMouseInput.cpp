#include "PCMouseInput.hpp"

#pragma bss_seg(push, ".bss$760")
unsigned char pcRawMousePrimary;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$761")
unsigned char pcRawMouseSecondary;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$759")
unsigned char pcRawMouseMiddle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$758")
int pcRawMouseWheel;
#pragma bss_seg(pop)

unsigned char PcGetRawMousePrimary() { return pcRawMousePrimary; }
unsigned char PcGetRawMouseSecondary() { return pcRawMouseSecondary; }
unsigned char PcGetRawMouseMiddle() { return pcRawMouseMiddle; }
int PcGetRawMouseWheel() { return pcRawMouseWheel; }

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
extern HWND gameWindow;
extern int windowedMode;

PcFrontendMouse pcFrontendMouse;
PcFrontendMouse::PcFrontendMouse()
    : initialState(0),
      primaryButton(0), primaryPressed(0), primaryReleased(0),
      secondaryButton(0), secondaryPressed(0), secondaryReleased(0),
      middleButton(0), middlePressed(0), middleReleased(0)
{
    UpdatePosition();
    UpdatePosition();
}

#pragma optimize("s", on)
void PcFrontendMouse::UpdatePosition()
{
    previousX = x;
    previousY = y;
    RECT window = {};
    GetWindowRect(gameWindow,&window);
    POINT cursor = {};
    GetCursorPos(&cursor);
    RECT client = {};
    GetClientRect(gameWindow,&client);
    const int height = client.bottom - client.top;
    const int width = client.right - client.left;
    if (windowedMode)
    {
        POINT origin = {};
        if (ClientToScreen(gameWindow,&origin))
        {
            window.left=origin.x;
            window.top=origin.y;
        }
    }
    if (height)
        y = static_cast<int>(static_cast<long long>(
            static_cast<float>(cursor.y - window.top) * 480.0f / height));
    else
        y = 0;
    if (width)
        x = static_cast<int>(static_cast<long long>(
            static_cast<float>(cursor.x - window.left) * 640.0f / width));
    else
        x = 0;
    deltaX = x - previousX;
    deltaY = y - previousY;
}
#pragma optimize("", on)


int PcFrontendMouse::Update()
{
    UpdatePosition();
    wheelDelta=PcGetRawMouseWheel();
    const unsigned char primary=PcGetRawMousePrimary();
    primaryPressed=static_cast<unsigned char>((primaryButton==0)&primary);
    primaryReleased=static_cast<unsigned char>((primary==0)&primaryButton);
    primaryButton=primary;
    const unsigned char secondary=PcGetRawMouseSecondary();
    secondaryPressed=static_cast<unsigned char>((secondaryButton==0)&secondary);
    secondaryReleased=static_cast<unsigned char>((secondary==0)&secondaryButton);
    secondaryButton=secondary;
    const unsigned char middle=PcGetRawMouseMiddle();
    middlePressed=static_cast<unsigned char>((middleButton==0)&middle);
    middleReleased=static_cast<unsigned char>((middle==0)&middleButton);
    middleButton=middle;
    return 0;
}

bool PcFrontendMouse::HasActivity()
{
    const bool primary=primaryPressed || primaryReleased;
    const bool secondary=secondaryPressed || secondaryReleased;
    const bool middle=middlePressed || middleReleased;
    return primary || secondary || wheelDelta || middle || deltaX || deltaY;
}
