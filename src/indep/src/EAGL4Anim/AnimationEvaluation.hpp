#pragma once
namespace EAGL4Anim { extern float qt0[7];extern int TurnBlendAlignmentCount;extern float DeltaSingleQAnglePeriod; }


#include <cmath>
#include <float.h>
#include <limits>
#include <stdexcept>
namespace EAGL4Anim {
struct AnimationKeyInterval { int key;float fraction;bool interpolate; };
inline AnimationKeyInterval FindStatelessKeyInterval(float current,int count,const unsigned short* times,unsigned short previous)
{
    // PC 004A6D43 and 004A75C3. The constant bone tracks are independent
    // of the frame key count. A zero-key track still reaches the copy loops.
    const int frame=static_cast<int>(current);
    AnimationKeyInterval interval={0,0,false};
    if(!times) {
        interval.key=frame<0 ? 0 : (frame>=count ? count-1 : frame);
        interval.fraction=current-static_cast<float>(frame);
        interval.interpolate=current!=static_cast<float>(frame);
    } else if(frame<times[0]) {
        interval.interpolate=current!=0.0f;
        if(interval.interpolate) interval.fraction=current/static_cast<float>(times[0]);
    } else {
        // The implicit first key is at time zero. The cache is a key
        // number, while the time array starts with the second key.
        int index=previous>=1 ? previous-1 : 0;
        if(times[index]<=frame) {
            while(index<count-2 && times[index+1]<=frame) ++index;
        } else {
            while(index>0 && times[index]>frame) --index;
        }
        interval.key=index+1;
        if(current!=static_cast<float>(times[index]) && interval.key<count-1) {
            interval.interpolate=true;
            interval.fraction=static_cast<float>((static_cast<double>(current)-times[index])/(times[index+1]-times[index]));
        }
    }
    if(interval.key>=count-1) interval.interpolate=false;
    return interval;
}
}
