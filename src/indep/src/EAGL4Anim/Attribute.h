#pragma once
#include "AttributeId.h"
#include <cstdint>
namespace UMath { struct Vector3; struct Vector4; }
namespace EAGL4Anim {
struct Attribute { AttributeId mId; unsigned short mSize; void* mData; };
class AttributeBlock {
public:
    int GetNumAttributes() const;
    bool GetAttribute(AttributeId attributeId,float& attributeValue) const;
    bool GetAttribute(AttributeId attributeId,unsigned short& attributeValue) const;
    bool GetAttribute(AttributeId attributeId,short& attributeValue) const;
    bool GetAttribute(AttributeId attributeId,int& attributeValue) const;
    bool GetAttribute(AttributeId attributeId,unsigned int& attributeValue) const;
    bool GetAttribute(AttributeId attributeId,char& attributeValue) const;
    bool GetAttribute(AttributeId id,unsigned char& result) const
    {
        void* r;
        if(GetAttribute(id,r)) {
            result=static_cast<unsigned char>(reinterpret_cast<std::uintptr_t>(r));
            return true;
        }
        return false;
    }
    bool GetAttribute(AttributeId attributeId,char*& attributeValue) const;
    bool GetAttribute(AttributeId id,UMath::Vector3& result) const;
    bool GetAttribute(AttributeId id,UMath::Vector4& result) const;
    bool GetAttribute(AttributeId id,float* result) const;
    bool GetAttribute(AttributeId id,UMath::Vector3* result) const;
    bool GetAttribute(AttributeId id,UMath::Vector4* result) const;
    bool GetAttribute(AttributeId aid,void*& result) const
    {
        const Attribute* attrib=FindAttribute(aid);
        if (attrib) {
            result=attrib->mData;
            return true;
        }
        return false;
    }
    int GetAttributeByteSize(AttributeId attributeId) const;
    const Attribute* FindAttribute(AttributeId aid) const;
private:
    int mNumAttributes;
    Attribute mAttributes[1];
};
}
