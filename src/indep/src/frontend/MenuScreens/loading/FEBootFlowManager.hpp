#pragma once
#include "../../../../bware/inc/bList.hpp"
class ScreenConstructorData;
class MenuScreen;
class BootFlowScreen : public bTNode<BootFlowScreen>
{
public:
    const char* Name;
    BootFlowScreen(const char* name);
    virtual ~BootFlowScreen();
};
class BootFlowManager
{
    static BootFlowManager* mInstance;
    bTList<BootFlowScreen> BootFlowScreens;
    BootFlowScreen* CurrentScreen;
    BootFlowManager();
    virtual ~BootFlowManager();
    BootFlowScreen* FindScreen(const char* name);
    BootFlowScreen* FindScreenSubStr(const char* name);
public:
    static void Init();
    static void Destroy();
    static BootFlowManager* Get();
    static MenuScreen* CreateDemoClickThroughScreen(ScreenConstructorData* screenData);
    void ChangeToNextBootFlowScreen(int port);
    bool JumpToScreen(const char* screen_name);
    void JumpToHead();
    bool DoAttract();
};

inline BootFlowScreen::~BootFlowScreen() {}
inline BootFlowManager::~BootFlowManager() {}

inline BootFlowScreen::BootFlowScreen(const char* name) : Name(name) {}

inline BootFlowManager* BootFlowManager::Get()
{
    return mInstance;
}
