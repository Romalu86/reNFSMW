#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#ifndef WINVER
#define WINVER 0x0501
#endif
#include "GraphicsDevice.hpp"
#include "../../../indep/src/eaxsound/EAXSound.hpp"
#include "../../../indep/src/frontend/menuscreens/common/feKeyboardInput.hpp"
#include <cstring>
#include <new>

PAINTSTRUCT graphicsPaintState;          //00988578
bool windowSoundPaused;                 //00982C50
int controlKeyPressed;                  //00982C48
int requestScreenCapture;               //00982BF8
char* windowTextBuffer;                  //00982C18
unsigned int windowTextLength;          //00982C1C
unsigned int windowTextCursor;          //00982C20
int windowTextCaptureEnabled;           //00982C24
unsigned int windowTextCapacity;        //00982C28
bool skipNextTextReturn;                //00982C2C
unsigned char lastWindowTextCharacter;  //00982C2D
unsigned char allowExtendedWindowText;  //00982C2F
unsigned char acceptedWindowTextCharacter = 1; //008F9459
bool restrictWindowTextPunctuation = true;     //008F945A
extern int windowIsActive;
extern int ExitTheGameFlag;

// PC006DB6C0..006DB979, including all three native jump tables.
LRESULT CALLBACK GameWindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_SYSKEYDOWN:
        if (wParam==VK_RETURN && (lParam & (1L<<29)))
        {
            if (!(lParam & (1L<<30)))
                RequestGraphicsWindowToggle();
            return 0;
        }
        break;
    case WM_SYSCHAR:
        if (wParam==VK_RETURN && (lParam & (1L<<29)))
            return 0;
        break;
    case WM_SETCURSOR:
        if (windowedMode && LOWORD(lParam)==HTCLIENT)
        {
            SetCursor(0);
            return TRUE;
        }
        break;
    case WM_ACTIVATE:
    {
        const bool inactive = LOWORD(wParam) == 0;
        if (g_pEAXSound && inactive != windowSoundPaused)
        {
            SetSoundControlState(inactive, static_cast<eSNDCTLSTATE>(16),
                const_cast<char*>("LostFocus"));
            if (inactive)
                g_pEAXSound->Update(0.1f);
            windowSoundPaused = inactive;
        }
        break;
    }
    case WM_PAINT:
        BeginPaint(window, &graphicsPaintState);
        EndPaint(window, &graphicsPaintState);
        break;
    case WM_SIZE:
        PostMessageA(window, WM_PAINT, 0, 0);
        windowIsActive = !IsIconic(window);
        return 0;
    case WM_DESTROY:
        if (windowedMode && window == gameWindow && !ExitTheGameFlag)
            ExitTheGameFlag = 1;
        SaveGraphicsSettings();
        PostQuitMessage(0);
        return 0;
    case WM_CLOSE:
        if (!ExitTheGameFlag)
        {
            ExitTheGameFlag = 1;
            // A sent close can run inside GetMessage while minimized.
            if (windowedMode && window == gameWindow)
                PostQuitMessage(0);
        }
        return 0;
    case WM_ACTIVATEAPP:
        windowIsActive = static_cast<int>(wParam);
        break;
    case WM_KEYUP:
        if (wParam == VK_CONTROL)
            controlKeyPressed = 0;
        break;
    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_LEFT:
            KeyboardInterface::CursorLeft();
            MoveTextCursor(-1);
            break;
        case VK_RIGHT:
            KeyboardInterface::CursorRight();
            MoveTextCursor(1);
            break;
        case VK_HOME:
        {
            const unsigned int capacity = windowTextCapacity;
            KeyboardInterface::CursorHome();
            MoveTextCursor(static_cast<int>(0u - capacity));
            break;
        }
        case VK_END:
            KeyboardInterface::CursorEnd();
            MoveTextCursor(static_cast<int>(windowTextCapacity));
            break;
        case VK_F12:
            requestScreenCapture = 1;
            break;
        }
        if (wParam == VK_CONTROL)
            controlKeyPressed = 1;
        break;
    case WM_CHAR:
        KeyboardInterface::NotifyChar(static_cast<int>(wParam));
        lastWindowTextCharacter = static_cast<unsigned char>(wParam);
        HandleTextInputCharacter(static_cast<int>(wParam));
        break;
    case WM_SYSCOMMAND:
        if (wParam == SC_SCREENSAVE || wParam == SC_MONITORPOWER)
            return 0;
        break;
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN:
        SetCapture(window);
        break;
    case WM_LBUTTONUP: case WM_RBUTTONUP:
        ReleaseCapture();
        break;
    case WM_MOUSEWHEEL: case WM_QUERYNEWPALETTE:
        return 0;
    case WM_PALETTECHANGED:
        if (window != reinterpret_cast<HWND>(wParam))
            return 0;
        break;
    }
    return DefWindowProcA(window,message,wParam,lParam);
}

