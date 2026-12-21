#pragma once
// R25 provisional native receiver names. Only observed fields are represented;
// no original class identity, complete sizeof, tail or allocating factory is claimed.
class PcCountdownState
{
    float mRemaining;
    unsigned int mResetBits;
public:
    void Advance(float amount);
};
class PcBoxInertiaVector
{
    float mX,mY,mZ;
public:
    PcBoxInertiaVector& Assign(float mass,float width,float height,float length);
};
