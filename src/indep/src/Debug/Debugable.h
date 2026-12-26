#pragma once
enum eDebugableClass;
class Debugable
{
public:
    static void SetState(eDebugableClass value);
    static void DoDebugDraws();
    static bool GetDebugState(eDebugableClass value);
protected:

    void MakeDebugable(eDebugableClass value);
};