// PC006C2470..006C24A0: DWORD addition, followed by signed clamping.
void MoveTextCursor(int distance)
{
    if (!windowTextCaptureEnabled)
        return;
    int position = static_cast<int>(windowTextCursor + static_cast<unsigned int>(distance));
    if (position >= static_cast<int>(windowTextLength))
        position = static_cast<int>(windowTextLength);
    if (position <= 0)
        position = 0;
    windowTextCursor = static_cast<unsigned int>(position);
}

// PC006C2290..006C23C7: all55 observed bytes, in their original order.
bool IsAllowedTextCharacter(int key)
{
    const unsigned char characters[55] = {
        0x20,0x2E,0x2C,0x5F,0x40,0x2D,0x60,0x3D,0x5B,0x5D,0x5C,
        0x3B,0x27,0x2F,0x3C,0x3E,0x3F,0x3A,0x22,0x7B,0x7D,0x7C,
        0x2B,0x28,0x29,0x2A,0x26,0x25,0x23,0x21,0x7E,0xE5,0xE4,
        0xE0,0xE2,0xEB,0xE8,0xE9,0xEA,0xEF,0xEE,0xF6,0xF4,0xFC,
        0xF9,0xFB,0xE7,0x9C,0xF2,0xEC,0xC5,0xC4,0xD6,0xDC,0xA7
    };
    for (int i = 0; i < 55; ++i)
        if (characters[i] == static_cast<unsigned char>(key))
            return true;
    return false;
}

// PC006D24E0..006D2798. The native control-character table maps TAB and
// RETURN to newline, LF to no operation, and ESCAPE to an inserted NUL.
// The scalar/array deallocator distinction below is also present in EXE.
void HandleTextInputCharacter(int key)
{
    if (!windowTextCaptureEnabled)
        return;
    const signed char character = static_cast<signed char>(key);
    if (skipNextTextReturn)
    {
        skipNextTextReturn = false;
        if (character == 13)
            return;
    }
    switch (character)
    {
    case 8:
        if (windowTextCursor > 0)
        {
            char* suffix = static_cast<char*>(::operator new[](windowTextCapacity));
            const std::size_t suffixBytes = std::strlen(windowTextBuffer + windowTextCursor) + 1;
            std::memcpy(suffix, windowTextBuffer + windowTextCursor, suffixBytes);
            --windowTextLength;
            --windowTextCursor;
            std::memcpy(windowTextBuffer + windowTextCursor, suffix, suffixBytes);
            ::operator delete[](suffix);
        }
        return;
    case 10:
        return;
    case 27:
        acceptedWindowTextCharacter = 0;
        if (windowTextLength < windowTextCapacity)
        {
            char* suffix = static_cast<char*>(::operator new[](windowTextCapacity));
            const std::size_t suffixBytes = std::strlen(windowTextBuffer + windowTextCursor) + 1;
            std::memcpy(suffix, windowTextBuffer + windowTextCursor, suffixBytes);
            windowTextBuffer[windowTextCursor] = 0;
            ++windowTextLength;
            ++windowTextCursor;
            std::memcpy(windowTextBuffer + windowTextCursor, suffix, suffixBytes);
            ::operator delete[](suffix);
        }
        return;
    case 9: case 13:
        acceptedWindowTextCharacter = 10;
        if (windowTextLength < windowTextCapacity)
        {
            char* suffix = static_cast<char*>(::operator new[](windowTextCapacity));
            const std::size_t suffixBytes = std::strlen(windowTextBuffer + windowTextCursor) + 1;
            std::memcpy(suffix, windowTextBuffer + windowTextCursor, suffixBytes);
            windowTextBuffer[windowTextCursor] = 10;
            acceptedWindowTextCharacter = static_cast<unsigned char>(windowTextBuffer[windowTextCursor]);
            ++windowTextLength;
            ++windowTextCursor;
            std::memcpy(windowTextBuffer + windowTextCursor, suffix, suffixBytes);
            ::operator delete[](suffix);
        }
        return;
    }
    acceptedWindowTextCharacter = static_cast<unsigned char>(character);
    if (!((character >= 'a' && character <= 'z')
        || (character >= 'A' && character <= 'Z')
        || (character >= '0' && character <= '9')
        || (!restrictWindowTextPunctuation
            && (character == '_' || character == '@' || character == '.' || character == '-'))))
    {
        if (allowExtendedWindowText != 1 || !IsAllowedTextCharacter(key))
            return;
    }
    lastWindowTextCharacter = 0;
    if (windowTextLength >= windowTextCapacity)
        return;
    char* suffix = static_cast<char*>(::operator new[](windowTextCapacity));
    const std::size_t suffixBytes = std::strlen(windowTextBuffer + windowTextCursor) + 1;
    std::memcpy(suffix, windowTextBuffer + windowTextCursor, suffixBytes);
    windowTextBuffer[windowTextCursor] = character;
    ++windowTextLength;
    ++windowTextCursor;
    std::memcpy(windowTextBuffer + windowTextCursor, suffix, suffixBytes);
    ::operator delete[](suffix);
}
