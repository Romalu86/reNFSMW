#include "../PcSimValueState.h"

void PcCountdownState::Advance(float amount)
{
    mRemaining-=amount;
    if(mRemaining<=0.0f)
    {
        mResetBits=0;
        mRemaining=0.0f;
    }
}


PcBoxInertiaVector& PcBoxInertiaVector::Assign(float mass,float width,float height,float length)
{
    const float x2=static_cast<float>(width)*width;
    const float y2=static_cast<float>(height)*height;
    const float z2=static_cast<float>(length)*length;
    mX=0.0f;mY=0.0f;mZ=0.0f;
    mX=static_cast<float>((z2+y2)*mass*0.0833333358168602f);
    mY=static_cast<float>((z2+x2)*mass*0.0833333358168602f);
    mZ=static_cast<float>((y2+x2)*mass*0.0833333358168602f);
    return *this;
}
