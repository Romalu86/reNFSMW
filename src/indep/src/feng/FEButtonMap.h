#pragma once
#include <new>
class FEObject;
class FEGameInterface;
class FEVector2;
enum FEButtonWrapMode { Wrap_None=0, Wrap_Horizontal=1, Wrap_Vertical=2, Wrap_Both=3 };
class FEButtonMap
{
    FEObject** pList;
    unsigned int Count;
public:
    FEButtonMap() : pList(0), Count(0) {}
    ~FEButtonMap() { delete[] pList; }
    void SetCount(unsigned int NewCount);
    unsigned int GetCount() { return Count; }
    void SetButton(unsigned int index, FEObject* button) { pList[index] = button; }
    FEObject* GetButton(unsigned int index) { return pList[index]; }
    FEObject* GetButtonFrom(FEObject* pButton, int direction, FEGameInterface* pInterface, FEButtonWrapMode WrapMode);
    void ComputeButtonLocation(FEObject* pButton, FEGameInterface* pInterface, FEVector2& Dest);
};
extern unsigned int FEDirection_Message[8];
