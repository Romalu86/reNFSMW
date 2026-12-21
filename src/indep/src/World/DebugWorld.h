#pragma once

// Original FDR30 type017BB890. This class has only static data and no bases;
// the native allocation is one byte.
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

// PC 0075AB5E..0075AB64, own DebugWorld.h line16 in World_Service.
inline DebugWorld& DebugWorld::Get()
{
    return *mThis;
}
