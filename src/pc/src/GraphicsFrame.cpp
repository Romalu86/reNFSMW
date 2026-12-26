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

#pragma bss_seg(push, ".bss$837")
bPList<IUnknown> deferredGraphicsReleases;
#pragma bss_seg(pop)
bPList<IUnknown> postFrameGraphicsReleases;
bool retainPostFrameGraphicsResources;
bool synthesizeMouseMove;
int windowIsActive;
unsigned int graphicsFrameStatistics[23];
#pragma bss_seg(push, ".bss$829")
unsigned int graphicsFrameState;
#pragma bss_seg(pop)
extern int ExitTheGameFlag;

void ResetGraphicsFrameCounters()
{
    const unsigned int previousCounter = graphicsFrameStatistics[2];
    std::memset(graphicsFrameStatistics, 0, sizeof(graphicsFrameStatistics));
    graphicsFrameStatistics[13] = previousCounter;
}

void ResetGraphicsFrameState()
{
    graphicsFrameState = 0;
}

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

int FinishGraphicsFrame()
{
    ReleasePostFrameGraphicsResources();
    return ProcessWindowMessages();
}
