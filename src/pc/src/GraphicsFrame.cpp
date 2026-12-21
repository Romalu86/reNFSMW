#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#ifndef WINVER
#define WINVER 0x0501
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <unknwn.h>
#include <cstring>
#include "../../indep/bware/inc/bList.hpp"
#include "../../indep/src/frontend/database/FEDatabase.hpp"

// PC-only definitions. Names and this source path are provisional; native
// storage addresses and complete operations are recorded in the container lane.
#pragma bss_seg(push, ".bss$837")
bPList<IUnknown> deferredGraphicsReleases;  //009877E8, two-pointer sentinel
#pragma bss_seg(pop)
bPList<IUnknown> postFrameGraphicsReleases; //00987F08, two-pointer sentinel
bool retainPostFrameGraphicsResources;     //00982AE8
bool synthesizeMouseMove;                  //00982C40
int windowIsActive;                        //00982BEC
unsigned int graphicsFrameStatistics[23];  //00987AF8..00987B53
#pragma bss_seg(push, ".bss$829")
unsigned int graphicsFrameState;           //00982CE4
#pragma bss_seg(pop)
extern int ExitTheGameFlag;

// PC006C6E90..006C6EAD. Exactly92 bytes are cleared; the previous third
// counter is copied into the fourteenth slot. These are actual data words,
// not a guessed object prefix or fabricated padding members.
void ResetGraphicsFrameCounters()
{
    const unsigned int previousCounter = graphicsFrameStatistics[2];
    std::memset(graphicsFrameStatistics, 0, sizeof(graphicsFrameStatistics));
    graphicsFrameStatistics[13] = previousCounter;
}

// PC006C7330..006C733B.
void ResetGraphicsFrameState()
{
    graphicsFrameState = 0;
}

// PC006DDC50..006DDC97. The next node is read after Release, before unlink;
// unlike the second queue, this queue permits a null resource pointer.
void ReleaseDeferredGraphicsResources()
{
    bPNode* current = deferredGraphicsReleases.GetHead();
    int released = 0;
    while (current != deferredGraphicsReleases.EndOfList() && released < 3)
    {
        IUnknown* resource = static_cast<IUnknown*>(current->Object);
        if (resource)
            resource->Release();
        bPNode* removed = current;
        current = current->GetNext();
        removed->Remove();
        bPNode::Free(removed);
        ++released;
    }
}

// PC006DE100..006DE14F. The queue head is re-read after the COM call,
// exactly as in the executable; there is no extra null-object check.
void ReleasePostFrameGraphicsResources()
{
    if (retainPostFrameGraphicsResources)
        return;
    int released = 0;
    while (!postFrameGraphicsReleases.IsEmpty() && released < 3)
    {
        IUnknown* resource = static_cast<IUnknown*>(
            postFrameGraphicsReleases.GetHead()->Object);
        resource->Release();
        postFrameGraphicsReleases.RemoveHead();
        ++released;
    }
}

// PC006C21A0..006C2287. Preserve the initial non-removing peek and the
// native decision between nonblocking online/active and blocking inactive
// input. Only a successful peek supplies a message for the quit test.
#pragma optimize("y", off)
int ProcessWindowMessages()
{
    MSG message={};
    PeekMessageA(&message, 0, 0, 0, PM_NOREMOVE);
    if (synthesizeMouseMove && windowIsActive)
    {
        INPUT input;
        input.type = INPUT_MOUSE;
        input.mi.dx = 0;
        input.mi.dy = 0;
        input.mi.mouseData = 0;
        input.mi.dwFlags = MOUSEEVENTF_MOVE;
        input.mi.time = 0;
        input.mi.dwExtraInfo = 0;
        SendInput(1, &input, sizeof(input));
    }
    if (message.message == WM_QUIT)
    {
        if (!ExitTheGameFlag)
            ExitTheGameFlag = 1;
        ShowCursor(TRUE);
        return static_cast<int>(message.wParam);
    }
    BOOL received;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode() || windowIsActive)
        received = PeekMessageA(&message, 0, 0, 0, PM_REMOVE);
    else
        received = GetMessageA(&message, 0, 0, 0);
    if (received)
    {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
    return static_cast<int>(message.wParam);
}
#pragma optimize("", on)

// PC006DF8E0..006DF8EA, the actual tail boundary of MainLoop.
int FinishGraphicsFrame()
{
    ReleasePostFrameGraphicsResources();
    return ProcessWindowMessages();
}
