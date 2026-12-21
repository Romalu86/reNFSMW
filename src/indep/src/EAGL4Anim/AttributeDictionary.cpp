#include "../eagl4anim/AttributeDictionary.h"
#include <cstring>
namespace EAGL4Anim {
AttributeMetaData AttributeDictionary::mReservedAttributeMetaData[2]={
    AttributeMetaData(0,0,0,AttributeId(AttributeId::ID_INVALID)),
    AttributeMetaData("FPS",AttributeMetaData::AT_UNSIGNEDCHAR,1,AttributeId(AttributeId::ID_FPS))
};
const AttributeMetaData* AttributeDictionary::GetReservedAttributeMetaData(AttributeId id)
{
    if(id.GetId()>AttributeId::ID_INVALID && id.GetId()<AttributeId::ID_MAX)
        return &mReservedAttributeMetaData[id.GetId()];
    return 0;
}
const AttributeMetaData* AttributeDictionary::GetReservedAttributeMetaData(const char* name)
{
    int s=1;
    int e=AttributeId::ID_MAX-1;
    while(s<=e) {
        const int m=(s+e)>>1;
        const int r=std::strcmp(name,mReservedAttributeMetaData[m].GetName());
        if(r>0) s=m+1;
        else if(r<0) e=m-1;
        else return &mReservedAttributeMetaData[m];
    }
    return 0;
}
const AttributeMetaData* AttributeDictionary::GetAttributeMetaData(const char* name) const
{
    const AttributeMetaData* reserved=GetReservedAttributeMetaData(name);
    if(reserved) return reserved;
    int s=0;
    int e=mNumUserAttributes-1;
    while(s<=e) {
        const int m=(s+e)>>1;
        const int r=std::strcmp(name,mUserAttributes[m].GetName());
        if(r>0) s=m+1;
        else if(r<0) e=m-1;
        else return &mUserAttributes[m];
    }
    return 0;
}
const AttributeMetaData* AttributeDictionary::GetAttributeMetaData(AttributeId id) const
{
    const AttributeMetaData* reserved=GetReservedAttributeMetaData(id);
    if(reserved) return reserved;
    const int count=mNumUserAttributes;
    for(int i=0;i<count;++i)
        if(mUserAttributes[i].GetId()==id) return &mUserAttributes[i];
    return 0;
}
bool AttributeDictionary::GetAttributeId(const char* name,AttributeId& id) const
{
    const AttributeMetaData* md=GetAttributeMetaData(name);
    if(md) { id=md->GetId(); return true; }
    return false;
}
}
