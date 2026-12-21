#include "../eagl4anim/Attribute.h"
#include <cstring>
namespace EAGL4Anim {
const Attribute* AttributeBlock::FindAttribute(AttributeId aid) const
{
    const unsigned short id=static_cast<unsigned short>(aid.GetId());
    int s=0;
    int e=mNumAttributes-1;
    while(s<=e) {
        const int m=(s+e)>>1;
        const unsigned short r=static_cast<unsigned short>(mAttributes[m].mId.GetId());
        if(id>r) s=m+1;
        else if(id<r) e=m-1;
        else return &mAttributes[m];
    }
    return 0;
}
bool AttributeBlock::GetAttribute(AttributeId id,UMath::Vector3& result) const
{
    const Attribute* attrib=FindAttribute(id);
    if (attrib) {
        std::memcpy(&result,attrib->mData,attrib->mSize);
        return true;
    }
    return false;
}
bool AttributeBlock::GetAttribute(AttributeId id,UMath::Vector4& result) const
{
    const Attribute* attrib=FindAttribute(id);
    if (attrib) {
        std::memcpy(&result,attrib->mData,attrib->mSize);
        return true;
    }
    return false;
}
bool AttributeBlock::GetAttribute(AttributeId id,float* result) const
{
    const Attribute* attrib=FindAttribute(id);
    if (attrib) {
        if(attrib->mSize>4) std::memcpy(result,attrib->mData,attrib->mSize);
        else std::memcpy(result,&attrib->mData,4);
        return true;
    }
    return false;
}
bool AttributeBlock::GetAttribute(AttributeId id,UMath::Vector3* result) const
{
    const Attribute* attrib=FindAttribute(id);
    if (attrib) {
        std::memcpy(result,attrib->mData,attrib->mSize);
        return true;
    }
    return false;
}
bool AttributeBlock::GetAttribute(AttributeId id,UMath::Vector4* result) const
{
    const Attribute* attrib=FindAttribute(id);
    if (attrib) {
        std::memcpy(result,attrib->mData,attrib->mSize);
        return true;
    }
    return false;
}
}
