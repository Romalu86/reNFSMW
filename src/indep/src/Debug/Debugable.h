#pragma once
enum eDebugableClass;
class Debugable
{
public:
    static void SetState(eDebugableClass value);
    static void DoDebugDraws();
    static bool GetDebugState(eDebugableClass value);
protected:
    // The release-image base is empty; native construction has no state stores.
    
    void MakeDebugable(eDebugableClass value);
};
