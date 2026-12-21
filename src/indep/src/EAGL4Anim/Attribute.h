#pragma once
#include "AttributeId.h"
#include <cstdint>
namespace UMath { struct Vector3; struct Vector4; }
namespace EAGL4Anim {
struct Attribute { AttributeId mId; unsigned short mSize; void* mData; };
class AttributeBlock {
public:
    int GetNumAttributes() const;
    bool GetAttribute(AttributeId,float&) const;
    bool GetAttribute(AttributeId,unsigned short&) const;
    bool GetAttribute(AttributeId,short&) const;
    bool GetAttribute(AttributeId,int&) const;
    bool GetAttribute(AttributeId,unsigned int&) const;
    bool GetAttribute(AttributeId,char&) const;
    bool GetAttribute(AttributeId id,unsigned char& result) const
    {
        void* r;
        if(GetAttribute(id,r)) {
            result=static_cast<unsigned char>(reinterpret_cast<std::uintptr_t>(r));
            return true;
        }
        return false;
    }
    bool GetAttribute(AttributeId,char*&) const;
    bool GetAttribute(AttributeId,UMath::Vector3&) const;
    bool GetAttribute(AttributeId,UMath::Vector4&) const;
    bool GetAttribute(AttributeId,float*) const;
    bool GetAttribute(AttributeId,UMath::Vector3*) const;
    bool GetAttribute(AttributeId,UMath::Vector4*) const;
    bool GetAttribute(AttributeId aid,void*& result) const
    {
        const Attribute* attrib=FindAttribute(aid);
        if (attrib) {
            result=attrib->mData;
            return true;
        }
        return false;
    }
    int GetAttributeByteSize(AttributeId) const;
    const Attribute* FindAttribute(AttributeId) const;
private:
    int mNumAttributes;
    Attribute mAttributes[1];
};
}
