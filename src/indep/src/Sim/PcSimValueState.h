#pragma once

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
