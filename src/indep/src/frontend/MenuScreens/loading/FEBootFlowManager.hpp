#pragma once
#include "../../../../bware/inc/bList.hpp"
class ScreenConstructorData;
class MenuScreen;
class BootFlowScreen : public bTNode<BootFlowScreen>
{
public:
    const char* Name;
    BootFlowScreen(const char*);
    virtual ~BootFlowScreen();
};
class BootFlowManager
{
    static BootFlowManager* mInstance;
    bTList<BootFlowScreen> BootFlowScreens;
    BootFlowScreen* CurrentScreen;
    BootFlowManager();
    virtual ~BootFlowManager();
    BootFlowScreen* FindScreen(const char*);
    BootFlowScreen* FindScreenSubStr(const char*);
public:
    static void Init();
    static void Destroy();
    static BootFlowManager* Get();
    static MenuScreen* CreateDemoClickThroughScreen(ScreenConstructorData*);
    void ChangeToNextBootFlowScreen(int);
    bool JumpToScreen(const char*);
    void JumpToHead();
    bool DoAttract();
};

// Non-deleting source destructors. Native deleting wrappers are not credited.
inline BootFlowScreen::~BootFlowScreen() {}
inline BootFlowManager::~BootFlowManager() {}

// R26: complete inlined16-byte source constructor; list links are not initialized here.
inline BootFlowScreen::BootFlowScreen(const char* name) : Name(name) {}
static_assert(sizeof(BootFlowScreen)==16,"BootFlowScreen native geometry");
static_assert(sizeof(BootFlowManager)==16,"BootFlowManager native geometry");

// PC 0056AD60.
inline BootFlowManager* BootFlowManager::Get()
{
    return mInstance;
}
