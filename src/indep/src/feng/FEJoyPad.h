#pragma once
class FEJoyPad
{
    unsigned int LastMask, CurMask;
    unsigned int HeldCount[32];
public:
    FEJoyPad();
    void Reset();
    void Update(unsigned int mask, unsigned int delta);
    // PC005C20EB..005C20F3, typed ProcessPadsForPackage input loop.
    bool WasActive() const { return (LastMask|CurMask)!=0; }
    bool WasPressed(unsigned int mask);
    bool WasHeld(unsigned int mask);
    unsigned int HeldFor(unsigned int mask);
    bool WasReleased(unsigned int mask);
    void DecrementHold(unsigned int mask, unsigned int amount);
};

inline bool FEJoyPad::WasPressed(unsigned int Mask) {
    return (CurMask & Mask) == Mask && (LastMask & Mask) != Mask;
}

inline bool FEJoyPad::WasHeld(unsigned int Mask) {
    return (CurMask & Mask) == Mask && (LastMask & Mask) == Mask;
}
