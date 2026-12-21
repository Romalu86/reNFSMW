#pragma once

namespace ConversionUtil {
template<class Source,class Destination>
inline void RightToLeftVector3(const Source& source,Destination& destination)
{
    const float x=source.x,y=source.y,z=source.z;
    destination.x=-y;
    destination.y=z;
    destination.z=x;
}

template<class Source,class Destination>
inline void RightToLeftMatrix4(const Source& source,Destination& destination)
{
    Destination result;
    result.v0.x=source.v1.y;
    result.v0.y=-source.v1.z;
    result.v0.z=-source.v1.x;
    result.v0.w=source.v1.w;
    result.v1.x=-source.v2.y;
    result.v1.y=source.v2.z;
    result.v1.z=source.v2.x;
    result.v1.w=source.v2.w;
    result.v2.x=-source.v0.y;
    result.v2.y=source.v0.z;
    result.v2.z=source.v0.x;
    result.v2.w=source.v0.w;
    result.v3.x=-source.v3.y;
    result.v3.y=source.v3.z;
    result.v3.z=source.v3.x;
    result.v3.w=source.v3.w;
    destination=result;
}
}
