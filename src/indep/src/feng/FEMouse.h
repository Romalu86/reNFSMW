#pragma once
struct FEMouseInfo
{
    short XPos, YPos, WheelDelta;
    unsigned short ButtonMask;
};
class FEMouse
{
    int XPos, YPos, WheelDelta;
    unsigned short LastMask, CurMask;
    unsigned int HeldCount[3];
    bool bDragging;
    bool bMoved;
public:
    FEMouse();
    void Reset();
    void Update(FEMouseInfo& info, unsigned int tDelta);
    int GetXPos() const { return XPos; }
    int GetYPos() const { return YPos; }
    bool WasPressed(unsigned short mask);
    bool WasHeld(unsigned short mask);
    bool IsDown(unsigned short mask);
    unsigned int HeldFor(unsigned short mask);
    bool WasReleased(unsigned short mask);
    bool MouseMoved() const;
    void DecrementHold(unsigned short mask, unsigned int amount);
};

inline bool FEMouse::IsDown(unsigned short Mask) {
    return (CurMask & Mask) == Mask;
}
