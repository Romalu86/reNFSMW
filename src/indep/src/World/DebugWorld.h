#pragma once

class DebugWorld
{
public:
    DebugWorld();
    ~DebugWorld();
    static bool IsEnabled();
    static void Init();
    static void DeInit();
    static DebugWorld& Get();
    void Service();
    void DebugDisplay();
private:
    void HandleSaveHotPosition();
    void HandleJumpToHotPosition();
    static DebugWorld* mThis;
    static bool mOnOff;
};

inline DebugWorld& DebugWorld::Get()
{
    return *mThis;
}
